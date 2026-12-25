#include "qunlocking/mtk/mtk_pltools.h"

#include "qunlocking/mtk/mtk_client.h"

#include <fstream>

namespace qunlocking::mtk {

namespace {

SMtkCryptoSetup buildPlCryptoSetup(CMtkClient* mtk) {
    SMtkCryptoSetup setup;
    if (!mtk) {
        return setup;
    }
    const auto& cfg = mtk->config();
    setup.hwcode = static_cast<uint16_t>(cfg.hwcode.value_or(0));
    setup.dxcc_base = cfg.chipConfig.dxccBase;
    setup.gcpu_base = cfg.chipConfig.gcpuBase;
    setup.da_payload_addr = cfg.chipConfig.daPayloadAddr;
    setup.sej_base = cfg.chipConfig.sejBase;
    setup.cqdma_base = cfg.chipConfig.cqdmaBase;
    setup.ap_dma_mem = cfg.chipConfig.apDmaMem;
    setup.meid_addr = cfg.chipConfig.meidAddr;
    setup.prov_addr = cfg.chipConfig.provAddr;
    setup.blacklist = cfg.chipConfig.blacklist;
    setup.read32 = [mtk](uint32_t addr, uint32_t dwords) -> std::optional<uint32_t> {
        auto vals = mtk->preloader().read32(addr, dwords);
        if (!vals || vals->empty()) {
            return std::nullopt;
        }
        return (*vals)[0];
    };
    setup.write32 = [mtk](uint32_t addr, const std::vector<uint32_t>& values) -> bool {
        return mtk->preloader().write32(addr, values);
    };
    setup.writemem = [mtk](uint32_t addr, const std::vector<uint8_t>& data) -> bool {
        return mtk->preloader().writeMem(addr, data);
    };
    return setup;
}

std::vector<uint8_t> readFileBytes(const std::string& path, uint64_t offset) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return {};
    }
    const auto end_pos = file.tellg();
    if (end_pos <= 0 || static_cast<uint64_t>(end_pos) <= offset) {
        return {};
    }
    const auto size = static_cast<size_t>(static_cast<uint64_t>(end_pos) - offset);
    std::vector<uint8_t> data(size);
    file.seekg(static_cast<std::streamoff>(offset), std::ios::beg);
    file.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(size));
    return data;
}

}  // namespace

CMtkPlTools::CMtkPlTools(CMtkClient* mtk)
    : m_mtk(mtk),
      m_hwcrypto(buildPlCryptoSetup(mtk)),
      m_exploit(std::make_unique<CMtkExploitation>(mtk)) {}

bool CMtkPlTools::runpayload(const std::string& filename,
                             uint64_t offset,
                             uint32_t ack,
                             std::optional<uint32_t> addr,
                             bool dontack) {
    auto payload = readFileBytes(filename, offset);
    if (payload.empty()) {
        return false;
    }
    const auto response_ack = m_exploit->runpayload(payload, ack, addr, dontack);
    return response_ack.has_value() && *response_ack == ack;
}

bool CMtkPlTools::runbrute(uint32_t start_addr) {
    return m_exploit->bruteforce(start_addr);
}

bool CMtkPlTools::crash(int mode) {
    return m_exploit->crash(mode);
}

bool CMtkPlTools::crasher(bool enforce_crash) {
    if (!m_mtk) {
        return false;
    }
    if (!enforce_crash && m_mtk->config().meid.has_value()) {
        return true;
    }
    for (int mode = 0; mode < 4; ++mode) {
        if (m_exploit->crash(mode)) {
            return true;
        }
    }
    return false;
}

bool CMtkPlTools::runDumpBrom(const std::string& filename,
                              const std::string& btype,
                              const std::string& loader) {
    (void)btype;
    const uint32_t length = (loader == "generic_sram_payload.bin") ? 0x200000U : 0x20000U;
    return m_exploit->dumpBrom(filename, std::nullopt, length);
}

bool CMtkPlTools::runDumpPreloader(const std::string& filename, const std::string& loader) {
    (void)loader;
    return !m_exploit->dumpPreloader(filename).empty();
}

std::vector<uint8_t> CMtkPlTools::runCrypto(const std::vector<uint8_t>& data,
                                            const std::vector<uint8_t>& iv,
                                            bool encrypt,
                                            const std::vector<uint8_t>& otp,
                                            const std::string& mode,
                                            const std::string& btype) {
    return m_hwcrypto.aesHwcrypt(data, iv, encrypt, otp, mode, btype);
}

}  // namespace qunlocking::mtk
