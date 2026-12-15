/*
 * PasswordGenerator.cpp
 * Reconstructed C++17 implementation of `qunlocking::CPasswordGenerator` JSON
 * factory and human-readable description formatters.
 *
 * Original TU: c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\PasswordGenerator.cpp
 * Carved source: android_unlocking/src/16_password_scheduler_generators_and_gpu.c
 * VA range: 0x1403c12e0..0x1403c2ff0
 */
#include "qunlocking/password_generators.h"

#include <cstdio>
#include <string>

namespace qunlocking {

namespace {

inline std::string qstrToUtf8Std(const QString &s) {
    const QByteArray u8 = s.toUtf8();
    if (u8.size() <= 0 || u8.constData() == nullptr) {
        return std::string();
    }
    return std::string(u8.constData(), static_cast<size_t>(u8.size()));
}

inline std::string extractBasename(const std::string &path) {
    const size_t pos = path.find_last_of("/\\");
    return (pos == std::string::npos) ? path : path.substr(pos + 1);
}

inline std::string formatCountWithThousands(int32_t value) {
    char raw[32] = {0};
    std::snprintf(raw, sizeof(raw), "%d", value);
    std::string s(raw);
    const size_t start = (!s.empty() && s[0] == '-') ? 1u : 0u;
    int insertPos = static_cast<int>(s.size()) - 3;
    while (insertPos > static_cast<int>(start)) {
        s.insert(static_cast<size_t>(insertPos), ",");
        insertPos -= 3;
    }
    return s;
}

} // namespace

/* [VA: 0x140408820 | MOBILeditForensic.exe.c:660297 | FUN_140408820] */
CPasswordGenerator::~CPasswordGenerator() = default;

/* [VA: 0x1403c21e0 | MOBILeditForensic.exe.c:607821 | FUN_1403c21e0] */
QString CPasswordGenerator::describeLong() const {
    return describeConfigLong(m_config);
}

/* [VA: 0x1403c2a10 | MOBILeditForensic.exe.c:608049 | FUN_1403c2a10] */
QString CPasswordGenerator::describeShort() const {
    return describeConfigShort(m_config);
}

/* [VA: 0x1403c12e0 | MOBILeditForensic.exe.c:607381 | FUN_1403c12e0]
 * Factory creating concrete CPasswordGenerator instances from a QJsonArray of
 * generator spec objects ("pin", "dictionary", "gesture", "smart"). */
std::vector<std::shared_ptr<CPasswordGenerator>>
CPasswordGenerator::createFromJsonArray(const QJsonArray &arr) {
    std::vector<std::shared_ptr<CPasswordGenerator>> result;
    const int n = arr.size();
    for (int i = 0; i < n; ++i) {
        const QJsonValue elem = arr.at(i);
        if (!elem.isObject()) {
            continue;
        }
        const QJsonObject obj = elem.toObject();
        const QString type = obj.value("type").toString();
        std::shared_ptr<CPasswordGenerator> gen;

        if (type == "pin") {
            const int32_t size = obj.value("size").toInt(0);
            const QString pattern = obj.value("pattern").toString();
            gen = std::make_shared<CPinGenerator>(size, pattern);
        } else if (type == "dictionary") {
            const QString path = obj.value("path").toString();
            gen = std::make_shared<CDictionaryGenerator>(path);
        } else if (type == "gesture") {
            const int32_t minSize = obj.value("minSize").toInt(0);
            const int32_t maxSize = obj.value("maxSize").toInt(0);
            gen = std::make_shared<CGestureGenerator>(minSize, maxSize);
        } else if (type == "smart") {
            std::vector<int32_t> caseModes;
            if (obj.value("caseSensitive").toBool(false)) {
                caseModes.push_back(CSmartPasswordGenerator::CaseAsIs);
            }
            if (obj.value("camelCase").toBool(false)) {
                caseModes.push_back(CSmartPasswordGenerator::CamelCase);
            }
            if (obj.value("lowerCase").toBool(false)) {
                caseModes.push_back(CSmartPasswordGenerator::LowerCase);
            }
            if (obj.value("upperCase").toBool(false)) {
                caseModes.push_back(CSmartPasswordGenerator::UpperCase);
            }
            const bool isFile = obj.value("isFile").toBool(false);
            const QString data = obj.value("data").toString();
            const int32_t minSize = obj.value("minSize").toInt(0);
            const int32_t maxSize = obj.value("maxSize").toInt(0);
            const bool mangleWords = obj.value("mangleWords").toBool(false);
            const bool mangleNumbers = obj.value("mangleNumbers").toBool(false);
            gen = std::make_shared<CSmartPasswordGenerator>(
                data, caseModes, minSize, maxSize, isFile, mangleWords, mangleNumbers);
        } else {
            qWarning() << "Unknown generator type: " << type;
        }

        if (gen) {
            gen->setConfig(obj);
            result.push_back(std::move(gen));
        }
    }
    return result;
}

/* [VA: 0x1403c2200 | MOBILeditForensic.exe.c:607830 | FUN_1403c2200] */
QString CPasswordGenerator::describeConfigLong(const QJsonObject &cfg) {
    const QString type = cfg.value("type").toString();
    QString desc;

    if (type == "pin") {
        const QString pattern = cfg.value("pattern").toString();
        const int32_t size = cfg.value("size").toInt(0);
        if (pattern.isEmpty()) {
            desc = QString::fromUtf8("Test all PINs of length %1").arg(static_cast<int64_t>(size));
        } else {
            desc = QString::fromUtf8("Test all PINs of length %1 matching mask %2")
                       .arg(static_cast<int64_t>(size))
                       .arg(pattern);
        }
    } else if (type == "gesture") {
        const int32_t minSize = cfg.value("minSize").toInt(0);
        const int32_t maxSize = cfg.value("maxSize").toInt(0);
        if (minSize == maxSize) {
            desc = QString::fromUtf8("Test all patterns fitting in grid 3x3 of exact length %1")
                       .arg(static_cast<int64_t>(minSize));
        } else {
            desc = QString::fromUtf8(
                       "Test all patterns fitting in grid 3x3 of minimal length %1 and maximal length %2")
                       .arg(static_cast<int64_t>(minSize))
                       .arg(static_cast<int64_t>(maxSize));
        }
    } else if (type == "dictionary") {
        const QString path = cfg.value("path").toString();
        desc = QString::fromUtf8("Test all passwords from dictionary: %1").arg(path);
    } else if (type == "smart") {
        desc = QString::fromUtf8("Test passwords generated using personal information");
    } else {
        qWarning() << "Unknown type: " << type;
        return QString();
    }

    if (cfg.contains("count")) {
        const int32_t cnt = cfg.value("count").toInt(0);
        const std::string formatted = formatCountWithThousands(cnt);
        desc.append(" (");
        desc.append(QString::fromUtf8(formatted.c_str(), static_cast<int>(formatted.size())));
        desc.append(" passwords)");
    }
    return desc;
}

/* [VA: 0x1403c2a30 | MOBILeditForensic.exe.c:608058 | FUN_1403c2a30] */
QString CPasswordGenerator::describeConfigShort(const QJsonObject &cfg) {
    const QString type = cfg.value("type").toString();

    if (type == "pin") {
        const QString pattern = cfg.value("pattern").toString();
        const int32_t size = cfg.value("size").toInt(0);
        if (pattern.isEmpty()) {
            return QString::fromUtf8("PIN %1 digits").arg(static_cast<int64_t>(size));
        }
        return QString::fromUtf8("PIN %1 digits (%2)")
            .arg(static_cast<int64_t>(size))
            .arg(pattern);
    }

    if (type == "gesture") {
        const int32_t minSize = cfg.value("minSize").toInt(0);
        const int32_t maxSize = cfg.value("maxSize").toInt(0);
        if (minSize == maxSize) {
            return QString::fromUtf8("Pattern 3x3 (%1)").arg(static_cast<int64_t>(minSize));
        }
        return QString::fromUtf8("Pattern 3x3 (%1-%2)")
            .arg(static_cast<int64_t>(minSize))
            .arg(static_cast<int64_t>(maxSize));
    }

    if (type == "dictionary") {
        const std::string base = extractBasename(qstrToUtf8Std(cfg.value("path").toString()));
        return QString::fromUtf8("Dictionary %1")
            .arg(QString::fromUtf8(base.c_str(), static_cast<int>(base.size())));
    }

    if (type == "smart") {
        return QString::fromUtf8("Smart dictionary");
    }

    qWarning() << "Unknown type: " << type;
    return QString();
}

} // namespace qunlocking
