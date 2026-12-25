/*
 * mtk/MtkDaHandler.cpp
 * DA command handler & device connection orchestration (`DaHandler`).
 */
#include "qunlocking/mtk/mtk_da_handler.h"

#include <cstdio>
#include <filesystem>
#include <system_error>

namespace qunlocking {
namespace mtk {

namespace {

std::optional<std::string> optNonEmpty(const std::string &s) {
    if (s.empty())
        return std::nullopt;
    return s;
}

} // namespace

CDaHandler::CDaHandler(CMtkClient &client) : m_client(client) {}

void CDaHandler::setLogFn(const MtkClientLogFn &logFn) {
    m_logFn = logFn;
    m_client.setLogFn(logFn);
}

void CDaHandler::info(const std::string &msg) const {
    if (m_logFn) m_logFn(msg);
}

void CDaHandler::warning(const std::string &msg) const {
    if (m_logFn) m_logFn(msg);
}

void CDaHandler::error(const std::string &msg) const {
    m_lastError = msg;
    if (m_logFn) m_logFn(msg);
}

bool CDaHandler::connect(const std::string &directory) {
    const std::string dir = directory.empty() ? std::string(".") : directory;
    m_client.config().hwparamPath = dir;

    const std::filesystem::path statePath = std::filesystem::path(dir) / ".state";
    std::error_code ec;
    if (m_client.transport().isConnected() &&
        std::filesystem::exists(statePath, ec)) {
        if (m_client.daLoader().reinit()) {
            m_client.setReinited(true);
            return true;
        }
    }

    if (!m_client.preloader().init(true, dir)) {
        error("Preloader init failed.");
        return false;
    }

    if (!m_client.config().targetConfig.has_value()) {
        warning("Target config is still unset after initial connection; retrying preloader init.");
        if (!m_client.preloader().init(true, dir) ||
            !m_client.config().targetConfig.has_value()) {
            error("Please disconnect, restart and reconnect.");
            return false;
        }
    }
    return true;
}

bool CDaHandler::configureDa(const std::optional<std::vector<uint8_t>> &preloader) {
    if (m_client.isReinited())
        return true;

    if (!m_client.daLoader().uploadDa(preloader)) {
        error("Failed to upload DA.");
        return false;
    }
    m_client.daLoader().writeState();
    return true;
}

bool CDaHandler::readPartition(const std::string &partitionName,
                               const std::string &filename,
                               const std::optional<std::string> &partType,
                               std::vector<uint8_t> *outBuffer) {
    bool found = false;
    std::vector<SMtkGptPartition> parts;
    SMtkGptPartition match;
    const uint32_t sectorSize = m_client.config().sectorSize;
    if (!m_client.daLoader().detectPartition(partitionName, partType, sectorSize,
                                             found, parts, &match) || !found) {
        error("Partition not found: " + partitionName);
        return false;
    }
    const uint64_t addr = match.firstLba * static_cast<uint64_t>(sectorSize);
    const uint64_t len = (match.lastLba - match.firstLba + 1ULL) *
                         static_cast<uint64_t>(sectorSize);
    info("Dumping partition \"" + match.name + "\"");
    return m_client.daLoader().readFlash(addr, len, filename, partType, outBuffer);
}

bool CDaHandler::writePartition(const std::string &partitionName,
                                const std::string &filename,
                                const std::vector<uint8_t> *data,
                                const std::optional<std::string> &partType) {
    bool found = false;
    std::vector<SMtkGptPartition> parts;
    SMtkGptPartition match;
    const uint32_t sectorSize = m_client.config().sectorSize;
    if (!m_client.daLoader().detectPartition(partitionName, partType, sectorSize,
                                             found, parts, &match) || !found) {
        error("Partition not found: " + partitionName);
        return false;
    }
    const uint64_t addr = match.firstLba * static_cast<uint64_t>(sectorSize);
    const uint64_t len = (match.lastLba - match.firstLba + 1ULL) *
                         static_cast<uint64_t>(sectorSize);
    return m_client.daLoader().writeFlash(addr, len, filename, 0, partType, data);
}

bool CDaHandler::erasePartition(const std::string &partitionName,
                                const std::optional<std::string> &partType) {
    bool found = false;
    std::vector<SMtkGptPartition> parts;
    SMtkGptPartition match;
    const uint32_t sectorSize = m_client.config().sectorSize;
    if (!m_client.daLoader().detectPartition(partitionName, partType, sectorSize,
                                             found, parts, &match) || !found) {
        error("Partition not found: " + partitionName);
        return false;
    }
    const uint64_t addr = match.firstLba * static_cast<uint64_t>(sectorSize);
    const uint64_t len = (match.lastLba - match.firstLba + 1ULL) *
                         static_cast<uint64_t>(sectorSize);
    return m_client.daLoader().formatFlash(addr, len, partType);
}

bool CDaHandler::handleDaCmd(const SMtkDaCmdArgs &args) {
    const std::string &cmd = args.subcmd;
    CDaLoader &dl = m_client.daLoader();
    const std::optional<std::string> pt = optNonEmpty(args.partType);

    if (cmd == "info") {
        const auto &st = m_client.daConfig().storage();
        info("CPU: " + m_client.config().chipConfig.name);
        info("FlashType: " + st.flashType.value_or("unknown"));
        info("FlashSize: " + std::to_string(st.flashSize.value_or(0)));
        return true;
    }
    if (cmd == "gpt" || cmd == "printgpt") {
        std::vector<SMtkGptPartition> parts;
        if (!dl.getGpt(parts, pt, m_client.config().sectorSize)) {
            error("Failed to read GPT.");
            return false;
        }
        for (const auto &p : parts) {
            info(p.name + " LBA[" + std::to_string(p.firstLba) + ".." +
                 std::to_string(p.lastLba) + "]");
        }
        return true;
    }
    if (cmd == "r" || cmd == "readflash") {
        if (!args.partitionName.empty()) {
            std::vector<uint8_t> buf;
            return readPartition(args.partitionName, args.filename, pt,
                                 args.filename.empty() ? &buf : nullptr);
        }
        std::vector<uint8_t> buf;
        return dl.readFlash(args.offset, args.length, args.filename, pt,
                            args.filename.empty() ? &buf : nullptr);
    }
    if (cmd == "w" || cmd == "writeflash") {
        if (!args.partitionName.empty()) {
            return writePartition(args.partitionName, args.filename,
                                  args.data.empty() ? nullptr : &args.data, pt);
        }
        return dl.writeFlash(args.offset, args.length, args.filename, 0, pt,
                             args.data.empty() ? nullptr : &args.data);
    }
    if (cmd == "e" || cmd == "erase") {
        if (!args.partitionName.empty())
            return erasePartition(args.partitionName, pt);
        return dl.formatFlash(args.offset, args.length, pt);
    }
    if (cmd == "reset") {
        return dl.shutdown(args.bootMode);
    }
    if (cmd == "meta") {
        if (args.metaMode.empty()) {
            error("metamode is needed [usb,uart,off]!");
            return false;
        }
        return dl.setMetaMode(args.metaMode);
    }
    if (cmd == "peek") {
        const auto bytes = dl.peek(args.addr, static_cast<uint32_t>(args.length),
                                   args.registers);
        return !bytes.empty();
    }
    if (cmd == "poke") {
        return dl.poke(args.addr, args.data, args.registers);
    }
    if (cmd == "dumpbrom") {
        return dl.dumpBrom(args.filename.empty() ? "brom.bin" : args.filename);
    }
    if (cmd == "rpmb") {
        if (args.rpmbSubcmd == "r")
            return dl.readRpmb(args.filename, optNonEmpty(args.sector), optNonEmpty(args.sectors));
        if (args.rpmbSubcmd == "w")
            return dl.writeRpmb(args.filename, optNonEmpty(args.sector), optNonEmpty(args.sectors));
        if (args.rpmbSubcmd == "e")
            return dl.eraseRpmb(optNonEmpty(args.sector), optNonEmpty(args.sectors));
        if (args.rpmbSubcmd == "a")
            return dl.authRpmb(args.rpmbKey.empty() ? nullptr : &args.rpmbKey);
        error("Unknown rpmb subcommand: " + args.rpmbSubcmd);
        return false;
    }

    error("Unknown DA command: " + cmd);
    return false;
}

} // namespace mtk
} // namespace qunlocking
