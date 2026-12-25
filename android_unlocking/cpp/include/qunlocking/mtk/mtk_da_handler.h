/*
 * include/qunlocking/mtk/mtk_da_handler.h
 * DA command handler & device connection orchestration in C++17.
 *
 * Ports (non-exploit DA/flash subset):
 *   - `Library/DA/mtk_da_handler.py` (`DaHandler`)
 *
 * Note: BROM/DA security-bypass exploit paths (P4) are intentionally omitted.
 */
#ifndef MOBILEDIT_QUNLOCKING_MTK_DA_HANDLER_H
#define MOBILEDIT_QUNLOCKING_MTK_DA_HANDLER_H

#include "qunlocking/mtk/mtk_client.h"

#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace qunlocking {
namespace mtk {

struct SMtkDaCmdArgs {
    std::string subcmd;
    std::string partitionName;
    std::string filename;
    std::string partType;   /* "user", "boot1", "boot2", "rpmb", etc. */
    uint64_t    offset = 0;
    uint64_t    length = 0;
    uint32_t    addr = 0;
    std::vector<uint8_t> data;
    bool        registers = false;
    std::string metaMode;   /* "usb", "uart", "off" */
    int         bootMode = 0;
    std::string rpmbSubcmd; /* "r", "w", "e", "a" */
    std::string sector;
    std::string sectors;
    std::vector<uint8_t> rpmbKey;
};

class CDaHandler {
public:
    explicit CDaHandler(CMtkClient &client);

    void setLogFn(const MtkClientLogFn &logFn);
    const std::string &lastError() const { return m_lastError; }

    /* `DaHandler.connect(directory)`: initializes preloader (or reinits from
     * `.state` when already connected). */
    bool connect(const std::string &directory = ".");

    /* `DaHandler.configure_da()`: uploads DA (using `preloader` if supplied or
     * `.state` if reinited) and persists `.state`. */
    bool configureDa(const std::optional<std::vector<uint8_t>> &preloader = std::nullopt);

    /* `DaHandler.da_read_partition(partitionname, filename, parttype)`:
     * resolves GPT entry and reads partition to `filename` or `outBuffer`. */
    bool readPartition(const std::string &partitionName,
                       const std::string &filename,
                       const std::optional<std::string> &partType = std::nullopt,
                       std::vector<uint8_t> *outBuffer = nullptr);

    /* `DaHandler.da_write_partition(partitionname, filename, data, parttype)`:
     * respects `CDaLoader::isStrictReadOnly()` / `SMtkWriteAuthorization`. */
    bool writePartition(const std::string &partitionName,
                        const std::string &filename,
                        const std::vector<uint8_t> *data = nullptr,
                        const std::optional<std::string> &partType = std::nullopt);

    /* `DaHandler.da_erase_partition(partitionname, parttype)`. */
    bool erasePartition(const std::string &partitionName,
                        const std::optional<std::string> &partType = std::nullopt);

    /* `DaHandler.handle_da_cmds(args)`: dispatches `info`, `gpt`, `printgpt`,
     * `r`/`readflash`, `rl`/`readpartitions`, `w`/`writeflash`, `e`/`erase`,
     * `reset`, `meta`, `peek`, `poke`, `dumpbrom`, `rpmb`. */
    bool handleDaCmd(const SMtkDaCmdArgs &args);

private:
    void info(const std::string &msg) const;
    void warning(const std::string &msg) const;
    void error(const std::string &msg) const;

    CMtkClient         &m_client;
    MtkClientLogFn      m_logFn;
    mutable std::string m_lastError;
};

} // namespace mtk
} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_MTK_DA_HANDLER_H */
