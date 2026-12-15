/*
 * qt_ghidra_compat.h
 * Qt5 x64 ABI-accurate stand-in declarations & Ghidra pseudo-C call adapters
 * for compiling the 29 reconstructed C++ units of `qunlocking` without requiring
 * a full Qt5 installation (automatically bypassed when QT_CORE_LIB is defined).
 *
 * Preserves exact Qt5 MSVC x64 value sizes:
 *   sizeof(QByteArray)    == 0x08  (QArrayData *d)
 *   sizeof(QString)       == 0x08  (QArrayData *d)
 *   sizeof(QJsonObject)   == 0x10  ({d, o} — matches structs.h qjson_obj_d/o)
 *   sizeof(QJsonValue)    == 0x18
 *   sizeof(QJsonDocument) == 0x08
 *   sizeof(QVariant)      == 0x10
 *   sizeof(QUuid)         == 0x10  (16 bytes)
 */
#ifndef MOBILEDIT_QUNLOCKING_QT_GHIDRA_COMPAT_H
#define MOBILEDIT_QUNLOCKING_QT_GHIDRA_COMPAT_H

#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <string>
#include "../../../common_ghidra_types.h"

#ifndef QT_CORE_LIB
#define MOBILEDIT_QUNLOCKING_QT_VALUE_LAYOUTS

struct QJsonArray;
struct QVariant;
struct QString;
using QTypedArrayData = QString;

/* ---- Qt5 backing array/ref helpers (Ghidra empty/opaque surface) ---- */
struct QArrayData {
    int      ref;        /* +0x00 */
    int      size;       /* +0x04 */
    uint32_t alloc;      /* +0x08 */
    uint32_t pad0C;      /* +0x0C */
    ptrdiff_t offset;    /* +0x10 */

    static QArrayData *sharedNull() noexcept;
    static QArrayData *allocate(size_t objectSize, size_t alignment,
                                size_t capacity, uint32_t options = 0) noexcept;
    static void deallocate(QArrayData *data, size_t objectSize,
                           size_t alignment) noexcept;
};

struct QByteRef {
    QByteRef &operator=(char c) noexcept;
    static QByteRef *operator_assign(QByteRef *self, char c) noexcept;
    operator char() const noexcept;
};

/* ---- QByteArray (0x08 B: single d-pointer in Qt5 x64) ---- */
struct QByteArray {
    void *d; /* +0x00 (sizeof == 0x08) */

    QByteArray() noexcept : d(QArrayData::sharedNull()) {}
    QByteArray(const char *data, int size = -1) noexcept;
    QByteArray(int size, char fill) noexcept;
    /* Ghidra explicit-this constructor syntax: QByteArray::QByteArray(ptr, ...) */
    explicit QByteArray(QByteArray *self) noexcept;
    QByteArray(QByteArray *self, const char *data, int size = -1) noexcept;
    QByteArray(QByteArray *self, const QByteArray *other) noexcept;
    QByteArray(const QByteArray &) noexcept = default;
    QByteArray(QByteArray &&) noexcept = default;
    QByteArray &operator=(const QByteArray &) noexcept = default;
    QByteArray &operator=(QByteArray &&) noexcept = default;
    ~QByteArray() noexcept = default;

    /* Standard Qt5 OOP surface */
    int         size() const noexcept;
    int         length() const noexcept { return size(); }
    bool        isEmpty() const noexcept { return size() == 0; }
    bool        isNull() const noexcept { return d == nullptr; }
    char       *data() noexcept;
    const char *data() const noexcept;
    const char *constData() const noexcept;
    char        back() const noexcept;
    void        clear() noexcept;
    void        resize(int newSize) noexcept;
    QByteArray &append(const QByteArray &other) noexcept;
    QByteArray &append(const char *str, int len = -1) noexcept;
    QByteArray &append(char ch) noexcept;
    QByteArray &operator+=(const QByteArray &other) noexcept { return append(other); }
    QByteArray &operator+=(char ch) noexcept { return append(ch); }
    bool        startsWith(const QByteArray &prefix) const noexcept;
    bool        startsWith(const char *prefix) const noexcept;
    QByteArray  mid(int pos, int len = -1) const noexcept;
    QByteArray  left(int len) const noexcept;
    QByteArray  toHex() const noexcept;
    QByteArray  toBase64() const noexcept;
    MsvcStdString toStdString() const noexcept;
    char        at(int i) const noexcept;
    char       &operator[](int i) noexcept;
    char        operator[](int i) const noexcept;
    bool        operator==(const QByteArray &other) const noexcept;
    bool        operator!=(const QByteArray &other) const noexcept;

    static QByteArray fromHex(const QByteArray &hexEncoded) noexcept;
    static QByteArray fromRawData(const char *data, int size) noexcept;
    static QByteArray fromStdString(const MsvcStdString &str) noexcept;
    static QByteArray number(int64_t n, int base = 10) noexcept;
    static QByteArray number(uint64_t n, int base = 10) noexcept;
    static QByteArray number(int n, int base = 10) noexcept;
    static QByteArray number(uint32_t n, int base = 10) noexcept;
    uint32_t    toULong(bool *ok = nullptr, int base = 10) const noexcept;

    /* Ghidra pseudo-C static/explicit call surface */
    static QByteArray *fromRawData(QByteArray *out, const char *data, int size) noexcept;
    static void       *fromStdString(const void *stdStr) noexcept;
    static QByteArray *fromStdString(QByteArray *out, const void *stdStr) noexcept;
    static void       *toStdString(const QByteArray *self) noexcept;
    static MsvcStdString *toStdString(const QByteArray *self, MsvcStdString *out) noexcept;
    static QByteArray *toHex(const void *self) noexcept;
    static QByteArray *toHex(const QByteArray *self, QByteArray *out) noexcept;
    static char       *data(QByteArray *self) noexcept;
    static const char *constData(const QByteArray *self) noexcept;
    static void        clear(QByteArray *self) noexcept;
    static void        resize(QByteArray *self, int newSize) noexcept;
    static char        back(const QByteArray *self) noexcept;
    static QByteArray *append(QByteArray *self, const char *data, int len = -1) noexcept;
    static QByteArray *append(QByteArray *self, const QByteArray *other) noexcept;
    static QByteArray *append(QByteArray *self, char ch) noexcept;
    static QByteArray *mid(const QByteArray *self, QByteArray *out, int pos, int len = -1) noexcept;
    static QByteArray *left(const QByteArray *self, QByteArray *out, int len) noexcept;
    static bool        startsWith(const QByteArray *self, const char *prefix) noexcept;
    static QByteRef   *indexRef(QByteArray *self, int idx) noexcept;
    static int64_t    *operator_void_const____ptr64(const QByteArray *self) noexcept;
};

/* ---- QString (0x08 B: single d-pointer in Qt5 x64) ---- */
struct QString {
    void *d; /* +0x00 (sizeof == 0x08) */

    QString() noexcept : d(QArrayData::sharedNull()) {}
    QString(const char *latin1) noexcept;
    explicit QString(QString *self) noexcept;
    QString(QString *self, const QString *other) noexcept;
    QString(const QString &) noexcept = default;
    QString(QString &&) noexcept = default;
    QString &operator=(const QString &) noexcept = default;
    QString &operator=(QString &&) noexcept = default;
    ~QString() noexcept = default;

    int         size() const noexcept;
    int         length() const noexcept { return size(); }
    bool        isEmpty() const noexcept;
    QByteArray  toUtf8() const noexcept;
    QByteArray  toLatin1() const noexcept;
    MsvcStdString toStdString() const noexcept;
    int         toInt(bool *ok = nullptr, int base = 10) const noexcept;
    uint32_t    toUInt(bool *ok = nullptr, int base = 10) const noexcept;
    int64_t     toLongLong(bool *ok = nullptr, int base = 10) const noexcept;
    uint64_t    toULongLong(bool *ok = nullptr, int base = 10) const noexcept;
    QString     arg(const QString &a, int fieldWidth = 0, char fillChar = ' ') const noexcept;
    QString     arg(uint64_t a, int fieldWidth = 0, int base = 10, char fillChar = ' ') const noexcept;
    QString     arg(int64_t a, int fieldWidth = 0, int base = 10, char fillChar = ' ') const noexcept;
    QString    &append(const QString &other) noexcept;
    QString    &append(const char *str) noexcept;
    QString    &operator+=(const QString &other) noexcept { return append(other); }
    QString    &operator+=(const char *str) noexcept { return append(str); }
    bool        operator==(const QString &other) const noexcept;
    bool        operator==(const char *lit) const noexcept;
    bool        operator!=(const QString &other) const noexcept;
    bool        operator<(const QString &other) const noexcept;

    static QString fromLatin1(const char *str, int size = -1) noexcept;
    static QString fromUtf8(const char *str, int size = -1) noexcept;
    static QString fromUtf8(const QByteArray &ba) noexcept;
    static QString fromStdString(const MsvcStdString &str) noexcept;
    static QString asprintf(const char *cformat, ...) noexcept;
    static QString number(int n, int base = 10) noexcept;
    static QString number(uint32_t n, int base = 10) noexcept;
    static QString number(int64_t n, int base = 10) noexcept;
    static QString number(uint64_t n, int base = 10) noexcept;

    /* Ghidra pseudo-C static helpers */
    static QTypedArrayData *fromAscii_helper(const char *str, int size = -1) noexcept;
    static QString *fromStdString(QString *out, const void *stdStr) noexcept;
    static QString *fromUtf8(QString *out, const char *str, int size = -1) noexcept;
    static QByteArray *toUtf8(const QString *self, QByteArray *out = nullptr) noexcept;
    static int64_t  toLongLong(const QString *self, bool *ok = nullptr, int base = 10) noexcept;
    static QString *number(uint64_t sretSlot, int n, int base = 10) noexcept;
};

struct QStringView {
    const void *m_data;
    ptrdiff_t   m_size;
    static QString number(int64_t n, int base = 10) noexcept;
    static QString number(uint64_t n, int base = 10) noexcept;
};

/* ---- QUuid (0x10 B = 128-bit UUID) ---- */
struct QUuid {
    uint64_t data0; /* +0x00 */
    uint64_t data1; /* +0x08 */

    QUuid() noexcept : data0(0), data1(0) {}
    QUuid(uint32_t l, uint16_t w1, uint16_t w2,
          uint8_t b1, uint8_t b2, uint8_t b3, uint8_t b4,
          uint8_t b5, uint8_t b6, uint8_t b7, uint8_t b8) noexcept;
    explicit QUuid(const QString &text) noexcept;
    explicit QUuid(const char *text) noexcept;
    explicit QUuid(const QByteArray &ba) noexcept;

    QByteArray toRfc4122() const noexcept;
    QString    toString() const noexcept;
    static QByteArray *toRfc4122(const QUuid *self, QByteArray *out = nullptr) noexcept;
    static QString    *toString(const QUuid *self, QString *out = nullptr) noexcept;
};

/* ---- QVariant & QJson* family (exact Qt5 x64 sizes) ---- */
struct QVariant {
    uint64_t data;  /* +0x00 */
    uint32_t type;  /* +0x08 */
    uint32_t flags; /* +0x0C (sizeof == 0x10) */

    QVariant() noexcept : data(0), type(0), flags(0) {}
    QVariant(bool b) noexcept;
    QVariant(int i) noexcept;
    QVariant(const QByteArray &ba) noexcept;
    QVariant(const QString &s) noexcept;
    ~QVariant() noexcept = default;

    bool       isValid() const noexcept;
    bool       isNull() const noexcept;
    bool       toBool() const noexcept;
    int        toInt(bool *ok = nullptr) const noexcept;
    QByteArray toByteArray() const noexcept;
    QString    toString() const noexcept;

    static QByteArray *toByteArray(const QVariant *self, QByteArray *out = nullptr) noexcept;
    static QString    *toString(const QVariant *self, QString *out = nullptr) noexcept;
};

struct QJsonArray {
    void *d; /* +0x00 */
    void *a; /* +0x08 */

    QJsonArray() noexcept : d(nullptr), a(nullptr) {}
    int  size() const noexcept;
    bool isEmpty() const noexcept;
    struct QJsonValue at(int i) const noexcept;
    struct QJsonValue operator[](int i) const noexcept;
};

struct QJsonObject;

struct QJsonValue {
    uint64_t data; /* +0x00 */
    void    *b;    /* +0x08 */
    uint32_t t;    /* +0x10 */
    uint32_t pad;  /* +0x14 (sizeof == 0x18) */

    QJsonValue() noexcept : data(0), b(nullptr), t(0), pad(0) {}
    QJsonValue(int v) noexcept;
    QJsonValue(bool v) noexcept;
    QJsonValue(const QString &s) noexcept;
    QJsonValue(const char *s) noexcept;
    QJsonValue(const QJsonObject &o) noexcept;
    QJsonValue(const QJsonArray &a) noexcept;
    ~QJsonValue() noexcept = default;

    bool        isUndefined() const noexcept;
    bool        isNull() const noexcept;
    bool        isObject() const noexcept;
    bool        isArray() const noexcept;
    bool        toBool(bool defaultValue = false) const noexcept;
    int         toInt(int defaultValue = 0) const noexcept;
    QString     toString(const QString &defaultValue = QString()) const noexcept;
    QJsonObject toObject() const noexcept;
    QJsonArray  toArray() const noexcept;
    QVariant    toVariant() const noexcept;
};

struct QJsonObject {
    void *d; /* +0x00 (qjson_obj_d) */
    void *o; /* +0x08 (qjson_obj_o; sizeof == 0x10) */

    QJsonObject() noexcept : d(nullptr), o(nullptr) {}
    ~QJsonObject() noexcept = default;

    bool       isEmpty() const noexcept;
    bool       contains(const QString &key) const noexcept;
    bool       contains(const char *key) const noexcept;
    QJsonValue value(const QString &key) const noexcept;
    QJsonValue value(const char *key) const noexcept;
    void       insert(const QString &key, const QJsonValue &val) noexcept;
    void       insert(const char *key, const QJsonValue &val) noexcept;
    QJsonValue operator[](const QString &key) const noexcept;
    QJsonValue operator[](const char *key) const noexcept;
};

struct QJsonDocument {
    enum JsonFormat { Indented = 0, Compact = 1 };
    void *d; /* +0x00 (sizeof == 0x08) */

    QJsonDocument() noexcept : d(nullptr) {}
    explicit QJsonDocument(const QJsonObject &object) noexcept;
    explicit QJsonDocument(const QJsonArray &array) noexcept;
    ~QJsonDocument() noexcept = default;

    bool        isNull() const noexcept;
    bool        isObject() const noexcept;
    QJsonObject object() const noexcept;
    QByteArray  toJson(JsonFormat format = Indented) const noexcept;
    static QJsonDocument fromJson(const QByteArray &json, void *error = nullptr) noexcept;
};

/* ---- QIODevice / QDataStream / QCryptographicHash ---- */
struct QIODevice {
    enum OpenModeFlag { NotOpen = 0, ReadOnly = 1, WriteOnly = 2, ReadWrite = 3 };
};

struct QDataStream {
    enum ByteOrder { BigEndian = 0, LittleEndian = 1 };
    enum Status { Ok = 0, ReadPastEnd = 1, ReadCorruptData = 2, WriteFailed = 3 };
    void *d;

    QDataStream() noexcept : d(nullptr) {}
    QDataStream(QByteArray *ba, int openMode) noexcept;
    explicit QDataStream(const QByteArray &ba) noexcept;
    ~QDataStream() noexcept = default;

    void   setByteOrder(int order) noexcept;
    int    status() const noexcept;
    int    writeRawData(const char *data, int len) noexcept;
    int    readRawData(char *data, int len) noexcept;
    bool   atEnd() const noexcept;

    template <typename T>
    QDataStream &operator<<(const T &) noexcept { return *this; }
    template <typename T>
    QDataStream &operator>>(T &) noexcept { return *this; }
};

struct QCryptographicHash {
    enum Algorithm {
        Md4 = 0, Md5 = 1, Sha1 = 2, Sha224 = 3, Sha256 = 4, Sha384 = 5, Sha512 = 6
    };
    static QByteArray  hash(const QByteArray &data, int method) noexcept;
    static QByteArray *hash(QByteArray *out, const QByteArray &data, int method) noexcept;
    static QByteArray *hash(QByteArray *out, const QByteArray *data, int method) noexcept;
    static QByteArray *hash(QByteArray *out, const void *ghidraArg) noexcept;
};

/* ---- Qt container backing structs (QListData / QMapDataBase / QHashData) ---- */
struct QListData {
    struct Data {
        int   ref;
        int   alloc;
        int   begin;
        int   end;
        void *array[1];
    };
    Data *d;
    static Data shared_null;

    int    size() const noexcept;
    bool   isEmpty() const noexcept;
    void **at(int i) const noexcept;
    void **begin() const noexcept;
    void **end() const noexcept;
    void   realloc(int alloc) noexcept;
    void   remove(int i) noexcept;
    static void dispose(Data *d) noexcept;
};

struct QMapNodeBase {
    enum Color { Red = 0, Black = 1 };
    uint64_t      p;
    QMapNodeBase *left;
    QMapNodeBase *right;

    void                setParent(QMapNodeBase *pp) noexcept;
    void                setColor(Color c) noexcept;
    const QMapNodeBase *nextNode() const noexcept;
    QMapNodeBase       *nextNode() noexcept;
};

struct QMapDataBase {
    int          ref;       /* +0x00 */
    int          size;      /* +0x04 */
    QMapNodeBase header;    /* +0x08 (p@+0x08, left/root@+0x10, right@+0x18) */
    QMapNodeBase *mostLeftNode; /* +0x20 (sizeof == 0x28) */

    static QMapDataBase shared_null;
    static QMapDataBase *createData() noexcept;
    static void          freeData(QMapDataBase *d) noexcept;
    QMapNodeBase        *createNode(int size, int alignment,
                                    QMapNodeBase *parent, bool left) noexcept;
    void                 freeTree(QMapNodeBase *root, int alignment) noexcept;
    void                 recalcMostLeftNode() noexcept;
};

struct QHashData {
    void  *fakeNext;
    void **buckets;
    int    ref;
    int    size;
    int    nodeSize;
    short  userNumBits;
    short  numBits;
    int    numBuckets;
    uint32_t seed;

    static QHashData shared_null;
    void free_helper(void (*node_delete)(void *)) noexcept;
};

/* ---- QTextStream & qWarning / qCritical / qInfo / qDebug logger surface ---- */
struct QTextStream {
    void *d;
    QTextStream() noexcept : d(nullptr) {}
    ~QTextStream() noexcept = default;

    template <typename T>
    QTextStream &operator<<(const T &) noexcept { return *this; }
};

QTextStream &qDebug();
QTextStream &qInfo();
QTextStream &qWarning();
QTextStream &qCritical();

#endif /* !QT_CORE_LIB */

#endif /* MOBILEDIT_QUNLOCKING_QT_GHIDRA_COMPAT_H */
