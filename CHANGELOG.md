# Changelog

Until 1.0.0, a change of the second number (0.9 to 0.10) may break the API; a change of the third does not.

## 0.9.0

The first version with a number. FIX 4.2 and 4.4, clients and servers, over TCP or TLS, on Linux, Windows and macOS.

If you used the code of the repository before it, almost everything around your application changes:

- **The C++ of the messages is no longer in the repository.** Your build generates it, from the XML, with
  `falconfix_add_dictionary`. It needs Python 3.9.
- **FalconFIX is a library**, with `FetchContent` or `find_package`. `create_project.py` and the build scripts are gone:
  start from one of the [examples](examples/README.md).
- **The headers** are in `<falconfix/...>`, and the ones of a version in `<falconfix/fix44/...>`. `utils/file.h`,
  `utils/ifile.h` and `utils/expected.h`, which nothing used, are gone.
- **The dictionaries** of FIX 4.2 and 4.4 come from the official files of the FIX Trading Community. The other versions
  are not included. FIX 4.3 works with an XML of yours.
- **The INI is checked.** An unknown name, a value that cannot be read or a missing required setting stops the program
  with the reason. [All the settings](docs/CONFIGURATION.md).

What the session does better:

- A message without a required field, group or component, or with a value its field does not take, is answered with a
  Reject that names the field. A wrong CheckSum is ignored.
- A text longer than its field is refused, not cut. Prices keep their decimals.
- Resends, gaps, sequence resets, the Logout and the schedule follow the protocol in the cases where they did not.
- With TLS, messages are sent in order, from any thread.
- On Windows, a second server on a port already in use is refused, as on the other systems.
- `LogonTimeout`, `LogoutTimeout` and `ReconnectInterval` are applied.
- A message is stored before it is sent, and the files of the store stay open.
