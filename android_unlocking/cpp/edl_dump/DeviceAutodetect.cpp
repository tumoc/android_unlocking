/*
 * edl_dump/DeviceAutodetect.cpp
 * Reconstructed C++17 — Original compilation unit:
 *   c:\Build\Temporary\ExpressRelease2601\qme\src\edl_dump\DeviceAutodetect.cpp
 * Source carved unit: ../src/12_edl_dump_qualcomm.c (VA 0x1400ecd60..0x1400eebb0)
 *
 * Isolates `<windows.h>` cleanly with `WIN32_LEAN_AND_MEAN` and `NOMINMAX` and uses
 * registry `HKLM\HARDWARE\DEVICEMAP\SERIALCOMM` + `HKLM\SYSTEM\CurrentControlSet\Enum\USB\VID_05C6&PID_*`
 * (zero static link dependency on `SetupAPI.lib`!).
 *
 * VA Accountability Ledger (100% of carved VAs in DeviceAutodetect.cpp range):
 *   - 0x1400ecd60 (FUN_1400ecd60): autodetect::enumerateEdlPorts / enumerateEdlPortNames
 *   - 0x1400ed6c0..0x1400eebb0 (FUN_1400ed6c0, FUN_1400ed750, FUN_1400ed880, FUN_1400eda60,
 *     FUN_1400edb90, FUN_1400edd60, FUN_1400edeb0, FUN_1400edef0, FUN_1400edf10,
 *     FUN_1400ee000, FUN_1400ee100, FUN_1400ee1c0, FUN_1400ee250, FUN_1400ee280,
 *     FUN_1400ee2e0, FUN_1400ee440, FUN_1400ee5d0, FUN_1400ee6e0, FUN_1400ee880,
 *     FUN_1400ee8b0, FUN_1400ee8e0, FUN_1400ee910, FUN_1400ee970, FUN_1400eeb30,
 *     FUN_1400eebb0): Folded MSVC STL `std::vector<std::wstring>`, `std::vector<uint8_t>`,
 *     and `std::wstring` resize/reallocate/copy/destroy helpers into clean C++17 RAII.
 */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "qunlocking/qt_ghidra_compat.h"
#include "qunlocking/edl/edl_protocol.h"

#include <windows.h>
#include <algorithm>
#include <cwctype>
#include <map>
#include <string>
#include <vector>

namespace autodetect {

namespace {

struct GuardedRegKey {
    HKEY hKey = nullptr;
    ~GuardedRegKey() {
        if (hKey) {
            RegCloseKey(hKey);
        }
    }
};

std::wstring toUpperWide(const std::wstring &s) {
    std::wstring upper = s;
    for (wchar_t &ch : upper) {
        ch = static_cast<wchar_t>(std::towupper(static_cast<wint_t>(ch)));
    }
    return upper;
}

/* Optional enrichment scan of HKLM\SYSTEM\CurrentControlSet\Enum\USB for Qualcomm
 * VID_05C6 & PID_9008 / PID_9006 Device Parameters\PortName (no SetupAPI.lib needed). */
void collectQualcommUsbVidPidMap(std::map<std::wstring, uint16_t> &outPortToPid) {
    static const struct {
        const wchar_t *subKey;
        uint16_t       pid;
    } kQualcommUsbKeys[] = {
        { L"SYSTEM\\CurrentControlSet\\Enum\\USB\\VID_05C6&PID_9008", 0x9008 },
        { L"SYSTEM\\CurrentControlSet\\Enum\\USB\\VID_05C6&PID_9006", 0x9006 },
        { L"SYSTEM\\CurrentControlSet\\Enum\\USB\\VID_05C6&PID_900E", 0x900E },
    };

    for (const auto &entry : kQualcommUsbKeys) {
        GuardedRegKey usbKey;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, entry.subKey, 0, KEY_READ, &usbKey.hKey) != ERROR_SUCCESS) {
            continue;
        }
        DWORD subKeyCount = 0;
        DWORD maxSubKeyLen = 0;
        if (RegQueryInfoKeyW(usbKey.hKey, nullptr, nullptr, nullptr,
                             &subKeyCount, &maxSubKeyLen, nullptr,
                             nullptr, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) {
            continue;
        }
        std::wstring instanceName(static_cast<size_t>(maxSubKeyLen + 2), L'\0');
        for (DWORD idx = 0; idx < subKeyCount; ++idx) {
            DWORD nameLen = maxSubKeyLen + 1;
            if (RegEnumKeyExW(usbKey.hKey, idx, &instanceName[0], &nameLen,
                              nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) {
                continue;
            }
            std::wstring devParamPath = std::wstring(entry.subKey) + L"\\" +
                                        instanceName.substr(0, nameLen) + L"\\Device Parameters";
            GuardedRegKey devParamKey;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, devParamPath.c_str(), 0, KEY_READ, &devParamKey.hKey) != ERROR_SUCCESS) {
                continue;
            }
            wchar_t portBuf[64] = {};
            DWORD portBytes = sizeof(portBuf) - sizeof(wchar_t);
            DWORD valueType = 0;
            if (RegQueryValueExW(devParamKey.hKey, L"PortName", nullptr, &valueType,
                                 reinterpret_cast<LPBYTE>(portBuf), &portBytes) == ERROR_SUCCESS &&
                (valueType == REG_SZ || valueType == REG_EXPAND_SZ)) {
                std::wstring portStr = toUpperWide(std::wstring(portBuf));
                if (!portStr.empty()) {
                    outPortToPid[portStr] = entry.pid;
                }
            }
        }
    }
}

} // namespace

/* [VA: 0x1400ecd60 | MOBILeditForensic.exe.c:77040 | FUN_1400ecd60]
 * Reconstructed: autodetect::enumerateEdlPorts
 * Original unit: DeviceAutodetect.cpp (QMessageLogger lines 0x0e, 0x16, 0x36)
 *
 * Exact binary algorithm:
 *   1. Opens `HKLM\HARDWARE\DEVICEMAP\SERIALCOMM` with access `0x20219` (`KEY_READ | KEY_WOW64_32KEY`).
 *   2. Queries `RegQueryInfoKeyW` for `cValues`, `cbMaxValueNameLen`, `cbMaxValueLen`.
 *   3. Loops `RegEnumValueW` (doubling buffers on `ERROR_MORE_DATA == 0xEA`).
 *   4. Uppercases value name and checks prefix `\DEVICE\QCUSB_` (14 chars, `0xd < len`)
 *      or matching `VID_05C6` PID `9008`/`9006` from USB Enum.
 *   5. Appends decoded COM port `std::wstring` (e.g., `L"COM5"`).
 */
bool enumerateEdlPorts(std::vector<SQualcommPortInfo> &outPorts) {
    outPorts.clear();

    GuardedRegKey serialCommKey;
    LSTATUS status = RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                                   L"HARDWARE\\DEVICEMAP\\SERIALCOMM",
                                   0,
                                   KEY_READ | KEY_WOW64_32KEY, /* 0x20219 in FUN_1400ecd60 */
                                   &serialCommKey.hKey);
    if (status != ERROR_SUCCESS) {
        /* Fallback without WOW64_32KEY flag if needed */
        status = RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                               L"HARDWARE\\DEVICEMAP\\SERIALCOMM",
                               0,
                               KEY_READ,
                               &serialCommKey.hKey);
    }
    if (status != ERROR_SUCCESS) {
        qCritical() << "Failed to get win reg key: " << static_cast<int32_t>(status); // DeviceAutodetect.cpp:14
        return false;
    }

    DWORD valueCount      = 0;
    DWORD maxValueNameLen = 0;
    DWORD maxValueDataLen = 0;
    status = RegQueryInfoKeyW(serialCommKey.hKey,
                              nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
                              &valueCount,
                              &maxValueNameLen,
                              &maxValueDataLen,
                              nullptr, nullptr);
    if (status != ERROR_SUCCESS) {
        qCritical() << "Failed to get win reg subkey count: " << static_cast<int32_t>(status); // DeviceAutodetect.cpp:22
        return false;
    }

    std::map<std::wstring, uint16_t> usbVidPidMap;
    collectQualcommUsbVidPidMap(usbVidPidMap);

    maxValueNameLen += 1;
    maxValueDataLen += 2;

    std::wstring valueNameBuf;
    std::vector<uint8_t> dataBuf;

    for (DWORD i = 0; i < valueCount; ++i) {
        DWORD curNameLen = maxValueNameLen;
        DWORD curDataLen = maxValueDataLen;
        DWORD regType    = 0;
        valueNameBuf.assign(static_cast<size_t>(curNameLen), L'\0');
        dataBuf.assign(static_cast<size_t>(curDataLen), 0);

        while (true) {
            status = RegEnumValueW(serialCommKey.hKey,
                                   i,
                                   &valueNameBuf[0],
                                   &curNameLen,
                                   nullptr,
                                   &regType,
                                   dataBuf.data(),
                                   &curDataLen);
            if (status != ERROR_MORE_DATA) { /* 0xEA */
                break;
            }
            curNameLen *= 2;
            curDataLen *= 2;
            valueNameBuf.assign(static_cast<size_t>(curNameLen), L'\0');
            dataBuf.assign(static_cast<size_t>(curDataLen), 0);
        }

        if (status != ERROR_SUCCESS) {
            qCritical() << "Failed to get win reg key data: " << static_cast<int32_t>(status); // DeviceAutodetect.cpp:54
            return false;
        }

        valueNameBuf.resize(static_cast<size_t>(curNameLen));
        const std::wstring upperDevName = toUpperWide(valueNameBuf);

        std::wstring comPortName;
        if (regType == REG_SZ || regType == REG_EXPAND_SZ) {
            size_t wcharCount = curDataLen / sizeof(wchar_t);
            const auto *wptr = reinterpret_cast<const wchar_t *>(dataBuf.data());
            while (wcharCount > 0 && wptr[wcharCount - 1] == L'\0') {
                --wcharCount;
            }
            comPortName.assign(wptr, wcharCount);
        } else if (curDataLen > 0) {
            /* Binary `FUN_14036e1a0(local_68, 5, lpData, len)` fallback when ANSI bytes stored */
            size_t byteLen = (curDataLen > 1 && dataBuf[curDataLen - 1] == 0) ? (curDataLen - 1) : curDataLen;
            int wlen = MultiByteToWideChar(CP_ACP, 0,
                                           reinterpret_cast<const char *>(dataBuf.data()),
                                           static_cast<int>(byteLen), nullptr, 0);
            if (wlen > 0) {
                comPortName.assign(static_cast<size_t>(wlen), L'\0');
                MultiByteToWideChar(CP_ACP, 0,
                                    reinterpret_cast<const char *>(dataBuf.data()),
                                    static_cast<int>(byteLen), &comPortName[0], wlen);
            }
        }

        if (comPortName.empty()) {
            continue;
        }

        /* Primary match from `FUN_1400ecd60`: `\DEVICE\QCUSB_` (14 chars) */
        static constexpr wchar_t kQcusbPrefix[] = L"\\DEVICE\\QCUSB_";
        const bool isQcUsbDevice = (upperDevName.size() >= 14 &&
                                    upperDevName.compare(0, 14, kQcusbPrefix) == 0);
        const auto pidIt = usbVidPidMap.find(toUpperWide(comPortName));
        const bool isQualcommVidPid = (pidIt != usbVidPidMap.end());

        if (isQcUsbDevice || isQualcommVidPid) {
            SQualcommPortInfo info;
            info.portName       = comPortName;
            info.registryDevice = valueNameBuf;
            info.vid            = 0x05C6;
            info.pid            = isQualcommVidPid ? pidIt->second : 0x9008;
            outPorts.push_back(std::move(info));
        }
    }

    return true;
}

bool enumerateEdlPortNames(std::vector<std::wstring> &outPortNames) {
    outPortNames.clear();
    std::vector<SQualcommPortInfo> infos;
    if (!enumerateEdlPorts(infos)) {
        return false;
    }
    outPortNames.reserve(infos.size());
    for (auto &info : infos) {
        outPortNames.push_back(std::move(info.portName));
    }
    return true;
}

} // namespace autodetect
