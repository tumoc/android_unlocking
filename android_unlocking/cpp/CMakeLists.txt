cmake_minimum_required(VERSION 3.20)
project(qunlocking_reconstruction LANGUAGES CXX)

# Must target 64-bit ABI (MsvcStdString 32-byte layout & +0x08/+0x20 vftable/field offsets)
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "qunlocking_reconstruction requires a 64-bit (x64) target toolchain.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(QUNLOCKING_SOURCES
    # 01: CryptoEngine & Platform SoC Bridge
    CryptoEngine.cpp
    AndroidDecryptPlatform.cpp
    # 02: REE-TEE Orchestrator & Operations
    AndroidDecrypt.cpp
    AndroidDecryptRee.cpp
    AndroidDecryptOperations.cpp
    # 03: Huawei Kirin TrustedCore TEE
    AndroidDecryptTrustedCoreTee.cpp
    # 04: Samsung Teegris, Trustonic Kinibi, MDFPP & Trustlets
    AndroidDecryptKinibiTee.cpp
    AndroidDecryptTeegrisTee.cpp
    AndroidDecryptMdfppKeymaster.cpp
    AndroidDecryptTrustonicTrustlets.cpp
    # 05: MediaTek / Tencent Soter, TrustKernel T6, Unisoc TrustOS
    AndroidDecryptSoterTee.cpp
    AndroidDecryptT6Tee.cpp
    AndroidDecryptUnisocTrustOsTee.cpp
    # 06: Trustlet Base, Fuchsia/OP-TEE, AVB vbmeta, Google Trusty, RPMB
    AndroidDecryptTrustlet.cpp
    AndroidDecryptFuchsiaTee.cpp
    AndroidDecryptAvb.cpp
    AndroidDecryptTrustyKeymaster.cpp
    AndroidDecryptOpTeeRpmb.cpp
    # 07: Full-Disk Encryption (FDE), Block Decryptors & PhysicalEncryptionInfo
    CFullDisk.cpp
    BlockDecryptor.cpp
    PhysicalEncryptionInfo.cpp
    # 08: File-Based Encryption (FBE) Synthetic Password & Android Keystore
    CFileBased.cpp
    AndroidKeystore.cpp
    # 09: Linux fscrypt 8-Variant Contexts
    CryptContext.cpp
    # 10: Physical Password Cracker (Modes 2..9 OpenCL & CPU)
    PhysicalCracker.cpp
    # 11: Logical Backups & Live-ADB Crackers
    AndroidBackupCracker.cpp
    CAndroidDeviceCracker.cpp
    MiuiAppLockCracker.cpp
    CSmartSwitchBackupCracker.cpp
)

add_library(qunlocking_objs OBJECT ${QUNLOCKING_SOURCES})

target_include_directories(qunlocking_objs PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/.."
)

if(MSVC)
    target_compile_options(qunlocking_objs PRIVATE
        /utf-8
        /EHsc
        /W3
        /wd4100 # unreferenced formal parameter (faithful Ghidra signatures)
        /wd4101 # unreferenced local variable (Ghidra stack slots)
        /wd4189 # local variable initialized but not referenced
        /wd4244 # integer narrowing conversions faithful to decompiled C
        /wd4267 # size_t to int conversions
        /FIqunlocking/qt_ghidra_compat.h
    )
    target_compile_definitions(qunlocking_objs PRIVATE
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
endif()

# Static ABI & memory layout verification unit (static_asserts on sizeof & offsetof)
add_library(qunlocking_abi_check OBJECT
    tests/abi_layout_check.cpp
)
target_include_directories(qunlocking_abi_check PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/.."
)
if(MSVC)
    target_compile_options(qunlocking_abi_check PRIVATE
        /utf-8
        /EHsc
        /W4
    )
    target_compile_definitions(qunlocking_abi_check PRIVATE
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
endif()

# ============================================================================
# Phase 2: Linkable Static Library `qunlocking.lib` + Self-Contained Runtime
# ============================================================================
option(QUNLOCKING_USE_BUNDLED_RUNTIME
    "Bundle Windows CNG (bcrypt) + minimal Qt5/ext runtime into qunlocking.lib" ON)

set(QUNLOCKING_RUNTIME_SOURCES)
if(QUNLOCKING_USE_BUNDLED_RUNTIME)
    list(APPEND QUNLOCKING_RUNTIME_SOURCES
        runtime/openssl_cng_compat.cpp
        runtime/qt_minimal_runtime.cpp
        runtime/ext_symbols_runtime.cpp
    )
endif()

add_library(qunlocking STATIC
    $<TARGET_OBJECTS:qunlocking_objs>
    ${QUNLOCKING_RUNTIME_SOURCES}
)

target_include_directories(qunlocking PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/.."
)

if(MSVC)
    target_compile_options(qunlocking PRIVATE
        /utf-8
        /EHsc
        /W3
        /wd4100
        /wd4244
        /wd4267
    )
    target_compile_definitions(qunlocking PRIVATE
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
        WIN32_LEAN_AND_MEAN
    )
    if(QUNLOCKING_USE_BUNDLED_RUNTIME)
        target_link_libraries(qunlocking PUBLIC
            bcrypt
            winsqlite3
        )
    endif()
endif()

# ============================================================================
# Phase 3: CTest Verification Suite (`qunlocking_tests`)
# ============================================================================
option(QUNLOCKING_BUILD_TESTS "Build CTest verification suite qunlocking_tests" ON)

if(QUNLOCKING_BUILD_TESTS AND QUNLOCKING_USE_BUNDLED_RUNTIME)
    enable_testing()

    add_executable(qunlocking_tests
        tests/qunlocking_tests.cpp
        $<TARGET_OBJECTS:qunlocking_abi_check>
    )

    target_link_libraries(qunlocking_tests PRIVATE qunlocking)

    if(MSVC)
        target_compile_options(qunlocking_tests PRIVATE
            /utf-8
            /EHsc
            /W3
        )
        target_compile_definitions(qunlocking_tests PRIVATE
            _CRT_SECURE_NO_WARNINGS
            NOMINMAX
            WIN32_LEAN_AND_MEAN
        )
        # Force full-archive link verification across all 29 reconstructed .obj units
        target_link_options(qunlocking_tests PRIVATE
            "/WHOLEARCHIVE:$<TARGET_FILE:qunlocking>"
        )
    endif()

    foreach(SUITE_NAME IN ITEMS
        abi_and_runtime
        module01_platform
        module03_hikm
        module06_avb_rpmb
        module07_fde_footer
        module07_block_crypt
        module09_fscrypt_xts
        module09_huawei_fbe2
    )
        add_test(
            NAME "qunlocking.${SUITE_NAME}"
            COMMAND qunlocking_tests "${SUITE_NAME}"
        )
    endforeach()

    # =========================================================================
    # Phase 1 (device harness): manifest-driven dispatch plan builder.
    # Reads tests/device_manifest.json (generated by tools/gen_device_manifest.ps1
    # from Danh_Sach_Thiet_Bi_Va_Chip_Mo_Khoa.xlsx) and resolves a per-device
    # unlock plan: SoC row -> EAndroidTeeType -> TEE class -> modules m02..m11.
    # Regenerate the manifest with:  powershell -File tools/gen_device_manifest.ps1
    # =========================================================================
    add_executable(qunlocking_device_tests
        tests/device_harness.cpp
    )

    target_link_libraries(qunlocking_device_tests PRIVATE qunlocking)

    if(MSVC)
        target_compile_options(qunlocking_device_tests PRIVATE
            /utf-8
            /EHsc
            /W3
        )
    endif()
    target_compile_definitions(qunlocking_device_tests PRIVATE
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
        WIN32_LEAN_AND_MEAN
        QUNLOCKING_DEVICE_MANIFEST="${CMAKE_CURRENT_SOURCE_DIR}/tests/device_manifest.json"
    )

    add_test(
        NAME "qunlocking.device_harness"
        COMMAND qunlocking_device_tests
    )
endif()
