/*
 * File: 06_tee_optee_trusty_rpmb_avb.c
 * Subsystem: OP-TEE / Fuchsia TEE, Google Trusty Keymaster, JEDEC 256B RPMB Secure FS & AVB vbmeta Root-of-Trust
 * Original Units: AndroidDecryptTrustlet.cpp, AndroidDecryptFuchsiaTee.cpp, AndroidDecryptAvb.cpp, AndroidDecryptTrustyKeymaster.cpp, AndroidDecryptOpTeeRpmb.cpp
 * VA Ranges: 0x140457340..0x14045c9d0, 0x14047b900..0x14048bef0
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x140457340 | MOBILeditForensic.exe.c:719179] */
ulonglong FUN_140457340(longlong param_1,undefined8 *param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  char cVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  void *pvVar7;
  void **ppvVar8;
  void *pvVar9;
  ulonglong uVar10;
  longlong *plVar11;
  void **ppvVar12;
  undefined8 *local_res10;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  undefined2 local_10;
  
  if (param_2[1] == 0x3a) {
    local_48 = 0;
    uStack_40 = 0;
    local_38 = 0;
    uStack_30 = 0;
    local_28 = 0;
    uStack_20 = 0;
    local_18 = 0;
    local_10 = 0;
    memcpy(&local_48,(void *)*param_2,0x3a);
    plVar1 = *(longlong **)(param_1 + 0x48);
    for (plVar11 = *(longlong **)(param_1 + 0x40); plVar11 != plVar1; plVar11 = plVar11 + 1) {
      plVar2 = (longlong *)*plVar11;
      if (((char)plVar2[1] != '\0') &&
         (cVar3 = (**(code **)(*plVar2 + 0x10))
                            (plVar2,&local_48,param_2 + 0x12,param_2 + 2,param_2 + 6,param_2 + 10),
         cVar3 != '\0')) {
        uStack_60 = 0;
        pvVar7 = (void *)FUN_140e361a4(0x30);
        uStack_50 = 0x2f;
        local_68 = pvVar7;
        memmove(pvVar7,(void *)((longlong)&uStack_30 + 1),0x20);
        local_58 = 0x20;
        *(undefined1 *)((longlong)pvVar7 + 0x20) = 0;
        ppvVar12 = (void **)(param_2 + 0xe);
        ppvVar8 = &local_68;
        uVar10 = uStack_50;
        if (ppvVar12 != ppvVar8) {
          if (0xf < (ulonglong)param_2[0x11]) {
            pvVar7 = *ppvVar12;
            pvVar9 = pvVar7;
            if ((0xfff < param_2[0x11] + 1) &&
               (pvVar9 = *(void **)((longlong)pvVar7 + -8),
               0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar9)))) goto LAB_140457574;
            ppvVar8 = (void **)thunk_FUN_140e3676c(pvVar9);
          }
          *ppvVar12 = local_68;
          param_2[0xf] = uStack_60;
          param_2[0x10] = local_58;
          param_2[0x11] = uStack_50;
          local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
          uVar10 = 0xf;
        }
        if (0xf < uVar10) {
          pvVar7 = local_68;
          if ((0xfff < uVar10 + 1) &&
             (pvVar7 = *(void **)((longlong)local_68 + -8),
             0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar7)))) {
LAB_140457574:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          ppvVar8 = (void **)thunk_FUN_140e3676c(pvVar7);
        }
        return CONCAT71((int7)((ulonglong)ppvVar8 >> 8),1);
      }
    }
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustlet.cpp"
                           ,0x5f);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Failed getting HMAC sig material");
  }
  else {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustlet.cpp"
                           ,0x51);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Invalid password_handle_t size: ");
    pQVar6 = QTextStream::operator<<(pQVar6,param_2[1]);
  }
  if (local_res10 != (undefined8 *)0x0) {
    pQVar6 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
  }
  return (ulonglong)pQVar6 & 0xffffffffffffff00;
}

/* [VA: 0x140457590 | MOBILeditForensic.exe.c:719287] */
ulonglong FUN_140457590(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  QTextStream *pQVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  undefined8 *local_res10;
  longlong local_28;
  longlong lStack_20;
  
  local_28 = *param_2;
  lStack_20 = param_2[1];
  pQVar4 = (QTextStream *)FUN_140457770(&local_28);
  lVar3 = lStack_20;
  lVar6 = local_28;
  if ((char)pQVar4 != '\0') {
    plVar1 = *(longlong **)(param_1 + 0x30);
    for (plVar8 = *(longlong **)(param_1 + 0x28); plVar8 != plVar1; plVar8 = plVar8 + 1) {
      plVar2 = (longlong *)*plVar8;
      if (((char)plVar2[1] != '\0') &&
         (local_28 = lVar6, lStack_20 = lVar3,
         uVar5 = (**(code **)(*plVar2 + 0x10))(plVar2,&local_28,param_2[0xc],param_2 + 0xd),
         (char)uVar5 != '\0')) {
        return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
      }
    }
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustlet.cpp"
                           ,0x33);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar7,"Failed getting AES key material");
    if (local_res10 != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
    }
  }
  return (ulonglong)pQVar4 & 0xffffffffffffff00;
}

/* [VA: 0x140457680 | MOBILeditForensic.exe.c:719332] */
ulonglong FUN_140457680(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  QTextStream *pQVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  undefined8 *local_res10;
  longlong local_28;
  longlong lStack_20;
  
  local_28 = *param_2;
  lStack_20 = param_2[1];
  pQVar4 = (QTextStream *)FUN_140457770(&local_28);
  lVar3 = lStack_20;
  lVar6 = local_28;
  if ((char)pQVar4 != '\0') {
    plVar1 = *(longlong **)(param_1 + 0x30);
    for (plVar8 = *(longlong **)(param_1 + 0x28); plVar8 != plVar1; plVar8 = plVar8 + 1) {
      plVar2 = (longlong *)*plVar8;
      if (((char)plVar2[1] != '\0') &&
         (local_28 = lVar6, lStack_20 = lVar3,
         uVar5 = (**(code **)(*plVar2 + 0x18))(plVar2,&local_28,param_2 + 3), (char)uVar5 != '\0'))
      {
        return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
      }
    }
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustlet.cpp"
                           ,0x47);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar7,"Failed getting RSA key material");
    if (local_res10 != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
    }
  }
  return (ulonglong)pQVar4 & 0xffffffffffffff00;
}

/* [VA: 0x140457770 | MOBILeditForensic.exe.c:719377] */
ulonglong FUN_140457770(longlong *param_1)

{
  ulonglong uVar1;
  int *piVar2;
  longlong in_RAX;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  int iVar6;
  undefined8 *local_res8 [4];
  
  uVar1 = param_1[1];
  if (6 < uVar1) {
    piVar2 = (int *)*param_1;
    iVar6 = *piVar2 + -0x624d4b70;
    if (iVar6 == 0) {
      in_RAX = 0x6f6c;
      iVar6 = *(ushort *)(piVar2 + 1) - 0x6f6c;
      if (iVar6 == 0) {
        iVar6 = *(byte *)((longlong)piVar2 + 6) - 0x62;
      }
    }
    if (iVar6 == 0) {
      if (1 < *(byte *)((longlong)piVar2 + 7)) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustlet.cpp"
                               ,0x1b);
        pQVar5 = QTextStream::operator<<
                           ((QTextStream *)*puVar4,"Keymaster keyblob has invalid keyMint value");
        if (local_res8[0] != (undefined8 *)0x0) {
          pQVar5 = (QTextStream *)(**(code **)*local_res8[0])(local_res8[0],1);
        }
        return (ulonglong)pQVar5 & 0xffffffffffffff00;
      }
      if (uVar1 < 8) {
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      in_RAX = -1;
      if (uVar1 - 8 != -1) {
        in_RAX = uVar1 - 8;
      }
      *param_1 = (longlong)(piVar2 + 2);
      param_1[1] = in_RAX;
    }
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}

/* [VA: 0x140457860 | MOBILeditForensic.exe.c:719430] */
QUuid * FUN_140457860(undefined8 param_1,QUuid *param_2)

{
  QUuid::QUuid(param_2);
  return param_2;
}

/* [VA: 0x140457880 | MOBILeditForensic.exe.c:719439] */
void FUN_140457880(ulonglong *param_1,longlong *param_2,ulonglong param_3)

{
  void *pvVar1;
  undefined8 *puVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong *plVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  void *pvVar9;
  undefined8 local_68 [8];
  
  plVar6 = (longlong *)*param_1;
  uVar8 = (longlong)(param_1[2] - (longlong)plVar6) / 0x60;
  if (uVar8 < param_3) {
    if (0x2aaaaaaaaaaaaaa < param_3) {
                    // WARNING: Subroutine does not return
      FUN_140459070();
    }
    uVar7 = 0x2aaaaaaaaaaaaaa;
    if ((uVar8 <= 0x2aaaaaaaaaaaaaa - (uVar8 >> 1)) &&
       (uVar7 = (uVar8 >> 1) + uVar8, uVar7 < param_3)) {
      uVar7 = param_3;
    }
    if (plVar6 != (longlong *)0x0) {
      plVar4 = (longlong *)param_1[1];
      for (; plVar6 != plVar4; plVar6 = plVar6 + 0xc) {
        FUN_1404587e0(plVar6);
      }
      pvVar1 = (void *)*param_1;
      pvVar9 = pvVar1;
      if ((0xfff < (ulonglong)(((longlong)(param_1[2] - (longlong)pvVar1) / 0x60) * 0x60)) &&
         (pvVar9 = *(void **)((longlong)pvVar1 - 8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar9);
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
    }
    FUN_140458b70(param_1,uVar7);
    puVar2 = FUN_140458100(param_2,param_3,(undefined8 *)*param_1);
    param_1[1] = (ulonglong)puVar2;
  }
  else {
    plVar4 = (longlong *)param_1[1];
    lVar3 = ((longlong)plVar4 - (longlong)plVar6) / 6 +
            ((longlong)plVar4 - (longlong)plVar6 >> 0x3f);
    uVar8 = (lVar3 >> 4) - (lVar3 >> 0x3f);
    if (uVar8 < param_3) {
      if (plVar6 != plVar4) {
        do {
          if (plVar6 != param_2) {
            plVar4 = param_2;
            if (0xf < (ulonglong)param_2[3]) {
              plVar4 = (longlong *)*param_2;
            }
            FUN_140295800(plVar6,plVar4,param_2[2]);
          }
          puVar2 = FUN_140458460(local_68,param_2 + 4);
          FUN_140458a90(plVar6 + 4,puVar2);
          plVar4 = (longlong *)param_1[1];
          plVar6 = plVar6 + 0xc;
          param_2 = param_2 + 0xc;
        } while (plVar6 != plVar4);
      }
      puVar2 = FUN_140458100(param_2,param_3 - uVar8,plVar4);
      param_1[1] = (ulonglong)puVar2;
    }
    else {
      plVar4 = plVar6 + param_3 * 0xc;
      for (; param_3 != 0; param_3 = param_3 - 1) {
        if (plVar6 != param_2) {
          plVar5 = param_2;
          if (0xf < (ulonglong)param_2[3]) {
            plVar5 = (longlong *)*param_2;
          }
          FUN_140295800(plVar6,plVar5,param_2[2]);
        }
        puVar2 = FUN_140458460(local_68,param_2 + 4);
        FUN_140458a90(plVar6 + 4,puVar2);
        plVar6 = plVar6 + 0xc;
        param_2 = param_2 + 0xc;
      }
      plVar6 = (longlong *)param_1[1];
      for (plVar5 = plVar4; plVar5 != plVar6; plVar5 = plVar5 + 0xc) {
        FUN_1404587e0(plVar5);
      }
      param_1[1] = (ulonglong)plVar4;
    }
  }
  return;
}

/* [VA: 0x140457ad0 | MOBILeditForensic.exe.c:719539] */
void FUN_140457ad0(ulonglong *param_1,undefined4 *param_2,ulonglong param_3)

{
  void *pvVar1;
  undefined4 *puVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined4 *puVar5;
  longlong *plVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined4 *puVar9;
  void *pvVar10;
  ulonglong uVar11;
  
  puVar2 = (undefined4 *)*param_1;
  uVar11 = (longlong)(param_1[2] - (longlong)puVar2) / 0x30;
  if (uVar11 < param_3) {
    if (0x555555555555555 < param_3) {
                    // WARNING: Subroutine does not return
      FUN_1404590b0();
    }
    uVar7 = 0x555555555555555;
    if ((uVar11 <= 0x555555555555555 - (uVar11 >> 1)) &&
       (uVar7 = (uVar11 >> 1) + uVar11, uVar7 < param_3)) {
      uVar7 = param_3;
    }
    if (puVar2 != (undefined4 *)0x0) {
      puVar9 = (undefined4 *)param_1[1];
      for (; puVar2 != puVar9; puVar2 = puVar2 + 0xc) {
        FUN_1403ea740((longlong)puVar2);
      }
      pvVar1 = (void *)*param_1;
      pvVar10 = pvVar1;
      if ((0xfff < (ulonglong)(((longlong)(param_1[2] - (longlong)pvVar1) / 0x30) * 0x30)) &&
         (pvVar10 = *(void **)((longlong)pvVar1 - 8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
    }
    FUN_140458c00(param_1,uVar7);
    puVar2 = FUN_140458180((longlong)param_2,param_3,(undefined4 *)*param_1);
    param_1[1] = (ulonglong)puVar2;
  }
  else {
    puVar9 = (undefined4 *)param_1[1];
    lVar3 = ((longlong)puVar9 - (longlong)puVar2) / 6 +
            ((longlong)puVar9 - (longlong)puVar2 >> 0x3f);
    uVar11 = (lVar3 >> 3) - (lVar3 >> 0x3f);
    if (uVar11 < param_3) {
      if (puVar2 != puVar9) {
        plVar6 = (longlong *)(puVar2 + 2);
        plVar8 = (longlong *)(param_2 + 2);
        do {
          *puVar2 = *param_2;
          if (plVar6 != plVar8) {
            plVar4 = plVar8;
            if (0xf < (ulonglong)plVar8[3]) {
              plVar4 = (longlong *)*plVar8;
            }
            FUN_140295800(plVar6,plVar4,plVar8[2]);
          }
          *(char *)(plVar6 + 4) = (char)plVar8[4];
          puVar2 = puVar2 + 0xc;
          plVar6 = plVar6 + 6;
          param_2 = param_2 + 0xc;
          plVar8 = plVar8 + 6;
          puVar9 = (undefined4 *)param_1[1];
        } while (puVar2 != puVar9);
      }
      lVar3 = param_3 - uVar11;
      if (lVar3 != 0) {
        puVar2 = param_2 + 10;
        do {
          *puVar9 = puVar2[-10];
          FUN_140293c50((undefined8 *)(puVar9 + 2),(undefined8 *)(puVar2 + -8));
          *(undefined1 *)(puVar9 + 10) = *(undefined1 *)puVar2;
          puVar9 = puVar9 + 0xc;
          puVar2 = puVar2 + 0xc;
          lVar3 = lVar3 + -1;
        } while (lVar3 != 0);
      }
      param_1[1] = (ulonglong)puVar9;
    }
    else {
      puVar9 = puVar2 + param_3 * 0xc;
      if (param_3 != 0) {
        plVar6 = (longlong *)(puVar2 + 2);
        plVar8 = (longlong *)(param_2 + 2);
        do {
          *puVar2 = (int)plVar8[-1];
          if (plVar6 != plVar8) {
            plVar4 = plVar8;
            if (0xf < (ulonglong)plVar8[3]) {
              plVar4 = (longlong *)*plVar8;
            }
            FUN_140295800(plVar6,plVar4,plVar8[2]);
          }
          *(char *)(plVar6 + 4) = (char)plVar8[4];
          puVar2 = puVar2 + 0xc;
          plVar6 = plVar6 + 6;
          plVar8 = plVar8 + 6;
          param_3 = param_3 - 1;
        } while (param_3 != 0);
      }
      puVar2 = (undefined4 *)param_1[1];
      for (puVar5 = puVar9; puVar5 != puVar2; puVar5 = puVar5 + 0xc) {
        FUN_1403ea740((longlong)puVar5);
      }
      param_1[1] = (ulonglong)puVar9;
    }
  }
  return;
}

/* [VA: 0x140457d70 | MOBILeditForensic.exe.c:719661] */
void FUN_140457d70(QByteArray *param_1,QByteArray *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 0x18) {
    QByteArray::~QByteArray(param_1 + 8);
    QByteArray::~QByteArray(param_1);
  }
  return;
}

/* [VA: 0x140457db0 | MOBILeditForensic.exe.c:719673] */
QByteArray * FUN_140457db0(longlong *param_1,undefined4 *param_2,QByteArray *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  QByteArray *this;
  QByteArray *pQVar3;
  void *pvVar4;
  code *pcVar5;
  longlong lVar6;
  longlong lVar7;
  ulonglong uVar8;
  undefined4 *puVar9;
  longlong lVar10;
  undefined4 *puVar11;
  QByteArray *pQVar12;
  QByteArray *pQVar13;
  void *pvVar14;
  
  lVar7 = *param_1;
  lVar10 = ((longlong)param_2 - lVar7) / 6 + ((longlong)param_2 - lVar7 >> 0x3f);
  lVar6 = (param_1[1] - lVar7) / 0x18;
  if (lVar6 == 0xaaaaaaaaaaaaaaa) {
    FUN_140459090();
    pcVar5 = (code *)swi(3);
    pQVar13 = (QByteArray *)(*pcVar5)();
    return pQVar13;
  }
  uVar1 = lVar6 + 1;
  uVar2 = (param_1[2] - lVar7) / 0x18;
  if (0xaaaaaaaaaaaaaaa - (uVar2 >> 1) < uVar2) {
LAB_140458013:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar2 = (uVar2 >> 1) + uVar2;
  uVar8 = uVar1;
  if (uVar1 <= uVar2) {
    uVar8 = uVar2;
  }
  if (0xaaaaaaaaaaaaaaa < uVar8) goto LAB_140458013;
  uVar8 = uVar8 * 0x18;
  if (uVar8 == 0) {
    pQVar13 = (QByteArray *)0x0;
  }
  else if (uVar8 < 0x1000) {
    pQVar13 = (QByteArray *)FUN_140e361a4(uVar8);
  }
  else {
    if (uVar8 + 0x27 <= uVar8) goto LAB_140458013;
    lVar7 = FUN_140e361a4(uVar8 + 0x27);
    if (lVar7 == 0) goto LAB_14045800c;
    pQVar13 = (QByteArray *)(lVar7 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)(pQVar13 + -8) = lVar7;
  }
  this = pQVar13 + ((lVar10 >> 2) - (lVar10 >> 0x3f)) * 0x18;
  QByteArray::QByteArray(this,param_3);
  QByteArray::QByteArray(this + 8,param_3 + 8);
  *(undefined4 *)(this + 0x10) = *(undefined4 *)(param_3 + 0x10);
  puVar11 = (undefined4 *)param_1[1];
  puVar9 = (undefined4 *)*param_1;
  pQVar12 = pQVar13;
  if (param_2 != puVar11) {
    FUN_1404581f0(puVar9,param_2,pQVar13);
    puVar11 = (undefined4 *)param_1[1];
    puVar9 = param_2;
    pQVar12 = this + 0x18;
  }
  FUN_1404581f0(puVar9,puVar11,pQVar12);
  pQVar12 = (QByteArray *)*param_1;
  if (pQVar12 != (QByteArray *)0x0) {
    pQVar3 = (QByteArray *)param_1[1];
    for (; pQVar12 != pQVar3; pQVar12 = pQVar12 + 0x18) {
      QByteArray::~QByteArray(pQVar12 + 8);
      QByteArray::~QByteArray(pQVar12);
    }
    pvVar4 = (void *)*param_1;
    pvVar14 = pvVar4;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar4) / 0x18) * 0x18)) &&
       (pvVar14 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar14)))) {
LAB_14045800c:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar14);
  }
  *param_1 = (longlong)pQVar13;
  param_1[1] = (longlong)(pQVar13 + uVar1 * 0x18);
  param_1[2] = (longlong)(pQVar13 + uVar8);
  return this;
}

/* [VA: 0x140458020 | MOBILeditForensic.exe.c:719768] */
longlong * FUN_140458020(longlong *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  char cVar5;
  int iVar6;
  undefined4 uVar7;
  undefined8 *_Buf1;
  undefined8 *_Buf2;
  undefined8 *puVar8;
  ulonglong _Size;
  
  lVar1 = *param_1;
  *(undefined4 *)(param_2 + 1) = 0;
  param_2[2] = lVar1;
  puVar8 = *(undefined8 **)(lVar1 + 8);
  *param_2 = (longlong)puVar8;
  if (*(char *)((longlong)puVar8 + 0x19) == '\0') {
    uVar2 = param_3[2];
    uVar3 = param_3[3];
    do {
      *param_2 = (longlong)puVar8;
      _Buf1 = puVar8 + 4;
      _Buf2 = param_3;
      if (0xf < uVar3) {
        _Buf2 = (undefined8 *)*param_3;
      }
      uVar4 = puVar8[6];
      if (0xf < (ulonglong)puVar8[7]) {
        _Buf1 = (undefined8 *)*_Buf1;
      }
      _Size = uVar4;
      if (uVar2 < uVar4) {
        _Size = uVar2;
      }
      iVar6 = memcmp(_Buf1,_Buf2,_Size);
      if (iVar6 == 0) {
        if (uVar4 < uVar2) {
          cVar5 = -1;
          goto LAB_1404580b7;
        }
        if (uVar2 < uVar4) goto LAB_1404580b5;
LAB_1404580c3:
        param_2[2] = (longlong)puVar8;
        uVar7 = 1;
        puVar8 = (undefined8 *)*puVar8;
      }
      else {
        if (iVar6 < 0) {
          cVar5 = -1;
        }
        else {
LAB_1404580b5:
          cVar5 = '\x01';
        }
LAB_1404580b7:
        if (-1 < cVar5) goto LAB_1404580c3;
        puVar8 = (undefined8 *)puVar8[2];
        uVar7 = 0;
      }
      *(undefined4 *)(param_2 + 1) = uVar7;
    } while (*(char *)((longlong)puVar8 + 0x19) == '\0');
  }
  return param_2;
}

/* [VA: 0x140458100 | MOBILeditForensic.exe.c:719839] */
undefined8 * FUN_140458100(undefined8 *param_1,longlong param_2,undefined8 *param_3)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    FUN_140293c50(param_3,param_1);
    FUN_140458460(param_3 + 4,param_1 + 4);
    param_3 = param_3 + 0xc;
    param_1 = param_1 + 0xc;
  }
  return param_3;
}

/* [VA: 0x140458180 | MOBILeditForensic.exe.c:719853] */
undefined4 * FUN_140458180(longlong param_1,longlong param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  
  if (param_2 != 0) {
    puVar1 = (undefined1 *)(param_1 + 0x28);
    do {
      *param_3 = *(undefined4 *)(puVar1 + -0x28);
      FUN_140293c50((undefined8 *)(param_3 + 2),(undefined8 *)(puVar1 + -0x20));
      *(undefined1 *)(param_3 + 10) = *puVar1;
      param_3 = param_3 + 0xc;
      puVar1 = puVar1 + 0x30;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return param_3;
}

/* [VA: 0x1404581f0 | MOBILeditForensic.exe.c:719874] */
QByteArray * FUN_1404581f0(undefined4 *param_1,undefined4 *param_2,QByteArray *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  longlong lVar3;
  
  if (param_1 != param_2) {
    lVar3 = (longlong)param_3 - (longlong)param_1;
    puVar2 = param_1 + 4;
    do {
      QByteArray::QByteArray(param_3,(QByteArray *)(puVar2 + -4));
      QByteArray::QByteArray
                ((QByteArray *)(lVar3 + -8 + (longlong)puVar2),(QByteArray *)(puVar2 + -2));
      param_3 = param_3 + 0x18;
      *(undefined4 *)((longlong)puVar2 + lVar3) = *puVar2;
      puVar1 = puVar2 + 2;
      puVar2 = puVar2 + 6;
    } while (puVar1 != param_2);
  }
  return param_3;
}

/* [VA: 0x140458270 | MOBILeditForensic.exe.c:719899] */
undefined8 * FUN_140458270(undefined8 *param_1,ulonglong *param_2,longlong *param_3)

{
  void *pvVar1;
  void *pvVar2;
  ulonglong local_88;
  ulonglong uStack_80;
  ulonglong local_78;
  ulonglong uStack_70;
  longlong local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  ulonglong uStack_30;
  
  *(undefined1 *)(param_1 + 1) = 1;
  *param_1 = qunlocking::_anon_7173DCB9::CFuchsiaKeymaster::vftable;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  local_88 = *param_2;
  uStack_80 = param_2[1];
  local_78 = param_2[2];
  uStack_70 = param_2[3];
  param_2[3] = 0xf;
  param_2[2] = 0;
  *(undefined1 *)param_2 = 0;
  local_68 = 0;
  uStack_60 = 0;
  local_58 = 0;
  uStack_50 = 0;
  local_48 = 0;
  uStack_40 = 0;
  local_38 = 0;
  uStack_30 = 0;
  FUN_140457880(param_1 + 2,(longlong *)&local_88,1);
  _eh_vector_destructor_iterator_(&local_88,0x60,1,FUN_1404587e0);
  uStack_80 = *param_3;
  local_78 = param_3[1];
  uStack_70 = param_3[2];
  local_68 = param_3[3];
  param_3[3] = 0xf;
  param_3[2] = 0;
  *(undefined1 *)param_3 = 0;
  local_88 = local_88 & 0xffffffff00000000;
  uStack_60 = CONCAT71(uStack_60._1_7_,1);
  local_58 = CONCAT44(local_58._4_4_,2);
  uStack_50 = 0;
  local_48 = 0;
  uStack_40 = 0;
  local_38 = 0xf;
  uStack_30 = uStack_30 & 0xffffffffffffff00;
  FUN_140457ad0(param_1 + 5,(undefined4 *)&local_88,2);
  _eh_vector_destructor_iterator_(&local_88,0x30,2,FUN_1403ea740);
  if (0xf < param_2[3]) {
    pvVar1 = (void *)*param_2;
    pvVar2 = pvVar1;
    if ((0xfff < param_2[3] + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  if (0xf < (ulonglong)param_3[3]) {
    pvVar1 = (void *)*param_3;
    pvVar2 = pvVar1;
    if ((0xfff < param_3[3] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  return param_1;
}

/* [VA: 0x140458460 | MOBILeditForensic.exe.c:719992] */
undefined8 * FUN_140458460(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  uint uVar3;
  undefined8 uVar4;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  uVar1 = param_2[7];
  param_1[7] = uVar1;
  uVar3 = (uint)uVar1 & 3;
  if ((uVar1 & 3) != 0) {
    if (uVar3 == 1) {
      lVar2 = param_2[6];
      param_1[6] = lVar2;
      uVar4 = (**(code **)(lVar2 + 8))(param_2[5]);
      param_1[5] = uVar4;
      return param_1;
    }
    if (uVar3 == 2) {
      lVar2 = param_2[6];
      param_1[6] = lVar2;
      (**(code **)(lVar2 + 8))();
      return param_1;
    }
  }
  uVar4 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = uVar4;
  uVar4 = param_2[3];
  param_1[2] = param_2[2];
  param_1[3] = uVar4;
  uVar4 = param_2[5];
  param_1[4] = param_2[4];
  param_1[5] = uVar4;
  param_1[6] = param_2[6];
  return param_1;
}

/* [VA: 0x140458560 | MOBILeditForensic.exe.c:720041] */
void FUN_140458560(undefined8 *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = (longlong *)param_1[1];
  for (plVar2 = (longlong *)*param_1; plVar2 != plVar1; plVar2 = plVar2 + 0xc) {
    FUN_1404587e0(plVar2);
  }
  return;
}

/* [VA: 0x1404585a0 | MOBILeditForensic.exe.c:720056] */
void FUN_1404585a0(longlong *param_1)

{
  longlong lVar1;
  longlong lVar2;
  
  lVar1 = param_1[1];
  for (lVar2 = *param_1; lVar2 != lVar1; lVar2 = lVar2 + 0x30) {
    FUN_1403ea740(lVar2);
  }
  return;
}

/* [VA: 0x1404585e0 | MOBILeditForensic.exe.c:720071] */
void FUN_1404585e0(longlong *param_1)

{
  FUN_1403386c0(param_1,param_1,*(longlong **)(*param_1 + 8));
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:720081] */
void thunk_FUN_140458ef0(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  longlong *plVar3;
  void *pvVar4;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar3 != plVar1; plVar3 = plVar3 + 0xc) {
      FUN_1404587e0(plVar3);
    }
    pvVar2 = (void *)*param_1;
    pvVar4 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x60) * 0x60)) &&
       (pvVar4 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* [VA: 0x140458620 | MOBILeditForensic.exe.c:720113] */
void FUN_140458620(longlong *param_1)

{
  QByteArray *pQVar1;
  void *pvVar2;
  QByteArray *this;
  void *pvVar3;
  
  this = (QByteArray *)*param_1;
  if (this != (QByteArray *)0x0) {
    pQVar1 = (QByteArray *)param_1[1];
    for (; this != pQVar1; this = this + 0x18) {
      QByteArray::~QByteArray(this + 8);
      QByteArray::~QByteArray(this);
    }
    pvVar2 = (void *)*param_1;
    pvVar3 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x18) * 0x18)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* [VA: 0x140458700 | MOBILeditForensic.exe.c:720146] */
void FUN_140458700(longlong *param_1)

{
  longlong lVar1;
  void *pvVar2;
  longlong lVar3;
  QByteArray *this;
  void *pvVar4;
  
  lVar3 = *param_1;
  if (lVar3 != 0) {
    lVar1 = param_1[1];
    if (lVar3 != lVar1) {
      this = (QByteArray *)(lVar3 + 0x100);
      do {
        QByteArray::~QByteArray(this);
        lVar3 = lVar3 + 0x108;
        this = this + 0x108;
      } while (lVar3 != lVar1);
    }
    pvVar2 = (void *)*param_1;
    pvVar4 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x108) * 0x108)) &&
       (pvVar4 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* [VA: 0x1404587e0 | MOBILeditForensic.exe.c:720184] */
void FUN_1404587e0(longlong *param_1)

{
  void *pvVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  void *pvVar4;
  
  if ((*(uint *)(param_1 + 0xb) & 3) == 1) {
    puVar2 = (undefined8 *)param_1[10];
    plVar3 = (longlong *)param_1[9];
  }
  else {
    if ((*(uint *)(param_1 + 0xb) & 3) != 2) goto LAB_140458816;
    puVar2 = (undefined8 *)param_1[10];
    plVar3 = param_1 + 4;
  }
  (*(code *)*puVar2)(plVar3);
LAB_140458816:
  param_1[0xb] = 0;
  if (0xf < (ulonglong)param_1[3]) {
    pvVar1 = (void *)*param_1;
    pvVar4 = pvVar1;
    if ((0xfff < param_1[3] + 1U) &&
       (pvVar4 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  return;
}

/* [VA: 0x140458880 | MOBILeditForensic.exe.c:720223] */
void FUN_140458880(QByteArray *param_1)

{
  QByteArray::~QByteArray(param_1 + 8);
                    // WARNING: Could not recover jumptable at 0x00014045889b. Too many branches
                    // WARNING: Treating indirect jump as call
  QByteArray::~QByteArray(param_1);
  return;
}

/* [VA: 0x1404588b0 | MOBILeditForensic.exe.c:720235] */
longlong * FUN_1404588b0(longlong *param_1,undefined8 *param_2)

{
  longlong lVar1;
  uint uVar2;
  longlong *plVar3;
  longlong *local_38;
  longlong *plStack_30;
  longlong *local_28;
  undefined8 uStack_20;
  longlong *local_18;
  
  FUN_140458020(param_1,(longlong *)&local_28,param_2);
  if (*(char *)((longlong)local_18 + 0x19) == '\0') {
    uVar2 = FUN_140439ee0(param_1,param_2,local_18 + 4);
    if ((char)uVar2 == '\0') goto LAB_14045898b;
  }
  if (param_1[1] == 0x2aaaaaaaaaaaaaa) {
                    // WARNING: Subroutine does not return
    FUN_14010ca90();
  }
  lVar1 = *param_1;
  plStack_30 = (longlong *)0x0;
  local_38 = param_1;
  plVar3 = (longlong *)FUN_140e361a4(0x60);
  plStack_30 = plVar3;
  FUN_140293c50(plVar3 + 4,param_2);
  plVar3[8] = 0;
  plVar3[9] = 0;
  plVar3[10] = 0;
  plVar3[0xb] = 0xf;
  *(undefined1 *)(plVar3 + 8) = 0;
  *plVar3 = lVar1;
  plVar3[1] = lVar1;
  plVar3[2] = lVar1;
  *(undefined2 *)(plVar3 + 3) = 0;
  local_38 = local_28;
  plStack_30 = (longlong *)uStack_20;
  local_18 = FUN_140458c90(param_1,(longlong *)&local_38,plVar3);
LAB_14045898b:
  return local_18 + 8;
}

/* [VA: 0x1404589b0 | MOBILeditForensic.exe.c:720280] */
void * FUN_1404589b0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1404589e0 | MOBILeditForensic.exe.c:720291] */
void * FUN_1404589e0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140458a10 | MOBILeditForensic.exe.c:720302] */
void * FUN_140458a10(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140458a40 | MOBILeditForensic.exe.c:720313] */
void * FUN_140458a40(void *param_1,uint param_2)

{
  FUN_140458fb0((longlong *)((longlong)param_1 + 0x28));
  FUN_140458ef0((longlong *)((longlong)param_1 + 0x10));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140458a90 | MOBILeditForensic.exe.c:720326] */
void FUN_140458a90(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined8 uVar3;
  uint uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  
  if ((*(uint *)(param_1 + 7) & 3) == 1) {
    puVar5 = (undefined8 *)param_1[6];
    puVar6 = (undefined8 *)param_1[5];
LAB_140458ac5:
    (*(code *)*puVar5)(puVar6);
  }
  else if ((*(uint *)(param_1 + 7) & 3) == 2) {
    puVar5 = (undefined8 *)param_1[6];
    puVar6 = param_1;
    goto LAB_140458ac5;
  }
  param_1[7] = 0;
  uVar1 = param_2[7];
  param_1[7] = uVar1;
  uVar4 = (uint)uVar1 & 3;
  if ((uVar1 & 3) == 0) {
LAB_140458b16:
    uVar3 = param_2[1];
    *param_1 = *param_2;
    param_1[1] = uVar3;
    uVar3 = param_2[3];
    param_1[2] = param_2[2];
    param_1[3] = uVar3;
    uVar3 = param_2[5];
    param_1[4] = param_2[4];
    param_1[5] = uVar3;
    param_1[6] = param_2[6];
  }
  else if (uVar4 == 1) {
    param_1[6] = param_2[6];
    param_1[5] = param_2[5];
    param_2[7] = 0;
  }
  else {
    if (uVar4 != 2) goto LAB_140458b16;
    lVar2 = param_2[6];
    param_1[6] = lVar2;
    (**(code **)(lVar2 + 0x10))(param_1,param_2);
  }
  if ((*(uint *)(param_2 + 7) & 3) == 1) {
    puVar5 = (undefined8 *)param_2[5];
  }
  else {
    puVar5 = param_2;
    if ((*(uint *)(param_2 + 7) & 3) != 2) goto LAB_140458b5a;
  }
  (**(code **)param_2[6])(puVar5);
LAB_140458b5a:
  param_2[7] = 0;
  return;
}

/* [VA: 0x140458b70 | MOBILeditForensic.exe.c:720390] */
void FUN_140458b70(ulonglong *param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  if (param_2 < 0x2aaaaaaaaaaaaab) {
    uVar3 = param_2 * 0x60;
    if (uVar3 == 0) {
      uVar2 = 0;
    }
    else if (uVar3 < 0x1000) {
      uVar2 = FUN_140e361a4(uVar3);
    }
    else {
      if (uVar3 + 0x27 <= uVar3) goto LAB_140458bf2;
      lVar1 = FUN_140e361a4(uVar3 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      uVar2 = lVar1 + 0x27U & 0xffffffffffffffe0;
      *(longlong *)(uVar2 - 8) = lVar1;
    }
    *param_1 = uVar2;
    param_1[1] = uVar2;
    param_1[2] = uVar2 + uVar3;
    return;
  }
LAB_140458bf2:
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}

/* [VA: 0x140458c00 | MOBILeditForensic.exe.c:720427] */
void FUN_140458c00(ulonglong *param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  if (param_2 < 0x555555555555556) {
    uVar3 = param_2 * 0x30;
    if (uVar3 == 0) {
      uVar2 = 0;
    }
    else if (uVar3 < 0x1000) {
      uVar2 = FUN_140e361a4(uVar3);
    }
    else {
      if (uVar3 + 0x27 <= uVar3) goto LAB_140458c82;
      lVar1 = FUN_140e361a4(uVar3 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      uVar2 = lVar1 + 0x27U & 0xffffffffffffffe0;
      *(longlong *)(uVar2 - 8) = lVar1;
    }
    *param_1 = uVar2;
    param_1[1] = uVar2;
    param_1[2] = uVar2 + uVar3;
    return;
  }
LAB_140458c82:
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}

/* [VA: 0x140458c90 | MOBILeditForensic.exe.c:720464] */
longlong * FUN_140458c90(longlong *param_1,longlong *param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  
  param_1[1] = param_1[1] + 1;
  plVar2 = (longlong *)*param_1;
  plVar6 = (longlong *)*param_2;
  param_3[1] = (longlong)plVar6;
  if (plVar6 == plVar2) {
    *plVar2 = (longlong)param_3;
    plVar2[1] = (longlong)param_3;
    plVar2[2] = (longlong)param_3;
    *(undefined1 *)(param_3 + 3) = 1;
    return param_3;
  }
  if ((int)param_2[1] == 0) {
    plVar6[2] = (longlong)param_3;
    if (plVar6 == (longlong *)plVar2[2]) {
      plVar2[2] = (longlong)param_3;
    }
  }
  else {
    *plVar6 = (longlong)param_3;
    if (plVar6 == (longlong *)*plVar2) {
      *plVar2 = (longlong)param_3;
    }
  }
  cVar1 = *(char *)(param_3[1] + 0x18);
  plVar6 = param_3;
  do {
    if (cVar1 != '\0') {
      *(undefined1 *)(plVar2[1] + 0x18) = 1;
      return param_3;
    }
    plVar7 = (longlong *)plVar6[1];
    lVar3 = *(longlong *)plVar7[1];
    if (plVar7 == (longlong *)lVar3) {
      lVar3 = ((longlong *)plVar7[1])[2];
      if (*(char *)(lVar3 + 0x18) == '\0') {
        *(undefined1 *)(plVar7 + 3) = 1;
        *(undefined1 *)(lVar3 + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar6 = *(longlong **)(plVar6[1] + 8);
      }
      else {
        plVar8 = (longlong *)plVar7[2];
        if (plVar6 == plVar8) {
          plVar7[2] = *plVar8;
          if (*(char *)(*plVar8 + 0x19) == '\0') {
            *(longlong **)(*plVar8 + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == (longlong *)*(longlong *)(*param_1 + 8)) {
            *(longlong **)(*param_1 + 8) = plVar8;
          }
          else {
            plVar6 = (longlong *)plVar7[1];
            if (plVar7 == (longlong *)*plVar6) {
              *plVar6 = (longlong)plVar8;
            }
            else {
              plVar6[2] = (longlong)plVar8;
            }
          }
          *plVar8 = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar6 = plVar7;
        }
        *(undefined1 *)(plVar6[1] + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar7 = *(longlong **)(plVar6[1] + 8);
        plVar8 = (longlong *)*plVar7;
        *plVar7 = plVar8[2];
        if (*(char *)(plVar8[2] + 0x19) == '\0') {
          *(longlong **)(plVar8[2] + 8) = plVar7;
        }
        plVar8[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*param_1 + 8)) {
          *(longlong **)(*param_1 + 8) = plVar8;
          plVar8[2] = (longlong)plVar7;
        }
        else {
          plVar4 = (longlong *)plVar7[1];
          if (plVar7 == (longlong *)plVar4[2]) {
            plVar4[2] = (longlong)plVar8;
            plVar8[2] = (longlong)plVar7;
          }
          else {
            *plVar4 = (longlong)plVar8;
            plVar8[2] = (longlong)plVar7;
          }
        }
LAB_140458ecd:
        plVar7[1] = (longlong)plVar8;
      }
    }
    else {
      if (*(char *)(lVar3 + 0x18) != '\0') {
        plVar8 = (longlong *)*plVar7;
        if (plVar6 == plVar8) {
          *plVar7 = plVar8[2];
          if (*(char *)(plVar8[2] + 0x19) == '\0') {
            *(longlong **)(plVar8[2] + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == (longlong *)*(longlong *)(*param_1 + 8)) {
            *(longlong **)(*param_1 + 8) = plVar8;
          }
          else {
            puVar5 = (undefined8 *)plVar7[1];
            if (plVar7 == (longlong *)puVar5[2]) {
              puVar5[2] = plVar8;
            }
            else {
              *puVar5 = plVar8;
            }
          }
          plVar8[2] = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar6 = plVar7;
        }
        *(undefined1 *)(plVar6[1] + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar7 = *(longlong **)(plVar6[1] + 8);
        plVar8 = (longlong *)plVar7[2];
        plVar7[2] = *plVar8;
        if (*(char *)(*plVar8 + 0x19) == '\0') {
          *(longlong **)(*plVar8 + 8) = plVar7;
        }
        plVar8[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*param_1 + 8)) {
          *(longlong **)(*param_1 + 8) = plVar8;
        }
        else {
          puVar5 = (undefined8 *)plVar7[1];
          if (plVar7 == (longlong *)*puVar5) {
            *puVar5 = plVar8;
          }
          else {
            puVar5[2] = plVar8;
          }
        }
        *plVar8 = (longlong)plVar7;
        goto LAB_140458ecd;
      }
      *(undefined1 *)(plVar7 + 3) = 1;
      *(undefined1 *)(lVar3 + 0x18) = 1;
      *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
      plVar6 = *(longlong **)(plVar6[1] + 8);
    }
    cVar1 = *(char *)(plVar6[1] + 0x18);
  } while( true );
}

/* [VA: 0x140458ef0 | MOBILeditForensic.exe.c:720628] */
void FUN_140458ef0(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  longlong *plVar3;
  void *pvVar4;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar3 != plVar1; plVar3 = plVar3 + 0xc) {
      FUN_1404587e0(plVar3);
    }
    pvVar2 = (void *)*param_1;
    pvVar4 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x60) * 0x60)) &&
       (pvVar4 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* [VA: 0x140458fb0 | MOBILeditForensic.exe.c:720660] */
void FUN_140458fb0(longlong *param_1)

{
  longlong lVar1;
  void *pvVar2;
  longlong lVar3;
  void *pvVar4;
  
  lVar3 = *param_1;
  if (lVar3 != 0) {
    lVar1 = param_1[1];
    for (; lVar3 != lVar1; lVar3 = lVar3 + 0x30) {
      FUN_1403ea740(lVar3);
    }
    pvVar2 = (void *)*param_1;
    pvVar4 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x30) * 0x30)) &&
       (pvVar4 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* [VA: 0x140459070 | MOBILeditForensic.exe.c:720692] */
void FUN_140459070(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x140459090 | MOBILeditForensic.exe.c:720701] */
void FUN_140459090(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x1404590b0 | MOBILeditForensic.exe.c:720710] */
void FUN_1404590b0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x1404590d0 | MOBILeditForensic.exe.c:720719] */
ulonglong FUN_1404590d0(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (param_2 < 0x2aaaaaaaaaaaaab) {
    sVar3 = param_2 * 0x60;
    if (sVar3 == 0) {
      return 0;
    }
    if (sVar3 < 0x1000) {
      uVar2 = FUN_140e361a4(sVar3);
      return uVar2;
    }
    if (sVar3 < sVar3 + 0x27) {
      lVar1 = FUN_140e361a4(sVar3 + 0x27);
      if (lVar1 != 0) {
        uVar2 = lVar1 + 0x27U & 0xffffffffffffffe0;
        *(longlong *)(uVar2 - 8) = lVar1;
        return uVar2;
      }
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}

/* [VA: 0x140459140 | MOBILeditForensic.exe.c:720752] */
void FUN_140459140(void)

{
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:720760] */
// Library Function - Multiple Matches With Same Base Name
//  public: void __cdecl std::allocator<struct `protected: int __cdecl GSI1::readHash(unsigned
// short,long,long) __ptr64'::`2'::FileSymbolInfo>::deallocate(struct `protected: int __cdecl
// GSI1::readHash(unsigned short,long,long) __ptr64'::`2'::FileSymbolInfo * __ptr64 const,unsigned
// __int64) __ptr64
//  public: void __cdecl std::allocator<struct GSISymbolEntry>::deallocate(struct GSISymbolEntry *
// __ptr64 const,unsigned __int64) __ptr64
// 
// Library: Visual Studio 2019 Release

void deallocate(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 0x18)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x1404591a0 | MOBILeditForensic.exe.c:720788] */
ulonglong * FUN_1404591a0(longlong param_1,ulonglong *param_2)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  uVar2 = (*(longlong *)(param_1 + 0x18) - *(longlong *)(param_1 + 0x10)) / 0x60;
  if (uVar2 != 0) {
    if (0x2aaaaaaaaaaaaaa < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_140459070();
    }
    FUN_140458b70(param_2,uVar2);
    puVar4 = (undefined8 *)*param_2;
    puVar1 = *(undefined8 **)(param_1 + 0x18);
    for (puVar3 = *(undefined8 **)(param_1 + 0x10); puVar3 != puVar1; puVar3 = puVar3 + 0xc) {
      FUN_140293c50(puVar4,puVar3);
      FUN_140458460(puVar4 + 4,puVar3 + 4);
      puVar4 = puVar4 + 0xc;
    }
    param_2[1] = (ulonglong)puVar4;
  }
  return param_2;
}

/* [VA: 0x140459280 | MOBILeditForensic.exe.c:720820] */
QByteArray * FUN_140459280(undefined8 param_1,QByteArray *param_2,QByteArray *param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  QByteArray *pQVar3;
  undefined8 *local_res18 [2];
  undefined8 local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  undefined8 uStack_28;
  char local_20 [24];
  
  if (*(int *)(*(longlong *)param_3 + 4) == 0x10) {
    local_40 = 0x4645454246454542;
    uStack_38 = 0x4645454246454542;
    local_30 = 0x4645454246454542;
    uStack_28 = 0x4645454246454542;
    builtin_strncpy(local_20,"ONLY_FOR_tee_fs_ssk",0x14);
    pQVar3 = (QByteArray *)QByteArray::fromRawData((char *)local_res18,(int)&local_40);
    FUN_1405e0e10(param_2,param_3,pQVar3);
    QByteArray::~QByteArray((QByteArray *)local_res18);
  }
  else {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0x119);
    QTextStream::operator<<((QTextStream *)*puVar2,"Bad huk size");
    if (local_res18[0] != (undefined8 *)0x0) {
      (**(code **)*local_res18[0])(local_res18[0],1);
    }
    QByteArray::QByteArray(param_2);
  }
  return param_2;
}

/* [VA: 0x1404593b0 | MOBILeditForensic.exe.c:720859] */
QByteArray *
FUN_1404593b0(undefined8 param_1,QByteArray *param_2,QByteArray *param_3,QByteArray *param_4)

{
  QByteArray *local_res10 [3];
  
  local_res10[0] = param_2;
  QByteArray::QByteArray((QByteArray *)local_res10,param_4);
  if (*(int *)(local_res10[0] + 4) == 0) {
    QByteArray::append((QByteArray *)local_res10,'\0');
  }
  FUN_1405e0e10(param_2,param_3,(QByteArray *)local_res10);
  QByteArray::~QByteArray((QByteArray *)local_res10);
  return param_2;
}

/* [VA: 0x140459420 | MOBILeditForensic.exe.c:720877] */
undefined8 * FUN_140459420(undefined8 *param_1,char *param_2,ulonglong param_3)

{
  char *pcVar1;
  ulonglong uVar2;
  
  if (param_3 + 0x18 <= *(ulonglong *)(param_2 + 0x10)) {
    uVar2 = *(ulonglong *)(param_2 + 0x18);
    pcVar1 = param_2;
    if (0xf < uVar2) {
      pcVar1 = *(char **)param_2;
    }
    if (*pcVar1 == '\0') {
      pcVar1 = param_2;
      if (0xf < uVar2) {
        pcVar1 = *(char **)param_2;
      }
      if (pcVar1[1] == '\0') {
        pcVar1 = param_2;
        if (0xf < uVar2) {
          pcVar1 = *(char **)param_2;
        }
        if (pcVar1[2] == '\0') {
          pcVar1 = param_2;
          if (0xf < *(ulonglong *)(param_2 + 0x18)) {
            pcVar1 = *(char **)param_2;
          }
          if (pcVar1[3] == '\0') {
            *param_1 = 0;
            param_1[1] = 0;
            param_1[2] = 0;
            param_1[3] = 0;
            if (0x17 < *(ulonglong *)(param_2 + 0x10)) {
              uVar2 = *(ulonglong *)(param_2 + 0x10) - 0x18;
              if (uVar2 < param_3) {
                param_3 = uVar2;
              }
              if (0xf < *(ulonglong *)(param_2 + 0x18)) {
                param_2 = *(char **)param_2;
              }
              FUN_1400ff800(param_1,param_2 + 0x18,param_3);
              return param_1;
            }
                    // WARNING: Subroutine does not return
            FUN_140313790();
          }
        }
      }
    }
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  return param_1;
}

/* [VA: 0x1404594f0 | MOBILeditForensic.exe.c:720937] */
ulonglong FUN_1404594f0(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  ulonglong uVar4;
  longlong *plVar5;
  void *pvVar6;
  size_t sVar7;
  byte local_res8;
  undefined7 uStackX_9;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  void *local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  ulonglong uStack_30;
  void *local_28 [3];
  ulonglong local_10;
  
  if (*(longlong *)(param_1 + 0x40) == 0) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,(undefined8 *)&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0x102);
    pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Fuchsia gatekeeper key is empty");
  }
  else {
    if (param_2[1] == 0x3a) {
      local_48 = (void *)0x0;
      uStack_40 = 0;
      local_38 = 0;
      uStack_30 = 0;
      FUN_1400ff800(&local_48,(void *)*param_2,0x11);
      if ((ulonglong)param_2[1] < 0x11) {
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      uVar4 = param_2[1] - 0x11;
      sVar7 = 8;
      if (uVar4 < 8) {
        sVar7 = uVar4;
      }
      local_68 = (void *)0x0;
      uStack_60 = 0;
      local_58 = 0;
      uStack_50 = 0;
      FUN_1400ff800(&local_68,(void *)(*param_2 + 0x11),sVar7);
      FUN_140388140(local_28,(ulonglong)local_res8,&local_68,&local_48);
      FUN_14030e920(param_2 + 6,(longlong *)local_28);
      if (0xf < local_10) {
        pvVar6 = local_28[0];
        if ((0xfff < local_10 + 1) &&
           (pvVar6 = *(void **)((longlong)local_28[0] + -8),
           0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar6);
      }
      if (0xf < uStack_50) {
        pvVar6 = local_68;
        if ((0xfff < uStack_50 + 1) &&
           (pvVar6 = *(void **)((longlong)local_68 + -8),
           0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar6);
      }
      if (0xf < uStack_30) {
        pvVar6 = local_48;
        if ((0xfff < uStack_30 + 1) &&
           (pvVar6 = *(void **)((longlong)local_48 + -8),
           0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar6);
      }
      plVar5 = (longlong *)(param_1 + 0x30);
      if (param_2 + 2 != plVar5) {
        if (0xf < *(ulonglong *)(param_1 + 0x48)) {
          plVar5 = (longlong *)*plVar5;
        }
        FUN_140295800(param_2 + 2,plVar5,*(size_t *)(param_1 + 0x40));
      }
      if (0x18 < (ulonglong)param_2[1]) {
        uVar4 = param_2[1] - 0x19;
        sVar7 = 0x20;
        if (uVar4 < 0x20) {
          sVar7 = uVar4;
        }
        plVar5 = FUN_140295800(param_2 + 0xe,(void *)(*param_2 + 0x19),sVar7);
        *(undefined4 *)(param_2 + 0x12) = 0;
        return CONCAT71((int7)((ulonglong)plVar5 >> 8),1);
      }
                    // WARNING: Subroutine does not return
      FUN_1404571c0();
    }
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,(undefined8 *)&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0x107);
    pQVar3 = QTextStream::operator<<
                       ((QTextStream *)*puVar2,"Invalid Fuchsia password_handle_t size: ");
    pQVar3 = QTextStream::operator<<(pQVar3,param_2[1]);
  }
  puVar2 = (undefined8 *)CONCAT71(uStackX_9,local_res8);
  if (puVar2 != (undefined8 *)0x0) {
    pQVar3 = (QTextStream *)(**(code **)*puVar2)(puVar2,1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}

/* [VA: 0x140459790 | MOBILeditForensic.exe.c:721057] */
ulonglong FUN_140459790(longlong param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  undefined8 *local_res8 [4];
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_18 = *param_2;
  uStack_14 = param_2[1];
  uStack_10 = param_2[2];
  uStack_c = param_2[3];
  uVar1 = (**(code **)(**(longlong **)(param_1 + 0x28) + 0x10))
                    (*(longlong **)(param_1 + 0x28),&local_18,*(undefined8 *)(param_2 + 0x18),
                     param_2 + 0x1a);
  if ((char)uVar1 == '\0') {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0xe9);
    pQVar4 = QTextStream::operator<<
                       ((QTextStream *)*puVar3,"Failed getting Fuchsia AES key material");
    if (local_res8[0] != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*local_res8[0])(local_res8[0],1);
    }
    return (ulonglong)pQVar4 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}

/* [VA: 0x140459820 | MOBILeditForensic.exe.c:721094] */
ulonglong FUN_140459820(longlong param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  undefined8 *local_res8 [4];
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_18 = *param_2;
  uStack_14 = param_2[1];
  uStack_10 = param_2[2];
  uStack_c = param_2[3];
  uVar1 = (**(code **)(**(longlong **)(param_1 + 0x28) + 0x18))
                    (*(longlong **)(param_1 + 0x28),&local_18,param_2 + 6);
  if ((char)uVar1 == '\0') {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0xf5);
    pQVar4 = QTextStream::operator<<
                       ((QTextStream *)*puVar3,"Failed getting Fuchsia RSA key material");
    if (local_res8[0] != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*local_res8[0])(local_res8[0],1);
    }
    return (ulonglong)pQVar4 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}

/* [VA: 0x1404598a0 | MOBILeditForensic.exe.c:721130] */
undefined8 FUN_1404598a0(longlong param_1)

{
  QVariant *pQVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  QByteArray *pQVar5;
  longlong *plVar6;
  void **ppvVar7;
  undefined8 uVar8;
  ulonglong *puVar9;
  void *pvVar10;
  longlong local_res8;
  longlong local_res10;
  longlong local_res18;
  longlong local_res20;
  void **local_f8;
  undefined4 local_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  undefined4 local_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  void *local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  ulonglong uStack_b8;
  longlong local_b0;
  void *local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  ulonglong uStack_90;
  char local_88 [24];
  longlong local_70;
  longlong lStack_68;
  longlong local_60;
  longlong lStack_58;
  ulonglong local_50;
  ulonglong uStack_48;
  ulonglong local_40;
  ulonglong uStack_38;
  
  puVar3 = (undefined8 *)0x0;
  pQVar1 = FUN_140415a30(*(undefined8 **)(param_1 + 0x18),(QVariant *)&local_f0,3);
  QVariant::toByteArray(pQVar1);
  QVariant::~QVariant((QVariant *)&local_f0);
  if (*(int *)(local_res10 + 4) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_f8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0xbf);
    QTextStream::operator<<((QTextStream *)*puVar3,"Failed getting Fuchsia master key");
    if (local_f8 != (void **)0x0) {
      (**(code **)*local_f8)(local_f8,1);
    }
    uVar8 = 0;
  }
  else {
    pQVar1 = FUN_140415a30(*(undefined8 **)(param_1 + 0x18),(QVariant *)&local_d0,6);
    QVariant::toByteArray(pQVar1);
    QVariant::~QVariant((QVariant *)&local_d0);
    if (*(int *)(local_b0 + 4) == 0) {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_f8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                             ,0xc5);
      QTextStream::operator<<((QTextStream *)*puVar3,"Failed getting Fuchsia RPMB");
      if (local_f8 != (void **)0x0) {
        (**(code **)*local_f8)(local_f8,1);
      }
      uVar8 = 0;
    }
    else {
      if (*(int *)(local_res10 + 4) == 0x10) {
        local_f0 = 0x46454542;
        uStack_ec = 0x46454542;
        uStack_e8 = 0x46454542;
        uStack_e4 = 0x46454542;
        local_e0 = 0x46454542;
        uStack_dc = 0x46454542;
        uStack_d8 = 0x46454542;
        uStack_d4 = 0x46454542;
        local_a8 = (void *)0x4645454246454542;
        uStack_a0 = 0x4645454246454542;
        local_98 = 0x4645454246454542;
        uStack_90 = 0x4645454246454542;
        builtin_strncpy(local_88,"ONLY_FOR_tee_fs_ssk",0x14);
        pQVar5 = (QByteArray *)QByteArray::fromRawData((char *)&local_f8,(int)&local_a8);
        FUN_1405e0e10((QByteArray *)&local_res8,(QByteArray *)&local_res10,pQVar5);
        QByteArray::~QByteArray((QByteArray *)&local_f8);
      }
      else {
        lVar2 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar2,&local_f8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                               ,0x119);
        QTextStream::operator<<((QTextStream *)*puVar4,"Bad huk size");
        if (local_f8 != (void **)0x0) {
          (**(code **)*local_f8)(local_f8,1);
        }
        QByteArray::QByteArray((QByteArray *)&local_res8);
      }
      if (*(int *)(local_res8 + 4) == 0) {
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_f8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                               ,0xcb);
        QTextStream::operator<<((QTextStream *)*puVar3,"Failed deriving Fuchsia SSK");
        if (local_f8 != (void **)0x0) {
          (**(code **)*local_f8)(local_f8,1);
        }
        uVar8 = 0;
      }
      else {
        pQVar5 = FUN_14045a100(param_1,(QByteArray *)&local_f8,(QByteArray *)&local_res8);
        plVar6 = (longlong *)QByteArray::toStdString(pQVar5);
        FUN_14030e920((longlong *)(param_1 + 0x30),plVar6);
        if (0xf < uStack_b8) {
          pvVar10 = local_d0;
          if ((0xfff < uStack_b8 + 1) &&
             (pvVar10 = *(void **)((longlong)local_d0 + -8),
             0x1f < (ulonglong)((longlong)local_d0 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar10);
        }
        local_c0 = 0;
        uStack_b8 = 0xf;
        local_d0 = (void *)((ulonglong)local_d0 & 0xffffffffffffff00);
        QByteArray::~QByteArray((QByteArray *)&local_f8);
        if (*(longlong *)(param_1 + 0x40) == 0) {
          lVar2 = FUN_1400e1f80();
          puVar4 = FUN_140565240(lVar2,&local_f8,3,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                                 ,0xd1);
          QTextStream::operator<<((QTextStream *)*puVar4,"Failed deriving Fuchsia keymaster key");
          if (local_f8 != (void **)0x0) {
            (**(code **)*local_f8)(local_f8,1);
          }
        }
        pQVar5 = (QByteArray *)&local_b0;
        FUN_14045acc0(param_1,(QByteArray *)&local_res20,(QByteArray *)&local_res8,pQVar5);
        if (*(int *)(local_res20 + 4) == 0) {
          lVar2 = FUN_1400e1f80();
          puVar3 = FUN_140565240(lVar2,&local_f8,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                                 ,0xd6);
          QTextStream::operator<<((QTextStream *)*puVar3,"Failed deriving Fuchsia keymaster key");
          if (local_f8 != (void **)0x0) {
            (**(code **)*local_f8)(local_f8,1);
          }
          uVar8 = 0;
        }
        else {
          local_f8 = &local_a8;
          uStack_c8 = 0;
          local_c0 = 6;
          uStack_b8 = 0xf;
          local_d0 = (void *)0x6174656d6276;
          ppvVar7 = (void **)FUN_14041b2b0(*(longlong **)(param_1 + 8),&local_a8,&local_d0,pQVar5);
          uVar8 = FUN_140416ba0(*(undefined8 **)(param_1 + 0x18));
          FUN_140415bc0((QByteArray *)&local_res18,(int)uVar8,ppvVar7);
          if (0xf < uStack_b8) {
            pvVar10 = local_d0;
            if ((0xfff < uStack_b8 + 1) &&
               (pvVar10 = *(void **)((longlong)local_d0 + -8),
               0x1f < (ulonglong)((longlong)local_d0 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar10);
          }
          if (*(int *)(local_res18 + 4) == 0) {
            lVar2 = FUN_1400e1f80();
            puVar4 = FUN_140565240(lVar2,&local_f8,3,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                                   ,0xdc);
            QTextStream::operator<<((QTextStream *)*puVar4,"Fuchsia root_of_trust is empty");
            if (local_f8 != (void **)0x0) {
              (**(code **)*local_f8)(local_f8,1);
            }
          }
          plVar6 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res18);
          puVar9 = (ulonglong *)QByteArray::toStdString((QByteArray *)&local_res20);
          local_f8 = (void **)FUN_140e361a4(0x40);
          if (local_f8 != (void **)0x0) {
            local_70 = *plVar6;
            lStack_68 = plVar6[1];
            local_60 = plVar6[2];
            lStack_58 = plVar6[3];
            plVar6[3] = 0xf;
            plVar6[2] = 0;
            *(undefined1 *)plVar6 = 0;
            local_50 = *puVar9;
            uStack_48 = puVar9[1];
            local_40 = puVar9[2];
            uStack_38 = puVar9[3];
            puVar9[2] = 0;
            puVar9[3] = 0xf;
            *(undefined1 *)puVar9 = 0;
            puVar3 = FUN_140458270(local_f8,&local_50,&local_70);
          }
          puVar4 = *(undefined8 **)(param_1 + 0x28);
          *(undefined8 **)(param_1 + 0x28) = puVar3;
          if (puVar4 != (undefined8 *)0x0) {
            (**(code **)*puVar4)(puVar4,1);
          }
          if (0xf < uStack_b8) {
            pvVar10 = local_d0;
            if ((0xfff < uStack_b8 + 1) &&
               (pvVar10 = *(void **)((longlong)local_d0 + -8),
               0x1f < (ulonglong)((longlong)local_d0 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar10);
          }
          local_c0 = 0;
          uStack_b8 = 0xf;
          local_d0 = (void *)((ulonglong)local_d0 & 0xffffffffffffff00);
          if (0xf < uStack_90) {
            pvVar10 = local_a8;
            if ((0xfff < uStack_90 + 1) &&
               (pvVar10 = *(void **)((longlong)local_a8 + -8),
               0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar10);
          }
          uVar8 = 1;
          QByteArray::~QByteArray((QByteArray *)&local_res18);
        }
        QByteArray::~QByteArray((QByteArray *)&local_res20);
      }
      QByteArray::~QByteArray((QByteArray *)&local_res8);
    }
    QByteArray::~QByteArray((QByteArray *)&local_b0);
  }
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  return uVar8;
}

/* [VA: 0x140459ee0 | MOBILeditForensic.exe.c:721379] */
undefined8 * FUN_140459ee0(undefined8 *param_1,undefined8 *param_2)

{
  QByteArray *pQVar1;
  QByteArray *pQVar2;
  undefined8 *puVar3;
  QByteArray *pQVar4;
  QByteArray *pQVar5;
  QByteArray *pQVar6;
  QByteArray *local_d8;
  QByteArray *pQStack_d0;
  QByteArray *local_c8;
  QByteArray local_c0 [8];
  QByteArray local_b8 [8];
  undefined4 local_b0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  uint local_48;
  uint uStack_44;
  uint uStack_40;
  uint uStack_3c;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  
  pQVar6 = (QByteArray *)0x0;
  local_d8 = (QByteArray *)0x0;
  pQStack_d0 = (QByteArray *)0x0;
  local_c8 = (QByteArray *)0x0;
  pQVar5 = (QByteArray *)0x0;
  pQVar4 = pQVar6;
  if (0x78 < (ulonglong)param_2[2]) {
    do {
      pQVar1 = local_d8;
      puVar3 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        puVar3 = (undefined8 *)*param_2;
      }
      local_98 = *(undefined8 *)((longlong)puVar3 + (longlong)pQVar4);
      uStack_90 = *(undefined8 *)((QByteArray *)((longlong)puVar3 + (longlong)pQVar4) + 8);
      local_88 = *(undefined8 *)((longlong)(puVar3 + 2) + (longlong)pQVar4);
      uStack_80 = *(undefined8 *)((QByteArray *)((longlong)(puVar3 + 2) + (longlong)pQVar4) + 8);
      local_78 = *(undefined8 *)((longlong)(puVar3 + 4) + (longlong)pQVar4);
      uStack_70 = *(undefined8 *)((QByteArray *)((longlong)(puVar3 + 4) + (longlong)pQVar4) + 8);
      local_68 = *(undefined8 *)((longlong)(puVar3 + 6) + (longlong)pQVar4);
      uStack_60 = *(undefined8 *)((QByteArray *)((longlong)(puVar3 + 6) + (longlong)pQVar4) + 8);
      local_58 = *(undefined8 *)((longlong)(puVar3 + 8) + (longlong)pQVar4);
      uStack_50 = *(undefined8 *)((QByteArray *)((longlong)(puVar3 + 8) + (longlong)pQVar4) + 8);
      pQVar2 = (QByteArray *)((longlong)(puVar3 + 10) + (longlong)pQVar4);
      local_48 = *(uint *)pQVar2;
      uStack_44 = *(uint *)(pQVar2 + 4);
      uStack_40 = *(uint *)(pQVar2 + 8);
      uStack_3c = *(uint *)(pQVar2 + 0xc);
      local_38 = *(undefined8 *)((longlong)(puVar3 + 0xc) + (longlong)pQVar4);
      uStack_30 = *(undefined8 *)((QByteArray *)((longlong)(puVar3 + 0xc) + (longlong)pQVar4) + 8);
      local_28 = *(undefined8 *)((longlong)(puVar3 + 0xe) + (longlong)pQVar4);
      if (local_48 != 0) {
        if (0x40 < local_48) {
          *param_1 = 0;
          param_1[1] = 0;
          param_1[2] = 0;
          pQVar4 = local_d8;
          if (local_d8 == (QByteArray *)0x0) {
            return param_1;
          }
          for (; pQVar4 != pQVar5; pQVar4 = pQVar4 + 0x18) {
            QByteArray::~QByteArray(pQVar4 + 8);
            QByteArray::~QByteArray(pQVar4);
          }
          pQVar5 = pQVar1;
          if ((0xfff < (ulonglong)((((longlong)pQVar6 - (longlong)pQVar1) / 0x18) * 0x18)) &&
             (pQVar5 = *(QByteArray **)(pQVar1 + -8),
             (QByteArray *)0x1f < pQVar1 + (-8 - (longlong)pQVar5))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pQVar5);
          return param_1;
        }
        QByteArray::QByteArray(local_c0,(char *)&local_98,0x10);
        QByteArray::QByteArray(local_b8,(char *)&local_88,local_48);
        local_b0 = local_28._4_4_;
        if (pQVar5 == pQVar6) {
          FUN_140457db0((longlong *)&local_d8,(undefined4 *)pQVar5,local_c0);
          pQVar6 = local_c8;
        }
        else {
          QByteArray::QByteArray(pQVar5,local_c0);
          QByteArray::QByteArray(pQVar5 + 8,local_b8);
          *(undefined4 *)(pQVar5 + 0x10) = local_b0;
          pQStack_d0 = pQVar5 + 0x18;
        }
        pQVar5 = pQStack_d0;
        QByteArray::~QByteArray(local_b8);
        QByteArray::~QByteArray(local_c0);
      }
      pQVar1 = pQVar4 + 0xf0;
      pQVar4 = pQVar4 + 0x78;
    } while (pQVar1 < (QByteArray *)param_2[2]);
  }
  *param_1 = local_d8;
  param_1[1] = pQVar5;
  param_1[2] = pQVar6;
  return param_1;
}

/* [VA: 0x14045a100 | MOBILeditForensic.exe.c:721495] */
// WARNING: Removing unreachable block (ram,0x00014045a9c2)

QByteArray * FUN_14045a100(longlong param_1,QByteArray *param_2,QByteArray *param_3)

{
  QByteArray QVar1;
  longlong *plVar2;
  void *pvVar3;
  char cVar4;
  bool bVar5;
  int iVar6;
  longlong lVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  QByteArray *pQVar10;
  void **ppvVar11;
  char *pcVar12;
  char *_Buf1;
  ulonglong uVar13;
  QString *this;
  undefined8 *****pppppuVar14;
  undefined1 *puVar15;
  undefined8 ****ppppuVar16;
  void *pvVar17;
  undefined8 *****pppppuVar18;
  int *piVar19;
  QByteArray *pQVar20;
  QByteArray *pQVar21;
  ulonglong _Size;
  QByteArray *pQVar22;
  size_t _Size_00;
  undefined1 *puVar23;
  undefined8 *local_res20;
  QByteArray *local_168;
  longlong local_160;
  void *local_158;
  void *pvStack_150;
  void *local_148;
  void *pvStack_140;
  undefined8 ****local_138;
  longlong lStack_130;
  longlong local_128;
  undefined8 *puStack_120;
  QByteArray *local_118;
  undefined8 uStack_110;
  undefined1 local_108;
  undefined7 uStack_107;
  longlong local_f8;
  ulonglong local_f0;
  QByteArray *local_e8;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined1 local_c8;
  undefined7 uStack_c7;
  longlong local_b8;
  ulonglong local_b0;
  QByteArray local_a8 [8];
  undefined1 local_a0;
  undefined7 uStack_9f;
  undefined8 local_90;
  ulonglong uStack_88;
  longlong local_78 [4];
  longlong local_58 [4];
  
  uVar13 = (ulonglong)_tls_index;
  piVar19 = (int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + uVar13 * 8) + 0x74);
  pQVar22 = param_3;
  if ((*piVar19 < DAT_143665fe0) && (FUN_140e3681c(&DAT_143665fe0), DAT_143665fe0 == -1)) {
    pQVar22 = (QByteArray *)&DAT_ffffffff;
    QByteArray::QByteArray((QByteArray *)&local_res20,"4334574D566A7242AC6F2425AF9EF9BB",-1);
    QByteArray::fromHex((QByteArray *)&DAT_143665fd8);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
    atexit(FUN_1418c4a20);
    _Init_thread_footer(&DAT_143665fe0);
  }
  if ((*piVar19 < DAT_143665ff0) && (FUN_140e3681c(&DAT_143665ff0), DAT_143665ff0 == -1)) {
    pQVar22 = (QByteArray *)&DAT_ffffffff;
    QByteArray::QByteArray((QByteArray *)&local_res20,"B16B00B5",-1);
    QByteArray::fromHex((QByteArray *)&DAT_143665fe8);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
    atexit(FUN_1418c4a10);
    _Init_thread_footer(&DAT_143665ff0);
  }
  FUN_14045b3c0(param_1,(ulonglong *)&local_168,pQVar22,uVar13);
  pQVar22 = local_168;
  if (local_160 == 0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0x14f);
    QTextStream::operator<<((QTextStream *)*puVar8,"Failed loading secure storage files");
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    QByteArray::QByteArray(param_2);
    cVar4 = *(char *)((longlong)*(longlong **)(local_168 + 8) + 0x19);
    plVar9 = *(longlong **)(local_168 + 8);
    while (cVar4 == '\0') {
      FUN_1403386c0(&local_168,&local_168,(longlong *)plVar9[2]);
      plVar2 = (longlong *)*plVar9;
      FUN_140339490(plVar9 + 4);
      thunk_FUN_140e3676c(plVar9);
      plVar9 = plVar2;
      cVar4 = *(char *)((longlong)plVar2 + 0x19);
    }
    goto LAB_14045abaa;
  }
  lStack_130 = 0;
  local_128 = 7;
  puStack_120 = (undefined8 *)0xf;
  local_138 = (undefined8 ****)0x62642e66726964;
  local_e8 = *(QByteArray **)(local_168 + 8);
  uStack_e0 = 0;
  QVar1 = local_e8[0x19];
  pQVar21 = local_e8;
  pQVar10 = local_168;
  while (pQVar20 = pQVar21, QVar1 == (QByteArray)0x0) {
    pQVar21 = pQVar20 + 0x20;
    uVar13 = *(ulonglong *)(pQVar20 + 0x30);
    if (0xf < *(ulonglong *)(pQVar20 + 0x38)) {
      pQVar21 = *(QByteArray **)pQVar21;
    }
    _Size = uVar13;
    if (7 < uVar13) {
      _Size = 7;
    }
    local_e8 = pQVar20;
    iVar6 = memcmp(pQVar21,&local_138,_Size);
    if (iVar6 == 0) {
      if (uVar13 < 7) {
        cVar4 = -1;
        goto LAB_14045a2d3;
      }
      if (7 < uVar13) goto LAB_14045a2d1;
LAB_14045a2e2:
      uStack_e0 = 1;
      pQVar21 = *(QByteArray **)pQVar20;
    }
    else {
      if (iVar6 < 0) {
        cVar4 = -1;
      }
      else {
LAB_14045a2d1:
        cVar4 = '\x01';
      }
LAB_14045a2d3:
      if (-1 < cVar4) goto LAB_14045a2e2;
      uStack_e0 = 0;
      pQVar21 = *(QByteArray **)(pQVar20 + 0x10);
      pQVar20 = pQVar10;
    }
    QVar1 = pQVar21[0x19];
    pQVar10 = pQVar20;
  }
  if (pQVar10[0x19] == (QByteArray)0x0) {
    pQVar21 = pQVar10 + 0x20;
    uVar13 = *(ulonglong *)(pQVar10 + 0x30);
    if (0xf < *(ulonglong *)(pQVar10 + 0x38)) {
      pQVar21 = *(QByteArray **)pQVar21;
    }
    _Size_00 = 7;
    if (uVar13 < 7) {
      _Size_00 = uVar13;
    }
    iVar6 = memcmp(&local_138,pQVar21,_Size_00);
    if (iVar6 == 0) {
      if (7 < uVar13) {
        cVar4 = -1;
        goto LAB_14045a340;
      }
      if (uVar13 < 7) goto LAB_14045a33e;
    }
    else {
      if (iVar6 < 0) {
        cVar4 = -1;
      }
      else {
LAB_14045a33e:
        cVar4 = '\x01';
      }
LAB_14045a340:
      if (cVar4 < '\0') goto LAB_14045a348;
    }
  }
  else {
LAB_14045a348:
    if (local_160 == 0x2aaaaaaaaaaaaaa) {
                    // WARNING: Subroutine does not return
      FUN_14010ca90();
    }
    local_118 = (QByteArray *)&local_168;
    uStack_110 = 0;
    plVar9 = (longlong *)FUN_140e361a4(0x60);
    plVar9[6] = 0;
    plVar9[7] = 0;
    plVar9[4] = (longlong)local_138;
    plVar9[5] = lStack_130;
    plVar9[6] = local_128;
    plVar9[7] = (longlong)puStack_120;
    local_128 = 0;
    puStack_120 = (undefined8 *)0xf;
    local_138 = (undefined8 ****)((ulonglong)local_138 & 0xffffffffffffff00);
    plVar9[8] = 0;
    plVar9[9] = 0;
    plVar9[10] = 0;
    plVar9[0xb] = 0xf;
    *(undefined1 *)(plVar9 + 8) = 0;
    *plVar9 = (longlong)pQVar22;
    plVar9[1] = (longlong)pQVar22;
    plVar9[2] = (longlong)pQVar22;
    *(undefined2 *)(plVar9 + 3) = 0;
    uStack_110 = CONCAT44(uStack_dc,uStack_e0);
    local_118 = local_e8;
    pQVar10 = (QByteArray *)FUN_140458c90((longlong *)&local_168,(longlong *)&local_118,plVar9);
  }
  FUN_140293c50(&local_158,(undefined8 *)(pQVar10 + 0x40));
  if (0xf < puStack_120) {
    ppppuVar16 = local_138;
    if ((0xfff < (longlong)puStack_120 + 1U) &&
       (ppppuVar16 = (undefined8 ****)local_138[-1],
       0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)ppppuVar16)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar16);
  }
  local_128 = 0;
  puStack_120 = (undefined8 *)&DAT_0000000f;
  local_138 = (undefined8 ****)((ulonglong)local_138 & 0xffffffffffffff00);
  if (local_148 == (void *)0x0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0x155);
    QTextStream::operator<<((QTextStream *)*puVar8,"Missing secure storage dirf database");
LAB_14045a48f:
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    QByteArray::QByteArray(param_2);
    if ((void *)0xf < pvStack_140) {
      pvVar17 = local_158;
      if ((0xfff < (longlong)pvStack_140 + 1U) &&
         (pvVar17 = *(void **)((longlong)local_158 + -8),
         0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)pvVar17)))) {
LAB_14045ab40:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar17);
    }
  }
  else {
    QByteArray::QByteArray((QByteArray *)&local_118);
    QByteArray::QByteArray((QByteArray *)&local_res20,(QByteArray *)&local_118);
    bVar5 = QByteArray::isEmpty((QByteArray *)&local_res20);
    if (bVar5) {
      QByteArray::push_back((QByteArray *)&local_res20,'\0');
    }
    FUN_1405e0e10(local_a8,param_3,(QByteArray *)&local_res20);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
    puVar8 = (undefined8 *)QByteArray::toStdString(local_a8);
    ppvVar11 = (void **)FUN_14045bf20(&local_e8,(longlong *)&local_158,puVar8);
    if (&local_158 != ppvVar11) {
      if ((void *)0xf < pvStack_140) {
        pvVar17 = local_158;
        if ((0xfff < (longlong)pvStack_140 + 1U) &&
           (pvVar17 = *(void **)((longlong)local_158 + -8),
           0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)pvVar17)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar17);
      }
      local_158 = *ppvVar11;
      pvStack_150 = ppvVar11[1];
      local_148 = ppvVar11[2];
      pvStack_140 = ppvVar11[3];
      ppvVar11[2] = (void *)0x0;
      ppvVar11[3] = (void *)0xf;
      *(undefined1 *)ppvVar11 = 0;
    }
    FUN_1400f48a0((longlong *)&local_e8);
    FUN_1400f48a0(local_78);
    QByteArray::~QByteArray(local_a8);
    QByteArray::~QByteArray((QByteArray *)&local_118);
    if (local_148 == (void *)0x0) {
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                             ,0x15b);
      QTextStream::operator<<
                ((QTextStream *)*puVar8,"Failed decrypting secure storage dirf database");
      goto LAB_14045a48f;
    }
    FUN_140459ee0(&local_e8,&local_158);
    pQVar22 = (QByteArray *)CONCAT44(uStack_dc,uStack_e0);
    for (pQVar21 = local_e8; pQVar21 != pQVar22; pQVar21 = pQVar21 + 0x18) {
      iVar6 = *(int *)(*(longlong *)pQVar21 + 4);
      if (iVar6 == *(int *)(DAT_143665fd8 + 4)) {
        pcVar12 = QByteArray::constData((QByteArray *)&DAT_143665fd8);
        _Buf1 = QByteArray::constData(pQVar21);
        iVar6 = memcmp(_Buf1,pcVar12,(longlong)iVar6);
        if (iVar6 != 0) goto LAB_14045a6f5;
        bVar5 = true;
      }
      else {
LAB_14045a6f5:
        bVar5 = false;
      }
      if ((bVar5) &&
         (uVar13 = FUN_140348ef0(pQVar21 + 8,(QByteArray *)&DAT_143665fe8), (char)uVar13 != '\0')) {
        iVar6 = *(int *)(pQVar21 + 0x10);
        goto LAB_14045a721;
      }
    }
    iVar6 = -1;
LAB_14045a721:
    this = (QString *)QString::number((uint)&local_res20,iVar6);
    QString::toStdString(this);
    QString::~QString((QString *)&local_res20);
    plVar9 = FUN_1404588b0((longlong *)&local_168,(undefined8 *)&local_a0);
    FUN_140293c50((undefined8 *)&local_c8,plVar9);
    if (local_b8 != 0) {
      QByteArray::QByteArray((QByteArray *)&local_res20,(QByteArray *)&DAT_143665fd8);
      if (*(int *)((longlong)local_res20 + 4) == 0) {
        QByteArray::append((QByteArray *)&local_res20,'\0');
      }
      FUN_1405e0e10((QByteArray *)&local_118,param_3,(QByteArray *)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      puVar8 = (undefined8 *)QByteArray::toStdString((QByteArray *)&local_118);
      pcVar12 = (char *)FUN_14045bf20(local_78,(longlong *)&local_c8,puVar8);
      FUN_140459420((undefined8 *)&local_108,pcVar12,0x20);
      FUN_1400f48a0(local_78);
      FUN_1400f48a0(local_58);
      QByteArray::~QByteArray((QByteArray *)&local_118);
      lStack_130 = 0;
      local_res20 = (undefined8 *)0x2f;
      pppppuVar14 = (undefined8 *****)FUN_1400ff730(&local_138,(ulonglong *)&local_res20);
      uVar13 = local_f0;
      puVar8 = local_res20;
      local_128 = 0x20;
      puStack_120 = local_res20;
      *pppppuVar14 = (undefined8 ****)0x0;
      pppppuVar14[1] = (undefined8 ****)0x0;
      pppppuVar14[2] = (undefined8 ****)0x0;
      pppppuVar14[3] = (undefined8 ****)0x0;
      *(undefined1 *)(pppppuVar14 + 4) = 0;
      pppppuVar18 = &local_138;
      if (&DAT_0000000f < local_res20) {
        pppppuVar18 = pppppuVar14;
      }
      puVar23 = (undefined1 *)CONCAT71(uStack_107,local_108);
      puVar15 = &local_108;
      if (0xf < local_f0) {
        puVar15 = puVar23;
      }
      local_138 = pppppuVar14;
      if (local_f8 == 0x20) {
        iVar6 = memcmp(puVar15,pppppuVar18,0x20);
        bVar5 = iVar6 == 0;
      }
      else {
        bVar5 = false;
      }
      if (&DAT_0000000f < puVar8) {
        pppppuVar18 = pppppuVar14;
        if (((undefined1 *)0xfff < (undefined1 *)((longlong)puVar8 + 1)) &&
           (pppppuVar18 = (undefined8 *****)pppppuVar14[-1],
           0x1f < (ulonglong)((longlong)pppppuVar14 + (-8 - (longlong)pppppuVar18)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppuVar18);
        puVar23 = (undefined1 *)CONCAT71(uStack_107,local_108);
        uVar13 = local_f0;
      }
      if (bVar5) {
        local_f8 = 0;
        puVar15 = &local_108;
        if (0xf < uVar13) {
          puVar15 = puVar23;
        }
        *puVar15 = 0;
      }
      QByteArray::fromStdString((basic_string<> *)param_2);
      if (0xf < local_f0) {
        FUN_1400f47c0(&local_108,(void *)CONCAT71(uStack_107,local_108),local_f0);
      }
      local_f8 = 0;
      local_f0 = 0xf;
      local_108 = 0;
      if (0xf < local_b0) {
        pvVar3 = (void *)CONCAT71(uStack_c7,local_c8);
        pvVar17 = pvVar3;
        if ((0xfff < local_b0 + 1) &&
           (pvVar17 = *(void **)((longlong)pvVar3 + -8),
           0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar17)))) goto LAB_14045aa90;
        thunk_FUN_140e3676c(pvVar17);
      }
      local_b8 = 0;
      local_b0 = 0xf;
      local_c8 = 0;
      if (0xf < uStack_88) {
        pvVar3 = (void *)CONCAT71(uStack_9f,local_a0);
        pvVar17 = pvVar3;
        if ((0xfff < uStack_88 + 1) &&
           (pvVar17 = *(void **)((longlong)pvVar3 + -8),
           0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar17)))) goto LAB_14045aae5;
        thunk_FUN_140e3676c(pvVar17);
      }
      local_90 = 0;
      uStack_88 = 0xf;
      local_a0 = 0;
      FUN_140458620((longlong *)&local_e8);
      if ((void *)0xf < pvStack_140) {
        pvVar17 = local_158;
        if ((0xfff < (longlong)pvStack_140 + 1U) &&
           (pvVar17 = *(void **)((longlong)local_158 + -8),
           0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)pvVar17)))) goto LAB_14045ab40;
        thunk_FUN_140e3676c(pvVar17);
      }
      local_148 = (void *)0x0;
      pvStack_140 = (void *)0xf;
      local_158 = (void *)((ulonglong)local_158 & 0xffffffffffffff00);
      cVar4 = *(char *)((longlong)*(longlong **)(local_168 + 8) + 0x19);
      plVar9 = *(longlong **)(local_168 + 8);
      while (cVar4 == '\0') {
        FUN_1403386c0(&local_168,&local_168,(longlong *)plVar9[2]);
        plVar2 = (longlong *)*plVar9;
        FUN_140339490(plVar9 + 4);
        thunk_FUN_140e3676c(plVar9);
        plVar9 = plVar2;
        cVar4 = *(char *)((longlong)plVar2 + 0x19);
      }
      goto LAB_14045abaa;
    }
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0x16c);
    QTextStream::operator<<((QTextStream *)*puVar8,"Failed finding gatekeeper key file");
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    QByteArray::QByteArray(param_2);
    if (0xf < local_b0) {
      pvVar3 = (void *)CONCAT71(uStack_c7,local_c8);
      pvVar17 = pvVar3;
      if ((0xfff < local_b0 + 1) &&
         (pvVar17 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar17)))) {
LAB_14045aa90:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar17);
    }
    local_b8 = 0;
    local_b0 = 0xf;
    local_c8 = 0;
    if (0xf < uStack_88) {
      pvVar3 = (void *)CONCAT71(uStack_9f,local_a0);
      pvVar17 = pvVar3;
      if ((0xfff < uStack_88 + 1) &&
         (pvVar17 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar17)))) {
LAB_14045aae5:
        local_b0 = 0xf;
        local_b8 = 0;
        local_c8 = 0;
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar17);
    }
    local_90 = 0;
    uStack_88 = 0xf;
    local_a0 = 0;
    FUN_140458620((longlong *)&local_e8);
    if ((void *)0xf < pvStack_140) {
      FUN_1400f47c0(&local_158,local_158,(longlong)pvStack_140);
    }
  }
  local_148 = (void *)0x0;
  pvStack_140 = (void *)0xf;
  local_158 = (void *)((ulonglong)local_158 & 0xffffffffffffff00);
  FUN_1403386c0(&local_168,&local_168,*(longlong **)(local_168 + 8));
LAB_14045abaa:
  thunk_FUN_140e3676c(local_168);
  return param_2;
}

/* [VA: 0x14045acc0 | MOBILeditForensic.exe.c:721991] */
QByteArray *
FUN_14045acc0(undefined8 param_1,QByteArray *param_2,QByteArray *param_3,QByteArray *param_4)

{
  ulonglong uVar1;
  undefined *puVar2;
  longlong *plVar3;
  undefined8 *******pppppppuVar4;
  QByteArray *pQVar5;
  int *piVar6;
  longlong lVar7;
  undefined8 *puVar8;
  char *pcVar9;
  undefined8 ******ppppppuVar10;
  undefined8 *****pppppuVar11;
  void *pvVar12;
  size_t sVar13;
  byte local_118;
  longlong local_110;
  void *local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  ulonglong uStack_f0;
  void *local_e8;
  void *local_e0;
  longlong lStack_d8;
  QByteArray local_d0 [8];
  undefined8 *local_c8;
  undefined8 ******local_c0;
  longlong lStack_b8;
  ulonglong local_b0;
  ulonglong uStack_a8;
  undefined8 *****local_a0;
  undefined8 *****pppppuStack_98;
  undefined8 *****local_90;
  undefined8 *****pppppuStack_88;
  QByteArray local_80 [8];
  void *local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  ulonglong uStack_60;
  void *local_58;
  longlong lStack_50;
  longlong local_48;
  ulonglong uStack_40;
  
  puVar2 = PTR_DAT_1434e8808;
  uStack_100 = 0;
  local_78 = (void *)0x2f;
  uStack_70 = 0;
  local_68 = 1;
  uStack_60 = 0xf;
  uStack_f0 = 0xf;
  local_f8 = 0;
  local_108 = (void *)0x0;
  sVar13 = 0xffffffffffffffff;
  do {
    sVar13 = sVar13 + 1;
  } while (PTR_DAT_1434e8800[sVar13] != '\0');
  plVar3 = FUN_1403137b0((longlong *)&local_78,PTR_DAT_1434e8800,sVar13);
  local_c0 = (undefined8 ******)*plVar3;
  lStack_b8 = plVar3[1];
  uVar1 = plVar3[2];
  uStack_a8 = plVar3[3];
  plVar3[2] = 0;
  plVar3[3] = 0xf;
  *(undefined1 *)plVar3 = 0;
  if (uStack_a8 == uVar1) {
    local_b0 = uVar1;
    pppppppuVar4 = (undefined8 *******)
                   FUN_140305a70(&local_c0,1,(ulonglong)local_118,&DAT_1419069d8,1);
  }
  else {
    local_b0 = uVar1 + 1;
    pppppppuVar4 = &local_c0;
    if (0xf < uStack_a8) {
      pppppppuVar4 = (undefined8 *******)local_c0;
    }
    *(undefined2 *)((longlong)pppppppuVar4 + uVar1) = 0x2f;
    pppppppuVar4 = &local_c0;
  }
  local_a0 = (undefined8 *****)0x0;
  pppppuStack_98 = (undefined8 *****)0x0;
  local_90 = (undefined8 *****)0x0;
  pppppuStack_88 = (undefined8 *****)0x0;
  local_a0 = *pppppppuVar4;
  pppppuStack_98 = pppppppuVar4[1];
  local_90 = pppppppuVar4[2];
  pppppuStack_88 = pppppppuVar4[3];
  pppppppuVar4[3] = (undefined8 ******)0xf;
  pppppppuVar4[2] = (undefined8 ******)0x0;
  *(undefined1 *)pppppppuVar4 = 0;
  sVar13 = 0xffffffffffffffff;
  do {
    sVar13 = sVar13 + 1;
  } while (puVar2[sVar13] != '\0');
  plVar3 = FUN_1403137b0((longlong *)&local_a0,puVar2,sVar13);
  local_58 = (void *)*plVar3;
  lStack_50 = plVar3[1];
  local_48 = plVar3[2];
  uStack_40 = plVar3[3];
  plVar3[2] = 0;
  plVar3[3] = 0xf;
  *(undefined1 *)plVar3 = 0;
  if ((undefined8 ******)0xf < pppppuStack_88) {
    ppppppuVar10 = (undefined8 ******)local_a0;
    if ((0xfff < (longlong)pppppuStack_88 + 1U) &&
       (ppppppuVar10 = (undefined8 ******)local_a0[-1],
       0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)ppppppuVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppppuVar10);
  }
  local_90 = (undefined8 *****)0x0;
  pppppuStack_88 = (undefined8 *****)0xf;
  local_a0 = (undefined8 *****)((ulonglong)local_a0 & 0xffffffffffffff00);
  if (0xf < uStack_a8) {
    pppppppuVar4 = (undefined8 *******)local_c0;
    if ((0xfff < uStack_a8 + 1) &&
       (pppppppuVar4 = (undefined8 *******)local_c0[-1],
       0x1f < (ulonglong)((longlong)local_c0 + (-8 - (longlong)pppppppuVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar4);
  }
  local_b0 = 0;
  uStack_a8 = 0xf;
  local_c0 = (undefined8 ******)((ulonglong)local_c0 & 0xffffffffffffff00);
  if (0xf < uStack_60) {
    pvVar12 = local_78;
    if ((0xfff < uStack_60 + 1) &&
       (pvVar12 = *(void **)((longlong)local_78 + -8),
       0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  local_68 = 0;
  uStack_60 = 0xf;
  local_78 = (void *)((ulonglong)local_78 & 0xffffffffffffff00);
  if (0xf < uStack_f0) {
    pvVar12 = local_108;
    if ((0xfff < uStack_f0 + 1) &&
       (pvVar12 = *(void **)((longlong)local_108 + -8),
       0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  local_f8 = 0;
  uStack_f0 = 0xf;
  local_108 = (void *)((ulonglong)local_108 & 0xffffffffffffff00);
  QByteArray::QByteArray(local_80,PTR_DAT_1434e8800,-1);
  pQVar5 = (QByteArray *)QByteArray::fromHex((QByteArray *)&local_c8);
  QByteArray::QByteArray((QByteArray *)&local_110,pQVar5);
  if (*(int *)(local_110 + 4) == 0) {
    QByteArray::append((QByteArray *)&local_110,'\0');
  }
  FUN_1405e0e10(local_d0,param_3,(QByteArray *)&local_110);
  QByteArray::~QByteArray((QByteArray *)&local_110);
  QByteArray::~QByteArray((QByteArray *)&local_c8);
  QByteArray::~QByteArray(local_80);
  FUN_14048aa00((longlong *)&local_e8,param_4);
  piVar6 = (int *)FUN_14048b7b0((longlong *)&local_e8,&local_58);
  if (piVar6 == (int *)0x0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_c8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                           ,0x140);
    QTextStream::operator<<((QTextStream *)*puVar8,"Failed finding Keymaster KSK file");
    if (local_c8 != (undefined8 *)0x0) {
      (**(code **)*local_c8)(local_c8,1);
    }
    QByteArray::QByteArray(param_2);
    if (local_e8 != (void *)0x0) {
      if (local_e8 != local_e0) {
        pQVar5 = (QByteArray *)((longlong)local_e8 + 0x100);
        pvVar12 = local_e8;
        do {
          QByteArray::~QByteArray(pQVar5);
          pvVar12 = (void *)((longlong)pvVar12 + 0x108);
          pQVar5 = pQVar5 + 0x108;
        } while (pvVar12 != local_e0);
      }
      pvVar12 = local_e8;
      if ((0xfff < (ulonglong)(((lStack_d8 - (longlong)local_e8) / 0x108) * 0x108)) &&
         (pvVar12 = *(void **)((longlong)local_e8 + -8),
         0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar12);
      local_e8 = (void *)0x0;
      local_e0 = (void *)0x0;
      lStack_d8 = 0;
    }
    QByteArray::~QByteArray(local_d0);
    if (uStack_40 < 0x10) {
      return param_2;
    }
    pvVar12 = local_58;
    if ((0xfff < uStack_40 + 1) &&
       (pvVar12 = *(void **)((longlong)local_58 + -8),
       0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)*(void **)((longlong)local_58 + -8)))
       )) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  else {
    puVar8 = (undefined8 *)QByteArray::toStdString(local_d0);
    pcVar9 = (char *)FUN_14048ab20(piVar6,&local_a0,puVar8);
    FUN_140459420(&local_78,pcVar9,0x10);
    QByteArray::fromStdString((basic_string<> *)param_2);
    if (0xf < uStack_60) {
      pvVar12 = local_78;
      if ((0xfff < uStack_60 + 1) &&
         (pvVar12 = *(void **)((longlong)local_78 + -8),
         0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar12);
    }
    local_68 = 0;
    uStack_60 = 0xf;
    local_78 = (void *)((ulonglong)local_78 & 0xffffffffffffff00);
    if (0xf < pppppuStack_88) {
      pppppuVar11 = local_a0;
      if ((0xfff < (longlong)pppppuStack_88 + 1U) &&
         (pppppuVar11 = (undefined8 *****)local_a0[-1],
         0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)pppppuVar11)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppuVar11);
    }
    local_90 = (undefined8 *****)0x0;
    pppppuStack_88 = (undefined8 *****)0xf;
    local_a0 = (undefined8 *****)((ulonglong)local_a0 & 0xffffffffffffff00);
    if (0xf < uStack_f0) {
      pvVar12 = local_108;
      if ((0xfff < uStack_f0 + 1) &&
         (pvVar12 = *(void **)((longlong)local_108 + -8),
         0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar12);
    }
    local_f8 = 0;
    uStack_f0 = 0xf;
    local_108 = (void *)((ulonglong)local_108 & 0xffffffffffffff00);
    if (local_e8 != (void *)0x0) {
      if (local_e8 != local_e0) {
        pQVar5 = (QByteArray *)((longlong)local_e8 + 0x100);
        pvVar12 = local_e8;
        do {
          QByteArray::~QByteArray(pQVar5);
          pvVar12 = (void *)((longlong)pvVar12 + 0x108);
          pQVar5 = pQVar5 + 0x108;
        } while (pvVar12 != local_e0);
      }
      pvVar12 = local_e8;
      if ((0xfff < (ulonglong)(((lStack_d8 - (longlong)local_e8) / 0x108) * 0x108)) &&
         (pvVar12 = *(void **)((longlong)local_e8 + -8),
         0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar12);
      local_e8 = (void *)0x0;
      local_e0 = (void *)0x0;
      lStack_d8 = 0;
    }
    QByteArray::~QByteArray(local_d0);
    if (uStack_40 < 0x10) {
      return param_2;
    }
    pvVar12 = local_58;
    if ((0xfff < uStack_40 + 1) &&
       (pvVar12 = *(void **)((longlong)local_58 + -8),
       0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  thunk_FUN_140e3676c(pvVar12);
  return param_2;
}

/* [VA: 0x14045b3c0 | MOBILeditForensic.exe.c:722288] */
// WARNING: Type propagation algorithm not settling

ulonglong * FUN_14045b3c0(longlong param_1,ulonglong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong **pplVar1;
  undefined1 *puVar2;
  ulonglong uVar3;
  undefined8 *******pppppppuVar4;
  char cVar5;
  uint uVar6;
  undefined8 *******pppppppuVar7;
  undefined1 *puVar8;
  undefined8 ******ppppppuVar9;
  longlong *plVar10;
  longlong *plVar11;
  longlong lVar12;
  undefined8 *puVar13;
  ulonglong uVar14;
  int iVar15;
  void *pvVar16;
  longlong *plVar17;
  void *pvVar18;
  longlong *plVar19;
  longlong **pplVar20;
  longlong *_Buf2;
  ulonglong *puVar21;
  ulonglong uVar22;
  longlong *plVar23;
  ulonglong _Size;
  undefined8 uVar24;
  longlong **pplVar25;
  bool bVar26;
  longlong **local_res18;
  longlong *local_res20;
  longlong *local_148;
  ulonglong local_140;
  longlong **local_138;
  longlong **pplStack_130;
  longlong local_128;
  longlong *local_120;
  longlong *plStack_118;
  longlong local_110;
  undefined8 *******local_108;
  undefined8 uStack_100;
  ulonglong local_f8;
  ulonglong local_f0;
  undefined8 *******local_e8;
  undefined8 uStack_e0;
  ulonglong local_d8;
  ulonglong local_d0;
  longlong **local_c8;
  longlong *local_c0;
  void *local_b8;
  longlong lStack_b0;
  longlong local_a8;
  ulonglong uStack_a0;
  longlong *local_98;
  undefined8 uStack_90;
  longlong *local_70;
  undefined8 *******local_68 [2];
  size_t local_58;
  ulonglong local_50;
  
  local_148 = (longlong *)0x0;
  local_140 = 0;
  local_148 = (longlong *)FUN_140e361a4(0x60);
  *local_148 = (longlong)local_148;
  local_148[1] = (longlong)local_148;
  local_148[2] = (longlong)local_148;
  *(undefined2 *)(local_148 + 3) = 0x101;
  FUN_14041a850(*(longlong **)(param_1 + 8),(longlong *)&local_138,param_3,param_4);
  local_c8 = pplStack_130;
  pplVar20 = pplStack_130;
  if (local_138 != pplStack_130) {
    local_res18 = local_138 + 4;
    pplVar25 = pplStack_130;
    do {
      uVar24 = 0x7369;
      pplVar20 = local_res18 + -4;
      if ((longlong *)0xf < local_res18[-1]) {
        pplVar20 = (longlong **)*pplVar20;
      }
      if ((longlong *)0x6 < local_res18[-2]) {
        iVar15 = *(int *)pplVar20 + -0x73726570;
        if ((iVar15 == 0) && (iVar15 = *(ushort *)((longlong)pplVar20 + 4) - 0x7369, iVar15 == 0)) {
          iVar15 = *(byte *)((longlong)pplVar20 + 6) - 0x74;
        }
        if (iVar15 == 0) {
          plVar11 = *(longlong **)(param_1 + 8);
          plVar19 = local_res18[2];
          if (0x7fffffffffffffffU - (longlong)plVar19 < 6) {
                    // WARNING: Subroutine does not return
            FUN_1400e7ad0();
          }
          pplVar20 = local_res18;
          if ((longlong *)0xf < local_res18[3]) {
            pplVar20 = (longlong **)*local_res18;
          }
          local_108 = (undefined8 *******)0x0;
          uStack_100 = 0;
          local_f8 = 0;
          local_f0 = 0;
          uVar14 = (longlong)plVar19 + 6;
          uVar22 = 0xf;
          pppppppuVar7 = &local_108;
          if (0xf < uVar14) {
            uVar22 = uVar14 | 0xf;
            if (uVar22 < 0x8000000000000000) {
              if (uVar22 < 0x16) {
                uVar22 = 0x16;
              }
            }
            else {
              uVar22 = 0x7fffffffffffffff;
            }
            pppppppuVar7 = (undefined8 *******)FUN_1400ea8f0(uVar22 + 1);
            local_108 = pppppppuVar7;
          }
          local_f8 = uVar14;
          local_f0 = uVar22;
          memcpy(pppppppuVar7,pplVar20,(size_t)plVar19);
          *(undefined4 *)((longlong)pppppppuVar7 + (longlong)plVar19) = 0x7461642f;
          *(undefined2 *)((longlong)pppppppuVar7 + (longlong)plVar19 + 4U) = 0x2f61;
          *(undefined1 *)((longlong)pppppppuVar7 + uVar14) = 0;
          FUN_14041a3c0(plVar11,(longlong *)&local_120);
          if (0xf < local_f0) {
            FUN_1400f47c0(&local_108,local_108,local_f0);
          }
          plVar19 = plStack_118;
          local_f8 = 0;
          local_f0 = 0xf;
          local_108 = (undefined8 *******)((ulonglong)local_108 & 0xffffffffffffff00);
          local_res20 = local_120;
          local_70 = plStack_118;
          for (plVar11 = local_120; plVar11 != plStack_118; plVar11 = plVar11 + 4) {
            plVar10 = plVar11;
            if (0xf < (ulonglong)plVar11[3]) {
              plVar10 = (longlong *)*plVar11;
            }
            pplVar25 = local_c8;
            if (plVar11[2] == 7) {
              iVar15 = (int)*plVar10 + -0x66726964;
              if ((iVar15 == 0) &&
                 (iVar15 = *(ushort *)((longlong)plVar10 + 4) - 0x642e, iVar15 == 0)) {
                iVar15 = *(byte *)((longlong)plVar10 + 6) - 0x62;
              }
              if (iVar15 == 0) break;
            }
          }
          if (plVar11 != plStack_118) {
            bVar26 = local_120 == plStack_118;
            plVar11 = local_120;
            goto LAB_14045b72e;
          }
          plVar11 = local_120;
          if (local_120 != (longlong *)0x0) {
            for (; plVar11 != plVar19; plVar11 = plVar11 + 4) {
              FUN_1400f48a0(plVar11);
            }
            plVar11 = local_120;
            if ((0xfff < (local_110 - (longlong)local_120 & 0xffffffffffffffe0U)) &&
               (plVar11 = (longlong *)local_120[-1],
               0x1f < (ulonglong)((longlong)local_120 + (-8 - (longlong)plVar11))))
            goto LAB_14045bbd0;
            thunk_FUN_140e3676c(plVar11);
          }
        }
      }
      pplVar20 = local_res18 + 8;
      pplVar1 = local_res18 + 4;
      local_res18 = pplVar20;
      pplVar20 = pplStack_130;
    } while (pplVar1 != pplVar25);
  }
  pplVar25 = local_138;
  if (local_138 != (longlong **)0x0) {
    for (; pplVar25 != pplVar20; pplVar25 = pplVar25 + 8) {
      FUN_1400f48a0((longlong *)(pplVar25 + 4));
      FUN_1400f48a0((longlong *)pplVar25);
    }
    pplVar20 = local_138;
    if ((0xfff < (local_128 - (longlong)local_138 & 0xffffffffffffffc0U)) &&
       (pplVar20 = (longlong **)local_138[-1],
       0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)pplVar20)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pplVar20);
  }
  lVar12 = FUN_1400e1f80();
  puVar13 = FUN_140565240(lVar12,&local_res18,2,
                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptFuchsiaTee.cpp"
                          ,0x18d);
  QTextStream::operator<<((QTextStream *)*puVar13,"Failed loading gatekeeper key files");
  if (local_res18 != (longlong **)0x0) {
    (*(code *)**local_res18)(local_res18,1);
  }
  *param_2 = 0;
  param_2[1] = 0;
  uVar14 = FUN_1404590d0(param_2,1);
  *(ulonglong *)uVar14 = uVar14;
  *(ulonglong *)(uVar14 + 8) = uVar14;
  *(ulonglong *)(uVar14 + 0x10) = uVar14;
  *(undefined2 *)(uVar14 + 0x18) = 0x101;
  *param_2 = uVar14;
  FUN_1403386c0(&local_148,&local_148,(longlong *)local_148[1]);
  puVar21 = (ulonglong *)0x60;
  thunk_FUN_140e3676c(local_148);
  return puVar21;
LAB_14045b72e:
  if (bVar26) goto LAB_14045baeb;
  plVar19 = *(longlong **)(param_1 + 8);
  plVar10 = local_res18[2];
  if (0x7fffffffffffffffU - (longlong)plVar10 < 6) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  pplVar20 = local_res18;
  if ((longlong *)0xf < local_res18[3]) {
    pplVar20 = (longlong **)*local_res18;
  }
  local_e8 = (undefined8 *******)0x0;
  uStack_e0 = 0;
  local_d8 = 0;
  local_d0 = 0;
  uVar14 = (longlong)plVar10 + 6;
  uVar22 = 0xf;
  pppppppuVar7 = &local_e8;
  pppppppuVar4 = local_e8;
  if (0xf < uVar14) {
    uVar22 = uVar14 | 0xf;
    if (uVar22 < 0x8000000000000000) {
      if (uVar22 < 0x16) {
        uVar22 = 0x16;
      }
      puVar2 = (undefined1 *)(uVar22 + 1);
      pppppppuVar7 = (undefined8 *******)0x0;
      pppppppuVar4 = (undefined8 *******)0x0;
      if (puVar2 != (undefined1 *)0x0) {
        if ((undefined1 *)0xfff < puVar2) {
          puVar8 = (undefined1 *)(uVar22 + 0x28);
          if (puVar8 <= puVar2) {
                    // WARNING: Subroutine does not return
            FUN_1400eab20();
          }
          goto LAB_14045b7df;
        }
        pppppppuVar7 = (undefined8 *******)FUN_140e361a4((size_t)puVar2);
        pppppppuVar4 = pppppppuVar7;
      }
    }
    else {
      uVar22 = 0x7fffffffffffffff;
      puVar8 = &DAT_8000000000000027;
LAB_14045b7df:
      ppppppuVar9 = (undefined8 ******)FUN_140e361a4((size_t)puVar8);
      if (ppppppuVar9 == (undefined8 ******)0x0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      pppppppuVar7 = (undefined8 *******)((longlong)ppppppuVar9 + 0x27U & 0xffffffffffffffe0);
      pppppppuVar7[-1] = ppppppuVar9;
      pppppppuVar4 = pppppppuVar7;
    }
  }
  local_e8 = pppppppuVar4;
  local_d8 = uVar14;
  local_d0 = uVar22;
  memcpy(pppppppuVar7,pplVar20,(size_t)plVar10);
  *(undefined4 *)((longlong)pppppppuVar7 + (longlong)plVar10) = 0x7461642f;
  *(undefined2 *)((longlong)pppppppuVar7 + (longlong)plVar10 + 4U) = 0x2f61;
  *(undefined1 *)((longlong)pppppppuVar7 + uVar14) = 0;
  plVar10 = plVar11;
  if (0xf < (ulonglong)plVar11[3]) {
    plVar10 = (longlong *)*plVar11;
  }
  plVar10 = FUN_1403137b0((longlong *)&local_e8,plVar10,plVar11[2]);
  local_b8 = (void *)*plVar10;
  lStack_b0 = plVar10[1];
  local_a8 = plVar10[2];
  uStack_a0 = plVar10[3];
  plVar10[2] = 0;
  plVar10[3] = 0xf;
  *(undefined1 *)plVar10 = 0;
  FUN_14041bb10(plVar19,local_68,&local_b8,uVar24);
  if (0xf < uStack_a0) {
    pvVar16 = local_b8;
    if ((0xfff < uStack_a0 + 1) &&
       (pvVar16 = *(void **)((longlong)local_b8 + -8),
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar16);
  }
  local_a8 = 0;
  uStack_a0 = 0xf;
  local_b8 = (void *)((ulonglong)local_b8 & 0xffffffffffffff00);
  if (0xf < local_d0) {
    pppppppuVar7 = local_e8;
    if ((0xfff < local_d0 + 1) &&
       (pppppppuVar7 = (undefined8 *******)local_e8[-1],
       0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pppppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar7);
  }
  plVar19 = local_148;
  local_d8 = 0;
  local_d0 = 0xf;
  local_e8 = (undefined8 *******)((ulonglong)local_e8 & 0xffffffffffffff00);
  local_98 = (longlong *)local_148[1];
  uStack_90 = uStack_90 & 0xffffffff00000000;
  plVar10 = local_148;
  if (*(char *)((longlong)local_98 + 0x19) == '\0') {
    uVar14 = plVar11[2];
    uVar22 = plVar11[3];
    plVar23 = local_98;
    do {
      plVar17 = plVar23 + 4;
      _Buf2 = plVar11;
      if (0xf < uVar22) {
        _Buf2 = (longlong *)*plVar11;
      }
      uVar3 = plVar23[6];
      if (0xf < (ulonglong)plVar23[7]) {
        plVar17 = (longlong *)*plVar17;
      }
      _Size = uVar3;
      if (uVar14 < uVar3) {
        _Size = uVar14;
      }
      local_98 = plVar23;
      iVar15 = memcmp(plVar17,_Buf2,_Size);
      if (iVar15 == 0) {
        if (uVar3 < uVar14) {
          cVar5 = -1;
          goto LAB_14045b998;
        }
        if (uVar14 < uVar3) goto LAB_14045b996;
LAB_14045b9a9:
        uStack_90 = CONCAT44(uStack_90._4_4_,1);
        plVar17 = (longlong *)*plVar23;
        plVar10 = plVar23;
      }
      else {
        if (iVar15 < 0) {
          cVar5 = -1;
        }
        else {
LAB_14045b996:
          cVar5 = '\x01';
        }
LAB_14045b998:
        if (-1 < cVar5) goto LAB_14045b9a9;
        uStack_90 = (ulonglong)uStack_90._4_4_ << 0x20;
        plVar17 = (longlong *)plVar23[2];
      }
      plVar23 = plVar17;
    } while (*(char *)((longlong)plVar17 + 0x19) == '\0');
  }
  if ((*(char *)((longlong)plVar10 + 0x19) != '\0') ||
     (uVar6 = FUN_140439ee0(&local_148,plVar11,plVar10 + 4), (char)uVar6 != '\0')) {
    if (local_140 == 0x2aaaaaaaaaaaaaa) {
                    // WARNING: Subroutine does not return
      FUN_14010ca90();
    }
    local_c8 = &local_148;
    local_c0 = (longlong *)0x0;
    plVar10 = (longlong *)FUN_140e361a4(0x60);
    local_c0 = plVar10;
    FUN_140293c50(plVar10 + 4,plVar11);
    plVar10[8] = 0;
    plVar10[9] = 0;
    plVar10[10] = 0;
    plVar10[0xb] = 0xf;
    *(undefined1 *)(plVar10 + 8) = 0;
    *plVar10 = (longlong)plVar19;
    plVar10[1] = (longlong)plVar19;
    plVar10[2] = (longlong)plVar19;
    *(undefined2 *)(plVar10 + 3) = 0;
    local_c0 = (longlong *)0x0;
    plVar10 = FUN_140458c90((longlong *)&local_148,(longlong *)&local_98,plVar10);
  }
  if ((undefined8 ********)(plVar10 + 8) != local_68) {
    pppppppuVar7 = local_68;
    if (0xf < local_50) {
      pppppppuVar7 = local_68[0];
    }
    FUN_140295800(plVar10 + 8,pppppppuVar7,local_58);
  }
  if (0xf < local_50) {
    pppppppuVar7 = local_68[0];
    if ((0xfff < local_50 + 1) &&
       (pppppppuVar7 = (undefined8 *******)local_68[0][-1],
       0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pppppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar7);
  }
  plVar11 = plVar11 + 4;
  bVar26 = plVar11 == local_70;
  goto LAB_14045b72e;
LAB_14045baeb:
  *param_2 = 0;
  param_2[1] = 0;
  plVar11 = (longlong *)FUN_1404590d0(param_2,1);
  *plVar11 = (longlong)plVar11;
  plVar11[1] = (longlong)plVar11;
  plVar11[2] = (longlong)plVar11;
  *(undefined2 *)(plVar11 + 3) = 0x101;
  *param_2 = (ulonglong)local_148;
  uVar14 = param_2[1];
  param_2[1] = local_140;
  local_148 = plVar11;
  local_140 = uVar14;
  plVar11 = local_120;
  if (local_120 != (longlong *)0x0) {
    for (; plVar11 != plStack_118; plVar11 = plVar11 + 4) {
      if (0xf < (ulonglong)plVar11[3]) {
        pvVar16 = (void *)*plVar11;
        pvVar18 = pvVar16;
        if ((0xfff < plVar11[3] + 1U) &&
           (pvVar18 = *(void **)((longlong)pvVar16 + -8),
           0x1f < (ulonglong)((longlong)pvVar16 + (-8 - (longlong)pvVar18)))) goto LAB_14045bbd0;
        thunk_FUN_140e3676c(pvVar18);
      }
      plVar11[2] = 0;
      plVar11[3] = 0xf;
      *(undefined1 *)plVar11 = 0;
    }
    plVar11 = local_120;
    if ((0xfff < (local_110 - (longlong)local_120 & 0xffffffffffffffe0U)) &&
       (plVar11 = (longlong *)local_120[-1],
       0x1f < (ulonglong)((longlong)local_120 + (-8 - (longlong)plVar11)))) {
LAB_14045bbd0:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar11);
    local_120 = (longlong *)0x0;
    plStack_118 = (longlong *)0x0;
    local_110 = 0;
  }
  if (local_138 != (longlong **)0x0) {
    if (local_138 != pplStack_130) {
      pplVar20 = local_138 + 7;
      do {
        if ((longlong *)0xf < *pplVar20) {
          plVar11 = pplVar20[-3];
          plVar19 = plVar11;
          if ((0xfff < (longlong)*pplVar20 + 1U) &&
             (plVar19 = (longlong *)plVar11[-1],
             0x1f < (ulonglong)((longlong)plVar11 + (-8 - (longlong)plVar19)))) goto LAB_14045bce3;
          thunk_FUN_140e3676c(plVar19);
        }
        pplVar20[-1] = (longlong *)0x0;
        *pplVar20 = (longlong *)0xf;
        *(undefined1 *)(pplVar20 + -3) = 0;
        if ((longlong *)0xf < pplVar20[-4]) {
          plVar11 = pplVar20[-7];
          plVar19 = plVar11;
          if ((0xfff < (longlong)pplVar20[-4] + 1U) &&
             (plVar19 = (longlong *)plVar11[-1],
             0x1f < (ulonglong)((longlong)plVar11 + (-8 - (longlong)plVar19)))) goto LAB_14045bce3;
          thunk_FUN_140e3676c(plVar19);
        }
        pplVar20[-5] = (longlong *)0x0;
        pplVar20[-4] = (longlong *)0xf;
        *(undefined1 *)(pplVar20 + -7) = 0;
        pplVar25 = pplVar20 + 1;
        pplVar20 = pplVar20 + 8;
      } while (pplVar25 != pplStack_130);
    }
    pplVar20 = local_138;
    if ((0xfff < (local_128 - (longlong)local_138 & 0xffffffffffffffc0U)) &&
       (pplVar20 = (longlong **)local_138[-1],
       0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)pplVar20)))) {
LAB_14045bce3:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pplVar20);
    local_138 = (longlong **)0x0;
    pplStack_130 = (longlong **)0x0;
    local_128 = 0;
  }
  cVar5 = *(char *)(local_148[1] + 0x19);
  plVar11 = (longlong *)local_148[1];
  while (cVar5 == '\0') {
    FUN_1403386c0(&local_148,&local_148,(longlong *)plVar11[2]);
    plVar19 = (longlong *)*plVar11;
    FUN_140339490(plVar11 + 4);
    thunk_FUN_140e3676c(plVar11);
    plVar11 = plVar19;
    cVar5 = *(char *)((longlong)plVar19 + 0x19);
  }
  puVar21 = (ulonglong *)0x60;
  thunk_FUN_140e3676c(local_148);
  return puVar21;
}

/* [VA: 0x14045be40 | MOBILeditForensic.exe.c:722795] */
ulonglong * FUN_14045be40(longlong param_1,ulonglong *param_2)

{
  undefined4 *puVar1;
  ulonglong uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  uVar2 = (*(longlong *)(param_1 + 0x30) - *(longlong *)(param_1 + 0x28)) / 0x30;
  if (uVar2 != 0) {
    if (0x555555555555555 < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_1404590b0();
    }
    FUN_140458c00(param_2,uVar2);
    puVar4 = (undefined4 *)*param_2;
    puVar1 = *(undefined4 **)(param_1 + 0x30);
    for (puVar3 = *(undefined4 **)(param_1 + 0x28); puVar3 != puVar1; puVar3 = puVar3 + 0xc) {
      *puVar4 = *puVar3;
      FUN_140293c50((undefined8 *)(puVar4 + 2),(undefined8 *)(puVar3 + 2));
      *(undefined1 *)(puVar4 + 10) = *(undefined1 *)(puVar3 + 10);
      puVar4 = puVar4 + 0xc;
    }
    param_2[1] = (ulonglong)puVar4;
  }
  return param_2;
}

/* [VA: 0x14045bf20 | MOBILeditForensic.exe.c:722828] */
undefined8 * FUN_14045bf20(undefined8 *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  void *pvVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  uint uVar8;
  longlong *plVar9;
  void *pvVar10;
  undefined8 *****pppppuVar11;
  undefined8 *****pppppuVar12;
  longlong lVar13;
  undefined1 *puVar14;
  undefined8 *****pppppuVar15;
  undefined8 *****pppppuVar16;
  byte local_res10;
  longlong *local_270 [3];
  ulonglong uStack_258;
  undefined8 ****local_250;
  undefined8 uStack_248;
  undefined8 *local_240;
  ulonglong uStack_238;
  undefined8 ****local_230;
  undefined8 uStack_228;
  ulonglong local_220;
  ulonglong uStack_218;
  undefined8 ****local_210;
  undefined8 uStack_208;
  longlong local_200;
  ulonglong uStack_1f8;
  undefined1 local_1f0;
  undefined7 uStack_1ef;
  ulonglong local_1e0;
  ulonglong uStack_1d8;
  ulonglong local_1d0;
  void *local_1c8;
  undefined8 uStack_1c0;
  undefined8 local_1b8;
  ulonglong uStack_1b0;
  void *local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  ulonglong uStack_190;
  longlong local_188;
  longlong lStack_180;
  longlong local_178;
  longlong lStack_170;
  longlong local_168;
  longlong lStack_160;
  longlong local_158;
  longlong lStack_150;
  ushort local_148;
  undefined6 uStack_146;
  undefined2 uStack_140;
  undefined6 uStack_13e;
  undefined2 local_138;
  undefined6 uStack_136;
  undefined2 uStack_130;
  undefined6 uStack_12e;
  undefined2 local_128;
  undefined6 uStack_126;
  undefined2 uStack_120;
  undefined6 uStack_11e;
  undefined2 local_118;
  undefined6 uStack_116;
  undefined2 uStack_110;
  undefined6 uStack_10e;
  undefined2 local_108;
  undefined2 uStack_106;
  undefined8 ****local_f8 [2];
  longlong *local_e8;
  ulonglong local_e0;
  longlong local_d8;
  longlong lStack_d0;
  longlong local_c8;
  longlong lStack_c0;
  longlong local_b8;
  longlong lStack_b0;
  longlong local_a8;
  longlong lStack_a0;
  uint local_98;
  undefined8 local_94;
  undefined8 uStack_8c;
  undefined8 local_84;
  undefined8 uStack_7c;
  longlong local_74;
  undefined8 uStack_6c;
  undefined8 local_64;
  undefined8 uStack_5c;
  uint local_54;
  
  if (param_2[2] == 0x4000) {
    if ((ulonglong)param_2[3] < 0x10) {
      local_d8 = *param_2;
      lStack_d0 = param_2[1];
      local_c8 = param_2[2];
      lStack_c0 = param_2[3];
      local_b8 = param_2[4];
      lStack_b0 = param_2[5];
      local_a8 = param_2[6];
      lStack_a0 = param_2[7];
      local_98 = *(uint *)(param_2 + 8);
      plVar5 = param_2;
    }
    else {
      plVar5 = (longlong *)*param_2;
      local_d8 = *plVar5;
      lStack_d0 = plVar5[1];
      local_c8 = plVar5[2];
      lStack_c0 = plVar5[3];
      local_b8 = plVar5[4];
      lStack_b0 = plVar5[5];
      local_a8 = plVar5[6];
      lStack_a0 = plVar5[7];
      local_98 = *(uint *)(plVar5 + 8);
    }
    local_94 = *(undefined8 *)((longlong)plVar5 + 0x44);
    uStack_8c = *(undefined8 *)((longlong)plVar5 + 0x4c);
    local_84 = *(undefined8 *)((longlong)plVar5 + 0x54);
    uStack_7c = *(undefined8 *)((longlong)plVar5 + 0x5c);
    local_74 = *(longlong *)((longlong)plVar5 + 100);
    uStack_6c = *(undefined8 *)((longlong)plVar5 + 0x6c);
    local_64 = *(undefined8 *)((longlong)plVar5 + 0x74);
    uStack_5c = *(undefined8 *)((longlong)plVar5 + 0x7c);
    uVar8 = *(uint *)((longlong)plVar5 + 0x84);
    local_54 = uVar8;
    if (uVar8 < local_98) {
      plVar5 = &local_b8;
      uVar8 = local_98;
    }
    else {
      plVar5 = &local_74;
    }
    uVar7 = (ulonglong)(uVar8 & 1);
    lVar13 = uVar7 * 0x42;
    if ((ulonglong)param_2[3] < 0x10) {
      local_188 = param_2[0x200];
      lStack_180 = param_2[0x201];
      local_178 = param_2[0x202];
      lStack_170 = param_2[0x203];
      local_168 = param_2[0x204];
      lStack_160 = param_2[0x205];
      local_158 = param_2[0x206];
      lStack_150 = param_2[0x207];
      local_148 = *(ushort *)(param_2 + 0x208);
      uStack_146 = (undefined6)*(undefined8 *)((longlong)param_2 + 0x1042);
      uStack_140 = (undefined2)((ulonglong)*(undefined8 *)((longlong)param_2 + 0x1042) >> 0x30);
      uStack_13e = (undefined6)*(undefined8 *)((longlong)param_2 + 0x104a);
      local_138 = (undefined2)((ulonglong)*(undefined8 *)((longlong)param_2 + 0x104a) >> 0x30);
      uStack_136 = (undefined6)*(undefined8 *)((longlong)param_2 + 0x1052);
      uStack_130 = (undefined2)((ulonglong)*(undefined8 *)((longlong)param_2 + 0x1052) >> 0x30);
      uStack_12e = (undefined6)*(undefined8 *)((longlong)param_2 + 0x105a);
      local_128 = (undefined2)((ulonglong)*(undefined8 *)((longlong)param_2 + 0x105a) >> 0x30);
      uStack_126 = (undefined6)*(undefined8 *)((longlong)param_2 + 0x1062);
      uStack_120 = (undefined2)((ulonglong)*(undefined8 *)((longlong)param_2 + 0x1062) >> 0x30);
      uStack_11e = (undefined6)*(undefined8 *)((longlong)param_2 + 0x106a);
      local_118 = (undefined2)((ulonglong)*(undefined8 *)((longlong)param_2 + 0x106a) >> 0x30);
      uStack_116 = (undefined6)*(undefined8 *)((longlong)param_2 + 0x1072);
      uStack_110 = (undefined2)((ulonglong)*(undefined8 *)((longlong)param_2 + 0x1072) >> 0x30);
      uStack_10e = (undefined6)*(undefined8 *)((longlong)param_2 + 0x107a);
      local_108 = (undefined2)((ulonglong)*(undefined8 *)((longlong)param_2 + 0x107a) >> 0x30);
      uStack_106 = *(undefined2 *)((longlong)param_2 + 0x1082);
      plVar2 = param_2;
    }
    else {
      lVar1 = *param_2;
      local_188 = *(longlong *)(lVar1 + 0x1000);
      lStack_180 = *(longlong *)(lVar1 + 0x1008);
      local_178 = *(longlong *)(lVar1 + 0x1010);
      lStack_170 = *(longlong *)(lVar1 + 0x1018);
      local_168 = *(longlong *)(lVar1 + 0x1020);
      lStack_160 = *(longlong *)(lVar1 + 0x1028);
      local_158 = *(longlong *)(lVar1 + 0x1030);
      lStack_150 = *(longlong *)(lVar1 + 0x1038);
      local_148 = *(ushort *)(lVar1 + 0x1040);
      lVar1 = *param_2;
      uStack_146 = (undefined6)*(undefined8 *)(lVar1 + 0x1042);
      uStack_140 = (undefined2)((ulonglong)*(undefined8 *)(lVar1 + 0x1042) >> 0x30);
      uStack_13e = (undefined6)*(undefined8 *)(lVar1 + 0x104a);
      local_138 = (undefined2)((ulonglong)*(undefined8 *)(lVar1 + 0x104a) >> 0x30);
      uStack_136 = (undefined6)*(undefined8 *)(lVar1 + 0x1052);
      uStack_130 = (undefined2)((ulonglong)*(undefined8 *)(lVar1 + 0x1052) >> 0x30);
      uStack_12e = (undefined6)*(undefined8 *)(lVar1 + 0x105a);
      local_128 = (undefined2)((ulonglong)*(undefined8 *)(lVar1 + 0x105a) >> 0x30);
      uStack_126 = (undefined6)*(undefined8 *)(lVar1 + 0x1062);
      uStack_120 = (undefined2)((ulonglong)*(undefined8 *)(lVar1 + 0x1062) >> 0x30);
      uStack_11e = (undefined6)*(undefined8 *)(lVar1 + 0x106a);
      local_118 = (undefined2)((ulonglong)*(undefined8 *)(lVar1 + 0x106a) >> 0x30);
      uStack_116 = (undefined6)*(undefined8 *)(lVar1 + 0x1072);
      uStack_110 = (undefined2)((ulonglong)*(undefined8 *)(lVar1 + 0x1072) >> 0x30);
      uStack_10e = (undefined6)*(undefined8 *)(lVar1 + 0x107a);
      local_108 = (undefined2)((ulonglong)*(undefined8 *)(lVar1 + 0x107a) >> 0x30);
      uStack_106 = *(undefined2 *)(lVar1 + 0x1082);
      plVar2 = (longlong *)*param_2;
      param_2 = (longlong *)*param_2;
    }
    local_270[0] = plVar2 + 0x400;
    local_270[1] = param_2 + 0x600;
    plVar2 = local_270[(&local_148)[uVar7 * 0x21] & 1];
    local_270[0] = (longlong *)0x0;
    local_270[1] = (longlong *)0x0;
    local_270[2] = (longlong *)0x0;
    uStack_258 = 0;
    if (plVar5 == plVar5 + 2) {
      local_270[2] = (longlong *)0x0;
      uStack_258 = 0xf;
      local_270[0] = (longlong *)0x0;
    }
    else {
      FUN_14041fba0((ulonglong *)local_270,plVar5,plVar5 + 2,0x10);
    }
    FUN_14048b470(local_f8,local_270,param_3);
    if (0xf < uStack_258) {
      plVar9 = local_270[0];
      if ((0xfff < uStack_258 + 1) &&
         (plVar9 = (longlong *)local_270[0][-1],
         0x1f < (ulonglong)((longlong)local_270[0] + (-8 - (longlong)plVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(plVar9);
    }
    local_270[2] = (longlong *)0x0;
    uStack_258 = 0xf;
    local_270[0] = (longlong *)((ulonglong)local_270[0] & 0xffffffffffffff00);
    local_1a8 = (void *)0x0;
    uStack_1a0 = 0;
    local_198 = 0;
    uStack_190 = 0;
    if ((void *)((longlong)&local_168 + lVar13) == (void *)((longlong)&local_158 + lVar13)) {
      local_198 = 0;
      uStack_190 = 0xf;
      local_1a8 = (void *)0x0;
    }
    else {
      FUN_14041fba0((ulonglong *)&local_1a8,(void *)((longlong)&local_168 + lVar13),
                    (void *)((longlong)&local_158 + lVar13),0x10);
    }
    local_1c8 = (void *)0x0;
    uStack_1c0 = 0;
    local_1b8 = 0;
    uStack_1b0 = 0;
    if (plVar5 == plVar5 + 2) {
      local_1b8 = 0;
      uStack_1b0 = 0xf;
      local_1c8 = (void *)0x0;
    }
    else {
      FUN_14041fba0((ulonglong *)&local_1c8,plVar5,plVar5 + 2,0x10);
    }
    FUN_140388140((undefined8 *)&local_1f0,(ulonglong)local_res10,&local_1c8,&local_1a8);
    puVar14 = &local_1f0;
    if (0xf < uStack_1d8) {
      puVar14 = (undefined1 *)CONCAT71(uStack_1ef,local_1f0);
    }
    local_210 = (undefined8 *****)0x0;
    uStack_208 = 0;
    local_200 = 0;
    uStack_1f8 = 0;
    if ((ushort *)((longlong)&local_158 + lVar13) == &local_148 + uVar7 * 0x21) {
      local_200 = 0;
      uStack_1f8 = 0xf;
      local_210 = (undefined8 *****)0x0;
    }
    else {
      FUN_14041fba0((ulonglong *)&local_210,(ushort *)((longlong)&local_158 + lVar13),
                    &local_148 + uVar7 * 0x21,0x10);
    }
    lVar1 = local_200;
    pppppuVar11 = &local_210;
    if (0xf < uStack_1f8) {
      pppppuVar11 = (undefined8 *****)local_210;
    }
    local_230 = (undefined8 *****)0x0;
    uStack_228 = 0;
    local_220 = 0;
    uStack_218 = 0;
    if ((void *)((longlong)&local_168 + lVar13) == (void *)((longlong)&local_158 + lVar13)) {
      local_220 = 0;
      uStack_218 = 0xf;
      local_230 = (undefined8 *****)0x0;
    }
    else {
      FUN_14041fba0((ulonglong *)&local_230,(void *)((longlong)&local_168 + lVar13),
                    (void *)((longlong)&local_158 + lVar13),0x10);
    }
    pppppuVar12 = &local_230;
    if (0xf < uStack_218) {
      pppppuVar12 = (undefined8 *****)local_230;
    }
    local_1d0 = local_220;
    pppppuVar15 = local_f8;
    if (0xf < local_e0) {
      pppppuVar15 = (undefined8 *****)local_f8[0];
    }
    local_270[0] = local_e8;
    local_250 = (undefined8 *****)0x0;
    uStack_248 = 0;
    local_240 = (undefined8 *)0x0;
    uStack_238 = 0;
    if (plVar2 == plVar2 + 0x200) {
      local_240 = (undefined8 *)0x0;
      uStack_238 = 0xf;
      local_250 = (undefined8 *****)0x0;
    }
    else {
      FUN_14041fba0((ulonglong *)&local_250,plVar2,plVar2 + 0x200,0x1000);
    }
    puVar4 = local_240;
    pppppuVar16 = &local_250;
    if (0xf < uStack_238) {
      pppppuVar16 = (undefined8 *****)local_250;
    }
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    FUN_1403d2fd0(param_1,(ulonglong)local_240,'\0');
    puVar6 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar6 = (undefined8 *)*param_1;
    }
    uVar7 = FUN_1405db0c0(0,pppppuVar16,puVar4,pppppuVar15,local_270[0],puVar6,
                          (undefined8 *)param_1[2],(longlong)pppppuVar12,local_1d0,
                          (longlong)pppppuVar11,lVar1,(longlong)puVar14,local_1e0);
    FUN_1403d2fd0(param_1,uVar7,'\0');
    if (0xf < uStack_238) {
      pppppuVar11 = (undefined8 *****)local_250;
      if ((0xfff < uStack_238 + 1) &&
         (pppppuVar11 = (undefined8 *****)local_250[-1],
         0x1f < (ulonglong)((longlong)local_250 + (-8 - (longlong)pppppuVar11)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppuVar11);
    }
    local_240 = (undefined8 *)0x0;
    uStack_238 = 0xf;
    local_250 = (undefined8 ****)((ulonglong)local_250 & 0xffffffffffffff00);
    if (0xf < uStack_218) {
      pppppuVar11 = (undefined8 *****)local_230;
      if ((0xfff < uStack_218 + 1) &&
         (pppppuVar11 = (undefined8 *****)local_230[-1],
         0x1f < (ulonglong)((longlong)local_230 + (-8 - (longlong)pppppuVar11)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppuVar11);
    }
    local_220 = 0;
    uStack_218 = 0xf;
    local_230 = (undefined8 ****)((ulonglong)local_230 & 0xffffffffffffff00);
    if (0xf < uStack_1f8) {
      pppppuVar11 = (undefined8 *****)local_210;
      if ((0xfff < uStack_1f8 + 1) &&
         (pppppuVar11 = (undefined8 *****)local_210[-1],
         0x1f < (ulonglong)((longlong)local_210 + (-8 - (longlong)pppppuVar11)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppuVar11);
    }
    local_200 = 0;
    uStack_1f8 = 0xf;
    local_210 = (undefined8 ****)((ulonglong)local_210 & 0xffffffffffffff00);
    if (0xf < uStack_1d8) {
      pvVar3 = (void *)CONCAT71(uStack_1ef,local_1f0);
      pvVar10 = pvVar3;
      if ((0xfff < uStack_1d8 + 1) &&
         (pvVar10 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    local_1e0 = 0;
    uStack_1d8 = 0xf;
    local_1f0 = 0;
    if (0xf < uStack_1b0) {
      pvVar10 = local_1c8;
      if ((0xfff < uStack_1b0 + 1) &&
         (pvVar10 = *(void **)((longlong)local_1c8 + -8),
         0x1f < (ulonglong)((longlong)local_1c8 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    if (0xf < uStack_190) {
      pvVar10 = local_1a8;
      if ((0xfff < uStack_190 + 1) &&
         (pvVar10 = *(void **)((longlong)local_1a8 + -8),
         0x1f < (ulonglong)((longlong)local_1a8 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    if (0xf < local_e0) {
      pppppuVar11 = (undefined8 *****)local_f8[0];
      if ((0xfff < local_e0 + 1) &&
         (pppppuVar11 = (undefined8 *****)local_f8[0][-1],
         0x1f < (ulonglong)((longlong)local_f8[0] + (-8 - (longlong)pppppuVar11)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppuVar11);
    }
  }
  else {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
  }
  return param_1;
}

/* [VA: 0x14045c760 | MOBILeditForensic.exe.c:723255] */
void * FUN_14045c760(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c790 | MOBILeditForensic.exe.c:723266] */
void * FUN_14045c790(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c7c0 | MOBILeditForensic.exe.c:723277] */
void * FUN_14045c7c0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c7f0 | MOBILeditForensic.exe.c:723288] */
void * FUN_14045c7f0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c820 | MOBILeditForensic.exe.c:723299] */
void * FUN_14045c820(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c850 | MOBILeditForensic.exe.c:723310] */
void * FUN_14045c850(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c880 | MOBILeditForensic.exe.c:723321] */
void * FUN_14045c880(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c8b0 | MOBILeditForensic.exe.c:723332] */
void * FUN_14045c8b0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c8e0 | MOBILeditForensic.exe.c:723343] */
void * FUN_14045c8e0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c910 | MOBILeditForensic.exe.c:723354] */
void * FUN_14045c910(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14045c940 | MOBILeditForensic.exe.c:723365] */
QByteArray * FUN_14045c940(longlong *param_1,QByteArray *param_2,QByteArray *param_3,int param_4)

{
  FUN_14045d330(param_1[2],param_2,param_1,param_3,param_4,2);
  return param_2;
}

/* [VA: 0x14045c970 | MOBILeditForensic.exe.c:723374] */
QByteArray * FUN_14045c970(longlong *param_1,QByteArray *param_2,QByteArray *param_3,int param_4)

{
  FUN_14045d330(param_1[2],param_2,param_1,param_3,param_4,0);
  return param_2;
}

/* [VA: 0x14045c9a0 | MOBILeditForensic.exe.c:723383] */
undefined4 * FUN_14045c9a0(longlong param_1,undefined4 *param_2)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  *param_2 = *(undefined4 *)(lVar1 + 0x68);
  FUN_140293c50((undefined8 *)(param_2 + 2),(undefined8 *)(lVar1 + 0x70));
  *(undefined1 *)(param_2 + 10) = *(undefined1 *)(lVar1 + 0x90);
  return param_2;
}

/* [VA: 0x14047b900 | MOBILeditForensic.exe.c:747321] */
void * FUN_14047b900(size_t param_1)

{
  void *pvVar1;
  undefined8 *puVar2;
  QTextStream *this;
  QString *pQVar3;
  QString local_res10 [8];
  undefined8 *local_res18;
  undefined8 *local_res20;
  
  pvVar1 = malloc(param_1);
  if (pvVar1 == (void *)0x0) {
    if (DAT_143676a10 == (undefined8 *)0x0) {
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        local_res20 = (undefined8 *)FUN_140e361a4(0x58);
        puVar2 = (undefined8 *)0x0;
        if (local_res20 != (undefined8 *)0x0) {
          puVar2 = FUN_1405643d0(local_res20);
        }
        DAT_143676a90 = 1;
        DAT_143676a10 = puVar2;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    }
    puVar2 = FUN_140565240((longlong)DAT_143676a10,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                           ,0x79);
    this = QTextStream::operator<<((QTextStream *)*puVar2,"AVB: ");
    pQVar3 = (QString *)QString::asprintf((char *)local_res10,"Failed to allocate memory.\n");
    QTextStream::operator<<(this,pQVar3);
    QString::~QString(local_res10);
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    pvVar1 = (void *)0x0;
  }
  return pvVar1;
}

/* [VA: 0x14047ba90 | MOBILeditForensic.exe.c:747364] */
void FUN_14047ba90(ulonglong *param_1,ulonglong param_2,longlong param_3)

{
  ulonglong *puVar1;
  ulonglong local_res8 [4];
  
  puVar1 = local_res8;
  if (param_1 != (ulonglong *)0x0) {
    puVar1 = param_1;
  }
  *puVar1 = param_2;
  FUN_14047bac0(puVar1,param_3);
  return;
}

/* [VA: 0x14047bac0 | MOBILeditForensic.exe.c:747381] */
ulonglong FUN_14047bac0(ulonglong *param_1,longlong param_2)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  QTextStream *this;
  QString *pQVar3;
  ulonglong extraout_RAX;
  ulonglong uVar4;
  QString local_res8 [8];
  undefined8 *local_res10;
  undefined8 *local_res18;
  
  uVar1 = *param_1;
  uVar4 = uVar1 + param_2;
  *param_1 = uVar4;
  if (uVar4 < uVar1) {
    if (DAT_143676a10 == (undefined8 *)0x0) {
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        local_res18 = (undefined8 *)FUN_140e361a4(0x58);
        puVar2 = (undefined8 *)0x0;
        if (local_res18 != (undefined8 *)0x0) {
          puVar2 = FUN_1405643d0(local_res18);
        }
        DAT_143676a90 = 1;
        DAT_143676a10 = puVar2;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    }
    puVar2 = FUN_140565240((longlong)DAT_143676a10,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                           ,0x66);
    this = QTextStream::operator<<((QTextStream *)*puVar2,"AVB: ");
    pQVar3 = (QString *)QString::asprintf((char *)local_res8,"Overflow when adding values.\n");
    QTextStream::operator<<(this,pQVar3);
    QString::~QString(local_res8);
    uVar4 = extraout_RAX;
    if (local_res10 != (undefined8 *)0x0) {
      uVar4 = (**(code **)*local_res10)(local_res10,1);
    }
    return uVar4 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)(uVar4 >> 8),1);
}

/* [VA: 0x14047bc20 | MOBILeditForensic.exe.c:747429] */
void FUN_14047bc20(undefined8 *param_1,undefined8 *param_2)

{
  uint uVar1;
  uint uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  longlong lVar7;
  
  lVar7 = 2;
  puVar6 = param_2;
  do {
    uVar5 = param_1[1];
    *puVar6 = *param_1;
    puVar6[1] = uVar5;
    uVar5 = param_1[3];
    puVar6[2] = param_1[2];
    puVar6[3] = uVar5;
    uVar5 = param_1[5];
    puVar6[4] = param_1[4];
    puVar6[5] = uVar5;
    uVar5 = param_1[7];
    puVar6[6] = param_1[6];
    puVar6[7] = uVar5;
    uVar5 = param_1[9];
    puVar6[8] = param_1[8];
    puVar6[9] = uVar5;
    uVar5 = param_1[0xb];
    puVar6[10] = param_1[10];
    puVar6[0xb] = uVar5;
    uVar5 = param_1[0xd];
    puVar6[0xc] = param_1[0xc];
    puVar6[0xd] = uVar5;
    uVar5 = param_1[0xf];
    puVar6[0xe] = param_1[0xe];
    puVar6[0xf] = uVar5;
    lVar7 = lVar7 + -1;
    puVar6 = puVar6 + 0x10;
    param_1 = param_1 + 0x10;
  } while (lVar7 != 0);
  uVar1 = *(uint *)((longlong)param_2 + 4);
  uVar2 = *(uint *)(param_2 + 1);
  *(uint *)((longlong)param_2 + 4) =
       ((uVar1 >> 8 & 0xff | (uVar1 & 0xff) << 8) << 8 | uVar1 >> 0x10 & 0xff) << 8 | uVar1 >> 0x18;
  uVar3 = *(ulonglong *)((longlong)param_2 + 0xc);
  *(uint *)(param_2 + 1) =
       ((uVar2 >> 8 & 0xff | (uVar2 & 0xff) << 8) << 8 | uVar2 >> 0x10 & 0xff) << 8 | uVar2 >> 0x18;
  uVar4 = *(ulonglong *)((longlong)param_2 + 0x14);
  *(ulonglong *)((longlong)param_2 + 0xc) =
       ((((((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
          uVar3 >> 0x18 & 0xff) << 8 | uVar3 >> 0x20 & 0xff) << 8 | uVar3 >> 0x28 & 0xff) << 8 |
       uVar3 >> 0x30 & 0xff) << 8 | uVar3 >> 0x38;
  uVar1 = *(uint *)((longlong)param_2 + 0x1c);
  *(ulonglong *)((longlong)param_2 + 0x14) =
       ((((((uVar4 >> 8 & 0xff | (uVar4 & 0xff) << 8) << 8 | uVar4 >> 0x10 & 0xff) << 8 |
          uVar4 >> 0x18 & 0xff) << 8 | uVar4 >> 0x20 & 0xff) << 8 | uVar4 >> 0x28 & 0xff) << 8 |
       uVar4 >> 0x30 & 0xff) << 8 | uVar4 >> 0x38;
  uVar3 = param_2[4];
  *(uint *)((longlong)param_2 + 0x1c) =
       ((uVar1 >> 8 & 0xff | (uVar1 & 0xff) << 8) << 8 | uVar1 >> 0x10 & 0xff) << 8 | uVar1 >> 0x18;
  uVar4 = param_2[5];
  param_2[4] = ((((((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
                  uVar3 >> 0x18 & 0xff) << 8 | uVar3 >> 0x20 & 0xff) << 8 | uVar3 >> 0x28 & 0xff) <<
                8 | uVar3 >> 0x30 & 0xff) << 8 | uVar3 >> 0x38;
  uVar3 = param_2[6];
  param_2[5] = ((((((uVar4 >> 8 & 0xff | (uVar4 & 0xff) << 8) << 8 | uVar4 >> 0x10 & 0xff) << 8 |
                  uVar4 >> 0x18 & 0xff) << 8 | uVar4 >> 0x20 & 0xff) << 8 | uVar4 >> 0x28 & 0xff) <<
                8 | uVar4 >> 0x30 & 0xff) << 8 | uVar4 >> 0x38;
  uVar4 = param_2[7];
  param_2[6] = ((((((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
                  uVar3 >> 0x18 & 0xff) << 8 | uVar3 >> 0x20 & 0xff) << 8 | uVar3 >> 0x28 & 0xff) <<
                8 | uVar3 >> 0x30 & 0xff) << 8 | uVar3 >> 0x38;
  uVar3 = param_2[8];
  param_2[7] = ((((((uVar4 >> 8 & 0xff | (uVar4 & 0xff) << 8) << 8 | uVar4 >> 0x10 & 0xff) << 8 |
                  uVar4 >> 0x18 & 0xff) << 8 | uVar4 >> 0x20 & 0xff) << 8 | uVar4 >> 0x28 & 0xff) <<
                8 | uVar4 >> 0x30 & 0xff) << 8 | uVar4 >> 0x38;
  uVar4 = param_2[9];
  param_2[8] = ((((((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
                  uVar3 >> 0x18 & 0xff) << 8 | uVar3 >> 0x20 & 0xff) << 8 | uVar3 >> 0x28 & 0xff) <<
                8 | uVar3 >> 0x30 & 0xff) << 8 | uVar3 >> 0x38;
  uVar3 = param_2[10];
  param_2[9] = ((((((uVar4 >> 8 & 0xff | (uVar4 & 0xff) << 8) << 8 | uVar4 >> 0x10 & 0xff) << 8 |
                  uVar4 >> 0x18 & 0xff) << 8 | uVar4 >> 0x20 & 0xff) << 8 | uVar4 >> 0x28 & 0xff) <<
                8 | uVar4 >> 0x30 & 0xff) << 8 | uVar4 >> 0x38;
  uVar4 = param_2[0xb];
  param_2[10] = ((((((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
                   uVar3 >> 0x18 & 0xff) << 8 | uVar3 >> 0x20 & 0xff) << 8 | uVar3 >> 0x28 & 0xff)
                 << 8 | uVar3 >> 0x30 & 0xff) << 8 | uVar3 >> 0x38;
  uVar3 = param_2[0xc];
  param_2[0xb] = ((((((uVar4 >> 8 & 0xff | (uVar4 & 0xff) << 8) << 8 | uVar4 >> 0x10 & 0xff) << 8 |
                    uVar4 >> 0x18 & 0xff) << 8 | uVar4 >> 0x20 & 0xff) << 8 | uVar4 >> 0x28 & 0xff)
                  << 8 | uVar4 >> 0x30 & 0xff) << 8 | uVar4 >> 0x38;
  uVar4 = param_2[0xd];
  param_2[0xc] = ((((((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
                    uVar3 >> 0x18 & 0xff) << 8 | uVar3 >> 0x20 & 0xff) << 8 | uVar3 >> 0x28 & 0xff)
                  << 8 | uVar3 >> 0x30 & 0xff) << 8 | uVar3 >> 0x38;
  uVar3 = param_2[0xe];
  param_2[0xd] = ((((((uVar4 >> 8 & 0xff | (uVar4 & 0xff) << 8) << 8 | uVar4 >> 0x10 & 0xff) << 8 |
                    uVar4 >> 0x18 & 0xff) << 8 | uVar4 >> 0x20 & 0xff) << 8 | uVar4 >> 0x28 & 0xff)
                  << 8 | uVar4 >> 0x30 & 0xff) << 8 | uVar4 >> 0x38;
  uVar1 = *(uint *)(param_2 + 0xf);
  param_2[0xe] = ((((((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
                    uVar3 >> 0x18 & 0xff) << 8 | uVar3 >> 0x20 & 0xff) << 8 | uVar3 >> 0x28 & 0xff)
                  << 8 | uVar3 >> 0x30 & 0xff) << 8 | uVar3 >> 0x38;
  uVar2 = *(uint *)((longlong)param_2 + 0x7c);
  *(uint *)(param_2 + 0xf) =
       ((uVar1 >> 8 & 0xff | (uVar1 & 0xff) << 8) << 8 | uVar1 >> 0x10 & 0xff) << 8 | uVar1 >> 0x18;
  *(uint *)((longlong)param_2 + 0x7c) =
       ((uVar2 >> 8 & 0xff | (uVar2 & 0xff) << 8) << 8 | uVar2 >> 0x10 & 0xff) << 8 | uVar2 >> 0x18;
  return;
}

/* [VA: 0x14047c3e0 | MOBILeditForensic.exe.c:747545] */
undefined8 FUN_14047c3e0(char *param_1,char *param_2,undefined8 *param_3,longlong *param_4)

{
  undefined8 *puVar1;
  QTextStream *pQVar2;
  QString *pQVar3;
  longlong lVar4;
  ulonglong uVar5;
  char *local_res10;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined8 local_138;
  uint local_130;
  char *local_12c;
  char *local_124;
  char *local_118;
  longlong local_110;
  char *local_108;
  longlong local_100;
  char *local_f8;
  longlong local_f0;
  char *local_e8;
  longlong local_e0;
  char local_89;
  
  puVar1 = (undefined8 *)0x0;
  if (param_3 != (undefined8 *)0x0) {
    *param_3 = 0;
  }
  if (param_4 != (longlong *)0x0) {
    *param_4 = 0;
  }
  if (param_2 < (char *)0x100) {
    if (DAT_143676a10 == (undefined8 *)0x0) {
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        local_res20 = (undefined8 *)FUN_140e361a4(0x58);
        if (local_res20 != (undefined8 *)0x0) {
          puVar1 = FUN_1405643d0(local_res20);
        }
        DAT_143676a90 = 1;
        DAT_143676a10 = puVar1;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    }
    puVar1 = FUN_140565240((longlong)DAT_143676a10,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                           ,0x14b);
    pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
    pQVar3 = (QString *)QString::asprintf((char *)&local_res10,"Length is smaller than header.\n");
    QTextStream::operator<<(pQVar2,pQVar3);
    QString::~QString((QString *)&local_res10);
  }
  else if (((param_1[1] == 'V' && param_1[2] == 'B') && param_1[3] == '0') && *param_1 == 'A') {
    FUN_14047bc20((undefined8 *)param_1,&local_138);
    if ((local_138._4_4_ != 1) || (3 < local_130)) {
      if (DAT_143676a10 == (undefined8 *)0x0) {
        EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        if (DAT_143676a10 == (undefined8 *)0x0) {
          local_res20 = (undefined8 *)FUN_140e361a4(0x58);
          if (local_res20 != (undefined8 *)0x0) {
            puVar1 = FUN_1405643d0(local_res20);
          }
          DAT_143676a90 = 1;
          DAT_143676a10 = puVar1;
        }
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      }
      puVar1 = FUN_140565240((longlong)DAT_143676a10,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                             ,0x15d);
      pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
      pQVar3 = (QString *)
               QString::asprintf((char *)&local_res10,
                                 "Mismatch between image version and libavb version.\n");
      QTextStream::operator<<(pQVar2,pQVar3);
      QString::~QString((QString *)&local_res10);
      if (local_res18 != (undefined8 *)0x0) {
        (**(code **)*local_res18)(local_res18,1);
      }
      return 3;
    }
    if (local_89 == '\0') {
      if ((((ulonglong)local_12c & 0x3f) != 0) || (((ulonglong)local_124 & 0x3f) != 0)) {
        lVar4 = FUN_1400e1f80();
        puVar1 = FUN_140565240(lVar4,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                               ,0x16b);
        pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
        pQVar3 = (QString *)
                 QString::asprintf((char *)&local_res10,"Block size is not a multiple of 64.\n");
        QTextStream::operator<<(pQVar2,pQVar3);
        QString::~QString((QString *)&local_res10);
        if (local_res18 == (undefined8 *)0x0) {
          return 2;
        }
        (**(code **)*local_res18)(local_res18,1);
        return 2;
      }
      local_res10 = (char *)0x100;
      uVar5 = FUN_14047bac0((ulonglong *)&local_res10,(longlong)local_12c);
      if (((char)uVar5 == '\0') ||
         (uVar5 = FUN_14047bac0((ulonglong *)&local_res10,(longlong)local_124), (char)uVar5 == '\0')
         ) {
        lVar4 = FUN_1400e1f80();
        puVar1 = FUN_140565240(lVar4,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                               ,0x173);
        pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
        pQVar3 = (QString *)
                 QString::asprintf((char *)&local_res10,
                                   "Overflow while computing size of boot image.\n");
        QTextStream::operator<<(pQVar2,pQVar3);
        QString::~QString((QString *)&local_res10);
      }
      else if (param_2 < local_res10) {
        lVar4 = FUN_1400e1f80();
        puVar1 = FUN_140565240(lVar4,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                               ,0x177);
        pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
        pQVar3 = (QString *)
                 QString::asprintf((char *)&local_res10,
                                   "Block sizes add up to more than given length.\n");
        QTextStream::operator<<(pQVar2,pQVar3);
        QString::~QString((QString *)&local_res10);
      }
      else {
        local_res10 = param_1;
        uVar5 = FUN_14047bac0((ulonglong *)&local_res10,(longlong)param_2);
        if ((char)uVar5 == '\0') {
          lVar4 = FUN_1400e1f80();
          puVar1 = FUN_140565240(lVar4,&local_res18,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                                 ,0x17e);
          pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
          pQVar3 = (QString *)
                   QString::asprintf((char *)&local_res10,
                                     "Boot image location and length mismatch.\n");
          QTextStream::operator<<(pQVar2,pQVar3);
          QString::~QString((QString *)&local_res10);
        }
        else {
          local_res10 = local_118;
          uVar5 = FUN_14047bac0((ulonglong *)&local_res10,local_110);
          if (((char)uVar5 == '\0') || (local_12c < local_res10)) {
            lVar4 = FUN_1400e1f80();
            puVar1 = FUN_140565240(lVar4,&local_res18,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                                   ,0x186);
            pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
            pQVar3 = (QString *)
                     QString::asprintf((char *)&local_res10,"Hash is not entirely in its block.\n");
            QTextStream::operator<<(pQVar2,pQVar3);
            QString::~QString((QString *)&local_res10);
          }
          else {
            local_res10 = local_108;
            uVar5 = FUN_14047bac0((ulonglong *)&local_res10,local_100);
            if (((char)uVar5 == '\0') || (local_12c < local_res10)) {
              lVar4 = FUN_1400e1f80();
              puVar1 = FUN_140565240(lVar4,&local_res18,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                                     ,0x18c);
              pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
              pQVar3 = (QString *)
                       QString::asprintf((char *)&local_res10,
                                         "Signature is not entirely in its block.\n");
              QTextStream::operator<<(pQVar2,pQVar3);
              QString::~QString((QString *)&local_res10);
            }
            else {
              local_res10 = local_f8;
              uVar5 = FUN_14047bac0((ulonglong *)&local_res10,local_f0);
              if (((char)uVar5 != '\0') && (local_res10 <= local_124)) {
                if (local_e0 != 0) {
                  local_res10 = local_e8;
                  uVar5 = FUN_14047bac0((ulonglong *)&local_res10,local_e0);
                  if (((char)uVar5 == '\0') || (local_124 < local_res10)) {
                    lVar4 = FUN_1400e1f80();
                    puVar1 = FUN_140565240(lVar4,&local_res18,2,
                                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                                           ,0x1a0);
                    pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
                    pQVar3 = (QString *)
                             QString::asprintf((char *)&local_res10,
                                               "Public key metadata is not entirely in its block.\n"
                                              );
                    QTextStream::operator<<(pQVar2,pQVar3);
                    QString::~QString((QString *)&local_res10);
                    goto LAB_14047cb1b;
                  }
                }
                if (local_f0 != 0) {
                  if (param_3 != (undefined8 *)0x0) {
                    *param_3 = local_f8 + 0x100 + (longlong)local_12c + (longlong)param_1;
                  }
                  if (param_4 != (longlong *)0x0) {
                    *param_4 = local_f0;
                  }
                }
                return 0;
              }
              lVar4 = FUN_1400e1f80();
              puVar1 = FUN_140565240(lVar4,&local_res18,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                                     ,0x194);
              pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
              pQVar3 = (QString *)
                       QString::asprintf((char *)&local_res10,
                                         "Public key is not entirely in its block.\n");
              QTextStream::operator<<(pQVar2,pQVar3);
              QString::~QString((QString *)&local_res10);
            }
          }
        }
      }
    }
    else {
      lVar4 = FUN_1400e1f80();
      puVar1 = FUN_140565240(lVar4,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                             ,0x164);
      pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
      pQVar3 = (QString *)
               QString::asprintf((char *)&local_res10,
                                 "Release string does not end with a NUL byte.\n");
      QTextStream::operator<<(pQVar2,pQVar3);
      QString::~QString((QString *)&local_res10);
    }
  }
  else {
    if (DAT_143676a10 == (undefined8 *)0x0) {
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        local_res20 = (undefined8 *)FUN_140e361a4(0x58);
        if (local_res20 != (undefined8 *)0x0) {
          puVar1 = FUN_1405643d0(local_res20);
        }
        DAT_143676a90 = 1;
        DAT_143676a10 = puVar1;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    }
    puVar1 = FUN_140565240((longlong)DAT_143676a10,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                           ,0x151);
    pQVar2 = QTextStream::operator<<((QTextStream *)*puVar1,"AVB: ");
    pQVar3 = (QString *)QString::asprintf((char *)&local_res10,"Magic is incorrect.\n");
    QTextStream::operator<<(pQVar2,pQVar3);
    QString::~QString((QString *)&local_res10);
  }
LAB_14047cb1b:
  if (local_res18 == (undefined8 *)0x0) {
    return 2;
  }
  (**(code **)*local_res18)(local_res18,1);
  return 2;
}

/* [VA: 0x14047cce0 | MOBILeditForensic.exe.c:747807] */
uint * FUN_14047cce0(undefined8 *param_1,longlong param_2)

{
  undefined8 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  QString *pQVar9;
  uint *puVar10;
  uint uVar11;
  ulonglong uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  undefined8 local_res18;
  undefined8 *local_res20;
  
  uVar1 = *param_1;
  uVar16 = (uint)((ulonglong)uVar1 >> 8) & 0xff;
  uVar2 = ((uint)uVar1 & 0xff) << 8;
  uVar11 = (uint)((ulonglong)uVar1 >> 0x10) & 0xff;
  uVar13 = (uint)((ulonglong)uVar1 >> 0x18) & 0xff;
  uVar14 = uVar13 | ((uVar16 | uVar2) << 8 | uVar11) << 8;
  local_res18._4_4_ = (uint)((ulonglong)uVar1 >> 0x20);
  uVar3 = local_res18._4_4_ >> 8;
  uVar4 = local_res18._4_4_ & 0xff;
  uVar5 = local_res18._4_4_ >> 0x10;
  uVar15 = local_res18._4_4_ >> 0x18;
  local_res18 = uVar1;
  if ((uVar14 == 0x800) || ((uVar14 - 0x1000 & 0xffffefff) == 0)) {
    uVar12 = (ulonglong)((uVar13 | ((uVar16 | uVar2 & 0x7fff) << 8 | uVar11) << 8) >> 2);
    if (param_2 == uVar12 + 8) {
      puVar10 = malloc(uVar12 + 0x18);
      if (puVar10 != (uint *)0x0) {
        uVar12 = (ulonglong)(uVar14 >> 5);
        *puVar10 = uVar14 >> 5;
        puVar10[1] = uVar15 | ((uVar3 & 0xff | uVar4 << 8) << 8 | uVar5 & 0xff) << 8;
        *(uint **)(puVar10 + 2) = puVar10 + 6;
        *(uint **)(puVar10 + 4) = puVar10 + 6 + uVar12;
        uVar2 = 0;
        if (uVar14 >> 5 != 0) {
          do {
            uVar3 = *(uint *)((longlong)param_1 + (ulonglong)(((int)uVar12 - uVar2) - 1) * 4 + 8);
            *(uint *)((ulonglong)uVar2 * 4 + *(longlong *)(puVar10 + 2)) =
                 ((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
                 uVar3 >> 0x18;
            uVar3 = *(uint *)((longlong)param_1 +
                             (ulonglong)((*puVar10 - uVar2) - 1) * 4 + (ulonglong)(uVar14 >> 3) + 8)
            ;
            *(uint *)((ulonglong)uVar2 * 4 + *(longlong *)(puVar10 + 4)) =
                 ((uVar3 >> 8 & 0xff | (uVar3 & 0xff) << 8) << 8 | uVar3 >> 0x10 & 0xff) << 8 |
                 uVar3 >> 0x18;
            uVar2 = uVar2 + 1;
            uVar12 = (ulonglong)*puVar10;
          } while (uVar2 < *puVar10);
        }
        return puVar10;
      }
      if (DAT_143676a10 == (undefined8 *)0x0) {
        EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        if (DAT_143676a10 == (undefined8 *)0x0) {
          puVar7 = (undefined8 *)FUN_140e361a4(0x58);
          if (puVar7 == (undefined8 *)0x0) {
            DAT_143676a10 = (undefined8 *)0x0;
          }
          else {
            DAT_143676a10 = FUN_1405643d0(puVar7);
          }
          DAT_143676a90 = 1;
        }
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      }
      puVar7 = FUN_140565240((longlong)DAT_143676a10,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                             ,0x79);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"AVB: ");
      pQVar9 = (QString *)QString::asprintf((char *)&local_res18,"Failed to allocate memory.\n");
      QTextStream::operator<<(pQVar8,pQVar9);
      QString::~QString((QString *)&local_res18);
    }
    else {
      if (DAT_143676a10 == (undefined8 *)0x0) {
        EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        if (DAT_143676a10 == (undefined8 *)0x0) {
          puVar7 = (undefined8 *)FUN_140e361a4(0x58);
          if (puVar7 == (undefined8 *)0x0) {
            DAT_143676a10 = (undefined8 *)0x0;
          }
          else {
            DAT_143676a10 = FUN_1405643d0(puVar7);
          }
          DAT_143676a90 = 1;
        }
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      }
      puVar7 = FUN_140565240((longlong)DAT_143676a10,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                             ,0x278);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"AVB: ");
      pQVar9 = (QString *)
               QString::asprintf((char *)&local_res18,"Key does not match expected length.\n");
      QTextStream::operator<<(pQVar8,pQVar9);
      QString::~QString((QString *)&local_res18);
    }
  }
  else {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptAvb.cpp"
                           ,0x272);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"AVB: ");
    pQVar9 = (QString *)QString::asprintf((char *)&local_res18,"Unexpected key length.\n");
    QTextStream::operator<<(pQVar8,pQVar9);
    QString::~QString((QString *)&local_res18);
  }
  if (local_res20 != (undefined8 *)0x0) {
    (**(code **)*local_res20)(local_res20,1);
  }
  return (uint *)0x0;
}

/* [VA: 0x14047d0d0 | MOBILeditForensic.exe.c:747935] */
undefined4 * FUN_14047d0d0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_1 = *param_2;
  param_1[2] = *param_3;
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_3 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 6),(undefined8 *)(param_3 + 4));
  return param_1;
}

/* [VA: 0x14047d160 | MOBILeditForensic.exe.c:747947] */
undefined8 *
FUN_14047d160(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined4 *param_4)

{
  longlong lVar1;
  
  *param_1 = param_2;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x58);
  param_1[1] = lVar1;
  *(undefined4 *)(lVar1 + 0x20) = *param_4;
  *(undefined4 *)(lVar1 + 0x28) = param_4[2];
  *(undefined8 *)(lVar1 + 0x30) = *(undefined8 *)(param_4 + 4);
  FUN_140293c50((undefined8 *)(lVar1 + 0x38),(undefined8 *)(param_4 + 6));
  *(undefined8 *)param_1[1] = param_3;
  *(undefined8 *)(param_1[1] + 8) = param_3;
  *(undefined8 *)(param_1[1] + 0x10) = param_3;
  *(undefined1 *)(param_1[1] + 0x18) = 0;
  *(undefined1 *)(param_1[1] + 0x19) = 0;
  return param_1;
}

/* [VA: 0x14047d1f0 | MOBILeditForensic.exe.c:747971] */
undefined8 *
FUN_14047d1f0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined4 *param_4)

{
  undefined8 uVar1;
  longlong lVar2;
  
  *param_1 = param_2;
  param_1[1] = 0;
  lVar2 = FUN_140e361a4(0x58);
  param_1[1] = lVar2;
  *(undefined4 *)(lVar2 + 0x20) = *param_4;
  *(undefined4 *)(lVar2 + 0x28) = param_4[2];
  *(undefined8 *)(lVar2 + 0x30) = *(undefined8 *)(param_4 + 4);
  *(undefined8 *)(lVar2 + 0x38) = 0;
  *(undefined8 *)(lVar2 + 0x40) = 0;
  *(undefined8 *)(lVar2 + 0x48) = 0;
  *(undefined8 *)(lVar2 + 0x50) = 0;
  uVar1 = *(undefined8 *)(param_4 + 8);
  *(undefined8 *)(lVar2 + 0x38) = *(undefined8 *)(param_4 + 6);
  *(undefined8 *)(lVar2 + 0x40) = uVar1;
  uVar1 = *(undefined8 *)(param_4 + 0xc);
  *(undefined8 *)(lVar2 + 0x48) = *(undefined8 *)(param_4 + 10);
  *(undefined8 *)(lVar2 + 0x50) = uVar1;
  *(undefined8 *)(param_4 + 10) = 0;
  *(undefined8 *)(param_4 + 0xc) = 0xf;
  *(undefined1 *)(param_4 + 6) = 0;
  *(undefined8 *)param_1[1] = param_3;
  *(undefined8 *)(param_1[1] + 8) = param_3;
  *(undefined8 *)(param_1[1] + 0x10) = param_3;
  *(undefined1 *)(param_1[1] + 0x18) = 0;
  *(undefined1 *)(param_1[1] + 0x19) = 0;
  return param_1;
}

/* [VA: 0x14047d2b0 | MOBILeditForensic.exe.c:748008] */
ulonglong * FUN_14047d2b0(ulonglong *param_1,void *param_2,longlong param_3)

{
  void *_Dst;
  ulonglong _Size;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  _Size = param_3 - (longlong)param_2;
  if (_Size != 0) {
    FUN_1400f32c0(param_1,_Size);
    _Dst = (void *)*param_1;
    memmove(_Dst,param_2,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return param_1;
}

/* [VA: 0x14047d320 | MOBILeditForensic.exe.c:748029] */
short * FUN_14047d320(short *param_1,char *param_2,char *param_3)

{
  param_1[0] = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  if (param_2 == param_3) {
    param_1[0xc] = 7;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    *param_1 = 0;
    return param_1;
  }
  FUN_14030dcb0(param_1,param_2,param_3,(longlong)param_3 - (longlong)param_2);
  return param_1;
}

/* [VA: 0x14047d370 | MOBILeditForensic.exe.c:748062] */
ulonglong * FUN_14047d370(ulonglong *param_1,void *param_2,longlong param_3)

{
  void *_Dst;
  ulonglong _Size;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  _Size = param_3 - (longlong)param_2;
  if (_Size != 0) {
    FUN_1400f32c0(param_1,_Size);
    _Dst = (void *)*param_1;
    memmove(_Dst,param_2,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return param_1;
}

/* [VA: 0x14047d410 | MOBILeditForensic.exe.c:748083] */
void FUN_14047d410(ulonglong *param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  void *_Dst;
  size_t _Size;
  
  if (param_2 != 0) {
    FUN_1400f32c0(param_1,param_2);
    _Dst = (void *)*param_1;
    _Size = *param_4 - (longlong)*param_3;
    memmove(_Dst,(void *)*param_3,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return;
}

/* [VA: 0x14047d470 | MOBILeditForensic.exe.c:748101] */
void FUN_14047d470(ulonglong *param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  void *_Dst;
  size_t _Size;
  
  if (param_2 != 0) {
    FUN_1400f32c0(param_1,param_2);
    _Dst = (void *)*param_1;
    _Size = *param_4 - (longlong)*param_3;
    memmove(_Dst,(void *)*param_3,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return;
}

/* [VA: 0x14047d4d0 | MOBILeditForensic.exe.c:748119] */
longlong FUN_14047d4d0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x14047d500 | MOBILeditForensic.exe.c:748128] */
longlong FUN_14047d500(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x14047d560 | MOBILeditForensic.exe.c:748137] */
undefined8 * FUN_14047d560(longlong *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  uint uVar4;
  longlong *local_48;
  longlong *plStack_40;
  longlong *local_38;
  uint uStack_30;
  undefined4 uStack_2c;
  
  lVar1 = *param_1;
  uVar4 = 0;
  plStack_40 = (longlong *)0x0;
  local_48 = param_1;
  plVar2 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plVar2 + 4) = *param_3;
  *(undefined4 *)(plVar2 + 5) = param_3[2];
  plVar2[6] = *(longlong *)(param_3 + 4);
  plStack_40 = plVar2;
  FUN_140293c50(plVar2 + 7,(undefined8 *)(param_3 + 6));
  *plVar2 = lVar1;
  plVar2[1] = lVar1;
  plVar2[2] = lVar1;
  *(undefined2 *)(plVar2 + 3) = 0;
  local_38 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_38 + 0x19) == '\0') {
    plVar3 = local_38;
    do {
      local_38 = plVar3;
      if (*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4)) {
        plVar3 = (longlong *)*local_38;
      }
      else {
        plVar3 = (longlong *)local_38[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4));
  }
  uStack_30 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    plStack_40 = (longlong *)CONCAT44(uStack_2c,uVar4);
    local_48 = local_38;
    plVar2 = FUN_14043d070(param_1,(longlong *)&local_48,plVar2);
    *param_2 = plVar2;
    *(undefined1 *)(param_2 + 1) = 1;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x14047d670 | MOBILeditForensic.exe.c:748193] */
undefined8 * FUN_14047d670(longlong *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong lVar1;
  longlong lVar2;
  longlong *plVar3;
  uint uVar4;
  longlong *local_38;
  longlong *plStack_30;
  longlong *local_28;
  uint uStack_20;
  undefined4 uStack_1c;
  
  lVar1 = *param_1;
  uVar4 = 0;
  plStack_30 = (longlong *)0x0;
  local_38 = param_1;
  plStack_30 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plStack_30 + 4) = *param_3;
  *(undefined4 *)(plStack_30 + 5) = param_3[2];
  plStack_30[6] = *(longlong *)(param_3 + 4);
  plStack_30[7] = 0;
  plStack_30[8] = 0;
  plStack_30[9] = 0;
  plStack_30[10] = 0;
  lVar2 = *(longlong *)(param_3 + 8);
  plStack_30[7] = *(longlong *)(param_3 + 6);
  plStack_30[8] = lVar2;
  lVar2 = *(longlong *)(param_3 + 0xc);
  plStack_30[9] = *(longlong *)(param_3 + 10);
  plStack_30[10] = lVar2;
  *(undefined8 *)(param_3 + 10) = 0;
  *(undefined8 *)(param_3 + 0xc) = 0xf;
  *(undefined1 *)(param_3 + 6) = 0;
  *plStack_30 = lVar1;
  plStack_30[1] = lVar1;
  plStack_30[2] = lVar1;
  *(undefined2 *)(plStack_30 + 3) = 0;
  local_28 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_28 + 0x19) == '\0') {
    plVar3 = local_28;
    do {
      local_28 = plVar3;
      if (*(uint *)(plStack_30 + 4) < *(uint *)(local_28 + 4)) {
        plVar3 = (longlong *)*local_28;
      }
      else {
        plVar3 = (longlong *)local_28[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plStack_30 + 4) < *(uint *)(local_28 + 4));
  }
  uStack_20 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    local_38 = local_28;
    plVar3 = plStack_30;
    plStack_30 = (longlong *)CONCAT44(uStack_1c,uVar4);
    plVar3 = FUN_14043d070(param_1,(longlong *)&local_38,plVar3);
    *param_2 = plVar3;
    *(undefined1 *)(param_2 + 1) = 1;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x14047d800 | MOBILeditForensic.exe.c:748261] */
longlong FUN_14047d800(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x14047d830 | MOBILeditForensic.exe.c:748270] */
longlong FUN_14047d830(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x14047d960 | MOBILeditForensic.exe.c:748279] */
undefined4 * FUN_14047d960(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  param_1[2] = param_2[2];
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  FUN_140293c50((undefined8 *)(param_1 + 6),(undefined8 *)(param_2 + 6));
  return param_1;
}

/* [FID Helper | MOBILeditForensic.exe.c:748291] */
basic_istream<> * thunk_FUN_1404170c0(basic_istream<> *param_1,longlong *param_2,uint param_3)

{
  ulonglong uVar1;
  bool bVar2;
  bool bVar3;
  uint uVar4;
  basic_streambuf<> *pbVar5;
  longlong *plVar6;
  
  uVar4 = 0;
  bVar2 = false;
  pbVar5 = std::basic_ios<>::rdbuf((basic_ios<> *)(param_1 + *(int *)(*(longlong *)param_1 + 4)));
  if (pbVar5 != (basic_streambuf<> *)0x0) {
    (**(code **)(*(longlong *)pbVar5 + 8))(pbVar5);
  }
  bVar3 = std::basic_istream<>::_Ipfx(param_1,true);
  if (bVar3) {
    param_2[2] = 0;
    plVar6 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      plVar6 = (longlong *)*param_2;
    }
    *(undefined1 *)plVar6 = 0;
    pbVar5 = std::basic_ios<>::rdbuf((basic_ios<> *)(param_1 + *(int *)(*(longlong *)param_1 + 4)));
    uVar4 = std::basic_streambuf<>::sgetc(pbVar5);
    while (uVar4 != 0xffffffff) {
      if (uVar4 == (param_3 & 0xff)) {
        bVar2 = true;
        pbVar5 = std::basic_ios<>::rdbuf
                           ((basic_ios<> *)(param_1 + *(int *)(*(longlong *)param_1 + 4)));
        std::basic_streambuf<>::sbumpc(pbVar5);
        uVar4 = 0;
        goto LAB_1404171c1;
      }
      uVar1 = param_2[2];
      if (0x7ffffffffffffffe < uVar1) {
        uVar4 = 2;
        goto LAB_1404171c1;
      }
      if (uVar1 < (ulonglong)param_2[3]) {
        param_2[2] = uVar1 + 1;
        plVar6 = param_2;
        if (0xf < (ulonglong)param_2[3]) {
          plVar6 = (longlong *)*param_2;
        }
        *(char *)((longlong)plVar6 + uVar1) = (char)uVar4;
        *(undefined1 *)((longlong)plVar6 + uVar1 + 1) = 0;
      }
      else {
        FUN_140305c00(param_2,1,(ulonglong)param_1 & 0xff,(char)uVar4);
      }
      bVar2 = true;
      pbVar5 = std::basic_ios<>::rdbuf
                         ((basic_ios<> *)(param_1 + *(int *)(*(longlong *)param_1 + 4)));
      uVar4 = std::basic_streambuf<>::snextc(pbVar5);
    }
    uVar4 = 1;
LAB_1404171c1:
    if (bVar2) goto LAB_140417247;
  }
  uVar4 = uVar4 | 2;
LAB_140417247:
  std::basic_ios<>::setstate
            ((basic_ios<> *)(param_1 + *(int *)(*(longlong *)param_1 + 4)),uVar4,false);
  pbVar5 = std::basic_ios<>::rdbuf((basic_ios<> *)(param_1 + *(int *)(*(longlong *)param_1 + 4)));
  if (pbVar5 != (basic_streambuf<> *)0x0) {
    (**(code **)(*(longlong *)pbVar5 + 0x10))(pbVar5);
  }
  return param_1;
}

/* [VA: 0x14047da50 | MOBILeditForensic.exe.c:748365] */
undefined8 * FUN_14047da50(longlong *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong lVar1;
  longlong lVar2;
  longlong *plVar3;
  uint uVar4;
  longlong *local_38;
  longlong *plStack_30;
  longlong *local_28;
  uint uStack_20;
  undefined4 uStack_1c;
  
  lVar1 = *param_1;
  uVar4 = 0;
  plStack_30 = (longlong *)0x0;
  local_38 = param_1;
  plStack_30 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plStack_30 + 4) = *param_3;
  *(undefined4 *)(plStack_30 + 5) = param_3[2];
  plStack_30[6] = *(longlong *)(param_3 + 4);
  plStack_30[7] = 0;
  plStack_30[8] = 0;
  plStack_30[9] = 0;
  plStack_30[10] = 0;
  lVar2 = *(longlong *)(param_3 + 8);
  plStack_30[7] = *(longlong *)(param_3 + 6);
  plStack_30[8] = lVar2;
  lVar2 = *(longlong *)(param_3 + 0xc);
  plStack_30[9] = *(longlong *)(param_3 + 10);
  plStack_30[10] = lVar2;
  *(undefined8 *)(param_3 + 10) = 0;
  *(undefined8 *)(param_3 + 0xc) = 0xf;
  *(undefined1 *)(param_3 + 6) = 0;
  *plStack_30 = lVar1;
  plStack_30[1] = lVar1;
  plStack_30[2] = lVar1;
  *(undefined2 *)(plStack_30 + 3) = 0;
  local_28 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_28 + 0x19) == '\0') {
    plVar3 = local_28;
    do {
      local_28 = plVar3;
      if (*(uint *)(plStack_30 + 4) < *(uint *)(local_28 + 4)) {
        plVar3 = (longlong *)*local_28;
      }
      else {
        plVar3 = (longlong *)local_28[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plStack_30 + 4) < *(uint *)(local_28 + 4));
  }
  uStack_20 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    local_38 = local_28;
    plVar3 = plStack_30;
    plStack_30 = (longlong *)CONCAT44(uStack_1c,uVar4);
    plVar3 = FUN_14043d070(param_1,(longlong *)&local_38,plVar3);
    *param_2 = plVar3;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x14047db90 | MOBILeditForensic.exe.c:748432] */
undefined8 * FUN_14047db90(longlong *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  uint uVar4;
  longlong *local_48;
  longlong *plStack_40;
  longlong *local_38;
  uint uStack_30;
  undefined4 uStack_2c;
  
  lVar1 = *param_1;
  uVar4 = 0;
  plStack_40 = (longlong *)0x0;
  local_48 = param_1;
  plVar2 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plVar2 + 4) = *param_3;
  *(undefined4 *)(plVar2 + 5) = param_3[2];
  plVar2[6] = *(longlong *)(param_3 + 4);
  plStack_40 = plVar2;
  FUN_140293c50(plVar2 + 7,(undefined8 *)(param_3 + 6));
  *plVar2 = lVar1;
  plVar2[1] = lVar1;
  plVar2[2] = lVar1;
  *(undefined2 *)(plVar2 + 3) = 0;
  local_38 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_38 + 0x19) == '\0') {
    plVar3 = local_38;
    do {
      local_38 = plVar3;
      if (*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4)) {
        plVar3 = (longlong *)*local_38;
      }
      else {
        plVar3 = (longlong *)local_38[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4));
  }
  uStack_30 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    plStack_40 = (longlong *)CONCAT44(uStack_2c,uVar4);
    local_48 = local_38;
    plVar2 = FUN_14043d070(param_1,(longlong *)&local_48,plVar2);
    *param_2 = plVar2;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x14047dcf0 | MOBILeditForensic.exe.c:748487] */
basic_streambuf<> * FUN_14047dcf0(basic_streambuf<> *param_1,undefined8 *param_2,uint param_3)

{
  ulonglong _Size;
  longlong lVar1;
  uint uVar2;
  char *_Dst;
  uint uVar3;
  char *pcVar4;
  
  std::basic_streambuf<>::basic_streambuf<>(param_1);
  *(undefined ***)param_1 = std::basic_stringbuf<>::vftable;
  uVar2 = (~param_3 & 1) << 2;
  uVar3 = uVar2 | 2;
  if ((param_3 & 2) != 0) {
    uVar3 = uVar2;
  }
  uVar2 = uVar3 | 8;
  if ((param_3 & 8) == 0) {
    uVar2 = uVar3;
  }
  uVar3 = uVar2 | 0x10;
  if ((param_3 & 4) == 0) {
    uVar3 = uVar2;
  }
  _Size = param_2[2];
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  if (0x7fffffff < _Size) {
                    // WARNING: Subroutine does not return
    std::_Xbad_alloc();
  }
  if ((_Size == 0) || (((byte)uVar3 & 6) == 6)) {
    *(undefined8 *)(param_1 + 0x68) = 0;
  }
  else {
    if (_Size < 0x1000) {
      _Dst = (char *)FUN_140e361a4(_Size);
    }
    else {
      if (_Size + 0x27 <= _Size) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(_Size + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (char *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)(_Dst + -8) = lVar1;
    }
    memcpy(_Dst,param_2,_Size);
    *(char **)(param_1 + 0x68) = _Dst + _Size;
    if ((uVar3 & 4) == 0) {
      std::basic_streambuf<>::setg(param_1,_Dst,_Dst,_Dst + _Size);
    }
    if ((uVar3 & 2) == 0) {
      pcVar4 = *(char **)(param_1 + 0x68);
      if ((uVar3 & 0x18) == 0) {
        pcVar4 = _Dst;
      }
      std::basic_streambuf<>::setp(param_1,_Dst,pcVar4,*(char **)(param_1 + 0x68));
      if ((uVar3 & 4) != 0) {
        std::basic_streambuf<>::setg(param_1,_Dst,_Dst,_Dst);
      }
    }
    uVar3 = uVar3 | 1;
  }
  *(uint *)(param_1 + 0x70) = uVar3;
  return param_1;
}

/* [VA: 0x14047de60 | MOBILeditForensic.exe.c:748563] */
basic_iostream<> *
FUN_14047de60(basic_iostream<> *param_1,undefined8 *param_2,uint param_3,int param_4)

{
  if (param_4 != 0) {
    *(undefined **)param_1 = &DAT_141ced398;
    *(undefined **)(param_1 + 0x10) = &DAT_141ced3a0;
    std::basic_ios<>::basic_ios<>((basic_ios<> *)(param_1 + 0x98));
  }
  std::basic_iostream<>::basic_iostream<>(param_1,(basic_streambuf<> *)(param_1 + 0x18));
  *(undefined ***)(param_1 + *(int *)(*(longlong *)param_1 + 4)) =
       std::basic_stringstream<>::vftable;
  *(int *)(param_1 + (longlong)*(int *)(*(longlong *)param_1 + 4) + -4) =
       *(int *)(*(longlong *)param_1 + 4) + -0x98;
  FUN_14047dcf0((basic_streambuf<> *)(param_1 + 0x18),param_2,param_3);
  return param_1;
}

/* [VA: 0x14047df80 | MOBILeditForensic.exe.c:748583] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_14047df80(longlong *param_1,undefined8 *param_2)

{
  undefined4 *puVar1;
  longlong lVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined1 auStack_c8 [32];
  longlong *local_a8;
  longlong *local_a0;
  undefined8 *local_98;
  undefined8 uStack_90;
  longlong *local_78;
  undefined4 local_70;
  undefined4 local_68 [2];
  longlong local_60;
  undefined1 local_58;
  undefined7 uStack_57;
  longlong lStack_50;
  longlong local_48;
  longlong lStack_40;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStack_c8;
  *param_1 = 0;
  param_1[1] = 0;
  local_78 = param_1;
  lVar2 = FUN_140e361a4(0x58);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *param_1 = lVar2;
  puVar5 = (undefined4 *)*param_2;
  puVar1 = (undefined4 *)param_2[1];
  local_a8 = param_1;
  while( true ) {
    if (puVar5 == puVar1) {
      return param_1;
    }
    local_70 = *puVar5;
    local_60 = *(longlong *)(puVar5 + 2);
    local_68[0] = local_70;
    FUN_140293c50((undefined8 *)&local_58,(undefined8 *)(puVar5 + 4));
    lVar2 = *param_1;
    local_a0 = (longlong *)0x0;
    plVar3 = (longlong *)FUN_140e361a4(0x58);
    *(undefined4 *)(plVar3 + 4) = local_70;
    *(undefined4 *)(plVar3 + 5) = local_68[0];
    plVar3[6] = local_60;
    plVar3[7] = CONCAT71(uStack_57,local_58);
    plVar3[8] = lStack_50;
    plVar3[9] = local_48;
    plVar3[10] = lStack_40;
    local_48 = 0;
    lStack_40 = 0xf;
    local_58 = 0;
    *plVar3 = lVar2;
    plVar3[1] = lVar2;
    plVar3[2] = lVar2;
    *(undefined2 *)(plVar3 + 3) = 0;
    local_98 = *(undefined8 **)(*param_1 + 8);
    uVar6 = 0;
    if (*(char *)((longlong)local_98 + 0x19) == '\0') {
      puVar4 = local_98;
      do {
        local_98 = puVar4;
        if (*(uint *)(plVar3 + 4) < *(uint *)(local_98 + 4)) {
          puVar4 = (undefined8 *)*local_98;
        }
        else {
          puVar4 = (undefined8 *)local_98[2];
        }
        uVar6 = (uint)(*(uint *)(plVar3 + 4) < *(uint *)(local_98 + 4));
      } while (*(char *)((longlong)puVar4 + 0x19) == '\0');
    }
    uStack_90 = CONCAT44(uStack_90._4_4_,uVar6);
    if (param_1[1] == 0x2e8ba2e8ba2e8ba) break;
    local_a0 = (longlong *)0x0;
    FUN_14043d070(param_1,(longlong *)&local_98,plVar3);
    FUN_1403ea910((longlong)local_68);
    puVar5 = puVar5 + 0xc;
  }
  local_a0 = plVar3;
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x14047e130 | MOBILeditForensic.exe.c:748677] */
longlong * FUN_14047e130(longlong *param_1,undefined8 *param_2)

{
  char cVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  uint uVar8;
  undefined8 *puVar9;
  undefined8 *local_58;
  undefined8 uStack_50;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar4 = FUN_140e361a4(0x58);
  *(longlong *)lVar4 = lVar4;
  *(longlong *)(lVar4 + 8) = lVar4;
  *(longlong *)(lVar4 + 0x10) = lVar4;
  *(undefined2 *)(lVar4 + 0x18) = 0x101;
  *param_1 = lVar4;
  puVar9 = (undefined8 *)*param_2;
  puVar2 = (undefined8 *)param_2[1];
  do {
    if (puVar9 == puVar2) {
      return param_1;
    }
    plVar7 = *(longlong **)*puVar9;
    cVar1 = *(char *)((longlong)plVar7 + 0x19);
    while (cVar1 == '\0') {
      lVar4 = *param_1;
      plVar5 = (longlong *)FUN_140e361a4(0x58);
      *(int *)(plVar5 + 4) = (int)plVar7[4];
      *(int *)(plVar5 + 5) = (int)plVar7[5];
      plVar5[6] = plVar7[6];
      FUN_140293c50(plVar5 + 7,plVar7 + 7);
      *plVar5 = lVar4;
      plVar5[1] = lVar4;
      plVar5[2] = lVar4;
      *(undefined2 *)(plVar5 + 3) = 0;
      local_58 = *(undefined8 **)(*param_1 + 8);
      uVar8 = 0;
      if (*(char *)((longlong)local_58 + 0x19) == '\0') {
        puVar6 = local_58;
        do {
          local_58 = puVar6;
          if (*(uint *)(plVar5 + 4) < *(uint *)(local_58 + 4)) {
            puVar6 = (undefined8 *)*local_58;
          }
          else {
            puVar6 = (undefined8 *)local_58[2];
          }
          uVar8 = (uint)(*(uint *)(plVar5 + 4) < *(uint *)(local_58 + 4));
        } while (*(char *)((longlong)puVar6 + 0x19) == '\0');
      }
      uStack_50 = CONCAT44(uStack_50._4_4_,uVar8);
      if (param_1[1] == 0x2e8ba2e8ba2e8ba) {
                    // WARNING: Subroutine does not return
        FUN_14010ca90();
      }
      FUN_14043d070(param_1,(longlong *)&local_58,plVar5);
      plVar5 = (longlong *)plVar7[2];
      if (*(char *)((longlong)plVar5 + 0x19) == '\0') {
        cVar1 = *(char *)(*plVar5 + 0x19);
        plVar7 = plVar5;
        plVar5 = (longlong *)*plVar5;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar5 + 0x19);
          plVar7 = plVar5;
          plVar5 = (longlong *)*plVar5;
        }
      }
      else {
        cVar1 = *(char *)(plVar7[1] + 0x19);
        plVar3 = (longlong *)plVar7[1];
        plVar5 = plVar7;
        while ((plVar7 = plVar3, cVar1 == '\0' && (plVar5 == (longlong *)plVar7[2]))) {
          cVar1 = *(char *)(plVar7[1] + 0x19);
          plVar3 = (longlong *)plVar7[1];
          plVar5 = plVar7;
        }
      }
      cVar1 = *(char *)((longlong)plVar7 + 0x19);
    }
    puVar9 = puVar9 + 2;
  } while( true );
}

/* [VA: 0x14047e350 | MOBILeditForensic.exe.c:748769] */
undefined8 * FUN_14047e350(undefined8 *param_1,longlong *param_2)

{
  basic_streambuf<> *pbVar1;
  
  *param_1 = param_2;
  pbVar1 = std::basic_ios<>::rdbuf
                     ((basic_ios<> *)((longlong)*(int *)(*param_2 + 4) + (longlong)param_2));
  if (pbVar1 != (basic_streambuf<> *)0x0) {
    (**(code **)(*(longlong *)pbVar1 + 8))(pbVar1);
  }
  return param_1;
}

/* [VA: 0x14047e390 | MOBILeditForensic.exe.c:748785] */
undefined8 * FUN_14047e390(undefined8 *param_1,longlong *param_2,bool param_3)

{
  bool bVar1;
  basic_streambuf<> *pbVar2;
  
  *param_1 = param_2;
  pbVar2 = std::basic_ios<>::rdbuf
                     ((basic_ios<> *)((longlong)*(int *)(*param_2 + 4) + (longlong)param_2));
  if (pbVar2 != (basic_streambuf<> *)0x0) {
    (**(code **)(*(longlong *)pbVar2 + 8))(pbVar2);
  }
  bVar1 = std::basic_istream<>::_Ipfx((basic_istream<> *)*param_1,param_3);
  *(bool *)(param_1 + 1) = bVar1;
  return param_1;
}

/* [VA: 0x14047e420 | MOBILeditForensic.exe.c:748804] */
bool FUN_14047e420(uint *param_1,uint *param_2)

{
  size_t _Size;
  int iVar1;
  uint *_Buf1;
  uint *_Buf2;
  uint uVar2;
  
  if (*param_1 == *param_2) {
    uVar2 = *param_1 & 0xf0000000;
    if (uVar2 < 0x50000001) {
      if (uVar2 == 0x50000000) {
LAB_14047e4d3:
        return *(longlong *)(param_1 + 2) == *(longlong *)(param_2 + 2);
      }
      if (uVar2 == 0) {
        return true;
      }
      if ((uVar2 + 0xf0000000 & 0xcfffffff) == 0) {
        return param_1[2] == param_2[2];
      }
    }
    else {
      if (uVar2 == 0x60000000) goto LAB_14047e4d3;
      if (uVar2 == 0x70000000) {
        return true;
      }
      if ((uVar2 + 0x80000000 & 0xefffffff) == 0) {
        _Size = *(size_t *)(param_1 + 8);
        if (_Size == *(size_t *)(param_2 + 8)) {
          if (_Size != 0) {
            _Buf2 = param_2 + 4;
            _Buf1 = param_1 + 4;
            if (0xf < *(ulonglong *)(param_2 + 10)) {
              _Buf2 = *(uint **)_Buf2;
            }
            if (0xf < *(ulonglong *)(param_1 + 10)) {
              _Buf1 = *(uint **)_Buf1;
            }
            iVar1 = memcmp(_Buf1,_Buf2,_Size);
            if (iVar1 != 0) {
              return false;
            }
          }
          return true;
        }
      }
      else if (uVar2 == 0xa0000000) goto LAB_14047e4d3;
    }
  }
  return false;
}

/* [VA: 0x14047e4f0 | MOBILeditForensic.exe.c:748860] */
longlong FUN_14047e4f0(longlong *param_1,longlong param_2)

{
  if (0xf < (ulonglong)param_1[3]) {
    return *param_1 + param_2;
  }
  return (longlong)param_1 + param_2;
}

/* [VA: 0x14047e550 | MOBILeditForensic.exe.c:748871] */
longlong * FUN_14047e550(longlong *param_1)

{
  FUN_140437e10(param_1);
  return param_1;
}

/* [VA: 0x14047e570 | MOBILeditForensic.exe.c:748880] */
longlong * FUN_14047e570(longlong *param_1,undefined1 param_2)

{
  ulonglong uVar1;
  longlong *plVar2;
  byte local_res10;
  
  uVar1 = param_1[2];
  if (uVar1 < (ulonglong)param_1[3]) {
    param_1[2] = uVar1 + 1;
    plVar2 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      plVar2 = (longlong *)*param_1;
    }
    *(undefined1 *)((longlong)plVar2 + uVar1) = param_2;
    *(undefined1 *)((longlong)plVar2 + uVar1 + 1) = 0;
    return param_1;
  }
  FUN_140305c00(param_1,1,(ulonglong)local_res10,param_2);
  return param_1;
}

/* [VA: 0x14047e610 | MOBILeditForensic.exe.c:748904] */
void FUN_14047e610(basic_streambuf<> *param_1,void *param_2,ulonglong param_3,uint param_4)

{
  longlong lVar1;
  char *_Dst;
  uint uVar2;
  char *pcVar3;
  
  uVar2 = param_4 & 0xffffffdf;
  if (0x7fffffff < param_3) {
                    // WARNING: Subroutine does not return
    std::_Xbad_alloc();
  }
  if ((param_3 == 0) || (((byte)uVar2 & 6) == 6)) {
    *(undefined8 *)(param_1 + 0x68) = 0;
  }
  else {
    if (param_3 < 0x1000) {
      _Dst = (char *)FUN_140e361a4(param_3);
    }
    else {
      if (param_3 + 0x27 <= param_3) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(param_3 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (char *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)(_Dst + -8) = lVar1;
    }
    memcpy(_Dst,param_2,param_3);
    *(char **)(param_1 + 0x68) = _Dst + param_3;
    if ((param_4 & 4) == 0) {
      std::basic_streambuf<>::setg(param_1,_Dst,_Dst,_Dst + param_3);
    }
    if ((param_4 & 2) == 0) {
      pcVar3 = *(char **)(param_1 + 0x68);
      if ((param_4 & 0x18) == 0) {
        pcVar3 = _Dst;
      }
      std::basic_streambuf<>::setp(param_1,_Dst,pcVar3,*(char **)(param_1 + 0x68));
      if ((param_4 & 4) != 0) {
        std::basic_streambuf<>::setg(param_1,_Dst,_Dst,_Dst);
      }
    }
    uVar2 = uVar2 | 1;
  }
  *(uint *)(param_1 + 0x70) = uVar2;
  return;
}

/* [VA: 0x14047e740 | MOBILeditForensic.exe.c:748960] */
void FUN_14047e740(basic_streambuf<> *param_1)

{
  char *pcVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  
  if (((byte)param_1[0x70] & 1) != 0) {
    pcVar1 = std::basic_streambuf<>::pptr(param_1);
    if (pcVar1 == (char *)0x0) {
      pcVar1 = std::basic_streambuf<>::egptr(param_1);
    }
    else {
      pcVar1 = std::basic_streambuf<>::epptr(param_1);
    }
    pcVar2 = std::basic_streambuf<>::eback(param_1);
    pcVar3 = std::basic_streambuf<>::eback(param_1);
    pcVar4 = pcVar3;
    if ((0xfff < (ulonglong)((longlong)pcVar1 - (longlong)pcVar2)) &&
       (pcVar4 = *(char **)(pcVar3 + -8), (char *)0x1f < pcVar3 + (-8 - (longlong)pcVar4))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pcVar4);
  }
  std::basic_streambuf<>::setg(param_1,(char *)0x0,(char *)0x0,(char *)0x0);
  std::basic_streambuf<>::setp(param_1,(char *)0x0,(char *)0x0);
  *(uint *)(param_1 + 0x70) = *(uint *)(param_1 + 0x70) & 0xfffffffe;
  *(undefined8 *)(param_1 + 0x68) = 0;
  return;
}

/* [VA: 0x14047e860 | MOBILeditForensic.exe.c:748995] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_14047e860(longlong *param_1,uint param_2,longlong param_3)

{
  char cVar1;
  int iVar2;
  longlong *plVar3;
  longlong *plVar4;
  uint uVar5;
  longlong *plVar6;
  bool bVar7;
  undefined1 auStack_88 [32];
  longlong *local_68;
  longlong *local_60;
  longlong local_50;
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_88;
  local_60 = (longlong *)*param_1;
  plVar6 = (longlong *)local_60[1];
  cVar1 = *(char *)((longlong)plVar6 + 0x19);
  local_68 = local_60;
  plVar4 = plVar6;
  while (cVar1 == '\0') {
    if (*(uint *)(plVar4 + 4) < param_2) {
      plVar3 = (longlong *)plVar4[2];
      plVar4 = local_68;
    }
    else {
      if ((*(char *)((longlong)local_60 + 0x19) != '\0') && (param_2 < *(uint *)(plVar4 + 4))) {
        local_60 = plVar4;
      }
      plVar3 = (longlong *)*plVar4;
    }
    local_68 = plVar4;
    plVar4 = plVar3;
    cVar1 = *(char *)((longlong)plVar3 + 0x19);
  }
  if (*(char *)((longlong)local_60 + 0x19) == '\0') {
    plVar6 = (longlong *)*local_60;
  }
  cVar1 = *(char *)((longlong)plVar6 + 0x19);
  while (cVar1 == '\0') {
    if (param_2 < *(uint *)(plVar6 + 4)) {
      plVar3 = (longlong *)*plVar6;
      local_60 = plVar6;
    }
    else {
      plVar3 = (longlong *)plVar6[2];
    }
    plVar6 = plVar3;
    cVar1 = *(char *)((longlong)plVar3 + 0x19);
  }
  if (local_68 != local_60) {
    local_50._0_4_ = (int)param_3;
    iVar2 = (int)local_50;
    local_50 = param_3;
    do {
      if (*(uint *)(local_68 + 5) != param_2) goto LAB_14047e970;
      uVar5 = *(uint *)(local_68 + 5) & 0xf0000000;
      if (uVar5 < 0x50000001) {
        if (uVar5 == 0x50000000) {
LAB_14047e965:
          bVar7 = local_68[6] == param_3;
        }
        else {
          if (uVar5 == 0) goto LAB_14047e9b0;
          plVar4 = (longlong *)(ulonglong)(uVar5 + 0xf0000000);
          if ((uVar5 + 0xf0000000 & 0xcfffffff) != 0) goto LAB_14047e970;
          bVar7 = (int)local_68[6] == iVar2;
        }
        plVar4 = (longlong *)CONCAT71((int7)((ulonglong)plVar4 >> 8),bVar7);
        if (bVar7 != false) {
LAB_14047e9b0:
          return CONCAT71((int7)((ulonglong)plVar4 >> 8),1);
        }
      }
      else {
        if (uVar5 == 0x60000000) goto LAB_14047e965;
        if (uVar5 == 0x70000000) goto LAB_14047e9b0;
        plVar4 = (longlong *)(ulonglong)(uVar5 + 0x80000000);
        if ((uVar5 + 0x80000000 & 0xefffffff) == 0) {
          if (local_68[9] == 0) goto LAB_14047e9b0;
        }
        else if (uVar5 == 0xa0000000) goto LAB_14047e965;
      }
LAB_14047e970:
      plVar4 = FUN_140437e10((longlong *)&local_68);
    } while (local_68 != local_60);
  }
  return (ulonglong)plVar4 & 0xffffffffffffff00;
}

/* [VA: 0x14047e9f0 | MOBILeditForensic.exe.c:749091] */
longlong * FUN_14047e9f0(longlong *param_1,longlong *param_2,uint *param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  
  puVar4 = (undefined8 *)*param_1;
  puVar1 = (undefined8 *)puVar4[1];
  puVar5 = puVar4;
  if (*(char *)((longlong)puVar1 + 0x19) == '\0') {
    puVar2 = puVar1;
    do {
      if (*(uint *)(puVar2 + 4) < *param_3) {
        puVar3 = (undefined8 *)puVar2[2];
      }
      else {
        if ((*(char *)((longlong)puVar4 + 0x19) != '\0') && (*param_3 < *(uint *)(puVar2 + 4))) {
          puVar4 = puVar2;
        }
        puVar3 = (undefined8 *)*puVar2;
        puVar5 = puVar2;
      }
      puVar2 = puVar3;
    } while (*(char *)((longlong)puVar3 + 0x19) == '\0');
  }
  if (*(char *)((longlong)puVar4 + 0x19) == '\0') {
    puVar1 = (undefined8 *)*puVar4;
  }
  if (*(char *)((longlong)puVar1 + 0x19) == '\0') {
    do {
      if (*param_3 < *(uint *)(puVar1 + 4)) {
        puVar2 = (undefined8 *)*puVar1;
        puVar4 = puVar1;
      }
      else {
        puVar2 = (undefined8 *)puVar1[2];
      }
      puVar1 = puVar2;
    } while (*(char *)((longlong)puVar2 + 0x19) == '\0');
  }
  *param_2 = (longlong)puVar5;
  param_2[1] = (longlong)puVar4;
  return param_2;
}

/* [VA: 0x14047ea80 | MOBILeditForensic.exe.c:749141] */
undefined8 FUN_14047ea80(undefined8 param_1,uint *param_2,longlong *param_3)

{
  size_t _Size;
  int iVar1;
  uint *_Buf1;
  void *_Dst;
  void *pvVar2;
  void *pvVar3;
  longlong lVar4;
  ulonglong _Size_00;
  undefined8 uVar5;
  
  if ((ulonglong)param_3[3] < 0x10) {
    lVar4 = param_3[2] + (longlong)param_3;
  }
  else {
    lVar4 = *param_3 + param_3[2];
    param_3 = (longlong *)*param_3;
  }
  _Dst = (void *)0x0;
  _Size_00 = lVar4 - (longlong)param_3;
  pvVar3 = _Dst;
  if (_Size_00 != 0) {
    if (0x7fffffffffffffff < _Size_00) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (_Size_00 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(_Size_00);
    }
    else {
      if (_Size_00 + 0x27 <= _Size_00) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar4 = FUN_140e361a4(_Size_00 + 0x27);
      if (lVar4 == 0) goto LAB_14047ebce;
      _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar4;
    }
    pvVar3 = (void *)((longlong)_Dst + _Size_00);
    memmove(_Dst,param_3,_Size_00);
  }
  if (((*param_2 & 0xf0000000) + 0x80000000 & 0xefffffff) == 0) {
    _Size = *(size_t *)(param_2 + 8);
    if (_Size == (longlong)pvVar3 - (longlong)_Dst) {
      if (_Size != 0) {
        _Buf1 = param_2 + 4;
        if (0xf < *(ulonglong *)(param_2 + 10)) {
          _Buf1 = *(uint **)_Buf1;
        }
        iVar1 = memcmp(_Buf1,_Dst,_Size);
        if (iVar1 != 0) {
          uVar5 = 0;
          goto LAB_14047eb7b;
        }
      }
      uVar5 = 1;
    }
    else {
      uVar5 = 0;
    }
  }
  else {
    uVar5 = 0;
  }
LAB_14047eb7b:
  if (_Dst != (void *)0x0) {
    pvVar2 = _Dst;
    if ((0xfff < (ulonglong)((longlong)pvVar3 - (longlong)_Dst)) &&
       (pvVar2 = *(void **)((longlong)_Dst + -8),
       0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)pvVar2)))) {
LAB_14047ebce:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  return uVar5;
}

/* [VA: 0x14047ebf0 | MOBILeditForensic.exe.c:749225] */
ulonglong FUN_14047ebf0(undefined8 param_1,uint *param_2,undefined8 *param_3)

{
  size_t _Size;
  uint uVar1;
  int iVar2;
  size_t sVar3;
  undefined4 extraout_var;
  uint *_Buf1;
  
  uVar1 = (*param_2 & 0xf0000000) + 0x80000000;
  sVar3 = (size_t)uVar1;
  if ((uVar1 & 0xefffffff) == 0) {
    _Size = *(size_t *)(param_2 + 8);
    sVar3 = param_3[1] - (longlong)*param_3;
    if (_Size == sVar3) {
      if (_Size != 0) {
        _Buf1 = param_2 + 4;
        if (0xf < *(ulonglong *)(param_2 + 10)) {
          _Buf1 = *(uint **)_Buf1;
        }
        iVar2 = memcmp(_Buf1,(void *)*param_3,_Size);
        sVar3 = CONCAT44(extraout_var,iVar2);
        if (iVar2 != 0) goto LAB_14047ec3e;
      }
      return CONCAT71((int7)(sVar3 >> 8),1);
    }
  }
LAB_14047ec3e:
  return sVar3 & 0xffffffffffffff00;
}

/* [VA: 0x14047ec50 | MOBILeditForensic.exe.c:749259] */
undefined8 * FUN_14047ec50(undefined8 *param_1,ulonglong param_2)

{
  undefined8 *puVar1;
  
  if (param_2 <= (ulonglong)param_1[2]) {
    param_1[2] = param_2;
    puVar1 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar1 = (undefined8 *)*param_1;
    }
    *(undefined1 *)((longlong)puVar1 + param_2) = 0;
    return param_1;
  }
                    // WARNING: Subroutine does not return
  FUN_140313790();
}

/* [VA: 0x14047ec80 | MOBILeditForensic.exe.c:749279] */
undefined8 * FUN_14047ec80(longlong *param_1,undefined8 *param_2,uint param_3,undefined8 *param_4)

{
  char cVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  
  puVar5 = (undefined8 *)((undefined8 *)*param_1)[1];
  cVar1 = *(char *)((longlong)puVar5 + 0x19);
  puVar3 = (undefined8 *)*param_1;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar5 + 4) < param_3) {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = puVar3;
    }
    else {
      puVar4 = (undefined8 *)*puVar5;
    }
    puVar3 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
  if ((*(char *)((longlong)puVar3 + 0x19) == '\0') && (*(uint *)(puVar3 + 4) <= param_3)) {
    puVar5 = FUN_14047f110(param_1,param_3);
    FUN_140293c50(param_2,puVar5);
    return param_2;
  }
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  uVar2 = param_4[1];
  *param_2 = *param_4;
  param_2[1] = uVar2;
  uVar2 = param_4[3];
  param_2[2] = param_4[2];
  param_2[3] = uVar2;
  param_4[2] = 0;
  param_4[3] = 0xf;
  *(undefined1 *)param_4 = 0;
  return param_2;
}

/* [VA: 0x14047ed10 | MOBILeditForensic.exe.c:749326] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_14047ed10(longlong *param_1,undefined8 *param_2,uint param_3,void *param_4)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  void *pvVar5;
  ulonglong uVar6;
  size_t sVar7;
  undefined1 auStack_78 [40];
  undefined8 *local_50;
  void *local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  ulonglong uStack_30;
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_78;
  local_48 = (void *)0x0;
  uStack_40 = 0;
  local_38 = 0;
  uStack_30 = 0;
  sVar7 = 0xffffffffffffffff;
  do {
    sVar7 = sVar7 + 1;
  } while (*(char *)((longlong)param_4 + sVar7) != '\0');
  local_50 = param_2;
  FUN_1400ff800(&local_48,param_4,sVar7);
  puVar4 = (undefined8 *)((undefined8 *)*param_1)[1];
  cVar1 = *(char *)((longlong)puVar4 + 0x19);
  puVar2 = (undefined8 *)*param_1;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar4 + 4) < param_3) {
      puVar3 = (undefined8 *)puVar4[2];
      puVar4 = puVar2;
    }
    else {
      puVar3 = (undefined8 *)*puVar4;
    }
    puVar2 = puVar4;
    puVar4 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x19);
  }
  if ((*(char *)((longlong)puVar2 + 0x19) == '\0') && (*(uint *)(puVar2 + 4) <= param_3)) {
    puVar4 = FUN_14047f110(param_1,param_3);
    FUN_140293c50(param_2,puVar4);
    uVar6 = uStack_30;
  }
  else {
    param_2[2] = 0;
    param_2[3] = 0;
    *param_2 = local_48;
    param_2[1] = uStack_40;
    param_2[2] = local_38;
    param_2[3] = uStack_30;
    uVar6 = 0xf;
    local_48 = (void *)((ulonglong)local_48 & 0xffffffffffffff00);
  }
  if (0xf < uVar6) {
    pvVar5 = local_48;
    if ((0xfff < uVar6 + 1) &&
       (pvVar5 = *(void **)((longlong)local_48 + -8),
       0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  return param_2;
}

/* [VA: 0x14047ee40 | MOBILeditForensic.exe.c:749402] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

short * FUN_14047ee40(longlong *param_1,short *param_2,uint param_3,undefined8 *param_4)

{
  char cVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  char ****ppppcVar6;
  char ****ppppcVar7;
  undefined1 auStack_78 [40];
  short *local_50;
  char ***local_48 [2];
  longlong local_38;
  ulonglong local_30;
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_78;
  puVar5 = (undefined8 *)((undefined8 *)*param_1)[1];
  cVar1 = *(char *)((longlong)puVar5 + 0x19);
  puVar3 = (undefined8 *)*param_1;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar5 + 4) < param_3) {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = puVar3;
    }
    else {
      puVar4 = (undefined8 *)*puVar5;
    }
    puVar3 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
  if ((*(char *)((longlong)puVar3 + 0x19) == '\0') && (*(uint *)(puVar3 + 4) <= param_3)) {
    local_50 = param_2;
    puVar5 = FUN_14047f110(param_1,param_3);
    FUN_140293c50(local_48,puVar5);
    ppppcVar7 = local_48;
    if (0xf < local_30) {
      ppppcVar7 = (char ****)local_48[0];
    }
    ppppcVar7 = (char ****)((longlong)ppppcVar7 + local_38);
    ppppcVar6 = local_48;
    if (0xf < local_30) {
      ppppcVar6 = (char ****)local_48[0];
    }
    param_2[0] = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    param_2[4] = 0;
    param_2[5] = 0;
    param_2[6] = 0;
    param_2[7] = 0;
    param_2[8] = 0;
    param_2[9] = 0;
    param_2[10] = 0;
    param_2[0xb] = 0;
    param_2[0xc] = 0;
    param_2[0xd] = 0;
    param_2[0xe] = 0;
    param_2[0xf] = 0;
    if (ppppcVar6 == ppppcVar7) {
      param_2[8] = 0;
      param_2[9] = 0;
      param_2[10] = 0;
      param_2[0xb] = 0;
      param_2[0xc] = 7;
      param_2[0xd] = 0;
      param_2[0xe] = 0;
      param_2[0xf] = 0;
      *param_2 = 0;
    }
    else {
      FUN_14030dcb0(param_2,(char *)ppppcVar6,ppppcVar7,(longlong)ppppcVar7 - (longlong)ppppcVar6);
    }
    if (0xf < local_30) {
      ppppcVar7 = (char ****)local_48[0];
      if ((0xfff < local_30 + 1) &&
         (ppppcVar7 = (char ****)local_48[0][-1],
         (char *)0x1f < (char *)((longlong)local_48[0] + (-8 - (longlong)ppppcVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppcVar7);
    }
  }
  else {
    param_2[0] = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    param_2[4] = 0;
    param_2[5] = 0;
    param_2[6] = 0;
    param_2[7] = 0;
    param_2[8] = 0;
    param_2[9] = 0;
    param_2[10] = 0;
    param_2[0xb] = 0;
    param_2[0xc] = 0;
    param_2[0xd] = 0;
    param_2[0xe] = 0;
    param_2[0xf] = 0;
    uVar2 = param_4[1];
    *(undefined8 *)param_2 = *param_4;
    *(undefined8 *)(param_2 + 4) = uVar2;
    uVar2 = param_4[3];
    *(undefined8 *)(param_2 + 8) = param_4[2];
    *(undefined8 *)(param_2 + 0xc) = uVar2;
    param_4[2] = 0;
    param_4[3] = 7;
    *(undefined2 *)param_4 = 0;
  }
  return param_2;
}

/* [VA: 0x14047efb0 | MOBILeditForensic.exe.c:749523] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong * FUN_14047efb0(longlong *param_1,ulonglong *param_2,uint param_3,ulonglong *param_4)

{
  char cVar1;
  void *_Dst;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 ****ppppuVar8;
  undefined1 auStack_88 [40];
  ulonglong *local_60;
  undefined8 ***local_58 [2];
  ulonglong local_48;
  ulonglong local_40;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStack_88;
  puVar7 = (undefined8 *)((undefined8 *)*param_1)[1];
  cVar1 = *(char *)((longlong)puVar7 + 0x19);
  puVar5 = (undefined8 *)*param_1;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar7 + 4) < param_3) {
      puVar6 = (undefined8 *)puVar7[2];
      puVar7 = puVar5;
    }
    else {
      puVar6 = (undefined8 *)*puVar7;
    }
    puVar5 = puVar7;
    puVar7 = puVar6;
    cVar1 = *(char *)((longlong)puVar6 + 0x19);
  }
  if ((*(char *)((longlong)puVar5 + 0x19) == '\0') && (*(uint *)(puVar5 + 4) <= param_3)) {
    local_60 = param_2;
    puVar7 = FUN_14047f110(param_1,param_3);
    FUN_140293c50(local_58,puVar7);
    ppppuVar8 = local_58;
    if (0xf < local_40) {
      ppppuVar8 = (undefined8 ****)local_58[0];
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    if (local_48 != 0) {
      FUN_1400f32c0(param_2,local_48);
      _Dst = (void *)*param_2;
      memmove(_Dst,ppppuVar8,local_48);
      param_2[1] = local_48 + (longlong)_Dst;
    }
    if (0xf < local_40) {
      ppppuVar8 = (undefined8 ****)local_58[0];
      if ((0xfff < local_40 + 1) &&
         (ppppuVar8 = (undefined8 ****)local_58[0][-1],
         0x1f < (ulonglong)((longlong)local_58[0] + (-8 - (longlong)ppppuVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar8);
    }
  }
  else {
    uVar2 = param_4[2];
    param_4[2] = 0;
    uVar3 = param_4[1];
    param_4[1] = 0;
    uVar4 = *param_4;
    *param_4 = 0;
    *param_2 = uVar4;
    param_2[1] = uVar3;
    param_2[2] = uVar2;
  }
  return param_2;
}

/* [VA: 0x14047f110 | MOBILeditForensic.exe.c:749604] */
undefined8 * FUN_14047f110(longlong *param_1,uint param_2)

{
  char cVar1;
  char cVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  
  if (((param_2 & 0xf0000000) + 0x80000000 & 0xefffffff) != 0) {
    return &DAT_1434e8b60;
  }
  puVar3 = (undefined8 *)*param_1;
  puVar6 = (undefined8 *)puVar3[1];
  cVar1 = *(char *)((longlong)puVar6 + 0x19);
  puVar4 = puVar3;
  puVar7 = puVar6;
  cVar2 = cVar1;
  while (cVar2 == '\0') {
    if (*(uint *)(puVar7 + 4) < param_2) {
      puVar5 = (undefined8 *)puVar7[2];
      puVar7 = puVar4;
    }
    else {
      puVar5 = (undefined8 *)*puVar7;
    }
    puVar4 = puVar7;
    puVar7 = puVar5;
    cVar2 = *(char *)((longlong)puVar5 + 0x19);
  }
  if ((*(char *)((longlong)puVar4 + 0x19) == '\0') &&
     (puVar7 = puVar3, *(uint *)(puVar4 + 4) <= param_2)) {
    while (cVar1 == '\0') {
      if (*(uint *)(puVar6 + 4) < param_2) {
        puVar4 = (undefined8 *)puVar6[2];
        puVar6 = puVar7;
      }
      else {
        puVar4 = (undefined8 *)*puVar6;
      }
      puVar7 = puVar6;
      puVar6 = puVar4;
      cVar1 = *(char *)((longlong)puVar4 + 0x19);
    }
    if ((*(char *)((longlong)puVar7 + 0x19) != '\0') || (param_2 < *(uint *)(puVar7 + 4))) {
      puVar7 = puVar3;
    }
    return puVar7 + 7;
  }
  return &DAT_1434e8b60;
}

/* [VA: 0x14047f1c0 | MOBILeditForensic.exe.c:749660] */
void FUN_14047f1c0(longlong *param_1,undefined8 *param_2)

{
  char cVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  uint uVar7;
  undefined8 *local_38;
  undefined8 uStack_30;
  
  plVar6 = *(longlong **)*param_2;
  cVar1 = *(char *)((longlong)plVar6 + 0x19);
  while( true ) {
    if (cVar1 != '\0') {
      return;
    }
    lVar2 = *param_1;
    plVar4 = (longlong *)FUN_140e361a4(0x58);
    *(int *)(plVar4 + 4) = (int)plVar6[4];
    *(int *)(plVar4 + 5) = (int)plVar6[5];
    plVar4[6] = plVar6[6];
    FUN_140293c50(plVar4 + 7,plVar6 + 7);
    *plVar4 = lVar2;
    plVar4[1] = lVar2;
    plVar4[2] = lVar2;
    *(undefined2 *)(plVar4 + 3) = 0;
    local_38 = *(undefined8 **)(*param_1 + 8);
    uVar7 = 0;
    if (*(char *)((longlong)local_38 + 0x19) == '\0') {
      puVar5 = local_38;
      do {
        local_38 = puVar5;
        if (*(uint *)(plVar4 + 4) < *(uint *)(local_38 + 4)) {
          puVar5 = (undefined8 *)*local_38;
        }
        else {
          puVar5 = (undefined8 *)local_38[2];
        }
        uVar7 = (uint)(*(uint *)(plVar4 + 4) < *(uint *)(local_38 + 4));
      } while (*(char *)((longlong)puVar5 + 0x19) == '\0');
    }
    uStack_30 = CONCAT44(uStack_30._4_4_,uVar7);
    if (param_1[1] == 0x2e8ba2e8ba2e8ba) break;
    FUN_14043d070(param_1,(longlong *)&local_38,plVar4);
    plVar4 = (longlong *)plVar6[2];
    if (*(char *)((longlong)plVar4 + 0x19) == '\0') {
      cVar1 = *(char *)(*plVar4 + 0x19);
      plVar6 = plVar4;
      plVar4 = (longlong *)*plVar4;
      while (cVar1 == '\0') {
        cVar1 = *(char *)(*plVar4 + 0x19);
        plVar6 = plVar4;
        plVar4 = (longlong *)*plVar4;
      }
    }
    else {
      cVar1 = *(char *)(plVar6[1] + 0x19);
      plVar3 = (longlong *)plVar6[1];
      plVar4 = plVar6;
      while ((plVar6 = plVar3, cVar1 == '\0' && (plVar4 == (longlong *)plVar6[2]))) {
        cVar1 = *(char *)(plVar6[1] + 0x19);
        plVar3 = (longlong *)plVar6[1];
        plVar4 = plVar6;
      }
    }
    cVar1 = *(char *)((longlong)plVar6 + 0x19);
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x14047f340 | MOBILeditForensic.exe.c:749736] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

void FUN_14047f340(longlong *param_1,uint param_2,undefined8 *param_3)

{
  undefined1 auStack_a8 [32];
  undefined8 local_88;
  uint local_80;
  undefined8 local_78;
  undefined1 local_70 [8];
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  uint local_50 [2];
  uint local_48 [2];
  undefined8 local_40;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_a8;
  if (((param_2 & 0xf0000000) + 0x80000000 & 0xefffffff) == 0) {
    local_78 = 0;
    local_80 = param_2;
    FUN_140293c50((undefined8 *)local_70,param_3);
    local_48[0] = local_80;
    local_40 = local_78;
    uStack_30 = uStack_68;
    local_28 = local_60;
    uStack_20 = uStack_58;
    local_60 = 0;
    uStack_58 = 0xf;
    local_70[0] = 0;
    local_50[0] = param_2;
    FUN_14047da50(param_1,&local_88,local_50);
    FUN_1403ea910((longlong)local_48);
  }
  return;
}

/* [VA: 0x14047f420 | MOBILeditForensic.exe.c:749779] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

void FUN_14047f420(longlong *param_1,uint param_2,uint param_3)

{
  uint uVar1;
  undefined1 auStack_a8 [32];
  undefined8 local_88;
  uint local_80;
  ulonglong local_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  uint local_50 [2];
  uint local_48 [2];
  ulonglong local_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_a8;
  uVar1 = param_2 & 0xf0000000;
  local_80 = param_2;
  local_50[0] = param_2;
  local_48[0] = param_2;
  if (uVar1 < 0x40000001) {
    if ((uVar1 + 0xf0000000 & 0xcfffffff) == 0) {
      local_78 = (ulonglong)param_3;
      uStack_68 = 0;
      local_40 = local_78;
      local_38 = 0;
      uStack_30 = 0;
      local_28 = 0;
      uStack_20 = 0xf;
      local_60 = 0;
      uStack_58 = 0xf;
      local_70 = 0;
      FUN_14047da50(param_1,&local_88,local_50);
      FUN_1403ea910((longlong)local_48);
    }
  }
  else if (((((uVar1 + 0xb0000000 & 0xafffffff) == 0) && (uVar1 != 0x90000000)) &&
           (local_78 = (ulonglong)param_3, (uVar1 + 0xb0000000 & 0xafffffff) == 0)) &&
          (uVar1 != 0x90000000)) {
    uStack_68 = 0;
    local_38 = 0;
    uStack_30 = 0;
    local_28 = 0;
    uStack_20 = 0xf;
    local_60 = 0;
    uStack_58 = 0xf;
    local_70 = 0;
    local_40 = local_78;
    FUN_14047da50(param_1,&local_88,local_50);
    FUN_1403ea910((longlong)local_48);
  }
  return;
}

/* [VA: 0x14047f570 | MOBILeditForensic.exe.c:749843] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

void FUN_14047f570(longlong *param_1,uint param_2,undefined8 param_3)

{
  uint uVar1;
  undefined1 auStack_a8 [32];
  undefined8 local_88;
  uint local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  uint local_50 [2];
  uint local_48 [2];
  undefined8 local_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_a8;
  uVar1 = param_2 & 0xf0000000;
  if (uVar1 < 0x40000001) {
    if ((uVar1 + 0xf0000000 & 0xcfffffff) == 0) {
      FUN_14047f420(param_1,param_2,(uint)param_3);
      return;
    }
  }
  else if (((uVar1 + 0xb0000000 & 0xafffffff) == 0) && (uVar1 != 0x90000000)) {
    uStack_68 = 0;
    local_38 = 0;
    uStack_30 = 0;
    local_28 = 0;
    uStack_20 = 0xf;
    local_60 = 0;
    uStack_58 = 0xf;
    local_70 = 0;
    local_80 = param_2;
    local_78 = param_3;
    local_50[0] = param_2;
    local_48[0] = param_2;
    local_40 = param_3;
    FUN_14047da50(param_1,&local_88,local_50);
    FUN_1403ea910((longlong)local_48);
  }
  return;
}

/* [VA: 0x14047f660 | MOBILeditForensic.exe.c:749896] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

void FUN_14047f660(longlong *param_1,uint param_2,byte param_3)

{
  undefined1 auStack_a8 [32];
  undefined8 local_88;
  uint local_80;
  byte local_78;
  undefined4 uStack_77;
  undefined2 uStack_73;
  undefined1 uStack_71;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  uint local_50 [2];
  uint local_48 [2];
  ulonglong local_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_a8;
  if (((param_2 & 0xf0000000) == 0x70000000) && (param_3 != 0)) {
    uStack_77 = 0;
    uStack_73 = 0;
    uStack_71 = 0;
    uStack_68 = 0;
    local_40 = (ulonglong)param_3;
    local_38 = 0;
    uStack_30 = 0;
    local_28 = 0;
    uStack_20 = 0xf;
    local_60 = 0;
    uStack_58 = 0xf;
    local_70 = 0;
    local_80 = param_2;
    local_78 = param_3;
    local_50[0] = param_2;
    local_48[0] = param_2;
    FUN_14047da50(param_1,&local_88,local_50);
    FUN_1403ea910((longlong)local_48);
  }
  return;
}

/* [VA: 0x14047f720 | MOBILeditForensic.exe.c:749947] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

void FUN_14047f720(longlong *param_1,undefined8 *param_2,int param_3)

{
  undefined8 ***pppuVar1;
  longlong lVar2;
  ulonglong uVar3;
  undefined8 ***pppuVar4;
  undefined8 ***pppuVar5;
  int iVar6;
  undefined8 ****ppppuVar7;
  uint uVar8;
  undefined8 uVar9;
  undefined1 auStack_1d8 [32];
  undefined4 local_1b8;
  int iStack_1ac;
  undefined *local_1a8 [3];
  basic_streambuf<> local_190 [8];
  basic_iostream<> local_188 [120];
  basic_ios<> local_110 [104];
  undefined8 ***local_a8;
  undefined8 uStack_a0;
  longlong local_98;
  ulonglong local_90;
  undefined8 ***local_88;
  undefined8 uStack_80;
  longlong local_78;
  ulonglong local_70;
  undefined8 ***local_68;
  undefined8 uStack_60;
  longlong local_58;
  ulonglong local_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_1d8;
  local_1b8 = 0;
  local_1a8[0] = &DAT_141ced398;
  local_1a8[2] = &DAT_141ced3a0;
  std::basic_ios<>::basic_ios<>(local_110);
  local_1b8 = 1;
  std::basic_iostream<>::basic_iostream<>((basic_iostream<> *)local_1a8,local_190);
  *(undefined ***)((longlong)local_1a8 + (longlong)*(int *)(local_1a8[0] + 4)) =
       std::basic_stringstream<>::vftable;
  *(int *)((longlong)&iStack_1ac + (longlong)*(int *)(local_1a8[0] + 4)) =
       *(int *)(local_1a8[0] + 4) + -0x98;
  uVar9 = 0;
  FUN_14047dcf0(local_190,param_2,3);
  uStack_60 = 0;
  local_58 = 0;
  local_50 = 0xf;
  local_68 = (undefined8 ****)0x0;
  uStack_80 = 0;
  local_78 = 0;
  local_70 = 0xf;
  local_88 = (undefined8 ****)0x0;
  uStack_a0 = 0;
  local_98 = 0;
  local_90 = 0xf;
  local_a8 = (undefined8 ****)0x0;
  uVar9 = CONCAT71((int7)((ulonglong)uVar9 >> 8),0x2f);
  FUN_1404170c0((basic_istream<> *)local_1a8,(longlong *)&local_68,(uint)uVar9);
  uVar9 = CONCAT71((int7)((ulonglong)uVar9 >> 8),0x2f);
  FUN_1404170c0((basic_istream<> *)local_1a8,(longlong *)&local_88,(uint)uVar9);
  FUN_1404170c0((basic_istream<> *)local_1a8,(longlong *)&local_a8,
                (uint)CONCAT71((int7)((ulonglong)uVar9 >> 8),0x2f));
  uVar3 = local_50;
  lVar2 = local_58;
  pppuVar5 = local_68;
  ppppuVar7 = &local_68;
  if (0xf < local_50) {
    ppppuVar7 = (undefined8 ****)local_68;
  }
  if ((local_58 == 3) && (iVar6 = memcmp(ppppuVar7,&DAT_141cf5320,3), iVar6 == 0)) {
LAB_14047f8f3:
    uVar8 = 0x20;
LAB_14047f930:
    FUN_14047f420(param_1,0x10000002,uVar8);
  }
  else {
    ppppuVar7 = &local_68;
    if (0xf < uVar3) {
      ppppuVar7 = (undefined8 ****)pppuVar5;
    }
    if ((lVar2 == 7) && (iVar6 = memcmp(ppppuVar7,"AES_128",7), iVar6 == 0)) goto LAB_14047f8f3;
    ppppuVar7 = &local_68;
    if (0xf < uVar3) {
      ppppuVar7 = (undefined8 ****)pppuVar5;
    }
    if ((lVar2 == 7) && (iVar6 = memcmp(ppppuVar7,"AES_256",7), iVar6 == 0)) goto LAB_14047f8f3;
    ppppuVar7 = &local_68;
    if (0xf < uVar3) {
      ppppuVar7 = (undefined8 ****)pppuVar5;
    }
    if ((lVar2 == 3) && (iVar6 = memcmp(ppppuVar7,&DAT_141cf5338,3), iVar6 == 0)) {
      uVar8 = 1;
      goto LAB_14047f930;
    }
  }
  uVar3 = local_70;
  lVar2 = local_78;
  pppuVar4 = local_88;
  ppppuVar7 = &local_88;
  if (0xf < local_70) {
    ppppuVar7 = (undefined8 ****)local_88;
  }
  if ((local_78 == 3) && (iVar6 = memcmp(ppppuVar7,&DAT_141cf533c,3), iVar6 == 0)) {
    uVar8 = 1;
LAB_14047fa26:
    FUN_14047f420(param_1,0x20000004,uVar8);
  }
  else {
    ppppuVar7 = &local_88;
    if (0xf < uVar3) {
      ppppuVar7 = (undefined8 ****)pppuVar4;
    }
    if ((lVar2 == 3) && (iVar6 = memcmp(ppppuVar7,&DAT_141cf5340,3), iVar6 == 0)) {
      uVar8 = 2;
      goto LAB_14047fa26;
    }
    ppppuVar7 = &local_88;
    if (0xf < uVar3) {
      ppppuVar7 = (undefined8 ****)pppuVar4;
    }
    if ((lVar2 == 3) && (iVar6 = memcmp(ppppuVar7,&DAT_141cf5344,3), iVar6 == 0)) {
      uVar8 = 3;
      goto LAB_14047fa26;
    }
    ppppuVar7 = &local_88;
    if (0xf < uVar3) {
      ppppuVar7 = (undefined8 ****)pppuVar4;
    }
    if ((lVar2 == 3) && (iVar6 = memcmp(ppppuVar7,&DAT_141cf5348,3), iVar6 == 0)) {
      uVar8 = 0x20;
      goto LAB_14047fa26;
    }
  }
  uVar3 = local_90;
  lVar2 = local_98;
  pppuVar1 = local_a8;
  ppppuVar7 = &local_a8;
  if (0xf < local_90) {
    ppppuVar7 = (undefined8 ****)local_a8;
  }
  if ((local_98 == 9) && (iVar6 = memcmp(ppppuVar7,"NoPadding",9), iVar6 == 0)) {
    uVar8 = 1;
  }
  else {
    ppppuVar7 = &local_a8;
    if (0xf < uVar3) {
      ppppuVar7 = (undefined8 ****)pppuVar1;
    }
    if ((lVar2 != 0xb) || (iVar6 = memcmp(ppppuVar7,"OAEPPadding",0xb), iVar6 != 0)) {
      ppppuVar7 = &local_a8;
      if (0xf < uVar3) {
        ppppuVar7 = (undefined8 ****)pppuVar1;
      }
      if ((lVar2 != 0x1b) ||
         (iVar6 = memcmp(ppppuVar7,"OAEPwithSHA-1andMGF1Padding",0x1b), iVar6 != 0)) {
        ppppuVar7 = &local_a8;
        if (0xf < uVar3) {
          ppppuVar7 = (undefined8 ****)pppuVar1;
        }
        if ((lVar2 != 0x1d) ||
           (iVar6 = memcmp(ppppuVar7,"OAEPwithSHA-256andMGF1Padding",0x1d), iVar6 != 0)) {
          ppppuVar7 = &local_a8;
          if (0xf < uVar3) {
            ppppuVar7 = (undefined8 ****)pppuVar1;
          }
          if ((lVar2 != 0x1d) ||
             (iVar6 = memcmp(ppppuVar7,"OAEPwithSHA-224andMGF1Padding",0x1d), iVar6 != 0)) {
            ppppuVar7 = &local_a8;
            if (0xf < uVar3) {
              ppppuVar7 = (undefined8 ****)pppuVar1;
            }
            if ((lVar2 != 0x1d) ||
               (iVar6 = memcmp(ppppuVar7,"OAEPwithSHA-384andMGF1Padding",0x1d), iVar6 != 0)) {
              ppppuVar7 = &local_a8;
              if (0xf < uVar3) {
                ppppuVar7 = (undefined8 ****)pppuVar1;
              }
              if ((lVar2 != 0x1d) ||
                 (iVar6 = memcmp(ppppuVar7,"OAEPwithSHA-512andMGF1Padding",0x1d), iVar6 != 0)) {
                ppppuVar7 = &local_a8;
                if (0xf < uVar3) {
                  ppppuVar7 = (undefined8 ****)pppuVar1;
                }
                if ((lVar2 == 0xc) && (iVar6 = memcmp(ppppuVar7,"PKCS1Padding",0xc), iVar6 == 0)) {
                  if ((param_3 == 0) || (param_3 == 1)) {
                    uVar8 = 4;
                  }
                  else {
                    if ((param_3 != 2) && (param_3 != 3)) goto LAB_14047fc82;
                    uVar8 = 5;
                  }
                }
                else {
                  ppppuVar7 = &local_a8;
                  if (0xf < uVar3) {
                    ppppuVar7 = (undefined8 ****)pppuVar1;
                  }
                  if ((lVar2 != 0xc) || (iVar6 = memcmp(ppppuVar7,"PKCS5Padding",0xc), iVar6 != 0))
                  {
                    ppppuVar7 = &local_a8;
                    if (0xf < uVar3) {
                      ppppuVar7 = (undefined8 ****)pppuVar1;
                    }
                    if ((lVar2 != 0xc) || (iVar6 = memcmp(ppppuVar7,"PKCS7Padding",0xc), iVar6 != 0)
                       ) goto LAB_14047fc82;
                  }
                  uVar8 = 0x40;
                }
                goto LAB_14047fc74;
              }
            }
          }
        }
      }
    }
    uVar8 = 2;
  }
LAB_14047fc74:
  FUN_14047f420(param_1,0x20000006,uVar8);
LAB_14047fc82:
  if (0xf < uVar3) {
    ppppuVar7 = (undefined8 ****)pppuVar1;
    if ((0xfff < uVar3 + 1) &&
       (ppppuVar7 = (undefined8 ****)pppuVar1[-1],
       0x1f < (ulonglong)((longlong)pppuVar1 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar7);
  }
  if (0xf < local_70) {
    ppppuVar7 = (undefined8 ****)pppuVar4;
    if ((0xfff < local_70 + 1) &&
       (ppppuVar7 = (undefined8 ****)pppuVar4[-1],
       0x1f < (ulonglong)((longlong)pppuVar4 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar7);
  }
  if (0xf < local_50) {
    ppppuVar7 = (undefined8 ****)pppuVar5;
    if ((0xfff < local_50 + 1) &&
       (ppppuVar7 = (undefined8 ****)pppuVar5[-1],
       0x1f < (ulonglong)((longlong)pppuVar5 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar7);
  }
  *(undefined ***)((longlong)local_1a8 + (longlong)*(int *)(local_1a8[0] + 4)) =
       std::basic_stringstream<>::vftable;
  *(int *)((longlong)&iStack_1ac + (longlong)*(int *)(local_1a8[0] + 4)) =
       *(int *)(local_1a8[0] + 4) + -0x98;
  FUN_140313f90(local_190);
  std::basic_iostream<>::~basic_iostream<>(local_188);
  std::basic_ios<>::~basic_ios<>(local_110);
  return;
}

/* [VA: 0x14047fe10 | MOBILeditForensic.exe.c:750213] */
undefined8 *
FUN_14047fe10(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined2 *param_4)

{
  longlong lVar1;
  
  *param_1 = param_2;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x20);
  param_1[1] = lVar1;
  *(undefined2 *)(lVar1 + 0x1a) = *param_4;
  *(undefined8 *)param_1[1] = param_3;
  *(undefined8 *)(param_1[1] + 8) = param_3;
  *(undefined8 *)(param_1[1] + 0x10) = param_3;
  *(undefined1 *)(param_1[1] + 0x18) = 0;
  *(undefined1 *)(param_1[1] + 0x19) = 0;
  return param_1;
}

/* [VA: 0x14047fea0 | MOBILeditForensic.exe.c:750234] */
undefined8 * FUN_14047fea0(undefined8 *param_1,void *param_2,longlong param_3)

{
  longlong lVar1;
  ulonglong _Size;
  void *_Dst;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  _Size = param_3 - (longlong)param_2;
  if (_Size != 0) {
    if (0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (_Size < 0x1000) {
      _Dst = (void *)FUN_140e361a4(_Size);
    }
    else {
      if (_Size + 0x27 <= _Size) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(_Size + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + _Size;
    memmove(_Dst,param_2,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return param_1;
}

/* [VA: 0x14047ffb0 | MOBILeditForensic.exe.c:750277] */
void FUN_14047ffb0(void)

{
  longlong lVar1;
  
  lVar1 = FUN_140e361a4(0x20);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  return;
}

/* [VA: 0x140480000 | MOBILeditForensic.exe.c:750292] */
void FUN_140480000(undefined8 *param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  longlong lVar1;
  size_t _Size;
  void *_Dst;
  
  if (param_2 != 0) {
    if (0x7fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (param_2 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(param_2);
    }
    else {
      if (param_2 + 0x27 <= param_2) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(param_2 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + param_2;
    _Size = *param_4 - (longlong)*param_3;
    memmove(_Dst,(void *)*param_3,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return;
}

/* [VA: 0x1404800e0 | MOBILeditForensic.exe.c:750332] */
longlong * FUN_1404800e0(longlong *param_1,longlong *param_2,char *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *local_38;
  undefined8 local_30;
  longlong local_28;
  longlong *local_18;
  longlong lStack_10;
  
  plVar2 = FUN_1404802e0(param_1,(longlong *)&local_38,param_2,param_3);
  local_18 = (longlong *)*plVar2;
  lStack_10 = plVar2[1];
  local_28 = plVar2[2];
  if ((char)local_28 != '\0') {
    return local_18;
  }
  if (param_1[1] != 0x7ffffffffffffff) {
    lVar1 = *param_1;
    local_30 = 0;
    local_38 = param_1;
    plVar2 = (longlong *)FUN_140e361a4(0x20);
    *(undefined2 *)((longlong)plVar2 + 0x1a) = *(undefined2 *)param_3;
    *plVar2 = lVar1;
    plVar2[1] = lVar1;
    plVar2[2] = lVar1;
    *(undefined2 *)(plVar2 + 3) = 0;
    plVar2 = FUN_140480f40(param_1,(longlong *)&local_18,plVar2);
    return plVar2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x1404801b0 | MOBILeditForensic.exe.c:750369] */
void FUN_1404801b0(longlong *param_1,undefined8 param_2)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  cVar1 = *(char *)((longlong)*(longlong **)(*param_1 + 8) + 0x19);
  plVar3 = *(longlong **)(*param_1 + 8);
  while (cVar1 == '\0') {
    FUN_140480230(param_1,param_2,(longlong *)plVar3[2]);
    plVar2 = (longlong *)*plVar3;
    thunk_FUN_140e3676c(plVar3);
    plVar3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}

/* [VA: 0x140480230 | MOBILeditForensic.exe.c:750391] */
void FUN_140480230(undefined8 param_1,undefined8 param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_3 + 0x19);
  while (cVar1 == '\0') {
    FUN_140480230(param_1,param_2,(longlong *)param_3[2]);
    plVar2 = (longlong *)*param_3;
    thunk_FUN_140e3676c(param_3);
    param_3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  return;
}

/* [VA: 0x1404802e0 | MOBILeditForensic.exe.c:750410] */
longlong * FUN_1404802e0(longlong *param_1,longlong *param_2,longlong *param_3,char *param_4)

{
  char cVar1;
  bool bVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  undefined8 *puVar9;
  char cVar10;
  uint uStack_20;
  undefined4 uStack_1c;
  
  plVar5 = (longlong *)*param_1;
  if (*(char *)((longlong)param_3 + 0x19) == '\0') {
    cVar10 = *param_4;
    cVar1 = *(char *)((longlong)param_3 + 0x1a);
    if (param_3 == (longlong *)*plVar5) {
      if (cVar10 < cVar1) {
        *param_2 = (longlong)param_3;
        *(undefined4 *)(param_2 + 1) = 1;
        *(undefined1 *)(param_2 + 2) = 0;
        return param_2;
      }
      goto LAB_1404804c4;
    }
    if (cVar10 < cVar1) {
      plVar5 = (longlong *)*param_3;
      if (*(char *)((longlong)plVar5 + 0x19) == '\0') {
        cVar10 = *(char *)(plVar5[2] + 0x19);
        plVar8 = (longlong *)plVar5[2];
        while (cVar10 == '\0') {
          cVar10 = *(char *)(plVar8[2] + 0x19);
          plVar5 = plVar8;
          plVar8 = (longlong *)plVar8[2];
        }
      }
      else {
        cVar10 = *(char *)(param_3[1] + 0x19);
        plVar6 = (longlong *)param_3[1];
        plVar8 = param_3;
        while ((plVar5 = plVar6, cVar10 == '\0' && (plVar8 == (longlong *)*plVar5))) {
          cVar10 = *(char *)(plVar5[1] + 0x19);
          plVar6 = (longlong *)plVar5[1];
          plVar8 = plVar5;
        }
        if (*(char *)((longlong)plVar8 + 0x19) != '\0') {
          plVar5 = plVar8;
        }
      }
      cVar10 = *param_4;
      if (*(char *)((longlong)plVar5 + 0x1a) < cVar10) {
        cVar10 = *(char *)(plVar5[2] + 0x19);
        *(undefined1 *)(param_2 + 2) = 0;
        if (cVar10 == '\0') {
          *param_2 = (longlong)param_3;
          *(undefined4 *)(param_2 + 1) = 1;
          return param_2;
        }
        *param_2 = (longlong)plVar5;
        *(undefined4 *)(param_2 + 1) = 0;
        return param_2;
      }
      goto LAB_1404804c4;
    }
    if (cVar10 <= cVar1) {
      *(undefined4 *)(param_2 + 1) = 0;
      *param_2 = (longlong)param_3;
      *(undefined1 *)(param_2 + 2) = 1;
      return param_2;
    }
    plVar5 = (longlong *)param_3[2];
    if (*(char *)((longlong)plVar5 + 0x19) == '\0') {
      cVar1 = *(char *)(*plVar5 + 0x19);
      plVar8 = (longlong *)*plVar5;
      while (cVar1 == '\0') {
        cVar1 = *(char *)(*plVar8 + 0x19);
        plVar5 = plVar8;
        plVar8 = (longlong *)*plVar8;
      }
    }
    else {
      plVar8 = (longlong *)param_3[1];
      plVar6 = param_3;
      plVar5 = plVar8;
      if (*(char *)((longlong)plVar8 + 0x19) != '\0') goto LAB_14048054f;
      do {
        plVar5 = plVar8;
        if (plVar6 != (longlong *)plVar8[2]) break;
        plVar5 = (longlong *)plVar8[1];
        plVar6 = plVar8;
        plVar8 = plVar5;
      } while (*(char *)((longlong)plVar5 + 0x19) == '\0');
    }
    if ((*(char *)((longlong)plVar5 + 0x19) != '\0') ||
       (cVar10 < *(char *)((longlong)plVar5 + 0x1a))) {
LAB_14048054f:
      cVar10 = *(char *)(param_3[2] + 0x19);
      *(undefined1 *)(param_2 + 2) = 0;
      if (cVar10 == '\0') {
        *param_2 = (longlong)plVar5;
        *(undefined4 *)(param_2 + 1) = 1;
        return param_2;
      }
      *param_2 = (longlong)param_3;
      *(undefined4 *)(param_2 + 1) = 0;
      return param_2;
    }
  }
  else if ((*(char *)(plVar5[1] + 0x19) != '\0') ||
          (cVar10 = *param_4, *(char *)(plVar5[2] + 0x1a) < cVar10)) {
    *param_2 = plVar5[2];
    *(undefined1 *)(param_2 + 2) = 0;
    *(undefined4 *)(param_2 + 1) = 0;
    return param_2;
  }
LAB_1404804c4:
  puVar9 = (undefined8 *)*param_1;
  uStack_20 = 0;
  puVar7 = (undefined8 *)puVar9[1];
  cVar1 = *(char *)((longlong)puVar7 + 0x19);
  puVar4 = puVar7;
  while (puVar3 = puVar7, cVar1 == '\0') {
    bVar2 = cVar10 <= *(char *)((longlong)puVar3 + 0x1a);
    if (bVar2) {
      puVar7 = (undefined8 *)*puVar3;
      puVar9 = puVar3;
    }
    else {
      puVar7 = (undefined8 *)puVar3[2];
    }
    uStack_20 = (uint)bVar2;
    cVar1 = *(char *)((longlong)puVar7 + 0x19);
    puVar4 = puVar3;
  }
  if ((*(char *)((longlong)puVar9 + 0x19) == '\0') &&
     (*(char *)((longlong)puVar9 + 0x1a) <= *param_4)) {
    *param_2 = (longlong)puVar9;
    *(undefined4 *)(param_2 + 1) = 2;
    *(undefined1 *)(param_2 + 2) = 1;
    return param_2;
  }
  *(undefined1 *)(param_2 + 2) = 0;
  *param_2 = (longlong)puVar4;
  param_2[1] = CONCAT44(uStack_1c,uStack_20);
  return param_2;
}

/* [VA: 0x140480630 | MOBILeditForensic.exe.c:750563] */
void FUN_140480630(longlong *param_1,char *param_2,char *param_3)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong local_58;
  longlong lStack_50;
  longlong local_38;
  longlong local_30 [3];
  
  if (param_2 != param_3) {
    plVar1 = (longlong *)*param_1;
    do {
      plVar3 = FUN_1404802e0(param_1,local_30,plVar1,param_2);
      local_58 = *plVar3;
      lStack_50 = plVar3[1];
      local_38 = plVar3[2];
      if ((char)local_38 == '\0') {
        if (param_1[1] == 0x7ffffffffffffff) {
                    // WARNING: Subroutine does not return
          FUN_14010ca90();
        }
        lVar2 = *param_1;
        plVar3 = (longlong *)FUN_140e361a4(0x20);
        *(undefined2 *)((longlong)plVar3 + 0x1a) = *(undefined2 *)param_2;
        *plVar3 = lVar2;
        plVar3[1] = lVar2;
        plVar3[2] = lVar2;
        *(undefined2 *)(plVar3 + 3) = 0;
        FUN_140480f40(param_1,&local_58,plVar3);
      }
      param_2 = param_2 + 2;
    } while (param_2 != param_3);
  }
  return;
}

/* [VA: 0x140480760 | MOBILeditForensic.exe.c:750603] */
longlong FUN_140480760(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x140480920 | MOBILeditForensic.exe.c:750612] */
longlong * FUN_140480920(longlong *param_1)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x20);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  return param_1;
}

/* [VA: 0x140480970 | MOBILeditForensic.exe.c:750630] */
undefined8 * FUN_140480970(undefined8 *param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  *param_1 = param_2;
  param_1[1] = 0;
  uVar1 = FUN_140e361a4(0x20);
  param_1[1] = uVar1;
  return param_1;
}

/* [VA: 0x1404809f0 | MOBILeditForensic.exe.c:750644] */
longlong * FUN_1404809f0(longlong *param_1,undefined8 *param_2)

{
  char *pcVar1;
  longlong lVar2;
  longlong *plVar3;
  longlong *plVar4;
  char *pcVar5;
  longlong local_68;
  longlong lStack_60;
  longlong local_48;
  longlong local_40 [3];
  
  *param_1 = 0;
  param_1[1] = 0;
  plVar3 = (longlong *)FUN_140e361a4(0x20);
  *plVar3 = (longlong)plVar3;
  plVar3[1] = (longlong)plVar3;
  plVar3[2] = (longlong)plVar3;
  *(undefined2 *)(plVar3 + 3) = 0x101;
  *param_1 = (longlong)plVar3;
  pcVar5 = (char *)*param_2;
  pcVar1 = (char *)param_2[1];
  do {
    if (pcVar5 == pcVar1) {
      return param_1;
    }
    plVar4 = FUN_1404802e0(param_1,local_40,plVar3,pcVar5);
    local_68 = *plVar4;
    lStack_60 = plVar4[1];
    local_48 = plVar4[2];
    if ((char)local_48 == '\0') {
      if (param_1[1] == 0x7ffffffffffffff) {
                    // WARNING: Subroutine does not return
        FUN_14010ca90();
      }
      lVar2 = *param_1;
      plVar4 = (longlong *)FUN_140e361a4(0x20);
      *(undefined2 *)((longlong)plVar4 + 0x1a) = *(undefined2 *)pcVar5;
      *plVar4 = lVar2;
      plVar4[1] = lVar2;
      plVar4[2] = lVar2;
      *(undefined2 *)(plVar4 + 3) = 0;
      FUN_140480f40(param_1,&local_68,plVar4);
    }
    pcVar5 = pcVar5 + 2;
  } while( true );
}

/* [VA: 0x140480b70 | MOBILeditForensic.exe.c:750695] */
void FUN_140480b70(longlong *param_1)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  cVar1 = *(char *)((longlong)*(longlong **)(*param_1 + 8) + 0x19);
  plVar3 = *(longlong **)(*param_1 + 8);
  while (cVar1 == '\0') {
    FUN_140480230(param_1,param_1,(longlong *)plVar3[2]);
    plVar2 = (longlong *)*plVar3;
    thunk_FUN_140e3676c(plVar3);
    plVar3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}

/* [VA: 0x140480c10 | MOBILeditForensic.exe.c:750717] */
void FUN_140480c10(longlong *param_1)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  cVar1 = *(char *)((longlong)*(longlong **)(*param_1 + 8) + 0x19);
  plVar3 = *(longlong **)(*param_1 + 8);
  while (cVar1 == '\0') {
    FUN_140480230(param_1,param_1,(longlong *)plVar3[2]);
    plVar2 = (longlong *)*plVar3;
    thunk_FUN_140e3676c(plVar3);
    plVar3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}

/* [VA: 0x140480db0 | MOBILeditForensic.exe.c:750739] */
void FUN_140480db0(longlong *param_1,void *param_2)

{
  size_t sVar1;
  
  sVar1 = 0xffffffffffffffff;
  do {
    sVar1 = sVar1 + 1;
  } while (*(char *)((longlong)param_2 + sVar1) != '\0');
  FUN_1403137b0(param_1,param_2,sVar1);
  return;
}

/* [VA: 0x140480dd0 | MOBILeditForensic.exe.c:750754] */
void FUN_140480dd0(longlong *param_1)

{
  longlong lVar1;
  
  lVar1 = FUN_140e361a4(0x20);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  return;
}

/* [VA: 0x140480e00 | MOBILeditForensic.exe.c:750770] */
void FUN_140480e00(longlong param_1)

{
  undefined8 uVar1;
  
  *(undefined8 *)(param_1 + 8) = 0;
  uVar1 = FUN_140e361a4(0x20);
  *(undefined8 *)(param_1 + 8) = uVar1;
  return;
}

/* [VA: 0x140480e30 | MOBILeditForensic.exe.c:750783] */
void FUN_140480e30(longlong param_1)

{
  if (*(longlong *)(param_1 + 8) != 0x7ffffffffffffff) {
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x140480e50 | MOBILeditForensic.exe.c:750795] */
undefined8 * FUN_140480e50(undefined8 *param_1,longlong param_2,ulonglong param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  longlong lVar3;
  
  uVar1 = param_1[2] - param_2;
  if (uVar1 < param_3) {
    param_3 = uVar1;
  }
  puVar2 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar2 = (undefined8 *)*param_1;
  }
  lVar3 = param_1[2] - param_3;
  memmove((void *)((longlong)puVar2 + param_2),(void *)((longlong)puVar2 + param_2 + param_3),
          (lVar3 - param_2) + 1);
  param_1[2] = lVar3;
  return param_1;
}

/* [VA: 0x140480f40 | MOBILeditForensic.exe.c:750819] */
longlong * FUN_140480f40(longlong *param_1,longlong *param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  
  param_1[1] = param_1[1] + 1;
  plVar2 = (longlong *)*param_1;
  plVar6 = (longlong *)*param_2;
  param_3[1] = (longlong)plVar6;
  if (plVar6 == plVar2) {
    *plVar2 = (longlong)param_3;
    plVar2[1] = (longlong)param_3;
    plVar2[2] = (longlong)param_3;
    *(undefined1 *)(param_3 + 3) = 1;
    return param_3;
  }
  if ((int)param_2[1] == 0) {
    plVar6[2] = (longlong)param_3;
    if (plVar6 == (longlong *)plVar2[2]) {
      plVar2[2] = (longlong)param_3;
    }
  }
  else {
    *plVar6 = (longlong)param_3;
    if (plVar6 == (longlong *)*plVar2) {
      *plVar2 = (longlong)param_3;
    }
  }
  cVar1 = *(char *)(param_3[1] + 0x18);
  plVar6 = param_3;
  do {
    if (cVar1 != '\0') {
      *(undefined1 *)(plVar2[1] + 0x18) = 1;
      return param_3;
    }
    plVar7 = (longlong *)plVar6[1];
    lVar3 = *(longlong *)plVar7[1];
    if (plVar7 == (longlong *)lVar3) {
      lVar3 = ((longlong *)plVar7[1])[2];
      if (*(char *)(lVar3 + 0x18) == '\0') {
        *(undefined1 *)(plVar7 + 3) = 1;
        *(undefined1 *)(lVar3 + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar6 = *(longlong **)(plVar6[1] + 8);
      }
      else {
        plVar8 = (longlong *)plVar7[2];
        if (plVar6 == plVar8) {
          plVar7[2] = *plVar8;
          if (*(char *)(*plVar8 + 0x19) == '\0') {
            *(longlong **)(*plVar8 + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == (longlong *)*(longlong *)(*param_1 + 8)) {
            *(longlong **)(*param_1 + 8) = plVar8;
          }
          else {
            plVar6 = (longlong *)plVar7[1];
            if (plVar7 == (longlong *)*plVar6) {
              *plVar6 = (longlong)plVar8;
            }
            else {
              plVar6[2] = (longlong)plVar8;
            }
          }
          *plVar8 = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar6 = plVar7;
        }
        *(undefined1 *)(plVar6[1] + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar7 = *(longlong **)(plVar6[1] + 8);
        plVar8 = (longlong *)*plVar7;
        *plVar7 = plVar8[2];
        if (*(char *)(plVar8[2] + 0x19) == '\0') {
          *(longlong **)(plVar8[2] + 8) = plVar7;
        }
        plVar8[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*param_1 + 8)) {
          *(longlong **)(*param_1 + 8) = plVar8;
          plVar8[2] = (longlong)plVar7;
        }
        else {
          plVar4 = (longlong *)plVar7[1];
          if (plVar7 == (longlong *)plVar4[2]) {
            plVar4[2] = (longlong)plVar8;
            plVar8[2] = (longlong)plVar7;
          }
          else {
            *plVar4 = (longlong)plVar8;
            plVar8[2] = (longlong)plVar7;
          }
        }
LAB_14048117d:
        plVar7[1] = (longlong)plVar8;
      }
    }
    else {
      if (*(char *)(lVar3 + 0x18) != '\0') {
        plVar8 = (longlong *)*plVar7;
        if (plVar6 == plVar8) {
          *plVar7 = plVar8[2];
          if (*(char *)(plVar8[2] + 0x19) == '\0') {
            *(longlong **)(plVar8[2] + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == (longlong *)*(longlong *)(*param_1 + 8)) {
            *(longlong **)(*param_1 + 8) = plVar8;
          }
          else {
            puVar5 = (undefined8 *)plVar7[1];
            if (plVar7 == (longlong *)puVar5[2]) {
              puVar5[2] = plVar8;
            }
            else {
              *puVar5 = plVar8;
            }
          }
          plVar8[2] = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar6 = plVar7;
        }
        *(undefined1 *)(plVar6[1] + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar7 = *(longlong **)(plVar6[1] + 8);
        plVar8 = (longlong *)plVar7[2];
        plVar7[2] = *plVar8;
        if (*(char *)(*plVar8 + 0x19) == '\0') {
          *(longlong **)(*plVar8 + 8) = plVar7;
        }
        plVar8[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*param_1 + 8)) {
          *(longlong **)(*param_1 + 8) = plVar8;
        }
        else {
          puVar5 = (undefined8 *)plVar7[1];
          if (plVar7 == (longlong *)*puVar5) {
            *puVar5 = plVar8;
          }
          else {
            puVar5[2] = plVar8;
          }
        }
        *plVar8 = (longlong)plVar7;
        goto LAB_14048117d;
      }
      *(undefined1 *)(plVar7 + 3) = 1;
      *(undefined1 *)(lVar3 + 0x18) = 1;
      *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
      plVar6 = *(longlong **)(plVar6[1] + 8);
    }
    cVar1 = *(char *)(plVar6[1] + 0x18);
  } while( true );
}

/* [VA: 0x1404812f0 | MOBILeditForensic.exe.c:750983] */
ulonglong FUN_1404812f0(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (param_2 < 0x800000000000000) {
    uVar2 = param_2 * 0x20;
    if (uVar2 == 0) {
      return 0;
    }
    if (uVar2 < 0x1000) {
      uVar2 = FUN_140e361a4(uVar2);
      return uVar2;
    }
    if (uVar2 < uVar2 + 0x27) {
      lVar1 = FUN_140e361a4(uVar2 + 0x27);
      if (lVar1 != 0) {
        uVar2 = lVar1 + 0x27U & 0xffffffffffffffe0;
        *(longlong *)(uVar2 - 8) = lVar1;
        return uVar2;
      }
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}

/* [VA: 0x140481360 | MOBILeditForensic.exe.c:751015] */
longlong FUN_140481360(longlong *param_1,char *param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  puVar3 = (undefined8 *)*param_1;
  if (*(char *)((longlong)puVar3[1] + 0x19) == '\0') {
    puVar1 = (undefined8 *)puVar3[1];
    do {
      if (*(char *)((longlong)puVar1 + 0x1a) < *param_2) {
        puVar2 = (undefined8 *)puVar1[2];
      }
      else {
        puVar2 = (undefined8 *)*puVar1;
        puVar3 = puVar1;
      }
      puVar1 = puVar2;
    } while (*(char *)((longlong)puVar2 + 0x19) == '\0');
  }
  if ((*(char *)((longlong)puVar3 + 0x19) == '\0') &&
     (*(char *)((longlong)puVar3 + 0x1a) <= *param_2)) {
    return (longlong)puVar3 + 0x1b;
  }
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid map<K, T> key");
}

/* [VA: 0x1404813d0 | MOBILeditForensic.exe.c:751046] */
uint FUN_1404813d0(undefined8 *param_1,ulonglong param_2,ulonglong param_3,undefined8 *param_4)

{
  ulonglong uVar1;
  uint uVar2;
  ulonglong uVar3;
  
  if ((ulonglong)param_1[2] < param_2) {
                    // WARNING: Subroutine does not return
    FUN_140313790();
  }
  uVar1 = param_4[2];
  if (0xf < (ulonglong)param_4[3]) {
    param_4 = (undefined8 *)*param_4;
  }
  uVar3 = param_1[2] - param_2;
  if (uVar3 < param_3) {
    param_3 = uVar3;
  }
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (undefined8 *)*param_1;
  }
  uVar3 = param_3;
  if (uVar1 < param_3) {
    uVar3 = uVar1;
  }
  uVar2 = memcmp((void *)((longlong)param_1 + param_2),param_4,uVar3);
  if (uVar2 == 0) {
    if (param_3 < uVar1) {
      return 0xffffffff;
    }
    uVar2 = (uint)(uVar1 < param_3);
  }
  return uVar2;
}

/* [VA: 0x140481450 | MOBILeditForensic.exe.c:751084] */
bool FUN_140481450(undefined8 *param_1,char *param_2)

{
  ulonglong uVar1;
  
  uVar1 = FUN_1404818e0(param_1,param_2,0);
  return uVar1 != 0xffffffffffffffff;
}

/* [VA: 0x140481480 | MOBILeditForensic.exe.c:751095] */
undefined8 * FUN_140481480(undefined8 *param_1,void *param_2,size_t param_3)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  FUN_1400ff800(param_1,param_2,param_3);
  return param_1;
}

/* [VA: 0x1404814b0 | MOBILeditForensic.exe.c:751108] */
longlong * FUN_1404814b0(longlong *param_1,byte *param_2,char param_3)

{
  byte bVar1;
  char cVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  longlong *plVar5;
  longlong lVar6;
  byte *pbVar7;
  char *pcVar8;
  ulonglong *puVar9;
  byte local_res18;
  
  pcVar8 = "0123456789ABCDEF";
  if (param_3 != '\0') {
    pcVar8 = "0123456789abcdef";
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  lVar6 = *(longlong *)(param_2 + 0x10);
  if (0xf < (ulonglong)(lVar6 * 2)) {
    FUN_14030e560(param_1,lVar6 * 2);
    param_1[2] = 0;
    lVar6 = *(longlong *)(param_2 + 0x10);
  }
  if (0xf < *(ulonglong *)(param_2 + 0x18)) {
    param_2 = *(byte **)param_2;
  }
  puVar9 = (ulonglong *)(param_1 + 2);
  pbVar7 = param_2;
  if (param_2 != param_2 + lVar6) {
    do {
      bVar1 = *pbVar7;
      cVar2 = pcVar8[bVar1 >> 4];
      uVar3 = *puVar9;
      uVar4 = param_1[3];
      if (uVar3 < uVar4) {
        *puVar9 = uVar3 + 1;
        plVar5 = param_1;
        if (0xf < uVar4) {
          plVar5 = (longlong *)*param_1;
        }
        *(char *)((longlong)plVar5 + uVar3) = cVar2;
        *(undefined1 *)((longlong)plVar5 + uVar3 + 1) = 0;
      }
      else {
        FUN_140305c00(param_1,1,(ulonglong)local_res18,cVar2);
      }
      cVar2 = pcVar8[bVar1 & 0xf];
      uVar3 = *puVar9;
      uVar4 = param_1[3];
      if (uVar3 < uVar4) {
        *puVar9 = uVar3 + 1;
        plVar5 = param_1;
        if (0xf < uVar4) {
          plVar5 = (longlong *)*param_1;
        }
        *(char *)((longlong)plVar5 + uVar3) = cVar2;
        *(undefined1 *)((longlong)plVar5 + uVar3 + 1) = 0;
      }
      else {
        FUN_140305c00(param_1,1,(ulonglong)local_res18,cVar2);
      }
      pbVar7 = pbVar7 + 1;
    } while (pbVar7 != param_2 + lVar6);
  }
  return param_1;
}

/* [VA: 0x140481650 | MOBILeditForensic.exe.c:751183] */
undefined8 * FUN_140481650(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong _Size;
  longlong lVar1;
  void *_Dst;
  
  _Size = param_2[2];
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (_Size != 0) {
    if (0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (_Size < 0x1000) {
      _Dst = (void *)FUN_140e361a4(_Size);
    }
    else {
      if (_Size + 0x27 <= _Size) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(_Size + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + _Size;
    memmove(_Dst,param_2,_Size);
    param_1[1] = (longlong)_Dst + _Size;
  }
  return param_1;
}

/* [VA: 0x140481730 | MOBILeditForensic.exe.c:751229] */
void FUN_140481730(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 << 5)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x140481780 | MOBILeditForensic.exe.c:751247] */
void FUN_140481780(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 << 5)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x1404817f0 | MOBILeditForensic.exe.c:751265] */
undefined4 FUN_1404817f0(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  uint in_EAX;
  
  uVar1 = param_2[2];
  if (uVar1 <= (ulonglong)param_1[2]) {
    in_EAX = FUN_1404813d0(param_1,param_1[2] - uVar1,uVar1,param_2);
    if (in_EAX == 0) {
      return 1;
    }
  }
  return in_EAX & 0xffffff00;
}

/* [VA: 0x140481820 | MOBILeditForensic.exe.c:751283] */
undefined8 * FUN_140481820(undefined8 *param_1,ulonglong param_2,ulonglong param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  
  uVar1 = param_1[2];
  if (param_2 <= uVar1) {
    if (uVar1 - param_2 < param_3) {
      param_3 = uVar1 - param_2;
    }
    puVar2 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar2 = (undefined8 *)*param_1;
    }
    memmove((void *)((longlong)puVar2 + param_2),
            (void *)((longlong)((longlong)puVar2 + param_2) + param_3),
            ((uVar1 - param_3) - param_2) + 1);
    param_1[2] = uVar1 - param_3;
    return param_1;
  }
                    // WARNING: Subroutine does not return
  FUN_140313790();
}

/* [VA: 0x1404818e0 | MOBILeditForensic.exe.c:751310] */
ulonglong FUN_1404818e0(undefined8 *param_1,char *param_2,ulonglong param_3)

{
  ulonglong *puVar1;
  char cVar2;
  size_t _Size;
  int iVar3;
  void *_Buf1;
  ulonglong uVar4;
  
  _Size = *(size_t *)(param_2 + 0x10);
  if (0xf < *(ulonglong *)(param_2 + 0x18)) {
    param_2 = *(char **)param_2;
  }
  puVar1 = param_1 + 2;
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (undefined8 *)*param_1;
  }
  if ((_Size <= *puVar1) && (uVar4 = *puVar1 - _Size, param_3 <= uVar4)) {
    if (_Size == 0) {
      return param_3;
    }
    cVar2 = *param_2;
    _Buf1 = memchr((void *)((longlong)param_1 + param_3),(int)cVar2,
                   (longlong)param_1 + ((uVar4 + 1) - (longlong)((longlong)param_1 + param_3)));
    while( true ) {
      if (_Buf1 == (void *)0x0) {
        return 0xffffffffffffffff;
      }
      iVar3 = memcmp(_Buf1,param_2,_Size);
      if (iVar3 == 0) break;
      _Buf1 = memchr((void *)((longlong)_Buf1 + 1),(int)cVar2,
                     (longlong)param_1 + ((uVar4 + 1) - ((longlong)_Buf1 + 1)));
    }
    return (longlong)_Buf1 - (longlong)param_1;
  }
  return 0xffffffffffffffff;
}

/* [VA: 0x1404819e0 | MOBILeditForensic.exe.c:751351] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong ** FUN_1404819e0(longlong **param_1,longlong *param_2)

{
  char cVar1;
  char cVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong *******ppppppplVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  char *pcVar9;
  char cVar10;
  longlong *plVar11;
  undefined1 auStack_f8 [40];
  longlong **local_d0;
  undefined8 local_c8;
  longlong local_b8;
  longlong lStack_b0;
  longlong local_98;
  char local_90 [48];
  longlong ******local_60;
  longlong *plStack_58;
  longlong *local_50;
  longlong *plStack_48;
  ulonglong local_40;
  
  local_40 = DAT_143526600 ^ (ulonglong)auStack_f8;
  if ((*(byte *)(param_2 + 2) & 1) == 0) {
    local_d0 = param_1;
    if ((*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
                 0x74) < DAT_143666008) && (FUN_140e3681c(&DAT_143666008), DAT_143666008 == -1)) {
      local_90[0] = '0';
      local_90[1] = '\0';
      local_90[2] = '1';
      local_90[3] = '\x01';
      local_90[4] = '2';
      local_90[5] = '\x02';
      local_90[6] = '3';
      local_90[7] = '\x03';
      local_90[8] = '4';
      local_90[9] = '\x04';
      local_90[10] = '5';
      local_90[0xb] = '\x05';
      local_90[0xc] = '6';
      local_90[0xd] = '\x06';
      local_90[0xe] = '7';
      local_90[0xf] = '\a';
      local_90[0x10] = '8';
      local_90[0x11] = '\b';
      local_90[0x12] = '9';
      local_90[0x13] = '\t';
      local_90[0x14] = 'A';
      local_90[0x15] = '\n';
      local_90[0x16] = 'B';
      local_90[0x17] = '\v';
      local_90[0x18] = 'C';
      local_90[0x19] = '\f';
      local_90[0x1a] = 'D';
      local_90[0x1b] = '\r';
      local_90[0x1c] = 'E';
      local_90[0x1d] = '\x0e';
      local_90[0x1e] = 'F';
      local_90[0x1f] = '\x0f';
      local_90[0x20] = 'a';
      local_90[0x21] = '\n';
      local_90[0x22] = 'b';
      local_90[0x23] = '\v';
      local_90[0x24] = 'c';
      local_90[0x25] = '\f';
      local_90[0x26] = 'd';
      local_90[0x27] = '\r';
      local_90[0x28] = 'e';
      local_90[0x29] = '\x0e';
      local_90[0x2a] = 'f';
      local_90[0x2b] = '\x0f';
      plVar11 = (longlong *)FUN_140e361a4(0x20);
      *plVar11 = (longlong)plVar11;
      plVar11[1] = (longlong)plVar11;
      plVar11[2] = (longlong)plVar11;
      *(undefined2 *)(plVar11 + 3) = 0x101;
      pcVar9 = local_90;
      DAT_143665ff8 = plVar11;
      do {
        plVar6 = FUN_1404802e0((longlong *)&DAT_143665ff8,(longlong *)&local_60,plVar11,pcVar9);
        plVar4 = DAT_143665ff8;
        local_b8 = *plVar6;
        lStack_b0 = plVar6[1];
        local_98 = plVar6[2];
        if ((char)local_98 == '\0') {
          if (DAT_143666000 == 0x7ffffffffffffff) {
                    // WARNING: Subroutine does not return
            FUN_14010ca90();
          }
          local_d0 = &DAT_143665ff8;
          local_c8 = 0;
          plVar6 = (longlong *)FUN_140e361a4(0x20);
          *(undefined2 *)((longlong)plVar6 + 0x1a) = *(undefined2 *)pcVar9;
          *plVar6 = (longlong)plVar4;
          plVar6[1] = (longlong)plVar4;
          plVar6[2] = (longlong)plVar4;
          *(undefined2 *)(plVar6 + 3) = 0;
          local_c8 = 0;
          FUN_140480f40((longlong *)&DAT_143665ff8,&local_b8,plVar6);
        }
        pcVar9 = pcVar9 + 2;
      } while (pcVar9 != local_90 + 0x2c);
      atexit(FUN_1418c4fe0);
      _Init_thread_footer(&DAT_143666008);
    }
    plVar11 = (longlong *)0x0;
    FUN_14036d7c0(&local_60,(ulonglong)param_2[2] >> 1,'\0');
    if (local_50 != (longlong *)0x0) {
      do {
        lVar3 = (longlong)plVar11 * 2;
        if ((ulonglong)param_2[3] < 0x10) {
          cVar10 = *(char *)(lVar3 + (longlong)param_2);
          plVar4 = param_2;
        }
        else {
          cVar10 = *(char *)(lVar3 + *param_2);
          plVar4 = (longlong *)*param_2;
        }
        cVar1 = *(char *)(lVar3 + 1 + (longlong)plVar4);
        cVar2 = *(char *)(DAT_143665ff8[1] + 0x19);
        plVar4 = (longlong *)DAT_143665ff8[1];
        plVar6 = DAT_143665ff8;
        while (plVar8 = plVar4, cVar2 == '\0') {
          if (*(char *)((longlong)plVar8 + 0x1a) < cVar10) {
            plVar4 = (longlong *)plVar8[2];
            plVar8 = plVar6;
          }
          else {
            plVar4 = (longlong *)*plVar8;
          }
          cVar2 = *(char *)((longlong)plVar4 + 0x19);
          plVar6 = plVar8;
        }
        if ((*(char *)((longlong)plVar6 + 0x19) != '\0') ||
           (cVar10 < *(char *)((longlong)plVar6 + 0x1a))) {
          plVar6 = DAT_143665ff8;
        }
        if (plVar6 == DAT_143665ff8) {
LAB_140481c0e:
          *param_1 = (longlong *)0x0;
          param_1[1] = (longlong *)0x0;
          param_1[2] = (longlong *)0x0;
          param_1[3] = (longlong *)&DAT_0000000f;
          *(undefined1 *)param_1 = 0;
          if (plStack_48 <= &DAT_0000000f) {
            return param_1;
          }
          ppppppplVar5 = (longlong *******)local_60;
          if (((undefined1 *)0xfff < (undefined1 *)((longlong)plStack_48 + 1)) &&
             (ppppppplVar5 = (longlong *******)local_60[-1],
             0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)ppppppplVar5)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppppplVar5);
          return param_1;
        }
        cVar2 = *(char *)(DAT_143665ff8[1] + 0x19);
        plVar4 = (longlong *)DAT_143665ff8[1];
        plVar6 = DAT_143665ff8;
        while (plVar8 = plVar4, cVar2 == '\0') {
          if (*(char *)((longlong)plVar8 + 0x1a) < cVar1) {
            plVar4 = (longlong *)plVar8[2];
            plVar8 = plVar6;
          }
          else {
            plVar4 = (longlong *)*plVar8;
          }
          cVar2 = *(char *)((longlong)plVar4 + 0x19);
          plVar6 = plVar8;
        }
        if ((*(char *)((longlong)plVar6 + 0x19) != '\0') ||
           (cVar1 < *(char *)((longlong)plVar6 + 0x1a))) {
          plVar6 = DAT_143665ff8;
        }
        if (plVar6 == DAT_143665ff8) goto LAB_140481c0e;
        cVar2 = *(char *)(DAT_143665ff8[1] + 0x19);
        plVar4 = (longlong *)DAT_143665ff8[1];
        plVar6 = DAT_143665ff8;
        while (plVar8 = plVar4, cVar2 == '\0') {
          if (*(char *)((longlong)plVar8 + 0x1a) < cVar10) {
            plVar4 = (longlong *)plVar8[2];
            plVar8 = plVar6;
          }
          else {
            plVar4 = (longlong *)*plVar8;
          }
          cVar2 = *(char *)((longlong)plVar4 + 0x19);
          plVar6 = plVar8;
        }
        if ((*(char *)((longlong)plVar6 + 0x19) != '\0') ||
           (cVar10 < *(char *)((longlong)plVar6 + 0x1a))) {
LAB_140481c68:
                    // WARNING: Subroutine does not return
          std::_Xout_of_range("invalid map<K, T> key");
        }
        cVar10 = *(char *)(DAT_143665ff8[1] + 0x19);
        plVar4 = (longlong *)DAT_143665ff8[1];
        plVar8 = DAT_143665ff8;
        while (plVar7 = plVar4, cVar10 == '\0') {
          if (*(char *)((longlong)plVar7 + 0x1a) < cVar1) {
            plVar4 = (longlong *)plVar7[2];
            plVar7 = plVar8;
          }
          else {
            plVar4 = (longlong *)*plVar7;
          }
          cVar10 = *(char *)((longlong)plVar4 + 0x19);
          plVar8 = plVar7;
        }
        if ((*(char *)((longlong)plVar8 + 0x19) != '\0') ||
           (cVar1 < *(char *)((longlong)plVar8 + 0x1a))) goto LAB_140481c68;
        ppppppplVar5 = &local_60;
        if (&DAT_0000000f < plStack_48) {
          ppppppplVar5 = (longlong *******)local_60;
        }
        *(byte *)((longlong)ppppppplVar5 + (longlong)plVar11) =
             *(char *)((longlong)plVar6 + 0x1b) << 4 | *(byte *)((longlong)plVar8 + 0x1b);
        plVar11 = (longlong *)((longlong)plVar11 + 1);
      } while (plVar11 < local_50);
    }
    *param_1 = (longlong *)local_60;
    param_1[1] = plStack_58;
    param_1[2] = local_50;
    param_1[3] = plStack_48;
  }
  else {
    *param_1 = (longlong *)0x0;
    param_1[1] = (longlong *)0x0;
    param_1[2] = (longlong *)0x0;
    param_1[3] = (longlong *)&DAT_0000000f;
    *(undefined1 *)param_1 = 0;
  }
  return param_1;
}

/* [VA: 0x140481de0 | MOBILeditForensic.exe.c:751596] */
void FUN_140481de0(longlong *param_1,undefined8 *param_2)

{
  char *pcVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  char *pcVar5;
  longlong local_58;
  longlong lStack_50;
  longlong local_38;
  longlong local_30 [3];
  
  pcVar1 = (char *)param_2[1];
  pcVar5 = (char *)*param_2;
  plVar2 = (longlong *)*param_1;
  do {
    if (pcVar5 == pcVar1) {
      return;
    }
    plVar4 = FUN_1404802e0(param_1,local_30,plVar2,pcVar5);
    local_58 = *plVar4;
    lStack_50 = plVar4[1];
    local_38 = plVar4[2];
    if ((char)local_38 == '\0') {
      if (param_1[1] == 0x7ffffffffffffff) {
                    // WARNING: Subroutine does not return
        FUN_14010ca90();
      }
      lVar3 = *param_1;
      plVar4 = (longlong *)FUN_140e361a4(0x20);
      *(undefined2 *)((longlong)plVar4 + 0x1a) = *(undefined2 *)pcVar5;
      *plVar4 = lVar3;
      plVar4[1] = lVar3;
      plVar4[2] = lVar3;
      *(undefined2 *)(plVar4 + 3) = 0;
      FUN_140480f40(param_1,&local_58,plVar4);
    }
    pcVar5 = pcVar5 + 2;
  } while( true );
}

/* [VA: 0x140481f10 | MOBILeditForensic.exe.c:751640] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_140481f10(longlong *param_1,longlong *param_2,ulonglong param_3,char param_4)

{
  void *pvVar1;
  longlong lVar2;
  void *pvVar3;
  undefined1 auStack_58 [40];
  longlong *local_30;
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_58;
  local_30 = param_2;
  FUN_1403d2fd0(param_2,param_3,param_4);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  lVar2 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = lVar2;
  lVar2 = param_2[3];
  param_1[2] = param_2[2];
  param_1[3] = lVar2;
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  if (0xf < (ulonglong)param_2[3]) {
    pvVar1 = (void *)*param_2;
    pvVar3 = pvVar1;
    if ((0xfff < param_2[3] + 1U) &&
       (pvVar3 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  return param_1;
}

/* [VA: 0x140482000 | MOBILeditForensic.exe.c:751687] */
void FUN_140482000(longlong *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[1];
  if (plVar1 != (longlong *)param_1[2]) {
    FUN_140293c50(plVar1,param_2);
    param_1[1] = param_1[1] + 0x20;
    return;
  }
  FUN_14030de90(param_1,plVar1,param_2);
  return;
}

/* [VA: 0x140482040 | MOBILeditForensic.exe.c:751704] */
undefined4 FUN_140482040(undefined8 *param_1,undefined8 *param_2)

{
  uint in_EAX;
  
  if ((ulonglong)param_2[2] <= (ulonglong)param_1[2]) {
    in_EAX = FUN_1404813d0(param_1,0,param_2[2],param_2);
    if (in_EAX == 0) {
      return 1;
    }
  }
  return in_EAX & 0xffffff00;
}

/* [VA: 0x140482070 | MOBILeditForensic.exe.c:751720] */
longlong * FUN_140482070(longlong *param_1,undefined8 *param_2,void *param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  size_t sVar4;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  puVar1 = (undefined8 *)param_2[1];
  for (puVar3 = (undefined8 *)*param_2; puVar3 != puVar1; puVar3 = puVar3 + 4) {
    if (param_1[2] != 0) {
      sVar4 = 0xffffffffffffffff;
      do {
        sVar4 = sVar4 + 1;
      } while (*(char *)((longlong)param_3 + sVar4) != '\0');
      FUN_1403137b0(param_1,param_3,sVar4);
    }
    puVar2 = puVar3;
    if (0xf < (ulonglong)puVar3[3]) {
      puVar2 = (undefined8 *)*puVar3;
    }
    FUN_1403137b0(param_1,puVar2,puVar3[2]);
  }
  return param_1;
}

/* [VA: 0x140482120 | MOBILeditForensic.exe.c:751753] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_140482120(longlong *param_1,char *param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  ulonglong *puVar2;
  char ****ppppcVar3;
  undefined8 local_res18;
  undefined8 local_res20;
  undefined1 auStack_98 [32];
  undefined8 local_78;
  undefined8 *local_70;
  longlong *local_60;
  char ***local_58;
  longlong lStack_50;
  size_t local_48;
  ulonglong uStack_40;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStack_98;
  local_res18 = param_3;
  local_res20 = param_4;
  local_60 = param_1;
  puVar2 = (ulonglong *)FUN_1400fd2d0();
  local_78 = 0;
  local_70 = &local_res18;
  iVar1 = __stdio_common_vsprintf(*puVar2 | 2,0,0,param_2);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  if (iVar1 < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
  }
  else {
    FUN_14036d7c0(&local_58,(longlong)(iVar1 + 1),'\0');
    ppppcVar3 = &local_58;
    if (0xf < uStack_40) {
      ppppcVar3 = (char ****)local_58;
    }
    vsnprintf((char *)ppppcVar3,local_48,param_2,(va_list)&local_res18);
    local_48 = local_48 - 1;
    ppppcVar3 = &local_58;
    if (0xf < uStack_40) {
      ppppcVar3 = (char ****)local_58;
    }
    *(char *)((longlong)ppppcVar3 + local_48) = '\0';
    *param_1 = (longlong)local_58;
    param_1[1] = lStack_50;
    param_1[2] = local_48;
    param_1[3] = uStack_40;
  }
  return param_1;
}

/* [VA: 0x140482230 | MOBILeditForensic.exe.c:751814] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_140482230(longlong *param_1,longlong *param_2,char *param_3)

{
  char cVar1;
  size_t _Size;
  int iVar2;
  void *pvVar3;
  ulonglong uVar4;
  longlong *plVar5;
  void *pvVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  char *_Buf2;
  undefined1 auStack_c8 [32];
  uint local_a8;
  char *local_a0;
  longlong *local_98;
  longlong *local_90;
  void *local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  ulonglong uStack_70;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_c8;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  local_a8 = 1;
  uStack_80 = 0;
  local_78 = 0;
  uStack_70 = 0xf;
  local_88 = (void *)0x0;
  uVar8 = param_2[2];
  local_a0 = param_3;
  local_98 = param_1;
  local_90 = param_2;
  do {
    _Size = *(size_t *)(param_3 + 0x10);
    _Buf2 = param_3;
    if (0xf < *(ulonglong *)(param_3 + 0x18)) {
      _Buf2 = *(char **)param_3;
    }
    uVar4 = param_2[3];
    plVar5 = param_2;
    if (0xf < uVar4) {
      plVar5 = (longlong *)*param_2;
    }
    if (uVar8 < _Size) {
LAB_140482360:
      uVar7 = 0xffffffffffffffff;
    }
    else {
      if (_Size != 0) {
        cVar1 = *_Buf2;
        pvVar3 = memchr(plVar5,(int)cVar1,(uVar8 - _Size) + 1);
        param_3 = local_a0;
        while (local_a0 = param_3, pvVar3 != (void *)0x0) {
          iVar2 = memcmp(pvVar3,_Buf2,_Size);
          if (iVar2 == 0) {
            uVar7 = (longlong)pvVar3 - (longlong)plVar5;
            uVar4 = param_2[3];
            param_3 = local_a0;
            goto LAB_140482367;
          }
          pvVar3 = memchr((void *)((longlong)pvVar3 + 1),(int)cVar1,
                          (longlong)plVar5 + (((uVar8 - _Size) + 1) - ((longlong)pvVar3 + 1)));
          param_3 = local_a0;
        }
        uVar4 = param_2[3];
        goto LAB_140482360;
      }
      uVar7 = 0;
    }
LAB_140482367:
    if (uVar7 == 0xffffffffffffffff) {
      plVar5 = (longlong *)param_1[1];
      if (plVar5 == (longlong *)param_1[2]) {
        FUN_14030de90(param_1,plVar5,param_2);
      }
      else {
        FUN_140293c50(plVar5,param_2);
        param_1[1] = param_1[1] + 0x20;
      }
      if (0xf < uStack_70) {
        pvVar3 = local_88;
        if ((0xfff < uStack_70 + 1) &&
           (pvVar3 = *(void **)((longlong)local_88 + -8),
           0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar3);
      }
      if (0xf < (ulonglong)param_2[3]) {
        pvVar3 = (void *)*param_2;
        pvVar6 = pvVar3;
        if ((0xfff < param_2[3] + 1U) &&
           (pvVar6 = *(void **)((longlong)pvVar3 + -8),
           0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar6);
      }
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
      return param_1;
    }
    local_68 = (void *)0x0;
    uStack_60 = 0;
    local_58 = 0;
    uStack_50 = 0;
    uVar8 = uVar7;
    if ((ulonglong)param_2[2] < uVar7) {
      uVar8 = param_2[2];
    }
    plVar5 = param_2;
    if (0xf < uVar4) {
      plVar5 = (longlong *)*param_2;
    }
    FUN_1400ff800(&local_68,plVar5,uVar8);
    local_a8 = local_a8 | 2;
    if (0xf < uStack_70) {
      pvVar3 = local_88;
      if ((0xfff < uStack_70 + 1) &&
         (pvVar3 = *(void **)((longlong)local_88 + -8),
         0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar3);
    }
    local_88 = local_68;
    uStack_80 = uStack_60;
    local_78 = local_58;
    uStack_70 = uStack_50;
    plVar5 = (longlong *)param_1[1];
    if (plVar5 == (longlong *)param_1[2]) {
      FUN_14030de90(param_1,plVar5,&local_88);
    }
    else {
      FUN_140293c50(plVar5,&local_88);
      param_1[1] = param_1[1] + 0x20;
    }
    uVar8 = param_2[2];
    uVar4 = *(longlong *)(param_3 + 0x10) + uVar7;
    if (uVar8 < *(longlong *)(param_3 + 0x10) + uVar7) {
      uVar4 = uVar8;
    }
    plVar5 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      plVar5 = (longlong *)*param_2;
    }
    uVar8 = uVar8 - uVar4;
    memmove(plVar5,(void *)(uVar4 + (longlong)plVar5),uVar8 + 1);
    param_2[2] = uVar8;
  } while( true );
}

/* [VA: 0x140482570 | MOBILeditForensic.exe.c:751983] */
undefined8 * FUN_140482570(undefined8 *param_1,void *param_2,ulonglong param_3)

{
  longlong lVar1;
  void *_Dst;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_3 != 0) {
    if (0x7fffffffffffffff < param_3) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (param_3 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(param_3);
    }
    else {
      if (param_3 + 0x27 <= param_3) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(param_3 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + param_3;
    memmove(_Dst,param_2,param_3);
    param_1[1] = (longlong)_Dst + param_3;
  }
  return param_1;
}

/* [VA: 0x140482640 | MOBILeditForensic.exe.c:752024] */
undefined8 * FUN_140482640(undefined8 *param_1,undefined8 *param_2)

{
  void *pvVar1;
  longlong lVar2;
  
  pvVar1 = (void *)*param_2;
  lVar2 = param_2[1];
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  FUN_1400ff800(param_1,pvVar1,lVar2 - (longlong)pvVar1);
  return param_1;
}

/* [VA: 0x140482680 | MOBILeditForensic.exe.c:752042] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_140482680(longlong *param_1,undefined8 *param_2)

{
  void *pvVar1;
  undefined1 auStack_68 [40];
  longlong *local_40;
  void *local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  ulonglong uStack_20;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_68;
  local_38 = (void *)0x0;
  uStack_30 = 0;
  local_28 = 0;
  uStack_20 = 0;
  local_40 = param_1;
  FUN_1400ff800(&local_38,(void *)*param_2,param_2[1] - (longlong)*param_2);
  FUN_1404814b0(param_1,(byte *)&local_38,'\0');
  if (0xf < uStack_20) {
    pvVar1 = local_38;
    if ((0xfff < uStack_20 + 1) &&
       (pvVar1 = *(void **)((longlong)local_38 + -8),
       0x1f < (ulonglong)((longlong)local_38 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar1);
  }
  return param_1;
}

/* [FID Helper | MOBILeditForensic.exe.c:752079] */
// Library Function - Single Match
//  vsnprintf
// 
// Library: Visual Studio 2019 Release

int __cdecl vsnprintf(char *_DstBuf,size_t _MaxCount,char *_Format,va_list _ArgList)

{
  int iVar1;
  ulonglong *puVar2;
  
  puVar2 = (ulonglong *)FUN_1400fd2d0();
  iVar1 = __stdio_common_vsprintf(*puVar2 | 2,_DstBuf,_MaxCount,_Format,0,_ArgList);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  return iVar1;
}

/* [VA: 0x140482d70 | MOBILeditForensic.exe.c:752100] */
undefined8 *
FUN_140482d70(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
             undefined8 *param_5)

{
  undefined8 *puVar1;
  undefined8 uVar2;
  longlong lVar3;
  
  *param_1 = param_2;
  param_1[1] = 0;
  lVar3 = FUN_140e361a4(0x68);
  param_1[1] = lVar3;
  puVar1 = (undefined8 *)*param_5;
  *(undefined8 *)(lVar3 + 0x20) = 0;
  *(undefined8 *)(lVar3 + 0x28) = 0;
  *(undefined8 *)(lVar3 + 0x30) = 0;
  *(undefined8 *)(lVar3 + 0x38) = 0;
  uVar2 = puVar1[1];
  *(undefined8 *)(lVar3 + 0x20) = *puVar1;
  *(undefined8 *)(lVar3 + 0x28) = uVar2;
  uVar2 = puVar1[3];
  *(undefined8 *)(lVar3 + 0x30) = puVar1[2];
  *(undefined8 *)(lVar3 + 0x38) = uVar2;
  puVar1[2] = 0;
  puVar1[3] = 0xf;
  *(undefined1 *)puVar1 = 0;
  *(undefined8 *)(lVar3 + 0x40) = 0;
  *(undefined1 *)(lVar3 + 0x60) = 0;
  *(undefined8 *)param_1[1] = param_3;
  *(undefined8 *)(param_1[1] + 8) = param_3;
  *(undefined8 *)(param_1[1] + 0x10) = param_3;
  *(undefined1 *)(param_1[1] + 0x18) = 0;
  *(undefined1 *)(param_1[1] + 0x19) = 0;
  return param_1;
}

/* [VA: 0x140483050 | MOBILeditForensic.exe.c:752139] */
void FUN_140483050(longlong *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)*param_1;
  if ((char)plVar1[4] == '\x01') {
    *plVar1 = *(longlong *)*param_2;
    return;
  }
  FUN_14043b670(plVar1);
  *(undefined1 *)(plVar1 + 4) = 0xff;
  *(undefined8 *)*param_1 = *(undefined8 *)*param_2;
  *(undefined1 *)(*param_1 + 0x20) = 1;
  return;
}

/* [VA: 0x1404830c0 | MOBILeditForensic.exe.c:752158] */
void FUN_1404830c0(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)*param_1;
  if ((char)plVar1[4] != '\x04') {
    FUN_14043b670(plVar1);
    *(undefined1 *)(plVar1 + 4) = 0xff;
    *(undefined1 *)(*param_1 + 0x20) = 4;
  }
  return;
}

/* [VA: 0x140483100 | MOBILeditForensic.exe.c:752174] */
void FUN_140483100(undefined8 *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)*param_1;
  FUN_14043b670(plVar1);
  *(undefined1 *)(plVar1 + 4) = 0xff;
  return;
}

/* [VA: 0x140483120 | MOBILeditForensic.exe.c:752187] */
void FUN_140483120(longlong *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  
  plVar1 = (longlong *)*param_1;
  if ((char)plVar1[4] == '\x02') {
    FUN_14030e920(plVar1,(longlong *)*param_2);
    return;
  }
  FUN_14043b670(plVar1);
  *(undefined1 *)(plVar1 + 4) = 0xff;
  puVar2 = (undefined8 *)*param_2;
  puVar3 = (undefined8 *)*param_1;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  uVar4 = puVar2[1];
  *puVar3 = *puVar2;
  puVar3[1] = uVar4;
  uVar4 = puVar2[3];
  puVar3[2] = puVar2[2];
  puVar3[3] = uVar4;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  *(undefined1 *)(*param_1 + 0x20) = 2;
  return;
}

/* [VA: 0x1404831b0 | MOBILeditForensic.exe.c:752223] */
// WARNING: Exceeded maximum restarts with more pending

void FUN_1404831b0(longlong *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  void *pvVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  void *pvVar9;
  
  plVar1 = (longlong *)*param_1;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
  switch((char)plVar1[4]) {
  case '\x04':
    *(undefined1 *)(plVar1 + 4) = 0xff;
    puVar4 = (undefined8 *)*param_2;
    puVar5 = (undefined8 *)*param_1;
    uVar6 = *puVar4;
    uVar7 = puVar4[2];
    uVar8 = puVar4[1];
    puVar4[2] = 0;
    puVar4[1] = 0;
    *puVar4 = 0;
    *puVar5 = uVar6;
    puVar5[1] = uVar8;
    puVar5[2] = uVar7;
    *(undefined1 *)(*param_1 + 0x20) = 3;
    break;
  default:
    plVar2 = (longlong *)*param_2;
    if (plVar1 != plVar2) {
      pvVar3 = (void *)*plVar1;
      if (pvVar3 != (void *)0x0) {
        pvVar9 = pvVar3;
        if ((0xfff < (ulonglong)(plVar1[2] - (longlong)pvVar3)) &&
           (pvVar9 = *(void **)((longlong)pvVar3 + -8),
           0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar9);
        *plVar1 = 0;
        plVar1[1] = 0;
        plVar1[2] = 0;
      }
      *plVar1 = *plVar2;
      plVar1[1] = plVar2[1];
      plVar1[2] = plVar2[2];
      *plVar2 = 0;
      plVar2[1] = 0;
      plVar2[2] = 0;
    }
  }
  return;
}

/* [VA: 0x140483360 | MOBILeditForensic.exe.c:752286] */
void FUN_140483360(longlong *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)*param_1;
  if ((char)plVar1[4] == '\0') {
    *plVar1 = *(longlong *)*param_2;
    return;
  }
  FUN_14043b670(plVar1);
  *(undefined1 *)(plVar1 + 4) = 0xff;
  *(undefined8 *)*param_1 = *(undefined8 *)*param_2;
  *(undefined1 *)(*param_1 + 0x20) = 0;
  return;
}

/* [VA: 0x140483470 | MOBILeditForensic.exe.c:752305] */
undefined8 * FUN_140483470(longlong *param_1,undefined8 *param_2,longlong *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong lVar4;
  char cVar5;
  int iVar6;
  uint uVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *_Buf2;
  longlong *plVar11;
  ulonglong _Size;
  longlong *local_58;
  undefined8 uStack_50;
  longlong *local_48;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  
  plVar9 = (longlong *)*param_1;
  local_48 = (longlong *)plVar9[1];
  uStack_40 = 0;
  plVar8 = plVar9;
  if (*(char *)((longlong)local_48 + 0x19) == '\0') {
    uVar1 = param_3[2];
    uVar2 = param_3[3];
    plVar11 = local_48;
    do {
      plVar10 = plVar11 + 4;
      _Buf2 = param_3;
      if (0xf < uVar2) {
        _Buf2 = (longlong *)*param_3;
      }
      uVar3 = plVar11[6];
      if (0xf < (ulonglong)plVar11[7]) {
        plVar10 = (longlong *)*plVar10;
      }
      _Size = uVar3;
      if (uVar1 < uVar3) {
        _Size = uVar1;
      }
      local_48 = plVar11;
      iVar6 = memcmp(plVar10,_Buf2,_Size);
      if (iVar6 == 0) {
        if (uVar3 < uVar1) {
          cVar5 = -1;
          goto LAB_140483519;
        }
        if (uVar1 < uVar3) goto LAB_140483517;
LAB_14048352b:
        uStack_40 = 1;
        plVar10 = (longlong *)*plVar11;
        plVar8 = plVar11;
      }
      else {
        if (iVar6 < 0) {
          cVar5 = -1;
        }
        else {
LAB_140483517:
          cVar5 = '\x01';
        }
LAB_140483519:
        if (-1 < cVar5) goto LAB_14048352b;
        uStack_40 = 0;
        plVar10 = (longlong *)plVar11[2];
      }
      plVar11 = plVar10;
    } while (*(char *)((longlong)plVar10 + 0x19) == '\0');
  }
  if ((*(char *)((longlong)plVar8 + 0x19) == '\0') &&
     (uVar7 = FUN_140439ee0(param_1,param_3,plVar8 + 4), (char)uVar7 == '\0')) {
    *param_2 = plVar8;
    *(undefined1 *)(param_2 + 1) = 0;
  }
  else {
    if (param_1[1] == 0x276276276276276) {
                    // WARNING: Subroutine does not return
      FUN_14010ca90();
    }
    uStack_50 = 0;
    local_58 = param_1;
    plVar8 = (longlong *)FUN_140e361a4(0x68);
    plVar8[4] = 0;
    plVar8[5] = 0;
    plVar8[6] = 0;
    plVar8[7] = 0;
    lVar4 = param_3[1];
    plVar8[4] = *param_3;
    plVar8[5] = lVar4;
    lVar4 = param_3[3];
    plVar8[6] = param_3[2];
    plVar8[7] = lVar4;
    param_3[2] = 0;
    param_3[3] = 0xf;
    *(undefined1 *)param_3 = 0;
    plVar8[8] = 0;
    *(undefined1 *)(plVar8 + 0xc) = 0;
    *plVar8 = (longlong)plVar9;
    plVar8[1] = (longlong)plVar9;
    plVar8[2] = (longlong)plVar9;
    *(undefined2 *)(plVar8 + 3) = 0;
    uStack_50 = CONCAT44(uStack_3c,uStack_40);
    local_58 = local_48;
    plVar9 = FUN_1404841c0(param_1,(longlong *)&local_58,plVar8);
    *param_2 = plVar9;
    *(undefined1 *)(param_2 + 1) = 1;
  }
  return param_2;
}

/* [VA: 0x1404836b0 | MOBILeditForensic.exe.c:752421] */
void FUN_1404836b0(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001404836d6. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)(switchD_1412cd9d7::caseD_b.e_magic + *(uint *)(&DAT_1404838f0 + param_1 * 4)))();
  return;
}

/* [VA: 0x140483b10 | MOBILeditForensic.exe.c:752432] */
undefined8 * FUN_140483b10(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_140e361a4(8);
  if (puVar1 != (undefined8 *)0x0) {
    *puVar1 = 0;
    *param_1 = puVar1;
    return param_1;
  }
  *param_1 = 0;
  return param_1;
}

/* [VA: 0x140483bc0 | MOBILeditForensic.exe.c:752449] */
longlong * FUN_140483bc0(longlong *param_1)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x68);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  return param_1;
}

/* [VA: 0x140483c00 | MOBILeditForensic.exe.c:752467] */
undefined8 * FUN_140483c00(undefined8 *param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  *param_1 = param_2;
  param_1[1] = 0;
  uVar1 = FUN_140e361a4(0x68);
  param_1[1] = uVar1;
  return param_1;
}

/* [VA: 0x140483c40 | MOBILeditForensic.exe.c:752481] */
longlong * FUN_140483c40(longlong *param_1)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x68);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  return param_1;
}

/* [VA: 0x140483c90 | MOBILeditForensic.exe.c:752499] */
undefined8 * FUN_140483c90(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  longlong lVar7;
  
  *param_1 = 0;
  param_1[1] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  uVar4 = *param_3;
  *param_3 = 0;
  param_1[2] = uVar4;
  plVar5 = (longlong *)param_2[1];
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar5 + 1;
    lVar7 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar2 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  puVar6 = (undefined8 *)*param_3;
  if (puVar6 != (undefined8 *)0x0) {
    sqlite3_close(*puVar6);
    thunk_FUN_140e3676c(puVar6);
  }
  return param_1;
}

/* [VA: 0x140483d40 | MOBILeditForensic.exe.c:752548] */
undefined8 * FUN_140483d40(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_res10;
  undefined8 local_18;
  undefined8 local_10;
  
  local_18 = *param_2;
  local_10 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  local_res10 = 0;
  FUN_140483c90(param_1,&local_18,&local_res10);
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
    return param_1;
  }
  return param_1;
}

/* [VA: 0x140483df0 | MOBILeditForensic.exe.c:752591] */
void FUN_140483df0(longlong param_1)

{
  if (*(longlong *)(param_1 + 8) != 0) {
    FUN_140436c80((longlong *)(*(longlong *)(param_1 + 8) + 0x20));
  }
  if (*(void **)(param_1 + 8) != (void *)0x0) {
    thunk_FUN_140e3676c(*(void **)(param_1 + 8));
    return;
  }
  return;
}

/* [VA: 0x140483e50 | MOBILeditForensic.exe.c:752606] */
void FUN_140483e50(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)*param_1;
  if (puVar1 != (undefined8 *)0x0) {
    sqlite3_close(*puVar1);
    thunk_FUN_140e3676c(puVar1);
    return;
  }
  return;
}

/* [VA: 0x140483e80 | MOBILeditForensic.exe.c:752622] */
void FUN_140483e80(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  longlong lVar6;
  
  puVar4 = *(undefined8 **)(param_1 + 0x10);
  if (puVar4 != (undefined8 *)0x0) {
    sqlite3_close(*puVar4);
    thunk_FUN_140e3676c(puVar4);
  }
  plVar5 = *(longlong **)(param_1 + 8);
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar5 + 1;
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar2 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  return;
}

/* [VA: 0x140483f00 | MOBILeditForensic.exe.c:752661] */
undefined8 FUN_140483f00(undefined8 param_1,longlong param_2)

{
  FUN_1404836b0((longlong)*(char *)(param_2 + 0x20) + 1);
  return param_1;
}

/* [VA: 0x140483f30 | MOBILeditForensic.exe.c:752670] */
undefined8 FUN_140483f30(undefined8 param_1,longlong param_2)

{
  FUN_1404836b0((longlong)*(char *)(param_2 + 0x20) + 1);
  return param_1;
}

/* [VA: 0x140483f60 | MOBILeditForensic.exe.c:752679] */
longlong * FUN_140483f60(longlong *param_1,longlong *param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  if (param_1 != param_2) {
    pvVar1 = (void *)*param_1;
    if (pvVar1 != (void *)0x0) {
      pvVar2 = pvVar1;
      if ((0xfff < (ulonglong)(param_1[2] - (longlong)pvVar1)) &&
         (pvVar2 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar2);
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
    }
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
  }
  return param_1;
}

/* [VA: 0x140484000 | MOBILeditForensic.exe.c:752712] */
longlong FUN_140484000(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  undefined8 local_18 [3];
  
  plVar1 = FUN_140483470(param_1,local_18,param_2);
  return *plVar1 + 0x40;
}

/* [VA: 0x140484040 | MOBILeditForensic.exe.c:752724] */
void FUN_140484040(longlong param_1,undefined8 param_2)

{
  longlong *plVar1;
  undefined8 local_res10 [3];
  
  plVar1 = *(longlong **)(param_1 + 0x38);
  local_res10[0] = param_2;
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x10))(plVar1,local_res10);
    return;
  }
                    // WARNING: Subroutine does not return
  std::_Xbad_function_call();
}

/* [VA: 0x140484070 | MOBILeditForensic.exe.c:752742] */
void FUN_140484070(undefined8 param_1,undefined8 *param_2)

{
  if (param_2 != (undefined8 *)0x0) {
    sqlite3_close(*param_2);
    thunk_FUN_140e3676c(param_2);
  }
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:752754] */
// Library Function - Single Match
//  public: void * __ptr64 __cdecl
// Concurrency::details::ContextBase::CancellationBeaconStack::CancellationBeaconNode::`scalar
// deleting destructor'(unsigned int) __ptr64
// 
// Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release

void * __thiscall
Concurrency::details::ContextBase::CancellationBeaconStack::CancellationBeaconNode::
_scalar_deleting_destructor_(CancellationBeaconNode *this,uint param_1)

{
  sqlite3_close(*(undefined8 *)this);
  if ((param_1 & 1) != 0) {
    thunk_FUN_140e3676c(this);
  }
  return this;
}

/* [VA: 0x1404840e0 | MOBILeditForensic.exe.c:752775] */
void FUN_1404840e0(longlong *param_1)

{
  longlong lVar1;
  
  lVar1 = FUN_140e361a4(0x68);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  return;
}

/* [VA: 0x140484110 | MOBILeditForensic.exe.c:752791] */
void FUN_140484110(undefined8 param_1,longlong param_2)

{
  FUN_1404836b0((longlong)*(char *)(param_2 + 0x20) + 1);
  return;
}

/* [VA: 0x140484140 | MOBILeditForensic.exe.c:752800] */
void FUN_140484140(longlong param_1)

{
  if (*(longlong *)(param_1 + 8) != 0x276276276276276) {
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x1404841c0 | MOBILeditForensic.exe.c:752812] */
longlong * FUN_1404841c0(longlong *param_1,longlong *param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  
  param_1[1] = param_1[1] + 1;
  plVar2 = (longlong *)*param_1;
  plVar6 = (longlong *)*param_2;
  param_3[1] = (longlong)plVar6;
  if (plVar6 == plVar2) {
    *plVar2 = (longlong)param_3;
    plVar2[1] = (longlong)param_3;
    plVar2[2] = (longlong)param_3;
    *(undefined1 *)(param_3 + 3) = 1;
    return param_3;
  }
  if ((int)param_2[1] == 0) {
    plVar6[2] = (longlong)param_3;
    if (plVar6 == (longlong *)plVar2[2]) {
      plVar2[2] = (longlong)param_3;
    }
  }
  else {
    *plVar6 = (longlong)param_3;
    if (plVar6 == (longlong *)*plVar2) {
      *plVar2 = (longlong)param_3;
    }
  }
  cVar1 = *(char *)(param_3[1] + 0x18);
  plVar6 = param_3;
  do {
    if (cVar1 != '\0') {
      *(undefined1 *)(plVar2[1] + 0x18) = 1;
      return param_3;
    }
    plVar7 = (longlong *)plVar6[1];
    lVar3 = *(longlong *)plVar7[1];
    if (plVar7 == (longlong *)lVar3) {
      lVar3 = ((longlong *)plVar7[1])[2];
      if (*(char *)(lVar3 + 0x18) == '\0') {
        *(undefined1 *)(plVar7 + 3) = 1;
        *(undefined1 *)(lVar3 + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar6 = *(longlong **)(plVar6[1] + 8);
      }
      else {
        plVar8 = (longlong *)plVar7[2];
        if (plVar6 == plVar8) {
          plVar7[2] = *plVar8;
          if (*(char *)(*plVar8 + 0x19) == '\0') {
            *(longlong **)(*plVar8 + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == (longlong *)*(longlong *)(*param_1 + 8)) {
            *(longlong **)(*param_1 + 8) = plVar8;
          }
          else {
            plVar6 = (longlong *)plVar7[1];
            if (plVar7 == (longlong *)*plVar6) {
              *plVar6 = (longlong)plVar8;
            }
            else {
              plVar6[2] = (longlong)plVar8;
            }
          }
          *plVar8 = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar6 = plVar7;
        }
        *(undefined1 *)(plVar6[1] + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar7 = *(longlong **)(plVar6[1] + 8);
        plVar8 = (longlong *)*plVar7;
        *plVar7 = plVar8[2];
        if (*(char *)(plVar8[2] + 0x19) == '\0') {
          *(longlong **)(plVar8[2] + 8) = plVar7;
        }
        plVar8[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*param_1 + 8)) {
          *(longlong **)(*param_1 + 8) = plVar8;
          plVar8[2] = (longlong)plVar7;
        }
        else {
          plVar4 = (longlong *)plVar7[1];
          if (plVar7 == (longlong *)plVar4[2]) {
            plVar4[2] = (longlong)plVar8;
            plVar8[2] = (longlong)plVar7;
          }
          else {
            *plVar4 = (longlong)plVar8;
            plVar8[2] = (longlong)plVar7;
          }
        }
LAB_1404843fd:
        plVar7[1] = (longlong)plVar8;
      }
    }
    else {
      if (*(char *)(lVar3 + 0x18) != '\0') {
        plVar8 = (longlong *)*plVar7;
        if (plVar6 == plVar8) {
          *plVar7 = plVar8[2];
          if (*(char *)(plVar8[2] + 0x19) == '\0') {
            *(longlong **)(plVar8[2] + 8) = plVar7;
          }
          plVar8[1] = plVar7[1];
          if (plVar7 == (longlong *)*(longlong *)(*param_1 + 8)) {
            *(longlong **)(*param_1 + 8) = plVar8;
          }
          else {
            puVar5 = (undefined8 *)plVar7[1];
            if (plVar7 == (longlong *)puVar5[2]) {
              puVar5[2] = plVar8;
            }
            else {
              *puVar5 = plVar8;
            }
          }
          plVar8[2] = (longlong)plVar7;
          plVar7[1] = (longlong)plVar8;
          plVar6 = plVar7;
        }
        *(undefined1 *)(plVar6[1] + 0x18) = 1;
        *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
        plVar7 = *(longlong **)(plVar6[1] + 8);
        plVar8 = (longlong *)plVar7[2];
        plVar7[2] = *plVar8;
        if (*(char *)(*plVar8 + 0x19) == '\0') {
          *(longlong **)(*plVar8 + 8) = plVar7;
        }
        plVar8[1] = plVar7[1];
        if (plVar7 == *(longlong **)(*param_1 + 8)) {
          *(longlong **)(*param_1 + 8) = plVar8;
        }
        else {
          puVar5 = (undefined8 *)plVar7[1];
          if (plVar7 == (longlong *)*puVar5) {
            *puVar5 = plVar8;
          }
          else {
            puVar5[2] = plVar8;
          }
        }
        *plVar8 = (longlong)plVar7;
        goto LAB_1404843fd;
      }
      *(undefined1 *)(plVar7 + 3) = 1;
      *(undefined1 *)(lVar3 + 0x18) = 1;
      *(undefined1 *)(*(longlong *)(plVar6[1] + 8) + 0x18) = 0;
      plVar6 = *(longlong **)(plVar6[1] + 8);
    }
    cVar1 = *(char *)(plVar6[1] + 0x18);
  } while( true );
}

/* [VA: 0x140484480 | MOBILeditForensic.exe.c:752976] */
void FUN_140484480(longlong *param_1)

{
  FUN_14043b670(param_1);
  *(undefined1 *)(param_1 + 4) = 0xff;
  return;
}

/* [VA: 0x140484540 | MOBILeditForensic.exe.c:752986] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_140484540(longlong param_1,undefined8 *param_2,longlong *param_3,longlong param_4)

{
  undefined8 *puVar1;
  char cVar2;
  longlong lVar3;
  longlong *plVar4;
  int iVar5;
  ulonglong uVar6;
  longlong extraout_RAX;
  void *pvVar7;
  longlong *plVar8;
  undefined8 uVar9;
  size_t sVar10;
  undefined1 auStack_f8 [32];
  undefined8 local_d8;
  undefined8 local_c8;
  void *local_c0;
  undefined8 local_b8;
  longlong local_b0;
  longlong *local_a8;
  undefined8 local_a0 [2];
  longlong local_90 [5];
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong local_50;
  ulonglong local_48;
  
  uVar6 = DAT_143526600 ^ (ulonglong)auStack_f8;
  local_a8 = param_3;
  local_48 = uVar6;
  if ((*(longlong **)(param_1 + 0x10) == (longlong *)0x0) ||
     (lVar3 = **(longlong **)(param_1 + 0x10), lVar3 == 0)) {
    plVar8 = (longlong *)param_3[7];
    if (plVar8 == (longlong *)0x0) goto LAB_1404847cc;
    uVar6 = (**(code **)(*plVar8 + 0x20))(plVar8,plVar8 != param_3);
  }
  else {
    puVar1 = param_2 + 2;
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (undefined8 *)*param_2;
    }
    local_d8 = 0;
    uVar6 = sqlite3_prepare_v2(lVar3,param_2,*(undefined4 *)puVar1,&local_c8);
    if ((int)uVar6 == 0) {
      uVar6 = sqlite3_column_count(local_c8);
      if (0 < (int)uVar6) {
        iVar5 = sqlite3_step(local_c8);
        do {
          if (iVar5 != 100) {
            uVar9 = sqlite3_finalize(local_c8);
            plVar8 = (longlong *)param_3[7];
            if (plVar8 != (longlong *)0x0) {
              uVar9 = (**(code **)(*plVar8 + 0x20))(plVar8,plVar8 != param_3);
              param_3[7] = 0;
            }
            return CONCAT71((int7)((ulonglong)uVar9 >> 8),1);
          }
          local_c0 = (void *)0x0;
          local_b8 = 0;
          local_c0 = (void *)FUN_140e361a4(0x68);
          *(void **)local_c0 = local_c0;
          *(void **)((longlong)local_c0 + 8) = local_c0;
          *(void **)((longlong)local_c0 + 0x10) = local_c0;
          *(undefined2 *)((longlong)local_c0 + 0x18) = 0x101;
          iVar5 = 0;
          do {
            FUN_140484d70(local_90,local_c8,iVar5);
            pvVar7 = (void *)sqlite3_column_name(local_c8,iVar5);
            local_68 = (void *)0x0;
            uStack_60 = 0;
            local_58 = 0;
            local_50 = 0;
            sVar10 = 0xffffffffffffffff;
            do {
              sVar10 = sVar10 + 1;
            } while (*(char *)((longlong)pvVar7 + sVar10) != '\0');
            FUN_1400ff800(&local_68,pvVar7,sVar10);
            plVar8 = FUN_140483470((longlong *)&local_c0,local_a0,(longlong *)&local_68);
            local_b0 = *plVar8 + 0x40;
            FUN_1404836b0((longlong)*(char *)(extraout_RAX + 0x20) + 1);
            if (0xf < local_50) {
              pvVar7 = local_68;
              if ((0xfff < local_50 + 1) &&
                 (pvVar7 = *(void **)((longlong)local_68 + -8),
                 0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar7);
            }
            local_58 = 0;
            local_50 = 0xf;
            local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
            FUN_14043b670(local_90);
            iVar5 = iVar5 + 1;
          } while (iVar5 < (int)uVar6);
          plVar8 = (longlong *)param_3[7];
          local_b0 = param_4;
          if (plVar8 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
            std::_Xbad_function_call();
          }
          (**(code **)(*plVar8 + 0x10))(plVar8,&local_b0,&local_c0);
          cVar2 = *(char *)((longlong)*(longlong **)((longlong)local_c0 + 8) + 0x19);
          plVar8 = *(longlong **)((longlong)local_c0 + 8);
          while (cVar2 == '\0') {
            FUN_1404219c0(&local_c0,&local_c0,(longlong *)plVar8[2]);
            plVar4 = (longlong *)*plVar8;
            FUN_140436c80(plVar8 + 4);
            thunk_FUN_140e3676c(plVar8);
            plVar8 = plVar4;
            cVar2 = *(char *)((longlong)plVar4 + 0x19);
          }
          thunk_FUN_140e3676c(local_c0);
          iVar5 = sqlite3_step(local_c8);
        } while( true );
      }
    }
    plVar8 = (longlong *)param_3[7];
    if (plVar8 == (longlong *)0x0) goto LAB_1404847cc;
    uVar6 = (**(code **)(*plVar8 + 0x20))(plVar8,plVar8 != param_3);
  }
  param_3[7] = 0;
LAB_1404847cc:
  return uVar6 & 0xffffffffffffff00;
}

/* [VA: 0x140484800 | MOBILeditForensic.exe.c:753119] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_140484800(undefined8 *param_1,undefined8 *param_2,undefined8 param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  char cVar6;
  void *pvVar7;
  undefined1 auStack_88 [32];
  undefined8 *local_68;
  undefined8 local_60;
  undefined8 uStack_58;
  void *local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  ulonglong uStack_30;
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_88;
  uStack_40 = 0;
  local_38 = 0;
  uStack_30 = 0xf;
  local_48 = (void *)0x0;
  local_68 = param_2;
  cVar6 = (**(code **)(*(longlong *)*param_2 + 0x10))((longlong *)*param_2,param_3,&local_48);
  lVar4 = param_2[1];
  if (cVar6 == '\0') {
    local_68 = (undefined8 *)0x0;
    if (lVar4 != 0) {
      LOCK();
      *(int *)(lVar4 + 8) = *(int *)(lVar4 + 8) + 1;
      UNLOCK();
    }
    local_60 = *param_2;
    uStack_58 = param_2[1];
    FUN_140483c90(param_1,&local_60,&local_68);
    if (0xf < uStack_30) {
      pvVar7 = local_48;
      if ((0xfff < uStack_30 + 1) &&
         (pvVar7 = *(void **)((longlong)local_48 + -8),
         0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    local_38 = 0;
    uStack_30 = 0xf;
    local_48 = (void *)((ulonglong)local_48 & 0xffffffffffffff00);
    plVar5 = (longlong *)param_2[1];
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar5 + 1;
      lVar4 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)*plVar5)(plVar5);
        LOCK();
        piVar2 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar5 + 8))(plVar5);
        }
      }
    }
  }
  else {
    if (lVar4 != 0) {
      LOCK();
      *(int *)(lVar4 + 8) = *(int *)(lVar4 + 8) + 1;
      UNLOCK();
    }
    local_60 = *param_2;
    uStack_58 = param_2[1];
    FUN_140484a00(param_1,&local_60,&local_48);
    if (0xf < uStack_30) {
      pvVar7 = local_48;
      if ((0xfff < uStack_30 + 1) &&
         (pvVar7 = *(void **)((longlong)local_48 + -8),
         0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    local_38 = 0;
    uStack_30 = 0xf;
    local_48 = (void *)((ulonglong)local_48 & 0xffffffffffffff00);
    plVar5 = (longlong *)param_2[1];
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar5 + 1;
      lVar4 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)*plVar5)(plVar5);
        LOCK();
        piVar2 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar5 + 8))(plVar5);
        }
      }
    }
  }
  return param_1;
}

/* [VA: 0x140484a00 | MOBILeditForensic.exe.c:753239] */
undefined8 * FUN_140484a00(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  ulonglong *puVar1;
  int *piVar2;
  longlong *plVar3;
  ulonglong uVar4;
  longlong *plVar5;
  longlong lVar6;
  int iVar7;
  undefined8 *_Dst;
  undefined8 *puVar8;
  undefined8 *local_res18 [2];
  undefined8 local_50;
  undefined8 local_48;
  
  puVar8 = (undefined8 *)0x0;
  local_res18[0] = (undefined8 *)FUN_140e361a4(8);
  if (local_res18[0] != (undefined8 *)0x0) {
    *local_res18[0] = 0;
    puVar8 = local_res18[0];
  }
  puVar1 = param_3 + 2;
  uVar4 = *puVar1;
  _Dst = (undefined8 *)sqlite3_malloc(uVar4 & 0xffffffff);
  if (_Dst == (undefined8 *)0x0) {
    if (param_2[1] != 0) {
      LOCK();
      piVar2 = (int *)(param_2[1] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    local_50 = *param_2;
    local_48 = param_2[1];
    local_res18[0] = _Dst;
    FUN_140483c90(param_1,&local_50,local_res18);
    if (puVar8 != (undefined8 *)0x0) {
      sqlite3_close(*puVar8);
      thunk_FUN_140e3676c(puVar8);
    }
    plVar5 = (longlong *)param_2[1];
    if (plVar5 == (longlong *)0x0) {
      return param_1;
    }
    LOCK();
    plVar3 = plVar5 + 1;
    lVar6 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar6 != 1) {
      return param_1;
    }
    (**(code **)*plVar5)(plVar5);
    LOCK();
    piVar2 = (int *)((longlong)plVar5 + 0xc);
    iVar7 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar7 != 1) {
      return param_1;
    }
    (**(code **)(*plVar5 + 8))(plVar5);
    return param_1;
  }
  if (0xf < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  memcpy(_Dst,param_3,*puVar1);
  iVar7 = sqlite3_open(":memory:",puVar8);
  if (iVar7 == 0) {
    if ((0x13 < (longlong)uVar4) && (iVar7 = memcmp(_Dst,"SQLite format 3",0xf), iVar7 == 0)) {
      *(undefined2 *)((longlong)_Dst + 0x12) = 0x101;
    }
    iVar7 = sqlite3_deserialize(*puVar8,&DAT_141ce7294,_Dst,uVar4,uVar4,3);
    if (iVar7 == 0) {
      if (param_2[1] != 0) {
        LOCK();
        piVar2 = (int *)(param_2[1] + 8);
        *piVar2 = *piVar2 + 1;
        UNLOCK();
      }
      local_50 = *param_2;
      local_48 = param_2[1];
      local_res18[0] = puVar8;
      FUN_140483c90(param_1,&local_50,local_res18);
      goto LAB_140484c3c;
    }
    sqlite3_free(_Dst);
    local_res18[0] = (undefined8 *)0x0;
    if (param_2[1] != 0) {
      LOCK();
      piVar2 = (int *)(param_2[1] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    local_50 = *param_2;
    local_48 = param_2[1];
    FUN_140483c90(param_1,&local_50,local_res18);
  }
  else {
    sqlite3_free(_Dst);
    local_res18[0] = (undefined8 *)0x0;
    if (param_2[1] != 0) {
      LOCK();
      piVar2 = (int *)(param_2[1] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    local_50 = *param_2;
    local_48 = param_2[1];
    FUN_140483c90(param_1,&local_50,local_res18);
    if (puVar8 == (undefined8 *)0x0) goto LAB_140484c3c;
  }
  sqlite3_close(*puVar8);
  thunk_FUN_140e3676c(puVar8);
LAB_140484c3c:
  FUN_140436dd0((longlong)param_2);
  return param_1;
}

/* [VA: 0x140484c70 | MOBILeditForensic.exe.c:753361] */
longlong FUN_140484c70(longlong param_1)

{
  longlong *plVar1;
  uint7 uVar2;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  uVar2 = (uint7)((ulonglong)plVar1 >> 8);
  if ((plVar1 != (longlong *)0x0) && (*plVar1 != 0)) {
    return CONCAT71(uVar2,1);
  }
  return (ulonglong)uVar2 << 8;
}

/* [VA: 0x140484c90 | MOBILeditForensic.exe.c:753377] */
undefined8 * FUN_140484c90(longlong param_1,undefined8 *param_2)

{
  void *pvVar1;
  size_t sVar2;
  
  if ((*(longlong **)(param_1 + 0x10) != (longlong *)0x0) && (**(longlong **)(param_1 + 0x10) != 0))
  {
    pvVar1 = (void *)sqlite3_errmsg();
    sVar2 = 0xffffffffffffffff;
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    do {
      sVar2 = sVar2 + 1;
    } while (*(char *)((longlong)pvVar1 + sVar2) != '\0');
    FUN_1400ff800(param_2,pvVar1,sVar2);
    return param_2;
  }
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0xd;
  param_2[3] = 0xf;
  *param_2 = 0x6f20746f6e204244;
  *(undefined4 *)(param_2 + 1) = 0x656e6570;
  *(undefined1 *)((longlong)param_2 + 0xc) = 100;
  *(undefined1 *)((longlong)param_2 + 0xd) = 0;
  return param_2;
}

/* [VA: 0x140484d70 | MOBILeditForensic.exe.c:753410] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_140484d70(longlong *param_1,undefined8 param_2,undefined4 param_3)

{
  int iVar1;
  longlong lVar2;
  void *_Src;
  void *pvVar3;
  ulonglong _Size;
  void *_Dst;
  size_t sVar4;
  undefined1 auStack_88 [40];
  longlong *local_60;
  longlong local_58;
  longlong lStack_50;
  longlong local_48;
  longlong lStack_40;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStack_88;
  pvVar3 = (void *)0x0;
  local_60 = param_1;
  iVar1 = sqlite3_column_type(param_2,param_3);
  if (iVar1 == 1) {
    lVar2 = sqlite3_column_int64(param_2,param_3);
    *param_1 = lVar2;
    *(undefined1 *)(param_1 + 4) = 0;
  }
  else if (iVar1 == 2) {
    lVar2 = sqlite3_column_double(param_2,param_3);
    *param_1 = lVar2;
    *(undefined1 *)(param_1 + 4) = 1;
  }
  else if (iVar1 == 3) {
    pvVar3 = (void *)sqlite3_column_text(param_2,param_3);
    local_58 = 0;
    lStack_50 = 0;
    sVar4 = 0xffffffffffffffff;
    local_48 = 0;
    lStack_40 = 0;
    do {
      sVar4 = sVar4 + 1;
    } while (*(char *)((longlong)pvVar3 + sVar4) != '\0');
    FUN_1400ff800(&local_58,pvVar3,sVar4);
    *param_1 = local_58;
    param_1[1] = lStack_50;
    param_1[2] = local_48;
    param_1[3] = lStack_40;
    *(undefined1 *)(param_1 + 4) = 2;
  }
  else if (iVar1 == 4) {
    iVar1 = sqlite3_column_bytes(param_2,param_3);
    lVar2 = sqlite3_column_blob(param_2,param_3);
    _Src = (void *)sqlite3_column_blob(param_2,param_3);
    _Size = (iVar1 + lVar2) - (longlong)_Src;
    _Dst = pvVar3;
    if (_Size != 0) {
      if (0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
        FUN_1400e35b0();
      }
      if (_Size < 0x1000) {
        _Dst = (void *)FUN_140e361a4(_Size);
      }
      else {
        if (_Size + 0x27 <= _Size) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar2 = FUN_140e361a4(_Size + 0x27);
        if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        _Dst = (void *)(lVar2 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)_Dst - 8) = lVar2;
      }
      pvVar3 = (void *)((longlong)_Dst + _Size);
      memmove(_Dst,_Src,_Size);
    }
    param_1[1] = (longlong)pvVar3;
    param_1[2] = (longlong)pvVar3;
    *param_1 = (longlong)_Dst;
    *(undefined1 *)(param_1 + 4) = 3;
  }
  else {
    *param_1 = 0;
    *(undefined1 *)(param_1 + 4) = 0;
  }
  return (longlong *)(local_38 ^ (ulonglong)auStack_88);
}

/* [VA: 0x140484ff0 | MOBILeditForensic.exe.c:753505] */
ulonglong * FUN_140484ff0(ulonglong *param_1,void *param_2,void *param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong _Size;
  ulonglong uVar5;
  ulonglong *_Dst;
  
  uVar4 = 0;
  uVar5 = 0xf;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  if (param_2 == param_3) {
    *(undefined1 *)param_1 = 0;
    return param_1;
  }
  _Size = (longlong)param_3 - (longlong)param_2;
  if (0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (_Size < 0x10) goto LAB_1404850c0;
  uVar5 = _Size | 0xf;
  if (uVar5 < 0x8000000000000000) {
    if (uVar5 < 0x16) {
      uVar5 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar5 + 1);
    if (puVar1 != (undefined1 *)0x0) {
      if ((undefined1 *)0xfff < puVar1) {
        puVar2 = (undefined1 *)(uVar5 + 0x28);
        if (puVar2 <= puVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_140485066;
      }
      uVar4 = FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    uVar5 = 0x7fffffffffffffff;
    puVar2 = &DAT_8000000000000027;
LAB_140485066:
    lVar3 = FUN_140e361a4((size_t)puVar2);
    if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    uVar4 = lVar3 + 0x27U & 0xffffffffffffffe0;
    *(longlong *)(uVar4 - 8) = lVar3;
  }
  *param_1 = uVar4;
  param_1[3] = uVar5;
LAB_1404850c0:
  _Dst = param_1;
  if (0xf < uVar5) {
    _Dst = (ulonglong *)*param_1;
  }
  memmove(_Dst,param_2,_Size);
  param_1[2] = _Size;
  *(undefined1 *)((longlong)_Dst + _Size) = 0;
  return param_1;
}

/* [VA: 0x140485120 | MOBILeditForensic.exe.c:753577] */
void FUN_140485120(ulonglong *param_1,void *param_2,undefined8 param_3,ulonglong param_4)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  ulonglong uVar3;
  ulonglong *puVar4;
  ulonglong uVar5;
  ulonglong *_Dst;
  
  puVar4 = (ulonglong *)0x0;
  param_1[3] = 0xf;
  param_1[2] = 0;
  if (0x7fffffffffffffff < param_4) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  _Dst = param_1;
  if (param_4 < 0x10) goto LAB_1404851f6;
  uVar5 = param_4 | 0xf;
  if (uVar5 < 0x8000000000000000) {
    if (uVar5 < 0x16) {
      uVar5 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar5 + 1);
    if (puVar1 != (undefined1 *)0x0) {
      if ((undefined1 *)0xfff < puVar1) {
        puVar2 = (undefined1 *)(uVar5 + 0x28);
        if (puVar2 <= puVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_14048518c;
      }
      puVar4 = (ulonglong *)FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    puVar2 = &DAT_8000000000000027;
    uVar5 = 0x7fffffffffffffff;
LAB_14048518c:
    uVar3 = FUN_140e361a4((size_t)puVar2);
    if (uVar3 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    puVar4 = (ulonglong *)(uVar3 + 0x27 & 0xffffffffffffffe0);
    puVar4[-1] = uVar3;
  }
  *param_1 = (ulonglong)puVar4;
  param_1[3] = uVar5;
  if (0xf < uVar5) {
    _Dst = puVar4;
  }
LAB_1404851f6:
  memmove(_Dst,param_2,param_4);
  param_1[2] = param_4;
  *(undefined1 *)((longlong)_Dst + param_4) = 0;
  return;
}

/* [VA: 0x140485240 | MOBILeditForensic.exe.c:753640] */
longlong FUN_140485240(void *param_1,size_t param_2,void *param_3)

{
  memmove(param_3,param_1,param_2);
  return param_2 + (longlong)param_3;
}

/* [VA: 0x140485270 | MOBILeditForensic.exe.c:753649] */
longlong FUN_140485270(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x140485390 | MOBILeditForensic.exe.c:753658] */
void FUN_140485390(longlong param_1,longlong param_2,byte param_3,undefined4 *param_4)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  uVar2 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  *(undefined4 *)(uVar2 + 0x10 + param_1) = *param_4;
  *puVar1 = (ulonglong)param_3 << 0x3c | *puVar1 & 0xfffffffffffffff;
  if (param_2 + 1U < 2) {
    puVar1[1] = uVar2 + 4 & 0xfffffffffffffff;
  }
  return;
}

/* [VA: 0x1404853f0 | MOBILeditForensic.exe.c:753676] */
void FUN_1404853f0(longlong param_1,longlong param_2,byte param_3,undefined8 *param_4)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  uVar2 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  *(undefined8 *)(uVar2 + 0x10 + param_1) = *param_4;
  *puVar1 = (ulonglong)param_3 << 0x3c | *puVar1 & 0xfffffffffffffff;
  if (param_2 + 1U < 2) {
    puVar1[1] = uVar2 + 8 & 0xfffffffffffffff;
  }
  return;
}

/* [VA: 0x140485490 | MOBILeditForensic.exe.c:753694] */
longlong * FUN_140485490(longlong *param_1,void *param_2,longlong param_3,void *param_4)

{
  memmove(param_4,param_2,param_3 - (longlong)param_2);
  *param_1 = (param_3 - (longlong)param_2) + (longlong)param_4;
  return param_1;
}

/* [VA: 0x140485500 | MOBILeditForensic.exe.c:753704] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *
FUN_140485500(undefined8 *param_1,longlong *param_2,undefined4 *param_3,undefined8 *param_4)

{
  longlong lVar1;
  ulonglong uVar2;
  byte bVar3;
  ulonglong uVar4;
  undefined1 auStack_208 [36];
  undefined4 local_1e4;
  longlong local_1d8;
  ulonglong *puStack_1d0;
  undefined8 *local_1c8;
  longlong local_1b8;
  longlong lStack_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined ***local_198;
  longlong local_190;
  ulonglong *puStack_188;
  undefined8 local_180;
  ulonglong local_178 [2];
  undefined4 local_168;
  undefined1 local_164 [12];
  undefined **local_158;
  undefined1 *local_150;
  longlong local_148;
  undefined8 local_140;
  undefined8 *local_138;
  undefined1 local_130 [264];
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_208;
  uVar2 = 0;
  local_168 = *param_3;
  local_178[0] = 0x1000000000000000;
  local_164._0_8_ = *param_4;
  local_178[1] = 0x4000000000000004;
  local_1d8 = 2;
  puStack_1d0 = local_178;
  lVar1 = param_2[1];
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  local_1e4 = 2;
  uVar4 = uVar2;
  do {
    bVar3 = (byte)(local_178[uVar4] >> 0x3c);
    if (bVar3 == 0xc) {
      uVar2 = uVar2 + *(longlong *)(local_164 + (local_178[uVar4] & 0xfffffffffffffff) + 4);
    }
    else if (bVar3 == 0xb) {
      uVar2 = uVar2 + 0x20;
    }
    else {
      uVar2 = uVar2 + 8;
    }
    uVar4 = uVar4 + 1;
  } while (uVar4 < 2);
  local_1c8 = param_1;
  if ((ulonglong)param_1[3] < lVar1 + uVar2) {
    FUN_14030e560(param_1,lVar1 + uVar2);
    param_1[2] = 0;
  }
  local_150 = local_130;
  local_148 = 0;
  local_140 = 0x100;
  local_158 = std::_Fmt_iterator_buffer<>::vftable;
  local_1b8 = *param_2;
  lStack_1b0 = param_2[1];
  local_1a8 = 0;
  uStack_1a0 = 0;
  local_198 = &local_158;
  local_190 = local_1d8;
  puStack_188 = puStack_1d0;
  local_180 = 0;
  local_1d8 = *param_2;
  puStack_1d0 = (ulonglong *)param_2[1];
  local_138 = param_1;
  FUN_1404290e0(&local_1d8,&local_1b8);
  FUN_14043c350((longlong)&local_158);
  local_158 = std::_Fmt_iterator_buffer<>::vftable;
  if (local_148 != 0) {
    FUN_14043c350((longlong)&local_158);
  }
  return param_1;
}

/* [VA: 0x140485730 | MOBILeditForensic.exe.c:753798] */
undefined8 * FUN_140485730(undefined8 *param_1,undefined4 *param_2,undefined8 *param_3)

{
  param_1[1] = 0;
  *param_1 = 0;
  *(undefined4 *)(param_1 + 2) = *param_2;
  *param_1 = 0x1000000000000000;
  param_1[1] = 4;
  *(undefined8 *)((longlong)param_1 + 0x14) = *param_3;
  param_1[1] = param_1[1] & 0xfffffffffffffff;
  param_1[1] = param_1[1] | 0x4000000000000000;
  return param_1;
}

/* [VA: 0x1404857c0 | MOBILeditForensic.exe.c:753814] */
undefined8 * FUN_1404857c0(undefined8 *param_1,undefined4 *param_2,undefined8 *param_3)

{
  param_1[1] = 0;
  *param_1 = 0;
  *(undefined4 *)(param_1 + 2) = *param_2;
  *param_1 = 0x1000000000000000;
  param_1[1] = 4;
  *(undefined8 *)((longlong)param_1 + 0x14) = *param_3;
  param_1[1] = param_1[1] & 0xfffffffffffffff | 0x4000000000000000;
  return param_1;
}

/* [VA: 0x140485810 | MOBILeditForensic.exe.c:753829] */
void FUN_140485810(undefined8 *param_1)

{
  if (param_1[1] != 0) {
    (*(code *)*param_1)();
  }
  return;
}

/* [VA: 0x140485830 | MOBILeditForensic.exe.c:753840] */
void FUN_140485830(undefined8 *param_1)

{
  if (param_1[1] != 0) {
    (*(code *)*param_1)();
  }
  return;
}

/* [VA: 0x140485850 | MOBILeditForensic.exe.c:753851] */
void FUN_140485850(undefined8 *param_1)

{
  if (param_1[1] != 0) {
    (*(code *)*param_1)();
  }
  return;
}

/* [VA: 0x1404858f0 | MOBILeditForensic.exe.c:753862] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling

undefined1 *
FUN_1404858f0(undefined1 *param_1,int param_2,undefined8 *param_3,undefined8 *param_4,char *param_5)

{
  longlong lVar1;
  void *pvVar2;
  int iVar3;
  longlong lVar4;
  char *pcVar5;
  longlong lVar6;
  ulonglong uVar7;
  void *pvVar8;
  byte bVar9;
  int iVar10;
  ulonglong uVar11;
  undefined1 *puVar12;
  undefined1 auStack_2c8 [32];
  undefined8 *local_2a8;
  char **local_298;
  int local_290 [2];
  char *local_288;
  undefined8 uStack_280;
  undefined8 local_278;
  undefined8 uStack_270;
  int local_268;
  undefined4 local_264;
  char *local_258;
  undefined8 uStack_250;
  undefined8 *local_248;
  undefined8 *local_240;
  char **ppcStack_238;
  code *local_230;
  longlong local_228;
  char *local_218;
  undefined8 uStack_210;
  undefined8 local_208;
  undefined8 uStack_200;
  undefined ***local_1f8;
  undefined8 local_1f0;
  char **ppcStack_1e8;
  undefined8 local_1e0;
  char *local_1d8 [2];
  int local_1c8;
  undefined4 uStack_1c4;
  undefined4 uStack_1c0;
  undefined4 uStack_1bc;
  undefined8 local_1b8;
  undefined8 uStack_1b0;
  undefined8 local_1a8;
  ulonglong uStack_1a0;
  undefined **local_198;
  undefined1 *local_190;
  longlong local_188;
  undefined8 local_180;
  char **local_178;
  undefined1 local_170 [264];
  undefined8 local_68;
  undefined8 uStack_60;
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStack_2c8;
  lVar6 = 0;
  local_264 = 0;
  local_298 = (char **)param_1;
  local_268 = param_2;
  local_248 = param_4;
  OPENSSL_init_crypto(4,0);
  lVar4 = EVP_CIPHER_CTX_new();
  local_230 = EVP_CIPHER_CTX_free;
  local_228 = lVar4;
  if (lVar4 == 0) {
    uStack_280 = 0;
    pcVar5 = (char *)FUN_140e361a4(0x20);
    builtin_strncpy(pcVar5,"EVP_CIPHER_CTX_new",0x13);
    *param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0xf;
    param_1[8] = 0;
    *(char **)(param_1 + 0x28) = pcVar5;
    *(undefined8 *)(param_1 + 0x30) = uStack_280;
    *(undefined8 *)(param_1 + 0x38) = 0x12;
    *(undefined8 *)(param_1 + 0x40) = 0x1f;
    return param_1;
  }
  local_240 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    local_240 = (undefined8 *)*param_3;
  }
  if (0xf < (ulonglong)param_4[3]) {
    local_248 = (undefined8 *)*param_4;
  }
  local_258 = param_5;
  if (0xf < *(ulonglong *)(param_5 + 0x18)) {
    local_258 = *(char **)param_5;
  }
  if (param_2 == 0) {
    lVar1 = param_3[2];
    if (lVar1 == 0x10) {
      lVar6 = EVP_aes_128_gcm();
    }
    else if (lVar1 == 0x18) {
      lVar6 = EVP_aes_192_gcm();
    }
    else if (lVar1 == 0x20) {
      lVar6 = EVP_aes_256_gcm();
    }
    uVar11 = *(ulonglong *)(param_5 + 0x10);
LAB_140485ab9:
    if (uVar11 < 0x10) {
      iVar10 = -1;
    }
    else {
      iVar10 = (int)uVar11 + -0x10;
    }
  }
  else if (param_2 == 1) {
    lVar1 = param_3[2];
    if (lVar1 == 0x10) {
      lVar6 = EVP_aes_128_cbc();
      iVar10 = (int)*(undefined8 *)(param_5 + 0x10);
    }
    else if (lVar1 == 0x18) {
      lVar6 = EVP_aes_192_cbc();
      iVar10 = (int)*(undefined8 *)(param_5 + 0x10);
    }
    else if (lVar1 == 0x20) {
      lVar6 = EVP_aes_256_cbc();
      iVar10 = (int)*(undefined8 *)(param_5 + 0x10);
    }
    else {
      iVar10 = (int)*(undefined8 *)(param_5 + 0x10);
    }
  }
  else {
    uVar11 = *(ulonglong *)(param_5 + 0x10);
    iVar10 = (int)uVar11;
    if (param_2 == 0) goto LAB_140485ab9;
  }
  if (iVar10 < 0) {
    uStack_280 = 0;
    local_288 = (char *)FUN_140e361a4(0x20);
    local_278 = 0x14;
    uStack_270 = 0x1f;
    builtin_strncpy(local_288,"ciphertext too small",0x15);
    *param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0xf;
    param_1[8] = 0;
    *(char **)(param_1 + 0x28) = local_288;
    *(undefined8 *)(param_1 + 0x30) = uStack_280;
    *(undefined4 *)(param_1 + 0x38) = 0x14;
    *(undefined4 *)(param_1 + 0x3c) = 0;
    *(undefined4 *)(param_1 + 0x40) = 0x1f;
    *(undefined4 *)(param_1 + 0x44) = 0;
    EVP_CIPHER_CTX_free(lVar4);
  }
  else {
    local_298 = (char **)(longlong)iVar10;
    FUN_14036d7c0(&local_1b8,(ulonglong)local_298,'\0');
    puVar12 = (undefined1 *)&local_1b8;
    if (0xf < uStack_1a0) {
      puVar12 = (undefined1 *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
    }
    if (lVar6 == 0) {
      local_298 = &local_288;
      local_258 = "getAesCipher mode {}, keysize {}";
      uStack_250 = 0x20;
      local_1c8 = local_268;
      local_1d8[0] = (char *)0x1000000000000000;
      uStack_1c4 = (undefined4)param_3[2];
      uStack_1c0 = (undefined4)((ulonglong)param_3[2] >> 0x20);
      local_1d8[1] = (char *)0x4000000000000004;
      local_240 = (undefined8 *)0x2;
      ppcStack_238 = local_1d8;
      uStack_280 = 0;
      uVar7 = 0;
      local_278 = 0;
      uStack_270 = 0xf;
      local_288 = (char *)0x0;
      local_264 = 4;
      uVar11 = uVar7;
      do {
        bVar9 = (byte)((ulonglong)local_1d8[uVar11] >> 0x3c);
        if (bVar9 == 0xc) {
          uVar7 = uVar7 + *(longlong *)
                           ((longlong)&uStack_1c0 +
                           ((ulonglong)local_1d8[uVar11] & 0xfffffffffffffff));
        }
        else if (bVar9 == 0xb) {
          uVar7 = uVar7 + 0x20;
        }
        else {
          uVar7 = uVar7 + 8;
        }
        uVar11 = uVar11 + 1;
      } while (uVar11 < 2);
      if (0xf < uVar7 + 0x20) {
        FUN_14030e560(&local_288,uVar7 + 0x20);
      }
      local_278 = 0;
      local_190 = local_170;
      local_188 = 0;
      local_180 = 0x100;
      local_198 = std::_Fmt_iterator_buffer<>::vftable;
      local_178 = &local_288;
      local_218 = local_258;
      uStack_210 = uStack_250;
      local_208 = 0;
      uStack_200 = 0;
      local_1f8 = &local_198;
      local_1f0 = local_240;
      ppcStack_1e8 = ppcStack_238;
      local_1e0 = 0;
      FUN_1404290e0((longlong *)&local_258,(longlong *)&local_218);
      FUN_14043c350((longlong)&local_198);
      local_198 = std::_Fmt_iterator_buffer<>::vftable;
      if (local_188 != 0) {
        FUN_14043c350((longlong)&local_198);
      }
      *param_1 = 0;
      *(undefined8 *)(param_1 + 8) = 0;
      *(undefined8 *)(param_1 + 0x10) = 0;
      *(undefined8 *)(param_1 + 0x18) = 0;
      *(undefined8 *)(param_1 + 0x20) = 0xf;
      param_1[8] = 0;
      *(char **)(param_1 + 0x28) = local_288;
      *(undefined8 *)(param_1 + 0x30) = uStack_280;
      *(undefined8 *)(param_1 + 0x38) = local_278;
      *(undefined8 *)(param_1 + 0x40) = uStack_270;
      local_278 = 0;
      uStack_270 = 0xf;
      local_288 = (char *)((ulonglong)local_288 & 0xffffffffffffff00);
      if (0xf < uStack_1a0) {
        pvVar2 = (void *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
        pvVar8 = pvVar2;
        if ((0xfff < uStack_1a0 + 1) &&
           (pvVar8 = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar8);
      }
      local_1a8 = 0;
      uStack_1a0 = 0xf;
      local_1b8._0_1_ = 0;
      EVP_CIPHER_CTX_free(lVar4);
    }
    else {
      local_2a8 = (undefined8 *)0x0;
      iVar3 = EVP_DecryptInit_ex(lVar4,lVar6,0,0);
      if (iVar3 == 1) {
        iVar3 = EVP_CIPHER_CTX_set_padding(lVar4,0);
        if (iVar3 == 1) {
          local_68 = 0;
          uStack_60 = 0;
          if (local_268 == 0) {
            if (0xf < *(ulonglong *)(param_5 + 0x18)) {
              param_5 = *(char **)param_5;
            }
            local_68 = *(undefined8 *)(param_5 + (longlong)local_298);
            uStack_60 = *(undefined8 *)(param_5 + (longlong)local_298 + 8);
            iVar3 = EVP_CIPHER_CTX_ctrl(lVar4,0x11,0x10,&local_68);
            if (iVar3 != 1) {
              local_1d8[0] = (char *)0x0;
              local_1d8[1] = (char *)0x0;
              local_1c8 = 0;
              uStack_1c4 = 0;
              uStack_1c0 = 0;
              uStack_1bc = 0;
              FUN_1400ff800(local_1d8,"EVP_CIPHER_CTX_ctrl",0x13);
              FUN_140486900(param_1,local_1d8);
              if (0xf < uStack_1a0) {
                pvVar2 = (void *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
                pvVar8 = pvVar2;
                if ((0xfff < uStack_1a0 + 1) &&
                   (pvVar8 = *(void **)((longlong)pvVar2 + -8),
                   0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8))))
                goto LAB_140486295;
                thunk_FUN_140e3676c(pvVar8);
              }
              local_1a8 = 0;
              uStack_1a0 = 0xf;
              local_1b8._0_1_ = 0;
              EVP_CIPHER_CTX_free(lVar4);
              return param_1;
            }
          }
          local_2a8 = local_248;
          iVar3 = EVP_DecryptInit_ex(lVar4,0,0,local_240);
          if (iVar3 == 1) {
            local_290[0] = 0;
            local_2a8 = (undefined8 *)CONCAT44(local_2a8._4_4_,iVar10);
            iVar3 = EVP_DecryptUpdate(lVar4,puVar12,local_290,local_258);
            iVar10 = local_290[0];
            if (iVar3 == 1) {
              iVar3 = EVP_DecryptFinal_ex(lVar4,puVar12 + local_290[0]);
              if (iVar3 == 1) {
                FUN_1403d2fd0(&local_1b8,(longlong)(iVar10 + local_290[0]),'\0');
                local_1d8[0] = (char *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
                local_1d8[1] = (char *)uStack_1b0;
                local_1c8 = (int)local_1a8;
                uStack_1c4 = (undefined4)((ulonglong)local_1a8 >> 0x20);
                uStack_1c0 = (undefined4)uStack_1a0;
                uStack_1bc = (undefined4)(uStack_1a0 >> 0x20);
                local_1a8 = 0;
                uStack_1a0 = 0xf;
                local_1b8._0_1_ = 0;
                FUN_140486970(param_1,(longlong *)local_1d8);
                if (0xf < uStack_1a0) {
                  pvVar2 = (void *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
                  pvVar8 = pvVar2;
                  if ((0xfff < uStack_1a0 + 1) &&
                     (pvVar8 = *(void **)((longlong)pvVar2 + -8),
                     0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8))))
                  goto LAB_140486295;
                  thunk_FUN_140e3676c(pvVar8);
                }
                local_1a8 = 0;
                uStack_1a0 = 0xf;
                local_1b8._0_1_ = 0;
                EVP_CIPHER_CTX_free(lVar4);
              }
              else {
                local_1d8[0] = (char *)0x0;
                local_1d8[1] = (char *)0x0;
                local_1c8 = 0;
                uStack_1c4 = 0;
                uStack_1c0 = 0;
                uStack_1bc = 0;
                FUN_1400ff800(local_1d8,"EVP_DecryptFinal_ex",0x13);
                FUN_140486900(param_1,local_1d8);
                if (0xf < uStack_1a0) {
                  pvVar2 = (void *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
                  pvVar8 = pvVar2;
                  if ((0xfff < uStack_1a0 + 1) &&
                     (pvVar8 = *(void **)((longlong)pvVar2 + -8),
                     0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8)))) {
LAB_140486295:
                    // WARNING: Subroutine does not return
                    _invalid_parameter_noinfo_noreturn();
                  }
                  thunk_FUN_140e3676c(pvVar8);
                }
                local_1a8 = 0;
                uStack_1a0 = 0xf;
                local_1b8._0_1_ = 0;
                EVP_CIPHER_CTX_free(lVar4);
              }
            }
            else {
              local_1d8[0] = (char *)0x0;
              local_1d8[1] = (char *)0x0;
              local_1c8 = 0;
              uStack_1c4 = 0;
              uStack_1c0 = 0;
              uStack_1bc = 0;
              FUN_1400ff800(local_1d8,"EVP_DecryptUpdate",0x11);
              FUN_140486900(param_1,local_1d8);
              if (0xf < uStack_1a0) {
                pvVar2 = (void *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
                pvVar8 = pvVar2;
                if ((0xfff < uStack_1a0 + 1) &&
                   (pvVar8 = *(void **)((longlong)pvVar2 + -8),
                   0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8))))
                goto LAB_140486295;
                thunk_FUN_140e3676c(pvVar8);
              }
              local_1a8 = 0;
              uStack_1a0 = 0xf;
              local_1b8._0_1_ = 0;
              EVP_CIPHER_CTX_free(lVar4);
            }
          }
          else {
            local_1d8[0] = (char *)0x0;
            local_1d8[1] = (char *)0x0;
            local_1c8 = 0;
            uStack_1c4 = 0;
            uStack_1c0 = 0;
            uStack_1bc = 0;
            FUN_1400ff800(local_1d8,"EVP_DecryptInit_ex (2)",0x16);
            FUN_140486900(param_1,local_1d8);
            if (0xf < uStack_1a0) {
              pvVar2 = (void *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
              pvVar8 = pvVar2;
              if ((0xfff < uStack_1a0 + 1) &&
                 (pvVar8 = *(void **)((longlong)pvVar2 + -8),
                 0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8))))
              goto LAB_140486295;
              thunk_FUN_140e3676c(pvVar8);
            }
            local_1a8 = 0;
            uStack_1a0 = 0xf;
            local_1b8._0_1_ = 0;
            EVP_CIPHER_CTX_free(lVar4);
          }
        }
        else {
          local_1d8[1] = (char *)0x0;
          local_1d8[0] = (char *)FUN_140e361a4(0x20);
          local_1c8 = 0x1a;
          uStack_1c4 = 0;
          uStack_1c0 = 0x1f;
          uStack_1bc = 0;
          builtin_strncpy(local_1d8[0],"EVP_CIPHER_CTX_set_padding",0x1b);
          FUN_140486900(param_1,local_1d8);
          if (0xf < uStack_1a0) {
            pvVar2 = (void *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
            pvVar8 = pvVar2;
            if ((0xfff < uStack_1a0 + 1) &&
               (pvVar8 = *(void **)((longlong)pvVar2 + -8),
               0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8)))) goto LAB_140486295;
            thunk_FUN_140e3676c(pvVar8);
          }
          local_1a8 = 0;
          uStack_1a0 = 0xf;
          local_1b8._0_1_ = 0;
          EVP_CIPHER_CTX_free(lVar4);
        }
      }
      else {
        local_1d8[1] = (char *)0x0;
        local_1d8[0] = (char *)FUN_140e361a4(0x20);
        local_1c8 = 0x16;
        uStack_1c4 = 0;
        uStack_1c0 = 0x1f;
        uStack_1bc = 0;
        builtin_strncpy(local_1d8[0],"EVP_DecryptInit_ex (1)",0x17);
        *param_1 = 0;
        *(undefined8 *)(param_1 + 8) = 0;
        *(undefined8 *)(param_1 + 0x10) = 0;
        *(undefined8 *)(param_1 + 0x18) = 0;
        *(undefined8 *)(param_1 + 0x20) = 0xf;
        param_1[8] = 0;
        *(char **)(param_1 + 0x28) = local_1d8[0];
        *(char **)(param_1 + 0x30) = local_1d8[1];
        *(undefined8 *)(param_1 + 0x38) = 0x16;
        *(undefined8 *)(param_1 + 0x40) = 0x1f;
        if (0xf < uStack_1a0) {
          pvVar2 = (void *)CONCAT71(local_1b8._1_7_,(undefined1)local_1b8);
          pvVar8 = pvVar2;
          if ((0xfff < uStack_1a0 + 1) &&
             (pvVar8 = *(void **)((longlong)pvVar2 + -8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8)))) goto LAB_140486295;
          thunk_FUN_140e3676c(pvVar8);
        }
        local_1a8 = 0;
        uStack_1a0 = 0xf;
        local_1b8._0_1_ = 0;
        EVP_CIPHER_CTX_free(lVar4);
      }
    }
  }
  return param_1;
}

/* [VA: 0x1404863b0 | MOBILeditForensic.exe.c:754328] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

size_t * FUN_1404863b0(size_t *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4)

{
  char *pcVar1;
  size_t *psVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  undefined8 uVar6;
  undefined8 *puVar7;
  char ****ppppcVar8;
  char *_Dst;
  ulonglong _Size;
  char *pcVar9;
  undefined1 auStack_168 [32];
  undefined8 local_148;
  undefined8 *local_138;
  char ***local_130;
  size_t sStack_128;
  undefined8 local_120;
  ulonglong uStack_118;
  undefined4 local_110 [2];
  char *local_108;
  char *pcStack_100;
  char *local_f8;
  undefined8 uStack_f0;
  size_t *local_e8;
  size_t *local_e0;
  undefined8 *local_d0;
  code *local_c8;
  longlong local_c0;
  char ***local_b8;
  size_t sStack_b0;
  undefined8 local_a8;
  ulonglong uStack_a0;
  undefined1 local_98 [64];
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStack_168;
  local_b8 = (char ***)0x0;
  sStack_b0 = 0;
  local_a8 = 0;
  uStack_a0 = 0;
  local_138 = param_2;
  local_e0 = param_1;
  local_d0 = param_4;
  local_b8 = (char ***)FUN_140e361a4(0x50);
  local_a8 = 0x40;
  uStack_a0 = 0x4f;
  *local_b8 = (char **)0x0;
  local_b8[1] = (char **)0x0;
  local_b8[2] = (char **)0x0;
  local_b8[3] = (char **)0x0;
  local_b8[4] = (char **)0x0;
  local_b8[5] = (char **)0x0;
  local_b8[6] = (char **)0x0;
  local_b8[7] = (char **)0x0;
  *(char *)(local_b8 + 8) = '\0';
  lVar4 = HMAC_CTX_new();
  local_c8 = HMAC_CTX_free;
  local_c0 = lVar4;
  if (lVar4 == 0) {
    pcStack_100 = (char *)0x0;
    local_108 = (char *)FUN_140e361a4(0x20);
    local_f8 = &DAT_0000001a;
    uStack_f0 = 0x1f;
    builtin_strncpy(local_108,"Cannot create HMAC context",0x1b);
    *(undefined1 *)param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0xf;
    *(undefined1 *)(param_1 + 1) = 0;
    param_1[5] = (size_t)local_108;
    param_1[6] = (size_t)pcStack_100;
    param_1[7] = 0x1a;
    param_1[8] = 0x1f;
LAB_1404864ca:
    if (uStack_a0 < 0x10) {
      return param_1;
    }
    ppppcVar8 = (char ****)local_b8;
    if (uStack_a0 + 1 < 0x1000) goto LAB_140486500;
    ppppcVar8 = (char ****)local_b8[-1];
    lVar4 = (longlong)local_b8 - (longlong)ppppcVar8;
  }
  else {
    local_e0 = param_4 + 2;
    local_e8 = param_3 + 2;
    _Size = *local_e8 + 9 + *local_e0;
    local_108 = (char *)0x0;
    pcStack_100 = (char *)0x0;
    local_f8 = (char *)0x0;
    if (_Size == 0) {
      _Dst = (char *)0x0;
    }
    else {
      if (0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
        FUN_1400e35b0();
      }
      if (_Size < 0x1000) {
        _Dst = (char *)FUN_140e361a4(_Size);
      }
      else {
        if (_Size + 0x27 <= _Size) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar5 = FUN_140e361a4(_Size + 0x27);
        if (lVar5 == 0) goto LAB_140486891;
        _Dst = (char *)(lVar5 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)(_Dst + -8) = lVar5;
      }
      local_108 = _Dst;
      local_f8 = _Dst + _Size;
      memset(_Dst,0,_Size);
      pcStack_100 = _Dst + _Size;
    }
    pcVar1 = pcStack_100;
    _Dst[0] = '\x01';
    _Dst[1] = '\0';
    _Dst[2] = '\0';
    _Dst[3] = '\0';
    pcVar9 = _Dst + 4;
    if (0xf < (ulonglong)param_3[3]) {
      param_3 = (undefined8 *)*param_3;
    }
    memcpy(pcVar9,param_3,*local_e8);
    psVar2 = local_e0;
    pcVar9 = pcVar9 + *local_e8;
    *pcVar9 = '\0';
    puVar7 = local_d0;
    if (0xf < (ulonglong)local_d0[3]) {
      puVar7 = (undefined8 *)*local_d0;
    }
    memcpy(pcVar9 + 1,puVar7,*local_e0);
    pcVar9 = pcVar9 + 1 + *psVar2;
    pcVar9[0] = '\0';
    pcVar9[1] = '\x02';
    pcVar9[2] = '\0';
    pcVar9[3] = '\0';
    uVar6 = EVP_sha512();
    puVar7 = local_138;
    if (0xf < (ulonglong)local_138[3]) {
      puVar7 = (undefined8 *)*local_138;
    }
    local_148 = 0;
    iVar3 = HMAC_Init_ex(lVar4,puVar7,*(undefined4 *)(local_138 + 2),uVar6);
    if (iVar3 == 0) {
      sStack_128 = 0;
      local_130 = (char ***)FUN_140e361a4(0x20);
      local_120 = 0x1a;
      uStack_118 = 0x1f;
      *local_130 = (char **)0x696e692043414d48;
      local_130[1] = (char **)0x74617a696c616974;
      local_130[2] = (char **)0x6c696166206e6f69;
      *(undefined2 *)(local_130 + 3) = 0x6465;
      *(char *)((longlong)local_130 + 0x1a) = '\0';
      *(undefined1 *)param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1[4] = 0xf;
      *(undefined1 *)(param_1 + 1) = 0;
      param_1[5] = (size_t)local_130;
      param_1[6] = sStack_128;
      param_1[7] = 0x1a;
      param_1[8] = 0x1f;
      pcVar9 = _Dst;
      if ((0xfff < (ulonglong)((longlong)pcVar1 - (longlong)_Dst)) &&
         (pcVar9 = *(char **)(_Dst + -8), (char *)0x1f < _Dst + (-8 - (longlong)pcVar9)))
      goto LAB_140486891;
      thunk_FUN_140e3676c(pcVar9);
      HMAC_CTX_free(lVar4);
      goto LAB_1404864ca;
    }
    local_110[0] = 0;
    iVar3 = HMAC_Update(lVar4,_Dst,(longlong)pcVar1 - (longlong)_Dst);
    if ((iVar3 != 0) && (iVar3 = HMAC_Final(lVar4,local_98,local_110), iVar3 != 0)) {
      ppppcVar8 = &local_b8;
      if (0xf < uStack_a0) {
        ppppcVar8 = (char ****)local_b8;
      }
      memmove(ppppcVar8,local_98,0x40);
      local_130 = local_b8;
      sStack_128 = sStack_b0;
      local_120 = local_a8;
      uStack_118 = uStack_a0;
      local_a8 = 0;
      uStack_a0 = 0xf;
      local_b8 = (char ***)((ulonglong)local_b8 & 0xffffffffffffff00);
      FUN_140486970((undefined1 *)param_1,(longlong *)&local_130);
      pcVar9 = _Dst;
      if ((0xfff < (ulonglong)((longlong)pcVar1 - (longlong)_Dst)) &&
         (pcVar9 = *(char **)(_Dst + -8), (char *)0x1f < _Dst + (-8 - (longlong)pcVar9)))
      goto LAB_140486891;
      thunk_FUN_140e3676c(pcVar9);
      HMAC_CTX_free(lVar4);
      goto LAB_1404864ca;
    }
    sStack_128 = 0;
    local_130 = (char ***)FUN_140e361a4(0x20);
    local_120 = 0x17;
    uStack_118 = 0x1f;
    *local_130 = (char **)0x6d6f632043414d48;
    local_130[1] = (char **)0x6e6f697461747570;
    *(undefined4 *)(local_130 + 2) = 0x69616620;
    ((char *)((longlong)local_130 + 0x14))[0] = 'l';
    ((char *)((longlong)local_130 + 0x14))[1] = 'e';
    *(char *)((longlong)local_130 + 0x16) = 'd';
    *(char *)((longlong)local_130 + 0x17) = '\0';
    *(undefined1 *)param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0xf;
    *(undefined1 *)(param_1 + 1) = 0;
    param_1[5] = (size_t)local_130;
    param_1[6] = sStack_128;
    param_1[7] = 0x17;
    param_1[8] = 0x1f;
    pcVar9 = _Dst;
    if ((0xfff < (ulonglong)((longlong)pcVar1 - (longlong)_Dst)) &&
       (pcVar9 = *(char **)(_Dst + -8), (char *)0x1f < _Dst + (-8 - (longlong)pcVar9))) {
LAB_140486891:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pcVar9);
    HMAC_CTX_free(lVar4);
    if (uStack_a0 < 0x10) {
      return param_1;
    }
    ppppcVar8 = (char ****)local_b8;
    if (uStack_a0 + 1 < 0x1000) goto LAB_140486500;
    ppppcVar8 = (char ****)local_b8[-1];
    lVar4 = (longlong)local_b8 - (longlong)ppppcVar8;
  }
  if (0x1f < lVar4 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140486500:
  thunk_FUN_140e3676c(ppppcVar8);
  return param_1;
}

/* [VA: 0x140486900 | MOBILeditForensic.exe.c:754580] */
undefined1 * FUN_140486900(undefined1 *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_1 = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0xf;
  param_1[8] = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0;
  uVar1 = param_2[1];
  *(undefined8 *)(param_1 + 0x28) = *param_2;
  *(undefined8 *)(param_1 + 0x30) = uVar1;
  uVar1 = param_2[3];
  *(undefined8 *)(param_1 + 0x38) = param_2[2];
  *(undefined8 *)(param_1 + 0x40) = uVar1;
  param_2[3] = 0xf;
  param_2[2] = 0;
  *(undefined1 *)param_2 = 0;
  param_2[3] = 0xf;
  return param_1;
}

/* [VA: 0x140486970 | MOBILeditForensic.exe.c:754610] */
undefined1 * FUN_140486970(undefined1 *param_1,longlong *param_2)

{
  void *pvVar1;
  longlong lVar2;
  void *pvVar3;
  
  *param_1 = 1;
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0;
  lVar2 = param_2[1];
  *(longlong *)(param_1 + 8) = *param_2;
  *(longlong *)(param_1 + 0x10) = lVar2;
  lVar2 = param_2[3];
  *(longlong *)(param_1 + 0x18) = param_2[2];
  *(longlong *)(param_1 + 0x20) = lVar2;
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0xf;
  param_1[0x28] = 0;
  if (0xf < (ulonglong)param_2[3]) {
    pvVar1 = (void *)*param_2;
    pvVar3 = pvVar1;
    if ((0xfff < param_2[3] + 1U) &&
       (pvVar3 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_2[2] = 0;
  *(undefined1 *)param_2 = 0;
  param_2[3] = 0xf;
  return param_1;
}

/* [VA: 0x140486a40 | MOBILeditForensic.exe.c:754655] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined1 *
FUN_140486a40(undefined1 *param_1,undefined8 *param_2,undefined8 *param_3,undefined4 param_4,
             int param_5)

{
  undefined8 *puVar1;
  int iVar2;
  longlong lVar3;
  void *pvVar4;
  undefined8 *puVar5;
  undefined1 auStack_d8 [32];
  undefined4 local_b8;
  int local_b0;
  undefined1 *local_a8;
  undefined1 *local_98;
  char *local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  ulonglong uStack_78;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_d8;
  local_98 = param_1;
  FUN_14036d7c0(&local_68,(longlong)param_5,'\0');
  local_a8 = (undefined1 *)&local_68;
  if (0xf < uStack_50) {
    local_a8 = (undefined1 *)CONCAT71(local_68._1_7_,(undefined1)local_68);
  }
  puVar5 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar5 = (undefined8 *)*param_3;
  }
  puVar1 = param_2 + 2;
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  local_b0 = param_5;
  local_b8 = param_4;
  iVar2 = PKCS5_PBKDF2_HMAC_SHA1(param_2,*(undefined4 *)puVar1,puVar5,*(undefined4 *)(param_3 + 2));
  if (iVar2 == 1) {
    local_90 = (char *)CONCAT71(local_68._1_7_,(undefined1)local_68);
    uStack_88 = uStack_60;
    local_80 = local_58;
    uStack_78 = uStack_50;
    local_58 = 0;
    uStack_50 = 0xf;
    local_68._0_1_ = 0;
    FUN_140486970(param_1,(longlong *)&local_90);
    if (uStack_50 < 0x10) {
      return param_1;
    }
    pvVar4 = (void *)CONCAT71(local_68._1_7_,(undefined1)local_68);
    if (uStack_50 + 1 < 0x1000) goto LAB_140486b7c;
    lVar3 = (longlong)pvVar4 - (longlong)*(void **)((longlong)pvVar4 + -8);
    pvVar4 = *(void **)((longlong)pvVar4 + -8);
  }
  else {
    uStack_88 = 0;
    local_90 = (char *)FUN_140e361a4(0x20);
    local_80 = 0x16;
    uStack_78 = 0x1f;
    builtin_strncpy(local_90,"PKCS5_PBKDF2_HMAC_SHA1",0x17);
    *param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0xf;
    param_1[8] = 0;
    *(char **)(param_1 + 0x28) = local_90;
    *(undefined8 *)(param_1 + 0x30) = uStack_88;
    *(undefined8 *)(param_1 + 0x38) = 0x16;
    *(undefined8 *)(param_1 + 0x40) = 0x1f;
    if (uStack_50 < 0x10) {
      return param_1;
    }
    pvVar4 = (void *)CONCAT71(local_68._1_7_,(undefined1)local_68);
    if (uStack_50 + 1 < 0x1000) goto LAB_140486b7c;
    lVar3 = (longlong)pvVar4 - (longlong)*(void **)((longlong)pvVar4 + -8);
    pvVar4 = *(void **)((longlong)pvVar4 + -8);
  }
  if (0x1f < lVar3 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140486b7c:
  thunk_FUN_140e3676c(pvVar4);
  return param_1;
}

/* [VA: 0x140486c10 | MOBILeditForensic.exe.c:754752] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined1 *
FUN_140486c10(undefined1 *param_1,undefined8 *param_2,undefined8 *param_3,undefined4 param_4,
             int param_5)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  longlong lVar4;
  void *pvVar5;
  undefined8 *puVar6;
  undefined1 auStack_e8 [32];
  undefined4 local_c8;
  undefined8 local_c0;
  int local_b8;
  undefined1 *local_b0;
  undefined4 local_a8;
  undefined1 *local_a0;
  char *local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  ulonglong uStack_80;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  ulonglong uStack_58;
  ulonglong local_50;
  
  local_50 = DAT_143526600 ^ (ulonglong)auStack_e8;
  local_a8 = param_4;
  local_a0 = param_1;
  FUN_14036d7c0(&local_70,(longlong)param_5,'\0');
  local_b0 = (undefined1 *)&local_70;
  if (0xf < uStack_58) {
    local_b0 = (undefined1 *)CONCAT71(local_70._1_7_,(undefined1)local_70);
  }
  puVar6 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar6 = (undefined8 *)*param_3;
  }
  uVar1 = *(undefined4 *)(param_3 + 2);
  uVar2 = *(undefined4 *)(param_2 + 2);
  local_c0 = EVP_sha512();
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  local_b8 = param_5;
  local_c8 = local_a8;
  iVar3 = PKCS5_PBKDF2_HMAC(param_2,uVar2,puVar6,uVar1);
  if (iVar3 == 1) {
    local_98 = (char *)CONCAT71(local_70._1_7_,(undefined1)local_70);
    uStack_90 = uStack_68;
    local_88 = local_60;
    uStack_80 = uStack_58;
    local_60 = 0;
    uStack_58 = 0xf;
    local_70._0_1_ = 0;
    FUN_140486970(param_1,(longlong *)&local_98);
    if (uStack_58 < 0x10) {
      return param_1;
    }
    pvVar5 = (void *)CONCAT71(local_70._1_7_,(undefined1)local_70);
    if (uStack_58 + 1 < 0x1000) goto LAB_140486d74;
    lVar4 = (longlong)pvVar5 - (longlong)*(void **)((longlong)pvVar5 + -8);
    pvVar5 = *(void **)((longlong)pvVar5 + -8);
  }
  else {
    uStack_90 = 0;
    local_98 = (char *)FUN_140e361a4(0x30);
    local_88 = 0x29;
    uStack_80 = 0x2f;
    builtin_strncpy(local_98,"Failed computing PKCS5_PBKDF2_HMAC_SHA512",0x2a);
    *param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0xf;
    param_1[8] = 0;
    *(char **)(param_1 + 0x28) = local_98;
    *(undefined8 *)(param_1 + 0x30) = uStack_90;
    *(undefined8 *)(param_1 + 0x38) = 0x29;
    *(undefined8 *)(param_1 + 0x40) = 0x2f;
    if (uStack_58 < 0x10) {
      return param_1;
    }
    pvVar5 = (void *)CONCAT71(local_70._1_7_,(undefined1)local_70);
    if (uStack_58 + 1 < 0x1000) goto LAB_140486d74;
    lVar4 = (longlong)pvVar5 - (longlong)*(void **)((longlong)pvVar5 + -8);
    pvVar5 = *(void **)((longlong)pvVar5 + -8);
  }
  if (0x1f < lVar4 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140486d74:
  thunk_FUN_140e3676c(pvVar5);
  return param_1;
}

/* [VA: 0x140486e10 | MOBILeditForensic.exe.c:754855] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined1 *
FUN_140486e10(undefined1 *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 param_4,
             uint param_5,uint param_6,ulonglong param_7)

{
  void *pvVar1;
  int iVar2;
  longlong lVar3;
  char *pcVar4;
  void *pvVar5;
  longlong *plVar6;
  undefined1 auStack_f8 [32];
  ulonglong local_d8;
  undefined8 *local_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  ulonglong uStack_b0;
  ulonglong local_a0;
  code *local_98;
  longlong local_90;
  undefined8 local_88;
  undefined8 local_80;
  longlong local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  ulonglong uStack_58;
  ulonglong local_50;
  
  local_50 = DAT_143526600 ^ (ulonglong)auStack_f8;
  local_a0 = param_7;
  lVar3 = EVP_PKEY_CTX_new_id(0x3cd,0);
  local_98 = EVP_PKEY_CTX_free;
  local_90 = lVar3;
  if (lVar3 == 0) {
    uStack_c0 = 0;
    pcVar4 = (char *)FUN_140e361a4(0x20);
    builtin_strncpy(pcVar4,"EVP_PKEY_CTX_new_id",0x14);
    *param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0xf;
    param_1[8] = 0;
    *(char **)(param_1 + 0x28) = pcVar4;
    *(undefined8 *)(param_1 + 0x30) = uStack_c0;
    *(undefined8 *)(param_1 + 0x38) = 0x13;
    *(undefined8 *)(param_1 + 0x40) = 0x1f;
  }
  else {
    iVar2 = EVP_PKEY_derive_init(lVar3);
    if (iVar2 < 1) {
      uStack_c0 = 0;
      pcVar4 = (char *)FUN_140e361a4(0x20);
      local_b8 = 0x14;
      uStack_b0 = 0x1f;
      builtin_strncpy(pcVar4,"EVP_PKEY_derive_init",0x15);
      *param_1 = 0;
      *(undefined8 *)(param_1 + 8) = 0;
      *(undefined8 *)(param_1 + 0x10) = 0;
      *(undefined8 *)(param_1 + 0x18) = 0;
      *(undefined8 *)(param_1 + 0x20) = 0xf;
      param_1[8] = 0;
      local_c8._0_4_ = SUB84(pcVar4,0);
      local_c8._4_4_ = (undefined4)((ulonglong)pcVar4 >> 0x20);
      *(undefined4 *)(param_1 + 0x28) = (undefined4)local_c8;
      *(undefined4 *)(param_1 + 0x2c) = local_c8._4_4_;
      *(undefined4 *)(param_1 + 0x30) = (undefined4)uStack_c0;
      *(undefined4 *)(param_1 + 0x34) = uStack_c0._4_4_;
      *(undefined4 *)(param_1 + 0x38) = 0x14;
      *(undefined4 *)(param_1 + 0x3c) = 0;
      *(undefined4 *)(param_1 + 0x40) = 0x1f;
      *(undefined4 *)(param_1 + 0x44) = 0;
      local_c8 = pcVar4;
      EVP_PKEY_CTX_free(lVar3);
    }
    else {
      local_d0 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        local_d0 = (undefined8 *)*param_2;
      }
      local_d8._0_4_ = *(undefined4 *)(param_2 + 2);
      iVar2 = EVP_PKEY_CTX_ctrl(lVar3,0xffffffff,0x400,0x1008);
      if (iVar2 < 1) {
        uStack_c0 = 0;
        pcVar4 = (char *)FUN_140e361a4(0x20);
        local_b8 = 0x1a;
        uStack_b0 = 0x1f;
        builtin_strncpy(pcVar4,"EVP_PKEY_CTX_set1_pbe_pass",0x1b);
        *param_1 = 0;
        *(undefined8 *)(param_1 + 8) = 0;
        *(undefined8 *)(param_1 + 0x10) = 0;
        *(undefined8 *)(param_1 + 0x18) = 0;
        *(undefined8 *)(param_1 + 0x20) = 0xf;
        param_1[8] = 0;
        local_c8._0_4_ = SUB84(pcVar4,0);
        local_c8._4_4_ = (undefined4)((ulonglong)pcVar4 >> 0x20);
        *(undefined4 *)(param_1 + 0x28) = (undefined4)local_c8;
        *(undefined4 *)(param_1 + 0x2c) = local_c8._4_4_;
        *(undefined4 *)(param_1 + 0x30) = (undefined4)uStack_c0;
        *(undefined4 *)(param_1 + 0x34) = uStack_c0._4_4_;
        *(undefined4 *)(param_1 + 0x38) = 0x1a;
        *(undefined4 *)(param_1 + 0x3c) = 0;
        *(undefined4 *)(param_1 + 0x40) = 0x1f;
        *(undefined4 *)(param_1 + 0x44) = 0;
        local_c8 = pcVar4;
        EVP_PKEY_CTX_free(lVar3);
      }
      else {
        local_d0 = param_3;
        if (0xf < (ulonglong)param_3[3]) {
          local_d0 = (undefined8 *)*param_3;
        }
        local_d8 = CONCAT44(local_d8._4_4_,*(undefined4 *)(param_3 + 2));
        iVar2 = EVP_PKEY_CTX_ctrl(lVar3,0xffffffff,0x400,0x1009);
        if (iVar2 < 1) {
          uStack_c0 = 0;
          pcVar4 = (char *)FUN_140e361a4(0x20);
          local_b8 = 0x1d;
          uStack_b0 = 0x1f;
          builtin_strncpy(pcVar4,"EVP_PKEY_CTX_set1_scrypt_salt",0x1e);
          *param_1 = 0;
          *(undefined8 *)(param_1 + 8) = 0;
          *(undefined8 *)(param_1 + 0x10) = 0;
          *(undefined8 *)(param_1 + 0x18) = 0;
          *(undefined8 *)(param_1 + 0x20) = 0xf;
          param_1[8] = 0;
          local_c8._0_4_ = SUB84(pcVar4,0);
          local_c8._4_4_ = (undefined4)((ulonglong)pcVar4 >> 0x20);
          *(undefined4 *)(param_1 + 0x28) = (undefined4)local_c8;
          *(undefined4 *)(param_1 + 0x2c) = local_c8._4_4_;
          *(undefined4 *)(param_1 + 0x30) = (undefined4)uStack_c0;
          *(undefined4 *)(param_1 + 0x34) = uStack_c0._4_4_;
          *(undefined4 *)(param_1 + 0x38) = 0x1d;
          *(undefined4 *)(param_1 + 0x3c) = 0;
          *(undefined4 *)(param_1 + 0x40) = 0x1f;
          *(undefined4 *)(param_1 + 0x44) = 0;
          local_c8 = pcVar4;
          EVP_PKEY_CTX_free(lVar3);
        }
        else {
          local_d8 = param_4;
          iVar2 = EVP_PKEY_CTX_ctrl_uint64(lVar3,0xffffffff,0x400,0x100a);
          if (iVar2 < 1) {
            uStack_c0 = 0;
            pcVar4 = (char *)FUN_140e361a4(0x20);
            local_b8 = 0x19;
            uStack_b0 = 0x1f;
            builtin_strncpy(pcVar4,"EVP_PKEY_CTX_set_scrypt_N",0x1a);
            *param_1 = 0;
            *(undefined8 *)(param_1 + 8) = 0;
            *(undefined8 *)(param_1 + 0x10) = 0;
            *(undefined8 *)(param_1 + 0x18) = 0;
            *(undefined8 *)(param_1 + 0x20) = 0xf;
            param_1[8] = 0;
            local_c8._0_4_ = SUB84(pcVar4,0);
            local_c8._4_4_ = (undefined4)((ulonglong)pcVar4 >> 0x20);
            *(undefined4 *)(param_1 + 0x28) = (undefined4)local_c8;
            *(undefined4 *)(param_1 + 0x2c) = local_c8._4_4_;
            *(undefined4 *)(param_1 + 0x30) = (undefined4)uStack_c0;
            *(undefined4 *)(param_1 + 0x34) = uStack_c0._4_4_;
            *(undefined4 *)(param_1 + 0x38) = 0x19;
            *(undefined4 *)(param_1 + 0x3c) = 0;
            *(undefined4 *)(param_1 + 0x40) = 0x1f;
            *(undefined4 *)(param_1 + 0x44) = 0;
            local_c8 = pcVar4;
            EVP_PKEY_CTX_free(lVar3);
          }
          else {
            local_d8 = (ulonglong)param_5;
            iVar2 = EVP_PKEY_CTX_ctrl_uint64(lVar3,0xffffffff,0x400,0x100b);
            if (iVar2 < 1) {
              local_c8 = (char *)0x0;
              uStack_c0 = 0;
              local_b8 = 0;
              uStack_b0 = 0;
              FUN_1400ff800(&local_c8,"EVP_PKEY_CTX_set_scrypt_r",0x19);
              FUN_140486900(param_1,&local_c8);
              EVP_PKEY_CTX_free(lVar3);
            }
            else {
              local_d8 = (ulonglong)param_6;
              iVar2 = EVP_PKEY_CTX_ctrl_uint64(lVar3,0xffffffff,0x400,0x100c);
              if (iVar2 < 1) {
                local_c8 = (char *)0x0;
                uStack_c0 = 0;
                local_b8 = 0;
                uStack_b0 = 0;
                FUN_1400ff800(&local_c8,"EVP_PKEY_CTX_set_scrypt_p",0x19);
                FUN_140486900(param_1,&local_c8);
                EVP_PKEY_CTX_free(lVar3);
              }
              else {
                FUN_14036d7c0(&local_70,local_a0,'\0');
                plVar6 = &local_70;
                if (0xf < uStack_58) {
                  plVar6 = (longlong *)CONCAT71(local_70._1_7_,(undefined1)local_70);
                }
                iVar2 = EVP_PKEY_derive(lVar3,plVar6,&local_a0);
                if (iVar2 < 1) {
                  local_88 = 0xf;
                  local_80 = 0xf;
                  local_98 = (code *)0x59454b505f505645;
                  local_90 = 0x6576697265645f;
                  FUN_140486900(param_1,&local_98);
                  FUN_1400f48a0(&local_70);
                  EVP_PKEY_CTX_free(lVar3);
                }
                else {
                  uStack_c0 = uStack_68;
                  local_b8 = local_60;
                  uStack_b0 = uStack_58;
                  local_60 = 0;
                  uStack_58 = 0xf;
                  local_70._0_1_ = 0;
                  FUN_140486970(param_1,&local_c8);
                  if (0xf < uStack_58) {
                    pvVar1 = (void *)CONCAT71(local_70._1_7_,(undefined1)local_70);
                    pvVar5 = pvVar1;
                    if ((0xfff < uStack_58 + 1) &&
                       (pvVar5 = *(void **)((longlong)pvVar1 + -8),
                       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
                      _invalid_parameter_noinfo_noreturn();
                    }
                    thunk_FUN_140e3676c(pvVar5);
                  }
                  local_60 = 0;
                  uStack_58 = 0xf;
                  local_70._0_1_ = 0;
                  EVP_PKEY_CTX_free(lVar3);
                }
              }
            }
          }
        }
      }
    }
  }
  return param_1;
}

/* [VA: 0x1404873b0 | MOBILeditForensic.exe.c:755101] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong * FUN_1404873b0(ulonglong *param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  undefined1 auStack_88 [40];
  ulonglong *local_60;
  undefined1 local_58 [64];
  ulonglong local_18 [2];
  
  local_18[0] = DAT_143526600 ^ (ulonglong)auStack_88;
  puVar1 = param_2 + 2;
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  local_60 = param_1;
  SHA512(param_2,*puVar1,local_58);
  FUN_140484ff0(param_1,local_58,local_18);
  return param_1;
}

/* [VA: 0x140487420 | MOBILeditForensic.exe.c:755125] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined1 *
FUN_140487420(undefined1 *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined4 uVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  longlong lVar5;
  ulonglong *puVar6;
  undefined8 ****ppppuVar7;
  void *pvVar8;
  undefined1 auStackY_158 [32];
  byte local_118 [4];
  undefined4 local_114;
  int local_110;
  undefined4 local_10c;
  ulonglong local_108;
  void *local_100;
  undefined8 uStack_f8;
  longlong local_f0;
  undefined8 ***local_d8;
  undefined8 uStack_d0;
  longlong local_c8;
  ulonglong local_c0;
  void *local_b8;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined8 local_a8;
  ulonglong uStack_a0;
  undefined1 local_98 [64];
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_158;
  local_108 = (ulonglong)param_1 & 0xffffffff00000000;
  uStack_d0 = 0;
  local_c8 = 0;
  local_c0 = 0xf;
  local_d8 = (undefined8 ****)0x0;
  local_114 = 1;
  FUN_140e33af0((undefined1 (*) [32])&local_114,(undefined1 (*) [32])&local_110);
  puVar3 = FUN_140481480(&local_b8,&local_114,4);
  lVar5 = local_c8;
  uVar2 = puVar3[2];
  if (0xf < (ulonglong)puVar3[3]) {
    puVar3 = (undefined8 *)*puVar3;
  }
  if (local_c0 - local_c8 < uVar2) {
    FUN_140305a70(&local_d8,uVar2,(ulonglong)local_118[0],puVar3,uVar2);
  }
  else {
    ppppuVar7 = &local_d8;
    if (0xf < local_c0) {
      ppppuVar7 = (undefined8 ****)local_d8;
    }
    pvVar8 = (void *)((longlong)ppppuVar7 + local_c8);
    local_c8 = local_c8 + uVar2;
    memmove(pvVar8,puVar3,uVar2);
    *(undefined1 *)((longlong)ppppuVar7 + lVar5 + uVar2) = 0;
  }
  if (0xf < uStack_a0) {
    pvVar8 = local_b8;
    if ((0xfff < uStack_a0 + 1) &&
       (pvVar8 = *(void **)((longlong)local_b8 + -8),
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  lVar5 = local_c8;
  uVar2 = param_2[2];
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  if (local_c0 - local_c8 < uVar2) {
    FUN_140305a70(&local_d8,uVar2,(ulonglong)local_118[0],param_2,uVar2);
  }
  else {
    ppppuVar7 = &local_d8;
    if (0xf < local_c0) {
      ppppuVar7 = (undefined8 ****)local_d8;
    }
    pvVar8 = (void *)((longlong)ppppuVar7 + local_c8);
    local_c8 = local_c8 + uVar2;
    memmove(pvVar8,param_2,uVar2);
    *(undefined1 *)((longlong)ppppuVar7 + lVar5 + uVar2) = 0;
  }
  local_118[0] = 0;
  puVar3 = FUN_140481480(&local_b8,local_118,1);
  uVar2 = puVar3[2];
  if (0xf < (ulonglong)puVar3[3]) {
    puVar3 = (undefined8 *)*puVar3;
  }
  if (local_c0 - local_c8 < uVar2) {
    FUN_140305a70(&local_d8,uVar2,(ulonglong)local_118[0],puVar3,uVar2);
  }
  else {
    ppppuVar7 = &local_d8;
    if (0xf < local_c0) {
      ppppuVar7 = (undefined8 ****)local_d8;
    }
    pvVar8 = (void *)((longlong)ppppuVar7 + local_c8);
    local_c8 = local_c8 + uVar2;
    memmove(pvVar8,puVar3,uVar2);
    *(undefined1 *)((longlong)pvVar8 + uVar2) = 0;
  }
  if (0xf < uStack_a0) {
    pvVar8 = local_b8;
    if ((0xfff < uStack_a0 + 1) &&
       (pvVar8 = *(void **)((longlong)local_b8 + -8),
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  lVar5 = local_c8;
  puVar6 = param_3 + 2;
  uVar2 = *puVar6;
  if (0xf < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  if (local_c0 - local_c8 < uVar2) {
    FUN_140305a70(&local_d8,uVar2,(ulonglong)local_118[0],param_3,uVar2);
  }
  else {
    ppppuVar7 = &local_d8;
    if (0xf < local_c0) {
      ppppuVar7 = (undefined8 ****)local_d8;
    }
    pvVar8 = (void *)((longlong)ppppuVar7 + local_c8);
    local_c8 = uVar2 + local_c8;
    memmove(pvVar8,param_3,uVar2);
    *(undefined1 *)((longlong)ppppuVar7 + lVar5 + uVar2) = 0;
  }
  local_110 = (int)*puVar6 << 3;
  FUN_140e33af0((undefined1 (*) [32])&local_110,(undefined1 (*) [32])&local_10c);
  puVar3 = FUN_140481480(&local_b8,&local_110,4);
  uVar2 = puVar3[2];
  if (0xf < (ulonglong)puVar3[3]) {
    puVar3 = (undefined8 *)*puVar3;
  }
  if (local_c0 - local_c8 < uVar2) {
    FUN_140305a70(&local_d8,uVar2,(ulonglong)local_118[0],puVar3,uVar2);
  }
  else {
    ppppuVar7 = &local_d8;
    if (0xf < local_c0) {
      ppppuVar7 = (undefined8 ****)local_d8;
    }
    pvVar8 = (void *)((longlong)ppppuVar7 + local_c8);
    local_c8 = uVar2 + local_c8;
    memmove(pvVar8,puVar3,uVar2);
    *(undefined1 *)((longlong)pvVar8 + uVar2) = 0;
  }
  if (0xf < uStack_a0) {
    pvVar8 = local_b8;
    if ((0xfff < uStack_a0 + 1) &&
       (pvVar8 = *(void **)((longlong)local_b8 + -8),
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_10c = 0x100;
  FUN_140e33af0((undefined1 (*) [32])&local_10c,(undefined1 (*) [32])&local_108);
  puVar3 = FUN_140481480(&local_b8,&local_10c,4);
  uVar2 = puVar3[2];
  if (0xf < (ulonglong)puVar3[3]) {
    puVar3 = (undefined8 *)*puVar3;
  }
  if (local_c0 - local_c8 < uVar2) {
    FUN_140305a70(&local_d8,uVar2,(ulonglong)local_118[0],puVar3,uVar2);
  }
  else {
    ppppuVar7 = &local_d8;
    if (0xf < local_c0) {
      ppppuVar7 = (undefined8 ****)local_d8;
    }
    pvVar8 = (void *)((longlong)ppppuVar7 + local_c8);
    local_c8 = local_c8 + uVar2;
    memmove(pvVar8,puVar3,uVar2);
    *(undefined1 *)((longlong)pvVar8 + uVar2) = 0;
  }
  if (0xf < uStack_a0) {
    pvVar8 = local_b8;
    if ((0xfff < uStack_a0 + 1) &&
       (pvVar8 = *(void **)((longlong)local_b8 + -8),
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  FUN_140481650(&local_100,&local_d8);
  pvVar8 = local_100;
  uVar1 = *(undefined4 *)(param_4 + 2);
  if (0xf < (ulonglong)param_4[3]) {
    param_4 = (undefined8 *)*param_4;
  }
  uVar4 = EVP_sha256();
  lVar5 = HMAC(uVar4,param_4,uVar1,pvVar8);
  if (lVar5 == 0) {
    uStack_ac = 0;
    local_a8 = 0xb;
    uStack_a0 = 0xf;
    uStack_b0 = 0x64656c;
    *param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0xf;
    param_1[8] = 0;
    *(undefined4 *)(param_1 + 0x28) = 0x43414d48;
    *(undefined4 *)(param_1 + 0x2c) = 0x69616620;
    *(undefined4 *)(param_1 + 0x30) = 0x64656c;
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined8 *)(param_1 + 0x38) = 0xb;
    *(undefined8 *)(param_1 + 0x40) = 0xf;
    if (local_100 != (void *)0x0) {
      pvVar8 = local_100;
      if ((0xfff < (ulonglong)(local_f0 - (longlong)local_100)) &&
         (pvVar8 = *(void **)((longlong)local_100 + -8),
         0x1f < (ulonglong)((longlong)local_100 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
      local_100 = (void *)0x0;
      uStack_f8 = 0;
      local_f0 = 0;
    }
    if (local_c0 < 0x10) {
      return param_1;
    }
    ppppuVar7 = (undefined8 ****)local_d8;
    if ((0xfff < local_c0 + 1) &&
       (ppppuVar7 = (undefined8 ****)local_d8[-1],
       0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)local_d8[-1])))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  else {
    puVar6 = FUN_140484ff0((ulonglong *)&local_b8,local_98,local_98 + (local_108 & 0xffffffff));
    FUN_140486970(param_1,(longlong *)puVar6);
    if (local_100 != (void *)0x0) {
      pvVar8 = local_100;
      if ((0xfff < (ulonglong)(local_f0 - (longlong)local_100)) &&
         (pvVar8 = *(void **)((longlong)local_100 + -8),
         0x1f < (ulonglong)((longlong)local_100 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
      local_100 = (void *)0x0;
      uStack_f8 = 0;
      local_f0 = 0;
    }
    if (local_c0 < 0x10) {
      return param_1;
    }
    ppppuVar7 = (undefined8 ****)local_d8;
    if ((0xfff < local_c0 + 1) &&
       (ppppuVar7 = (undefined8 ****)local_d8[-1],
       0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  thunk_FUN_140e3676c(ppppuVar7);
  return param_1;
}

/* [VA: 0x140487ae0 | MOBILeditForensic.exe.c:755405] */
void FUN_140487ae0(longlong *param_1,int param_2,void *param_3,uint param_4)

{
  size_t *psVar1;
  int iVar2;
  longlong lVar3;
  QDataStream *pQVar4;
  undefined8 *puVar5;
  void *pvVar6;
  QByteArray local_res8 [8];
  QDataStream local_58 [32];
  void *local_38;
  ulonglong local_20;
  
  QByteArray::QByteArray(local_res8);
  QDataStream::QDataStream(local_58,local_res8,2);
  QDataStream::setByteOrder(local_58,1);
  iVar2 = *(int *)(*param_1 + 0x10);
  pQVar4 = QDataStream::operator<<(local_58,param_2);
  pQVar4 = QDataStream::operator<<(pQVar4,param_4);
  QDataStream::operator<<(pQVar4,iVar2);
  FUN_1403137b0((longlong *)*param_1,param_3,(ulonglong)param_4);
  *(int *)(*param_1 + 0x20) = *(int *)(*param_1 + 0x20) + 1;
  lVar3 = *param_1;
  puVar5 = (undefined8 *)QByteArray::toStdString(local_res8);
  psVar1 = puVar5 + 2;
  if (0xf < (ulonglong)puVar5[3]) {
    puVar5 = (undefined8 *)*puVar5;
  }
  FUN_1403137b0((longlong *)(lVar3 + 0x28),puVar5,*psVar1);
  if (0xf < local_20) {
    pvVar6 = local_38;
    if ((0xfff < local_20 + 1) &&
       (pvVar6 = *(void **)((longlong)local_38 + -8),
       0x1f < (ulonglong)((longlong)local_38 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar6);
  }
  QDataStream::~QDataStream(local_58);
  QByteArray::~QByteArray(local_res8);
  return;
}

/* [VA: 0x140487c20 | MOBILeditForensic.exe.c:755452] */
void FUN_140487c20(undefined8 *param_1)

{
  if (param_1[1] != 0) {
    (*(code *)*param_1)();
  }
  return;
}

/* [VA: 0x140487c40 | MOBILeditForensic.exe.c:755463] */
void FUN_140487c40(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_1[8]) {
    pvVar1 = (void *)param_1[5];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[8] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140487ce3;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[7] = 0;
  param_1[8] = 0xf;
  *(undefined1 *)(param_1 + 5) = 0;
  if (0xf < (ulonglong)param_1[3]) {
    pvVar1 = (void *)*param_1;
    pvVar2 = pvVar1;
    if ((0xfff < param_1[3] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_140487ce3:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  return;
}

/* [VA: 0x140487cf0 | MOBILeditForensic.exe.c:755500] */
void FUN_140487cf0(longlong param_1)

{
  FUN_140487c40((longlong *)(param_1 + 0xb8));
  FUN_140487c40((longlong *)(param_1 + 0x70));
  FUN_140487d20(param_1);
  return;
}

/* [VA: 0x140487d20 | MOBILeditForensic.exe.c:755511] */
void FUN_140487d20(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x60)) {
    pvVar1 = *(void **)(param_1 + 0x48);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x60) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140487e14;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x58) = 0;
  *(undefined8 *)(param_1 + 0x60) = 0xf;
  *(undefined1 *)(param_1 + 0x48) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0x40)) {
    pvVar1 = *(void **)(param_1 + 0x28);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x40) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140487e14;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0xf;
  *(undefined1 *)(param_1 + 0x28) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0x20)) {
    pvVar1 = *(void **)(param_1 + 8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x20) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_140487e14:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0xf;
  *(undefined1 *)(param_1 + 8) = 0;
  return;
}

/* [VA: 0x140487e20 | MOBILeditForensic.exe.c:755559] */
undefined8 *
FUN_140487e20(undefined8 param_1,undefined8 *param_2,char param_3,char *param_4,char *param_5,
             char *param_6)

{
  Status SVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  QByteArray local_40 [8];
  undefined8 *local_38;
  QDataStream local_30 [40];
  
  QByteArray::QByteArray(local_40);
  QDataStream::QDataStream(local_30,local_40,2);
  QDataStream::setByteOrder(local_30,1);
  if ((param_3 - 2U & 0xfd) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_38,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                           ,300);
    QTextStream::operator<<((QTextStream *)*puVar3,"Required secure deletion");
    if (local_38 != (undefined8 *)0x0) {
      (**(code **)*local_38)(local_38,1);
    }
  }
  else {
    if (param_3 != '\0') {
      if ((param_3 != '\x01') && (param_3 != '\x03')) goto LAB_140487ed5;
      QDataStream::writeRawData(local_30,"AES-256-GCM-HKDF-SHA-256, version 1",0x24);
    }
    SVar1 = QDataStream::status(local_30);
    if (SVar1 == 0) {
      uVar4 = FUN_14048a480(param_1,local_30,param_6);
      if ((char)uVar4 != '\0') {
        uVar4 = FUN_14048a480(param_1,local_30,param_4);
        if ((char)uVar4 != '\0') {
          uVar4 = FUN_14048a480(param_1,local_30,param_5);
          if ((char)uVar4 != '\0') {
            QByteArray::toStdString(local_40);
            goto LAB_140487eea;
          }
        }
      }
    }
  }
LAB_140487ed5:
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
LAB_140487eea:
  QDataStream::~QDataStream(local_30);
  QByteArray::~QByteArray(local_40);
  return param_2;
}

/* [VA: 0x140487fd0 | MOBILeditForensic.exe.c:755619] */
undefined8 * FUN_140487fd0(undefined8 param_1,undefined8 *param_2,void *param_3,longlong *param_4)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 ****ppppuVar5;
  undefined8 *local_res20;
  undefined8 ***local_90 [2];
  uint local_80;
  ulonglong local_78;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  undefined8 uStack_28;
  
  uStack_60 = 0;
  local_58 = 0;
  uStack_50 = 0xf;
  local_68 = 0;
  local_48 = 0;
  uStack_38 = 0;
  local_30 = 0;
  uStack_28 = 0xf;
  local_40 = 0;
  local_res20 = &local_68;
  puVar3 = (undefined8 *)((undefined8 *)*param_4)[1];
  cVar1 = *(char *)((longlong)puVar3 + 0x19);
  puVar2 = (undefined8 *)*param_4;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar3 + 4) < 0x90000259) {
      puVar4 = (undefined8 *)puVar3[2];
      puVar3 = puVar2;
    }
    else {
      puVar4 = (undefined8 *)*puVar3;
    }
    puVar2 = puVar3;
    puVar3 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
  if ((*(char *)((longlong)puVar2 + 0x19) == '\0') && (*(uint *)(puVar2 + 4) < 0x9000025a)) {
    puVar3 = FUN_14047f110(param_4,0x90000259);
    FUN_140293c50(local_90,puVar3);
    ppppuVar5 = local_90;
    if (0xf < local_78) {
      ppppuVar5 = (undefined8 ****)local_90[0];
    }
    FUN_140487ae0((longlong *)&local_res20,-0x6ffffda7,ppppuVar5,local_80);
    if (0xf < local_78) {
      ppppuVar5 = (undefined8 ****)local_90[0];
      if ((0xfff < local_78 + 1) &&
         (ppppuVar5 = (undefined8 ****)local_90[0][-1],
         0x1f < (ulonglong)((longlong)local_90[0] + (-8 - (longlong)ppppuVar5))))
      goto LAB_14048818b;
      thunk_FUN_140e3676c(ppppuVar5);
    }
  }
  puVar3 = (undefined8 *)((undefined8 *)*param_4)[1];
  cVar1 = *(char *)((longlong)puVar3 + 0x19);
  puVar2 = (undefined8 *)*param_4;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar3 + 4) < 0x900002bc) {
      puVar4 = (undefined8 *)puVar3[2];
      puVar3 = puVar2;
    }
    else {
      puVar4 = (undefined8 *)*puVar3;
    }
    puVar2 = puVar3;
    puVar3 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
  if ((*(char *)((longlong)puVar2 + 0x19) == '\0') && (*(uint *)(puVar2 + 4) < 0x900002bd)) {
    puVar3 = FUN_14047f110(param_4,0x900002bc);
    FUN_140293c50(local_90,puVar3);
    ppppuVar5 = local_90;
    if (0xf < local_78) {
      ppppuVar5 = (undefined8 ****)local_90[0];
    }
    FUN_140487ae0((longlong *)&local_res20,-0x6ffffd44,ppppuVar5,local_80);
    if (0xf < local_78) {
      ppppuVar5 = (undefined8 ****)local_90[0];
      if ((0xfff < local_78 + 1) &&
         (ppppuVar5 = (undefined8 ****)local_90[0][-1],
         0x1f < (ulonglong)((longlong)local_90[0] + (-8 - (longlong)ppppuVar5)))) {
LAB_14048818b:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar5);
    }
  }
  puVar3 = (undefined8 *)((longlong)param_3 + 8);
  if (0xf < *(ulonglong *)((longlong)param_3 + 0x20)) {
    puVar3 = (undefined8 *)*puVar3;
  }
  FUN_140487ae0((longlong *)&local_res20,-0x6ffffd40,puVar3,
                (uint)*(undefined8 *)((longlong)param_3 + 0x18));
  FUN_140487ae0((longlong *)&local_res20,-0x6ffffd40,param_3,4);
  FUN_140487ae0((longlong *)&local_res20,-0x6ffffd40,(void *)((longlong)param_3 + 0x28),1);
  *param_2 = local_68;
  param_2[1] = uStack_60;
  param_2[2] = local_58;
  param_2[3] = uStack_50;
  *(undefined4 *)(param_2 + 4) = (undefined4)local_48;
  param_2[5] = local_40;
  param_2[6] = uStack_38;
  param_2[7] = local_30;
  param_2[8] = uStack_28;
  return param_2;
}

/* [VA: 0x140488230 | MOBILeditForensic.exe.c:755740] */
undefined8 *
FUN_140488230(undefined8 param_1,undefined8 *param_2,char *param_3,char *param_4,undefined8 *param_5
             )

{
  char cVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *local_res18 [2];
  
  cVar1 = *param_3;
  if (cVar1 == '\0') {
    FUN_14048a250(param_1,param_2,param_3,param_4,param_5);
    return param_2;
  }
  if ((cVar1 != '\x01') && (cVar1 != '\x03')) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                           ,0x10a);
    QTextStream::operator<<((QTextStream *)*puVar3,"Unsupported auth-encrypted blob format");
    if (local_res18[0] != (undefined8 *)0x0) {
      (**(code **)*local_res18[0])(local_res18[0],1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    return param_2;
  }
  FUN_140488d10(param_1,param_2,param_3,param_4,param_5);
  return param_2;
}

/* [VA: 0x140488310 | MOBILeditForensic.exe.c:755777] */
undefined8 *
FUN_140488310(undefined8 param_1,undefined8 *param_2,char param_3,char *param_4,char *param_5,
             char *param_6,undefined8 *param_7)

{
  longlong lVar1;
  undefined8 *puVar2;
  QByteArray *pQVar3;
  undefined8 uVar4;
  void *pvVar5;
  int iVar6;
  QByteArray local_50 [8];
  QByteArray local_48 [8];
  undefined8 *local_40;
  QByteArray local_38 [8];
  void *local_30 [2];
  longlong local_20;
  ulonglong local_18;
  
  FUN_140487e20(param_1,local_30,param_3,param_4,param_5,param_6);
  if (local_20 == 0) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_40,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                           ,0x14a);
    QTextStream::operator<<((QTextStream *)*puVar2,"Failed building derivation info");
    if (local_40 != (undefined8 *)0x0) {
      (**(code **)*local_40)(local_40,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (local_18 < 0x10) {
      return param_2;
    }
    pvVar5 = local_30[0];
    if ((0xfff < local_18 + 1) &&
       (pvVar5 = *(void **)((longlong)local_30[0] + -8),
       0x1f < (ulonglong)
              ((longlong)local_30[0] + (-8 - (longlong)*(void **)((longlong)local_30[0] + -8))))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  else {
    if (0xf < (ulonglong)param_7[3]) {
      param_7 = (undefined8 *)*param_7;
    }
    QByteArray::fromRawData((char *)local_48,(int)param_7);
    iVar6 = (int)local_30;
    if (0xf < local_18) {
      iVar6 = (int)local_30[0];
    }
    QByteArray::fromRawData((char *)local_50,iVar6);
    pQVar3 = (QByteArray *)QByteArray::QByteArray((QByteArray *)&local_40);
    uVar4 = EVP_sha256();
    pQVar3 = FUN_1405e09b0(local_38,uVar4,local_48,pQVar3,local_50,0x20);
    QByteArray::toStdString(pQVar3);
    QByteArray::~QByteArray(local_38);
    QByteArray::~QByteArray(local_50);
    QByteArray::~QByteArray(local_48);
    if (local_18 < 0x10) {
      return param_2;
    }
    pvVar5 = local_30[0];
    if ((0xfff < local_18 + 1) &&
       (pvVar5 = *(void **)((longlong)local_30[0] + -8),
       0x1f < (ulonglong)((longlong)local_30[0] + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  thunk_FUN_140e3676c(pvVar5);
  return param_2;
}

/* [VA: 0x140488500 | MOBILeditForensic.exe.c:755857] */
undefined8 *
FUN_140488500(undefined8 param_1,undefined8 *param_2,char param_3,char *param_4,char *param_5,
             char *param_6,undefined8 *param_7)

{
  void *pvVar1;
  Algorithm AVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  undefined8 *puVar7;
  undefined8 ****ppppuVar8;
  void *pvVar9;
  undefined8 *local_a0;
  undefined8 ***local_98;
  undefined8 uStack_90;
  ulonglong local_88;
  ulonglong uStack_80;
  QByteArray local_78 [8];
  void *local_70 [2];
  longlong local_60;
  ulonglong local_58;
  undefined1 local_50;
  undefined7 uStack_4f;
  undefined8 local_40;
  ulonglong uStack_38;
  
  FUN_140487e20(param_1,local_70,param_3,param_4,param_5,param_6);
  if (local_60 == 0) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_a0,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                           ,0x159);
    QTextStream::operator<<((QTextStream *)*puVar4,"Failed building derivation data");
    if (local_a0 != (undefined8 *)0x0) {
      (**(code **)*local_a0)(local_a0,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (local_58 < 0x10) {
      return param_2;
    }
    pvVar9 = local_70[0];
    if ((0xfff < local_58 + 1) &&
       (pvVar9 = *(void **)((longlong)local_70[0] + -8),
       0x1f < (ulonglong)
              ((longlong)local_70[0] + (-8 - (longlong)*(void **)((longlong)local_70[0] + -8))))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  else {
    AVar2 = QByteArray::fromStdString((basic_string<> *)&local_a0);
    QCryptographicHash::hash(local_78,AVar2);
    QByteArray::~QByteArray((QByteArray *)&local_a0);
    puVar4 = param_7;
    if (0xf < (ulonglong)param_7[3]) {
      puVar4 = (undefined8 *)*param_7;
    }
    lVar3 = param_7[2];
    puVar5 = (undefined8 *)QByteArray::toStdString(local_78);
    local_98 = (undefined8 ****)0x0;
    uStack_90 = 0;
    uVar6 = param_7[2];
    if ((ulonglong)puVar5[2] < (ulonglong)param_7[2]) {
      uVar6 = puVar5[2];
    }
    puVar7 = puVar5;
    if (0xf < (ulonglong)puVar5[3]) {
      puVar7 = (undefined8 *)*puVar5;
    }
    if (uVar6 < 0x10) {
      uStack_80 = 0xf;
      local_88 = uVar6;
      memcpy(&local_98,puVar7,uVar6);
      *(undefined1 *)((longlong)&local_98 + uVar6) = 0;
    }
    else {
      puVar5[2] = uVar6;
      puVar7 = puVar5;
      if (0xf < (ulonglong)puVar5[3]) {
        puVar7 = (undefined8 *)*puVar5;
      }
      *(undefined1 *)((longlong)puVar7 + uVar6) = 0;
      local_98 = (undefined8 ***)*puVar5;
      uStack_90 = puVar5[1];
      local_88 = puVar5[2];
      uStack_80 = puVar5[3];
      puVar5[2] = 0;
      puVar5[3] = 0xf;
      *(undefined1 *)puVar5 = 0;
    }
    uVar6 = local_88;
    ppppuVar8 = &local_98;
    if (0xf < uStack_80) {
      ppppuVar8 = (undefined8 ****)local_98;
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    FUN_1403d2fd0(param_2,local_88 + 0x10,'\0');
    puVar5 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      puVar5 = (undefined8 *)*param_2;
    }
    uVar6 = FUN_1405db950(0,ppppuVar8,uVar6,puVar4,lVar3,puVar5,(undefined8 *)param_2[2],0,0);
    FUN_1403d2fd0(param_2,uVar6,'\0');
    if (0xf < uStack_80) {
      ppppuVar8 = (undefined8 ****)local_98;
      if ((0xfff < uStack_80 + 1) &&
         (ppppuVar8 = (undefined8 ****)local_98[-1],
         0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)ppppuVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar8);
    }
    local_88 = 0;
    uStack_80 = 0xf;
    local_98 = (undefined8 ***)((ulonglong)local_98 & 0xffffffffffffff00);
    if (0xf < uStack_38) {
      pvVar1 = (void *)CONCAT71(uStack_4f,local_50);
      pvVar9 = pvVar1;
      if ((0xfff < uStack_38 + 1) &&
         (pvVar9 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar9);
    }
    local_40 = 0;
    uStack_38 = 0xf;
    local_50 = 0;
    QByteArray::~QByteArray(local_78);
    if (local_58 < 0x10) {
      return param_2;
    }
    pvVar9 = local_70[0];
    if ((0xfff < local_58 + 1) &&
       (pvVar9 = *(void **)((longlong)local_70[0] + -8),
       0x1f < (ulonglong)((longlong)local_70[0] + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  thunk_FUN_140e3676c(pvVar9);
  return param_2;
}

/* [VA: 0x140488870 | MOBILeditForensic.exe.c:756015] */
ulonglong FUN_140488870(undefined8 param_1,undefined8 *param_2,char *param_3)

{
  bool bVar1;
  Status SVar2;
  ulonglong in_RAX;
  QByteArray *pQVar3;
  longlong **pplVar4;
  ulonglong uVar5;
  QByteArray local_res10 [8];
  QDataStream local_158 [32];
  char local_138 [8];
  longlong local_130 [12];
  int local_d0;
  int local_cc;
  longlong local_c8 [4];
  int local_a8 [2];
  longlong local_a0 [8];
  int local_60 [2];
  longlong local_58 [4];
  int local_38 [4];
  longlong *local_28 [3];
  longlong *local_10;
  
  if (param_2[1] == 0) {
    return in_RAX & 0xffffffffffffff00;
  }
  local_130[1] = 0;
  local_130[2] = 0;
  local_130[3] = 0xf;
  local_130[0] = 0;
  local_130[5] = 0;
  local_130[6] = 0;
  local_130[7] = 0xf;
  local_130[4] = 0;
  local_130[9] = 0;
  local_130[10] = 0;
  local_130[0xb] = 0xf;
  local_130[8] = 0;
  local_c8[1] = 0;
  local_c8[2] = 0;
  local_c8[3] = 0xf;
  local_c8[0] = 0;
  local_a0[1] = 0;
  local_a0[2] = 0;
  local_a0[3] = 0xf;
  local_a0[0] = 0;
  local_a0[5] = 0;
  local_a0[6] = 0;
  local_a0[7] = 0xf;
  local_a0[4] = 0;
  local_58[1] = 0;
  local_58[2] = 0;
  local_58[3] = 0xf;
  local_58[0] = 0;
  pQVar3 = (QByteArray *)QByteArray::fromRawData((char *)local_res10,(int)*param_2);
  QDataStream::QDataStream(local_158,pQVar3);
  QByteArray::~QByteArray(local_res10);
  QDataStream::setByteOrder(local_158,1);
  QDataStream::operator>>(local_158,local_138);
  local_28[0] = local_130 + 4;
  local_28[1] = local_130;
  local_28[2] = local_130 + 8;
  pplVar4 = local_28;
  do {
    bVar1 = FUN_140488be0(local_158,*pplVar4);
    if (!bVar1) goto LAB_140488b40;
    pplVar4 = pplVar4 + 1;
  } while (pplVar4 != &local_10);
  SVar2 = QDataStream::status(local_158);
  if (SVar2 == 0) {
    if ((byte)(local_138[0] - 3U) < 2) {
      QDataStream::operator>>(local_158,&local_d0);
      QDataStream::operator>>(local_158,&local_cc);
    }
    bVar1 = FUN_140488be0(local_158,local_c8);
    if (bVar1) {
      QDataStream::operator>>(local_158,local_a8);
      bVar1 = FUN_140488be0(local_158,local_a0);
      if ((bVar1) && (bVar1 = FUN_140488be0(local_158,local_a0 + 4), bVar1)) {
        QDataStream::operator>>(local_158,local_60);
        bVar1 = FUN_140488be0(local_158,local_58);
        if (bVar1) {
          if ((local_138[0] - 2U & 0xfd) == 0) {
            QDataStream::operator>>(local_158,local_38);
          }
          SVar2 = QDataStream::status(local_158);
          if (((SVar2 == 0) && (local_130[6] == 0xc)) && (local_130[10] == 0x10)) {
            *param_3 = local_138[0];
            FUN_14030e920((longlong *)(param_3 + 8),local_130);
            FUN_14030e920((longlong *)(param_3 + 0x28),local_130 + 4);
            FUN_14030e920((longlong *)(param_3 + 0x48),local_130 + 8);
            *(int *)(param_3 + 0x68) = local_d0;
            *(int *)(param_3 + 0x6c) = local_cc;
            FUN_14030e920((longlong *)(param_3 + 0x70),local_c8);
            *(int *)(param_3 + 0x90) = local_a8[0];
            FUN_14030e920((longlong *)(param_3 + 0x98),local_a0);
            FUN_14030e920((longlong *)(param_3 + 0xb8),local_a0 + 4);
            *(int *)(param_3 + 0xd8) = local_60[0];
            FUN_14030e920((longlong *)(param_3 + 0xe0),local_58);
            *(int *)(param_3 + 0x100) = local_38[0];
            uVar5 = 1;
            goto LAB_140488b42;
          }
        }
      }
    }
  }
LAB_140488b40:
  uVar5 = 0;
LAB_140488b42:
  QDataStream::~QDataStream(local_158);
  FUN_140487c40(local_a0 + 4);
  FUN_140487c40(local_c8);
  FUN_140487d20((longlong)local_138);
  return uVar5;
}

/* [VA: 0x140488b90 | MOBILeditForensic.exe.c:756135] */
void FUN_140488b90(undefined8 param_1,QDataStream *param_2,longlong *param_3)

{
  bool bVar1;
  
  bVar1 = FUN_140488be0(param_2,param_3);
  if (!bVar1) {
    return;
  }
  QDataStream::operator>>(param_2,(int *)(param_3 + 4));
  FUN_140488be0(param_2,param_3 + 5);
  return;
}

/* [VA: 0x140488be0 | MOBILeditForensic.exe.c:756151] */
bool FUN_140488be0(QDataStream *param_1,longlong *param_2)

{
  ulonglong uVar1;
  Status SVar2;
  int iVar3;
  longlong *plVar4;
  ulonglong uVar5;
  ulonglong _Size;
  uint local_res18 [4];
  
  local_res18[0] = 0;
  QDataStream::operator>>(param_1,(int *)local_res18);
  SVar2 = QDataStream::status(param_1);
  if (SVar2 != 0) {
    return false;
  }
  param_2[2] = 0;
  plVar4 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    plVar4 = (longlong *)*param_2;
  }
  *(undefined1 *)plVar4 = 0;
  uVar5 = (ulonglong)local_res18[0];
  uVar1 = param_2[2];
  if (uVar1 < uVar5) {
    _Size = uVar5 - uVar1;
    if (param_2[3] - uVar1 < _Size) {
      FUN_14030e3d0(param_2,_Size,(ulonglong)(byte)local_res18[0],_Size,'\0');
    }
    else {
      param_2[2] = uVar5;
      plVar4 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        plVar4 = (longlong *)*param_2;
      }
      memset((void *)((longlong)plVar4 + uVar1),0,_Size);
      *(undefined1 *)((longlong)((longlong)plVar4 + uVar1) + _Size) = 0;
    }
  }
  else {
    param_2[2] = uVar5;
    plVar4 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      plVar4 = (longlong *)*param_2;
    }
    *(undefined1 *)((longlong)plVar4 + uVar5) = 0;
  }
  plVar4 = param_2 + 2;
  if (local_res18[0] == 0) {
    return true;
  }
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (longlong *)*param_2;
  }
  iVar3 = QDataStream::readRawData(param_1,(char *)param_2,(int)*plVar4);
  return iVar3 != -1;
}

/* [VA: 0x140488d10 | MOBILeditForensic.exe.c:756212] */
undefined8 *
FUN_140488d10(undefined8 param_1,undefined8 *param_2,char *param_3,char *param_4,undefined8 *param_5
             )

{
  undefined8 *puVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  char *pcVar5;
  char *pcVar6;
  undefined8 ****ppppuVar7;
  char *pcVar8;
  undefined8 ***local_60 [2];
  undefined8 *local_50;
  ulonglong local_48;
  
  FUN_140488310(param_1,local_60,*param_3,param_3 + 0x70,param_3 + 0xb8,param_4,param_5);
  if (local_50 == (undefined8 *)0x0) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (local_48 < 0x10) {
      return param_2;
    }
    if (local_48 + 1 < 0x1000) goto LAB_140488dc9;
    lVar2 = (longlong)local_60[0] - (longlong)local_60[0][-1];
    local_60[0] = (undefined8 ***)local_60[0][-1];
  }
  else {
    pcVar6 = param_3 + 0x48;
    if (0xf < *(ulonglong *)(param_3 + 0x60)) {
      pcVar6 = *(char **)(param_3 + 0x48);
    }
    lVar2 = *(longlong *)(param_3 + 0x58);
    pcVar5 = param_3 + 0x28;
    if (0xf < *(ulonglong *)(param_3 + 0x40)) {
      pcVar5 = *(char **)(param_3 + 0x28);
    }
    uVar4 = *(ulonglong *)(param_3 + 0x38);
    ppppuVar7 = local_60;
    if (0xf < local_48) {
      ppppuVar7 = (undefined8 ****)local_60[0];
    }
    pcVar8 = param_3 + 8;
    if (0xf < *(ulonglong *)(param_3 + 0x20)) {
      pcVar8 = *(char **)(param_3 + 8);
    }
    puVar1 = *(undefined8 **)(param_3 + 0x18);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    FUN_1403d2fd0(param_2,(ulonglong)puVar1,'\0');
    puVar3 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      puVar3 = (undefined8 *)*param_2;
    }
    uVar4 = FUN_1405db0c0(0,pcVar8,puVar1,ppppuVar7,local_50,puVar3,(undefined8 *)param_2[2],
                          (longlong)pcVar5,uVar4,(longlong)pcVar6,lVar2,0,0);
    FUN_1403d2fd0(param_2,uVar4,'\0');
    if (local_48 < 0x10) {
      return param_2;
    }
    if (local_48 + 1 < 0x1000) goto LAB_140488dc9;
    lVar2 = (longlong)local_60[0] - (longlong)local_60[0][-1];
    local_60[0] = (undefined8 ***)local_60[0][-1];
  }
  if (0x1f < lVar2 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140488dc9:
  thunk_FUN_140e3676c(local_60[0]);
  return param_2;
}

/* [VA: 0x140488f20 | MOBILeditForensic.exe.c:756294] */
ulonglong FUN_140488f20(longlong *param_1,longlong *param_2,longlong *param_3,longlong *param_4)

{
  longlong *plVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  void *pvVar5;
  undefined8 *local_res10 [3];
  longlong local_38;
  longlong lStack_30;
  void *local_28 [3];
  ulonglong local_10;
  
  local_38 = *param_2;
  lStack_30 = param_2[1];
  plVar1 = FUN_140489000(param_1,local_28,&local_38,param_3);
  plVar1 = FUN_14030e920(param_4,plVar1);
  if (0xf < local_10) {
    pvVar5 = local_28[0];
    if ((0xfff < local_10 + 1) &&
       (pvVar5 = *(void **)((longlong)local_28[0] + -8),
       0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    plVar1 = (longlong *)thunk_FUN_140e3676c(pvVar5);
  }
  if (param_4[2] == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                           ,0x5b);
    pQVar4 = QTextStream::operator<<
                       ((QTextStream *)*puVar3,"Trusty kemyaster failed getting AES key material");
    if (local_res10[0] != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*local_res10[0])(local_res10[0],1);
    }
    return (ulonglong)pQVar4 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)plVar1 >> 8),1);
}

/* [VA: 0x140489000 | MOBILeditForensic.exe.c:756339] */
undefined8 *
FUN_140489000(longlong *param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  int *piVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  int iVar5;
  longlong *plVar6;
  void *pvVar7;
  void *pvVar8;
  ulonglong *puVar9;
  ulonglong *puVar10;
  longlong *plVar11;
  undefined8 *local_res18;
  longlong *local_res20;
  longlong *local_1f0;
  longlong *local_1e8;
  longlong lStack_1e0;
  ulonglong *local_1d8;
  ulonglong *local_1d0;
  longlong lStack_1c8;
  void *local_1b8;
  longlong lStack_1b0;
  longlong local_1a8;
  ulonglong uStack_1a0;
  char local_198;
  undefined7 uStack_197;
  undefined8 local_188;
  ulonglong local_180;
  undefined1 local_170;
  undefined7 uStack_16f;
  undefined8 local_160;
  ulonglong local_158;
  undefined8 local_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 local_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 local_e0;
  void *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  ulonglong uStack_c0;
  undefined8 local_b8;
  void *local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  ulonglong local_98;
  void *local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  ulonglong local_78;
  undefined8 local_70;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  undefined8 local_48;
  
  local_148 = 0;
  uStack_138 = 0;
  local_130 = 0;
  local_128 = 0xf;
  local_140 = 0;
  uStack_118 = 0;
  local_110 = 0;
  local_108 = 0xf;
  local_120 = 0;
  uStack_f8 = 0;
  local_f0 = 0;
  local_e8 = 0xf;
  local_100 = 0;
  local_e0 = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0xf;
  local_d8 = (void *)0x0;
  local_b8 = 0;
  uStack_a8 = 0;
  local_a0 = 0;
  local_98 = 0xf;
  local_b0 = (void *)0x0;
  uStack_88 = 0;
  local_80 = 0;
  local_78 = 0xf;
  local_90 = (void *)0x0;
  local_70 = 0;
  uStack_60 = 0;
  local_58 = 0;
  uStack_50 = 0xf;
  local_68 = (void *)0x0;
  local_48 = 0;
  uVar4 = param_3[1];
  local_res20 = param_4;
  if (6 < uVar4) {
    piVar1 = (int *)*param_3;
    iVar5 = *piVar1 + -0x624d4b70;
    if ((iVar5 == 0) && (iVar5 = *(ushort *)(piVar1 + 1) - 0x6f6c, iVar5 == 0)) {
      iVar5 = *(byte *)((longlong)piVar1 + 6) - 0x62;
    }
    if (iVar5 == 0) {
      if (1 < *(byte *)((longlong)piVar1 + 7)) {
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                               ,0x31);
        QTextStream::operator<<
                  ((QTextStream *)*puVar3,"Trusty keymaster_key_blob has invalid keyMint value");
        if (local_res18 != (undefined8 *)0x0) {
          (**(code **)*local_res18)(local_res18,1);
        }
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        goto LAB_1404891a3;
      }
      if (uVar4 < 8) {
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      lVar2 = -1;
      if (uVar4 - 8 != -1) {
        lVar2 = uVar4 - 8;
      }
      *param_3 = (longlong)(piVar1 + 2);
      param_3[1] = lVar2;
    }
  }
  local_1b8 = (void *)*param_3;
  lStack_1b0 = param_3[1];
  uVar4 = FUN_140488870(param_1,&local_1b8,(char *)&local_148);
  if ((char)uVar4 == '\0') {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                           ,0x38);
    QTextStream::operator<<((QTextStream *)*puVar3,"Failed deserializing auth-encrypted key blob");
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  else {
    (**(code **)(*param_1 + 0x20))(param_1,&local_1f0,&local_148);
    if (local_1f0 == local_1e8) {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                             ,0x3e);
      QTextStream::operator<<((QTextStream *)*puVar3,"Failed deriving master key");
      if (local_res18 != (undefined8 *)0x0) {
        (**(code **)*local_res18)(local_res18,1);
      }
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
      plVar11 = local_1f0;
      if (local_1f0 != (longlong *)0x0) {
        for (; plVar11 != local_1e8; plVar11 = plVar11 + 0xc) {
          FUN_1403eb0c0((longlong)(plVar11 + 4));
          FUN_1400f48a0(plVar11);
        }
LAB_1404894b7:
        plVar11 = local_1f0;
        if ((0xfff < (ulonglong)(((lStack_1e0 - (longlong)local_1f0) / 0x60) * 0x60)) &&
           (plVar11 = (longlong *)local_1f0[-1],
           0x1f < (ulonglong)((longlong)local_1f0 + (-8 - (longlong)plVar11)))) {
LAB_140489c06:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(plVar11);
        local_1e8 = (longlong *)0x0;
        lStack_1e0 = 0;
        local_1f0 = (longlong *)0x0;
      }
    }
    else {
      (**(code **)(*param_1 + 0x28))(param_1,&local_1d8);
      puVar10 = local_1d0;
      puVar9 = local_1d8;
      if (local_1d8 != local_1d0) {
        do {
          FUN_140487fd0(param_1,(undefined8 *)&local_198,puVar9,param_4);
          plVar6 = local_1e8;
          for (plVar11 = local_1f0; plVar11 != plVar6; plVar11 = plVar11 + 0xc) {
            if ((char)local_148 == '\0') {
              FUN_14048a250(param_1,&local_1b8,(char *)&local_148,&local_198,plVar11);
            }
            else if (((char)local_148 == '\x01') || ((char)local_148 == '\x03')) {
              FUN_140488d10(param_1,&local_1b8,(char *)&local_148,&local_198,plVar11);
            }
            else {
              lVar2 = FUN_1400e1f80();
              puVar3 = FUN_140565240(lVar2,&local_res18,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                                     ,0x10a);
              QTextStream::operator<<
                        ((QTextStream *)*puVar3,"Unsupported auth-encrypted blob format");
              if (local_res18 != (undefined8 *)0x0) {
                (**(code **)*local_res18)(local_res18,1);
              }
              lStack_1b0 = 0;
              local_1a8 = 0;
              uStack_1a0 = 0xf;
              local_1b8 = (void *)0x0;
            }
            if (local_1a8 != 0) {
              (**(code **)(*param_1 + 0x30))(param_1,plVar11);
              *param_2 = local_1b8;
              param_2[1] = lStack_1b0;
              param_2[2] = local_1a8;
              param_2[3] = uStack_1a0;
              local_1a8 = 0;
              uStack_1a0 = 0xf;
              local_1b8 = (void *)((ulonglong)local_1b8 & 0xffffffffffffff00);
              if (0xf < local_158) {
                pvVar7 = (void *)CONCAT71(uStack_16f,local_170);
                pvVar8 = pvVar7;
                if ((0xfff < local_158 + 1) &&
                   (pvVar8 = *(void **)((longlong)pvVar7 + -8),
                   0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar8))))
                goto LAB_1404897c5;
                thunk_FUN_140e3676c(pvVar8);
              }
              local_160 = 0;
              local_158 = 0xf;
              local_170 = 0;
              if (0xf < local_180) {
                pvVar7 = (void *)CONCAT71(uStack_197,local_198);
                pvVar8 = pvVar7;
                if ((0xfff < local_180 + 1) &&
                   (pvVar8 = *(void **)((longlong)pvVar7 + -8),
                   0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar8)))) {
LAB_1404897c5:
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(pvVar8);
              }
              local_188 = 0;
              local_180 = 0xf;
              local_198 = '\0';
              if (local_1d8 == (ulonglong *)0x0) goto LAB_1404898c0;
              if (local_1d8 == local_1d0) goto LAB_14048985e;
              puVar10 = local_1d8 + 4;
              goto LAB_140489807;
            }
            if (0xf < uStack_1a0) {
              pvVar8 = local_1b8;
              if ((0xfff < uStack_1a0 + 1) &&
                 (pvVar8 = *(void **)((longlong)local_1b8 + -8),
                 0x1f < (ulonglong)((longlong)local_1b8 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar8);
            }
          }
          if (0xf < local_158) {
            pvVar7 = (void *)CONCAT71(uStack_16f,local_170);
            pvVar8 = pvVar7;
            if ((0xfff < local_158 + 1) &&
               (pvVar8 = *(void **)((longlong)pvVar7 + -8),
               0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar8)))) goto LAB_1404899c8;
            thunk_FUN_140e3676c(pvVar8);
          }
          local_160 = 0;
          local_158 = 0xf;
          local_170 = 0;
          if (0xf < local_180) {
            pvVar7 = (void *)CONCAT71(uStack_197,local_198);
            pvVar8 = pvVar7;
            if ((0xfff < local_180 + 1) &&
               (pvVar8 = *(void **)((longlong)pvVar7 + -8),
               0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar8)))) {
LAB_1404899c8:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar8);
          }
          puVar9 = puVar9 + 6;
          param_4 = local_res20;
        } while (puVar9 != puVar10);
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                               ,0x53);
        QTextStream::operator<<((QTextStream *)*puVar3,"Failed decrypting auth-encrypted blob key");
        if (local_res18 != (undefined8 *)0x0) {
          (**(code **)*local_res18)(local_res18,1);
        }
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        if (local_1d8 != (ulonglong *)0x0) {
          if (local_1d8 != local_1d0) {
            puVar10 = local_1d8 + 4;
            do {
              if (0xf < *puVar10) {
                pvVar8 = (void *)puVar10[-3];
                pvVar7 = pvVar8;
                if ((0xfff < *puVar10 + 1) &&
                   (pvVar7 = *(void **)((longlong)pvVar8 - 8),
                   0x1f < (ulonglong)((longlong)pvVar8 + (-8 - (longlong)pvVar7))))
                goto LAB_140489b02;
                thunk_FUN_140e3676c(pvVar7);
              }
              puVar10[-1] = 0;
              *puVar10 = 0xf;
              *(undefined1 *)(puVar10 + -3) = 0;
              puVar9 = puVar10 + 2;
              puVar10 = puVar10 + 6;
            } while (puVar9 != local_1d0);
          }
          puVar10 = local_1d8;
          if ((0xfff < (ulonglong)(((lStack_1c8 - (longlong)local_1d8) / 0x30) * 0x30)) &&
             (puVar10 = (ulonglong *)local_1d8[-1],
             0x1f < (ulonglong)((longlong)local_1d8 + (-8 - (longlong)puVar10))))
          goto LAB_140489b02;
          thunk_FUN_140e3676c(puVar10);
          local_1d8 = (ulonglong *)0x0;
          local_1d0 = (ulonglong *)0x0;
          lStack_1c8 = 0;
        }
        if (local_1f0 != (longlong *)0x0) {
          if (local_1f0 != local_1e8) {
            plVar11 = local_1f0 + 10;
            do {
              if ((*(uint *)(plVar11 + 1) & 3) == 1) {
                plVar6 = (longlong *)plVar11[-1];
LAB_140489b5c:
                (**(code **)*plVar11)(plVar6);
              }
              else if ((*(uint *)(plVar11 + 1) & 3) == 2) {
                plVar6 = plVar11 + -6;
                goto LAB_140489b5c;
              }
              plVar11[1] = 0;
              if (0xf < (ulonglong)plVar11[-7]) {
                pvVar8 = (void *)plVar11[-10];
                pvVar7 = pvVar8;
                if ((0xfff < plVar11[-7] + 1U) &&
                   (pvVar7 = *(void **)((longlong)pvVar8 + -8),
                   0x1f < (ulonglong)((longlong)pvVar8 + (-8 - (longlong)pvVar7))))
                goto LAB_140489c06;
                thunk_FUN_140e3676c(pvVar7);
              }
              plVar11[-8] = 0;
              plVar11[-7] = 0xf;
              *(undefined1 *)(plVar11 + -10) = 0;
              plVar6 = plVar11 + 2;
              plVar11 = plVar11 + 0xc;
            } while (plVar6 != local_1e8);
          }
          plVar11 = local_1f0;
          if ((0xfff < (ulonglong)(((lStack_1e0 - (longlong)local_1f0) / 0x60) * 0x60)) &&
             (plVar11 = (longlong *)local_1f0[-1],
             0x1f < (ulonglong)((longlong)local_1f0 + (-8 - (longlong)plVar11))))
          goto LAB_140489c06;
          thunk_FUN_140e3676c(plVar11);
          local_1f0 = (longlong *)0x0;
          local_1e8 = (longlong *)0x0;
          lStack_1e0 = 0;
        }
        if (0xf < uStack_50) {
          pvVar8 = local_68;
          if ((0xfff < uStack_50 + 1) &&
             (pvVar8 = *(void **)((longlong)local_68 + -8),
             0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar8)))) goto LAB_140489d67;
          thunk_FUN_140e3676c(pvVar8);
        }
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
        if (0xf < local_78) {
          pvVar8 = local_90;
          if ((0xfff < local_78 + 1) &&
             (pvVar8 = *(void **)((longlong)local_90 + -8),
             0x1f < (ulonglong)((longlong)local_90 + (-8 - (longlong)pvVar8)))) goto LAB_140489d67;
          thunk_FUN_140e3676c(pvVar8);
        }
        local_80 = 0;
        local_78 = 0xf;
        local_90 = (void *)((ulonglong)local_90 & 0xffffffffffffff00);
        if (0xf < local_98) {
          pvVar8 = local_b0;
          if ((0xfff < local_98 + 1) &&
             (pvVar8 = *(void **)((longlong)local_b0 + -8),
             0x1f < (ulonglong)((longlong)local_b0 + (-8 - (longlong)pvVar8)))) goto LAB_140489d67;
          thunk_FUN_140e3676c(pvVar8);
        }
        local_a0 = 0;
        local_98 = 0xf;
        local_b0 = (void *)((ulonglong)local_b0 & 0xffffffffffffff00);
        if (0xf < uStack_c0) {
          pvVar8 = local_d8;
          if ((0xfff < uStack_c0 + 1) &&
             (pvVar8 = *(void **)((longlong)local_d8 + -8),
             0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar8)))) {
LAB_140489d67:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar8);
        }
        local_c8 = 0;
        uStack_c0 = 0xf;
        local_d8 = (void *)((ulonglong)local_d8 & 0xffffffffffffff00);
        goto LAB_140489d84;
      }
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                             ,0x44);
      QTextStream::operator<<((QTextStream *)*puVar3,"Failed obtaining ROT configurations");
      if (local_res18 != (undefined8 *)0x0) {
        (**(code **)*local_res18)(local_res18,1);
      }
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
      if (local_1d8 != (ulonglong *)0x0) {
        if (local_1d8 != local_1d0) {
          puVar10 = local_1d8 + 1;
          puVar9 = local_1d8;
          do {
            FUN_1400f48a0((longlong *)puVar10);
            puVar9 = puVar9 + 6;
            puVar10 = puVar10 + 6;
          } while (puVar9 != local_1d0);
        }
        puVar10 = local_1d8;
        if ((0xfff < (ulonglong)(((lStack_1c8 - (longlong)local_1d8) / 0x30) * 0x30)) &&
           (puVar10 = (ulonglong *)local_1d8[-1],
           0x1f < (ulonglong)((longlong)local_1d8 + (-8 - (longlong)puVar10)))) {
LAB_140489b02:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(puVar10);
        local_1d8 = (ulonglong *)0x0;
        local_1d0 = (ulonglong *)0x0;
        lStack_1c8 = 0;
      }
      plVar11 = local_1f0;
      if (local_1f0 != (longlong *)0x0) {
        for (; plVar11 != local_1e8; plVar11 = plVar11 + 0xc) {
          FUN_1403eb0c0((longlong)(plVar11 + 4));
          FUN_1400f48a0(plVar11);
        }
        goto LAB_1404894b7;
      }
    }
  }
  goto LAB_1404891a3;
LAB_140489807:
  do {
    if (0xf < *puVar10) {
      pvVar8 = (void *)puVar10[-3];
      pvVar7 = pvVar8;
      if ((0xfff < *puVar10 + 1) &&
         (pvVar7 = *(void **)((longlong)pvVar8 - 8),
         0x1f < (ulonglong)((longlong)pvVar8 + (-8 - (longlong)pvVar7)))) goto LAB_1404898a3;
      thunk_FUN_140e3676c(pvVar7);
    }
    puVar10[-1] = 0;
    *puVar10 = 0xf;
    *(undefined1 *)(puVar10 + -3) = 0;
    puVar9 = puVar10 + 2;
    puVar10 = puVar10 + 6;
  } while (puVar9 != local_1d0);
LAB_14048985e:
  puVar10 = local_1d8;
  if ((0xfff < (ulonglong)(((lStack_1c8 - (longlong)local_1d8) / 0x30) * 0x30)) &&
     (puVar10 = (ulonglong *)local_1d8[-1],
     0x1f < (ulonglong)((longlong)local_1d8 + (-8 - (longlong)puVar10)))) {
LAB_1404898a3:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(puVar10);
  local_1d8 = (ulonglong *)0x0;
  local_1d0 = (ulonglong *)0x0;
  lStack_1c8 = 0;
LAB_1404898c0:
  if (local_1f0 != (longlong *)0x0) {
    if (local_1f0 != local_1e8) {
      plVar11 = local_1f0 + 10;
      do {
        if ((*(uint *)(plVar11 + 1) & 3) == 1) {
          plVar6 = (longlong *)plVar11[-1];
LAB_1404898fc:
          (**(code **)*plVar11)(plVar6);
        }
        else if ((*(uint *)(plVar11 + 1) & 3) == 2) {
          plVar6 = plVar11 + -6;
          goto LAB_1404898fc;
        }
        plVar11[1] = 0;
        if (0xf < (ulonglong)plVar11[-7]) {
          pvVar8 = (void *)plVar11[-10];
          pvVar7 = pvVar8;
          if ((0xfff < plVar11[-7] + 1U) &&
             (pvVar7 = *(void **)((longlong)pvVar8 + -8),
             0x1f < (ulonglong)((longlong)pvVar8 + (-8 - (longlong)pvVar7)))) goto LAB_1404899a6;
          thunk_FUN_140e3676c(pvVar7);
        }
        plVar11[-8] = 0;
        plVar11[-7] = 0xf;
        *(undefined1 *)(plVar11 + -10) = 0;
        plVar6 = plVar11 + 2;
        plVar11 = plVar11 + 0xc;
      } while (plVar6 != local_1e8);
    }
    plVar11 = local_1f0;
    if ((0xfff < (ulonglong)(((lStack_1e0 - (longlong)local_1f0) / 0x60) * 0x60)) &&
       (plVar11 = (longlong *)local_1f0[-1],
       0x1f < (ulonglong)((longlong)local_1f0 + (-8 - (longlong)plVar11)))) {
LAB_1404899a6:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar11);
    local_1f0 = (longlong *)0x0;
    local_1e8 = (longlong *)0x0;
    lStack_1e0 = 0;
  }
LAB_1404891a3:
  FUN_140487c40((longlong *)&local_90);
  FUN_140487c40((longlong *)&local_d8);
LAB_140489d84:
  FUN_140487d20((longlong)&local_148);
  return param_2;
}

/* [VA: 0x140489dc0 | MOBILeditForensic.exe.c:756900] */
undefined8 FUN_140489dc0(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong lVar1;
  undefined4 uVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  longlong lVar6;
  QTextStream *pQVar7;
  char *pcVar8;
  longlong lVar9;
  longlong lVar10;
  undefined1 *puVar11;
  undefined8 ****ppppuVar12;
  undefined8 uVar13;
  undefined8 *local_res20;
  undefined8 ***local_78;
  void *local_70;
  undefined8 local_68;
  code *local_58;
  longlong lStack_50;
  undefined8 ***local_48 [2];
  longlong local_38;
  ulonglong local_30;
  
  local_70 = (void *)0x0;
  local_68 = 0;
  local_70 = (void *)FUN_140e361a4(0x58);
  *(void **)local_70 = local_70;
  *(void **)((longlong)local_70 + 8) = local_70;
  *(void **)((longlong)local_70 + 0x10) = local_70;
  *(undefined2 *)((longlong)local_70 + 0x18) = 0x101;
  local_58 = (code *)*param_2;
  lStack_50 = param_2[1];
  FUN_140489000(param_1,local_48,(longlong *)&local_58,(longlong *)&local_70);
  FUN_1403e9060(&local_70,&local_70,*(longlong **)((longlong)local_70 + 8));
  thunk_FUN_140e3676c(local_70);
  if (local_38 == 0) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                           ,0x65);
    QTextStream::operator<<
              ((QTextStream *)*puVar5,"Trusty keymaster failed getting RSA key material");
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    uVar13 = 0;
    goto LAB_14048a1db;
  }
  local_78 = local_48;
  if (0xf < local_30) {
    local_78 = local_48[0];
  }
  lVar4 = d2i_PrivateKey(6,0,&local_78);
  local_58 = EVP_PKEY_free;
  lStack_50 = lVar4;
  if (lVar4 == 0) {
    lVar6 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar6,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                           ,0x6c);
    pQVar7 = QTextStream::operator<<
                       ((QTextStream *)*puVar5,"Trusty keymaster failed parsing RSA key material: ")
    ;
    uVar2 = ERR_peek_last_error();
    pcVar8 = (char *)ERR_error_string(uVar2,0);
    QTextStream::operator<<(pQVar7,pcVar8);
LAB_14048a1b8:
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    uVar13 = 0;
  }
  else {
    lVar6 = EVP_PKEY_get0_RSA(lVar4);
    if (lVar6 == 0) {
      lVar6 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar6,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                             ,0x72);
      pQVar7 = QTextStream::operator<<
                         ((QTextStream *)*puVar5,
                          "Trusty keymaster failed parsing RSA key material: ");
      uVar2 = ERR_peek_last_error();
      pcVar8 = (char *)ERR_error_string(uVar2,0);
      QTextStream::operator<<(pQVar7,pcVar8);
      goto LAB_14048a1b8;
    }
    lVar9 = RSA_get0_n(lVar6);
    lVar10 = RSA_get0_e(lVar6);
    lVar6 = RSA_get0_d(lVar6);
    if (((lVar9 == 0) || (lVar10 == 0)) || (lVar6 == 0)) {
      lVar6 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar6,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                             ,0x7b);
      pQVar7 = QTextStream::operator<<
                         ((QTextStream *)*puVar5,
                          "Trusty keymaster failed getting rsa key components");
      uVar2 = ERR_peek_last_error();
      pcVar8 = (char *)ERR_error_string(uVar2,0);
      QTextStream::operator<<(pQVar7,pcVar8);
      goto LAB_14048a1b8;
    }
    puVar11 = FUN_1405e0fd0(lVar9,lVar10,lVar6);
    if ((char)puVar11 == '\0') {
      lVar6 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar6,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                             ,0x80);
      QTextStream::operator<<
                ((QTextStream *)*puVar5,"Trusty keymaster failed checking RSA key material");
      goto LAB_14048a1b8;
    }
    iVar3 = BN_num_bits(lVar9);
    FUN_1403d2fd0(param_3,(longlong)((int)(iVar3 + 7 + (iVar3 + 7 >> 0x1f & 7U)) >> 3),'\0');
    lVar1 = param_3[2];
    puVar5 = param_3;
    if (0xf < (ulonglong)param_3[3]) {
      puVar5 = (undefined8 *)*param_3;
    }
    iVar3 = BN_bn2bin(lVar9,puVar5);
    if (lVar1 != iVar3) {
LAB_14048a10c:
      lVar6 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar6,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustyKeymaster.cpp"
                             ,0x8a);
      pQVar7 = QTextStream::operator<<
                         ((QTextStream *)*puVar5,
                          "Trusty keymaster failed creating rsa key components");
      uVar2 = ERR_peek_last_error();
      pcVar8 = (char *)ERR_error_string(uVar2,0);
      QTextStream::operator<<(pQVar7,pcVar8);
      goto LAB_14048a1b8;
    }
    puVar5 = param_3 + 4;
    iVar3 = BN_num_bits(lVar10);
    FUN_1403d2fd0(puVar5,(longlong)((int)(iVar3 + 7 + (iVar3 + 7 >> 0x1f & 7U)) >> 3),'\0');
    lVar9 = param_3[6];
    if (0xf < (ulonglong)param_3[7]) {
      puVar5 = (undefined8 *)*puVar5;
    }
    iVar3 = BN_bn2bin(lVar10,puVar5);
    if (lVar9 != iVar3) goto LAB_14048a10c;
    puVar5 = param_3 + 8;
    iVar3 = BN_num_bits(lVar6);
    FUN_1403d2fd0(puVar5,(longlong)((int)(iVar3 + 7 + (iVar3 + 7 >> 0x1f & 7U)) >> 3),'\0');
    lVar9 = param_3[10];
    if (0xf < (ulonglong)param_3[0xb]) {
      puVar5 = (undefined8 *)*puVar5;
    }
    iVar3 = BN_bn2bin(lVar6,puVar5);
    if (lVar9 != iVar3) goto LAB_14048a10c;
    uVar13 = 1;
  }
  if (lVar4 != 0) {
    EVP_PKEY_free(lVar4);
  }
LAB_14048a1db:
  if (0xf < local_30) {
    ppppuVar12 = (undefined8 ****)local_48[0];
    if ((0xfff < local_30 + 1) &&
       (ppppuVar12 = (undefined8 ****)local_48[0][-1],
       0x1f < (ulonglong)((longlong)local_48[0] + (-8 - (longlong)ppppuVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar12);
  }
  return uVar13;
}

/* [VA: 0x14048a240 | MOBILeditForensic.exe.c:757077] */
bool FUN_14048a240(undefined8 param_1,char param_2)

{
  return (byte)(param_2 - 3U) < 2;
}

/* [VA: 0x14048a250 | MOBILeditForensic.exe.c:757085] */
undefined8 *
FUN_14048a250(undefined8 param_1,undefined8 *param_2,char *param_3,char *param_4,undefined8 *param_5
             )

{
  undefined8 *puVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  char *pcVar5;
  char *pcVar6;
  undefined8 ****ppppuVar7;
  char *pcVar8;
  undefined8 ***local_60 [2];
  undefined8 *local_50;
  ulonglong local_48;
  
  FUN_140488500(param_1,local_60,*param_3,param_3 + 0x70,param_3 + 0xb8,param_4,param_5);
  if (local_50 == (undefined8 *)0x0) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (local_48 < 0x10) {
      return param_2;
    }
    if (local_48 + 1 < 0x1000) goto LAB_14048a309;
    lVar2 = (longlong)local_60[0] - (longlong)local_60[0][-1];
    local_60[0] = (undefined8 ***)local_60[0][-1];
  }
  else {
    pcVar6 = param_3 + 0x48;
    if (0xf < *(ulonglong *)(param_3 + 0x60)) {
      pcVar6 = *(char **)(param_3 + 0x48);
    }
    lVar2 = *(longlong *)(param_3 + 0x58);
    pcVar5 = param_3 + 0x28;
    if (0xf < *(ulonglong *)(param_3 + 0x40)) {
      pcVar5 = *(char **)(param_3 + 0x28);
    }
    uVar4 = *(ulonglong *)(param_3 + 0x38);
    ppppuVar7 = local_60;
    if (0xf < local_48) {
      ppppuVar7 = (undefined8 ****)local_60[0];
    }
    pcVar8 = param_3 + 8;
    if (0xf < *(ulonglong *)(param_3 + 0x20)) {
      pcVar8 = *(char **)(param_3 + 8);
    }
    puVar1 = *(undefined8 **)(param_3 + 0x18);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    FUN_1403d2fd0(param_2,(ulonglong)puVar1,'\0');
    puVar3 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      puVar3 = (undefined8 *)*param_2;
    }
    uVar4 = FUN_1405db0c0(1,pcVar8,puVar1,ppppuVar7,local_50,puVar3,(undefined8 *)param_2[2],
                          (longlong)pcVar5,uVar4,(longlong)pcVar6,lVar2,0,0);
    FUN_1403d2fd0(param_2,uVar4,'\0');
    if (local_48 < 0x10) {
      return param_2;
    }
    if (local_48 + 1 < 0x1000) goto LAB_14048a309;
    lVar2 = (longlong)local_60[0] - (longlong)local_60[0][-1];
    local_60[0] = (undefined8 ***)local_60[0][-1];
  }
  if (0x1f < lVar2 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14048a309:
  thunk_FUN_140e3676c(local_60[0]);
  return param_2;
}

/* [VA: 0x14048a480 | MOBILeditForensic.exe.c:757167] */
ulonglong FUN_14048a480(undefined8 param_1,QDataStream *param_2,char *param_3)

{
  Status SVar1;
  undefined4 extraout_var;
  undefined4 extraout_var_00;
  char *pcVar2;
  
  QDataStream::operator<<(param_2,*(int *)(param_3 + 0x10));
  pcVar2 = param_3;
  if (0xf < *(ulonglong *)(param_3 + 0x18)) {
    pcVar2 = *(char **)param_3;
  }
  QDataStream::writeRawData(param_2,pcVar2,*(int *)(param_3 + 0x10));
  SVar1 = QDataStream::status(param_2);
  if (SVar1 != 0) {
    return CONCAT44(extraout_var,SVar1) & 0xffffffffffffff00;
  }
  QDataStream::operator<<(param_2,*(int *)(param_3 + 0x20));
  pcVar2 = param_3 + 0x28;
  QDataStream::operator<<(param_2,*(int *)(param_3 + 0x38));
  if (0xf < *(ulonglong *)(param_3 + 0x40)) {
    pcVar2 = *(char **)pcVar2;
  }
  QDataStream::writeRawData(param_2,pcVar2,*(int *)(param_3 + 0x38));
  SVar1 = QDataStream::status(param_2);
  return CONCAT71((int7)(CONCAT44(extraout_var_00,SVar1) >> 8),SVar1 == 0);
}

/* [VA: 0x14048a520 | MOBILeditForensic.exe.c:757198] */
void FUN_14048a520(longlong param_1,longlong param_2)

{
  QByteArray *this;
  
  if (param_1 != param_2) {
    this = (QByteArray *)(param_1 + 0x100);
    do {
      QByteArray::~QByteArray(this);
      param_1 = param_1 + 0x108;
      this = this + 0x108;
    } while (param_1 != param_2);
  }
  return;
}

/* [VA: 0x14048a570 | MOBILeditForensic.exe.c:757216] */
undefined8 *
FUN_14048a570(longlong *param_1,undefined8 *param_2,undefined8 *param_3,QByteArray *param_4)

{
  ulonglong uVar1;
  void *pvVar2;
  code *pcVar3;
  longlong lVar4;
  ulonglong uVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  longlong lVar9;
  QByteArray *this;
  undefined8 *puVar10;
  void *pvVar11;
  ulonglong uVar12;
  undefined8 *puVar13;
  
  lVar9 = *param_1;
  lVar4 = (param_1[1] - lVar9) / 0x108;
  if (lVar4 == 0xf83e0f83e0f83e) {
    FUN_14048ab00();
    pcVar3 = (code *)swi(3);
    puVar10 = (undefined8 *)(*pcVar3)();
    return puVar10;
  }
  uVar1 = lVar4 + 1;
  uVar12 = (param_1[2] - lVar9) / 0x108;
  if (0xf83e0f83e0f83e - (uVar12 >> 1) < uVar12) {
LAB_14048a7c6:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar12 = (uVar12 >> 1) + uVar12;
  uVar5 = uVar1;
  if (uVar1 <= uVar12) {
    uVar5 = uVar12;
  }
  if (0xf83e0f83e0f83e < uVar5) goto LAB_14048a7c6;
  uVar12 = uVar5 * 0x108;
  if (uVar12 == 0) {
    puVar10 = (undefined8 *)0x0;
  }
  else if (uVar12 < 0x1000) {
    puVar10 = (undefined8 *)FUN_140e361a4(uVar12);
  }
  else {
    if (uVar12 + 0x27 <= uVar12) goto LAB_14048a7c6;
    lVar4 = FUN_140e361a4(uVar12 + 0x27);
    if (lVar4 == 0) goto LAB_14048a7bf;
    puVar10 = (undefined8 *)(lVar4 + 0x27U & 0xffffffffffffffe0);
    puVar10[-1] = lVar4;
  }
  puVar13 = puVar10 + (((longlong)param_2 - lVar9) / 0x108) * 0x21;
  FUN_14048a8d0(param_1,puVar13,param_3,param_4);
  puVar7 = (undefined8 *)param_1[1];
  puVar6 = (undefined8 *)*param_1;
  puVar8 = puVar10;
  if (param_2 != puVar7) {
    FUN_14048a7e0(puVar6,param_2,puVar10);
    puVar7 = (undefined8 *)param_1[1];
    puVar6 = param_2;
    puVar8 = puVar13 + 0x21;
  }
  FUN_14048a7e0(puVar6,puVar7,puVar8);
  lVar9 = *param_1;
  if (lVar9 != 0) {
    lVar4 = param_1[1];
    if (lVar9 != lVar4) {
      this = (QByteArray *)(lVar9 + 0x100);
      do {
        QByteArray::~QByteArray(this);
        lVar9 = lVar9 + 0x108;
        this = this + 0x108;
      } while (lVar9 != lVar4);
    }
    pvVar2 = (void *)*param_1;
    pvVar11 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x108) * 0x108)) &&
       (pvVar11 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar11)))) {
LAB_14048a7bf:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar11);
  }
  *param_1 = (longlong)puVar10;
  param_1[1] = (longlong)(puVar10 + uVar1 * 0x21);
  param_1[2] = (longlong)(puVar10 + uVar5 * 0x21);
  return puVar13;
}

/* [VA: 0x14048a7e0 | MOBILeditForensic.exe.c:757312] */
undefined8 * FUN_14048a7e0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  QByteArray *this;
  undefined8 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong lVar6;
  
  if (param_1 != param_2) {
    lVar5 = (longlong)param_1 - (longlong)param_3;
    lVar6 = (longlong)param_3 + (0x100 - (longlong)param_1);
    do {
      lVar2 = 2;
      puVar3 = param_1;
      puVar4 = param_3;
      do {
        uVar1 = puVar3[1];
        *puVar4 = *puVar3;
        puVar4[1] = uVar1;
        uVar1 = puVar3[3];
        puVar4[2] = puVar3[2];
        puVar4[3] = uVar1;
        uVar1 = puVar3[5];
        puVar4[4] = puVar3[4];
        puVar4[5] = uVar1;
        uVar1 = puVar3[7];
        puVar4[6] = puVar3[6];
        puVar4[7] = uVar1;
        uVar1 = puVar3[9];
        puVar4[8] = puVar3[8];
        puVar4[9] = uVar1;
        uVar1 = puVar3[0xb];
        puVar4[10] = puVar3[10];
        puVar4[0xb] = uVar1;
        uVar1 = puVar3[0xd];
        puVar4[0xc] = puVar3[0xc];
        puVar4[0xd] = uVar1;
        uVar1 = puVar3[0xf];
        puVar4[0xe] = puVar3[0xe];
        puVar4[0xf] = uVar1;
        lVar2 = lVar2 + -1;
        puVar3 = puVar3 + 0x10;
        puVar4 = puVar4 + 0x10;
      } while (lVar2 != 0);
      this = (QByteArray *)(lVar6 + (longlong)param_1);
      QByteArray::QByteArray(this,this + lVar5);
      param_3 = param_3 + 0x21;
      param_1 = param_1 + 0x21;
    } while (param_1 != param_2);
  }
  return param_3;
}

/* [VA: 0x14048a8d0 | MOBILeditForensic.exe.c:757370] */
void FUN_14048a8d0(undefined8 param_1,undefined8 *param_2,undefined8 *param_3,QByteArray *param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  QByteArray *this;
  undefined8 *puVar5;
  undefined8 *puVar6;
  longlong lVar7;
  longlong lVar8;
  QByteArray local_res10 [8];
  undefined8 local_108 [32];
  
  this = (QByteArray *)QByteArray::QByteArray(local_res10,param_4);
  lVar7 = 2;
  lVar8 = 2;
  puVar5 = local_108;
  do {
    uVar1 = param_3[1];
    uVar2 = param_3[2];
    uVar3 = param_3[3];
    *puVar5 = *param_3;
    puVar5[1] = uVar1;
    uVar1 = param_3[4];
    uVar4 = param_3[5];
    puVar5[2] = uVar2;
    puVar5[3] = uVar3;
    uVar2 = param_3[6];
    uVar3 = param_3[7];
    puVar5[4] = uVar1;
    puVar5[5] = uVar4;
    uVar1 = param_3[8];
    uVar4 = param_3[9];
    puVar5[6] = uVar2;
    puVar5[7] = uVar3;
    uVar2 = param_3[10];
    uVar3 = param_3[0xb];
    puVar5[8] = uVar1;
    puVar5[9] = uVar4;
    uVar1 = param_3[0xc];
    uVar4 = param_3[0xd];
    puVar5[10] = uVar2;
    puVar5[0xb] = uVar3;
    uVar2 = param_3[0xe];
    uVar3 = param_3[0xf];
    puVar5[0xc] = uVar1;
    puVar5[0xd] = uVar4;
    puVar5[0xe] = uVar2;
    puVar5[0xf] = uVar3;
    lVar8 = lVar8 + -1;
    puVar5 = puVar5 + 0x10;
    param_3 = param_3 + 0x10;
  } while (lVar8 != 0);
  puVar5 = local_108;
  puVar6 = param_2;
  do {
    uVar1 = puVar5[1];
    uVar2 = puVar5[2];
    uVar3 = puVar5[3];
    *puVar6 = *puVar5;
    puVar6[1] = uVar1;
    uVar1 = puVar5[4];
    uVar4 = puVar5[5];
    puVar6[2] = uVar2;
    puVar6[3] = uVar3;
    uVar2 = puVar5[6];
    uVar3 = puVar5[7];
    puVar6[4] = uVar1;
    puVar6[5] = uVar4;
    uVar1 = puVar5[8];
    uVar4 = puVar5[9];
    puVar6[6] = uVar2;
    puVar6[7] = uVar3;
    uVar2 = puVar5[10];
    uVar3 = puVar5[0xb];
    puVar6[8] = uVar1;
    puVar6[9] = uVar4;
    uVar1 = puVar5[0xc];
    uVar4 = puVar5[0xd];
    puVar6[10] = uVar2;
    puVar6[0xb] = uVar3;
    uVar2 = puVar5[0xe];
    uVar3 = puVar5[0xf];
    puVar6[0xc] = uVar1;
    puVar6[0xd] = uVar4;
    puVar6[0xe] = uVar2;
    puVar6[0xf] = uVar3;
    lVar7 = lVar7 + -1;
    puVar5 = puVar5 + 0x10;
    puVar6 = puVar6 + 0x10;
  } while (lVar7 != 0);
  QByteArray::QByteArray((QByteArray *)(param_2 + 0x20),this);
  QByteArray::~QByteArray(this);
  return;
}

/* [VA: 0x14048aa00 | MOBILeditForensic.exe.c:757470] */
longlong * FUN_14048aa00(longlong *param_1,QByteArray *param_2)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  FUN_14048b8f0(param_1,param_2);
  return param_1;
}

/* [VA: 0x14048aa30 | MOBILeditForensic.exe.c:757482] */
void FUN_14048aa30(longlong *param_1)

{
  longlong lVar1;
  void *pvVar2;
  longlong lVar3;
  QByteArray *this;
  void *pvVar4;
  
  lVar3 = *param_1;
  if (lVar3 != 0) {
    lVar1 = param_1[1];
    if (lVar3 != lVar1) {
      this = (QByteArray *)(lVar3 + 0x100);
      do {
        QByteArray::~QByteArray(this);
        lVar3 = lVar3 + 0x108;
        this = this + 0x108;
      } while (lVar3 != lVar1);
    }
    pvVar2 = (void *)*param_1;
    pvVar4 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x108) * 0x108)) &&
       (pvVar4 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* [VA: 0x14048ab00 | MOBILeditForensic.exe.c:757520] */
void FUN_14048ab00(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] OpTeeRpmb::decryptFileFrames (VA: 0x14048ab20)
 * Original Unit : AndroidDecryptOpTeeRpmb.cpp
 * Source Line   : MOBILeditForensic.exe.c:757529
 * REA Evidence  : ev_cc9b792687650f1a6287322fe082ff3716ffff24f43ffa7403f5c45a7901e0df
 * Role          : OP-TEE RPMB secure storage AES-ECB FEK unwrapper & 256-byte (0x100) JEDEC frame ESSIV-CBC decryptor
 * ========================================================================== */
undefined8 * FUN_14048ab20(int *param_1,undefined8 *param_2,undefined8 *param_3)

{
  int iVar1;
  undefined8 uVar2;
  void *pvVar3;
  QByteArray QVar4;
  uint uVar5;
  undefined8 *puVar6;
  QByteArray *this;
  longlong *plVar7;
  undefined8 ******ppppppuVar8;
  longlong lVar9;
  QTextStream *this_00;
  QString *pQVar10;
  void *pvVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  uint uVar14;
  QByteArray local_res8 [8];
  QString local_res20 [8];
  undefined8 *****local_e8;
  undefined8 uStack_e0;
  undefined8 *local_d8;
  ulonglong local_d0;
  undefined8 *****local_c8;
  undefined8 uStack_c0;
  ulonglong local_b8;
  ulonglong uStack_b0;
  undefined8 *local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  ulonglong local_90;
  undefined4 local_88;
  undefined8 local_80 [2];
  ulonglong local_70;
  ulonglong local_68;
  undefined8 *local_60 [5];
  
  uVar14 = 0;
  local_88 = 0;
  uStack_c0 = 0;
  local_b8 = 0;
  uStack_b0 = 0xf;
  local_c8 = (undefined8 ******)0x0;
  local_a8 = (undefined8 *)0x0;
  uStack_a0 = 0;
  local_98 = 0;
  local_90 = 0;
  puVar6 = (undefined8 *)FUN_140e361a4(0x20);
  local_98 = 0x10;
  local_90 = 0x1f;
  uVar2 = *(undefined8 *)(param_1 + 6);
  *puVar6 = *(undefined8 *)(param_1 + 4);
  puVar6[1] = uVar2;
  *(undefined1 *)(puVar6 + 2) = 0;
  lVar9 = param_3[2];
  if (0xf < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  uStack_e0 = 0;
  local_d8 = (undefined8 *)0x0;
  local_d0 = 0xf;
  local_e8 = (undefined8 ******)0x0;
  local_88 = 4;
  local_a8 = puVar6;
  FUN_14030e3d0(&local_e8,0x10,(ulonglong)(byte)local_res8[0],0x10,'\0');
  ppppppuVar8 = &local_e8;
  if (0xf < local_d0) {
    ppppppuVar8 = (undefined8 ******)local_e8;
  }
  puVar6 = (undefined8 *)FUN_1405db000(0,puVar6,0x10,param_3,lVar9,ppppppuVar8,local_d8,0,0);
  if (local_d8 < puVar6) {
    uVar12 = (longlong)puVar6 - (longlong)local_d8;
    if (local_d0 - (longlong)local_d8 < uVar12) {
      FUN_14030e3d0(&local_e8,uVar12,(ulonglong)(byte)local_res8[0],uVar12,'\0');
    }
    else {
      ppppppuVar8 = &local_e8;
      if (0xf < local_d0) {
        ppppppuVar8 = (undefined8 ******)local_e8;
      }
      pvVar11 = (void *)((longlong)ppppppuVar8 + (longlong)local_d8);
      local_d8 = puVar6;
      memset(pvVar11,0,uVar12);
      *(undefined1 *)(uVar12 + (longlong)pvVar11) = 0;
    }
  }
  else {
    ppppppuVar8 = &local_e8;
    if (0xf < local_d0) {
      ppppppuVar8 = (undefined8 ******)local_e8;
    }
    local_d8 = puVar6;
    *(undefined1 *)((longlong)ppppppuVar8 + (longlong)puVar6) = 0;
  }
  QVar4 = local_res8[0];
  uVar5 = 0;
  if (param_1[1] != 0) {
    do {
      iVar1 = *param_1;
      this = (QByteArray *)QByteArray::mid((QByteArray *)(param_1 + 0x40),(int)local_res8,uVar14);
      plVar7 = (longlong *)QByteArray::toStdString(this);
      FUN_14048b1a0(local_80,plVar7,(short)(iVar1 + uVar14 >> 8),&local_e8);
      QByteArray::~QByteArray(local_res8);
      uVar13 = local_70;
      uVar12 = local_b8;
      if (local_70 == 0) {
        lVar9 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar9,local_60,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOpTeeRpmb.cpp"
                               ,0x2e);
        this_00 = QTextStream::operator<<((QTextStream *)*puVar6,"Failed decrypting RPMB block at ")
        ;
        pQVar10 = (QString *)QString::number((int)local_res20,iVar1 + uVar14 >> 8 & 0xffff);
        QTextStream::operator<<(this_00,pQVar10);
        QString::~QString(local_res20);
        if (local_60[0] != (undefined8 *)0x0) {
          (**(code **)*local_60[0])(local_60[0],1);
        }
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        if (0xf < local_68) {
          pvVar3 = (void *)CONCAT71(local_80[0]._1_7_,(undefined1)local_80[0]);
          pvVar11 = pvVar3;
          if ((0xfff < local_68 + 1) &&
             (pvVar11 = *(void **)((longlong)pvVar3 + -8),
             0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar11)))) goto LAB_14048aed9;
          thunk_FUN_140e3676c(pvVar11);
        }
        local_70 = 0;
        local_68 = 0xf;
        local_80[0]._0_1_ = 0;
        if (0xf < local_d0) {
          ppppppuVar8 = (undefined8 ******)local_e8;
          if ((0xfff < local_d0 + 1) &&
             (ppppppuVar8 = (undefined8 ******)local_e8[-1],
             0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)ppppppuVar8)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppppuVar8);
        }
        local_d8 = (undefined8 *)0x0;
        local_d0 = 0xf;
        local_e8 = (undefined8 *****)((ulonglong)local_e8 & 0xffffffffffffff00);
        if (0xf < local_90) {
          puVar6 = local_a8;
          if ((0xfff < local_90 + 1) &&
             (puVar6 = (undefined8 *)local_a8[-1],
             0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)puVar6)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(puVar6);
        }
        local_98 = 0;
        local_90 = 0xf;
        local_a8 = (undefined8 *)((ulonglong)local_a8 & 0xffffffffffffff00);
        if (uStack_b0 < 0x10) {
          return param_2;
        }
        ppppppuVar8 = (undefined8 ******)local_c8;
        if ((0xfff < uStack_b0 + 1) &&
           (ppppppuVar8 = (undefined8 ******)local_c8[-1],
           0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)ppppppuVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        goto LAB_14048b12c;
      }
      puVar6 = local_80;
      if (0xf < local_68) {
        puVar6 = (undefined8 *)CONCAT71(local_80[0]._1_7_,(undefined1)local_80[0]);
      }
      if (uStack_b0 - local_b8 < local_70) {
        FUN_140305a70(&local_c8,local_70,(ulonglong)(byte)QVar4,puVar6,local_70);
      }
      else {
        ppppppuVar8 = &local_c8;
        if (0xf < uStack_b0) {
          ppppppuVar8 = (undefined8 ******)local_c8;
        }
        pvVar11 = (void *)((longlong)ppppppuVar8 + local_b8);
        local_b8 = local_b8 + local_70;
        memmove(pvVar11,puVar6,local_70);
        *(undefined1 *)((longlong)ppppppuVar8 + uVar12 + uVar13) = 0;
      }
      if (0xf < local_68) {
        pvVar3 = (void *)CONCAT71(local_80[0]._1_7_,(undefined1)local_80[0]);
        pvVar11 = pvVar3;
        if ((0xfff < local_68 + 1) &&
           (pvVar11 = *(void **)((longlong)pvVar3 + -8),
           0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar11)))) {
LAB_14048aed9:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar11);
      }
      uVar14 = uVar14 + 0x100;
      uVar5 = param_1[1];
    } while (uVar14 < uVar5);
  }
  uVar12 = (ulonglong)uVar5;
  if (local_b8 < uVar12) {
    uVar13 = uVar12 - local_b8;
    if (uStack_b0 - local_b8 < uVar13) {
      FUN_14030e3d0(&local_c8,uVar13,(ulonglong)(byte)local_res8[0],uVar13,'\0');
    }
    else {
      ppppppuVar8 = &local_c8;
      if (0xf < uStack_b0) {
        ppppppuVar8 = (undefined8 ******)local_c8;
      }
      pvVar11 = (void *)((longlong)ppppppuVar8 + local_b8);
      local_b8 = uVar12;
      memset(pvVar11,0,uVar13);
      *(undefined1 *)((longlong)pvVar11 + uVar13) = 0;
    }
  }
  else {
    ppppppuVar8 = &local_c8;
    if (0xf < uStack_b0) {
      ppppppuVar8 = (undefined8 ******)local_c8;
    }
    local_b8 = uVar12;
    *(undefined1 *)((longlong)ppppppuVar8 + uVar12) = 0;
  }
  *param_2 = local_c8;
  param_2[1] = uStack_c0;
  param_2[2] = local_b8;
  param_2[3] = uStack_b0;
  local_b8 = 0;
  uStack_b0 = 0xf;
  local_c8 = (undefined8 *****)((ulonglong)local_c8 & 0xffffffffffffff00);
  if (0xf < local_d0) {
    ppppppuVar8 = (undefined8 ******)local_e8;
    if ((0xfff < local_d0 + 1) &&
       (ppppppuVar8 = (undefined8 ******)local_e8[-1],
       0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)ppppppuVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppppuVar8);
  }
  local_d8 = (undefined8 *)0x0;
  local_d0 = 0xf;
  local_e8 = (undefined8 *****)((ulonglong)local_e8 & 0xffffffffffffff00);
  if (0xf < local_90) {
    puVar6 = local_a8;
    if ((0xfff < local_90 + 1) &&
       (puVar6 = (undefined8 *)local_a8[-1],
       0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)puVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar6);
  }
  local_98 = 0;
  local_90 = 0xf;
  local_a8 = (undefined8 *)((ulonglong)local_a8 & 0xffffffffffffff00);
  if (0xf < uStack_b0) {
    ppppppuVar8 = (undefined8 ******)local_c8;
    if ((0xfff < uStack_b0 + 1) &&
       (ppppppuVar8 = (undefined8 ******)local_c8[-1],
       0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)local_c8[-1])))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
LAB_14048b12c:
    local_90 = 0xf;
    local_98 = 0;
    thunk_FUN_140e3676c(ppppppuVar8);
  }
  return param_2;
}

/* [VA: 0x14048b150 | MOBILeditForensic.exe.c:757812] */
void FUN_14048b150(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 0x108)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x14048b1a0 | MOBILeditForensic.exe.c:757830] */
undefined8 *
FUN_14048b1a0(undefined8 *param_1,longlong *param_2,undefined2 param_3,undefined8 *param_4)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  void *pvVar5;
  void *pvVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  undefined8 *local_60;
  undefined8 local_58 [2];
  longlong local_48;
  ulonglong local_40;
  
  FUN_14048b550(local_58,param_4,param_3);
  if (local_48 == 0) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_60,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOpTeeRpmb.cpp"
                           ,0x17);
    QTextStream::operator<<((QTextStream *)*puVar2,"Failed computing essiv");
    if (local_60 != (undefined8 *)0x0) {
      (**(code **)*local_60)(local_60,1);
    }
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    if (0xf < local_40) {
      pvVar6 = (void *)CONCAT71(local_58[0]._1_7_,(undefined1)local_58[0]);
      pvVar5 = pvVar6;
      if ((0xfff < local_40 + 1) &&
         (pvVar5 = *(void **)((longlong)pvVar6 + -8),
         0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar5)))) {
LAB_14048b45f:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar5);
    }
    local_48 = 0;
    local_40 = 0xf;
    local_58[0]._0_1_ = 0;
    if (0xf < (ulonglong)param_2[3]) {
      pvVar5 = (void *)*param_2;
      pvVar6 = pvVar5;
      if ((0xfff < param_2[3] + 1U) &&
         (pvVar6 = *(void **)((longlong)pvVar5 + -8),
         0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar6)))) {
LAB_14048b466:
        local_40 = 0xf;
        local_48 = 0;
        local_58[0]._0_1_ = 0;
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar6);
    }
    param_2[2] = 0;
    param_2[3] = 0xf;
  }
  else {
    puVar2 = local_58;
    if (0xf < local_40) {
      puVar2 = (undefined8 *)CONCAT71(local_58[0]._1_7_,(undefined1)local_58[0]);
    }
    puVar8 = param_4;
    if (0xf < (ulonglong)param_4[3]) {
      puVar8 = (undefined8 *)*param_4;
    }
    lVar1 = param_4[2];
    plVar7 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      plVar7 = (longlong *)*param_2;
    }
    local_60 = (undefined8 *)param_2[2];
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    FUN_1403d2fd0(param_1,(ulonglong)local_60,'\0');
    puVar3 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar3 = (undefined8 *)*param_1;
    }
    uVar4 = FUN_1405db000(1,plVar7,(ulonglong)local_60,puVar8,lVar1,puVar3,(undefined8 *)param_1[2],
                          puVar2,0);
    FUN_1403d2fd0(param_1,uVar4,'\0');
    if (0xf < local_40) {
      pvVar6 = (void *)CONCAT71(local_58[0]._1_7_,(undefined1)local_58[0]);
      pvVar5 = pvVar6;
      if ((0xfff < local_40 + 1) &&
         (pvVar5 = *(void **)((longlong)pvVar6 + -8),
         0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar5)))) goto LAB_14048b45f;
      thunk_FUN_140e3676c(pvVar5);
    }
    local_48 = 0;
    local_40 = 0xf;
    local_58[0]._0_1_ = 0;
    uVar4 = param_2[3];
    if (0xf < uVar4) {
      pvVar5 = (void *)*param_2;
      pvVar6 = pvVar5;
      if ((0xfff < uVar4 + 1) &&
         (pvVar6 = *(void **)((longlong)pvVar5 + -8),
         0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar6)))) goto LAB_14048b466;
      thunk_FUN_140e3676c(pvVar6);
    }
    param_2[2] = 0;
    param_2[3] = 0xf;
  }
  *(undefined1 *)param_2 = 0;
  return param_1;
}

/* [VA: 0x14048b470 | MOBILeditForensic.exe.c:757952] */
undefined8 * FUN_14048b470(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  
  puVar4 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar4 = (undefined8 *)*param_3;
  }
  lVar1 = param_3[2];
  puVar5 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar5 = (undefined8 *)*param_2;
  }
  uVar3 = param_2[2];
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  FUN_1403d2fd0(param_1,uVar3,'\0');
  puVar2 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar2 = (undefined8 *)*param_1;
  }
  uVar3 = FUN_1405db000(0,puVar5,uVar3,puVar4,lVar1,puVar2,(undefined8 *)param_1[2],0,0);
  FUN_1403d2fd0(param_1,uVar3,'\0');
  return param_1;
}

/* [VA: 0x14048b550 | MOBILeditForensic.exe.c:757988] */
undefined8 * FUN_14048b550(undefined8 *param_1,undefined8 param_2,undefined2 param_3)

{
  Algorithm AVar1;
  QByteArray *pQVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  undefined8 ****ppppuVar5;
  undefined8 ****ppppuVar6;
  QByteArray local_res20 [8];
  QByteArray local_80 [8];
  basic_string<> local_78 [8];
  undefined8 ***local_70;
  undefined8 uStack_68;
  ulonglong local_60;
  ulonglong local_58;
  undefined8 ***local_50 [2];
  longlong local_40;
  ulonglong local_38;
  
  AVar1 = QByteArray::fromStdString(local_78);
  pQVar2 = (QByteArray *)QCryptographicHash::hash(local_80,AVar1);
  pQVar2 = (QByteArray *)QByteArray::mid(pQVar2,(int)local_res20,0);
  QByteArray::toStdString(pQVar2);
  QByteArray::~QByteArray(local_res20);
  QByteArray::~QByteArray(local_80);
  QByteArray::~QByteArray((QByteArray *)local_78);
  local_70 = (undefined8 ***)0x0;
  uStack_68 = 0;
  local_60 = 0;
  local_58 = 0;
  local_70 = (undefined8 ***)FUN_140e361a4(0x20);
  local_60 = 0x10;
  local_58 = 0x1f;
  *local_70 = (undefined8 ***)0x0;
  local_70[1] = (undefined8 ***)0x0;
  *(undefined1 *)(local_70 + 2) = 0;
  *(undefined2 *)local_70 = param_3;
  uVar4 = local_60;
  ppppuVar5 = local_50;
  if (0xf < local_38) {
    ppppuVar5 = (undefined8 ****)local_50[0];
  }
  ppppuVar6 = &local_70;
  if (0xf < local_58) {
    ppppuVar6 = (undefined8 ****)local_70;
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  FUN_1403d2fd0(param_1,local_60 + 0x10,'\0');
  puVar3 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar3 = (undefined8 *)*param_1;
  }
  uVar4 = FUN_1405db950(0,ppppuVar6,uVar4,ppppuVar5,local_40,puVar3,(undefined8 *)param_1[2],0,0);
  FUN_1403d2fd0(param_1,uVar4,'\0');
  if (0xf < local_58) {
    ppppuVar5 = (undefined8 ****)local_70;
    if ((0xfff < local_58 + 1) &&
       (ppppuVar5 = (undefined8 ****)local_70[-1],
       0x1f < (ulonglong)((longlong)local_70 + (-8 - (longlong)ppppuVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar5);
  }
  local_60 = 0;
  local_58 = 0xf;
  local_70 = (undefined8 ***)((ulonglong)local_70 & 0xffffffffffffff00);
  if (0xf < local_38) {
    ppppuVar5 = (undefined8 ****)local_50[0];
    if ((0xfff < local_38 + 1) &&
       (ppppuVar5 = (undefined8 ****)local_50[0][-1],
       0x1f < (ulonglong)((longlong)local_50[0] + (-8 - (longlong)ppppuVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar5);
  }
  return param_1;
}

/* [VA: 0x14048b770 | MOBILeditForensic.exe.c:758075] */
undefined8 * FUN_14048b770(longlong param_1,undefined8 *param_2)

{
  size_t sVar1;
  
  sVar1 = 0xffffffffffffffff;
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  do {
    sVar1 = sVar1 + 1;
  } while (*(char *)(param_1 + 0x20 + sVar1) != '\0');
  FUN_1400ff800(param_2,(void *)(param_1 + 0x20),sVar1);
  return param_2;
}

/* [VA: 0x14048b7b0 | MOBILeditForensic.exe.c:758094] */
longlong FUN_14048b7b0(longlong *param_1,undefined8 *param_2)

{
  longlong lVar1;
  undefined8 *****pppppuVar2;
  ulonglong uVar3;
  int iVar4;
  undefined8 ******ppppppuVar5;
  undefined8 *_Buf2;
  void *pvVar6;
  longlong lVar7;
  size_t sVar8;
  bool bVar9;
  undefined8 *****local_48;
  undefined8 uStack_40;
  size_t local_38;
  ulonglong local_30;
  
  lVar7 = *param_1;
  lVar1 = param_1[1];
  if (lVar7 != lVar1) {
    pvVar6 = (void *)(lVar7 + 0x20);
    do {
      local_38 = 0;
      local_48 = (undefined8 ******)0x0;
      uStack_40 = 0;
      local_30 = 0;
      sVar8 = 0xffffffffffffffff;
      do {
        sVar8 = sVar8 + 1;
      } while (*(char *)((longlong)pvVar6 + sVar8) != '\0');
      FUN_1400ff800(&local_48,pvVar6,sVar8);
      uVar3 = local_30;
      pppppuVar2 = local_48;
      _Buf2 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        _Buf2 = (undefined8 *)*param_2;
      }
      ppppppuVar5 = &local_48;
      if (0xf < local_30) {
        ppppppuVar5 = (undefined8 ******)local_48;
      }
      if (local_38 == param_2[2]) {
        if (local_38 == 0) {
          bVar9 = true;
        }
        else {
          iVar4 = memcmp(ppppppuVar5,_Buf2,local_38);
          bVar9 = iVar4 == 0;
        }
      }
      else {
        bVar9 = false;
      }
      if (0xf < uVar3) {
        ppppppuVar5 = (undefined8 ******)pppppuVar2;
        if ((0xfff < uVar3 + 1) &&
           (ppppppuVar5 = (undefined8 ******)pppppuVar2[-1],
           0x1f < (ulonglong)((longlong)pppppuVar2 + (-8 - (longlong)ppppppuVar5)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppppuVar5);
      }
      if (bVar9) {
        return lVar7;
      }
      lVar7 = lVar7 + 0x108;
      pvVar6 = (void *)((longlong)pvVar6 + 0x108);
    } while (lVar7 != lVar1);
  }
  return 0;
}

/* [VA: 0x14048b8f0 | MOBILeditForensic.exe.c:758170] */
undefined8 FUN_14048b8f0(longlong *param_1,QByteArray *param_2)

{
  longlong lVar1;
  uint uVar2;
  undefined8 *puVar3;
  undefined1 (*pauVar4) [16];
  QTextStream *pQVar5;
  char *pcVar6;
  uint uVar7;
  longlong lVar8;
  undefined8 uVar9;
  QByteArray *pQVar10;
  ulonglong uVar11;
  longlong local_res8;
  undefined8 *local_res10;
  undefined8 local_128;
  byte bStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined4 local_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 local_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  
  QByteArray::QByteArray((QByteArray *)&local_res8);
  lVar8 = *param_1;
  lVar1 = param_1[1];
  if (lVar8 != lVar1) {
    pQVar10 = (QByteArray *)(lVar8 + 0x100);
    do {
      QByteArray::~QByteArray(pQVar10);
      lVar8 = lVar8 + 0x108;
      pQVar10 = pQVar10 + 0x108;
    } while (lVar8 != lVar1);
    param_1[1] = *param_1;
  }
  if (*(uint *)(*(longlong *)param_2 + 4) < 0x80) {
    lVar8 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar8,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOpTeeRpmb.cpp"
                           ,0x4c);
    QTextStream::operator<<((QTextStream *)*puVar3,"Failed reading rpmb fs partition");
  }
  else {
    pauVar4 = (undefined1 (*) [16])QByteArray::data(param_2);
    uVar2 = SUB164(*pauVar4,0);
    uVar7 = SUB164(*pauVar4,4);
    local_118 = *(undefined8 *)pauVar4[1];
    uStack_110 = *(undefined8 *)(pauVar4[1] + 8);
    local_108 = *(undefined8 *)pauVar4[2];
    uStack_100 = *(undefined8 *)(pauVar4[2] + 8);
    local_f8 = *(undefined8 *)pauVar4[3];
    uStack_f0 = *(undefined8 *)(pauVar4[3] + 8);
    local_e8 = *(undefined8 *)pauVar4[4];
    uStack_e0 = *(undefined8 *)(pauVar4[4] + 8);
    local_d8 = *(undefined8 *)pauVar4[5];
    uStack_d0 = *(undefined8 *)(pauVar4[5] + 8);
    local_c8 = *(undefined4 *)pauVar4[6];
    uStack_c4 = *(undefined4 *)(pauVar4[6] + 4);
    uStack_c0 = *(undefined4 *)(pauVar4[6] + 8);
    uStack_bc = *(undefined4 *)(pauVar4[6] + 0xc);
    local_b8 = *(undefined4 *)pauVar4[7];
    uStack_b4 = *(undefined4 *)(pauVar4[7] + 4);
    uStack_b0 = *(undefined4 *)(pauVar4[7] + 8);
    uStack_ac = *(undefined4 *)(pauVar4[7] + 0xc);
    if (uVar2 == 0x52504d42) {
      if ((uVar7 - 2 & 0xfffffffd) == 0) {
        uVar11 = 0x200;
        if (0x2ff < *(uint *)(*(longlong *)param_2 + 4)) {
          do {
            pcVar6 = QByteArray::data(param_2);
            pcVar6 = pcVar6 + uVar11;
            lVar8 = 2;
            puVar3 = &local_128;
            do {
              uVar9 = *(undefined8 *)(pcVar6 + 8);
              *puVar3 = *(undefined8 *)pcVar6;
              puVar3[1] = uVar9;
              uVar9 = *(undefined8 *)(pcVar6 + 0x18);
              puVar3[2] = *(undefined8 *)(pcVar6 + 0x10);
              puVar3[3] = uVar9;
              uVar9 = *(undefined8 *)(pcVar6 + 0x28);
              puVar3[4] = *(undefined8 *)(pcVar6 + 0x20);
              puVar3[5] = uVar9;
              uVar9 = *(undefined8 *)(pcVar6 + 0x38);
              puVar3[6] = *(undefined8 *)(pcVar6 + 0x30);
              puVar3[7] = uVar9;
              uVar9 = *(undefined8 *)(pcVar6 + 0x48);
              puVar3[8] = *(undefined8 *)(pcVar6 + 0x40);
              puVar3[9] = uVar9;
              uVar9 = *(undefined8 *)(pcVar6 + 0x58);
              puVar3[10] = *(undefined8 *)(pcVar6 + 0x50);
              puVar3[0xb] = uVar9;
              uVar9 = *(undefined8 *)(pcVar6 + 0x68);
              puVar3[0xc] = *(undefined8 *)(pcVar6 + 0x60);
              puVar3[0xd] = uVar9;
              uVar9 = *(undefined8 *)(pcVar6 + 0x78);
              puVar3[0xe] = *(undefined8 *)(pcVar6 + 0x70);
              puVar3[0xf] = uVar9;
              pcVar6 = pcVar6 + 0x80;
              lVar8 = lVar8 + -1;
              puVar3 = puVar3 + 0x10;
            } while (lVar8 != 0);
            if ((bStack_120 & 2) != 0) {
              uVar9 = 1;
              goto LAB_14048bc13;
            }
            uVar2 = (uint)((ulonglong)local_128 >> 0x28);
            uVar7 = uVar2 + 1;
            if ((char)((ulonglong)local_128 >> 0x20) == '\0') {
              uVar7 = uVar2;
            }
            pQVar10 = (QByteArray *)QByteArray::mid(param_2,(int)&local_res10,(int)local_128);
            QByteArray::operator=((QByteArray *)&local_res8,pQVar10);
            QByteArray::~QByteArray((QByteArray *)&local_res10);
            if (*(int *)(local_res8 + 4) != uVar7 * 0x100) {
              lVar8 = FUN_1400e1f80();
              puVar3 = FUN_140565240(lVar8,&local_res10,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOpTeeRpmb.cpp"
                                     ,0x6e);
              QTextStream::operator<<((QTextStream *)*puVar3,"Failed reading rpmb file content");
              goto LAB_14048bbfe;
            }
            puVar3 = (undefined8 *)param_1[1];
            if (puVar3 == (undefined8 *)param_1[2]) {
              FUN_14048a570(param_1,puVar3,&local_128,(QByteArray *)&local_res8);
            }
            else {
              FUN_14048a8d0(param_1,puVar3,&local_128,(QByteArray *)&local_res8);
              param_1[1] = param_1[1] + 0x108;
            }
            uVar11 = (ulonglong)((int)uVar11 + 0x100);
          } while (uVar11 + 0x100 <= (ulonglong)(longlong)*(int *)(*(longlong *)param_2 + 4));
        }
        lVar8 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar8,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOpTeeRpmb.cpp"
                               ,0x5e);
        QTextStream::operator<<((QTextStream *)*puVar3,"RPMB FAT entry out of range");
      }
      else {
        lVar8 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar8,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOpTeeRpmb.cpp"
                               ,0x58);
        pQVar5 = QTextStream::operator<<
                           ((QTextStream *)*puVar3,"Unknown rpmb fs partition version ");
        QTextStream::operator<<(pQVar5,uVar7);
      }
    }
    else {
      lVar8 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar8,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOpTeeRpmb.cpp"
                             ,0x53);
      pQVar5 = QTextStream::operator<<((QTextStream *)*puVar3,"Bad rpmb fs partition magic");
      QTextStream::operator<<(pQVar5,uVar2);
    }
  }
LAB_14048bbfe:
  if (local_res10 != (undefined8 *)0x0) {
    (**(code **)*local_res10)(local_res10,1);
  }
  uVar9 = 0;
LAB_14048bc13:
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  return uVar9;
}

/* [VA: 0x14048bc90 | MOBILeditForensic.exe.c:758354] */
void FUN_14048bc90(undefined8 *param_1)

{
  if (*(char *)(param_1 + 1) != '\0') {
    ASN1_item_free(*(undefined8 *)*param_1,&DAT_141cf5e40);
  }
  return;
}

/* [VA: 0x14048bcc0 | MOBILeditForensic.exe.c:758365] */
void FUN_14048bcc0(undefined8 *param_1)

{
  if (*(char *)(param_1 + 1) != '\0') {
    ASN1_item_free(*(undefined8 *)*param_1,&DAT_141cf5e00);
  }
  return;
}

/* [VA: 0x14048bcf0 | MOBILeditForensic.exe.c:758376] */
void FUN_14048bcf0(undefined8 *param_1)

{
  if (*(char *)(param_1 + 1) != '\0') {
    ASN1_item_free(*(undefined8 *)*param_1,&DAT_141cf5e80);
  }
  return;
}

/* [VA: 0x14048bd20 | MOBILeditForensic.exe.c:758387] */
void FUN_14048bd20(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if ((char)param_1[4] != '\0') {
    if (0xf < (ulonglong)param_1[3]) {
      pvVar1 = (void *)*param_1;
      pvVar2 = pvVar1;
      if ((0xfff < param_1[3] + 1U) &&
         (pvVar2 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar2);
    }
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
  }
  return;
}

/* [VA: 0x14048bdb0 | MOBILeditForensic.exe.c:758414] */
void FUN_14048bdb0(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x80)) {
    pvVar1 = *(void **)(param_1 + 0x68);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x80) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_14048bef4;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x80) = 0xf;
  *(undefined8 *)(param_1 + 0x78) = 0;
  *(undefined1 *)(param_1 + 0x68) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0x60)) {
    pvVar1 = *(void **)(param_1 + 0x48);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x60) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_14048bef4;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x58) = 0;
  *(undefined8 *)(param_1 + 0x60) = 0xf;
  *(undefined1 *)(param_1 + 0x48) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0x40)) {
    pvVar1 = *(void **)(param_1 + 0x28);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x40) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_14048bef4;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0xf;
  *(undefined1 *)(param_1 + 0x28) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0x20)) {
    pvVar1 = *(void **)(param_1 + 8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x20) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_14048bef4:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0xf;
  *(undefined1 *)(param_1 + 8) = 0;
  return;
}
