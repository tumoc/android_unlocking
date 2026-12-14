/*
 * AndroidKeystore.h
 * Reconstructed C++ class declarations — hai Android Keystore readers
 * (CAndroidPhysicalImageKeystore: physical image; CAndroidDeviceKeystore:
 * live device/ADB) và CKeystoreStore (bộ máy đọc keystore entry từ
 * persistent.sqlite + chr files của physical image).
 * Derived via REA (rea-agents@6.7.0 + Ghidra 12.1.4) từ MOBILeditForensic.exe
 * (v9.8.0.34378) — xem ../../include/android_unlocking_structs.h cho
 * alias/KM_TAG constants.
 *
 * Original unit: qme\src\qunlocking\AndroidKeystore.cpp
 *
 * EVIDENCE (vftable symbols, src dòng 12837/12903/13068/13122):
 *   qunlocking::_anon_0060A80F::CAndroidDeviceKeystore::vftable
 *   qunlocking::_anon_0060A80F::CAndroidPhysicalImageKeystore::vftable
 *   ⇒ trong unit gốc, hai class keystore nằm trong anonymous namespace của
 *   AndroidKeystore.cpp. Tái tạo này đặt chúng trong namespace qunlocking
 *   của header (vft slot order + layout giữ nguyên theo bằng chứng).
 * EVIDENCE (unit): QMessageLogger literal
 *   "c:\Build\Temporary\ExpressRelease2601\qme\src\qunlocking\AndroidKeystore.cpp"
 *   line 0x45=69 (FUN_14125c870 — "Source not supported") và 0x66=102
 *   (FUN_14125cb60 — "Cannot init keystore") — src dòng 13035/13219.
 * INFERRED (CKeystoreStore): range 1 (0x140440a10..0x140448040) không có
 *   QMessageLogger literal ⇒ gán đơn vị theo dải VA + ngữ cảnh class (§4.2);
 *   tên class suy từ chuỗi thông báo ("keystore persistent database",
 *   "No keystore entry with alias %s", "Failed to load keystore entry").
 */
#ifndef MOBILEDIT_QUNLOCKING_ANDROID_KEYSTORE_H
#define MOBILEDIT_QUNLOCKING_ANDROID_KEYSTORE_H

#include <stdint.h>
#include <memory>
#include "../../include/android_unlocking_structs.h"

namespace qunlocking {

/* ============================================================================
 * CKeystoreStore — INFERRED: bộ đọc keystore entry (range 1 machinery của
 * CAndroidPhysicalImageKeystore). Layout bằng chứng (Ghidra):
 *   +0x00  void*  m_owner — object sở hữu; *(void**)m_owner = vftable với
 *          vft[1] = log(this, msgType, msgPtr) và vft[5] = entry operation
 *          (FUN_140440a10 dòng 119-131/208, FUN_140441370 dòng 381-384).
 *          INFERRED: m_owner trỏ về CAndroidPhysicalImageKeystore (back-ptr).
 *   +0x10  map header (MsvcStdMapHeader-like): {headNode* @+0x10, size @+0x18}
 *          — clear bởi FUN_140421930/FUN_1403e9060 (FUN_140441690/1404416d0,
 *          FUN_140443680 "clears map @param_1+2").
 *   +0x20  loader vector: {begin @+0x20, end @+0x28} — vector loader
 *          (FUN_140443e50/FUN_140443680, param_1[4]/param_1[5]).
 *   +0x40  db ctrl/path — FUN_140484c70(param_1+0x40) (FUN_140443410).
 *          UNKNOWN: byte hay word offset.
 * ============================================================================ */
class CKeystoreStore {
public:
    void *m_owner;   /* +0x00 — xem layout comment phía trên */

    /* [VA: 0x140440a10 | MOBILeditForensic.exe.c:701799 | FUN_140440a10] */
    uint64_t findKeyEntryByAlias(uint32_t domain,
                                int64_t **nsStr,
                                int64_t *alias,
                                int64_t *param5,
                                uint64_t param6,
                                int64_t param7);

    /* [VA: 0x140441370 | MOBILeditForensic.exe.c:702132 | FUN_140441370] */
    int64_t *checkParameterCompatibility(int64_t *outMap,
                                         int64_t *nodeVec,
                                         int64_t *rowField30);

    /* [VA: 0x140443e50 | MOBILeditForensic.exe.c:704397 | FUN_140443e50]
     * Trả về con trỏ tới cặp {begin, end} của vector entry khớp alias. */
    void **findEntryByKeyBlock(void *keyBlock,
                               uint32_t flag10,
                               int64_t *aliasOrig);
};

/* ---- range 3: hai keystore readers + factory (layout khi viết range 3) ---- */
class CAndroidPhysicalImageKeystore;
class CAndroidDeviceKeystore;

/* [VA: 0x14125c870 | MOBILeditForensic.exe.c:3268500 | FUN_14125c870]
 * Factory: dynamic_cast source → CAndroidDeviceKeystore (0x40 bytes) hoặc
 * CAndroidPhysicalImageKeystore (0x20 bytes); không khớp → qWarning
 * "Source not supported" và *out = 0. */
uint64_t createAndroidKeystore(uint64_t *out, void *sourceRef,
                              uint64_t param3, uint64_t param4);

} // namespace qunlocking

#endif // MOBILEDIT_QUNLOCKING_ANDROID_KEYSTORE_H
