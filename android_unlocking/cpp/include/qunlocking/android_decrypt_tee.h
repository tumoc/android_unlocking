/*
 * android_decrypt_tee.h
 * Reconstructed C++ base class for the 7 supported TrustZone/TEE emulators.
 * Evidence: android_unlocking_structs.h §1B (CAndroidDecryptTee / Vtbl) —
 * vftable slot map từ FUN_1403ecf60 (AndroidDecrypt_initAndDetectTee) và các
 * tệp TEE 03..06. Original unit: qme\src\qunlocking\AndroidDecryptTee.h.
 */
#ifndef MOBILEDIT_QUNLOCKING_ANDROID_DECRYPT_TEE_H
#define MOBILEDIT_QUNLOCKING_ANDROID_DECRYPT_TEE_H

#include <stdint.h>
#include "../../include/android_unlocking_structs.h"

namespace qunlocking {

/* ============================================================================
 * CAndroidDecryptTee — interface chung của 7 TEE
 * vftable slots (CAndroidDecryptTeeVtbl):
 *   [0] +0x00 dtor(self, flags)
 *   [1] +0x08 initialize(self) -> bool
 *   [2] +0x10 transformFscryptKey(self, in, out) -> bool   (vd. Kirin FBE2 UFS/Kernel)
 *   [3] +0x18 getGatekeeperHmacKey(self, gk_params) -> bool
 *   [4] +0x20 getAesKeyMaterial(self, km_blob, params, out) -> bool
 *   [5] +0x28 getRsaKeyMaterial(self, km_blob, rsa_out) -> bool
 *   [6] +0x30 inspectKeymasterBlobInfo(self, km_blob_info) -> bool
 * Các lớp con (mỗi lớp một tệp .cpp riêng, xem README):
 *   ANDROID_TEE_TRUSTEDCORE_1/2 (0x38 B)  -> AndroidDecryptTrustedCoreTee.cpp   (03)
 *   ANDROID_TEE_SOTER           (0x60 B)  -> AndroidDecryptSoterTee.cpp         (05)
 *   ANDROID_TEE_TRUSTKERNEL_T6  (0x70 B)  -> AndroidDecryptT6Tee.cpp            (05)
 *   ANDROID_TEE_TRUSTONIC_KINIBI (0xA8 B) -> AndroidDecryptKinibiTee.cpp        (04)
 *   ANDROID_TEE_FUCHSIA_OPTEE   (0x60 B)  -> AndroidDecryptFuchsiaTee.cpp      (06)
 *   ANDROID_TEE_UNISOC_TRUSTOS  (0x50 B)  -> AndroidDecryptUnisocTrustOsTee.cpp(05)
 *   ANDROID_TEE_SAMSUNG_TEEGRIS (0xA0 B)  -> AndroidDecryptTeegrisTee.cpp      (04)
 * INFERRED: sizeof từng lớp con lấy từ ghi chú structs.h (0x38/0x50/0x60/0x70/0xA0/0xA8).
 * ============================================================================ */
class CAndroidDecryptTee {
public:
    virtual ~CAndroidDecryptTee();                                  /* [0] +0x00 */

    virtual bool initialize();                                      /* [1] +0x08 */

    virtual bool transformFscryptKey(void *in, void *out);          /* [2] +0x10 */

    virtual bool getGatekeeperHmacKey(void *gkParams);              /* [3] +0x18 */

    virtual bool getAesKeyMaterial(void *kmBlob, void *params, void *out); /* [4] +0x20 */

    virtual bool getRsaKeyMaterial(void *kmBlob, void *rsaOut);     /* [5] +0x28 */

    virtual bool inspectKeymasterBlobInfo(void *kmBlobInfo);        /* [6] +0x30 */
};

} // namespace qunlocking

#endif /* MOBILEDIT_QUNLOCKING_ANDROID_DECRYPT_TEE_H */
