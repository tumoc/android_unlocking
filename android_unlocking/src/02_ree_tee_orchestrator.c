/*
 * File: 02_ree_tee_orchestrator.c
 * Subsystem: REE-TEE Hardware Decryption Bridge, 7-TEE Polymorphic Auto-Detector & 4-Stage FBE State Machine
 * Original Units: AndroidDecrypt.cpp, AndroidDecryptTee.h, AndroidDecryptRee.cpp, AndroidDecryptOperations.cpp
 * VA Ranges: 0x1403e88e0..0x1403f17a0, 0x140413530..0x1404153a0, 0x140416d10..0x1404192c0, 0x140448050..0x14044b9a0
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x1403e88e0 | MOBILeditForensic.exe.c:635057] */
undefined8 *
FUN_1403e88e0(undefined8 *param_1,int param_2,undefined8 *param_3,undefined8 *param_4,
             undefined8 *param_5,byte param_6)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  FUN_1403d2fd0(param_1,param_3[1] + 0x10,'\0');
  puVar2 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar2 = (undefined8 *)*param_1;
  }
  uVar1 = FUN_1405db950(param_2,(void *)*param_3,param_3[1],*param_4,param_4[1],puVar2,
                        (undefined8 *)param_1[2],*param_5,param_6);
  FUN_1403d2fd0(param_1,uVar1,'\0');
  return param_1;
}

/* [VA: 0x1403e89b0 | MOBILeditForensic.exe.c:635083] */
void FUN_1403e89b0(longlong *param_1,longlong param_2,ulonglong param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  code *pcVar3;
  ulonglong uVar4;
  longlong lVar5;
  undefined8 *puVar6;
  size_t sVar7;
  longlong lVar8;
  undefined8 *puVar9;
  ulonglong uVar10;
  
  puVar6 = (undefined8 *)*param_1;
  puVar2 = (undefined8 *)param_1[1];
  if (param_3 == 0) {
    return;
  }
  if (param_3 <= (ulonglong)((param_1[2] - (longlong)puVar2) / 0xc0)) {
    puVar6 = FUN_1403e90e0(param_2,param_3,puVar2);
    param_1[1] = (longlong)puVar6;
    return;
  }
  lVar8 = ((longlong)puVar2 - (longlong)puVar6) / 6 + ((longlong)puVar2 - (longlong)puVar6 >> 0x3f);
  lVar8 = (lVar8 >> 5) - (lVar8 >> 0x3f);
  uVar10 = 0x155555555555555;
  if (0x155555555555555U - lVar8 < param_3) {
    FUN_1403ec1a0();
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  uVar1 = lVar8 + param_3;
  uVar4 = (param_1[2] - (longlong)puVar6) / 0xc0;
  if (0x155555555555555 - (uVar4 >> 1) < uVar4) {
    uVar4 = 0xffffffffffffffe7;
  }
  else {
    uVar4 = (uVar4 >> 1) + uVar4;
    uVar10 = uVar1;
    if (uVar1 <= uVar4) {
      uVar10 = uVar4;
    }
    if (0x155555555555555 < uVar10) {
LAB_1403e8baf:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    sVar7 = uVar10 * 0xc0;
    if (sVar7 == 0) {
      puVar9 = (undefined8 *)0x0;
      goto LAB_1403e8b12;
    }
    if (sVar7 < 0x1000) {
      puVar9 = (undefined8 *)FUN_140e361a4(sVar7);
      goto LAB_1403e8b12;
    }
    uVar4 = sVar7 + 0x27;
    if (uVar4 <= sVar7) goto LAB_1403e8baf;
  }
  lVar5 = FUN_140e361a4(uVar4);
  if (lVar5 == 0) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  puVar9 = (undefined8 *)(lVar5 + 0x27U & 0xffffffffffffffe0);
  puVar9[-1] = lVar5;
LAB_1403e8b12:
  FUN_1403e90e0(param_2,param_3,puVar9 + lVar8 * 0x18);
  FUN_1403e9220(puVar6,puVar2,puVar9);
  FUN_1403ebdd0(param_1,(longlong)puVar9,uVar1,uVar10);
  return;
}

/* [VA: 0x1403e8bc0 | MOBILeditForensic.exe.c:635160] */
void FUN_1403e8bc0(longlong *param_1,longlong *param_2,ulonglong param_3)

{
  void *pvVar1;
  longlong lVar2;
  longlong *plVar3;
  ulonglong uVar4;
  void *pvVar5;
  longlong *plVar6;
  ulonglong uVar7;
  longlong *plVar8;
  
  plVar3 = (longlong *)*param_1;
  uVar4 = param_1[2] - (longlong)plVar3 >> 5;
  if (uVar4 < param_3) {
    if (0x7ffffffffffffff < param_3) {
                    // WARNING: Subroutine does not return
      FUN_140313770();
    }
    if (0x7ffffffffffffff - (uVar4 >> 1) < uVar4) {
      uVar4 = 0x7ffffffffffffff;
    }
    else {
      uVar4 = (uVar4 >> 1) + uVar4;
      if (uVar4 < param_3) {
        uVar4 = param_3;
      }
    }
    plVar8 = (longlong *)0x0;
    if (plVar3 != (longlong *)0x0) {
      FUN_14030de00(plVar3,(longlong *)param_1[1]);
      pvVar1 = (void *)*param_1;
      pvVar5 = pvVar1;
      if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffffe0U)) &&
         (pvVar5 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) goto LAB_1403e8cc6;
      thunk_FUN_140e3676c(pvVar5);
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
    }
    if (0x7ffffffffffffff < uVar4) {
LAB_1403e8dca:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    uVar7 = uVar4 * 0x20;
    if (uVar7 != 0) {
      if (uVar7 < 0x1000) {
        plVar8 = (longlong *)FUN_140e361a4(uVar7);
      }
      else {
        if (uVar7 + 0x27 <= uVar7) goto LAB_1403e8dca;
        lVar2 = FUN_140e361a4(uVar7 + 0x27);
        if (lVar2 == 0) {
LAB_1403e8cc6:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        plVar8 = (longlong *)(lVar2 + 0x27U & 0xffffffffffffffe0);
        plVar8[-1] = lVar2;
      }
    }
    *param_1 = (longlong)plVar8;
    param_1[1] = (longlong)plVar8;
    param_1[2] = (longlong)(plVar8 + uVar4 * 4);
    plVar3 = FUN_1403e91a0(param_2,param_3,plVar8);
    param_1[1] = (longlong)plVar3;
  }
  else {
    plVar8 = (longlong *)param_1[1];
    uVar4 = (longlong)plVar8 - (longlong)plVar3 >> 5;
    if (uVar4 < param_3) {
      if (plVar3 != plVar8) {
        do {
          if (plVar3 != param_2) {
            plVar8 = param_2;
            if (0xf < (ulonglong)param_2[3]) {
              plVar8 = (longlong *)*param_2;
            }
            FUN_140295800(plVar3,plVar8,param_2[2]);
          }
          plVar8 = (longlong *)param_1[1];
          plVar3 = plVar3 + 4;
          param_2 = param_2 + 4;
        } while (plVar3 != plVar8);
      }
      plVar3 = FUN_1403e91a0(param_2,param_3 - uVar4,plVar8);
      param_1[1] = (longlong)plVar3;
    }
    else {
      plVar8 = plVar3 + param_3 * 4;
      for (; param_3 != 0; param_3 = param_3 - 1) {
        if (plVar3 != param_2) {
          plVar6 = param_2;
          if (0xf < (ulonglong)param_2[3]) {
            plVar6 = (longlong *)*param_2;
          }
          FUN_140295800(plVar3,plVar6,param_2[2]);
        }
        plVar3 = plVar3 + 4;
        param_2 = param_2 + 4;
      }
      FUN_14030de00(plVar8,(longlong *)param_1[1]);
      param_1[1] = (longlong)plVar8;
    }
  }
  return;
}

/* [VA: 0x1403e8de0 | MOBILeditForensic.exe.c:635272] */
void FUN_1403e8de0(longlong *param_1,longlong *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 0x18) {
    FUN_1403ea9f0(param_1);
  }
  return;
}

/* [VA: 0x1403e8e20 | MOBILeditForensic.exe.c:635283] */
undefined8 * FUN_1403e8e20(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  code *pcVar3;
  longlong lVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  longlong lVar7;
  size_t sVar8;
  longlong lVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  ulonglong uVar13;
  
  lVar7 = *param_1;
  lVar9 = ((longlong)param_2 - lVar7) / 6 + ((longlong)param_2 - lVar7 >> 0x3f);
  lVar4 = (param_1[1] - lVar7) / 0xc0;
  uVar13 = 0x155555555555555;
  if (lVar4 == 0x155555555555555) {
    FUN_1403ec1a0();
    pcVar3 = (code *)swi(3);
    puVar11 = (undefined8 *)(*pcVar3)();
    return puVar11;
  }
  uVar1 = lVar4 + 1;
  uVar6 = (param_1[2] - lVar7) / 0xc0;
  if (0x155555555555555 - (uVar6 >> 1) < uVar6) {
    uVar6 = 0xffffffffffffffe7;
  }
  else {
    uVar6 = (uVar6 >> 1) + uVar6;
    uVar13 = uVar1;
    if (uVar1 <= uVar6) {
      uVar13 = uVar6;
    }
    if (0x155555555555555 < uVar13) {
LAB_1403e904e:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    sVar8 = uVar13 * 0xc0;
    if (sVar8 == 0) {
      puVar11 = (undefined8 *)0x0;
      goto LAB_1403e8f58;
    }
    if (sVar8 < 0x1000) {
      puVar11 = (undefined8 *)FUN_140e361a4(sVar8);
      goto LAB_1403e8f58;
    }
    uVar6 = sVar8 + 0x27;
    if (uVar6 <= sVar8) goto LAB_1403e904e;
  }
  lVar7 = FUN_140e361a4(uVar6);
  if (lVar7 == 0) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  puVar11 = (undefined8 *)(lVar7 + 0x27U & 0xffffffffffffffe0);
  puVar11[-1] = lVar7;
LAB_1403e8f58:
  puVar12 = puVar11 + ((lVar9 >> 5) - (lVar9 >> 0x3f)) * 0x18;
  FUN_1403e9f10(puVar12,param_3);
  puVar2 = (undefined8 *)param_1[1];
  puVar10 = (undefined8 *)*param_1;
  puVar5 = puVar11;
  if (param_2 == puVar2) {
    for (; puVar10 != puVar2; puVar10 = puVar10 + 0x18) {
      FUN_1403e9f10(puVar5,puVar10);
      puVar5 = puVar5 + 0x18;
    }
  }
  else {
    for (; puVar10 != param_2; puVar10 = puVar10 + 0x18) {
      FUN_1403e9f10(puVar5,puVar10);
      puVar5 = puVar5 + 0x18;
    }
    puVar2 = (undefined8 *)param_1[1];
    if (param_2 != puVar2) {
      lVar7 = 0xc0 - (longlong)param_2;
      do {
        FUN_1403e9f10((undefined8 *)((longlong)puVar12 + lVar7 + (longlong)param_2),param_2);
        param_2 = param_2 + 0x18;
      } while (param_2 != puVar2);
    }
  }
  FUN_1403ebdd0(param_1,(longlong)puVar11,uVar1,uVar13);
  return puVar12;
}

/* [VA: 0x1403e9060 | MOBILeditForensic.exe.c:635377] */
void FUN_1403e9060(undefined8 param_1,undefined8 param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_3 + 0x19);
  while (cVar1 == '\0') {
    FUN_1403e9060(param_1,param_2,(longlong *)param_3[2]);
    plVar2 = (longlong *)*param_3;
    FUN_1403ea910((longlong)(param_3 + 5));
    thunk_FUN_140e3676c(param_3);
    param_3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  return;
}

/* [VA: 0x1403e90e0 | MOBILeditForensic.exe.c:635397] */
undefined8 * FUN_1403e90e0(longlong param_1,longlong param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  
  if (param_2 != 0) {
    puVar1 = (undefined8 *)(param_1 + 0x40);
    do {
      FUN_140293c50(param_3,puVar1 + -8);
      FUN_140293c50(param_3 + 4,puVar1 + -4);
      FUN_140293c50(param_3 + 8,puVar1);
      FUN_140293c50(param_3 + 0xc,puVar1 + 4);
      FUN_140293c50(param_3 + 0x10,puVar1 + 8);
      FUN_140293c50(param_3 + 0x14,puVar1 + 0xc);
      param_3 = param_3 + 0x18;
      puVar1 = puVar1 + 0x18;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return param_3;
}

/* [VA: 0x1403e91a0 | MOBILeditForensic.exe.c:635421] */
longlong * FUN_1403e91a0(undefined8 *param_1,longlong param_2,longlong *param_3)

{
  for (; param_2 != 0; param_2 = param_2 + -1) {
    FUN_140293c50(param_3,param_1);
    param_3 = param_3 + 4;
    param_1 = param_1 + 4;
  }
  FUN_14030de00(param_3,param_3);
  return param_3;
}

/* [VA: 0x1403e9220 | MOBILeditForensic.exe.c:635435] */
undefined8 * FUN_1403e9220(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 0x18) {
    FUN_1403e9f10(param_3,param_1);
    param_3 = param_3 + 0x18;
  }
  return param_3;
}

/* [VA: 0x1403e9280 | MOBILeditForensic.exe.c:635447] */
undefined8 * FUN_1403e9280(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_28;
  undefined8 local_20;
  undefined8 local_18;
  undefined8 local_10;
  
  local_28 = *param_3;
  *param_3 = 0;
  local_20 = param_3[1];
  param_3[1] = 0;
  local_18 = *param_2;
  local_10 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  FUN_1403e9870(param_1,&local_18,&local_28);
  *param_1 = qunlocking::CAndroidDecryptCommonTrustletsTee::vftable;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e9380 | MOBILeditForensic.exe.c:635519] */
undefined8 * FUN_1403e9380(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_28;
  undefined8 local_20;
  undefined8 local_18;
  undefined8 local_10;
  
  local_28 = *param_3;
  *param_3 = 0;
  local_20 = param_3[1];
  param_3[1] = 0;
  local_18 = *param_2;
  local_10 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  FUN_1403e9870(param_1,&local_18,&local_28);
  *param_1 = qunlocking::CAndroidDecryptFuchsiaTee::vftable;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0xf;
  *(undefined1 *)(param_1 + 6) = 0;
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e9480 | MOBILeditForensic.exe.c:635591] */
undefined8 * FUN_1403e9480(undefined8 *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_38;
  undefined8 local_30;
  longlong local_28;
  longlong lStack_20;
  undefined8 local_18;
  undefined8 local_10;
  
  local_38 = *param_3;
  *param_3 = 0;
  local_30 = param_3[1];
  param_3[1] = 0;
  local_28 = *param_2;
  lStack_20 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  FUN_1403e9280(param_1,&local_28,&local_38);
  *param_1 = qunlocking::CAndroidDecryptKinibiTee::vftable;
  QByteArray::QByteArray((QByteArray *)(param_1 + 0xb));
  QByteArray::QByteArray((QByteArray *)(param_1 + 0xc));
  local_18 = 0;
  lStack_20 = 0;
  local_28 = 0;
  local_10 = 0xf;
  FUN_1403e95b0((undefined4 *)(param_1 + 0xd),2,&local_28,0);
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e95b0 | MOBILeditForensic.exe.c:635666] */
undefined4 *
FUN_1403e95b0(undefined4 *param_1,undefined4 param_2,longlong *param_3,undefined1 param_4)

{
  void *pvVar1;
  longlong lVar2;
  void *pvVar3;
  
  *param_1 = param_2;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined8 *)(param_1 + 4) = 0;
  *(undefined8 *)(param_1 + 6) = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  lVar2 = param_3[1];
  *(longlong *)(param_1 + 2) = *param_3;
  *(longlong *)(param_1 + 4) = lVar2;
  lVar2 = param_3[3];
  *(longlong *)(param_1 + 6) = param_3[2];
  *(longlong *)(param_1 + 8) = lVar2;
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  *(undefined1 *)(param_1 + 10) = param_4;
  if (0xf < (ulonglong)param_3[3]) {
    pvVar1 = (void *)*param_3;
    pvVar3 = pvVar1;
    if ((0xfff < param_3[3] + 1U) &&
       (pvVar3 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_3[2] = 0;
  *(undefined1 *)param_3 = 0;
  param_3[3] = 0xf;
  return param_1;
}

/* [VA: 0x1403e9660 | MOBILeditForensic.exe.c:635708] */
undefined8 * FUN_1403e9660(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 local_28;
  undefined8 local_20;
  
  local_38 = *param_3;
  *param_3 = 0;
  local_30 = param_3[1];
  param_3[1] = 0;
  local_28 = *param_2;
  local_20 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  FUN_1403e9870(param_1,&local_28,&local_38);
  *param_1 = qunlocking::CAndroidDecryptSoterTee::vftable;
  param_1[5] = 0xffffffffffffffff;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0xf;
  *(undefined1 *)(param_1 + 6) = 0;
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e9760 | MOBILeditForensic.exe.c:635780] */
undefined8 * FUN_1403e9760(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_28;
  undefined8 local_20;
  undefined8 local_18;
  undefined8 local_10;
  
  local_28 = *param_3;
  *param_3 = 0;
  local_20 = param_3[1];
  param_3[1] = 0;
  local_18 = *param_2;
  local_10 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  FUN_1403e9870(param_1,&local_18,&local_28);
  *param_1 = qunlocking::CAndroidDecryptT6Tee::vftable;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0xf;
  *(undefined1 *)(param_1 + 5) = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e9870 | MOBILeditForensic.exe.c:635854] */
undefined8 * FUN_1403e9870(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::CAndroidDecryptTee::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[1] = *param_2;
  param_1[2] = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[3] = *param_3;
  param_1[4] = param_3[1];
  *param_3 = 0;
  param_3[1] = 0;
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e9960 | MOBILeditForensic.exe.c:635919] */
undefined8 * FUN_1403e9960(undefined8 *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_38;
  undefined8 local_30;
  longlong local_28;
  longlong lStack_20;
  undefined8 local_18;
  undefined8 local_10;
  
  local_38 = *param_3;
  *param_3 = 0;
  local_30 = param_3[1];
  param_3[1] = 0;
  local_28 = *param_2;
  lStack_20 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  FUN_1403e9280(param_1,&local_28,&local_38);
  local_18 = 0;
  local_10 = 0xf;
  lStack_20 = 0;
  local_28 = 0;
  *param_1 = qunlocking::CAndroidDecryptTeegrisTee::vftable;
  FUN_1403e95b0((undefined4 *)(param_1 + 0xb),2,&local_28,0);
  QByteArray::QByteArray((QByteArray *)(param_1 + 0x11));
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e9a90 | MOBILeditForensic.exe.c:635993] */
undefined8 * FUN_1403e9a90(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_28;
  undefined8 local_20;
  undefined8 local_18;
  undefined8 local_10;
  
  local_28 = *param_3;
  local_20 = param_3[1];
  *param_3 = 0;
  param_3[1] = 0;
  local_18 = *param_2;
  *param_2 = 0;
  local_10 = param_2[1];
  param_2[1] = 0;
  FUN_1403e9870(param_1,&local_18,&local_28);
  *param_1 = qunlocking::CAndroidDecryptTrustedCoreTee::vftable;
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e9b80 | MOBILeditForensic.exe.c:636059] */
undefined8 * FUN_1403e9b80(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_28;
  undefined8 local_20;
  undefined8 local_18;
  undefined8 local_10;
  
  local_28 = *param_3;
  *param_3 = 0;
  local_20 = param_3[1];
  param_3[1] = 0;
  local_18 = *param_2;
  local_10 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  FUN_1403e9870(param_1,&local_18,&local_28);
  *param_1 = qunlocking::CAndroidDecryptUnisocTrustOsTee::vftable;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x1403e9c70 | MOBILeditForensic.exe.c:636128] */
undefined4 * FUN_1403e9c70(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  *(undefined8 *)(param_1 + 6) = *(undefined8 *)(param_2 + 6);
  FUN_140293c50((undefined8 *)(param_1 + 8),(undefined8 *)(param_2 + 8));
  FUN_140293c50((undefined8 *)(param_1 + 0x10),(undefined8 *)(param_2 + 0x10));
  FUN_140293c50((undefined8 *)(param_1 + 0x18),(undefined8 *)(param_2 + 0x18));
  FUN_140293c50((undefined8 *)(param_1 + 0x20),(undefined8 *)(param_2 + 0x20));
  FUN_140293c50((undefined8 *)(param_1 + 0x28),(undefined8 *)(param_2 + 0x28));
  FUN_140293c50((undefined8 *)(param_1 + 0x30),(undefined8 *)(param_2 + 0x30));
  FUN_140293c50((undefined8 *)(param_1 + 0x38),(undefined8 *)(param_2 + 0x38));
  FUN_140293c50((undefined8 *)(param_1 + 0x40),(undefined8 *)(param_2 + 0x40));
  FUN_140293c50((undefined8 *)(param_1 + 0x48),(undefined8 *)(param_2 + 0x48));
  FUN_140293c50((undefined8 *)(param_1 + 0x50),(undefined8 *)(param_2 + 0x50));
  FUN_140293c50((undefined8 *)(param_1 + 0x58),(undefined8 *)(param_2 + 0x58));
  FUN_140293c50((undefined8 *)(param_1 + 0x60),(undefined8 *)(param_2 + 0x60));
  return param_1;
}

/* [VA: 0x1403e9da0 | MOBILeditForensic.exe.c:636153] */
longlong FUN_1403e9da0(longlong param_1)

{
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x38) = 0xf;
  *(undefined1 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0;
  *(undefined8 *)(param_1 + 0x48) = 0;
  *(undefined8 *)(param_1 + 0x50) = 0;
  *(undefined8 *)(param_1 + 0x58) = 0xf;
  *(undefined1 *)(param_1 + 0x40) = 0;
  *(undefined8 *)(param_1 + 0x60) = 0;
  *(undefined8 *)(param_1 + 0x68) = 0;
  *(undefined8 *)(param_1 + 0x70) = 0;
  *(undefined8 *)(param_1 + 0x78) = 0xf;
  *(undefined1 *)(param_1 + 0x60) = 0;
  *(undefined8 *)(param_1 + 0x80) = 0;
  *(undefined8 *)(param_1 + 0x88) = 0;
  *(undefined8 *)(param_1 + 0x90) = 0;
  *(undefined8 *)(param_1 + 0x98) = 0xf;
  *(undefined1 *)(param_1 + 0x80) = 0;
  *(undefined8 *)(param_1 + 0xa0) = 0;
  *(undefined8 *)(param_1 + 0xa8) = 0;
  *(undefined8 *)(param_1 + 0xb0) = 0;
  *(undefined8 *)(param_1 + 0xb8) = 0xf;
  *(undefined1 *)(param_1 + 0xa0) = 0;
  *(undefined8 *)(param_1 + 0xc0) = 0;
  *(undefined8 *)(param_1 + 200) = 0;
  *(undefined8 *)(param_1 + 0xd0) = 0;
  *(undefined8 *)(param_1 + 0xd8) = 0xf;
  *(undefined1 *)(param_1 + 0xc0) = 0;
  *(undefined8 *)(param_1 + 0xe0) = 0;
  *(undefined8 *)(param_1 + 0xe8) = 0;
  *(undefined8 *)(param_1 + 0xf0) = 0;
  *(undefined8 *)(param_1 + 0xf8) = 0xf;
  *(undefined1 *)(param_1 + 0xe0) = 0;
  *(undefined8 *)(param_1 + 0x100) = 0;
  *(undefined8 *)(param_1 + 0x108) = 0;
  *(undefined8 *)(param_1 + 0x110) = 0;
  *(undefined8 *)(param_1 + 0x118) = 0xf;
  *(undefined1 *)(param_1 + 0x100) = 0;
  *(undefined8 *)(param_1 + 0x120) = 0;
  *(undefined8 *)(param_1 + 0x128) = 0;
  *(undefined8 *)(param_1 + 0x130) = 0;
  *(undefined8 *)(param_1 + 0x138) = 0xf;
  *(undefined1 *)(param_1 + 0x120) = 0;
  *(undefined8 *)(param_1 + 0x140) = 0;
  *(undefined8 *)(param_1 + 0x148) = 0;
  *(undefined8 *)(param_1 + 0x150) = 0;
  *(undefined8 *)(param_1 + 0x158) = 0xf;
  *(undefined1 *)(param_1 + 0x140) = 0;
  *(undefined8 *)(param_1 + 0x160) = 0;
  *(undefined8 *)(param_1 + 0x168) = 0;
  *(undefined8 *)(param_1 + 0x170) = 0;
  *(undefined8 *)(param_1 + 0x178) = 0xf;
  *(undefined1 *)(param_1 + 0x160) = 0;
  *(undefined8 *)(param_1 + 0x180) = 0;
  *(undefined8 *)(param_1 + 0x188) = 0;
  *(undefined8 *)(param_1 + 400) = 0;
  *(undefined8 *)(param_1 + 0x198) = 0xf;
  *(undefined1 *)(param_1 + 0x180) = 0;
  return param_1;
}

/* [VA: 0x1403e9f10 | MOBILeditForensic.exe.c:636224] */
undefined8 * FUN_1403e9f10(undefined8 *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar1 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = uVar1;
  uVar1 = param_2[3];
  param_1[2] = param_2[2];
  param_1[3] = uVar1;
  param_2[3] = 0xf;
  param_2[2] = 0;
  *(undefined1 *)param_2 = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  uVar1 = param_2[5];
  param_1[4] = param_2[4];
  param_1[5] = uVar1;
  uVar1 = param_2[7];
  param_1[6] = param_2[6];
  param_1[7] = uVar1;
  param_2[7] = 0xf;
  param_2[6] = 0;
  *(undefined1 *)(param_2 + 4) = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  uVar1 = param_2[9];
  param_1[8] = param_2[8];
  param_1[9] = uVar1;
  uVar1 = param_2[0xb];
  param_1[10] = param_2[10];
  param_1[0xb] = uVar1;
  param_2[0xb] = 0xf;
  param_2[10] = 0;
  *(undefined1 *)(param_2 + 8) = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  uVar1 = param_2[0xd];
  param_1[0xc] = param_2[0xc];
  param_1[0xd] = uVar1;
  uVar1 = param_2[0xf];
  param_1[0xe] = param_2[0xe];
  param_1[0xf] = uVar1;
  param_2[0xf] = 0xf;
  param_2[0xe] = 0;
  *(undefined1 *)(param_2 + 0xc) = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  uVar1 = param_2[0x11];
  param_1[0x10] = param_2[0x10];
  param_1[0x11] = uVar1;
  uVar1 = param_2[0x13];
  param_1[0x12] = param_2[0x12];
  param_1[0x13] = uVar1;
  param_2[0x13] = 0xf;
  param_2[0x12] = 0;
  *(undefined1 *)(param_2 + 0x10) = 0;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  uVar1 = param_2[0x15];
  param_1[0x14] = param_2[0x14];
  param_1[0x15] = uVar1;
  uVar1 = param_2[0x17];
  param_1[0x16] = param_2[0x16];
  param_1[0x17] = uVar1;
  param_2[0x16] = 0;
  param_2[0x17] = 0xf;
  *(undefined1 *)(param_2 + 0x14) = 0;
  return param_1;
}

/* [VA: 0x1403ea070 | MOBILeditForensic.exe.c:636312] */
void FUN_1403ea070(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_1[0xf]) {
    pvVar1 = (void *)param_1[0xc];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[0xf] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403ea1ac;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[0xf] = 0xf;
  param_1[0xe] = 0;
  *(undefined1 *)(param_1 + 0xc) = 0;
  if (0xf < (ulonglong)param_1[0xb]) {
    pvVar1 = (void *)param_1[8];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[0xb] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403ea1ac;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[10] = 0;
  param_1[0xb] = 0xf;
  *(undefined1 *)(param_1 + 8) = 0;
  if (0xf < (ulonglong)param_1[7]) {
    pvVar1 = (void *)param_1[4];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[7] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403ea1ac;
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
LAB_1403ea1ac:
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

/* [VA: 0x1403ea270 | MOBILeditForensic.exe.c:636371] */
void FUN_1403ea270(undefined8 *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = (longlong *)param_1[1];
  for (plVar2 = (longlong *)*param_1; plVar2 != plVar1; plVar2 = plVar2 + 0x18) {
    FUN_1403ea9f0(plVar2);
  }
  return;
}

/* [VA: 0x1403ea2b0 | MOBILeditForensic.exe.c:636386] */
void FUN_1403ea2b0(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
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
  }
  return;
}

/* [VA: 0x1403ea300 | MOBILeditForensic.exe.c:636419] */
void FUN_1403ea300(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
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
  }
  return;
}

/* [VA: 0x1403ea350 | MOBILeditForensic.exe.c:636452] */
void FUN_1403ea350(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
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
  }
  return;
}

/* [VA: 0x1403ea3a0 | MOBILeditForensic.exe.c:636485] */
void FUN_1403ea3a0(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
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
  }
  return;
}

/* [VA: 0x1403ea3f0 | MOBILeditForensic.exe.c:636518] */
void FUN_1403ea3f0(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  void *pvVar3;
  ulonglong *puVar4;
  longlong *plVar5;
  
  plVar5 = (longlong *)*param_1;
  if (plVar5 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    if (plVar5 != plVar1) {
      puVar4 = (ulonglong *)(plVar5 + 7);
      do {
        if (0xf < *puVar4) {
          pvVar2 = (void *)puVar4[-3];
          pvVar3 = pvVar2;
          if ((0xfff < *puVar4 + 1) &&
             (pvVar3 = *(void **)((longlong)pvVar2 - 8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1403ea52f;
          thunk_FUN_140e3676c(pvVar3);
        }
        puVar4[-1] = 0;
        *puVar4 = 0xf;
        *(undefined1 *)(puVar4 + -3) = 0;
        if (0xf < puVar4[-4]) {
          pvVar2 = (void *)*plVar5;
          pvVar3 = pvVar2;
          if ((0xfff < puVar4[-4] + 1) &&
             (pvVar3 = *(void **)((longlong)pvVar2 + -8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1403ea52f;
          thunk_FUN_140e3676c(pvVar3);
        }
        puVar4[-5] = 0;
        puVar4[-4] = 0xf;
        puVar4 = puVar4 + 8;
        *(undefined1 *)plVar5 = 0;
        plVar5 = plVar5 + 8;
      } while (plVar5 != plVar1);
    }
    pvVar2 = (void *)*param_1;
    pvVar3 = pvVar2;
    if ((0xfff < (param_1[2] - (longlong)pvVar2 & 0xffffffffffffffc0U)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_1403ea52f:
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

/* [VA: 0x1403ea540 | MOBILeditForensic.exe.c:636578] */
void FUN_1403ea540(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  longlong *plVar3;
  void *pvVar4;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar3 != plVar1; plVar3 = plVar3 + 0x18) {
      FUN_1403ea9f0(plVar3);
    }
    pvVar2 = (void *)*param_1;
    pvVar4 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0xc0) * 0xc0)) &&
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

/* [VA: 0x1403ea600 | MOBILeditForensic.exe.c:636610] */
void FUN_1403ea600(longlong *param_1)

{
  longlong *plVar1;
  undefined8 *puVar2;
  void *pvVar3;
  void *pvVar4;
  longlong *plVar5;
  
  plVar5 = (longlong *)*param_1;
  if (plVar5 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar5 != plVar1; plVar5 = plVar5 + 1) {
      puVar2 = (undefined8 *)*plVar5;
      if (puVar2 != (undefined8 *)0x0) {
        (**(code **)*puVar2)(puVar2,1);
      }
    }
    pvVar3 = (void *)*param_1;
    pvVar4 = pvVar3;
    if ((0xfff < (param_1[2] - (longlong)pvVar3 & 0xfffffffffffffff8U)) &&
       (pvVar4 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar4)))) {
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

/* [VA: 0x1403ea6a0 | MOBILeditForensic.exe.c:636646] */
void FUN_1403ea6a0(longlong *param_1)

{
  longlong *plVar1;
  undefined8 *puVar2;
  void *pvVar3;
  void *pvVar4;
  longlong *plVar5;
  
  plVar5 = (longlong *)*param_1;
  if (plVar5 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar5 != plVar1; plVar5 = plVar5 + 1) {
      puVar2 = (undefined8 *)*plVar5;
      if (puVar2 != (undefined8 *)0x0) {
        (**(code **)*puVar2)(puVar2,1);
      }
    }
    pvVar3 = (void *)*param_1;
    pvVar4 = pvVar3;
    if ((0xfff < (param_1[2] - (longlong)pvVar3 & 0xfffffffffffffff8U)) &&
       (pvVar4 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar4)))) {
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

/* [VA: 0x1403ea740 | MOBILeditForensic.exe.c:636682] */
void FUN_1403ea740(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x20)) {
    pvVar1 = *(void **)(param_1 + 8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x20) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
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

/* [VA: 0x1403ea7b0 | MOBILeditForensic.exe.c:636707] */
void FUN_1403ea7b0(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 0x20);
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
  }
  plVar4 = *(longlong **)(param_1 + 0x10);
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
  }
  return;
}

/* [VA: 0x1403ea840 | MOBILeditForensic.exe.c:636759] */
void FUN_1403ea840(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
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
  }
  return;
}

/* [VA: 0x1403ea890 | MOBILeditForensic.exe.c:636792] */
void FUN_1403ea890(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 8);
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
  }
  return;
}

/* [VA: 0x1403ea8e0 | MOBILeditForensic.exe.c:636825] */
void FUN_1403ea8e0(longlong *param_1)

{
  FUN_1403e9060(param_1,param_1,*(longlong **)(*param_1 + 8));
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}

/* [VA: 0x1403ea910 | MOBILeditForensic.exe.c:636835] */
void FUN_1403ea910(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x28)) {
    pvVar1 = *(void **)(param_1 + 0x10);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x28) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x28) = 0xf;
  *(undefined1 *)(param_1 + 0x10) = 0;
  return;
}

/* [VA: 0x1403ea980 | MOBILeditForensic.exe.c:636860] */
void FUN_1403ea980(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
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
  return;
}

/* [VA: 0x1403ea9f0 | MOBILeditForensic.exe.c:636885] */
void FUN_1403ea9f0(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_1[0x17]) {
    pvVar1 = (void *)param_1[0x14];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[0x17] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eabe0;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[0x17] = 0xf;
  param_1[0x16] = 0;
  *(undefined1 *)(param_1 + 0x14) = 0;
  if (0xf < (ulonglong)param_1[0x13]) {
    pvVar1 = (void *)param_1[0x10];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[0x13] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eabe0;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[0x12] = 0;
  param_1[0x13] = 0xf;
  *(undefined1 *)(param_1 + 0x10) = 0;
  if (0xf < (ulonglong)param_1[0xf]) {
    pvVar1 = (void *)param_1[0xc];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[0xf] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eabe0;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[0xe] = 0;
  param_1[0xf] = 0xf;
  *(undefined1 *)(param_1 + 0xc) = 0;
  if (0xf < (ulonglong)param_1[0xb]) {
    pvVar1 = (void *)param_1[8];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[0xb] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eabe0;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[10] = 0;
  param_1[0xb] = 0xf;
  *(undefined1 *)(param_1 + 8) = 0;
  if (0xf < (ulonglong)param_1[7]) {
    pvVar1 = (void *)param_1[4];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[7] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eabe0;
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
LAB_1403eabe0:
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

/* [VA: 0x1403eac00 | MOBILeditForensic.exe.c:636966] */
void FUN_1403eac00(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x110)) {
    pvVar1 = *(void **)(param_1 + 0xf8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x110) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eae1f;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x110) = 0xf;
  *(undefined8 *)(param_1 + 0x108) = 0;
  *(undefined1 *)(param_1 + 0xf8) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0xf0)) {
    pvVar1 = *(void **)(param_1 + 0xd8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0xf0) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eae1f;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0xe8) = 0;
  *(undefined8 *)(param_1 + 0xf0) = 0xf;
  *(undefined1 *)(param_1 + 0xd8) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0xd0)) {
    pvVar1 = *(void **)(param_1 + 0xb8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0xd0) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eae1f;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 200) = 0;
  *(undefined8 *)(param_1 + 0xd0) = 0xf;
  *(undefined1 *)(param_1 + 0xb8) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0xa8)) {
    pvVar1 = *(void **)(param_1 + 0x90);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0xa8) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eae1f;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0xa0) = 0;
  *(undefined8 *)(param_1 + 0xa8) = 0xf;
  *(undefined1 *)(param_1 + 0x90) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0x80)) {
    pvVar1 = *(void **)(param_1 + 0x68);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x80) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eae1f;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x78) = 0;
  *(undefined8 *)(param_1 + 0x80) = 0xf;
  *(undefined1 *)(param_1 + 0x68) = 0;
  FUN_1403eb050(param_1 + 0x30);
  if (0xf < *(ulonglong *)(param_1 + 0x28)) {
    pvVar1 = *(void **)(param_1 + 0x10);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x28) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_1403eae1f:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x28) = 0xf;
  *(undefined1 *)(param_1 + 0x10) = 0;
  return;
}

/* [VA: 0x1403eae30 | MOBILeditForensic.exe.c:637048] */
void FUN_1403eae30(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x98)) {
    pvVar1 = *(void **)(param_1 + 0x80);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x98) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eaf3b;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x90) = 0;
  *(undefined8 *)(param_1 + 0x98) = 0xf;
  *(undefined1 *)(param_1 + 0x80) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0x78)) {
    pvVar1 = *(void **)(param_1 + 0x60);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x78) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eaf3b;
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x70) = 0;
  *(undefined8 *)(param_1 + 0x78) = 0xf;
  *(undefined1 *)(param_1 + 0x60) = 0;
  if (0xf < *(ulonglong *)(param_1 + 0x58)) {
    pvVar1 = *(void **)(param_1 + 0x40);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x58) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_1403eaf3b:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)(param_1 + 0x50) = 0;
  *(undefined8 *)(param_1 + 0x58) = 0xf;
  *(undefined1 *)(param_1 + 0x40) = 0;
  FUN_1403eb050(param_1 + 8);
  return;
}

/* [VA: 0x1403eaf50 | MOBILeditForensic.exe.c:637097] */
void FUN_1403eaf50(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_1[0xb]) {
    pvVar1 = (void *)param_1[8];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[0xb] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eb042;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[10] = 0;
  param_1[0xb] = 0xf;
  *(undefined1 *)(param_1 + 8) = 0;
  if (0xf < (ulonglong)param_1[7]) {
    pvVar1 = (void *)param_1[4];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[7] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403eb042;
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
LAB_1403eb042:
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

/* [VA: 0x1403eb050 | MOBILeditForensic.exe.c:637145] */
void FUN_1403eb050(longlong param_1)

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

/* [VA: 0x1403eb0c0 | MOBILeditForensic.exe.c:637170] */
void FUN_1403eb0c0(longlong param_1)

{
  uint uVar1;
  undefined8 *puVar2;
  longlong lVar3;
  
  uVar1 = *(uint *)(param_1 + 0x38) & 3;
  if (uVar1 == 1) {
    puVar2 = *(undefined8 **)(param_1 + 0x30);
    lVar3 = *(longlong *)(param_1 + 0x28);
  }
  else {
    if (uVar1 != 2) {
      *(undefined8 *)(param_1 + 0x38) = 0;
      return;
    }
    puVar2 = *(undefined8 **)(param_1 + 0x30);
    lVar3 = param_1;
  }
  (*(code *)*puVar2)(lVar3);
  *(undefined8 *)(param_1 + 0x38) = 0;
  return;
}

/* [VA: 0x1403eb110 | MOBILeditForensic.exe.c:637197] */
undefined8 * FUN_1403eb110(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  undefined8 uVar5;
  longlong lVar6;
  
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  plVar4 = (longlong *)param_1[1];
  uVar5 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = uVar5;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
    return param_1;
  }
  return param_1;
}

/* [VA: 0x1403eb1a0 | MOBILeditForensic.exe.c:637241] */
undefined8 * FUN_1403eb1a0(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  undefined8 uVar5;
  longlong lVar6;
  
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  plVar4 = (longlong *)param_1[1];
  uVar5 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = uVar5;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
    return param_1;
  }
  return param_1;
}

/* [VA: 0x1403eb230 | MOBILeditForensic.exe.c:637285] */
undefined4 * FUN_1403eb230(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  *(undefined8 *)(param_1 + 6) = *(undefined8 *)(param_2 + 6);
  FUN_14030e920((longlong *)(param_1 + 8),(longlong *)(param_2 + 8));
  FUN_14030e920((longlong *)(param_1 + 0x10),(longlong *)(param_2 + 0x10));
  FUN_14030e920((longlong *)(param_1 + 0x18),(longlong *)(param_2 + 0x18));
  FUN_14030e920((longlong *)(param_1 + 0x20),(longlong *)(param_2 + 0x20));
  FUN_14030e920((longlong *)(param_1 + 0x28),(longlong *)(param_2 + 0x28));
  FUN_14030e920((longlong *)(param_1 + 0x30),(longlong *)(param_2 + 0x30));
  FUN_14030e920((longlong *)(param_1 + 0x38),(longlong *)(param_2 + 0x38));
  FUN_14030e920((longlong *)(param_1 + 0x40),(longlong *)(param_2 + 0x40));
  FUN_14030e920((longlong *)(param_1 + 0x48),(longlong *)(param_2 + 0x48));
  FUN_14030e920((longlong *)(param_1 + 0x50),(longlong *)(param_2 + 0x50));
  FUN_14030e920((longlong *)(param_1 + 0x58),(longlong *)(param_2 + 0x58));
  FUN_14030e920((longlong *)(param_1 + 0x60),(longlong *)(param_2 + 0x60));
  return param_1;
}

/* [VA: 0x1403eb350 | MOBILeditForensic.exe.c:637310] */
undefined4 * FUN_1403eb350(undefined4 *param_1,undefined4 *param_2)

{
  longlong *plVar1;
  
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  plVar1 = (longlong *)(param_2 + 8);
  *(undefined8 *)(param_1 + 6) = *(undefined8 *)(param_2 + 6);
  if ((longlong *)(param_1 + 8) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0xe)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 8),plVar1,*(size_t *)(param_2 + 0xc));
  }
  plVar1 = (longlong *)(param_2 + 0x10);
  if ((longlong *)(param_1 + 0x10) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x16)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x10),plVar1,*(size_t *)(param_2 + 0x14));
  }
  plVar1 = (longlong *)(param_2 + 0x18);
  if ((longlong *)(param_1 + 0x18) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x1e)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x18),plVar1,*(size_t *)(param_2 + 0x1c));
  }
  plVar1 = (longlong *)(param_2 + 0x20);
  if ((longlong *)(param_1 + 0x20) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x26)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x20),plVar1,*(size_t *)(param_2 + 0x24));
  }
  plVar1 = (longlong *)(param_2 + 0x28);
  if ((longlong *)(param_1 + 0x28) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x2e)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x28),plVar1,*(size_t *)(param_2 + 0x2c));
  }
  plVar1 = (longlong *)(param_2 + 0x30);
  if ((longlong *)(param_1 + 0x30) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x36)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x30),plVar1,*(size_t *)(param_2 + 0x34));
  }
  plVar1 = (longlong *)(param_2 + 0x38);
  if ((longlong *)(param_1 + 0x38) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x3e)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x38),plVar1,*(size_t *)(param_2 + 0x3c));
  }
  plVar1 = (longlong *)(param_2 + 0x40);
  if ((longlong *)(param_1 + 0x40) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x46)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x40),plVar1,*(size_t *)(param_2 + 0x44));
  }
  plVar1 = (longlong *)(param_2 + 0x48);
  if ((longlong *)(param_1 + 0x48) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x4e)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x48),plVar1,*(size_t *)(param_2 + 0x4c));
  }
  plVar1 = (longlong *)(param_2 + 0x50);
  if ((longlong *)(param_1 + 0x50) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x56)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x50),plVar1,*(size_t *)(param_2 + 0x54));
  }
  plVar1 = (longlong *)(param_2 + 0x58);
  if ((longlong *)(param_1 + 0x58) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x5e)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x58),plVar1,*(size_t *)(param_2 + 0x5c));
  }
  plVar1 = (longlong *)(param_2 + 0x60);
  if ((longlong *)(param_1 + 0x60) != plVar1) {
    if (0xf < *(ulonglong *)(param_2 + 0x66)) {
      plVar1 = (longlong *)*plVar1;
    }
    FUN_140295800((longlong *)(param_1 + 0x60),plVar1,*(size_t *)(param_2 + 100));
  }
  return param_1;
}

/* [VA: 0x1403eb550 | MOBILeditForensic.exe.c:637409] */
QMapNodeBase * FUN_1403eb550(longlong *param_1,uint *param_2)

{
  uint uVar1;
  QMapDataBase *pQVar2;
  QMapNodeBase *pQVar3;
  QMapNodeBase *pQVar4;
  undefined4 *puVar5;
  QMapNodeBase *pQVar6;
  QMapNodeBase *pQVar7;
  bool bVar8;
  QMapDataBase *pQVar9;
  undefined1 local_1a8 [416];
  
  FUN_1403edee0(param_1);
  pQVar6 = (QMapNodeBase *)0x0;
  if (*(QMapNodeBase **)(*param_1 + 0x10) == (QMapNodeBase *)0x0) {
LAB_1403eb5aa:
    pQVar7 = pQVar6;
  }
  else {
    pQVar3 = *(QMapNodeBase **)(*param_1 + 0x10);
    pQVar7 = pQVar6;
    do {
      if (*(uint *)(pQVar3 + 0x18) < *param_2) {
        pQVar4 = *(QMapNodeBase **)(pQVar3 + 0x10);
      }
      else {
        pQVar4 = *(QMapNodeBase **)(pQVar3 + 8);
        pQVar7 = pQVar3;
      }
      pQVar3 = pQVar4;
    } while (pQVar4 != (QMapNodeBase *)0x0);
    if ((pQVar7 == (QMapNodeBase *)0x0) || (*param_2 < *(uint *)(pQVar7 + 0x18)))
    goto LAB_1403eb5aa;
  }
  if (pQVar7 != (QMapNodeBase *)0x0) goto LAB_1403eb653;
  memset(local_1a8,0,0x1a0);
  puVar5 = (undefined4 *)FUN_1403e9da0((longlong)local_1a8);
  FUN_1403edee0(param_1);
  pQVar2 = (QMapDataBase *)*param_1;
  pQVar9 = pQVar2 + 8;
  bVar8 = true;
  if (*(QMapNodeBase **)(pQVar2 + 0x10) == (QMapNodeBase *)0x0) {
LAB_1403eb629:
    pQVar6 = FUN_1403edc40(pQVar2,param_2,puVar5,(QMapNodeBase *)pQVar9,bVar8);
  }
  else {
    uVar1 = *param_2;
    pQVar7 = *(QMapNodeBase **)(pQVar2 + 0x10);
    do {
      pQVar9 = (QMapDataBase *)pQVar7;
      if (*(uint *)(pQVar9 + 0x18) < uVar1) {
        pQVar7 = *(QMapNodeBase **)(pQVar9 + 0x10);
      }
      else {
        pQVar7 = *(QMapNodeBase **)(pQVar9 + 8);
        pQVar6 = (QMapNodeBase *)pQVar9;
      }
      bVar8 = *(uint *)(pQVar9 + 0x18) >= uVar1;
    } while (pQVar7 != (QMapNodeBase *)0x0);
    if ((pQVar6 == (QMapNodeBase *)0x0) || (uVar1 < *(uint *)(pQVar6 + 0x18))) goto LAB_1403eb629;
    FUN_1403eb350((undefined4 *)(pQVar6 + 0x20),puVar5);
  }
  FUN_1403a0ce0((longlong)local_1a8);
  pQVar7 = pQVar6;
LAB_1403eb653:
  return pQVar7 + 0x20;
}

/* [VA: 0x1403eb670 | MOBILeditForensic.exe.c:637481] */
undefined8 * FUN_1403eb670(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb6a0 | MOBILeditForensic.exe.c:637493] */
undefined8 * FUN_1403eb6a0(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb6d0 | MOBILeditForensic.exe.c:637505] */
undefined8 * FUN_1403eb6d0(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb700 | MOBILeditForensic.exe.c:637517] */
undefined8 * FUN_1403eb700(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb730 | MOBILeditForensic.exe.c:637529] */
undefined8 * FUN_1403eb730(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb760 | MOBILeditForensic.exe.c:637541] */
undefined8 * FUN_1403eb760(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb790 | MOBILeditForensic.exe.c:637553] */
undefined8 * FUN_1403eb790(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb7c0 | MOBILeditForensic.exe.c:637565] */
undefined8 * FUN_1403eb7c0(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb7f0 | MOBILeditForensic.exe.c:637577] */
undefined8 * FUN_1403eb7f0(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb820 | MOBILeditForensic.exe.c:637589] */
undefined8 * FUN_1403eb820(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb850 | MOBILeditForensic.exe.c:637601] */
undefined8 * FUN_1403eb850(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb880 | MOBILeditForensic.exe.c:637613] */
undefined8 * FUN_1403eb880(undefined8 *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = (longlong *)param_1[8];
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
  }
  plVar4 = (longlong *)param_1[6];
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
  }
  plVar4 = (longlong *)param_1[4];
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
  }
  plVar4 = (longlong *)param_1[2];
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
  }
  piVar2 = (int *)*param_1;
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_1403eb987;
    LOCK();
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403eb987;
  }
  FUN_1403edd80((QMapDataBase *)*param_1);
LAB_1403eb987:
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eb9c0 | MOBILeditForensic.exe.c:637717] */
void * FUN_1403eb9c0(void *param_1,uint param_2)

{
  FUN_1403ea600((longlong *)((longlong)param_1 + 0x40));
  FUN_1403ea6a0((longlong *)((longlong)param_1 + 0x28));
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403eba10 | MOBILeditForensic.exe.c:637731] */
void * FUN_1403eba10(void *param_1,uint param_2)

{
  void *pvVar1;
  undefined8 *puVar2;
  void *pvVar3;
  
  if (0xf < *(ulonglong *)((longlong)param_1 + 0x48)) {
    pvVar1 = *(void **)((longlong)param_1 + 0x30);
    pvVar3 = pvVar1;
    if ((0xfff < *(ulonglong *)((longlong)param_1 + 0x48) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)param_1 + 0x40) = 0;
  *(undefined8 *)((longlong)param_1 + 0x48) = 0xf;
  *(undefined1 *)((longlong)param_1 + 0x30) = 0;
  puVar2 = *(undefined8 **)((longlong)param_1 + 0x28);
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403ebab0 | MOBILeditForensic.exe.c:637765] */
void * FUN_1403ebab0(void *param_1,uint param_2)

{
  FUN_1403ea740((longlong)param_1 + 0x68);
  QByteArray::~QByteArray((QByteArray *)((longlong)param_1 + 0x60));
  QByteArray::~QByteArray((QByteArray *)((longlong)param_1 + 0x58));
  FUN_1403ea600((longlong *)((longlong)param_1 + 0x40));
  FUN_1403ea6a0((longlong *)((longlong)param_1 + 0x28));
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403ebb20 | MOBILeditForensic.exe.c:637782] */
void * FUN_1403ebb20(void *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)((longlong)param_1 + 0x48)) {
    pvVar1 = *(void **)((longlong)param_1 + 0x30);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)((longlong)param_1 + 0x48) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)((longlong)param_1 + 0x40) = 0;
  *(undefined8 *)((longlong)param_1 + 0x48) = 0xf;
  *(undefined1 *)((longlong)param_1 + 0x30) = 0;
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403ebbb0 | MOBILeditForensic.exe.c:637811] */
void * FUN_1403ebbb0(void *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  FUN_14030e8b0((longlong *)((longlong)param_1 + 0x48));
  if (0xf < *(ulonglong *)((longlong)param_1 + 0x40)) {
    pvVar1 = *(void **)((longlong)param_1 + 0x28);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)((longlong)param_1 + 0x40) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)((longlong)param_1 + 0x38) = 0;
  *(undefined8 *)((longlong)param_1 + 0x40) = 0xf;
  *(undefined1 *)((longlong)param_1 + 0x28) = 0;
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403ebc50 | MOBILeditForensic.exe.c:637841] */
void * FUN_1403ebc50(void *param_1,uint param_2)

{
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403ebc90 | MOBILeditForensic.exe.c:637853] */
void * FUN_1403ebc90(void *param_1,uint param_2)

{
  QByteArray::~QByteArray((QByteArray *)((longlong)param_1 + 0x88));
  FUN_1403ea740((longlong)param_1 + 0x58);
  FUN_1403ea600((longlong *)((longlong)param_1 + 0x40));
  FUN_1403ea6a0((longlong *)((longlong)param_1 + 0x28));
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403ebcf0 | MOBILeditForensic.exe.c:637869] */
void * FUN_1403ebcf0(void *param_1,uint param_2)

{
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403ebd30 | MOBILeditForensic.exe.c:637881] */
void * FUN_1403ebd30(void *param_1,uint param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  longlong lVar6;
  
  puVar4 = *(undefined8 **)((longlong)param_1 + 0x38);
  if (puVar4 != (undefined8 *)0x0) {
    (**(code **)*puVar4)(puVar4,1);
  }
  plVar5 = *(longlong **)((longlong)param_1 + 0x30);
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
  FUN_1403ea7b0((longlong)param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403ebdd0 | MOBILeditForensic.exe.c:637923] */
void FUN_1403ebdd0(longlong *param_1,longlong param_2,longlong param_3,longlong param_4)

{
  longlong *plVar1;
  void *pvVar2;
  longlong *plVar3;
  void *pvVar4;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar3 != plVar1; plVar3 = plVar3 + 0x18) {
      FUN_1403ea9f0(plVar3);
    }
    pvVar2 = (void *)*param_1;
    pvVar4 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0xc0) * 0xc0)) &&
       (pvVar4 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  *param_1 = param_2;
  param_1[1] = param_3 * 0xc0 + param_2;
  param_1[2] = param_4 * 0xc0 + param_2;
  return;
}

/* [VA: 0x1403ebeb0 | MOBILeditForensic.exe.c:637955] */
void FUN_1403ebeb0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebebd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebed0 | MOBILeditForensic.exe.c:637969] */
void FUN_1403ebed0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebedd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebef0 | MOBILeditForensic.exe.c:637983] */
void FUN_1403ebef0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebefd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebf10 | MOBILeditForensic.exe.c:637997] */
void FUN_1403ebf10(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebf1d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebf30 | MOBILeditForensic.exe.c:638011] */
void FUN_1403ebf30(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebf3d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebf50 | MOBILeditForensic.exe.c:638025] */
void FUN_1403ebf50(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebf5d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebf70 | MOBILeditForensic.exe.c:638039] */
void FUN_1403ebf70(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebf7d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebf90 | MOBILeditForensic.exe.c:638053] */
void FUN_1403ebf90(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebf9d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebfb0 | MOBILeditForensic.exe.c:638067] */
void FUN_1403ebfb0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebfbd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebfd0 | MOBILeditForensic.exe.c:638081] */
void FUN_1403ebfd0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebfdd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ebff0 | MOBILeditForensic.exe.c:638095] */
void FUN_1403ebff0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403ebffd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403ec010 | MOBILeditForensic.exe.c:638109] */
void FUN_1403ec010(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec01a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec020 | MOBILeditForensic.exe.c:638120] */
void FUN_1403ec020(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec02a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec030 | MOBILeditForensic.exe.c:638131] */
void FUN_1403ec030(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec03a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec040 | MOBILeditForensic.exe.c:638142] */
void FUN_1403ec040(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 0x18);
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
  }
  return;
}

/* [VA: 0x1403ec090 | MOBILeditForensic.exe.c:638175] */
void FUN_1403ec090(longlong param_1)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  QMapDataBase *this;
  
  iVar2 = *(int *)(*(longlong *)(param_1 + 0x28) + 0x10);
  if (iVar2 != 0) {
    if (iVar2 == -1) goto LAB_1403ec0cf;
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x28) + 0x10);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403ec0cf;
  }
  QHashData::free_helper(*(QHashData **)(param_1 + 0x28),(_func_void_Node_ptr *)&LAB_1403edd00);
LAB_1403ec0cf:
  plVar3 = *(longlong **)(param_1 + 0x20);
  if (plVar3 != (longlong *)0x0) {
    LOCK();
    piVar1 = (int *)((longlong)plVar3 + 0xc);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      (**(code **)(*plVar3 + 8))();
    }
  }
  piVar1 = *(int **)(param_1 + 0x10);
  if (*piVar1 != 0) {
    if (*piVar1 == -1) {
      return;
    }
    LOCK();
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 != 1) {
      return;
    }
  }
  this = *(QMapDataBase **)(param_1 + 0x10);
  if (*(longlong *)(this + 0x10) != 0) {
    FUN_1403eddf0(*(longlong *)(this + 0x10));
    QMapDataBase::freeTree(this,*(QMapNodeBase **)(this + 0x10),8);
  }
  QMapDataBase::freeData(this);
  return;
}

/* [VA: 0x1403ec140 | MOBILeditForensic.exe.c:638230] */
void FUN_1403ec140(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec14a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec150 | MOBILeditForensic.exe.c:638241] */
void FUN_1403ec150(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec15a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec160 | MOBILeditForensic.exe.c:638252] */
void FUN_1403ec160(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec16a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec170 | MOBILeditForensic.exe.c:638263] */
void FUN_1403ec170(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec17a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec180 | MOBILeditForensic.exe.c:638274] */
void FUN_1403ec180(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec18a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec190 | MOBILeditForensic.exe.c:638285] */
void FUN_1403ec190(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403ec19a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}

/* [VA: 0x1403ec1a0 | MOBILeditForensic.exe.c:638296] */
void FUN_1403ec1a0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x1403ec1c0 | MOBILeditForensic.exe.c:638305] */
void FUN_1403ec1c0(longlong param_1,uint param_2,longlong **param_3,uint *param_4,longlong *param_5,
                  undefined8 param_6,longlong param_7)

{
  int *piVar1;
  bool bVar2;
  undefined8 local_18;
  undefined8 uStack_10;
  
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *(undefined8 *)(param_1 + 0x28);
  uStack_10 = *(undefined8 *)(param_1 + 0x30);
  bVar2 = FUN_140443c20((longlong *)(param_1 + 0x38),&local_18,param_3,(longlong *)param_4);
  if (bVar2) {
    FUN_140440a10(*(undefined8 **)(param_1 + 0x38),param_2,param_3,param_4,param_5,param_6,param_7);
  }
  return;
}

/* [VA: 0x1403ec270 | MOBILeditForensic.exe.c:638331] */
void FUN_1403ec270(longlong param_1,longlong **param_2,uint *param_3,longlong *param_4,
                  undefined8 param_5,longlong param_6)

{
  int *piVar1;
  bool bVar2;
  undefined8 local_18;
  undefined8 uStack_10;
  
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *(undefined8 *)(param_1 + 0x28);
  uStack_10 = *(undefined8 *)(param_1 + 0x30);
  bVar2 = FUN_140443c20((longlong *)(param_1 + 0x38),&local_18,param_3,param_4);
  if (bVar2) {
    FUN_140440a10(*(undefined8 **)(param_1 + 0x38),0,param_2,param_3,param_4,param_5,param_6);
  }
  return;
}

/* [VA: 0x1403ec310 | MOBILeditForensic.exe.c:638357] */
undefined * FUN_1403ec310(longlong *param_1,uint param_2)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  undefined *puVar4;
  
  if (*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) + 0x74
              ) < DAT_143665f70) {
    FUN_140e3681c(&DAT_143665f70);
    if (DAT_143665f70 == -1) {
      FUN_140413410((undefined4 *)&DAT_143665dd0);
      atexit((_func_5014 *)&LAB_1418c40d0);
      _Init_thread_footer(&DAT_143665f70);
    }
  }
  lVar2 = *(longlong *)(*param_1 + 0x10);
  puVar4 = &DAT_143665dd0;
  if (lVar2 != 0) {
    lVar1 = 0;
    do {
      if (*(uint *)(lVar2 + 0x18) < param_2) {
        lVar3 = *(longlong *)(lVar2 + 0x10);
      }
      else {
        lVar3 = *(longlong *)(lVar2 + 8);
        lVar1 = lVar2;
      }
      lVar2 = lVar3;
    } while (lVar3 != 0);
    if (((lVar1 != 0) && (*(uint *)(lVar1 + 0x18) <= param_2)) && (lVar1 != *param_1 + 8)) {
      puVar4 = (undefined *)(lVar1 + 0x20);
    }
  }
  return puVar4;
}

/* [VA: 0x1403ec3e0 | MOBILeditForensic.exe.c:638397] */
longlong * FUN_1403ec3e0(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 *param_4)

{
  int *piVar1;
  ulonglong *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  longlong lVar5;
  longlong *plVar6;
  bool bVar7;
  longlong *plVar8;
  longlong *plVar9;
  undefined8 uVar10;
  void *pvVar11;
  ulonglong *puVar12;
  void *pvVar13;
  ulonglong *puVar14;
  int iVar15;
  undefined8 *puVar16;
  undefined8 *puVar17;
  ulonglong *local_180;
  ulonglong *local_178;
  longlong local_170;
  longlong *local_168;
  longlong *plStack_160;
  longlong local_158;
  undefined1 local_150;
  undefined7 uStack_14f;
  undefined8 local_140;
  ulonglong local_138;
  longlong *local_130;
  longlong *plStack_128;
  longlong local_120;
  undefined8 local_118;
  longlong *local_110;
  void *local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  ulonglong local_f0;
  void *local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  ulonglong local_d0;
  void *local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  ulonglong local_b0;
  void *local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  ulonglong local_90;
  void *local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  ulonglong local_70;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong local_50;
  
  iVar15 = (int)param_3;
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_168 = *(longlong **)(param_1 + 0x28);
  plStack_160 = *(longlong **)(param_1 + 0x30);
  puVar16 = param_4;
  FUN_14044b9a0(&local_118,&local_168);
  plVar8 = FUN_14041a850(*(longlong **)(param_1 + 0x18),(longlong *)&local_180,param_3,puVar16);
  FUN_1403efa70((longlong *)&local_130,iVar15 == 0,plVar8);
  puVar12 = local_178;
  if (local_180 != (ulonglong *)0x0) {
    if (local_180 != local_178) {
      puVar14 = local_180 + 7;
      do {
        if (0xf < *puVar14) {
          pvVar13 = (void *)puVar14[-3];
          pvVar11 = pvVar13;
          if ((0xfff < *puVar14 + 1) &&
             (pvVar11 = *(void **)((longlong)pvVar13 - 8),
             0x1f < (ulonglong)((longlong)pvVar13 + (-8 - (longlong)pvVar11)))) goto LAB_1403ec583;
          thunk_FUN_140e3676c(pvVar11);
        }
        puVar14[-1] = 0;
        *puVar14 = 0xf;
        *(undefined1 *)(puVar14 + -3) = 0;
        if (0xf < puVar14[-4]) {
          pvVar13 = (void *)puVar14[-7];
          pvVar11 = pvVar13;
          if ((0xfff < puVar14[-4] + 1) &&
             (pvVar11 = *(void **)((longlong)pvVar13 - 8),
             0x1f < (ulonglong)((longlong)pvVar13 + (-8 - (longlong)pvVar11)))) goto LAB_1403ec583;
          thunk_FUN_140e3676c(pvVar11);
        }
        puVar14[-5] = 0;
        puVar14[-4] = 0xf;
        *(undefined1 *)(puVar14 + -7) = 0;
        puVar2 = puVar14 + 1;
        puVar14 = puVar14 + 8;
      } while (puVar2 != puVar12);
    }
    puVar12 = local_180;
    if ((0xfff < (local_170 - (longlong)local_180 & 0xffffffffffffffc0U)) &&
       (puVar12 = (ulonglong *)local_180[-1],
       0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar12)))) {
LAB_1403ec583:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar12);
  }
  plVar6 = plStack_128;
  puVar17 = (undefined8 *)(param_1 + 0x18);
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  plVar8 = local_130;
  do {
    if (plVar8 == plVar6) {
      if (local_130 != (longlong *)0x0) {
        FUN_14030de00(local_130,plStack_128);
        plVar8 = local_130;
        if ((0xfff < (local_120 - (longlong)local_130 & 0xffffffffffffffe0U)) &&
           (plVar8 = (longlong *)local_130[-1],
           0x1f < (ulonglong)((longlong)local_130 + (-8 - (longlong)plVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(plVar8);
        local_130 = (longlong *)0x0;
        plStack_128 = (longlong *)0x0;
        local_120 = 0;
      }
      if (local_110 != (longlong *)0x0) {
        LOCK();
        plVar8 = local_110 + 1;
        lVar5 = *plVar8;
        *(int *)plVar8 = (int)*plVar8 + -1;
        UNLOCK();
        if ((int)lVar5 == 1) {
          (**(code **)*local_110)(local_110);
          LOCK();
          piVar1 = (int *)((longlong)local_110 + 0xc);
          iVar15 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar15 == 1) {
            (**(code **)(*local_110 + 8))(local_110);
          }
        }
      }
      return param_2;
    }
    uStack_100 = 0;
    local_f8 = 0;
    local_f0 = 0xf;
    local_108 = (void *)0x0;
    uStack_e0 = 0;
    local_d8 = 0;
    local_d0 = 0xf;
    local_e8 = (void *)0x0;
    uStack_c0 = 0;
    local_b8 = 0;
    local_b0 = 0xf;
    local_c8 = (void *)0x0;
    uStack_a0 = 0;
    local_98 = 0;
    local_90 = 0xf;
    local_a8 = (void *)0x0;
    uStack_80 = 0;
    local_78 = 0;
    local_70 = 0xf;
    local_88 = (void *)0x0;
    uStack_60 = 0;
    local_58 = 0;
    local_50 = 0xf;
    local_68 = (void *)0x0;
    if (iVar15 == 0) {
      FUN_1403878f0((undefined8 *)&local_150,plVar8,"/vold/metadata_encryption/key");
      plVar9 = FUN_14041a3c0((longlong *)*puVar17,(longlong *)&local_180);
      if ((*plVar9 == plVar9[1]) ||
         (uVar10 = FUN_14044ffc0(&local_118,&local_108,(undefined8 *)&local_150,puVar16),
         (char)uVar10 == '\0')) {
        bVar7 = false;
      }
      else {
        bVar7 = true;
      }
      if (local_180 != (ulonglong *)0x0) {
        FUN_14030de00((longlong *)local_180,(longlong *)local_178);
        puVar12 = local_180;
        if ((0xfff < (local_170 - (longlong)local_180 & 0xffffffffffffffe0U)) &&
           (puVar12 = (ulonglong *)local_180[-1],
           0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar12)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(puVar12);
      }
      if (bVar7) {
        puVar3 = (undefined8 *)param_2[1];
        if (puVar3 == (undefined8 *)param_2[2]) {
          FUN_1403e8e20(param_2,puVar3,&local_108);
        }
        else {
          FUN_1403e9f10(puVar3,&local_108);
          param_2[1] = param_2[1] + 0xc0;
        }
      }
      if (local_138 < 0x10) goto LAB_1403ecbcf;
      plVar4 = (longlong *)CONCAT71(uStack_14f,local_150);
      plVar9 = plVar4;
      if ((0xfff < local_138 + 1) &&
         (plVar9 = (longlong *)plVar4[-1], 0x1f < (ulonglong)((longlong)plVar4 + (-8 - plVar4[-1])))
         ) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
LAB_1403ecbc4:
      thunk_FUN_140e3676c(plVar9);
    }
    else if (iVar15 == 1) {
      FUN_1403878f0((undefined8 *)&local_150,plVar8,"/unencrypted/key");
      plVar9 = FUN_14041a3c0((longlong *)*puVar17,(longlong *)&local_180);
      if ((*plVar9 == plVar9[1]) ||
         (bVar7 = FUN_14044f0f0(&local_118,&local_108,(undefined8 *)&local_150,puVar16), !bVar7)) {
        bVar7 = false;
      }
      else {
        bVar7 = true;
      }
      if (local_180 != (ulonglong *)0x0) {
        FUN_14030de00((longlong *)local_180,(longlong *)local_178);
        puVar12 = local_180;
        if ((0xfff < (local_170 - (longlong)local_180 & 0xffffffffffffffe0U)) &&
           (puVar12 = (ulonglong *)local_180[-1],
           0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar12)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(puVar12);
      }
      if (bVar7) {
        puVar3 = (undefined8 *)param_2[1];
        if (puVar3 == (undefined8 *)param_2[2]) {
          FUN_1403e8e20(param_2,puVar3,&local_108);
        }
        else {
          FUN_1403e9f10(puVar3,&local_108);
          param_2[1] = param_2[1] + 0xc0;
        }
      }
      if (0xf < local_138) {
        plVar4 = (longlong *)CONCAT71(uStack_14f,local_150);
        plVar9 = plVar4;
        if ((0xfff < local_138 + 1) &&
           (plVar9 = (longlong *)plVar4[-1],
           0x1f < (ulonglong)((longlong)plVar4 + (-8 - plVar4[-1])))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        goto LAB_1403ecbc4;
      }
    }
    else if (iVar15 == 2) {
      local_168 = (longlong *)0x0;
      plStack_160 = (longlong *)0x0;
      local_158 = 0;
      FUN_1403878f0((undefined8 *)&local_150,plVar8,"/misc/vold/user_keys");
      plVar9 = FUN_14041a3c0((longlong *)*puVar17,(longlong *)&local_180);
      if ((*plVar9 == plVar9[1]) ||
         (bVar7 = FUN_14044f190(&local_118,(longlong *)&local_168,(undefined8 *)&local_150,puVar16),
         !bVar7)) {
        bVar7 = false;
      }
      else {
        bVar7 = true;
      }
      if (local_180 != (ulonglong *)0x0) {
        FUN_14030de00((longlong *)local_180,(longlong *)local_178);
        puVar12 = local_180;
        if ((0xfff < (local_170 - (longlong)local_180 & 0xffffffffffffffe0U)) &&
           (puVar12 = (ulonglong *)local_180[-1],
           0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)puVar12)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(puVar12);
      }
      if (bVar7) {
        FUN_1403e89b0(param_2,(longlong)local_168,
                      ((longlong)plStack_160 - (longlong)local_168) / 0xc0);
      }
      if (0xf < local_138) {
        pvVar11 = (void *)CONCAT71(uStack_14f,local_150);
        pvVar13 = pvVar11;
        if ((0xfff < local_138 + 1) &&
           (pvVar13 = *(void **)((longlong)pvVar11 + -8),
           0x1f < (ulonglong)((longlong)pvVar11 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar13);
      }
      plVar4 = plStack_160;
      local_140 = 0;
      local_138 = 0xf;
      local_150 = 0;
      plVar9 = local_168;
      if (local_168 != (longlong *)0x0) {
        for (; plVar9 != plVar4; plVar9 = plVar9 + 0x18) {
          FUN_1403ea9f0(plVar9);
        }
        plVar9 = local_168;
        if ((0xfff < (ulonglong)(((local_158 - (longlong)local_168) / 0xc0) * 0xc0)) &&
           (plVar9 = (longlong *)local_168[-1],
           0x1f < (ulonglong)((longlong)local_168 + (-8 - (longlong)plVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        goto LAB_1403ecbc4;
      }
    }
    else if (iVar15 == 3) {
      FUN_1403878f0((undefined8 *)&local_150,plVar8,"/misc/vold/user_keys");
      plVar9 = FUN_14041a3c0((longlong *)*puVar17,(longlong *)&local_168);
      if (*plVar9 == plVar9[1]) {
LAB_1403ec6b6:
        bVar7 = false;
      }
      else {
        puVar16 = (undefined8 *)&local_150;
        uVar10 = FUN_1404524a0(&local_118,&local_108,(uint)param_4,puVar16);
        if ((char)uVar10 == '\0') goto LAB_1403ec6b6;
        bVar7 = true;
      }
      if (local_168 != (longlong *)0x0) {
        FUN_14030de00(local_168,plStack_160);
        plVar9 = local_168;
        if ((0xfff < (local_158 - (longlong)local_168 & 0xffffffffffffffe0U)) &&
           (plVar9 = (longlong *)local_168[-1],
           0x1f < (ulonglong)((longlong)local_168 + (-8 - (longlong)plVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(plVar9);
      }
      if (bVar7) {
        puVar3 = (undefined8 *)param_2[1];
        if (puVar3 == (undefined8 *)param_2[2]) {
          FUN_1403e8e20(param_2,puVar3,&local_108);
        }
        else {
          FUN_1403e9f10(puVar3,&local_108);
          param_2[1] = param_2[1] + 0xc0;
        }
      }
      if (0xf < local_138) {
        plVar4 = (longlong *)CONCAT71(uStack_14f,local_150);
        plVar9 = plVar4;
        if ((0xfff < local_138 + 1) &&
           (plVar9 = (longlong *)plVar4[-1],
           0x1f < (ulonglong)((longlong)plVar4 + (-8 - plVar4[-1])))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        goto LAB_1403ecbc4;
      }
    }
LAB_1403ecbcf:
    if (0xf < local_50) {
      pvVar13 = local_68;
      if ((0xfff < local_50 + 1) &&
         (pvVar13 = *(void **)((longlong)local_68 + -8),
         0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar13)))) goto LAB_1403ecdd8;
      thunk_FUN_140e3676c(pvVar13);
    }
    local_58 = 0;
    local_50 = 0xf;
    local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
    if (0xf < local_70) {
      pvVar13 = local_88;
      if ((0xfff < local_70 + 1) &&
         (pvVar13 = *(void **)((longlong)local_88 + -8),
         0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar13)))) goto LAB_1403ecdd8;
      thunk_FUN_140e3676c(pvVar13);
    }
    local_78 = 0;
    local_70 = 0xf;
    local_88 = (void *)((ulonglong)local_88 & 0xffffffffffffff00);
    if (0xf < local_90) {
      pvVar13 = local_a8;
      if ((0xfff < local_90 + 1) &&
         (pvVar13 = *(void **)((longlong)local_a8 + -8),
         0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)pvVar13)))) goto LAB_1403ecdd8;
      thunk_FUN_140e3676c(pvVar13);
    }
    local_98 = 0;
    local_90 = 0xf;
    local_a8 = (void *)((ulonglong)local_a8 & 0xffffffffffffff00);
    if (0xf < local_b0) {
      pvVar13 = local_c8;
      if ((0xfff < local_b0 + 1) &&
         (pvVar13 = *(void **)((longlong)local_c8 + -8),
         0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pvVar13)))) goto LAB_1403ecdd8;
      thunk_FUN_140e3676c(pvVar13);
    }
    local_b8 = 0;
    local_b0 = 0xf;
    local_c8 = (void *)((ulonglong)local_c8 & 0xffffffffffffff00);
    if (0xf < local_d0) {
      pvVar13 = local_e8;
      if ((0xfff < local_d0 + 1) &&
         (pvVar13 = *(void **)((longlong)local_e8 + -8),
         0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar13)))) goto LAB_1403ecdd8;
      thunk_FUN_140e3676c(pvVar13);
    }
    local_d8 = 0;
    local_d0 = 0xf;
    local_e8 = (void *)((ulonglong)local_e8 & 0xffffffffffffff00);
    if (0xf < local_f0) {
      pvVar13 = local_108;
      if ((0xfff < local_f0 + 1) &&
         (pvVar13 = *(void **)((longlong)local_108 + -8),
         0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pvVar13)))) {
LAB_1403ecdd8:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar13);
    }
    plVar8 = plVar8 + 4;
  } while( true );
}

/* [VA: 0x1403ecea0 | MOBILeditForensic.exe.c:638837] */
QMapNodeBase * FUN_1403ecea0(Color *param_1,QMapDataBase *param_2)

{
  QMapNodeBase *this;
  QMapNodeBase *pQVar1;
  
  this = FUN_1403edc40(param_2,param_1 + 6,param_1 + 8,(QMapNodeBase *)0x0,false);
  QMapNodeBase::setColor(this,*param_1 & 1);
  if (*(Color **)(param_1 + 2) == (Color *)0x0) {
    *(undefined8 *)(this + 8) = 0;
  }
  else {
    pQVar1 = FUN_1403ecea0(*(Color **)(param_1 + 2),param_2);
    *(QMapNodeBase **)(this + 8) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
  }
  if (*(Color **)(param_1 + 4) != (Color *)0x0) {
    pQVar1 = FUN_1403ecea0(*(Color **)(param_1 + 4),param_2);
    *(QMapNodeBase **)(this + 0x10) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
    return this;
  }
  *(undefined8 *)(this + 0x10) = 0;
  return this;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] AndroidDecrypt::initAndDetectTee (VA: 0x1403ecf60)
 * Original Unit : AndroidDecrypt.cpp
 * Source Line   : MOBILeditForensic.exe.c:638865
 * REA Evidence  : ev_ac97f7576765be9f3ce23e54cf140114a2227bf884088a71531f0ecd309e4157
 * Role          : Initializes REE + auto-selects among 7 hardware TEE emulators (TrustedCore, Soter, T6, Kinibi, Fuchsia, UnisocTrustOs, Teegris)
 * ========================================================================== */
// WARNING: Type propagation algorithm not settling

undefined8 * FUN_1403ecf60(undefined8 *param_1,longlong *param_2)

{
  int *piVar1;
  longlong ****pppplVar2;
  longlong ***ppplVar3;
  longlong ***ppplVar4;
  char cVar5;
  int iVar6;
  longlong lVar7;
  undefined8 *puVar8;
  longlong ****pppplVar9;
  longlong ****pppplVar10;
  longlong ****pppplVar11;
  undefined8 uVar12;
  longlong ****pppplVar13;
  longlong *plVar14;
  longlong *plVar15;
  longlong ****pppplVar16;
  longlong ****pppplVar17;
  longlong ****pppplVar18;
  longlong ****local_res18;
  longlong *local_res20;
  longlong ****local_c8;
  longlong ****pppplStack_c0;
  longlong ****local_b8;
  longlong ****pppplStack_b0;
  longlong ****local_a8;
  longlong ****local_a0;
  longlong ****local_98;
  longlong ****pppplStack_90;
  longlong ****local_88;
  longlong ****pppplStack_80;
  longlong ****local_70;
  longlong ****local_68;
  longlong ****local_60;
  longlong ****local_58;
  
  pppplVar13 = (longlong ****)0x0;
  local_res20 = param_2;
  lVar7 = FUN_14019fd10(param_2);
  FUN_1403a7890(lVar7,&local_88);
  if (local_88 == (longlong ****)0x0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,99);
    QTextStream::operator<<
              ((QTextStream *)*puVar8,"Cannot create android decrypt without crypto engine");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    *param_1 = 0;
    if (pppplStack_80 != (longlong ****)0x0) {
      LOCK();
      pppplVar13 = pppplStack_80 + 1;
      iVar6 = *(int *)pppplVar13;
      *(int *)pppplVar13 = *(int *)pppplVar13 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        pppplVar13 = pppplStack_80;
        (*(code *)**pppplStack_80)();
        LOCK();
        piVar1 = (int *)((longlong)pppplStack_80 + 0xc);
        iVar6 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        local_res18 = pppplVar13;
        if (iVar6 == 1) {
          (*(code *)(*pppplStack_80)[1])();
          local_res18 = pppplStack_80;
        }
      }
    }
    plVar15 = (longlong *)param_2[1];
    if (plVar15 == (longlong *)0x0) {
      return local_res18;
    }
    LOCK();
    plVar14 = plVar15 + 1;
    lVar7 = *plVar14;
    *(int *)plVar14 = (int)*plVar14 + -1;
    UNLOCK();
    if ((int)lVar7 != 1) {
      return local_res18;
    }
    plVar14 = plVar15;
    (**(code **)*plVar15)();
    LOCK();
    piVar1 = (int *)((longlong)plVar15 + 0xc);
    iVar6 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar6 != 1) {
      return plVar14;
    }
    (**(code **)(*plVar15 + 8))();
    return plVar15;
  }
  pppplVar9 = (longlong ****)FUN_140e361a4(0x20);
  pppplVar17 = pppplVar13;
  local_res18 = pppplVar9;
  if (pppplVar9 != (longlong ****)0x0) {
    *pppplVar9 = (longlong ***)0x0;
    pppplVar9[1] = (longlong ***)0x0;
    *(undefined4 *)(pppplVar9 + 1) = 1;
    *(undefined4 *)((longlong)pppplVar9 + 0xc) = 1;
    *pppplVar9 = (longlong ***)std::_Ref_count_obj2<>::vftable;
    if (pppplStack_80 != (longlong ****)0x0) {
      LOCK();
      *(int *)(pppplStack_80 + 1) = *(int *)(pppplStack_80 + 1) + 1;
      UNLOCK();
    }
    local_b8 = local_88;
    pppplStack_b0 = pppplStack_80;
    FUN_1404154c0(pppplVar9 + 2,&local_b8);
    pppplVar17 = pppplVar9;
  }
  pppplVar9 = pppplVar17 + 2;
  local_60 = pppplVar9;
  local_58 = pppplVar17;
  pppplVar10 = (longlong ****)FUN_140e361a4(0x30);
  pppplVar18 = pppplVar13;
  local_res18 = pppplVar10;
  if (pppplVar10 != (longlong ****)0x0) {
    *pppplVar10 = (longlong ***)0x0;
    pppplVar10[1] = (longlong ***)0x0;
    *(undefined4 *)(pppplVar10 + 1) = 1;
    *(undefined4 *)((longlong)pppplVar10 + 0xc) = 1;
    *pppplVar10 = (longlong ***)std::_Ref_count_obj2<>::vftable;
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_b8 = (longlong ****)*param_2;
    pppplStack_b0 = (longlong ****)param_2[1];
    FUN_140417480(pppplVar10 + 2,(longlong *)&local_b8);
    pppplVar18 = pppplVar10;
  }
  pppplVar10 = pppplVar18 + 2;
  local_70 = pppplVar10;
  local_68 = pppplVar18;
  if (pppplVar10 == (longlong ****)0x0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x6b);
    QTextStream::operator<<((QTextStream *)*puVar8,"Failed initializing android decrypt REE");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    *param_1 = 0;
    if (pppplVar18 != (longlong ****)0x0) {
      LOCK();
      pppplVar13 = pppplVar18 + 1;
      iVar6 = *(int *)pppplVar13;
      *(int *)pppplVar13 = *(int *)pppplVar13 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)**pppplVar18)(pppplVar18);
        LOCK();
        piVar1 = (int *)((longlong)pppplVar18 + 0xc);
        iVar6 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (*(code *)(*pppplVar18)[1])(pppplVar18);
        }
      }
    }
    if (pppplVar17 != (longlong ****)0x0) {
      LOCK();
      pppplVar13 = pppplVar17 + 1;
      iVar6 = *(int *)pppplVar13;
      *(int *)pppplVar13 = *(int *)pppplVar13 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)**pppplVar17)(pppplVar17);
        LOCK();
        piVar1 = (int *)((longlong)pppplVar17 + 0xc);
        iVar6 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (*(code *)(*pppplVar17)[1])(pppplVar17);
        }
      }
    }
    if (pppplStack_80 != (longlong ****)0x0) {
      LOCK();
      pppplVar13 = pppplStack_80 + 1;
      iVar6 = *(int *)pppplVar13;
      *(int *)pppplVar13 = *(int *)pppplVar13 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)**pppplStack_80)(pppplStack_80);
        LOCK();
        piVar1 = (int *)((longlong)pppplStack_80 + 0xc);
        iVar6 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (*(code *)(*pppplStack_80)[1])(pppplStack_80);
        }
      }
    }
    goto LAB_1403ed24d;
  }
  local_b8 = (longlong ****)0x0;
  pppplStack_b0 = (longlong ****)0x0;
  if (pppplStack_80 != (longlong ****)0x0) {
    LOCK();
    *(int *)(pppplStack_80 + 1) = *(int *)(pppplStack_80 + 1) + 1;
    UNLOCK();
  }
  local_98 = local_88;
  pppplStack_90 = pppplStack_80;
  local_res18 = (longlong ****)&local_98;
  iVar6 = FUN_1403e8720((longlong *)local_88);
  pppplVar11 = pppplStack_90;
  pppplVar16 = pppplVar13;
  switch(iVar6) {
  case 0:
  case 6:
    FUN_1403a0000((longlong)&local_98);
    goto LAB_1403ed882;
  case 1:
  case 2:
    FUN_1403a0000((longlong)&local_98);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x7a);
    QTextStream::operator<<((QTextStream *)*puVar8,"Current TEE: TrustedCore");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    pppplVar11 = (longlong ****)FUN_140e361a4(0x38);
    local_res18 = pppplVar11;
    if (pppplVar11 != (longlong ****)0x0) {
      *pppplVar11 = (longlong ***)0x0;
      pppplVar11[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar11 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
      *pppplVar11 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar17 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar17 + 1) = *(int *)(pppplVar17 + 1) + 1;
        UNLOCK();
      }
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_c8 = pppplVar9;
      pppplStack_c0 = pppplVar17;
      local_a8 = pppplVar10;
      local_a0 = pppplVar18;
      FUN_1403e9a90(pppplVar11 + 2,&local_a8,&local_c8);
      pppplVar16 = pppplVar11;
    }
    break;
  case 3:
    FUN_1403a0000((longlong)&local_98);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x76);
    QTextStream::operator<<((QTextStream *)*puVar8,"Current TEE: Soter");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    pppplVar11 = (longlong ****)FUN_140e361a4(0x60);
    local_res18 = pppplVar11;
    if (pppplVar11 != (longlong ****)0x0) {
      *pppplVar11 = (longlong ***)0x0;
      pppplVar11[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar11 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
      *pppplVar11 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar17 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar17 + 1) = *(int *)(pppplVar17 + 1) + 1;
        UNLOCK();
      }
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_c8 = pppplVar9;
      pppplStack_c0 = pppplVar17;
      local_a8 = pppplVar10;
      local_a0 = pppplVar18;
      FUN_1403e9660(pppplVar11 + 2,&local_a8,&local_c8);
      pppplVar16 = pppplVar11;
    }
    local_c8 = (longlong ****)0x0;
    pppplStack_c0 = (longlong ****)0x0;
    pppplVar9 = pppplVar16 + 2;
    local_b8 = pppplVar9;
    pppplStack_b0 = pppplVar16;
    FUN_1403ea350((longlong)&local_c8);
    goto LAB_1403ed945;
  case 4:
    FUN_1403a0000((longlong)&local_98);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x7e);
    QTextStream::operator<<((QTextStream *)*puVar8,"Current TEE: T6");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    pppplVar11 = (longlong ****)FUN_140e361a4(0x70);
    local_res18 = pppplVar11;
    if (pppplVar11 != (longlong ****)0x0) {
      *pppplVar11 = (longlong ***)0x0;
      pppplVar11[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar11 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
      *pppplVar11 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar17 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar17 + 1) = *(int *)(pppplVar17 + 1) + 1;
        UNLOCK();
      }
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_c8 = pppplVar9;
      pppplStack_c0 = pppplVar17;
      local_a8 = pppplVar10;
      local_a0 = pppplVar18;
      FUN_1403e9760(pppplVar11 + 2,&local_a8,&local_c8);
      pppplVar16 = pppplVar11;
    }
    break;
  case 5:
    FUN_1403a0000((longlong)&local_98);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x82);
    QTextStream::operator<<((QTextStream *)*puVar8,"Current TEE: Kinibi");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    pppplVar11 = (longlong ****)FUN_140e361a4(0xa8);
    local_res18 = pppplVar11;
    if (pppplVar11 != (longlong ****)0x0) {
      *pppplVar11 = (longlong ***)0x0;
      pppplVar11[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar11 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
      *pppplVar11 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar17 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar17 + 1) = *(int *)(pppplVar17 + 1) + 1;
        UNLOCK();
      }
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_c8 = pppplVar9;
      pppplStack_c0 = pppplVar17;
      local_a8 = pppplVar10;
      local_a0 = pppplVar18;
      FUN_1403e9480(pppplVar11 + 2,(longlong *)&local_a8,&local_c8);
      pppplVar16 = pppplVar11;
    }
    break;
  case 7:
    FUN_1403a0000((longlong)&local_98);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x86);
    QTextStream::operator<<((QTextStream *)*puVar8,"Current TEE: Fuchsia");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    pppplVar11 = (longlong ****)FUN_140e361a4(0x60);
    local_res18 = pppplVar11;
    if (pppplVar11 != (longlong ****)0x0) {
      *pppplVar11 = (longlong ***)0x0;
      pppplVar11[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar11 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
      *pppplVar11 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar17 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar17 + 1) = *(int *)(pppplVar17 + 1) + 1;
        UNLOCK();
      }
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_c8 = pppplVar9;
      pppplStack_c0 = pppplVar17;
      local_a8 = pppplVar10;
      local_a0 = pppplVar18;
      FUN_1403e9380(pppplVar11 + 2,&local_a8,&local_c8);
      pppplVar16 = pppplVar11;
    }
    break;
  case 8:
    FUN_1403a0000((longlong)&local_98);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x8a);
    QTextStream::operator<<((QTextStream *)*puVar8,"Current TEE: UnisocTrustOs");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    pppplVar11 = (longlong ****)FUN_140e361a4(0x50);
    local_res18 = pppplVar11;
    if (pppplVar11 != (longlong ****)0x0) {
      *pppplVar11 = (longlong ***)0x0;
      pppplVar11[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar11 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
      *pppplVar11 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar17 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar17 + 1) = *(int *)(pppplVar17 + 1) + 1;
        UNLOCK();
      }
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_c8 = pppplVar9;
      pppplStack_c0 = pppplVar17;
      local_a8 = pppplVar10;
      local_a0 = pppplVar18;
      FUN_1403e9b80(pppplVar11 + 2,&local_a8,&local_c8);
      pppplVar16 = pppplVar11;
    }
    break;
  case 9:
    FUN_1403a0000((longlong)&local_98);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x8e);
    QTextStream::operator<<((QTextStream *)*puVar8,"Current TEE: Teegris");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    pppplVar11 = (longlong ****)FUN_140e361a4(0xa0);
    local_res18 = pppplVar11;
    if (pppplVar11 != (longlong ****)0x0) {
      *pppplVar11 = (longlong ***)0x0;
      pppplVar11[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar11 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
      *pppplVar11 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar17 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar17 + 1) = *(int *)(pppplVar17 + 1) + 1;
        UNLOCK();
      }
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_c8 = pppplVar9;
      pppplStack_c0 = pppplVar17;
      local_a8 = pppplVar10;
      local_a0 = pppplVar18;
      FUN_1403e9960(pppplVar11 + 2,(longlong *)&local_a8,&local_c8);
      pppplVar16 = pppplVar11;
    }
    break;
  default:
    if (pppplStack_90 != (longlong ****)0x0) {
      LOCK();
      pppplVar2 = pppplStack_90 + 1;
      iVar6 = *(int *)pppplVar2;
      *(int *)pppplVar2 = *(int *)pppplVar2 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)**pppplStack_90)(pppplStack_90);
        LOCK();
        piVar1 = (int *)((longlong)pppplVar11 + 0xc);
        iVar6 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (*(code *)(*pppplVar11)[1])(pppplVar11);
        }
      }
    }
LAB_1403ed882:
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x72);
    QTextStream::operator<<((QTextStream *)*puVar8,"Current TEE: None");
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    pppplVar11 = (longlong ****)FUN_140e361a4(0x38);
    local_res18 = pppplVar11;
    if (pppplVar11 != (longlong ****)0x0) {
      *pppplVar11 = (longlong ***)0x0;
      pppplVar11[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar11 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar11 + 0xc) = 1;
      *pppplVar11 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar17 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar17 + 1) = *(int *)(pppplVar17 + 1) + 1;
        UNLOCK();
      }
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_c8 = pppplVar9;
      pppplStack_c0 = pppplVar17;
      local_a8 = pppplVar10;
      local_a0 = pppplVar18;
      FUN_1403e9870(pppplVar11 + 2,&local_a8,&local_c8);
      pppplVar16 = pppplVar11;
    }
  }
  pppplVar9 = pppplVar16 + 2;
  local_b8 = pppplVar9;
  pppplStack_b0 = pppplVar16;
LAB_1403ed945:
  if ((pppplVar9 == (longlong ****)0x0) ||
     (cVar5 = (*(code *)(*pppplVar9)[1])(pppplVar9), cVar5 == '\0')) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x94);
    QTextStream::operator<<((QTextStream *)*puVar8,"Failed initializing android decrypt TEE");
LAB_1403edae4:
    if (local_res18 != (longlong ****)0x0) {
      (*(code *)**local_res18)(local_res18,1);
    }
    *param_1 = 0;
  }
  else {
    uVar12 = FUN_140418e30((longlong)pppplVar10,(longlong)pppplVar9);
    if ((char)uVar12 == '\0') {
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                             ,0x99);
      QTextStream::operator<<((QTextStream *)*puVar8,"Failed initializing android decrypt REE");
      goto LAB_1403edae4;
    }
    pppplVar9 = (longlong ****)FUN_140e361a4(0x48);
    if (pppplVar9 != (longlong ****)0x0) {
      pppplVar9[2] = (longlong ***)0x0;
      pppplVar9[4] = (longlong ***)0x0;
      pppplVar9[6] = (longlong ***)0x0;
      pppplVar9[8] = (longlong ***)0x0;
      *pppplVar9 = (longlong ***)shared_null_exref;
      pppplVar9[1] = (longlong ***)0x0;
      pppplVar9[2] = (longlong ***)0x0;
      pppplVar9[3] = (longlong ***)0x0;
      pppplVar9[4] = (longlong ***)0x0;
      pppplVar9[5] = (longlong ***)0x0;
      pppplVar9[6] = (longlong ***)0x0;
      pppplVar9[7] = (longlong ***)0x0;
      pppplVar9[8] = (longlong ***)0x0;
      pppplVar13 = pppplVar9;
    }
    local_res18 = pppplVar13;
    FUN_1403eb1a0(pppplVar13 + 1,&local_b8);
    FUN_1403eb110(pppplVar13 + 3,&local_70);
    pppplVar9 = (longlong ****)FUN_140e361a4(0x38);
    local_a8 = pppplVar9;
    if (pppplVar9 == (longlong ****)0x0) {
      pppplVar9 = (longlong ****)0x0;
    }
    else {
      *pppplVar9 = (longlong ***)0x0;
      pppplVar9[1] = (longlong ***)0x0;
      *(undefined4 *)(pppplVar9 + 1) = 1;
      *(undefined4 *)((longlong)pppplVar9 + 0xc) = 1;
      *pppplVar9 = (longlong ***)std::_Ref_count_obj2<>::vftable;
      if (pppplVar16 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar16 + 1) = *(int *)(pppplVar16 + 1) + 1;
        UNLOCK();
      }
      local_c8 = local_b8;
      pppplStack_c0 = pppplStack_b0;
      if (pppplVar18 != (longlong ****)0x0) {
        LOCK();
        *(int *)(pppplVar18 + 1) = *(int *)(pppplVar18 + 1) + 1;
        UNLOCK();
      }
      local_98 = pppplVar10;
      pppplStack_90 = pppplVar18;
      FUN_140448050(pppplVar9 + 2,&local_98,&local_c8);
    }
    pppplVar13[5] = (longlong ***)(pppplVar9 + 2);
    ppplVar4 = pppplVar13[6];
    pppplVar13[6] = (longlong ***)pppplVar9;
    if (ppplVar4 != (longlong ***)0x0) {
      LOCK();
      ppplVar3 = ppplVar4 + 1;
      iVar6 = *(int *)ppplVar3;
      *(int *)ppplVar3 = *(int *)ppplVar3 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)**ppplVar4)(ppplVar4);
        LOCK();
        piVar1 = (int *)((longlong)ppplVar4 + 0xc);
        iVar6 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (*(code *)(*ppplVar4)[1])(ppplVar4);
        }
      }
    }
    *param_1 = pppplVar13;
  }
  if (pppplVar16 != (longlong ****)0x0) {
    LOCK();
    pppplVar13 = pppplVar16 + 1;
    iVar6 = *(int *)pppplVar13;
    *(int *)pppplVar13 = *(int *)pppplVar13 + -1;
    UNLOCK();
    if (iVar6 == 1) {
      (*(code *)**pppplVar16)(pppplVar16);
      LOCK();
      piVar1 = (int *)((longlong)pppplVar16 + 0xc);
      iVar6 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)(*pppplVar16)[1])(pppplVar16);
      }
    }
  }
  if (pppplVar18 != (longlong ****)0x0) {
    LOCK();
    pppplVar13 = pppplVar18 + 1;
    iVar6 = *(int *)pppplVar13;
    *(int *)pppplVar13 = *(int *)pppplVar13 + -1;
    UNLOCK();
    if (iVar6 == 1) {
      (*(code *)**pppplVar18)(pppplVar18);
      LOCK();
      piVar1 = (int *)((longlong)pppplVar18 + 0xc);
      iVar6 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)(*pppplVar18)[1])(pppplVar18);
      }
    }
  }
  if (pppplVar17 != (longlong ****)0x0) {
    LOCK();
    pppplVar13 = pppplVar17 + 1;
    iVar6 = *(int *)pppplVar13;
    *(int *)pppplVar13 = *(int *)pppplVar13 + -1;
    UNLOCK();
    if (iVar6 == 1) {
      (*(code *)**pppplVar17)(pppplVar17);
      LOCK();
      piVar1 = (int *)((longlong)pppplVar17 + 0xc);
      iVar6 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)(*pppplVar17)[1])(pppplVar17);
      }
    }
  }
  if (pppplStack_80 != (longlong ****)0x0) {
    LOCK();
    pppplVar13 = pppplStack_80 + 1;
    iVar6 = *(int *)pppplVar13;
    *(int *)pppplVar13 = *(int *)pppplVar13 + -1;
    UNLOCK();
    if (iVar6 == 1) {
      (*(code *)**pppplStack_80)(pppplStack_80);
      LOCK();
      piVar1 = (int *)((longlong)pppplStack_80 + 0xc);
      iVar6 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (*(code *)(*pppplStack_80)[1])(pppplStack_80);
      }
    }
  }
LAB_1403ed24d:
  FUN_14019d4a0((longlong)local_res20);
  return local_res20;
}

/* [VA: 0x1403edc40 | MOBILeditForensic.exe.c:639584] */
QMapNodeBase *
FUN_1403edc40(QMapDataBase *param_1,undefined4 *param_2,undefined4 *param_3,QMapNodeBase *param_4,
             bool param_5)

{
  QMapNodeBase *pQVar1;
  
  pQVar1 = QMapDataBase::createNode(param_1,0x1c0,8,param_4,param_5);
  *(undefined4 *)(pQVar1 + 0x18) = *param_2;
  FUN_1403e9c70((undefined4 *)(pQVar1 + 0x20),param_3);
  return pQVar1;
}

/* [FID Helper | MOBILeditForensic.exe.c:639599] */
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
  if ((0xfff < (ulonglong)(param_3 * 0xc0)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x1403edd10 | MOBILeditForensic.exe.c:639627] */
void FUN_1403edd10(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 0x30);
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
  }
                    // WARNING: Could not recover jumptable at 0x0001403edd6a. Too many branches
                    // WARNING: Treating indirect jump as call
  QString::~QString((QString *)(param_1 + 0x10));
  return;
}

/* [VA: 0x1403edd80 | MOBILeditForensic.exe.c:639663] */
void FUN_1403edd80(QMapDataBase *param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 != 0) {
    FUN_1403a0ce0(lVar1 + 0x20);
    if (*(longlong *)(lVar1 + 8) != 0) {
      FUN_1403a7950(*(longlong *)(lVar1 + 8));
    }
    if (*(longlong *)(lVar1 + 0x10) != 0) {
      FUN_1403a7950(*(longlong *)(lVar1 + 0x10));
    }
    QMapDataBase::freeTree(param_1,*(QMapNodeBase **)(param_1 + 0x10),8);
  }
                    // WARNING: Could not recover jumptable at 0x0001403edddb. Too many branches
                    // WARNING: Treating indirect jump as call
  QMapDataBase::freeData(param_1);
  return;
}

/* [VA: 0x1403eddf0 | MOBILeditForensic.exe.c:639687] */
void FUN_1403eddf0(longlong param_1)

{
  int iVar1;
  int *piVar2;
  Data *pDVar3;
  Data *this;
  
  do {
    piVar2 = *(int **)(param_1 + 0x20);
    if (*piVar2 == 0) {
LAB_1403ede2d:
      pDVar3 = *(Data **)(param_1 + 0x20);
      iVar1 = *(int *)(pDVar3 + 8);
      this = pDVar3 + (longlong)*(int *)(pDVar3 + 0xc) * 8 + 0x10;
      while (this != pDVar3 + (longlong)iVar1 * 8 + 0x10) {
        this = this + -8;
        QString::~QString((QString *)this);
      }
      QListData::dispose(pDVar3);
    }
    else if (*piVar2 != -1) {
      LOCK();
      iVar1 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar1 == 1) goto LAB_1403ede2d;
    }
    iVar1 = *(int *)(*(longlong *)(param_1 + 0x28) + 0x10);
    if (iVar1 == 0) {
LAB_1403ede9b:
      QHashData::free_helper(*(QHashData **)(param_1 + 0x28),FUN_1403edd10);
    }
    else if (iVar1 != -1) {
      LOCK();
      piVar2 = (int *)(*(longlong *)(param_1 + 0x28) + 0x10);
      iVar1 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar1 == 1) goto LAB_1403ede9b;
    }
    if (*(longlong *)(param_1 + 8) != 0) {
      FUN_1403eddf0(*(longlong *)(param_1 + 8));
    }
    param_1 = *(longlong *)(param_1 + 0x10);
    if (param_1 == 0) {
      return;
    }
  } while( true );
}

/* [VA: 0x1403edee0 | MOBILeditForensic.exe.c:639740] */
void FUN_1403edee0(longlong *param_1)

{
  int iVar1;
  int *piVar2;
  QMapDataBase *this;
  QMapNodeBase *this_00;
  
  if (*(uint *)*param_1 < 2) {
    return;
  }
  this = QMapDataBase::createData();
  if (*(Color **)(*param_1 + 0x10) != (Color *)0x0) {
    this_00 = FUN_1403ecea0(*(Color **)(*param_1 + 0x10),this);
    *(QMapNodeBase **)(this + 0x10) = this_00;
    QMapNodeBase::setParent(this_00,(QMapNodeBase *)(this + 8));
  }
  piVar2 = (int *)*param_1;
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_1403edf4a;
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1403edf4a;
  }
  FUN_1403edd80((QMapDataBase *)*param_1);
LAB_1403edf4a:
  *param_1 = (longlong)this;
  QMapDataBase::recalcMostLeftNode(this);
  return;
}

/* [VA: 0x1403edf70 | MOBILeditForensic.exe.c:639775] */
undefined8 * FUN_1403edf70(undefined8 *param_1,QByteArray *param_2)

{
  void *pvVar1;
  longlong lVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  longlong *plVar5;
  QByteArray *pQVar6;
  undefined8 ****ppppuVar7;
  void *pvVar8;
  ulonglong _Size;
  QByteArray local_res10;
  undefined7 uStackX_11;
  basic_string<> local_res18 [8];
  undefined8 ***local_b8;
  longlong lStack_b0;
  longlong local_a8;
  ulonglong uStack_a0;
  undefined8 local_90;
  undefined8 local_88;
  undefined *local_80;
  undefined8 local_78;
  undefined8 ***local_70;
  longlong local_68;
  undefined1 local_60;
  undefined7 uStack_5f;
  undefined8 local_50;
  ulonglong uStack_48;
  undefined1 local_40;
  undefined7 uStack_3f;
  undefined8 local_30;
  ulonglong uStack_28;
  
  if (*(int *)(*(longlong *)param_2 + 4) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,(undefined8 *)&local_res10,3,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x3e);
    QTextStream::operator<<
              ((QTextStream *)*puVar3,"Cannot compute default password from empty serialno");
    puVar3 = (undefined8 *)CONCAT71(uStackX_11,local_res10);
    if (puVar3 != (undefined8 *)0x0) {
      (**(code **)*puVar3)(puVar3,1);
    }
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
  }
  else {
    plVar4 = (longlong *)QByteArray::toStdString(param_2);
    lVar2 = plVar4[2];
    if ((ulonglong)(plVar4[3] - lVar2) < 0xb) {
      plVar4 = FUN_140305a70(plVar4,0xb,(ulonglong)(byte)local_res10,"aessecurity",0xb);
    }
    else {
      plVar4[2] = lVar2 + 0xb;
      plVar5 = plVar4;
      if (0xf < (ulonglong)plVar4[3]) {
        plVar5 = (longlong *)*plVar4;
      }
      memmove((void *)((longlong)plVar5 + lVar2),"aessecurity",0xb);
      *(undefined1 *)((longlong)plVar5 + lVar2 + 0xb) = 0;
    }
    local_b8 = (undefined8 ***)*plVar4;
    lStack_b0 = plVar4[1];
    local_a8 = plVar4[2];
    uStack_a0 = plVar4[3];
    plVar4[2] = 0;
    plVar4[3] = 0xf;
    *(undefined1 *)plVar4 = 0;
    if (0xf < uStack_28) {
      pvVar1 = (void *)CONCAT71(uStack_3f,local_40);
      pvVar8 = pvVar1;
      if ((0xfff < uStack_28 + 1) &&
         (pvVar8 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_30 = 0;
    uStack_28 = 0xf;
    local_40 = 0;
    _Size = 0x10 - (ulonglong)((uint)local_a8 & 0xf);
    if (uStack_a0 - local_a8 < _Size) {
      FUN_14030e3d0(&local_b8,_Size,(ulonglong)(byte)local_res10,_Size,'0');
    }
    else {
      ppppuVar7 = &local_b8;
      if (0xf < uStack_a0) {
        ppppuVar7 = (undefined8 ****)local_b8;
      }
      pvVar8 = (void *)((longlong)ppppuVar7 + local_a8);
      local_a8 = _Size + local_a8;
      memset(pvVar8,0x30,_Size);
      *(undefined1 *)((longlong)pvVar8 + _Size) = 0;
    }
    local_90 = 0;
    local_88 = 0;
    local_80 = &DAT_141ce6908;
    local_78 = 0x10;
    local_70 = &local_b8;
    if (0xf < uStack_a0) {
      local_70 = local_b8;
    }
    local_68 = local_a8;
    FUN_1403e88e0((undefined8 *)&local_60,0,&local_70,&local_80,&local_90,0);
    pQVar6 = (QByteArray *)QByteArray::fromStdString(local_res18);
    pQVar6 = (QByteArray *)QByteArray::toHex(pQVar6);
    QByteArray::toStdString(pQVar6);
    QByteArray::~QByteArray(&local_res10);
    QByteArray::~QByteArray((QByteArray *)local_res18);
    if (0xf < uStack_48) {
      pvVar1 = (void *)CONCAT71(uStack_5f,local_60);
      pvVar8 = pvVar1;
      if ((0xfff < uStack_48 + 1) &&
         (pvVar8 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_50 = 0;
    uStack_48 = 0xf;
    local_60 = 0;
    if (0xf < uStack_a0) {
      ppppuVar7 = (undefined8 ****)local_b8;
      if ((0xfff < uStack_a0 + 1) &&
         (ppppuVar7 = (undefined8 ****)local_b8[-1],
         0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar7);
    }
  }
  return param_1;
}

/* [VA: 0x1403ee2e0 | MOBILeditForensic.exe.c:639921] */
ulonglong FUN_1403ee2e0(longlong *param_1,undefined8 *param_2,undefined8 param_3,
                       undefined8 ****param_4)

{
  byte bVar1;
  uint uVar2;
  int *piVar3;
  undefined8 uVar4;
  undefined7 extraout_var;
  ulonglong uVar5;
  uint uVar6;
  bool bVar7;
  
  uVar6 = (uint)param_3;
  piVar3 = (int *)FUN_1403ec310(param_1,uVar6);
  if (*piVar3 != 0) {
    piVar3 = (int *)FUN_1403ec310(param_1,uVar6);
    if (*piVar3 == 1) {
      bVar7 = param_2[2] == 0;
    }
    else {
      bVar7 = param_2[2] != 0;
    }
    piVar3 = (int *)CONCAT71((int7)((ulonglong)piVar3 >> 8),bVar7);
    if (bVar7 != false) {
      uVar4 = FUN_1404184b0(param_1[3]);
      if ((int)uVar4 == 1) {
        uVar5 = FUN_1403eed70((longlong)param_1,param_2,param_3,param_4);
        return uVar5;
      }
      uVar2 = (int)uVar4 - 2;
      piVar3 = (int *)(ulonglong)uVar2;
      if ((uVar2 == 0) || (uVar2 == 1)) {
        bVar1 = FUN_1403ee390((longlong)param_1,param_2,uVar6,param_4);
        return CONCAT71(extraout_var,bVar1);
      }
    }
  }
  return (ulonglong)piVar3 & 0xffffffffffffff00;
}

/* [VA: 0x1403ee390 | MOBILeditForensic.exe.c:639964] */
byte FUN_1403ee390(longlong param_1,undefined8 *param_2,uint param_3,undefined8 ****param_4)

{
  int *piVar1;
  undefined1 *puVar2;
  ulonglong uVar3;
  int iVar4;
  void *pvVar5;
  bool bVar6;
  undefined8 *puVar7;
  void **ppvVar8;
  longlong lVar9;
  QTextStream *pQVar10;
  QString *pQVar11;
  undefined8 *******pppppppuVar12;
  undefined1 *puVar13;
  char ****ppppcVar14;
  longlong *plVar15;
  ulonglong *puVar16;
  ulonglong uVar17;
  undefined8 ******ppppppuVar18;
  void *pvVar19;
  char *****pppppcVar20;
  char *****pppppcVar21;
  byte bVar22;
  ulonglong uVar23;
  size_t sVar24;
  undefined8 local_res8;
  undefined8 *local_res20;
  undefined8 ******local_258;
  undefined8 ******ppppppuStack_250;
  undefined8 ******local_248;
  undefined8 ******ppppppuStack_240;
  char ****local_238;
  undefined8 uStack_230;
  undefined8 local_228;
  ulonglong local_220;
  undefined8 local_218;
  longlong *local_210;
  void *local_208;
  void *pvStack_200;
  void *local_1f8;
  void *pvStack_1f0;
  void *local_1e8;
  undefined8 uStack_1e0;
  undefined8 local_1d8;
  ulonglong uStack_1d0;
  undefined1 local_1c8;
  undefined7 uStack_1c7;
  undefined8 local_1b8;
  ulonglong uStack_1b0;
  undefined1 local_1a8;
  undefined7 uStack_1a7;
  undefined8 local_198;
  ulonglong uStack_190;
  longlong local_188;
  longlong local_180;
  undefined4 local_168;
  int local_164;
  char local_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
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
  longlong local_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 local_58;
  size_t sVar25;
  
  pppppcVar21 = (char *****)0x0;
  local_res8._0_4_ = 0;
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_1e8 = *(void **)(param_1 + 0x28);
  uStack_1e0 = *(undefined8 *)(param_1 + 0x30);
  FUN_14044b9a0(&local_218,&local_1e8);
  local_168 = 0;
  local_164 = 0xe;
  uStack_150 = 0;
  local_148 = 0;
  uStack_140 = 0xf;
  local_158 = 0;
  local_138 = 0;
  local_130 = 0;
  local_128 = 0;
  uStack_118 = 0;
  local_110 = 0;
  local_108 = 0xf;
  local_120 = 0;
  uStack_f8 = 0;
  local_f0 = 0;
  local_e8 = 0xf;
  local_100 = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0xf;
  local_d8 = 0;
  uStack_a8 = 0;
  local_a0 = 0;
  local_98 = 0xf;
  local_b0 = 0;
  uStack_88 = 0;
  local_80 = 0;
  local_78 = 0xf;
  local_90 = 0;
  uStack_68 = 0;
  local_60 = 0;
  local_58 = 0xf;
  local_70 = 0;
  FUN_1404508a0(&local_218,(undefined8 ****)&local_168,(ulonglong)param_3,param_4);
  FUN_140293c50(&local_208,param_2);
  pppppcVar20 = pppppcVar21;
  if (local_1f8 == (void *)0x0) {
    puVar7 = FUN_140450970(&local_218,(undefined8 *)&local_1c8,(ulonglong)param_3);
    pppppcVar20 = (char *****)0x1;
    if (puVar7[2] == 0) goto LAB_1403ee523;
    bVar6 = true;
  }
  else {
LAB_1403ee523:
    bVar6 = false;
  }
  if ((pppppcVar20 != (char *****)0x0) && (0xf < uStack_1b0)) {
    pvVar5 = (void *)CONCAT71(uStack_1c7,local_1c8);
    pvVar19 = pvVar5;
    if ((0xfff < uStack_1b0 + 1) &&
       (pvVar19 = *(void **)((longlong)pvVar5 + -8),
       0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar19);
  }
  if (bVar6) {
    ppvVar8 = (void **)FUN_14044c920(&local_218,(undefined8 *)&local_1c8,
                                     (longlong *)(param_1 + 0x38),(longlong *)(ulonglong)param_3);
    if (&local_208 != ppvVar8) {
      if ((void *)0xf < pvStack_1f0) {
        pvVar19 = local_208;
        if ((0xfff < (longlong)pvStack_1f0 + 1U) &&
           (pvVar19 = *(void **)((longlong)local_208 + -8),
           0x1f < (ulonglong)((longlong)local_208 + (-8 - (longlong)pvVar19)))) goto LAB_1403ee62a;
        thunk_FUN_140e3676c(pvVar19);
      }
      local_208 = *ppvVar8;
      pvStack_200 = ppvVar8[1];
      local_1f8 = ppvVar8[2];
      pvStack_1f0 = ppvVar8[3];
      ppvVar8[2] = (void *)0x0;
      ppvVar8[3] = (void *)0xf;
      *(undefined1 *)ppvVar8 = 0;
    }
    if (0xf < uStack_1b0) {
      pvVar5 = (void *)CONCAT71(uStack_1c7,local_1c8);
      pvVar19 = pvVar5;
      if ((0xfff < uStack_1b0 + 1) &&
         (pvVar19 = *(void **)((longlong)pvVar5 + -8),
         0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar19)))) {
LAB_1403ee62a:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar19);
    }
  }
  if ((local_164 == 0) && (local_1f8 != (void *)0x0)) {
    lVar9 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar9,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x1cb);
    pQVar10 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
    pQVar10 = QTextStream::operator<<(pQVar10,param_3);
    pQVar10 = QTextStream::operator<<(pQVar10," has no password, but trying to decrypt with ");
    pQVar11 = (QString *)QString::fromStdString((basic_string<> *)&local_res8);
    QTextStream::operator<<(pQVar10,pQVar11);
    QString::~QString((QString *)&local_res8);
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    bVar22 = 0;
    goto LAB_1403eecb2;
  }
  uStack_230 = 0;
  local_228 = 0;
  local_220 = 0xf;
  local_238 = (char ****)0x0;
  ppppppuStack_250 = (undefined8 ******)0x0;
  local_248 = (undefined8 ******)0x0;
  ppppppuStack_240 = (undefined8 ******)0xf;
  local_258 = (undefined8 ******)0x0;
  pppppcVar20 = (char *****)local_238;
  if (local_164 == 0) {
LAB_1403ee99d:
    local_238 = (char ****)pppppcVar20;
    if (local_160 != '\0') goto LAB_1403ee9a7;
  }
  else {
    if (local_160 == '\0') {
      local_1e8 = (void *)0x0;
      uStack_1e0 = 0;
      local_1d8 = 0;
      uStack_1d0 = 0;
      sVar25 = 0xffffffffffffffff;
      do {
        sVar24 = sVar25 + 1;
        lVar9 = sVar25 + 1;
        sVar25 = sVar24;
      } while ("Android FBE credential hash"[lVar9] != '\0');
      FUN_1400ff800(&local_1e8,"Android FBE credential hash",sVar24);
      pppppppuVar12 =
           (undefined8 *******)
           FUN_14044ede0(&local_218,(ulonglong *)&local_1a8,&local_1e8,&local_208);
      if (&local_258 != pppppppuVar12) {
        if ((undefined8 ******)0xf < ppppppuStack_240) {
          ppppppuVar18 = local_258;
          if ((0xfff < (longlong)ppppppuStack_240 + 1U) &&
             (ppppppuVar18 = (undefined8 ******)local_258[-1],
             0x1f < (ulonglong)((longlong)local_258 + (-8 - (longlong)ppppppuVar18))))
          goto LAB_1403ee81d;
          thunk_FUN_140e3676c(ppppppuVar18);
        }
        local_258 = *pppppppuVar12;
        ppppppuStack_250 = pppppppuVar12[1];
        local_248 = pppppppuVar12[2];
        ppppppuStack_240 = pppppppuVar12[3];
        pppppppuVar12[2] = (undefined8 ******)0x0;
        pppppppuVar12[3] = (undefined8 ******)0xf;
        *(undefined1 *)pppppppuVar12 = 0;
      }
      if (0xf < uStack_190) {
        pvVar5 = (void *)CONCAT71(uStack_1a7,local_1a8);
        pvVar19 = pvVar5;
        if ((0xfff < uStack_190 + 1) &&
           (pvVar19 = *(void **)((longlong)pvVar5 + -8),
           0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar19)))) {
LAB_1403ee81d:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar19);
      }
      local_198 = 0;
      uStack_190 = 0xf;
      local_1a8 = 0;
      if (0xf < uStack_1d0) {
        pvVar19 = local_1e8;
        if ((0xfff < uStack_1d0 + 1) &&
           (pvVar19 = *(void **)((longlong)local_1e8 + -8),
           0x1f < (ulonglong)((longlong)local_1e8 + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar19);
      }
      uVar17 = local_220;
      if (local_220 < 0x14) {
        uVar23 = 0x7fffffffffffffff;
        if (0x7fffffffffffffff - (local_220 >> 1) < local_220) {
          puVar13 = &DAT_8000000000000027;
LAB_1403ee8da:
          ppppcVar14 = (char ****)FUN_140e361a4((size_t)puVar13);
          if (ppppcVar14 == (char ****)0x0) goto LAB_1403ee98c;
          pppppcVar21 = (char *****)((longlong)ppppcVar14 + 0x27U & 0xffffffffffffffe0);
          pppppcVar21[-1] = ppppcVar14;
        }
        else {
          uVar3 = local_220 + (local_220 >> 1);
          uVar23 = 0x1f;
          if (0x1f < uVar3) {
            uVar23 = uVar3;
          }
          puVar2 = (undefined1 *)(uVar23 + 1);
          if (puVar2 != (undefined1 *)0x0) {
            if ((undefined1 *)0xfff < puVar2) {
              puVar13 = (undefined1 *)(uVar23 + 0x28);
              if (puVar13 <= puVar2) {
                    // WARNING: Subroutine does not return
                FUN_1400eab20();
              }
              goto LAB_1403ee8da;
            }
            pppppcVar21 = (char *****)FUN_140e361a4((size_t)puVar2);
          }
        }
        local_228 = 0x14;
        *pppppcVar21 = (char ****)0x6f736c65706d6f63;
        pppppcVar21[1] = (char ****)0x742d687475612d6e;
        *(undefined4 *)(pppppcVar21 + 2) = 0x6e656b6f;
        *(char *)((longlong)pppppcVar21 + 0x14) = '\0';
        pppppcVar20 = pppppcVar21;
        local_220 = uVar23;
        if (0xf < uVar17) {
          pppppcVar21 = (char *****)local_238;
          if ((0xfff < uVar17 + 1) &&
             (pppppcVar21 = (char *****)local_238[-1],
             (char *)0x1f < (char *)((longlong)local_238 + (-8 - (longlong)pppppcVar21)))) {
LAB_1403ee98c:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pppppcVar21);
        }
      }
      else {
        pppppcVar21 = &local_238;
        if (0xf < local_220) {
          pppppcVar21 = (char *****)local_238;
        }
        local_228 = 0x14;
        memmove(pppppcVar21,"compelson-auth-token",0x14);
        *(char *)((longlong)pppppcVar21 + 0x14) = '\0';
        pppppcVar20 = (char *****)local_238;
      }
      goto LAB_1403ee99d;
    }
LAB_1403ee9a7:
    if (local_e0 != 0) {
      uStack_1e0 = 0;
      local_1d8 = 0;
      uStack_1d0 = 0xf;
      local_1e8 = (void *)0x0;
      plVar15 = FUN_14044c680(&local_218,(longlong *)&local_1c8,&local_208,&local_138);
      pppppppuVar12 =
           (undefined8 *******)
           FUN_1404548f0(&local_218,(ulonglong *)&local_1a8,plVar15,(longlong)&local_168,
                         (uint *)&local_1e8);
      if (&local_258 != pppppppuVar12) {
        if ((undefined8 ******)0xf < ppppppuStack_240) {
          ppppppuVar18 = local_258;
          if ((0xfff < (longlong)ppppppuStack_240 + 1U) &&
             (ppppppuVar18 = (undefined8 ******)local_258[-1],
             0x1f < (ulonglong)((longlong)local_258 + (-8 - (longlong)ppppppuVar18))))
          goto LAB_1403eea9d;
          thunk_FUN_140e3676c(ppppppuVar18);
        }
        local_258 = *pppppppuVar12;
        ppppppuStack_250 = pppppppuVar12[1];
        local_248 = pppppppuVar12[2];
        ppppppuStack_240 = pppppppuVar12[3];
        pppppppuVar12[2] = (undefined8 ******)0x0;
        pppppppuVar12[3] = (undefined8 ******)0xf;
        *(undefined1 *)pppppppuVar12 = 0;
      }
      if (0xf < uStack_190) {
        pvVar5 = (void *)CONCAT71(uStack_1a7,local_1a8);
        pvVar19 = pvVar5;
        if ((0xfff < uStack_190 + 1) &&
           (pvVar19 = *(void **)((longlong)pvVar5 + -8),
           0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar19)))) {
LAB_1403eea9d:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar19);
      }
      local_198 = 0;
      uStack_190 = 0xf;
      local_1a8 = 0;
      if (0xf < uStack_1b0) {
        pvVar5 = (void *)CONCAT71(uStack_1c7,local_1c8);
        pvVar19 = pvVar5;
        if ((0xfff < uStack_1b0 + 1) &&
           (pvVar19 = *(void **)((longlong)pvVar5 + -8),
           0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar19);
      }
      local_1b8 = 0;
      uStack_1b0 = 0xf;
      local_1c8 = 0;
      if (0xf < uStack_1d0) {
        pvVar19 = local_1e8;
        if ((0xfff < uStack_1d0 + 1) &&
           (pvVar19 = *(void **)((longlong)local_1e8 + -8),
           0x1f < (ulonglong)((longlong)local_1e8 + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar19);
      }
    }
  }
  FUN_1403ec3e0(param_1,&local_188,3,(undefined8 *)(ulonglong)param_3);
  if (local_188 == local_180) {
    lVar9 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar9,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x1db);
    pQVar10 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
    pQVar10 = QTextStream::operator<<(pQVar10,param_3);
    QTextStream::operator<<(pQVar10,": Failed reading unlockUser key data ");
    puVar7 = (undefined8 *)CONCAT44(local_res8._4_4_,(undefined4)local_res8);
    if (puVar7 != (undefined8 *)0x0) {
      (**(code **)*puVar7)(puVar7,1);
    }
    bVar22 = 0;
  }
  else {
    bVar22 = 0;
    lVar9 = local_188;
    do {
      puVar16 = FUN_140452ba0(&local_218,(ulonglong *)&local_1c8,lVar9,(longlong)&local_238,
                              &local_258);
      uVar17 = FUN_1403ef590(param_1,(longlong *)puVar16);
      bVar22 = bVar22 | (byte)uVar17;
      lVar9 = lVar9 + 0xc0;
    } while (lVar9 != local_180);
  }
  FUN_1403ea540(&local_188);
  if ((undefined8 ******)0xf < ppppppuStack_240) {
    ppppppuVar18 = local_258;
    if ((0xfff < (longlong)ppppppuStack_240 + 1U) &&
       (ppppppuVar18 = (undefined8 ******)local_258[-1],
       0x1f < (ulonglong)((longlong)local_258 + (-8 - (longlong)ppppppuVar18)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppppuVar18);
  }
  local_248 = (undefined8 ******)0x0;
  ppppppuStack_240 = (undefined8 ******)0xf;
  local_258 = (undefined8 ******)((ulonglong)local_258 & 0xffffffffffffff00);
  if (0xf < local_220) {
    pppppcVar21 = (char *****)local_238;
    if ((0xfff < local_220 + 1) &&
       (pppppcVar21 = (char *****)local_238[-1],
       (char *)0x1f < (char *)((longlong)local_238 + (-8 - (longlong)pppppcVar21)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppcVar21);
  }
  local_228 = 0;
  local_220 = 0xf;
  local_238 = (char ****)((ulonglong)local_238 & 0xffffffffffffff00);
LAB_1403eecb2:
  if ((void *)0xf < pvStack_1f0) {
    pvVar19 = local_208;
    if ((0xfff < (longlong)pvStack_1f0 + 1U) &&
       (pvVar19 = *(void **)((longlong)local_208 + -8),
       0x1f < (ulonglong)((longlong)local_208 + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar19);
  }
  local_1f8 = (void *)0x0;
  pvStack_1f0 = (void *)0xf;
  local_208 = (void *)((ulonglong)local_208 & 0xffffffffffffff00);
  FUN_1403eac00((longlong)&local_168);
  if (local_210 != (longlong *)0x0) {
    LOCK();
    plVar15 = local_210 + 1;
    lVar9 = *plVar15;
    *(int *)plVar15 = (int)*plVar15 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (**(code **)*local_210)(local_210);
      LOCK();
      piVar1 = (int *)((longlong)local_210 + 0xc);
      iVar4 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*local_210 + 8))(local_210);
      }
    }
  }
  return bVar22;
}

/* [VA: 0x1403eed70 | MOBILeditForensic.exe.c:640468] */
undefined8 FUN_1403eed70(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  undefined8 uVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QVariant *this;
  QByteArray *pQVar7;
  ulonglong uVar8;
  longlong *plVar9;
  void *pvVar10;
  size_t sVar11;
  undefined8 *local_res8;
  undefined8 *local_res18;
  void *local_1c8;
  undefined8 uStack_1c0;
  longlong local_1b8;
  ulonglong uStack_1b0;
  undefined8 local_1a8;
  longlong *local_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  void *local_188;
  undefined8 uStack_180;
  longlong local_178;
  ulonglong local_170;
  undefined1 local_168;
  undefined7 uStack_167;
  undefined8 local_158;
  ulonglong uStack_150;
  void *local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  ulonglong uStack_130;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined **local_e0;
  undefined8 uStack_d8;
  int local_c8 [44];
  size_t sVar12;
  
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_198 = *(undefined8 *)(param_1 + 0x28);
  uStack_190 = *(undefined8 *)(param_1 + 0x30);
  FUN_1404552a0(&local_1a8,&local_198);
  FUN_140418100(*(longlong **)(param_1 + 0x18),(undefined8 *)&local_168,param_3,param_4);
  local_c8[0] = 0;
  local_c8[1] = 0;
  local_c8[2] = 0;
  local_c8[3] = 0;
  local_c8[4] = 0;
  local_c8[5] = 0;
  local_c8[6] = 0;
  local_c8[7] = 0;
  local_c8[10] = 0;
  local_c8[0xb] = 0;
  local_c8[0xc] = 0;
  local_c8[0xd] = 0;
  local_c8[0xe] = 0xf;
  local_c8[0xf] = 0;
  local_c8[8] = 0;
  local_c8[9] = 0;
  local_c8[0x12] = 0;
  local_c8[0x13] = 0;
  local_c8[0x14] = 0;
  local_c8[0x15] = 0;
  local_c8[0x16] = 0xf;
  local_c8[0x17] = 0;
  local_c8[0x10] = 0;
  local_c8[0x11] = 0;
  local_c8[0x1a] = 0;
  local_c8[0x1b] = 0;
  local_c8[0x1c] = 0;
  local_c8[0x1d] = 0;
  local_c8[0x1e] = 0xf;
  local_c8[0x1f] = 0;
  local_c8[0x18] = 0;
  local_c8[0x19] = 0;
  local_c8[0x22] = 0;
  local_c8[0x23] = 0;
  local_c8[0x24] = 0;
  local_c8[0x25] = 0;
  local_c8[0x26] = 0xf;
  local_c8[0x27] = 0;
  local_c8[0x20] = 0;
  local_c8[0x21] = 0;
  uVar4 = FUN_140456150(&local_1a8,(undefined8 *)&local_168,local_c8);
  if ((char)uVar4 == '\0') {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x199);
    QTextStream::operator<<((QTextStream *)*puVar6,"Failed loading FDE password data");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    uVar4 = 0;
    goto LAB_1403ef34c;
  }
  uStack_180 = 0;
  local_178 = 0;
  local_170 = 0xf;
  local_188 = (void *)0x0;
  if (param_2[2] == 0) {
    local_1c8 = (void *)0x0;
    uStack_1c0 = 0;
    local_1b8 = 0;
    uStack_1b0 = 0;
    sVar12 = 0xffffffffffffffff;
    do {
      sVar11 = sVar12 + 1;
      lVar5 = sVar12 + 1;
      sVar12 = sVar11;
    } while ("default_password"[lVar5] != '\0');
    FUN_1400ff800(&local_1c8,"default_password",sVar11);
    uVar4 = FUN_1404552d0(&local_1a8,&local_1c8,local_c8,(longlong *)&local_188);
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
    if ((int)uVar4 == 0) goto LAB_1403ef11b;
    this = FUN_140415a30(*(undefined8 **)(*(longlong *)(param_1 + 8) + 0x18),(QVariant *)&local_198,
                         9);
    pQVar7 = (QByteArray *)QVariant::toByteArray(this);
    FUN_1403edf70(&local_1c8,pQVar7);
    QByteArray::~QByteArray((QByteArray *)&local_res8);
    QVariant::~QVariant((QVariant *)&local_198);
    if (local_1b8 == 0) {
LAB_1403ef0db:
      if (0xf < uStack_1b0) {
        pvVar10 = local_1c8;
        if ((0xfff < uStack_1b0 + 1) &&
           (pvVar10 = *(void **)((longlong)local_1c8 + -8),
           0x1f < (ulonglong)((longlong)local_1c8 + (-8 - (longlong)pvVar10)))) {
LAB_1403ef10f:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      goto LAB_1403ef11b;
    }
    uVar4 = FUN_1404552d0(&local_1a8,&local_1c8,local_c8,(longlong *)&local_188);
    if ((int)uVar4 == 0) goto LAB_1403ef0db;
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x1a7);
    QTextStream::operator<<((QTextStream *)*puVar6,"Failed decrypting default-encrypted device");
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    if (0xf < uStack_1b0) {
      pvVar10 = local_1c8;
      if ((0xfff < uStack_1b0 + 1) &&
         (pvVar10 = *(void **)((longlong)local_1c8 + -8),
         0x1f < (ulonglong)((longlong)local_1c8 + (-8 - (longlong)pvVar10)))) goto LAB_1403ef10f;
      thunk_FUN_140e3676c(pvVar10);
      uVar4 = 0;
      goto LAB_1403ef2fc;
    }
LAB_1403ef173:
    uVar4 = 0;
  }
  else {
    uVar4 = FUN_1404552d0(&local_1a8,param_2,local_c8,(longlong *)&local_188);
    if ((int)uVar4 != 0) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                             ,0x1a0);
      QTextStream::operator<<((QTextStream *)*puVar6,"FDE checkPassword failed");
LAB_1403ef15d:
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      goto LAB_1403ef173;
    }
LAB_1403ef11b:
    if (local_178 == 0) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                             ,0x1ae);
      QTextStream::operator<<((QTextStream *)*puVar6,"Master key is empty");
      goto LAB_1403ef15d;
    }
    uStack_140 = 0;
    local_138 = 0;
    uStack_130 = 0xf;
    local_148 = (void *)0x0;
    uVar8 = FUN_140455f60(&local_1a8,(undefined8 *)&local_168,(longlong *)&local_148);
    if ((char)uVar8 == '\0') {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                             ,0x1b4);
      QTextStream::operator<<((QTextStream *)*puVar6,"Failed loading FDE encryption info data");
LAB_1403ef297:
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      uVar4 = 0;
    }
    else {
      puVar6 = *(undefined8 **)(param_1 + 0x18);
      local_res8 = &local_110;
      local_110 = 0;
      uStack_108 = 0;
      local_100 = 0;
      uStack_f8 = 0;
      local_f0 = 0;
      uStack_e8 = 0;
      local_e0 = (undefined **)0x0;
      uStack_d8 = 0;
      FUN_140293c50(&local_110,&local_148);
      local_e0 = &PTR_FUN_141ce6490;
      uStack_d8 = 0x14357d4b2;
      plVar9 = FUN_140293c50(&local_1c8,&local_188);
      uVar4 = FUN_1404192c0(puVar6,*(longlong **)(param_1 + 8),1,plVar9,&local_110);
      if ((char)uVar4 == '\0') {
        lVar5 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar5,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                               ,0x1b9);
        QTextStream::operator<<((QTextStream *)*puVar6,"Failed installing FDE key");
        goto LAB_1403ef297;
      }
      uVar4 = 1;
    }
    if (0xf < uStack_130) {
      pvVar10 = local_148;
      if ((0xfff < uStack_130 + 1) &&
         (pvVar10 = *(void **)((longlong)local_148 + -8),
         0x1f < (ulonglong)((longlong)local_148 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    local_138 = 0;
    uStack_130 = 0xf;
    local_148 = (void *)((ulonglong)local_148 & 0xffffffffffffff00);
  }
LAB_1403ef2fc:
  if (0xf < local_170) {
    pvVar10 = local_188;
    if ((0xfff < local_170 + 1) &&
       (pvVar10 = *(void **)((longlong)local_188 + -8),
       0x1f < (ulonglong)((longlong)local_188 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  local_178 = 0;
  local_170 = 0xf;
  local_188 = (void *)((ulonglong)local_188 & 0xffffffffffffff00);
LAB_1403ef34c:
  FUN_1403eae30((longlong)local_c8);
  if (0xf < uStack_150) {
    pvVar3 = (void *)CONCAT71(uStack_167,local_168);
    pvVar10 = pvVar3;
    if ((0xfff < uStack_150 + 1) &&
       (pvVar10 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  local_158 = 0;
  uStack_150 = 0xf;
  local_168 = 0;
  if (local_1a0 != (longlong *)0x0) {
    LOCK();
    plVar9 = local_1a0 + 1;
    lVar5 = *plVar9;
    *(int *)plVar9 = (int)*plVar9 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_1a0)(local_1a0);
      LOCK();
      piVar1 = (int *)((longlong)local_1a0 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_1a0 + 8))(local_1a0);
      }
    }
  }
  return uVar4;
}

/* [VA: 0x1403ef3f0 | MOBILeditForensic.exe.c:640783] */
ulonglong FUN_1403ef3f0(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  undefined8 *local_res18 [2];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res18,3,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTee.h"
                         ,0x83);
  pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Fscrypt key transform not implemented");
  if (local_res18[0] != (undefined8 *)0x0) {
    pQVar3 = (QTextStream *)(**(code **)*local_res18[0])(local_res18[0],1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}

/* [VA: 0x1403ef450 | MOBILeditForensic.exe.c:640804] */
ulonglong FUN_1403ef450(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  undefined8 *local_res18 [2];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res18,3,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTee.h"
                         ,0x7d);
  pQVar3 = QTextStream::operator<<
                     ((QTextStream *)*puVar2,"Get Hmac signature material not implemented");
  if (local_res18[0] != (undefined8 *)0x0) {
    pQVar3 = (QTextStream *)(**(code **)*local_res18[0])(local_res18[0],1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}

/* [VA: 0x1403ef4b0 | MOBILeditForensic.exe.c:640826] */
ulonglong FUN_1403ef4b0(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  undefined8 *local_res18 [2];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res18,3,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTee.h"
                         ,0x71);
  pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Get AES key material not implemented");
  if (local_res18[0] != (undefined8 *)0x0) {
    pQVar3 = (QTextStream *)(**(code **)*local_res18[0])(local_res18[0],1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}

/* [VA: 0x1403ef510 | MOBILeditForensic.exe.c:640847] */
undefined1 FUN_1403ef510(undefined8 param_1,longlong param_2)

{
  *(undefined4 *)(param_2 + 0x10) = 0;
  return 1;
}

/* [VA: 0x1403ef520 | MOBILeditForensic.exe.c:640856] */
ulonglong FUN_1403ef520(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  undefined8 *local_res18 [2];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res18,3,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTee.h"
                         ,0x77);
  pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Get RSA key material not implemented");
  if (local_res18[0] != (undefined8 *)0x0) {
    pQVar3 = (QTextStream *)(**(code **)*local_res18[0])(local_res18[0],1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}

/* [VA: 0x1403ef580 | MOBILeditForensic.exe.c:640877] */
undefined1 FUN_1403ef580(void)

{
  return 1;
}

/* [VA: 0x1403ef590 | MOBILeditForensic.exe.c:640885] */
ulonglong FUN_1403ef590(longlong param_1,longlong *param_2)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  longlong lVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  longlong *plVar7;
  void *pvVar8;
  undefined8 *local_res8;
  longlong *local_res10;
  undefined1 local_b8;
  undefined7 uStack_b7;
  undefined8 local_a8;
  ulonglong uStack_a0;
  undefined8 local_98;
  longlong *local_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined **local_38;
  undefined8 uStack_30;
  
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_88 = *(undefined8 *)(param_1 + 0x28);
  uStack_80 = *(undefined8 *)(param_1 + 0x30);
  local_res10 = param_2;
  FUN_14044b9a0(&local_98,&local_88);
  FUN_14044deb0(&local_98,(longlong *)&local_b8,param_2);
  if (param_2[2] == 0) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x234);
    QTextStream::operator<<((QTextStream *)*puVar5,"Fscrypt key is empty");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    if (0xf < uStack_a0) {
      pvVar3 = (void *)CONCAT71(uStack_b7,local_b8);
      pvVar8 = pvVar3;
      if ((0xfff < uStack_a0 + 1) &&
         (pvVar8 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8 = 0;
    if (local_90 != (longlong *)0x0) {
      LOCK();
      plVar7 = local_90 + 1;
      lVar4 = *plVar7;
      *(int *)plVar7 = (int)*plVar7 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)*local_90)(local_90);
        LOCK();
        piVar1 = (int *)((longlong)local_90 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*local_90 + 8))(local_90);
        }
      }
    }
    uVar6 = FUN_1400f48a0(param_2);
    return uVar6 & 0xffffffffffffff00;
  }
  puVar5 = *(undefined8 **)(param_1 + 0x18);
  local_res8 = &local_68;
  local_68 = 0;
  uStack_60 = 0;
  local_58 = 0;
  uStack_50 = 0;
  local_48 = 0;
  uStack_40 = 0;
  local_38 = (undefined **)0x0;
  uStack_30 = 0;
  FUN_140293c50(&local_68,(undefined8 *)&local_b8);
  local_38 = &PTR_FUN_141ce6490;
  uStack_30 = 0x14357d4b2;
  plVar7 = FUN_140293c50(&local_88,param_2);
  uVar6 = FUN_1404192c0(puVar5,*(longlong **)(param_1 + 8),2,plVar7,&local_68);
  if (0xf < uStack_a0) {
    pvVar3 = (void *)CONCAT71(uStack_b7,local_b8);
    pvVar8 = pvVar3;
    if ((0xfff < uStack_a0 + 1) &&
       (pvVar8 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_a8 = 0;
  uStack_a0 = 0xf;
  local_b8 = 0;
  if (local_90 != (longlong *)0x0) {
    LOCK();
    plVar7 = local_90 + 1;
    lVar4 = *plVar7;
    *(int *)plVar7 = (int)*plVar7 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_90)(local_90);
      LOCK();
      piVar1 = (int *)((longlong)local_90 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_90 + 8))(local_90);
      }
    }
  }
  FUN_1400f48a0(param_2);
  return uVar6 & 0xff;
}

/* [VA: 0x1403ef800 | MOBILeditForensic.exe.c:641023] */
ulonglong FUN_1403ef800(longlong param_1,longlong *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  void *pvVar4;
  longlong lVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  QTextStream *this;
  QByteArray *pQVar8;
  void *pvVar9;
  undefined8 *local_res8;
  longlong *local_res10;
  basic_string<> local_res18 [8];
  undefined8 *local_res20;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  longlong *local_50;
  longlong local_48;
  longlong lStack_40;
  longlong local_38;
  longlong lStack_30;
  
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_68 = *(undefined8 *)(param_1 + 0x28);
  uStack_60 = *(undefined8 *)(param_1 + 0x30);
  local_res10 = param_2;
  FUN_14044b9a0(&local_58,&local_68);
  if (param_2[2] != 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res20,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x243);
    this = QTextStream::operator<<((QTextStream *)*puVar6,"Install metadata encryption key: ");
    pQVar8 = (QByteArray *)QByteArray::fromStdString(local_res18);
    pQVar8 = (QByteArray *)QByteArray::toHex(pQVar8);
    QTextStream::operator<<(this,pQVar8);
    QByteArray::~QByteArray((QByteArray *)&local_res8);
    QByteArray::~QByteArray((QByteArray *)local_res18);
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    puVar6 = *(undefined8 **)(param_1 + 0x18);
    local_48 = *param_2;
    lStack_40 = param_2[1];
    local_38 = param_2[2];
    lStack_30 = param_2[3];
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    uVar7 = FUN_1404191e0(puVar6,*(longlong **)(param_1 + 8),0,&local_48);
    if (local_50 != (longlong *)0x0) {
      LOCK();
      plVar2 = local_50 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*local_50)(local_50);
        LOCK();
        piVar1 = (int *)((longlong)local_50 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_50 + 8))(local_50);
        }
      }
    }
    if (0xf < (ulonglong)param_2[3]) {
      pvVar4 = (void *)*param_2;
      pvVar9 = pvVar4;
      if ((0xfff < param_2[3] + 1U) &&
         (pvVar9 = *(void **)((longlong)pvVar4 + -8),
         0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar9);
    }
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    return uVar7 & 0xff;
  }
  lVar5 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar5,&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                         ,0x23f);
  QTextStream::operator<<((QTextStream *)*puVar6,"Metadata key is empty");
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  if (local_50 != (longlong *)0x0) {
    LOCK();
    plVar2 = local_50 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_50)(local_50);
      LOCK();
      piVar1 = (int *)((longlong)local_50 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_50 + 8))(local_50);
      }
    }
  }
  uVar7 = FUN_1400f48a0(param_2);
  return uVar7 & 0xffffffffffffff00;
}

/* [VA: 0x1403efa70 | MOBILeditForensic.exe.c:641148] */
longlong * FUN_1403efa70(longlong *param_1,char param_2,longlong *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  longlong lVar4;
  __uint64 _Var5;
  longlong local_48 [8];
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  local_48[1] = 0;
  if (param_2 == '\0') {
    local_48[2] = 5;
    local_48[3] = 0xf;
    local_48[0] = 0x617461642f;
    local_48[6] = 8;
    local_48[7] = 0xf;
    local_48[4] = 0x6174616479656b2f;
    local_48[5] = 0;
    FUN_1403e8bc0(param_1,local_48,2);
    _Var5 = 2;
  }
  else {
    local_48[2] = 9;
    local_48[3] = 0xf;
    local_48[0] = 0x7461646174656d2f;
    local_48[1] = 0x61;
    FUN_1403e8bc0(param_1,local_48,1);
    _Var5 = 1;
  }
  _eh_vector_destructor_iterator_(local_48,0x20,_Var5,FUN_1400f48a0);
  lVar1 = param_3[1];
  lVar4 = *param_3;
  if (lVar4 != lVar1) {
    puVar3 = (undefined8 *)(lVar4 + 0x20);
    do {
      plVar2 = (longlong *)param_1[1];
      if (plVar2 == (longlong *)param_1[2]) {
        FUN_14030de90(param_1,plVar2,puVar3);
      }
      else {
        FUN_140293c50(plVar2,puVar3);
        param_1[1] = param_1[1] + 0x20;
      }
      lVar4 = lVar4 + 0x40;
      puVar3 = puVar3 + 8;
    } while (lVar4 != lVar1);
  }
  return param_1;
}

/* [VA: 0x1403efbf0 | MOBILeditForensic.exe.c:641204] */
ulonglong FUN_1403efbf0(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  uint uVar1;
  QMapDataBase *pQVar2;
  code *pcVar3;
  bool bVar4;
  int iVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  
  if (*(int *)(*param_1 + 4) != 0) {
    return CONCAT71((int7)((ulonglong)*param_1 >> 8),1);
  }
  uVar6 = FUN_1404184b0(param_1[3]);
  pcVar3 = shared_null_exref;
  iVar5 = (int)uVar6;
  if (iVar5 == 1) {
    uVar7 = FUN_1403f0cc0(param_1,param_2,param_3,param_4);
    return uVar7;
  }
  if (iVar5 == 2) {
    bVar4 = FUN_1403efcc0(param_1,'\0');
    return CONCAT71(extraout_var_00,bVar4);
  }
  if (iVar5 == 3) {
    bVar4 = FUN_1403efcc0(param_1,'\x01');
    return CONCAT71(extraout_var,bVar4);
  }
  pQVar2 = (QMapDataBase *)*param_1;
  *param_1 = (longlong)shared_null_exref;
  if (*(int *)pQVar2 == 0) {
LAB_1403efc56:
    FUN_1403edd80(pQVar2);
  }
  else if (*(int *)pQVar2 != -1) {
    LOCK();
    iVar5 = *(int *)pQVar2;
    *(int *)pQVar2 = *(int *)pQVar2 + -1;
    UNLOCK();
    if (iVar5 == 1) goto LAB_1403efc56;
  }
  uVar1 = *(uint *)pcVar3;
  uVar7 = (ulonglong)uVar1;
  if (uVar1 != 0) {
    if (uVar1 == 0xffffffff) goto LAB_1403efc79;
    LOCK();
    iVar5 = *(int *)pcVar3;
    *(int *)pcVar3 = *(int *)pcVar3 + -1;
    UNLOCK();
    if (iVar5 != 1) goto LAB_1403efc79;
  }
  uVar7 = FUN_1403edd80((QMapDataBase *)pcVar3);
LAB_1403efc79:
  return uVar7 & 0xffffffffffffff00;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] AndroidDecrypt::unlockFbeHierarchy (VA: 0x1403efcc0)
 * Original Unit : AndroidDecrypt.cpp
 * Source Line   : MOBILeditForensic.exe.c:641265
 * REA Evidence  : ev_f96395fc72b5b047fd2e137bb3f984e7552218124afba8c229b6708a006577e6
 * Role          : 4-stage FBE unlock state machine (Metadata -> Global DE -> User 0 DE -> Per-User CE & Gatekeeper/spblob routing)
 * ========================================================================== */
bool FUN_1403efcc0(longlong *param_1,char param_2)

{
  int *piVar1;
  int iVar2;
  byte bVar3;
  char cVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  undefined4 *puVar9;
  QMapNodeBase *pQVar10;
  undefined8 uVar11;
  void **ppvVar12;
  void **ppvVar13;
  void **ppvVar14;
  void **ppvVar15;
  void *pvVar16;
  undefined8 ****ppppuVar17;
  uint *puVar18;
  bool bVar19;
  undefined8 *local_res8;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined8 *local_548;
  longlong lStack_540;
  ulonglong local_538;
  ulonglong local_530;
  void *local_528;
  void *pvStack_520;
  undefined8 local_518;
  ulonglong local_510;
  undefined8 *local_508;
  undefined8 *local_500;
  undefined8 *local_4f8;
  void *local_4f0;
  undefined8 uStack_4e8;
  undefined8 local_4e0;
  ulonglong local_4d8;
  void *local_4d0;
  undefined8 uStack_4c8;
  undefined8 local_4c0;
  ulonglong local_4b8;
  uint *local_4b0;
  uint *local_4a8;
  longlong local_4a0;
  undefined8 local_498;
  longlong *local_490;
  undefined8 local_488;
  undefined8 local_480;
  undefined8 local_478;
  undefined8 local_470 [4];
  undefined8 local_450 [4];
  undefined8 local_430 [4];
  undefined8 local_410 [5];
  undefined8 ***local_3e8;
  undefined8 local_3e0;
  longlong local_3d8;
  undefined8 uStack_3d0;
  undefined8 local_3c8;
  undefined8 local_3c0;
  undefined8 local_3b8;
  undefined8 uStack_3b0;
  undefined8 local_3a8;
  undefined8 local_3a0;
  undefined8 local_398;
  undefined8 uStack_390;
  undefined8 local_388;
  undefined8 local_380;
  undefined8 local_378;
  undefined8 uStack_370;
  undefined8 local_368;
  undefined8 local_360;
  int local_358;
  undefined8 *local_348;
  undefined8 *local_340;
  undefined8 *local_338;
  undefined8 *local_330;
  undefined8 *local_328;
  undefined8 *local_320;
  undefined8 local_318;
  char local_310;
  undefined8 ***local_308;
  undefined8 uStack_300;
  undefined8 local_2f8;
  ulonglong local_2f0;
  undefined8 local_2e8;
  undefined8 local_2e0;
  undefined8 local_2d8;
  undefined8 local_2d0;
  undefined8 uStack_2c8;
  undefined8 local_2c0;
  undefined8 local_2b8;
  undefined8 local_2b0;
  undefined8 uStack_2a8;
  undefined8 local_2a0;
  undefined8 local_298;
  undefined8 local_288;
  undefined8 uStack_280;
  undefined8 local_278;
  undefined8 local_270;
  undefined8 local_260;
  undefined8 uStack_258;
  undefined8 local_250;
  undefined8 local_248;
  undefined8 local_240;
  undefined8 uStack_238;
  undefined8 local_230;
  undefined8 local_228;
  undefined8 local_220;
  undefined8 uStack_218;
  undefined8 local_210;
  undefined8 local_208;
  undefined8 local_1f8 [4];
  undefined4 local_1d8 [104];
  
  if (param_1[6] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[6] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_548 = (undefined8 *)param_1[5];
  lStack_540 = param_1[6];
  FUN_14044b9a0(&local_498,&local_548);
  if (param_2 == '\0') {
LAB_1403efd91:
    plVar5 = FUN_1403ec3e0((longlong)param_1,(longlong *)&local_4b0,1,(undefined8 *)0x0);
    bVar3 = FUN_1403f1480((longlong)param_1,plVar5,'\0');
    FUN_1403ea540((longlong *)&local_4b0);
    if (bVar3 == 0) {
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                             ,0x126);
      QTextStream::operator<<((QTextStream *)*puVar7,"Failed installing enablefilecrypto key");
    }
    else {
      plVar5 = FUN_1403ec3e0((longlong)param_1,(longlong *)&local_4b0,2,(undefined8 *)0x0);
      bVar3 = FUN_1403f1480((longlong)param_1,plVar5,'\0');
      FUN_1403ea540((longlong *)&local_4b0);
      if (bVar3 != 0) {
        FUN_14044e830(&local_498,(longlong *)&local_4b0);
        for (puVar18 = local_4b0; puVar18 != local_4a8; puVar18 = puVar18 + 1) {
          ppppuVar17 = (undefined8 ****)(ulonglong)*puVar18;
          FUN_1403ec3e0((longlong)param_1,(longlong *)&local_528,3,ppppuVar17);
          if (local_528 == pvStack_520) {
            lVar6 = FUN_1400e1f80();
            puVar7 = FUN_140565240(lVar6,&local_res8,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                   ,0x135);
            pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
            pQVar8 = QTextStream::operator<<(pQVar8,*puVar18);
            QTextStream::operator<<(pQVar8,": Prepare unlockUser0Key failed");
            puVar7 = local_res8;
LAB_1403eff35:
            if (puVar7 != (undefined8 *)0x0) {
              (**(code **)*puVar7)(puVar7,1);
            }
            FUN_1403ea540((longlong *)&local_528);
          }
          else {
            if (*(longlong *)((longlong)local_528 + 0xb0) != 0) {
              local_548 = (undefined8 *)((longlong)local_528 + 0xa0);
              if (0xf < *(ulonglong *)((longlong)local_528 + 0xb8)) {
                local_548 = *(undefined8 **)((longlong)local_528 + 0xa0);
              }
              lStack_540 = *(longlong *)((longlong)local_528 + 0xb0);
              local_538 = 0;
              cVar4 = (**(code **)(*(longlong *)param_1[1] + 0x30))
                                ((longlong *)param_1[1],&local_548);
              if (cVar4 == '\0') {
                lVar6 = FUN_1400e1f80();
                puVar7 = FUN_140565240(lVar6,&local_res18,2,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                       ,0x13f);
                pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
                pQVar8 = QTextStream::operator<<(pQVar8,*puVar18);
                QTextStream::operator<<
                          (pQVar8,": Prepare unlockUserKey - failed getting keymaster key info");
                puVar7 = local_res18;
                goto LAB_1403eff35;
              }
              if ((local_538 & 2) != 0) {
                FUN_140416b90(*(longlong **)(param_1[1] + 0x18));
              }
            }
            FUN_1403ea540((longlong *)&local_528);
            puVar7 = FUN_140450970(&local_498,&local_4d0,(ulonglong)*puVar18);
            lVar6 = puVar7[2];
            if (0xf < local_4b8) {
              pvVar16 = local_4d0;
              if ((0xfff < local_4b8 + 1) &&
                 (pvVar16 = *(void **)((longlong)local_4d0 + -8),
                 0x1f < (ulonglong)((longlong)local_4d0 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar16);
            }
            if (lVar6 == 0) {
              local_318._0_4_ = 0;
              local_318._4_4_ = 0xe;
              uStack_300 = 0;
              local_2f8 = 0;
              local_2f0 = 0xf;
              local_308 = (undefined8 ****)0x0;
              local_2e8 = 0;
              local_2e0 = 0;
              local_2d8 = 0;
              uStack_2c8 = 0;
              local_2c0 = 0;
              local_2b8 = 0xf;
              local_2d0 = 0;
              uStack_2a8 = 0;
              local_2a0 = 0;
              local_298 = 0xf;
              local_2b0 = 0;
              uStack_280 = 0;
              local_278 = 0;
              local_270 = 0xf;
              local_288 = 0;
              uStack_258 = 0;
              local_250 = 0;
              local_248 = 0xf;
              local_260 = 0;
              uStack_238 = 0;
              local_230 = 0;
              local_228 = 0xf;
              local_240 = 0;
              uStack_218 = 0;
              local_210 = 0;
              local_208 = 0xf;
              local_220 = 0;
              FUN_1404508a0(&local_498,(undefined8 ****)&local_318,(ulonglong)*puVar18,ppppuVar17);
              if (local_318._4_4_ == 0) {
                puVar9 = FUN_1404153a0(local_1d8);
                pQVar10 = FUN_1403eb550(param_1,puVar18);
                FUN_1403eb230((undefined4 *)pQVar10,puVar9);
                FUN_1403a0ce0((longlong)local_1d8);
                FUN_1403eac00((longlong)&local_318);
              }
              else {
                local_3e8 = &local_308;
                if (0xf < local_2f0) {
                  local_3e8 = local_308;
                }
                local_3e0 = local_2f8;
                uStack_3d0 = 0;
                local_3c8 = 0;
                local_3c0 = 0xf;
                local_3d8 = 0;
                uStack_3b0 = 0;
                local_3a8 = 0;
                local_3a0 = 0xf;
                local_3b8 = 0;
                uStack_390 = 0;
                local_388 = 0;
                local_380 = 0xf;
                local_398 = 0;
                uStack_370 = 0;
                local_368 = 0;
                local_360 = 0xf;
                local_378 = 0;
                local_358 = 0;
                cVar4 = (**(code **)(*(longlong *)param_1[1] + 0x18))
                                  ((longlong *)param_1[1],&local_3e8);
                if (cVar4 == '\0') {
                  lVar6 = FUN_1400e1f80();
                  puVar7 = FUN_140565240(lVar6,&local_res20,3,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                         ,0x15a);
                  pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
                  pQVar8 = QTextStream::operator<<(pQVar8,*puVar18);
                  QTextStream::operator<<(pQVar8,": Failed getting gatekeeper signature material");
                  if (local_res20 != (undefined8 *)0x0) {
                    (**(code **)*local_res20)(local_res20,1);
                  }
                  if (local_310 == '\0') {
                    lVar6 = FUN_1400e1f80();
                    puVar7 = FUN_140565240(lVar6,&local_338,2,
                                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                           ,0x188);
                    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
                    pQVar8 = QTextStream::operator<<(pQVar8,*puVar18);
                    QTextStream::operator<<
                              (pQVar8,
                               ": Cannot brute force non-synthetic password without gatekeeper");
                    if (local_338 != (undefined8 *)0x0) {
                      (**(code **)*local_338)(local_338,1);
                    }
                  }
                  else {
                    lVar6 = FUN_1400e1f80();
                    puVar7 = FUN_140565240(lVar6,&local_348,5,
                                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                           ,0x17d);
                    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
                    pQVar8 = QTextStream::operator<<(pQVar8,*puVar18);
                    QTextStream::operator<<
                              (pQVar8,": Brute force synthetic password without gatekeeper");
                    if (local_348 != (undefined8 *)0x0) {
                      (**(code **)*local_348)(local_348,1);
                    }
                    uStack_4c8 = 0;
                    local_4c0 = 0;
                    local_4b8 = 0xf;
                    local_4d0 = (void *)0x0;
                    uStack_4e8 = 0;
                    local_4e0 = 0;
                    local_4d8 = 0xf;
                    local_4f0 = (void *)0x0;
                    pvStack_520 = (void *)0x0;
                    local_518 = 0;
                    local_510 = 0xf;
                    local_528 = (void *)0x0;
                    lStack_540 = 0;
                    local_538 = 0;
                    local_530 = 0xf;
                    local_548 = (undefined8 *)0x0;
                    uVar11 = FUN_140453e30(&local_498,(longlong)&local_318,&local_548,
                                           (uint *)&local_4d0,(longlong *)&local_4f0,&local_528);
                    if (0xf < local_530) {
                      puVar7 = local_548;
                      if ((0xfff < local_530 + 1) &&
                         (puVar7 = (undefined8 *)local_548[-1],
                         0x1f < (ulonglong)((longlong)local_548 + (-8 - (longlong)puVar7)))) {
                    // WARNING: Subroutine does not return
                        _invalid_parameter_noinfo_noreturn();
                      }
                      thunk_FUN_140e3676c(puVar7);
                    }
                    if ((char)uVar11 == '\0') {
                      lVar6 = FUN_1400e1f80();
                      puVar7 = FUN_140565240(lVar6,&local_340,2,
                                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                             ,0x180);
                      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
                      pQVar8 = QTextStream::operator<<(pQVar8,*puVar18);
                      QTextStream::operator<<(pQVar8,": Unwrap spblob password failed");
                      if (local_340 != (undefined8 *)0x0) {
                        (**(code **)*local_340)(local_340,1);
                      }
                      if (0xf < local_510) {
                        pvVar16 = local_528;
                        if ((0xfff < local_510 + 1) &&
                           (pvVar16 = *(void **)((longlong)local_528 - 8),
                           0x1f < (ulonglong)((longlong)local_528 + (-8 - (longlong)pvVar16)))) {
LAB_1403f0c36:
                    // WARNING: Subroutine does not return
                          _invalid_parameter_noinfo_noreturn();
                        }
                        thunk_FUN_140e3676c(pvVar16);
                      }
                    }
                    else {
                      local_320 = local_1f8;
                      ppvVar12 = (void **)FUN_140293c50(local_1f8,&local_528);
                      local_4f8 = local_450;
                      ppvVar13 = (void **)FUN_140293c50(local_450,&local_4f0);
                      local_508 = local_430;
                      ppvVar14 = (void **)FUN_140293c50(local_430,&local_4d0);
                      local_500 = local_410;
                      ppvVar15 = (void **)FUN_140293c50(local_410,&local_288);
                      local_488 = local_2e8;
                      local_480 = local_2e0;
                      local_478 = local_2d8;
                      FUN_140293c50(local_470,&local_2d0);
                      puVar9 = FUN_1404145d0(local_1d8,local_318._4_4_,&local_488,ppvVar15,ppvVar14,
                                             ppvVar13,ppvVar12);
                      pQVar10 = FUN_1403eb550(param_1,puVar18);
                      FUN_1403eb230((undefined4 *)pQVar10,puVar9);
                      FUN_1403a0ce0((longlong)local_1d8);
                      if (0xf < local_510) {
                        pvVar16 = local_528;
                        if ((0xfff < local_510 + 1) &&
                           (pvVar16 = *(void **)((longlong)local_528 - 8),
                           0x1f < (ulonglong)((longlong)local_528 + (-8 - (longlong)pvVar16))))
                        goto LAB_1403f0c36;
                        thunk_FUN_140e3676c(pvVar16);
                      }
                    }
                    local_528 = (void *)((ulonglong)local_528 & 0xffffffffffffff00);
                    local_510 = 0xf;
                    local_518 = 0;
                    if (0xf < local_4d8) {
                      pvVar16 = local_4f0;
                      if ((0xfff < local_4d8 + 1) &&
                         (pvVar16 = *(void **)((longlong)local_4f0 + -8),
                         0x1f < (ulonglong)((longlong)local_4f0 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
                        _invalid_parameter_noinfo_noreturn();
                      }
                      thunk_FUN_140e3676c(pvVar16);
                    }
                    local_4f0 = (void *)((ulonglong)local_4f0 & 0xffffffffffffff00);
                    local_4d8 = 0xf;
                    local_4e0 = 0;
                    if (0xf < local_4b8) {
                      pvVar16 = local_4d0;
                      if ((0xfff < local_4b8 + 1) &&
                         (pvVar16 = *(void **)((longlong)local_4d0 + -8),
                         0x1f < (ulonglong)((longlong)local_4d0 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
                        _invalid_parameter_noinfo_noreturn();
                      }
                      thunk_FUN_140e3676c(pvVar16);
                    }
                    local_4c0 = 0;
                    local_4b8 = 0xf;
                    local_4d0 = (void *)((ulonglong)local_4d0 & 0xffffffffffffff00);
                  }
LAB_1403f072e:
                  FUN_1403ea070(&local_3d8);
                  FUN_1403eac00((longlong)&local_318);
                }
                else {
                  if (local_310 == '\0') {
                    lVar6 = FUN_1400e1f80();
                    puVar7 = FUN_140565240(lVar6,&local_328,5,
                                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                           ,0x16e);
                    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
                    pQVar8 = QTextStream::operator<<(pQVar8,*puVar18);
                    QTextStream::operator<<
                              (pQVar8,": Brute force non-synthetic password with gatekeeper");
                    if (local_328 != (undefined8 *)0x0) {
                      (**(code **)*local_328)(local_328,1);
                    }
                    if (local_358 == 0) {
                      local_548 = local_410;
                      ppvVar12 = (void **)FUN_140293c50(local_410,&local_378);
                      local_500 = local_430;
                      ppvVar13 = (void **)FUN_140293c50(local_430,&local_3b8);
                      ppvVar14 = (void **)FUN_140293c50(local_450,&local_3d8);
                      puVar9 = FUN_140413970(local_1d8,local_318._4_4_,ppvVar14,ppvVar13,ppvVar12);
                      pQVar10 = FUN_1403eb550(param_1,puVar18);
                      FUN_1403eb230((undefined4 *)pQVar10,puVar9);
                    }
                    else {
                      if (local_358 != 1) goto LAB_1403f072e;
                      local_548 = local_410;
                      ppvVar12 = (void **)FUN_140293c50(local_410,&local_378);
                      local_500 = local_430;
                      ppvVar13 = (void **)FUN_140293c50(local_430,&local_398);
                      local_508 = local_450;
                      ppvVar14 = (void **)FUN_140293c50(local_450,&local_3b8);
                      ppvVar15 = (void **)FUN_140293c50(local_1f8,&local_3d8);
                      puVar9 = FUN_140413530(local_1d8,local_318._4_4_,ppvVar15,ppvVar14,ppvVar13,
                                             ppvVar12);
                      pQVar10 = FUN_1403eb550(param_1,puVar18);
                      FUN_1403eb230((undefined4 *)pQVar10,puVar9);
                    }
                  }
                  else {
                    lVar6 = FUN_1400e1f80();
                    puVar7 = FUN_140565240(lVar6,&local_330,5,
                                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                           ,0x15f);
                    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"User ");
                    pQVar8 = QTextStream::operator<<(pQVar8,*puVar18);
                    QTextStream::operator<<
                              (pQVar8,": Brute force synthetic password with gatekeeper");
                    if (local_330 != (undefined8 *)0x0) {
                      (**(code **)*local_330)(local_330,1);
                    }
                    if (local_358 == 0) {
                      local_548 = local_410;
                      ppvVar12 = (void **)FUN_140293c50(local_410,&local_378);
                      local_500 = local_430;
                      ppvVar13 = (void **)FUN_140293c50(local_430,&local_3b8);
                      local_508 = local_450;
                      ppvVar14 = (void **)FUN_140293c50(local_450,&local_3d8);
                      local_488 = local_2e8;
                      local_480 = local_2e0;
                      local_478 = local_2d8;
                      FUN_140293c50(local_470,&local_2d0);
                      puVar9 = FUN_1404141c0(local_1d8,local_318._4_4_,&local_488,ppvVar14,ppvVar13,
                                             ppvVar12);
                      pQVar10 = FUN_1403eb550(param_1,puVar18);
                      FUN_1403eb230((undefined4 *)pQVar10,puVar9);
                    }
                    else {
                      if (local_358 != 1) goto LAB_1403f072e;
                      local_548 = local_410;
                      ppvVar12 = (void **)FUN_140293c50(local_410,&local_378);
                      local_500 = local_430;
                      ppvVar13 = (void **)FUN_140293c50(local_430,&local_398);
                      local_508 = local_450;
                      ppvVar14 = (void **)FUN_140293c50(local_450,&local_3b8);
                      local_4f8 = local_1f8;
                      ppvVar15 = (void **)FUN_140293c50(local_1f8,&local_3d8);
                      local_488 = local_2e8;
                      local_480 = local_2e0;
                      local_478 = local_2d8;
                      FUN_140293c50(local_470,&local_2d0);
                      puVar9 = FUN_140413cf0(local_1d8,local_318._4_4_,&local_488,ppvVar15,ppvVar14,
                                             ppvVar13,ppvVar12);
                      pQVar10 = FUN_1403eb550(param_1,puVar18);
                      FUN_1403eb230((undefined4 *)pQVar10,puVar9);
                    }
                  }
                  FUN_1403a0ce0((longlong)local_1d8);
                  FUN_1403ea070(&local_3d8);
                  FUN_1403eac00((longlong)&local_318);
                }
              }
            }
            else {
              puVar9 = FUN_1404153a0(local_1d8);
              pQVar10 = FUN_1403eb550(param_1,puVar18);
              FUN_1403eb230((undefined4 *)pQVar10,puVar9);
              FUN_1403a0ce0((longlong)local_1d8);
            }
          }
        }
        if (local_4b0 != (uint *)0x0) {
          puVar18 = local_4b0;
          if ((0xfff < (ulonglong)((local_4a0 - (longlong)local_4b0 >> 2) * 4)) &&
             (puVar18 = *(uint **)(local_4b0 + -2),
             0x1f < (ulonglong)((longlong)local_4b0 + (-8 - (longlong)puVar18)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(puVar18);
        }
        bVar19 = *(int *)(*param_1 + 4) != 0;
        goto LAB_1403f0c5f;
      }
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                             ,299);
      QTextStream::operator<<((QTextStream *)*puVar7,"Failed installing init_user_0 key");
    }
  }
  else {
    plVar5 = FUN_1403ec3e0((longlong)param_1,(longlong *)&local_4b0,0,(undefined8 *)0x0);
    bVar3 = FUN_1403f1480((longlong)param_1,plVar5,'\x01');
    FUN_1403ea540((longlong *)&local_4b0);
    if (bVar3 != 0) goto LAB_1403efd91;
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0x120);
    QTextStream::operator<<((QTextStream *)*puVar7,"Failed installing metadata key");
  }
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  bVar19 = false;
LAB_1403f0c5f:
  if (local_490 != (longlong *)0x0) {
    LOCK();
    plVar5 = local_490 + 1;
    lVar6 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*local_490)(local_490);
      LOCK();
      piVar1 = (int *)((longlong)local_490 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_490 + 8))(local_490);
      }
    }
  }
  return bVar19;
}

/* [VA: 0x1403f0cc0 | MOBILeditForensic.exe.c:641841] */
undefined8 FUN_1403f0cc0(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  char cVar4;
  ulonglong uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  undefined4 *puVar9;
  QMapNodeBase *pQVar10;
  longlong *plVar11;
  void **ppvVar12;
  void **ppvVar13;
  void *pvVar14;
  int local_res8 [2];
  undefined8 *local_res10;
  undefined8 *local_res18;
  undefined8 *local_res20;
  void *local_3e8;
  longlong lStack_3e0;
  void *local_3d8;
  undefined8 local_3d0;
  undefined8 local_3c8;
  undefined8 local_3c0;
  undefined8 local_3b8;
  undefined8 local_3b0 [4];
  undefined8 local_390;
  longlong *local_388;
  undefined8 ****local_378;
  undefined8 local_370;
  void **local_368;
  longlong local_360 [13];
  undefined8 local_2f8;
  undefined8 local_2f0;
  undefined8 local_2e8;
  undefined8 local_2e0;
  undefined8 local_2d8;
  undefined8 uStack_2d0;
  undefined8 local_2c8;
  undefined8 uStack_2c0;
  undefined8 ****local_2b8;
  undefined8 uStack_2b0;
  undefined8 local_2a8;
  ulonglong local_2a0;
  undefined8 local_298;
  undefined8 uStack_290;
  undefined8 local_288;
  undefined8 uStack_280;
  undefined8 local_278;
  undefined8 uStack_270;
  undefined8 local_268;
  undefined8 uStack_260;
  undefined1 local_258;
  undefined7 uStack_257;
  undefined8 local_248;
  ulonglong uStack_240;
  undefined8 local_238 [4];
  undefined8 local_218 [4];
  undefined8 local_1f8 [4];
  undefined4 local_1d8 [106];
  
  if (param_1[6] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[6] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_3e8 = (void *)param_1[5];
  lStack_3e0 = param_1[6];
  FUN_1404552a0(&local_390,&local_3e8);
  FUN_140418100((longlong *)param_1[3],(undefined8 *)&local_258,param_3,param_4);
  uVar5 = FUN_140456590(&local_390,(undefined8 *)&local_258,param_3,param_4);
  if ((char)uVar5 == '\0') {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0xec);
    QTextStream::operator<<((QTextStream *)*puVar7,"Invalid FDE crypto footer");
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
    uVar8 = 0;
    goto LAB_1403f13ce;
  }
  local_2f8 = 0;
  local_2f0 = 0;
  local_2e8 = 0;
  local_2e0 = 0;
  uStack_2d0 = 0;
  local_2c8 = 0;
  uStack_2c0 = 0xf;
  local_2d8 = 0;
  uStack_2b0 = 0;
  local_2a8 = 0;
  local_2a0 = 0xf;
  local_2b8 = (undefined8 *****)0x0;
  uStack_290 = 0;
  local_288 = 0;
  uStack_280 = 0xf;
  local_298 = 0;
  uStack_270 = 0;
  local_268 = 0;
  uStack_260 = 0xf;
  local_278 = 0;
  uVar8 = FUN_140456150(&local_390,(undefined8 *)&local_258,(undefined4 *)&local_2f8);
  if ((char)uVar8 == '\0') {
LAB_1403f1370:
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                           ,0xf3);
    QTextStream::operator<<((QTextStream *)*puVar7,"Failed loading FDE password data");
LAB_1403f13ab:
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
LAB_1403f13c1:
    uVar8 = 0;
  }
  else {
    uVar5 = FUN_1404564a0(&local_390,(undefined8 *)&local_258,local_res8);
    if ((char)uVar5 == '\0') goto LAB_1403f1370;
    if (local_res8[0] != 0) {
      if ((int)local_2f8 != -1) {
        if ((int)local_2f8 == 1) {
          local_res10 = local_238;
          ppvVar12 = (void **)FUN_140293c50(local_238,&local_298);
          local_3c8 = local_2f0;
          local_3c0 = local_2e8;
          local_3b8 = local_2e0;
          FUN_140293c50(local_3b0,&local_2d8);
          puVar9 = FUN_140414aa0(local_1d8,local_res8[0],&local_3c8,ppvVar12);
          local_res10 = (undefined8 *)((ulonglong)local_res10 & 0xffffffff00000000);
          pQVar10 = FUN_1403eb550(param_1,(uint *)&local_res10);
          FUN_1403eb230((undefined4 *)pQVar10,puVar9);
          FUN_1403a0ce0((longlong)local_1d8);
          uVar8 = 1;
        }
        else if ((int)local_2f8 == 2) {
          local_res10 = local_238;
          ppvVar12 = (void **)FUN_140293c50(local_238,&local_298);
          local_3c8 = local_2f0;
          local_3c0 = local_2e8;
          local_3b8 = local_2e0;
          FUN_140293c50(local_3b0,&local_2d8);
          puVar9 = FUN_140414d30(local_1d8,local_res8[0],&local_3c8,ppvVar12);
          local_res10 = (undefined8 *)((ulonglong)local_res10 & 0xffffffff00000000);
          pQVar10 = FUN_1403eb550(param_1,(uint *)&local_res10);
          FUN_1403eb230((undefined4 *)pQVar10,puVar9);
          FUN_1403a0ce0((longlong)local_1d8);
          uVar8 = 1;
        }
        else {
          if ((int)local_2f8 != 5) goto LAB_1403f1333;
          local_378 = &local_2b8;
          if (0xf < local_2a0) {
            local_378 = local_2b8;
          }
          local_370 = local_2a8;
          local_3e8 = (void *)0x0;
          lStack_3e0 = 0;
          local_3e8 = (void *)FUN_140e361a4(0x58);
          *(void **)local_3e8 = local_3e8;
          *(void **)((longlong)local_3e8 + 8) = local_3e8;
          *(void **)((longlong)local_3e8 + 0x10) = local_3e8;
          *(undefined2 *)((longlong)local_3e8 + 0x18) = 0x101;
          local_368 = &local_3e8;
          local_360[1] = 0;
          local_360[2] = 0;
          local_360[3] = 0xf;
          local_360[0] = 0;
          local_360[5] = 0;
          local_360[6] = 0;
          local_360[7] = 0xf;
          local_360[4] = 0;
          local_360[9] = 0;
          local_360[10] = 0;
          local_360[0xb] = 0xf;
          local_360[8] = 0;
          cVar4 = (**(code **)(*(longlong *)param_1[1] + 0x20))((longlong *)param_1[1],&local_378);
          if (cVar4 == '\0') {
            lVar6 = FUN_1400e1f80();
            puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                                   ,0x10d);
            QTextStream::operator<<
                      ((QTextStream *)*puVar7,"Failed getting keymaster RSA key material");
            if (local_res10 != (undefined8 *)0x0) {
              (**(code **)*local_res10)(local_res10,1);
            }
            uVar8 = 0;
          }
          else {
            local_res10 = local_218;
            plVar11 = FUN_140293c50(local_218,local_360 + 8);
            local_res18 = local_1f8;
            ppvVar12 = (void **)FUN_140293c50(local_1f8,local_360);
            local_res20 = local_238;
            ppvVar13 = (void **)FUN_140293c50(local_238,&local_298);
            local_3c8 = local_2f0;
            local_3c0 = local_2e8;
            local_3b8 = local_2e0;
            FUN_140293c50(local_3b0,&local_2d8);
            puVar9 = FUN_140414fc0(local_1d8,local_res8[0],&local_3c8,ppvVar13,ppvVar12,plVar11);
            local_res10 = (undefined8 *)((ulonglong)local_res10 & 0xffffffff00000000);
            pQVar10 = FUN_1403eb550(param_1,(uint *)&local_res10);
            FUN_1403eb230((undefined4 *)pQVar10,puVar9);
            FUN_1403a0ce0((longlong)local_1d8);
            uVar8 = 1;
          }
          FUN_1403eaf50(local_360);
          FUN_1403e9060(&local_3e8,&local_3e8,*(longlong **)((longlong)local_3e8 + 8));
          thunk_FUN_140e3676c(local_3e8);
        }
        goto LAB_1403f13c4;
      }
LAB_1403f1333:
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecrypt.cpp"
                             ,0x115);
      QTextStream::operator<<((QTextStream *)*puVar7,"Unknown FDE key derivation type");
      goto LAB_1403f13ab;
    }
    puVar9 = FUN_1404153a0(local_1d8);
    local_res10 = (undefined8 *)((ulonglong)local_res10 & 0xffffffff00000000);
    pQVar10 = FUN_1403eb550(param_1,(uint *)&local_res10);
    FUN_1403eb230((undefined4 *)pQVar10,puVar9);
    FUN_1403a0ce0((longlong)local_1d8);
    if ((int)local_2f8 == 5) {
      local_378 = &local_2b8;
      if (0xf < local_2a0) {
        local_378 = local_2b8;
      }
      local_370 = local_2a8;
      local_3d8 = (void *)0x0;
      local_3d0 = 0;
      local_3d8 = (void *)FUN_140e361a4(0x58);
      *(void **)local_3d8 = local_3d8;
      *(void **)((longlong)local_3d8 + 8) = local_3d8;
      *(void **)((longlong)local_3d8 + 0x10) = local_3d8;
      *(undefined2 *)((longlong)local_3d8 + 0x18) = 0x101;
      local_368 = &local_3d8;
      local_360[1] = 0;
      local_360[2] = 0;
      local_360[3] = 0xf;
      local_360[0] = 0;
      local_360[5] = 0;
      local_360[6] = 0;
      local_360[7] = 0xf;
      local_360[4] = 0;
      local_360[9] = 0;
      local_360[10] = 0;
      local_360[0xb] = 0xf;
      local_360[8] = 0;
      cVar4 = (**(code **)(*(longlong *)param_1[1] + 0x20))((longlong *)param_1[1],&local_378);
      if (cVar4 != '\0') {
        FUN_1403eaf50(local_360);
        FUN_1403e9060(&local_3d8,&local_3d8,*(longlong **)((longlong)local_3d8 + 8));
        thunk_FUN_140e3676c(local_3d8);
        goto LAB_1403f0f8a;
      }
      FUN_1403eaf50(local_360);
      FUN_1403e9060(&local_3d8,&local_3d8,*(longlong **)((longlong)local_3d8 + 8));
      thunk_FUN_140e3676c(local_3d8);
      goto LAB_1403f13c1;
    }
LAB_1403f0f8a:
    FUN_140415a30(*(undefined8 **)(param_1[1] + 0x18),(QVariant *)&local_3e8,9);
    QVariant::~QVariant((QVariant *)&local_3e8);
    uVar8 = 1;
  }
LAB_1403f13c4:
  FUN_1403eae30((longlong)&local_2f8);
LAB_1403f13ce:
  if (0xf < uStack_240) {
    pvVar3 = (void *)CONCAT71(uStack_257,local_258);
    pvVar14 = pvVar3;
    if ((0xfff < uStack_240 + 1) &&
       (pvVar14 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar14);
  }
  local_248 = 0;
  uStack_240 = 0xf;
  local_258 = 0;
  if (local_388 != (longlong *)0x0) {
    LOCK();
    plVar11 = local_388 + 1;
    lVar6 = *plVar11;
    *(int *)plVar11 = (int)*plVar11 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*local_388)(local_388);
      LOCK();
      piVar1 = (int *)((longlong)local_388 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_388 + 8))(local_388);
      }
    }
  }
  return uVar8;
}

/* [VA: 0x1403f1480 | MOBILeditForensic.exe.c:642156] */
byte FUN_1403f1480(longlong param_1,longlong *param_2,char param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  ulonglong *puVar6;
  ulonglong uVar7;
  void *pvVar8;
  undefined8 ******ppppppuVar9;
  longlong lVar10;
  byte bVar11;
  void *local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  ulonglong local_80;
  undefined8 local_78;
  longlong *local_70;
  undefined8 ******local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong local_50;
  ulonglong local_48 [4];
  
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_98 = *(void **)(param_1 + 0x28);
  uStack_90 = *(undefined8 *)(param_1 + 0x30);
  FUN_14044b9a0(&local_78,&local_98);
  bVar11 = 0;
  lVar10 = *param_2;
  lVar4 = param_2[1];
  plVar5 = local_70;
  do {
    if (lVar10 == lVar4) {
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        plVar2 = plVar5 + 1;
        lVar10 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar10 == 1) {
          (**(code **)*plVar5)(plVar5);
          LOCK();
          piVar1 = (int *)((longlong)plVar5 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
          }
        }
      }
      return bVar11;
    }
    local_58 = 0;
    local_50 = 0xf;
    uStack_60 = 0;
    local_68 = (undefined8 ******)0x0;
    local_70 = plVar5;
    if (param_3 == '\0') {
      uStack_90 = 0;
      local_88 = 0;
      local_80 = 0xf;
      local_98 = (void *)0x0;
      puVar6 = FUN_140452ba0(&local_78,local_48,lVar10,(longlong)&local_98,&local_68);
      uVar7 = FUN_1403ef590(param_1,(longlong *)puVar6);
      bVar11 = bVar11 | (byte)uVar7;
      if (0xf < local_80) {
        pvVar8 = local_98;
        if ((0xfff < local_80 + 1) &&
           (pvVar8 = *(void **)((longlong)local_98 + -8),
           0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar8);
      }
      local_88 = 0;
      local_80 = 0xf;
      local_98 = (void *)((ulonglong)local_98 & 0xffffffffffffff00);
      if (0xf < local_50) {
        ppppppuVar9 = local_68;
        if ((0xfff < local_50 + 1) &&
           (ppppppuVar9 = (undefined8 ******)local_68[-1],
           0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)ppppppuVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        goto LAB_1403f169c;
      }
    }
    else {
      uStack_90 = 0;
      local_88 = 0;
      local_80 = 0xf;
      local_98 = (void *)0x0;
      puVar6 = FUN_140452ba0(&local_78,local_48,lVar10,(longlong)&local_98,&local_68);
      uVar7 = FUN_1403ef800(param_1,(longlong *)puVar6);
      bVar11 = bVar11 | (byte)uVar7;
      if (0xf < local_80) {
        pvVar8 = local_98;
        if ((0xfff < local_80 + 1) &&
           (pvVar8 = *(void **)((longlong)local_98 + -8),
           0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar8);
      }
      local_88 = 0;
      local_80 = 0xf;
      local_98 = (void *)((ulonglong)local_98 & 0xffffffffffffff00);
      if (0xf < local_50) {
        ppppppuVar9 = local_68;
        if ((0xfff < local_50 + 1) &&
           (ppppppuVar9 = (undefined8 ******)local_68[-1],
           0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)local_68[-1])))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
LAB_1403f169c:
        local_80 = 0xf;
        local_88 = 0;
        thunk_FUN_140e3676c(ppppppuVar9);
      }
    }
    lVar10 = lVar10 + 0xc0;
    plVar5 = local_70;
  } while( true );
}

/* [VA: 0x1403f1720 | MOBILeditForensic.exe.c:642296] */
bool FUN_1403f1720(longlong *param_1,longlong param_2,uint param_3)

{
  int *piVar1;
  
  piVar1 = (int *)FUN_1403ec310(param_1,param_3);
  if (*piVar1 == 0) {
    return false;
  }
  piVar1 = (int *)FUN_1403ec310(param_1,param_3);
  if (*piVar1 == 1) {
    return *(longlong *)(param_2 + 0x10) == 0;
  }
  return *(longlong *)(param_2 + 0x10) != 0;
}

/* [VA: 0x1403f17a0 | MOBILeditForensic.exe.c:642314] */
longlong FUN_1403f17a0(longlong param_1,undefined4 param_2,longlong *param_3)

{
  undefined8 *puVar1;
  longlong *plVar2;
  longlong local_res20;
  undefined8 local_28 [2];
  
  plVar2 = (longlong *)0x0;
  *(undefined8 *)(param_1 + 0x38) = 0;
  puVar1 = (undefined8 *)param_3[7];
  local_res20 = param_1;
  if (puVar1 != (undefined8 *)0x0) {
    plVar2 = (longlong *)(**(code **)*puVar1)(puVar1,param_1);
    *(longlong **)(param_1 + 0x38) = plVar2;
  }
  *(undefined4 *)(param_1 + 0x40) = param_2;
  *(undefined4 *)(param_1 + 0x44) = 0xffffffff;
  *(undefined8 *)(param_1 + 0x48) = 0;
  if (plVar2 != (longlong *)0x0) {
    local_res20 = 100;
    local_28[0] = 0;
    (**(code **)(*plVar2 + 0x10))(plVar2,local_28,&local_res20);
  }
  plVar2 = (longlong *)param_3[7];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_3);
    param_3[7] = 0;
  }
  return param_1;
}

/* [VA: 0x140413530 | MOBILeditForensic.exe.c:668026] */
// WARNING: Removing unreachable block (ram,0x0001404137b2)
// WARNING: Removing unreachable block (ram,0x000140413743)
// WARNING: Removing unreachable block (ram,0x0001404136d0)
// WARNING: Removing unreachable block (ram,0x000140413660)
// WARNING: Removing unreachable block (ram,0x000140413674)
// WARNING: Removing unreachable block (ram,0x00014041368d)
// WARNING: Removing unreachable block (ram,0x0001404136e3)
// WARNING: Removing unreachable block (ram,0x0001404136fc)
// WARNING: Removing unreachable block (ram,0x000140413756)
// WARNING: Removing unreachable block (ram,0x00014041376f)
// WARNING: Removing unreachable block (ram,0x0001404137c5)
// WARNING: Removing unreachable block (ram,0x0001404137de)

undefined4 *
FUN_140413530(undefined4 *param_1,undefined4 param_2,void **param_3,void **param_4,void **param_5,
             void **param_6)

{
  void *pvVar1;
  void *pvVar2;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  void *local_188;
  void *pvStack_180;
  void *local_178;
  undefined1 *puStack_170;
  void *local_168;
  void *pvStack_160;
  void *local_158;
  undefined1 *puStack_150;
  void *local_148;
  void *pvStack_140;
  void *local_138;
  undefined1 *puStack_130;
  void *local_128;
  void *pvStack_120;
  void *local_118;
  undefined1 *puStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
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
  
  local_178 = (void *)0x0;
  puStack_170 = &DAT_0000000f;
  pvStack_180 = (void *)0x0;
  local_188 = (void *)0x0;
  if (&local_188 != param_3) {
    local_188 = *param_3;
    pvStack_180 = param_3[1];
    local_178 = param_3[2];
    puStack_170 = param_3[3];
    param_3[2] = (void *)0x0;
    param_3[3] = &DAT_0000000f;
    *(undefined1 *)param_3 = 0;
  }
  puStack_150 = &DAT_0000000f;
  local_158 = (void *)0x0;
  pvStack_160 = (void *)0x0;
  local_168 = (void *)0x0;
  if (&local_168 != param_4) {
    local_168 = *param_4;
    pvStack_160 = param_4[1];
    local_158 = param_4[2];
    puStack_150 = param_4[3];
    param_4[2] = (void *)0x0;
    param_4[3] = &DAT_0000000f;
    *(undefined1 *)param_4 = 0;
  }
  puStack_130 = &DAT_0000000f;
  local_138 = (void *)0x0;
  pvStack_140 = (void *)0x0;
  local_148 = (void *)0x0;
  if (&local_148 != param_5) {
    local_148 = *param_5;
    pvStack_140 = param_5[1];
    local_138 = param_5[2];
    puStack_130 = param_5[3];
    param_5[2] = (void *)0x0;
    param_5[3] = &DAT_0000000f;
    *(undefined1 *)param_5 = 0;
  }
  puStack_110 = &DAT_0000000f;
  local_118 = (void *)0x0;
  pvStack_120 = (void *)0x0;
  local_128 = (void *)0x0;
  if (&local_128 != param_6) {
    local_128 = *param_6;
    pvStack_120 = param_6[1];
    local_118 = param_6[2];
    puStack_110 = param_6[3];
    param_6[2] = (void *)0x0;
    param_6[3] = &DAT_0000000f;
    *(undefined1 *)param_6 = 0;
  }
  uStack_30 = 0xf;
  local_38 = 0;
  uStack_40 = 0;
  local_48 = 0;
  uStack_50 = 0xf;
  local_58 = 0;
  uStack_60 = 0;
  local_68 = 0;
  uStack_70 = 0xf;
  local_78 = 0;
  uStack_80 = 0;
  local_88 = 0;
  uStack_90 = 0xf;
  local_98 = 0;
  uStack_a0 = 0;
  local_a8 = 0;
  uStack_b0 = 0xf;
  local_b8 = 0;
  uStack_c0 = 0;
  local_c8 = 0;
  uStack_d0 = 0xf;
  local_d8 = 0;
  uStack_e0 = 0;
  local_e8 = 0;
  uStack_f0 = 0xf;
  local_f8 = 0;
  uStack_100 = 0;
  local_108 = 0;
  uStack_190 = 0xf;
  local_198 = 0;
  uStack_1a0 = 0;
  local_1a8 = 0;
  local_1b0 = 0;
  local_1b8 = 0;
  local_1c0 = 0;
  local_1c8 = 2;
  local_1c4 = param_2;
  FUN_1404130b0(param_1,&local_1c8);
  FUN_1403a0ce0((longlong)&local_1c8);
  if (&DAT_0000000f < param_3[3]) {
    pvVar1 = *param_3;
    pvVar2 = pvVar1;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_3[3] + 1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140413961;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_3[2] = (void *)0x0;
  param_3[3] = &DAT_0000000f;
  *(undefined1 *)param_3 = 0;
  if (&DAT_0000000f < param_4[3]) {
    pvVar1 = *param_4;
    pvVar2 = pvVar1;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_4[3] + 1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140413961;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_4[2] = (void *)0x0;
  param_4[3] = &DAT_0000000f;
  *(undefined1 *)param_4 = 0;
  if (&DAT_0000000f < param_5[3]) {
    pvVar1 = *param_5;
    pvVar2 = pvVar1;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_5[3] + 1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140413961;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_5[2] = (void *)0x0;
  param_5[3] = &DAT_0000000f;
  *(undefined1 *)param_5 = 0;
  if (&DAT_0000000f < param_6[3]) {
    pvVar1 = *param_6;
    pvVar2 = pvVar1;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_6[3] + 1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_140413961:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_6[2] = (void *)0x0;
  *(undefined1 *)param_6 = 0;
  param_6[3] = &DAT_0000000f;
  return param_1;
}

/* [VA: 0x140413970 | MOBILeditForensic.exe.c:668244] */
// WARNING: Removing unreachable block (ram,0x000140413b79)
// WARNING: Removing unreachable block (ram,0x000140413b0a)
// WARNING: Removing unreachable block (ram,0x000140413a9c)
// WARNING: Removing unreachable block (ram,0x000140413ab0)
// WARNING: Removing unreachable block (ram,0x000140413ac9)
// WARNING: Removing unreachable block (ram,0x000140413b1d)
// WARNING: Removing unreachable block (ram,0x000140413b36)
// WARNING: Removing unreachable block (ram,0x000140413b8c)
// WARNING: Removing unreachable block (ram,0x000140413ba5)

undefined4 *
FUN_140413970(undefined4 *param_1,undefined4 param_2,void **param_3,void **param_4,void **param_5)

{
  void *pvVar1;
  void *pvVar2;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  void *local_188;
  void *pvStack_180;
  void *local_178;
  undefined1 *puStack_170;
  void *local_168;
  void *pvStack_160;
  void *local_158;
  undefined1 *puStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  void *local_128;
  void *pvStack_120;
  void *local_118;
  undefined1 *puStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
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
  
  local_178 = (void *)0x0;
  puStack_170 = &DAT_0000000f;
  pvStack_180 = (void *)0x0;
  local_188 = (void *)0x0;
  if (&local_188 != param_3) {
    local_188 = *param_3;
    pvStack_180 = param_3[1];
    local_178 = param_3[2];
    puStack_170 = param_3[3];
    param_3[2] = (void *)0x0;
    param_3[3] = &DAT_0000000f;
    *(undefined1 *)param_3 = 0;
  }
  puStack_150 = &DAT_0000000f;
  local_158 = (void *)0x0;
  pvStack_160 = (void *)0x0;
  local_168 = (void *)0x0;
  if (&local_168 != param_4) {
    local_168 = *param_4;
    pvStack_160 = param_4[1];
    local_158 = param_4[2];
    puStack_150 = param_4[3];
    param_4[2] = (void *)0x0;
    param_4[3] = &DAT_0000000f;
    *(undefined1 *)param_4 = 0;
  }
  puStack_110 = &DAT_0000000f;
  local_118 = (void *)0x0;
  pvStack_120 = (void *)0x0;
  local_128 = (void *)0x0;
  if (&local_128 != param_5) {
    local_128 = *param_5;
    pvStack_120 = param_5[1];
    local_118 = param_5[2];
    puStack_110 = param_5[3];
    param_5[2] = (void *)0x0;
    param_5[3] = &DAT_0000000f;
    *(undefined1 *)param_5 = 0;
  }
  uStack_30 = 0xf;
  local_38 = 0;
  uStack_40 = 0;
  local_48 = 0;
  uStack_50 = 0xf;
  local_58 = 0;
  uStack_60 = 0;
  local_68 = 0;
  uStack_70 = 0xf;
  local_78 = 0;
  uStack_80 = 0;
  local_88 = 0;
  uStack_90 = 0xf;
  local_98 = 0;
  uStack_a0 = 0;
  local_a8 = 0;
  uStack_b0 = 0xf;
  local_b8 = 0;
  uStack_c0 = 0;
  local_c8 = 0;
  uStack_d0 = 0xf;
  local_d8 = 0;
  uStack_e0 = 0;
  local_e8 = 0;
  uStack_f0 = 0xf;
  local_f8 = 0;
  uStack_100 = 0;
  local_108 = 0;
  uStack_130 = 0xf;
  local_138 = 0;
  uStack_140 = 0;
  local_148 = 0;
  uStack_190 = 0xf;
  local_198 = 0;
  uStack_1a0 = 0;
  local_1a8 = 0;
  local_1b0 = 0;
  local_1b8 = 0;
  local_1c0 = 0;
  local_1c8 = 2;
  local_1c4 = param_2;
  FUN_1404130b0(param_1,&local_1c8);
  FUN_1403a0ce0((longlong)&local_1c8);
  if (&DAT_0000000f < param_3[3]) {
    pvVar1 = *param_3;
    pvVar2 = pvVar1;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_3[3] + 1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140413cdb;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_3[2] = (void *)0x0;
  param_3[3] = &DAT_0000000f;
  *(undefined1 *)param_3 = 0;
  if (&DAT_0000000f < param_4[3]) {
    pvVar1 = *param_4;
    pvVar2 = pvVar1;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_4[3] + 1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140413cdb;
    thunk_FUN_140e3676c(pvVar2);
  }
  param_4[2] = (void *)0x0;
  param_4[3] = &DAT_0000000f;
  *(undefined1 *)param_4 = 0;
  if (&DAT_0000000f < param_5[3]) {
    pvVar1 = *param_5;
    pvVar2 = pvVar1;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_5[3] + 1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_140413cdb:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_5[2] = (void *)0x0;
  param_5[3] = &DAT_0000000f;
  *(undefined1 *)param_5 = 0;
  return param_1;
}

/* [VA: 0x140413cf0 | MOBILeditForensic.exe.c:668438] */
// WARNING: Removing unreachable block (ram,0x000140413ff8)
// WARNING: Removing unreachable block (ram,0x000140413f89)
// WARNING: Removing unreachable block (ram,0x000140413f16)
// WARNING: Removing unreachable block (ram,0x000140413e9f)
// WARNING: Removing unreachable block (ram,0x000140413e2f)
// WARNING: Removing unreachable block (ram,0x000140413e43)
// WARNING: Removing unreachable block (ram,0x000140413e5c)
// WARNING: Removing unreachable block (ram,0x000140413eb3)
// WARNING: Removing unreachable block (ram,0x000140413ecc)
// WARNING: Removing unreachable block (ram,0x000140413f29)
// WARNING: Removing unreachable block (ram,0x000140413f42)
// WARNING: Removing unreachable block (ram,0x000140413f9c)
// WARNING: Removing unreachable block (ram,0x000140413fb5)
// WARNING: Removing unreachable block (ram,0x00014041400b)
// WARNING: Removing unreachable block (ram,0x000140414024)

undefined4 *
FUN_140413cf0(undefined4 *param_1,undefined4 param_2,undefined8 *param_3,void **param_4,
             void **param_5,void **param_6,void **param_7)

{
  undefined8 *puVar1;
  void *pvVar2;
  void *pvVar3;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined8 local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 uStack_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  void *local_198;
  void *pvStack_190;
  void *local_188;
  undefined1 *puStack_180;
  void *local_178;
  void *pvStack_170;
  void *local_168;
  undefined1 *puStack_160;
  void *local_158;
  void *pvStack_150;
  void *local_148;
  undefined1 *puStack_140;
  void *local_138;
  void *pvStack_130;
  void *local_128;
  undefined1 *puStack_120;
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
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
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
  
  puVar1 = param_3 + 3;
  local_1d0 = *param_3;
  local_1c8 = param_3[1];
  local_1c0 = param_3[2];
  local_1a8 = 0;
  uStack_1a0 = 0xf;
  uStack_1b0 = 0;
  local_1b8 = 0;
  if (&local_1b8 != puVar1) {
    local_1b8 = *puVar1;
    uStack_1b0 = param_3[4];
    local_1a8 = param_3[5];
    uStack_1a0 = param_3[6];
    param_3[5] = 0;
    param_3[6] = 0xf;
    *(undefined1 *)puVar1 = 0;
  }
  puStack_180 = &DAT_0000000f;
  local_188 = (void *)0x0;
  pvStack_190 = (void *)0x0;
  local_198 = (void *)0x0;
  if (&local_198 != param_4) {
    local_198 = *param_4;
    pvStack_190 = param_4[1];
    local_188 = param_4[2];
    puStack_180 = param_4[3];
    param_4[2] = (void *)0x0;
    param_4[3] = &DAT_0000000f;
    *(undefined1 *)param_4 = 0;
  }
  puStack_160 = &DAT_0000000f;
  local_168 = (void *)0x0;
  pvStack_170 = (void *)0x0;
  local_178 = (void *)0x0;
  if (&local_178 != param_5) {
    local_178 = *param_5;
    pvStack_170 = param_5[1];
    local_168 = param_5[2];
    puStack_160 = param_5[3];
    param_5[2] = (void *)0x0;
    param_5[3] = &DAT_0000000f;
    *(undefined1 *)param_5 = 0;
  }
  puStack_140 = &DAT_0000000f;
  local_148 = (void *)0x0;
  pvStack_150 = (void *)0x0;
  local_158 = (void *)0x0;
  if (&local_158 != param_6) {
    local_158 = *param_6;
    pvStack_150 = param_6[1];
    local_148 = param_6[2];
    puStack_140 = param_6[3];
    param_6[2] = (void *)0x0;
    param_6[3] = &DAT_0000000f;
    *(undefined1 *)param_6 = 0;
  }
  puStack_120 = &DAT_0000000f;
  local_128 = (void *)0x0;
  pvStack_130 = (void *)0x0;
  local_138 = (void *)0x0;
  if (&local_138 != param_7) {
    local_138 = *param_7;
    pvStack_130 = param_7[1];
    local_128 = param_7[2];
    puStack_120 = param_7[3];
    param_7[2] = (void *)0x0;
    param_7[3] = &DAT_0000000f;
    *(undefined1 *)param_7 = 0;
  }
  uStack_40 = 0xf;
  local_48 = 0;
  uStack_50 = 0;
  local_58 = 0;
  uStack_60 = 0xf;
  local_68 = 0;
  uStack_70 = 0;
  local_78 = 0;
  uStack_80 = 0xf;
  local_88 = 0;
  uStack_90 = 0;
  local_98 = 0;
  uStack_a0 = 0xf;
  local_a8 = 0;
  uStack_b0 = 0;
  local_b8 = 0;
  uStack_c0 = 0xf;
  local_c8 = 0;
  uStack_d0 = 0;
  local_d8 = 0;
  uStack_e0 = 0xf;
  local_e8 = 0;
  uStack_f0 = 0;
  local_f8 = 0;
  uStack_100 = 0xf;
  local_108 = 0;
  uStack_110 = 0;
  local_118 = 0;
  local_1d8 = 5;
  local_1d4 = param_2;
  FUN_1404130b0(param_1,&local_1d8);
  FUN_1403a0ce0((longlong)&local_1d8);
  FUN_1403eb050((longlong)param_3);
  if (&DAT_0000000f < param_4[3]) {
    pvVar2 = *param_4;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_4[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404141af;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_4[2] = (void *)0x0;
  param_4[3] = &DAT_0000000f;
  *(undefined1 *)param_4 = 0;
  if (&DAT_0000000f < param_5[3]) {
    pvVar2 = *param_5;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_5[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404141af;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_5[2] = (void *)0x0;
  param_5[3] = &DAT_0000000f;
  *(undefined1 *)param_5 = 0;
  if (&DAT_0000000f < param_6[3]) {
    pvVar2 = *param_6;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_6[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404141af;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_6[2] = (void *)0x0;
  param_6[3] = &DAT_0000000f;
  *(undefined1 *)param_6 = 0;
  if (&DAT_0000000f < param_7[3]) {
    pvVar2 = *param_7;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_7[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_1404141af:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_7[2] = (void *)0x0;
  param_7[3] = &DAT_0000000f;
  *(undefined1 *)param_7 = 0;
  return param_1;
}

/* [VA: 0x1404141c0 | MOBILeditForensic.exe.c:668671] */
// WARNING: Removing unreachable block (ram,0x000140414453)
// WARNING: Removing unreachable block (ram,0x0001404143e4)
// WARNING: Removing unreachable block (ram,0x00014041436f)
// WARNING: Removing unreachable block (ram,0x0001404142ff)
// WARNING: Removing unreachable block (ram,0x000140414313)
// WARNING: Removing unreachable block (ram,0x00014041432c)
// WARNING: Removing unreachable block (ram,0x000140414383)
// WARNING: Removing unreachable block (ram,0x00014041439c)
// WARNING: Removing unreachable block (ram,0x0001404143f7)
// WARNING: Removing unreachable block (ram,0x000140414410)
// WARNING: Removing unreachable block (ram,0x000140414466)
// WARNING: Removing unreachable block (ram,0x00014041447f)

undefined4 *
FUN_1404141c0(undefined4 *param_1,undefined4 param_2,undefined8 *param_3,void **param_4,
             void **param_5,void **param_6)

{
  undefined8 *puVar1;
  void *pvVar2;
  void *pvVar3;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  void *local_188;
  void *pvStack_180;
  void *local_178;
  undefined1 *puStack_170;
  void *local_168;
  void *pvStack_160;
  void *local_158;
  undefined1 *puStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  void *local_128;
  void *pvStack_120;
  void *local_118;
  undefined1 *puStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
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
  
  puVar1 = param_3 + 3;
  local_1c0 = *param_3;
  local_1b8 = param_3[1];
  local_1b0 = param_3[2];
  local_198 = 0;
  uStack_190 = 0xf;
  uStack_1a0 = 0;
  local_1a8 = 0;
  if (&local_1a8 != puVar1) {
    local_1a8 = *puVar1;
    uStack_1a0 = param_3[4];
    local_198 = param_3[5];
    uStack_190 = param_3[6];
    param_3[5] = 0;
    param_3[6] = 0xf;
    *(undefined1 *)puVar1 = 0;
  }
  puStack_170 = &DAT_0000000f;
  local_178 = (void *)0x0;
  pvStack_180 = (void *)0x0;
  local_188 = (void *)0x0;
  if (&local_188 != param_4) {
    local_188 = *param_4;
    pvStack_180 = param_4[1];
    local_178 = param_4[2];
    puStack_170 = param_4[3];
    param_4[2] = (void *)0x0;
    param_4[3] = &DAT_0000000f;
    *(undefined1 *)param_4 = 0;
  }
  puStack_150 = &DAT_0000000f;
  local_158 = (void *)0x0;
  pvStack_160 = (void *)0x0;
  local_168 = (void *)0x0;
  if (&local_168 != param_5) {
    local_168 = *param_5;
    pvStack_160 = param_5[1];
    local_158 = param_5[2];
    puStack_150 = param_5[3];
    param_5[2] = (void *)0x0;
    param_5[3] = &DAT_0000000f;
    *(undefined1 *)param_5 = 0;
  }
  puStack_110 = &DAT_0000000f;
  local_118 = (void *)0x0;
  pvStack_120 = (void *)0x0;
  local_128 = (void *)0x0;
  if (&local_128 != param_6) {
    local_128 = *param_6;
    pvStack_120 = param_6[1];
    local_118 = param_6[2];
    puStack_110 = param_6[3];
    param_6[2] = (void *)0x0;
    param_6[3] = &DAT_0000000f;
    *(undefined1 *)param_6 = 0;
  }
  uStack_30 = 0xf;
  local_38 = 0;
  uStack_40 = 0;
  local_48 = 0;
  uStack_50 = 0xf;
  local_58 = 0;
  uStack_60 = 0;
  local_68 = 0;
  uStack_70 = 0xf;
  local_78 = 0;
  uStack_80 = 0;
  local_88 = 0;
  uStack_90 = 0xf;
  local_98 = 0;
  uStack_a0 = 0;
  local_a8 = 0;
  uStack_b0 = 0xf;
  local_b8 = 0;
  uStack_c0 = 0;
  local_c8 = 0;
  uStack_d0 = 0xf;
  local_d8 = 0;
  uStack_e0 = 0;
  local_e8 = 0;
  uStack_f0 = 0xf;
  local_f8 = 0;
  uStack_100 = 0;
  local_108 = 0;
  uStack_130 = 0xf;
  local_138 = 0;
  uStack_140 = 0;
  local_148 = 0;
  local_1c8 = 4;
  local_1c4 = param_2;
  FUN_1404130b0(param_1,&local_1c8);
  FUN_1403a0ce0((longlong)&local_1c8);
  FUN_1403eb050((longlong)param_3);
  if (&DAT_0000000f < param_4[3]) {
    pvVar2 = *param_4;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_4[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404145c1;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_4[2] = (void *)0x0;
  param_4[3] = &DAT_0000000f;
  *(undefined1 *)param_4 = 0;
  if (&DAT_0000000f < param_5[3]) {
    pvVar2 = *param_5;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_5[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404145c1;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_5[2] = (void *)0x0;
  param_5[3] = &DAT_0000000f;
  *(undefined1 *)param_5 = 0;
  if (&DAT_0000000f < param_6[3]) {
    pvVar2 = *param_6;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_6[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_1404145c1:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_6[2] = (void *)0x0;
  *(undefined1 *)param_6 = 0;
  param_6[3] = &DAT_0000000f;
  return param_1;
}

/* [VA: 0x1404145d0 | MOBILeditForensic.exe.c:668881] */
// WARNING: Removing unreachable block (ram,0x0001404148d5)
// WARNING: Removing unreachable block (ram,0x000140414866)
// WARNING: Removing unreachable block (ram,0x0001404147f3)
// WARNING: Removing unreachable block (ram,0x00014041477e)
// WARNING: Removing unreachable block (ram,0x00014041470f)
// WARNING: Removing unreachable block (ram,0x000140414723)
// WARNING: Removing unreachable block (ram,0x00014041473c)
// WARNING: Removing unreachable block (ram,0x000140414791)
// WARNING: Removing unreachable block (ram,0x0001404147aa)
// WARNING: Removing unreachable block (ram,0x000140414806)
// WARNING: Removing unreachable block (ram,0x00014041481f)
// WARNING: Removing unreachable block (ram,0x000140414879)
// WARNING: Removing unreachable block (ram,0x000140414892)
// WARNING: Removing unreachable block (ram,0x0001404148e8)
// WARNING: Removing unreachable block (ram,0x000140414901)

undefined4 *
FUN_1404145d0(undefined4 *param_1,undefined4 param_2,undefined8 *param_3,void **param_4,
             void **param_5,void **param_6,void **param_7)

{
  undefined8 *puVar1;
  void *pvVar2;
  void *pvVar3;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined8 local_1d0;
  undefined8 local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 uStack_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
  void *local_118;
  void *pvStack_110;
  void *local_108;
  undefined1 *puStack_100;
  void *local_f8;
  void *pvStack_f0;
  void *local_e8;
  undefined1 *puStack_e0;
  void *local_d8;
  void *pvStack_d0;
  void *local_c8;
  undefined1 *puStack_c0;
  void *local_b8;
  void *pvStack_b0;
  void *local_a8;
  undefined1 *puStack_a0;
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
  
  puVar1 = param_3 + 3;
  local_1d0 = *param_3;
  local_1c8 = param_3[1];
  local_1c0 = param_3[2];
  local_1a8 = 0;
  uStack_1a0 = 0xf;
  uStack_1b0 = 0;
  local_1b8 = 0;
  if (&local_1b8 != puVar1) {
    local_1b8 = *puVar1;
    uStack_1b0 = param_3[4];
    local_1a8 = param_3[5];
    uStack_1a0 = param_3[6];
    param_3[5] = 0;
    param_3[6] = 0xf;
    *(undefined1 *)puVar1 = 0;
  }
  puStack_100 = &DAT_0000000f;
  local_108 = (void *)0x0;
  pvStack_110 = (void *)0x0;
  local_118 = (void *)0x0;
  if (&local_118 != param_4) {
    local_118 = *param_4;
    pvStack_110 = param_4[1];
    local_108 = param_4[2];
    puStack_100 = param_4[3];
    param_4[2] = (void *)0x0;
    param_4[3] = &DAT_0000000f;
    *(undefined1 *)param_4 = 0;
  }
  puStack_e0 = &DAT_0000000f;
  local_e8 = (void *)0x0;
  pvStack_f0 = (void *)0x0;
  local_f8 = (void *)0x0;
  if (&local_f8 != param_5) {
    local_f8 = *param_5;
    pvStack_f0 = param_5[1];
    local_e8 = param_5[2];
    puStack_e0 = param_5[3];
    param_5[2] = (void *)0x0;
    param_5[3] = &DAT_0000000f;
    *(undefined1 *)param_5 = 0;
  }
  puStack_c0 = &DAT_0000000f;
  local_c8 = (void *)0x0;
  pvStack_d0 = (void *)0x0;
  local_d8 = (void *)0x0;
  if (&local_d8 != param_6) {
    local_d8 = *param_6;
    pvStack_d0 = param_6[1];
    local_c8 = param_6[2];
    puStack_c0 = param_6[3];
    param_6[2] = (void *)0x0;
    param_6[3] = &DAT_0000000f;
    *(undefined1 *)param_6 = 0;
  }
  puStack_a0 = &DAT_0000000f;
  local_a8 = (void *)0x0;
  pvStack_b0 = (void *)0x0;
  local_b8 = (void *)0x0;
  if (&local_b8 != param_7) {
    local_b8 = *param_7;
    pvStack_b0 = param_7[1];
    local_a8 = param_7[2];
    puStack_a0 = param_7[3];
    param_7[2] = (void *)0x0;
    param_7[3] = &DAT_0000000f;
    *(undefined1 *)param_7 = 0;
  }
  uStack_40 = 0xf;
  local_48 = 0;
  uStack_50 = 0;
  local_58 = 0;
  uStack_60 = 0xf;
  local_68 = 0;
  uStack_70 = 0;
  local_78 = 0;
  uStack_80 = 0xf;
  local_88 = 0;
  uStack_90 = 0;
  local_98 = 0;
  uStack_120 = 0xf;
  local_128 = 0;
  uStack_130 = 0;
  local_138 = 0;
  uStack_140 = 0xf;
  local_148 = 0;
  uStack_150 = 0;
  local_158 = 0;
  uStack_160 = 0xf;
  local_168 = 0;
  uStack_170 = 0;
  local_178 = 0;
  uStack_180 = 0xf;
  local_188 = 0;
  uStack_190 = 0;
  local_198 = 0;
  local_1d8 = 6;
  local_1d4 = param_2;
  FUN_1404130b0(param_1,&local_1d8);
  FUN_1403a0ce0((longlong)&local_1d8);
  FUN_1403eb050((longlong)param_3);
  if (&DAT_0000000f < param_4[3]) {
    pvVar2 = *param_4;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_4[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_140414a8c;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_4[2] = (void *)0x0;
  param_4[3] = &DAT_0000000f;
  *(undefined1 *)param_4 = 0;
  if (&DAT_0000000f < param_5[3]) {
    pvVar2 = *param_5;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_5[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_140414a8c;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_5[2] = (void *)0x0;
  param_5[3] = &DAT_0000000f;
  *(undefined1 *)param_5 = 0;
  if (&DAT_0000000f < param_6[3]) {
    pvVar2 = *param_6;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_6[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_140414a8c;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_6[2] = (void *)0x0;
  param_6[3] = &DAT_0000000f;
  *(undefined1 *)param_6 = 0;
  if (&DAT_0000000f < param_7[3]) {
    pvVar2 = *param_7;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_7[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_140414a8c:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_7[2] = (void *)0x0;
  param_7[3] = &DAT_0000000f;
  *(undefined1 *)param_7 = 0;
  return param_1;
}

/* [VA: 0x140414aa0 | MOBILeditForensic.exe.c:669114] */
// WARNING: Removing unreachable block (ram,0x000140414c46)
// WARNING: Removing unreachable block (ram,0x000140414bdb)
// WARNING: Removing unreachable block (ram,0x000140414bef)
// WARNING: Removing unreachable block (ram,0x000140414c08)
// WARNING: Removing unreachable block (ram,0x000140414c59)
// WARNING: Removing unreachable block (ram,0x000140414c72)

undefined4 *
FUN_140414aa0(undefined4 *param_1,undefined4 param_2,undefined8 *param_3,void **param_4)

{
  undefined8 *puVar1;
  void *pvVar2;
  void *pvVar3;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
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
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  void *local_88;
  void *pvStack_80;
  void *local_78;
  undefined1 *puStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  
  puVar1 = param_3 + 3;
  local_1c0 = *param_3;
  local_1b8 = param_3[1];
  local_1b0 = param_3[2];
  local_198 = 0;
  uStack_190 = 0xf;
  uStack_1a0 = 0;
  local_1a8 = 0;
  if (&local_1a8 != puVar1) {
    local_1a8 = *puVar1;
    uStack_1a0 = param_3[4];
    local_198 = param_3[5];
    uStack_190 = param_3[6];
    param_3[5] = 0;
    param_3[6] = 0xf;
    *(undefined1 *)puVar1 = 0;
  }
  puStack_70 = &DAT_0000000f;
  local_78 = (void *)0x0;
  pvStack_80 = (void *)0x0;
  local_88 = (void *)0x0;
  if (&local_88 != param_4) {
    local_88 = *param_4;
    pvStack_80 = param_4[1];
    local_78 = param_4[2];
    puStack_70 = param_4[3];
    param_4[2] = (void *)0x0;
    param_4[3] = &DAT_0000000f;
    *(undefined1 *)param_4 = 0;
  }
  uStack_30 = 0xf;
  local_38 = 0;
  uStack_40 = 0;
  local_48 = 0;
  uStack_50 = 0xf;
  local_58 = 0;
  uStack_60 = 0;
  local_68 = 0;
  uStack_90 = 0xf;
  local_98 = 0;
  uStack_a0 = 0;
  local_a8 = 0;
  uStack_b0 = 0xf;
  local_b8 = 0;
  uStack_c0 = 0;
  local_c8 = 0;
  uStack_d0 = 0xf;
  local_d8 = 0;
  uStack_e0 = 0;
  local_e8 = 0;
  uStack_f0 = 0xf;
  local_f8 = 0;
  uStack_100 = 0;
  local_108 = 0;
  uStack_110 = 0xf;
  local_118 = 0;
  uStack_120 = 0;
  local_128 = 0;
  uStack_130 = 0xf;
  local_138 = 0;
  uStack_140 = 0;
  local_148 = 0;
  uStack_150 = 0xf;
  local_158 = 0;
  uStack_160 = 0;
  local_168 = 0;
  uStack_170 = 0xf;
  local_178 = 0;
  uStack_180 = 0;
  local_188 = 0;
  local_1c8 = 9;
  local_1c4 = param_2;
  FUN_1404130b0(param_1,&local_1c8);
  FUN_1403a0ce0((longlong)&local_1c8);
  FUN_1403eb050((longlong)param_3);
  if (&DAT_0000000f < param_4[3]) {
    pvVar2 = *param_4;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_4[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_4[2] = (void *)0x0;
  param_4[3] = &DAT_0000000f;
  *(undefined1 *)param_4 = 0;
  return param_1;
}

/* [VA: 0x140414d30 | MOBILeditForensic.exe.c:669276] */
// WARNING: Removing unreachable block (ram,0x000140414ed6)
// WARNING: Removing unreachable block (ram,0x000140414e6b)
// WARNING: Removing unreachable block (ram,0x000140414e7f)
// WARNING: Removing unreachable block (ram,0x000140414e98)
// WARNING: Removing unreachable block (ram,0x000140414ee9)
// WARNING: Removing unreachable block (ram,0x000140414f02)

undefined4 *
FUN_140414d30(undefined4 *param_1,undefined4 param_2,undefined8 *param_3,void **param_4)

{
  undefined8 *puVar1;
  void *pvVar2;
  void *pvVar3;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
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
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  void *local_88;
  void *pvStack_80;
  void *local_78;
  undefined1 *puStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  
  puVar1 = param_3 + 3;
  local_1c0 = *param_3;
  local_1b8 = param_3[1];
  local_1b0 = param_3[2];
  local_198 = 0;
  uStack_190 = 0xf;
  uStack_1a0 = 0;
  local_1a8 = 0;
  if (&local_1a8 != puVar1) {
    local_1a8 = *puVar1;
    uStack_1a0 = param_3[4];
    local_198 = param_3[5];
    uStack_190 = param_3[6];
    param_3[5] = 0;
    param_3[6] = 0xf;
    *(undefined1 *)puVar1 = 0;
  }
  puStack_70 = &DAT_0000000f;
  local_78 = (void *)0x0;
  pvStack_80 = (void *)0x0;
  local_88 = (void *)0x0;
  if (&local_88 != param_4) {
    local_88 = *param_4;
    pvStack_80 = param_4[1];
    local_78 = param_4[2];
    puStack_70 = param_4[3];
    param_4[2] = (void *)0x0;
    param_4[3] = &DAT_0000000f;
    *(undefined1 *)param_4 = 0;
  }
  uStack_30 = 0xf;
  local_38 = 0;
  uStack_40 = 0;
  local_48 = 0;
  uStack_50 = 0xf;
  local_58 = 0;
  uStack_60 = 0;
  local_68 = 0;
  uStack_90 = 0xf;
  local_98 = 0;
  uStack_a0 = 0;
  local_a8 = 0;
  uStack_b0 = 0xf;
  local_b8 = 0;
  uStack_c0 = 0;
  local_c8 = 0;
  uStack_d0 = 0xf;
  local_d8 = 0;
  uStack_e0 = 0;
  local_e8 = 0;
  uStack_f0 = 0xf;
  local_f8 = 0;
  uStack_100 = 0;
  local_108 = 0;
  uStack_110 = 0xf;
  local_118 = 0;
  uStack_120 = 0;
  local_128 = 0;
  uStack_130 = 0xf;
  local_138 = 0;
  uStack_140 = 0;
  local_148 = 0;
  uStack_150 = 0xf;
  local_158 = 0;
  uStack_160 = 0;
  local_168 = 0;
  uStack_170 = 0xf;
  local_178 = 0;
  uStack_180 = 0;
  local_188 = 0;
  local_1c8 = 7;
  local_1c4 = param_2;
  FUN_1404130b0(param_1,&local_1c8);
  FUN_1403a0ce0((longlong)&local_1c8);
  FUN_1403eb050((longlong)param_3);
  if (&DAT_0000000f < param_4[3]) {
    pvVar2 = *param_4;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_4[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_4[2] = (void *)0x0;
  param_4[3] = &DAT_0000000f;
  *(undefined1 *)param_4 = 0;
  return param_1;
}

/* [VA: 0x140414fc0 | MOBILeditForensic.exe.c:669438] */
// WARNING: Removing unreachable block (ram,0x0001404151e3)
// WARNING: Removing unreachable block (ram,0x00014041516e)
// WARNING: Removing unreachable block (ram,0x0001404150ff)
// WARNING: Removing unreachable block (ram,0x000140415113)
// WARNING: Removing unreachable block (ram,0x00014041512c)
// WARNING: Removing unreachable block (ram,0x000140415181)
// WARNING: Removing unreachable block (ram,0x00014041519a)
// WARNING: Removing unreachable block (ram,0x0001404151f9)
// WARNING: Removing unreachable block (ram,0x000140415212)

undefined4 *
FUN_140414fc0(undefined4 *param_1,undefined4 param_2,undefined8 *param_3,void **param_4,
             void **param_5,longlong *param_6)

{
  undefined8 *puVar1;
  void *pvVar2;
  void *pvVar3;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined8 local_1c0;
  undefined8 local_1b8;
  undefined8 local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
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
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  void *local_88;
  void *pvStack_80;
  void *local_78;
  undefined1 *puStack_70;
  void *local_68;
  void *pvStack_60;
  void *local_58;
  undefined1 *puStack_50;
  longlong local_48;
  longlong lStack_40;
  longlong local_38;
  longlong lStack_30;
  
  puVar1 = param_3 + 3;
  local_1c0 = *param_3;
  local_1b8 = param_3[1];
  local_1b0 = param_3[2];
  local_198 = 0;
  uStack_190 = 0xf;
  uStack_1a0 = 0;
  local_1a8 = 0;
  if (&local_1a8 != puVar1) {
    local_1a8 = *puVar1;
    uStack_1a0 = param_3[4];
    local_198 = param_3[5];
    uStack_190 = param_3[6];
    param_3[5] = 0;
    param_3[6] = 0xf;
    *(undefined1 *)puVar1 = 0;
  }
  puStack_70 = &DAT_0000000f;
  local_78 = (void *)0x0;
  pvStack_80 = (void *)0x0;
  local_88 = (void *)0x0;
  if (&local_88 != param_4) {
    local_88 = *param_4;
    pvStack_80 = param_4[1];
    local_78 = param_4[2];
    puStack_70 = param_4[3];
    param_4[2] = (void *)0x0;
    param_4[3] = &DAT_0000000f;
    *(undefined1 *)param_4 = 0;
  }
  puStack_50 = &DAT_0000000f;
  local_58 = (void *)0x0;
  pvStack_60 = (void *)0x0;
  local_68 = (void *)0x0;
  if (&local_68 != param_5) {
    local_68 = *param_5;
    pvStack_60 = param_5[1];
    local_58 = param_5[2];
    puStack_50 = param_5[3];
    param_5[2] = (void *)0x0;
    param_5[3] = &DAT_0000000f;
    *(undefined1 *)param_5 = 0;
  }
  lStack_30 = 0xf;
  local_38 = 0;
  lStack_40 = 0;
  local_48 = 0;
  uStack_90 = 0xf;
  local_98 = 0;
  uStack_a0 = 0;
  local_a8 = 0;
  uStack_b0 = 0xf;
  local_b8 = 0;
  uStack_c0 = 0;
  local_c8 = 0;
  uStack_d0 = 0xf;
  local_d8 = 0;
  uStack_e0 = 0;
  local_e8 = 0;
  uStack_f0 = 0xf;
  local_f8 = 0;
  uStack_100 = 0;
  local_108 = 0;
  uStack_110 = 0xf;
  local_118 = 0;
  uStack_120 = 0;
  local_128 = 0;
  uStack_130 = 0xf;
  local_138 = 0;
  uStack_140 = 0;
  local_148 = 0;
  uStack_150 = 0xf;
  local_158 = 0;
  uStack_160 = 0;
  local_168 = 0;
  uStack_170 = 0xf;
  local_178 = 0;
  uStack_180 = 0;
  local_188 = 0;
  local_1c8 = 8;
  if (&local_48 != param_6) {
    local_48 = *param_6;
    lStack_40 = param_6[1];
    local_38 = param_6[2];
    lStack_30 = param_6[3];
    param_6[2] = 0;
    param_6[3] = 0xf;
    *(undefined1 *)param_6 = 0;
  }
  local_1c4 = param_2;
  FUN_1404130b0(param_1,&local_1c8);
  FUN_1403a0ce0((longlong)&local_1c8);
  FUN_1403eb050((longlong)param_3);
  if (&DAT_0000000f < param_4[3]) {
    pvVar2 = *param_4;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_4[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_140415391;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_4[2] = (void *)0x0;
  param_4[3] = &DAT_0000000f;
  *(undefined1 *)param_4 = 0;
  if (&DAT_0000000f < param_5[3]) {
    pvVar2 = *param_5;
    pvVar3 = pvVar2;
    if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_5[3] + 1)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_140415391;
    thunk_FUN_140e3676c(pvVar3);
  }
  param_5[2] = (void *)0x0;
  param_5[3] = &DAT_0000000f;
  *(undefined1 *)param_5 = 0;
  if (0xf < (ulonglong)param_6[3]) {
    pvVar2 = (void *)*param_6;
    pvVar3 = pvVar2;
    if ((0xfff < param_6[3] + 1U) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_140415391:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  param_6[2] = 0;
  *(undefined1 *)param_6 = 0;
  param_6[3] = 0xf;
  return param_1;
}

/* [VA: 0x1404153a0 | MOBILeditForensic.exe.c:669645] */
undefined4 * FUN_1404153a0(undefined4 *param_1)

{
  undefined8 local_1a8;
  undefined8 local_1a0;
  undefined8 local_198;
  undefined8 local_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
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
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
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
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_178 = 0;
  uStack_170 = 0xf;
  local_158 = 0;
  uStack_150 = 0xf;
  local_138 = 0;
  uStack_130 = 0xf;
  local_1a0 = 0;
  local_198 = 0;
  local_190 = 0;
  uStack_180 = 0;
  local_188 = 0;
  uStack_160 = 0;
  local_168 = 0;
  uStack_140 = 0;
  local_148 = 0;
  uStack_120 = 0;
  local_128 = 0;
  uStack_100 = 0;
  local_108 = 0;
  uStack_e0 = 0;
  local_e8 = 0;
  uStack_c0 = 0;
  local_c8 = 0;
  uStack_a0 = 0;
  local_a8 = 0;
  uStack_80 = 0;
  local_88 = 0;
  uStack_60 = 0;
  local_68 = 0;
  uStack_40 = 0;
  local_48 = 0;
  uStack_20 = 0;
  local_28 = 0;
  local_118 = 0;
  uStack_110 = 0xf;
  local_f8 = 0;
  uStack_f0 = 0xf;
  local_d8 = 0;
  uStack_d0 = 0xf;
  local_b8 = 0;
  uStack_b0 = 0xf;
  local_98 = 0;
  uStack_90 = 0xf;
  local_78 = 0;
  uStack_70 = 0xf;
  local_58 = 0;
  uStack_50 = 0xf;
  local_38 = 0;
  uStack_30 = 0xf;
  local_18 = 0;
  uStack_10 = 0xf;
  local_1a8 = 1;
  FUN_1404130b0(param_1,(undefined4 *)&local_1a8);
  FUN_1403a0ce0((longlong)&local_1a8);
  return param_1;
}

/* [VA: 0x140416d10 | MOBILeditForensic.exe.c:670889] */
undefined8 *
FUN_140416d10(longlong *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4)

{
  longlong lVar1;
  void *pvVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  size_t sVar5;
  undefined8 *puVar6;
  void *pvVar7;
  undefined8 *puVar8;
  ulonglong *puVar9;
  ulonglong uVar10;
  ulonglong *puVar11;
  longlong lVar12;
  ulonglong uVar13;
  undefined8 *puVar14;
  
  lVar1 = *param_1;
  lVar12 = param_1[1] - lVar1 >> 6;
  if (lVar12 == 0x3ffffffffffffff) {
                    // WARNING: Subroutine does not return
    FUN_140417de0();
  }
  uVar13 = lVar12 + 1;
  uVar4 = param_1[2] - lVar1 >> 6;
  if (0x3ffffffffffffff - (uVar4 >> 1) < uVar4) {
    uVar10 = 0xffffffffffffffc0;
    sVar5 = 0xffffffffffffffe7;
LAB_140416de3:
    uVar4 = FUN_140e361a4(sVar5);
    if (uVar4 == 0) goto LAB_140416f47;
    puVar9 = (ulonglong *)(uVar4 + 0x27 & 0xffffffffffffffe0);
    puVar9[-1] = uVar4;
  }
  else {
    uVar4 = (uVar4 >> 1) + uVar4;
    uVar10 = uVar13;
    if (uVar13 <= uVar4) {
      uVar10 = uVar4;
    }
    if (0x3ffffffffffffff < uVar10) {
LAB_140416f4e:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    uVar10 = uVar10 * 0x40;
    if (uVar10 == 0) {
      puVar9 = (ulonglong *)0x0;
    }
    else {
      if (0xfff < uVar10) {
        sVar5 = uVar10 + 0x27;
        if (sVar5 <= uVar10) goto LAB_140416f4e;
        goto LAB_140416de3;
      }
      puVar9 = (ulonglong *)FUN_140e361a4(uVar10);
    }
  }
  puVar14 = (undefined8 *)(((longlong)param_2 - lVar1 & 0xffffffffffffffc0U) + (longlong)puVar9);
  *puVar14 = 0;
  puVar14[1] = 0;
  puVar14[2] = 0;
  puVar14[3] = 0;
  uVar3 = param_3[1];
  *puVar14 = *param_3;
  puVar14[1] = uVar3;
  uVar3 = param_3[3];
  puVar14[2] = param_3[2];
  puVar14[3] = uVar3;
  param_3[3] = 0xf;
  param_3[2] = 0;
  *(undefined1 *)param_3 = 0;
  puVar14[4] = 0;
  puVar14[5] = 0;
  puVar14[6] = 0;
  puVar14[7] = 0;
  uVar3 = param_4[1];
  puVar14[4] = *param_4;
  puVar14[5] = uVar3;
  uVar3 = param_4[3];
  puVar14[6] = param_4[2];
  puVar14[7] = uVar3;
  param_4[2] = 0;
  param_4[3] = 0xf;
  *(undefined1 *)param_4 = 0;
  puVar8 = (undefined8 *)param_1[1];
  puVar6 = (undefined8 *)*param_1;
  puVar11 = puVar9;
  if (param_2 != puVar8) {
    FUN_140416f60(puVar6,param_2,puVar9);
    puVar8 = (undefined8 *)param_1[1];
    puVar6 = param_2;
    puVar11 = puVar14 + 8;
  }
  FUN_140416f60(puVar6,puVar8,puVar11);
  if ((ulonglong *)*param_1 != (ulonglong *)0x0) {
    FUN_140416c20((ulonglong *)*param_1,(ulonglong *)param_1[1]);
    pvVar2 = (void *)*param_1;
    pvVar7 = pvVar2;
    if ((0xfff < (param_1[2] - (longlong)pvVar2 & 0xffffffffffffffc0U)) &&
       (pvVar7 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar7)))) {
LAB_140416f47:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  *param_1 = (longlong)puVar9;
  param_1[1] = (longlong)(puVar9 + uVar13 * 8);
  param_1[2] = uVar10 + (longlong)puVar9;
  return puVar14;
}

/* [VA: 0x140416f60 | MOBILeditForensic.exe.c:671007] */
ulonglong * FUN_140416f60(undefined8 *param_1,undefined8 *param_2,ulonglong *param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  
  if (param_1 != param_2) {
    lVar6 = (longlong)param_3 - (longlong)param_1;
    puVar7 = param_1 + 6;
    do {
      puVar1 = puVar7 + 8;
      *param_3 = 0;
      param_3[1] = 0;
      *(undefined8 *)((longlong)puVar7 + lVar6 + -0x20) = 0;
      puVar2 = puVar7 + 2;
      *(undefined8 *)((longlong)puVar7 + lVar6 + -0x18) = 0;
      uVar4 = puVar7[-5];
      *param_3 = puVar7[-6];
      param_3[1] = uVar4;
      uVar4 = puVar7[-3];
      param_3[2] = puVar7[-4];
      param_3[3] = uVar4;
      puVar7[-3] = 0xf;
      param_3 = param_3 + 8;
      puVar7[-4] = 0;
      *(undefined1 *)(puVar7 + -6) = 0;
      puVar3 = (undefined8 *)(lVar6 + -0x50 + (longlong)puVar1);
      *puVar3 = 0;
      puVar3[1] = 0;
      *(undefined8 *)((longlong)puVar7 + lVar6) = 0;
      *(undefined8 *)((longlong)puVar7 + lVar6 + 8) = 0;
      uVar5 = puVar7[-1];
      puVar3 = (undefined8 *)(lVar6 + -0x50 + (longlong)puVar1);
      *puVar3 = puVar7[-2];
      puVar3[1] = uVar5;
      uVar5 = puVar7[1];
      puVar3 = (undefined8 *)(lVar6 + -0x40 + (longlong)puVar1);
      *puVar3 = *puVar7;
      puVar3[1] = uVar5;
      *puVar7 = 0;
      puVar7[1] = 0xf;
      *(undefined1 *)(puVar7 + -2) = 0;
      puVar7 = puVar1;
    } while (puVar2 != param_2);
  }
  FUN_140416c20(param_3,param_3);
  return param_3;
}

/* [VA: 0x140417020 | MOBILeditForensic.exe.c:671063] */
undefined8 * FUN_140417020(undefined8 *param_1,undefined8 *param_2)

{
  int iVar1;
  
  if (param_2 == (undefined8 *)0x0) goto LAB_140417073;
  if ((param_2[7] & 0xfffffffffffffffc) == 0) {
LAB_140417053:
    param_2 = (undefined8 *)0x0;
  }
  else {
    iVar1 = __std_type_info_compare((param_2[7] & 0xfffffffffffffffc) + 8,0x14357d4b8);
    if (iVar1 != 0) goto LAB_140417053;
  }
  if (param_2 != (undefined8 *)0x0) {
    FUN_140293c50(param_1,param_2);
    return param_1;
  }
LAB_140417073:
                    // WARNING: Subroutine does not return
  FUN_140417db0();
}

/* [VA: 0x140417080 | MOBILeditForensic.exe.c:671088] */
longlong FUN_140417080(longlong param_1)

{
  int iVar1;
  ulonglong uVar2;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar2 = *(ulonglong *)(param_1 + 0x38) & 0xfffffffffffffffc;
  if ((uVar2 != 0) && (iVar1 = __std_type_info_compare(uVar2 + 8,0x14357d4b8), iVar1 == 0)) {
    return param_1;
  }
  return 0;
}

/* [VA: 0x1404170c0 | MOBILeditForensic.exe.c:671106] */
basic_istream<> * FUN_1404170c0(basic_istream<> *param_1,longlong *param_2,uint param_3)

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

/* [VA: 0x1404172a0 | MOBILeditForensic.exe.c:671180] */
void FUN_1404172a0(basic_istream<> *param_1,longlong *param_2)

{
  byte bVar1;
  
  bVar1 = std::basic_ios<>::widen
                    ((basic_ios<> *)(param_1 + *(int *)(*(longlong *)param_1 + 4)),'\n');
  FUN_1404170c0(param_1,param_2,(uint)bVar1);
  return;
}

/* [VA: 0x1404172e0 | MOBILeditForensic.exe.c:671193] */
basic_iostream<> *
FUN_1404172e0(basic_iostream<> *param_1,undefined8 *param_2,uint param_3,int param_4)

{
  basic_streambuf<> *this;
  longlong lVar1;
  uint uVar2;
  undefined8 uVar3;
  char *pcVar4;
  uint uVar5;
  char *pcVar6;
  longlong lVar7;
  
  if (param_4 != 0) {
    *(undefined **)param_1 = &DAT_141ced398;
    *(undefined **)(param_1 + 0x10) = &DAT_141ced3a0;
    std::basic_ios<>::basic_ios<>((basic_ios<> *)(param_1 + 0x98));
  }
  this = (basic_streambuf<> *)(param_1 + 0x18);
  std::basic_iostream<>::basic_iostream<>(param_1,this);
  *(undefined ***)(param_1 + *(int *)(*(longlong *)param_1 + 4)) =
       std::basic_stringstream<>::vftable;
  *(int *)(param_1 + (longlong)*(int *)(*(longlong *)param_1 + 4) + -4) =
       *(int *)(*(longlong *)param_1 + 4) + -0x98;
  std::basic_streambuf<>::basic_streambuf<>(this);
  *(undefined ***)this = std::basic_stringbuf<>::vftable;
  uVar5 = (~param_3 & 1) << 2;
  uVar2 = uVar5 | 2;
  if ((param_3 & 2) != 0) {
    uVar2 = uVar5;
  }
  uVar5 = uVar2 | 8;
  if ((param_3 & 8) == 0) {
    uVar5 = uVar2;
  }
  uVar2 = uVar5 | 0x10;
  if ((param_3 & 4) == 0) {
    uVar2 = uVar5;
  }
  if (((byte)uVar2 & 6) == 6) {
    *(undefined8 *)(param_1 + 0x80) = 0;
    uVar5 = 0x20;
  }
  else {
    lVar1 = param_2[2];
    if ((ulonglong)param_2[3] < 0x10) {
      lVar7 = 0x11;
      pcVar4 = (char *)FUN_140e361a4(0x11);
      uVar3 = param_2[1];
      *(undefined8 *)pcVar4 = *param_2;
      *(undefined8 *)(pcVar4 + 8) = uVar3;
    }
    else {
      pcVar4 = (char *)*param_2;
      lVar7 = param_2[3] + 1;
    }
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    *(char **)(param_1 + 0x80) = pcVar4 + lVar1;
    pcVar6 = pcVar4 + lVar1;
    if ((uVar2 & 0x18) == 0) {
      pcVar6 = pcVar4;
    }
    std::basic_streambuf<>::setp(this,pcVar4,pcVar6,pcVar4 + lVar7);
    pcVar6 = pcVar4;
    if ((uVar2 & 4) == 0) {
      pcVar6 = *(char **)(param_1 + 0x80);
    }
    std::basic_streambuf<>::setg(this,pcVar4,pcVar4,pcVar6);
    uVar5 = 0x21;
  }
  *(uint *)(param_1 + 0x88) = uVar2 | uVar5;
  return param_1;
}

/* [VA: 0x140417480 | MOBILeditForensic.exe.c:671271] */
undefined8 * FUN_140417480(undefined8 *param_1,longlong *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong lVar7;
  
  *param_1 = shared_null_exref;
  lVar6 = 0;
  lVar4 = param_2[1];
  lVar7 = lVar6;
  if (lVar4 != 0) {
    lVar6 = *param_2;
    LOCK();
    *(int *)(lVar4 + 0xc) = *(int *)(lVar4 + 0xc) + 1;
    UNLOCK();
    lVar7 = lVar4;
  }
  param_1[1] = lVar6;
  param_1[2] = lVar7;
  param_1[3] = shared_null_exref;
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
    return param_1;
  }
  return param_1;
}

/* [VA: 0x140417520 | MOBILeditForensic.exe.c:671321] */
undefined8 * FUN_140417520(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = std::bad_any_cast::vftable;
  return param_1;
}

/* [VA: 0x140417560 | MOBILeditForensic.exe.c:671334] */
undefined8 * FUN_140417560(undefined8 *param_1)

{
  param_1[2] = 0;
  param_1[1] = "bad cast";
  *param_1 = std::bad_any_cast::vftable;
  return param_1;
}

/* [VA: 0x140417590 | MOBILeditForensic.exe.c:671345] */
void FUN_140417590(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_1[7]) {
    pvVar1 = (void *)param_1[4];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[7] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_140417633;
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
LAB_140417633:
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

/* [VA: 0x140417640 | MOBILeditForensic.exe.c:671382] */
void FUN_140417640(longlong *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)(*param_1 + 0x10);
  if (iVar2 != 0) {
    if (iVar2 == -1) {
      return;
    }
    LOCK();
    piVar1 = (int *)(*param_1 + 0x10);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 != 1) {
      return;
    }
  }
  QHashData::free_helper((QHashData *)*param_1,FUN_1403edd10);
  return;
}

/* [VA: 0x140417690 | MOBILeditForensic.exe.c:671408] */
void FUN_140417690(longlong param_1)

{
  int iVar1;
  
  *(undefined ***)((longlong)*(int *)(*(longlong *)(param_1 + -0x98) + 4) + -0x98 + param_1) =
       std::basic_stringstream<>::vftable;
  iVar1 = *(int *)(*(longlong *)(param_1 + -0x98) + 4);
  *(int *)((longlong)iVar1 + -0x9c + param_1) = iVar1 + -0x98;
  FUN_140313f90((basic_streambuf<> *)(param_1 + -0x80));
                    // WARNING: Could not recover jumptable at 0x0001404176df. Too many branches
                    // WARNING: Treating indirect jump as call
  std::basic_iostream<>::~basic_iostream<>((basic_iostream<> *)(param_1 + -0x78));
  return;
}

/* [VA: 0x1404176f0 | MOBILeditForensic.exe.c:671426] */
void FUN_1404176f0(undefined8 *param_1)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 == (void *)0x0) {
    return;
  }
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x50)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x38);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x50) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404177b0;
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x48) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x50) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x38) = 0;
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x30)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x18);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x30) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_1404177b0:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x28) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x30) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x18) = 0;
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x1404177c0 | MOBILeditForensic.exe.c:671469] */
void FUN_1404177c0(undefined8 *param_1)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 == (void *)0x0) {
    return;
  }
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x70)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x58);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x70) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404178cf;
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x68) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x70) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x58) = 0;
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x50)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x38);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x50) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404178cf;
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x48) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x50) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x38) = 0;
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x30)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x18);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x30) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_1404178cf:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x28) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x30) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x18) = 0;
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x1404178e0 | MOBILeditForensic.exe.c:671523] */
void FUN_1404178e0(undefined8 *param_1)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 == (void *)0x0) {
    return;
  }
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x70)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x58);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x70) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404179ef;
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x68) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x70) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x58) = 0;
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x50)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x38);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x50) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_1404179ef;
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x48) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x50) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x38) = 0;
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x30)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x18);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x30) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_1404179ef:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x28) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x30) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x18) = 0;
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x140417a10 | MOBILeditForensic.exe.c:671577] */
void FUN_140417a10(longlong *param_1)

{
  basic_streambuf<> *pbVar1;
  
  pbVar1 = std::basic_ios<>::rdbuf
                     ((basic_ios<> *)((longlong)*(int *)(*(longlong *)*param_1 + 4) + *param_1));
  if (pbVar1 != (basic_streambuf<> *)0x0) {
    (**(code **)(*(longlong *)pbVar1 + 0x10))(pbVar1);
  }
  return;
}

/* [VA: 0x140417a60 | MOBILeditForensic.exe.c:671592] */
void FUN_140417a60(longlong *param_1)

{
  basic_streambuf<> *pbVar1;
  
  pbVar1 = std::basic_ios<>::rdbuf
                     ((basic_ios<> *)((longlong)*(int *)(*(longlong *)*param_1 + 4) + *param_1));
  if (pbVar1 != (basic_streambuf<> *)0x0) {
    (**(code **)(*(longlong *)pbVar1 + 0x10))(pbVar1);
  }
  return;
}

/* [VA: 0x140417a90 | MOBILeditForensic.exe.c:671607] */
QHashData * FUN_140417a90(QHashData *param_1,uint *param_2)

{
  int *piVar1;
  int iVar2;
  QHashData *this;
  QHashData *pQVar3;
  QByteArray *pQVar4;
  QHashData *pQVar5;
  uint uVar6;
  QByteArray local_res8 [8];
  
  if (1 < *(uint *)(*(longlong *)param_1 + 0x10)) {
    pQVar3 = QHashData::detach_helper
                       (*(QHashData **)param_1,(_func_void_Node_ptr_void_ptr *)&LAB_140418400,
                        (_func_void_Node_ptr *)&LAB_1403edd00,0x18,8);
    iVar2 = *(int *)(*(longlong *)param_1 + 0x10);
    if (iVar2 == 0) {
LAB_140417b01:
      QHashData::free_helper(*(QHashData **)param_1,(_func_void_Node_ptr *)&LAB_1403edd00);
    }
    else if (iVar2 != -1) {
      LOCK();
      piVar1 = (int *)(*(longlong *)param_1 + 0x10);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) goto LAB_140417b01;
    }
    *(QHashData **)param_1 = pQVar3;
  }
  this = *(QHashData **)param_1;
  uVar6 = *param_2 ^ *(uint *)(this + 0x24);
  pQVar3 = param_1;
  if (*(uint *)(this + 0x20) != 0) {
    pQVar3 = (QHashData *)
             (*(longlong *)(this + 8) + ((ulonglong)uVar6 % (ulonglong)*(uint *)(this + 0x20)) * 8);
    for (pQVar5 = *(QHashData **)pQVar3;
        (pQVar5 != this &&
        ((uVar6 != *(uint *)(pQVar5 + 8) || (*param_2 != *(uint *)(pQVar5 + 0xc)))));
        pQVar5 = *(QHashData **)pQVar5) {
      pQVar3 = pQVar5;
    }
    pQVar5 = *(QHashData **)pQVar3;
    if (pQVar5 != this) goto LAB_140417bf1;
  }
  if (*(int *)(this + 0x20) <= *(int *)(this + 0x14)) {
    QHashData::rehash(this,*(short *)(this + 0x1e) + 1);
    pQVar3 = (QHashData *)FUN_140418bf0((longlong *)param_1,(int *)param_2,uVar6);
  }
  pQVar4 = (QByteArray *)QByteArray::QByteArray(local_res8);
  pQVar5 = QHashData::allocateNode(*(QHashData **)param_1,8);
  *(undefined8 *)pQVar5 = *(undefined8 *)pQVar3;
  *(uint *)(pQVar5 + 8) = uVar6;
  *(uint *)(pQVar5 + 0xc) = *param_2;
  QByteArray::QByteArray((QByteArray *)(pQVar5 + 0x10),pQVar4);
  *(QHashData **)pQVar3 = pQVar5;
  *(int *)(*(longlong *)param_1 + 0x14) = *(int *)(*(longlong *)param_1 + 0x14) + 1;
  QByteArray::~QByteArray(local_res8);
LAB_140417bf1:
  return pQVar5 + 0x10;
}

/* [VA: 0x140417c10 | MOBILeditForensic.exe.c:671672] */
void FUN_140417c10(longlong *param_1)

{
  basic_ios<> *this;
  
  this = (basic_ios<> *)(param_1 + 0x13);
  *(undefined ***)(this + (longlong)*(int *)(*param_1 + 4) + -0x98) =
       std::basic_stringstream<>::vftable;
  *(int *)(this + (longlong)*(int *)(*param_1 + 4) + -0x9c) = *(int *)(*param_1 + 4) + -0x98;
  FUN_140313f90((basic_streambuf<> *)(param_1 + 3));
  std::basic_iostream<>::~basic_iostream<>((basic_iostream<> *)(param_1 + 4));
                    // WARNING: Could not recover jumptable at 0x000140417c64. Too many branches
                    // WARNING: Treating indirect jump as call
  std::basic_ios<>::~basic_ios<>(this);
  return;
}

/* [VA: 0x140417c6c | MOBILeditForensic.exe.c:671691] */
void FUN_140417c6c(longlong param_1,uint param_2)

{
  FUN_140417cc0((basic_ios<> *)(param_1 - *(int *)(param_1 + -4)),param_2);
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:671700] */
// Library Function - Single Match
//  public: void * __ptr64 __cdecl MRECmpImpl::`scalar deleting destructor'(unsigned int) __ptr64
// 
// Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release

void * __thiscall MRECmpImpl::_scalar_deleting_destructor_(MRECmpImpl *this,uint param_1)

{
  FUN_14010aaa0((undefined8 *)(this + 8));
  if ((param_1 & 1) != 0) {
    thunk_FUN_140e3676c(this);
  }
  return this;
}

/* [VA: 0x140417cc0 | MOBILeditForensic.exe.c:671717] */
basic_ios<> * FUN_140417cc0(basic_ios<> *param_1,uint param_2)

{
  *(undefined ***)(param_1 + (longlong)*(int *)(*(longlong *)(param_1 + -0x98) + 4) + -0x98) =
       std::basic_stringstream<>::vftable;
  *(int *)(param_1 + (longlong)*(int *)(*(longlong *)(param_1 + -0x98) + 4) + -0x9c) =
       *(int *)(*(longlong *)(param_1 + -0x98) + 4) + -0x98;
  FUN_140313f90((basic_streambuf<> *)(param_1 + -0x80));
  std::basic_iostream<>::~basic_iostream<>((basic_iostream<> *)(param_1 + -0x78));
  std::basic_ios<>::~basic_ios<>(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1 + -0x98);
  }
  return param_1 + -0x98;
}

/* [VA: 0x140417d60 | MOBILeditForensic.exe.c:671735] */
undefined8 * FUN_140417d60(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::exception::vftable;
  __std_exception_destroy(param_1 + 1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140417db0 | MOBILeditForensic.exe.c:671748] */
void FUN_140417db0(void)

{
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  local_28 = 0;
  uStack_20 = 0;
  local_18 = 0;
  FUN_140417560(&local_28);
                    // WARNING: Subroutine does not return
  _CxxThrowException(&local_28,(ThrowInfo *)&DAT_1434a2510);
}

/* [VA: 0x140417de0 | MOBILeditForensic.exe.c:671765] */
void FUN_140417de0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x140417e00 | MOBILeditForensic.exe.c:671774] */
void FUN_140417e00(longlong param_1,QByteArray *param_2)

{
  int *piVar1;
  int iVar2;
  QHashData *pQVar3;
  longlong *plVar4;
  longlong lVar5;
  QByteArray local_res8 [8];
  QByteArray *local_res10;
  undefined8 local_18;
  longlong *local_10;
  
  local_res10 = param_2;
  pQVar3 = FUN_140417a90((QHashData *)(param_1 + 0x18),(uint *)&DAT_141ced2c4);
  QByteArray::QByteArray(local_res8,(QByteArray *)pQVar3);
  QByteArray::append(local_res8,param_2);
  pQVar3 = FUN_140417a90((QHashData *)(param_1 + 0x18),(uint *)&DAT_141ced2c4);
  QByteArray::operator=((QByteArray *)pQVar3,local_res8);
  plVar4 = FUN_140418d70(param_1,&local_18);
  lVar5 = FUN_14019fd10(plVar4);
  FUN_1403a5b60(lVar5,local_res8);
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar4 = local_10 + 1;
    lVar5 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_10)(local_10);
      LOCK();
      piVar1 = (int *)((longlong)local_10 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  QByteArray::~QByteArray(local_res8);
  QByteArray::~QByteArray(param_2);
  return;
}

/* [VA: 0x140417ef0 | MOBILeditForensic.exe.c:671821] */
void FUN_140417ef0(undefined8 *param_1)

{
  int iVar1;
  QMapDataBase *this;
  code *this_00;
  
  this_00 = shared_null_exref;
  this = (QMapDataBase *)*param_1;
  *param_1 = shared_null_exref;
  if (*(int *)this != 0) {
    if (*(int *)this == -1) goto LAB_140417f51;
    LOCK();
    iVar1 = *(int *)this;
    *(int *)this = *(int *)this + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140417f51;
  }
  if (*(longlong *)(this + 0x10) != 0) {
    FUN_1403eddf0(*(longlong *)(this + 0x10));
    QMapDataBase::freeTree(this,*(QMapNodeBase **)(this + 0x10),8);
  }
  QMapDataBase::freeData(this);
LAB_140417f51:
  if (*(int *)this_00 != 0) {
    if (*(int *)this_00 == -1) {
      return;
    }
    LOCK();
    iVar1 = *(int *)this_00;
    *(int *)this_00 = *(int *)this_00 + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return;
    }
  }
  if (*(longlong *)(this_00 + 0x10) != 0) {
    FUN_1403eddf0(*(longlong *)(this_00 + 0x10));
    QMapDataBase::freeTree((QMapDataBase *)this_00,*(QMapNodeBase **)(this_00 + 0x10),8);
  }
  QMapDataBase::freeData((QMapDataBase *)this_00);
  return;
}

/* [VA: 0x140417fa0 | MOBILeditForensic.exe.c:671867] */
QMapNodeBase * FUN_140417fa0(Color *param_1,QMapDataBase *param_2)

{
  QMapNodeBase *this;
  QMapNodeBase *pQVar1;
  
  this = FUN_140418060(param_2,param_1 + 6,(longlong *)(param_1 + 10),(QMapNodeBase *)0x0,false);
  QMapNodeBase::setColor(this,*param_1 & 1);
  if (*(Color **)(param_1 + 2) == (Color *)0x0) {
    *(undefined8 *)(this + 8) = 0;
  }
  else {
    pQVar1 = FUN_140417fa0(*(Color **)(param_1 + 2),param_2);
    *(QMapNodeBase **)(this + 8) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
  }
  if (*(Color **)(param_1 + 4) != (Color *)0x0) {
    pQVar1 = FUN_140417fa0(*(Color **)(param_1 + 4),param_2);
    *(QMapNodeBase **)(this + 0x10) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
    return this;
  }
  *(undefined8 *)(this + 0x10) = 0;
  return this;
}

/* [VA: 0x140418060 | MOBILeditForensic.exe.c:671895] */
QMapNodeBase *
FUN_140418060(QMapDataBase *param_1,undefined4 *param_2,longlong *param_3,QMapNodeBase *param_4,
             bool param_5)

{
  QMapNodeBase *pQVar1;
  longlong lVar2;
  QMapNodeBase *pQVar3;
  
  pQVar3 = QMapDataBase::createNode(param_1,0x30,8,param_4,param_5);
  *(undefined4 *)(pQVar3 + 0x18) = *param_2;
  FUN_140109840((QListData *)(pQVar3 + 0x20),(QListData *)(param_2 + 2));
  pQVar1 = pQVar3 + 0x28;
  lVar2 = *param_3;
  *(longlong *)pQVar1 = lVar2;
  if (1 < *(int *)(lVar2 + 0x10) + 1U) {
    LOCK();
    *(int *)(lVar2 + 0x10) = *(int *)(lVar2 + 0x10) + 1;
    UNLOCK();
  }
  if (((*(byte *)(*(longlong *)pQVar1 + 0x28) & 1) == 0) &&
     (1 < *(uint *)(*(longlong *)pQVar1 + 0x10))) {
    FUN_140418380((longlong *)pQVar1);
  }
  return pQVar3;
}

/* [VA: 0x140418100 | MOBILeditForensic.exe.c:671924] */
undefined8 *
FUN_140418100(longlong *param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  void *pvVar1;
  longlong lVar2;
  void *pvVar3;
  ulonglong *puVar4;
  ulonglong *puVar5;
  ulonglong *local_20;
  ulonglong *local_18;
  longlong local_10;
  
  FUN_14041a850(param_1,(longlong *)&local_20,param_3,param_4);
  for (puVar4 = local_20; puVar4 != local_18; puVar4 = puVar4 + 8) {
    puVar5 = puVar4;
    if (0xf < puVar4[3]) {
      puVar5 = (ulonglong *)*puVar4;
    }
    if (0xc < puVar4[2]) {
      lVar2 = *puVar5 + 0xb9a0b0abafa6adbd;
      if ((lVar2 == 0) && (lVar2 = (ulonglong)(uint)puVar5[1] - 0x45544f4f, lVar2 == 0)) {
        lVar2 = (ulonglong)*(byte *)((longlong)puVar5 + 0xc) - 0x52;
      }
      if (lVar2 == 0) {
        FUN_14041bb10(param_1,param_2,puVar4 + 4,local_20);
        if (local_20 == (ulonglong *)0x0) {
          return param_2;
        }
        FUN_140416c20(local_20,local_18);
        puVar4 = local_20;
        if (((local_10 - (longlong)local_20 & 0xffffffffffffffc0U) < 0x1000) ||
           (puVar4 = (ulonglong *)local_20[-1],
           (ulonglong)((longlong)local_20 + (-8 - (longlong)puVar4)) < 0x20)) {
          thunk_FUN_140e3676c(puVar4);
          return param_2;
        }
        goto LAB_140418284;
      }
    }
  }
  if (local_20 != (ulonglong *)0x0) {
    if (local_20 != local_18) {
      puVar4 = local_20 + 7;
      do {
        if (0xf < *puVar4) {
          pvVar1 = (void *)puVar4[-3];
          pvVar3 = pvVar1;
          if ((0xfff < *puVar4 + 1) &&
             (pvVar3 = *(void **)((longlong)pvVar1 - 8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar3)))) goto LAB_140418284;
          thunk_FUN_140e3676c(pvVar3);
        }
        puVar4[-1] = 0;
        *puVar4 = 0xf;
        *(undefined1 *)(puVar4 + -3) = 0;
        if (0xf < puVar4[-4]) {
          pvVar1 = (void *)puVar4[-7];
          pvVar3 = pvVar1;
          if ((0xfff < puVar4[-4] + 1) &&
             (pvVar3 = *(void **)((longlong)pvVar1 - 8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar3)))) goto LAB_140418284;
          thunk_FUN_140e3676c(pvVar3);
        }
        puVar4[-5] = 0;
        puVar4[-4] = 0xf;
        *(undefined1 *)(puVar4 + -7) = 0;
        puVar5 = puVar4 + 1;
        puVar4 = puVar4 + 8;
      } while (puVar5 != local_18);
    }
    puVar4 = local_20;
    if ((0xfff < (local_10 - (longlong)local_20 & 0xffffffffffffffc0U)) &&
       (puVar4 = (ulonglong *)local_20[-1],
       0x1f < (ulonglong)((longlong)local_20 + (-8 - (longlong)puVar4)))) {
LAB_140418284:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar4);
  }
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  return param_2;
}

/* [VA: 0x140418330 | MOBILeditForensic.exe.c:672015] */
void FUN_140418330(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 << 6)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x140418380 | MOBILeditForensic.exe.c:672033] */
void FUN_140418380(longlong *param_1)

{
  int *piVar1;
  int iVar2;
  QHashData *pQVar3;
  
  pQVar3 = QHashData::detach_helper((QHashData *)*param_1,FUN_140418430,FUN_1403edd10,0x38,8);
  iVar2 = *(int *)(*param_1 + 0x10);
  if (iVar2 != 0) {
    if (iVar2 == -1) goto LAB_1404183e3;
    LOCK();
    piVar1 = (int *)(*param_1 + 0x10);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1404183e3;
  }
  QHashData::free_helper((QHashData *)*param_1,FUN_1403edd10);
LAB_1404183e3:
  *param_1 = (longlong)pQVar3;
  return;
}

/* [VA: 0x140418430 | MOBILeditForensic.exe.c:672059] */
void FUN_140418430(longlong param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  
  uVar2 = *(undefined4 *)(param_1 + 8);
  *param_2 = 0;
  *(undefined4 *)(param_2 + 1) = uVar2;
  QString::QString((QString *)(param_2 + 2),(QString *)(param_1 + 0x10));
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  *(undefined4 *)(param_2 + 4) = *(undefined4 *)(param_1 + 0x20);
  param_2[5] = 0;
  param_2[6] = 0;
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  param_2[5] = *(undefined8 *)(param_1 + 0x28);
  param_2[6] = *(undefined8 *)(param_1 + 0x30);
  return;
}

/* [VA: 0x1404184b0 | MOBILeditForensic.exe.c:672086] */
undefined8 FUN_1404184b0(longlong param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_18;
  longlong *local_10;
  
  plVar4 = FUN_140418d70(param_1,&local_18);
  lVar5 = FUN_14019fd10(plVar4);
  iVar3 = FUN_1403ab800(lVar5);
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar4 = local_10 + 1;
    lVar5 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_10)(local_10);
      LOCK();
      piVar1 = (int *)((longlong)local_10 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  if (iVar3 != 0) {
    if (iVar3 == 1) {
      return 1;
    }
    if (iVar3 == 2) {
      return 2;
    }
    if (iVar3 == 3) {
      return 3;
    }
  }
  return 0;
}

/* [VA: 0x140418580 | MOBILeditForensic.exe.c:672134] */
longlong * FUN_140418580(longlong param_1,longlong *param_2,longlong *param_3,undefined8 *param_4)

{
  undefined1 *puVar1;
  bool bVar2;
  ulonglong uVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QHashData *pQVar8;
  QByteArray *pQVar9;
  char *_Buf2;
  char *_Buf1;
  undefined1 *puVar10;
  undefined8 ******ppppppuVar11;
  undefined8 *******pppppppuVar12;
  longlong *******ppppppplVar13;
  void *pvVar14;
  undefined8 *******_Dst;
  int iVar15;
  ulonglong uVar16;
  int iVar17;
  longlong local_res18;
  longlong local_res20;
  undefined8 *local_c8 [2];
  undefined8 *local_b8;
  undefined8 local_b0;
  longlong ******local_a8;
  undefined8 uStack_a0;
  ulonglong local_98;
  ulonglong local_90;
  void *local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  ulonglong uStack_70;
  undefined8 ******local_68;
  longlong *****ppppplStack_60;
  ulonglong local_58;
  ulonglong uStack_50;
  
  iVar15 = 0;
  local_b8 = param_4;
  if (0xf < (ulonglong)param_4[3]) {
    local_b8 = (undefined8 *)*param_4;
  }
  local_b0 = param_4[2];
  uStack_a0 = 0;
  local_98 = 0;
  uVar16 = 0xf;
  local_90 = 0xf;
  local_a8 = (longlong ******)0x0;
  uStack_80 = 0;
  local_78 = 0;
  uStack_70 = 0xf;
  local_88 = (void *)0x0;
  cVar4 = (**(code **)(*param_3 + 0x10))(param_3,&local_b8);
  if (cVar4 == '\0') {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,local_c8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"
                           ,0xf7);
    QTextStream::operator<<((QTextStream *)*puVar7,"Fscrypt key transform failed");
    if (local_c8[0] != (undefined8 *)0x0) {
      (**(code **)*local_c8[0])(local_c8[0],1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
LAB_140418664:
    if (0xf < uStack_70) {
      pvVar14 = local_88;
      if ((0xfff < uStack_70 + 1) &&
         (pvVar14 = *(void **)((longlong)local_88 + -8),
         0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar14)))) goto LAB_140418a36;
      thunk_FUN_140e3676c(pvVar14);
    }
    local_88 = (void *)((ulonglong)local_88 & 0xffffffffffffff00);
    if (local_90 < 0x10) {
      return param_2;
    }
    ppppppplVar13 = (longlong *******)local_a8;
    if (local_90 + 1 < 0x1000) goto LAB_1404186e6;
    ppppppplVar13 = (longlong *******)local_a8[-1];
    lVar6 = (longlong)local_a8 - (longlong)ppppppplVar13;
  }
  else {
    QByteArray::fromStdString((basic_string<> *)&local_res18);
    pQVar8 = FUN_140417a90((QHashData *)(param_1 + 0x18),(uint *)&DAT_141ced2c4);
    QByteArray::QByteArray((QByteArray *)&local_res20,(QByteArray *)pQVar8);
    if ((*(int *)(local_res18 + 4) != 0) &&
       (*(int *)(local_res20 + 4) % *(int *)(local_res18 + 4) == 0)) {
      iVar17 = 0;
      iVar5 = iVar15;
      if (0 < *(int *)(local_res20 + 4)) {
        do {
          iVar17 = iVar5;
          pQVar9 = (QByteArray *)QByteArray::mid((QByteArray *)&local_res20,(int)local_c8,iVar15);
          iVar5 = *(int *)(*(longlong *)pQVar9 + 4);
          if (iVar5 == *(int *)(local_res18 + 4)) {
            _Buf2 = QByteArray::constData((QByteArray *)&local_res18);
            _Buf1 = QByteArray::constData(pQVar9);
            iVar5 = memcmp(_Buf1,_Buf2,(longlong)iVar5);
            if (iVar5 != 0) goto LAB_1404187c7;
            bVar2 = true;
          }
          else {
LAB_1404187c7:
            bVar2 = false;
          }
          QByteArray::~QByteArray((QByteArray *)local_c8);
          if (bVar2) break;
          iVar15 = iVar15 + *(int *)(local_res18 + 4);
          iVar17 = iVar17 + 1;
          iVar5 = iVar17;
        } while (iVar15 < *(int *)(local_res20 + 4));
      }
      _Dst = (undefined8 *******)0x0;
      if ((iVar17 + 1) * *(int *)(local_res18 + 4) != *(int *)(local_res20 + 4)) {
        pQVar9 = (QByteArray *)
                 QByteArray::QByteArray((QByteArray *)local_c8,(QByteArray *)&local_res18);
        FUN_140417e00(param_1,pQVar9);
      }
      uVar3 = local_98;
      local_68 = (undefined8 ******)0x0;
      ppppplStack_60 = (longlong *****)0x0;
      local_58 = 0;
      uStack_50 = 0;
      ppppppplVar13 = &local_a8;
      if (0xf < local_90) {
        ppppppplVar13 = (longlong *******)local_a8;
      }
      if (0x7fffffffffffffff < local_98) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      if (local_98 < 0x10) {
        uStack_50 = 0xf;
        _Dst = (undefined8 *******)*ppppppplVar13;
        ppppplStack_60 = (longlong *****)ppppppplVar13[1];
        local_58 = local_98;
        local_68 = _Dst;
      }
      else {
        uVar16 = local_98 | 0xf;
        if (uVar16 < 0x8000000000000000) {
          if (uVar16 < 0x16) {
            uVar16 = 0x16;
          }
          puVar1 = (undefined1 *)(uVar16 + 1);
          if (puVar1 != (undefined1 *)0x0) {
            if ((undefined1 *)0xfff < puVar1) {
              puVar10 = (undefined1 *)(uVar16 + 0x28);
              if (puVar10 <= puVar1) {
                    // WARNING: Subroutine does not return
                FUN_1400eab20();
              }
              goto LAB_140418889;
            }
            _Dst = (undefined8 *******)FUN_140e361a4((size_t)puVar1);
          }
        }
        else {
          uVar16 = 0x7fffffffffffffff;
          puVar10 = &DAT_8000000000000027;
LAB_140418889:
          ppppppuVar11 = (undefined8 ******)FUN_140e361a4((size_t)puVar10);
          if (ppppppuVar11 == (undefined8 ******)0x0) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          _Dst = (undefined8 *******)((longlong)ppppppuVar11 + 0x27U & 0xffffffffffffffe0);
          _Dst[-1] = ppppppuVar11;
        }
        local_58 = uVar3;
        local_68 = _Dst;
        uStack_50 = uVar16;
        memcpy(_Dst,ppppppplVar13,uVar3 + 1);
      }
      pppppppuVar12 = &local_68;
      if (0xf < uVar16) {
        pppppppuVar12 = _Dst;
      }
      *(char *)((uVar3 - 1) + (longlong)pppppppuVar12) = (char)iVar17;
      *param_2 = (longlong)local_68;
      param_2[1] = (longlong)ppppplStack_60;
      param_2[2] = local_58;
      param_2[3] = uStack_50;
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_res18);
      goto LAB_140418664;
    }
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,local_c8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"
                           ,0xfe);
    QTextStream::operator<<((QTextStream *)*puVar7,"Invalid ufs keys size");
    if (local_c8[0] != (undefined8 *)0x0) {
      (**(code **)*local_c8[0])(local_c8[0],1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    QByteArray::~QByteArray((QByteArray *)&local_res20);
    QByteArray::~QByteArray((QByteArray *)&local_res18);
    if (0xf < uStack_70) {
      pvVar14 = local_88;
      if ((0xfff < uStack_70 + 1) &&
         (pvVar14 = *(void **)((longlong)local_88 + -8),
         0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar14)))) goto LAB_140418a36;
      thunk_FUN_140e3676c(pvVar14);
    }
    local_88 = (void *)((ulonglong)local_88 & 0xffffffffffffff00);
    if (local_90 < 0x10) {
      return param_2;
    }
    ppppppplVar13 = (longlong *******)local_a8;
    if (local_90 + 1 < 0x1000) goto LAB_1404186e6;
    ppppppplVar13 = (longlong *******)local_a8[-1];
    lVar6 = (longlong)local_a8 - (longlong)ppppppplVar13;
  }
  uStack_70 = 0xf;
  local_78 = 0;
  if (0x1f < lVar6 - 8U) {
LAB_140418a36:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_1404186e6:
  uStack_70 = 0xf;
  local_78 = 0;
  thunk_FUN_140e3676c(ppppppplVar13);
  return param_2;
}

/* [VA: 0x140418a50 | MOBILeditForensic.exe.c:672375] */
undefined8 FUN_140418a50(longlong *param_1)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  undefined8 uVar4;
  QString *pQVar5;
  QListData *pQVar6;
  QHashData *pQVar7;
  longlong *plVar8;
  longlong lVar9;
  basic_string<> local_res18 [8];
  longlong local_88;
  longlong *local_80;
  longlong local_78;
  undefined4 local_70;
  undefined8 local_68;
  longlong *plStack_60;
  QString local_58 [8];
  QDateTime local_50 [8];
  QDateTime local_48 [8];
  QDateTime local_40 [16];
  QByteArray local_30 [16];
  void *local_20 [3];
  
  pQVar5 = (QString *)QString::fromStdString(local_res18);
  pQVar6 = (QListData *)FUN_14059d840(&local_88,pQVar5);
  pQVar7 = FUN_14041af70(param_1,0,pQVar6);
  local_78 = *(longlong *)pQVar7;
  local_70 = *(undefined4 *)(pQVar7 + 8);
  if (*(longlong *)(pQVar7 + 0x18) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(pQVar7 + 0x18) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_68 = *(undefined8 *)(pQVar7 + 0x10);
  plStack_60 = *(longlong **)(pQVar7 + 0x18);
  QString::~QString((QString *)&local_80);
  FUN_14010aaa0(&local_88);
  QString::~QString((QString *)local_res18);
  plVar8 = FUN_140418d70((longlong)param_1,&local_88);
  plVar8 = (longlong *)FUN_14019fd10(plVar8);
  lVar9 = FUN_140bbb500(plVar8,local_58,&local_78,'\x01');
  uVar4 = *(undefined8 *)(lVar9 + 0x20);
  FUN_14014ff90(local_20,local_20,*(longlong **)((longlong)local_20[0] + 8));
  thunk_FUN_140e3676c(local_20[0]);
  QByteArray::~QByteArray(local_30);
  QDateTime::~QDateTime(local_40);
  QDateTime::~QDateTime(local_48);
  QDateTime::~QDateTime(local_50);
  QString::~QString(local_58);
  if (local_80 != (longlong *)0x0) {
    LOCK();
    plVar8 = local_80 + 1;
    lVar9 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (**(code **)*local_80)(local_80);
      LOCK();
      piVar1 = (int *)((longlong)local_80 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_80 + 8))(local_80);
      }
    }
  }
  plVar8 = plStack_60;
  if (plStack_60 != (longlong *)0x0) {
    LOCK();
    plVar2 = plStack_60 + 1;
    lVar9 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (**(code **)*plStack_60)(plStack_60);
      LOCK();
      piVar1 = (int *)((longlong)plVar8 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar8 + 8))(plVar8);
      }
    }
  }
  return uVar4;
}

/* [VA: 0x140418bf0 | MOBILeditForensic.exe.c:672470] */
longlong * FUN_140418bf0(longlong *param_1,int *param_2,uint param_3)

{
  longlong *plVar1;
  ulonglong uVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong *plVar5;
  
  plVar1 = (longlong *)*param_1;
  if (*(uint *)(plVar1 + 4) != 0) {
    uVar2 = (ulonglong)param_3 % (ulonglong)*(uint *)(plVar1 + 4);
    plVar5 = *(longlong **)(plVar1[1] + uVar2 * 8);
    plVar4 = (longlong *)(plVar1[1] + uVar2 * 8);
    while ((plVar3 = plVar5, plVar3 != plVar1 &&
           ((param_3 != *(uint *)(plVar3 + 1) || (*param_2 != *(int *)((longlong)plVar3 + 0xc))))))
    {
      plVar4 = plVar3;
      plVar5 = (longlong *)*plVar3;
    }
    return plVar4;
  }
  return param_1;
}

/* [VA: 0x140418c50 | MOBILeditForensic.exe.c:672497] */
longlong * FUN_140418c50(longlong *param_1,QString *param_2,uint param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  bool bVar3;
  longlong lVar4;
  longlong *plVar5;
  
  lVar1 = *param_1;
  if (*(uint *)(lVar1 + 0x20) == 0) {
    return param_1;
  }
  uVar2 = (ulonglong)param_3 % (ulonglong)*(uint *)(lVar1 + 0x20);
  plVar5 = (longlong *)(*(longlong *)(lVar1 + 8) + uVar2 * 8);
  lVar4 = *(longlong *)(*(longlong *)(lVar1 + 8) + uVar2 * 8);
  if (lVar4 != lVar1) {
    do {
      if ((param_3 == *(uint *)(lVar4 + 8)) &&
         (bVar3 = operator==(param_2,(QString *)(lVar4 + 0x10)), bVar3)) {
        return plVar5;
      }
      plVar5 = (longlong *)*plVar5;
      lVar4 = *plVar5;
    } while (lVar4 != *param_1);
  }
  return plVar5;
}

/* [VA: 0x140418ce0 | MOBILeditForensic.exe.c:672528] */
longlong FUN_140418ce0(longlong param_1,int *param_2)

{
  bool bVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  
  if (*(longlong *)(param_1 + 0x10) != 0) {
    lVar4 = 0;
    lVar2 = *(longlong *)(param_1 + 0x10);
    do {
      if ((*(int *)(lVar2 + 0x18) < *param_2) ||
         ((*(int *)(lVar2 + 0x18) <= *param_2 &&
          (bVar1 = FUN_1405967b0((QListData *)(lVar2 + 0x20),(QListData *)(param_2 + 2)), bVar1))))
      {
        lVar3 = *(longlong *)(lVar2 + 0x10);
      }
      else {
        lVar3 = *(longlong *)(lVar2 + 8);
        lVar4 = lVar2;
      }
      lVar2 = lVar3;
    } while (lVar3 != 0);
    if (lVar4 != 0) {
      if (*(int *)(lVar4 + 0x18) <= *param_2) {
        if ((*param_2 <= *(int *)(lVar4 + 0x18)) &&
           (bVar1 = FUN_1405967b0((QListData *)(param_2 + 2),(QListData *)(lVar4 + 0x20)), bVar1)) {
          return 0;
        }
        return lVar4;
      }
    }
  }
  return 0;
}

/* [VA: 0x140418d70 | MOBILeditForensic.exe.c:672567] */
undefined8 * FUN_140418d70(longlong param_1,undefined8 *param_2)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  int iVar4;
  longlong *plVar5;
  longlong *plVar6;
  bool bVar7;
  
  plVar5 = (longlong *)0x0;
  lVar3 = *(longlong *)(param_1 + 0x10);
  plVar6 = plVar5;
  if (lVar3 != 0) {
    iVar2 = *(int *)(lVar3 + 8);
    do {
      if (iVar2 == 0) {
        *param_2 = 0;
        param_2[1] = 0;
        goto LAB_140418db5;
      }
      LOCK();
      iVar4 = *(int *)(lVar3 + 8);
      bVar7 = iVar2 == iVar4;
      if (bVar7) {
        *(int *)(lVar3 + 8) = iVar2 + 1;
        iVar4 = iVar2;
      }
      UNLOCK();
      iVar2 = iVar4;
    } while (!bVar7);
    plVar6 = *(longlong **)(param_1 + 8);
    plVar5 = *(longlong **)(param_1 + 0x10);
  }
  *param_2 = 0;
  param_2[1] = 0;
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar5 + 1) = (int)plVar5[1] + 1;
    UNLOCK();
    *param_2 = plVar6;
    param_2[1] = plVar5;
    LOCK();
    plVar6 = plVar5 + 1;
    lVar3 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
    return param_2;
  }
LAB_140418db5:
  *param_2 = plVar6;
  param_2[1] = 0;
  return param_2;
}

/* [VA: 0x140418e30 | MOBILeditForensic.exe.c:672636] */
undefined8 FUN_140418e30(longlong param_1,longlong param_2)

{
  int *piVar1;
  int iVar2;
  bool bVar3;
  uint uVar4;
  int iVar5;
  undefined8 uVar6;
  longlong *plVar7;
  longlong lVar8;
  undefined4 extraout_var;
  QHashData *pQVar9;
  QVariant *pQVar10;
  QByteArray *pQVar11;
  undefined8 *puVar12;
  QHashData *extraout_RAX;
  undefined8 *local_res10;
  QVariant local_28 [8];
  longlong *local_20;
  
  uVar6 = FUN_140416ba0(*(undefined8 **)(param_2 + 0x18));
  uVar4 = (int)uVar6 - 1;
  pQVar9 = (QHashData *)(ulonglong)uVar4;
  if (uVar4 == 0) {
    pQVar10 = FUN_140415a30(*(undefined8 **)(param_2 + 0x18),local_28,8);
    pQVar11 = (QByteArray *)QVariant::toByteArray(pQVar10);
    FUN_140417e00(param_1,pQVar11);
    QVariant::~QVariant(local_28);
    pQVar10 = FUN_140415a30(*(undefined8 **)(param_2 + 0x18),local_28,7);
    bVar3 = QVariant::toBool(pQVar10);
    QVariant::~QVariant(local_28);
    pQVar9 = extraout_RAX;
    if (bVar3) {
      pQVar9 = (QHashData *)FUN_140416b90(*(longlong **)(param_2 + 0x18));
    }
  }
  else if (uVar4 == 1) {
    plVar7 = FUN_140418d70(param_1,(undefined8 *)local_28);
    lVar8 = FUN_14019fd10(plVar7);
    iVar5 = FUN_1403ab800(lVar8);
    pQVar9 = (QHashData *)CONCAT44(extraout_var,iVar5);
    if (local_20 != (longlong *)0x0) {
      LOCK();
      plVar7 = local_20 + 1;
      lVar8 = *plVar7;
      *(int *)plVar7 = (int)*plVar7 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        pQVar9 = (QHashData *)(**(code **)*local_20)(local_20);
        LOCK();
        piVar1 = (int *)((longlong)local_20 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          pQVar9 = (QHashData *)(**(code **)(*local_20 + 8))(local_20);
        }
      }
    }
    if ((iVar5 != 0) && (iVar5 == 1)) {
      pQVar10 = FUN_140415a30(*(undefined8 **)(param_2 + 0x18),local_28,10);
      pQVar11 = (QByteArray *)QVariant::toByteArray(pQVar10);
      pQVar9 = FUN_140417a90((QHashData *)(param_1 + 0x18),(uint *)&DAT_141ced2c0);
      QByteArray::operator=((QByteArray *)pQVar9,pQVar11);
      QByteArray::~QByteArray((QByteArray *)&local_res10);
      QVariant::~QVariant(local_28);
      pQVar9 = FUN_140417a90((QHashData *)(param_1 + 0x18),(uint *)&DAT_141ced2c0);
      if (*(int *)(*(longlong *)pQVar9 + 4) == 0) {
        lVar8 = FUN_1400e1f80();
        puVar12 = FUN_140565240(lVar8,&local_res10,3,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"
                                ,0x6a);
        pQVar9 = (QHashData *)
                 QTextStream::operator<<
                           ((QTextStream *)*puVar12,"Mediatek FDE key derivation failed");
        if (local_res10 != (undefined8 *)0x0) {
          pQVar9 = (QHashData *)(**(code **)*local_res10)(local_res10,1);
        }
      }
    }
  }
  return CONCAT71((int7)((ulonglong)pQVar9 >> 8),1);
}

/* [VA: 0x140419020 | MOBILeditForensic.exe.c:672723] */
longlong * FUN_140419020(longlong *param_1,longlong *param_2,int *param_3,longlong *param_4)

{
  int iVar1;
  int *piVar2;
  QMapDataBase *this;
  longlong lVar3;
  bool bVar4;
  bool bVar5;
  QMapDataBase *this_00;
  QMapNodeBase *pQVar6;
  QMapNodeBase *pQVar7;
  QMapNodeBase *pQVar8;
  
  if (1 < *(uint *)*param_1) {
    this_00 = QMapDataBase::createData();
    if (*(Color **)(*param_1 + 0x10) != (Color *)0x0) {
      pQVar6 = FUN_140417fa0(*(Color **)(*param_1 + 0x10),this_00);
      *(QMapNodeBase **)(this_00 + 0x10) = pQVar6;
      QMapNodeBase::setParent(pQVar6,(QMapNodeBase *)(this_00 + 8));
    }
    piVar2 = (int *)*param_1;
    if (*piVar2 == 0) {
LAB_140419099:
      this = (QMapDataBase *)*param_1;
      if (*(longlong *)(this + 0x10) != 0) {
        FUN_1403eddf0(*(longlong *)(this + 0x10));
        QMapDataBase::freeTree(this,*(QMapNodeBase **)(this + 0x10),8);
      }
      QMapDataBase::freeData(this);
    }
    else if (*piVar2 != -1) {
      LOCK();
      iVar1 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar1 == 1) goto LAB_140419099;
    }
    *param_1 = (longlong)this_00;
    QMapDataBase::recalcMostLeftNode(this_00);
  }
  pQVar8 = (QMapNodeBase *)0x0;
  bVar4 = true;
  pQVar7 = *(QMapNodeBase **)(*param_1 + 0x10);
  pQVar6 = (QMapNodeBase *)(*param_1 + 8);
  if (pQVar7 == (QMapNodeBase *)0x0) {
LAB_1404191a8:
    pQVar6 = FUN_140418060((QMapDataBase *)*param_1,param_3,param_4,pQVar6,bVar4);
    *param_2 = (longlong)pQVar6;
    return param_2;
  }
  do {
    pQVar6 = pQVar7;
    if ((*(int *)(pQVar6 + 0x18) < *param_3) ||
       ((*(int *)(pQVar6 + 0x18) <= *param_3 &&
        (bVar4 = FUN_1405967b0((QListData *)(pQVar6 + 0x20),(QListData *)(param_3 + 2)), bVar4)))) {
      pQVar7 = *(QMapNodeBase **)(pQVar6 + 0x10);
      bVar4 = false;
    }
    else {
      bVar4 = true;
      pQVar7 = *(QMapNodeBase **)(pQVar6 + 8);
      pQVar8 = pQVar6;
    }
  } while (pQVar7 != (QMapNodeBase *)0x0);
  if (pQVar8 == (QMapNodeBase *)0x0) goto LAB_1404191a8;
  if ((*param_3 < *(int *)(pQVar8 + 0x18)) ||
     ((*param_3 <= *(int *)(pQVar8 + 0x18) &&
      (bVar5 = FUN_1405967b0((QListData *)(param_3 + 2),(QListData *)(pQVar8 + 0x20)), bVar5))))
  goto LAB_1404191a8;
  lVar3 = *param_4;
  if (*(longlong *)(pQVar8 + 0x28) == lVar3) goto LAB_1404191a2;
  if (1 < *(int *)(lVar3 + 0x10) + 1U) {
    LOCK();
    *(int *)(lVar3 + 0x10) = *(int *)(lVar3 + 0x10) + 1;
    UNLOCK();
  }
  iVar1 = *(int *)(*(longlong *)(pQVar8 + 0x28) + 0x10);
  if (iVar1 == 0) {
LAB_14041917e:
    QHashData::free_helper(*(QHashData **)(pQVar8 + 0x28),FUN_1403edd10);
  }
  else if (iVar1 != -1) {
    LOCK();
    piVar2 = (int *)(*(longlong *)(pQVar8 + 0x28) + 0x10);
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 == 1) goto LAB_14041917e;
  }
  *(longlong *)(pQVar8 + 0x28) = lVar3;
  if ((*(byte *)(lVar3 + 0x28) & 1) == 0) {
    FUN_140418380((longlong *)(pQVar8 + 0x28));
  }
LAB_1404191a2:
  *param_2 = (longlong)pQVar8;
  return param_2;
}

/* [VA: 0x1404191e0 | MOBILeditForensic.exe.c:672824] */
ulonglong FUN_1404191e0(undefined8 *param_1,longlong *param_2,int param_3,longlong *param_4)

{
  void *pvVar1;
  longlong *plVar2;
  ulonglong uVar3;
  void *pvVar4;
  undefined8 local_68 [4];
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  undefined8 uStack_10;
  
  local_48 = 0;
  uStack_40 = 0;
  local_38 = 0;
  uStack_30 = 0;
  local_28 = 0;
  uStack_20 = 0;
  local_18 = 0;
  uStack_10 = 0;
  plVar2 = FUN_140293c50(local_68,param_4);
  uVar3 = FUN_1404192c0(param_1,param_2,param_3,plVar2,&local_48);
  if (0xf < (ulonglong)param_4[3]) {
    pvVar1 = (void *)*param_4;
    pvVar4 = pvVar1;
    if ((0xfff < param_4[3] + 1U) &&
       (pvVar4 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  param_4[2] = 0;
  param_4[3] = 0xf;
  *(undefined1 *)param_4 = 0;
  return uVar3 & 0xff;
}

/* [VA: 0x1404192c0 | MOBILeditForensic.exe.c:672870] */
undefined8
FUN_1404192c0(undefined8 *param_1,longlong *param_2,int param_3,longlong *param_4,
             undefined8 *param_5)

{
  int *piVar1;
  longlong *plVar2;
  QMapDataBase *this;
  code *this_00;
  bool bVar3;
  int iVar4;
  longlong lVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  QVariant *this_01;
  longlong *plVar8;
  QByteArray *pQVar9;
  QByteArray *pQVar10;
  undefined8 uVar11;
  QHashData *pQVar12;
  QTextStream *this_02;
  QString *pQVar13;
  undefined1 *_Buf1;
  void *pvVar14;
  void *pvVar15;
  undefined8 *puVar16;
  undefined8 *local_e8;
  undefined8 *local_e0 [2];
  undefined8 *local_d0;
  undefined1 local_c8;
  undefined7 uStack_c7;
  longlong local_b8;
  ulonglong local_b0;
  void *local_a8;
  longlong lStack_a0;
  longlong local_98;
  ulonglong uStack_90;
  undefined1 local_88;
  undefined7 uStack_87;
  undefined8 local_78;
  ulonglong uStack_70;
  undefined8 local_68;
  longlong *local_60;
  longlong local_58;
  longlong *plStack_50;
  longlong local_48;
  longlong lStack_40;
  
  puVar6 = (undefined8 *)0x0;
  if (param_3 != 0) {
    if (param_3 == 1) {
      if (param_5 != (undefined8 *)0x0) {
        if (((param_5[7] & 0xfffffffffffffffc) == 0) ||
           (iVar4 = __std_type_info_compare((param_5[7] & 0xfffffffffffffffc) + 8,0x14357d4b8),
           puVar16 = param_5, iVar4 != 0)) {
          puVar16 = puVar6;
        }
        if (puVar16 != (undefined8 *)0x0) {
          FUN_140293c50((undefined8 *)&local_c8,puVar16);
          _Buf1 = &local_c8;
          if (0xf < local_b0) {
            _Buf1 = (undefined1 *)CONCAT71(uStack_c7,local_c8);
          }
          if ((local_b8 != 0x14) || (iVar4 = memcmp(_Buf1,"aes-cbc-essiv:sha256",0x14), iVar4 != 0))
          {
            lVar5 = FUN_1400e1f80();
            puVar6 = FUN_140565240(lVar5,&local_e8,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"
                                   ,0xc6);
            this_02 = QTextStream::operator<<((QTextStream *)*puVar6,"Unsupported FDE cipher ");
            pQVar13 = (QString *)QString::fromStdString((basic_string<> *)local_e0);
            QTextStream::operator<<(this_02,pQVar13);
            QString::~QString((QString *)local_e0);
            if (local_e8 != (undefined8 *)0x0) {
              (**(code **)*local_e8)(local_e8,1);
            }
            if (0xf < local_b0) {
              pvVar15 = (void *)CONCAT71(uStack_c7,local_c8);
              pvVar14 = pvVar15;
              if ((0xfff < local_b0 + 1) &&
                 (pvVar14 = *(void **)((longlong)pvVar15 + -8),
                 0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14))))
              goto LAB_140419d14;
              thunk_FUN_140e3676c(pvVar14);
            }
            local_b8 = 0;
            local_b0 = 0xf;
            local_c8 = 0;
            if (0xf < (ulonglong)param_4[3]) {
              pvVar14 = (void *)*param_4;
              pvVar15 = pvVar14;
              if ((0xfff < param_4[3] + 1U) &&
                 (pvVar15 = *(void **)((longlong)pvVar14 + -8),
                 0x1f < (ulonglong)((longlong)pvVar14 + (-8 - (longlong)pvVar15))))
              goto LAB_140419d87;
              thunk_FUN_140e3676c(pvVar15);
            }
            param_4[2] = 0;
            param_4[3] = 0xf;
            *(undefined1 *)param_4 = 0;
            uVar7 = FUN_1403eb0c0((longlong)param_5);
            return uVar7 & 0xffffffffffffff00;
          }
          uVar11 = FUN_140416ba0((undefined8 *)param_2[3]);
          if (((int)uVar11 == 2) &&
             (pQVar12 = FUN_140417a90((QHashData *)(param_1 + 3),(uint *)&DAT_141ced2c0),
             *(int *)(*(longlong *)pQVar12 + 4) != 0)) {
            plVar8 = FUN_140418d70((longlong)param_1,&local_68);
            lVar5 = FUN_14019fd10(plVar8);
            pQVar12 = FUN_140417a90((QHashData *)(param_1 + 3),(uint *)&DAT_141ced2c0);
            plVar8 = (longlong *)QByteArray::toStdString((QByteArray *)pQVar12);
            local_e0[0] = (undefined8 *)FUN_140e361a4(0x78);
            if (local_e0[0] != (undefined8 *)0x0) {
              local_58 = *plVar8;
              plStack_50 = (longlong *)plVar8[1];
              local_48 = plVar8[2];
              lStack_40 = plVar8[3];
              plVar8[3] = 0xf;
              plVar8[2] = 0;
              *(undefined1 *)plVar8 = 0;
              local_a8 = (void *)*param_4;
              lStack_a0 = param_4[1];
              local_98 = param_4[2];
              uStack_90 = param_4[3];
              param_4[2] = 0;
              param_4[3] = 0xf;
              *(undefined1 *)param_4 = 0;
              puVar6 = FUN_140469180(local_e0[0],(longlong *)&local_a8,&local_58);
            }
            local_e0[0] = (undefined8 *)0x0;
            local_d0 = puVar6;
            FUN_1403b1490(lVar5,&local_d0);
            if (local_d0 != (undefined8 *)0x0) {
              thunk_FUN_140e3676c(local_d0);
            }
            FUN_1404178e0(local_e0);
            if (0xf < uStack_70) {
              pvVar15 = (void *)CONCAT71(uStack_87,local_88);
              pvVar14 = pvVar15;
              if ((0xfff < uStack_70 + 1) &&
                 (pvVar14 = *(void **)((longlong)pvVar15 + -8),
                 0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar14);
            }
            local_78 = 0;
            uStack_70 = 0xf;
            local_88 = 0;
            if (local_60 != (longlong *)0x0) {
              LOCK();
              plVar8 = local_60 + 1;
              lVar5 = *plVar8;
              *(int *)plVar8 = (int)*plVar8 + -1;
              UNLOCK();
              if ((int)lVar5 == 1) {
                (**(code **)*local_60)(local_60);
                LOCK();
                piVar1 = (int *)((longlong)local_60 + 0xc);
                iVar4 = *piVar1;
                *piVar1 = *piVar1 + -1;
                UNLOCK();
                if (iVar4 == 1) {
                  (**(code **)(*local_60 + 8))(local_60);
                }
              }
            }
            if (0xf < local_b0) {
              pvVar15 = (void *)CONCAT71(uStack_c7,local_c8);
              pvVar14 = pvVar15;
              if ((0xfff < local_b0 + 1) &&
                 (pvVar14 = *(void **)((longlong)pvVar15 + -8),
                 0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14)))) {
LAB_140419d14:
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar14);
            }
            local_b8 = 0;
            local_b0 = 0xf;
            local_c8 = 0;
            if (0xf < (ulonglong)param_4[3]) {
              pvVar14 = (void *)*param_4;
              pvVar15 = pvVar14;
              if ((0xfff < param_4[3] + 1U) &&
                 (pvVar15 = *(void **)((longlong)pvVar14 + -8),
                 0x1f < (ulonglong)((longlong)pvVar14 + (-8 - (longlong)pvVar15)))) {
LAB_140419d87:
                local_b0 = 0xf;
                local_b8 = 0;
                local_c8 = 0;
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar15);
            }
            param_4[2] = 0;
            param_4[3] = 0xf;
            *(undefined1 *)param_4 = 0;
            uVar11 = FUN_1403eb0c0((longlong)param_5);
            return CONCAT71((int7)((ulonglong)uVar11 >> 8),1);
          }
          plVar8 = FUN_140418d70((longlong)param_1,&local_58);
          lVar5 = FUN_14019fd10(plVar8);
          local_e0[0] = (undefined8 *)FUN_140e361a4(0x78);
          if (local_e0[0] != (undefined8 *)0x0) {
            local_a8 = (void *)*param_4;
            lStack_a0 = param_4[1];
            local_98 = param_4[2];
            uStack_90 = param_4[3];
            param_4[2] = 0;
            param_4[3] = 0xf;
            *(undefined1 *)param_4 = 0;
            puVar6 = FUN_140468fa0(local_e0[0],(longlong *)&local_a8);
          }
          local_e0[0] = (undefined8 *)0x0;
          local_e8 = puVar6;
          FUN_1403b1490(lVar5,&local_e8);
          if (local_e8 != (undefined8 *)0x0) {
            thunk_FUN_140e3676c(local_e8);
          }
          FUN_1404177c0(local_e0);
          plVar8 = plStack_50;
          if (plStack_50 != (longlong *)0x0) {
            LOCK();
            plVar2 = plStack_50 + 1;
            lVar5 = *plVar2;
            *(int *)plVar2 = (int)*plVar2 + -1;
            UNLOCK();
            if ((int)lVar5 == 1) {
              (**(code **)*plStack_50)(plStack_50);
              LOCK();
              piVar1 = (int *)((longlong)plVar8 + 0xc);
              iVar4 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar4 == 1) {
                (**(code **)(*plVar8 + 8))(plVar8);
              }
            }
          }
          if (0xf < local_b0) {
            pvVar15 = (void *)CONCAT71(uStack_c7,local_c8);
            pvVar14 = pvVar15;
            if ((0xfff < local_b0 + 1) &&
               (pvVar14 = *(void **)((longlong)pvVar15 + -8),
               0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14))))
            goto LAB_140419d14;
            thunk_FUN_140e3676c(pvVar14);
          }
          local_b8 = 0;
          local_b0 = 0xf;
          local_c8 = 0;
          if (0xf < (ulonglong)param_4[3]) {
            pvVar14 = (void *)*param_4;
            pvVar15 = pvVar14;
            if ((0xfff < param_4[3] + 1U) &&
               (pvVar15 = *(void **)((longlong)pvVar14 + -8),
               0x1f < (ulonglong)((longlong)pvVar14 + (-8 - (longlong)pvVar15))))
            goto LAB_140419d87;
            thunk_FUN_140e3676c(pvVar15);
          }
          param_4[2] = 0;
          param_4[3] = 0xf;
          *(undefined1 *)param_4 = 0;
          uVar11 = FUN_1403eb0c0((longlong)param_5);
          return CONCAT71((int7)((ulonglong)uVar11 >> 8),1);
        }
      }
                    // WARNING: Subroutine does not return
      FUN_140417db0();
    }
    if (param_3 != 2) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,&local_e8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"
                             ,0xe7);
      QTextStream::operator<<((QTextStream *)*puVar6,"Tried to install unkown key type");
      if (local_e8 != (undefined8 *)0x0) {
        (**(code **)*local_e8)(local_e8,1);
      }
      if (0xf < (ulonglong)param_4[3]) {
        pvVar14 = (void *)*param_4;
        pvVar15 = pvVar14;
        if ((0xfff < param_4[3] + 1U) &&
           (pvVar15 = *(void **)((longlong)pvVar14 + -8),
           0x1f < (ulonglong)((longlong)pvVar14 + (-8 - (longlong)pvVar15)))) goto LAB_140419ec6;
        thunk_FUN_140e3676c(pvVar15);
      }
      param_4[2] = 0;
      param_4[3] = 0xf;
      *(undefined1 *)param_4 = 0;
      uVar7 = (ulonglong)(*(uint *)(param_5 + 7) & 3) - 1;
      if (uVar7 == 0) {
        puVar6 = (undefined8 *)param_5[5];
      }
      else {
        puVar6 = param_5;
        if (uVar7 != 1) goto LAB_1404193cb;
      }
      uVar7 = (**(code **)param_5[6])(puVar6);
LAB_1404193cb:
      param_5[7] = 0;
      return uVar7 & 0xffffffffffffff00;
    }
    this_01 = FUN_140415a30((undefined8 *)param_2[3],(QVariant *)local_e0,7);
    bVar3 = QVariant::toBool(this_01);
    QVariant::~QVariant((QVariant *)local_e0);
    if (bVar3) {
      plVar8 = FUN_140418580((longlong)param_1,(longlong *)&local_a8,param_2,param_4);
      if (param_4 != plVar8) {
        if (0xf < (ulonglong)param_4[3]) {
          pvVar14 = (void *)*param_4;
          pvVar15 = pvVar14;
          if ((0xfff < param_4[3] + 1U) &&
             (pvVar15 = *(void **)((longlong)pvVar14 + -8),
             0x1f < (ulonglong)((longlong)pvVar14 + (-8 - (longlong)pvVar15)))) goto LAB_1404194be;
          thunk_FUN_140e3676c(pvVar15);
        }
        param_4[2] = 0;
        param_4[3] = 0xf;
        *(undefined1 *)param_4 = 0;
        lVar5 = plVar8[1];
        *param_4 = *plVar8;
        param_4[1] = lVar5;
        lVar5 = plVar8[3];
        param_4[2] = plVar8[2];
        param_4[3] = lVar5;
        plVar8[2] = 0;
        plVar8[3] = 0xf;
        *(undefined1 *)plVar8 = 0;
      }
      if (0xf < uStack_90) {
        pvVar14 = local_a8;
        if ((0xfff < uStack_90 + 1) &&
           (pvVar14 = *(void **)((longlong)local_a8 + -8),
           0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)pvVar14)))) {
LAB_1404194be:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar14);
      }
      if (param_4[2] == 0) {
        lVar5 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar5,&local_e8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"
                               ,0xd7);
        QTextStream::operator<<((QTextStream *)*puVar6,"fbe2_ca_mk failed");
        if (local_e8 != (undefined8 *)0x0) {
          (**(code **)*local_e8)(local_e8,1);
        }
        if (0xf < (ulonglong)param_4[3]) {
          pvVar14 = (void *)*param_4;
          pvVar15 = pvVar14;
          if ((0xfff < param_4[3] + 1U) &&
             (pvVar15 = *(void **)((longlong)pvVar14 + -8),
             0x1f < (ulonglong)((longlong)pvVar14 + (-8 - (longlong)pvVar15)))) goto LAB_140419ec6;
          thunk_FUN_140e3676c(pvVar15);
        }
        param_4[2] = 0;
        param_4[3] = 0xf;
        *(undefined1 *)param_4 = 0;
        uVar7 = FUN_1403eb0c0((longlong)param_5);
        return uVar7 & 0xffffffffffffff00;
      }
    }
    if (param_5 == (undefined8 *)0x0) {
LAB_140419efd:
                    // WARNING: Subroutine does not return
      FUN_140417db0();
    }
    if (((param_5[7] & 0xfffffffffffffffc) == 0) ||
       (iVar4 = __std_type_info_compare((param_5[7] & 0xfffffffffffffffc) + 8,0x14357d4b8),
       puVar16 = param_5, iVar4 != 0)) {
      puVar16 = puVar6;
    }
    if (puVar16 == (undefined8 *)0x0) goto LAB_140419efd;
    FUN_140293c50((undefined8 *)&local_88,puVar16);
    this_00 = shared_null_exref;
    this = (QMapDataBase *)*param_1;
    *param_1 = shared_null_exref;
    if (*(int *)this == 0) {
LAB_1404195f6:
      if (*(longlong *)(this + 0x10) != 0) {
        FUN_1403eddf0(*(longlong *)(this + 0x10));
        QMapDataBase::freeTree(this,*(QMapNodeBase **)(this + 0x10),8);
      }
      QMapDataBase::freeData(this);
    }
    else if (*(int *)this != -1) {
      LOCK();
      *(int *)this = *(int *)this + -1;
      UNLOCK();
      if (*(int *)this == 0) goto LAB_1404195f6;
    }
    if (*(int *)this_00 == 0) {
LAB_14041963c:
      if (*(longlong *)(this_00 + 0x10) != 0) {
        FUN_1403eddf0(*(longlong *)(this_00 + 0x10));
        QMapDataBase::freeTree((QMapDataBase *)this_00,*(QMapNodeBase **)(this_00 + 0x10),8);
      }
      QMapDataBase::freeData((QMapDataBase *)this_00);
    }
    else if (*(int *)this_00 != -1) {
      LOCK();
      iVar4 = *(int *)this_00;
      *(int *)this_00 = *(int *)this_00 + -1;
      UNLOCK();
      if (iVar4 == 1) goto LAB_14041963c;
    }
    plVar8 = FUN_140418d70((longlong)param_1,&local_68);
    lVar5 = FUN_14019fd10(plVar8);
    pQVar9 = (QByteArray *)QByteArray::fromStdString((basic_string<> *)local_e0);
    QByteArray::fromStdString((basic_string<> *)&local_d0);
    pQVar10 = (QByteArray *)QByteArray::fromHex((QByteArray *)&local_e8);
    FUN_1403a5bb0(lVar5,pQVar10,pQVar9);
    QByteArray::~QByteArray((QByteArray *)&local_e8);
    QByteArray::~QByteArray((QByteArray *)&local_d0);
    QByteArray::~QByteArray((QByteArray *)local_e0);
    if (local_60 != (longlong *)0x0) {
      LOCK();
      plVar8 = local_60 + 1;
      lVar5 = *plVar8;
      *(int *)plVar8 = (int)*plVar8 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*local_60)(local_60);
        LOCK();
        piVar1 = (int *)((longlong)local_60 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*local_60 + 8))(local_60);
        }
      }
    }
    if (0xf < uStack_70) {
      pvVar15 = (void *)CONCAT71(uStack_87,local_88);
      pvVar14 = pvVar15;
      if ((0xfff < uStack_70 + 1) &&
         (pvVar14 = *(void **)((longlong)pvVar15 + -8),
         0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    if (0xf < (ulonglong)param_4[3]) {
      pvVar14 = (void *)*param_4;
      pvVar15 = pvVar14;
      if ((0xfff < param_4[3] + 1U) &&
         (pvVar15 = *(void **)((longlong)pvVar14 + -8),
         0x1f < (ulonglong)((longlong)pvVar14 + (-8 - (longlong)pvVar15)))) {
LAB_140419ec6:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar15);
    }
    param_4[2] = 0;
    param_4[3] = 0xf;
    *(undefined1 *)param_4 = 0;
    lVar5 = FUN_1403eb0c0((longlong)param_5);
    goto LAB_140419ede;
  }
  plVar8 = FUN_140418d70((longlong)param_1,&local_58);
  lVar5 = FUN_14019fd10(plVar8);
  local_e0[0] = (undefined8 *)FUN_140e361a4(0x58);
  if (local_e0[0] != (undefined8 *)0x0) {
    local_a8 = (void *)*param_4;
    lStack_a0 = param_4[1];
    local_98 = param_4[2];
    uStack_90 = param_4[3];
    param_4[2] = 0;
    param_4[3] = 0xf;
    *(undefined1 *)param_4 = 0;
    puVar6 = FUN_140468df0(local_e0[0],(longlong *)&local_a8);
  }
  local_e0[0] = (undefined8 *)0x0;
  local_e8 = puVar6;
  FUN_1403b1490(lVar5,&local_e8);
  if (local_e8 != (undefined8 *)0x0) {
    thunk_FUN_140e3676c(local_e8);
  }
  FUN_1404176f0(local_e0);
  if (plStack_50 != (longlong *)0x0) {
    LOCK();
    plVar8 = plStack_50 + 1;
    lVar5 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plStack_50)(plStack_50);
      LOCK();
      piVar1 = (int *)((longlong)plStack_50 + 0xc);
      iVar4 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*plStack_50 + 8))(plStack_50);
      }
    }
  }
  if (0xf < (ulonglong)param_4[3]) {
    pvVar14 = (void *)*param_4;
    pvVar15 = pvVar14;
    if ((0xfff < param_4[3] + 1U) &&
       (pvVar15 = *(void **)((longlong)pvVar14 + -8),
       0x1f < (ulonglong)((longlong)pvVar14 + (-8 - (longlong)pvVar15)))) goto LAB_140419ec6;
    thunk_FUN_140e3676c(pvVar15);
  }
  param_4[2] = 0;
  param_4[3] = 0xf;
  *(undefined1 *)param_4 = 0;
  lVar5 = (ulonglong)(*(uint *)(param_5 + 7) & 3) - 1;
  if (lVar5 == 0) {
    puVar6 = (undefined8 *)param_5[5];
LAB_140419ed1:
    lVar5 = (**(code **)param_5[6])(puVar6);
  }
  else {
    puVar6 = param_5;
    if (lVar5 == 1) goto LAB_140419ed1;
  }
  param_5[7] = 0;
LAB_140419ede:
  return CONCAT71((int7)((ulonglong)lVar5 >> 8),1);
}

/* [VA: 0x140448050 | MOBILeditForensic.exe.c:707456] */
undefined8 * FUN_140448050(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::CAndroidDecryptOperations::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[1] = *param_2;
  param_1[2] = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[3] = *param_3;
  param_1[4] = param_3[1];
  *param_3 = 0;
  param_3[1] = 0;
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
  }
  plVar4 = (longlong *)param_3[1];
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
  }
  return param_1;
}

/* [VA: 0x140448140 | MOBILeditForensic.exe.c:707521] */
void FUN_140448140(undefined8 *param_1)

{
  if (*(char *)(param_1 + 1) != '\0') {
    CRYPTO_free(*(undefined8 *)*param_1,
                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                ,0x114);
  }
  return;
}

/* [VA: 0x140448170 | MOBILeditForensic.exe.c:707534] */
void FUN_140448170(undefined8 *param_1)

{
  if (param_1[1] != 0) {
    (*(code *)*param_1)();
  }
  return;
}

/* [VA: 0x140448190 | MOBILeditForensic.exe.c:707545] */
void FUN_140448190(undefined8 *param_1)

{
  if (param_1[1] != 0) {
    (*(code *)*param_1)();
  }
  return;
}

/* [VA: 0x1404481d0 | MOBILeditForensic.exe.c:707556] */
void FUN_1404481d0(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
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
  return;
}

/* [VA: 0x140448230 | MOBILeditForensic.exe.c:707581] */
void FUN_140448230(longlong param_1)

{
  void *pvVar1;
  longlong *plVar2;
  void *pvVar3;
  
  if (0xf < *(ulonglong *)(param_1 + 0x80)) {
    pvVar1 = *(void **)(param_1 + 0x68);
    pvVar3 = pvVar1;
    if (0xfff < *(ulonglong *)(param_1 + 0x80) + 1) {
      pvVar3 = *(void **)((longlong)pvVar1 + -8);
      if (0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar3))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)(param_1 + 0x78) = 0;
  *(undefined8 *)(param_1 + 0x80) = 0xf;
  *(undefined1 *)(param_1 + 0x68) = 0;
  plVar2 = *(longlong **)(param_1 + 0x48);
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != (longlong *)(param_1 + 0x10));
    *(undefined8 *)(param_1 + 0x48) = 0;
  }
  return;
}

/* [VA: 0x1404482c0 | MOBILeditForensic.exe.c:707613] */
void * FUN_1404482c0(void *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)((longlong)param_1 + 0x20);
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
  }
  plVar4 = *(longlong **)((longlong)param_1 + 0x10);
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
  }
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140448370 | MOBILeditForensic.exe.c:707668] */
void * FUN_140448370(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1404483a0 | MOBILeditForensic.exe.c:707679] */
undefined8 * FUN_1404483a0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}

/* [VA: 0x1404483c0 | MOBILeditForensic.exe.c:707689] */
void FUN_1404483c0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}

/* [VA: 0x1404483d0 | MOBILeditForensic.exe.c:707701] */
void FUN_1404483d0(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if ((char)param_1[0xc] != -1) {
    if ((char)param_1[0xc] != '\0') {
      FUN_1403eaf50(param_1);
      return;
    }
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

/* [VA: 0x140448450 | MOBILeditForensic.exe.c:707732] */
void FUN_140448450(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                  undefined8 param_5)

{
                    // WARNING: Could not recover jumptable at 0x00014044846e. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(param_1 + 8))(param_2,param_3,param_4,param_5);
  return;
}

/* [VA: 0x140448480 | MOBILeditForensic.exe.c:707744] */
longlong FUN_140448480(longlong param_1)

{
  return param_1 + 8;
}

/* [VA: 0x140448490 | MOBILeditForensic.exe.c:707752] */
undefined8 * FUN_140448490(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}

/* [VA: 0x1404484b0 | MOBILeditForensic.exe.c:707762] */
TypeDescriptor * FUN_1404484b0(void)

{
  return &.P6A_NAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBVCKeyParameters@keymaster@support@androidDecrypt@@0AEAV01@@Z
          ::RTTI_Type_Descriptor;
}

/* [VA: 0x1404484c0 | MOBILeditForensic.exe.c:707771] */
ulonglong FUN_1404484c0(undefined8 param_1,undefined8 *param_2,longlong *param_3,undefined8 *param_4
                       ,longlong *param_5)

{
  char cVar1;
  undefined8 *puVar2;
  bool bVar3;
  int iVar4;
  undefined8 *puVar5;
  undefined7 extraout_var;
  ulonglong extraout_RAX;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  undefined8 *local_res18 [2];
  
  puVar7 = (undefined8 *)((undefined8 *)*param_3)[1];
  cVar1 = *(char *)((longlong)puVar7 + 0x19);
  puVar2 = (undefined8 *)*param_3;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar7 + 4) < 0x10000002) {
      puVar5 = (undefined8 *)puVar7[2];
      puVar7 = puVar2;
    }
    else {
      puVar5 = (undefined8 *)*puVar7;
    }
    puVar2 = puVar7;
    puVar7 = puVar5;
    cVar1 = *(char *)((longlong)puVar5 + 0x19);
  }
  if ((*(char *)((longlong)puVar2 + 0x19) == '\0') && (*(uint *)(puVar2 + 4) < 0x10000003)) {
    iVar4 = FUN_140431960(param_3,0x10000002);
    if (iVar4 == 1) {
      if (*(char *)(param_2 + 0xc) == '\x01') {
        FUN_140448f30(param_2,param_3,param_4,param_5);
        return extraout_RAX;
      }
    }
    else {
      if (iVar4 != 0x20) goto LAB_14044857e;
      if (*(char *)(param_2 + 0xc) == '\0') {
        bVar3 = FUN_1404485f0(param_2,param_3,param_4,param_5);
        return CONCAT71(extraout_var,bVar3);
      }
    }
                    // WARNING: Subroutine does not return
    FUN_1401ea010();
  }
LAB_14044857e:
  lVar6 = FUN_1400e1f80();
  puVar7 = FUN_140565240(lVar6,local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                         ,0x9d);
  pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Algorithm not implemented");
  if (local_res18[0] != (undefined8 *)0x0) {
    pQVar8 = (QTextStream *)(**(code **)*local_res18[0])(local_res18[0],1);
  }
  return (ulonglong)pQVar8 & 0xffffffffffffff00;
}

/* [VA: 0x1404485f0 | MOBILeditForensic.exe.c:707834] */
// WARNING: Type propagation algorithm not settling

bool FUN_1404485f0(undefined8 *param_1,longlong *param_2,undefined8 *param_3,longlong *param_4)

{
  char cVar1;
  char cVar2;
  ulonglong uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  longlong lVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  undefined8 *******pppppppuVar12;
  undefined8 *******pppppppuVar13;
  void *pvVar14;
  undefined8 *puVar15;
  undefined8 *******pppppppuVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  undefined8 *******pppppppuVar19;
  bool bVar20;
  undefined4 local_res10;
  undefined4 uStackX_14;
  undefined8 *******local_108;
  undefined8 uStack_100;
  undefined8 *local_f8;
  ulonglong local_f0;
  undefined8 *******local_e8;
  undefined8 uStack_e0;
  undefined8 *local_d8;
  ulonglong uStack_d0;
  undefined8 *******local_c8;
  undefined8 uStack_c0;
  longlong local_b8;
  ulonglong uStack_b0;
  ulonglong local_a8;
  longlong local_a0;
  ulonglong local_98;
  undefined8 *local_90;
  void *local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  ulonglong uStack_70;
  undefined8 *******local_68 [2];
  ulonglong local_58;
  ulonglong local_50;
  
  local_res10 = 0;
  puVar8 = (undefined8 *)*param_2;
  puVar11 = (undefined8 *)puVar8[1];
  cVar1 = *(char *)((longlong)puVar11 + 0x19);
  puVar10 = puVar8;
  puVar15 = puVar11;
  cVar2 = cVar1;
  while (cVar2 == '\0') {
    if (*(uint *)(puVar15 + 4) < 0x20000004) {
      puVar7 = (undefined8 *)puVar15[2];
      puVar15 = puVar10;
    }
    else {
      puVar7 = (undefined8 *)*puVar15;
    }
    puVar10 = puVar15;
    puVar15 = puVar7;
    cVar2 = *(char *)((longlong)puVar7 + 0x19);
  }
  if (((*(char *)((longlong)puVar10 + 0x19) == '\0') && (*(uint *)(puVar10 + 4) < 0x20000005)) &&
     (iVar4 = FUN_140431ad0(param_2,0x20000004), iVar4 != 1)) {
    if (iVar4 == 2) {
      while (cVar1 == '\0') {
        if (*(uint *)(puVar11 + 4) < 0x900003e9) {
          puVar10 = (undefined8 *)puVar11[2];
          puVar11 = puVar8;
        }
        else {
          puVar10 = (undefined8 *)*puVar11;
        }
        puVar8 = puVar11;
        puVar11 = puVar10;
        cVar1 = *(char *)((longlong)puVar10 + 0x19);
      }
      if ((*(char *)((longlong)puVar8 + 0x19) == '\0') && (*(uint *)(puVar8 + 4) < 0x900003ea)) {
        puVar11 = FUN_14047f110(param_2,0x900003e9);
        puVar8 = (undefined8 *)((undefined8 *)*param_2)[1];
        cVar2 = *(char *)((longlong)puVar8 + 0x19);
        puVar10 = (undefined8 *)*param_2;
        while (cVar2 == '\0') {
          if (*(uint *)(puVar8 + 4) < 0x20000006) {
            puVar15 = (undefined8 *)puVar8[2];
            puVar8 = puVar10;
          }
          else {
            puVar15 = (undefined8 *)*puVar8;
          }
          puVar10 = puVar8;
          puVar8 = puVar15;
          cVar2 = *(char *)((longlong)puVar15 + 0x19);
        }
        if ((*(char *)((longlong)puVar10 + 0x19) == '\0') && (*(uint *)(puVar10 + 4) < 0x20000007))
        {
          iVar4 = FUN_140431c40(param_2,0x20000006);
        }
        else {
          iVar4 = 1;
        }
        if (0xf < (ulonglong)puVar11[3]) {
          puVar11 = (undefined8 *)*puVar11;
        }
        puVar8 = param_1;
        if (0xf < (ulonglong)param_1[3]) {
          puVar8 = (undefined8 *)*param_1;
        }
        lVar9 = param_1[2];
        puVar10 = param_3;
        if (0xf < (ulonglong)param_3[3]) {
          puVar10 = (undefined8 *)*param_3;
        }
        uVar17 = param_3[2];
        uStack_100 = 0;
        local_f8 = (undefined8 *)0x0;
        local_f0 = 0xf;
        local_108 = (undefined8 *******)0x0;
        local_res10 = 1;
        puVar15 = (undefined8 *)((ulonglong)(iVar4 != 1) * 0x10 + uVar17);
        if (puVar15 == (undefined8 *)0x0) {
                    // WARNING: Ignoring partial resolution of indirect
          local_108._0_1_ = 0;
          local_f8 = puVar15;
        }
        else if (&DAT_0000000f < puVar15) {
          FUN_14030e3d0(&local_108,(ulonglong)puVar15,1,(size_t)puVar15,'\0');
        }
        else {
          local_f8 = puVar15;
          memset(&local_108,0,(size_t)puVar15);
          *(undefined1 *)((longlong)&local_108 + (longlong)puVar15) = 0;
        }
        pppppppuVar13 = &local_108;
        if (0xf < local_f0) {
          pppppppuVar13 = local_108;
        }
        puVar8 = (undefined8 *)
                 FUN_1405db000(1,puVar10,uVar17,puVar8,lVar9,pppppppuVar13,local_f8,puVar11,
                               iVar4 != 1);
        if (local_f8 < puVar8) {
          uVar17 = (longlong)puVar8 - (longlong)local_f8;
          if (local_f0 - (longlong)local_f8 < uVar17) {
            FUN_14030e3d0(&local_108,uVar17,(ulonglong)(byte)local_res10,uVar17,'\0');
          }
          else {
            pppppppuVar13 = &local_108;
            if (0xf < local_f0) {
              pppppppuVar13 = local_108;
            }
            pvVar14 = (void *)((longlong)pppppppuVar13 + (longlong)local_f8);
            local_f8 = puVar8;
            memset(pvVar14,0,uVar17);
            *(undefined1 *)((longlong)pvVar14 + uVar17) = 0;
          }
        }
        else {
          pppppppuVar13 = &local_108;
          if (0xf < local_f0) {
            pppppppuVar13 = local_108;
          }
          local_f8 = puVar8;
          *(undefined1 *)((longlong)pppppppuVar13 + (longlong)puVar8) = 0;
        }
        FUN_14030e920(param_4,(longlong *)&local_108);
        if (0xf < local_f0) {
          pppppppuVar13 = local_108;
          if ((0xfff < local_f0 + 1) &&
             (pppppppuVar13 = (undefined8 *******)local_108[-1],
             0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pppppppuVar13);
        }
        return param_4[2] != 0;
      }
      lVar9 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar9,(undefined8 *)&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                             ,0xbf);
      QTextStream::operator<<((QTextStream *)*puVar8,"Invalid params for CBC mode");
      goto LAB_140448ee5;
    }
    if ((iVar4 != 3) && (puVar10 = puVar8, puVar15 = puVar11, cVar2 = cVar1, iVar4 == 0x20)) {
      while (cVar2 == '\0') {
        if (*(uint *)(puVar15 + 4) < 0x900003e9) {
          puVar7 = (undefined8 *)puVar15[2];
          puVar15 = puVar10;
        }
        else {
          puVar7 = (undefined8 *)*puVar15;
        }
        puVar10 = puVar15;
        puVar15 = puVar7;
        cVar2 = *(char *)((longlong)puVar7 + 0x19);
      }
      if ((*(char *)((longlong)puVar10 + 0x19) == '\0') && (*(uint *)(puVar10 + 4) < 0x900003ea)) {
        while (cVar1 == '\0') {
          if (*(uint *)(puVar11 + 4) < 0x300003eb) {
            puVar10 = (undefined8 *)puVar11[2];
            puVar11 = puVar8;
          }
          else {
            puVar10 = (undefined8 *)*puVar11;
          }
          puVar8 = puVar11;
          puVar11 = puVar10;
          cVar1 = *(char *)((longlong)puVar10 + 0x19);
        }
        if ((*(char *)((longlong)puVar8 + 0x19) == '\0') && (*(uint *)(puVar8 + 4) < 0x300003ec)) {
          uStack_80 = 0;
          local_78 = 0;
          uStack_70 = 0xf;
          local_88 = (void *)0x0;
          FUN_14047ec80(param_2,local_68,0x900003e8,&local_88);
          if (0xf < uStack_70) {
            pvVar14 = local_88;
            if ((0xfff < uStack_70 + 1) &&
               (pvVar14 = *(void **)((longlong)local_88 + -8),
               0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar14);
          }
          local_78 = 0;
          uStack_70 = 0xf;
          local_88 = (void *)((ulonglong)local_88 & 0xffffffffffffff00);
          puVar8 = FUN_14047f110(param_2,0x900003e9);
          uVar5 = FUN_140447c40(param_2,0x300003eb);
          uVar17 = (ulonglong)(uVar5 >> 3);
          lVar9 = FUN_1404417e0(param_2,0x30000008);
          if (((char)lVar9 == '\0') ||
             (uVar6 = FUN_140447c40(param_2,0x30000008), uVar6 <= (uVar5 >> 3) * 8)) {
            pppppppuVar13 = local_68;
            if (0xf < local_50) {
              pppppppuVar13 = local_68[0];
            }
            local_a8 = local_58;
            local_c8 = (undefined8 *******)0x0;
            uStack_c0 = 0;
            local_b8 = 0;
            uStack_b0 = 0;
            if ((ulonglong)param_3[2] < param_3[2] - uVar17) {
                    // WARNING: Subroutine does not return
              FUN_140313790();
            }
            puVar11 = param_3;
            if (0xf < (ulonglong)param_3[3]) {
              puVar11 = (undefined8 *)*param_3;
            }
            FUN_1400ff800(&local_c8,(void *)((longlong)puVar11 + (param_3[2] - uVar17)),uVar17);
            pppppppuVar19 = &local_c8;
            if (0xf < uStack_b0) {
              pppppppuVar19 = local_c8;
            }
            local_a0 = local_b8;
            puVar11 = puVar8;
            if (0xf < (ulonglong)puVar8[3]) {
              puVar11 = (undefined8 *)*puVar8;
            }
            local_98 = puVar8[2];
            puVar8 = param_1;
            if (0xf < (ulonglong)param_1[3]) {
              puVar8 = (undefined8 *)*param_1;
            }
            local_90 = (undefined8 *)param_1[2];
            uVar3 = param_3[2];
            local_e8 = (undefined8 *******)0x0;
            uStack_e0 = 0;
            local_d8 = (undefined8 *)0x0;
            uStack_d0 = 0;
            uVar18 = uVar3 - uVar17;
            if (uVar3 < uVar3 - uVar17) {
              uVar18 = uVar3;
            }
            if (0xf < (ulonglong)param_3[3]) {
              param_3 = (undefined8 *)*param_3;
            }
            FUN_1400ff800(&local_e8,param_3,uVar18);
            puVar10 = local_d8;
            pppppppuVar16 = &local_e8;
            if (0xf < uStack_d0) {
              pppppppuVar16 = local_e8;
            }
            uStack_100 = 0;
            local_f8 = (undefined8 *)0x0;
            local_f0 = 0xf;
            local_108 = (undefined8 *******)0x0;
            local_res10 = 0xe;
            if (local_d8 == (undefined8 *)0x0) {
              local_f8 = local_d8;
                    // WARNING: Ignoring partial resolution of indirect
              local_108._0_1_ = 0;
            }
            else if (&DAT_0000000f < local_d8) {
              FUN_14030e3d0(&local_108,(ulonglong)local_d8,0xe,(size_t)local_d8,'\0');
            }
            else {
              local_f8 = local_d8;
              memset(&local_108,0,(size_t)local_d8);
              *(undefined1 *)((longlong)&local_108 + (longlong)puVar10) = 0;
            }
            pppppppuVar12 = &local_108;
            if (0xf < local_f0) {
              pppppppuVar12 = local_108;
            }
            puVar8 = (undefined8 *)
                     FUN_1405db0c0(0,pppppppuVar16,puVar10,puVar8,local_90,pppppppuVar12,local_f8,
                                   (longlong)puVar11,local_98,(longlong)pppppppuVar19,local_a0,
                                   (longlong)pppppppuVar13,local_a8);
            if (local_f8 < puVar8) {
              uVar17 = (longlong)puVar8 - (longlong)local_f8;
              if (local_f0 - (longlong)local_f8 < uVar17) {
                FUN_14030e3d0(&local_108,uVar17,(ulonglong)(byte)local_res10,uVar17,'\0');
              }
              else {
                pppppppuVar13 = &local_108;
                if (0xf < local_f0) {
                  pppppppuVar13 = local_108;
                }
                pvVar14 = (void *)((longlong)pppppppuVar13 + (longlong)local_f8);
                local_f8 = puVar8;
                memset(pvVar14,0,uVar17);
                *(undefined1 *)(uVar17 + (longlong)pvVar14) = 0;
              }
            }
            else {
              pppppppuVar13 = &local_108;
              if (0xf < local_f0) {
                pppppppuVar13 = local_108;
              }
              local_f8 = puVar8;
              *(undefined1 *)((longlong)pppppppuVar13 + (longlong)puVar8) = 0;
            }
            FUN_14030e920(param_4,(longlong *)&local_108);
            if (0xf < local_f0) {
              pppppppuVar13 = local_108;
              if ((0xfff < local_f0 + 1) &&
                 (pppppppuVar13 = (undefined8 *******)local_108[-1],
                 0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pppppppuVar13);
            }
            local_f8 = (undefined8 *)0x0;
            local_f0 = 0xf;
            local_108 = (undefined8 *******)((ulonglong)local_108 & 0xffffffffffffff00);
            if (0xf < uStack_d0) {
              pppppppuVar13 = local_e8;
              if ((0xfff < uStack_d0 + 1) &&
                 (pppppppuVar13 = (undefined8 *******)local_e8[-1],
                 0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pppppppuVar13);
            }
            local_d8 = (undefined8 *)0x0;
            uStack_d0 = 0xf;
            local_e8 = (undefined8 *******)((ulonglong)local_e8 & 0xffffffffffffff00);
            if (0xf < uStack_b0) {
              pppppppuVar13 = local_c8;
              if ((0xfff < uStack_b0 + 1) &&
                 (pppppppuVar13 = (undefined8 *******)local_c8[-1],
                 0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pppppppuVar13);
            }
            bVar20 = param_4[2] != 0;
          }
          else {
            lVar9 = FUN_1400e1f80();
            puVar8 = FUN_140565240(lVar9,(undefined8 *)&local_res10,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                                   ,0xb5);
            QTextStream::operator<<((QTextStream *)*puVar8,"Invalid GCM tag length");
            puVar8 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
            if (puVar8 != (undefined8 *)0x0) {
              (**(code **)*puVar8)(puVar8,1);
            }
            bVar20 = false;
          }
          if (local_50 < 0x10) {
            return bVar20;
          }
          pppppppuVar13 = local_68[0];
          if ((0xfff < local_50 + 1) &&
             (pppppppuVar13 = (undefined8 *******)local_68[0][-1],
             0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pppppppuVar13);
          return bVar20;
        }
      }
      lVar9 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar9,(undefined8 *)&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                             ,0xab);
      QTextStream::operator<<((QTextStream *)*puVar8,"Invalid params for GCM mode");
      goto LAB_140448ee5;
    }
  }
  lVar9 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar9,(undefined8 *)&local_res10,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                         ,0xcd);
  QTextStream::operator<<((QTextStream *)*puVar8,"Unsupported block mode");
LAB_140448ee5:
  puVar8 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
  if (puVar8 != (undefined8 *)0x0) {
    (**(code **)*puVar8)(puVar8,1);
  }
  return false;
}

/* [VA: 0x140448f30 | MOBILeditForensic.exe.c:708266] */
ulonglong FUN_140448f30(undefined8 *param_1,longlong *param_2,undefined8 *param_3,longlong *param_4)

{
  char cVar1;
  undefined8 *puVar2;
  bool bVar3;
  int iVar4;
  undefined8 *puVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined8 *puVar10;
  longlong *plVar11;
  ulonglong unaff_RBX;
  undefined4 uVar12;
  undefined8 *local_res10;
  
  puVar10 = (undefined8 *)((undefined8 *)*param_2)[1];
  cVar1 = *(char *)((longlong)puVar10 + 0x19);
  puVar2 = (undefined8 *)*param_2;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar10 + 4) < 0x20000006) {
      puVar5 = (undefined8 *)puVar10[2];
      puVar10 = puVar2;
    }
    else {
      puVar5 = (undefined8 *)*puVar10;
    }
    puVar2 = puVar10;
    puVar10 = puVar5;
    cVar1 = *(char *)((longlong)puVar5 + 0x19);
  }
  if ((*(char *)((longlong)puVar2 + 0x19) == '\0') && (*(uint *)(puVar2 + 4) < 0x20000007)) {
    lVar6 = RSA_new();
    plVar11 = param_1 + 8;
    if (0xf < (ulonglong)param_1[0xb]) {
      plVar11 = (longlong *)*plVar11;
    }
    BN_bin2bn(plVar11,*(undefined4 *)(param_1 + 10),0);
    plVar11 = param_1 + 4;
    if (0xf < (ulonglong)param_1[7]) {
      plVar11 = (longlong *)*plVar11;
    }
    uVar7 = BN_bin2bn(plVar11,*(undefined4 *)(param_1 + 6),0);
    puVar10 = param_1 + 2;
    if (0xf < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    uVar8 = BN_bin2bn(param_1,*(undefined4 *)puVar10,0);
    RSA_set0_key(lVar6,uVar8,uVar7);
    if (lVar6 != 0) {
      iVar4 = FUN_140431c40(param_2,0x20000006);
      if (iVar4 == 1) {
        uVar12 = 3;
      }
      else if (iVar4 == 2) {
        uVar12 = 4;
      }
      else if (iVar4 == 3) {
        uVar12 = 6;
      }
      else if ((iVar4 == 4) || (iVar4 == 5)) {
        uVar12 = 1;
      }
      else {
        uVar12 = 0;
      }
      bVar3 = FUN_1405e0ee0(lVar6,param_3,param_4,uVar12);
      if ((!bVar3) || (param_4[2] == 0)) {
        lVar9 = FUN_1400e1f80();
        puVar10 = FUN_140565240(lVar9,&local_res10,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                                ,0xf9);
        QTextStream::operator<<((QTextStream *)*puVar10,"RSA decrypt failed");
        if (local_res10 != (undefined8 *)0x0) {
          (**(code **)*local_res10)(local_res10,1);
        }
      }
    }
    if (lVar6 != 0) {
      RSA_free(lVar6);
    }
  }
  else {
    lVar6 = FUN_1400e1f80();
    puVar10 = FUN_140565240(lVar6,&local_res10,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                            ,0xea);
    QTextStream::operator<<((QTextStream *)*puVar10,"Invalid params for RSA decrypt");
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
  }
  return unaff_RBX;
}

/* [VA: 0x140449150 | MOBILeditForensic.exe.c:708365] */
undefined8 FUN_140449150(longlong param_1,undefined8 param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  
  uVar1 = FUN_140418a50(*(longlong **)(param_1 + 8));
  *param_3 = uVar1;
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}

/* [VA: 0x140449180 | MOBILeditForensic.exe.c:708377] */
ulonglong FUN_140449180(longlong param_1,int param_2,undefined8 *param_3,longlong *param_4,
                       longlong *param_5,undefined8 param_6,longlong *param_7,longlong *param_8)

{
  byte extraout_AL;
  byte bVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  ulonglong uVar5;
  undefined1 local_res10 [8];
  undefined8 *local_68 [2];
  longlong *local_58;
  undefined1 *puStack_50;
  longlong local_48 [3];
  longlong local_30 [2];
  longlong local_20 [2];
  undefined1 local_10 [8];
  
  if (param_2 == 1) {
    puVar3 = param_3;
    FUN_140435ac0(local_30,param_4,param_3,param_4);
    FUN_140435ac0(local_20,param_5,puVar3,param_4);
    local_58 = local_30;
    puStack_50 = local_10;
    FUN_140435910(local_48,(longlong *)&local_58,local_res10,param_4);
    FUN_14047e130((longlong *)local_68,local_48);
    uVar5 = FUN_140449390(param_1,param_3,(longlong *)local_68,param_6,param_7,param_8);
    bVar1 = (byte)uVar5;
    FUN_1403e9060(local_68,local_68,(longlong *)local_68[0][1]);
    thunk_FUN_140e3676c(local_68[0]);
    FUN_14043e540(local_48);
  }
  else {
    if (param_2 != 2) {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,local_68,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                             ,0x55);
      pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"Unsupported purpose.");
      if (local_68[0] != (undefined8 *)0x0) {
        pQVar4 = (QTextStream *)(**(code **)*local_68[0])(local_68[0],1);
      }
      return (ulonglong)pQVar4 & 0xffffffffffffff00;
    }
    puVar3 = param_3;
    FUN_140435ac0(local_30,param_4,param_3,param_4);
    FUN_140435ac0(local_20,param_5,puVar3,param_4);
    local_58 = local_30;
    puStack_50 = local_10;
    FUN_140435910(local_48,(longlong *)&local_58,local_res10,param_4);
    FUN_14047e130((longlong *)local_68,local_48);
    FUN_140449d10(param_1,param_3,(longlong *)local_68,param_6,param_7,param_8);
    FUN_1403e9060(local_68,local_68,(longlong *)local_68[0][1]);
    thunk_FUN_140e3676c(local_68[0]);
    FUN_14043e540(local_48);
    bVar1 = extraout_AL;
  }
  _eh_vector_destructor_iterator_(local_30,0x10,2,FUN_1403ea8e0);
  return (ulonglong)bVar1;
}

/* [VA: 0x140449390 | MOBILeditForensic.exe.c:708441] */
ulonglong FUN_140449390(longlong param_1,undefined8 *param_2,longlong *param_3,undefined8 param_4,
                       undefined8 *param_5,longlong *param_6)

{
  char cVar1;
  char cVar2;
  byte extraout_AL;
  int iVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *pQVar7;
  ulonglong uVar8;
  undefined8 *puVar9;
  uint uVar10;
  undefined8 *puVar11;
  undefined8 ******ppppppuVar12;
  undefined8 *puVar13;
  bool bVar14;
  undefined8 *local_res10;
  undefined8 *local_98;
  undefined8 *local_90;
  undefined8 ******local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  ulonglong local_70;
  char local_28;
  
  if ((param_2[2] == 0) || (param_3[1] == 0)) {
LAB_1404494f5:
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                           ,0x88);
    pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Invalid params for keymaster decrypt");
    if (local_res10 != (undefined8 *)0x0) {
      pQVar7 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
    }
    return (ulonglong)pQVar7 & 0xffffffffffffff00;
  }
  puVar6 = (undefined8 *)*param_3;
  puVar13 = (undefined8 *)puVar6[1];
  cVar1 = *(char *)((longlong)puVar13 + 0x19);
  puVar9 = puVar6;
  puVar4 = puVar13;
  cVar2 = cVar1;
  while (cVar2 == '\0') {
    if (*(uint *)(puVar4 + 4) < 0x20000001) {
      puVar11 = (undefined8 *)puVar4[2];
      puVar4 = puVar9;
    }
    else {
      puVar11 = (undefined8 *)*puVar4;
    }
    puVar9 = puVar4;
    puVar4 = puVar11;
    cVar2 = *(char *)((longlong)puVar11 + 0x19);
  }
  if ((*(char *)((longlong)puVar9 + 0x19) == '\0') &&
     (puVar11 = puVar6, puVar4 = puVar13, *(uint *)(puVar9 + 4) < 0x20000002)) {
    while (local_98 = puVar11, cVar1 == '\0') {
      if (*(uint *)(puVar4 + 4) < 0x20000001) {
        puVar9 = (undefined8 *)puVar4[2];
        puVar4 = local_98;
      }
      else {
        if ((*(char *)((longlong)puVar6 + 0x19) != '\0') && (0x20000001 < *(uint *)(puVar4 + 4))) {
          puVar6 = puVar4;
        }
        puVar9 = (undefined8 *)*puVar4;
      }
      puVar11 = puVar4;
      puVar4 = puVar9;
      cVar1 = *(char *)((longlong)puVar9 + 0x19);
    }
    if (*(char *)((longlong)puVar6 + 0x19) == '\0') {
      puVar13 = (undefined8 *)*puVar6;
    }
    cVar2 = *(char *)((longlong)puVar13 + 0x19);
    local_90 = puVar6;
    while (cVar2 == '\0') {
      if (*(uint *)(puVar13 + 4) < 0x20000002) {
        puVar6 = (undefined8 *)puVar13[2];
      }
      else {
        puVar6 = (undefined8 *)*puVar13;
        local_90 = puVar13;
      }
      puVar13 = puVar6;
      cVar2 = *(char *)((longlong)puVar6 + 0x19);
    }
    if (local_98 != local_90) {
      do {
        uVar10 = *(uint *)(local_98 + 5) & 0xf0000000;
        if (uVar10 < 0x50000001) {
          if (uVar10 == 0x50000000) goto LAB_1404494d6;
          if ((uVar10 + 0xf0000000 & 0xcfffffff) == 0) {
            bVar14 = *(int *)(local_98 + 6) == 1;
            goto LAB_1404494de;
          }
        }
        else {
          if (uVar10 != 0x60000000) {
            if (uVar10 == 0x70000000) goto LAB_14044955a;
            if (uVar10 != 0xa0000000) goto LAB_1404494e2;
          }
LAB_1404494d6:
          bVar14 = local_98[6] == 0;
LAB_1404494de:
          if (bVar14) goto LAB_14044955a;
        }
LAB_1404494e2:
        FUN_140437e10((longlong *)&local_98);
      } while (local_98 != local_90);
    }
    goto LAB_1404494f5;
  }
LAB_14044955a:
  uStack_80 = 0;
  local_78 = 0;
  local_70 = 0xf;
  local_88 = (undefined8 ******)0x0;
  local_28 = '\0';
  uVar8 = FUN_1404496f0(param_1,param_2,param_3,&local_88,param_5);
  if ((char)uVar8 != '\0') {
    puVar6 = (undefined8 *)((undefined8 *)*param_3)[1];
    cVar2 = *(char *)((longlong)puVar6 + 0x19);
    puVar13 = (undefined8 *)*param_3;
    while (cVar2 == '\0') {
      if (*(uint *)(puVar6 + 4) < 0x10000002) {
        puVar9 = (undefined8 *)puVar6[2];
        puVar6 = puVar13;
      }
      else {
        puVar9 = (undefined8 *)*puVar6;
      }
      puVar13 = puVar6;
      puVar6 = puVar9;
      cVar2 = *(char *)((longlong)puVar9 + 0x19);
    }
    if ((*(char *)((longlong)puVar13 + 0x19) == '\0') && (*(uint *)(puVar13 + 4) < 0x10000003)) {
      iVar3 = FUN_140431960(param_3,0x10000002);
      if (iVar3 == 1) {
        if (local_28 != '\x01') {
LAB_1404496df:
                    // WARNING: Subroutine does not return
          FUN_1401ea010();
        }
        FUN_140448f30(&local_88,param_3,param_5,param_6);
        uVar8 = (ulonglong)extraout_AL;
        goto LAB_140449677;
      }
      if (iVar3 == 0x20) {
        if (local_28 != '\0') goto LAB_1404496df;
        bVar14 = FUN_1404485f0(&local_88,param_3,param_5,param_6);
        uVar8 = (ulonglong)bVar14;
        goto LAB_140449677;
      }
    }
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                           ,0x9d);
    QTextStream::operator<<((QTextStream *)*puVar6,"Algorithm not implemented");
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
  }
  uVar8 = 0;
LAB_140449677:
  if (local_28 == -1) {
    return uVar8;
  }
  if (local_28 != '\0') {
    FUN_1403eaf50((longlong *)&local_88);
    return uVar8;
  }
  if (local_70 < 0x10) {
    return uVar8;
  }
  ppppppuVar12 = local_88;
  if ((0xfff < local_70 + 1) &&
     (ppppppuVar12 = (undefined8 ******)local_88[-1],
     0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)ppppppuVar12)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(ppppppuVar12);
  return uVar8;
}

/* [VA: 0x1404496f0 | MOBILeditForensic.exe.c:708634] */
ulonglong FUN_1404496f0(longlong param_1,undefined8 *param_2,longlong *param_3,
                       undefined8 *******param_4,undefined8 *param_5)

{
  undefined8 ******ppppppuVar1;
  undefined8 ******ppppppuVar2;
  undefined8 ******ppppppuVar3;
  undefined8 *puVar4;
  char cVar5;
  int iVar6;
  undefined8 *puVar7;
  longlong lVar8;
  undefined8 *puVar9;
  undefined8 *****pppppuVar10;
  QTextStream *pQVar11;
  undefined8 ******ppppppuVar12;
  undefined8 ************ppppppppppppuVar13;
  ulonglong uVar14;
  undefined8 *******_Dst;
  undefined8 ******ppppppuVar15;
  undefined8 ******ppppppuVar16;
  undefined8 *local_res10;
  undefined8 *local_1b8;
  longlong local_1b0;
  longlong *local_1a8;
  undefined8 ***********local_1a0;
  undefined8 uStack_198;
  size_t local_190;
  ulonglong local_188;
  undefined8 ***********local_180;
  undefined8 uStack_178;
  size_t local_170;
  ulonglong local_168;
  undefined8 ***********local_160;
  undefined8 uStack_158;
  size_t local_150;
  ulonglong local_148;
  undefined8 *local_138;
  longlong local_130;
  undefined **local_128;
  code *local_120;
  undefined ***local_f0;
  undefined8 *local_e8;
  undefined8 local_e0;
  longlong *local_d8;
  undefined8 ***********local_d0;
  undefined8 uStack_c8;
  undefined8 ******local_c0;
  ulonglong local_b8;
  undefined8 ******local_a8;
  undefined8 ******ppppppuStack_a0;
  undefined8 ******local_98;
  undefined8 ******ppppppuStack_90;
  undefined8 ******local_88;
  undefined8 ******ppppppuStack_80;
  undefined8 ******local_78;
  undefined8 ******ppppppuStack_70;
  undefined8 ******local_68;
  undefined8 ******ppppppuStack_60;
  undefined8 ******local_58;
  undefined8 ******ppppppuStack_50;
  undefined8 ******local_48;
  undefined8 ******ppppppuStack_40;
  undefined8 ******local_38;
  undefined8 ******ppppppuStack_30;
  
  lVar8 = param_2[2];
  if ((lVar8 != 0) && (param_3[1] != 0)) {
    puVar9 = (undefined8 *)((undefined8 *)*param_3)[1];
    cVar5 = *(char *)((longlong)puVar9 + 0x19);
    puVar4 = (undefined8 *)*param_3;
    while (cVar5 == '\0') {
      if (*(uint *)(puVar9 + 4) < 0x10000002) {
        puVar7 = (undefined8 *)puVar9[2];
        puVar9 = puVar4;
      }
      else {
        puVar7 = (undefined8 *)*puVar9;
      }
      puVar4 = puVar9;
      puVar9 = puVar7;
      cVar5 = *(char *)((longlong)puVar7 + 0x19);
    }
    if ((*(char *)((longlong)puVar4 + 0x19) == '\0') && (*(uint *)(puVar4 + 4) < 0x10000003)) {
      iVar6 = FUN_140431960(param_3,0x10000002);
      if (iVar6 == 1) {
        if (0xf < (ulonglong)param_2[3]) {
          param_2 = (undefined8 *)*param_2;
        }
        uStack_198 = 0;
        local_190 = 0;
        local_188 = 0xf;
        local_1a0 = (undefined8 ************)0x0;
        uStack_178 = 0;
        local_170 = 0;
        local_168 = 0xf;
        local_180 = (undefined8 ************)0x0;
        uStack_158 = 0;
        local_150 = 0;
        local_148 = 0xf;
        local_160 = (undefined8 ************)0x0;
        local_1b8 = param_2;
        local_1b0 = lVar8;
        local_1a8 = param_3;
        cVar5 = (**(code **)(**(longlong **)(param_1 + 0x18) + 0x20))
                          (*(longlong **)(param_1 + 0x18),&local_1b8);
        if (cVar5 == '\0') {
          lVar8 = FUN_1400e1f80();
          puVar9 = FUN_140565240(lVar8,&local_res10,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                                 ,0x68);
          QTextStream::operator<<
                    ((QTextStream *)*puVar9,
                     "Failed getting RSA key material from keymaster key blob");
          if (local_res10 != (undefined8 *)0x0) {
            (**(code **)*local_res10)(local_res10,1);
          }
          uVar14 = 0;
        }
        else {
          if (*(char *)(param_4 + 0xc) == '\x01') {
            if ((undefined8 ************)param_4 != &local_1a0) {
              ppppppppppppuVar13 = &local_1a0;
              if (0xf < local_188) {
                ppppppppppppuVar13 = (undefined8 ************)local_1a0;
              }
              FUN_140295800((longlong *)param_4,ppppppppppppuVar13,local_190);
            }
            if ((undefined8 ************)(param_4 + 4) != &local_180) {
              ppppppppppppuVar13 = &local_180;
              if (0xf < local_168) {
                ppppppppppppuVar13 = (undefined8 ************)local_180;
              }
              FUN_140295800((longlong *)(param_4 + 4),ppppppppppppuVar13,local_170);
            }
            if ((undefined8 ************)(param_4 + 8) != &local_160) {
              ppppppppppppuVar13 = &local_160;
              if (0xf < local_148) {
                ppppppppppppuVar13 = (undefined8 ************)local_160;
              }
              FUN_140295800((longlong *)(param_4 + 8),ppppppppppppuVar13,local_150);
            }
          }
          else {
            FUN_140293c50(&local_88,&local_1a0);
            FUN_140293c50(&local_68,&local_180);
            FUN_140293c50(&local_48,&local_160);
            FUN_1404483d0((longlong *)param_4);
            *param_4 = local_88;
            param_4[1] = ppppppuStack_80;
            param_4[2] = local_78;
            param_4[3] = ppppppuStack_70;
            param_4[4] = local_68;
            param_4[5] = ppppppuStack_60;
            param_4[6] = local_58;
            param_4[7] = ppppppuStack_50;
            param_4[8] = local_48;
            param_4[9] = ppppppuStack_40;
            param_4[10] = local_38;
            param_4[0xb] = ppppppuStack_30;
            *(undefined1 *)(param_4 + 0xc) = 1;
          }
          uVar14 = 1;
        }
        FUN_1403eaf50((longlong *)&local_1a0);
        return uVar14;
      }
      if ((iVar6 == 3) || (iVar6 != 0x20)) {
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                               ,0x7e);
        pQVar11 = QTextStream::operator<<((QTextStream *)*puVar9,"Algorithm not supported");
        goto LAB_140449cca;
      }
      if (0xf < (ulonglong)param_2[3]) {
        param_2 = (undefined8 *)*param_2;
      }
      local_128 = std::_Func_impl_no_alloc<>::vftable;
      local_120 = FUN_1404485f0;
      local_f0 = &local_128;
      local_e8 = param_5;
      if (0xf < (ulonglong)param_5[3]) {
        local_e8 = (undefined8 *)*param_5;
      }
      local_e0 = param_5[2];
      uStack_c8 = 0;
      ppppppuVar15 = (undefined8 ******)0x0;
      local_c0 = (undefined8 ******)0x0;
      local_b8 = 0xf;
      local_d0 = (undefined8 ************)0x0;
      local_138 = param_2;
      local_130 = lVar8;
      local_d8 = param_3;
      cVar5 = (**(code **)(**(longlong **)(param_1 + 0x18) + 0x28))
                        (*(longlong **)(param_1 + 0x18),&local_138);
      ppppppuVar3 = local_c0;
      if (cVar5 == '\0') {
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                               ,0x73);
        QTextStream::operator<<
                  ((QTextStream *)*puVar9,"Failed getting AES key material from keymaster key blob")
        ;
        if (local_res10 != (undefined8 *)0x0) {
          (**(code **)*local_res10)(local_res10,1);
        }
        uVar14 = 0;
        goto LAB_140449a08;
      }
      if (*(char *)(param_4 + 0xc) == '\0') {
        if ((undefined8 ************)param_4 != &local_d0) {
          ppppppppppppuVar13 = &local_d0;
          if (0xf < local_b8) {
            ppppppppppppuVar13 = (undefined8 ************)local_d0;
          }
          ppppppuVar2 = param_4[3];
          if (ppppppuVar2 < local_c0) {
            ppppppuVar16 = (undefined8 ******)0x7fffffffffffffff;
            if ((undefined8 ******)0x7fffffffffffffff < local_c0) {
                    // WARNING: Subroutine does not return
              FUN_1400e7ad0();
            }
            ppppppuVar12 = (undefined8 ******)((ulonglong)local_c0 | 0xf);
            if ((ppppppuVar12 < (undefined8 ******)0x8000000000000000) &&
               (ppppppuVar2 <=
                (undefined8 ******)(0x7fffffffffffffff - ((ulonglong)ppppppuVar2 >> 1)))) {
              ppppppuVar1 = (undefined8 ******)
                            (((ulonglong)ppppppuVar2 >> 1) + (longlong)ppppppuVar2);
              ppppppuVar16 = ppppppuVar12;
              if (ppppppuVar12 < ppppppuVar1) {
                ppppppuVar16 = ppppppuVar1;
              }
              ppppppuVar12 = (undefined8 ******)((longlong)ppppppuVar16 + 1);
              if (ppppppuVar12 != (undefined8 ******)0x0) {
                if ((undefined8 ******)0xfff < ppppppuVar12) {
                  ppppppuVar15 = ppppppuVar16 + 5;
                  if (ppppppuVar15 <= ppppppuVar12) {
                    // WARNING: Subroutine does not return
                    FUN_1400eab20();
                  }
                  goto LAB_14044994a;
                }
                ppppppuVar15 = (undefined8 ******)FUN_140e361a4((size_t)ppppppuVar12);
              }
            }
            else {
              ppppppuVar15 = (undefined8 ******)&DAT_8000000000000027;
LAB_14044994a:
              pppppuVar10 = (undefined8 *****)FUN_140e361a4((size_t)ppppppuVar15);
              if (pppppuVar10 == (undefined8 *****)0x0) goto LAB_1404499bf;
              ppppppuVar15 = (undefined8 ******)((longlong)pppppuVar10 + 0x27U & 0xffffffffffffffe0)
              ;
              ppppppuVar15[-1] = pppppuVar10;
            }
            param_4[2] = ppppppuVar3;
            param_4[3] = ppppppuVar16;
            memcpy(ppppppuVar15,ppppppppppppuVar13,(size_t)ppppppuVar3);
            *(undefined1 *)((longlong)ppppppuVar15 + (longlong)ppppppuVar3) = 0;
            if (&DAT_0000000f < ppppppuVar2) {
              ppppppuVar3 = *param_4;
              ppppppuVar16 = ppppppuVar3;
              if (((undefined1 *)0xfff < (undefined1 *)((longlong)ppppppuVar2 + 1)) &&
                 (ppppppuVar16 = (undefined8 ******)ppppppuVar3[-1],
                 0x1f < (ulonglong)((longlong)ppppppuVar3 + (-8 - (longlong)ppppppuVar16)))) {
LAB_1404499bf:
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(ppppppuVar16);
            }
            *param_4 = ppppppuVar15;
          }
          else {
            _Dst = param_4;
            if (&DAT_0000000f < ppppppuVar2) {
              _Dst = (undefined8 *******)*param_4;
            }
            param_4[2] = local_c0;
            memmove(_Dst,ppppppppppppuVar13,(size_t)local_c0);
            *(undefined1 *)((longlong)ppppppuVar3 + (longlong)_Dst) = 0;
          }
        }
      }
      else {
        FUN_140293c50(&local_a8,&local_d0);
        if (*(char *)(param_4 + 0xc) != -1) {
          if (*(char *)(param_4 + 0xc) == '\0') {
            FUN_1404481d0((longlong *)param_4);
          }
          else {
            FUN_1403eaf50((longlong *)param_4);
          }
        }
        *param_4 = local_a8;
        param_4[1] = ppppppuStack_a0;
        param_4[2] = local_98;
        param_4[3] = ppppppuStack_90;
        *(undefined1 *)(param_4 + 0xc) = 0;
      }
      uVar14 = 1;
LAB_140449a08:
      if (0xf < local_b8) {
        ppppppppppppuVar13 = (undefined8 ************)local_d0;
        if ((0xfff < local_b8 + 1) &&
           (ppppppppppppuVar13 = (undefined8 ************)local_d0[-1],
           0x1f < (ulonglong)((longlong)local_d0 + (-8 - (longlong)ppppppppppppuVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppppppppppuVar13);
      }
      local_c0 = (undefined8 ******)0x0;
      local_b8 = 0xf;
      local_d0 = (undefined8 ***********)((ulonglong)local_d0 & 0xffffffffffffff00);
      if (local_f0 == (undefined ***)0x0) {
        return uVar14;
      }
      (*(code *)(*local_f0)[4])(local_f0,local_f0 != &local_128);
      return uVar14;
    }
  }
  lVar8 = FUN_1400e1f80();
  puVar9 = FUN_140565240(lVar8,&local_res10,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                         ,0x5f);
  pQVar11 = QTextStream::operator<<
                      ((QTextStream *)*puVar9,"Invalid params for keymaster extract key");
LAB_140449cca:
  if (local_res10 != (undefined8 *)0x0) {
    pQVar11 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
  }
  return (ulonglong)pQVar11 & 0xffffffffffffff00;
}

/* [VA: 0x140449d10 | MOBILeditForensic.exe.c:708972] */
ulonglong FUN_140449d10(longlong param_1,undefined8 *param_2,longlong *param_3,undefined8 param_4,
                       longlong *param_5,longlong *param_6)

{
  longlong *plVar1;
  ulonglong uVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 *******pppppppuVar8;
  undefined8 ******ppppppuVar9;
  ulonglong unaff_RBX;
  longlong *plVar10;
  undefined8 *local_138;
  longlong local_130;
  longlong **local_128;
  undefined1 local_120;
  undefined8 ******local_118 [2];
  undefined4 local_108;
  ulonglong local_100;
  undefined8 ******local_f8 [2];
  undefined4 local_e8;
  ulonglong local_e0;
  undefined8 ******local_d8 [2];
  undefined4 local_c8;
  ulonglong local_c0;
  undefined8 ******local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  ulonglong local_a0;
  undefined8 local_98 [4];
  undefined8 local_78 [4];
  char local_58;
  code *local_48;
  longlong local_40;
  code *local_38;
  longlong local_30;
  code *local_28;
  longlong local_20;
  
  plVar10 = param_5;
  if ((param_5[2] == 0) || (param_2[2] == 0)) {
    lVar3 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar3,&local_138,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                           ,0x105);
    QTextStream::operator<<((QTextStream *)*puVar7,"Invalid params for keymaster sign");
    if (local_138 == (undefined8 *)0x0) {
      return unaff_RBX;
    }
    (**(code **)*local_138)(local_138,1);
    return unaff_RBX;
  }
  uStack_b0 = 0;
  local_a8 = 0;
  local_a0 = 0xf;
  local_b8 = (undefined8 ******)0x0;
  local_58 = '\0';
  uVar2 = FUN_1404496f0(param_1,param_2,param_3,&local_b8,param_5);
  if ((char)uVar2 == '\0') goto LAB_140449fb3;
  if (local_58 != '\x01') {
                    // WARNING: Subroutine does not return
    FUN_1401ea010();
  }
  FUN_140293c50(local_118,&local_b8);
  FUN_140293c50(local_f8,local_98);
  FUN_140293c50(local_d8,local_78);
  param_5 = (longlong *)0x0;
  local_130 = 0;
  local_128 = &param_5;
  local_120 = 1;
  pppppppuVar8 = local_118;
  if (0xf < local_100) {
    pppppppuVar8 = (undefined8 *******)local_118[0];
  }
  lVar3 = BN_bin2bn(pppppppuVar8,local_108,0);
  local_48 = BN_free;
  pppppppuVar8 = local_f8;
  if (0xf < local_e0) {
    pppppppuVar8 = (undefined8 *******)local_f8[0];
  }
  local_40 = lVar3;
  lVar4 = BN_bin2bn(pppppppuVar8,local_e8,0);
  local_38 = BN_free;
  pppppppuVar8 = local_d8;
  if (0xf < local_c0) {
    pppppppuVar8 = (undefined8 *******)local_d8[0];
  }
  local_30 = lVar4;
  lVar5 = BN_bin2bn(pppppppuVar8,local_c8,0);
  local_28 = BN_free;
  local_20 = lVar5;
  if (((lVar3 == 0) || (lVar4 == 0)) || (lVar5 == 0)) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_138,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                           ,0x11f);
    QTextStream::operator<<((QTextStream *)*puVar7,"Failed converting rsa private key parts");
LAB_140449f5d:
    if (local_138 != (undefined8 *)0x0) {
      (**(code **)*local_138)(local_138,1);
    }
  }
  else {
    plVar1 = plVar10 + 2;
    if (0xf < (ulonglong)plVar10[3]) {
      plVar10 = (longlong *)*plVar10;
    }
    uVar2 = FUN_1405e1820(lVar3,lVar4,lVar5,(longlong)plVar10,(int)*plVar1,&param_5,&local_130);
    if ((((char)uVar2 == '\0') || (param_5 == (longlong *)0x0)) || (local_130 == 0)) {
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_138,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptOperations.cpp"
                             ,0x125);
      QTextStream::operator<<((QTextStream *)*puVar7,"Fail RSA sign failed");
      goto LAB_140449f5d;
    }
    plVar10 = param_6;
    if (0xf < (ulonglong)param_6[3]) {
      plVar10 = (longlong *)*param_6;
    }
    FUN_140447db0(param_6,(longlong *)&local_138,(longlong)plVar10,param_5,
                  (void *)(local_130 + (longlong)param_5));
  }
  if (lVar5 != 0) {
    BN_free(lVar5);
  }
  if (lVar4 != 0) {
    BN_free(lVar4);
  }
  if (lVar3 != 0) {
    BN_free(lVar3);
  }
  FUN_140448140(&local_128);
  FUN_1403eaf50((longlong *)local_118);
LAB_140449fb3:
  if (local_58 != -1) {
    if (local_58 == '\0') {
      if (0xf < local_a0) {
        ppppppuVar9 = local_b8;
        if ((0xfff < local_a0 + 1) &&
           (ppppppuVar9 = (undefined8 ******)local_b8[-1],
           0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)ppppppuVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppppuVar9);
      }
    }
    else {
      FUN_1403eaf50((longlong *)&local_b8);
    }
  }
  return unaff_RBX;
}

/* [VA: 0x14044a090 | MOBILeditForensic.exe.c:709132] */
undefined8 FUN_14044a090(longlong param_1,undefined8 param_2,longlong *param_3)

{
  longlong *plVar1;
  undefined8 uVar2;
  longlong local_28 [4];
  
  plVar1 = FUN_14041a3c0(*(longlong **)(param_1 + 8),local_28);
  if (param_3 != plVar1) {
    FUN_1403e4e40(param_3);
    *param_3 = *plVar1;
    param_3[1] = plVar1[1];
    param_3[2] = plVar1[2];
    *plVar1 = 0;
    plVar1[1] = 0;
    plVar1[2] = 0;
  }
  uVar2 = FUN_1403e4e40(local_28);
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

/* [VA: 0x14044a100 | MOBILeditForensic.exe.c:709155] */
void FUN_14044a100(undefined8 param_1,int param_2,longlong *param_3)

{
  QTextStream *this;
  void *pvVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QString *pQVar4;
  void *pvVar5;
  uint uVar6;
  basic_string<> local_res20 [8];
  undefined8 *local_18 [2];
  
  if (param_2 == 0) {
    uVar6 = 5;
  }
  else if (param_2 == 1) {
    uVar6 = 4;
  }
  else if (param_2 == 2) {
    uVar6 = 3;
  }
  else {
    uVar6 = 2;
  }
  lVar2 = FUN_1400e1f80();
  puVar3 = FUN_140565240(lVar2,local_18,uVar6,(char *)0x0,0);
  this = (QTextStream *)*puVar3;
  pQVar4 = (QString *)QString::fromStdString(local_res20);
  QTextStream::operator<<(this,pQVar4);
  QString::~QString((QString *)local_res20);
  if (local_18[0] != (undefined8 *)0x0) {
    (**(code **)*local_18[0])(local_18[0],1);
  }
  if (0xf < (ulonglong)param_3[3]) {
    pvVar1 = (void *)*param_3;
    pvVar5 = pvVar1;
    if ((0xfff < param_3[3] + 1U) &&
       (pvVar5 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  return;
}

/* [VA: 0x14044a240 | MOBILeditForensic.exe.c:709208] */
undefined8 FUN_14044a240(longlong param_1,undefined8 param_2,longlong *param_3,undefined8 param_4)

{
  longlong *plVar1;
  void *pvVar2;
  void *local_28 [3];
  ulonglong local_10;
  
  plVar1 = (longlong *)FUN_14041bb10(*(longlong **)(param_1 + 8),local_28,param_2,param_4);
  plVar1 = FUN_14030e920(param_3,plVar1);
  if (0xf < local_10) {
    pvVar2 = local_28[0];
    if ((0xfff < local_10 + 1) &&
       (pvVar2 = *(void **)((longlong)local_28[0] + -8),
       0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    plVar1 = (longlong *)thunk_FUN_140e3676c(pvVar2);
  }
  return CONCAT71((int7)((ulonglong)plVar1 >> 8),1);
}

/* [VA: 0x14044a320 | MOBILeditForensic.exe.c:709233] */
undefined8 * FUN_14044a320(undefined8 *param_1,void *param_2,void *param_3)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (param_2 == param_3) {
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    return param_1;
  }
  FUN_1400ff800(param_1,param_2,(longlong)param_3 - (longlong)param_2);
  return param_1;
}

/* [VA: 0x14044a3f0 | MOBILeditForensic.exe.c:709251] */
longlong * FUN_14044a3f0(longlong *param_1,longlong *param_2,longlong *param_3)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  *param_1 = *param_2;
  *param_2 = lVar1;
  lVar1 = param_1[1];
  param_1[1] = param_2[1];
  param_2[1] = lVar1;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  lVar1 = param_3[1];
  param_1[2] = *param_3;
  param_1[3] = lVar1;
  lVar1 = param_3[3];
  param_1[4] = param_3[2];
  param_1[5] = lVar1;
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  return param_1;
}

/* [VA: 0x14044a4a0 | MOBILeditForensic.exe.c:709287] */
longlong * FUN_14044a4a0(longlong *param_1,longlong *param_2,undefined8 *param_3,undefined8 param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 *puVar7;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar6 = FUN_140e361a4(0x58);
  *(longlong *)lVar6 = lVar6;
  *(longlong *)(lVar6 + 8) = lVar6;
  *(longlong *)(lVar6 + 0x10) = lVar6;
  *(undefined2 *)(lVar6 + 0x18) = 0x101;
  *param_1 = lVar6;
  puVar7 = FUN_140420760(param_1,*(undefined8 **)(*param_2 + 8),lVar6,param_4);
  *(undefined8 **)(*param_1 + 8) = puVar7;
  param_1[1] = param_2[1];
  plVar2 = (longlong *)*param_1;
  plVar3 = (longlong *)plVar2[1];
  if (*(char *)((longlong)plVar3 + 0x19) == '\0') {
    cVar1 = *(char *)(*plVar3 + 0x19);
    plVar5 = (longlong *)*plVar3;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar5 + 0x19);
      plVar3 = plVar5;
      plVar5 = (longlong *)*plVar5;
    }
    *plVar2 = (longlong)plVar3;
    lVar6 = *(longlong *)(*param_1 + 8);
    lVar4 = *(longlong *)(lVar6 + 0x10);
    cVar1 = *(char *)(lVar4 + 0x19);
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(longlong *)(lVar4 + 0x10) + 0x19);
      lVar6 = lVar4;
      lVar4 = *(longlong *)(lVar4 + 0x10);
    }
    *(longlong *)(*param_1 + 0x10) = lVar6;
  }
  else {
    *plVar2 = (longlong)plVar2;
    *(longlong *)(*param_1 + 0x10) = *param_1;
  }
  FUN_140293c50(param_1 + 2,param_3);
  return param_1;
}

/* [VA: 0x14044a590 | MOBILeditForensic.exe.c:709340] */
longlong * FUN_14044a590(longlong *param_1)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0xf;
  *(undefined1 *)(param_1 + 2) = 0;
  return param_1;
}

/* [VA: 0x14044a600 | MOBILeditForensic.exe.c:709363] */
undefined8 * FUN_14044a600(undefined8 *param_1,void *param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  
  uVar3 = 0xffffffffffffffff;
  do {
    uVar3 = uVar3 + 1;
  } while (*(char *)((longlong)param_2 + uVar3) != '\0');
  puVar2 = FUN_140443a30(param_3,0,param_2,uVar3);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar1 = puVar2[1];
  *param_1 = *puVar2;
  param_1[1] = uVar1;
  uVar1 = puVar2[3];
  param_1[2] = puVar2[2];
  param_1[3] = uVar1;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  return param_1;
}

/* [VA: 0x14044a6f0 | MOBILeditForensic.exe.c:709393] */
undefined4 FUN_14044a6f0(undefined8 param_1,longlong *param_2,undefined *param_3)

{
  int in_EAX;
  longlong *plVar1;
  
  if ((ulonglong)param_2[3] < 0x10) {
    plVar1 = (longlong *)(param_2[2] + (longlong)param_2);
  }
  else {
    plVar1 = (longlong *)(*param_2 + param_2[2]);
    param_2 = (longlong *)*param_2;
  }
  while( true ) {
    if (param_2 == plVar1) {
      return CONCAT31((int3)((uint)in_EAX >> 8),1);
    }
    in_EAX = (*(code *)param_3)((int)(char)*param_2);
    if (in_EAX == 0) break;
    param_2 = (longlong *)((longlong)param_2 + 1);
  }
  return 0;
}

/* [VA: 0x14044a760 | MOBILeditForensic.exe.c:709419] */
ulonglong FUN_14044a760(longlong *param_1,undefined1 (*param_2) [32],char param_3)

{
  undefined1 *puVar1;
  undefined8 uVar2;
  
  puVar1 = (undefined1 *)*param_1 + 1;
  if ((undefined1 *)param_1[1] < puVar1) {
    return (ulonglong)puVar1 & 0xffffffffffffff00;
  }
  uVar2 = 0;
  (*param_2)[0] = *(undefined1 *)*param_1;
  *param_1 = *param_1 + 1;
  if (param_3 != '\0') {
    uVar2 = FUN_140e33af0(param_2,(undefined1 (*) [32])(*param_2 + 1));
  }
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

/* [VA: 0x14044a7a0 | MOBILeditForensic.exe.c:709440] */
ulonglong FUN_14044a7a0(longlong *param_1,undefined1 (*param_2) [32],char param_3)

{
  uint *puVar1;
  uint uVar2;
  ulonglong uVar3;
  
  puVar1 = (uint *)*param_1 + 1;
  if ((uint *)param_1[1] < puVar1) {
    return (ulonglong)puVar1 & 0xffffffffffffff00;
  }
  uVar2 = *(uint *)*param_1;
  uVar3 = (ulonglong)uVar2;
  *(uint *)*param_2 = uVar2;
  *param_1 = *param_1 + 4;
  if (param_3 != '\0') {
    uVar3 = FUN_140e33af0(param_2,(undefined1 (*) [32])(*param_2 + 4));
  }
  return CONCAT71((int7)(uVar3 >> 8),1);
}

/* [VA: 0x14044a7e0 | MOBILeditForensic.exe.c:709463] */
undefined4 FUN_14044a7e0(undefined8 param_1,longlong *param_2,undefined *param_3)

{
  int in_EAX;
  longlong *plVar1;
  
  if ((ulonglong)param_2[3] < 0x10) {
    plVar1 = (longlong *)(param_2[2] + (longlong)param_2);
  }
  else {
    plVar1 = (longlong *)(*param_2 + param_2[2]);
    param_2 = (longlong *)*param_2;
  }
  while( true ) {
    if (param_2 == plVar1) {
      return CONCAT31((int3)((uint)in_EAX >> 8),1);
    }
    in_EAX = (*(code *)param_3)((int)(char)*param_2);
    if (in_EAX == 0) break;
    param_2 = (longlong *)((longlong)param_2 + 1);
  }
  return 0;
}

/* [VA: 0x14044a860 | MOBILeditForensic.exe.c:709489] */
undefined4 FUN_14044a860(char *param_1,char *param_2,undefined *param_3)

{
  int in_EAX;
  
  while( true ) {
    if (param_1 == param_2) {
      return CONCAT31((int3)((uint)in_EAX >> 8),1);
    }
    in_EAX = (*(code *)param_3)((int)*param_1);
    if (in_EAX == 0) break;
    param_1 = param_1 + 1;
  }
  return 0;
}

/* [VA: 0x14044a8c0 | MOBILeditForensic.exe.c:709507] */
undefined4 FUN_14044a8c0(char *param_1,char *param_2,undefined *param_3)

{
  int in_EAX;
  
  while( true ) {
    if (param_1 == param_2) {
      return CONCAT31((int3)((uint)in_EAX >> 8),1);
    }
    in_EAX = (*(code *)param_3)((int)*param_1);
    if (in_EAX == 0) break;
    param_1 = param_1 + 1;
  }
  return 0;
}

/* [VA: 0x14044a920 | MOBILeditForensic.exe.c:709525] */
ulonglong FUN_14044a920(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (*param_2 < 0x155555555555556) {
    sVar3 = *param_2 * 0xc0;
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

/* [VA: 0x14044a9c0 | MOBILeditForensic.exe.c:709558] */
void FUN_14044a9c0(longlong param_1,undefined8 *param_2)

{
  FUN_1403e9f10(*(undefined8 **)(param_1 + 8),param_2);
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0xc0;
  return;
}

/* [VA: 0x14044aa00 | MOBILeditForensic.exe.c:709568] */
void FUN_14044aa00(longlong param_1,undefined8 *param_2)

{
  FUN_1403e9f10(*(undefined8 **)(param_1 + 8),param_2);
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0xc0;
  return;
}

/* [VA: 0x14044aa60 | MOBILeditForensic.exe.c:709578] */
void FUN_14044aa60(longlong *param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)param_1[1];
  if (puVar1 != (undefined8 *)param_1[2]) {
    FUN_1403e9f10(puVar1,param_2);
    param_1[1] = param_1[1] + 0xc0;
    return;
  }
  FUN_1403e8e20(param_1,puVar1,param_2);
  return;
}

/* [VA: 0x14044aaa0 | MOBILeditForensic.exe.c:709595] */
longlong FUN_14044aaa0(ulonglong param_1)

{
  if (param_1 < 0x155555555555556) {
    return param_1 * 0xc0;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}

/* [VA: 0x14044ab00 | MOBILeditForensic.exe.c:709607] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_14044ab00(undefined8 *param_1,uint param_2)

{
  uint uVar1;
  char *pcVar2;
  undefined1 auStack_58 [40];
  undefined8 *local_30;
  char local_15 [5];
  ulonglong local_10;
  char *pcVar3;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_58;
  pcVar2 = local_15 + 2;
  if ((int)param_2 < 0) {
    uVar1 = -param_2;
    do {
      pcVar3 = pcVar2;
      pcVar2 = pcVar3 + -1;
      *pcVar2 = (char)uVar1 + (char)((ulonglong)uVar1 / 10) * -10 + '0';
      uVar1 = (uint)((ulonglong)uVar1 / 10);
    } while (uVar1 != 0);
    pcVar2 = pcVar3 + -2;
    *pcVar2 = '-';
  }
  else {
    do {
      pcVar2 = pcVar2 + -1;
      *pcVar2 = (char)param_2 + (char)((ulonglong)param_2 / 10) * -10 + '0';
      param_2 = (uint)((ulonglong)param_2 / 10);
    } while (param_2 != 0);
  }
  local_30 = param_1;
  FUN_14041c8a0(param_1,pcVar2,local_15 + 2);
  return param_1;
}

/* [VA: 0x14044ad00 | MOBILeditForensic.exe.c:709647] */
void FUN_14044ad00(longlong param_1,longlong param_2,undefined8 *param_3)

{
  ulonglong *puVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  undefined8 *puVar4;
  ulonglong uVar5;
  
  puVar4 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar4 = (undefined8 *)*param_3;
  }
  uVar3 = param_3[2];
  uVar5 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  puVar2 = (undefined8 *)(uVar5 + 0x10 + param_1);
  *puVar2 = puVar4;
  puVar2[1] = uVar3;
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  *puVar1 = *puVar1 & 0xfffffffffffffff;
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  *puVar1 = *puVar1 | 0xc000000000000000;
  if (param_2 + 1U < 2) {
    *(ulonglong *)(param_1 + 8 + param_2 * 8) = uVar5 + 0x10 & 0xfffffffffffffff;
  }
  return;
}

/* [VA: 0x14044ad70 | MOBILeditForensic.exe.c:709677] */
void FUN_14044ad70(longlong param_1,longlong param_2,byte param_3,undefined4 *param_4)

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

/* [VA: 0x14044add0 | MOBILeditForensic.exe.c:709695] */
void FUN_14044add0(longlong param_1,longlong param_2,byte param_3,undefined4 *param_4)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  uVar2 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  *(undefined4 *)(uVar2 + 8 + param_1) = *param_4;
  *puVar1 = (ulonglong)param_3 << 0x3c | *puVar1 & 0xfffffffffffffff;
  if (param_2 == -1) {
    puVar1[1] = uVar2 + 4 & 0xfffffffffffffff;
  }
  return;
}

/* [VA: 0x14044ae30 | MOBILeditForensic.exe.c:709713] */
void FUN_14044ae30(longlong param_1,longlong param_2,byte param_3,undefined8 *param_4)

{
  ulonglong *puVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  uVar3 = param_4[1];
  uVar4 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  puVar2 = (undefined8 *)(uVar4 + 0x10 + param_1);
  *puVar2 = *param_4;
  puVar2[1] = uVar3;
  *puVar1 = (ulonglong)param_3 << 0x3c | *puVar1 & 0xfffffffffffffff;
  if (param_2 + 1U < 2) {
    puVar1[1] = uVar4 + 0x10 & 0xfffffffffffffff;
  }
  return;
}

/* [VA: 0x14044ae90 | MOBILeditForensic.exe.c:709736] */
void FUN_14044ae90(longlong param_1,longlong param_2,byte param_3,undefined8 *param_4)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  uVar2 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  *(undefined8 *)(uVar2 + 8 + param_1) = *param_4;
  *puVar1 = (ulonglong)param_3 << 0x3c | *puVar1 & 0xfffffffffffffff;
  if (param_2 == -1) {
    puVar1[1] = uVar2 + 8 & 0xfffffffffffffff;
  }
  return;
}

/* [VA: 0x14044af40 | MOBILeditForensic.exe.c:709754] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_14044af40(undefined8 *param_1,uint param_2)

{
  char *pcVar1;
  undefined1 auStack_58 [40];
  undefined8 *local_30;
  char local_14 [4];
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_58;
  pcVar1 = local_14 + 1;
  do {
    pcVar1 = pcVar1 + -1;
    *pcVar1 = (char)param_2 + (char)((ulonglong)param_2 / 10) * -10 + '0';
    param_2 = (uint)((ulonglong)param_2 / 10);
  } while (param_2 != 0);
  local_30 = param_1;
  FUN_14041c8a0(param_1,pcVar1,local_14 + 1);
  return param_1;
}

/* [VA: 0x14044b040 | MOBILeditForensic.exe.c:709779] */
undefined4 FUN_14044b040(char *param_1,char *param_2,undefined *param_3)

{
  int in_EAX;
  
  while( true ) {
    if (param_1 == param_2) {
      return CONCAT31((int3)((uint)in_EAX >> 8),1);
    }
    in_EAX = (*(code *)param_3)((int)*param_1);
    if (in_EAX == 0) break;
    param_1 = param_1 + 1;
  }
  return 0;
}

/* [VA: 0x14044b110 | MOBILeditForensic.exe.c:709797] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_14044b110(undefined8 *param_1,longlong *param_2,undefined4 *param_3)

{
  undefined1 auStack_78 [32];
  ulonglong local_58;
  undefined8 *puStack_50;
  longlong local_38;
  longlong lStack_30;
  undefined8 local_28;
  undefined4 local_20;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_78;
  local_20 = *param_3;
  local_28 = 0x2000000000000000;
  puStack_50 = &local_28;
  local_58 = 1;
  local_38 = *param_2;
  lStack_30 = param_2[1];
  FUN_140433830(param_1,&local_38,&local_58);
  return param_1;
}

/* [VA: 0x14044b190 | MOBILeditForensic.exe.c:709824] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_14044b190(undefined8 *param_1,longlong *param_2,undefined8 *param_3)

{
  undefined1 auStack_78 [32];
  ulonglong local_58;
  undefined8 *puStack_50;
  longlong local_38;
  longlong lStack_30;
  undefined8 local_28;
  undefined8 local_20;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_78;
  local_20 = *param_3;
  local_28 = 0x4000000000000000;
  puStack_50 = &local_28;
  local_58 = 1;
  local_38 = *param_2;
  lStack_30 = param_2[1];
  FUN_140433830(param_1,&local_38,&local_58);
  return param_1;
}

/* [VA: 0x14044b210 | MOBILeditForensic.exe.c:709851] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *
FUN_14044b210(undefined8 *param_1,longlong *param_2,undefined8 *param_3,undefined4 *param_4)

{
  undefined1 auStack_88 [32];
  ulonglong local_68;
  undefined8 *puStack_60;
  longlong local_48;
  longlong lStack_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined8 *local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_88;
  local_28 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    local_28 = (undefined8 *)*param_3;
  }
  uStack_20 = param_3[2];
  local_38 = 0xc000000000000000;
  local_18 = *param_4;
  local_30 = 0x2000000000000010;
  puStack_60 = &local_38;
  local_68 = 2;
  local_48 = *param_2;
  lStack_40 = param_2[1];
  FUN_140433830(param_1,&local_48,&local_68);
  return param_1;
}

/* [VA: 0x14044b390 | MOBILeditForensic.exe.c:709888] */
void FUN_14044b390(undefined8 *param_1,char *param_2)

{
  (*(code *)*param_1)((int)*param_2);
  return;
}

/* [VA: 0x14044b3b0 | MOBILeditForensic.exe.c:709897] */
void FUN_14044b3b0(undefined8 *param_1,char *param_2)

{
  (*(code *)*param_1)((int)*param_2);
  return;
}

/* [VA: 0x14044b3f0 | MOBILeditForensic.exe.c:709906] */
void FUN_14044b3f0(undefined8 *param_1,undefined8 *param_2,longlong *param_3,undefined8 param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 *puVar6;
  longlong *local_28;
  longlong local_20;
  longlong **local_18;
  longlong **local_10;
  
  local_28 = (longlong *)0x0;
  local_20 = 0;
  local_18 = &local_28;
  local_10 = &local_28;
  local_28 = (longlong *)FUN_140e361a4(0x68);
  *local_28 = (longlong)local_28;
  local_28[1] = (longlong)local_28;
  local_28[2] = (longlong)local_28;
  *(undefined2 *)(local_28 + 3) = 0x101;
  puVar6 = FUN_140420610(&local_28,*(undefined8 **)(*param_3 + 8),local_28,param_4);
  local_28[1] = (longlong)puVar6;
  local_20 = param_3[1];
  plVar2 = (longlong *)local_28[1];
  if (*(char *)((longlong)plVar2 + 0x19) == '\0') {
    cVar1 = *(char *)(*plVar2 + 0x19);
    plVar4 = (longlong *)*plVar2;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar4 + 0x19);
      plVar2 = plVar4;
      plVar4 = (longlong *)*plVar4;
    }
    *local_28 = (longlong)plVar2;
    lVar3 = *(longlong *)(local_28[1] + 0x10);
    cVar1 = *(char *)(lVar3 + 0x19);
    lVar5 = local_28[1];
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(longlong *)(lVar3 + 0x10) + 0x19);
      lVar5 = lVar3;
      lVar3 = *(longlong *)(lVar3 + 0x10);
    }
    local_28[2] = lVar5;
  }
  else {
    *local_28 = (longlong)local_28;
    local_28[2] = (longlong)local_28;
  }
  FUN_14044bdd0(param_1,*param_2,(longlong *)&local_28,param_4);
  return;
}

/* [VA: 0x14044b4f0 | MOBILeditForensic.exe.c:709962] */
undefined8 * FUN_14044b4f0(undefined8 *param_1,undefined8 *param_2,undefined4 *param_3)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  param_1[1] = 0;
  *param_1 = 0;
  puVar2 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar2 = (undefined8 *)*param_2;
  }
  uVar1 = param_2[2];
  param_1[2] = puVar2;
  param_1[3] = uVar1;
  *param_1 = 0xc000000000000000;
  param_1[1] = 0x10;
  *(undefined4 *)(param_1 + 4) = *param_3;
  param_1[1] = param_1[1] & 0xfffffffffffffff;
  param_1[1] = param_1[1] | 0x2000000000000000;
  return param_1;
}

/* [VA: 0x14044b560 | MOBILeditForensic.exe.c:709987] */
undefined8 * FUN_14044b560(undefined8 *param_1,undefined4 *param_2)

{
  *param_1 = 0;
  *(undefined4 *)(param_1 + 1) = *param_2;
  *param_1 = 0x2000000000000000;
  return param_1;
}

/* [VA: 0x14044b580 | MOBILeditForensic.exe.c:709998] */
undefined8 * FUN_14044b580(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = 0;
  param_1[1] = *param_2;
  *param_1 = 0x4000000000000000;
  return param_1;
}

/* [VA: 0x14044b5a0 | MOBILeditForensic.exe.c:710009] */
longlong * FUN_14044b5a0(longlong *param_1,longlong *param_2,undefined8 *param_3,undefined8 param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 *puVar7;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar6 = FUN_140e361a4(0x58);
  *(longlong *)lVar6 = lVar6;
  *(longlong *)(lVar6 + 8) = lVar6;
  *(longlong *)(lVar6 + 0x10) = lVar6;
  *(undefined2 *)(lVar6 + 0x18) = 0x101;
  *param_1 = lVar6;
  puVar7 = FUN_140420760(param_1,*(undefined8 **)(*param_2 + 8),lVar6,param_4);
  *(undefined8 **)(*param_1 + 8) = puVar7;
  param_1[1] = param_2[1];
  plVar2 = (longlong *)*param_1;
  plVar3 = (longlong *)plVar2[1];
  if (*(char *)((longlong)plVar3 + 0x19) == '\0') {
    cVar1 = *(char *)(*plVar3 + 0x19);
    plVar5 = (longlong *)*plVar3;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar5 + 0x19);
      plVar3 = plVar5;
      plVar5 = (longlong *)*plVar5;
    }
    *plVar2 = (longlong)plVar3;
    lVar6 = *(longlong *)(*param_1 + 8);
    lVar4 = *(longlong *)(lVar6 + 0x10);
    cVar1 = *(char *)(lVar4 + 0x19);
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(longlong *)(lVar4 + 0x10) + 0x19);
      lVar6 = lVar4;
      lVar4 = *(longlong *)(lVar4 + 0x10);
    }
    *(longlong *)(*param_1 + 0x10) = lVar6;
  }
  else {
    *plVar2 = (longlong)plVar2;
    *(longlong *)(*param_1 + 0x10) = *param_1;
  }
  FUN_140293c50(param_1 + 2,param_3);
  return param_1;
}

/* [VA: 0x14044b690 | MOBILeditForensic.exe.c:710062] */
longlong * FUN_14044b690(longlong *param_1,longlong *param_2,longlong *param_3)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  *param_1 = *param_2;
  *param_2 = lVar1;
  lVar1 = param_1[1];
  param_1[1] = param_2[1];
  param_2[1] = lVar1;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  lVar1 = param_3[1];
  param_1[2] = *param_3;
  param_1[3] = lVar1;
  lVar1 = param_3[3];
  param_1[4] = param_3[2];
  param_1[5] = lVar1;
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  return param_1;
}

/* [VA: 0x14044b7c0 | MOBILeditForensic.exe.c:710098] */
undefined8 * FUN_14044b7c0(undefined8 *param_1,undefined8 *param_2,undefined4 *param_3)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  param_1[1] = 0;
  *param_1 = 0;
  puVar2 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar2 = (undefined8 *)*param_2;
  }
  uVar1 = param_2[2];
  param_1[2] = puVar2;
  param_1[3] = uVar1;
  *param_1 = 0xc000000000000000;
  param_1[1] = 0x10;
  *(undefined4 *)(param_1 + 4) = *param_3;
  param_1[1] = param_1[1] & 0xfffffffffffffff | 0x2000000000000000;
  return param_1;
}

/* [VA: 0x14044b840 | MOBILeditForensic.exe.c:710122] */
undefined8 * FUN_14044b840(undefined8 *param_1,undefined4 *param_2)

{
  *param_1 = 0;
  *(undefined4 *)(param_1 + 1) = *param_2;
  *param_1 = 0x2000000000000000;
  return param_1;
}

/* [VA: 0x14044b860 | MOBILeditForensic.exe.c:710133] */
undefined8 * FUN_14044b860(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = 0;
  param_1[1] = *param_2;
  *param_1 = 0x4000000000000000;
  return param_1;
}

/* [VA: 0x14044b8a0 | MOBILeditForensic.exe.c:710144] */
longlong * FUN_14044b8a0(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  *param_1 = *param_2;
  *param_2 = lVar1;
  lVar1 = param_1[1];
  param_1[1] = param_2[1];
  param_2[1] = lVar1;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  lVar1 = param_2[3];
  param_1[2] = param_2[2];
  param_1[3] = lVar1;
  lVar1 = param_2[5];
  param_1[4] = param_2[4];
  param_1[5] = lVar1;
  param_2[4] = 0;
  param_2[5] = 0xf;
  *(undefined1 *)(param_2 + 2) = 0;
  return param_1;
}

/* [VA: 0x14044b9a0 | MOBILeditForensic.exe.c:710180] */
undefined8 * FUN_14044b9a0(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = 0;
  param_1[1] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *param_2 = 0;
  param_2[1] = 0;
  return param_1;
}
