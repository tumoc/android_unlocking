cmake_minimum_required(VERSION 3.20)
project(qunlocking_reconstruction LANGUAGES CXX)

# Must target 64-bit ABI (MsvcStdString 32-byte layout & +0x08/+0x20 vftable/field offsets)
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "qunlocking_reconstruction requires a 64-bit (x64) target toolchain.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# End-to-End Subsystem Feature Gates (Modules 12..17, all ON by default)
option(QUNLOCKING_ENABLE_ACQUISITION
    "Enable Qualcomm EDL, Kirin Bootloader/KeyMgr, MTK/Unisoc/Exynos & Live Agent units (Modules 12..15)" ON)
option(QUNLOCKING_ENABLE_SCHEDULER
    "Enable password scheduler, PIN/Pattern/Dictionary/Smart generators & OpenCL GPU runner (Module 16)" ON)
option(QUNLOCKING_ENABLE_FILESYSTEM
    "Enable Ext4/TSK, F2FS & PhysicalImageSource post-unlock filesystem mount & decryption (Module 17)" ON)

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

if(QUNLOCKING_ENABLE_ACQUISITION)
    list(APPEND QUNLOCKING_SOURCES
        # 12: Qualcomm EDL 9008 Partition Dump Stack (Sahara, Firehose XML, Streaming DLOAD, HDLC)
        edl_dump/edl.cpp
        edl_dump/DeviceAutodetect.cpp
        edl_dump/SerialPortImpl.cpp
        edl_dump/Protocol.cpp
        edl_dump/SaharaProtocol.cpp
        edl_dump/FirehoseProtocol.cpp
        edl_dump/StreamingDloadProtocol.cpp
        edl_dump/HdlcSerialProtocol.cpp
        edl_dump/HdlcEncoder.cpp
        # 13: DeviceCryptoEngine, HardwareKeyManager & Huawei HiSilicon Kirin Bootloader/CryptoCell Stack
        DeviceCryptoEngine.cpp
        KirinCryptoEngine.cpp
        KirinHack.cpp
        KirinFastbootHack.cpp
        KirinXmodem.cpp
        KirinSource.cpp
        HardwareKeyManager.cpp
        # 14: UnlockingPackage SQLite & MediaTek / Unisoc / Exynos / EDL Acquisition Sources
        UnlockingPackage.cpp
        MtkCryptoEngine.cpp
        MTKSource.cpp
        mtk/MtkTransport.cpp
        mtk/MtkBromConfig.cpp
        mtk/MtkConfig.cpp
        mtk/MtkStorage.cpp
        mtk/MtkDaConfig.cpp
        mtk/MtkSla.cpp
        mtk/MtkPreloader.cpp
        mtk/MtkXflashProtocol.cpp
        mtk/MtkXmlFlashProtocol.cpp
        mtk/MtkLegacyDaProtocol.cpp
        mtk/MtkDaLoader.cpp
        mtk/MtkClient.cpp
        mtk/MtkDaHandler.cpp
        mtk/MtkExpTools.cpp
        mtk/MtkHwCrypto.cpp
        mtk/MtkExploitHandler.cpp
        mtk/MtkExploits.cpp
        mtk/MtkPlTools.cpp
        mtk/SurgicalUserdata.cpp
        SpreadtrumCryptoEngine.cpp
        SpreadtrumSource.cpp
        SpreadtrumImporterParser.cpp
        ExynosSource.cpp
        EdlSource.cpp
        # 15: Live Device Binary Agent RPC, CVE AppDataExtractor & Host REE FS/Keystore Loaders
        AndroidDeviceBinaryCommunication.cpp
        AppDataExtractor.cpp
        AndroidDecryptReeLoaders.cpp
    )
endif()

if(QUNLOCKING_ENABLE_SCHEDULER)
    list(APPEND QUNLOCKING_SOURCES
        # 16: Password Scheduler, PIN/Pattern/Dictionary/Smart Generators & OpenCL GPU Runner
        PasswordGenerator.cpp
        DictionaryGenerator.cpp
        GpuPasswordCracker.cpp
        PasswordScheduler.cpp
        qunlocking.cpp
    )
endif()

if(QUNLOCKING_ENABLE_FILESYSTEM)
    list(APPEND QUNLOCKING_SOURCES
        # 17: PhysicalImageSource, Ext4/TSK & F2FS Post-Unlock Filesystem Mount & Decryption
        PhysicalImageSource.cpp
        fs/pi_databuffer.cpp
        fs/EncryptedFilesystem.cpp
        fs/F2fsFilesystem.cpp
        fs/F2fsDirectory.cpp
        fs/F2fsFileInputStream.cpp
        fs/TskImgInfo.cpp
        fs/tsk_physical.cpp
        fs/tsk_directory.cpp
        fs/TskImageInfoInputStream.cpp
    )
endif()

add_library(qunlocking_objs OBJECT ${QUNLOCKING_SOURCES})

target_include_directories(qunlocking_objs PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}"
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
    "${CMAKE_CURRENT_SOURCE_DIR}"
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
    if(QUNLOCKING_ENABLE_ACQUISITION)
        list(APPEND QUNLOCKING_RUNTIME_SOURCES
            runtime/win32_serial_transport.cpp
        )
    endif()
    if(QUNLOCKING_ENABLE_SCHEDULER)
        list(APPEND QUNLOCKING_RUNTIME_SOURCES
            runtime/opencl_dynload.cpp
        )
    endif()
    if(QUNLOCKING_ENABLE_FILESYSTEM)
        list(APPEND QUNLOCKING_RUNTIME_SOURCES
            runtime/tsk_ext4_minimal.cpp
        )
    endif()
endif()

add_library(qunlocking STATIC
    $<TARGET_OBJECTS:qunlocking_objs>
    ${QUNLOCKING_RUNTIME_SOURCES}
)

target_include_directories(qunlocking PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}"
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
            crypt32
            winsqlite3
            setupapi
        )
    endif()
endif()

# ============================================================================
# Standalone SoC Plugin DLLs (`qunlocking_mtk.dll`, `qunlocking_spd.dll`, `qunlocking_exn.dll`)
# ============================================================================
option(QUNLOCKING_BUILD_PLUGINS
    "Build standalone SoC acquisition plugin DLLs (MTK, Spreadtrum, Exynos)" ON)

if(QUNLOCKING_BUILD_PLUGINS AND QUNLOCKING_USE_BUNDLED_RUNTIME AND QUNLOCKING_ENABLE_ACQUISITION)
    foreach(PLUGIN_PAIR IN ITEMS
        "qunlocking_mtk;plugins/mtk_plugin/MtkPlugin.cpp"
        "qunlocking_spd;plugins/spd_plugin/SpdPlugin.cpp"
        "qunlocking_exn;plugins/exn_plugin/ExnPlugin.cpp"
    )
        list(GET PLUGIN_PAIR 0 PLUGIN_TARGET)
        list(GET PLUGIN_PAIR 1 PLUGIN_SRC)
        set(PLUGIN_EXTRA_SRCS)
        if(PLUGIN_TARGET STREQUAL "qunlocking_mtk")
            list(APPEND PLUGIN_EXTRA_SRCS
                mtk/MtkTransport.cpp
                mtk/MtkXflashProtocol.cpp
                mtk/MtkXmlFlashProtocol.cpp
                mtk/MtkLegacyDaProtocol.cpp
                mtk/SurgicalUserdata.cpp
            )
        endif()
        add_library(${PLUGIN_TARGET} SHARED
            ${PLUGIN_SRC}
            ${PLUGIN_EXTRA_SRCS}
            runtime/qt_minimal_runtime.cpp
            runtime/openssl_cng_compat.cpp
        )
        target_include_directories(${PLUGIN_TARGET} PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/include"
            "${CMAKE_CURRENT_SOURCE_DIR}"
            "${CMAKE_CURRENT_SOURCE_DIR}/.."
        )
        set_target_properties(${PLUGIN_TARGET} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
            RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/plugins"
            RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/plugins"
            RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}/plugins"
            LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
        )
        if(MSVC)
            target_compile_options(${PLUGIN_TARGET} PRIVATE
                /utf-8
                /EHsc
                /W3
                /wd4100
                /wd4244
                /wd4267
            )
            target_compile_definitions(${PLUGIN_TARGET} PRIVATE
                _CRT_SECURE_NO_WARNINGS
                NOMINMAX
                WIN32_LEAN_AND_MEAN
                QUNLOCKING_STANDALONE_PLUGIN_DLL
            )
            target_link_libraries(${PLUGIN_TARGET} PRIVATE bcrypt crypt32 setupapi)
        endif()
    endforeach()
endif()

# ============================================================================
# End-to-End CLI Executable (`qunlocking_cli`)
# ============================================================================
option(QUNLOCKING_BUILD_CLI "Build end-to-end qunlocking_cli executable" ON)

if(QUNLOCKING_BUILD_CLI AND QUNLOCKING_USE_BUNDLED_RUNTIME
   AND QUNLOCKING_ENABLE_ACQUISITION
   AND QUNLOCKING_ENABLE_SCHEDULER
   AND QUNLOCKING_ENABLE_FILESYSTEM)
    add_executable(qunlocking_cli
        tools/qunlocking_cli.cpp
    )
    target_link_libraries(qunlocking_cli PRIVATE qunlocking setupapi)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/loaders")
        if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.26")
            set(_QUNLOCKING_COPY_DIR_CMD copy_directory_if_different)
        else()
            set(_QUNLOCKING_COPY_DIR_CMD copy_directory)
        endif()
        add_custom_command(TARGET qunlocking_cli POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E ${_QUNLOCKING_COPY_DIR_CMD}
                "${CMAKE_CURRENT_SOURCE_DIR}/loaders"
                "$<TARGET_FILE_DIR:qunlocking_cli>/loaders"
            COMMENT "Syncing bundled MTK DA/Preloader files to $<TARGET_FILE_DIR:qunlocking_cli>/loaders"
        )
    endif()
    if(MSVC)
        target_compile_options(qunlocking_cli PRIVATE
            /utf-8
            /EHsc
            /W3
        )
        target_compile_definitions(qunlocking_cli PRIVATE
            _CRT_SECURE_NO_WARNINGS
            NOMINMAX
            WIN32_LEAN_AND_MEAN
        )
    endif()
endif()

# ============================================================================
# Phase 3: CTest Verification Suites (`qunlocking_tests`, `qunlocking_device_tests`, `qunlocking_e2e_tests`)
# ============================================================================
option(QUNLOCKING_BUILD_TESTS "Build CTest verification suites" ON)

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
        # Force full-archive link verification across all reconstructed .obj units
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
    # Device harness (Suite #9): manifest-driven dispatch plan builder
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

    # =========================================================================
    # End-to-End Suites #10..#14 (Modules 12..17)
    # =========================================================================
    if(QUNLOCKING_ENABLE_ACQUISITION AND QUNLOCKING_ENABLE_SCHEDULER AND QUNLOCKING_ENABLE_FILESYSTEM)
        add_executable(qunlocking_e2e_tests
            tests/qunlocking_e2e_tests.cpp
        )
        target_link_libraries(qunlocking_e2e_tests PRIVATE qunlocking)
        if(MSVC)
            target_compile_options(qunlocking_e2e_tests PRIVATE
                /utf-8
                /EHsc
                /W3
            )
            target_compile_definitions(qunlocking_e2e_tests PRIVATE
                _CRT_SECURE_NO_WARNINGS
                NOMINMAX
                WIN32_LEAN_AND_MEAN
            )
            target_link_options(qunlocking_e2e_tests PRIVATE
                "/WHOLEARCHIVE:$<TARGET_FILE:qunlocking>"
            )
        endif()

        foreach(E2E_SUITE IN ITEMS
            module12_edl_sahara_firehose
            module13_kirin_hack_and_keymgr
            module14_15_packages_and_live_rpc
            module16_scheduler_and_generators
            module17_f2fs_and_ext4_decrypt
            e2e_fbe_4tier_unlock
            plugin_loader_and_repo
            multi_device_f2fs_and_tee
            mtk_native_and_surgical
            mtk_config
            mtk_storage
            mtk_daconfig
            mtk_preloader
            mtk_daloader
            mtk_exptools
            mtk_exploit_offline
            mtk_client
            mtk_da_handler
            mtk_pltools_hwcrypto
        )
            add_test(
                NAME "qunlocking.${E2E_SUITE}"
                COMMAND qunlocking_e2e_tests "${E2E_SUITE}"
            )
        endforeach()
    endif()
endif()
