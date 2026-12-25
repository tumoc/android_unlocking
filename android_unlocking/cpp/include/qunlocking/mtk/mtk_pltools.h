#pragma once

// Port of mtkclient/Library/pltools.py (PLTools).

#include "qunlocking/mtk/mtk_exploit_handler.h"
#include "qunlocking/mtk/mtk_hwcrypto.h"

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace qunlocking::mtk {

class CMtkClient;

class CMtkPlTools {
public:
    explicit CMtkPlTools(CMtkClient* mtk);

    bool runpayload(const std::string& filename,
                    uint64_t offset = 0,
                    uint32_t ack = 0xA1A2A3A4,
                    std::optional<uint32_t> addr = std::nullopt,
                    bool dontack = false);

    bool runbrute(uint32_t start_addr = 0x9900);
    bool crash(int mode = 0);
    bool crasher(bool enforce_crash = false);
    bool runDumpBrom(const std::string& filename,
                     const std::string& btype = "",
                     const std::string& loader = "generic_dump_payload.bin");
    bool runDumpPreloader(const std::string& filename,
                          const std::string& loader = "generic_preloader_dump_payload.bin");
    std::vector<uint8_t> runCrypto(const std::vector<uint8_t>& data,
                                   const std::vector<uint8_t>& iv = {},
                                   bool encrypt = true,
                                   const std::vector<uint8_t>& otp = {},
                                   const std::string& mode = "cbc",
                                   const std::string& btype = "sej");

    CMtkHwCrypto& hwcrypto() { return m_hwcrypto; }
    CMtkExploitation& exploit() { return *m_exploit; }

private:
    CMtkClient* m_mtk = nullptr;
    CMtkHwCrypto m_hwcrypto;
    std::unique_ptr<CMtkExploitation> m_exploit;
};

}  // namespace qunlocking::mtk
