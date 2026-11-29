cmake_minimum_required(VERSION 3.15)
project(shadownote LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CRYPTONOTE_NAME "shadownote" CACHE STRING "Daemon and brand name")
add_compile_definitions(CRYPTONOTE_NAME="${CRYPTONOTE_NAME}" NDEBUG=1)

message(STATUS "SANITIZE supports e.g. thread, address,undefined, or fuzzer,address,undefined")
option(BETTER_DEBUG "Disables optimizations for easier debugging" OFF)
option(CRYPTO128 "Uses faster 128-bit crypto path (experimental)" OFF)

get_filename_component(PARENT_DIR "${CMAKE_SOURCE_DIR}" DIRECTORY)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    option(USE_SQLITE "Build with SQLite instead of LMDB" OFF)
    set(OPENSSL_ROOT "${PARENT_DIR}/openssl" CACHE PATH "OpenSSL root directory")
else()
    option(USE_SQLITE "Build with SQLite instead of LMDB" ON)
    set(OPENSSL_ROOT "${PARENT_DIR}/openssl32" CACHE PATH "32-bit OpenSSL root directory")
endif()

if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.11")
endif()

set(IS_X86_64 FALSE)
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    set(IS_X86_64 TRUE)
endif()

if(WIN32)
    add_compile_definitions(
        _SCL_SECURE_NO_WARNINGS=1
        _CRT_SECURE_NO_WARNINGS=1
        _WIN32_WINNT=0x0601
    )
    add_compile_options(/we4715)
else()
    set(BASE_CXX_C_FLAGS
        -g
        -Wall
        -Wextra
        -Wformat
        -Wformat-security
        -Werror=return-type
        -Wno-unused-parameter
        -fPIE
        -fPIC
        -fstack-protector-strong
    )
    if(IS_X86_64)
        list(APPEND BASE_CXX_C_FLAGS -maes -fstack-clash-protection -fcf-protection=full)
    endif()

    if(BETTER_DEBUG)
        message(STATUS "BETTER_DEBUG enabled (-O0)")
        list(APPEND BASE_CXX_C_FLAGS -O0)
    else()
        list(APPEND BASE_CXX_C_FLAGS -O2)
        add_compile_definitions(_FORTIFY_SOURCE=2)
    endif()

    add_compile_options(${BASE_CXX_C_FLAGS})

    if(NOT APPLE)
        add_link_options(-pie -Wl,-z,now -Wl,-z,relro -Wl,-z,noexecstack)
    endif()

    if(SANITIZE)
        message(STATUS "Sanitizer enabled: ${SANITIZE}")
        add_compile_options(-fno-omit-frame-pointer -fsanitize=${SANITIZE})
        add_link_options(-fno-omit-frame-pointer -fsanitize=${SANITIZE})
        if("${SANITIZE}" STREQUAL "fuzzer,address,undefined")
            add_compile_definitions(FUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION=1)
        endif()
    endif()
endif()

# Boost resolution before building targets
set(Boost_USE_STATIC_LIBS ON)
set(Boost_USE_MULTITHREADED OFF)
add_compile_definitions(
    BOOST_BIND_NO_PLACEHOLDERS=1
    BOOST_CONFIG_SUPPRESS_OUTDATED_MESSAGE=1
    BOOST_ERROR_CODE_HEADER_ONLY=1
    BOOST_SYSTEM_NO_DEPRECATED=1
    BOOST_DATE_TIME_NO_LIB=1
    BOOST_SYSTEM_NO_LIB=1
    BOOST_REGEX_NO_LIB=1
)

find_package(Boost 1.65 QUIET)
if(Boost_FOUND)
    message(STATUS "Boost found: ${Boost_INCLUDE_DIRS}")
else()
    if(NOT EXISTS "${PARENT_DIR}/boost/boost/version.hpp")
        message(FATAL_ERROR "Boost not found via CMake and missing in ${PARENT_DIR}/boost")
    endif()
    set(Boost_INCLUDE_DIRS "${PARENT_DIR}/boost")
    message(STATUS "Using local Boost headers: ${Boost_INCLUDE_DIRS}")
endif()

# OpenSSL resolution
if(EXISTS "${OPENSSL_ROOT}/include")
    message(STATUS "Using OpenSSL from ${OPENSSL_ROOT}")
    set(OPENSSL_INC_DIR "${OPENSSL_ROOT}/include")
    set(OPENSSL_LIB_DIR "${OPENSSL_ROOT}")
else()
    find_package(OpenSSL REQUIRED)
    set(OPENSSL_INC_DIR ${OPENSSL_INCLUDE_DIR})
    set(OPENSSL_LIB_DIR "")
endif()

include_directories(
    src
    vendor
    vendor/hidapi
    ${Boost_INCLUDE_DIRS}
    ${OPENSSL_INC_DIR}
)

if(OPENSSL_LIB_DIR)
    link_directories(${OPENSSL_LIB_DIR})
endif()

set(SRC_NO_WARNINGS vendor/sqlite/sqlite3.c)
set(SRC_DB
    src/platform/DBsqlite3.cpp
    src/platform/DBsqlite3.hpp
    src/platform/DBmemory.cpp
    src/platform/DBmemory.hpp
)

if(USE_SQLITE)
    message(STATUS "Database backend: SQLite 3")
    add_compile_definitions(platform_USE_SQLITE=1)
else()
    message(STATUS "Database backend: LMDB")
    set(LMDB_DIR "${PARENT_DIR}/lmdb/libraries/liblmdb")
    if(NOT EXISTS "${LMDB_DIR}/mdb.c")
        message(FATAL_ERROR "${LMDB_DIR}/mdb.c not found. Clone LMDB into ${PARENT_DIR}/lmdb/")
    endif()
    include_directories(${LMDB_DIR})
    list(APPEND SRC_NO_WARNINGS "${LMDB_DIR}/mdb.c" "${LMDB_DIR}/midl.c")
    list(APPEND SRC_DB src/platform/DBlmdb.cpp src/platform/DBlmdb.hpp)
endif()

add_compile_definitions(platform_USE_SSL=1)

file(GLOB SRC_CRYPTO CONFIGURE_DEPENDS
    src/crypto/*.cpp src/crypto/*.hpp
    src/crypto/*.c src/crypto/*.h
    src/crypto/bernstein/*.h src/crypto/bernstein/chacha8.c
    src/crypto/bernstein/crypto-ops.c
    src/crypto/blake/*.h src/crypto/blake/*.c
    src/crypto/groestl/*.h src/crypto/groestl/*.c
    src/crypto/jh/*.h src/crypto/jh/*.c
    src/crypto/keccak/*.c
    src/crypto/oaes/*.h src/crypto/oaes/*.c
    src/crypto/skein/*.h src/crypto/skein/*.c
)

if(CRYPTO128)
    message(STATUS "Experimental 128-bit crypto enabled")
    add_compile_definitions(crypto_CRYPTO128=1)
    list(APPEND SRC_CRYPTO src/crypto/bernstein/crypto-ops-data_51.c src/crypto/bernstein/fe_51.c)
else()
    list(APPEND SRC_CRYPTO src/crypto/bernstein/crypto-ops-data_25_5.c src/crypto/bernstein/fe_25_5.c)
endif()

file(GLOB SRC_COMMON CONFIGURE_DEPENDS src/common/*.cpp src/common/*.hpp)
file(GLOB SRC_SERIA CONFIGURE_DEPENDS src/seria/*.cpp src/seria/*.hpp)
file(GLOB SRC_LOGGING CONFIGURE_DEPENDS src/logging/*.cpp src/logging/*.hpp)
file(GLOB SRC_P2P CONFIGURE_DEPENDS src/p2p/*.cpp src/p2p/*.hpp)
file(GLOB SRC_CORE CONFIGURE_DEPENDS
    src/Core/*.cpp src/Core/*.hpp
    src/Core/hardware/*.cpp src/Core/hardware/*.hpp
    src/Core/hardware/trezor/*.cpp src/Core/hardware/trezor/*.hpp
    src/CryptoNote.hpp src/CryptoNote.cpp
    src/rpc_api.hpp src/rpc_api.cpp
    vendor/hmac/*.h vendor/hmac/*.c
)
file(GLOB SRC_HTTP CONFIGURE_DEPENDS src/http/*.cpp src/http/*.hpp)

set(SRC_PLATFORM
    src/platform/ExclusiveLock.cpp src/platform/ExclusiveLock.hpp
    src/platform/Files.cpp src/platform/Files.hpp
    src/platform/Ledger.cpp src/platform/Ledger.hpp
    src/platform/Time.cpp src/platform/Time.hpp
    src/platform/Network.cpp src/platform/Network.hpp
    src/platform/PathTools.cpp src/platform/PathTools.hpp
    src/platform/PreventSleep.cpp src/platform/PreventSleep.hpp
    src/platform/Windows.hpp src/platform/DB.hpp
)
if(APPLE)
    list(APPEND SRC_PLATFORM src/platform/PathTools.mm)
endif()

if(WIN32)
    set(HID_LIBRARY setupapi.lib)
    list(APPEND SRC_NO_WARNINGS vendor/hidapi/windows/hid.c)
elseif(APPLE)
    list(APPEND SRC_NO_WARNINGS vendor/hidapi/mac/hid.c)
else()
    list(APPEND SRC_NO_WARNINGS vendor/hidapi/linux/hid.c)
    set(HID_LIBRARY udev)
endif()

if(WIN32)
    set_source_files_properties(${SRC_CRYPTO} ${SRC_DB} ${SRC_COMMON} ${SRC_SERIA} PROPERTIES COMPILE_FLAGS "/Ot")
    set_source_files_properties(${SRC_NO_WARNINGS} PROPERTIES COMPILE_FLAGS "/Ot /w")
else()
    set_source_files_properties(${SRC_CRYPTO} ${SRC_DB} ${SRC_COMMON} ${SRC_SERIA} PROPERTIES COMPILE_FLAGS "-O3")
    set_source_files_properties(${SRC_NO_WARNINGS} PROPERTIES COMPILE_FLAGS "-O3 -w")
endif()

set(SOURCE_FILES
    ${SRC_DB}
    ${SRC_NO_WARNINGS}
    ${SRC_COMMON}
    ${SRC_HTTP}
    ${SRC_CORE}
    ${SRC_SERIA}
    ${SRC_LOGGING}
    ${SRC_PLATFORM}
    ${SRC_P2P}
    src/CryptoNote.hpp
    src/CryptoNoteConfig.hpp
    src/rpc_api.hpp
    src/version.hpp
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/libs")

add_library(shadownote-crypto STATIC ${SRC_CRYPTO})
add_library(shadownote-core STATIC ${SOURCE_FILES})
target_link_libraries(shadownote-core PUBLIC shadownote-crypto ${HID_LIBRARY})

if(APPLE)
    target_link_libraries(shadownote-core PUBLIC "-framework Foundation")
elseif(NOT WIN32)
    target_link_libraries(shadownote-core PUBLIC ssl crypto dl pthread)
endif()

if(NOT "${SANITIZE}" STREQUAL "fuzzer,address,undefined")
    if(WIN32)
        add_executable(walletd src/main_walletd.cpp src/bytecoin.rc)
        add_executable(${CRYPTONOTE_NAME}d src/main_bytecoind.cpp src/bytecoin.rc)
    else()
        add_executable(walletd src/main_walletd.cpp)
        add_executable(${CRYPTONOTE_NAME}d src/main_bytecoind.cpp)
    endif()

    add_executable(minerd src/main_miner.cpp)
    add_executable(tests
        src/main_tests.cpp tests/io.hpp tests/Random.hpp
        tests/blockchain/test_blockchain.cpp tests/blockchain/test_blockchain.hpp
        tests/crypto/test_crypto.cpp tests/crypto/test_crypto.hpp
        tests/hash/test_hash.cpp tests/hash/test_hash.hpp
        tests/json/test_json.cpp tests/json/test_json.hpp
        tests/wallet_state/test_wallet_state.cpp tests/wallet_state/test_wallet_state.hpp
        tests/wallet_file/test_wallet_file.cpp tests/wallet_file/test_wallet_file.hpp
        tests/crypto/benchmarks.cpp tests/crypto/benchmarks.hpp
    )

    foreach(target_name walletd ${CRYPTONOTE_NAME}d minerd tests)
        if(NOT WIN32 AND NOT APPLE)
            target_link_libraries(${target_name} PRIVATE -Wl,--start-group shadownote-core shadownote-crypto -Wl,--end-group)
        else()
            target_link_libraries(${target_name} PRIVATE shadownote-core shadownote-crypto)
        endif()
    endforeach()

    target_link_libraries(walletd PRIVATE ${HID_LIBRARY})

    if(APPLE)
        target_link_libraries(walletd PRIVATE "-framework IOKit")
        target_link_libraries(${CRYPTONOTE_NAME}d PRIVATE "-framework IOKit")
    endif()
endif()
