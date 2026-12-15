/*
 * File: 09_fscrypt_8variants_contexts.c
 * Subsystem: 8-Variant Linux fscrypt Inode & Filename Decryptors (v1, v2 HKDF-SHA512, Samsung REA-Restored, Huawei 30-Slot UFS & CTS)
 * Original Units: CryptContext.cpp (includes REA-restored FUN_140494340 body)
 * VA Ranges: 0x140492040..0x140494bd0
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x140492040 | MOBILeditForensic.exe.c:763020] */
void FUN_140492040(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x78)) {
    pvVar1 = *(void **)(param_1 + 0x60);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x78) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x70) = 0;
  *(undefined8 *)(param_1 + 0x78) = 0xf;
  *(undefined1 *)(param_1 + 0x60) = 0;
  FUN_140491fd0(param_1);
  return;
}

/* [VA: 0x1404920b0 | MOBILeditForensic.exe.c:763046] */
void * FUN_1404920b0(void *param_1,uint param_2)

{
  FUN_140491fd0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1404920f0 | MOBILeditForensic.exe.c:763058] */
void * FUN_1404920f0(void *param_1,uint param_2)

{
  FUN_140491fd0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140492130 | MOBILeditForensic.exe.c:763070] */
void * FUN_140492130(void *param_1,uint param_2)

{
  FUN_140491fd0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140492170 | MOBILeditForensic.exe.c:763082] */
void * FUN_140492170(void *param_1,uint param_2)

{
  FUN_140491fd0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1404921b0 | MOBILeditForensic.exe.c:763094] */
void * FUN_1404921b0(void *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)((longlong)param_1 + 200)) {
    pvVar1 = *(void **)((longlong)param_1 + 0xb0);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)((longlong)param_1 + 200) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)((longlong)param_1 + 0xc0) = 0;
  *(undefined8 *)((longlong)param_1 + 200) = 0xf;
  *(undefined1 *)((longlong)param_1 + 0xb0) = 0;
  FUN_140491fd0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140492250 | MOBILeditForensic.exe.c:763123] */
void * FUN_140492250(void *param_1,uint param_2)

{
  FUN_140491fd0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140492290 | MOBILeditForensic.exe.c:763135] */
void * FUN_140492290(void *param_1,uint param_2)

{
  FUN_140492040((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1404922d0 | MOBILeditForensic.exe.c:763147] */
void * FUN_1404922d0(void *param_1,uint param_2)

{
  FUN_140492040((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140492310 | MOBILeditForensic.exe.c:763159] */
void * FUN_140492310(void *param_1,uint param_2)

{
  FUN_140492040((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140492350 | MOBILeditForensic.exe.c:763171] */
void * FUN_140492350(void *param_1,uint param_2)

{
  FUN_140492040((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140492390 | MOBILeditForensic.exe.c:763183] */
void * FUN_140492390(void *param_1,uint param_2)

{
  FUN_140491fd0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1404923d0 | MOBILeditForensic.exe.c:763195] */
void * FUN_1404923d0(void *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)((longlong)param_1 + 0x88)) {
    pvVar1 = *(void **)((longlong)param_1 + 0x70);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)((longlong)param_1 + 0x88) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)((longlong)param_1 + 0x80) = 0;
  *(undefined8 *)((longlong)param_1 + 0x88) = 0xf;
  *(undefined1 *)((longlong)param_1 + 0x70) = 0;
  QByteArray::~QByteArray((QByteArray *)((longlong)param_1 + 0x68));
  FUN_140491fd0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140492470 | MOBILeditForensic.exe.c:763225] */
undefined8 *
FUN_140492470(undefined8 param_1,undefined8 *param_2,undefined8 param_3,undefined4 param_4)

{
  undefined8 *puVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x10);
  *param_2 = puVar1;
  param_2[2] = puVar1 + 2;
  *puVar1 = 0;
  puVar1[1] = 0;
  param_2[1] = puVar1 + 2;
  *(undefined4 *)*param_2 = param_4;
  return param_2;
}

/* [VA: 0x1404924d0 | MOBILeditForensic.exe.c:763246] */
longlong * FUN_1404924d0(longlong param_1,longlong *param_2,undefined8 param_3,undefined4 param_4)

{
  undefined8 *puVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x10);
  *param_2 = (longlong)puVar1;
  param_2[2] = (longlong)(puVar1 + 2);
  *puVar1 = 0;
  puVar1[1] = 0;
  param_2[1] = (longlong)(puVar1 + 2);
  *(undefined4 *)*param_2 = param_4;
  if (*(longlong *)(param_1 + 0xc0) != 0) {
    *(undefined4 *)(*param_2 + 4) = *(undefined4 *)(param_1 + 0xa8);
  }
  return param_2;
}

/* [VA: 0x140492550 | MOBILeditForensic.exe.c:763269] */
longlong * FUN_140492550(longlong param_1,longlong *param_2,undefined8 param_3,int param_4)

{
  int *piVar1;
  ulonglong *puVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  ulonglong local_res8;
  ulonglong local_70;
  ulonglong local_68;
  ulonglong local_50;
  ulonglong local_48;
  ulonglong local_40;
  ulonglong local_38;
  undefined8 local_30;
  undefined8 *local_28;
  undefined8 local_20;
  
  if ((*(byte *)(param_1 + 0x3b) & 0x10) == 0) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    puVar4 = (undefined8 *)FUN_140e361a4(0x10);
    *param_2 = (longlong)puVar4;
    param_2[2] = (longlong)(puVar4 + 2);
    *puVar4 = 0;
    puVar4[1] = 0;
    param_2[1] = (longlong)(puVar4 + 2);
    *(int *)*param_2 = param_4;
    if (*(longlong *)(param_1 + 0x70) != 0) {
      *(undefined4 *)(*param_2 + 4) = *(undefined4 *)(param_1 + 0x58);
    }
  }
  else {
    puVar4 = (undefined8 *)(param_1 + 0x60);
    if (0xf < *(ulonglong *)(param_1 + 0x78)) {
      puVar4 = (undefined8 *)*puVar4;
    }
    SHA256(puVar4,*(undefined8 *)(param_1 + 0x70),&local_70);
    piVar1 = (int *)FUN_140e361a4(0x10);
    local_20 = 0;
    piVar1[0] = 0;
    piVar1[1] = 0;
    piVar1[2] = 0;
    piVar1[3] = 0;
    local_res8 = (ulonglong)*(uint *)(param_1 + 0x58);
    local_30 = 0;
    local_50 = local_70 ^ 0x736f6d6570736575;
    local_48 = local_68 ^ 0x646f72616e646f6d;
    local_40 = local_70 ^ 0x6c7967656e657261;
    local_38 = local_68 ^ 0x7465646279746573;
    local_28 = &local_30;
    puVar2 = FUN_140494f50(&local_50,(undefined1 *)&local_res8,8);
    uVar3 = FUN_140494bd0(puVar2);
    *piVar1 = (int)uVar3 + param_4;
    *param_2 = (longlong)piVar1;
    param_2[1] = (longlong)(piVar1 + 4);
    param_2[2] = (longlong)(piVar1 + 4);
  }
  return param_2;
}

/* [VA: 0x1404926d0 | MOBILeditForensic.exe.c:763333] */
longlong * FUN_1404926d0(longlong param_1,longlong *param_2,undefined8 param_3,undefined4 param_4)

{
  undefined8 *puVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x10);
  *param_2 = (longlong)puVar1;
  param_2[2] = (longlong)(puVar1 + 2);
  *puVar1 = 0;
  puVar1[1] = 0;
  param_2[1] = (longlong)(puVar1 + 2);
  *(undefined4 *)*param_2 = param_4;
  if (*(longlong *)(param_1 + 0x70) != 0) {
    *(undefined4 *)(*param_2 + 4) = *(undefined4 *)(param_1 + 0x58);
  }
  return param_2;
}

/* [VA: 0x140492740 | MOBILeditForensic.exe.c:763356] */
undefined8 * FUN_140492740(longlong param_1,undefined8 *param_2,longlong param_3)

{
  undefined8 *puVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x10);
  *param_2 = puVar1;
  param_2[2] = puVar1 + 2;
  *puVar1 = 0;
  puVar1[1] = 0;
  param_2[1] = puVar1 + 2;
  *(int *)*param_2 = (int)((ulonglong)(*(longlong *)(param_1 + 0x80) + param_3) >> 9);
  return param_2;
}

/* [VA: 0x1404927b0 | MOBILeditForensic.exe.c:763376] */
longlong * FUN_1404927b0(longlong param_1,longlong *param_2,undefined8 param_3,undefined4 param_4)

{
  undefined8 *puVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x10);
  *param_2 = (longlong)puVar1;
  param_2[2] = (longlong)(puVar1 + 2);
  *puVar1 = 0;
  puVar1[1] = 0;
  param_2[1] = (longlong)(puVar1 + 2);
  *(undefined4 *)*param_2 = param_4;
  *(undefined4 *)(*param_2 + 4) = *(undefined4 *)(param_1 + 0x60);
  return param_2;
}

/* [VA: 0x140492820 | MOBILeditForensic.exe.c:763397] */
undefined8 * FUN_140492820(longlong param_1,undefined8 *param_2)

{
  FUN_140293c50(param_2,(undefined8 *)(param_1 + 8));
  return param_2;
}

/* [VA: 0x140492840 | MOBILeditForensic.exe.c:763406] */
undefined8 * FUN_140492840(longlong param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)(param_1 + 8);
  if (*(longlong *)(param_1 + 0xc0) != 0) {
    puVar1 = (undefined8 *)(param_1 + 0xb0);
  }
  FUN_140293c50(param_2,puVar1);
  return param_2;
}

/* [VA: 0x140492870 | MOBILeditForensic.exe.c:763421] */
undefined8 * FUN_140492870(longlong param_1,undefined8 *param_2)

{
  FUN_140293c50(param_2,(undefined8 *)(param_1 + 0x60));
  return param_2;
}

/* [VA: 0x140492890 | MOBILeditForensic.exe.c:763430] */
undefined8 * FUN_140492890(longlong param_1,undefined8 *param_2)

{
  FUN_140293c50(param_2,(undefined8 *)(param_1 + 0x70));
  return param_2;
}

/* [VA: 0x1404928b0 | MOBILeditForensic.exe.c:763439] */
undefined1 FUN_1404928b0(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x39);
}

/* [VA: 0x1404928c0 | MOBILeditForensic.exe.c:763447] */
undefined1 FUN_1404928c0(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x39);
}

/* [VA: 0x1404928d0 | MOBILeditForensic.exe.c:763455] */
undefined1 FUN_1404928d0(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x39);
}

/* [VA: 0x1404928e0 | MOBILeditForensic.exe.c:763463] */
char FUN_1404928e0(longlong param_1)

{
  char cVar1;
  
  cVar1 = *(char *)(param_1 + 0x39);
  if (*(char *)(param_1 + 0x39) == '\x01') {
    cVar1 = '\x7f';
  }
  return cVar1;
}

/* [VA: 0x1404928f0 | MOBILeditForensic.exe.c:763477] */
char FUN_1404928f0(longlong param_1)

{
  char cVar1;
  
  cVar1 = *(char *)(param_1 + 0x39);
  if (*(char *)(param_1 + 0x39) == '\x01') {
    cVar1 = '\x7f';
  }
  return cVar1;
}

/* [VA: 0x140492900 | MOBILeditForensic.exe.c:763491] */
longlong *
FUN_140492900(undefined8 *param_1,ushort param_2,longlong *param_3,undefined8 param_4,
             undefined4 param_5,undefined8 param_6,QByteArray *param_7,uint param_8,longlong param_9
             )

{
  int iVar1;
  longlong lVar2;
  code *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  char cVar7;
  byte bVar8;
  QArrayData *pQVar9;
  longlong *plVar10;
  longlong lVar11;
  undefined8 *puVar12;
  QTextStream *pQVar13;
  undefined4 uVar14;
  undefined8 *puVar15;
  longlong *plVar16;
  longlong *plVar17;
  ulonglong uVar18;
  undefined4 local_60;
  undefined4 uStack_5c;
  undefined8 *local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  ulonglong local_40;
  
  uVar18 = (ulonglong)param_2;
  plVar16 = (longlong *)0x0;
  if (uVar18 == 0x1c) {
    local_58 = (undefined8 *)0x100000000;
    uStack_50 = 0x300000002;
    local_48 = CONCAT44(local_48._4_4_,4);
    pQVar9 = QArrayData::allocate(4,8,5,0);
    if (pQVar9 == (QArrayData *)0x0) {
      qBadAlloc();
    }
    lVar11 = *(longlong *)(pQVar9 + 0x10);
    *(undefined8 **)(pQVar9 + lVar11) = local_58;
    *(undefined8 *)(pQVar9 + lVar11 + 8) = uStack_50;
    *(undefined4 *)(pQVar9 + lVar11 + 0x10) = (undefined4)local_48;
    *(undefined4 *)(pQVar9 + 4) = 5;
  }
  else {
    if (uVar18 == 0x20) {
      local_60 = 3;
      uStack_5c = 4;
    }
    else {
      if ((uVar18 - 0x28 & 0xfffffffffffffffb) != 0) {
        if (uVar18 == 0x6c) {
          pQVar9 = QArrayData::allocate(4,8,1,0);
          if (pQVar9 == (QArrayData *)0x0) {
            qBadAlloc();
          }
          *(undefined4 *)(pQVar9 + *(longlong *)(pQVar9 + 0x10)) = 7;
          *(undefined4 *)(pQVar9 + 4) = 1;
        }
        else {
          lVar11 = FUN_1400e1f80();
          puVar12 = FUN_140565240(lVar11,(undefined8 *)&local_60,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                                  ,0x149);
          pQVar13 = QTextStream::operator<<((QTextStream *)*puVar12,"Unknown crypt context size: ");
          QTextStream::operator<<(pQVar13,uVar18);
          puVar12 = (undefined8 *)CONCAT44(uStack_5c,local_60);
          if (puVar12 != (undefined8 *)0x0) {
            (**(code **)*puVar12)(puVar12,1);
          }
          pQVar9 = QArrayData::sharedNull();
        }
        goto LAB_140492acb;
      }
      local_60 = 5;
      uStack_5c = 6;
    }
    pQVar9 = QArrayData::allocate(4,8,2,0);
    if (pQVar9 == (QArrayData *)0x0) {
      qBadAlloc();
    }
    *(ulonglong *)(pQVar9 + *(longlong *)(pQVar9 + 0x10)) = CONCAT44(uStack_5c,local_60);
    *(undefined4 *)(pQVar9 + 4) = 2;
  }
LAB_140492acb:
  plVar17 = plVar16;
  if ((int)param_8 < (int)(*(uint *)(pQVar9 + 4) * 2)) {
    if ((uint)((int)param_8 / 2) < *(uint *)(pQVar9 + 4)) {
      uVar14 = *(undefined4 *)
                (pQVar9 + *(longlong *)(pQVar9 + 0x10) + (longlong)((int)param_8 / 2) * 4);
    }
    else {
      uVar14 = 0;
    }
    plVar10 = FUN_140492de0(uVar14,param_1,param_5,param_6,param_7);
    if (plVar10 == (longlong *)0x0) {
      lVar11 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar11,(undefined8 *)&local_60,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                              ,0x174);
      pQVar13 = QTextStream::operator<<((QTextStream *)*puVar12,"Invalid size for crypt context: ");
      QTextStream::operator<<(pQVar13,param_2);
      plVar10 = (longlong *)CONCAT44(uStack_5c,local_60);
      if (plVar10 == (longlong *)0x0) goto LAB_140492b81;
      puVar12 = (undefined8 *)*plVar10;
    }
    else {
      cVar7 = (**(code **)(*plVar10 + 8))(plVar10);
      if ((cVar7 == '\x01') || (cVar7 = (**(code **)(*plVar10 + 8))(plVar10), cVar7 == '\x7f')) {
        cVar7 = (**(code **)(*plVar10 + 0x10))(plVar10);
        if (cVar7 == '\x04') {
          *(int *)((longlong)plVar10 + 0x34) = *(int *)(pQVar9 + 4) * 2;
          plVar10[5] = param_9;
          uVar14 = 0x1000;
          if ((param_8 & 1) != 0) {
            uVar14 = 0x200;
          }
          *(undefined4 *)(plVar10 + 6) = uVar14;
          lVar11 = *param_3;
          lVar2 = param_3[1];
          if (lVar11 != lVar2) {
            puVar12 = (undefined8 *)(lVar11 + 8);
            do {
              pcVar3 = *(code **)(*plVar10 + 0x20);
              local_58 = (undefined8 *)0x0;
              uStack_50 = 0;
              local_48 = 0;
              local_40 = 0;
              local_58 = (undefined8 *)FUN_140e361a4(0x50);
              local_48 = 0x40;
              local_40 = 0x4f;
              uVar6 = puVar12[1];
              *local_58 = *puVar12;
              local_58[1] = uVar6;
              uVar6 = puVar12[3];
              local_58[2] = puVar12[2];
              local_58[3] = uVar6;
              uVar6 = puVar12[5];
              local_58[4] = puVar12[4];
              local_58[5] = uVar6;
              uVar14 = *(undefined4 *)((longlong)puVar12 + 0x34);
              uVar4 = *(undefined4 *)(puVar12 + 7);
              uVar5 = *(undefined4 *)((longlong)puVar12 + 0x3c);
              *(undefined4 *)(local_58 + 6) = *(undefined4 *)(puVar12 + 6);
              *(undefined4 *)((longlong)local_58 + 0x34) = uVar14;
              *(undefined4 *)(local_58 + 7) = uVar4;
              *(undefined4 *)((longlong)local_58 + 0x3c) = uVar5;
              *(undefined1 *)(local_58 + 8) = 0;
              cVar7 = (*pcVar3)(plVar10,lVar11,&local_58,param_4);
              if (0xf < local_40) {
                puVar15 = local_58;
                if ((0xfff < local_40 + 1) &&
                   (puVar15 = (undefined8 *)local_58[-1],
                   0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)puVar15)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(puVar15);
              }
              plVar17 = plVar10;
              if (cVar7 != '\0') goto LAB_140492b81;
              lVar11 = lVar11 + 0x48;
              puVar12 = puVar12 + 9;
            } while (lVar11 != lVar2);
          }
          (**(code **)*plVar10)(plVar10,1);
          plVar17 = plVar16;
          goto LAB_140492b81;
        }
        lVar11 = FUN_1400e1f80();
        puVar12 = FUN_140565240(lVar11,(undefined8 *)&local_60,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                                ,0x181);
        pQVar13 = QTextStream::operator<<
                            ((QTextStream *)*puVar12,"Unsupported encryption mode for filename: ");
        bVar8 = (**(code **)(*plVar10 + 0x10))(plVar10);
        QTextStream::operator<<(pQVar13,(uint)bVar8);
      }
      else {
        lVar11 = FUN_1400e1f80();
        puVar12 = FUN_140565240(lVar11,(undefined8 *)&local_60,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                                ,0x17a);
        pQVar13 = QTextStream::operator<<
                            ((QTextStream *)*puVar12,"Unsupported encryption mode for content: ");
        bVar8 = (**(code **)(*plVar10 + 8))(plVar10);
        QTextStream::operator<<(pQVar13,(uint)bVar8);
      }
      puVar12 = (undefined8 *)CONCAT44(uStack_5c,local_60);
      if (puVar12 != (undefined8 *)0x0) {
        (**(code **)*puVar12)(puVar12,1);
      }
      puVar12 = (undefined8 *)*plVar10;
    }
    (*(code *)*puVar12)(plVar10,1);
  }
LAB_140492b81:
  if (*(int *)pQVar9 != 0) {
    if (*(int *)pQVar9 == -1) {
      return plVar17;
    }
    LOCK();
    iVar1 = *(int *)pQVar9;
    *(int *)pQVar9 = *(int *)pQVar9 + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return plVar17;
    }
  }
  QArrayData::deallocate(pQVar9,4,8);
  return plVar17;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CryptContext::createFromXattrType (VA: 0x140492de0)
 * Original Unit : CryptContext.cpp
 * Source Line   : MOBILeditForensic.exe.c:763709
 * REA Evidence  : ev_bfe6cdc39e79541f07302c1389282ee4286d4ee7ea2948962166bf519a05a767
 * Role          : Factory for 8 Linux fscrypt xattr variants (v1, Samsung Ext4/F2FS, v2 HKDF-SHA512, Huawei FBE2)
 * ========================================================================== */
undefined8 *
FUN_140492de0(undefined4 param_1,undefined8 *param_2,undefined4 param_3,undefined8 param_4,
             QByteArray *param_5)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *local_18 [2];
  
  switch(param_1) {
  case 0:
    puVar3 = (undefined8 *)FUN_140e361a4(0x58);
    if (puVar3 != (undefined8 *)0x0) {
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      puVar3[4] = 0xf;
      *(undefined1 *)(puVar3 + 1) = 0;
      puVar3[5] = 0;
      puVar3[6] = 0x1000;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextGenericBase<>::vftable;
      uVar1 = param_2[1];
      puVar3[7] = *param_2;
      puVar3[8] = uVar1;
      puVar3[9] = param_2[2];
      *(undefined4 *)(puVar3 + 10) = *(undefined4 *)(param_2 + 3);
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextV1::vftable;
      return puVar3;
    }
    break;
  case 1:
    puVar3 = (undefined8 *)FUN_140e361a4(0x80);
    if (puVar3 != (undefined8 *)0x0) {
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      puVar3[4] = 0xf;
      *(undefined1 *)(puVar3 + 1) = 0;
      puVar3[5] = 0;
      puVar3[6] = 0x1000;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextGenericBase<>::vftable;
      uVar1 = param_2[1];
      puVar3[7] = *param_2;
      puVar3[8] = uVar1;
      puVar3[9] = param_2[2];
      *(undefined4 *)(puVar3 + 10) = *(undefined4 *)(param_2 + 3);
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextV1_2::vftable;
      *(undefined4 *)(puVar3 + 0xb) = param_3;
      puVar3[0xc] = 0;
      puVar3[0xd] = 0;
      puVar3[0xe] = 0;
      puVar3[0xf] = 0xf;
      *(undefined1 *)(puVar3 + 0xc) = 0;
      return puVar3;
    }
    break;
  case 2:
    puVar3 = (undefined8 *)FUN_140e361a4(0x88);
    if (puVar3 != (undefined8 *)0x0) {
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      puVar3[4] = 0xf;
      *(undefined1 *)(puVar3 + 1) = 0;
      puVar3[5] = 0;
      puVar3[6] = 0x1000;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextGenericBase<>::vftable;
      uVar1 = param_2[1];
      puVar3[7] = *param_2;
      puVar3[8] = uVar1;
      puVar3[9] = param_2[2];
      *(undefined4 *)(puVar3 + 10) = *(undefined4 *)(param_2 + 3);
      *(undefined4 *)(puVar3 + 0xb) = 0;
      puVar3[0xc] = 0;
      puVar3[0xd] = 0;
      puVar3[0xe] = 0;
      puVar3[0xf] = 0xf;
      *(undefined1 *)(puVar3 + 0xc) = 0;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextV1_3::vftable;
      puVar3[0x10] = param_4;
      return puVar3;
    }
    break;
  case 3:
    puVar3 = (undefined8 *)FUN_140e361a4(0x88);
    if (puVar3 != (undefined8 *)0x0) {
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      puVar3[4] = 0xf;
      *(undefined1 *)(puVar3 + 1) = 0;
      puVar3[5] = 0;
      puVar3[6] = 0x1000;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextGenericBase<>::vftable;
      uVar1 = param_2[1];
      puVar3[7] = *param_2;
      puVar3[8] = uVar1;
      puVar3[9] = param_2[2];
      *(undefined4 *)(puVar3 + 10) = *(undefined4 *)(param_2 + 3);
      *(undefined4 *)(puVar3 + 0xb) = 0;
      puVar3[0xc] = 0;
      puVar3[0xd] = 0;
      puVar3[0xe] = 0;
      puVar3[0xf] = 0xf;
      *(undefined1 *)(puVar3 + 0xc) = 0;
      puVar3[0x10] = param_4;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextV1SamsungExt4::vftable;
      return puVar3;
    }
    break;
  case 4:
    puVar3 = (undefined8 *)FUN_140e361a4(0x80);
    if (puVar3 != (undefined8 *)0x0) {
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      puVar3[4] = 0xf;
      *(undefined1 *)(puVar3 + 1) = 0;
      puVar3[5] = 0;
      puVar3[6] = 0x1000;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextGenericBase<>::vftable;
      uVar1 = param_2[1];
      puVar3[7] = *param_2;
      puVar3[8] = uVar1;
      puVar3[9] = param_2[2];
      *(undefined4 *)(puVar3 + 10) = *(undefined4 *)(param_2 + 3);
      *(undefined4 *)(puVar3 + 0xb) = param_3;
      puVar3[0xc] = 0;
      puVar3[0xd] = 0;
      puVar3[0xe] = 0;
      puVar3[0xf] = 0xf;
      *(undefined1 *)(puVar3 + 0xc) = 0;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextV1SamsungF2fs::vftable;
      return puVar3;
    }
    break;
  case 5:
    puVar3 = (undefined8 *)FUN_140e361a4(0x60);
    if (puVar3 != (undefined8 *)0x0) {
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      puVar3[4] = 0xf;
      *(undefined1 *)(puVar3 + 1) = 0;
      puVar3[5] = 0;
      puVar3[6] = 0x1000;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextGenericBase<>::vftable;
      uVar1 = param_2[1];
      puVar3[7] = *param_2;
      puVar3[8] = uVar1;
      uVar1 = param_2[3];
      puVar3[9] = param_2[2];
      puVar3[10] = uVar1;
      puVar3[0xb] = param_2[4];
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextV2::vftable;
      return puVar3;
    }
    return (undefined8 *)0x0;
  case 6:
    puVar3 = (undefined8 *)FUN_140e361a4(0x90);
    if (puVar3 != (undefined8 *)0x0) {
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      puVar3[4] = 0xf;
      *(undefined1 *)(puVar3 + 1) = 0;
      puVar3[5] = 0;
      puVar3[6] = 0x1000;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextGenericBase<>::vftable;
      uVar1 = param_2[1];
      puVar3[7] = *param_2;
      puVar3[8] = uVar1;
      uVar1 = param_2[3];
      puVar3[9] = param_2[2];
      puVar3[10] = uVar1;
      puVar3[0xb] = param_2[4];
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextV2_2::vftable;
      *(undefined4 *)(puVar3 + 0xc) = param_3;
      local_18[0] = puVar3;
      QByteArray::QByteArray((QByteArray *)(puVar3 + 0xd),param_5);
      puVar3[0xe] = 0;
      puVar3[0xf] = 0;
      puVar3[0x10] = 0;
      puVar3[0x11] = 0xf;
      *(undefined1 *)(puVar3 + 0xe) = 0;
      return puVar3;
    }
    return (undefined8 *)0x0;
  case 7:
    puVar3 = (undefined8 *)FUN_140e361a4(0xd0);
    if (puVar3 != (undefined8 *)0x0) {
      puVar3[1] = 0;
      puVar3[2] = 0;
      puVar3[3] = 0;
      puVar3[4] = 0xf;
      *(undefined1 *)(puVar3 + 1) = 0;
      puVar3[5] = 0;
      puVar3[6] = 0x1000;
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextGenericBase<>::vftable;
      uVar1 = param_2[1];
      puVar3[7] = *param_2;
      puVar3[8] = uVar1;
      uVar1 = param_2[3];
      puVar3[9] = param_2[2];
      puVar3[10] = uVar1;
      uVar1 = param_2[5];
      puVar3[0xb] = param_2[4];
      puVar3[0xc] = uVar1;
      uVar1 = param_2[7];
      puVar3[0xd] = param_2[6];
      puVar3[0xe] = uVar1;
      uVar1 = param_2[9];
      puVar3[0xf] = param_2[8];
      puVar3[0x10] = uVar1;
      uVar1 = param_2[0xb];
      puVar3[0x11] = param_2[10];
      puVar3[0x12] = uVar1;
      puVar3[0x13] = param_2[0xc];
      *(undefined4 *)(puVar3 + 0x14) = *(undefined4 *)(param_2 + 0xd);
      *puVar3 = filesystem_library::_anon_04AE075A::CCryptContextHuawei::vftable;
      puVar3[0x16] = 0;
      puVar3[0x17] = 0;
      puVar3[0x18] = 0;
      puVar3[0x19] = 0xf;
      *(undefined1 *)(puVar3 + 0x16) = 0;
      return puVar3;
    }
    break;
  default:
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                           ,0x163);
    QTextStream::operator<<((QTextStream *)*puVar3,"Unknown crypt context type");
    if (local_18[0] != (undefined8 *)0x0) {
      (**(code **)*local_18[0])(local_18[0],1);
    }
    return (undefined8 *)0x0;
  }
  return (undefined8 *)0x0;
}

/* [VA: 0x140493330 | MOBILeditForensic.exe.c:763954] */
ulonglong FUN_140493330(longlong *param_1,void *param_2,ulonglong param_3,longlong param_4,
                       int param_5,char *param_6)

{
  void *pvVar1;
  byte bVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  ulonglong uVar6;
  void *pvVar7;
  ulonglong uVar8;
  int iVar9;
  undefined1 *puVar10;
  int local_res8;
  undefined4 uStackX_c;
  void *local_res10;
  void *local_78 [2];
  longlong local_68;
  undefined1 local_60;
  undefined7 uStack_5f;
  longlong local_50;
  ulonglong local_48;
  
  local_res10 = param_2;
  if ((int)param_1[6] == 0x200) {
    (**(code **)(*param_1 + 0x30))(param_1,&local_60);
    iVar9 = 0;
    if (param_3 != 0) {
      local_res8 = param_5 * 8;
      uVar6 = 0;
      do {
        (**(code **)(*param_1 + 0x38))
                  (param_1,local_78,uVar6 + param_4,
                   ((int)((iVar9 >> 0x1f & 0x1ffU) + iVar9) >> 9) + local_res8);
        uVar8 = param_3 - uVar6;
        if (0x200 < uVar8) {
          uVar8 = 0x200;
        }
        puVar10 = &local_60;
        if (0xf < local_48) {
          puVar10 = (undefined1 *)CONCAT71(uStack_5f,local_60);
        }
        uVar6 = FUN_1405db060(2,(void *)((longlong)local_res10 + uVar6),uVar8,puVar10,local_50,
                              (undefined8 *)(param_6 + uVar6),(undefined8 *)uVar8,local_78[0],0);
        if (uVar8 != uVar6) {
          lVar3 = FUN_1400e1f80();
          puVar4 = FUN_140565240(lVar3,(undefined8 *)&local_res8,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                                 ,0x1dc);
          QTextStream::operator<<((QTextStream *)*puVar4,"Content xts private decryption failed");
          puVar4 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
          if (puVar4 != (undefined8 *)0x0) {
            (**(code **)*puVar4)(puVar4,1);
          }
          if (local_78[0] != (void *)0x0) {
            pvVar7 = local_78[0];
            if ((0xfff < (ulonglong)(local_68 - (longlong)local_78[0])) &&
               (pvVar7 = *(void **)((longlong)local_78[0] + -8),
               0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)pvVar7))))
            goto LAB_1404936da;
            thunk_FUN_140e3676c(pvVar7);
          }
          uVar6 = 0;
          goto LAB_14049370b;
        }
        if (local_78[0] != (void *)0x0) {
          pvVar7 = local_78[0];
          if ((0xfff < (ulonglong)(local_68 - (longlong)local_78[0])) &&
             (pvVar7 = *(void **)((longlong)local_78[0] + -8),
             0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)pvVar7)))) {
LAB_1404936da:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar7);
        }
        iVar9 = iVar9 + 0x200;
        uVar6 = (ulonglong)iVar9;
      } while (uVar6 < param_3);
    }
    if ((QByteArray *)param_1[5] != (QByteArray *)0x0) {
      QByteArray::clear((QByteArray *)param_1[5]);
      QByteArray::append((QByteArray *)param_1[5],param_6,(int)param_3);
    }
    uVar6 = 1;
LAB_14049370b:
    if (local_48 < 0x10) {
      return uVar6;
    }
    pvVar1 = (void *)CONCAT71(uStack_5f,local_60);
    pvVar7 = pvVar1;
    if ((0xfff < local_48 + 1) &&
       (pvVar7 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  else {
    if ((int)param_1[6] != 0x1000) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                             ,0x1e8);
      pQVar5 = QTextStream::operator<<
                         ((QTextStream *)*puVar4,"Unsupported encryption mode for content: ");
      bVar2 = (**(code **)(*param_1 + 8))(param_1);
      pQVar5 = QTextStream::operator<<(pQVar5,(uint)bVar2);
      puVar4 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
      if (puVar4 != (undefined8 *)0x0) {
        pQVar5 = (QTextStream *)(**(code **)*puVar4)(puVar4,1);
      }
      return (ulonglong)pQVar5 & 0xffffffffffffff00;
    }
    (**(code **)(*param_1 + 0x38))(param_1,local_78,param_4,param_5);
    (**(code **)(*param_1 + 0x30))(param_1,&local_60);
    puVar10 = &local_60;
    if (0xf < local_48) {
      puVar10 = (undefined1 *)CONCAT71(uStack_5f,local_60);
    }
    uVar6 = FUN_1405db060(2,param_2,param_3,puVar10,local_50,(undefined8 *)param_6,
                          (undefined8 *)param_3,local_78[0],0);
    if (param_3 == uVar6) {
      if ((QByteArray *)param_1[5] != (QByteArray *)0x0) {
        QByteArray::clear((QByteArray *)param_1[5]);
        QByteArray::append((QByteArray *)param_1[5],param_6,(int)param_3);
      }
      uVar6 = 1;
    }
    else {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                             ,0x1cd);
      QTextStream::operator<<((QTextStream *)*puVar4,"Content xts decryption failed");
      puVar4 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
      if (puVar4 != (undefined8 *)0x0) {
        (**(code **)*puVar4)(puVar4,1);
      }
      uVar6 = 0;
    }
    if (0xf < local_48) {
      pvVar1 = (void *)CONCAT71(uStack_5f,local_60);
      pvVar7 = pvVar1;
      if ((0xfff < local_48 + 1) &&
         (pvVar7 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    local_50 = 0;
    local_48 = 0xf;
    local_60 = 0;
    if (local_78[0] == (void *)0x0) {
      return uVar6;
    }
    pvVar7 = local_78[0];
    if ((0xfff < (ulonglong)(local_68 - (longlong)local_78[0])) &&
       (pvVar7 = *(void **)((longlong)local_78[0] + -8),
       0x1f < (ulonglong)
              ((longlong)local_78[0] + (-8 - (longlong)*(void **)((longlong)local_78[0] + -8))))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
  }
  thunk_FUN_140e3676c(pvVar7);
  return uVar6;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CCryptContext::decryptFilenameCts (VA: 0x140493770)
 * Original Unit : CryptContext.cpp
 * Source Line   : MOBILeditForensic.exe.c:764128
 * REA Evidence  : ev_04ee3c0c6d0399d45c851d45e1c322a5dc4660854decb45783dcc42cc91fc072
 * Role          : Decrypts Ext4/F2FS encrypted filenames using AES-256-CBC-CTS (Ciphertext Stealing mode 4)
 * ========================================================================== */
ulonglong FUN_140493770(longlong *param_1,void *param_2,ulonglong param_3,undefined8 *param_4)

{
  char cVar1;
  byte bVar2;
  ulonglong uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  void *pvVar7;
  longlong *plVar8;
  undefined8 *local_res8;
  void *local_28 [2];
  longlong local_18;
  
  cVar1 = (**(code **)(*param_1 + 0x10))();
  if (cVar1 == '\x04') {
    (**(code **)(*param_1 + 0x40))(param_1,local_28);
    plVar8 = param_1 + 1;
    if (0xf < (ulonglong)param_1[4]) {
      plVar8 = (longlong *)*plVar8;
    }
    uVar3 = FUN_1405db060(5,param_2,param_3,plVar8,0x20,param_4,(undefined8 *)param_3,local_28[0],0)
    ;
    if (param_3 == uVar3) {
      uVar3 = 1;
    }
    else {
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                             ,0x1bc);
      QTextStream::operator<<((QTextStream *)*puVar5,"Filename cts decryption failed");
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      uVar3 = 0;
    }
    if (local_28[0] != (void *)0x0) {
      pvVar7 = local_28[0];
      if ((0xfff < (ulonglong)(local_18 - (longlong)local_28[0])) &&
         (pvVar7 = *(void **)((longlong)local_28[0] + -8),
         0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
  }
  else {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                           ,0x1c2);
    pQVar6 = QTextStream::operator<<
                       ((QTextStream *)*puVar5,"Unsupported encryption mode for filename: ");
    bVar2 = (**(code **)(*param_1 + 0x10))(param_1);
    pQVar6 = QTextStream::operator<<(pQVar6,(uint)bVar2);
    if (local_res8 != (undefined8 *)0x0) {
      pQVar6 = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
    }
    uVar3 = (ulonglong)pQVar6 & 0xffffffffffffff00;
  }
  return uVar3;
}

/* [VA: 0x140493920 | MOBILeditForensic.exe.c:764196] */
ulonglong FUN_140493920(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined8 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  undefined8 *local_res8;
  
  plVar1 = (longlong *)(**(code **)(*param_1 + 0x18))();
  pQVar5 = (QTextStream *)*plVar1;
  if (pQVar5 == (QTextStream *)*param_2) {
    uVar2 = (**(code **)(*param_1 + 0x28))(param_1,param_3,param_4);
    if ((char)uVar2 != '\0') {
      return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
    }
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                           ,0x19e);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Inode key derivation failed");
    if (local_res8 != (undefined8 *)0x0) {
      pQVar5 = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
    }
  }
  return (ulonglong)pQVar5 & 0xffffffffffffff00;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CCryptContextHuawei::unwrapAndSelectUfsSlot (VA: 0x1404939d0)
 * Original Unit : CryptContext.cpp
 * Source Line   : MOBILeditForensic.exe.c:764227
 * REA Evidence  : ev_56270a89315b005ebcb134da92cb32e5e01905ab3772f16d2adc651c77129145
 * Role          : Huawei FBE2 AES-256-GCM inode key unwrapper + BKDR (* 0x83) polynomial hash selector into 30-slot (0x780 B) UFS table
 * ========================================================================== */
undefined8 FUN_1404939d0(longlong param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 ***pppuVar1;
  int iVar2;
  undefined8 *puVar3;
  longlong lVar4;
  QTextStream *this;
  undefined8 ****ppppuVar5;
  undefined8 ****ppppuVar6;
  ulonglong uVar7;
  void *_Dst;
  longlong *plVar8;
  undefined8 uVar9;
  __uint64 _Var10;
  ulonglong uVar11;
  size_t sVar12;
  undefined8 ****ppppuVar13;
  undefined4 local_res8;
  undefined4 uStackX_c;
  undefined8 ***local_128;
  undefined8 uStack_120;
  undefined8 *local_118;
  ulonglong uStack_110;
  undefined8 ***local_108;
  ulonglong uStack_100;
  ulonglong local_f8;
  ulonglong local_f0;
  undefined8 ***local_e8;
  undefined8 uStack_e0;
  undefined8 *local_d8;
  ulonglong local_d0;
  undefined8 ***local_c8;
  undefined8 uStack_c0;
  undefined8 *local_b8;
  ulonglong local_b0;
  undefined8 ***local_a8;
  undefined8 uStack_a0;
  longlong local_98;
  ulonglong local_90;
  undefined8 ***local_88;
  undefined8 uStack_80;
  ulonglong local_78;
  ulonglong local_70;
  ulonglong local_68;
  undefined8 *local_60;
  undefined8 ***local_58;
  undefined8 ***local_50;
  ulonglong *local_48;
  
  local_res8 = 0;
  local_88 = (undefined8 ***)0x0;
  uStack_80 = 0;
  local_88 = (undefined8 ***)FUN_140e361a4(0x60);
  local_78 = 0x50;
  local_70 = 0x5f;
  pppuVar1 = *(undefined8 ****)(param_1 + 0x4c);
  *local_88 = *(undefined8 ****)(param_1 + 0x44);
  local_88[1] = pppuVar1;
  pppuVar1 = *(undefined8 ****)(param_1 + 0x5c);
  local_88[2] = *(undefined8 ****)(param_1 + 0x54);
  local_88[3] = pppuVar1;
  pppuVar1 = *(undefined8 ****)(param_1 + 0x6c);
  local_88[4] = *(undefined8 ****)(param_1 + 100);
  local_88[5] = pppuVar1;
  pppuVar1 = *(undefined8 ****)(param_1 + 0x7c);
  local_88[6] = *(undefined8 ****)(param_1 + 0x74);
  local_88[7] = pppuVar1;
  pppuVar1 = *(undefined8 ****)(param_1 + 0x8c);
  local_88[8] = *(undefined8 ****)(param_1 + 0x84);
  local_88[9] = pppuVar1;
  *(undefined1 *)(local_88 + 10) = 0;
  local_a8 = (undefined8 ****)0x0;
  uStack_a0 = 0;
  local_98 = 0;
  local_90 = 0;
  FUN_1400ff800(&local_a8,local_88 + 8,0x10);
  local_f8 = 0xc;
  local_f0 = 0xf;
  local_108 = *(undefined8 ****)(param_1 + 0x94);
  uStack_100 = (ulonglong)*(uint *)(param_1 + 0x9c);
  local_c8 = (undefined8 ****)0x0;
  uStack_c0 = 0;
  local_b8 = (undefined8 *)0x0;
  local_b0 = 0;
  sVar12 = 0x40;
  if (local_78 < 0x40) {
    sVar12 = local_78;
  }
  ppppuVar6 = &local_88;
  if (0xf < local_70) {
    ppppuVar6 = (undefined8 ****)local_88;
  }
  FUN_1400ff800(&local_c8,ppppuVar6,sVar12);
  local_e8 = (undefined8 ****)0x0;
  uStack_e0 = 0;
  local_d8 = (undefined8 *)0x0;
  local_d0 = 0;
  local_48 = param_2 + 2;
  sVar12 = 0x20;
  if (*local_48 < 0x20) {
    sVar12 = *local_48;
  }
  puVar3 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar3 = (undefined8 *)*param_2;
  }
  FUN_1400ff800(&local_e8,puVar3,sVar12);
  lVar4 = local_98;
  puVar3 = local_b8;
  ppppuVar6 = &local_a8;
  if (0xf < local_90) {
    ppppuVar6 = (undefined8 ****)local_a8;
  }
  ppppuVar13 = &local_108;
  if (0xf < local_f0) {
    ppppuVar13 = (undefined8 ****)local_108;
  }
  local_68 = local_f8;
  local_58 = &local_e8;
  if (0xf < local_d0) {
    local_58 = local_e8;
  }
  local_60 = local_d8;
  local_50 = &local_c8;
  if (0xf < local_b0) {
    local_50 = local_c8;
  }
  uStack_120 = 0;
  local_118 = (undefined8 *)0x0;
  uStack_110 = 0xf;
  local_128 = (undefined8 ****)0x0;
  local_res8 = 0xf;
  if (local_b8 == (undefined8 *)0x0) {
    local_118 = local_b8;
                    // WARNING: Ignoring partial resolution of indirect
    local_128._0_1_ = 0;
  }
  else if (&DAT_0000000f < local_b8) {
    FUN_14030e3d0(&local_128,(ulonglong)local_b8,0xf,(size_t)local_b8,'\0');
  }
  else {
    local_118 = local_b8;
    memset(&local_128,0,(size_t)local_b8);
    *(undefined1 *)((longlong)&local_128 + (longlong)puVar3) = 0;
  }
  ppppuVar5 = &local_128;
  if (0xf < uStack_110) {
    ppppuVar5 = (undefined8 ****)local_128;
  }
  puVar3 = (undefined8 *)
           FUN_1405db0c0(0,local_50,puVar3,local_58,local_60,ppppuVar5,local_118,
                         (longlong)ppppuVar13,local_68,(longlong)ppppuVar6,lVar4,0,0);
  if (local_118 < puVar3) {
    uVar11 = (longlong)puVar3 - (longlong)local_118;
    if (uStack_110 - (longlong)local_118 < uVar11) {
      FUN_14030e3d0(&local_128,uVar11,(ulonglong)(byte)local_res8,uVar11,'\0');
    }
    else {
      ppppuVar6 = &local_128;
      if (0xf < uStack_110) {
        ppppuVar6 = (undefined8 ****)local_128;
      }
      _Dst = (void *)((longlong)ppppuVar6 + (longlong)local_118);
      local_118 = puVar3;
      memset(_Dst,0,uVar11);
      *(undefined1 *)(uVar11 + (longlong)_Dst) = 0;
    }
  }
  else {
    ppppuVar6 = &local_128;
    if (0xf < uStack_110) {
      ppppuVar6 = (undefined8 ****)local_128;
    }
    local_118 = puVar3;
    *(undefined1 *)((longlong)ppppuVar6 + (longlong)puVar3) = 0;
  }
  plVar8 = (longlong *)(param_1 + 8);
  FUN_14030e920(plVar8,(longlong *)&local_128);
  if (0xf < uStack_110) {
    ppppuVar6 = (undefined8 ****)local_128;
    if ((0xfff < uStack_110 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_128[-1],
       0x1f < (ulonglong)((longlong)local_128 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar6);
  }
  if (*(longlong *)(param_1 + 0x18) == 0) {
LAB_140493f47:
    uVar9 = 0;
    goto LAB_140493f49;
  }
  if (param_3[2] == 0) {
LAB_140493f41:
    uVar9 = 1;
  }
  else {
    if (0xf < *(ulonglong *)(param_1 + 0x20)) {
      plVar8 = (longlong *)*plVar8;
    }
    uVar7 = 0;
    iVar2 = (int)*(longlong *)(param_1 + 0x18);
    uVar11 = uVar7;
    if (0 < iVar2) {
      do {
        uVar11 = (ulonglong)((int)uVar11 * 0x83 + (uint)*(byte *)((longlong)plVar8 + uVar7));
        uVar7 = uVar7 + 1;
      } while ((longlong)uVar7 < (longlong)iVar2);
    }
    *(int *)(param_1 + 0xa8) = (int)uVar11;
    uVar7 = param_3[2];
    if (uVar7 == 0x780) {
      uVar11 = (ulonglong)(uint)(((int)uVar11 + (int)(uVar11 / 0x1e) * -0x1e) * 0x40);
      local_128 = (undefined8 ****)0x0;
      uStack_120 = 0;
      local_118 = (undefined8 *)0x0;
      uStack_110 = 0;
      if (0x780 < uVar11) {
                    // WARNING: Subroutine does not return
        FUN_140313790();
      }
      sVar12 = 0x40;
      if (0x780 - uVar11 < 0x40) {
        sVar12 = 0x780 - uVar11;
      }
      if (0xf < (ulonglong)param_3[3]) {
        param_3 = (undefined8 *)*param_3;
      }
      FUN_1400ff800(&local_128,(void *)((longlong)param_3 + uVar11),sVar12);
      FUN_14030e920((longlong *)(param_1 + 0xb0),(longlong *)&local_128);
      if (uStack_110 < 0x10) goto LAB_140493f41;
      ppppuVar6 = (undefined8 ****)local_128;
      if (0xfff < uStack_110 + 1) {
        ppppuVar6 = (undefined8 ****)local_128[-1];
        lVar4 = (longlong)local_128 - (longlong)ppppuVar6;
joined_r0x000140493f32:
        if (0x1f < lVar4 - 8U) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
      }
    }
    else {
      if (0xf < (ulonglong)param_2[3]) {
        param_2 = (undefined8 *)*param_2;
      }
      _Var10 = (__uint64)*(char *)((longlong)param_2 + (*local_48 - 1));
      if (uVar7 <= _Var10 * 0x40) {
        lVar4 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar4,(undefined8 *)&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptContext.cpp"
                               ,0x10c);
        this = QTextStream::operator<<((QTextStream *)*puVar3,"Invalid key index: ");
        QTextStream::operator<<(this,_Var10);
        puVar3 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
        if (puVar3 != (undefined8 *)0x0) {
          (**(code **)*puVar3)(puVar3,1);
        }
        goto LAB_140493f47;
      }
      local_128 = (undefined8 ****)0x0;
      uStack_120 = 0;
      local_118 = (undefined8 *)0x0;
      uStack_110 = 0;
      uVar7 = uVar7 + _Var10 * -0x40;
      sVar12 = 0x40;
      if (uVar7 < 0x40) {
        sVar12 = uVar7;
      }
      if (0xf < (ulonglong)param_3[3]) {
        param_3 = (undefined8 *)*param_3;
      }
      FUN_1400ff800(&local_128,param_3 + _Var10 * 8,sVar12);
      FUN_14030e920((longlong *)(param_1 + 0xb0),(longlong *)&local_128);
      if (uStack_110 < 0x10) goto LAB_140493f41;
      ppppuVar6 = (undefined8 ****)local_128;
      if (0xfff < uStack_110 + 1) {
        ppppuVar6 = (undefined8 ****)local_128[-1];
        lVar4 = (longlong)local_128 - (longlong)ppppuVar6;
        goto joined_r0x000140493f32;
      }
    }
    thunk_FUN_140e3676c(ppppuVar6);
    uVar9 = 1;
  }
LAB_140493f49:
  if (0xf < local_d0) {
    ppppuVar6 = (undefined8 ****)local_e8;
    if ((0xfff < local_d0 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_e8[-1],
       0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar6);
  }
  local_d8 = (undefined8 *)0x0;
  local_d0 = 0xf;
  local_e8 = (undefined8 ***)((ulonglong)local_e8 & 0xffffffffffffff00);
  if (0xf < local_b0) {
    ppppuVar6 = (undefined8 ****)local_c8;
    if ((0xfff < local_b0 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_c8[-1],
       0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar6);
  }
  local_b8 = (undefined8 *)0x0;
  local_b0 = 0xf;
  local_c8 = (undefined8 ***)((ulonglong)local_c8 & 0xffffffffffffff00);
  if (0xf < local_f0) {
    ppppuVar6 = (undefined8 ****)local_108;
    if ((0xfff < local_f0 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_108[-1],
       0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar6);
  }
  local_f8 = 0;
  local_f0 = 0xf;
  local_108 = (undefined8 ***)((ulonglong)local_108 & 0xffffffffffffff00);
  if (0xf < local_90) {
    ppppuVar6 = (undefined8 ****)local_a8;
    if ((0xfff < local_90 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_a8[-1],
       0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar6);
  }
  local_98 = 0;
  local_90 = 0xf;
  local_a8 = (undefined8 ***)((ulonglong)local_a8 & 0xffffffffffffff00);
  if (0xf < local_70) {
    ppppuVar6 = (undefined8 ****)local_88;
    if ((0xfff < local_70 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_88[-1],
       0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar6);
  }
  return uVar9;
}

/* [VA: 0x140494610 | MOBILeditForensic.exe.c:764581] */
/*
Unable to decompile 'FUN_1404940f0'
Cause: Exception while decompiling 1404940f0: process: timeout

*/

/* ==========================================================================
 * [REA RECOVERED FROM BULK-EXPORT TIMEOUT] CCryptContextV1Samsung::deriveInodeKey (VA: 0x140494340)
 * Original Unit : CryptContext.cpp (Bulk CppExporter timed out at MOBILeditForensic.exe.c:764588; recovered via REA)
 * REA Evidence  : ev_05b437af4feda993c7c6ba910134cea1efe2e8004679d606b816fa83b3fb935c
 * ========================================================================== */
bool FUN_140494340(longlong param_1,undefined8 *param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  undefined8 ****ppppuVar5;
  undefined8 ****ppppuVar6;
  ulonglong uVar7;
  void *_Dst;
  ulonglong _Size;
  ulonglong in_stack_ffffffffffffff48;
  undefined8 ***pppuStack_88;
  undefined8 uStack_80;
  ulonglong uStack_78;
  ulonglong uStack_70;
  undefined8 *puStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  ulonglong uStack_50;
  undefined8 ***apppuStack_48 [2];
  longlong lStack_38;
  ulonglong uStack_30;
  
  FUN_140293c50(apppuStack_48);
  puStack_68 = (undefined8 *)0x0;
  uStack_60 = 0;
  uStack_58 = 0;
  uStack_50 = 0;
  puVar3 = (undefined8 *)FUN_140e361a4(0x20);
  uStack_58 = 0x10;
  uStack_50 = 0x1f;
  uVar2 = *(undefined8 *)(param_1 + 0x4c);
  *puVar3 = *(undefined8 *)(param_1 + 0x44);
  puVar3[1] = uVar2;
  *(undefined1 *)(puVar3 + 2) = 0;
  ppppuVar6 = apppuStack_48;
  if (0xf < uStack_30) {
    ppppuVar6 = (undefined8 ****)apppuStack_48[0];
  }
  uStack_80 = 0;
  uStack_78 = 0;
  uStack_70 = 0xf;
  pppuStack_88 = (undefined8 ****)0x0;
  uVar7 = lStack_38 + 0x10;
  puStack_68 = puVar3;
  if (uVar7 == 0) {
                    /* WARNING: Ignoring partial resolution of indirect */
    pppuStack_88._0_1_ = 0;
    uStack_78 = uVar7;
  }
  else if (uVar7 < 0x10) {
    uStack_78 = uVar7;
    memset(&pppuStack_88,0,uVar7);
    *(undefined1 *)((longlong)&uStack_78 + lStack_38) = 0;
  }
  else {
    FUN_14030e3d0(&pppuStack_88,uVar7,1,uVar7,in_stack_ffffffffffffff48 & 0xffffffffffffff00);
  }
  ppppuVar5 = &pppuStack_88;
  if (0xf < uStack_70) {
    ppppuVar5 = (undefined8 ****)pppuStack_88;
  }
  uVar7 = 0;
  uVar4 = FUN_1405db950(0,ppppuVar6,lStack_38,puVar3,0x10,ppppuVar5,uStack_78,0,0);
  if (uStack_78 < uVar4) {
    _Size = uVar4 - uStack_78;
    if (uStack_70 - uStack_78 < _Size) {
      FUN_14030e3d0(&pppuStack_88,_Size,1,_Size,uVar7 & 0xffffffffffffff00);
    }
    else {
      ppppuVar6 = &pppuStack_88;
      if (0xf < uStack_70) {
        ppppuVar6 = (undefined8 ****)pppuStack_88;
      }
      _Dst = (void *)((longlong)ppppuVar6 + uStack_78);
      uStack_78 = uVar4;
      memset(_Dst,0,_Size);
      *(undefined1 *)((longlong)_Dst + _Size) = 0;
    }
  }
  else {
    ppppuVar6 = &pppuStack_88;
    if (0xf < uStack_70) {
      ppppuVar6 = (undefined8 ****)pppuStack_88;
    }
    uStack_78 = uVar4;
    *(undefined1 *)((longlong)ppppuVar6 + uVar4) = 0;
  }
  FUN_14030e920(param_1 + 8,&pppuStack_88);
  if (0xf < uStack_70) {
    uVar7 = uStack_70 + 1;
    ppppuVar6 = (undefined8 ****)pppuStack_88;
    if (0xfff < uVar7) {
      uVar7 = uStack_70 + 0x28;
      ppppuVar6 = (undefined8 ****)pppuStack_88[-1];
      if (0x1f < (ulonglong)((longlong)pppuStack_88 + (-8 - (longlong)ppppuVar6))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
    }
    thunk_FUN_140e3676c(ppppuVar6,uVar7);
  }
  if ((undefined8 *)(param_1 + 0x60) != param_2) {
    puVar3 = param_2 + 2;
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (undefined8 *)*param_2;
    }
    FUN_140295800((undefined8 *)(param_1 + 0x60),param_2,*puVar3);
  }
  lVar1 = *(longlong *)(param_1 + 0x18);
  if (0xf < uStack_50) {
    uVar7 = uStack_50 + 1;
    puVar3 = puStack_68;
    if (0xfff < uVar7) {
      uVar7 = uStack_50 + 0x28;
      puVar3 = (undefined8 *)puStack_68[-1];
      if (0x1f < (ulonglong)((longlong)puStack_68 + (-8 - (longlong)puVar3))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
    }
    thunk_FUN_140e3676c(puVar3,uVar7);
  }
  uStack_58 = 0;
  uStack_50 = 0xf;
  puStack_68 = (undefined8 *)((ulonglong)puStack_68 & 0xffffffffffffff00);
  if (0xf < uStack_30) {
    uVar7 = uStack_30 + 1;
    ppppuVar6 = (undefined8 ****)apppuStack_48[0];
    if (0xfff < uVar7) {
      uVar7 = uStack_30 + 0x28;
      ppppuVar6 = (undefined8 ****)apppuStack_48[0][-1];
      if (0x1f < (ulonglong)((longlong)apppuStack_48[0] + (-8 - (longlong)ppppuVar6))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
    }
    thunk_FUN_140e3676c(ppppuVar6,uVar7);
  }
  return lVar1 != 0;
}


undefined8 FUN_140494610(longlong param_1)

{
  void *pvVar1;
  QByteArray *pQVar2;
  undefined8 uVar3;
  longlong *plVar4;
  undefined8 extraout_RAX;
  void *pvVar5;
  QByteArray local_res8 [8];
  QByteArray local_res20 [8];
  basic_string<> local_38 [8];
  undefined1 local_30;
  undefined7 uStack_2f;
  undefined8 local_20;
  ulonglong uStack_18;
  
  QByteArray::QByteArray(local_res8,"fscrypt",9);
  QByteArray::append(local_res8,(char *)(param_1 + 0x50),0x10);
  pQVar2 = (QByteArray *)QByteArray::fromStdString(local_38);
  uVar3 = EVP_sha512();
  pQVar2 = FUN_1405e0b10(local_res20,uVar3,pQVar2,local_res8,0x40);
  plVar4 = (longlong *)QByteArray::toStdString(pQVar2);
  FUN_14030e920((longlong *)(param_1 + 8),plVar4);
  if (0xf < uStack_18) {
    pvVar1 = (void *)CONCAT71(uStack_2f,local_30);
    pvVar5 = pvVar1;
    if ((0xfff < uStack_18 + 1) &&
       (pvVar5 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  local_20 = 0;
  uStack_18 = 0xf;
  local_30 = 0;
  QByteArray::~QByteArray(local_res20);
  QByteArray::~QByteArray((QByteArray *)local_38);
  QByteArray::~QByteArray(local_res8);
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}

/* [VA: 0x140494730 | MOBILeditForensic.exe.c:764640] */
undefined1 FUN_140494730(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  code *pcVar1;
  undefined1 uVar2;
  QByteArray *pQVar3;
  QByteArray *pQVar4;
  undefined8 uVar5;
  longlong *plVar6;
  longlong *plVar7;
  void *pvVar8;
  QByteArray local_res8 [8];
  QByteArray local_48 [8];
  QByteArray local_40 [8];
  basic_string<> local_38 [8];
  QByteArray *local_30;
  void *local_28;
  ulonglong local_10;
  
  local_30 = local_40;
  pQVar3 = (QByteArray *)QByteArray::QByteArray(local_40);
  pQVar4 = (QByteArray *)QByteArray::fromStdString(local_38);
  uVar5 = EVP_sha512();
  FUN_1405e0d10(local_res8,uVar5,pQVar4,pQVar3);
  QByteArray::~QByteArray((QByteArray *)local_38);
  pQVar3 = (QByteArray *)QByteArray::QByteArray((QByteArray *)&local_30,"fscrypt",9);
  uVar5 = EVP_sha512();
  FUN_1405e0b10(local_48,uVar5,local_res8,pQVar3,0x10);
  QByteArray::~QByteArray((QByteArray *)&local_30);
  plVar6 = (longlong *)QByteArray::data(local_48);
  plVar7 = (longlong *)(**(code **)(*param_1 + 0x18))(param_1);
  if ((*plVar7 == *plVar6) && (plVar7[1] == plVar6[1])) {
    pcVar1 = *(code **)(*param_1 + 0x28);
    uVar5 = QByteArray::toStdString(local_res8);
    uVar2 = (*pcVar1)(param_1,uVar5,param_4);
    if (0xf < local_10) {
      pvVar8 = local_28;
      if ((0xfff < local_10 + 1) &&
         (pvVar8 = *(void **)((longlong)local_28 + -8),
         0x1f < (ulonglong)((longlong)local_28 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
  }
  else {
    uVar2 = 0;
  }
  QByteArray::~QByteArray(local_48);
  QByteArray::~QByteArray(local_res8);
  return uVar2;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CCryptContextV2::deriveHkdfSha512 (VA: 0x1404948c0)
 * Original Unit : CryptContext.cpp
 * Source Line   : MOBILeditForensic.exe.c:764696
 * REA Evidence  : ev_6ce68baa8c72c960a959c5a4fa62be574d00f7105eba3b2868e85d8ce9d7790d
 * Role          : Linux fscrypt v2 HKDF-SHA512 ("fscrypt\0" + mode_byte + 16B nonce -> 64B XTS key & dirhash key)
 * ========================================================================== */
undefined8 FUN_1404948c0(longlong param_1)

{
  void *pvVar1;
  QByteArray *pQVar2;
  undefined8 uVar3;
  longlong *plVar4;
  QByteRef *this;
  undefined8 extraout_RAX;
  void *pvVar5;
  QByteArray local_res8 [8];
  QByteArray local_res20 [8];
  basic_string<> local_58 [16];
  undefined1 local_48;
  undefined7 uStack_47;
  undefined8 local_38;
  ulonglong uStack_30;
  
  QByteArray::QByteArray(local_res8,"fscrypt",10);
  QByteArray::append(local_res8,(QByteArray *)(param_1 + 0x68));
  pQVar2 = (QByteArray *)QByteArray::fromStdString(local_58);
  uVar3 = EVP_sha512();
  pQVar2 = FUN_1405e0b10(local_res20,uVar3,pQVar2,local_res8,0x40);
  plVar4 = (longlong *)QByteArray::toStdString(pQVar2);
  FUN_14030e920((longlong *)(param_1 + 8),plVar4);
  if (0xf < uStack_30) {
    pvVar1 = (void *)CONCAT71(uStack_47,local_48);
    pvVar5 = pvVar1;
    if ((0xfff < uStack_30 + 1) &&
       (pvVar5 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  local_38 = 0;
  uStack_30 = 0xf;
  local_48 = 0;
  QByteArray::~QByteArray(local_res20);
  QByteArray::~QByteArray((QByteArray *)local_58);
  this = (QByteRef *)QByteArray::operator[](local_res8,(int)local_58);
  QByteRef::operator=(this,'\x01');
  pQVar2 = (QByteArray *)QByteArray::fromStdString(local_58);
  uVar3 = EVP_sha512();
  pQVar2 = FUN_1405e0b10(local_res20,uVar3,pQVar2,local_res8,0x40);
  plVar4 = (longlong *)QByteArray::toStdString(pQVar2);
  FUN_14030e920((longlong *)(param_1 + 0x70),plVar4);
  if (0xf < uStack_30) {
    pvVar1 = (void *)CONCAT71(uStack_47,local_48);
    pvVar5 = pvVar1;
    if ((0xfff < uStack_30 + 1) &&
       (pvVar5 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  local_38 = 0;
  uStack_30 = 0xf;
  local_48 = 0;
  QByteArray::~QByteArray(local_res20);
  QByteArray::~QByteArray((QByteArray *)local_58);
  QByteArray::~QByteArray(local_res8);
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}

/* [VA: 0x140494aa0 | MOBILeditForensic.exe.c:764766] */
longlong FUN_140494aa0(longlong param_1)

{
  return param_1 + 0x3c;
}

/* [VA: 0x140494ab0 | MOBILeditForensic.exe.c:764774] */
longlong FUN_140494ab0(longlong param_1)

{
  return param_1 + 0x3c;
}

/* [VA: 0x140494ac0 | MOBILeditForensic.exe.c:764782] */
longlong FUN_140494ac0(longlong param_1)

{
  return param_1 + 0x3c;
}

/* [VA: 0x140494ad0 | MOBILeditForensic.exe.c:764790] */
longlong FUN_140494ad0(longlong param_1)

{
  return param_1 + 0x40;
}

/* [VA: 0x140494ae0 | MOBILeditForensic.exe.c:764798] */
undefined8 * FUN_140494ae0(undefined8 param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x10);
  *param_2 = puVar1;
  param_2[2] = puVar1 + 2;
  *puVar1 = 0;
  puVar1[1] = 0;
  param_2[1] = puVar1 + 2;
  return param_2;
}

/* [VA: 0x140494b30 | MOBILeditForensic.exe.c:764817] */
longlong * FUN_140494b30(longlong param_1,longlong *param_2)

{
  undefined8 *puVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x10);
  *param_2 = (longlong)puVar1;
  param_2[2] = (longlong)(puVar1 + 2);
  *puVar1 = 0;
  puVar1[1] = 0;
  param_2[1] = (longlong)(puVar1 + 2);
  *(undefined4 *)(*param_2 + 4) = *(undefined4 *)(param_1 + 0x60);
  return param_2;
}

/* [VA: 0x140494b90 | MOBILeditForensic.exe.c:764837] */
undefined1 FUN_140494b90(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x3a);
}

/* [VA: 0x140494ba0 | MOBILeditForensic.exe.c:764845] */
undefined1 FUN_140494ba0(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x3a);
}

/* [VA: 0x140494bb0 | MOBILeditForensic.exe.c:764853] */
undefined1 FUN_140494bb0(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x3a);
}

/* [VA: 0x140494bc0 | MOBILeditForensic.exe.c:764861] */
undefined4 FUN_140494bc0(longlong param_1)

{
  return *(undefined4 *)(param_1 + 0x34);
}

/* [VA: 0x140494bd0 | MOBILeditForensic.exe.c:764869] */
ulonglong FUN_140494bd0(ulonglong *param_1)

{
  ulonglong uVar1;
  ulonglong uVar2;
  char cVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  
  cVar3 = ((char)param_1[5] - (char)param_1) + -0x20;
  uVar6 = param_1[6] + (longlong)cVar3 << 0x38;
  switch(cVar3) {
  case '\a':
    uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x26) << 0x30;
  case '\x06':
    uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x25) << 0x28;
  case '\x05':
    uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x24) << 0x20;
  case '\x04':
    uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x23) << 0x18;
  case '\x03':
    uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x22) << 0x10;
  case '\x02':
    uVar6 = uVar6 | (ulonglong)*(byte *)((longlong)param_1 + 0x21) << 8;
  case '\x01':
    uVar6 = uVar6 | (byte)param_1[4];
  default:
    uVar2 = param_1[1];
    uVar7 = uVar6 ^ param_1[3];
    uVar4 = *param_1 + uVar2;
    uVar8 = (uVar2 >> 0x33 | uVar2 << 0xd) ^ uVar4;
    uVar1 = (uVar7 >> 0x30 | uVar7 << 0x10) ^ param_1[2] + uVar7;
    uVar2 = uVar8 + param_1[2] + uVar7;
    uVar4 = uVar1 + (uVar4 >> 0x20 | uVar4 << 0x20);
    uVar5 = uVar4 ^ (uVar1 >> 0x2b | uVar1 << 0x15);
    uVar7 = uVar2 ^ (uVar8 >> 0x2f | uVar8 << 0x11);
    uVar1 = (uVar2 >> 0x20 | uVar2 << 0x20) + uVar5;
    uVar4 = uVar7 + uVar4;
    uVar8 = uVar4 ^ (uVar7 >> 0x33 | uVar7 << 0xd);
    uVar7 = uVar1 ^ (uVar5 >> 0x30 | uVar5 << 0x10);
    uVar2 = uVar7 + (uVar4 >> 0x20 | uVar4 << 0x20);
    uVar1 = uVar1 + uVar8;
    uVar7 = uVar2 ^ (uVar7 >> 0x2b | uVar7 << 0x15);
    uVar4 = uVar1 ^ (uVar8 >> 0x2f | uVar8 << 0x11);
    uVar6 = uVar4 + (uVar2 ^ uVar6);
    uVar5 = uVar6 ^ (uVar4 >> 0x33 | uVar4 << 0xd);
    uVar4 = ((uVar1 >> 0x20 | uVar1 << 0x20) ^ 0xff) + uVar7;
    uVar2 = uVar4 + uVar5;
    uVar4 = uVar4 ^ (uVar7 >> 0x30 | uVar7 << 0x10);
    uVar6 = (uVar6 >> 0x20 | uVar6 << 0x20) + uVar4;
    uVar4 = uVar6 ^ (uVar4 >> 0x2b | uVar4 << 0x15);
    uVar1 = (uVar2 >> 0x20 | uVar2 << 0x20) + uVar4;
    uVar2 = uVar2 ^ (uVar5 >> 0x2f | uVar5 << 0x11);
    uVar6 = uVar2 + uVar6;
    uVar5 = uVar6 ^ (uVar2 >> 0x33 | uVar2 << 0xd);
    uVar2 = uVar1 + uVar5;
    uVar1 = uVar1 ^ (uVar4 >> 0x30 | uVar4 << 0x10);
    uVar4 = uVar1 + (uVar6 >> 0x20 | uVar6 << 0x20);
    uVar7 = uVar4 ^ (uVar1 >> 0x2b | uVar1 << 0x15);
    uVar1 = uVar2 ^ (uVar5 >> 0x2f | uVar5 << 0x11);
    uVar6 = (uVar2 >> 0x20 | uVar2 << 0x20) + uVar7;
    uVar4 = uVar1 + uVar4;
    uVar5 = uVar4 ^ (uVar1 >> 0x33 | uVar1 << 0xd);
    uVar2 = uVar6 + uVar5;
    uVar6 = uVar6 ^ (uVar7 >> 0x30 | uVar7 << 0x10);
    uVar4 = uVar6 + (uVar4 >> 0x20 | uVar4 << 0x20);
    uVar1 = uVar4 ^ (uVar6 >> 0x2b | uVar6 << 0x15);
    uVar6 = uVar2 ^ (uVar5 >> 0x2f | uVar5 << 0x11);
    uVar4 = uVar6 + uVar4;
    uVar2 = (uVar2 >> 0x20 | uVar2 << 0x20) + uVar1;
    uVar7 = uVar4 ^ (uVar6 >> 0x33 | uVar6 << 0xd);
    uVar1 = uVar2 ^ (uVar1 >> 0x30 | uVar1 << 0x10);
    uVar6 = uVar1 + (uVar4 >> 0x20 | uVar4 << 0x20);
    *param_1 = uVar6;
    uVar2 = uVar2 + uVar7;
    uVar1 = uVar6 ^ (uVar1 >> 0x2b | uVar1 << 0x15);
    param_1[3] = uVar1;
    uVar4 = uVar2 ^ (uVar7 >> 0x2f | uVar7 << 0x11);
    param_1[1] = uVar4;
    uVar2 = uVar2 >> 0x20 | uVar2 << 0x20;
    param_1[2] = uVar2;
    return uVar4 ^ uVar1 ^ uVar6 ^ uVar2;
  }
}
