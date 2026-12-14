/*
 * File: 04_tee_samsung_teegris_kinibi_mdfpp.c
 * Subsystem: Samsung Exynos Teegris TEE, Trustonic Kinibi (t-base) & Knox MDFPP KM_EKEY_BLOB Decryptor
 * Original Units: AndroidDecryptKinibiTee.cpp, AndroidDecryptTeegrisTee.cpp, AndroidDecryptMdfppKeymaster.cpp, AndroidDecryptTrustonicTrustlets.cpp
 * VA Ranges: 0x14045c9e0..0x14045dc80, 0x140463850..0x140464920, 0x14048bf00..0x14048f9c0
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x14045c9e0 | MOBILeditForensic.exe.c:723397] */
undefined8 FUN_14045c9e0(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  void **ppvVar1;
  undefined8 uVar2;
  bool bVar3;
  bool bVar4;
  QVariant *pQVar5;
  longlong lVar6;
  undefined8 *puVar7;
  void **ppvVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  char *pcVar11;
  QByteArray *pQVar12;
  longlong *plVar13;
  undefined8 *puVar14;
  void *pvVar15;
  void *pvVar16;
  undefined1 *puVar17;
  undefined4 uVar18;
  undefined4 local_res8;
  undefined4 uStackX_c;
  longlong local_res10;
  QByteArray local_res18 [8];
  longlong local_res20;
  undefined8 *local_118;
  undefined8 local_110;
  undefined4 uStack_108;
  undefined4 uStack_104;
  void *local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  ulonglong uStack_d8;
  QByteArray local_d0 [8];
  undefined4 local_c8;
  void *local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  ulonglong uStack_a8;
  undefined1 local_a0 [8];
  undefined4 local_98;
  void *local_90;
  longlong lStack_88;
  longlong local_80;
  ulonglong uStack_78;
  undefined1 local_70 [8];
  undefined8 local_68 [5];
  
  puVar7 = (undefined8 *)0x0;
  local_res8 = 0;
  uVar18 = 2;
  pQVar5 = FUN_140415a30(*(undefined8 **)(param_1 + 0x18),(QVariant *)&local_110,2);
  QVariant::toByteArray(pQVar5);
  QVariant::~QVariant((QVariant *)&local_110);
  if (*(int *)(local_res10 + 4) == 0) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_118,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptKinibiTee.cpp"
                           ,0x6e);
    QTextStream::operator<<((QTextStream *)*puVar7,"Cannot get Kinibi master key");
    if (local_118 != (undefined8 *)0x0) {
      (**(code **)*local_118)(local_118,1);
    }
    uVar9 = 0;
  }
  else {
    pQVar5 = FUN_140415a30(*(undefined8 **)(param_1 + 0x18),(QVariant *)&local_f0,5);
    QVariant::toByteArray(pQVar5);
    QVariant::~QVariant((QVariant *)&local_f0);
    if (*(uint *)(local_res20 + 4) < 4) {
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_118,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptKinibiTee.cpp"
                             ,0x74);
      QTextStream::operator<<((QTextStream *)*puVar7,"Invalid Kinibi hwCode size");
      if (local_118 != (undefined8 *)0x0) {
        (**(code **)*local_118)(local_118,1);
      }
      uVar9 = 0;
    }
    else {
      local_110 = local_68;
      uStack_e8 = 0;
      local_e0 = 6;
      uStack_d8 = 0xf;
      local_f0 = (void *)0x6174656d6276;
      ppvVar8 = (void **)FUN_14041b2b0(*(longlong **)(param_1 + 8),local_68,&local_f0,param_4);
      uVar9 = FUN_140416ba0(*(undefined8 **)(param_1 + 0x18));
      FUN_140415bc0((QByteArray *)&local_res8,(int)uVar9,ppvVar8);
      if (0xf < uStack_d8) {
        pvVar16 = local_f0;
        if ((0xfff < uStack_d8 + 1) &&
           (pvVar16 = *(void **)((longlong)local_f0 + -8),
           0x1f < (ulonglong)((longlong)local_f0 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar16);
      }
      if (*(int *)(CONCAT44(uStackX_c,local_res8) + 4) == 0) {
        lVar6 = FUN_1400e1f80();
        puVar10 = FUN_140565240(lVar6,&local_118,3,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptKinibiTee.cpp"
                                ,0x7a);
        QTextStream::operator<<((QTextStream *)*puVar10,"Kinibi ROT is empty");
        if (local_118 != (undefined8 *)0x0) {
          (**(code **)*local_118)(local_118,1);
        }
      }
      QCryptographicHash::hash(local_res18,(Algorithm)&local_res10);
      local_110._0_4_ = 9;
      pcVar11 = QByteArray::data(local_res18);
      local_110._4_4_ = (undefined4)*(undefined8 *)pcVar11;
      uStack_108 = (undefined4)((ulonglong)*(undefined8 *)pcVar11 >> 0x20);
      uStack_104 = *(undefined4 *)(pcVar11 + 8);
      pcVar11 = QByteArray::data((QByteArray *)&local_res20);
      local_110._4_4_ = *(undefined4 *)pcVar11;
      QByteArray::QByteArray((QByteArray *)&local_118,(char *)&local_110,0x10);
      QByteArray::operator=((QByteArray *)(param_1 + 0x58),(QByteArray *)&local_118);
      QByteArray::~QByteArray((QByteArray *)&local_118);
      pQVar12 = (QByteArray *)QByteArray::QByteArray(local_d0,(QByteArray *)&local_res10);
      pQVar12 = QByteArray::append(pQVar12,local_res18);
      QByteArray::QByteArray((QByteArray *)&local_118,pQVar12);
      QByteArray::~QByteArray(local_d0);
      pQVar12 = (QByteArray *)
                QCryptographicHash::hash((QByteArray *)&local_110,(Algorithm)&local_118);
      pQVar12 = FUN_1405e0e10((QByteArray *)&local_f0,pQVar12,(QByteArray *)(param_1 + 0x58));
      QByteArray::operator=((QByteArray *)(param_1 + 0x60),pQVar12);
      QByteArray::~QByteArray((QByteArray *)&local_f0);
      QByteArray::~QByteArray((QByteArray *)&local_110);
      QByteArray::~QByteArray((QByteArray *)&local_118);
      if (*(int *)(CONCAT44(uStackX_c,local_res8) + 4) == 0) {
        local_110._4_4_ = 0;
        uStack_108 = 0;
        uStack_104 = 0;
        local_110._0_4_ = 0;
        local_c8 = 2;
        local_c0 = (void *)0x0;
        uStack_b8 = 0;
        local_b0 = 0;
        uStack_a8 = 0xf;
        local_a0[0] = 0;
        bVar4 = false;
        bVar3 = true;
        puVar17 = local_a0;
        ppvVar8 = &local_c0;
      }
      else {
        plVar13 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res8);
        local_90 = (void *)*plVar13;
        local_80 = plVar13[2];
        uStack_78 = plVar13[3];
        plVar13[2] = 0;
        plVar13[3] = 0xf;
        *(undefined1 *)plVar13 = 0;
        local_98 = 0;
        lStack_88 = plVar13[1];
        local_70[0] = 1;
        if (0xf < (ulonglong)plVar13[3]) {
          pvVar16 = (void *)*plVar13;
          pvVar15 = pvVar16;
          if ((0xfff < plVar13[3] + 1U) &&
             (pvVar15 = *(void **)((longlong)pvVar16 + -8),
             0x1f < (ulonglong)((longlong)pvVar16 + (-8 - (longlong)pvVar15)))) goto LAB_14045cee9;
          thunk_FUN_140e3676c(pvVar15);
        }
        plVar13[2] = 0;
        plVar13[3] = 0xf;
        *(undefined1 *)plVar13 = 0;
        bVar4 = true;
        bVar3 = false;
        puVar17 = local_70;
        ppvVar8 = &local_90;
        uVar18 = 0;
      }
      *(undefined4 *)(param_1 + 0x68) = uVar18;
      ppvVar1 = (void **)(param_1 + 0x70);
      if (ppvVar1 != ppvVar8) {
        if (0xf < *(ulonglong *)(param_1 + 0x88)) {
          pvVar16 = *ppvVar1;
          pvVar15 = pvVar16;
          if ((0xfff < *(ulonglong *)(param_1 + 0x88) + 1) &&
             (pvVar15 = *(void **)((longlong)pvVar16 + -8),
             0x1f < (ulonglong)((longlong)pvVar16 + (-8 - (longlong)pvVar15)))) goto LAB_14045cee9;
          thunk_FUN_140e3676c(pvVar15);
        }
        *(undefined8 *)(param_1 + 0x88) = 0xf;
        pvVar16 = ppvVar8[1];
        *ppvVar1 = *ppvVar8;
        *(void **)(param_1 + 0x78) = pvVar16;
        pvVar16 = ppvVar8[3];
        *(void **)(param_1 + 0x80) = ppvVar8[2];
        *(void **)(param_1 + 0x88) = pvVar16;
        ppvVar8[2] = (void *)0x0;
        ppvVar8[3] = (void *)0xf;
        *(undefined1 *)ppvVar8 = 0;
      }
      *(undefined1 *)(param_1 + 0x90) = *puVar17;
      if ((bVar3) && (0xf < uStack_a8)) {
        pvVar16 = local_c0;
        if ((0xfff < uStack_a8 + 1) &&
           (pvVar16 = *(void **)((longlong)local_c0 + -8),
           0x1f < (ulonglong)((longlong)local_c0 + (-8 - (longlong)pvVar16)))) goto LAB_14045cee9;
        thunk_FUN_140e3676c(pvVar16);
      }
      if ((bVar4) && (0xf < uStack_78)) {
        pvVar16 = local_90;
        if ((0xfff < uStack_78 + 1) &&
           (pvVar16 = *(void **)((longlong)local_90 + -8),
           0x1f < (ulonglong)((longlong)local_90 + (-8 - (longlong)pvVar16)))) {
LAB_14045cee9:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar16);
      }
      puVar10 = (undefined8 *)FUN_140e361a4(0x28);
      local_110._0_4_ = SUB84(puVar10,0);
      local_110._4_4_ = (undefined4)((ulonglong)puVar10 >> 0x20);
      local_118 = puVar7;
      if (puVar10 != (undefined8 *)0x0) {
        puVar14 = (undefined8 *)
                  QUuid::QUuid((QUuid *)&local_f0,"07060000-0000-0000-0000-00000000004d");
        uVar9 = *puVar14;
        uVar2 = puVar14[1];
        *(undefined1 *)(puVar10 + 1) = 1;
        puVar10[2] = param_1;
        puVar10[3] = uVar9;
        puVar10[4] = uVar2;
        *puVar10 = qunlocking::CAndroidDecryptKinibiTrustonicKeymaster::vftable;
        local_118 = puVar10;
      }
      local_110._0_4_ = 0;
      local_110._4_4_ = 0;
      FUN_140457240(param_1,(longlong *)&local_118);
      puVar14 = (undefined8 *)FUN_140e361a4(0x28);
      local_110._0_4_ = SUB84(puVar14,0);
      local_110._4_4_ = (undefined4)((ulonglong)puVar14 >> 0x20);
      puVar10 = puVar7;
      if (puVar14 != (undefined8 *)0x0) {
        puVar10 = (undefined8 *)
                  QUuid::QUuid((QUuid *)&local_f0,"07061000-0000-0000-0000-000000000000");
        uVar9 = *puVar10;
        uVar2 = puVar10[1];
        *(undefined1 *)(puVar14 + 1) = 1;
        puVar14[2] = param_1;
        puVar14[3] = uVar9;
        puVar14[4] = uVar2;
        *puVar14 = qunlocking::CAndroidDecryptKinibiTrustonicGatekeeper::vftable;
        puVar10 = puVar14;
      }
      local_110._0_4_ = 0;
      local_110._4_4_ = 0;
      local_118 = puVar10;
      FUN_1404571e0(param_1,(longlong *)&local_118);
      puVar10 = (undefined8 *)FUN_140e361a4(0x28);
      local_110._0_4_ = SUB84(puVar10,0);
      local_110._4_4_ = (undefined4)((ulonglong)puVar10 >> 0x20);
      if (puVar10 != (undefined8 *)0x0) {
        puVar7 = (undefined8 *)
                 QUuid::QUuid((QUuid *)&local_f0,"ffffffff-0000-0000-0000-00000000003e");
        uVar9 = *puVar7;
        uVar2 = puVar7[1];
        *(undefined1 *)(puVar10 + 1) = 1;
        puVar10[2] = param_1;
        puVar10[3] = uVar9;
        puVar10[4] = uVar2;
        *puVar10 = qunlocking::CAndroidDecryptKinibiMdfppKeymaster::vftable;
        puVar7 = puVar10;
      }
      local_110._0_4_ = 0;
      local_110._4_4_ = 0;
      local_118 = puVar7;
      FUN_140457240(param_1,(longlong *)&local_118);
      uVar9 = 1;
      QByteArray::~QByteArray(local_res18);
      QByteArray::~QByteArray((QByteArray *)&local_res8);
    }
    QByteArray::~QByteArray((QByteArray *)&local_res20);
  }
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  return uVar9;
}

/* [VA: 0x14045d060 | MOBILeditForensic.exe.c:723684] */
QByteArray *
FUN_14045d060(undefined8 param_1,QByteArray *param_2,QByteArray *param_3,QByteArray *param_4,
             undefined4 param_5)

{
  char *pcVar1;
  undefined4 local_20;
  undefined8 local_1c;
  undefined4 local_14;
  
  local_20 = param_5;
  pcVar1 = QByteArray::data(param_3);
  local_1c = *(undefined8 *)pcVar1;
  local_14 = *(undefined4 *)(pcVar1 + 8);
  pcVar1 = QByteArray::data(param_4);
  local_1c = CONCAT44(local_1c._4_4_,*(undefined4 *)pcVar1);
  QByteArray::QByteArray(param_2,(char *)&local_20,0x10);
  return param_2;
}

/* [VA: 0x14045d0d0 | MOBILeditForensic.exe.c:723706] */
QByteArray * FUN_14045d0d0(longlong param_1,QByteArray *param_2,longlong *param_3,int param_4)

{
  QByteArray *pQVar1;
  QByteArray *pQVar2;
  QByteArray *pQVar3;
  QUuid *this;
  QByteArray local_res8 [8];
  QByteArray local_88 [16];
  QByteArray local_78 [8];
  QByteArray local_70 [8];
  QByteArray local_68 [8];
  QByteArray local_60 [8];
  QByteArray local_58 [16];
  QByteArray local_48 [8];
  QByteArray local_40 [8];
  QByteArray local_38 [16];
  
  QByteArray::QByteArray(local_58,"feffffff",-1);
  pQVar1 = (QByteArray *)QByteArray::fromHex(local_38);
  pQVar2 = (QByteArray *)QByteArray::QByteArray(local_40,0x34,'\0');
  QByteArray::QByteArray(local_60,"ffffffff02000200",-1);
  pQVar3 = (QByteArray *)QByteArray::fromHex(local_48);
  pQVar3 = (QByteArray *)QByteArray::QByteArray(local_88,pQVar3);
  pQVar2 = QByteArray::append(pQVar3,pQVar2);
  QByteArray::QByteArray(local_68,pQVar2);
  QByteArray::~QByteArray(local_88);
  pQVar2 = (QByteArray *)QByteArray::QByteArray(local_88,local_68);
  pQVar2 = QByteArray::append(pQVar2,(QByteArray *)(param_1 + 0x58));
  QByteArray::QByteArray(local_70,pQVar2);
  QByteArray::~QByteArray(local_88);
  pQVar2 = (QByteArray *)QByteArray::QByteArray(local_88,local_70);
  pQVar1 = QByteArray::append(pQVar2,pQVar1);
  QByteArray::QByteArray(local_res8,pQVar1);
  QByteArray::~QByteArray(local_88);
  QByteArray::~QByteArray(local_70);
  QByteArray::~QByteArray(local_68);
  QByteArray::~QByteArray(local_48);
  QByteArray::~QByteArray(local_60);
  QByteArray::~QByteArray(local_40);
  QByteArray::~QByteArray(local_38);
  QByteArray::~QByteArray(local_58);
  if (param_4 == 0) {
    QByteArray::QByteArray(local_88,"feffffff",-1);
    pQVar1 = (QByteArray *)QByteArray::fromHex(local_78);
    QByteArray::append(local_res8,pQVar1);
    QByteArray::~QByteArray(local_78);
    QByteArray::~QByteArray(local_88);
    this = (QUuid *)(**(code **)(*param_3 + 8))(param_3,local_88);
    pQVar1 = (QByteArray *)QUuid::toRfc4122(this);
    QByteArray::append(local_res8,pQVar1);
    QByteArray::~QByteArray(local_78);
  }
  else if (param_4 != 2) {
    QByteArray::QByteArray(param_2);
    goto LAB_14045d2f9;
  }
  QByteArray::append(local_res8,'\x01');
  QByteArray::QByteArray(param_2,local_res8);
LAB_14045d2f9:
  QByteArray::~QByteArray(local_res8);
  return param_2;
}

/* [VA: 0x14045d330 | MOBILeditForensic.exe.c:723772] */
QByteArray *
FUN_14045d330(longlong param_1,QByteArray *param_2,longlong *param_3,QByteArray *param_4,int param_5
             ,int param_6)

{
  int iVar1;
  QByteArray *pQVar2;
  undefined8 uVar3;
  int iVar4;
  int iVar5;
  QByteArray local_res8 [8];
  QByteArray *local_res10;
  QByteArray local_50 [8];
  QByteArray local_48 [8];
  QByteArray local_40 [8];
  QByteArray local_38 [8];
  QByteArray local_30 [8];
  
  iVar4 = 0;
  local_res10 = param_2;
  pQVar2 = FUN_14045d0d0(param_1,local_50,param_3,param_6);
  FUN_1405e0e10(local_40,(QByteArray *)(param_1 + 0x60),pQVar2);
  QByteArray::~QByteArray(local_50);
  pQVar2 = (QByteArray *)QByteArray::QByteArray(local_38,local_40);
  uVar3 = EVP_sha256();
  FUN_1405e0d10(local_48,uVar3,param_4,pQVar2);
  uVar3 = EVP_sha256();
  iVar1 = EVP_MD_size(uVar3);
  iVar5 = (param_5 + -1 + iVar1) / iVar1;
  QByteArray::QByteArray(param_2);
  QByteArray::QByteArray(local_res8);
  if (0 < iVar5) {
    do {
      pQVar2 = (QByteArray *)QByteArray::QByteArray(local_38,local_res8);
      pQVar2 = QByteArray::append(pQVar2,(char)iVar4);
      QByteArray::QByteArray(local_50,pQVar2);
      QByteArray::~QByteArray(local_38);
      QByteArray::resize(local_res8,iVar1);
      pQVar2 = FUN_1405e0e10(local_30,local_48,local_50);
      QByteArray::operator=(local_res8,pQVar2);
      QByteArray::~QByteArray(local_30);
      QByteArray::append(param_2,local_res8);
      QByteArray::~QByteArray(local_50);
      iVar4 = iVar4 + 1;
    } while (iVar4 < iVar5);
  }
  QByteArray::resize(param_2,param_5);
  QByteArray::~QByteArray(local_res8);
  QByteArray::~QByteArray(local_48);
  QByteArray::~QByteArray(local_40);
  return param_2;
}

/* [VA: 0x14045d4e0 | MOBILeditForensic.exe.c:723827] */
undefined4 * FUN_14045d4e0(longlong param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 0x68);
  FUN_140293c50((undefined8 *)(param_2 + 2),(undefined8 *)(param_1 + 0x70));
  *(undefined1 *)(param_2 + 10) = *(undefined1 *)(param_1 + 0x90);
  return param_2;
}

/* [VA: 0x14045d520 | MOBILeditForensic.exe.c:723838] */
undefined4 * FUN_14045d520(longlong param_1,undefined4 *param_2)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  *param_2 = *(undefined4 *)(lVar1 + 0x68);
  FUN_140293c50((undefined8 *)(param_2 + 2),(undefined8 *)(lVar1 + 0x70));
  *(undefined1 *)(param_2 + 10) = *(undefined1 *)(lVar1 + 0x90);
  return param_2;
}

/* [VA: 0x14045d560 | MOBILeditForensic.exe.c:723852] */
undefined8 *
FUN_14045d560(longlong *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 param_4,
             undefined8 *param_5,undefined8 *param_6,undefined8 *param_7)

{
  longlong lVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  void *pvVar4;
  QByteArray *pQVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  ulonglong uVar8;
  void *pvVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  QByteArray local_res8 [8];
  undefined8 *local_res10;
  basic_string<> local_res18 [8];
  undefined1 local_60;
  undefined7 uStack_5f;
  ulonglong uStack_48;
  
  lVar1 = param_1[2];
  local_res10 = param_2;
  pQVar5 = (QByteArray *)QByteArray::fromStdString(local_res18);
  FUN_14045d330(lVar1,local_res8,param_1,pQVar5,0x20,0);
  QByteArray::~QByteArray((QByteArray *)local_res18);
  puVar13 = param_6;
  if (0xf < (ulonglong)param_6[3]) {
    puVar13 = (undefined8 *)*param_6;
  }
  uVar8 = param_6[2];
  puVar10 = param_7;
  if (0xf < (ulonglong)param_7[3]) {
    puVar10 = (undefined8 *)*param_7;
  }
  lVar1 = param_7[2];
  puVar11 = param_5;
  if (0xf < (ulonglong)param_5[3]) {
    puVar11 = (undefined8 *)*param_5;
  }
  uVar2 = param_5[2];
  puVar6 = (undefined8 *)QByteArray::toStdString(local_res8);
  puVar14 = puVar6;
  if (0xf < (ulonglong)puVar6[3]) {
    puVar14 = (undefined8 *)*puVar6;
  }
  puVar6 = (undefined8 *)puVar6[2];
  puVar12 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar12 = (undefined8 *)*param_3;
  }
  puVar3 = (undefined8 *)param_3[2];
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  FUN_1403d2fd0(param_2,(ulonglong)puVar3,'\0');
  puVar7 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar7 = (undefined8 *)*param_2;
  }
  uVar8 = FUN_1405db0c0(0,puVar12,puVar3,puVar14,puVar6,puVar7,(undefined8 *)param_2[2],
                        (longlong)puVar11,uVar2,(longlong)puVar10,lVar1,(longlong)puVar13,uVar8);
  FUN_1403d2fd0(param_2,uVar8,'\0');
  if (0xf < uStack_48) {
    pvVar4 = (void *)CONCAT71(uStack_5f,local_60);
    pvVar9 = pvVar4;
    if ((0xfff < uStack_48 + 1) &&
       (pvVar9 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar9);
  }
  QByteArray::~QByteArray(local_res8);
  return param_2;
}

/* [VA: 0x14045d790 | MOBILeditForensic.exe.c:723939] */
undefined8 * FUN_14045d790(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  uVar1 = *(undefined8 *)(param_1 + 0x20);
  *param_2 = *(undefined8 *)(param_1 + 0x18);
  param_2[1] = uVar1;
  return param_2;
}

/* [VA: 0x14045d7a0 | MOBILeditForensic.exe.c:723952] */
undefined8 * FUN_14045d7a0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  uVar1 = *(undefined8 *)(param_1 + 0x20);
  *param_2 = *(undefined8 *)(param_1 + 0x18);
  param_2[1] = uVar1;
  return param_2;
}

/* [VA: 0x14045d7b0 | MOBILeditForensic.exe.c:723965] */
undefined8 * FUN_14045d7b0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  uVar1 = *(undefined8 *)(param_1 + 0x20);
  *param_2 = *(undefined8 *)(param_1 + 0x18);
  param_2[1] = uVar1;
  return param_2;
}

/* [VA: 0x14045d7c0 | MOBILeditForensic.exe.c:723978] */
undefined4 FUN_14045d7c0(longlong *param_1,uint param_2)

{
  char cVar1;
  char cVar2;
  uint uVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  
  uVar3 = param_2 & 0xf0000000;
  if (uVar3 < 0x50000001) {
    if (uVar3 != 0x50000000) {
      if ((uVar3 + 0xf0000000 & 0xcfffffff) != 0) {
        return 0;
      }
      puVar7 = (undefined8 *)*param_1;
      puVar6 = (undefined8 *)puVar7[1];
      cVar1 = *(char *)((longlong)puVar6 + 0x19);
      puVar4 = puVar7;
      puVar8 = puVar6;
      cVar2 = cVar1;
      while (cVar2 == '\0') {
        if (*(uint *)(puVar8 + 4) < param_2) {
          puVar5 = (undefined8 *)puVar8[2];
          puVar8 = puVar4;
        }
        else {
          puVar5 = (undefined8 *)*puVar8;
        }
        puVar4 = puVar8;
        puVar8 = puVar5;
        cVar2 = *(char *)((longlong)puVar5 + 0x19);
      }
      if (*(char *)((longlong)puVar4 + 0x19) != '\0') {
        return DAT_1434e8b58;
      }
      puVar8 = puVar7;
      if (param_2 < *(uint *)(puVar4 + 4)) {
        return DAT_1434e8b58;
      }
      while (cVar1 == '\0') {
        if (*(uint *)(puVar6 + 4) < param_2) {
          puVar4 = (undefined8 *)puVar6[2];
          puVar6 = puVar8;
        }
        else {
          puVar4 = (undefined8 *)*puVar6;
        }
        puVar8 = puVar6;
        puVar6 = puVar4;
        cVar1 = *(char *)((longlong)puVar4 + 0x19);
      }
      goto LAB_14045d907;
    }
  }
  else if (uVar3 != 0x60000000) {
    if (uVar3 == 0x70000000) {
      puVar7 = (undefined8 *)((undefined8 *)*param_1)[1];
      cVar2 = *(char *)((longlong)puVar7 + 0x19);
      puVar6 = (undefined8 *)*param_1;
      while (cVar2 == '\0') {
        if (*(uint *)(puVar7 + 4) < param_2) {
          puVar4 = (undefined8 *)puVar7[2];
          puVar7 = puVar6;
        }
        else {
          puVar4 = (undefined8 *)*puVar7;
        }
        puVar6 = puVar7;
        puVar7 = puVar4;
        cVar2 = *(char *)((longlong)puVar4 + 0x19);
      }
      if ((*(char *)((longlong)puVar6 + 0x19) == '\0') && (*(uint *)(puVar6 + 4) <= param_2)) {
        return 1;
      }
      return 0;
    }
    if (uVar3 != 0xa0000000) {
      return 0;
    }
  }
  puVar7 = (undefined8 *)*param_1;
  puVar6 = (undefined8 *)puVar7[1];
  cVar1 = *(char *)((longlong)puVar6 + 0x19);
  puVar4 = puVar7;
  puVar8 = puVar6;
  cVar2 = cVar1;
  while (cVar2 == '\0') {
    if (*(uint *)(puVar8 + 4) < param_2) {
      puVar5 = (undefined8 *)puVar8[2];
      puVar8 = puVar4;
    }
    else {
      puVar5 = (undefined8 *)*puVar8;
    }
    puVar4 = puVar8;
    puVar8 = puVar5;
    cVar2 = *(char *)((longlong)puVar5 + 0x19);
  }
  if ((*(char *)((longlong)puVar4 + 0x19) != '\0') ||
     (puVar8 = puVar7, param_2 < *(uint *)(puVar4 + 4))) {
    return DAT_1434e8b58;
  }
  while (cVar1 == '\0') {
    if (*(uint *)(puVar6 + 4) < param_2) {
      puVar4 = (undefined8 *)puVar6[2];
      puVar6 = puVar8;
    }
    else {
      puVar4 = (undefined8 *)*puVar6;
    }
    puVar8 = puVar6;
    puVar6 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
LAB_14045d907:
  if ((*(char *)((longlong)puVar8 + 0x19) != '\0') || (param_2 < *(uint *)(puVar8 + 4))) {
    puVar8 = puVar7;
  }
  return *(undefined4 *)(puVar8 + 6);
}

/* [VA: 0x14045d930 | MOBILeditForensic.exe.c:724105] */
undefined4 FUN_14045d930(longlong *param_1,uint param_2)

{
  char cVar1;
  char cVar2;
  uint uVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  
  uVar3 = param_2 & 0xf0000000;
  if (uVar3 < 0x50000001) {
    if (uVar3 != 0x50000000) {
      if ((uVar3 + 0xf0000000 & 0xcfffffff) != 0) {
        return 0;
      }
      puVar7 = (undefined8 *)*param_1;
      puVar6 = (undefined8 *)puVar7[1];
      cVar1 = *(char *)((longlong)puVar6 + 0x19);
      puVar4 = puVar7;
      puVar8 = puVar6;
      cVar2 = cVar1;
      while (cVar2 == '\0') {
        if (*(uint *)(puVar8 + 4) < param_2) {
          puVar5 = (undefined8 *)puVar8[2];
          puVar8 = puVar4;
        }
        else {
          puVar5 = (undefined8 *)*puVar8;
        }
        puVar4 = puVar8;
        puVar8 = puVar5;
        cVar2 = *(char *)((longlong)puVar5 + 0x19);
      }
      if (*(char *)((longlong)puVar4 + 0x19) != '\0') {
        return DAT_1434e8b58;
      }
      puVar8 = puVar7;
      if (param_2 < *(uint *)(puVar4 + 4)) {
        return DAT_1434e8b58;
      }
      while (cVar1 == '\0') {
        if (*(uint *)(puVar6 + 4) < param_2) {
          puVar4 = (undefined8 *)puVar6[2];
          puVar6 = puVar8;
        }
        else {
          puVar4 = (undefined8 *)*puVar6;
        }
        puVar8 = puVar6;
        puVar6 = puVar4;
        cVar1 = *(char *)((longlong)puVar4 + 0x19);
      }
      goto LAB_14045da77;
    }
  }
  else if (uVar3 != 0x60000000) {
    if (uVar3 == 0x70000000) {
      puVar7 = (undefined8 *)((undefined8 *)*param_1)[1];
      cVar2 = *(char *)((longlong)puVar7 + 0x19);
      puVar6 = (undefined8 *)*param_1;
      while (cVar2 == '\0') {
        if (*(uint *)(puVar7 + 4) < param_2) {
          puVar4 = (undefined8 *)puVar7[2];
          puVar7 = puVar6;
        }
        else {
          puVar4 = (undefined8 *)*puVar7;
        }
        puVar6 = puVar7;
        puVar7 = puVar4;
        cVar2 = *(char *)((longlong)puVar4 + 0x19);
      }
      if ((*(char *)((longlong)puVar6 + 0x19) == '\0') && (*(uint *)(puVar6 + 4) <= param_2)) {
        return 1;
      }
      return 0;
    }
    if (uVar3 != 0xa0000000) {
      return 0;
    }
  }
  puVar7 = (undefined8 *)*param_1;
  puVar6 = (undefined8 *)puVar7[1];
  cVar1 = *(char *)((longlong)puVar6 + 0x19);
  puVar4 = puVar7;
  puVar8 = puVar6;
  cVar2 = cVar1;
  while (cVar2 == '\0') {
    if (*(uint *)(puVar8 + 4) < param_2) {
      puVar5 = (undefined8 *)puVar8[2];
      puVar8 = puVar4;
    }
    else {
      puVar5 = (undefined8 *)*puVar8;
    }
    puVar4 = puVar8;
    puVar8 = puVar5;
    cVar2 = *(char *)((longlong)puVar5 + 0x19);
  }
  if ((*(char *)((longlong)puVar4 + 0x19) != '\0') ||
     (puVar8 = puVar7, param_2 < *(uint *)(puVar4 + 4))) {
    return DAT_1434e8b58;
  }
  while (cVar1 == '\0') {
    if (*(uint *)(puVar6 + 4) < param_2) {
      puVar4 = (undefined8 *)puVar6[2];
      puVar6 = puVar8;
    }
    else {
      puVar4 = (undefined8 *)*puVar6;
    }
    puVar8 = puVar6;
    puVar6 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
LAB_14045da77:
  if ((*(char *)((longlong)puVar8 + 0x19) != '\0') || (param_2 < *(uint *)(puVar8 + 4))) {
    puVar8 = puVar7;
  }
  return *(undefined4 *)(puVar8 + 6);
}

/* [VA: 0x14045daa0 | MOBILeditForensic.exe.c:724232] */
void FUN_14045daa0(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x30)) {
    pvVar1 = *(void **)(param_1 + 0x18);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x30) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x30) = 0xf;
  *(undefined1 *)(param_1 + 0x18) = 0;
  return;
}

/* [VA: 0x14045db10 | MOBILeditForensic.exe.c:724257] */
undefined1 FUN_14045db10(longlong *param_1,ulonglong param_2,ulonglong param_3)

{
  longlong lVar1;
  longlong *plVar2;
  char cVar3;
  ulonglong uVar4;
  void *pvVar5;
  undefined8 ****ppppuVar6;
  undefined1 uVar7;
  undefined8 *puVar8;
  undefined8 ***local_48;
  undefined8 uStack_40;
  size_t local_38;
  ulonglong local_30;
  void *local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  ulonglong uStack_10;
  
  puVar8 = (undefined8 *)*param_1;
  local_48 = (undefined8 ****)0x0;
  uStack_40 = 0;
  local_38 = 0;
  local_30 = 0;
  if ((ulonglong)puVar8[2] < param_2) {
                    // WARNING: Subroutine does not return
    FUN_140313790();
  }
  uVar4 = puVar8[2] - param_2;
  if (uVar4 < param_3) {
    param_3 = uVar4;
  }
  if (0xf < (ulonglong)puVar8[3]) {
    puVar8 = (undefined8 *)*puVar8;
  }
  FUN_1400ff800(&local_48,(void *)(param_2 + (longlong)puVar8),param_3);
  lVar1 = param_1[1];
  local_28 = (void *)0x0;
  uStack_20 = 0;
  local_18 = 0;
  uStack_10 = 0;
  FUN_1400ff800(&local_28,*(void **)(lVar1 + 0x50),*(size_t *)(lVar1 + 0x58));
  plVar2 = *(longlong **)(lVar1 + 0x48);
  if (plVar2 != (longlong *)0x0) {
    cVar3 = (**(code **)(*plVar2 + 0x10))
                      (plVar2,&local_48,*(undefined8 *)(param_1[1] + 0x60),&local_28,param_1 + 3);
    if (0xf < uStack_10) {
      pvVar5 = local_28;
      if ((0xfff < uStack_10 + 1) &&
         (pvVar5 = *(void **)((longlong)local_28 + -8),
         0x1f < (ulonglong)((longlong)local_28 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar5);
    }
    if (cVar3 == '\0') {
      uVar7 = 0;
    }
    else {
      if ((undefined8 ****)param_1[2] != &local_48) {
        ppppuVar6 = &local_48;
        if (0xf < local_30) {
          ppppuVar6 = (undefined8 ****)local_48;
        }
        FUN_140295800((longlong *)param_1[2],ppppuVar6,local_38);
      }
      uVar7 = 1;
    }
    if (0xf < local_30) {
      ppppuVar6 = (undefined8 ****)local_48;
      if ((0xfff < local_30 + 1) &&
         (ppppuVar6 = (undefined8 ****)local_48[-1],
         0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar6);
    }
    return uVar7;
  }
                    // WARNING: Subroutine does not return
  std::_Xbad_function_call();
}

/* [VA: 0x140463850 | MOBILeditForensic.exe.c:728590] */
ulonglong FUN_140463850(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  void **ppvVar1;
  undefined8 uVar2;
  bool bVar3;
  bool bVar4;
  QVariant *this;
  QByteArray *pQVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  ulonglong uVar9;
  void **ppvVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  undefined8 extraout_RAX;
  void *pvVar14;
  void *pvVar15;
  undefined4 uVar16;
  undefined1 *puVar17;
  undefined4 local_res8;
  undefined4 uStackX_c;
  undefined8 *local_res10;
  undefined8 *local_res18;
  void *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  ulonglong uStack_c0;
  undefined4 local_b8;
  void *local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  ulonglong uStack_98;
  undefined1 local_90 [8];
  undefined4 local_88;
  void *local_80;
  longlong lStack_78;
  longlong local_70;
  ulonglong uStack_68;
  undefined1 local_60 [8];
  undefined8 local_58 [4];
  
  puVar7 = (undefined8 *)0x0;
  uVar16 = 0;
  local_res8 = 0;
  this = FUN_140415a30(*(undefined8 **)(param_1 + 0x18),(QVariant *)&local_d8,4);
  pQVar5 = (QByteArray *)QVariant::toByteArray(this);
  QByteArray::operator=((QByteArray *)(param_1 + 0x88),pQVar5);
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  QVariant::~QVariant((QVariant *)&local_d8);
  if (*(int *)(*(longlong *)(param_1 + 0x88) + 4) == 0) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTeegrisTee.cpp"
                           ,0x13);
    pQVar8 = QTextStream::operator<<
                       ((QTextStream *)*puVar7,"Failed obtaining TEEGRIS root encryption key");
    if (local_res10 != (undefined8 *)0x0) {
      pQVar8 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
    }
    uVar9 = (ulonglong)pQVar8 & 0xffffffffffffff00;
  }
  else {
    local_res10 = local_58;
    uStack_d0 = 0;
    local_c8 = 6;
    uStack_c0 = 0xf;
    local_d8 = (void *)0x6174656d6276;
    ppvVar10 = (void **)FUN_14041b2b0(*(longlong **)(param_1 + 8),local_58,&local_d8,param_4);
    uVar11 = FUN_140416ba0(*(undefined8 **)(param_1 + 0x18));
    FUN_140415bc0((QByteArray *)&local_res8,(int)uVar11,ppvVar10);
    if (0xf < uStack_c0) {
      pvVar15 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pvVar15 = *(void **)((longlong)local_d8 + -8),
         0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar15);
    }
    if (*(int *)(CONCAT44(uStackX_c,local_res8) + 4) == 0) {
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res10,3,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTeegrisTee.cpp"
                              ,0x19);
      QTextStream::operator<<((QTextStream *)*puVar12,"TEEGRIS ROT is empty");
      if (local_res10 != (undefined8 *)0x0) {
        (**(code **)*local_res10)(local_res10,1);
      }
    }
    if (*(int *)(CONCAT44(uStackX_c,local_res8) + 4) == 0) {
      uStack_d0 = 0;
      local_d8 = (void *)0x0;
      uVar16 = 2;
      local_b8 = 2;
      local_b0 = (void *)0x0;
      uStack_a8 = 0;
      local_a0 = 0;
      uStack_98 = 0xf;
      local_90[0] = 0;
      bVar4 = false;
      bVar3 = true;
      puVar17 = local_90;
      ppvVar10 = &local_b0;
    }
    else {
      plVar13 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res8);
      local_80 = (void *)*plVar13;
      local_70 = plVar13[2];
      uStack_68 = plVar13[3];
      plVar13[2] = 0;
      plVar13[3] = 0xf;
      *(undefined1 *)plVar13 = 0;
      local_88 = 0;
      lStack_78 = plVar13[1];
      local_60[0] = 1;
      if (0xf < (ulonglong)plVar13[3]) {
        pvVar15 = (void *)*plVar13;
        pvVar14 = pvVar15;
        if ((0xfff < plVar13[3] + 1U) &&
           (pvVar14 = *(void **)((longlong)pvVar15 + -8),
           0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14)))) goto LAB_140463bd2;
        thunk_FUN_140e3676c(pvVar14);
      }
      plVar13[2] = 0;
      plVar13[3] = 0xf;
      *(undefined1 *)plVar13 = 0;
      bVar4 = true;
      bVar3 = false;
      puVar17 = local_60;
      ppvVar10 = &local_80;
    }
    *(undefined4 *)(param_1 + 0x58) = uVar16;
    ppvVar1 = (void **)(param_1 + 0x60);
    if (ppvVar1 != ppvVar10) {
      if (0xf < *(ulonglong *)(param_1 + 0x78)) {
        pvVar15 = *ppvVar1;
        pvVar14 = pvVar15;
        if ((0xfff < *(ulonglong *)(param_1 + 0x78) + 1) &&
           (pvVar14 = *(void **)((longlong)pvVar15 + -8),
           0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14)))) goto LAB_140463bd2;
        thunk_FUN_140e3676c(pvVar14);
      }
      *(undefined8 *)(param_1 + 0x78) = 0xf;
      pvVar15 = ppvVar10[1];
      *ppvVar1 = *ppvVar10;
      *(void **)(param_1 + 0x68) = pvVar15;
      pvVar15 = ppvVar10[3];
      *(void **)(param_1 + 0x70) = ppvVar10[2];
      *(void **)(param_1 + 0x78) = pvVar15;
      ppvVar10[2] = (void *)0x0;
      ppvVar10[3] = (void *)0xf;
      *(undefined1 *)ppvVar10 = 0;
    }
    *(undefined1 *)(param_1 + 0x80) = *puVar17;
    if ((bVar3) && (0xf < uStack_98)) {
      pvVar15 = local_b0;
      if ((0xfff < uStack_98 + 1) &&
         (pvVar15 = *(void **)((longlong)local_b0 + -8),
         0x1f < (ulonglong)((longlong)local_b0 + (-8 - (longlong)pvVar15)))) goto LAB_140463bd2;
      thunk_FUN_140e3676c(pvVar15);
    }
    if ((bVar4) && (0xf < uStack_68)) {
      pvVar15 = local_80;
      if ((0xfff < uStack_68 + 1) &&
         (pvVar15 = *(void **)((longlong)local_80 + -8),
         0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)pvVar15)))) {
LAB_140463bd2:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar15);
    }
    puVar12 = (undefined8 *)FUN_140e361a4(0x28);
    if (puVar12 != (undefined8 *)0x0) {
      local_res18 = puVar12;
      puVar7 = (undefined8 *)QUuid::QUuid((QUuid *)&local_d8,"00000000-0000-0000-0000-4b45594d5354")
      ;
      uVar11 = *puVar7;
      uVar2 = puVar7[1];
      *(undefined1 *)(puVar12 + 1) = 1;
      puVar12[2] = param_1;
      puVar12[3] = uVar11;
      puVar12[4] = uVar2;
      *puVar12 = qunlocking::CAndroidDecryptTeegrisMdfppKeymaster::vftable;
      puVar7 = puVar12;
    }
    local_res18 = (undefined8 *)0x0;
    local_res10 = puVar7;
    FUN_140457240(param_1,(longlong *)&local_res10);
    QByteArray::~QByteArray((QByteArray *)&local_res8);
    uVar9 = CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
  }
  return uVar9;
}

/* [VA: 0x140463c70 | MOBILeditForensic.exe.c:728791] */
QByteArray *
FUN_140463c70(longlong param_1,QByteArray *param_2,QUuid *param_3,undefined8 *param_4,
             undefined8 *param_5,uint param_6)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  Status SVar4;
  char *pcVar5;
  QByteArray *pQVar6;
  uint *puVar7;
  uint uVar8;
  uint uVar9;
  longlong local_res18;
  QByteArray local_res20 [8];
  longlong local_70;
  QByteArray local_68 [8];
  QByteArray local_60 [8];
  QDataStream local_58 [32];
  
  QByteArray::QByteArray(local_68);
  QDataStream::QDataStream(local_58,local_68,2);
  uVar8 = 1;
  QDataStream::setByteOrder(local_58,1);
  uVar3 = param_6;
  iVar1 = param_6 * 8;
  QUuid::toRfc4122(param_3);
  QDataStream::operator<<(local_58,0);
  QDataStream::writeRawData(local_58,(char *)*param_4,*(int *)(param_4 + 1));
  QDataStream::operator<<(local_58,'\0');
  iVar2 = *(int *)(local_70 + 4);
  pcVar5 = QByteArray::data((QByteArray *)&local_70);
  QDataStream::writeRawData(local_58,pcVar5,iVar2);
  QDataStream::writeRawData(local_58,(char *)(param_3 + 0x10),0x10);
  QDataStream::writeRawData(local_58,(char *)*param_5,*(int *)(param_5 + 1));
  QDataStream::operator<<(local_58,iVar1);
  SVar4 = QDataStream::status(local_58);
  if (SVar4 == 0) {
    pQVar6 = (QByteArray *)QByteArray::QByteArray((QByteArray *)&param_5,local_68);
    QByteArray::QByteArray((QByteArray *)&local_res18,pQVar6);
    pQVar6 = (QByteArray *)&param_5;
  }
  else {
    pQVar6 = (QByteArray *)QByteArray::QByteArray(local_60);
    QByteArray::QByteArray((QByteArray *)&local_res18,pQVar6);
    pQVar6 = local_60;
  }
  QByteArray::~QByteArray(pQVar6);
  QByteArray::~QByteArray((QByteArray *)&local_70);
  QDataStream::~QDataStream(local_58);
  QByteArray::~QByteArray(local_68);
  if (*(uint *)(local_res18 + 4) < 4) {
    QByteArray::QByteArray(param_2);
  }
  else {
    QByteArray::QByteArray(local_res20);
    uVar9 = uVar3 >> 4;
    if (uVar9 != 0) {
      do {
        puVar7 = (uint *)QByteArray::data((QByteArray *)&local_res18);
        *puVar7 = uVar8;
        pQVar6 = FUN_1405e0720((QByteArray *)&param_5,(QByteArray *)(param_1 + 0x88),
                               (QByteArray *)&local_res18);
        QByteArray::append(local_res20,pQVar6);
        QByteArray::~QByteArray((QByteArray *)&param_5);
        uVar8 = uVar8 + 1;
      } while (uVar8 <= uVar9);
    }
    QByteArray::resize(local_res20,uVar3);
    QByteArray::QByteArray(param_2,local_res20);
    QByteArray::~QByteArray(local_res20);
  }
  QByteArray::~QByteArray((QByteArray *)&local_res18);
  return param_2;
}

/* [VA: 0x140463e90 | MOBILeditForensic.exe.c:728870] */
undefined4 * FUN_140463e90(longlong param_1,undefined4 *param_2)

{
  *param_2 = *(undefined4 *)(param_1 + 0x58);
  FUN_140293c50((undefined8 *)(param_2 + 2),(undefined8 *)(param_1 + 0x60));
  *(undefined1 *)(param_2 + 10) = *(undefined1 *)(param_1 + 0x80);
  return param_2;
}

/* [VA: 0x140463ed0 | MOBILeditForensic.exe.c:728881] */
undefined4 * FUN_140463ed0(longlong param_1,undefined4 *param_2)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  *param_2 = *(undefined4 *)(lVar1 + 0x58);
  FUN_140293c50((undefined8 *)(param_2 + 2),(undefined8 *)(lVar1 + 0x60));
  *(undefined1 *)(param_2 + 10) = *(undefined1 *)(lVar1 + 0x80);
  return param_2;
}

/* [VA: 0x140463f10 | MOBILeditForensic.exe.c:728895] */
QByteArray * FUN_140463f10(longlong *param_1,QByteArray *param_2,undefined8 *param_3)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 *puVar3;
  size_t _Size;
  char *local_50;
  undefined8 local_48;
  undefined1 local_40 [16];
  undefined8 local_30;
  undefined8 uStack_28;
  undefined8 local_20;
  undefined8 uStack_18;
  ulonglong uVar4;
  
  lVar1 = param_1[2];
  local_50 = "KM QSEE HW Crypto Derived key";
  local_48 = 0x1d;
  puVar3 = (undefined8 *)(**(code **)(*param_1 + 8))(param_1,local_40);
  local_30 = *puVar3;
  uStack_28 = puVar3[1];
  local_20 = 0;
  uStack_18 = 0;
  uVar4 = 0xffffffffffffffff;
  do {
    _Size = uVar4 + 1;
    lVar2 = uVar4 + 1;
    uVar4 = _Size;
  } while ("samsung_ta"[lVar2] != '\0');
  if (0x10 < _Size) {
    _Size = 0x10;
  }
  memcpy(&local_20,"samsung_ta",_Size);
  FUN_140463c70(lVar1,param_2,(QUuid *)&local_30,&local_50,param_3,0x20);
  return param_2;
}

/* [VA: 0x140463fd0 | MOBILeditForensic.exe.c:728935] */
QByteArray * FUN_140463fd0(longlong *param_1,QByteArray *param_2,int param_3,undefined8 *param_4)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 *puVar3;
  size_t _Size;
  ulonglong uVar4;
  undefined8 *local_58;
  ulonglong uStack_50;
  char *local_48;
  undefined8 local_40;
  undefined1 local_38 [16];
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  undefined8 uStack_10;
  
  uVar4 = 0;
  local_58 = (undefined8 *)0x0;
  uStack_50 = 0;
  if (param_3 == 0) {
    uStack_50 = param_4[2];
    if (uStack_50 == 0) {
      if (0xf < (ulonglong)param_4[3]) {
        param_4 = (undefined8 *)*param_4;
      }
    }
    else {
      param_4 = (undefined8 *)&DAT_141cf33f0;
      uVar4 = 0x21;
    }
    if (0x21 < uStack_50) {
      uStack_50 = 0x21;
    }
    local_58 = param_4;
    if (uVar4 < uStack_50) {
      uStack_50 = uVar4;
    }
  }
  else {
    if (param_3 != 1) goto LAB_140464062;
    local_58 = param_4;
    if (0xf < (ulonglong)param_4[3]) {
      local_58 = (undefined8 *)*param_4;
    }
    uStack_50 = param_4[2];
  }
  if (3 < uStack_50) {
    lVar2 = param_1[2];
    local_48 = "KM QSEE HW Crypto Derived key";
    local_40 = 0x1d;
    puVar3 = (undefined8 *)(**(code **)(*param_1 + 8))(param_1,local_38);
    local_28 = *puVar3;
    uStack_20 = puVar3[1];
    local_18 = 0;
    uStack_10 = 0;
    uVar4 = 0xffffffffffffffff;
    do {
      _Size = uVar4 + 1;
      lVar1 = uVar4 + 1;
      uVar4 = _Size;
    } while ("samsung_ta"[lVar1] != '\0');
    if (0x10 < _Size) {
      _Size = 0x10;
    }
    memcpy(&local_18,"samsung_ta",_Size);
    FUN_140463c70(lVar2,param_2,(QUuid *)&local_28,&local_48,&local_58,0x20);
    return param_2;
  }
LAB_140464062:
  lVar2 = FUN_1400e1f80();
  puVar3 = FUN_140565240(lVar2,&local_58,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTeegrisTee.cpp"
                         ,0x81);
  QTextStream::operator<<((QTextStream *)*puVar3,"tzGetKeyEx salt is too short than expected");
  if (local_58 != (undefined8 *)0x0) {
    (**(code **)*local_58)(local_58,1);
  }
  QByteArray::QByteArray(param_2);
  return param_2;
}

/* [VA: 0x140464160 | MOBILeditForensic.exe.c:729020] */
QByteArray * FUN_140464160(longlong *param_1,QByteArray *param_2,undefined8 *param_3,uint param_4)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 *puVar3;
  size_t _Size;
  char *local_50;
  undefined8 local_48;
  undefined1 local_40 [16];
  undefined8 local_30;
  undefined8 uStack_28;
  undefined8 local_20;
  undefined8 uStack_18;
  ulonglong uVar4;
  
  lVar1 = param_1[2];
  local_50 = "KM QSEE HW Crypto Derived key";
  local_48 = 0x1d;
  puVar3 = (undefined8 *)(**(code **)(*param_1 + 8))(param_1,local_40);
  local_30 = *puVar3;
  uStack_28 = puVar3[1];
  local_20 = 0;
  uStack_18 = 0;
  uVar4 = 0xffffffffffffffff;
  do {
    _Size = uVar4 + 1;
    lVar2 = uVar4 + 1;
    uVar4 = _Size;
  } while ("samsung_ta"[lVar2] != '\0');
  if (0x10 < _Size) {
    _Size = 0x10;
  }
  memcpy(&local_20,"samsung_ta",_Size);
  FUN_140463c70(lVar1,param_2,(QUuid *)&local_30,&local_50,param_3,param_4);
  return param_2;
}

/* [VA: 0x140464220 | MOBILeditForensic.exe.c:729060] */
undefined8 *
FUN_140464220(longlong *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4,
             undefined8 *param_5,undefined8 *param_6,undefined8 *param_7)

{
  undefined8 *puVar1;
  longlong lVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  ulonglong uVar8;
  void *pvVar9;
  undefined8 *puVar10;
  size_t _Size;
  undefined8 *puVar11;
  undefined8 *puVar12;
  uint local_res8;
  undefined4 uStackX_c;
  undefined8 *local_res10;
  longlong local_a8;
  uint local_a0;
  char *local_98;
  undefined8 local_90;
  undefined8 *local_88;
  ulonglong local_80;
  void *local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  ulonglong uStack_60;
  ulonglong local_58;
  longlong local_50 [3];
  
  local_a0 = 0;
  local_res10 = param_2;
  uVar3 = FUN_140416ba0(*(undefined8 **)(param_1[2] + 0x18));
  if ((int)uVar3 == 2) {
    local_88 = param_4;
    if (0xf < (ulonglong)param_4[3]) {
      local_88 = (undefined8 *)*param_4;
    }
    local_80 = param_4[2];
    if (local_80 < 4) {
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTeegrisTee.cpp"
                             ,0x81);
      QTextStream::operator<<((QTextStream *)*puVar5,"tzGetKeyEx salt is too short than expected");
      puVar5 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
      if (puVar5 != (undefined8 *)0x0) {
        (**(code **)*puVar5)(puVar5,1);
      }
      QByteArray::QByteArray((QByteArray *)&local_a8);
      local_res8 = 2;
    }
    else {
      lVar4 = param_1[2];
      local_98 = "KM QSEE HW Crypto Derived key";
      local_90 = 0x1d;
      puVar5 = (undefined8 *)(**(code **)(*param_1 + 8))(param_1,local_50);
      local_78 = (void *)*puVar5;
      uStack_70 = puVar5[1];
      local_68 = 0;
      uStack_60 = 0;
      uVar8 = 0xffffffffffffffff;
      do {
        _Size = uVar8 + 1;
        lVar2 = uVar8 + 1;
        uVar8 = _Size;
      } while ("samsung_ta"[lVar2] != '\0');
      if (0x10 < _Size) {
        _Size = 0x10;
      }
      memcpy(&local_68,"samsung_ta",_Size);
      FUN_140463c70(lVar4,(QByteArray *)&local_a8,(QUuid *)&local_78,&local_98,&local_88,0x20);
      local_res8 = 0xe;
    }
    if (*(int *)(local_a8 + 4) == 0) {
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTeegrisTee.cpp"
                             ,0x67);
      QTextStream::operator<<((QTextStream *)*puVar5,"TEEGRIS tzGetKeyEx failed");
      puVar5 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
      if (puVar5 != (undefined8 *)0x0) {
        (**(code **)*puVar5)(puVar5,1);
      }
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
    }
    else {
      puVar5 = param_6;
      if (0xf < (ulonglong)param_6[3]) {
        puVar5 = (undefined8 *)*param_6;
      }
      local_58 = param_6[2];
      puVar10 = param_7;
      if (0xf < (ulonglong)param_7[3]) {
        puVar10 = (undefined8 *)*param_7;
      }
      local_50[0] = param_7[2];
      puVar11 = param_5;
      if (0xf < (ulonglong)param_5[3]) {
        puVar11 = (undefined8 *)*param_5;
      }
      local_98 = (char *)param_5[2];
      puVar6 = (undefined8 *)QByteArray::toStdString((QByteArray *)&local_a8);
      puVar12 = puVar6;
      if (0xf < (ulonglong)puVar6[3]) {
        puVar12 = (undefined8 *)*puVar6;
      }
      local_88 = (undefined8 *)puVar6[2];
      puVar6 = param_3;
      if (0xf < (ulonglong)param_3[3]) {
        puVar6 = (undefined8 *)*param_3;
      }
      puVar1 = (undefined8 *)param_3[2];
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
      local_a0 = local_res8 | 0x10;
      FUN_1403d2fd0(param_2,(ulonglong)puVar1,'\0');
      puVar7 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        puVar7 = (undefined8 *)*param_2;
      }
      uVar8 = FUN_1405db0c0(0,puVar6,puVar1,puVar12,local_88,puVar7,(undefined8 *)param_2[2],
                            (longlong)puVar11,(ulonglong)local_98,(longlong)puVar10,local_50[0],
                            (longlong)puVar5,local_58);
      FUN_1403d2fd0(param_2,uVar8,'\0');
      if (0xf < uStack_60) {
        pvVar9 = local_78;
        if ((0xfff < uStack_60 + 1) &&
           (pvVar9 = *(void **)((longlong)local_78 + -8),
           0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar9);
      }
      local_68 = 0;
      uStack_60 = 0xf;
      local_78 = (void *)((ulonglong)local_78 & 0xffffffffffffff00);
    }
    QByteArray::~QByteArray((QByteArray *)&local_a8);
  }
  else {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  return param_2;
}

/* [VA: 0x140464590 | MOBILeditForensic.exe.c:729224] */
undefined8 * FUN_140464590(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  uVar1 = *(undefined8 *)(param_1 + 0x20);
  *param_2 = *(undefined8 *)(param_1 + 0x18);
  param_2[1] = uVar1;
  return param_2;
}

/* [VA: 0x1404645a0 | MOBILeditForensic.exe.c:729237] */
undefined8 FUN_1404645a0(longlong *param_1,longlong param_2,longlong *param_3,ulonglong param_4)

{
  ulonglong uVar1;
  longlong *plVar2;
  void *pvVar3;
  void *local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  ulonglong uStack_10;
  
  pvVar3 = (void *)*param_1;
  uVar1 = param_2 - (longlong)pvVar3;
  if (((longlong)uVar1 < 0) || (uVar1 < param_4)) {
    return uVar1 & 0xffffffffffffff00;
  }
  local_28 = (void *)0x0;
  uStack_20 = 0;
  local_18 = 0;
  uStack_10 = 0;
  if (pvVar3 == (void *)((longlong)pvVar3 + param_4)) {
    uStack_10 = 0xf;
    local_28 = (void *)0x0;
  }
  else {
    FUN_1400ff800(&local_28,pvVar3,param_4);
  }
  plVar2 = FUN_14030e920(param_3,(longlong *)&local_28);
  if (0xf < uStack_10) {
    pvVar3 = local_28;
    if ((0xfff < uStack_10 + 1) &&
       (pvVar3 = *(void **)((longlong)local_28 + -8),
       0x1f < (ulonglong)((longlong)local_28 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    plVar2 = (longlong *)thunk_FUN_140e3676c(pvVar3);
  }
  *param_1 = *param_1 + param_4;
  return CONCAT71((int7)((ulonglong)plVar2 >> 8),1);
}

/* [VA: 0x140464690 | MOBILeditForensic.exe.c:729281] */
void FUN_140464690(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  FUN_140464750((longlong)(param_1 + 9));
  if (0xf < (ulonglong)param_1[7]) {
    pvVar1 = (void *)param_1[4];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[7] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_14046473c;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[6] = 0;
  param_1[7] = 0xf;
  *(undefined1 *)(param_1 + 4) = 0;
  if (0xf < (ulonglong)param_1[3]) {
    pvVar1 = (void *)*param_1;
    pvVar2 = pvVar1;
    if ((0xfff < param_1[3] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_14046473c:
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

/* [VA: 0x140464750 | MOBILeditForensic.exe.c:729319] */
void FUN_140464750(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x40)) {
    pvVar1 = *(void **)(param_1 + 0x28);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x40) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1404647f5;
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
LAB_1404647f5:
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

/* [VA: 0x140464800 | MOBILeditForensic.exe.c:729356] */
QByteArray * FUN_140464800(QByteArray *param_1,QByteArray *param_2,QByteArray *param_3)

{
  QByteArray *pQVar1;
  QByteArray *local_res8;
  
  local_res8 = param_1;
  pQVar1 = (QByteArray *)QByteArray::QByteArray((QByteArray *)&local_res8,param_2);
  pQVar1 = QByteArray::append(pQVar1,param_3);
  QByteArray::QByteArray(param_1,pQVar1);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  return param_1;
}

/* [VA: 0x140464860 | MOBILeditForensic.exe.c:729372] */
QByteArray * FUN_140464860(longlong param_1,QByteArray *param_2,undefined8 param_3)

{
  QByteArray *pQVar1;
  QByteArray *pQVar2;
  QByteArray *local_res10;
  undefined8 local_res18;
  QByteArray local_res20 [8];
  QByteArray local_30 [8];
  QByteArray local_28 [16];
  
  local_res10 = param_2;
  local_res18 = param_3;
  pQVar1 = (QByteArray *)QByteArray::QByteArray(local_28,0x10,'\v');
  pQVar2 = (QByteArray *)QByteArray::fromRawData((char *)local_30,(int)&local_res18);
  pQVar2 = (QByteArray *)QByteArray::QByteArray(local_res20,pQVar2);
  pQVar1 = QByteArray::append(pQVar2,pQVar1);
  QByteArray::QByteArray((QByteArray *)&local_res10,pQVar1);
  QByteArray::~QByteArray(local_res20);
  FUN_140464930(param_1,param_2,0x20,(QByteArray *)&local_res10,(QByteArray *)0x0);
  QByteArray::~QByteArray(local_30);
  QByteArray::~QByteArray(local_28);
  return param_2;
}

/* [VA: 0x14048bf00 | MOBILeditForensic.exe.c:758473] */
ulonglong * FUN_14048bf00(undefined8 param_1,ulonglong *param_2,undefined8 *param_3)

{
  void *pvVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *local_res18;
  longlong local_res20;
  undefined8 local_40;
  longlong *local_38;
  undefined1 local_30;
  ulonglong local_28;
  ulonglong uStack_20;
  ulonglong local_18;
  ulonglong uStack_10;
  
  local_res20 = 0;
  local_40 = *param_3;
  lVar2 = ASN1_item_d2i(&local_res20,&local_40,*(undefined4 *)(param_3 + 1),&DAT_141cf5e40);
  if (lVar2 == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                           ,0xf0);
    QTextStream::operator<<((QTextStream *)*puVar3,"d2i_KM_KEY_BLOB() failed");
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    *(undefined1 *)(param_2 + 4) = 0;
    return param_2;
  }
  local_38 = &local_res20;
  local_30 = 1;
  pvVar1 = *(void **)(*(int **)(local_res20 + 8) + 2);
  FUN_140484ff0(&local_28,pvVar1,(void *)((longlong)**(int **)(local_res20 + 8) + (longlong)pvVar1))
  ;
  *param_2 = local_28;
  param_2[1] = uStack_20;
  param_2[2] = local_18;
  param_2[3] = uStack_10;
  *(undefined1 *)(param_2 + 4) = 1;
  FUN_14048bc90(&local_38);
  return param_2;
}

/* [VA: 0x14048c010 | MOBILeditForensic.exe.c:758520] */
undefined4 * FUN_14048c010(undefined8 param_1,undefined4 *param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  longlong lVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  ulonglong *puVar10;
  undefined1 *puVar11;
  void *pvVar12;
  uint uVar13;
  undefined1 *puVar14;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined8 local_158;
  ulonglong local_150;
  ulonglong uStack_148;
  undefined1 *local_140;
  ulonglong uStack_138;
  ulonglong local_130;
  ulonglong uStack_128;
  undefined1 *local_120;
  ulonglong uStack_118;
  ulonglong local_110;
  ulonglong uStack_108;
  ulonglong local_100;
  ulonglong uStack_f8;
  ulonglong local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  void *local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  ulonglong uStack_b0;
  undefined8 local_a0;
  undefined8 **local_98;
  undefined1 local_90;
  ulonglong local_88;
  ulonglong uStack_80;
  undefined1 *local_78;
  ulonglong uStack_70;
  ulonglong local_68;
  ulonglong uStack_60;
  undefined1 *local_58;
  ulonglong uStack_50;
  ulonglong local_40;
  undefined1 *puVar15;
  
  puVar14 = (undefined1 *)0x0;
  local_res20 = (undefined8 *)0x0;
  local_a0 = *param_3;
  lVar7 = ASN1_item_d2i(&local_res20,&local_a0,*(undefined4 *)(param_3 + 1),&DAT_141cf5e00);
  if (lVar7 == 0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                           ,0xc6);
    QTextStream::operator<<((QTextStream *)*puVar8,"MDFPP d2i_KM_EKEY_BLOB() failed");
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    *(undefined1 *)(param_2 + 0x22) = 0;
    return param_2;
  }
  local_98 = &local_res20;
  local_90 = 1;
  local_158 = 0;
  uStack_148 = 0;
  local_140 = (undefined1 *)0x0;
  uStack_138 = 0xf;
  local_150 = 0;
  uStack_128 = 0;
  local_120 = (undefined1 *)0x0;
  uStack_118 = 0xf;
  local_130 = 0;
  uStack_108 = 0;
  local_100 = 0;
  uStack_f8 = 0xf;
  local_110 = 0;
  uStack_e8 = 0;
  local_e0 = 0;
  uStack_d8 = 0xf;
  local_f0 = 0;
  uVar1 = local_res20[2];
  iVar3 = OPENSSL_sk_num(uVar1);
  puVar15 = puVar14;
  if (0 < iVar3) {
    do {
      plVar9 = (longlong *)OPENSSL_sk_value(uVar1,puVar15);
      if ((plVar9 == (longlong *)0x0) || (*plVar9 == 0)) break;
      iVar4 = ASN1_INTEGER_get();
      if (iVar4 == -0x6fffec78) {
        piVar2 = (int *)plVar9[2];
        if (piVar2 != (int *)0x0) {
          puVar10 = FUN_140484ff0((ulonglong *)&local_58,*(void **)(piVar2 + 2),
                                  (void *)((longlong)*piVar2 + (longlong)*(void **)(piVar2 + 2)));
          if (&local_150 == puVar10) {
            local_88 = local_150;
            uStack_80 = uStack_148;
            puVar15 = puVar14;
          }
          else {
            local_88 = *puVar10;
            uStack_80 = puVar10[1];
            local_140 = (undefined1 *)puVar10[2];
            uStack_138 = puVar10[3];
            puVar10[2] = 0;
            puVar10[3] = 0xf;
            *(undefined1 *)puVar10 = 0;
            puVar15 = local_140;
          }
          local_150 = local_88;
          uStack_148 = uStack_80;
          local_78 = local_140;
          uStack_70 = uStack_138;
          if (0xf < local_40) {
            puVar11 = local_58;
            if ((0xfff < local_40 + 1) &&
               (puVar11 = *(undefined1 **)(local_58 + -8),
               (undefined1 *)0x1f < local_58 + (-8 - (longlong)puVar11))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(puVar11);
          }
          if (puVar15 == (undefined1 *)0xc) {
            uVar1 = local_res20[2];
            iVar3 = OPENSSL_sk_num(uVar1);
            iVar4 = 0;
            if (iVar3 < 1) goto LAB_14048c30c;
            goto LAB_14048c2e0;
          }
        }
        break;
      }
      uVar13 = (int)puVar15 + 1;
      puVar15 = (undefined1 *)(ulonglong)uVar13;
    } while ((int)uVar13 < iVar3);
  }
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,&local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                         ,0xd0);
  QTextStream::operator<<((QTextStream *)*puVar8,"Failed getting km param KM_TAG_EKEY_BLOB_IV");
  goto LAB_14048c1ab;
  while (iVar4 = iVar4 + 1, iVar4 < iVar3) {
LAB_14048c2e0:
    plVar9 = (longlong *)OPENSSL_sk_value(uVar1,iVar4);
    if ((plVar9 == (longlong *)0x0) || (*plVar9 == 0)) break;
    iVar5 = ASN1_INTEGER_get();
    if (iVar5 == -0x6fffec77) {
      piVar2 = (int *)plVar9[2];
      if (piVar2 != (int *)0x0) {
        puVar10 = FUN_140484ff0((ulonglong *)&local_c8,*(void **)(piVar2 + 2),
                                (void *)((longlong)*piVar2 + (longlong)*(void **)(piVar2 + 2)));
        if (&local_130 == puVar10) {
          local_68 = local_130;
          uStack_60 = uStack_128;
        }
        else {
          local_68 = *puVar10;
          uStack_60 = puVar10[1];
          puVar14 = (undefined1 *)puVar10[2];
          uStack_118 = puVar10[3];
          puVar10[2] = 0;
          puVar10[3] = 0xf;
          *(undefined1 *)puVar10 = 0;
          local_120 = puVar14;
        }
        local_130 = local_68;
        uStack_128 = uStack_60;
        local_58 = local_120;
        uStack_50 = uStack_118;
        if (0xf < uStack_b0) {
          pvVar12 = local_c8;
          if ((0xfff < uStack_b0 + 1) &&
             (pvVar12 = *(void **)((longlong)local_c8 + -8),
             0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar12);
        }
        if (puVar14 == &DAT_00000010) {
          uVar6 = ASN1_INTEGER_get(*local_res20);
          local_158 = CONCAT44(local_158._4_4_,uVar6);
          uVar1 = local_res20[2];
          iVar3 = OPENSSL_sk_num(uVar1);
          iVar4 = 0;
          if (0 < iVar3) goto LAB_14048c440;
          goto LAB_14048c478;
        }
      }
      break;
    }
  }
LAB_14048c30c:
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,&local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                         ,0xd5);
  QTextStream::operator<<
            ((QTextStream *)*puVar8,"Failed getting km param KM_TAG_EKEY_BLOB_AUTH_TAG");
  goto LAB_14048c1ab;
  while (iVar4 = iVar4 + 1, iVar4 < iVar3) {
LAB_14048c440:
    plVar9 = (longlong *)OPENSSL_sk_value(uVar1,iVar4);
    if ((plVar9 == (longlong *)0x0) || (*plVar9 == 0)) {
LAB_14048c5e7:
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                             ,0xdc);
      QTextStream::operator<<
                ((QTextStream *)*puVar8,"Failed getting km param KM_TAG_EKEY_BLOB_UNIQ_KDM");
      goto LAB_14048c1ab;
    }
    iVar5 = ASN1_INTEGER_get();
    if (iVar5 == -0x6fffec6e) {
      piVar2 = (int *)plVar9[2];
      if (piVar2 == (int *)0x0) goto LAB_14048c5e7;
      puVar10 = FUN_140484ff0((ulonglong *)&local_c8,*(void **)(piVar2 + 2),
                              (void *)((longlong)*piVar2 + (longlong)*(void **)(piVar2 + 2)));
      if (&local_110 != puVar10) {
        local_110 = *puVar10;
        uStack_108 = puVar10[1];
        local_100 = puVar10[2];
        uStack_f8 = puVar10[3];
        puVar10[2] = 0;
        puVar10[3] = 0xf;
        *(undefined1 *)puVar10 = 0;
      }
      if (0xf < uStack_b0) {
        pvVar12 = local_c8;
        if ((0xfff < uStack_b0 + 1) &&
           (pvVar12 = *(void **)((longlong)local_c8 + -8),
           0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar12);
      }
      break;
    }
  }
LAB_14048c478:
  pvVar12 = *(void **)((int *)local_res20[1] + 2);
  if ((pvVar12 != (void *)0x0) && (iVar3 = *(int *)local_res20[1], iVar3 != 0)) {
    FUN_140484ff0((ulonglong *)&local_c8,pvVar12,(void *)((longlong)pvVar12 + (longlong)iVar3));
    uStack_e8 = uStack_c0;
    *param_2 = uVar6;
    *(ulonglong *)(param_2 + 2) = local_88;
    *(ulonglong *)(param_2 + 4) = uStack_80;
    *(undefined1 **)(param_2 + 6) = local_78;
    *(ulonglong *)(param_2 + 8) = uStack_70;
    local_140 = (undefined1 *)0x0;
    uStack_138 = 0xf;
    local_150 = local_150 & 0xffffffffffffff00;
    *(ulonglong *)(param_2 + 10) = local_68;
    *(ulonglong *)(param_2 + 0xc) = uStack_60;
    *(undefined1 **)(param_2 + 0xe) = local_58;
    *(ulonglong *)(param_2 + 0x10) = uStack_50;
    local_120 = (undefined1 *)0x0;
    uStack_118 = 0xf;
    local_130 = local_130 & 0xffffffffffffff00;
    *(ulonglong *)(param_2 + 0x12) = local_110;
    *(ulonglong *)(param_2 + 0x14) = uStack_108;
    *(ulonglong *)(param_2 + 0x16) = local_100;
    *(ulonglong *)(param_2 + 0x18) = uStack_f8;
    local_100 = 0;
    uStack_f8 = 0xf;
    local_110 = local_110 & 0xffffffffffffff00;
    *(void **)(param_2 + 0x1a) = local_c8;
    *(undefined8 *)(param_2 + 0x1c) = uStack_c0;
    *(undefined8 *)(param_2 + 0x1e) = local_b8;
    *(ulonglong *)(param_2 + 0x20) = uStack_b0;
    local_e0 = 0;
    uStack_d8 = 0xf;
    local_f0 = (ulonglong)local_c8 & 0xffffffffffffff00;
    *(undefined1 *)(param_2 + 0x22) = 1;
    goto LAB_14048c1c9;
  }
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,&local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                         ,0xe1);
  QTextStream::operator<<((QTextStream *)*puVar8,"Invalid ekey data");
LAB_14048c1ab:
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  *(undefined1 *)(param_2 + 0x22) = 0;
LAB_14048c1c9:
  FUN_14048bdb0((longlong)&local_158);
  FUN_14048bcc0(&local_98);
  return param_2;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CAndroidDecryptMdfppKeymaster::decryptBlob (VA: 0x14048c670)
 * Original Unit : AndroidDecryptMdfppKeymaster.cpp
 * Source Line   : MOBILeditForensic.exe.c:758826
 * REA Evidence  : ev_ecd7788dbe172cdc71d79d954083f98879cc3cc52674a52837883d226a3778ed
 * Role          : Samsung Knox MDFPP ASN.1 KM_EKEY_BLOB unwrapper with 8 Root-of-Trust AAD combinations & d2i_KM_KEY_BLOB parser
 * ========================================================================== */
undefined8 FUN_14048c670(longlong *param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  code *pcVar1;
  void *pvVar2;
  longlong lVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  undefined8 uVar6;
  undefined8 ****ppppuVar7;
  undefined8 ****ppppuVar8;
  undefined8 **ppuVar9;
  void *pvVar10;
  uint uVar11;
  undefined8 *local_1c8 [2];
  undefined8 ***local_1b8;
  undefined8 **ppuStack_1b0;
  undefined8 **local_1a8;
  undefined8 **ppuStack_1a0;
  undefined8 **local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  ulonglong uStack_180;
  void *local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  ulonglong uStack_160;
  char local_158;
  undefined8 ***local_150;
  undefined8 local_148 [2];
  longlong local_138;
  ulonglong local_130;
  undefined1 local_128;
  undefined7 uStack_127;
  undefined8 local_118;
  ulonglong uStack_110;
  void *local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  ulonglong uStack_f0;
  void *local_e8 [2];
  longlong local_d8;
  ulonglong local_d0;
  void *local_c8 [3];
  ulonglong local_b0;
  uint local_a8 [2];
  undefined1 local_a0 [32];
  undefined1 local_80 [32];
  undefined8 ***local_60 [2];
  size_t local_50;
  ulonglong local_48;
  undefined1 local_40 [32];
  char local_20;
  
  uVar11 = 0;
  FUN_14048c010(param_1,local_a8,param_2);
  if (local_20 == '\0') {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,local_1c8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                           ,0x7e);
    QTextStream::operator<<((QTextStream *)*puVar4,"Failed parsing MDFPP ekey blob");
    if (local_1c8[0] != (undefined8 *)0x0) {
      (**(code **)*local_1c8[0])(local_1c8[0],1);
    }
    uVar6 = 0;
  }
  else {
    FUN_14048ce90(param_1,(ulonglong *)local_e8);
    if (local_d8 == 0) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,local_1c8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                             ,0x84);
      QTextStream::operator<<((QTextStream *)*puVar4,"Failed generating ROT");
      if (local_1c8[0] != (undefined8 *)0x0) {
        (**(code **)*local_1c8[0])(local_1c8[0],1);
      }
      uVar6 = 0;
    }
    else {
      uStack_190 = 0;
      local_188 = 4;
      uStack_180 = 0xf;
      local_198 = (undefined8 **)(ulonglong)local_a8[0];
      ppppuVar7 = local_60;
      if (0xf < local_48) {
        ppppuVar7 = (undefined8 ****)local_60[0];
      }
      plVar5 = FUN_1403137b0((longlong *)&local_198,ppppuVar7,local_50);
      FUN_140293c50(local_148,plVar5);
      if (0xf < uStack_180) {
        ppuVar9 = local_198;
        if ((0xfff < uStack_180 + 1) &&
           (ppuVar9 = (undefined8 **)local_198[-1],
           0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)ppuVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppuVar9);
      }
      if (local_138 == 0) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,local_1c8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                               ,0x8a);
        QTextStream::operator<<((QTextStream *)*puVar4,"Failed getting MDFPP aad");
        if (local_1c8[0] != (undefined8 *)0x0) {
          (**(code **)*local_1c8[0])(local_1c8[0],1);
        }
        uVar6 = 0;
      }
      else {
        ppuStack_1b0 = (undefined8 ***)0x0;
        local_1a8 = (undefined8 ***)0x0;
        ppuStack_1a0 = (undefined8 ***)0xf;
        local_1b8 = (undefined8 ****)0x0;
        FUN_14047ed10(param_3,local_c8,0x90000259,&PTR_143021428);
        FUN_14047ed10(param_3,(undefined8 *)&local_128,0x900002bc,&PTR_143021428);
        do {
          if ((undefined8 ***)local_1a8 != (undefined8 ***)0x0) break;
          pcVar1 = *(code **)(*param_1 + 0x20);
          uVar6 = FUN_14048d280(param_1,&local_108,local_e8,local_c8,(undefined8 *)&local_128,
                                local_60,uVar11);
          ppppuVar7 = (undefined8 ****)
                      (*pcVar1)(param_1,&local_198,local_40,uVar6,local_a0,local_148,local_80);
          if (&local_1b8 != ppppuVar7) {
            if ((undefined8 ***)0xf < ppuStack_1a0) {
              ppppuVar8 = (undefined8 ****)local_1b8;
              if ((0xfff < (longlong)ppuStack_1a0 + 1U) &&
                 (ppppuVar8 = (undefined8 ****)local_1b8[-1],
                 0x1f < (ulonglong)((longlong)local_1b8 + (-8 - (longlong)ppppuVar8))))
              goto LAB_14048ca6c;
              thunk_FUN_140e3676c(ppppuVar8);
            }
            local_1b8 = *ppppuVar7;
            ppuStack_1b0 = ppppuVar7[1];
            local_1a8 = ppppuVar7[2];
            ppuStack_1a0 = ppppuVar7[3];
            ppppuVar7[2] = (undefined8 ***)0x0;
            ppppuVar7[3] = (undefined8 ***)0xf;
            *(undefined1 *)ppppuVar7 = 0;
          }
          if (0xf < uStack_180) {
            ppuVar9 = local_198;
            if ((0xfff < uStack_180 + 1) &&
               (ppuVar9 = (undefined8 **)local_198[-1],
               0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)ppuVar9)))) {
LAB_14048ca6c:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(ppuVar9);
          }
          local_188 = 0;
          uStack_180 = 0xf;
          local_198 = (undefined8 **)((ulonglong)local_198 & 0xffffffffffffff00);
          if (0xf < uStack_f0) {
            pvVar10 = local_108;
            if ((0xfff < uStack_f0 + 1) &&
               (pvVar10 = *(void **)((longlong)local_108 + -8),
               0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar10);
          }
          uVar11 = uVar11 + 1;
        } while (uVar11 < 8);
        if (0xf < uStack_110) {
          pvVar2 = (void *)CONCAT71(uStack_127,local_128);
          pvVar10 = pvVar2;
          if ((0xfff < uStack_110 + 1) &&
             (pvVar10 = *(void **)((longlong)pvVar2 + -8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar10);
        }
        local_118 = 0;
        uStack_110 = 0xf;
        local_128 = 0;
        if (0xf < local_b0) {
          pvVar10 = local_c8[0];
          if ((0xfff < local_b0 + 1) &&
             (pvVar10 = *(void **)((longlong)local_c8[0] + -8),
             0x1f < (ulonglong)((longlong)local_c8[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar10);
        }
        if ((undefined8 ***)local_1a8 == (undefined8 ***)0x0) {
          lVar3 = FUN_1400e1f80();
          puVar4 = FUN_140565240(lVar3,local_1c8,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                                 ,0x99);
          QTextStream::operator<<((QTextStream *)*puVar4,"Failed getting MDFPP decrypted key");
          if (local_1c8[0] != (undefined8 *)0x0) {
            (**(code **)*local_1c8[0])(local_1c8[0],1);
          }
          uVar6 = 0;
        }
        else {
          local_150 = &local_1b8;
          if ((undefined8 ***)0xf < ppuStack_1a0) {
            local_150 = local_1b8;
          }
          local_1c8[0] = (undefined8 *)0x0;
          lVar3 = ASN1_item_d2i(local_1c8,&local_150,(ulonglong)local_1a8 & 0xffffffff,
                                &DAT_141cf5e40);
          if (lVar3 == 0) {
            lVar3 = FUN_1400e1f80();
            puVar4 = FUN_140565240(lVar3,&local_198,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                                   ,0xf0);
            QTextStream::operator<<((QTextStream *)*puVar4,"d2i_KM_KEY_BLOB() failed");
            if (local_198 != (undefined8 **)0x0) {
              (*(code *)**local_198)(local_198,1);
            }
            local_158 = '\0';
          }
          else {
            local_198 = local_1c8;
            uStack_190 = CONCAT71(uStack_190._1_7_,1);
            pvVar10 = *(void **)((int *)local_1c8[0][1] + 2);
            FUN_140484ff0((ulonglong *)&local_108,pvVar10,
                          (void *)((longlong)*(int *)local_1c8[0][1] + (longlong)pvVar10));
            local_178 = local_108;
            uStack_170 = uStack_100;
            local_168 = local_f8;
            uStack_160 = uStack_f0;
            local_158 = '\x01';
            FUN_14048bc90(&local_198);
          }
          if (local_158 == '\0') {
            lVar3 = FUN_1400e1f80();
            puVar4 = FUN_140565240(lVar3,&local_198,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                                   ,0x9f);
            QTextStream::operator<<((QTextStream *)*puVar4,"Failed parsing MDFPP decrypted key");
            if (local_198 != (undefined8 **)0x0) {
              (*(code *)**local_198)(local_198,1);
            }
            uVar6 = 0;
          }
          else {
            FUN_14030e920(param_4,(longlong *)&local_178);
            uVar6 = 1;
          }
          if (local_158 != '\0') {
            if (0xf < uStack_160) {
              pvVar10 = local_178;
              if ((0xfff < uStack_160 + 1) &&
                 (pvVar10 = *(void **)((longlong)local_178 + -8),
                 0x1f < (ulonglong)((longlong)local_178 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar10);
            }
            local_168 = 0;
            uStack_160 = 0xf;
            local_178 = (void *)((ulonglong)local_178 & 0xffffffffffffff00);
          }
        }
        if ((undefined8 ***)0xf < ppuStack_1a0) {
          ppppuVar7 = (undefined8 ****)local_1b8;
          if ((0xfff < (longlong)ppuStack_1a0 + 1U) &&
             (ppppuVar7 = (undefined8 ****)local_1b8[-1],
             0x1f < (ulonglong)((longlong)local_1b8 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppuVar7);
        }
        local_1a8 = (undefined8 **)0x0;
        ppuStack_1a0 = (undefined8 **)0xf;
        local_1b8 = (undefined8 ***)((ulonglong)local_1b8 & 0xffffffffffffff00);
      }
      if (0xf < local_130) {
        pvVar2 = (void *)CONCAT71(local_148[0]._1_7_,(undefined1)local_148[0]);
        pvVar10 = pvVar2;
        if ((0xfff < local_130 + 1) &&
           (pvVar10 = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      local_138 = 0;
      local_130 = 0xf;
      local_148[0]._0_1_ = 0;
    }
    if (0xf < local_d0) {
      pvVar10 = local_e8[0];
      if ((0xfff < local_d0 + 1) &&
         (pvVar10 = *(void **)((longlong)local_e8[0] + -8),
         0x1f < (ulonglong)((longlong)local_e8[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
  }
  if (local_20 != '\0') {
    FUN_14048bdb0((longlong)local_a8);
  }
  return uVar6;
}

/* [VA: 0x14048cde0 | MOBILeditForensic.exe.c:759141] */
ulonglong FUN_14048cde0(longlong *param_1)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  QUuid *this_00;
  QString *pQVar3;
  ulonglong extraout_RAX;
  ulonglong uVar4;
  QString local_res8 [8];
  undefined8 *local_res20;
  undefined1 local_18 [16];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,&local_res20,3,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                         ,0xa9);
  this = QTextStream::operator<<((QTextStream *)*puVar2,"Get RSA key material not implemented: ");
  this_00 = (QUuid *)(**(code **)(*param_1 + 8))(param_1,local_18);
  pQVar3 = (QString *)QUuid::toString(this_00);
  QTextStream::operator<<(this,pQVar3);
  QString::~QString(local_res8);
  uVar4 = extraout_RAX;
  if (local_res20 != (undefined8 *)0x0) {
    uVar4 = (**(code **)*local_res20)(local_res20,1);
  }
  return uVar4 & 0xffffffffffffff00;
}

/* [VA: 0x14048ce90 | MOBILeditForensic.exe.c:759173] */
ulonglong * FUN_14048ce90(longlong *param_1,ulonglong *param_2)

{
  int iVar1;
  undefined8 *puVar2;
  longlong lVar3;
  undefined8 ****_Src;
  undefined8 *local_res8;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined8 **local_128;
  undefined1 local_120;
  undefined4 local_118 [2];
  undefined8 ***local_110 [2];
  size_t local_100;
  ulonglong local_f8;
  char local_f0;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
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
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  
  (**(code **)(*param_1 + 0x28))(param_1,local_118);
  puVar2 = (undefined8 *)ASN1_item_new(&DAT_141cf5e80);
  local_res18 = puVar2;
  if (puVar2 == (undefined8 *)0x0) {
    lVar3 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar3,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                           ,0x105);
    QTextStream::operator<<((QTextStream *)*puVar2,"KM_ROOT_OF_TRUST_new failed");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
LAB_14048cf31:
    if (local_f8 < 0x10) {
      return param_2;
    }
    if (local_f8 + 1 < 0x1000) goto LAB_14048cf69;
    lVar3 = (longlong)local_110[0] - (longlong)local_110[0][-1];
    local_110[0] = (undefined8 ***)local_110[0][-1];
  }
  else {
    local_128 = &local_res18;
    local_120 = 1;
    local_e0 = 0;
    uStack_d8 = 0;
    local_d0 = 0;
    uStack_c8 = 0;
    local_c0 = 0;
    uStack_b8 = 0;
    local_b0 = 0;
    uStack_a8 = 0;
    _Src = local_110;
    if (0xf < local_f8) {
      _Src = (undefined8 ****)local_110[0];
    }
    memcpy(&local_e0,_Src,local_100);
    iVar1 = ASN1_OCTET_STRING_set(*puVar2,&local_e0,0x20);
    if (((iVar1 != 0) && (iVar1 = ASN1_ENUMERATED_set(local_res18[2],local_118[0]), iVar1 != 0)) &&
       (iVar1 = ASN1_OCTET_STRING_set(local_res18[3],&local_c0,0x20), iVar1 != 0)) {
      local_res18[1] = (ulonglong)(byte)-(local_f0 != '\0');
      local_98 = 0;
      uStack_90 = 0;
      local_88 = 0;
      uStack_80 = 0;
      local_78 = 0;
      uStack_70 = 0;
      local_68 = 0;
      uStack_60 = 0;
      local_58 = 0;
      uStack_50 = 0;
      local_48 = 0;
      uStack_40 = 0;
      local_38 = 0;
      uStack_30 = 0;
      local_28 = 0;
      uStack_20 = 0;
      local_res20 = &local_98;
      iVar1 = ASN1_item_i2d(local_res18,0,&DAT_141cf5e80);
      if (((iVar1 < 0x81) &&
          (iVar1 = ASN1_item_i2d(local_res18,&local_res20,&DAT_141cf5e80), 0 < iVar1)) &&
         (local_res20 != (undefined8 *)0x0)) {
        FUN_140484ff0(param_2,&local_98,(void *)((longlong)&local_98 + (longlong)iVar1));
        FUN_14048bcf0(&local_128);
      }
      else {
        lVar3 = FUN_1400e1f80();
        puVar2 = FUN_140565240(lVar3,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                               ,0x11c);
        QTextStream::operator<<((QTextStream *)*puVar2,"i2d_KM_ROOT_OF_TRUST() failed");
        if (local_res8 != (undefined8 *)0x0) {
          (**(code **)*local_res8)(local_res8,1);
        }
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        FUN_14048bcf0(&local_128);
      }
      goto LAB_14048cf31;
    }
    lVar3 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar3,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                           ,0x113);
    QTextStream::operator<<((QTextStream *)*puVar2,"Failed setting root of trust");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    FUN_14048bcf0(&local_128);
    if (local_f8 < 0x10) {
      return param_2;
    }
    if (local_f8 + 1 < 0x1000) goto LAB_14048cf69;
    lVar3 = (longlong)local_110[0] - (longlong)local_110[0][-1];
    local_110[0] = (undefined8 ***)local_110[0][-1];
  }
  if (0x1f < lVar3 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14048cf69:
  thunk_FUN_140e3676c(local_110[0]);
  return param_2;
}

/* [VA: 0x14048d1e0 | MOBILeditForensic.exe.c:759334] */
undefined8 * FUN_14048d1e0(undefined8 param_1,undefined8 *param_2,uint param_3,undefined8 *param_4)

{
  size_t *psVar1;
  longlong *plVar2;
  void *pvVar3;
  void *local_30;
  undefined8 uStack_28;
  undefined8 local_20;
  ulonglong uStack_18;
  
  uStack_28 = 0;
  local_20 = 4;
  uStack_18 = 0xf;
  local_30 = (void *)(ulonglong)param_3;
  psVar1 = param_4 + 2;
  if (0xf < (ulonglong)param_4[3]) {
    param_4 = (undefined8 *)*param_4;
  }
  plVar2 = FUN_1403137b0((longlong *)&local_30,param_4,*psVar1);
  FUN_140293c50(param_2,plVar2);
  if (0xf < uStack_18) {
    pvVar3 = local_30;
    if ((0xfff < uStack_18 + 1) &&
       (pvVar3 = *(void **)((longlong)local_30 + -8),
       0x1f < (ulonglong)((longlong)local_30 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  return param_2;
}

/* [VA: 0x14048d280 | MOBILeditForensic.exe.c:759370] */
undefined8
FUN_14048d280(undefined8 param_1,undefined8 param_2,undefined8 *param_3,undefined8 *param_4,
             undefined8 *param_5,undefined8 *param_6,int param_7)

{
  int *piVar1;
  ulonglong uVar2;
  longlong lVar3;
  Algorithm AVar4;
  char ****ppppcVar5;
  QByteArray *this;
  int iVar6;
  undefined4 uVar7;
  char *pcVar8;
  byte local_58;
  undefined4 local_50 [4];
  QByteArray local_40 [8];
  char ***local_38;
  undefined8 uStack_30;
  longlong local_28;
  ulonglong local_20;
  
  local_38 = (char ***)0x0;
  uStack_30 = 0;
  local_28 = 0;
  local_20 = 0;
  local_38 = (char ***)FUN_140e361a4(0x20);
  local_20 = 0x1f;
  *local_38 = (char **)0x574820505046444d;
  local_38[1] = (char **)0x7473616d79654b20;
  local_38[2] = (char **)0x76204b4548207265;
  *(undefined2 *)(local_38 + 3) = 0x3032;
  *(char *)((longlong)local_38 + 0x1a) = '\0';
  local_28 = 0x1b;
  ((char *)((longlong)local_38 + 0x1a))[0] = '\0';
  ((char *)((longlong)local_38 + 0x1a))[1] = '\0';
  uVar2 = param_3[2];
  if (uVar2 != 0) {
    if (0xf < (ulonglong)param_3[3]) {
      param_3 = (undefined8 *)*param_3;
    }
    if (uVar2 < 5) {
      local_28 = uVar2 + 0x1b;
      pcVar8 = (char *)((longlong)local_38 + 0x1b);
      memmove(pcVar8,param_3,uVar2);
      pcVar8[uVar2] = '\0';
    }
    else {
      FUN_140305a70(&local_38,uVar2,(ulonglong)local_58,param_3,uVar2);
    }
  }
  lVar3 = local_28;
  if (param_4[2] != 0) {
    uVar7 = (undefined4)param_4[2];
    local_50[0] = uVar7;
    if (local_20 - local_28 < 2) {
      FUN_140305a70(&local_38,2,(ulonglong)local_58,&DAT_141cf61b4,2);
    }
    else {
      ppppcVar5 = &local_38;
      if (0xf < local_20) {
        ppppcVar5 = (char ****)local_38;
      }
      pcVar8 = (char *)((longlong)ppppcVar5 + local_28);
      local_28 = local_28 + 2;
      pcVar8[0] = 'I';
      pcVar8[1] = 'D';
      *(char *)((longlong)ppppcVar5 + lVar3 + 2) = '\0';
    }
    lVar3 = local_28;
    if (local_20 - local_28 < 4) {
      FUN_140305a70(&local_38,4,(ulonglong)local_58,local_50,4);
    }
    else {
      ppppcVar5 = &local_38;
      if (0xf < local_20) {
        ppppcVar5 = (char ****)local_38;
      }
      pcVar8 = (char *)((longlong)ppppcVar5 + local_28);
      local_28 = local_28 + 4;
      *(undefined4 *)pcVar8 = uVar7;
      *(char *)((longlong)ppppcVar5 + lVar3 + 4) = '\0';
    }
    lVar3 = local_28;
    uVar2 = param_4[2];
    if (0xf < (ulonglong)param_4[3]) {
      param_4 = (undefined8 *)*param_4;
    }
    if (local_20 - local_28 < uVar2) {
      FUN_140305a70(&local_38,uVar2,(ulonglong)local_58,param_4,uVar2);
    }
    else {
      ppppcVar5 = &local_38;
      if (0xf < local_20) {
        ppppcVar5 = (char ****)local_38;
      }
      pcVar8 = (char *)((longlong)ppppcVar5 + local_28);
      local_28 = uVar2 + local_28;
      memmove(pcVar8,param_4,uVar2);
      *(char *)((longlong)ppppcVar5 + lVar3 + uVar2) = '\0';
    }
  }
  lVar3 = local_28;
  if (param_5[2] != 0) {
    uVar7 = (undefined4)param_5[2];
    local_50[0] = uVar7;
    if (local_20 - local_28 < 4) {
      FUN_140305a70(&local_38,4,(ulonglong)local_58,&DAT_141cf61b8,4);
    }
    else {
      ppppcVar5 = &local_38;
      if (0xf < local_20) {
        ppppcVar5 = (char ****)local_38;
      }
      pcVar8 = (char *)((longlong)ppppcVar5 + local_28);
      local_28 = local_28 + 4;
      builtin_strncpy(pcVar8,"DATA",4);
      *(char *)((longlong)ppppcVar5 + lVar3 + 4) = '\0';
    }
    lVar3 = local_28;
    if (local_20 - local_28 < 4) {
      FUN_140305a70(&local_38,4,(ulonglong)local_58,local_50,4);
    }
    else {
      ppppcVar5 = &local_38;
      if (0xf < local_20) {
        ppppcVar5 = (char ****)local_38;
      }
      pcVar8 = (char *)((longlong)ppppcVar5 + local_28);
      local_28 = local_28 + 4;
      *(undefined4 *)pcVar8 = uVar7;
      *(char *)((longlong)ppppcVar5 + lVar3 + 4) = '\0';
    }
    lVar3 = local_28;
    uVar2 = param_5[2];
    if (0xf < (ulonglong)param_5[3]) {
      param_5 = (undefined8 *)*param_5;
    }
    if (local_20 - local_28 < uVar2) {
      FUN_140305a70(&local_38,uVar2,(ulonglong)local_58,param_5,uVar2);
    }
    else {
      ppppcVar5 = &local_38;
      if (0xf < local_20) {
        ppppcVar5 = (char ****)local_38;
      }
      pcVar8 = (char *)((longlong)ppppcVar5 + local_28);
      local_28 = local_28 + uVar2;
      memmove(pcVar8,param_5,uVar2);
      *(char *)((longlong)ppppcVar5 + lVar3 + uVar2) = '\0';
    }
  }
  lVar3 = local_28;
  if (param_7 != 0) {
    if (local_20 - local_28 < 4) {
      FUN_140305a70(&local_38,4,(ulonglong)local_58,&param_7,4);
    }
    else {
      ppppcVar5 = &local_38;
      if (0xf < local_20) {
        ppppcVar5 = (char ****)local_38;
      }
      piVar1 = (int *)((longlong)ppppcVar5 + local_28);
      local_28 = local_28 + 4;
      *piVar1 = param_7;
      *(char *)((longlong)ppppcVar5 + lVar3 + 4) = '\0';
    }
  }
  lVar3 = local_28;
  uVar2 = param_6[2];
  if (0xf < (ulonglong)param_6[3]) {
    param_6 = (undefined8 *)*param_6;
  }
  if (local_20 - local_28 < uVar2) {
    FUN_140305a70(&local_38,uVar2,(ulonglong)local_58,param_6,uVar2);
  }
  else {
    ppppcVar5 = &local_38;
    if (0xf < local_20) {
      ppppcVar5 = (char ****)local_38;
    }
    pcVar8 = (char *)((longlong)ppppcVar5 + local_28);
    local_28 = local_28 + uVar2;
    memmove(pcVar8,param_6,uVar2);
    *(char *)((longlong)ppppcVar5 + lVar3 + uVar2) = '\0';
  }
  iVar6 = (int)&local_38;
  if (0xf < local_20) {
    iVar6 = (int)local_38;
  }
  AVar4 = QByteArray::fromRawData((char *)local_40,iVar6);
  this = (QByteArray *)QCryptographicHash::hash((QByteArray *)local_50,AVar4);
  QByteArray::toStdString(this);
  QByteArray::~QByteArray((QByteArray *)local_50);
  QByteArray::~QByteArray(local_40);
  if (0xf < local_20) {
    ppppcVar5 = (char ****)local_38;
    if ((0xfff < local_20 + 1) &&
       (ppppcVar5 = (char ****)local_38[-1],
       (char *)0x1f < (char *)((longlong)local_38 + (-8 - (longlong)ppppcVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppcVar5);
  }
  return param_2;
}

/* [VA: 0x14048d740 | MOBILeditForensic.exe.c:759580] */
ulonglong FUN_14048d740(undefined8 param_1,undefined8 *param_2)

{
  bool bVar1;
  int iVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QByteArray *this;
  char *_Buf2;
  char *_Buf1;
  ulonglong uVar6;
  ulonglong uVar7;
  longlong local_res10;
  QByteArray local_res18 [8];
  undefined8 *local_res20;
  
  if ((ulonglong)param_2[1] < 0x20) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                           ,0xb0);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Keymaster keyblob is too small");
    if (local_res20 != (undefined8 *)0x0) {
      pQVar5 = (QTextStream *)(**(code **)*local_res20)(local_res20,1);
    }
    return (ulonglong)pQVar5 & 0xffffffffffffff00;
  }
  QByteArray::fromRawData((char *)local_res18,(int)*param_2);
  QByteArray::fromRawData((char *)&local_res10,(int)*param_2 + (int)param_2[1] + -0x20);
  this = (QByteArray *)QCryptographicHash::hash((QByteArray *)&local_res20,(Algorithm)local_res18);
  iVar2 = *(int *)(*(longlong *)this + 4);
  if (iVar2 == *(int *)(local_res10 + 4)) {
    _Buf2 = QByteArray::constData((QByteArray *)&local_res10);
    _Buf1 = QByteArray::constData(this);
    iVar2 = memcmp(_Buf1,_Buf2,(longlong)iVar2);
    if (iVar2 == 0) {
      bVar1 = false;
      goto LAB_14048d846;
    }
  }
  bVar1 = true;
LAB_14048d846:
  QByteArray::~QByteArray((QByteArray *)&local_res20);
  if (bVar1) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptMdfppKeymaster.cpp"
                           ,0xb8);
    QTextStream::operator<<((QTextStream *)*puVar4,"Invalid keymaster keyblob hash");
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    uVar7 = 0;
  }
  else {
    uVar7 = param_2[1];
    uVar6 = uVar7 - 0x20;
    if (uVar7 < uVar7 - 0x20) {
      uVar6 = uVar7;
    }
    *param_2 = *param_2;
    param_2[1] = uVar6;
    uVar7 = 1;
  }
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  QByteArray::~QByteArray(local_res18);
  return uVar7;
}

/* [VA: 0x14048d900 | MOBILeditForensic.exe.c:759652] */
void FUN_14048d900(QByteArray *param_1,QByteArray *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 8) {
    QByteArray::~QByteArray(param_1);
  }
  return;
}

/* [VA: 0x14048d940 | MOBILeditForensic.exe.c:759663] */
QByteArray * FUN_14048d940(longlong *param_1,QByteArray *param_2,QByteArray *param_3)

{
  ulonglong uVar1;
  QByteArray *this;
  longlong lVar2;
  void *pvVar3;
  code *pcVar4;
  QByteArray *pQVar5;
  longlong lVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  void *pvVar9;
  QByteArray *pQVar10;
  QByteArray *pQVar11;
  QByteArray *pQVar12;
  
  lVar2 = *param_1;
  lVar6 = param_1[1] - lVar2 >> 3;
  if (lVar6 == 0x1fffffffffffffff) {
    FUN_14048dc00();
    pcVar4 = (code *)swi(3);
    pQVar12 = (QByteArray *)(*pcVar4)();
    return pQVar12;
  }
  uVar1 = lVar6 + 1;
  uVar7 = param_1[2] - lVar2 >> 3;
  if (0x1fffffffffffffff - (uVar7 >> 1) < uVar7) {
LAB_14048db5f:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar7 = (uVar7 >> 1) + uVar7;
  uVar8 = uVar1;
  if (uVar1 <= uVar7) {
    uVar8 = uVar7;
  }
  if (0x1fffffffffffffff < uVar8) goto LAB_14048db5f;
  uVar8 = uVar8 * 8;
  if (uVar8 == 0) {
    pQVar12 = (QByteArray *)0x0;
  }
  else if (uVar8 < 0x1000) {
    pQVar12 = (QByteArray *)FUN_140e361a4(uVar8);
  }
  else {
    if (uVar8 + 0x27 <= uVar8) goto LAB_14048db5f;
    lVar6 = FUN_140e361a4(uVar8 + 0x27);
    if (lVar6 == 0) goto LAB_14048db58;
    pQVar12 = (QByteArray *)(lVar6 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)(pQVar12 + -8) = lVar6;
  }
  this = pQVar12 + ((longlong)param_2 - lVar2 >> 3) * 8;
  QByteArray::QByteArray(this,param_3);
  pQVar11 = (QByteArray *)param_1[1];
  pQVar10 = (QByteArray *)*param_1;
  pQVar5 = pQVar12;
  if (param_2 == pQVar11) {
    for (; pQVar10 != pQVar11; pQVar10 = pQVar10 + 8) {
      QByteArray::QByteArray(pQVar5,pQVar10);
      pQVar5 = pQVar5 + 8;
    }
  }
  else {
    for (; pQVar10 != param_2; pQVar10 = pQVar10 + 8) {
      QByteArray::QByteArray(pQVar5,pQVar10);
      pQVar5 = pQVar5 + 8;
    }
    pQVar11 = (QByteArray *)param_1[1];
    if (param_2 != pQVar11) {
      lVar2 = 8 - (longlong)param_2;
      do {
        QByteArray::QByteArray(param_2 + (longlong)(this + lVar2),param_2);
        param_2 = param_2 + 8;
      } while (param_2 != pQVar11);
    }
  }
  pQVar11 = (QByteArray *)*param_1;
  if (pQVar11 != (QByteArray *)0x0) {
    pQVar10 = (QByteArray *)param_1[1];
    for (; pQVar11 != pQVar10; pQVar11 = pQVar11 + 8) {
      QByteArray::~QByteArray(pQVar11);
    }
    pvVar3 = (void *)*param_1;
    pvVar9 = pvVar3;
    if ((0xfff < (param_1[2] - (longlong)pvVar3 & 0xfffffffffffffff8U)) &&
       (pvVar9 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar9)))) {
LAB_14048db58:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar9);
  }
  *param_1 = (longlong)pQVar12;
  param_1[1] = (longlong)(pQVar12 + uVar1 * 8);
  param_1[2] = (longlong)(pQVar12 + uVar8);
  return this;
}

/* [VA: 0x14048db70 | MOBILeditForensic.exe.c:759765] */
void FUN_14048db70(longlong *param_1)

{
  QByteArray *pQVar1;
  void *pvVar2;
  void *pvVar3;
  QByteArray *this;
  
  this = (QByteArray *)*param_1;
  if (this != (QByteArray *)0x0) {
    pQVar1 = (QByteArray *)param_1[1];
    for (; this != pQVar1; this = this + 8) {
      QByteArray::~QByteArray(this);
    }
    pvVar2 = (void *)*param_1;
    pvVar3 = pvVar2;
    if ((0xfff < (param_1[2] - (longlong)pvVar2 & 0xfffffffffffffff8U)) &&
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

/* [VA: 0x14048dc00 | MOBILeditForensic.exe.c:759797] */
void FUN_14048dc00(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [FID Helper | MOBILeditForensic.exe.c:759806] */
// Library Function - Multiple Matches With Same Base Name
//  public: void __cdecl std::_Parallelism_allocator<unsigned __int64>::deallocate(unsigned __int64
// * __ptr64 const,unsigned __int64) __ptr64
//  public: void __cdecl std::allocator<struct CHN * __ptr64>::deallocate(struct CHN * __ptr64 *
// __ptr64 const,unsigned __int64) __ptr64
//  public: void __cdecl std::allocator<struct `void __cdecl
// phmap::container_internal::Deallocate<8,class std::allocator<struct std::pair<unsigned long const
// ,struct TPI1::PRECEX * __ptr64> > >(class std::allocator<struct std::pair<unsigned long const
// ,struct TPI1::PRECEX * __ptr64> > * __ptr64,void * __ptr64,unsigned
// __int64)'::`2'::M>::deallocate(struct `void __cdecl phmap::container_internal::Deallocate<8,class
// std::allocator<struct std::pair<unsigned long const ,struct TPI1::PRECEX * __ptr64> > >(class
// std::allocator<struct std::pair<unsigned long const ,struct TPI1::PRECEX * __ptr64> > *
// __ptr64,void * __ptr64,unsigned __int64)'::`2'::M * __ptr64 const,unsigned __int64) __ptr64
//  public: void __cdecl std::allocator<struct `void __cdecl
// phmap::container_internal::Deallocate<8,class std::allocator<struct std::pair<unsigned long const
// ,struct TYPTYPE * __ptr64> > >(class std::allocator<struct std::pair<unsigned long const ,struct
// TYPTYPE * __ptr64> > * __ptr64,void * __ptr64,unsigned __int64)'::`2'::M>::deallocate(struct
// `void __cdecl phmap::container_internal::Deallocate<8,class std::allocator<struct
// std::pair<unsigned long const ,struct TYPTYPE * __ptr64> > >(class std::allocator<struct
// std::pair<unsigned long const ,struct TYPTYPE * __ptr64> > * __ptr64,void * __ptr64,unsigned
// __int64)'::`2'::M * __ptr64 const,unsigned __int64) __ptr64
//   16 names - too many to list
// 
// Library: Visual Studio 2019 Release

void deallocate(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 8)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x14048dc70 | MOBILeditForensic.exe.c:759849] */
undefined8 *
FUN_14048dc70(longlong *param_1,undefined8 *param_2,longlong *param_3,undefined8 *param_4)

{
  byte bVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *this;
  void **ppvVar4;
  void *pvVar5;
  undefined8 *local_60;
  void *local_58;
  void *pvStack_50;
  void *local_48;
  undefined1 *puStack_40;
  void *local_38 [3];
  ulonglong local_20;
  
  FUN_14048f370(param_1,&local_58,param_3,param_4,(uint *)&DAT_141cf61c0);
  if (local_48 == (void *)0x0) {
    if ((ulonglong)param_3[1] < 4) {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_60,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                             ,0x72);
      QTextStream::operator<<((QTextStream *)*puVar3,"KemasterM keymaster_key_blob too small");
      if (local_60 != (undefined8 *)0x0) {
        (**(code **)*local_60)(local_60,1);
      }
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
      if (puStack_40 < &DAT_00000010) {
        return param_2;
      }
      pvVar5 = local_58;
      if (((undefined1 *)0xfff < puStack_40 + 1) &&
         (pvVar5 = *(void **)((longlong)local_58 + -8),
         0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar5);
      return param_2;
    }
    bVar1 = *(byte *)(*param_3 + 1);
    if (bVar1 == 1) {
      ppvVar4 = (void **)FUN_14048f370(param_1,local_38,param_3,param_4,(uint *)&DAT_141cf61d0);
      if (&local_58 != ppvVar4) {
        if ((undefined1 *)0xf < puStack_40) {
          pvVar5 = local_58;
          if (((undefined1 *)0xfff < puStack_40 + 1) &&
             (pvVar5 = *(void **)((longlong)local_58 + -8),
             0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar5)))) goto LAB_14048df62;
          thunk_FUN_140e3676c(pvVar5);
        }
        local_58 = *ppvVar4;
        pvStack_50 = ppvVar4[1];
        local_48 = ppvVar4[2];
        puStack_40 = ppvVar4[3];
        ppvVar4[2] = (void *)0x0;
        ppvVar4[3] = (void *)0xf;
        *(undefined1 *)ppvVar4 = 0;
      }
      if (local_20 < 0x10) goto LAB_14048df6e;
      pvVar5 = local_38[0];
      if ((0xfff < local_20 + 1) &&
         (pvVar5 = *(void **)((longlong)local_38[0] + -8),
         0x1f < (ulonglong)((longlong)local_38[0] + (-8 - (longlong)pvVar5)))) {
LAB_14048df62:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
    else {
      if (bVar1 != 2) {
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_60,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                               ,0x7f);
        this = QTextStream::operator<<
                         ((QTextStream *)*puVar3,
                          "Unhandled Trustonic keymaster keymaster_key_blob wrapping version ");
        QTextStream::operator<<(this,(ulonglong)bVar1);
        if (local_60 != (undefined8 *)0x0) {
          (**(code **)*local_60)(local_60,1);
        }
        goto LAB_14048df6e;
      }
      ppvVar4 = (void **)FUN_14048f370(param_1,local_38,param_3,param_4,(uint *)&DAT_141cf61e0);
      if (&local_58 != ppvVar4) {
        if ((undefined1 *)0xf < puStack_40) {
          pvVar5 = local_58;
          if (((undefined1 *)0xfff < puStack_40 + 1) &&
             (pvVar5 = *(void **)((longlong)local_58 + -8),
             0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar5)))) goto LAB_14048deaa;
          thunk_FUN_140e3676c(pvVar5);
        }
        local_58 = *ppvVar4;
        pvStack_50 = ppvVar4[1];
        local_48 = ppvVar4[2];
        puStack_40 = ppvVar4[3];
        ppvVar4[2] = (void *)0x0;
        ppvVar4[3] = (void *)0xf;
        *(undefined1 *)ppvVar4 = 0;
      }
      if (local_20 < 0x10) goto LAB_14048df6e;
      pvVar5 = local_38[0];
      if ((0xfff < local_20 + 1) &&
         (pvVar5 = *(void **)((longlong)local_38[0] + -8),
         0x1f < (ulonglong)
                ((longlong)local_38[0] + (-8 - (longlong)*(void **)((longlong)local_38[0] + -8)))))
      {
LAB_14048deaa:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
    thunk_FUN_140e3676c(pvVar5);
  }
LAB_14048df6e:
  *param_2 = local_58;
  param_2[1] = pvStack_50;
  param_2[2] = local_48;
  param_2[3] = puStack_40;
  return param_2;
}

/* [VA: 0x14048dfb0 | MOBILeditForensic.exe.c:759981] */
longlong * FUN_14048dfb0(longlong *param_1,longlong *param_2)

{
  ulonglong uVar1;
  undefined1 *puVar2;
  code *pcVar3;
  Algorithm AVar4;
  QByteArray *pQVar5;
  QByteArray *pQVar6;
  undefined8 uVar7;
  undefined1 *puVar8;
  undefined8 ***pppuVar9;
  int *piVar10;
  ulonglong uVar11;
  undefined8 ****ppppuVar12;
  uint uVar13;
  uint uVar14;
  QByteArray local_res8 [8];
  longlong *local_res10;
  undefined8 ***local_res18;
  QByteArray local_res20 [8];
  undefined4 uVar15;
  QByteArray local_b0 [8];
  QByteArray local_a8 [8];
  undefined8 ***local_a0;
  undefined8 uStack_98;
  ulonglong local_90;
  ulonglong uStack_88;
  int local_80 [2];
  undefined8 ***local_78 [2];
  size_t local_68;
  ulonglong local_60;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  uVar14 = 1;
  uVar15 = 1;
  piVar10 = (int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
                   0x74);
  local_res10 = param_2;
  if ((*piVar10 < DAT_143666018) && (FUN_140e3681c(&DAT_143666018), DAT_143666018 == -1)) {
    QByteArray::QByteArray((QByteArray *)&DAT_143666010,0x20,'\f');
    atexit(FUN_1418c51e0);
    _Init_thread_footer(&DAT_143666018);
  }
  if ((*piVar10 < DAT_143666028) && (FUN_140e3681c(&DAT_143666028), DAT_143666028 == -1)) {
    pQVar6 = (QByteArray *)
             QByteArray::QByteArray
                       ((QByteArray *)&local_res18,"Trustonic Keymaster wrapping key",-1);
    pQVar6 = (QByteArray *)QByteArray::QByteArray(local_res8,pQVar6);
    pQVar6 = QByteArray::append(pQVar6,'\0');
    QByteArray::QByteArray((QByteArray *)&DAT_143666020,pQVar6);
    uVar14 = 0x11;
    uVar15 = 0x11;
    QByteArray::~QByteArray(local_res8);
    QByteArray::~QByteArray((QByteArray *)&local_res18);
    atexit(FUN_1418c51f0);
    _Init_thread_footer(&DAT_143666028);
  }
  pQVar5 = (QByteArray *)
           (**(code **)(*param_1 + 0x20))(param_1,local_res8,&DAT_143666010,0x10,uVar15);
  pQVar6 = (QByteArray *)param_2[1];
  if (pQVar6 == (QByteArray *)param_2[2]) {
    FUN_14048d940(param_2,pQVar6,pQVar5);
  }
  else {
    QByteArray::QByteArray(pQVar6,pQVar5);
    param_2[1] = param_2[1] + 8;
  }
  QByteArray::~QByteArray(local_res8);
  pcVar3 = *(code **)(*param_1 + 0x20);
  pQVar6 = (QByteArray *)
           QByteArray::QByteArray((QByteArray *)&local_res18,(QByteArray *)&DAT_143666020);
  pQVar6 = QByteArray::append(pQVar6,(QByteArray *)&DAT_143666010);
  QByteArray::QByteArray(local_res8,pQVar6);
  uVar13 = uVar14 | 2;
  QByteArray::~QByteArray((QByteArray *)&local_res18);
  uVar7 = QCryptographicHash::hash(local_b0,(Algorithm)local_res8);
  pQVar5 = (QByteArray *)(*pcVar3)(param_1,local_res20,uVar7,0x10,uVar13);
  pQVar6 = (QByteArray *)param_2[1];
  if (pQVar6 == (QByteArray *)param_2[2]) {
    FUN_14048d940(param_2,pQVar6,pQVar5);
  }
  else {
    QByteArray::QByteArray(pQVar6,pQVar5);
    param_2[1] = param_2[1] + 8;
  }
  QByteArray::~QByteArray(local_res20);
  QByteArray::~QByteArray(local_b0);
  QByteArray::~QByteArray(local_res8);
  (**(code **)(*param_1 + 0x28))(param_1,local_80);
  if (local_80[0] != 0) goto LAB_14048e3c5;
  if (local_68 == 0x7fffffffffffffff) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  local_res18 = local_78;
  if (0xf < local_60) {
    local_res18 = local_78[0];
  }
  local_a0 = (undefined8 ****)0x0;
  uStack_98 = 0;
  local_90 = 0;
  uStack_88 = 0;
  uVar1 = local_68 + 1;
  uVar11 = 0xf;
  ppppuVar12 = &local_a0;
  if (0xf < uVar1) {
    uVar11 = uVar1 | 0xf;
    if (uVar11 < 0x8000000000000000) {
      if (uVar11 < 0x16) {
        uVar11 = 0x16;
      }
      puVar2 = (undefined1 *)(uVar11 + 1);
      if (puVar2 == (undefined1 *)0x0) {
        ppppuVar12 = (undefined8 ****)0x0;
        local_a0 = ppppuVar12;
      }
      else {
        if ((undefined1 *)0xfff < puVar2) {
          puVar8 = (undefined1 *)(uVar11 + 0x28);
          if (puVar8 <= puVar2) {
                    // WARNING: Subroutine does not return
            FUN_1400eab20();
          }
          goto LAB_14048e1af;
        }
        ppppuVar12 = (undefined8 ****)FUN_140e361a4((size_t)puVar2);
        local_a0 = ppppuVar12;
      }
    }
    else {
      uVar11 = 0x7fffffffffffffff;
      puVar8 = &DAT_8000000000000027;
LAB_14048e1af:
      pppuVar9 = (undefined8 ***)FUN_140e361a4((size_t)puVar8);
      if (pppuVar9 == (undefined8 ***)0x0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      ppppuVar12 = (undefined8 ****)((longlong)pppuVar9 + 0x27U & 0xffffffffffffffe0);
      ppppuVar12[-1] = pppuVar9;
      local_a0 = ppppuVar12;
    }
  }
  local_90 = uVar1;
  uStack_88 = uVar11;
  memcpy(ppppuVar12,local_res18,local_68);
  *(undefined1 *)((longlong)ppppuVar12 + local_68) = 1;
  *(undefined1 *)((longlong)ppppuVar12 + uVar1) = 0;
  uVar13 = uVar14 | 6;
  AVar4 = QByteArray::fromStdString((basic_string<> *)local_res20);
  QCryptographicHash::hash(local_res8,AVar4);
  QByteArray::~QByteArray(local_res20);
  if (0xf < uStack_88) {
    ppppuVar12 = (undefined8 ****)local_a0;
    if ((0xfff < uStack_88 + 1) &&
       (ppppuVar12 = (undefined8 ****)local_a0[-1],
       0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)ppppuVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar12);
  }
  local_90 = 0;
  uStack_88 = 0xf;
  local_a0 = (undefined8 ***)((ulonglong)local_a0 & 0xffffffffffffff00);
  pQVar5 = (QByteArray *)(**(code **)(*param_1 + 0x20))(param_1,&local_res18,local_res8,0x10,uVar13)
  ;
  pQVar6 = (QByteArray *)param_2[1];
  if (pQVar6 == (QByteArray *)param_2[2]) {
    FUN_14048d940(param_2,pQVar6,pQVar5);
  }
  else {
    QByteArray::QByteArray(pQVar6,pQVar5);
    param_2[1] = param_2[1] + 8;
  }
  QByteArray::~QByteArray((QByteArray *)&local_res18);
  pcVar3 = *(code **)(*param_1 + 0x20);
  pQVar6 = (QByteArray *)QByteArray::QByteArray(local_res20,(QByteArray *)&DAT_143666020);
  pQVar6 = QByteArray::append(pQVar6,local_res8);
  QByteArray::QByteArray((QByteArray *)&local_res18,pQVar6);
  uVar14 = uVar14 | 0xe;
  QByteArray::~QByteArray(local_res20);
  uVar7 = QCryptographicHash::hash(local_a8,(Algorithm)&local_res18);
  pQVar5 = (QByteArray *)(*pcVar3)(param_1,local_b0,uVar7,0x10,uVar14);
  pQVar6 = (QByteArray *)param_2[1];
  if (pQVar6 == (QByteArray *)param_2[2]) {
    FUN_14048d940(param_2,pQVar6,pQVar5);
  }
  else {
    QByteArray::QByteArray(pQVar6,pQVar5);
    param_2[1] = param_2[1] + 8;
  }
  QByteArray::~QByteArray(local_b0);
  QByteArray::~QByteArray(local_a8);
  QByteArray::~QByteArray((QByteArray *)&local_res18);
  QByteArray::~QByteArray(local_res8);
LAB_14048e3c5:
  if (0xf < local_60) {
    ppppuVar12 = (undefined8 ****)local_78[0];
    if ((0xfff < local_60 + 1) &&
       (ppppuVar12 = (undefined8 ****)local_78[0][-1],
       0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)ppppuVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar12);
  }
  return param_2;
}

/* [VA: 0x14048e510 | MOBILeditForensic.exe.c:760196] */
undefined8
FUN_14048e510(undefined8 param_1,undefined8 param_2,QByteArray *param_3,undefined8 *param_4,
             undefined8 *param_5)

{
  uint uVar1;
  undefined8 *puVar2;
  QByteArray *pQVar3;
  uint local_res10;
  undefined4 uStackX_14;
  QByteArray local_res20 [8];
  QByteArray local_20 [8];
  QByteArray local_18 [16];
  
  puVar2 = param_5;
  uVar1 = *(uint *)(param_4 + 1);
  _local_res10 = CONCAT44((int)((ulonglong)param_2 >> 0x20),
                          uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8 |
                          uVar1 << 0x18);
  uVar1 = *(uint *)(param_5 + 1);
  param_5._0_4_ = uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8 | uVar1 << 0x18;
  QByteArray::QByteArray(local_res20,param_3);
  QByteArray::append(local_res20,(char *)&local_res10,4);
  QByteArray::append(local_res20,(char *)*param_4,*(int *)(param_4 + 1));
  QByteArray::append(local_res20,(char *)&param_5,4);
  QByteArray::append(local_res20,(char *)*puVar2,*(int *)(puVar2 + 1));
  pQVar3 = (QByteArray *)QCryptographicHash::hash(local_18,(Algorithm)local_res20);
  pQVar3 = (QByteArray *)QByteArray::left(pQVar3,(int)local_20);
  QByteArray::toStdString(pQVar3);
  QByteArray::~QByteArray(local_20);
  QByteArray::~QByteArray(local_18);
  QByteArray::~QByteArray(local_res20);
  return param_2;
}

/* [VA: 0x14048e610 | MOBILeditForensic.exe.c:760233] */
undefined8 FUN_14048e610(longlong *param_1,longlong *param_2,longlong *param_3,longlong *param_4)

{
  uint uVar1;
  void *pvVar2;
  undefined8 ****ppppuVar3;
  longlong lVar4;
  undefined8 *puVar5;
  void *pvVar6;
  uint *puVar7;
  ulonglong uVar8;
  undefined8 uVar9;
  undefined8 ***local_78;
  undefined8 **local_70;
  uint *local_68;
  ulonglong uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  undefined8 ***local_48 [2];
  undefined8 **local_38;
  ulonglong local_30;
  undefined1 local_28;
  undefined7 uStack_27;
  undefined8 local_18;
  ulonglong uStack_10;
  
  ppppuVar3 = (undefined8 ****)
              FUN_14047ed10(param_3,(undefined8 *)&local_28,0x90000259,&PTR_143021428);
  local_78 = ppppuVar3;
  if ((undefined8 ***)0xf < ppppuVar3[3]) {
    local_78 = *ppppuVar3;
  }
  local_70 = ppppuVar3[2];
  FUN_14048dc70(param_1,local_48,param_2,&local_78);
  if (0xf < uStack_10) {
    pvVar2 = (void *)CONCAT71(uStack_27,local_28);
    pvVar6 = pvVar2;
    if ((0xfff < uStack_10 + 1) &&
       (pvVar6 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar6);
  }
  local_18 = 0;
  uStack_10 = 0xf;
  local_28 = 0;
  if ((undefined8 ***)local_38 == (undefined8 ***)0x0) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_78,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                           ,0x23);
    QTextStream::operator<<
              ((QTextStream *)*puVar5,"Trustonic keymaster failed decrypting keymaster_key_blob");
  }
  else {
    local_78 = local_48;
    if (0xf < local_30) {
      local_78 = local_48[0];
    }
    local_70 = local_38;
    FUN_14048e8b0(param_1,(longlong *)&local_68,&local_78,0x20);
    if (3 < uStack_60) {
      uVar1 = *local_68;
      uVar8 = 0xffffffffffffffff;
      if (uStack_60 - 4 != 0xffffffffffffffff) {
        uVar8 = uStack_60 - 4;
      }
      puVar7 = local_68 + 1;
      if ((uVar8 * 8 - (ulonglong)uVar1 == 0) && (uVar1 != 0)) {
        if (uVar8 < uVar1 >> 3) {
                    // WARNING: Subroutine does not return
          FUN_1404571c0();
        }
        local_68 = (uint *)0x0;
        uStack_60 = 0;
        local_58 = 0;
        uStack_50 = 0;
        FUN_1400ff800(&local_68,puVar7,(ulonglong)(uVar1 >> 3));
        FUN_14030e920(param_4,(longlong *)&local_68);
        if (0xf < uStack_50) {
          puVar7 = local_68;
          if ((0xfff < uStack_50 + 1) &&
             (puVar7 = *(uint **)(local_68 + -2),
             0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)puVar7)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(puVar7);
        }
        uVar9 = 1;
        goto LAB_14048e84e;
      }
    }
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_78,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                           ,0x2b);
    QTextStream::operator<<
              ((QTextStream *)*puVar5,
               "Trustonic keymaster failed extracting AES key from keymaster_key_blob");
  }
  if ((undefined8 ****)local_78 != (undefined8 ****)0x0) {
    (*(code *)**local_78)(local_78,1);
  }
  uVar9 = 0;
LAB_14048e84e:
  if (0xf < local_30) {
    ppppuVar3 = (undefined8 ****)local_48[0];
    if ((0xfff < local_30 + 1) &&
       (ppppuVar3 = (undefined8 ****)local_48[0][-1],
       0x1f < (ulonglong)((longlong)local_48[0] + (-8 - (longlong)ppppuVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar3);
  }
  return uVar9;
}

/* [VA: 0x14048e8b0 | MOBILeditForensic.exe.c:760356] */
longlong * FUN_14048e8b0(undefined8 param_1,longlong *param_2,undefined8 *param_3,uint param_4)

{
  uint *puVar1;
  uint uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  QTextStream *pQVar7;
  ulonglong uVar8;
  undefined8 *local_res18 [2];
  
  if ((ulonglong)param_3[1] < 4) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                           ,0xb1);
    QTextStream::operator<<((QTextStream *)*puVar4,"Trustonic keymaster key blob too small");
  }
  else {
    uVar5 = param_3[1] - 4;
    uVar8 = 0xffffffffffffffff;
    if (uVar5 != 0xffffffffffffffff) {
      uVar8 = uVar5;
    }
    uVar5 = (ulonglong)*(uint *)*param_3;
    if (uVar8 < uVar5) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                             ,0xb7);
      QTextStream::operator<<
                ((QTextStream *)*puVar4,"Trustonic keymaster key blob key params too large");
    }
    else {
      uVar6 = 0xffffffffffffffff;
      if (uVar8 - uVar5 != 0xffffffffffffffff) {
        uVar6 = uVar8 - uVar5;
      }
      puVar1 = (uint *)((longlong)*param_3 + uVar5 + 4);
      if (uVar6 < 8) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                               ,0xbd);
        QTextStream::operator<<
                  ((QTextStream *)*puVar4,"Trustonic keymaster key blob key data too small");
      }
      else {
        uVar2 = *puVar1;
        lVar3 = -1;
        if (uVar6 - 4 != -1) {
          lVar3 = uVar6 - 4;
        }
        if (param_4 == uVar2) {
          *param_2 = (longlong)(puVar1 + 1);
          param_2[1] = lVar3;
          return param_2;
        }
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                               ,0xc4);
        pQVar7 = QTextStream::operator<<
                           ((QTextStream *)*puVar4,
                            "Trustonic keymaster key blob km algorithm mismatch, expected ");
        pQVar7 = QTextStream::operator<<(pQVar7,param_4);
        pQVar7 = QTextStream::operator<<(pQVar7," but blob has ");
        QTextStream::operator<<(pQVar7,uVar2);
      }
    }
  }
  if (local_res18[0] != (undefined8 *)0x0) {
    (**(code **)*local_res18[0])(local_res18[0],1);
  }
  *param_2 = 0;
  param_2[1] = 0;
  return param_2;
}

/* [VA: 0x14048eaa0 | MOBILeditForensic.exe.c:760439] */
ulonglong FUN_14048eaa0(longlong *param_1,void *param_2,undefined4 *param_3,longlong *param_4,
                       longlong *param_5,longlong *param_6)

{
  QByteArray *pQVar1;
  longlong *plVar2;
  undefined8 extraout_RAX;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  ulonglong uVar6;
  QByteArray *this;
  undefined4 uVar7;
  QByteArray local_58 [8];
  QByteArray local_50 [8];
  undefined8 *local_48;
  undefined8 *local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  ulonglong uStack_28;
  
  uVar7 = 0;
  uStack_38 = 0;
  local_40 = (undefined8 *)FUN_140e361a4(0x20);
  local_30 = 0x11;
  uStack_28 = 0x1f;
  *local_40 = 0;
  local_40[1] = 0;
  *(undefined2 *)(local_40 + 2) = 0;
  FUN_14030e920(param_5,(longlong *)&local_40);
  if (0xf < uStack_28) {
    puVar4 = local_40;
    if ((0xfff < uStack_28 + 1) &&
       (puVar4 = (undefined8 *)local_40[-1],
       0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)puVar4)))) goto LAB_14048ebc6;
    thunk_FUN_140e3676c(puVar4);
  }
  plVar2 = param_5;
  if (0xf < (ulonglong)param_5[3]) {
    plVar2 = (longlong *)*param_5;
  }
  memcpy(plVar2,param_2,param_5[2]);
  if (*(longlong *)((longlong)param_2 + 0x11) != 0) {
    local_30 = 8;
    uStack_28 = 0xf;
    local_40 = (undefined8 *)0x0;
    uStack_38 = 0;
    FUN_14030e920(param_6,(longlong *)&local_40);
    if (0xf < uStack_28) {
      puVar4 = local_40;
      if ((0xfff < uStack_28 + 1) &&
         (puVar4 = (undefined8 *)local_40[-1],
         0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)puVar4)))) {
LAB_14048ebc6:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(puVar4);
    }
    plVar2 = param_6;
    if (0xf < (ulonglong)param_6[3]) {
      plVar2 = (longlong *)*param_6;
    }
    memcpy(plVar2,(void *)((longlong)param_2 + 0x11),param_6[2]);
    uVar7 = 1;
  }
  *param_3 = uVar7;
  if (*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) + 0x74
              ) < DAT_143666038) {
    FUN_140e3681c(&DAT_143666038);
    if (DAT_143666038 == -1) {
      QByteArray::QByteArray(local_58,"0076023B040603080509000303020202090909090305",-1);
      pQVar1 = (QByteArray *)QByteArray::fromHex((QByteArray *)&local_48);
      this = (QByteArray *)QByteArray::QByteArray(local_50,"gatekeeper",-1);
      pQVar1 = QByteArray::append(this,pQVar1);
      QByteArray::QByteArray((QByteArray *)&DAT_143666030,pQVar1);
      QByteArray::~QByteArray(local_50);
      QByteArray::~QByteArray((QByteArray *)&local_48);
      QByteArray::~QByteArray(local_58);
      atexit(FUN_1418c51d0);
      _Init_thread_footer(&DAT_143666038);
    }
  }
  pQVar1 = (QByteArray *)(**(code **)(*param_1 + 0x18))(param_1,&local_48,&DAT_143666030,0x20);
  plVar2 = (longlong *)QByteArray::toStdString(pQVar1);
  FUN_14030e920(param_4,plVar2);
  if (0xf < uStack_28) {
    puVar4 = local_40;
    if ((0xfff < uStack_28 + 1) &&
       (puVar4 = (undefined8 *)local_40[-1],
       0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)puVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar4);
  }
  local_30 = 0;
  uStack_28 = 0xf;
  local_40 = (undefined8 *)((ulonglong)local_40 & 0xffffffffffffff00);
  QByteArray::~QByteArray((QByteArray *)&local_48);
  if (param_4[2] == 0) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_48,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                           ,0xef);
    pQVar5 = QTextStream::operator<<
                       ((QTextStream *)*puVar4,"Trustonic gatekeeper failed to derive key");
    if (local_48 != (undefined8 *)0x0) {
      pQVar5 = (QTextStream *)(**(code **)*local_48)(local_48,1);
    }
    uVar6 = (ulonglong)pQVar5 & 0xffffffffffffff00;
  }
  else {
    uVar6 = CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
  }
  return uVar6;
}

/* [VA: 0x14048ede0 | MOBILeditForensic.exe.c:760559] */
// WARNING: Removing unreachable block (ram,0x00014048f138)
// WARNING: Removing unreachable block (ram,0x00014048f121)
// WARNING: Removing unreachable block (ram,0x00014048f109)
// WARNING: Removing unreachable block (ram,0x00014048f116)
// WARNING: Removing unreachable block (ram,0x00014048f12d)
// WARNING: Removing unreachable block (ram,0x00014048f144)
// WARNING: Removing unreachable block (ram,0x00014048f1d7)
// WARNING: Removing unreachable block (ram,0x00014048f1ea)
// WARNING: Removing unreachable block (ram,0x00014048f1ff)
// WARNING: Removing unreachable block (ram,0x00014048f204)
// WARNING: Removing unreachable block (ram,0x00014048f20e)
// WARNING: Removing unreachable block (ram,0x00014048f221)
// WARNING: Removing unreachable block (ram,0x00014048f236)
// WARNING: Removing unreachable block (ram,0x00014048f23b)
// WARNING: Removing unreachable block (ram,0x00014048f245)
// WARNING: Removing unreachable block (ram,0x00014048f258)
// WARNING: Removing unreachable block (ram,0x00014048f26d)
// WARNING: Removing unreachable block (ram,0x00014048f274)
// WARNING: Removing unreachable block (ram,0x00014048f279)

undefined8 FUN_14048ede0(longlong *param_1,longlong *param_2,longlong *param_3)

{
  int *piVar1;
  int iVar2;
  uint *puVar3;
  ulonglong uVar4;
  longlong lVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  int ****ppppiVar8;
  undefined4 **ppuVar9;
  ulonglong uVar10;
  undefined8 *local_res20;
  int ***local_1c8;
  ulonglong uStack_1c0;
  int ***local_1b8;
  ulonglong uStack_1b0;
  undefined4 local_1a8 [2];
  undefined8 local_1a0;
  undefined8 local_198;
  undefined4 local_190 [2];
  undefined8 local_188;
  undefined8 local_180;
  undefined4 local_178 [2];
  undefined8 local_170;
  undefined8 uStack_168;
  int ***local_160 [2];
  ulonglong local_150;
  ulonglong local_148;
  int ***local_140;
  ulonglong uStack_138;
  undefined4 *local_128 [8];
  undefined4 *local_e8 [12];
  undefined4 local_88 [2];
  undefined8 local_80;
  undefined8 uStack_78;
  undefined4 local_70 [2];
  undefined8 local_68;
  undefined8 uStack_60;
  undefined4 local_58 [2];
  undefined8 local_50;
  undefined8 uStack_48;
  undefined4 local_40 [2];
  undefined8 local_38;
  undefined8 uStack_30;
  undefined4 local_28 [2];
  undefined8 local_20;
  undefined8 uStack_18;
  
  uVar10 = 0;
  local_1b8 = (int ***)0x0;
  uStack_1b0 = 0;
  FUN_14048dc70(param_1,local_160,param_2,&local_1b8);
  if (local_150 == 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                           ,0x38);
    QTextStream::operator<<
              ((QTextStream *)*puVar6,"Trustonic keymaster failed decrypting keymaster_key_blob");
  }
  else {
    local_1c8 = (int ***)local_160;
    if (0xf < local_148) {
      local_1c8 = local_160[0];
    }
    uStack_1c0 = local_150;
    FUN_14048e8b0(param_1,(longlong *)&local_1b8,&local_1c8,1);
    local_178[0] = 0;
    local_170 = 0;
    uStack_168 = 0;
    local_1a8[0] = 0;
    local_1a0 = 0;
    local_198 = 0;
    local_190[0] = 0;
    local_188 = 0;
    local_180 = 0;
    local_88[0] = 0;
    local_80 = 0;
    uStack_78 = 0;
    local_70[0] = 0;
    local_68 = 0;
    uStack_60 = 0;
    local_58[0] = 0;
    local_50 = 0;
    uStack_48 = 0;
    local_40[0] = 0;
    local_38 = 0;
    uStack_30 = 0;
    local_28[0] = 0;
    local_20 = 0;
    uStack_18 = 0;
    local_128[0] = local_178;
    local_128[1] = local_1a8;
    local_128[2] = local_190;
    local_128[3] = local_88;
    local_128[4] = local_70;
    local_128[5] = local_58;
    local_128[6] = local_40;
    local_128[7] = local_28;
    if (0x27 < uStack_1b0) {
      iVar2 = *(int *)local_1b8;
      uVar4 = uStack_138;
      if (uStack_1b0 < 4) {
LAB_14048f36a:
        uStack_138 = uVar4;
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      uVar7 = 0xffffffffffffffff;
      if (uStack_1b0 - 4 != 0xffffffffffffffff) {
        uVar7 = uStack_1b0 - 4;
      }
      if (uVar7 < 4) goto LAB_14048f36a;
      uStack_1c0 = 0xffffffffffffffff;
      if (uVar7 - 4 != 0xffffffffffffffff) {
        uStack_1c0 = uVar7 - 4;
      }
      local_1c8 = local_1b8 + 1;
      piVar1 = (int *)((longlong)local_1b8 + 4);
      local_1b8 = local_1c8;
      uStack_1b0 = uStack_1c0;
      if ((iVar2 == *piVar1) && (iVar2 != 0)) {
        ppuVar9 = local_128;
        do {
          iVar2 = *(int *)local_1b8;
          local_1c8 = local_1b8;
          uStack_1c0 = uStack_1b0;
          if (uStack_1b0 < 4) goto LAB_14048f36a;
          uStack_1c0 = 0xffffffffffffffff;
          if (uStack_1b0 - 4 != 0xffffffffffffffff) {
            uStack_1c0 = uStack_1b0 - 4;
          }
          local_1c8 = (int ***)((longlong)local_1b8 + 4);
          **ppuVar9 = iVar2;
          uVar10 = (ulonglong)(uint)((int)uVar10 + iVar2);
          ppuVar9 = ppuVar9 + 1;
          local_1b8 = local_1c8;
          uStack_1b0 = uStack_1c0;
        } while (ppuVar9 != local_e8);
        if (uStack_1c0 < uVar10) {
          lVar5 = FUN_1400e1f80();
          puVar6 = FUN_140565240(lVar5,&local_res20,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                                 ,0x53);
          QTextStream::operator<<
                    ((QTextStream *)*puVar6,
                     "Size mismatch of RSA raw key data in Trustonic keymaster keymaster_key_blob");
        }
        else {
          ppuVar9 = local_128;
          local_1b8 = (int ***)(int ****)local_1c8;
          do {
            puVar3 = *ppuVar9;
            uStack_138 = (ulonglong)*puVar3;
            local_1c8 = local_1b8;
            uStack_1c0 = uStack_1b0;
            local_140 = local_1b8;
            uVar4 = uStack_1b0;
            if (uStack_1b0 < uStack_138) goto LAB_14048f36a;
            uStack_1c0 = 0xffffffffffffffff;
            if (uStack_1b0 - uStack_138 != 0xffffffffffffffff) {
              uStack_1c0 = uStack_1b0 - uStack_138;
            }
            local_1c8 = (int ***)((longlong)local_1b8 + uStack_138);
            *(int ****)(puVar3 + 2) = local_1b8;
            puVar3[4] = *puVar3;
            puVar3[5] = 0;
            ppuVar9 = ppuVar9 + 1;
            local_1b8 = (int ***)(int ****)local_1c8;
            uStack_1b0 = uStack_1c0;
          } while (ppuVar9 != local_e8);
          local_1b8 = local_1c8;
          lVar5 = FUN_1400e1f80();
          puVar6 = FUN_140565240(lVar5,&local_res20,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                                 ,0x5d);
          QTextStream::operator<<
                    ((QTextStream *)*puVar6,
                     "Some RSA private key components in Trustonic keymaster keymaster_key_blob have invalid size"
                    );
        }
        goto LAB_14048f2f8;
      }
    }
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                           ,0x48);
    QTextStream::operator<<
              ((QTextStream *)*puVar6,
               "Trustonic keymaster failed extracting RSA key metadata from keymaster_key_blob");
  }
LAB_14048f2f8:
  if (local_res20 != (undefined8 *)0x0) {
    (**(code **)*local_res20)(local_res20,1);
  }
  if (0xf < local_148) {
    ppppiVar8 = (int ****)local_160[0];
    if ((0xfff < local_148 + 1) &&
       (ppppiVar8 = (int ****)local_160[0][-1],
       0x1f < (ulonglong)((longlong)local_160[0] + (-8 - (longlong)ppppiVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppiVar8);
  }
  return 0;
}

/* [VA: 0x14048f370 | MOBILeditForensic.exe.c:760792] */
// WARNING: Type propagation algorithm not settling

undefined8 *
FUN_14048f370(longlong *param_1,undefined8 *param_2,longlong *param_3,undefined8 *param_4,
             uint *param_5)

{
  uint uVar1;
  uint uVar2;
  ulonglong uVar3;
  void *pvVar4;
  bool bVar5;
  bool bVar6;
  uint *puVar7;
  uint *puVar8;
  QByteArray *pQVar9;
  longlong lVar10;
  undefined8 *puVar11;
  QByteArray *pQVar12;
  longlong *plVar13;
  void *pvVar14;
  undefined8 *******pppppppuVar15;
  ulonglong uVar16;
  QByteArray *pQVar17;
  ulonglong uVar18;
  undefined4 local_res18 [2];
  QByteArray local_130 [8];
  undefined8 *******local_128;
  longlong lStack_120;
  longlong local_118;
  ulonglong uStack_110;
  QByteArray *local_108;
  QByteArray *local_100;
  longlong local_f8;
  undefined1 local_f0;
  undefined7 uStack_ef;
  undefined8 uStack_e8;
  longlong local_e0;
  ulonglong uStack_d8;
  QByteArray local_d0 [8];
  QByteArray local_c8 [8];
  undefined1 local_c0;
  undefined7 uStack_bf;
  undefined8 local_b0;
  ulonglong uStack_a8;
  longlong local_a0;
  ulonglong local_98;
  longlong local_90;
  ulonglong local_88;
  longlong local_80;
  ulonglong local_78;
  undefined8 *******local_70;
  longlong local_68;
  longlong local_60;
  longlong local_58;
  undefined1 local_50;
  undefined7 uStack_4f;
  undefined8 local_40;
  ulonglong local_38;
  
  puVar8 = param_5;
  bVar6 = false;
  bVar5 = false;
  local_88 = (ulonglong)param_5[2];
  uVar1 = param_5[1];
  uVar2 = *param_5;
  uVar16 = (ulonglong)uVar2;
  uVar18 = (ulonglong)(uVar2 + uVar1 + param_5[2]);
  uVar3 = param_3[1];
  if (uVar3 < uVar18) {
    lVar10 = FUN_1400e1f80();
    puVar11 = FUN_140565240(lVar10,&param_5,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustonicTrustlets.cpp"
                            ,0x8a);
    QTextStream::operator<<
              ((QTextStream *)*puVar11,"Trustonic keymaster keymaster_key_blob too small");
    if (param_5 != (uint *)0x0) {
      (*(code *)**(undefined8 **)param_5)(param_5,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    return param_2;
  }
  local_98 = uVar16;
  if (uVar3 < uVar16) {
    local_98 = uVar3;
  }
  local_a0 = *param_3;
  if (uVar3 >= uVar16) {
    local_78 = (ulonglong)uVar1;
    if (uVar3 - uVar16 < (ulonglong)uVar1) {
      local_78 = uVar3 - uVar16;
    }
    local_80 = uVar16 + local_a0;
    uVar16 = (ulonglong)(uVar2 + uVar1);
    if (uVar16 <= uVar3) {
      if (uVar3 - uVar16 < uVar3 - uVar18) {
        uVar18 = uVar16;
      }
      local_58 = uVar3 - uVar18;
      local_60 = local_a0 + uVar16;
      if (uVar3 - local_88 <= uVar3) {
        local_90 = (uVar3 - local_88) + local_a0;
        FUN_14048dfb0(param_1,(longlong *)&local_108);
        pQVar9 = local_100;
        pQVar17 = local_108;
        pQVar12 = local_100;
        puVar7 = param_5;
        while( true ) {
          param_5 = puVar7;
          if (pQVar17 == pQVar9) {
            pQVar17 = local_108;
            if (local_108 != (QByteArray *)0x0) {
              for (; pQVar17 != pQVar12; pQVar17 = pQVar17 + 8) {
                QByteArray::~QByteArray(pQVar17);
              }
              pQVar17 = local_108;
              if ((0xfff < (local_f8 - (longlong)local_108 & 0xfffffffffffffff8U)) &&
                 (pQVar17 = *(QByteArray **)(local_108 + -8),
                 (QByteArray *)0x1f < local_108 + (-8 - (longlong)pQVar17))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pQVar17);
            }
            *param_2 = 0;
            param_2[1] = 0;
            param_2[2] = 0;
            param_2[3] = 0xf;
            *(undefined1 *)param_2 = 0;
            return param_2;
          }
          param_5._4_4_ = (undefined4)((ulonglong)puVar7 >> 0x20);
          local_100 = pQVar12;
          if ((char)puVar8[3] == '\0') {
            plVar13 = (longlong *)QByteArray::toStdString(pQVar17);
            bVar5 = true;
          }
          else {
            uVar1 = *(uint *)(param_4 + 1);
            param_5._0_4_ =
                 uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8 | uVar1 << 0x18;
            local_res18[0] = 0;
            QByteArray::QByteArray(local_130,pQVar17);
            QByteArray::append(local_130,(char *)&param_5,4);
            QByteArray::append(local_130,(char *)*param_4,*(int *)(param_4 + 1));
            QByteArray::append(local_130,(char *)local_res18,4);
            QByteArray::append(local_130,(char *)0x0,0);
            pQVar12 = (QByteArray *)QCryptographicHash::hash(local_c8,(Algorithm)local_130);
            pQVar12 = (QByteArray *)QByteArray::left(pQVar12,(int)local_d0);
            QByteArray::toStdString(pQVar12);
            QByteArray::~QByteArray(local_d0);
            QByteArray::~QByteArray(local_c8);
            QByteArray::~QByteArray(local_130);
            plVar13 = (longlong *)&local_c0;
            bVar6 = true;
          }
          local_128 = (undefined8 *******)*plVar13;
          lStack_120 = plVar13[1];
          local_118 = plVar13[2];
          uStack_110 = plVar13[3];
          plVar13[2] = 0;
          plVar13[3] = 0xf;
          *(undefined1 *)plVar13 = 0;
          if (bVar5) {
            bVar5 = false;
            if (0xf < local_38) {
              pvVar4 = (void *)CONCAT71(uStack_4f,local_50);
              pvVar14 = pvVar4;
              if ((0xfff < local_38 + 1) &&
                 (pvVar14 = *(void **)((longlong)pvVar4 + -8),
                 0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar14);
            }
            local_40 = 0;
            local_38 = 0xf;
            local_50 = 0;
          }
          if (bVar6) {
            bVar6 = false;
            if (0xf < uStack_a8) {
              pvVar4 = (void *)CONCAT71(uStack_bf,local_c0);
              pvVar14 = pvVar4;
              if ((0xfff < uStack_a8 + 1) &&
                 (pvVar14 = *(void **)((longlong)pvVar4 + -8),
                 0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar14);
            }
            local_b0 = 0;
            uStack_a8 = 0xf;
            local_c0 = 0;
          }
          local_70 = &local_128;
          if (0xf < uStack_110) {
            local_70 = local_128;
          }
          local_68 = local_118;
          FUN_1403d8820((undefined8 *)&local_f0,0,&local_60,&local_70,&local_80,&local_90,&local_a0)
          ;
          if (local_e0 != 0) break;
          if (0xf < uStack_d8) {
            pvVar4 = (void *)CONCAT71(uStack_ef,local_f0);
            pvVar14 = pvVar4;
            if ((0xfff < uStack_d8 + 1) &&
               (pvVar14 = *(void **)((longlong)pvVar4 + -8),
               0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar14);
          }
          local_e0 = 0;
          uStack_d8 = 0xf;
          local_f0 = 0;
          if (0xf < uStack_110) {
            pppppppuVar15 = local_128;
            if ((0xfff < uStack_110 + 1) &&
               (pppppppuVar15 = (undefined8 *******)local_128[-1],
               0x1f < (ulonglong)((longlong)local_128 + (-8 - (longlong)pppppppuVar15)))) {
LAB_14048f89a:
              uStack_d8 = 0xf;
              local_e0 = 0;
              local_f0 = 0;
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pppppppuVar15);
          }
          pQVar17 = pQVar17 + 8;
          pQVar12 = local_100;
          puVar7 = param_5;
        }
        *param_2 = CONCAT71(uStack_ef,local_f0);
        param_2[1] = uStack_e8;
        param_2[2] = local_e0;
        param_2[3] = uStack_d8;
        local_e0 = 0;
        uStack_d8 = 0xf;
        local_f0 = 0;
        if (0xf < uStack_110) {
          pppppppuVar15 = local_128;
          if ((0xfff < uStack_110 + 1) &&
             (pppppppuVar15 = (undefined8 *******)local_128[-1],
             0x1f < (ulonglong)((longlong)local_128 + (-8 - (longlong)pppppppuVar15))))
          goto LAB_14048f89a;
          thunk_FUN_140e3676c(pppppppuVar15);
        }
        local_118 = 0;
        uStack_110 = 0xf;
        local_128 = (undefined8 *******)((ulonglong)local_128 & 0xffffffffffffff00);
        pQVar17 = local_108;
        if (local_108 == (QByteArray *)0x0) {
          return param_2;
        }
        for (; pQVar17 != local_100; pQVar17 = pQVar17 + 8) {
          QByteArray::~QByteArray(pQVar17);
        }
        pQVar17 = local_108;
        if ((0xfff < (local_f8 - (longlong)local_108 & 0xfffffffffffffff8U)) &&
           (pQVar17 = *(QByteArray **)(local_108 + -8),
           (QByteArray *)0x1f < local_108 + (-8 - (longlong)pQVar17))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pQVar17);
        return param_2;
      }
    }
  }
                    // WARNING: Subroutine does not return
  FUN_1404571c0();
}

/* [VA: 0x14048f950 | MOBILeditForensic.exe.c:761076] */
void FUN_14048f950(char *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  LPVOID pvVar2;
  longlong lVar3;
  int iVar4;
  undefined8 local_res10;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  pvVar2 = FUN_1404ed730(0xc08);
  lVar3 = -1;
  do {
    lVar1 = lVar3 + 0x406;
    lVar3 = lVar3 + 1;
  } while (*(char *)((longlong)pvVar2 + lVar1) != '\0');
  iVar4 = (int)lVar3 + 1;
  if (0 < iVar4) {
    *(undefined1 *)((longlong)pvVar2 + (longlong)iVar4 + 0x404) = 0x20;
    vsnprintf((char *)((longlong)pvVar2 + (longlong)iVar4 + 0x405),(longlong)(0x400 - iVar4),param_1
              ,(va_list)&local_res10);
  }
  return;
}

/* [VA: 0x14048f9c0 | MOBILeditForensic.exe.c:761107] */
void * FUN_14048f9c0(void)

{
  void *_Dst;
  uint uVar1;
  uint *puVar2;
  longlong lVar3;
  char *pcVar4;
  ulonglong uVar5;
  
  puVar2 = FUN_1404ed730(0xc08);
  uVar1 = *puVar2;
  _Dst = (void *)((longlong)puVar2 + 0x806);
  if (uVar1 == 0) {
    return (void *)0x0;
  }
  memset(_Dst,0,0x400);
  uVar5 = (ulonglong)uVar1;
  if ((uVar1 >> 0x18 & 1) == 0) {
    if ((uVar1 >> 0x19 & 1) == 0) {
      if ((uVar1 >> 0x1a & 1) == 0) {
        if ((uVar1 >> 0x1b & 1) == 0) {
          if ((uVar1 >> 0x1c & 1) == 0) {
            if ((uVar1 >> 0x1d & 1) == 0) {
              if ((uVar1 >> 0x1e & 1) == 0) {
                pcVar4 = "Unknown Error: %u";
              }
              else {
                uVar5 = (ulonglong)(uVar1 & 0xffffff);
                if ((uVar1 & 0xffffff) < 4) {
                  snprintf(_Dst,0x400,&DAT_141cf1d40,
                           (&PTR_s_Cannot_determine_pool_container_t_1434e8df8)[uVar1 & 0xffffff]);
                  goto LAB_14048fc1b;
                }
                pcVar4 = "pool error: %u";
              }
            }
            else {
              uVar5 = (ulonglong)(uVar1 & 0xffffff);
              if ((uVar1 & 0xffffff) < 4) {
                snprintf(_Dst,0x400,&DAT_141cf1d40,
                         (&PTR_s_Database_Error_1434e8dd8)[uVar1 & 0xffffff]);
                goto LAB_14048fc1b;
              }
              pcVar4 = "auto error: %u";
            }
          }
          else {
            uVar5 = (ulonglong)(uVar1 & 0xffffff);
            if ((uVar1 & 0xffffff) < 0xd) {
              snprintf(_Dst,0x400,&DAT_141cf1d40,
                       (&PTR_s_Cannot_determine_hash_database_t_1434e8d70)[uVar1 & 0xffffff]);
              goto LAB_14048fc1b;
            }
            pcVar4 = "hashtools error: %u";
          }
        }
        else {
          uVar5 = (ulonglong)(uVar1 & 0xffffff);
          if ((uVar1 & 0xffffff) < 0x16) {
            snprintf(_Dst,0x400,&DAT_141cf1d40,
                     (&PTR_s_Cannot_determine_file_system_typ_1434e8cc0)[uVar1 & 0xffffff]);
            goto LAB_14048fc1b;
          }
          pcVar4 = "fstools error: %u";
        }
      }
      else {
        uVar5 = (ulonglong)(uVar1 & 0xffffff);
        if ((uVar1 & 0xffffff) < 10) {
          snprintf(_Dst,0x400,&DAT_141cf1d40,
                   (&PTR_s_Cannot_determine_partition_type_1434e8c70)[uVar1 & 0xffffff]);
          goto LAB_14048fc1b;
        }
        pcVar4 = "mmtools error: %u";
      }
    }
    else {
      uVar5 = (ulonglong)(uVar1 & 0xffffff);
      if ((uVar1 & 0xffffff) < 0xe) {
        snprintf(_Dst,0x400,&DAT_141cf1d40,
                 (&PTR_s_Missing_image_file_names_1434e8c00)[uVar1 & 0xffffff]);
        goto LAB_14048fc1b;
      }
      pcVar4 = "imgtools error: %u";
    }
  }
  else {
    uVar5 = (ulonglong)(uVar1 & 0xffffff);
    if ((uVar1 & 0xffffff) < 2) {
      snprintf(_Dst,0x400,&DAT_141cf1d40,(&PTR_s_Insufficient_memory_1434e8b90)[uVar1 & 0xffffff]);
      goto LAB_14048fc1b;
    }
    pcVar4 = "auxtools error: %u";
  }
  snprintf(_Dst,0x400,pcVar4,uVar5);
LAB_14048fc1b:
  lVar3 = -1;
  do {
    lVar3 = lVar3 + 1;
  } while (*(char *)((longlong)_Dst + lVar3) != '\0');
  if ((char)puVar2[1] != '\0') {
    snprintf((longlong)_Dst + lVar3,0x400 - lVar3," (%s)",puVar2 + 1);
    lVar3 = -1;
    do {
      lVar3 = lVar3 + 1;
    } while (*(char *)((longlong)_Dst + lVar3) != '\0');
  }
  if (*(char *)((longlong)puVar2 + 0x405) != '\0') {
    snprintf((longlong)_Dst + lVar3,0x400 - lVar3," (%s)",(char *)((longlong)puVar2 + 0x405));
  }
  return _Dst;
}
