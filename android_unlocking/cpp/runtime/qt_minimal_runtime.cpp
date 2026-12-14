/*
 * runtime/qt_minimal_runtime.cpp
 * Self-contained Qt5 x64 ABI-compatible runtime for `qunlocking`
 * (QArrayData, QByteArray, QString, QUuid, QVariant, QJson*, QDataStream,
 *  QCryptographicHash, QListData, QMapDataBase, QHashData, QTextStream,
 *  and Ghidra free-function / part2_detail adapters).
 */
#include "qunlocking/qt_ghidra_compat.h"
#include "cng_primitives.h"
#include "msvc_string_abi.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace {

struct SharedNullBlob {
    QArrayData hdr;
    char       zeros[8];
};

SharedNullBlob g_sharedNullBlob = {
    { -1, 0, 0U, 0U, static_cast<ptrdiff_t>(sizeof(QArrayData)) },
    { 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* Process-lifetime arena for Qt stand-in heap objects so Ghidra shallow-memcpy,
 * uninitialized sret overwrites, and double-destructor patterns are 100% memory-safe. */
struct QtRuntimeArena {
    std::mutex               mtx;
    std::vector<void *>      rawBlocks;

    void *allocZeroed(size_t bytes) noexcept {
        void *p = calloc(1, bytes ? bytes : 1);
        if (!p) return nullptr;
        std::lock_guard<std::mutex> lk(mtx);
        rawBlocks.push_back(p);
        return p;
    }

    ~QtRuntimeArena() {
        for (void *p : rawBlocks) {
            free(p);
        }
    }
};

QtRuntimeArena &arena() noexcept {
    static QtRuntimeArena s_arena;
    return s_arena;
}

QArrayData *allocByteArrayData(const char *src, int len, int extraCap = 0) noexcept {
    if (len < 0) {
        len = src ? static_cast<int>(strlen(src)) : 0;
    }
    if (len == 0 && extraCap <= 0) {
        return &g_sharedNullBlob.hdr;
    }
    const int cap = (len + extraCap > len) ? (len + extraCap) : len;
    const size_t total = sizeof(QArrayData) + static_cast<size_t>(cap) + 2U;
    auto *hdr = static_cast<QArrayData *>(arena().allocZeroed(total));
    if (!hdr) {
        return &g_sharedNullBlob.hdr;
    }
    hdr->ref    = 1;
    hdr->size   = len;
    hdr->alloc  = static_cast<uint32_t>(cap);
    hdr->pad0C  = 0x51415259U; /* 'QARY' */
    hdr->offset = static_cast<ptrdiff_t>(sizeof(QArrayData));
    char *dst = reinterpret_cast<char *>(hdr) + hdr->offset;
    if (src && len > 0) {
        memcpy(dst, src, static_cast<size_t>(len));
    }
    dst[len] = '\0';
    return hdr;
}

inline QArrayData *hdrOf(const void *d) noexcept {
    if (!d) return &g_sharedNullBlob.hdr;
    return const_cast<QArrayData *>(static_cast<const QArrayData *>(d));
}

inline char *bytesOf(QArrayData *h) noexcept {
    return reinterpret_cast<char *>(h) + h->offset;
}

inline const char *cbytesOf(const QArrayData *h) noexcept {
    return reinterpret_cast<const char *>(h) + h->offset;
}

int hexNibble(char c) noexcept {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

void formatUintBase(uint64_t val, bool negative, int base, char *outBuf, size_t cap) noexcept {
    if (base < 2 || base > 36) base = 10;
    char rev[72];
    int pos = 0;
    if (val == 0) {
        rev[pos++] = '0';
    } else {
        while (val != 0 && pos < 68) {
            uint64_t rem = val % static_cast<uint64_t>(base);
            rev[pos++] = static_cast<char>(rem < 10 ? ('0' + rem) : ('a' + (rem - 10)));
            val /= static_cast<uint64_t>(base);
        }
    }
    if (negative) {
        rev[pos++] = '-';
    }
    size_t n = 0;
    while (pos > 0 && n + 1 < cap) {
        outBuf[n++] = rev[--pos];
    }
    outBuf[n] = '\0';
}

/* ---- ByteRef carrier for QByteArray::indexRef ---- */
struct ByteRefSlot {
    QByteArray *owner;
    int         idx;
};

/* ---- Lightweight JSON DOM backing QJsonValue / QJsonObject / QJsonArray / QJsonDocument ---- */
enum JsonKind : uint32_t {
    kJsonNull      = 0,
    kJsonBool      = 1,
    kJsonNumber    = 2,
    kJsonString    = 3,
    kJsonArray     = 4,
    kJsonObject    = 5,
    kJsonUndefined = 0x80
};

struct JsonNode;
struct JsonObjImpl {
    std::map<std::string, JsonNode> members;
};
struct JsonArrImpl {
    std::vector<JsonNode> items;
};
struct JsonNode {
    JsonKind    kind = kJsonUndefined;
    bool        bVal = false;
    int64_t     iVal = 0;
    std::string sVal;
    JsonObjImpl *obj = nullptr;
    JsonArrImpl *arr = nullptr;
};

std::mutex g_jsonMtx;
std::vector<std::unique_ptr<JsonObjImpl>> g_jsonObjs;
std::vector<std::unique_ptr<JsonArrImpl>> g_jsonArrs;
std::vector<std::unique_ptr<std::string>> g_jsonStrs;

JsonObjImpl *allocJsonObj() {
    std::lock_guard<std::mutex> lk(g_jsonMtx);
    g_jsonObjs.push_back(std::make_unique<JsonObjImpl>());
    return g_jsonObjs.back().get();
}

JsonArrImpl *allocJsonArr() {
    std::lock_guard<std::mutex> lk(g_jsonMtx);
    g_jsonArrs.push_back(std::make_unique<JsonArrImpl>());
    return g_jsonArrs.back().get();
}

std::string *allocJsonStr(const std::string &s) {
    std::lock_guard<std::mutex> lk(g_jsonMtx);
    g_jsonStrs.push_back(std::make_unique<std::string>(s));
    return g_jsonStrs.back().get();
}

QJsonValue nodeToQJsonValue(const JsonNode &n) noexcept {
    QJsonValue v;
    v.t = n.kind;
    switch (n.kind) {
    case kJsonBool:
        v.data = n.bVal ? 1ULL : 0ULL;
        break;
    case kJsonNumber:
        v.data = static_cast<uint64_t>(n.iVal);
        break;
    case kJsonString:
        v.b = allocJsonStr(n.sVal);
        break;
    case kJsonObject:
        v.b = n.obj ? n.obj : allocJsonObj();
        break;
    case kJsonArray:
        v.b = n.arr ? n.arr : allocJsonArr();
        break;
    default:
        break;
    }
    return v;
}

JsonNode qJsonValueToNode(const QJsonValue &v) noexcept {
    JsonNode n;
    n.kind = static_cast<JsonKind>(v.t);
    switch (n.kind) {
    case kJsonBool:
        n.bVal = (v.data != 0);
        break;
    case kJsonNumber:
        n.iVal = static_cast<int64_t>(v.data);
        break;
    case kJsonString:
        if (v.b) n.sVal = *static_cast<const std::string *>(v.b);
        break;
    case kJsonObject:
        n.obj = v.b ? static_cast<JsonObjImpl *>(v.b) : allocJsonObj();
        break;
    case kJsonArray:
        n.arr = v.b ? static_cast<JsonArrImpl *>(v.b) : allocJsonArr();
        break;
    default:
        break;
    }
    return n;
}

void skipWs(const char *&p, const char *end) noexcept {
    while (p < end && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')) ++p;
}

bool parseJsonString(const char *&p, const char *end, std::string &out) {
    if (p >= end || *p != '"') return false;
    ++p;
    out.clear();
    while (p < end) {
        char c = *p++;
        if (c == '"') return true;
        if (c == '\\' && p < end) {
            char e = *p++;
            switch (e) {
            case '"': out.push_back('"'); break;
            case '\\': out.push_back('\\'); break;
            case '/': out.push_back('/'); break;
            case 'b': out.push_back('\b'); break;
            case 'f': out.push_back('\f'); break;
            case 'n': out.push_back('\n'); break;
            case 'r': out.push_back('\r'); break;
            case 't': out.push_back('\t'); break;
            default: out.push_back(e); break;
            }
        } else {
            out.push_back(c);
        }
    }
    return false;
}

bool parseJsonValue(const char *&p, const char *end, JsonNode &out);

bool parseJsonObject(const char *&p, const char *end, JsonNode &out) {
    if (p >= end || *p != '{') return false;
    ++p;
    out = JsonNode{};
    out.kind = kJsonObject;
    out.obj = allocJsonObj();
    skipWs(p, end);
    if (p < end && *p == '}') { ++p; return true; }
    while (p < end) {
        skipWs(p, end);
        std::string key;
        if (!parseJsonString(p, end, key)) return false;
        skipWs(p, end);
        if (p >= end || *p != ':') return false;
        ++p;
        skipWs(p, end);
        JsonNode val;
        if (!parseJsonValue(p, end, val)) return false;
        out.obj->members[key] = val;
        skipWs(p, end);
        if (p < end && *p == ',') { ++p; continue; }
        if (p < end && *p == '}') { ++p; return true; }
        break;
    }
    return false;
}

bool parseJsonArray(const char *&p, const char *end, JsonNode &out) {
    if (p >= end || *p != '[') return false;
    ++p;
    out = JsonNode{};
    out.kind = kJsonArray;
    out.arr = allocJsonArr();
    skipWs(p, end);
    if (p < end && *p == ']') { ++p; return true; }
    while (p < end) {
        skipWs(p, end);
        JsonNode item;
        if (!parseJsonValue(p, end, item)) return false;
        out.arr->items.push_back(item);
        skipWs(p, end);
        if (p < end && *p == ',') { ++p; continue; }
        if (p < end && *p == ']') { ++p; return true; }
        break;
    }
    return false;
}

bool parseJsonValue(const char *&p, const char *end, JsonNode &out) {
    skipWs(p, end);
    if (p >= end) return false;
    if (*p == '{') return parseJsonObject(p, end, out);
    if (*p == '[') return parseJsonArray(p, end, out);
    if (*p == '"') {
        out = JsonNode{};
        out.kind = kJsonString;
        return parseJsonString(p, end, out.sVal);
    }
    if (end - p >= 4 && strncmp(p, "true", 4) == 0) {
        p += 4; out = JsonNode{}; out.kind = kJsonBool; out.bVal = true; return true;
    }
    if (end - p >= 5 && strncmp(p, "false", 5) == 0) {
        p += 5; out = JsonNode{}; out.kind = kJsonBool; out.bVal = false; return true;
    }
    if (end - p >= 4 && strncmp(p, "null", 4) == 0) {
        p += 4; out = JsonNode{}; out.kind = kJsonNull; return true;
    }
    if (*p == '-' || isdigit(static_cast<unsigned char>(*p))) {
        char *numEnd = nullptr;
        long long v = strtoll(p, &numEnd, 10);
        if (numEnd == p) return false;
        p = numEnd;
        if (p < end && *p == '.') {
            ++p;
            while (p < end && isdigit(static_cast<unsigned char>(*p))) ++p;
        }
        out = JsonNode{};
        out.kind = kJsonNumber;
        out.iVal = v;
        return true;
    }
    return false;
}

void dumpJsonEscaped(const std::string &s, std::string &out) {
    out.push_back('"');
    for (char c : s) {
        switch (c) {
        case '"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default: out.push_back(c); break;
        }
    }
    out.push_back('"');
}

void dumpJsonNode(const JsonNode &n, std::string &out) {
    switch (n.kind) {
    case kJsonBool:
        out += (n.bVal ? "true" : "false");
        break;
    case kJsonNumber: {
        char buf[32];
        snprintf(buf, sizeof(buf), "%lld", static_cast<long long>(n.iVal));
        out += buf;
        break;
    }
    case kJsonString:
        dumpJsonEscaped(n.sVal, out);
        break;
    case kJsonArray:
        out.push_back('[');
        if (n.arr) {
            for (size_t i = 0; i < n.arr->items.size(); ++i) {
                if (i > 0) out.push_back(',');
                dumpJsonNode(n.arr->items[i], out);
            }
        }
        out.push_back(']');
        break;
    case kJsonObject:
        out.push_back('{');
        if (n.obj) {
            bool first = true;
            for (const auto &kv : n.obj->members) {
                if (!first) out.push_back(',');
                first = false;
                dumpJsonEscaped(kv.first, out);
                out.push_back(':');
                dumpJsonNode(kv.second, out);
            }
        }
        out.push_back('}');
        break;
    default:
        out += "null";
        break;
    }
}

struct DataStreamImpl {
    QByteArray       *writeBa = nullptr;
    QByteArray        readCopy;
    size_t            pos = 0;
    int               byteOrder = QDataStream::BigEndian;
    int               status = QDataStream::Ok;
    bool              writable = false;
};

std::mutex g_dsMtx;
std::vector<std::unique_ptr<DataStreamImpl>> g_dataStreams;

DataStreamImpl *allocDataStream() {
    std::lock_guard<std::mutex> lk(g_dsMtx);
    g_dataStreams.push_back(std::make_unique<DataStreamImpl>());
    return g_dataStreams.back().get();
}

} // namespace

/* ============================================================================
 * QArrayData & shared_null_exref
 * ============================================================================ */
extern void *const shared_null_exref = &g_sharedNullBlob.hdr;
namespace qunlocking {
extern void *const shared_null_exref = &g_sharedNullBlob.hdr;
} // namespace qunlocking

QArrayData *QArrayData::sharedNull() noexcept {
    return &g_sharedNullBlob.hdr;
}

QArrayData *QArrayData::allocate(size_t objectSize, size_t /*alignment*/,
                                 size_t capacity, uint32_t /*options*/) noexcept {
    if (capacity == 0) {
        return &g_sharedNullBlob.hdr;
    }
    size_t byteCap = objectSize * capacity;
    return allocByteArrayData(nullptr, 0, static_cast<int>(byteCap));
}

void QArrayData::deallocate(QArrayData * /*data*/, size_t /*objectSize*/,
                            size_t /*alignment*/) noexcept {
    /* Managed by QtRuntimeArena */
}

/* ============================================================================
 * QByteRef
 * ============================================================================ */
QByteRef &QByteRef::operator=(char c) noexcept {
    auto *slot = reinterpret_cast<ByteRefSlot *>(this);
    if (slot && slot->owner) {
        (*slot->owner)[slot->idx] = c;
    }
    return *this;
}

QByteRef *QByteRef::operator_assign(QByteRef *self, char c) noexcept {
    if (self) *self = c;
    return self;
}

QByteRef::operator char() const noexcept {
    const auto *slot = reinterpret_cast<const ByteRefSlot *>(this);
    if (slot && slot->owner) {
        return slot->owner->at(slot->idx);
    }
    return '\0';
}

/* ============================================================================
 * QByteArray
 * ============================================================================ */
QByteArray::QByteArray(const char *data, int size) noexcept
    : d(allocByteArrayData(data, size)) {}

QByteArray::QByteArray(int size, char fill) noexcept
    : d(&g_sharedNullBlob.hdr) {
    if (size > 0) {
        QArrayData *h = allocByteArrayData(nullptr, size);
        memset(bytesOf(h), static_cast<unsigned char>(fill), static_cast<size_t>(size));
        bytesOf(h)[size] = '\0';
        d = h;
    }
}

QByteArray::QByteArray(QByteArray *self) noexcept
    : d(&g_sharedNullBlob.hdr) {
    if (self && self != this) {
        self->d = &g_sharedNullBlob.hdr;
    }
}

QByteArray::QByteArray(QByteArray *self, const char *data, int size) noexcept
    : d(allocByteArrayData(data, size)) {
    if (self && self != this) {
        self->d = d;
    }
}

QByteArray::QByteArray(QByteArray *self, const QByteArray *other) noexcept
    : d(other ? allocByteArrayData(other->constData(), other->size()) : &g_sharedNullBlob.hdr) {
    if (self && self != this) {
        self->d = d;
    }
}

int QByteArray::size() const noexcept {
    return hdrOf(d)->size;
}

char *QByteArray::data() noexcept {
    QArrayData *h = hdrOf(d);
    if (h == &g_sharedNullBlob.hdr) {
        /* Detach empty array to mutable 0-len buffer in case caller writes via data() */
        d = h;
    }
    return bytesOf(h);
}

const char *QByteArray::data() const noexcept {
    return cbytesOf(hdrOf(d));
}

const char *QByteArray::constData() const noexcept {
    return cbytesOf(hdrOf(d));
}

char QByteArray::back() const noexcept {
    int n = size();
    return (n > 0) ? constData()[n - 1] : '\0';
}

void QByteArray::clear() noexcept {
    d = &g_sharedNullBlob.hdr;
}

void QByteArray::resize(int newSize) noexcept {
    if (newSize <= 0) {
        d = &g_sharedNullBlob.hdr;
        return;
    }
    const int oldSize = size();
    const char *oldPtr = constData();
    QArrayData *h = allocByteArrayData(nullptr, newSize);
    char *dst = bytesOf(h);
    const int copyLen = (oldSize < newSize) ? oldSize : newSize;
    if (copyLen > 0) {
        memcpy(dst, oldPtr, static_cast<size_t>(copyLen));
    }
    if (newSize > copyLen) {
        memset(dst + copyLen, 0, static_cast<size_t>(newSize - copyLen));
    }
    dst[newSize] = '\0';
    d = h;
}

QByteArray &QByteArray::append(const QByteArray &other) noexcept {
    return append(other.constData(), other.size());
}

QByteArray &QByteArray::append(const char *str, int len) noexcept {
    if (len < 0) {
        len = str ? static_cast<int>(strlen(str)) : 0;
    }
    if (len <= 0) return *this;
    const int oldSize = size();
    QArrayData *h = allocByteArrayData(nullptr, oldSize + len);
    char *dst = bytesOf(h);
    if (oldSize > 0) {
        memcpy(dst, constData(), static_cast<size_t>(oldSize));
    }
    if (str) {
        memcpy(dst + oldSize, str, static_cast<size_t>(len));
    }
    dst[oldSize + len] = '\0';
    d = h;
    return *this;
}

QByteArray &QByteArray::append(char ch) noexcept {
    return append(&ch, 1);
}

bool QByteArray::startsWith(const QByteArray &prefix) const noexcept {
    int pLen = prefix.size();
    if (pLen == 0) return true;
    if (size() < pLen) return false;
    return memcmp(constData(), prefix.constData(), static_cast<size_t>(pLen)) == 0;
}

bool QByteArray::startsWith(const char *prefix) const noexcept {
    if (!prefix) return true;
    int pLen = static_cast<int>(strlen(prefix));
    if (size() < pLen) return false;
    return memcmp(constData(), prefix, static_cast<size_t>(pLen)) == 0;
}

QByteArray QByteArray::mid(int pos, int len) const noexcept {
    int n = size();
    if (pos < 0) {
        if (len >= 0) len += pos;
        pos = 0;
    }
    if (pos >= n || len == 0) return QByteArray();
    if (len < 0 || pos + len > n) len = n - pos;
    return QByteArray(constData() + pos, len);
}

QByteArray QByteArray::left(int len) const noexcept {
    if (len < 0) return *this;
    return mid(0, len);
}

QByteArray QByteArray::toHex() const noexcept {
    static const char kHex[] = "0123456789abcdef";
    const int n = size();
    if (n <= 0) return QByteArray();
    QArrayData *h = allocByteArrayData(nullptr, n * 2);
    char *dst = bytesOf(h);
    const auto *src = reinterpret_cast<const uint8_t *>(constData());
    for (int i = 0; i < n; ++i) {
        dst[i * 2]     = kHex[(src[i] >> 4) & 0xF];
        dst[i * 2 + 1] = kHex[src[i] & 0xF];
    }
    dst[n * 2] = '\0';
    QByteArray out;
    out.d = h;
    return out;
}

QByteArray QByteArray::toBase64() const noexcept {
    static const char kB64[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    const int n = size();
    if (n <= 0) return QByteArray();
    const int outLen = ((n + 2) / 3) * 4;
    QArrayData *h = allocByteArrayData(nullptr, outLen);
    char *dst = bytesOf(h);
    const auto *src = reinterpret_cast<const uint8_t *>(constData());
    int o = 0;
    for (int i = 0; i < n; i += 3) {
        uint32_t v = static_cast<uint32_t>(src[i]) << 16;
        if (i + 1 < n) v |= static_cast<uint32_t>(src[i + 1]) << 8;
        if (i + 2 < n) v |= static_cast<uint32_t>(src[i + 2]);
        dst[o++] = kB64[(v >> 18) & 0x3F];
        dst[o++] = kB64[(v >> 12) & 0x3F];
        dst[o++] = (i + 1 < n) ? kB64[(v >> 6) & 0x3F] : '=';
        dst[o++] = (i + 2 < n) ? kB64[v & 0x3F] : '=';
    }
    dst[o] = '\0';
    QByteArray out;
    out.d = h;
    return out;
}

MsvcStdString QByteArray::toStdString() const noexcept {
    MsvcStdString s;
    qunlocking_abi::msvcStrConstruct(&s, constData(), static_cast<size_t>(size()));
    return s;
}

char QByteArray::at(int i) const noexcept {
    int n = size();
    return (i >= 0 && i < n) ? constData()[i] : '\0';
}

char &QByteArray::operator[](int i) noexcept {
    static char s_dummy = '\0';
    if (i < 0) return s_dummy;
    if (i >= size()) {
        resize(i + 1);
    } else if (hdrOf(d)->ref != 1 || hdrOf(d) == &g_sharedNullBlob.hdr) {
        d = allocByteArrayData(constData(), size());
    }
    return bytesOf(hdrOf(d))[i];
}

char QByteArray::operator[](int i) const noexcept {
    return at(i);
}

bool QByteArray::operator==(const QByteArray &other) const noexcept {
    if (size() != other.size()) return false;
    return size() == 0 || memcmp(constData(), other.constData(), static_cast<size_t>(size())) == 0;
}

bool QByteArray::operator!=(const QByteArray &other) const noexcept {
    return !(*this == other);
}

QByteArray QByteArray::fromHex(const QByteArray &hexEncoded) noexcept {
    const char *src = hexEncoded.constData();
    const int n = hexEncoded.size();
    std::vector<char> tmp;
    tmp.reserve(static_cast<size_t>(n / 2 + 1));
    int hi = -1;
    for (int i = 0; i < n; ++i) {
        int nib = hexNibble(src[i]);
        if (nib < 0) continue;
        if (hi < 0) {
            hi = nib;
        } else {
            tmp.push_back(static_cast<char>((hi << 4) | nib));
            hi = -1;
        }
    }
    return QByteArray(tmp.data(), static_cast<int>(tmp.size()));
}

QByteArray QByteArray::fromRawData(const char *data, int size) noexcept {
    return QByteArray(data, size);
}

QByteArray QByteArray::fromStdString(const MsvcStdString &str) noexcept {
    return QByteArray(qunlocking_abi::msvcStrData(&str), static_cast<int>(str.size));
}

QByteArray QByteArray::number(int64_t n, int base) noexcept {
    char buf[72];
    bool neg = (base == 10 && n < 0);
    uint64_t u = neg ? (0ULL - static_cast<uint64_t>(n)) : static_cast<uint64_t>(n);
    formatUintBase(u, neg, base, buf, sizeof(buf));
    return QByteArray(buf, -1);
}

QByteArray QByteArray::number(uint64_t n, int base) noexcept {
    char buf[72];
    formatUintBase(n, false, base, buf, sizeof(buf));
    return QByteArray(buf, -1);
}

QByteArray QByteArray::number(int n, int base) noexcept {
    return number(static_cast<int64_t>(n), base);
}

QByteArray QByteArray::number(uint32_t n, int base) noexcept {
    return number(static_cast<uint64_t>(n), base);
}

uint32_t QByteArray::toULong(bool *ok, int base) const noexcept {
    const char *s = constData();
    if (size() == 0) {
        if (ok) *ok = false;
        return 0;
    }
    char *endPtr = nullptr;
    unsigned long val = strtoul(s, &endPtr, base);
    if (ok) *ok = (endPtr != s);
    return static_cast<uint32_t>(val);
}

QByteArray *QByteArray::fromRawData(QByteArray *out, const char *data, int size) noexcept {
    if (!out) {
        out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    }
    if (out) out->d = allocByteArrayData(data, size);
    return out;
}

void *QByteArray::fromStdString(const void *stdStr) noexcept {
    auto *out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out && stdStr) {
        const auto *ms = static_cast<const MsvcStdString *>(stdStr);
        out->d = allocByteArrayData(qunlocking_abi::msvcStrData(ms), static_cast<int>(ms->size));
    } else if (out) {
        out->d = &g_sharedNullBlob.hdr;
    }
    return out;
}

QByteArray *QByteArray::fromStdString(QByteArray *out, const void *stdStr) noexcept {
    if (!out) {
        out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    }
    if (out && stdStr) {
        const auto *ms = static_cast<const MsvcStdString *>(stdStr);
        out->d = allocByteArrayData(qunlocking_abi::msvcStrData(ms), static_cast<int>(ms->size));
    } else if (out) {
        out->d = &g_sharedNullBlob.hdr;
    }
    return out;
}

void *QByteArray::toStdString(const QByteArray *self) noexcept {
    auto *ms = static_cast<MsvcStdString *>(arena().allocZeroed(sizeof(MsvcStdString)));
    if (ms) {
        if (self) {
            qunlocking_abi::msvcStrConstruct(ms, self->constData(), static_cast<size_t>(self->size()));
        } else {
            qunlocking_abi::msvcStrInitEmpty(ms);
        }
    }
    return ms;
}

MsvcStdString *QByteArray::toStdString(const QByteArray *self, MsvcStdString *out) noexcept {
    if (!out) return static_cast<MsvcStdString *>(toStdString(self));
    if (self) {
        qunlocking_abi::msvcStrConstruct(out, self->constData(), static_cast<size_t>(self->size()));
    } else {
        qunlocking_abi::msvcStrInitEmpty(out);
    }
    return out;
}

QByteArray *QByteArray::toHex(const void *self) noexcept {
    auto *out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) {
        *out = self ? static_cast<const QByteArray *>(self)->toHex() : QByteArray();
    }
    return out;
}

QByteArray *QByteArray::toHex(const QByteArray *self, QByteArray *out) noexcept {
    if (!out) return toHex(static_cast<const void *>(self));
    *out = self ? self->toHex() : QByteArray();
    return out;
}

char *QByteArray::data(QByteArray *self) noexcept {
    return self ? self->data() : bytesOf(&g_sharedNullBlob.hdr);
}

const char *QByteArray::constData(const QByteArray *self) noexcept {
    return self ? self->constData() : cbytesOf(&g_sharedNullBlob.hdr);
}

void QByteArray::clear(QByteArray *self) noexcept {
    if (self) self->clear();
}

void QByteArray::resize(QByteArray *self, int newSize) noexcept {
    if (self) self->resize(newSize);
}

char QByteArray::back(const QByteArray *self) noexcept {
    return self ? self->back() : '\0';
}

QByteArray *QByteArray::append(QByteArray *self, const char *data, int len) noexcept {
    if (self) self->append(data, len);
    return self;
}

QByteArray *QByteArray::append(QByteArray *self, const QByteArray *other) noexcept {
    if (self && other) self->append(*other);
    return self;
}

QByteArray *QByteArray::append(QByteArray *self, char ch) noexcept {
    if (self) self->append(ch);
    return self;
}

QByteArray *QByteArray::mid(const QByteArray *self, QByteArray *out, int pos, int len) noexcept {
    if (!out) out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) *out = self ? self->mid(pos, len) : QByteArray();
    return out;
}

QByteArray *QByteArray::left(const QByteArray *self, QByteArray *out, int len) noexcept {
    if (!out) out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) *out = self ? self->left(len) : QByteArray();
    return out;
}

bool QByteArray::startsWith(const QByteArray *self, const char *prefix) noexcept {
    return self ? self->startsWith(prefix) : false;
}

QByteRef *QByteArray::indexRef(QByteArray *self, int idx) noexcept {
    auto *slot = static_cast<ByteRefSlot *>(arena().allocZeroed(sizeof(ByteRefSlot)));
    if (slot) {
        slot->owner = self;
        slot->idx   = idx;
    }
    return reinterpret_cast<QByteRef *>(slot);
}

int64_t *QByteArray::operator_void_const____ptr64(const QByteArray *self) noexcept {
    return self ? reinterpret_cast<int64_t *>(const_cast<char *>(self->constData())) : nullptr;
}

/* ============================================================================
 * QString & QStringView (UTF-8 backed in QArrayData for compact stand-in)
 * ============================================================================ */
QString::QString(const char *latin1) noexcept
    : d(allocByteArrayData(latin1, -1)) {}

QString::QString(QString *self) noexcept
    : d(&g_sharedNullBlob.hdr) {
    if (self && self != this) self->d = &g_sharedNullBlob.hdr;
}

QString::QString(QString *self, const QString *other) noexcept
    : d(other ? allocByteArrayData(cbytesOf(hdrOf(other->d)), hdrOf(other->d)->size)
              : &g_sharedNullBlob.hdr) {
    if (self && self != this) self->d = d;
}

int QString::size() const noexcept {
    return hdrOf(d)->size;
}

bool QString::isEmpty() const noexcept {
    return size() == 0;
}

QByteArray QString::toUtf8() const noexcept {
    return QByteArray(cbytesOf(hdrOf(d)), hdrOf(d)->size);
}

QByteArray QString::toLatin1() const noexcept {
    return toUtf8();
}

MsvcStdString QString::toStdString() const noexcept {
    MsvcStdString s;
    qunlocking_abi::msvcStrConstruct(&s, cbytesOf(hdrOf(d)), static_cast<size_t>(hdrOf(d)->size));
    return s;
}

int QString::toInt(bool *ok, int base) const noexcept {
    return static_cast<int>(toLongLong(ok, base));
}

uint32_t QString::toUInt(bool *ok, int base) const noexcept {
    return static_cast<uint32_t>(toULongLong(ok, base));
}

int64_t QString::toLongLong(bool *ok, int base) const noexcept {
    const char *s = cbytesOf(hdrOf(d));
    if (size() == 0) {
        if (ok) *ok = false;
        return 0;
    }
    char *endPtr = nullptr;
    long long v = strtoll(s, &endPtr, base);
    if (ok) *ok = (endPtr != s);
    return static_cast<int64_t>(v);
}

uint64_t QString::toULongLong(bool *ok, int base) const noexcept {
    const char *s = cbytesOf(hdrOf(d));
    if (size() == 0) {
        if (ok) *ok = false;
        return 0;
    }
    char *endPtr = nullptr;
    unsigned long long v = strtoull(s, &endPtr, base);
    if (ok) *ok = (endPtr != s);
    return static_cast<uint64_t>(v);
}

QString QString::arg(const QString &a, int fieldWidth, char fillChar) const noexcept {
    std::string src(cbytesOf(hdrOf(d)), static_cast<size_t>(size()));
    std::string rep(cbytesOf(hdrOf(a.d)), static_cast<size_t>(a.size()));
    if (fieldWidth > static_cast<int>(rep.size())) {
        rep.insert(0, static_cast<size_t>(fieldWidth) - rep.size(), fillChar);
    } else if (fieldWidth < 0 && -fieldWidth > static_cast<int>(rep.size())) {
        rep.append(static_cast<size_t>(-fieldWidth) - rep.size(), fillChar);
    }
    /* Find lowest %1..%9 placeholder */
    size_t bestPos = std::string::npos;
    int bestNum = 100;
    for (size_t i = 0; i + 1 < src.size(); ++i) {
        if (src[i] == '%' && src[i + 1] >= '1' && src[i + 1] <= '9') {
            int num = src[i + 1] - '0';
            if (num < bestNum) {
                bestNum = num;
                bestPos = i;
            }
        }
    }
    if (bestPos != std::string::npos) {
        src.replace(bestPos, 2, rep);
    }
    return fromUtf8(src.data(), static_cast<int>(src.size()));
}

QString QString::arg(uint64_t a, int fieldWidth, int base, char fillChar) const noexcept {
    return arg(QString::fromUtf8(QByteArray::number(a, base)), fieldWidth, fillChar);
}

QString QString::arg(int64_t a, int fieldWidth, int base, char fillChar) const noexcept {
    return arg(number(a, base), fieldWidth, fillChar);
}

QString &QString::append(const QString &other) noexcept {
    QByteArray cur = toUtf8();
    cur.append(cbytesOf(hdrOf(other.d)), other.size());
    d = cur.d;
    return *this;
}

QString &QString::append(const char *str) noexcept {
    QByteArray cur = toUtf8();
    cur.append(str, -1);
    d = cur.d;
    return *this;
}

bool QString::operator==(const QString &other) const noexcept {
    if (size() != other.size()) return false;
    return size() == 0 || memcmp(cbytesOf(hdrOf(d)), cbytesOf(hdrOf(other.d)), static_cast<size_t>(size())) == 0;
}

bool QString::operator==(const char *lit) const noexcept {
    if (!lit) return size() == 0;
    size_t n = strlen(lit);
    return static_cast<size_t>(size()) == n && (n == 0 || memcmp(cbytesOf(hdrOf(d)), lit, n) == 0);
}

bool QString::operator!=(const QString &other) const noexcept {
    return !(*this == other);
}

bool QString::operator<(const QString &other) const noexcept {
    int n1 = size();
    int n2 = other.size();
    int cmp = memcmp(cbytesOf(hdrOf(d)), cbytesOf(hdrOf(other.d)), static_cast<size_t>(n1 < n2 ? n1 : n2));
    return (cmp != 0) ? (cmp < 0) : (n1 < n2);
}

QString QString::fromLatin1(const char *str, int size) noexcept {
    QString s;
    s.d = allocByteArrayData(str, size);
    return s;
}

QString QString::fromUtf8(const char *str, int size) noexcept {
    QString s;
    s.d = allocByteArrayData(str, size);
    return s;
}

QString QString::fromUtf8(const QByteArray &ba) noexcept {
    return fromUtf8(ba.constData(), ba.size());
}

QString QString::fromStdString(const MsvcStdString &str) noexcept {
    return fromUtf8(qunlocking_abi::msvcStrData(&str), static_cast<int>(str.size));
}

QString QString::asprintf(const char *cformat, ...) noexcept {
    if (!cformat) return QString();
    char stackBuf[512];
    va_list ap;
    va_start(ap, cformat);
    int n = vsnprintf(stackBuf, sizeof(stackBuf), cformat, ap);
    va_end(ap);
    if (n >= 0 && static_cast<size_t>(n) < sizeof(stackBuf)) {
        return fromUtf8(stackBuf, n);
    }
    if (n > 0) {
        std::vector<char> dyn(static_cast<size_t>(n) + 1);
        va_start(ap, cformat);
        vsnprintf(dyn.data(), dyn.size(), cformat, ap);
        va_end(ap);
        return fromUtf8(dyn.data(), n);
    }
    return QString();
}

QString QString::number(int n, int base) noexcept {
    return number(static_cast<int64_t>(n), base);
}

QString QString::number(uint32_t n, int base) noexcept {
    return QString::fromUtf8(QByteArray::number(static_cast<uint64_t>(n), base));
}

QString QString::number(int64_t n, int base) noexcept {
    QByteArray ba = QByteArray::number(n, base);
    QString s;
    s.d = ba.d;
    return s;
}

QString QString::number(uint64_t n, int base) noexcept {
    QByteArray ba = QByteArray::number(n, base);
    QString s;
    s.d = ba.d;
    return s;
}

QTypedArrayData *QString::fromAscii_helper(const char *str, int size) noexcept {
    auto *out = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (out) out->d = allocByteArrayData(str, size);
    return out;
}

QString *QString::fromStdString(QString *out, const void *stdStr) noexcept {
    if (!out) out = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (out && stdStr) {
        const auto *ms = static_cast<const MsvcStdString *>(stdStr);
        out->d = allocByteArrayData(qunlocking_abi::msvcStrData(ms), static_cast<int>(ms->size));
    } else if (out) {
        out->d = &g_sharedNullBlob.hdr;
    }
    return out;
}

QString *QString::fromUtf8(QString *out, const char *str, int size) noexcept {
    if (!out) out = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (out) out->d = allocByteArrayData(str, size);
    return out;
}

QByteArray *QString::toUtf8(const QString *self, QByteArray *out) noexcept {
    if (!out) out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) *out = self ? self->toUtf8() : QByteArray();
    return out;
}

int64_t QString::toLongLong(const QString *self, bool *ok, int base) noexcept {
    return self ? self->toLongLong(ok, base) : 0;
}

QString *QString::number(uint64_t sretSlot, int n, int base) noexcept {
    QString *out = reinterpret_cast<QString *>(static_cast<uintptr_t>(sretSlot));
    if (!out) out = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (out) *out = number(n, base);
    return out;
}

QString QStringView::number(int64_t n, int base) noexcept {
    return QString::number(n, base);
}

QString QStringView::number(uint64_t n, int base) noexcept {
    return QString::fromUtf8(QByteArray::number(n, base));
}

/* ============================================================================
 * QUuid (16-byte UUID)
 * ============================================================================ */
namespace {

void parseUuidText(const char *s, uint8_t out16[16]) noexcept {
    memset(out16, 0, 16);
    if (!s) return;
    uint8_t nibbles[32];
    int count = 0;
    for (const char *p = s; *p && count < 32; ++p) {
        int nib = hexNibble(*p);
        if (nib >= 0) nibbles[count++] = static_cast<uint8_t>(nib);
    }
    for (int i = 0; i + 1 < count; i += 2) {
        out16[i / 2] = static_cast<uint8_t>((nibbles[i] << 4) | nibbles[i + 1]);
    }
    /* Match Qt QUuid internal layout (uint32 l, uint16 w1, uint16 w2 in host LE, rest BE bytes) */
    uint32_t l = (static_cast<uint32_t>(out16[0]) << 24) |
                 (static_cast<uint32_t>(out16[1]) << 16) |
                 (static_cast<uint32_t>(out16[2]) << 8)  |
                 static_cast<uint32_t>(out16[3]);
    uint16_t w1 = static_cast<uint16_t>((out16[4] << 8) | out16[5]);
    uint16_t w2 = static_cast<uint16_t>((out16[6] << 8) | out16[7]);
    memcpy(out16 + 0, &l, 4);
    memcpy(out16 + 4, &w1, 2);
    memcpy(out16 + 6, &w2, 2);
}

} // namespace

QUuid::QUuid(uint32_t l, uint16_t w1, uint16_t w2,
             uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4,
             uint8_t b5, uint8_t b6, uint8_t b7, uint8_t b8) noexcept
    : data0(0), data1(0) {
    uint8_t raw[16];
    memcpy(raw + 0, &l, 4);
    memcpy(raw + 4, &w1, 2);
    memcpy(raw + 6, &w2, 2);
    raw[8] = b1; raw[9] = b2; raw[10] = b3; raw[11] = b4;
    raw[12] = b5; raw[13] = b6; raw[14] = b7; raw[15] = b8;
    memcpy(this, raw, 16);
}

QUuid::QUuid(const QString &text) noexcept : data0(0), data1(0) {
    uint8_t raw[16];
    parseUuidText(cbytesOf(hdrOf(text.d)), raw);
    memcpy(this, raw, 16);
}

QUuid::QUuid(const char *text) noexcept : data0(0), data1(0) {
    uint8_t raw[16];
    parseUuidText(text, raw);
    memcpy(this, raw, 16);
}

QUuid::QUuid(const QByteArray &ba) noexcept : data0(0), data1(0) {
    uint8_t raw[16];
    parseUuidText(ba.constData(), raw);
    memcpy(this, raw, 16);
}

QByteArray QUuid::toRfc4122() const noexcept {
    uint8_t raw[16];
    memcpy(raw, this, 16);
    uint32_t l; uint16_t w1, w2;
    memcpy(&l, raw, 4);
    memcpy(&w1, raw + 4, 2);
    memcpy(&w2, raw + 6, 2);
    uint8_t rfc[16];
    rfc[0] = static_cast<uint8_t>(l >> 24);
    rfc[1] = static_cast<uint8_t>(l >> 16);
    rfc[2] = static_cast<uint8_t>(l >> 8);
    rfc[3] = static_cast<uint8_t>(l);
    rfc[4] = static_cast<uint8_t>(w1 >> 8);
    rfc[5] = static_cast<uint8_t>(w1);
    rfc[6] = static_cast<uint8_t>(w2 >> 8);
    rfc[7] = static_cast<uint8_t>(w2);
    memcpy(rfc + 8, raw + 8, 8);
    return QByteArray(reinterpret_cast<const char *>(rfc), 16);
}

QString QUuid::toString() const noexcept {
    QByteArray rfc = toRfc4122();
    const auto *b = reinterpret_cast<const uint8_t *>(rfc.constData());
    return QString::asprintf(
        "{%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x}",
        b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7],
        b[8], b[9], b[10], b[11], b[12], b[13], b[14], b[15]);
}

QByteArray *QUuid::toRfc4122(const QUuid *self, QByteArray *out) noexcept {
    if (!out) out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) *out = self ? self->toRfc4122() : QByteArray(16, '\0');
    return out;
}

QString *QUuid::toString(const QUuid *self, QString *out) noexcept {
    if (!out) out = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (out) *out = self ? self->toString() : QString();
    return out;
}

/* ============================================================================
 * QVariant (types: 0 = Invalid, 1 = Bool, 2 = Int, 10 = String, 12 = ByteArray)
 * ============================================================================ */
QVariant::QVariant(bool b) noexcept : data(b ? 1ULL : 0ULL), type(1), flags(0) {}
QVariant::QVariant(int i) noexcept : data(static_cast<uint64_t>(static_cast<int64_t>(i))), type(2), flags(0) {}
QVariant::QVariant(const QByteArray &ba) noexcept
    : data(reinterpret_cast<uintptr_t>(ba.d)), type(12), flags(0) {}
QVariant::QVariant(const QString &s) noexcept
    : data(reinterpret_cast<uintptr_t>(s.d)), type(10), flags(0) {}

bool QVariant::isValid() const noexcept { return type != 0; }
bool QVariant::isNull() const noexcept  { return type == 0; }

bool QVariant::toBool() const noexcept {
    if (type == 1 || type == 2) return data != 0;
    if (type == 10 || type == 12) {
        QString s; s.d = reinterpret_cast<void *>(static_cast<uintptr_t>(data));
        return s == "true" || s == "1";
    }
    return false;
}

int QVariant::toInt(bool *ok) const noexcept {
    if (type == 2 || type == 1) {
        if (ok) *ok = true;
        return static_cast<int>(static_cast<int64_t>(data));
    }
    if (type == 10 || type == 12) {
        QString s; s.d = reinterpret_cast<void *>(static_cast<uintptr_t>(data));
        return s.toInt(ok, 10);
    }
    if (ok) *ok = false;
    return 0;
}

QByteArray QVariant::toByteArray() const noexcept {
    if (type == 12 || type == 10) {
        QByteArray ba;
        ba.d = reinterpret_cast<void *>(static_cast<uintptr_t>(data));
        if (!ba.d) ba.d = &g_sharedNullBlob.hdr;
        return ba;
    }
    if (type == 2) return QByteArray::number(static_cast<int>(data));
    if (type == 1) return QByteArray(data ? "true" : "false");
    return QByteArray();
}

QString QVariant::toString() const noexcept {
    if (type == 10 || type == 12) {
        QString s;
        s.d = reinterpret_cast<void *>(static_cast<uintptr_t>(data));
        if (!s.d) s.d = &g_sharedNullBlob.hdr;
        return s;
    }
    if (type == 2) return QString::number(static_cast<int>(data));
    if (type == 1) return QString(data ? "true" : "false");
    return QString();
}

QByteArray *QVariant::toByteArray(const QVariant *self, QByteArray *out) noexcept {
    if (!out) out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) *out = self ? self->toByteArray() : QByteArray();
    return out;
}

QString *QVariant::toString(const QVariant *self, QString *out) noexcept {
    if (!out) out = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (out) *out = self ? self->toString() : QString();
    return out;
}

/* ============================================================================
 * QJsonArray / QJsonValue / QJsonObject / QJsonDocument
 * ============================================================================ */
int QJsonArray::size() const noexcept {
    const auto *impl = static_cast<const JsonArrImpl *>(a ? a : d);
    return impl ? static_cast<int>(impl->items.size()) : 0;
}

bool QJsonArray::isEmpty() const noexcept {
    return size() == 0;
}

QJsonValue QJsonArray::at(int i) const noexcept {
    const auto *impl = static_cast<const JsonArrImpl *>(a ? a : d);
    if (!impl || i < 0 || static_cast<size_t>(i) >= impl->items.size()) {
        QJsonValue undef;
        undef.t = kJsonUndefined;
        return undef;
    }
    return nodeToQJsonValue(impl->items[static_cast<size_t>(i)]);
}

QJsonValue QJsonArray::operator[](int i) const noexcept {
    return at(i);
}

QJsonValue::QJsonValue(int v) noexcept
    : data(static_cast<uint64_t>(static_cast<int64_t>(v))), b(nullptr), t(kJsonNumber), pad(0) {}

QJsonValue::QJsonValue(bool v) noexcept
    : data(v ? 1ULL : 0ULL), b(nullptr), t(kJsonBool), pad(0) {}

QJsonValue::QJsonValue(const QString &s) noexcept
    : data(0), b(allocJsonStr(std::string(cbytesOf(hdrOf(s.d)), static_cast<size_t>(s.size())))),
      t(kJsonString), pad(0) {}

QJsonValue::QJsonValue(const char *s) noexcept
    : data(0), b(allocJsonStr(s ? std::string(s) : std::string())),
      t(kJsonString), pad(0) {}

QJsonValue::QJsonValue(const QJsonObject &obj) noexcept
    : data(0), b(obj.o ? obj.o : (obj.d ? obj.d : allocJsonObj())),
      t(kJsonObject), pad(0) {}

QJsonValue::QJsonValue(const QJsonArray &arr) noexcept
    : data(0), b(arr.a ? arr.a : (arr.d ? arr.d : allocJsonArr())),
      t(kJsonArray), pad(0) {}

bool QJsonValue::isUndefined() const noexcept { return t == kJsonUndefined; }
bool QJsonValue::isNull() const noexcept      { return t == kJsonNull; }
bool QJsonValue::isObject() const noexcept    { return t == kJsonObject; }
bool QJsonValue::isArray() const noexcept     { return t == kJsonArray; }

bool QJsonValue::toBool(bool defaultValue) const noexcept {
    return (t == kJsonBool) ? (data != 0) : defaultValue;
}

int QJsonValue::toInt(int defaultValue) const noexcept {
    return (t == kJsonNumber) ? static_cast<int>(static_cast<int64_t>(data)) : defaultValue;
}

QString QJsonValue::toString(const QString &defaultValue) const noexcept {
    if (t == kJsonString && b) {
        const auto *s = static_cast<const std::string *>(b);
        return QString::fromUtf8(s->data(), static_cast<int>(s->size()));
    }
    return defaultValue;
}

QJsonObject QJsonValue::toObject() const noexcept {
    QJsonObject obj;
    if (t == kJsonObject && b) {
        obj.d = b;
        obj.o = b;
    }
    return obj;
}

QJsonArray QJsonValue::toArray() const noexcept {
    QJsonArray arr;
    if (t == kJsonArray && b) {
        arr.d = b;
        arr.a = b;
    }
    return arr;
}

QVariant QJsonValue::toVariant() const noexcept {
    if (t == kJsonBool)   return QVariant(data != 0);
    if (t == kJsonNumber) return QVariant(static_cast<int>(static_cast<int64_t>(data)));
    if (t == kJsonString) return QVariant(toString());
    return QVariant();
}

bool QJsonObject::isEmpty() const noexcept {
    const auto *impl = static_cast<const JsonObjImpl *>(o ? o : d);
    return !impl || impl->members.empty();
}

bool QJsonObject::contains(const QString &key) const noexcept {
    const auto *impl = static_cast<const JsonObjImpl *>(o ? o : d);
    if (!impl) return false;
    std::string k(cbytesOf(hdrOf(key.d)), static_cast<size_t>(key.size()));
    return impl->members.find(k) != impl->members.end();
}

bool QJsonObject::contains(const char *key) const noexcept {
    const auto *impl = static_cast<const JsonObjImpl *>(o ? o : d);
    if (!impl || !key) return false;
    return impl->members.find(key) != impl->members.end();
}

QJsonValue QJsonObject::value(const QString &key) const noexcept {
    const auto *impl = static_cast<const JsonObjImpl *>(o ? o : d);
    if (!impl) {
        QJsonValue u; u.t = kJsonUndefined; return u;
    }
    std::string k(cbytesOf(hdrOf(key.d)), static_cast<size_t>(key.size()));
    auto it = impl->members.find(k);
    if (it == impl->members.end()) {
        QJsonValue u; u.t = kJsonUndefined; return u;
    }
    return nodeToQJsonValue(it->second);
}

QJsonValue QJsonObject::value(const char *key) const noexcept {
    const auto *impl = static_cast<const JsonObjImpl *>(o ? o : d);
    if (!impl || !key) {
        QJsonValue u; u.t = kJsonUndefined; return u;
    }
    auto it = impl->members.find(key);
    if (it == impl->members.end()) {
        QJsonValue u; u.t = kJsonUndefined; return u;
    }
    return nodeToQJsonValue(it->second);
}

void QJsonObject::insert(const QString &key, const QJsonValue &val) noexcept {
    auto *impl = static_cast<JsonObjImpl *>(o ? o : d);
    if (!impl) {
        impl = allocJsonObj();
        d = impl;
        o = impl;
    }
    std::string k(cbytesOf(hdrOf(key.d)), static_cast<size_t>(key.size()));
    impl->members[k] = qJsonValueToNode(val);
}

void QJsonObject::insert(const char *key, const QJsonValue &val) noexcept {
    insert(QString::fromUtf8(key ? key : "", -1), val);
}

QJsonValue QJsonObject::operator[](const QString &key) const noexcept {
    return value(key);
}

QJsonValue QJsonObject::operator[](const char *key) const noexcept {
    return value(key);
}

namespace {
struct JsonDocImpl {
    JsonNode root;
};
std::vector<std::unique_ptr<JsonDocImpl>> g_jsonDocs;
JsonDocImpl *allocJsonDoc(const JsonNode &r) {
    std::lock_guard<std::mutex> lk(g_jsonMtx);
    auto doc = std::make_unique<JsonDocImpl>();
    doc->root = r;
    g_jsonDocs.push_back(std::move(doc));
    return g_jsonDocs.back().get();
}
} // namespace

QJsonDocument::QJsonDocument(const QJsonObject &object) noexcept {
    JsonNode r;
    r.kind = kJsonObject;
    r.obj = static_cast<JsonObjImpl *>(object.o ? object.o : object.d);
    if (!r.obj) r.obj = allocJsonObj();
    d = allocJsonDoc(r);
}

QJsonDocument::QJsonDocument(const QJsonArray &array) noexcept {
    JsonNode r;
    r.kind = kJsonArray;
    r.arr = static_cast<JsonArrImpl *>(array.a ? array.a : array.d);
    if (!r.arr) r.arr = allocJsonArr();
    d = allocJsonDoc(r);
}

bool QJsonDocument::isNull() const noexcept {
    return d == nullptr;
}

bool QJsonDocument::isObject() const noexcept {
    return d && static_cast<const JsonDocImpl *>(d)->root.kind == kJsonObject;
}

QJsonObject QJsonDocument::object() const noexcept {
    QJsonObject obj;
    if (isObject()) {
        auto *impl = static_cast<const JsonDocImpl *>(d)->root.obj;
        obj.d = impl;
        obj.o = impl;
    }
    return obj;
}

QByteArray QJsonDocument::toJson(JsonFormat /*format*/) const noexcept {
    if (!d) return QByteArray();
    std::string out;
    dumpJsonNode(static_cast<const JsonDocImpl *>(d)->root, out);
    return QByteArray(out.data(), static_cast<int>(out.size()));
}

QJsonDocument QJsonDocument::fromJson(const QByteArray &json, void * /*error*/) noexcept {
    QJsonDocument doc;
    const char *p = json.constData();
    const char *end = p + json.size();
    JsonNode root;
    if (parseJsonValue(p, end, root)) {
        doc.d = allocJsonDoc(root);
    }
    return doc;
}

/* ============================================================================
 * QDataStream & part2_detail::QDataStreamStandIn / QByteArrayStandIn
 * ============================================================================ */
QDataStream::QDataStream(QByteArray *ba, int openMode) noexcept {
    auto *impl = allocDataStream();
    impl->writeBa  = ba;
    impl->writable = (openMode != QIODevice::ReadOnly);
    if (ba) impl->readCopy = *ba;
    d = impl;
}

QDataStream::QDataStream(const QByteArray &ba) noexcept {
    auto *impl = allocDataStream();
    impl->readCopy = ba;
    impl->writable = false;
    d = impl;
}

void QDataStream::setByteOrder(int order) noexcept {
    if (d) static_cast<DataStreamImpl *>(d)->byteOrder = order;
}

int QDataStream::status() const noexcept {
    return d ? static_cast<const DataStreamImpl *>(d)->status : ReadCorruptData;
}

int QDataStream::writeRawData(const char *data, int len) noexcept {
    if (!d || len < 0) return -1;
    auto *impl = static_cast<DataStreamImpl *>(d);
    if (!impl->writeBa) return -1;
    if (len > 0 && data) {
        impl->writeBa->append(data, len);
    } else if (len > 0) {
        impl->writeBa->append(QByteArray(len, '\0'));
    }
    return len;
}

int QDataStream::readRawData(char *data, int len) noexcept {
    if (!d || len < 0) return -1;
    auto *impl = static_cast<DataStreamImpl *>(d);
    const size_t avail = static_cast<size_t>(impl->readCopy.size());
    if (impl->pos + static_cast<size_t>(len) > avail) {
        impl->status = ReadPastEnd;
        size_t rem = (impl->pos < avail) ? (avail - impl->pos) : 0;
        if (rem > 0 && data) {
            memcpy(data, impl->readCopy.constData() + impl->pos, rem);
        }
        impl->pos = avail;
        return static_cast<int>(rem);
    }
    if (len > 0 && data) {
        memcpy(data, impl->readCopy.constData() + impl->pos, static_cast<size_t>(len));
    }
    impl->pos += static_cast<size_t>(len);
    return len;
}

bool QDataStream::atEnd() const noexcept {
    if (!d) return true;
    const auto *impl = static_cast<const DataStreamImpl *>(d);
    return impl->pos >= static_cast<size_t>(impl->readCopy.size());
}

namespace qunlocking {
namespace part2_detail {

struct QByteArrayStandIn {
    static void initEmpty(QByteArray *ba);
    static void destroy(QByteArray *ba);
    static QByteArray *fromRawData(QByteArray *out, const char *data, int len);
    static QByteArray *fromStdString(QByteArray *out, const MsvcStdString *str);
    static MsvcStdString *toStdString(const QByteArray *ba, MsvcStdString *out);
};

struct QDataStreamStandIn {
    static void initRead(QDataStream *ds, const QByteArray *ba);
    static void initWrite(QDataStream *ds, QByteArray *ba, int mode);
    static void destroy(QDataStream *ds);
    static void setByteOrder(QDataStream *ds, int order);
    static int  status(const QDataStream *ds);
    static QDataStream *readInt8(QDataStream *ds, char *out);
    static QDataStream *readInt32(QDataStream *ds, int *out);
    static int  readRawData(QDataStream *ds, char *buf, int len);
    static int  writeRawData(QDataStream *ds, const char *buf, int len);
};

void QByteArrayStandIn::initEmpty(QByteArray *ba) {
    if (ba) ba->d = &g_sharedNullBlob.hdr;
}
void QByteArrayStandIn::destroy(QByteArray *ba) {
    if (ba) ba->d = &g_sharedNullBlob.hdr;
}
QByteArray *QByteArrayStandIn::fromRawData(QByteArray *out, const char *data, int len) {
    return QByteArray::fromRawData(out, data, len);
}
QByteArray *QByteArrayStandIn::fromStdString(QByteArray *out, const MsvcStdString *str) {
    return QByteArray::fromStdString(out, str);
}
MsvcStdString *QByteArrayStandIn::toStdString(const QByteArray *ba, MsvcStdString *out) {
    return QByteArray::toStdString(ba, out);
}

void QDataStreamStandIn::initRead(QDataStream *ds, const QByteArray *ba) {
    if (ds) new (ds) QDataStream(ba ? *ba : QByteArray());
}
void QDataStreamStandIn::initWrite(QDataStream *ds, QByteArray *ba, int mode) {
    if (ds) new (ds) QDataStream(ba, mode);
}
void QDataStreamStandIn::destroy(QDataStream *ds) {
    if (ds) ds->d = nullptr;
}
void QDataStreamStandIn::setByteOrder(QDataStream *ds, int order) {
    if (ds) ds->setByteOrder(order);
}
int QDataStreamStandIn::status(const QDataStream *ds) {
    return ds ? ds->status() : QDataStream::ReadCorruptData;
}
QDataStream *QDataStreamStandIn::readInt8(QDataStream *ds, char *out) {
    if (ds && out) {
        char b = 0;
        if (ds->readRawData(&b, 1) == 1) *out = b;
    }
    return ds;
}
QDataStream *QDataStreamStandIn::readInt32(QDataStream *ds, int *out) {
    if (ds && out) {
        uint8_t b[4] = {0};
        if (ds->readRawData(reinterpret_cast<char *>(b), 4) == 4) {
            int order = ds->d ? static_cast<DataStreamImpl *>(ds->d)->byteOrder : QDataStream::BigEndian;
            uint32_t v = (order == QDataStream::LittleEndian)
                ? (static_cast<uint32_t>(b[0]) | (static_cast<uint32_t>(b[1]) << 8) |
                   (static_cast<uint32_t>(b[2]) << 16) | (static_cast<uint32_t>(b[3]) << 24))
                : ((static_cast<uint32_t>(b[0]) << 24) | (static_cast<uint32_t>(b[1]) << 16) |
                   (static_cast<uint32_t>(b[2]) << 8) | static_cast<uint32_t>(b[3]));
            *out = static_cast<int>(v);
        }
    }
    return ds;
}
int QDataStreamStandIn::readRawData(QDataStream *ds, char *buf, int len) {
    return ds ? ds->readRawData(buf, len) : -1;
}
int QDataStreamStandIn::writeRawData(QDataStream *ds, const char *buf, int len) {
    return ds ? ds->writeRawData(buf, len) : -1;
}

} // namespace part2_detail
} // namespace qunlocking

/* ============================================================================
 * QCryptographicHash
 * ============================================================================ */
QByteArray QCryptographicHash::hash(const QByteArray &data, int method) noexcept {
    qunlocking_cng::HashAlg alg = qunlocking_cng::kHashSha256;
    switch (method) {
    case Md4:    alg = qunlocking_cng::kHashMd4;    break;
    case Md5:    alg = qunlocking_cng::kHashMd5;    break;
    case Sha1:   alg = qunlocking_cng::kHashSha1;   break;
    case Sha256: alg = qunlocking_cng::kHashSha256; break;
    case Sha384: alg = qunlocking_cng::kHashSha384; break;
    case Sha512: alg = qunlocking_cng::kHashSha512; break;
    default:     alg = qunlocking_cng::kHashSha256; break;
    }
    const size_t dlen = qunlocking_cng::hashDigestSize(alg);
    uint8_t digest[64] = {0};
    if (!qunlocking_cng::computeHash(alg, data.constData(),
                                     static_cast<size_t>(data.size()),
                                     digest, sizeof(digest))) {
        return QByteArray();
    }
    return QByteArray(reinterpret_cast<const char *>(digest), static_cast<int>(dlen));
}

QByteArray *QCryptographicHash::hash(QByteArray *out, const QByteArray &data, int method) noexcept {
    if (!out) out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) *out = hash(data, method);
    return out;
}

QByteArray *QCryptographicHash::hash(QByteArray *out, const QByteArray *data, int method) noexcept {
    return hash(out, data ? *data : QByteArray(), method);
}

QByteArray *QCryptographicHash::hash(QByteArray *out, const void *ghidraArg) noexcept {
    const auto *ba = static_cast<const QByteArray *>(ghidraArg);
    return hash(out, ba ? *ba : QByteArray(), Sha256);
}

/* ============================================================================
 * QListData / QMapDataBase / QHashData
 * ============================================================================ */
QListData::Data QListData::shared_null = { -1, 0, 0, 0, { nullptr } };
QMapDataBase    QMapDataBase::shared_null = { -1, 0, 0, { 0, nullptr, nullptr }, &QMapDataBase::shared_null.header };
QHashData       QHashData::shared_null = { nullptr, nullptr, -1, 0, 0, 0, 0, 0, 0 };

int QListData::size() const noexcept {
    return d ? (d->end - d->begin) : 0;
}
bool QListData::isEmpty() const noexcept {
    return size() == 0;
}
void **QListData::at(int i) const noexcept {
    return d ? &d->array[d->begin + i] : nullptr;
}
void **QListData::begin() const noexcept {
    return d ? &d->array[d->begin] : nullptr;
}
void **QListData::end() const noexcept {
    return d ? &d->array[d->end] : nullptr;
}
void QListData::realloc(int alloc) noexcept {
    if (alloc < 4) alloc = 4;
    auto *nd = static_cast<Data *>(arena().allocZeroed(sizeof(Data) + sizeof(void *) * static_cast<size_t>(alloc)));
    if (!nd) return;
    nd->ref = 1;
    nd->alloc = alloc;
    if (d && d != &shared_null) {
        int n = d->end - d->begin;
        if (n > alloc) n = alloc;
        if (n > 0) memcpy(nd->array, &d->array[d->begin], sizeof(void *) * static_cast<size_t>(n));
        nd->begin = 0;
        nd->end = n;
    }
    d = nd;
}
void QListData::remove(int i) noexcept {
    if (!d || i < 0 || d->begin + i >= d->end) return;
    int tail = d->end - (d->begin + i + 1);
    if (tail > 0) {
        memmove(&d->array[d->begin + i], &d->array[d->begin + i + 1], sizeof(void *) * static_cast<size_t>(tail));
    }
    --d->end;
}
void QListData::dispose(Data * /*d*/) noexcept {}

void QMapNodeBase::setParent(QMapNodeBase *pp) noexcept {
    p = (p & 3ULL) | reinterpret_cast<uint64_t>(pp);
}
void QMapNodeBase::setColor(Color c) noexcept {
    p = (p & ~1ULL) | (c == Black ? 1ULL : 0ULL);
}
const QMapNodeBase *QMapNodeBase::nextNode() const noexcept {
    const QMapNodeBase *n = this;
    if (n->right) {
        n = n->right;
        while (n->left) n = n->left;
        return n;
    }
    const QMapNodeBase *y = reinterpret_cast<const QMapNodeBase *>(n->p & ~3ULL);
    while (y && n == y->right) {
        n = y;
        y = reinterpret_cast<const QMapNodeBase *>(y->p & ~3ULL);
    }
    return y;
}
QMapNodeBase *QMapNodeBase::nextNode() noexcept {
    return const_cast<QMapNodeBase *>(static_cast<const QMapNodeBase *>(this)->nextNode());
}

QMapDataBase *QMapDataBase::createData() noexcept {
    auto *m = static_cast<QMapDataBase *>(arena().allocZeroed(sizeof(QMapDataBase)));
    if (m) {
        m->ref = 1;
        m->mostLeftNode = &m->header;
    }
    return m;
}
void QMapDataBase::freeData(QMapDataBase * /*d*/) noexcept {}
QMapNodeBase *QMapDataBase::createNode(int size, int /*alignment*/,
                                       QMapNodeBase *parent, bool left) noexcept {
    auto *node = static_cast<QMapNodeBase *>(arena().allocZeroed(size > 0 ? static_cast<size_t>(size) : sizeof(QMapNodeBase)));
    if (!node) return nullptr;
    if (parent) {
        node->setParent(parent);
        if (left) parent->left = node;
        else parent->right = node;
    }
    ++this->size;
    recalcMostLeftNode();
    return node;
}
void QMapDataBase::freeTree(QMapNodeBase * /*root*/, int /*alignment*/) noexcept {}
void QMapDataBase::recalcMostLeftNode() noexcept {
    mostLeftNode = &header;
    while (mostLeftNode->left) mostLeftNode = mostLeftNode->left;
}

void QHashData::free_helper(void (* /*node_delete*/)(void *)) noexcept {}

/* ============================================================================
 * QTextStream & Logger streams
 * ============================================================================ */
namespace {
QTextStream g_nullLogStream;
} // namespace

QTextStream &qDebug()    { return g_nullLogStream; }
QTextStream &qInfo()     { return g_nullLogStream; }
QTextStream &qWarning()  { return g_nullLogStream; }
QTextStream &qCritical() { return g_nullLogStream; }
QTextStream &qFatal()    { return g_nullLogStream; }

QTextStream &operator<<(QTextStream &ts, const QString &) { return ts; }
QTextStream &operator<<(QTextStream &ts, const char *)    { return ts; }

/* ============================================================================
 * Ghidra Free-Function Wrappers (QByteArray_*, QString_*, QJson*_*, QListData_*,
 * QMapDataBase_*, QHashData_*, QDir_*, QFileInfo_*, QDateTime_*, QVariant_*)
 * ============================================================================ */
struct QDir;
struct QDateTime;
struct Data;

void QByteArray_append(QByteArray *dst, const QByteArray *src) { if (dst && src) dst->append(*src); }
void QByteArray_assign(QByteArray *dst, const QByteArray *src) {
    if (dst) dst->d = src ? src->d : &g_sharedNullBlob.hdr;
}
char *QByteArray_begin(QByteArray *ba) { return ba ? ba->data() : bytesOf(&g_sharedNullBlob.hdr); }
char *QByteArray_end(QByteArray *ba)   { return ba ? (ba->data() + ba->size()) : bytesOf(&g_sharedNullBlob.hdr); }
void  QByteArray_chop(QByteArray *ba, int n) {
    if (ba && n > 0) {
        int cur = ba->size();
        ba->resize(n >= cur ? 0 : (cur - n));
    }
}
void QByteArray_clear(QByteArray *ba) { if (ba) ba->clear(); }
const char *QByteArray_constData(const QByteArray *ba) { return QByteArray::constData(ba); }
void QByteArray_copyConstruct(void *dst, const void *src) {
    if (dst) static_cast<QByteArray *>(dst)->d = src ? static_cast<const QByteArray *>(src)->d : &g_sharedNullBlob.hdr;
}
void QByteArray_ctor_copy(QByteArray *dst, const QByteArray *src) { QByteArray_copyConstruct(dst, src); }
void QByteArray_ctor_empty(QByteArray *dst) { if (dst) dst->d = &g_sharedNullBlob.hdr; }
char *QByteArray_data(QByteArray *ba) { return QByteArray::data(ba); }
void QByteArray_defaultConstruct(void *dst) { if (dst) static_cast<QByteArray *>(dst)->d = &g_sharedNullBlob.hdr; }
void QByteArray_destruct(void *ba) { if (ba) static_cast<QByteArray *>(ba)->d = &g_sharedNullBlob.hdr; }
void QByteArray_dtor(QByteArray *ba) { if (ba) ba->d = &g_sharedNullBlob.hdr; }
QByteArray QByteArray_fromHex(const QByteArray &hex) { return QByteArray::fromHex(hex); }
QByteArray *QByteArray_fromHex(const QByteArray *hex, QByteArray *out) {
    if (!out) out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) *out = hex ? QByteArray::fromHex(*hex) : QByteArray();
    return out;
}
QByteArray QByteArray_fromStdString(const MsvcStdString &s) { return QByteArray::fromStdString(s); }
void QByteArray_fromStdString(QByteArray *out, const MsvcStdString *s) {
    if (out) *out = s ? QByteArray::fromStdString(*s) : QByteArray();
}
QByteArray QByteArray_mid(const QByteArray *ba, int pos, int len) {
    return ba ? ba->mid(pos, len) : QByteArray();
}
QByteArray *QByteArray_number(QByteArray *out, int n) {
    if (!out) out = static_cast<QByteArray *>(arena().allocZeroed(sizeof(QByteArray)));
    if (out) *out = QByteArray::number(n);
    return out;
}
void QByteArray_operatorAssign(QByteArray *dst, const QByteArray *src) { QByteArray_assign(dst, src); }
int  QByteArray_size(const QByteArray *ba) { return ba ? ba->size() : 0; }
void QByteArray_toBase64(const QByteArray *ba, QByteArray *out) {
    if (out) *out = ba ? ba->toBase64() : QByteArray();
}
QByteArray *QByteArray_toHexStatic(QByteArray *ba) { return QByteArray::toHex(ba); }
MsvcStdString QByteArray_toStdString(const QByteArray &ba) { return ba.toStdString(); }
MsvcStdString QByteArray_toStdString(const QByteArray *ba) { return ba ? ba->toStdString() : MsvcStdString{}; }
MsvcStdString *QByteArray_toStdString(QByteArray *ba, MsvcStdString *out) { return QByteArray::toStdString(ba, out); }
void QByteArray_toStdString(const QByteArray *ba, MsvcStdString *out) { QByteArray::toStdString(ba, out); }

uint16_t QChar_fromLatin1(char c) { return static_cast<uint8_t>(c); }

void QDateTime_destruct(void *) {}
void QDateTime_dtor(QDateTime *) {}

bool QDir_exists(const QDir *) { return false; }
bool QDir_existsEntry(const QDir *, const QString *) { return false; }
void QDir_filePath(const QDir *, QString *out, const QString *name) {
    if (out) *out = name ? *name : QString();
}

void QFileInfo_destruct(void *) {}
void QFileInfo_fileName(const void *, QString *out) { if (out) *out = QString(); }
void QFileInfo_fromQString(void *dst, const QString *s) {
    if (dst) *static_cast<QString *>(dst) = s ? *s : QString();
}

QHashData *QHashData_allocateNode(QHashData *h, int align) {
    (void)h; (void)align;
    return static_cast<QHashData *>(arena().allocZeroed(64));
}
QHashData *QHashData_detach_helper(QHashData *h, void (*)(int64_t, uint64_t *), void (*)(int64_t), int, int) {
    return h ? h : &QHashData::shared_null;
}
void QHashData_free_helper(QHashData *, void (*)(int64_t)) {}
void QHashData_rehash(QHashData *, int) {}

void QJsonDocument_destruct(void *p) { if (p) static_cast<QJsonDocument *>(p)->d = nullptr; }
void QJsonDocument_fromObject(void *docOut, const void *objIn) {
    if (docOut) {
        const auto *o = static_cast<const QJsonObject *>(objIn);
        new (docOut) QJsonDocument(o ? *o : QJsonObject());
    }
}
void QJsonDocument_toJson(const void *docIn, QByteArray *out) {
    if (out) {
        const auto *doc = static_cast<const QJsonDocument *>(docIn);
        *out = doc ? doc->toJson(QJsonDocument::Compact) : QByteArray();
    }
}
void QJsonObject_defaultConstruct(void *p) { if (p) new (p) QJsonObject(); }
void QJsonObject_destruct(void *p) {
    if (p) {
        static_cast<QJsonObject *>(p)->d = nullptr;
        static_cast<QJsonObject *>(p)->o = nullptr;
    }
}
void QJsonObject_insert(void *obj, const QString *k, const QJsonValue *v) {
    if (obj && k && v) static_cast<QJsonObject *>(obj)->insert(*k, *v);
}
void QJsonValue_destruct(void *p) { if (p) new (p) QJsonValue(); }
void QJsonValue_fromQString(void *vOut, const QString *s) {
    if (vOut) new (vOut) QJsonValue(s ? *s : QString());
}

void **QListData_at(QListData *l, int i) { return l ? l->at(i) : nullptr; }
void **QListData_at(void *l, int i)      { return l ? static_cast<QListData *>(l)->at(i) : nullptr; }
void **QListData_begin(QListData *l)     { return l ? l->begin() : nullptr; }
void **QListData_begin(void *l)          { return l ? static_cast<QListData *>(l)->begin() : nullptr; }
void   QListData_dispose(Data *)         {}
void   QListData_dispose(QListData *)    {}
void   QListData_dispose(void *)         {}
void **QListData_end(QListData *l)       { return l ? l->end() : nullptr; }
void **QListData_end(void *l)            { return l ? static_cast<QListData *>(l)->end() : nullptr; }
bool   QListData_isEmpty(QListData *l)   { return !l || l->isEmpty(); }
void   QListData_realloc(QListData *l, int a) { if (l) l->realloc(a); }
void   QListData_remove(QListData *l, int i)  { if (l) l->remove(i); }
int    QListData_size(QListData *l)      { return l ? l->size() : 0; }

QMapDataBase *QMapDataBase_createData() { return QMapDataBase::createData(); }
QMapNodeBase *QMapDataBase_createNode(QMapDataBase *m, int sz, int al, QMapNodeBase *p, bool left) {
    return m ? m->createNode(sz, al, p, left) : nullptr;
}
void QMapDataBase_freeData(QMapDataBase *m) { QMapDataBase::freeData(m); }
void QMapDataBase_freeTree(QMapDataBase *m, QMapNodeBase *r, int al) { if (m) m->freeTree(r, al); }
void QMapDataBase_recalcMostLeftNode(QMapDataBase *m) {
    if (m) m->recalcMostLeftNode();
}
QMapNodeBase *QMapNodeBase_nextNode(const QMapNodeBase *n) {
    return n ? const_cast<QMapNodeBase *>(n->nextNode()) : nullptr;
}
void QMapNodeBase_setColor(QMapNodeBase *n, int c) {
    if (n) n->setColor(c == 0 ? QMapNodeBase::Red : QMapNodeBase::Black);
}
void QMapNodeBase_setColor(QMapNodeBase *n, unsigned int c) {
    if (n) n->setColor(c == 0 ? QMapNodeBase::Red : QMapNodeBase::Black);
}
void QMapNodeBase_setParent(QMapNodeBase *n, QMapNodeBase *p) { if (n) n->setParent(p); }

struct QObject;
struct QObjectData;
namespace qunlocking {
int   QObject_qt_metacall(::QObject *, int, int, void **) { return -1; }
void *QObject_qt_metacast(::QObject *self, const char *) { return self; }
void *QObjectData_dynamicMetaObject(::QObjectData *) { return nullptr; }
} // namespace qunlocking

namespace {
void qstringDtorThunk(int64_t p) {
    if (p) reinterpret_cast<QString *>(static_cast<uintptr_t>(p))->d = &g_sharedNullBlob.hdr;
}
} // namespace

extern void (*const QString_destructor_exref)(int64_t) = &qstringDtorThunk;

QString *QString_arg(const QString *fmt, void *out, const QString *a, int fw, uint16_t fill) {
    auto *dst = out ? static_cast<QString *>(out) : static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (dst) *dst = (fmt && a) ? fmt->arg(*a, fw, static_cast<char>(fill ? fill : ' ')) : QString();
    return dst;
}
void QString_assign(void *dst, const QString *src) {
    if (dst) static_cast<QString *>(dst)->d = src ? src->d : &g_sharedNullBlob.hdr;
}
void QString_constructFromLiteral(void *dst, const char *lit) {
    if (dst) static_cast<QString *>(dst)->d = allocByteArrayData(lit, -1);
}
void QString_copyConstruct(void *dst, const void *src) {
    if (dst) static_cast<QString *>(dst)->d = src ? static_cast<const QString *>(src)->d : &g_sharedNullBlob.hdr;
}
void QString_ctor_copy(QString *dst, const QString *src) { QString_copyConstruct(dst, src); }
void QString_defaultConstruct(void *dst) { if (dst) static_cast<QString *>(dst)->d = &g_sharedNullBlob.hdr; }
void QString_destruct(void *p) { if (p) static_cast<QString *>(p)->d = &g_sharedNullBlob.hdr; }
void QString_dtor(QString *p)  { if (p) p->d = &g_sharedNullBlob.hdr; }
bool QString_equals(const QString *a, const QString *b) {
    if (!a || !b) return a == b;
    return *a == *b;
}
bool QString_equalsLiteral(const QString *a, const char *lit) {
    return a ? (*a == lit) : (lit == nullptr || *lit == '\0');
}
QString *QString_fromAscii_helper(const char *s, int len) { return QString::fromAscii_helper(s, len); }
void QString_fromAscii_helper(void *out, const char *s, int len) {
    if (out) static_cast<QString *>(out)->d = allocByteArrayData(s, len);
}
void QString_fromByteArray(void *out, const QByteArray *ba) {
    if (out) *static_cast<QString *>(out) = ba ? QString::fromUtf8(*ba) : QString();
}
void QString_fromCString(void *out, const char *s) { QString_constructFromLiteral(out, s); }
void QString_fromLocal8Bit(void *out, const QByteArray *ba) { QString_fromByteArray(out, ba); }
QString QString_fromStdString(const MsvcStdString &s) { return QString::fromStdString(s); }
QString QString_fromStdString(const MsvcStdString *s) { return s ? QString::fromStdString(*s) : QString(); }
void QString_fromStdString(void *out, const MsvcStdString *s) {
    if (out) *static_cast<QString *>(out) = s ? QString::fromStdString(*s) : QString();
}
QString *QString_fromUtf8_ba(const QByteArray *ba, QString *out) {
    if (!out) out = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (out) *out = ba ? QString::fromUtf8(*ba) : QString();
    return out;
}
QListData *QString_split(const QString *self, void **outSlot, const QString *sep, int /*behavior*/, int /*cs*/) {
    auto *lst = outSlot ? reinterpret_cast<QListData *>(outSlot)
                        : static_cast<QListData *>(arena().allocZeroed(sizeof(QListData)));
    if (!lst) return nullptr;
    lst->d = &QListData::shared_null;
    if (!self || self->isEmpty()) return lst;
    std::string s(cbytesOf(hdrOf(self->d)), static_cast<size_t>(self->size()));
    std::string delim = (sep && !sep->isEmpty())
        ? std::string(cbytesOf(hdrOf(sep->d)), static_cast<size_t>(sep->size()))
        : std::string(" ");
    std::vector<QString *> parts;
    size_t start = 0;
    while (start <= s.size()) {
        size_t pos = s.find(delim, start);
        std::string sub = (pos == std::string::npos) ? s.substr(start) : s.substr(start, pos - start);
        if (!sub.empty()) {
            auto *qs = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
            *qs = QString::fromUtf8(sub.data(), static_cast<int>(sub.size()));
            parts.push_back(qs);
        }
        if (pos == std::string::npos) break;
        start = pos + delim.size();
    }
    if (!parts.empty()) {
        lst->realloc(static_cast<int>(parts.size()));
        for (size_t i = 0; i < parts.size(); ++i) {
            lst->d->array[i] = parts[i]->d;
        }
        lst->d->begin = 0;
        lst->d->end = static_cast<int>(parts.size());
    }
    return lst;
}
bool QString_startsWith(const QString *s, const QString *prefix, int /*cs*/) {
    if (!s || !prefix) return false;
    return s->toUtf8().startsWith(prefix->toUtf8());
}
int64_t QString_toLongLong(const QString *s, bool *ok, int base) {
    return s ? s->toLongLong(ok, base) : 0;
}
QString *QString_toLower(const QString *s, QString *out) {
    if (!out) out = static_cast<QString *>(arena().allocZeroed(sizeof(QString)));
    if (out) {
        if (s) {
            std::string tmp(cbytesOf(hdrOf(s->d)), static_cast<size_t>(s->size()));
            for (char &c : tmp) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
            *out = QString::fromUtf8(tmp.data(), static_cast<int>(tmp.size()));
        } else {
            *out = QString();
        }
    }
    return out;
}
void QString_toStdString(const QString *s, MsvcStdString *out) {
    if (out) {
        if (s) qunlocking_abi::msvcStrConstruct(out, cbytesOf(hdrOf(s->d)), static_cast<size_t>(s->size()));
        else qunlocking_abi::msvcStrInitEmpty(out);
    }
}
void QString_toStdWString(const QString * /*s*/, void *out) {
    if (out) memset(out, 0, 32);
}
void QString_toUtf8(QString *s, QByteArray *out) {
    if (out) *out = s ? s->toUtf8() : QByteArray();
}

namespace {
struct TextStreamReader {
    std::string buf;
    size_t      pos = 0;
};
} // namespace

bool QTextStream_atEnd(const void *ts) {
    const auto *p = ts ? *static_cast<TextStreamReader *const *>(ts) : nullptr;
    return !p || p->pos >= p->buf.size();
}
void QTextStream_destruct(void *ts) {
    if (ts) *static_cast<void **>(ts) = nullptr;
}
void QTextStream_fromQString(void *ts, QString *s, int /*mode*/) {
    if (!ts) return;
    auto *r = static_cast<TextStreamReader *>(arena().allocZeroed(sizeof(TextStreamReader)));
    new (r) TextStreamReader();
    if (s) r->buf.assign(cbytesOf(hdrOf(s->d)), static_cast<size_t>(s->size()));
    *static_cast<TextStreamReader **>(ts) = r;
}
void QTextStream_readLine(void *ts, QString *out) {
    if (!out) return;
    auto *r = ts ? *static_cast<TextStreamReader **>(ts) : nullptr;
    if (!r || r->pos >= r->buf.size()) {
        *out = QString();
        return;
    }
    size_t nl = r->buf.find('\n', r->pos);
    std::string line;
    if (nl == std::string::npos) {
        line = r->buf.substr(r->pos);
        r->pos = r->buf.size();
    } else {
        line = r->buf.substr(r->pos, nl - r->pos);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        r->pos = nl + 1;
    }
    *out = QString::fromUtf8(line.data(), static_cast<int>(line.size()));
}

QString *QUuid_toString(const QUuid *u) { return QUuid::toString(u, nullptr); }

void QVariant_dtor(QVariant *v) { if (v) *v = QVariant(); }
bool QVariant_toBool(const QVariant *v) { return v ? v->toBool() : false; }
QByteArray QVariant_toByteArray(const QVariant *v) { return v ? v->toByteArray() : QByteArray(); }
QString *QVariant_toString(const void *v, QString *out) {
    return QVariant::toString(static_cast<const QVariant *>(v), out);
}
