/*
 * AndroidDeviceBinaryCommunication.cpp
 * Reconstructed C++17 implementation of `qunlocking::CAndroidDeviceBinaryCommunication`.
 *
 * Original unit:
 *   `c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidDeviceBinaryCommunication.cpp`
 *   Source carve: `src/15_live_device_agent_and_cve_extractor.c` (lines 4895..8470)
 *
 * Complete VA Coverage Ledger (`0x14040e410..0x140413410` — 36 carved VAs):
 *   - Folded Qt5 / STL / lambda / move-helper boilerplate:
 *       0x14040e710 (`scalarDeletingDtor`), 0x14040f310 (`QList<FileInfo>::free`),
 *       0x14040fa50 (`QList<FileInfo>::detach`), 0x14040fec0 (`QWaitCondition` slot wakeup),
 *       0x140411840..0x140411ad0 (`std::_Func_impl_no_alloc` & `RTTI` thunks for `CPasswordCracker::getPasswordDetailsAndroid` lambdas),
 *       0x1404130b0..0x140413410 (`SPhysicalVerifyParams0x1A8` move-ctor & default-init helpers; bridged in `ext_alternatenames.inc`).
 *   - Reconstructed Domain Functions & Exact JSON Protocol / Log Messages:
 *       0x14040e410 (`CAndroidDeviceBinaryCommunication` ctor — throws `"Only device is supported"` on non-device)
 *       0x14040e620 (`~CAndroidDeviceBinaryCommunication` — sends `{"action": "exit"}` if port != 0)
 *       0x14040e830 (`insertPasswordOptionJson` — `"option"`, `"type"` = `"device"` / `"user"`, `"uid"`, `"Unsupported password option"`)
 *       0x14040ea30 (`checkPasswordsArrayRecursive` — `"action"`=`"check"`, `"password"`, `"status"`=`"accepted"`/`"rejected"`/`"timeout"`,
 *                    `"milliseconds"`, `"remaining"`, `"Timeout reached"`, `"Next attempt in %1"`, `"Check password failed: "`, `"reason"`)
 *       0x14040f200 (`checkPasswords`)
 *       0x14040f3f0 (`decryptKeystoreBlob` — `"action"`=`"decrypt"`, `"key_namespace"`, `"key_alias"`, `"in_params"` [{`"tag"`, `"f"`, `"blob"`}],
 *                    `"encrypted_data"`, `"decrypted_data"`, `"Keystore decrypt failed: "`)
 *       0x14040fae0 (`queryPasswordInfo` — `"action"`=`"info"`, `"batch_size"`, `"password_type"`, `"Password info failed: "`)
 *       0x14040ff30 (`receiveJsonResponse` — reads JSON lines from agent socket port with elapsed timeout & cancel check)
 *       0x1404101f0 (`ensureBinaryStarted` — verifies `"protocol_version" == 4`, `"Invalid protocol version: "`,
 *                    `"rm -rf /data/local/tmp/compelson_data"`, `"Cannot start binary"`)
 *       0x140410490 (`launchAndDiscoverPort` — launches `android_decrypt_main.so` / `android_decrypt_mainKeystore.so`,
 *                    parses listening JSON array `[{"command", "pid", "port"}]`)
 *       0x140410a60 (`unlockWithOption` — `"action"`=`"unlock"`, `"Unlock failed: "`)
 *       0x140410c80 (`deployAgentBinaries` — `"UNL"`, `"Unlocking package not available"`, `"/tmp"` vs `"/data/local/tmp/compelson_data"`,
 *                    `"getprop.txt"` `"arm64-v8a"` -> `"64"` vs `"32"`, `"decrypt"` vs `"keystore"`)
 *       0x1404116c0 (`sendJsonCommand` — serializes compact/indented `QJsonDocument` + `"\n"` to agent port)
 *       0x140411ae0 (`pullLocksettingsBundle` — pulls `/data/system/locksettings.db`, `-shm`, `-wal`, `-journal`)
 *       0x140412dc0 (`queryLocksettingsAndroidDetails` — queries `locksettings.db` for `userId` via `winsqlite3`).
 */
#include "qunlocking/live_device_comm.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <thread>

#include <winsqlite/winsqlite3.h>

namespace qunlocking {

namespace {

std::string toStdUtf8Str(const QString &s) {
    QByteArray b = s.toUtf8();
    return b.isEmpty() ? std::string() : std::string(b.constData(), static_cast<size_t>(b.size()));
}

bool endsWithStd(const std::string &s, const char *suffix) {
    const size_t n = std::strlen(suffix);
    return s.size() >= n && std::memcmp(s.data() + (s.size() - n), suffix, n) == 0;
}

bool startsWithStd(const std::string &s, const std::string &prefix) {
    return s.size() >= prefix.size() &&
           std::memcmp(s.data(), prefix.data(), prefix.size()) == 0;
}

/* Parse top-level JSON array via object-wrapper so `qt_ghidra_compat.h` `QJsonDocument`
 * (which exposes `object()`) parses `[...]` cleanly without needing `QJsonDocument::array()`. */
QJsonArray parseTopLevelJsonArray(const QByteArray &rawJsonArray) {
    if (rawJsonArray.isEmpty()) {
        return QJsonArray();
    }
    QByteArray wrapped("{\"items\":");
    wrapped.append(rawJsonArray);
    wrapped.append('}');
    QJsonDocument doc = QJsonDocument::fromJson(wrapped);
    if (!doc.isObject()) {
        return QJsonArray();
    }
    return doc.object().value("items").toArray();
}

/* Build `QJsonArray` from `std::vector<QJsonValue>` via JSON serialization */
QJsonArray makeJsonArrayFromStrings(const std::vector<QString> &items) {
    std::string json = "{\"a\":[";
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) json.push_back(',');
        QJsonObject tmp;
        tmp.insert("v", QJsonValue(items[i]));
        QByteArray serialized = QJsonDocument(tmp).toJson(QJsonDocument::Compact);
        std::string s(serialized.constData(), static_cast<size_t>(serialized.size()));
        /* Extract `"..."` after `"v":` */
        size_t colon = s.find(':');
        size_t rbrace = s.rfind('}');
        if (colon != std::string::npos && rbrace != std::string::npos && rbrace > colon + 1) {
            json += s.substr(colon + 1, rbrace - (colon + 1));
        } else {
            json += "\"\"";
        }
    }
    json += "]}";
    QJsonDocument doc = QJsonDocument::fromJson(
        QByteArray(json.c_str(), static_cast<int>(json.size())));
    return doc.object().value("a").toArray();
}

QJsonArray makeJsonArrayFromObjects(const std::vector<QJsonObject> &objs) {
    std::string json = "{\"a\":[";
    for (size_t i = 0; i < objs.size(); ++i) {
        if (i > 0) json.push_back(',');
        QByteArray b = QJsonDocument(objs[i]).toJson(QJsonDocument::Compact);
        json.append(b.constData(), static_cast<size_t>(b.size()));
    }
    json += "]}";
    QJsonDocument doc = QJsonDocument::fromJson(
        QByteArray(json.c_str(), static_cast<int>(json.size())));
    return doc.object().value("a").toArray();
}

} // namespace

/* [VA: 0x14040e410 | MOBILeditForensic.exe.c:664465 | FUN_14040e410] */
CAndroidDeviceBinaryCommunication::CAndroidDeviceBinaryCommunication(
    std::shared_ptr<ILiveAgentTransport> transport,
    EBinaryAgentMode mode,
    std::shared_ptr<IPackageRepository> packageRepo)
    : m_transport(std::move(transport)),
      m_mode(mode),
      m_isRunning(false),
      m_port(0),
      m_packageRepo(std::move(packageRepo)) {
    if (!m_transport || !m_transport->isLiveAndroidDevice()) {
        throw std::runtime_error("Only device is supported");
    }
}

/* [VA: 0x14040e620 | MOBILeditForensic.exe.c:664601 | FUN_14040e620] */
CAndroidDeviceBinaryCommunication::~CAndroidDeviceBinaryCommunication() {
    if (m_port != 0 && m_transport) {
        QJsonObject exitCmd;
        exitCmd.insert("action", QJsonValue("exit"));
        sendJsonCommand(exitCmd);
    }
}

/* [VA: 0x14040e830 | MOBILeditForensic.exe.c:664702 | FUN_14040e830] */
void CAndroidDeviceBinaryCommunication::insertPasswordOptionJson(
    QJsonObject *targetObj,
    const SPasswordOption &option) {
    if (!targetObj) {
        return;
    }

    QJsonObject optObj;
    if (option.type == EPasswordOptionType::Device) {
        optObj.insert("type", QJsonValue("device"));
    } else if (option.type == EPasswordOptionType::User) {
        optObj.insert("type", QJsonValue("user"));
        optObj.insert("uid", QJsonValue(option.uidString.toInt(nullptr, 10)));
    } else {
        qWarning() << "Unsupported password option";
        return;
    }

    targetObj->insert("option", QJsonValue(optObj));
}

/* [VA: 0x1404116c0 | MOBILeditForensic.exe.c:666234 | FUN_1404116c0] */
void CAndroidDeviceBinaryCommunication::sendJsonCommand(const QJsonObject &obj) {
    if (m_port == 0 || !m_transport) {
        return;
    }
    QByteArray line = QJsonDocument(obj).toJson(QJsonDocument::Compact);
    line.append("\n");
    m_transport->writeSocketPort(m_port, line);
}

/* [VA: 0x14040ff30 | MOBILeditForensic.exe.c:665390 | FUN_14040ff30] */
QJsonObject CAndroidDeviceBinaryCommunication::receiveJsonResponse(
    uint32_t timeoutMs,
    const std::function<bool()> &isCanceled) {
    if (!m_transport || m_port == 0) {
        m_isRunning = false;
        return QJsonObject();
    }

    const auto startTp = std::chrono::steady_clock::now();
    QByteArray buffer;

    while (true) {
        QByteArray chunk = m_transport->readSocketPort(m_port, 100);
        if (!chunk.isEmpty()) {
            buffer.append(chunk);
        }

        if (isCanceled && isCanceled()) {
            m_isRunning = false;
            return QJsonObject();
        }

        if (!buffer.isEmpty()) {
            QJsonDocument doc = QJsonDocument::fromJson(buffer);
            QJsonObject obj = doc.object();
            if (!obj.isEmpty()) {
                return obj;
            }
        }

        if (timeoutMs != 0) {
            const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - startTp).count();
            if (elapsed > static_cast<long long>(timeoutMs)) {
                break;
            }
        }

        if (chunk.isEmpty()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
    }

    m_isRunning = false;
    return QJsonObject();
}

/* [VA: 0x140410c80 | MOBILeditForensic.exe.c:665895 | FUN_140410c80] */
bool CAndroidDeviceBinaryCommunication::deployAgentBinaries() {
    if (!m_packageRepo || !m_packageRepo->hasPackage(QString("UNL"))) {
        qWarning() << "Unlocking package not available";
        return false;
    }

    /* Probe root directory for writable `/tmp` (TWRP/custom recovery); fallback to `/data/local/tmp/compelson_data` */
    m_remoteDir = QString();
    std::vector<SLiveDirEntry> rootEntries = m_transport->listDirectory(QString("/"));
    for (const SLiveDirEntry &ent : rootEntries) {
        if (ent.name == "tmp") {
            m_remoteDir = QString("/tmp");
            break;
        }
    }
    if (m_remoteDir.isEmpty()) {
        m_remoteDir = QString("/data/local/tmp/compelson_data");
    }

    /* Determine 64-bit (`arm64-v8a` -> `decrypt64`) vs 32-bit (`decrypt32`) */
    QByteArray getpropBytes;
    m_transport->readRemoteFile(QString("getprop.txt"), &getpropBytes);
    if (getpropBytes.isEmpty()) {
        m_transport->executeShellCommand(QString("getprop"), &getpropBytes, false);
    }

    std::string propStd(getpropBytes.constData(), static_cast<size_t>(getpropBytes.size()));
    const std::string archBits = (propStd.find("arm64-v8a") != std::string::npos) ? "64" : "32";
    const std::string modeSubdir =
        (m_mode == EBinaryAgentMode::KeystoreDecrypt) ? "keystore" : "decrypt";

    const std::string prefixCommon = "decrypt" + archBits + "/common/";
    const std::string prefixMode   = "decrypt" + archBits + "/" + modeSubdir + "/";

    std::vector<QString> unlFiles = m_packageRepo->listPackageFiles(QString("UNL"));
    for (const QString &pkgFile : unlFiles) {
        std::string rel = toStdUtf8Str(pkgFile);
        for (char &c : rel) {
            if (c == '\\') c = '/';
        }
        if (startsWithStd(rel, prefixCommon) || startsWithStd(rel, prefixMode)) {
            QByteArray fileData = m_packageRepo->readPackageFile(QString("UNL"), QString(), pkgFile);
            size_t slashPos = rel.rfind('/');
            std::string baseName = (slashPos != std::string::npos) ? rel.substr(slashPos + 1) : rel;
            QString remoteTarget = QString("%1/%2")
                .arg(m_remoteDir)
                .arg(QString::fromUtf8(baseName.c_str(), static_cast<int>(baseName.size())));
            m_transport->pushRemoteFile(remoteTarget, fileData, 0755); /* 0x1ed */
        }
    }

    return true;
}

/* [VA: 0x140410490 | MOBILeditForensic.exe.c:665605 | FUN_140410490] */
bool CAndroidDeviceBinaryCommunication::launchAndDiscoverPort() {
    QString binaryName("android_decrypt_main.so");
    if (m_mode == EBinaryAgentMode::KeystoreDecrypt) {
        binaryName = QString("android_decrypt_mainKeystore.so");
    }

    QString fullCommand = QString("%1/%2").arg(m_remoteDir).arg(binaryName);
    m_transport->executeShellCommand(fullCommand, nullptr, true);

    QByteArray listeningJson = m_transport->queryListeningAgentJson();
    QJsonArray procArray = parseTopLevelJsonArray(listeningJson);

    int highestPid = 0;
    uint16_t matchedPort = 0;
    for (int i = 0; i < procArray.size(); ++i) {
        QJsonValue item = procArray.at(i);
        if (!item.isObject()) {
            continue;
        }
        QJsonObject procObj = item.toObject();
        QString cmd = procObj.value("command").toString();
        int pid = procObj.value("pid").toInt(0);
        if (cmd == fullCommand && pid > highestPid) {
            highestPid = pid;
            matchedPort = static_cast<uint16_t>(procObj.value("port").toInt(0) & 0xFFFF);
        }
    }

    if (matchedPort == 0) {
        return false;
    }
    m_port = matchedPort;
    return true;
}

/* [VA: 0x1404101f0 | MOBILeditForensic.exe.c:665506 | FUN_1404101f0] */
bool CAndroidDeviceBinaryCommunication::ensureBinaryStarted(
    const std::function<bool()> &isCanceled) {
    if (m_isRunning) {
        return true;
    }

    if (deployAgentBinaries() && launchAndDiscoverPort()) {
        QJsonObject helloObj = receiveJsonResponse(120000, isCanceled);
        int protoVer = helloObj.value("protocol_version").toInt(0);
        if (protoVer != kExpectedProtocolVersion) {
            qWarning() << "Invalid protocol version: " << protoVer;
            return false;
        }

        if (endsWithStd(toStdUtf8Str(m_remoteDir), "compelson_data")) {
            m_transport->executeShellCommand(
                QString("rm -rf /data/local/tmp/compelson_data"), nullptr, false);
        }

        m_isRunning = true;
        return true;
    }

    qWarning() << "Cannot start binary";
    return false;
}

/* [VA: 0x14040fae0 | MOBILeditForensic.exe.c:665249 | FUN_14040fae0] */
SAgentPasswordInfo CAndroidDeviceBinaryCommunication::queryPasswordInfo(
    const SPasswordOption &option,
    const std::function<bool()> &isCanceled) {
    SAgentPasswordInfo info;
    if (!ensureBinaryStarted(isCanceled)) {
        return info;
    }

    QJsonObject req;
    req.insert("action", QJsonValue("info"));
    insertPasswordOptionJson(&req, option);
    sendJsonCommand(req);

    QJsonObject resp = receiveJsonResponse(5000, isCanceled);
    if (resp.value("status").toString() == "success") {
        info.batchSize    = resp.value("batch_size").toInt(1);
        info.hasBatchSize = resp.contains("batch_size");
        QJsonArray typesArr = resp.value("password_type").toArray();
        for (int i = 0; i < typesArr.size(); ++i) {
            info.passwordTypes.push_back(typesArr.at(i).toString());
        }
    } else {
        qWarning() << "Password info failed: " << resp.value("reason").toString();
    }
    return info;
}

/* [VA: 0x14040ea30 | MOBILeditForensic.exe.c:664756 | FUN_14040ea30] */
SCheckPasswordResult CAndroidDeviceBinaryCommunication::checkPasswordsArrayRecursive(
    const SPasswordOption &option,
    const QJsonArray &passwordsArray,
    const std::function<bool()> &isCanceled,
    QString *outTimeoutMessage) {
    SCheckPasswordResult res;

    QJsonObject req;
    req.insert("action", QJsonValue("check"));
    insertPasswordOptionJson(&req, option);
    req.insert("password", QJsonValue(passwordsArray));
    sendJsonCommand(req);

    QJsonObject resp = receiveJsonResponse(0, isCanceled);
    QString status = resp.value("status").toString();

    if (status == "accepted") {
        res.status = ECheckPasswordStatus::Accepted;
        res.matchedPassword = resp.value("password").toString();
        return res;
    }

    if (status == "rejected") {
        res.status = ECheckPasswordStatus::Rejected;
        return res;
    }

    if (status == "timeout") {
        const int waitMs = resp.value("milliseconds").toInt(0);
        if (outTimeoutMessage == nullptr) {
            /* Automatic wait & retry for short gatekeeper cooldowns (< 60,001 ms) */
            if (waitMs >= 0 && waitMs < 60001) {
                int slept = 0;
                while (slept < waitMs) {
                    if (isCanceled && isCanceled()) {
                        res.status = ECheckPasswordStatus::Failed;
                        return res;
                    }
                    int step = (waitMs - slept > 50) ? 50 : (waitMs - slept);
                    std::this_thread::sleep_for(std::chrono::milliseconds(step));
                    slept += step;
                }
                if (isCanceled && isCanceled()) {
                    res.status = ECheckPasswordStatus::Failed;
                    return res;
                }
                QJsonArray remainingArr = resp.value("remaining").toArray();
                return checkPasswordsArrayRecursive(option, remainingArr, isCanceled, nullptr);
            }
        } else {
            if (static_cast<uint32_t>(waitMs) == 0xFFFFFFFFU || waitMs < 0) {
                *outTimeoutMessage = QString("Timeout reached");
            } else {
                const int totalSec = waitMs / 1000;
                const int totalMin = totalSec / 60;
                const int hours    = totalMin / 60;
                const int mins     = totalMin % 60;
                const int secs     = totalSec % 60;
                char hmsBuf[32];
                std::snprintf(hmsBuf, sizeof(hmsBuf), "%d:%02d:%02d", hours, mins, secs);
                *outTimeoutMessage = QString("Next attempt in %1").arg(QString::fromLatin1(hmsBuf));
            }
        }

        res.status = ECheckPasswordStatus::Timeout;
        return res;
    }

    qWarning() << "Check password failed: " << resp.value("reason").toString();
    res.status = ECheckPasswordStatus::Failed;
    return res;
}

/* [VA: 0x14040f200 | MOBILeditForensic.exe.c:664971 | FUN_14040f200] */
SCheckPasswordResult CAndroidDeviceBinaryCommunication::checkPasswords(
    const SPasswordOption &option,
    const std::vector<QString> &candidates,
    const std::function<bool()> &isCanceled,
    QString *outTimeoutMessage) {
    if (!ensureBinaryStarted(isCanceled)) {
        SCheckPasswordResult failedInit;
        failedInit.status = ECheckPasswordStatus::Accepted; /* Mirrors Ghidra `*param_2 = 0; empty QString` when start fails */
        return failedInit;
    }

    QJsonArray arr = makeJsonArrayFromStrings(candidates);
    return checkPasswordsArrayRecursive(option, arr, isCanceled, outTimeoutMessage);
}

/* [VA: 0x140410a60 | MOBILeditForensic.exe.c:665831 | FUN_140410a60] */
bool CAndroidDeviceBinaryCommunication::unlockWithOption(
    const SPasswordOption &option,
    const std::function<bool()> &isCanceled) {
    if (!ensureBinaryStarted(isCanceled)) {
        return false;
    }

    QJsonObject req;
    req.insert("action", QJsonValue("unlock"));
    insertPasswordOptionJson(&req, option);
    sendJsonCommand(req);

    QJsonObject resp = receiveJsonResponse(40000, isCanceled);
    if (resp.value("status").toString() == "success") {
        return true;
    }

    qWarning() << "Unlock failed: " << resp.value("reason").toString();
    return false;
}

/* [VA: 0x14040f3f0 | MOBILeditForensic.exe.c:665047 | FUN_14040f3f0] */
bool CAndroidDeviceBinaryCommunication::decryptKeystoreBlob(
    const QString &keyNamespace,
    const QString &keyAlias,
    const std::vector<SAgentKeymasterParam> &inParams,
    const QByteArray &encryptedData,
    QByteArray *outDecryptedData,
    const std::function<bool()> &isCanceled) {
    if (!ensureBinaryStarted(isCanceled)) {
        return false;
    }

    std::vector<QJsonObject> paramObjects;
    paramObjects.reserve(inParams.size());
    for (const SAgentKeymasterParam &p : inParams) {
        QJsonObject paramObj;
        paramObj.insert("tag", QJsonValue(static_cast<int>(p.tag)));
        paramObj.insert("f", QJsonValue(static_cast<int>(p.intVal)));
        paramObj.insert("blob", QJsonValue(QString::fromUtf8(p.blob.toHex())));
        paramObjects.push_back(std::move(paramObj));
    }

    QJsonObject req;
    req.insert("action", QJsonValue("decrypt"));
    req.insert("key_namespace", QJsonValue(keyNamespace));
    req.insert("key_alias", QJsonValue(keyAlias));
    req.insert("in_params", QJsonValue(makeJsonArrayFromObjects(paramObjects)));
    req.insert("encrypted_data", QJsonValue(QString::fromUtf8(encryptedData.toHex())));

    sendJsonCommand(req);
    QJsonObject resp = receiveJsonResponse(10000, isCanceled);
    if (resp.value("status").toString() == "success") {
        QByteArray hexOut = resp.value("decrypted_data").toString().toLatin1();
        if (outDecryptedData) {
            *outDecryptedData = QByteArray::fromHex(hexOut);
        }
        return true;
    }

    qWarning() << "Keystore decrypt failed: " << resp.value("reason").toString();
    return false;
}

/* [VA: 0x140411ae0 | MOBILeditForensic.exe.c:666589 | FUN_140411ae0] */
SLocksettingsSqliteBundle CAndroidDeviceBinaryCommunication::pullLocksettingsBundle(
    ILiveAgentTransport *transport) {
    SLocksettingsSqliteBundle bundle;
    if (!transport) {
        return bundle;
    }

    bool hasMain    = false;
    bool hasShm     = false;
    bool hasWal     = false;
    bool hasJournal = false;

    std::vector<SLiveDirEntry> sysEntries = transport->listDirectory(QString("/data/system"));
    for (const SLiveDirEntry &ent : sysEntries) {
        if (ent.name == "locksettings.db") {
            hasMain = true;
        } else if (ent.name == "locksettings.db-shm") {
            hasShm = true;
        } else if (ent.name == "locksettings.db-wal") {
            hasWal = true;
        } else if (ent.name == "locksettings.db-journal") {
            hasJournal = true;
        }
    }

    if (!hasMain) {
        return bundle;
    }

    if (!transport->readRemoteFile(QString("/data/system/locksettings.db"), &bundle.mainDb) ||
        bundle.mainDb.isEmpty()) {
        return bundle;
    }
    if (hasShm) {
        transport->readRemoteFile(QString("/data/system/locksettings.db-shm"), &bundle.shmDb);
    }
    if (hasWal) {
        transport->readRemoteFile(QString("/data/system/locksettings.db-wal"), &bundle.walDb);
    }
    if (hasJournal) {
        transport->readRemoteFile(QString("/data/system/locksettings.db-journal"), &bundle.journalDb);
    }

    bundle.found = true;
    return bundle;
}

/* [VA: 0x140412dc0 | MOBILeditForensic.exe.c:667620 | FUN_140412dc0] */
bool CAndroidDeviceBinaryCommunication::queryLocksettingsAndroidDetails(
    ILiveAgentTransport *transport,
    uint32_t userId,
    SLiveLocksettingsCredentials *outCreds) {
    if (!transport || !outCreds) {
        return false;
    }
    *outCreds = SLiveLocksettingsCredentials{};

    SLocksettingsSqliteBundle bundle = pullLocksettingsBundle(transport);
    if (!bundle.found) {
        return false;
    }

    static std::atomic<uint32_t> s_lsSeq{0};
    std::error_code ec;
    std::filesystem::path tmpDir = std::filesystem::temp_directory_path(ec);
    if (ec) {
        return false;
    }

    std::filesystem::path dbPath =
        tmpDir / ("mef_locksettings_" + std::to_string(++s_lsSeq) + ".db");

    auto writeOpt = [](const std::filesystem::path &p, const QByteArray &bytes) {
        if (bytes.isEmpty()) return;
        std::ofstream ofs(p, std::ios::binary | std::ios::trunc);
        if (ofs.is_open()) {
            ofs.write(bytes.constData(), bytes.size());
        }
    };

    writeOpt(dbPath, bundle.mainDb);
    writeOpt(std::filesystem::u8path(dbPath.u8string() + "-shm"), bundle.shmDb);
    writeOpt(std::filesystem::u8path(dbPath.u8string() + "-wal"), bundle.walDb);
    writeOpt(std::filesystem::u8path(dbPath.u8string() + "-journal"), bundle.journalDb);

    sqlite3 *db = nullptr;
    std::string u8Db = dbPath.u8string();
    if (sqlite3_open_v2(u8Db.c_str(), &db, SQLITE_OPEN_READONLY, nullptr) == SQLITE_OK && db) {
        auto queryIntKey = [&](const char *keyName, int32_t *outVal) {
            std::string sql =
                "SELECT value FROM locksettings WHERE user=" + std::to_string(userId) +
                " AND name='" + keyName + "'";
            sqlite3_stmt *stmt = nullptr;
            if (sqlite3_prepare_v2(db, sql.c_str(), static_cast<int>(sql.size()), &stmt, nullptr) == SQLITE_OK) {
                if (sqlite3_step(stmt) == SQLITE_ROW) {
                    *outVal = sqlite3_column_int(stmt, 0);
                }
                sqlite3_finalize(stmt);
            }
        };

        queryIntKey("lockscreen.password_type", &outCreds->passwordQualityOrType);
        queryIntKey("lockscreen.password_type_alternate", &outCreds->passwordHistoryLength);
        outCreds->loaded = true;
        sqlite3_close_v2(db);
    }

    std::filesystem::remove(dbPath, ec);
    std::filesystem::remove(std::filesystem::u8path(u8Db + "-shm"), ec);
    std::filesystem::remove(std::filesystem::u8path(u8Db + "-wal"), ec);
    std::filesystem::remove(std::filesystem::u8path(u8Db + "-journal"), ec);
    return outCreds->loaded;
}

} // namespace qunlocking
