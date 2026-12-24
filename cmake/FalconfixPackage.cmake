# SPDX-License-Identifier: MIT
# Copyright (c) 2026 Michel Tonetti, Herik Lima, and Fabio Galuppo

# The package: the library, its headers, the code generator with the XML of each version, the examples, and
# falconfixConfig.cmake for find_package(falconfix).
#
#   cmake --install build/linux-package --prefix <folder>
#   cpack --config build/linux-package/CPackConfig.cmake        a .tar.gz, or a .zip on Windows
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

if(FALCONFIX_BUILD_TESTS OR FALCONFIX_CODE_COVERAGE OR FALCONFIX_NATIVE_ARCH)
    # Such a library has the functions of the tests, needs the coverage runtime or runs only on this kind of CPU.
    install(CODE "message(FATAL_ERROR \"This build is not for installing: use the preset linux-package, macos-package or windows-package\")")
    return()
endif()

set(package_cmake "${CMAKE_INSTALL_LIBDIR}/cmake/falconfix")
set(package_share "${CMAKE_INSTALL_DATADIR}/falconfix")

install(TARGETS falconfix EXPORT falconfixTargets ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")
install(DIRECTORY src/include/ DESTINATION include)
install(EXPORT falconfixTargets NAMESPACE falconfix:: DESTINATION "${package_cmake}")

configure_package_config_file(cmake/falconfixConfig.cmake.in "${PROJECT_BINARY_DIR}/package/falconfixConfig.cmake"
    INSTALL_DESTINATION "${package_cmake}" PATH_VARS package_share)
write_basic_package_version_file("${PROJECT_BINARY_DIR}/package/falconfixConfigVersion.cmake"
    COMPATIBILITY SameMinorVersion)
install(FILES
    "${PROJECT_BINARY_DIR}/package/falconfixConfig.cmake"
    "${PROJECT_BINARY_DIR}/package/falconfixConfigVersion.cmake"
    cmake/FalconfixDictionary.cmake
    DESTINATION "${package_cmake}")

install(DIRECTORY falcongen DESTINATION "${package_share}"
    PATTERN "__pycache__" EXCLUDE PATTERN "output" EXCLUDE PATTERN "templates" EXCLUDE PATTERN "compare.py" EXCLUDE)
install(DIRECTORY falcongen/templates examples docs DESTINATION "${package_share}"
    PATTERN "__pycache__" EXCLUDE PATTERN "store" EXCLUDE)
install(FILES LICENSE README.md CHANGELOG.md DESTINATION "${package_share}")

set(CPACK_PACKAGE_NAME falconfix)
set(CPACK_PACKAGE_VENDOR FalconTradingTech)
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "FIX engine in C++20, with the code generator of the messages")
set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_SOURCE_DIR}/LICENSE")
string(TOLOWER "falconfix-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}" CPACK_PACKAGE_FILE_NAME)
# Everything in the build folder, wherever cpack runs from.
set(CPACK_PACKAGE_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CPACK_OUTPUT_FILE_PREFIX "${PROJECT_BINARY_DIR}/packages")
if(WIN32)
    set(CPACK_GENERATOR ZIP)
else()
    set(CPACK_GENERATOR TGZ)
endif()
include(CPack)
