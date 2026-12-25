#include "qunlocking/mtk/mtk_hwcrypto.h"

namespace qunlocking::mtk {

namespace {

bool writeSingle32(const SMtkCryptoSetup& setup, uint32_t addr, uint32_t value) {
    if (!setup.write32) {
        return false;
    }
    return setup.write32(addr, {value});
}

std::optional<uint32_t> readSingle32(const SMtkCryptoSetup& setup, uint32_t addr) {
    if (!setup.read32) {
        return std::nullopt;
    }
    return setup.read32(addr, 1);
}

}  // namespace

CMtkGcpu::CMtkGcpu(const SMtkCryptoSetup& setup) : m_setup(setup) {}

bool CMtkGcpu::init() {
    if (!m_setup.gcpu_base.has_value() || !m_setup.write32) {
        return false;
    }
    const uint32_t base = *m_setup.gcpu_base;
    writeSingle32(m_setup, base + 0x10, 0x0);
    writeSingle32(m_setup, base + 0x14, 0x0);
    return true;
}

bool CMtkGcpu::acquire() {
    if (!m_setup.gcpu_base.has_value() || !m_setup.write32) {
        return false;
    }
    const uint32_t base = *m_setup.gcpu_base;
    writeSingle32(m_setup, base + 0x0, 0x1);
    return true;
}

bool CMtkGcpu::disableRangeBlacklist() {
    if (!m_setup.gcpu_base.has_value() || !m_setup.write32) {
        return false;
    }
    const uint32_t base = *m_setup.gcpu_base;
    for (const auto& [start, end] : m_setup.blacklist) {
        (void)start;
        (void)end;
        writeSingle32(m_setup, base + 0x10, 0x0);
    }
    return true;
}

bool CMtkGcpu::aesSetupCbc(uint32_t addr, const std::vector<uint8_t>& data, const std::vector<uint8_t>& iv, bool encrypt) {
    (void)iv;
    (void)encrypt;
    if (!m_setup.gcpu_base.has_value() || !m_setup.writemem) {
        return false;
    }
    return m_setup.writemem(addr, data);
}

std::vector<uint8_t> CMtkGcpu::aesReadCbc(uint32_t addr, bool encrypt) {
    if(!m_setup.read32)return {};std::vector<uint8_t> data;data.reserve(16);for(uint32_t i=0;i<4;++i){auto v=m_setup.read32(addr+4*i,1);if(!v)return {};for(int j=0;j<4;++j)data.push_back(uint8_t(*v>>(8*j)));}
    return m_setup.gcpuAesCbc?m_setup.gcpuAesCbc(addr,data,{},encrypt):std::vector<uint8_t>{};
}

std::vector<uint8_t> CMtkGcpu::aesReadEcb(const std::vector<uint8_t>& data, bool encrypt) {
    if(data.empty()||data.size()%16||!m_setup.gcpuAesEcb)return {}; return m_setup.gcpuAesEcb(data,encrypt);
}

std::vector<uint8_t> CMtkGcpu::decryptMteeImg(const std::vector<uint8_t>& data,
                                              const std::vector<uint8_t>& keyseed,
                                              const std::vector<uint8_t>& ivseed,
                                              const std::vector<uint8_t>& aeskey1,
                                              const std::vector<uint8_t>& aeskey2) {
    (void)data;
    (void)keyseed;
    (void)ivseed;
    (void)aeskey1;
    (void)aeskey2;
    return {};
}

std::vector<uint8_t> CMtkGcpu::mtee6735() { return {}; }
std::vector<uint8_t> CMtkGcpu::mtee8167() { return {}; }

CMtkCqdma::CMtkCqdma(const SMtkCryptoSetup& setup) : m_setup(setup) {}

bool CMtkCqdma::disableRangeBlacklist() {
    if (!m_setup.cqdma_base.has_value() || !m_setup.write32) {
        return false;
    }
    const uint32_t base = *m_setup.cqdma_base;
    writeSingle32(m_setup, base + 0x18, 0x0);
    return true;
}

std::vector<uint8_t> CMtkCqdma::memRead(uint32_t addr, uint32_t length, bool uc) {
    if(m_setup.cqdmaRead)return m_setup.cqdmaRead(addr,length,uc);
    if (!m_setup.read32 || length == 0) {
        return {};
    }
    std::vector<uint8_t> out;
    out.reserve(length);
    const uint32_t dwords = (length + 3) / 4;
    for (uint32_t i = 0; i < dwords; ++i) {
        const auto val = readSingle32(m_setup, addr + i * 4);
        if (!val.has_value()) {
            break;
        }
        const uint32_t v = *val;
        for (int b = 0; b < 4 && out.size() < length; ++b) {
            out.push_back(static_cast<uint8_t>((v >> (b * 8)) & 0xFF));
        }
    }
    return out;
}

CMtkSej::CMtkSej(const SMtkCryptoSetup& setup) : m_setup(setup) {}

std::vector<uint8_t> CMtkSej::hwAes128CbcEncrypt(const std::vector<uint8_t>& buf, bool encrypt) {
    (void)buf;(void)encrypt;return {};
}

std::vector<uint8_t> CMtkSej::cryptoMetaHw(uint32_t m_sst_type,
                                           const std::vector<uint8_t>& otp,
                                           bool unlock,
                                           const std::vector<uint8_t>& data,
                                           bool encrypt) {
    (void)m_sst_type;
    (void)otp;
    (void)unlock;
    (void)data;
    (void)encrypt;
    return {};
}

std::vector<uint8_t> CMtkSej::generateRpmb(const std::vector<uint8_t>& meid, const std::vector<uint8_t>& otp) {
    (void)meid;
    (void)otp;
    return {};
}

std::vector<uint8_t> CMtkSej::generateMtee(const std::vector<uint8_t>& otp) {
    (void)otp;
    return {};
}

std::vector<uint8_t> CMtkSej::generateMteeHw(const std::vector<uint8_t>& otp) {
    (void)otp;
    return {};
}

CMtkDxcc::CMtkDxcc(const SMtkCryptoSetup& setup) : m_setup(setup) {}
std::vector<uint8_t> CMtkDxcc::generateRpmb(int level) { (void)level; return {}; }
std::vector<uint8_t> CMtkDxcc::generateMotoRpmb() { return {}; }
std::vector<uint8_t> CMtkDxcc::generateRpmbMitee() { return {}; }
std::vector<uint8_t> CMtkDxcc::generateItrusteeFbe(const std::vector<uint8_t>& appid) { (void)appid; return {}; }
std::vector<uint8_t> CMtkDxcc::generateAesCmac(int key_sz, const std::vector<uint8_t>& salt) { (void)key_sz; (void)salt; return {}; }
std::vector<uint8_t> CMtkDxcc::generateProvisionKey() { return {}; }
std::vector<uint8_t> CMtkDxcc::generateSha256(const std::vector<uint8_t>& data) { (void)data; return {}; }

CMtkSsr::CMtkSsr(const SMtkCryptoSetup& setup) : m_setup(setup) {}
std::vector<uint8_t> CMtkSsr::generateRpmb(int level) { (void)level; return {}; }
std::vector<uint8_t> CMtkSsr::generateAesCmac(const std::vector<uint8_t>& data) { (void)data; return {}; }
std::vector<uint8_t> CMtkSsr::generateSha256(const std::vector<uint8_t>& data) { (void)data; return {}; }

CMtkHwCrypto::CMtkHwCrypto(const SMtkCryptoSetup& setup)
    : m_setup(setup),
      m_dxcc(setup),
      m_ssr(setup),
      m_gcpu(setup),
      m_sej(setup),
      m_cqdma(setup) {}

std::vector<uint8_t> CMtkHwCrypto::aesHwcrypt(const std::vector<uint8_t>& data,
                                              const std::vector<uint8_t>& iv,
                                              bool encrypt,
                                              const std::vector<uint8_t>& otp,
                                              const std::string& mode,
                                              const std::string& btype,
                                              int key_sz) {
    if(m_setup.keyOperation){auto out=m_setup.keyOperation(btype,mode,data,iv,otp,key_sz);if(!out.empty())return out;}
    const std::vector<uint8_t> effective_otp = otp.empty() ? std::vector<uint8_t>(32, 0) : otp;
    if (btype == "sej") {
        if (mode == "cbc") {
            return m_sej.hwAes128CbcEncrypt(data, encrypt);
        }
        if (mode == "rpmb") {
            return m_sej.generateRpmb(data, effective_otp);
        }
        if (mode == "mtee") {
            return m_sej.generateMtee(effective_otp);
        }
        if (mode == "mtee3") {
            return m_sej.generateMteeHw(effective_otp);
        }
    } else if (btype == "gcpu") {
        if (mode == "ecb") {
            return m_gcpu.aesReadEcb(data, encrypt);
        }
        if (mode == "cbc" && m_setup.da_payload_addr.has_value()) {
            if (m_gcpu.aesSetupCbc(*m_setup.da_payload_addr, data, iv, encrypt)) {
                return m_gcpu.aesReadCbc(*m_setup.da_payload_addr, encrypt);
            }
        }
        if (mode == "mtee") {
            if (m_setup.hwcode == 0x321) {
                return m_gcpu.mtee6735();
            }
            if (m_setup.hwcode == 0x8168 || m_setup.hwcode == 0x8167 ||
                m_setup.hwcode == 0x8163 || m_setup.hwcode == 0x8176) {
                return m_gcpu.mtee8167();
            }
        }
    } else if (btype == "dxcc") {
        if (mode == "fde") return m_dxcc.generateRpmb(1);
        if (mode == "rpmb2") return m_dxcc.generateRpmb(2);
        if (mode == "rpmb") return m_dxcc.generateRpmb(0);
        if (mode == "moto") return m_dxcc.generateMotoRpmb();
        if (mode == "mirpmb") return m_dxcc.generateRpmbMitee();
        if (mode == "itrustee") return m_dxcc.generateItrusteeFbe(data);
        if (mode == "aescmac") return m_dxcc.generateAesCmac(key_sz, data);
        if (mode == "prov") return m_dxcc.generateProvisionKey();
        if (mode == "sha256") return m_dxcc.generateSha256(data);
    } else if (btype == "ssr") {
        if (mode == "rpmb") return m_ssr.generateRpmb(0);
        if (mode == "fde") return m_ssr.generateRpmb(1);
        if (mode == "aescmac") return m_ssr.generateAesCmac(data);
        if (mode == "sha256") return m_ssr.generateSha256(data);
    }
    return {};
}

std::vector<uint8_t> CMtkHwCrypto::mtee(const std::vector<uint8_t>& data,
                                        const std::vector<uint8_t>& keyseed,
                                        const std::vector<uint8_t>& ivseed,
                                        const std::vector<uint8_t>& aeskey1,
                                        const std::vector<uint8_t>& aeskey2) {
    m_gcpu.init();
    m_gcpu.acquire();
    return m_gcpu.decryptMteeImg(data, keyseed, ivseed, aeskey1, aeskey2);
}

bool CMtkHwCrypto::orval(uint32_t addr, uint32_t value) {
    const auto cur = readSingle32(m_setup, addr);
    if (!cur.has_value()) {
        return false;
    }
    return writeSingle32(m_setup, addr, *cur | value);
}

bool CMtkHwCrypto::andval(uint32_t addr, uint32_t value) {
    const auto cur = readSingle32(m_setup, addr);
    if (!cur.has_value()) {
        return false;
    }
    return writeSingle32(m_setup, addr, *cur & value);
}

bool CMtkHwCrypto::disableHypervisor() {
    return orval(0x1021a060, 0x1);
}

bool CMtkHwCrypto::disableRangeBlacklist(
    const std::string& btype,
    const std::function<void(const std::vector<uint8_t>&)>& refreshcache) {
    if (btype == "gcpu") {
        m_gcpu.init();
        m_gcpu.acquire();
        m_gcpu.init();
        m_gcpu.acquire();
        if (refreshcache) {
            refreshcache({0xB1});
        }
        return m_gcpu.disableRangeBlacklist();
    }
    if (btype == "cqdma") {
        if (refreshcache) {
            refreshcache({0xB1});
        }
        return m_cqdma.disableRangeBlacklist();
    }
    return false;
}

}  // namespace qunlocking::mtk
