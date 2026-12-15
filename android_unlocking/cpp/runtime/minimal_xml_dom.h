/*
 * runtime/minimal_xml_dom.h
 * Self-contained header-only XML tag/attribute DOM parser for Qualcomm Firehose
 * responses (`<?xml version="1.0" ?><data><response value="ACK" rawmode="true" .../><log value="..."/></data>`).
 *
 * Replaces rapidxml_ns (`FUN_1400f5d30..0x1400fcbe0` in 12_edl_dump_qualcomm.c)
 * with zero external XML library dependencies.
 */
#ifndef MOBILEDIT_QUNLOCKING_RUNTIME_MINIMAL_XML_DOM_H
#define MOBILEDIT_QUNLOCKING_RUNTIME_MINIMAL_XML_DOM_H

#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace edl {
namespace xml {

/* Exception matching rapidxml_ns::parse_error (`FUN_1400f5d30..0x1400f5d60`) */
class CXmlParseError : public std::runtime_error {
public:
    CXmlParseError(const char *whatMsg, const char *wherePtr = nullptr)
        : std::runtime_error(whatMsg ? whatMsg : "xml parse error"),
          m_where(wherePtr) {}

    const char *where() const noexcept { return m_where; }

private:
    const char *m_where;
};

struct SXmlAttribute {
    std::string name;
    std::string value;
};

class CXmlNode {
public:
    enum ENodeType {
        NodeDocument = 0,
        NodeElement  = 1,
        NodeData     = 2,
        NodeCData    = 3
    };

    explicit CXmlNode(ENodeType type = NodeElement)
        : m_type(type) {}

    ENodeType type() const noexcept { return m_type; }

    const std::string &name() const noexcept { return m_name; }
    void setName(std::string n) { m_name = std::move(n); }

    const std::string &value() const noexcept { return m_value; }
    void setValue(std::string v) { m_value = std::move(v); }

    const std::vector<SXmlAttribute> &attributes() const noexcept { return m_attributes; }

    void addAttribute(std::string attrName, std::string attrVal) {
        m_attributes.push_back(SXmlAttribute{std::move(attrName), std::move(attrVal)});
    }

    /* Mirrors rapidxml_ns::xml_node::first_attribute (`FUN_1400f8990`) */
    const SXmlAttribute *firstAttribute(const char *attrName = nullptr) const noexcept {
        if (m_attributes.empty()) {
            return nullptr;
        }
        if (!attrName || attrName[0] == '\0') {
            return &m_attributes.front();
        }
        for (const auto &attr : m_attributes) {
            if (attr.name == attrName) {
                return &attr;
            }
        }
        return nullptr;
    }

    const std::vector<std::unique_ptr<CXmlNode>> &children() const noexcept { return m_children; }

    CXmlNode *appendChild(std::unique_ptr<CXmlNode> child) {
        CXmlNode *raw = child.get();
        m_children.push_back(std::move(child));
        return raw;
    }

    /* Mirrors rapidxml_ns::xml_node::first_node (`FUN_1400f8a50`) */
    const CXmlNode *firstNode(const char *childName = nullptr) const noexcept {
        if (m_children.empty()) {
            return nullptr;
        }
        if (!childName || childName[0] == '\0') {
            return m_children.front().get();
        }
        for (const auto &ch : m_children) {
            if (ch->m_type == NodeElement && ch->m_name == childName) {
                return ch.get();
            }
        }
        return nullptr;
    }

private:
    ENodeType                              m_type;
    std::string                            m_name;
    std::string                            m_value;
    std::vector<SXmlAttribute>             m_attributes;
    std::vector<std::unique_ptr<CXmlNode>> m_children;
};

class CXmlDocument : public CXmlNode {
public:
    CXmlDocument() : CXmlNode(NodeDocument) {}

    void clear() {
        *this = CXmlDocument();
    }

    /* Non-throwing parse for Firehose `<data>...</data>` packets */
    bool parseNonThrowing(const char *xmlText, size_t len = static_cast<size_t>(-1),
                          std::string *outErr = nullptr) noexcept {
        try {
            if (!xmlText) {
                if (outErr) *outErr = "null xml input";
                return false;
            }
            if (len == static_cast<size_t>(-1)) {
                len = std::strlen(xmlText);
            }
            parseBuffer(xmlText, xmlText + len);
            return true;
        } catch (const std::exception &ex) {
            if (outErr) *outErr = ex.what();
            return false;
        }
    }

    /* Throwing parse matching `FUN_1400f8f40` / `FUN_1400f92b0` */
    void parse(const char *xmlText, size_t len = static_cast<size_t>(-1)) {
        if (!xmlText) {
            throw CXmlParseError("expected <", nullptr);
        }
        if (len == static_cast<size_t>(-1)) {
            len = std::strlen(xmlText);
        }
        parseBuffer(xmlText, xmlText + len);
    }

private:
    static bool isXmlSpace(unsigned char c) noexcept {
        return c == ' ' || c == '\t' || c == '\r' || c == '\n';
    }

    static bool isNameChar(unsigned char c) noexcept {
        return std::isalnum(c) != 0 || c == '_' || c == '-' || c == ':' || c == '.';
    }

    static void skipSpaces(const char *&p, const char *end) noexcept {
        while (p < end && *p != '\0' && isXmlSpace(static_cast<unsigned char>(*p))) {
            ++p;
        }
    }

    /* Decodes `&amp;`, `&apos;`, `&quot;`, `&lt;`, `&gt;`, `&#...;`, `&#x...;` (`FUN_1400fc550..0x1400fc920`) */
    static void appendUtf8Codepoint(std::string &out, uint32_t cp) {
        if (cp < 0x80U) {
            out.push_back(static_cast<char>(cp));
        } else if (cp < 0x800U) {
            out.push_back(static_cast<char>(0xC0U | (cp >> 6)));
            out.push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
        } else if (cp < 0x10000U) {
            out.push_back(static_cast<char>(0xE0U | (cp >> 12)));
            out.push_back(static_cast<char>(0x80U | ((cp >> 6) & 0x3FU)));
            out.push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
        } else if (cp < 0x110000U) {
            out.push_back(static_cast<char>(0xF0U | (cp >> 18)));
            out.push_back(static_cast<char>(0x80U | ((cp >> 12) & 0x3FU)));
            out.push_back(static_cast<char>(0x80U | ((cp >> 6) & 0x3FU)));
            out.push_back(static_cast<char>(0x80U | (cp & 0x3FU)));
        } else {
            throw CXmlParseError("invalid numeric character entity");
        }
    }

    static std::string unescapeEntities(const char *begin, const char *end) {
        std::string out;
        out.reserve(static_cast<size_t>(end - begin));
        const char *p = begin;
        while (p < end) {
            if (*p != '&') {
                out.push_back(*p++);
                continue;
            }
            const char *semi = static_cast<const char *>(std::memchr(p + 1, ';', static_cast<size_t>(end - (p + 1))));
            if (!semi) {
                out.push_back(*p++);
                continue;
            }
            const size_t entLen = static_cast<size_t>(semi - (p + 1));
            const char *ent = p + 1;
            if (entLen == 3 && std::memcmp(ent, "amp", 3) == 0) {
                out.push_back('&');
            } else if (entLen == 4 && std::memcmp(ent, "apos", 4) == 0) {
                out.push_back('\'');
            } else if (entLen == 4 && std::memcmp(ent, "quot", 4) == 0) {
                out.push_back('"');
            } else if (entLen == 2 && std::memcmp(ent, "lt", 2) == 0) {
                out.push_back('<');
            } else if (entLen == 2 && std::memcmp(ent, "gt", 2) == 0) {
                out.push_back('>');
            } else if (entLen >= 2 && ent[0] == '#') {
                uint32_t cp = 0;
                if (ent[1] == 'x' || ent[1] == 'X') {
                    for (size_t i = 2; i < entLen; ++i) {
                        char c = ent[i];
                        uint32_t d = 0;
                        if (c >= '0' && c <= '9') d = static_cast<uint32_t>(c - '0');
                        else if (c >= 'a' && c <= 'f') d = static_cast<uint32_t>(c - 'a' + 10);
                        else if (c >= 'A' && c <= 'F') d = static_cast<uint32_t>(c - 'A' + 10);
                        else throw CXmlParseError("expected ;", p);
                        cp = (cp << 4) | d;
                    }
                } else {
                    for (size_t i = 1; i < entLen; ++i) {
                        char c = ent[i];
                        if (c < '0' || c > '9') throw CXmlParseError("expected ;", p);
                        cp = cp * 10U + static_cast<uint32_t>(c - '0');
                    }
                }
                appendUtf8Codepoint(out, cp);
            } else {
                out.append(p, static_cast<size_t>((semi - p) + 1));
            }
            p = semi + 1;
        }
        return out;
    }

    static std::string stripNamespacePrefix(const std::string &qname) {
        size_t colonPos = qname.find(':');
        if (colonPos != std::string::npos && colonPos + 1 < qname.size()) {
            return qname.substr(colonPos + 1);
        }
        return qname;
    }

    void parseBuffer(const char *begin, const char *end) {
        clear();
        const char *p = begin;
        /* UTF-8 BOM check (`FUN_1400f8f40`: 0xEF 0xBB 0xBF) */
        if (end - p >= 3 &&
            static_cast<unsigned char>(p[0]) == 0xEFU &&
            static_cast<unsigned char>(p[1]) == 0xBBU &&
            static_cast<unsigned char>(p[2]) == 0xBFU) {
            p += 3;
        }

        while (p < end && *p != '\0') {
            skipSpaces(p, end);
            if (p >= end || *p == '\0') {
                break;
            }
            if (*p != '<') {
                throw CXmlParseError("expected <", p);
            }
            ++p;
            if (p >= end || *p == '\0') {
                throw CXmlParseError("unexpected end of data", p);
            }
            if (*p == '?') {
                /* XML declaration / PI `<?xml ... ?>` (`FUN_1400fa260`) */
                ++p;
                while (p + 1 < end && !(p[0] == '?' && p[1] == '>')) {
                    if (*p == '\0') throw CXmlParseError("unexpected end of data", p);
                    ++p;
                }
                if (p + 1 >= end) throw CXmlParseError("unexpected end of data", p);
                p += 2;
                continue;
            }
            if (*p == '!') {
                skipBangConstruct(p, end, this);
                continue;
            }
            auto elem = parseElement(p, end);
            if (elem) {
                appendChild(std::move(elem));
            }
        }
    }

    static void skipBangConstruct(const char *&p, const char *end, CXmlNode *parent) {
        /* p points to '!' */
        ++p;
        if (end - p >= 2 && p[0] == '-' && p[1] == '-') {
            /* Comment `<!-- ... -->` (`FUN_1400fa320`) */
            p += 2;
            while (end - p >= 3 && !(p[0] == '-' && p[1] == '-' && p[2] == '>')) {
                if (*p == '\0') throw CXmlParseError("unexpected end of data", p);
                ++p;
            }
            if (end - p < 3) throw CXmlParseError("unexpected end of data", p);
            p += 3;
            return;
        }
        if (end - p >= 7 && std::memcmp(p, "[CDATA[", 7) == 0) {
            /* `<![CDATA[ ... ]]>` (`FUN_1400fa380`) */
            p += 7;
            const char *cdataStart = p;
            while (end - p >= 3 && !(p[0] == ']' && p[1] == ']' && p[2] == '>')) {
                if (*p == '\0') throw CXmlParseError("unexpected end of data", p);
                ++p;
            }
            if (end - p < 3) throw CXmlParseError("unexpected end of data", p);
            if (parent) {
                auto cdataNode = std::make_unique<CXmlNode>(CXmlNode::NodeCData);
                cdataNode->setValue(std::string(cdataStart, static_cast<size_t>(p - cdataStart)));
                if (parent->value().empty()) {
                    parent->setValue(cdataNode->value());
                }
                parent->appendChild(std::move(cdataNode));
            }
            p += 3;
            return;
        }
        /* DOCTYPE or other `<!...>` (`FUN_1400fa440`) */
        int bracketDepth = 0;
        while (p < end && *p != '\0') {
            if (*p == '[') {
                ++bracketDepth;
            } else if (*p == ']') {
                if (bracketDepth > 0) --bracketDepth;
            } else if (*p == '>' && bracketDepth == 0) {
                ++p;
                return;
            }
            ++p;
        }
        throw CXmlParseError("unexpected end of data", p);
    }

    static std::unique_ptr<CXmlNode> parseElement(const char *&p, const char *end) {
        const char *nameStart = p;
        while (p < end && isNameChar(static_cast<unsigned char>(*p))) {
            ++p;
        }
        if (p == nameStart) {
            throw CXmlParseError("expected element name", p);
        }
        auto node = std::make_unique<CXmlNode>(CXmlNode::NodeElement);
        node->setName(stripNamespacePrefix(std::string(nameStart, static_cast<size_t>(p - nameStart))));

        /* Parse attributes (`FUN_1400fac60`) */
        while (true) {
            skipSpaces(p, end);
            if (p >= end || *p == '\0') {
                throw CXmlParseError("unexpected end of data", p);
            }
            if (*p == '/' || *p == '>') {
                break;
            }
            const char *attrStart = p;
            while (p < end && isNameChar(static_cast<unsigned char>(*p))) {
                ++p;
            }
            if (p == attrStart) {
                throw CXmlParseError("expected attribute name", p);
            }
            std::string attrName = stripNamespacePrefix(
                std::string(attrStart, static_cast<size_t>(p - attrStart)));

            skipSpaces(p, end);
            if (p >= end || *p != '=') {
                throw CXmlParseError("expected =", p);
            }
            ++p;
            skipSpaces(p, end);
            if (p >= end || (*p != '"' && *p != '\'')) {
                throw CXmlParseError("expected ' or \"", p);
            }
            const char quote = *p++;
            const char *valStart = p;
            while (p < end && *p != '\0' && *p != quote) {
                ++p;
            }
            if (p >= end || *p != quote) {
                throw CXmlParseError("expected ' or \"", p);
            }
            std::string attrVal = unescapeEntities(valStart, p);
            ++p; /* skip closing quote */
            node->addAttribute(std::move(attrName), std::move(attrVal));
        }

        if (*p == '/') {
            ++p;
            if (p >= end || *p != '>') {
                throw CXmlParseError("expected >", p);
            }
            ++p;
            return node;
        }

        /* Opening tag '>' -> parse element contents (`FUN_1400faf80` / `FUN_1400fb1e0`) */
        ++p;
        while (true) {
            const char *textStart = p;
            while (p < end && *p != '\0' && *p != '<') {
                ++p;
            }
            if (p >= end || *p == '\0') {
                throw CXmlParseError("unexpected end of data", p);
            }
            /* Trim purely whitespace text nodes unless non-whitespace exists */
            bool hasNonSpace = false;
            for (const char *t = textStart; t < p; ++t) {
                if (!isXmlSpace(static_cast<unsigned char>(*t))) {
                    hasNonSpace = true;
                    break;
                }
            }
            if (hasNonSpace) {
                std::string textVal = unescapeEntities(textStart, p);
                if (node->value().empty()) {
                    node->setValue(textVal);
                }
                auto dataNode = std::make_unique<CXmlNode>(CXmlNode::NodeData);
                dataNode->setValue(std::move(textVal));
                node->appendChild(std::move(dataNode));
            }

            /* At '<' */
            if (p + 1 >= end) {
                throw CXmlParseError("unexpected end of data", p);
            }
            if (p[1] == '/') {
                p += 2;
                while (p < end && isNameChar(static_cast<unsigned char>(*p))) {
                    ++p;
                }
                skipSpaces(p, end);
                if (p >= end || *p != '>') {
                    throw CXmlParseError("expected >", p);
                }
                ++p;
                break;
            }
            ++p; /* consume '<' */
            if (*p == '!') {
                skipBangConstruct(p, end, node.get());
            } else if (*p == '?') {
                ++p;
                while (p + 1 < end && !(p[0] == '?' && p[1] == '>')) {
                    if (*p == '\0') throw CXmlParseError("unexpected end of data", p);
                    ++p;
                }
                if (p + 1 >= end) throw CXmlParseError("unexpected end of data", p);
                p += 2;
            } else {
                auto child = parseElement(p, end);
                if (child) {
                    node->appendChild(std::move(child));
                }
            }
        }
        return node;
    }
};

} // namespace xml
} // namespace edl

#endif /* MOBILEDIT_QUNLOCKING_RUNTIME_MINIMAL_XML_DOM_H */
