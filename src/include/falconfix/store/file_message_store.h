// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

#include <falconfix/session/session_id.h>
#include <falconfix/store/message_store_base.h>
#include <falconfix/utils/error_codes.h>

namespace falconfix {

// A folder for each session, with the messages sent (outgoing.bin), the ones received (incoming.bin) and the next
// sequence numbers (seq.meta). The files stay open, and what is written goes to the system before the call returns: it
// survives the end of the process, not the one of the machine.
class FileMessageStore final : public MessageStoreBase {
    struct FileRecordHeader {
        int64_t  seqNum{0};
        uint32_t msgTypeSize{0};
        uint32_t rawSize{0};
        uint8_t  admin{0};
    };

    // Records one after the other. It opens at the first write and stays open.
    class RecordFile {
        std::filesystem::path m_path;
        std::ofstream m_stream;
        std::uintmax_t m_size{0};
        std::string m_record; // one write for each record

    public:
        void setPath(std::filesystem::path path) { m_path = std::move(path); }
        const std::filesystem::path &path() const noexcept { return m_path; }

        FFStatus append(const FileRecordHeader &header, std::string_view msgType, std::string_view raw) {
            if (!m_stream.is_open() && !open()) {
                return FF_SYS_ERR(UNKNOWN);
            }
            m_record.assign(reinterpret_cast<const char *>(&header), sizeof(header));
            m_record.append(msgType).append(raw);
            m_stream.write(m_record.data(), static_cast<std::streamsize>(m_record.size()));
            m_stream.flush();
            if (!m_stream) {
                cut(m_size); // half a record would hide the ones after it
                return FF_SYS_ERR(UNKNOWN);
            }
            m_size += m_record.size();
            return FF_OK();
        }

        // Keeps only the first bytes.
        void cut(std::uintmax_t size) noexcept {
            close();
            std::error_code ec;
            if (std::filesystem::is_regular_file(m_path, ec) && std::filesystem::file_size(m_path, ec) > size) {
                std::filesystem::resize_file(m_path, size, ec);
            }
        }

    private:
        bool open() {
            m_stream.clear();
            m_stream.open(m_path, std::ios::binary | std::ios::app);
            std::error_code ec;
            m_size = std::filesystem::file_size(m_path, ec);
            if (ec) {
                close();
            }
            return m_stream.is_open();
        }

        void close() noexcept {
            try {
                m_stream.close();
            }
            catch (...) {
            }
            m_stream.clear();
        }
    };

    std::filesystem::path m_baseDir;
    std::filesystem::path m_metaFile;
    std::ofstream m_meta;
    RecordFile m_outgoingFile;
    RecordFile m_incomingFile;

public:
    explicit FileMessageStore(std::string_view basePath,
                              const SessionID &sid,
                              bool persistMessages = true) noexcept
        : MessageStoreBase(persistMessages) {
        try {
            std::string sidText = sid.toString();

            for (char &ch : sidText) {
                if (ch == ':' || ch == '-' || ch == '>') {
                    ch = '_';
                }
            }

            m_baseDir = basePath.empty()
                ? std::filesystem::path(".falconfix_store") / sidText
                : std::filesystem::path(basePath) / sidText;

            m_outgoingFile.setPath(m_baseDir / "outgoing.bin");
            m_incomingFile.setPath(m_baseDir / "incoming.bin");
            m_metaFile = m_baseDir / "seq.meta";

            std::error_code ec;
            std::filesystem::create_directories(m_baseDir, ec);

            loadFromDisk();
        }
        catch (...) {
            MessageStoreBase::reset();
        }
    }

    FFStatus storeOutgoing(int64_t seqNum,
                           std::string_view msgType,
                           bool admin,
                           std::string_view raw) noexcept override {
        if (!m_persistMessages)
            return FF_OK();

        try {
            keepOutgoing(seqNum, msgType, admin, raw);

            return appendOutgoing(seqNum, msgType, admin, raw);
        }
        catch (const std::bad_alloc &) {
            return FF_SYS_ERR(BAD_ALLOC);
        }
        catch (...) {
            return FF_SYS_ERR(UNKNOWN);
        }
    }

    FFStatus storeIncoming(int64_t seqNum,
                           std::string_view raw) noexcept override {
        try {
            FileRecordHeader h{};
            h.seqNum = seqNum;
            h.rawSize = static_cast<uint32_t>(raw.size());

            return m_incomingFile.append(h, {}, raw);
        }
        catch (...) {
            return FF_SYS_ERR(UNKNOWN);
        }
    }

private:
    FFStatus appendOutgoing(int64_t seqNum,
                            std::string_view msgType,
                            bool admin,
                            std::string_view raw) {
        FileRecordHeader h{};
        h.seqNum = seqNum;
        h.msgTypeSize = static_cast<uint32_t>(msgType.size());
        h.rawSize = static_cast<uint32_t>(raw.size());
        h.admin = admin ? 1U : 0U;

        return m_outgoingFile.append(h, msgType, raw);
    }

    void loadFromDisk() noexcept {
        m_outgoing.clear();
        m_nextSenderSeqNum = 1;
        m_nextTargetSeqNum = 1;

        loadMeta();
        loadOutgoing();
    }

    void loadMeta() noexcept {
        std::ifstream meta(m_metaFile, std::ios::binary);
        if (!meta) {
            return;
        }

        int64_t sender = 1;
        int64_t target = 1;

        meta >> sender >> target;

        if (meta.good() || meta.eof()) {
            m_nextSenderSeqNum = sender > 0 ? sender : 1;
            m_nextTargetSeqNum = target > 0 ? target : 1;
        }
    }

    void loadOutgoing() noexcept {
        std::ifstream in(m_outgoingFile.path(), std::ios::binary);
        if (!in) {
            return;
        }

        std::uintmax_t valid = 0;
        while (true) {
            FileRecordHeader h{};

            in.read(reinterpret_cast<char *>(&h), sizeof(h));
            if (!in) {
                break;
            }

            if (h.seqNum <= 0 || h.rawSize == 0 || h.msgTypeSize > 32) {
                break;
            }

            std::string msgType;
            std::string raw;

            msgType.resize(h.msgTypeSize);
            raw.resize(h.rawSize);

            in.read(msgType.data(), static_cast<std::streamsize>(h.msgTypeSize));
            in.read(raw.data(), static_cast<std::streamsize>(h.rawSize));

            if (!in) {
                break;
            }

            keepOutgoing(h.seqNum, msgType, h.admin != 0, raw);
            valid += sizeof(h) + h.msgTypeSize + h.rawSize;
        }

        // The rest is a record that was not finished: what is written after it would never be read.
        in.close();
        m_outgoingFile.cut(valid);
    }

    // The two numbers have always the same width and are written over the old ones, in one write: a process that ends in
    // the middle leaves the old ones or the new ones.
    void persistMeta() noexcept override {
        constexpr std::size_t WIDTH = 19; // of the largest int64_t
        std::array<char, 2 * (WIDTH + 1)> text;
        const auto put = [&text](std::size_t line, int64_t number) {
            char *const begin = text.data() + line * (WIDTH + 1);
            for (std::size_t i = WIDTH; i-- > 0; number /= 10) {
                begin[i] = static_cast<char>('0' + number % 10);
            }
            begin[WIDTH] = '\n';
        };
        put(0, m_nextSenderSeqNum > 0 ? m_nextSenderSeqNum : 1);
        put(1, m_nextTargetSeqNum > 0 ? m_nextTargetSeqNum : 1);

        try {
            if (!m_meta.is_open()) {
                m_meta.open(m_metaFile, std::ios::binary | std::ios::in | std::ios::out);
            }
            if (!m_meta.is_open()) { // the file does not exist yet
                m_meta.clear();
                m_meta.open(m_metaFile, std::ios::binary | std::ios::out);
            }
            m_meta.seekp(0);
            m_meta.write(text.data(), static_cast<std::streamsize>(text.size()));
            m_meta.flush();
            if (!m_meta) { // the next number tries again
                m_meta.close();
                m_meta.clear();
            }
        }
        catch (...) {
        }
    }

    void clearPersisted() noexcept override {
        m_outgoingFile.cut(0);
        m_incomingFile.cut(0);
    }
};

} // namespace falconfix
