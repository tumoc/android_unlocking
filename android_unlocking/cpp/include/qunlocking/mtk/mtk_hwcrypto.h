#pragma once

// Port of mtkclient/Library/Hardware/hwcrypto.py and engines (gcpu, cqdma, sej, dxcc, ssr).

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace qunlocking::mtk {

struct SMtkCryptoSetup {
    uint16_t hwcode = 0;
    std::optional<uint32_t> dxcc_base;
    std::optional<uint32_t> gcpu_base;
    std::optional<uint32_t> da_payload_addr;
    std::optional<uint32_t> sej_base;
    std::optional<uint32_t> cqdma_base;
    std::optional<uint32_t> ap_dma_mem;
    std::optional<uint32_t> meid_addr;
    std::optional<uint32_t> socid_addr;
    std::optional<uint32_t> prov_addr;
    std::optional<uint32_t> efuse_base;
    std::optional<uint32_t> ssr_base;
    std::optional<uint32_t> ssr_clk_base;
    std::optional<uint32_t> cc_clk_base;
    std::vector<std::pair<uint32_t, uint32_t>> blacklist;

    std::function<std::optional<uint32_t>(uint32_t addr, uint32_t dwords)> read32;
    std::function<bool(uint32_t addr, const std::vector<uint32_t>& values)> write32;
    std::function<bool(uint32_t addr, const std::vector<uint8_t>& data)> writemem;
    std::function<std::vector<uint8_t>(uint32_t addr,const std::vector<uint8_t>& data,const std::vector<uint8_t>& iv,bool encrypt)> gcpuAesCbc;
    std::function<std::vector<uint8_t>(const std::vector<uint8_t>& data,bool encrypt)> gcpuAesEcb;
    std::function<std::vector<uint8_t>(uint32_t addr,uint32_t length,bool uc)> cqdmaRead;
    std::function<std::vector<uint8_t>(const std::string& engine,const std::string& mode,const std::vector<uint8_t>& data,const std::vector<uint8_t>& iv,const std::vector<uint8_t>& otp,int keySize)> keyOperation;
};

class CMtkGcpu {
public:
    explicit CMtkGcpu(const SMtkCryptoSetup& setup);

    bool init();
    bool acquire();
    bool disableRangeBlacklist();
    bool aesSetupCbc(uint32_t addr, const std::vector<uint8_t>& data, const std::vector<uint8_t>& iv, bool encrypt);
    std::vector<uint8_t> aesReadCbc(uint32_t addr, bool encrypt);
    std::vector<uint8_t> aesReadEcb(const std::vector<uint8_t>& data, bool encrypt);
    std::vector<uint8_t> decryptMteeImg(const std::vector<uint8_t>& data,
                                        const std::vector<uint8_t>& keyseed,
                                        const std::vector<uint8_t>& ivseed,
                                        const std::vector<uint8_t>& aeskey1,
                                        const std::vector<uint8_t>& aeskey2);
    std::vector<uint8_t> mtee6735();
    std::vector<uint8_t> mtee8167();

private:
    SMtkCryptoSetup m_setup;
};

class CMtkCqdma {
public:
    explicit CMtkCqdma(const SMtkCryptoSetup& setup);

    bool disableRangeBlacklist();
    std::vector<uint8_t> memRead(uint32_t addr, uint32_t length, bool uc = false);

private:
    SMtkCryptoSetup m_setup;
};

class CMtkSej {
public:
    explicit CMtkSej(const SMtkCryptoSetup& setup);

    std::vector<uint8_t> hwAes128CbcEncrypt(const std::vector<uint8_t>& buf, bool encrypt = true);
    std::vector<uint8_t> cryptoMetaHw(uint32_t m_sst_type,
                                      const std::vector<uint8_t>& otp,
                                      bool unlock,
                                      const std::vector<uint8_t>& data,
                                      bool encrypt);
    std::vector<uint8_t> generateRpmb(const std::vector<uint8_t>& meid, const std::vector<uint8_t>& otp);
    std::vector<uint8_t> generateMtee(const std::vector<uint8_t>& otp);
    std::vector<uint8_t> generateMteeHw(const std::vector<uint8_t>& otp);

private:
    SMtkCryptoSetup m_setup;
};

class CMtkDxcc {
public:
    explicit CMtkDxcc(const SMtkCryptoSetup& setup);

    std::vector<uint8_t> generateRpmb(int level = 0);
    std::vector<uint8_t> generateMotoRpmb();
    std::vector<uint8_t> generateRpmbMitee();
    std::vector<uint8_t> generateItrusteeFbe(const std::vector<uint8_t>& appid);
    std::vector<uint8_t> generateAesCmac(int key_sz, const std::vector<uint8_t>& salt);
    std::vector<uint8_t> generateProvisionKey();
    std::vector<uint8_t> generateSha256(const std::vector<uint8_t>& data);

private:
    SMtkCryptoSetup m_setup;
};

class CMtkSsr {
public:
    explicit CMtkSsr(const SMtkCryptoSetup& setup);

    std::vector<uint8_t> generateRpmb(int level = 0);
    std::vector<uint8_t> generateAesCmac(const std::vector<uint8_t>& data);
    std::vector<uint8_t> generateSha256(const std::vector<uint8_t>& data);

private:
    SMtkCryptoSetup m_setup;
};

class CMtkHwCrypto {
public:
    explicit CMtkHwCrypto(const SMtkCryptoSetup& setup);

    std::vector<uint8_t> aesHwcrypt(const std::vector<uint8_t>& data = {},
                                    const std::vector<uint8_t>& iv = {},
                                    bool encrypt = true,
                                    const std::vector<uint8_t>& otp = {},
                                    const std::string& mode = "cbc",
                                    const std::string& btype = "sej",
                                    int key_sz = 32);

    std::vector<uint8_t> mtee(const std::vector<uint8_t>& data,
                              const std::vector<uint8_t>& keyseed,
                              const std::vector<uint8_t>& ivseed,
                              const std::vector<uint8_t>& aeskey1,
                              const std::vector<uint8_t>& aeskey2);

    bool orval(uint32_t addr, uint32_t value);
    bool andval(uint32_t addr, uint32_t value);
    bool disableHypervisor();
    bool disableRangeBlacklist(const std::string& btype,
                               const std::function<void(const std::vector<uint8_t>&)>& refreshcache);

    CMtkGcpu& gcpu() { return m_gcpu; }
    CMtkCqdma& cqdma() { return m_cqdma; }
    CMtkSej& sej() { return m_sej; }
    CMtkDxcc& dxcc() { return m_dxcc; }
    CMtkSsr& ssr() { return m_ssr; }

private:
    SMtkCryptoSetup m_setup;
    CMtkDxcc m_dxcc;
    CMtkSsr m_ssr;
    CMtkGcpu m_gcpu;
    CMtkSej m_sej;
    CMtkCqdma m_cqdma;
};

}  // namespace qunlocking::mtk
