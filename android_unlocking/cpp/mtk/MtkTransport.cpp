/*
 * mtk/MtkTransport.cpp
 * Native Windows WinUSB (dynamically loaded `winusb.dll`) + Win32 Serial VCOM
 * transport implementation for MediaTek read-only acquisition.
 */
#include "qunlocking/mtk/mtk_transport.h"

#if defined(_WIN32)
#  include <windows.h>
#  include <setupapi.h>
#endif

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>

namespace qunlocking {
namespace mtk {

bool IMtkUsbTransport::readExact(uint8_t *outBuf, size_t length, uint32_t timeoutMs) {
    if (length == 0) return true;
    if (!outBuf) return false;
    size_t total = 0;
    int emptyRetries = 0;
    while (total < length) {
        const size_t want = (std::min)(length - total, kWinSafeBulkUrbSize);
        const size_t got = read(outBuf + total, want, timeoutMs);
        if (got == 0) {
            clearInHalt();
            if (++emptyRetries >= 3) {
                return false;
            }
#if defined(_WIN32)
            Sleep(15);
#endif
            continue;
        }
        emptyRetries = 0;
        total += got;
    }
    return true;
}

std::vector<uint8_t> IMtkUsbTransport::readBytes(size_t length, uint32_t timeoutMs) {
    std::vector<uint8_t> buf(length);
    if (length == 0) return buf;
    if (!readExact(buf.data(), length, timeoutMs)) {
        buf.clear();
    }
    return buf;
}

#if defined(_WIN32)

namespace {

/* Standard USB Device Interface GUID: {A5DCBF10-6530-11D2-901F-00C04FB951ED} */
static const GUID kGuidDevInterfaceUsbDevice = {
    0xA5DCBF10UL, 0x6530U, 0x11D2U,
    { 0x90U, 0x1FU, 0x00U, 0xC0U, 0x4FU, 0xB9U, 0x51U, 0xEDU }
};

/* Minimal WinUSB ABI definitions so we do not require WDK winusb.h/winusb.lib */
using WINUSB_INTERFACE_HANDLE = PVOID;

#pragma pack(push, 1)
struct USB_INTERFACE_DESCRIPTOR_COMPAT {
    UCHAR bLength;
    UCHAR bDescriptorType;
    UCHAR bInterfaceNumber;
    UCHAR bAlternateSetting;
    UCHAR bNumEndpoints;
    UCHAR bInterfaceClass;
    UCHAR bInterfaceSubClass;
    UCHAR bInterfaceProtocol;
    UCHAR iInterface;
};

struct WINUSB_PIPE_INFORMATION_COMPAT {
    ULONG  PipeType;        /* 0=Control, 1=Isoch, 2=Bulk, 3=Interrupt */
    UCHAR  PipeId;
    USHORT MaximumPacketSize;
    UCHAR  Interval;
};
#pragma pack(pop)

static constexpr ULONG kPipeTransferTimeoutPolicy = 0x03UL;
static constexpr ULONG kAutoClearStallPolicy      = 0x02UL;
static constexpr ULONG kUsbdPipeTypeBulk          = 2UL;

using FnWinUsbInitialize            = BOOL(WINAPI *)(HANDLE, WINUSB_INTERFACE_HANDLE *);
using FnWinUsbFree                  = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE);
using FnWinUsbQueryInterfaceSetting = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE, UCHAR, USB_INTERFACE_DESCRIPTOR_COMPAT *);
using FnWinUsbQueryPipe             = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE, UCHAR, UCHAR, WINUSB_PIPE_INFORMATION_COMPAT *);
using FnWinUsbSetPipePolicy         = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE, UCHAR, ULONG, ULONG, PVOID);
using FnWinUsbReadPipe              = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE, UCHAR, PUCHAR, ULONG, PULONG, LPOVERLAPPED);
using FnWinUsbWritePipe             = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE, UCHAR, PUCHAR, ULONG, PULONG, LPOVERLAPPED);
using FnWinUsbResetPipe             = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE, UCHAR);
using FnWinUsbAbortPipe             = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE, UCHAR);
using FnWinUsbGetAssociatedIf       = BOOL(WINAPI *)(WINUSB_INTERFACE_HANDLE, UCHAR, WINUSB_INTERFACE_HANDLE *);

struct WinUsbApi {
    HMODULE                       dll = nullptr;
    FnWinUsbInitialize            initialize = nullptr;
    FnWinUsbFree                  freeHandle = nullptr;
    FnWinUsbQueryInterfaceSetting queryInterface = nullptr;
    FnWinUsbQueryPipe             queryPipe = nullptr;
    FnWinUsbSetPipePolicy         setPipePolicy = nullptr;
    FnWinUsbReadPipe              readPipe = nullptr;
    FnWinUsbWritePipe             writePipe = nullptr;
    FnWinUsbResetPipe             resetPipe = nullptr;
    FnWinUsbAbortPipe             abortPipe = nullptr;
    FnWinUsbGetAssociatedIf       getAssociatedInterface = nullptr;

    bool load() {
        if (dll) return true;
        dll = LoadLibraryW(L"winusb.dll");
        if (!dll) return false;
        initialize             = reinterpret_cast<FnWinUsbInitialize>(GetProcAddress(dll, "WinUsb_Initialize"));
        freeHandle             = reinterpret_cast<FnWinUsbFree>(GetProcAddress(dll, "WinUsb_Free"));
        queryInterface         = reinterpret_cast<FnWinUsbQueryInterfaceSetting>(GetProcAddress(dll, "WinUsb_QueryInterfaceSettings"));
        queryPipe              = reinterpret_cast<FnWinUsbQueryPipe>(GetProcAddress(dll, "WinUsb_QueryPipe"));
        setPipePolicy          = reinterpret_cast<FnWinUsbSetPipePolicy>(GetProcAddress(dll, "WinUsb_SetPipePolicy"));
        readPipe               = reinterpret_cast<FnWinUsbReadPipe>(GetProcAddress(dll, "WinUsb_ReadPipe"));
        writePipe              = reinterpret_cast<FnWinUsbWritePipe>(GetProcAddress(dll, "WinUsb_WritePipe"));
        resetPipe              = reinterpret_cast<FnWinUsbResetPipe>(GetProcAddress(dll, "WinUsb_ResetPipe"));
        abortPipe              = reinterpret_cast<FnWinUsbAbortPipe>(GetProcAddress(dll, "WinUsb_AbortPipe"));
        getAssociatedInterface = reinterpret_cast<FnWinUsbGetAssociatedIf>(GetProcAddress(dll, "WinUsb_GetAssociatedInterface"));
        return initialize && freeHandle && queryInterface && queryPipe &&
               setPipePolicy && readPipe && writePipe && resetPipe && abortPipe;
    }

    void unload() {
        if (dll) {
            FreeLibrary(dll);
            dll = nullptr;
        }
    }
};

std::string toLowerCopy(const std::string &s) {
    std::string out = s;
    for (char &c : out) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return out;
}

bool parseVidPidFromPath(const std::string &path, uint16_t &vid, uint16_t &pid) {
    const std::string low = toLowerCopy(path);
    const size_t vPos = low.find("vid_");
    const size_t pPos = low.find("pid_");
    if (vPos == std::string::npos || pPos == std::string::npos ||
        vPos + 8 > low.size() || pPos + 8 > low.size()) {
        return false;
    }
    vid = static_cast<uint16_t>(std::strtoul(low.substr(vPos + 4, 4).c_str(), nullptr, 16));
    pid = static_cast<uint16_t>(std::strtoul(low.substr(pPos + 4, 4).c_str(), nullptr, 16));
    return true;
}

bool parseGuidString(const std::string &str, GUID &outGuid) {
    /* Parses "{XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}" */
    unsigned long d1 = 0;
    unsigned int d2 = 0, d3 = 0;
    unsigned int b[8] = {};
    const char *s = str.c_str();
    while (*s == '{' || *s == ' ') ++s;
    if (std::sscanf(s, "%8lx-%4x-%4x-%2x%2x-%2x%2x%2x%2x%2x%2x",
                    &d1, &d2, &d3,
                    &b[0], &b[1], &b[2], &b[3], &b[4], &b[5], &b[6], &b[7]) != 11) {
        return false;
    }
    outGuid.Data1 = d1;
    outGuid.Data2 = static_cast<unsigned short>(d2);
    outGuid.Data3 = static_cast<unsigned short>(d3);
    for (int i = 0; i < 8; ++i) {
        outGuid.Data4[i] = static_cast<unsigned char>(b[i]);
    }
    return true;
}

void collectDevicesForInterfaceGuid(const GUID &ifGuid, std::vector<SMtkUsbDeviceInfo> &devices) {
    HDEVINFO hDevInfo = SetupDiGetClassDevsA(
        &ifGuid,
        nullptr,
        nullptr,
        DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (hDevInfo == INVALID_HANDLE_VALUE) {
        return;
    }

    SP_DEVICE_INTERFACE_DATA ifData = {};
    ifData.cbSize = sizeof(ifData);
    for (DWORD idx = 0;
         SetupDiEnumDeviceInterfaces(hDevInfo, nullptr, &ifGuid, idx, &ifData);
         ++idx) {
        DWORD requiredSize = 0;
        SetupDiGetDeviceInterfaceDetailA(hDevInfo, &ifData, nullptr, 0, &requiredSize, nullptr);
        if (requiredSize == 0) continue;

        std::vector<uint8_t> detailBuf(requiredSize, 0);
        auto *detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_A *>(detailBuf.data());
        detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_A);
        SP_DEVINFO_DATA devInfo = {};
        devInfo.cbSize = sizeof(devInfo);

        if (!SetupDiGetDeviceInterfaceDetailA(hDevInfo, &ifData, detail, requiredSize, nullptr, &devInfo)) {
            continue;
        }
        std::string devPath(detail->DevicePath);
        uint16_t vid = 0, pid = 0;
        if (!parseVidPidFromPath(devPath, vid, pid) || vid != kMtkUsbVid) {
            continue;
        }

        bool duplicate = false;
        for (const auto &existing : devices) {
            if (toLowerCopy(existing.devicePath) == toLowerCopy(devPath)) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) continue;

        SMtkUsbDeviceInfo info;
        info.vid = vid;
        info.pid = pid;
        info.devicePath = devPath;

        char nameBuf[256] = {};
        if (SetupDiGetDeviceRegistryPropertyA(
                hDevInfo, &devInfo, SPDRP_FRIENDLYNAME, nullptr,
                reinterpret_cast<PBYTE>(nameBuf), sizeof(nameBuf) - 1, nullptr) ||
            SetupDiGetDeviceRegistryPropertyA(
                hDevInfo, &devInfo, SPDRP_DEVICEDESC, nullptr,
                reinterpret_cast<PBYTE>(nameBuf), sizeof(nameBuf) - 1, nullptr)) {
            info.friendlyName = nameBuf;
        }
        devices.push_back(std::move(info));
    }

    SetupDiDestroyDeviceInfoList(hDevInfo);
}

} // namespace

std::vector<SMtkUsbDeviceInfo> enumerateMtkWinUsbDevices() {
    std::vector<SMtkUsbDeviceInfo> devices;
    std::vector<GUID> customGuids;

    /* 1. Discover custom WinUSB `DeviceInterfaceGUIDs` registered under each present VID_0E8D node */
    HDEVINFO hAllUsb = SetupDiGetClassDevsA(nullptr, "USB", nullptr, DIGCF_PRESENT | DIGCF_ALLCLASSES);
    if (hAllUsb != INVALID_HANDLE_VALUE) {
        SP_DEVINFO_DATA devInfo = {};
        devInfo.cbSize = sizeof(devInfo);
        for (DWORD idx = 0; SetupDiEnumDeviceInfo(hAllUsb, idx, &devInfo); ++idx) {
            char instId[512] = {};
            if (!SetupDiGetDeviceInstanceIdA(hAllUsb, &devInfo, instId, sizeof(instId) - 1, nullptr)) {
                continue;
            }
            if (toLowerCopy(instId).find("vid_0e8d") == std::string::npos) {
                continue;
            }
            HKEY hKey = SetupDiOpenDevRegKey(hAllUsb, &devInfo, DICS_FLAG_GLOBAL, 0, DIREG_DEV, KEY_READ);
            if (hKey == INVALID_HANDLE_VALUE) continue;

            for (const char *valName : { "DeviceInterfaceGUIDs", "DeviceInterfaceGUID" }) {
                char buf[512] = {};
                DWORD bufSz = sizeof(buf) - 1;
                DWORD regType = 0;
                if (RegQueryValueExA(hKey, valName, nullptr, &regType,
                                     reinterpret_cast<LPBYTE>(buf), &bufSz) == ERROR_SUCCESS && bufSz > 0) {
                    const char *p = buf;
                    while (p < buf + bufSz && *p != '\0') {
                        GUID g = {};
                        if (parseGuidString(p, g)) {
                            customGuids.push_back(g);
                        }
                        if (regType != REG_MULTI_SZ) break;
                        p += std::strlen(p) + 1;
                    }
                }
            }
            RegCloseKey(hKey);
        }
        SetupDiDestroyDeviceInfoList(hAllUsb);
    }

    /* Prioritize custom WinUSB interface GUIDs first (required by WinUsb_Initialize on Windows) */
    for (const auto &g : customGuids) {
        collectDevicesForInterfaceGuid(g, devices);
    }
    /* Fallback to generic USB device interface GUID */
    collectDevicesForInterfaceGuid(kGuidDevInterfaceUsbDevice, devices);
    return devices;
}

struct CMtkWinUsbTransport::Impl {
    WinUsbApi               api;
    HANDLE                  fileHandle = INVALID_HANDLE_VALUE;
    WINUSB_INTERFACE_HANDLE baseIf = nullptr;
    WINUSB_INTERFACE_HANDLE dataIf = nullptr;
    UCHAR                   epIn = 0;
    UCHAR                   epOut = 0;
    uint32_t                currentTimeoutMs = 2000;
};

CMtkWinUsbTransport::CMtkWinUsbTransport() : m_impl(new Impl()) {}

CMtkWinUsbTransport::~CMtkWinUsbTransport() {
    close();
    if (m_impl) {
        m_impl->api.unload();
        delete m_impl;
        m_impl = nullptr;
    }
}

bool CMtkWinUsbTransport::open(const std::string &target) {
    close();
    if (!m_impl->api.load()) {
        m_lastError = "Failed to load winusb.dll";
        return false;
    }

    std::string devPath = target;
    if (devPath.empty() || devPath == "winusb" || devPath == "auto") {
        auto devs = enumerateMtkWinUsbDevices();
        if (devs.empty()) {
            m_lastError = "No MediaTek USB device (VID 0x0E8D) found via WinUSB";
            return false;
        }
        devPath = devs.front().devicePath;
    }

    HANDLE hDev = CreateFileA(
        devPath.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED,
        nullptr);
    if (hDev == INVALID_HANDLE_VALUE) {
        m_lastError = "CreateFileA failed on WinUSB path (err=" + std::to_string(GetLastError()) + "): " + devPath;
        return false;
    }

    WINUSB_INTERFACE_HANDLE hWinUsb = nullptr;
    if (!m_impl->api.initialize(hDev, &hWinUsb)) {
        const DWORD err = GetLastError();
        CloseHandle(hDev);
        m_lastError = "WinUsb_Initialize failed (err=" + std::to_string(err) + ") on " + devPath;
        return false;
    }

    m_impl->fileHandle = hDev;
    m_impl->baseIf = hWinUsb;
    m_impl->dataIf = hWinUsb;

    auto scanBulkEndpoints = [&](WINUSB_INTERFACE_HANDLE ifHandle) -> bool {
        USB_INTERFACE_DESCRIPTOR_COMPAT desc = {};
        if (!m_impl->api.queryInterface(ifHandle, 0, &desc)) {
            return false;
        }
        UCHAR foundIn = 0, foundOut = 0;
        uint32_t maxIn = 512, maxOut = 512;
        for (UCHAR i = 0; i < desc.bNumEndpoints; ++i) {
            WINUSB_PIPE_INFORMATION_COMPAT pipe = {};
            if (!m_impl->api.queryPipe(ifHandle, 0, i, &pipe)) continue;
            if (pipe.PipeType != kUsbdPipeTypeBulk) continue;
            if ((pipe.PipeId & 0x80U) != 0 && foundIn == 0) {
                foundIn = pipe.PipeId;
                if (pipe.MaximumPacketSize > 0) maxIn = pipe.MaximumPacketSize;
            } else if ((pipe.PipeId & 0x80U) == 0 && foundOut == 0) {
                foundOut = pipe.PipeId;
                if (pipe.MaximumPacketSize > 0) maxOut = pipe.MaximumPacketSize;
            }
        }
        if (foundIn != 0 && foundOut != 0) {
            m_impl->dataIf = ifHandle;
            m_impl->epIn = foundIn;
            m_impl->epOut = foundOut;
            m_maxInPacket = maxIn;
            m_maxOutPacket = maxOut;
            return true;
        }
        return false;
    };

    /* CDC-ACM devices expose bulk data endpoints on interface 1 (associated index 0) */
    bool found = scanBulkEndpoints(hWinUsb);
    if (!found && m_impl->api.getAssociatedInterface) {
        for (UCHAR assoc = 0; assoc < 4 && !found; ++assoc) {
            WINUSB_INTERFACE_HANDLE assocIf = nullptr;
            if (m_impl->api.getAssociatedInterface(hWinUsb, assoc, &assocIf) && assocIf) {
                if (scanBulkEndpoints(assocIf)) {
                    found = true;
                } else {
                    m_impl->api.freeHandle(assocIf);
                }
            }
        }
    }

    if (!found) {
        close();
        m_lastError = "No Bulk IN/OUT endpoints found on MediaTek WinUSB interface";
        return false;
    }

    ULONG timeoutVal = 2000;
    UCHAR autoClear = 1;
    m_impl->api.setPipePolicy(m_impl->dataIf, m_impl->epIn, kPipeTransferTimeoutPolicy, sizeof(timeoutVal), &timeoutVal);
    m_impl->api.setPipePolicy(m_impl->dataIf, m_impl->epOut, kPipeTransferTimeoutPolicy, sizeof(timeoutVal), &timeoutVal);
    m_impl->api.setPipePolicy(m_impl->dataIf, m_impl->epIn, kAutoClearStallPolicy, sizeof(autoClear), &autoClear);
    m_impl->api.setPipePolicy(m_impl->dataIf, m_impl->epOut, kAutoClearStallPolicy, sizeof(autoClear), &autoClear);
    m_impl->currentTimeoutMs = timeoutVal;
    return true;
}

void CMtkWinUsbTransport::close() {
    if (!m_impl) return;
    if (m_impl->dataIf && m_impl->dataIf != m_impl->baseIf && m_impl->api.freeHandle) {
        m_impl->api.freeHandle(m_impl->dataIf);
    }
    m_impl->dataIf = nullptr;
    if (m_impl->baseIf && m_impl->api.freeHandle) {
        m_impl->api.freeHandle(m_impl->baseIf);
    }
    m_impl->baseIf = nullptr;
    if (m_impl->fileHandle != INVALID_HANDLE_VALUE) {
        CloseHandle(m_impl->fileHandle);
        m_impl->fileHandle = INVALID_HANDLE_VALUE;
    }
    m_impl->epIn = 0;
    m_impl->epOut = 0;
}

bool CMtkWinUsbTransport::isConnected() const {
    return m_impl && m_impl->dataIf != nullptr && m_impl->epIn != 0 && m_impl->epOut != 0;
}

void CMtkWinUsbTransport::clearInHalt() {
    if (!isConnected()) return;
    m_impl->api.abortPipe(m_impl->dataIf, m_impl->epIn);
    m_impl->api.resetPipe(m_impl->dataIf, m_impl->epIn);
}

bool CMtkWinUsbTransport::write(const uint8_t *data, size_t length) {
    if (!isConnected()) return false;
    if (length == 0) {
        ULONG transferred = 0;
        return m_impl->api.writePipe(m_impl->dataIf, m_impl->epOut, nullptr, 0, &transferred, nullptr) != FALSE;
    }
    size_t pos = 0;
    while (pos < length) {
        const ULONG chunk = static_cast<ULONG>((std::min)(length - pos, static_cast<size_t>(0x4000U)));
        ULONG transferred = 0;
        if (!m_impl->api.writePipe(
                m_impl->dataIf,
                m_impl->epOut,
                const_cast<PUCHAR>(data + pos),
                chunk,
                &transferred,
                nullptr)) {
            m_impl->api.resetPipe(m_impl->dataIf, m_impl->epOut);
            return false;
        }
        if (transferred == 0) return false;
        pos += transferred;
    }
    return true;
}

size_t CMtkWinUsbTransport::read(uint8_t *outBuf, size_t length, uint32_t timeoutMs) {
    if (!isConnected() || !outBuf || length == 0) return 0;
    if (timeoutMs != m_impl->currentTimeoutMs) {
        ULONG tv = timeoutMs;
        m_impl->api.setPipePolicy(m_impl->dataIf, m_impl->epIn, kPipeTransferTimeoutPolicy, sizeof(tv), &tv);
        m_impl->currentTimeoutMs = timeoutMs;
    }
    const ULONG want = static_cast<ULONG>((std::min)(length, kWinSafeBulkUrbSize));
    for (int attempt = 0; attempt < 3; ++attempt) {
        ULONG transferred = 0;
        if (m_impl->api.readPipe(m_impl->dataIf, m_impl->epIn, outBuf, want, &transferred, nullptr)) {
            return static_cast<size_t>(transferred);
        }
        clearInHalt();
        if (attempt + 1 < 3) {
            Sleep(15);
        }
    }
    return 0;
}

/* ============================================================================
 * Win32 Serial VCOM Transport Fallback
 * ============================================================================ */
CMtkSerialTransport::CMtkSerialTransport() = default;

CMtkSerialTransport::~CMtkSerialTransport() {
    close();
}

bool CMtkSerialTransport::open(const std::string &comPort) {
    close();
    if (comPort.empty()) {
        m_lastError = "Empty COM port name";
        return false;
    }
    std::string devPath = comPort;
    if (devPath.rfind("\\\\.\\", 0) != 0) {
        devPath = "\\\\.\\" + devPath;
    }
    HANDLE hSerial = CreateFileA(
        devPath.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,
        nullptr,
        OPEN_EXISTING,
        0,
        nullptr);
    if (hSerial == INVALID_HANDLE_VALUE) {
        m_lastError = "CreateFileA failed on " + devPath;
        return false;
    }

    DCB dcb = {};
    dcb.DCBlength = sizeof(dcb);
    if (GetCommState(hSerial, &dcb)) {
        dcb.BaudRate = CBR_115200;
        dcb.ByteSize = 8;
        dcb.StopBits = ONESTOPBIT;
        dcb.Parity = NOPARITY;
        dcb.fBinary = TRUE;
        dcb.fDtrControl = DTR_CONTROL_ENABLE;
        dcb.fRtsControl = RTS_CONTROL_ENABLE;
        SetCommState(hSerial, &dcb);
    }

    COMMTIMEOUTS timeouts = {};
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 2000;
    timeouts.ReadTotalTimeoutMultiplier = 1;
    timeouts.WriteTotalTimeoutConstant = 2000;
    timeouts.WriteTotalTimeoutMultiplier = 1;
    SetCommTimeouts(hSerial, &timeouts);
    PurgeComm(hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);

    m_handle = hSerial;
    m_portName = comPort;
    return true;
}

void CMtkSerialTransport::close() {
    if (m_handle && m_handle != INVALID_HANDLE_VALUE) {
        CloseHandle(static_cast<HANDLE>(m_handle));
    }
    m_handle = nullptr;
}

bool CMtkSerialTransport::isConnected() const {
    return m_handle != nullptr && m_handle != INVALID_HANDLE_VALUE;
}

void CMtkSerialTransport::clearInHalt() {
    if (!isConnected()) return;
    DWORD errors = 0;
    ClearCommError(static_cast<HANDLE>(m_handle), &errors, nullptr);
}

bool CMtkSerialTransport::write(const uint8_t *data, size_t length) {
    if (!isConnected()) return false;
    if (length == 0) return true;
    size_t pos = 0;
    while (pos < length) {
        const DWORD chunk = static_cast<DWORD>((std::min)(length - pos, static_cast<size_t>(0x4000U)));
        DWORD written = 0;
        if (!WriteFile(static_cast<HANDLE>(m_handle), data + pos, chunk, &written, nullptr) || written == 0) {
            return false;
        }
        pos += written;
    }
    return true;
}

size_t CMtkSerialTransport::read(uint8_t *outBuf, size_t length, uint32_t timeoutMs) {
    if (!isConnected() || !outBuf || length == 0) return 0;
    COMMTIMEOUTS timeouts = {};
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = timeoutMs;
    timeouts.ReadTotalTimeoutMultiplier = 1;
    timeouts.WriteTotalTimeoutConstant = 2000;
    timeouts.WriteTotalTimeoutMultiplier = 1;
    SetCommTimeouts(static_cast<HANDLE>(m_handle), &timeouts);

    const DWORD want = static_cast<DWORD>((std::min)(length, kWinSafeBulkUrbSize));
    DWORD got = 0;
    if (!ReadFile(static_cast<HANDLE>(m_handle), outBuf, want, &got, nullptr)) {
        clearInHalt();
        return 0;
    }
    return static_cast<size_t>(got);
}

#else

std::vector<SMtkUsbDeviceInfo> enumerateMtkWinUsbDevices() { return {}; }
struct CMtkWinUsbTransport::Impl {};
CMtkWinUsbTransport::CMtkWinUsbTransport() = default;
CMtkWinUsbTransport::~CMtkWinUsbTransport() = default;
bool CMtkWinUsbTransport::open(const std::string &) { return false; }
void CMtkWinUsbTransport::close() {}
bool CMtkWinUsbTransport::isConnected() const { return false; }
bool CMtkWinUsbTransport::write(const uint8_t *, size_t) { return false; }
size_t CMtkWinUsbTransport::read(uint8_t *, size_t, uint32_t) { return 0; }
void CMtkWinUsbTransport::clearInHalt() {}

CMtkSerialTransport::CMtkSerialTransport() = default;
CMtkSerialTransport::~CMtkSerialTransport() = default;
bool CMtkSerialTransport::open(const std::string &) { return false; }
void CMtkSerialTransport::close() {}
bool CMtkSerialTransport::isConnected() const { return false; }
bool CMtkSerialTransport::write(const uint8_t *, size_t) { return false; }
size_t CMtkSerialTransport::read(uint8_t *, size_t, uint32_t) { return 0; }
void CMtkSerialTransport::clearInHalt() {}

#endif

} // namespace mtk
} // namespace qunlocking
