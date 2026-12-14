/*
 * File: 08_fbe_synthetic_and_keystore_all.c
 * Subsystem: FBE vold User Keys, Synthetic Password (.spblob/.secdis/.weaver) & Both Physical/Live-ADB Android Keystore Readers
 * Original Units: CFileBased, AndroidKeystore.cpp (CAndroidPhysicalImageKeystore & CAndroidDeviceKeystore) — {fmt} bloat stripped
 * VA Ranges: 0x140440a10..0x140448040, 0x14044ba00..0x140455120, 0x14125c600..0x14125e200
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x140440a10 | MOBILeditForensic.exe.c:701799] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_140440a10(undefined8 *param_1,uint param_2,longlong **param_3,uint *param_4,
                       longlong *param_5,undefined8 param_6,longlong param_7)

{
  code *pcVar1;
  void *pvVar2;
  byte bVar3;
  long lVar4;
  int *piVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  ulonglong uVar8;
  longlong *plVar9;
  longlong lVar10;
  void *pvVar11;
  longlong *plVar12;
  ulonglong *puVar13;
  int *piVar14;
  undefined8 uVar15;
  uint *puVar16;
  undefined1 auStack_1f8 [32];
  longlong *local_1d8;
  void **local_1d0;
  undefined8 local_1c8;
  longlong local_1c0;
  longlong *local_1b8;
  longlong *plStack_1b0;
  longlong *local_1a8;
  longlong *local_1a0;
  longlong *plStack_198;
  longlong *local_190;
  longlong **local_188;
  undefined8 local_180;
  void *local_178 [2];
  longlong *local_168;
  longlong *local_160;
  longlong **local_158;
  void *local_150 [2];
  longlong local_140;
  undefined8 uStack_138;
  longlong local_130 [2];
  longlong local_120;
  longlong *local_118;
  longlong *local_110;
  longlong **local_108;
  void *local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  ulonglong uStack_e8;
  uint local_e0 [2];
  longlong local_d8;
  undefined1 local_d0;
  undefined7 uStack_cf;
  undefined8 local_c0;
  ulonglong uStack_b8;
  undefined4 local_b0 [2];
  undefined8 local_a8;
  longlong local_a0 [4];
  ulonglong local_80;
  undefined8 local_78;
  undefined8 local_70 [4];
  ulonglong local_50 [2];
  
  local_50[0] = DAT_143526600 ^ (ulonglong)auStack_1f8;
  local_180 = param_6;
  local_120 = param_7;
  puVar16 = param_4;
  local_e0[0] = param_2;
  piVar5 = _errno();
  if (&DAT_0000000f < param_3[3]) {
    param_3 = (longlong **)*param_3;
  }
  *piVar5 = 0;
  uVar15 = 10;
  lVar4 = strtol((char *)param_3,(char **)&local_188,10);
  if (param_3 == local_188) {
                    // WARNING: Subroutine does not return
    std::_Xinvalid_argument("invalid stol argument");
  }
  if (*piVar5 == 0x22) {
                    // WARNING: Subroutine does not return
    std::_Xout_of_range("stol argument out of range");
  }
  local_d8 = (longlong)lVar4;
  FUN_140293c50((undefined8 *)&local_d0,(undefined8 *)param_4);
  puVar6 = (undefined8 *)FUN_140443e50(param_1,local_e0,uVar15,puVar16);
  for (piVar5 = (int *)*puVar6;
      (piVar14 = (int *)0x0, piVar5 != (int *)puVar6[1] && (piVar14 = piVar5, *piVar5 != 0));
      piVar5 = piVar5 + 0x18) {
  }
  if (0xf < uStack_b8) {
    pvVar2 = (void *)CONCAT71(uStack_cf,local_d0);
    pvVar11 = pvVar2;
    if ((0xfff < uStack_b8 + 1) &&
       (pvVar11 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar11);
  }
  local_c0 = 0;
  uStack_b8 = 0xf;
  local_d0 = 0;
  if (piVar14 == (int *)0x0) {
    plVar12 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar12 + 8);
    plVar7 = FUN_140482120((longlong *)&local_100,"Key entry not found.",uVar15,puVar16);
    uVar8 = (*pcVar1)(plVar12,3,plVar7);
    uVar8 = uVar8 & 0xffffffffffffff00;
  }
  else {
    local_b0[0] = 0x90636d71;
    local_a8 = 0;
    uVar15 = 0;
    FUN_1404814b0(local_a0,(byte *)(piVar14 + 0x10),'\0');
    plVar12 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar12 + 0x28);
    uStack_f8 = 0;
    local_f0 = 0;
    uStack_e8 = 0xf;
    local_100 = (void *)0x0;
    local_140 = 0;
    uStack_138 = 0;
    local_168 = &local_140;
    local_160 = &local_140;
    local_140 = FUN_140e361a4(0x58);
    *(longlong *)local_140 = local_140;
    *(longlong *)(local_140 + 8) = local_140;
    *(longlong *)(local_140 + 0x10) = local_140;
    *(undefined2 *)(local_140 + 0x18) = 0x101;
    FUN_140420320(&local_140,param_5,uVar15,puVar16);
    local_80._0_4_ = local_b0[0];
    local_78 = local_a8;
    FUN_140293c50(local_70,local_a0);
    local_1a0 = (longlong *)0x0;
    plStack_198 = (longlong *)0x0;
    local_190 = (longlong *)0x0;
    plVar7 = (longlong *)FUN_140e361a4(0x30);
    local_190 = plVar7 + 6;
    local_188 = &local_1a0;
    puVar13 = &local_80;
    local_158 = &local_1a0;
    local_1a0 = plVar7;
    plStack_198 = plVar7;
    local_168 = plVar7;
    do {
      *(int *)plVar7 = (int)*puVar13;
      plVar7[1] = puVar13[1];
      local_160 = plVar7;
      FUN_140293c50(plVar7 + 2,puVar13 + 2);
      plVar7 = plVar7 + 6;
      puVar13 = puVar13 + 6;
    } while (puVar13 != local_50);
    plStack_198 = plVar7;
    local_160 = plVar7;
    FUN_14047df80(local_130,&local_1a0);
    local_1b8 = (longlong *)0x0;
    plStack_1b0 = (longlong *)0x0;
    local_1a8 = (longlong *)0x0;
    plVar9 = (longlong *)FUN_140e361a4(0x20);
    local_1a8 = plVar9 + 4;
    local_188 = &local_1b8;
    plVar7 = &local_140;
    local_108 = &local_1b8;
    local_1b8 = plVar9;
    plStack_1b0 = plVar9;
    local_118 = plVar9;
    do {
      *plVar9 = 0;
      plVar9[1] = 0;
      local_168 = plVar9;
      local_160 = plVar9;
      local_110 = plVar9;
      lVar10 = FUN_140e361a4(0x58);
      *(longlong *)lVar10 = lVar10;
      *(longlong *)(lVar10 + 8) = lVar10;
      *(longlong *)(lVar10 + 0x10) = lVar10;
      *(undefined2 *)(lVar10 + 0x18) = 0x101;
      *plVar9 = lVar10;
      FUN_140420320(plVar9,plVar7,uVar15,puVar16);
      local_160 = (longlong *)0x0;
      plVar9 = plVar9 + 2;
      plVar7 = plVar7 + 2;
    } while (plVar7 != &local_120);
    plStack_1b0 = plVar9;
    local_110 = plVar9;
    FUN_14047e130((longlong *)local_178,&local_1b8);
    plVar7 = FUN_140441370(param_1,(longlong *)local_150,(longlong *)local_178,
                           (longlong *)(piVar14 + 0xc));
    local_1c0 = local_120;
    local_1c8 = local_180;
    local_1d0 = &local_100;
    local_1d8 = (longlong *)(piVar14 + 0xc);
    bVar3 = (*pcVar1)(plVar12,1,piVar14 + 2,plVar7);
    FUN_1403e9060(local_150,local_150,*(longlong **)((longlong)local_150[0] + 8));
    thunk_FUN_140e3676c(local_150[0]);
    FUN_1403e9060(local_178,local_178,*(longlong **)((longlong)local_178[0] + 8));
    thunk_FUN_140e3676c(local_178[0]);
    plVar7 = plStack_1b0;
    plVar12 = local_1b8;
    if (local_1b8 != (longlong *)0x0) {
      for (; plVar12 != plVar7; plVar12 = plVar12 + 2) {
        FUN_1403e9060(plVar12,plVar12,*(longlong **)(*plVar12 + 8));
        thunk_FUN_140e3676c((void *)*plVar12);
      }
      plVar12 = local_1b8;
      if ((0xfff < ((longlong)local_1a8 - (longlong)local_1b8 & 0xfffffffffffffff0U)) &&
         (plVar12 = (longlong *)local_1b8[-1],
         0x1f < (ulonglong)((longlong)local_1b8 + (-8 - (longlong)plVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(plVar12);
      local_1b8 = (longlong *)0x0;
      plStack_1b0 = (longlong *)0x0;
      local_1a8 = (longlong *)0x0;
    }
    _eh_vector_destructor_iterator_(&local_140,0x10,2,FUN_1403ea8e0);
    plVar7 = plStack_198;
    plVar12 = local_1a0;
    if (local_1a0 != (longlong *)0x0) {
      for (; plVar12 != plVar7; plVar12 = plVar12 + 6) {
        FUN_1403ea910((longlong)plVar12);
      }
      plVar12 = local_1a0;
      if ((0xfff < (ulonglong)((((longlong)local_190 - (longlong)local_1a0) / 0x30) * 0x30)) &&
         (plVar12 = (longlong *)local_1a0[-1],
         0x1f < (ulonglong)((longlong)local_1a0 + (-8 - (longlong)plVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(plVar12);
      local_1a0 = (longlong *)0x0;
      plStack_198 = (longlong *)0x0;
      local_190 = (longlong *)0x0;
    }
    _eh_vector_destructor_iterator_(&local_80,0x30,1,FUN_1403ea910);
    if (0xf < uStack_e8) {
      pvVar11 = local_100;
      if ((0xfff < uStack_e8 + 1) &&
         (pvVar11 = *(void **)((longlong)local_100 + -8),
         0x1f < (ulonglong)((longlong)local_100 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar11);
    }
    local_f0 = 0;
    uStack_e8 = 0xf;
    local_100 = (void *)((ulonglong)local_100 & 0xffffffffffffff00);
    FUN_1403ea910((longlong)local_b0);
    uVar8 = (ulonglong)bVar3;
  }
  return uVar8;
}

/* [VA: 0x140441000 | MOBILeditForensic.exe.c:702060] */
void FUN_140441000(longlong *param_1,void *param_2)

{
  size_t sVar1;
  
  sVar1 = 0xffffffffffffffff;
  do {
    sVar1 = sVar1 + 1;
  } while (*(char *)((longlong)param_2 + sVar1) != '\0');
  FUN_1403137b0(param_1,param_2,sVar1);
  return;
}

/* [VA: 0x140441180 | MOBILeditForensic.exe.c:702075] */
undefined8 * FUN_140441180(longlong *param_1,undefined8 *param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  
  puVar5 = (undefined8 *)((undefined8 *)*param_1)[1];
  cVar1 = *(char *)((longlong)puVar5 + 0x19);
  puVar2 = (undefined8 *)*param_1;
  while (cVar1 == '\0') {
    uVar3 = FUN_14041eed0(puVar5 + 4,param_2);
    if ((char)uVar3 < '\0') {
      puVar4 = (undefined8 *)puVar5[2];
      puVar5 = puVar2;
    }
    else {
      puVar4 = (undefined8 *)*puVar5;
    }
    puVar2 = puVar5;
    puVar5 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
  if ((*(char *)((longlong)puVar2 + 0x19) == '\0') &&
     (uVar3 = FUN_14041eed0(param_2,puVar2 + 4), -1 < (char)uVar3)) {
    return puVar2 + 8;
  }
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid map<K, T> key");
}

/* [VA: 0x140441240 | MOBILeditForensic.exe.c:702110] */
longlong * FUN_140441240(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  int *piVar2;
  
  plVar1 = (longlong *)param_1[1];
  if (-1 < *param_1) {
    *param_2 = *param_1 * 0x20 + *plVar1;
    param_2[1] = (longlong)param_1;
    return param_2;
  }
  piVar2 = FUN_140421ca0((int *)*plVar1,(int *)plVar1[1],param_1 + 2);
  plVar1 = (longlong *)param_1[1];
  *param_2 = (longlong)piVar2;
  param_2[1] = (longlong)param_1;
  *param_1 = (longlong)piVar2 - *plVar1 >> 5;
  return param_2;
}

/* [VA: 0x140441370 | MOBILeditForensic.exe.c:702132] */
longlong * FUN_140441370(undefined8 *param_1,longlong *param_2,longlong *param_3,longlong *param_4)

{
  char cVar1;
  code *pcVar2;
  undefined8 *puVar3;
  uint uVar4;
  undefined8 uVar5;
  longlong *plVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong lVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  ulonglong local_res10;
  longlong *local_38;
  longlong *plStack_30;
  
  puVar12 = (undefined8 *)((undefined8 *)*param_3)[1];
  cVar1 = *(char *)((longlong)puVar12 + 0x19);
  puVar3 = (undefined8 *)*param_3;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar12 + 4) < 0x10000002) {
      puVar8 = (undefined8 *)puVar12[2];
      puVar12 = puVar3;
    }
    else {
      puVar8 = (undefined8 *)*puVar12;
    }
    puVar3 = puVar12;
    puVar12 = puVar8;
    cVar1 = *(char *)((longlong)puVar8 + 0x19);
  }
  plVar9 = param_4;
  if ((*(char *)((longlong)puVar3 + 0x19) == '\0') && (*(uint *)(puVar3 + 4) < 0x10000003)) {
    uVar4 = FUN_140431960(param_3,0x10000002);
    local_res10 = (ulonglong)uVar4;
    uVar5 = FUN_14047e860(param_4,0x10000002,local_res10);
    if ((char)uVar5 == '\0') {
      plVar11 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar11 + 8);
      plVar6 = FUN_140482120((longlong *)&local_38,"Incompatible algorithm",local_res10,plVar9);
      (*pcVar2)(plVar11,3,plVar6);
    }
  }
  puVar12 = (undefined8 *)((undefined8 *)*param_3)[1];
  cVar1 = *(char *)((longlong)puVar12 + 0x19);
  puVar3 = (undefined8 *)*param_3;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar12 + 4) < 0x20000004) {
      puVar8 = (undefined8 *)puVar12[2];
      puVar12 = puVar3;
    }
    else {
      puVar8 = (undefined8 *)*puVar12;
    }
    puVar3 = puVar12;
    puVar12 = puVar8;
    cVar1 = *(char *)((longlong)puVar8 + 0x19);
  }
  if ((*(char *)((longlong)puVar3 + 0x19) == '\0') && (*(uint *)(puVar3 + 4) < 0x20000005)) {
    uVar4 = FUN_140431ad0(param_3,0x20000004);
    local_res10 = (ulonglong)uVar4;
    uVar5 = FUN_14047e860(param_4,0x20000004,local_res10);
    if ((char)uVar5 == '\0') {
      plStack_30 = (longlong *)*param_3;
      plVar11 = (longlong *)plStack_30[1];
      cVar1 = *(char *)((longlong)plVar11 + 0x19);
      plVar9 = plStack_30;
      plVar6 = plVar11;
      while (cVar1 == '\0') {
        uVar4 = *(uint *)(plVar6 + 4);
        local_res10 = (ulonglong)uVar4;
        if (uVar4 < 0x20000004) {
          plVar7 = (longlong *)plVar6[2];
          plVar6 = plVar9;
        }
        else {
          if ((*(char *)((longlong)plStack_30 + 0x19) != '\0') && (0x20000004 < uVar4)) {
            plStack_30 = plVar6;
          }
          plVar7 = (longlong *)*plVar6;
        }
        plVar9 = plVar6;
        plVar6 = plVar7;
        cVar1 = *(char *)((longlong)plVar7 + 0x19);
      }
      if (*(char *)((longlong)plStack_30 + 0x19) == '\0') {
        plVar11 = (longlong *)*plStack_30;
      }
      cVar1 = *(char *)((longlong)plVar11 + 0x19);
      while (cVar1 == '\0') {
        if (*(uint *)(plVar11 + 4) < 0x20000005) {
          plVar6 = (longlong *)plVar11[2];
        }
        else {
          plVar6 = (longlong *)*plVar11;
          plStack_30 = plVar11;
        }
        plVar11 = plVar6;
        cVar1 = *(char *)((longlong)plVar6 + 0x19);
      }
      local_38 = plVar9;
      FUN_14043bb70(param_3,(longlong *)&local_38);
      plVar11 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar11 + 8);
      plVar6 = FUN_140482120((longlong *)&local_38,"Incompatible block mode",local_res10,plVar9);
      (*pcVar2)(plVar11,2,plVar6);
    }
  }
  puVar12 = (undefined8 *)((undefined8 *)*param_3)[1];
  cVar1 = *(char *)((longlong)puVar12 + 0x19);
  puVar3 = (undefined8 *)*param_3;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar12 + 4) < 0x20000006) {
      puVar8 = (undefined8 *)puVar12[2];
      puVar12 = puVar3;
    }
    else {
      puVar8 = (undefined8 *)*puVar12;
    }
    puVar3 = puVar12;
    puVar12 = puVar8;
    cVar1 = *(char *)((longlong)puVar8 + 0x19);
  }
  if ((*(char *)((longlong)puVar3 + 0x19) == '\0') && (*(uint *)(puVar3 + 4) < 0x20000007)) {
    uVar4 = FUN_140431c40(param_3,0x20000006);
    local_res10 = (ulonglong)uVar4;
    uVar5 = FUN_14047e860(param_4,0x20000006,local_res10);
    if ((char)uVar5 == '\0') {
      plVar11 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar11 + 8);
      plVar9 = FUN_140482120((longlong *)&local_38,"Incompatible padding",local_res10,plVar9);
      (*pcVar2)(plVar11,2,plVar9);
    }
  }
  *param_2 = 0;
  param_2[1] = 0;
  lVar10 = FUN_140e361a4(0x58);
  *(longlong *)lVar10 = lVar10;
  *(longlong *)(lVar10 + 8) = lVar10;
  *(longlong *)(lVar10 + 0x10) = lVar10;
  *(undefined2 *)(lVar10 + 0x18) = 0x101;
  *param_2 = lVar10;
  *param_2 = *param_3;
  *param_3 = lVar10;
  lVar10 = param_2[1];
  param_2[1] = param_3[1];
  param_3[1] = lVar10;
  return param_2;
}

/* [VA: 0x140441660 | MOBILeditForensic.exe.c:702287] */
void FUN_140441660(longlong param_1)

{
  if (*(longlong *)(param_1 + 0x18) < 1) {
    *(undefined8 *)(param_1 + 0x18) = 0xffffffffffffffff;
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Can not switch from automatic to manual indexing");
}

/* [VA: 0x140441690 | MOBILeditForensic.exe.c:702300] */
void FUN_140441690(longlong *param_1)

{
  longlong lVar1;
  
  lVar1 = *param_1;
  FUN_140421930(param_1,param_1,*(longlong **)(lVar1 + 8));
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  param_1[1] = 0;
  return;
}

/* [VA: 0x1404416d0 | MOBILeditForensic.exe.c:702316] */
void FUN_1404416d0(longlong *param_1)

{
  longlong lVar1;
  
  lVar1 = *param_1;
  FUN_1403e9060(param_1,param_1,*(longlong **)(lVar1 + 8));
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  param_1[1] = 0;
  return;
}

/* [VA: 0x140441730 | MOBILeditForensic.exe.c:702332] */
uint FUN_140441730(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  uint uVar3;
  ulonglong _Size;
  
  uVar1 = param_2[2];
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  uVar2 = param_1[2];
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (undefined8 *)*param_1;
  }
  _Size = uVar2;
  if (uVar1 < uVar2) {
    _Size = uVar1;
  }
  uVar3 = memcmp(param_1,param_2,_Size);
  if (uVar3 == 0) {
    if (uVar2 < uVar1) {
      return 0xffffffff;
    }
    uVar3 = (uint)(uVar1 < uVar2);
  }
  return uVar3;
}

/* [VA: 0x1404417e0 | MOBILeditForensic.exe.c:702364] */
longlong FUN_1404417e0(longlong *param_1,uint param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  uint7 uVar4;
  undefined8 *puVar5;
  
  puVar5 = (undefined8 *)((undefined8 *)*param_1)[1];
  cVar1 = *(char *)((longlong)puVar5 + 0x19);
  puVar2 = (undefined8 *)*param_1;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar5 + 4) < param_2) {
      puVar3 = (undefined8 *)puVar5[2];
      puVar5 = puVar2;
    }
    else {
      puVar3 = (undefined8 *)*puVar5;
    }
    puVar2 = puVar5;
    puVar5 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x19);
  }
  uVar4 = (uint7)((ulonglong)puVar5 >> 8);
  if ((*(char *)((longlong)puVar2 + 0x19) == '\0') && (*(uint *)(puVar2 + 4) <= param_2)) {
    return CONCAT71(uVar4,1);
  }
  return (ulonglong)uVar4 << 8;
}

/* [VA: 0x140441830 | MOBILeditForensic.exe.c:702397] */
void FUN_140441830(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 0x68)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x140441870 | MOBILeditForensic.exe.c:702415] */
void FUN_140441870(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 0x68)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x1404418b0 | MOBILeditForensic.exe.c:702433] */
void FUN_1404418b0(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 0x58)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x1404418f0 | MOBILeditForensic.exe.c:702451] */
void FUN_1404418f0(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 0x68)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x140441930 | MOBILeditForensic.exe.c:702469] */
void FUN_140441930(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 0x68)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x140441970 | MOBILeditForensic.exe.c:702487] */
void FUN_140441970(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 0x58)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:702505] */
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
  if ((0xfff < (ulonglong)(param_3 * 0x28)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:702533] */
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
  if ((0xfff < (ulonglong)(param_3 * 0x30)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:702561] */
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
  if ((0xfff < (ulonglong)(param_3 * 0x60)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:702589] */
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

/* [VA: 0x140441af0 | MOBILeditForensic.exe.c:702632] */
void FUN_140441af0(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 << 4)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x140441b50 | MOBILeditForensic.exe.c:702650] */
undefined1 FUN_140441b50(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x18);
}

/* [VA: 0x140441b60 | MOBILeditForensic.exe.c:702658] */
undefined8 * FUN_140441b60(longlong param_1,undefined8 *param_2)

{
  void *pvVar1;
  size_t sVar2;
  
  pvVar1 = *(void **)(param_1 + 0x20);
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

/* [VA: 0x140441ba0 | MOBILeditForensic.exe.c:702679] */
undefined8 * FUN_140441ba0(longlong param_1,undefined8 *param_2)

{
  void *pvVar1;
  size_t sVar2;
  
  pvVar1 = *(void **)(param_1 + 0x10);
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

/* [VA: 0x140441be0 | MOBILeditForensic.exe.c:702700] */
undefined1 FUN_140441be0(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x19);
}

/* [VA: 0x140441bf0 | MOBILeditForensic.exe.c:702708] */
undefined8 * FUN_140441bf0(longlong param_1,undefined8 *param_2)

{
  void *pvVar1;
  size_t sVar2;
  
  pvVar1 = *(void **)(param_1 + 0x28);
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

/* [VA: 0x140441ca0 | MOBILeditForensic.exe.c:702729] */
longlong * FUN_140441ca0(undefined8 param_1,longlong *param_2,byte *param_3)

{
  byte *pbVar1;
  longlong *plVar2;
  longlong lVar3;
  size_t sVar4;
  void *pvVar5;
  ulonglong uVar6;
  void *pvVar7;
  byte bVar8;
  void *pvVar9;
  ulonglong uVar10;
  char cVar11;
  ulonglong *puVar12;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  lVar3 = *(longlong *)(param_3 + 0x10);
  if (0xf < (ulonglong)(lVar3 * 2)) {
    FUN_14030e560(param_2,lVar3 * 2);
    param_2[2] = 0;
    lVar3 = *(longlong *)(param_3 + 0x10);
  }
  if (0xf < *(ulonglong *)(param_3 + 0x18)) {
    param_3 = *(byte **)param_3;
  }
  puVar12 = (ulonglong *)(param_2 + 2);
  pbVar1 = param_3 + lVar3;
  for (; param_3 != pbVar1; param_3 = param_3 + 1) {
    bVar8 = *param_3;
    uVar10 = *puVar12;
    uVar6 = param_2[3];
    if ((byte)(bVar8 - 0x30) < 0x4f) {
      if (uVar6 <= uVar10) goto LAB_140441df6;
LAB_140441dd3:
      *puVar12 = uVar10 + 1;
      plVar2 = param_2;
      if (0xf < uVar6) {
        plVar2 = (longlong *)*param_2;
      }
      *(byte *)((longlong)plVar2 + uVar10) = bVar8;
      *(undefined1 *)((longlong)plVar2 + uVar10 + 1) = 0;
    }
    else {
      cVar11 = ((char)bVar8 >> 6) + '+';
      if (uVar10 < uVar6) {
        *puVar12 = uVar10 + 1;
        plVar2 = param_2;
        if (0xf < uVar6) {
          plVar2 = (longlong *)*param_2;
        }
        *(char *)((longlong)plVar2 + uVar10) = cVar11;
        *(undefined1 *)((longlong)plVar2 + uVar10 + 1) = 0;
      }
      else {
        FUN_140305c00(param_2,1,(ulonglong)param_2 & 0xff,cVar11);
      }
      bVar8 = (bVar8 & 0x3f) + 0x30;
      uVar10 = *puVar12;
      uVar6 = param_2[3];
      if (uVar10 < uVar6) goto LAB_140441dd3;
LAB_140441df6:
      FUN_140305c00(param_2,1,(ulonglong)param_2 & 0xff,bVar8);
    }
  }
  puVar12 = (ulonglong *)(param_2 + 3);
  if (0xf < *puVar12) {
    uVar10 = param_2[2];
    if (uVar10 < 0x10) {
      pvVar9 = (void *)*param_2;
      memcpy(param_2,pvVar9,uVar10 + 1);
      pvVar7 = pvVar9;
      if ((0xfff < *puVar12 + 1) &&
         (pvVar7 = *(void **)((longlong)pvVar9 + -8),
         0x1f < (ulonglong)((longlong)pvVar9 + (-8 - (longlong)pvVar7)))) {
LAB_140441f51:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
      *puVar12 = 0xf;
    }
    else {
      uVar10 = uVar10 | 0xf;
      if (0x7fffffffffffffff < uVar10) {
        uVar10 = 0x7fffffffffffffff;
      }
      if (uVar10 < *puVar12) {
        sVar4 = uVar10 + 1;
        if (sVar4 == 0) {
          pvVar9 = (void *)0x0;
        }
        else if (sVar4 < 0x1000) {
          pvVar9 = (void *)FUN_140e361a4(sVar4);
        }
        else {
          if (uVar10 + 0x28 <= sVar4) {
                    // WARNING: Subroutine does not return
            FUN_1400eab20();
          }
          lVar3 = FUN_140e361a4(uVar10 + 0x28);
          if (lVar3 == 0) goto LAB_140441f51;
          pvVar9 = (void *)(lVar3 + 0x27U & 0xffffffffffffffe0);
          *(longlong *)((longlong)pvVar9 - 8) = lVar3;
        }
        memcpy(pvVar9,(void *)*param_2,param_2[2] + 1);
        pvVar7 = (void *)*param_2;
        pvVar5 = pvVar7;
        if ((0xfff < param_2[3] + 1U) &&
           (pvVar5 = *(void **)((longlong)pvVar7 + -8),
           0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar5)))) goto LAB_140441f51;
        thunk_FUN_140e3676c(pvVar5);
        *param_2 = (longlong)pvVar9;
        param_2[3] = uVar10;
      }
    }
  }
  return param_2;
}

/* [VA: 0x140442020 | MOBILeditForensic.exe.c:702855] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

void FUN_140442020(undefined8 *param_1,longlong *param_2)

{
  undefined4 *puVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  undefined8 *puVar7;
  bool bVar8;
  char cVar9;
  int iVar10;
  undefined8 uVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  undefined8 *puVar14;
  undefined ***pppuVar15;
  void *pvVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  size_t sVar19;
  undefined ***pppuVar20;
  undefined1 auStack_328 [32];
  undefined8 local_308;
  undefined ***local_300;
  longlong *local_2f8;
  undefined **local_2f0 [7];
  undefined ***local_2b8;
  undefined **local_2b0 [7];
  undefined ***local_278;
  undefined **local_270;
  undefined ***local_268;
  undefined4 *puStack_260;
  undefined ***local_238;
  undefined **local_230 [7];
  undefined ***local_1f8;
  longlong *local_1f0;
  undefined **local_1e8 [7];
  undefined ***local_1b0;
  undefined **local_1a8 [7];
  undefined ***local_170;
  undefined ***local_168;
  undefined4 *puStack_160;
  undefined8 local_158;
  ulonglong uStack_150;
  void *local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  ulonglong local_130;
  void *local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  ulonglong uStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 local_f0;
  void *local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  ulonglong uStack_d0;
  undefined4 local_c8 [2];
  longlong local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined1 local_a0;
  longlong local_98;
  undefined8 local_90;
  longlong local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_328;
  local_308 = local_308 & 0xffffffff00000000;
  local_2f8 = (longlong *)*param_1;
  pppuVar15 = (undefined ***)param_1[1];
  uStack_b8 = 0;
  local_b0 = 0;
  local_a8 = 0xf;
  local_c0 = 0;
  local_98 = 0;
  local_90 = 0;
  local_300 = pppuVar15;
  local_1f0 = param_2;
  local_98 = FUN_140e361a4(0x58);
  *(longlong *)local_98 = local_98;
  *(longlong *)(local_98 + 8) = local_98;
  *(longlong *)(local_98 + 0x10) = local_98;
  *(undefined2 *)(local_98 + 0x18) = 0x101;
  uStack_80 = 0;
  local_78 = 0;
  uStack_70 = 0xf;
  local_88 = 0;
  local_230[0] = std::_Func_impl_no_alloc<>::vftable;
  local_168 = local_230;
  local_f8 = 8;
  local_f0 = 0xf;
  local_108 = 0x657079745f79656b;
  uStack_100 = 0;
  bVar6 = false;
  bVar5 = false;
  bVar4 = false;
  bVar3 = false;
  bVar2 = false;
  local_308._4_4_ = (undefined4)((ulonglong)local_230 >> 0x20);
  local_308._0_4_ = 1;
  puVar12 = (undefined8 *)((undefined8 *)*param_2)[1];
  cVar9 = *(char *)((longlong)puVar12 + 0x19);
  local_1f8 = local_230;
  puVar7 = (undefined8 *)*param_2;
  while (cVar9 == '\0') {
    puVar14 = puVar12 + 4;
    uVar17 = puVar12[6];
    if (0xf < (ulonglong)puVar12[7]) {
      puVar14 = (undefined8 *)*puVar14;
    }
    uVar18 = uVar17;
    if (8 < uVar17) {
      uVar18 = 8;
    }
    iVar10 = memcmp(puVar14,&local_108,uVar18);
    if (iVar10 == 0) {
      if (uVar17 < 8) {
        cVar9 = -1;
        goto LAB_1404421a1;
      }
      if (8 < uVar17) goto LAB_14044219f;
LAB_1404421ab:
      puVar14 = (undefined8 *)*puVar12;
    }
    else {
      if (iVar10 < 0) {
        cVar9 = -1;
      }
      else {
LAB_14044219f:
        cVar9 = '\x01';
      }
LAB_1404421a1:
      if (-1 < cVar9) goto LAB_1404421ab;
      puVar14 = (undefined8 *)puVar12[2];
      puVar12 = puVar7;
    }
    pppuVar15 = local_300;
    puVar7 = puVar12;
    puVar12 = puVar14;
    cVar9 = *(char *)((longlong)puVar14 + 0x19);
  }
  if (*(char *)((longlong)puVar7 + 0x19) != '\0') goto LAB_140442920;
  puVar12 = puVar7 + 4;
  uVar17 = puVar7[6];
  if (0xf < (ulonglong)puVar7[7]) {
    puVar12 = (undefined8 *)*puVar12;
  }
  sVar19 = 8;
  if (uVar17 < 8) {
    sVar19 = uVar17;
  }
  iVar10 = memcmp(&local_108,puVar12,sVar19);
  if (iVar10 == 0) {
    if (8 < uVar17) {
      cVar9 = -1;
      goto LAB_140442208;
    }
    if (uVar17 < 8) goto LAB_140442206;
  }
  else {
    if (iVar10 < 0) {
      cVar9 = -1;
    }
    else {
LAB_140442206:
      cVar9 = '\x01';
    }
LAB_140442208:
    if (cVar9 < '\0') {
LAB_140442920:
                    // WARNING: Subroutine does not return
      std::_Xout_of_range("invalid map<K, T> key");
    }
  }
  pppuVar20 = local_230;
  if (((puVar7 + 8 == (longlong *)0x0) || (*(char *)(puVar7 + 0xc) != '\0')) ||
     (bVar8 = FUN_14043b860(local_230,puVar7 + 8), pppuVar20 = local_1f8, !bVar8)) {
    bVar8 = false;
  }
  else {
    bVar8 = true;
  }
  if (pppuVar20 != (undefined ***)0x0) {
    (*(code *)(*pppuVar20)[4])(pppuVar20,pppuVar20 != local_230);
    local_1f8 = (undefined ***)0x0;
  }
  uVar17 = local_130;
  if (bVar8) {
    puStack_260 = local_c8;
    local_270 = std::_Func_impl_no_alloc<>::vftable;
    local_168 = &local_270;
    uStack_140 = 0;
    local_138 = 2;
    local_130 = 0xf;
    local_148 = (void *)0x6469;
    local_308._0_4_ = 3;
    puVar12 = (undefined8 *)((undefined8 *)*param_2)[1];
    cVar9 = *(char *)((longlong)puVar12 + 0x19);
    puStack_160 = puStack_260;
    local_238 = &local_270;
    puVar7 = (undefined8 *)*param_2;
    local_268 = pppuVar15;
    while (cVar9 == '\0') {
      puVar14 = puVar12 + 4;
      uVar17 = puVar12[6];
      if (0xf < (ulonglong)puVar12[7]) {
        puVar14 = (undefined8 *)*puVar14;
      }
      uVar18 = uVar17;
      if (2 < uVar17) {
        uVar18 = 2;
      }
      iVar10 = memcmp(puVar14,&local_148,uVar18);
      if (iVar10 == 0) {
        if (uVar17 < 2) {
          cVar9 = -1;
          goto LAB_140442341;
        }
        if (2 < uVar17) goto LAB_14044233f;
LAB_14044234b:
        puVar14 = (undefined8 *)*puVar12;
      }
      else {
        if (iVar10 < 0) {
          cVar9 = -1;
        }
        else {
LAB_14044233f:
          cVar9 = '\x01';
        }
LAB_140442341:
        if (-1 < cVar9) goto LAB_14044234b;
        puVar14 = (undefined8 *)puVar12[2];
        puVar12 = puVar7;
      }
      puVar7 = puVar12;
      puVar12 = puVar14;
      cVar9 = *(char *)((longlong)puVar14 + 0x19);
    }
    uVar17 = 0xf;
    if (*(char *)((longlong)puVar7 + 0x19) != '\0') goto LAB_140442913;
    puVar12 = puVar7 + 4;
    uVar18 = puVar7[6];
    if (0xf < (ulonglong)puVar7[7]) {
      puVar12 = (undefined8 *)*puVar12;
    }
    sVar19 = 2;
    if (uVar18 < 2) {
      sVar19 = uVar18;
    }
    iVar10 = memcmp(&local_148,puVar12,sVar19);
    if (iVar10 == 0) {
      if (2 < uVar18) {
        cVar9 = -1;
        goto LAB_1404423a8;
      }
      if (uVar18 < 2) goto LAB_1404423a6;
    }
    else {
      if (iVar10 < 0) {
        cVar9 = -1;
      }
      else {
LAB_1404423a6:
        cVar9 = '\x01';
      }
LAB_1404423a8:
      if (cVar9 < '\0') {
LAB_140442913:
                    // WARNING: Subroutine does not return
        std::_Xout_of_range("invalid map<K, T> key");
      }
    }
    pppuVar15 = &local_270;
    if (((puVar7 + 8 == (undefined8 *)0x0) || (*(char *)(puVar7 + 0xc) != '\0')) ||
       (uVar11 = FUN_14043b900((longlong)&local_270,puVar7 + 8), pppuVar15 = local_238,
       (char)uVar11 == '\0')) {
      bVar8 = false;
    }
    else {
      bVar8 = true;
    }
    if (pppuVar15 != (undefined ***)0x0) {
      (*(code *)(*pppuVar15)[4])(pppuVar15,pppuVar15 != &local_270);
      local_238 = (undefined ***)0x0;
    }
    bVar2 = false;
    bVar3 = false;
    bVar4 = false;
    bVar5 = false;
    bVar6 = true;
    if (bVar8) {
      local_168 = local_2b0;
      local_2b0[0] = std::_Func_impl_no_alloc<>::vftable;
      local_278 = local_2b0;
      local_300 = local_2b0;
      local_68 = (void *)0x0;
      uStack_60 = 0;
      local_58 = 0;
      uStack_50 = 0;
      FUN_1400ff800(&local_68,"subcomponent_type",0x11);
      bVar6 = true;
      bVar5 = true;
      bVar4 = false;
      bVar3 = false;
      bVar2 = false;
      local_308._0_4_ = 7;
      puVar12 = FUN_140441180(param_2,&local_68);
      if ((puVar12 != (undefined8 *)0x0) && (*(char *)(puVar12 + 4) == '\0')) {
        if (local_278 == (undefined ***)0x0) {
                    // WARNING: Subroutine does not return
          std::_Xbad_function_call();
        }
        cVar9 = (*(code *)(*local_278)[2])(local_278,puVar12);
        if (cVar9 != '\0') {
          local_c8[0] = *(undefined4 *)puVar12;
          if (local_278 != (undefined ***)0x0) {
            (*(code *)(*local_278)[4])
                      (local_278,CONCAT71((int7)((ulonglong)local_2b0 >> 8),local_278 != local_2b0))
            ;
            local_278 = (undefined ***)0x0;
          }
          local_2f0[0] = std::_Func_impl_no_alloc<>::vftable;
          local_2b8 = local_2f0;
          local_168 = local_2f0;
          local_118 = 9;
          uStack_110 = 0xf;
          local_128 = (void *)0x6574707972636e65;
          uStack_120 = 100;
          local_308._0_4_ = 0xf;
          plVar13 = FUN_140441180(param_2,&local_128);
          if ((plVar13 != (longlong *)0x0) && ((char)plVar13[4] == '\0')) {
            if (local_2b8 == (undefined ***)0x0) {
                    // WARNING: Subroutine does not return
              std::_Xbad_function_call();
            }
            cVar9 = (*(code *)(*local_2b8)[2])(local_2b8,plVar13);
            if (cVar9 != '\0') {
              local_a0 = *plVar13 != 0;
              if (local_2b8 != (undefined ***)0x0) {
                (*(code *)(*local_2b8)[4])
                          (local_2b8,
                           CONCAT71((int7)((ulonglong)local_2f0 >> 8),local_2b8 != local_2f0));
                local_2b8 = (undefined ***)0x0;
              }
              local_168 = local_1e8;
              local_1e8[0] = std::_Func_impl_no_alloc<>::vftable;
              local_1b0 = local_1e8;
              uStack_e0 = 0;
              local_d8 = 4;
              uStack_d0 = 0xf;
              local_e8 = (void *)0x626f6c62;
              local_308._0_4_ = 0x1f;
              uVar11 = FUN_140431850(param_2,&local_e8,&local_c0,(longlong *)local_1e8);
              bVar2 = false;
              bVar3 = true;
              bVar4 = true;
              bVar5 = true;
              bVar6 = true;
              if ((char)uVar11 != '\0') {
                local_1a8[0] = std::_Func_impl_no_alloc<>::vftable;
                local_170 = local_1a8;
                puStack_160 = (undefined4 *)0x0;
                local_158 = 7;
                uStack_150 = 0xf;
                local_168 = (undefined ***)0x646975755f6d6b;
                bVar6 = true;
                bVar5 = true;
                bVar4 = true;
                bVar3 = true;
                bVar2 = true;
                local_308._0_4_ = 0x3f;
                uVar11 = FUN_140431850(param_2,&local_168,&local_88,(longlong *)local_1a8);
                if ((char)uVar11 != '\0') {
                  bVar8 = false;
                  goto LAB_14044270f;
                }
              }
              goto LAB_14044270d;
            }
          }
          bVar2 = false;
          bVar3 = false;
          bVar4 = true;
          bVar5 = true;
          bVar6 = true;
          if (local_2b8 != (undefined ***)0x0) {
            (*(code *)(*local_2b8)[4])
                      (local_2b8,CONCAT71((int7)((ulonglong)local_2f0 >> 8),local_2b8 != local_2f0))
            ;
            local_2b8 = (undefined ***)0x0;
            bVar2 = false;
            bVar3 = false;
            bVar4 = true;
            bVar5 = true;
            bVar6 = true;
          }
          goto LAB_14044270d;
        }
      }
      if (local_278 != (undefined ***)0x0) {
        (*(code *)(*local_278)[4])
                  (local_278,CONCAT71((int7)((ulonglong)local_2b0 >> 8),local_278 != local_2b0));
        local_278 = (undefined ***)0x0;
      }
    }
  }
LAB_14044270d:
  bVar8 = true;
LAB_14044270f:
  if ((bVar2) && (0xf < uStack_150)) {
    pppuVar15 = local_168;
    if ((0xfff < uStack_150 + 1) &&
       (pppuVar15 = (undefined ***)local_168[-1],
       0x1f < (ulonglong)((longlong)local_168 + (-8 - (longlong)pppuVar15)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppuVar15);
  }
  if ((bVar3) && (0xf < uStack_d0)) {
    pvVar16 = local_e8;
    if ((0xfff < uStack_d0 + 1) &&
       (pvVar16 = *(void **)((longlong)local_e8 + -8),
       0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar16);
  }
  if ((bVar4) && (0xf < uStack_110)) {
    pvVar16 = local_128;
    if ((0xfff < uStack_110 + 1) &&
       (pvVar16 = *(void **)((longlong)local_128 + -8),
       0x1f < (ulonglong)((longlong)local_128 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar16);
  }
  if ((bVar5) && (0xf < uStack_50)) {
    pvVar16 = local_68;
    if ((0xfff < uStack_50 + 1) &&
       (pvVar16 = *(void **)((longlong)local_68 + -8),
       0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar16);
  }
  if ((bVar6) && (0xf < uVar17)) {
    pvVar16 = local_148;
    if ((0xfff < uVar17 + 1) &&
       (pvVar16 = *(void **)((longlong)local_148 + -8),
       0x1f < (ulonglong)((longlong)local_148 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar16);
  }
  plVar13 = local_2f8;
  if (!bVar8) {
    puVar1 = (undefined4 *)local_2f8[1];
    if (puVar1 == (undefined4 *)local_2f8[2]) {
      FUN_140421360(local_2f8,puVar1,local_c8);
    }
    else {
      FUN_14042fef0(local_2f8,puVar1,local_c8);
      plVar13[1] = plVar13[1] + 0x60;
    }
  }
  FUN_1404370d0((longlong)local_c8);
  FUN_1404219c0(param_2,param_2,*(longlong **)(*param_2 + 8));
  thunk_FUN_140e3676c((void *)*param_2);
  return;
}

/* [VA: 0x140442940 | MOBILeditForensic.exe.c:703351] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_140442940(undefined8 *param_1,undefined4 *param_2)

{
  undefined1 auStack_98 [32];
  ulonglong local_78;
  undefined8 *puStack_70;
  char *local_68;
  undefined8 uStack_60;
  undefined8 local_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined4 local_38;
  undefined8 local_34;
  longlong local_2c;
  undefined8 uStack_24;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_98;
  local_38 = *param_2;
  local_2c = (longlong)(param_2 + 4);
  local_50 = 0x2000000000000000;
  local_34 = *(undefined8 *)(param_2 + 2);
  local_48 = 0x3000000000000004;
  if (0xf < *(ulonglong *)(param_2 + 10)) {
    local_2c = *(longlong *)local_2c;
  }
  uStack_24 = *(undefined8 *)(param_2 + 8);
  local_40 = 0xc00000000000000c;
  puStack_70 = &local_50;
  local_78 = 3;
  local_68 = 
  "\n\t\t\t\t\tSELECT\n\t\t\t\t\t\tke.id,\n\t\t\t\t\t\tke.key_type,\n\t\t\t\t\t\tke.km_uuid,\n\t\t\t\t\t\tbe.subcomponent_type,\n\t\t\t\t\t\tbe.blob,\n\t\t\t\t\t\tEXISTS(SELECT 1 FROM blobmetadata bm WHERE bm.blobentryid = be.id and tag != 4) AS encrypted\n\t\t\t\t\tFROM keyentry ke\n\t\t\t\t\tLEFT JOIN blobentry be ON be.keyentryid = ke.id\n\t\t\t\t\tWHERE ke.domain = {} and ke.namespace = {} and ke.alias = \"{}\""
  ;
  uStack_60 = 0x15b;
  FUN_140433830(param_1,(longlong *)&local_68,&local_78);
  return param_1;
}

/* [VA: 0x140442a40 | MOBILeditForensic.exe.c:703393] */
void FUN_140442a40(longlong *param_1,uint *param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *local_18;
  undefined8 *puStack_10;
  
  puStack_10 = (undefined8 *)*param_1;
  puVar1 = (undefined8 *)puStack_10[1];
  local_18 = puStack_10;
  if (*(char *)((longlong)puVar1 + 0x19) == '\0') {
    puVar2 = puVar1;
    do {
      if (*(uint *)(puVar2 + 4) < *param_2) {
        puVar3 = (undefined8 *)puVar2[2];
      }
      else {
        if ((*(char *)((longlong)puStack_10 + 0x19) != '\0') && (*param_2 < *(uint *)(puVar2 + 4)))
        {
          puStack_10 = puVar2;
        }
        puVar3 = (undefined8 *)*puVar2;
        local_18 = puVar2;
      }
      puVar2 = puVar3;
    } while (*(char *)((longlong)puVar3 + 0x19) == '\0');
  }
  if (*(char *)((longlong)puStack_10 + 0x19) == '\0') {
    puVar1 = (undefined8 *)*puStack_10;
  }
  if (*(char *)((longlong)puVar1 + 0x19) == '\0') {
    do {
      if (*param_2 < *(uint *)(puVar1 + 4)) {
        puVar2 = (undefined8 *)*puVar1;
        puStack_10 = puVar1;
      }
      else {
        puVar2 = (undefined8 *)puVar1[2];
      }
      puVar1 = puVar2;
    } while (*(char *)((longlong)puVar2 + 0x19) == '\0');
  }
  FUN_14043bb70(param_1,(longlong *)&local_18);
  return;
}

/* [VA: 0x140442af0 | MOBILeditForensic.exe.c:703443] */
void FUN_140442af0(longlong *param_1,uint param_2)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *local_18;
  undefined8 *puStack_10;
  
  puStack_10 = (undefined8 *)*param_1;
  puVar2 = (undefined8 *)puStack_10[1];
  cVar1 = *(char *)((longlong)puVar2 + 0x19);
  local_18 = puStack_10;
  puVar3 = puVar2;
  while (cVar1 == '\0') {
    if (*(uint *)(puVar3 + 4) < param_2) {
      puVar4 = (undefined8 *)puVar3[2];
      puVar3 = local_18;
    }
    else {
      if ((*(char *)((longlong)puStack_10 + 0x19) != '\0') && (param_2 < *(uint *)(puVar3 + 4))) {
        puStack_10 = puVar3;
      }
      puVar4 = (undefined8 *)*puVar3;
    }
    local_18 = puVar3;
    puVar3 = puVar4;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
  if (*(char *)((longlong)puStack_10 + 0x19) == '\0') {
    puVar2 = (undefined8 *)*puStack_10;
  }
  cVar1 = *(char *)((longlong)puVar2 + 0x19);
  while (cVar1 == '\0') {
    if (param_2 < *(uint *)(puVar2 + 4)) {
      puVar3 = (undefined8 *)*puVar2;
      puStack_10 = puVar2;
    }
    else {
      puVar3 = (undefined8 *)puVar2[2];
    }
    puVar2 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x19);
  }
  FUN_14043bb70(param_1,(longlong *)&local_18);
  return;
}

/* [VA: 0x140442b80 | MOBILeditForensic.exe.c:703494] */
undefined8 FUN_140442b80(longlong *param_1,undefined8 param_2)

{
  (**(code **)(*param_1 + 0x30))();
  return param_2;
}

/* [VA: 0x140442ba0 | MOBILeditForensic.exe.c:703503] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 FUN_140442ba0(longlong param_1,int param_2,undefined8 *param_3)

{
  undefined1 *puVar1;
  void *_Src;
  undefined1 *puVar2;
  undefined8 ***pppuVar3;
  ulonglong uVar4;
  undefined8 ***pppuVar5;
  undefined8 ****ppppuVar6;
  ulonglong uVar7;
  undefined1 auStack_68 [32];
  undefined8 ***local_48;
  undefined8 uStack_40;
  ulonglong local_38;
  ulonglong uStack_30;
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_68;
  if ((param_2 + 0x80000000U & 0xefffffff) != 0) {
    return (ulonglong)(uint3)(param_2 + 0x80000000U >> 8) << 8;
  }
  _Src = (void *)*param_3;
  local_48 = (undefined8 ****)0x0;
  uStack_40 = 0;
  if (_Src == (void *)param_3[1]) {
    local_38 = 0;
    uStack_30 = 0xf;
    local_48 = (undefined8 ****)0x0;
  }
  else {
    uVar4 = (longlong)param_3[1] - (longlong)_Src;
    uStack_30 = 0xf;
    if (0x7fffffffffffffff < uVar4) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    if (0xf < uVar4) {
      uVar7 = uVar4 | 0xf;
      if (uVar7 < 0x8000000000000000) {
        if (uVar7 < 0x16) {
          uVar7 = 0x16;
        }
        puVar1 = (undefined1 *)(uVar7 + 1);
        if (puVar1 == (undefined1 *)0x0) {
          local_48 = (undefined8 ****)0x0;
          uStack_30 = uVar7;
        }
        else {
          if ((undefined1 *)0xfff < puVar1) {
            puVar2 = (undefined1 *)(uVar7 + 0x28);
            if (puVar2 <= puVar1) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_140442c56;
          }
          local_48 = (undefined8 ***)FUN_140e361a4((size_t)puVar1);
          uStack_30 = uVar7;
        }
      }
      else {
        uVar7 = 0x7fffffffffffffff;
        puVar2 = &DAT_8000000000000027;
LAB_140442c56:
        pppuVar3 = (undefined8 ***)FUN_140e361a4((size_t)puVar2);
        if (pppuVar3 == (undefined8 ***)0x0) goto LAB_140442d9b;
        local_48 = (undefined8 ***)((longlong)pppuVar3 + 0x27U & 0xffffffffffffffe0);
        local_48[-1] = pppuVar3;
        uStack_30 = uVar7;
      }
    }
    ppppuVar6 = &local_48;
    if (0xf < uStack_30) {
      ppppuVar6 = (undefined8 ****)local_48;
    }
    memmove(ppppuVar6,_Src,uVar4);
    local_38 = uVar4;
    *(undefined1 *)((longlong)ppppuVar6 + uVar4) = 0;
  }
  ppppuVar6 = (undefined8 ****)(param_1 + 0x10);
  uVar4 = uStack_30;
  if (ppppuVar6 != &local_48) {
    if (0xf < *(ulonglong *)(param_1 + 0x28)) {
      pppuVar3 = *ppppuVar6;
      pppuVar5 = pppuVar3;
      if ((0xfff < *(ulonglong *)(param_1 + 0x28) + 1) &&
         (pppuVar5 = (undefined8 ***)pppuVar3[-1],
         0x1f < (ulonglong)((longlong)pppuVar3 + (-8 - (longlong)pppuVar5)))) goto LAB_140442d9b;
      thunk_FUN_140e3676c(pppuVar5);
    }
    *(undefined8 *)(param_1 + 0x20) = 0;
    uVar4 = 0xf;
    *(undefined8 *)(param_1 + 0x28) = 0xf;
    *ppppuVar6 = local_48;
    *(undefined8 *)(param_1 + 0x18) = uStack_40;
    local_48 = (undefined8 ***)((ulonglong)local_48 & 0xffffffffffffff00);
    *(ulonglong *)(param_1 + 0x20) = local_38;
    *(ulonglong *)(param_1 + 0x28) = uStack_30;
  }
  if (0xf < uVar4) {
    ppppuVar6 = (undefined8 ****)local_48;
    if ((0xfff < uVar4 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_48[-1],
       0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)ppppuVar6)))) {
LAB_140442d9b:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    uVar4 = thunk_FUN_140e3676c(ppppuVar6);
  }
  return CONCAT71((int7)(uVar4 >> 8),1);
}

/* [VA: 0x140442e00 | MOBILeditForensic.exe.c:703621] */
ulonglong FUN_140442e00(uint *param_1,int param_2,uint param_3,longlong *param_4)

{
  uint uVar1;
  code *pcVar2;
  uint uVar3;
  longlong *plVar4;
  ulonglong uVar5;
  bool bVar6;
  longlong local_30 [5];
  
  uVar5 = (ulonglong)(param_2 + 0xf0000000U);
  if ((param_2 + 0xf0000000U & 0xefffffff) == 0) {
    uVar1 = *param_1;
    if (uVar1 < 0x100002bf) {
      if ((((uVar1 == 0x100002be) ||
           (uVar5 = (ulonglong)(uVar1 + 0xeffffffe), uVar1 + 0xeffffffe == 0)) ||
          (uVar5 = (ulonglong)(uVar1 + 0xeffffff6), uVar1 + 0xeffffff6 == 0)) ||
         (uVar5 = (ulonglong)(uVar1 + 0xeffffed3), uVar1 + 0xeffffed3 == 0)) goto LAB_140442e2a;
      uVar3 = uVar1 + 0xeffffed0;
      uVar5 = (ulonglong)uVar3;
      if (uVar3 == 0) goto LAB_140442e2a;
      bVar6 = uVar3 == 200;
    }
    else {
      uVar5 = (ulonglong)(uVar1 + 0xdfffffff);
      if ((uVar1 + 0xdfffffff == 0) ||
         (uVar5 = (ulonglong)(uVar1 + 0xdffffffc), uVar1 + 0xdffffffc == 0)) goto LAB_140442e2a;
      uVar3 = uVar1 + 0xdffffffb;
      uVar5 = (ulonglong)uVar3;
      if (uVar3 == 0) goto LAB_140442e2a;
      bVar6 = uVar3 == 1;
    }
    if (bVar6) {
LAB_140442e2a:
      param_1[2] = param_3;
      return CONCAT71((int7)(uVar5 >> 8),1);
    }
    if (param_4 != (longlong *)0x0) {
      pcVar2 = *(code **)(*param_4 + 8);
      plVar4 = FUN_140482120(local_30,"Unsupported enum type: %d",(ulonglong)uVar1,
                             (ulonglong)param_3);
      uVar5 = (*pcVar2)(param_4,2,plVar4);
    }
  }
  else {
    uVar5 = (ulonglong)(param_2 + 0xd0000000U);
    if ((param_2 + 0xd0000000U & 0xefffffff) == 0) goto LAB_140442e2a;
  }
  return uVar5 & 0xffffffffffffff00;
}

/* [VA: 0x140442ee0 | MOBILeditForensic.exe.c:703675] */
longlong * FUN_140442ee0(longlong *param_1,longlong *param_2,uint *param_3)

{
  undefined4 uVar1;
  bool bVar2;
  longlong local_28 [2];
  longlong local_18;
  
  FUN_140421e60(param_1,local_28,param_3);
  if (*(char *)(local_18 + 0x19) == '\0') {
    bVar2 = *param_3 < *(uint *)(local_18 + 0x20);
    if (*param_3 == *(uint *)(local_18 + 0x20)) {
      if (*(longlong *)(param_3 + 2) == *(longlong *)(local_18 + 0x28)) {
        uVar1 = FUN_14041eed0((undefined8 *)(param_3 + 4),(undefined8 *)(local_18 + 0x30));
        bVar2 = (bool)((byte)uVar1 >> 7);
      }
      else {
        bVar2 = *(longlong *)(param_3 + 2) < *(longlong *)(local_18 + 0x28);
      }
    }
    if (bVar2 == false) {
      *param_2 = local_18;
      return param_2;
    }
  }
  *param_2 = *param_1;
  return param_2;
}

/* [VA: 0x140442fc0 | MOBILeditForensic.exe.c:703706] */
longlong * FUN_140442fc0(longlong *param_1,longlong *param_2,uint *param_3)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  undefined4 uVar4;
  longlong *plVar5;
  longlong lVar6;
  uint *puVar7;
  bool bVar8;
  longlong local_38 [2];
  longlong local_28;
  
  plVar1 = (longlong *)param_1[3];
  FUN_140421e60(plVar1,local_38,param_3);
  lVar6 = local_28;
  if (*(char *)(local_28 + 0x19) == '\0') {
    bVar8 = *param_3 < *(uint *)(local_28 + 0x20);
    if (*param_3 == *(uint *)(local_28 + 0x20)) {
      if (*(longlong *)(param_3 + 2) == *(longlong *)(local_28 + 0x28)) {
        uVar4 = FUN_14041eed0((undefined8 *)(param_3 + 4),(undefined8 *)(local_28 + 0x30));
        bVar8 = (bool)((byte)uVar4 >> 7);
      }
      else {
        bVar8 = *(longlong *)(param_3 + 2) < *(longlong *)(local_28 + 0x28);
      }
    }
    if ((bVar8 == false) && (lVar6 != *plVar1)) goto LAB_1404430d7;
  }
  cVar3 = (**(code **)(*param_1 + 0x10))(param_1,param_3);
  if (cVar3 == '\0') {
    puVar7 = param_3 + 4;
    plVar1 = (longlong *)param_1[1];
    pcVar2 = *(code **)(*plVar1 + 8);
    if (0xf < *(ulonglong *)(param_3 + 10)) {
      puVar7 = *(uint **)(param_3 + 4);
    }
    plVar5 = FUN_140482120(local_38,"Failed to load keystore entry %d_%s",
                           *(undefined8 *)(param_3 + 2),puVar7);
    (*pcVar2)(plVar1,3,plVar5);
  }
  plVar1 = (longlong *)param_1[3];
  FUN_140421e60(plVar1,local_38,param_3);
  if (*(char *)(local_28 + 0x19) == '\0') {
    bVar8 = *param_3 < *(uint *)(local_28 + 0x20);
    if (*param_3 == *(uint *)(local_28 + 0x20)) {
      if (*(longlong *)(param_3 + 2) == *(longlong *)(local_28 + 0x28)) {
        uVar4 = FUN_14041eed0((undefined8 *)(param_3 + 4),(undefined8 *)(local_28 + 0x30));
        bVar8 = (bool)((byte)uVar4 >> 7);
      }
      else {
        bVar8 = *(longlong *)(param_3 + 2) < *(longlong *)(local_28 + 0x28);
      }
    }
    lVar6 = local_28;
    if (bVar8 == false) goto LAB_1404430d7;
  }
  lVar6 = *plVar1;
LAB_1404430d7:
  *param_2 = lVar6;
  return param_2;
}

/* [VA: 0x140443110 | MOBILeditForensic.exe.c:703772] */
int FUN_140443110(void)

{
  short sVar1;
  
  sVar1 = _fdclass();
  return (int)sVar1;
}

/* [VA: 0x140443120 | MOBILeditForensic.exe.c:703783] */
int FUN_140443120(void)

{
  short sVar1;
  
  sVar1 = _dclass();
  return (int)sVar1;
}

/* [VA: 0x140443130 | MOBILeditForensic.exe.c:703794] */
int FUN_140443130(void)

{
  short sVar1;
  
  sVar1 = _ldclass();
  return (int)sVar1;
}

/* [VA: 0x1404432e0 | MOBILeditForensic.exe.c:703805] */
int * FUN_1404432e0(undefined8 *param_1,uint *param_2,undefined8 param_3,uint *param_4)

{
  undefined8 *puVar1;
  int *piVar2;
  
  puVar1 = (undefined8 *)FUN_140443e50(param_1,param_2,param_3,param_4);
  piVar2 = (int *)*puVar1;
  while( true ) {
    if (piVar2 == (int *)puVar1[1]) {
      return (int *)0x0;
    }
    if (*piVar2 == (int)param_3) break;
    piVar2 = piVar2 + 0x18;
  }
  return piVar2;
}

/* [VA: 0x1404433e0 | MOBILeditForensic.exe.c:703825] */
undefined8 FUN_1404433e0(longlong *param_1,undefined8 param_2)

{
  (**(code **)(*param_1 + 0x28))();
  return param_2;
}

/* [VA: 0x140443410 | MOBILeditForensic.exe.c:703834] */
ulonglong FUN_140443410(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  code *pcVar2;
  longlong lVar3;
  longlong *plVar4;
  ulonglong uVar5;
  longlong local_28 [4];
  
  lVar3 = FUN_140484c70(param_1 + 0x40);
  if ((char)lVar3 == '\0') {
    plVar1 = *(longlong **)(param_1 + 8);
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar4 = FUN_140482120(local_28,"Failed opening keystore persistent database",param_3,param_4);
    uVar5 = (*pcVar2)(plVar1,3,plVar4);
    return uVar5 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar3 >> 8),1);
}

/* [VA: 0x140443470 | MOBILeditForensic.exe.c:703857] */
bool FUN_140443470(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  code *pcVar1;
  longlong *****ppppplVar2;
  longlong ******pppppplVar3;
  longlong *****ppppplVar4;
  char cVar5;
  longlong *plVar6;
  longlong ******pppppplVar7;
  longlong *plVar8;
  int iVar9;
  longlong *****ppppplVar10;
  longlong ******pppppplVar11;
  bool bVar12;
  longlong *****local_58;
  longlong *****ppppplStack_50;
  longlong local_48;
  longlong local_40 [5];
  
  local_58 = (longlong *****)0x0;
  ppppplStack_50 = (longlong *****)0x0;
  local_48 = 0;
  plVar6 = (longlong *)(param_1 + 0x20);
  pppppplVar11 = &local_58;
  cVar5 = (**(code **)(**(longlong **)(param_1 + 8) + 0x20))(*(longlong **)(param_1 + 8),plVar6);
  ppppplVar4 = ppppplStack_50;
  pppppplVar3 = (longlong ******)local_58;
  if (cVar5 == '\0') {
    plVar8 = *(longlong **)(param_1 + 8);
    pcVar1 = *(code **)(*plVar8 + 8);
    if (0xf < *(ulonglong *)(param_1 + 0x38)) {
      plVar6 = (longlong *)*plVar6;
    }
    plVar6 = FUN_140482120(local_40,"Cannot list keystore directory %s",plVar6,param_4);
    (*pcVar1)(plVar8,3,plVar6);
    bVar12 = false;
  }
  else {
    for (; pppppplVar3 != (longlong ******)ppppplVar4; pppppplVar3 = pppppplVar3 + 4) {
      pppppplVar7 = pppppplVar3;
      if ((longlong *****)0xf < pppppplVar3[3]) {
        pppppplVar7 = (longlong ******)*pppppplVar3;
      }
      if ((longlong *****)0x4 < pppppplVar3[2]) {
        iVar9 = *(int *)pppppplVar7 + -0x72657375;
        if (iVar9 == 0) {
          iVar9 = *(byte *)((longlong)pppppplVar7 + 4) - 0x5f;
        }
        if (iVar9 == 0) {
          plVar6 = *(longlong **)(param_1 + 0x48);
          if (plVar6 == *(longlong **)(param_1 + 0x50)) {
            pppppplVar11 = pppppplVar3;
            FUN_14030de90((longlong *)(param_1 + 0x40),plVar6,pppppplVar3);
          }
          else {
            FUN_140293c50(plVar6,pppppplVar3);
            *(longlong *)(param_1 + 0x48) = *(longlong *)(param_1 + 0x48) + 0x20;
          }
        }
      }
    }
    if (*(longlong *)(param_1 + 0x40) == *(longlong *)(param_1 + 0x48)) {
      plVar6 = *(longlong **)(param_1 + 8);
      pcVar1 = *(code **)(*plVar6 + 8);
      plVar8 = FUN_140482120(local_40,"No user folders were found",pppppplVar11,param_4);
      (*pcVar1)(plVar6,3,plVar8);
    }
    bVar12 = *(longlong *)(param_1 + 0x40) != *(longlong *)(param_1 + 0x48);
  }
  ppppplVar4 = ppppplStack_50;
  pppppplVar11 = (longlong ******)local_58;
  if ((longlong ******)local_58 != (longlong ******)0x0) {
    for (; pppppplVar11 != (longlong ******)ppppplVar4; pppppplVar11 = pppppplVar11 + 4) {
      if ((longlong *****)0xf < pppppplVar11[3]) {
        ppppplVar2 = *pppppplVar11;
        ppppplVar10 = ppppplVar2;
        if ((0xfff < (longlong)pppppplVar11[3] + 1U) &&
           (ppppplVar10 = (longlong *****)ppppplVar2[-1],
           0x1f < (ulonglong)((longlong)ppppplVar2 + (-8 - (longlong)ppppplVar10))))
        goto LAB_140443650;
        thunk_FUN_140e3676c(ppppplVar10);
      }
      pppppplVar11[2] = (longlong *****)0x0;
      pppppplVar11[3] = (longlong *****)0xf;
      *(undefined1 *)pppppplVar11 = 0;
    }
    pppppplVar11 = (longlong ******)local_58;
    if ((0xfff < (local_48 - (longlong)local_58 & 0xffffffffffffffe0U)) &&
       (pppppplVar11 = (longlong ******)local_58[-1],
       (undefined1 *)0x1f < (undefined1 *)((longlong)local_58 + (-8 - (longlong)pppppplVar11)))) {
LAB_140443650:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppplVar11);
  }
  return bVar12;
}

/* [VA: 0x140443680 | MOBILeditForensic.exe.c:703959] */
undefined8 FUN_140443680(longlong *param_1,longlong *param_2,undefined8 param_3,longlong *param_4)

{
  int *piVar1;
  code *pcVar2;
  undefined8 *puVar3;
  bool bVar4;
  bool bVar5;
  char cVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong **pplVar10;
  int iVar11;
  longlong lVar12;
  undefined8 uVar13;
  longlong **pplVar14;
  bool bVar15;
  longlong *local_res8;
  longlong *local_res18 [2];
  longlong local_98;
  longlong lStack_90;
  longlong *local_78;
  longlong *plStack_70;
  longlong local_68;
  longlong local_60 [5];
  
  plVar7 = (longlong *)0x0;
  plVar9 = param_1 + 2;
  lVar12 = *plVar9;
  FUN_140421930(plVar9,plVar9,*(longlong **)(lVar12 + 8));
  *(longlong *)(lVar12 + 8) = lVar12;
  *(longlong *)lVar12 = lVar12;
  *(longlong *)(lVar12 + 0x10) = lVar12;
  param_1[3] = 0;
  local_78 = (longlong *)0x0;
  plStack_70 = (longlong *)0x0;
  local_68 = 0;
  pplVar10 = &local_78;
  cVar6 = (**(code **)(*(longlong *)*param_1 + 0x20))((longlong *)*param_1,param_2);
  if (cVar6 == '\0') {
    plVar9 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar9 + 8);
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (longlong *)*param_2;
    }
    plVar7 = FUN_140482120(&local_98,"Cannot list keystore directory %s",param_2,param_4);
    (*pcVar2)(plVar9,3,plVar7);
    uVar13 = 0;
  }
  else {
    bVar5 = false;
    bVar4 = false;
    for (plVar9 = local_78; plVar9 != plStack_70; plVar9 = plVar9 + 4) {
      param_4 = (longlong *)plVar9[3];
      plVar8 = plVar9;
      if (&DAT_0000000f < param_4) {
        plVar8 = (longlong *)*plVar9;
      }
      pplVar10 = (longlong **)plVar9[2];
      if (&DAT_00000004 < pplVar10) {
        iVar11 = (int)*plVar8 + -0x72657375;
        if (iVar11 == 0) {
          iVar11 = *(byte *)((longlong)plVar8 + 4) - 0x5f;
        }
        bVar15 = iVar11 == 0;
      }
      else {
        bVar15 = false;
      }
      bVar5 = (bool)(bVar5 | bVar15);
      plVar8 = plVar9;
      if (&DAT_0000000f < param_4) {
        plVar8 = (longlong *)*plVar9;
      }
      if (pplVar10 == (longlong **)&DAT_00000011) {
        lVar12 = *plVar8 + -0x6574736973726570;
        if ((lVar12 == 0) && (lVar12 = plVar8[1] + -0x74696c71732e746e, lVar12 == 0)) {
          lVar12 = (ulonglong)*(byte *)(plVar8 + 2) - 0x65;
        }
        bVar15 = lVar12 == 0;
      }
      else {
        bVar15 = false;
      }
      bVar4 = (bool)(bVar4 | bVar15);
    }
    pplVar14 = (longlong **)(param_1 + 2);
    if (bVar4) {
      plVar9 = (longlong *)FUN_140e361a4(0x58);
      local_res8 = plVar9;
      if (plVar9 != (longlong *)0x0) {
        param_4 = FUN_140293c50(local_60,param_2);
        if (param_1[1] != 0) {
          LOCK();
          piVar1 = (int *)(param_1[1] + 8);
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        local_98 = *param_1;
        lStack_90 = param_1[1];
        plVar7 = FUN_140435c20(plVar9,&local_98,pplVar14,param_4);
        pplVar10 = pplVar14;
      }
      local_res18[0] = plVar7;
      cVar6 = (**(code **)(*plVar7 + 8))(plVar7);
      if (cVar6 == '\0') {
        if (plVar7 != (longlong *)0x0) {
          (**(code **)*plVar7)(plVar7,1);
        }
        plVar9 = (longlong *)*param_1;
        pcVar2 = *(code **)(*plVar9 + 8);
        pplVar10 = (longlong **)
                   FUN_140482120(local_60,"Failed to initialize the keystore database loader",
                                 pplVar10,param_4);
        (*pcVar2)(plVar9,3);
      }
      else {
        local_res18[0] = (longlong *)0x0;
        puVar3 = (undefined8 *)param_1[5];
        if (puVar3 == (undefined8 *)param_1[6]) {
          pplVar10 = &local_res8;
          local_res8 = plVar7;
          FUN_1404215c0(param_1 + 4,puVar3,pplVar10);
        }
        else {
          local_res8 = (longlong *)0x0;
          *puVar3 = plVar7;
          param_1[5] = param_1[5] + 8;
        }
        if (local_res8 != (longlong *)0x0) {
          (**(code **)*local_res8)(local_res8,1);
        }
      }
    }
    if (bVar5) {
      pplVar10 = (longlong **)(param_1 + 2);
      FUN_140432ed0(&local_res8,param_1,pplVar10,param_2);
      plVar9 = local_res8;
      cVar6 = (**(code **)(*local_res8 + 8))(local_res8);
      param_4 = param_2;
      if (cVar6 == '\0') {
        if (plVar9 != (longlong *)0x0) {
          (**(code **)*plVar9)(plVar9,1);
          param_4 = param_2;
        }
        plVar9 = (longlong *)*param_1;
        pcVar2 = *(code **)(*plVar9 + 8);
        pplVar10 = (longlong **)
                   FUN_140482120(local_60,"Failed to initialize the keystore directories loader",
                                 pplVar10,param_4);
        (*pcVar2)(plVar9,3);
      }
      else {
        local_res8 = (longlong *)0x0;
        local_res18[0] = plVar9;
        puVar3 = (undefined8 *)param_1[5];
        if (puVar3 == (undefined8 *)param_1[6]) {
          pplVar10 = local_res18;
          FUN_1404215c0(param_1 + 4,puVar3,pplVar10);
          param_4 = param_2;
        }
        else {
          local_res18[0] = (longlong *)0x0;
          *puVar3 = plVar9;
          param_1[5] = param_1[5] + 8;
        }
        if (local_res18[0] != (longlong *)0x0) {
          (**(code **)*local_res18[0])(local_res18[0],1);
        }
      }
    }
    if (param_1[4] == param_1[5]) {
      plVar9 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar9 + 8);
      plVar7 = FUN_140482120(local_60,"Failed to initialize any keystore loader",pplVar10,param_4);
      (*pcVar2)(plVar9,3,plVar7);
      uVar13 = 0;
    }
    else {
      uVar13 = 1;
    }
  }
  if (local_78 != (longlong *)0x0) {
    FUN_14030de00(local_78,plStack_70);
    plVar9 = local_78;
    if ((0xfff < (local_68 - (longlong)local_78 & 0xffffffffffffffe0U)) &&
       (plVar9 = (longlong *)local_78[-1],
       0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)plVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar9);
  }
  return uVar13;
}

/* [VA: 0x140443a30 | MOBILeditForensic.exe.c:704158] */
undefined8 * FUN_140443a30(undefined8 *param_1,ulonglong param_2,void *param_3,ulonglong param_4)

{
  void *_Src;
  ulonglong uVar1;
  undefined8 *puVar2;
  size_t _Size;
  byte local_res8;
  
  uVar1 = param_1[2];
  if (uVar1 < param_2) {
                    // WARNING: Subroutine does not return
    FUN_140313790();
  }
  if (param_1[3] - uVar1 < param_4) {
    puVar2 = FUN_140404e80(param_1,param_4,(ulonglong)local_res8,param_2,param_3,param_4);
    return puVar2;
  }
  param_1[2] = uVar1 + param_4;
  puVar2 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar2 = (undefined8 *)*param_1;
  }
  _Src = (void *)((longlong)puVar2 + param_2);
  _Size = param_4;
  if ((_Src < (void *)((longlong)param_3 + param_4)) &&
     (param_3 <= (void *)((longlong)puVar2 + uVar1))) {
    if (param_3 < _Src) {
      _Size = (longlong)_Src - (longlong)param_3;
    }
    else {
      _Size = 0;
    }
  }
  memmove((void *)((longlong)_Src + param_4),_Src,(uVar1 - param_2) + 1);
  memcpy(_Src,param_3,_Size);
  memcpy((void *)(_Size + (longlong)_Src),(void *)((longlong)param_3 + param_4 + _Size),
         param_4 - _Size);
  return param_1;
}

/* [VA: 0x140443b20 | MOBILeditForensic.exe.c:704201] */
void FUN_140443b20(longlong *param_1,undefined4 *param_2)

{
  longlong lVar1;
  longlong *plVar2;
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
  plVar2 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plVar2 + 4) = *param_2;
  *(undefined4 *)(plVar2 + 5) = param_2[2];
  plVar2[6] = *(longlong *)(param_2 + 4);
  plStack_30 = plVar2;
  FUN_140293c50(plVar2 + 7,(undefined8 *)(param_2 + 6));
  *plVar2 = lVar1;
  plVar2[1] = lVar1;
  plVar2[2] = lVar1;
  *(undefined2 *)(plVar2 + 3) = 0;
  local_28 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_28 + 0x19) == '\0') {
    plVar3 = local_28;
    do {
      local_28 = plVar3;
      if (*(uint *)(plVar2 + 4) < *(uint *)(local_28 + 4)) {
        plVar3 = (longlong *)*local_28;
      }
      else {
        plVar3 = (longlong *)local_28[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plVar2 + 4) < *(uint *)(local_28 + 4));
  }
  uStack_20 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    plStack_30 = (longlong *)CONCAT44(uStack_1c,uVar4);
    local_38 = local_28;
    FUN_14043d070(param_1,(longlong *)&local_38,plVar2);
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}

/* [VA: 0x140443c20 | MOBILeditForensic.exe.c:704255] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

bool FUN_140443c20(longlong *param_1,undefined8 *param_2,undefined8 param_3,longlong *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  void *pvVar9;
  size_t sVar10;
  undefined1 auStack_78 [32];
  undefined8 *local_58;
  undefined8 *local_50;
  void *local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  ulonglong uStack_30;
  ulonglong local_28;
  size_t sVar11;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_78;
  local_50 = param_2;
  if (*param_1 == 0) {
    puVar7 = (undefined8 *)FUN_140e361a4(0x48);
    local_58 = puVar7;
    if (puVar7 == (undefined8 *)0x0) {
      puVar7 = (undefined8 *)0x0;
    }
    else {
      *puVar7 = 0;
      puVar7[1] = 0;
      *(undefined4 *)(puVar7 + 1) = 1;
      *(undefined4 *)((longlong)puVar7 + 0xc) = 1;
      *puVar7 = std::_Ref_count_obj2<>::vftable;
      if (param_2[1] != 0) {
        LOCK();
        piVar1 = (int *)(param_2[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_48 = (void *)*param_2;
      uStack_40 = param_2[1];
      FUN_140435b60(puVar7 + 2,&local_48);
    }
    *param_1 = (longlong)(puVar7 + 2);
    plVar4 = (longlong *)param_1[1];
    param_1[1] = (longlong)puVar7;
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar4 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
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
    }
    plVar4 = (longlong *)*param_1;
    local_48 = (void *)0x0;
    uStack_40 = 0;
    local_38 = 0;
    uStack_30 = 0;
    sVar11 = 0xffffffffffffffff;
    do {
      sVar10 = sVar11 + 1;
      lVar5 = sVar11 + 1;
      sVar11 = sVar10;
    } while ("/data/misc/keystore/"[lVar5] != '\0');
    FUN_1400ff800(&local_48,"/data/misc/keystore/",sVar10);
    uVar8 = FUN_140443680(plVar4,(longlong *)&local_48,sVar10,param_4);
    if (0xf < uStack_30) {
      pvVar9 = local_48;
      if ((0xfff < uStack_30 + 1) &&
         (pvVar9 = *(void **)((longlong)local_48 + -8),
         0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar9);
    }
    if ((char)uVar8 == '\0') {
      *param_1 = 0;
      plVar4 = (longlong *)param_1[1];
      param_1[1] = 0;
      if (plVar4 != (longlong *)0x0) {
        LOCK();
        plVar2 = plVar4 + 1;
        lVar5 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar5 == 1) {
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
      }
    }
  }
  lVar5 = *param_1;
  plVar4 = (longlong *)param_2[1];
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
  }
  return lVar5 != 0;
}

/* [VA: 0x140443e50 | MOBILeditForensic.exe.c:704397] */
undefined * FUN_140443e50(undefined8 *param_1,uint *param_2,undefined8 param_3,uint *param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  code *pcVar3;
  char cVar4;
  undefined4 uVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong lVar8;
  uint *puVar9;
  longlong *plVar10;
  bool bVar11;
  longlong local_48 [2];
  longlong local_38;
  
  if ((*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
               0x74) < DAT_143665fcc) && (FUN_140e3681c(&DAT_143665fcc), DAT_143665fcc == -1)) {
    atexit((_func_5014 *)&LAB_1418c48d0);
    _Init_thread_footer(&DAT_143665fcc);
  }
  plVar10 = (longlong *)param_1[4];
  plVar7 = (longlong *)param_1[5];
  do {
    if (plVar10 == plVar7) {
      puVar9 = param_2 + 4;
      plVar10 = (longlong *)*param_1;
      pcVar3 = *(code **)(*plVar10 + 8);
      if (0xf < *(ulonglong *)(param_2 + 10)) {
        puVar9 = *(uint **)puVar9;
      }
      plVar7 = FUN_140482120(local_48,"No keystore entry with alias %s",puVar9,param_4);
      (*pcVar3)(plVar10,2,plVar7);
      return &DAT_143665f98;
    }
    plVar1 = (longlong *)*plVar10;
    plVar2 = (longlong *)plVar1[3];
    FUN_140421e60(plVar2,local_48,param_2);
    lVar8 = local_38;
    if (*(char *)(local_38 + 0x19) == '\0') {
      bVar11 = *param_2 < *(uint *)(local_38 + 0x20);
      if (*param_2 == *(uint *)(local_38 + 0x20)) {
        if (*(longlong *)(param_2 + 2) == *(longlong *)(local_38 + 0x28)) {
          uVar5 = FUN_14041eed0((undefined8 *)(param_2 + 4),(undefined8 *)(local_38 + 0x30));
          bVar11 = (bool)((byte)uVar5 >> 7);
        }
        else {
          bVar11 = *(longlong *)(param_2 + 2) < *(longlong *)(local_38 + 0x28);
        }
      }
      if ((bVar11 != false) || (lVar8 == *plVar2)) goto LAB_140443f1a;
    }
    else {
LAB_140443f1a:
      cVar4 = (**(code **)(*plVar1 + 0x10))(plVar1,param_2);
      if (cVar4 == '\0') {
        param_4 = param_2 + 4;
        plVar2 = (longlong *)plVar1[1];
        pcVar3 = *(code **)(*plVar2 + 8);
        if (0xf < *(ulonglong *)(param_2 + 10)) {
          param_4 = *(uint **)(param_2 + 4);
        }
        plVar6 = FUN_140482120(local_48,"Failed to load keystore entry %d_%s",
                               *(undefined8 *)(param_2 + 2),param_4);
        (*pcVar3)(plVar2,3,plVar6);
      }
      plVar1 = (longlong *)plVar1[3];
      FUN_140421e60(plVar1,local_48,param_2);
      lVar8 = local_38;
      if (*(char *)(local_38 + 0x19) == '\0') {
        bVar11 = *param_2 < *(uint *)(local_38 + 0x20);
        if (*param_2 == *(uint *)(local_38 + 0x20)) {
          if (*(longlong *)(param_2 + 2) == *(longlong *)(local_38 + 0x28)) {
            uVar5 = FUN_14041eed0((undefined8 *)(param_2 + 4),(undefined8 *)(local_38 + 0x30));
            bVar11 = (bool)((byte)uVar5 >> 7);
          }
          else {
            bVar11 = *(longlong *)(param_2 + 2) < *(longlong *)(local_38 + 0x28);
          }
        }
        if (bVar11 == false) goto LAB_140443fb7;
      }
      lVar8 = *plVar1;
    }
LAB_140443fb7:
    if (lVar8 != param_1[2]) {
      return (undefined *)(lVar8 + 0x50);
    }
    plVar10 = plVar10 + 1;
  } while( true );
}

/* [VA: 0x140444070 | MOBILeditForensic.exe.c:704492] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 FUN_140444070(longlong param_1,uint *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  void *pvVar10;
  undefined4 *puVar11;
  undefined ***pppuVar12;
  undefined4 ***pppuVar13;
  bool bVar14;
  undefined1 auStack_168 [32];
  undefined4 *local_148;
  undefined4 *puStack_140;
  longlong local_138;
  undefined ***local_130;
  longlong *local_128;
  undefined8 *puStack_120;
  longlong *local_118;
  longlong *local_108;
  longlong *plStack_100;
  undefined4 **local_e8;
  longlong local_e0;
  undefined **local_d8;
  code *local_d0;
  undefined ***local_a0;
  void *local_98 [3];
  ulonglong local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  uint local_60;
  undefined8 local_5c;
  uint *local_54;
  undefined8 uStack_4c;
  ulonglong local_40;
  
  local_40 = DAT_143526600 ^ (ulonglong)auStack_168;
  local_148 = (undefined4 *)0x0;
  puStack_140 = (undefined4 *)0x0;
  local_138 = 0;
  local_e8 = &local_148;
  lVar1 = param_1 + 0x40;
  local_130 = &local_d8;
  local_d8 = std::_Func_impl_no_alloc<>::vftable;
  local_d0 = FUN_140442020;
  local_a0 = &local_d8;
  local_60 = *param_2;
  local_78 = 0x2000000000000000;
  local_5c = *(undefined8 *)(param_2 + 2);
  local_70 = 0x3000000000000004;
  local_54 = param_2 + 4;
  if (0xf < *(ulonglong *)(param_2 + 10)) {
    local_54 = *(uint **)(param_2 + 4);
  }
  uStack_4c = *(undefined8 *)(param_2 + 8);
  local_68 = 0xc00000000000000c;
  puStack_120 = &local_78;
  local_128 = (longlong *)0x3;
  local_108 = (longlong *)0x141cf0270;
  plStack_100 = (undefined8 *)0x15b;
  local_e0 = lVar1;
  FUN_140433830(local_98,(longlong *)&local_108,(ulonglong *)&local_128);
  pppuVar13 = &local_e8;
  pppuVar12 = &local_d8;
  uVar7 = FUN_140484540(lVar1,local_98,(longlong *)pppuVar12,(longlong)pppuVar13);
  if (0xf < local_80) {
    pvVar10 = local_98[0];
    if ((0xfff < local_80 + 1) &&
       (pvVar10 = *(void **)((longlong)local_98[0] + -8),
       0x1f < (ulonglong)((longlong)local_98[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  puVar11 = local_148;
  if ((char)uVar7 == '\0') {
    plVar2 = *(longlong **)(param_1 + 8);
    pcVar3 = *(code **)(*plVar2 + 8);
    puVar8 = FUN_140484c90(lVar1,local_98);
    if (0xf < (ulonglong)puVar8[3]) {
      puVar8 = (undefined8 *)*puVar8;
    }
    plVar9 = FUN_140482120((longlong *)&local_108,"SQLITE exec failed: %s",puVar8,pppuVar13);
    (*pcVar3)(plVar2,3,plVar9);
    if (0xf < local_80) {
      pvVar10 = local_98[0];
      if ((0xfff < local_80 + 1) &&
         (pvVar10 = *(void **)((longlong)local_98[0] + -8),
         0x1f < (ulonglong)((longlong)local_98[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
      uVar7 = 0;
      puVar11 = local_148;
      goto LAB_1404443e9;
    }
  }
  else {
    if (local_148 != puStack_140) {
      plVar2 = *(longlong **)(param_1 + 0x18);
      FUN_140421e60(plVar2,(longlong *)&local_128,param_2);
      if (*(char *)((longlong)local_118 + 0x19) == '\0') {
        bVar14 = *param_2 < *(uint *)(local_118 + 4);
        if (*param_2 == *(uint *)(local_118 + 4)) {
          if (*(longlong *)(param_2 + 2) == local_118[5]) {
            uVar6 = FUN_14041eed0((undefined8 *)(param_2 + 4),local_118 + 6);
            bVar14 = (bool)((byte)uVar6 >> 7);
          }
          else {
            bVar14 = *(longlong *)(param_2 + 2) < local_118[5];
          }
        }
        if (bVar14 != false) goto LAB_140444320;
      }
      else {
LAB_140444320:
        if (plVar2[1] == 0x276276276276276) {
                    // WARNING: Subroutine does not return
          FUN_14010ca90();
        }
        lVar1 = *plVar2;
        plStack_100 = (longlong *)0x0;
        local_108 = plVar2;
        plVar9 = (longlong *)FUN_140e361a4(0x68);
        *(uint *)(plVar9 + 4) = *param_2;
        plVar9[5] = *(longlong *)(param_2 + 2);
        plStack_100 = plVar9;
        FUN_140293c50(plVar9 + 6,(undefined8 *)(param_2 + 4));
        plVar9[10] = 0;
        plVar9[0xb] = 0;
        plVar9[0xc] = 0;
        *plVar9 = lVar1;
        plVar9[1] = lVar1;
        plVar9[2] = lVar1;
        *(undefined2 *)(plVar9 + 3) = 0;
        local_108 = local_128;
        plStack_100 = puStack_120;
        local_118 = FUN_14043ce10(plVar2,(longlong *)&local_108,plVar9);
        puVar11 = local_148;
      }
      if ((undefined4 **)(local_118 + 10) != &local_148) {
        FUN_14041f320((ulonglong *)(local_118 + 10),puVar11,
                      ((longlong)puStack_140 - (longlong)puVar11) / 0x60,pppuVar13);
        puVar11 = local_148;
      }
      uVar7 = 1;
      goto LAB_1404443e9;
    }
    plVar2 = *(longlong **)(param_1 + 8);
    pcVar3 = *(code **)(*plVar2 + 8);
    plVar9 = FUN_140482120((longlong *)local_98,"No blob entries found",pppuVar12,pppuVar13);
    (*pcVar3)(plVar2,3,plVar9);
  }
  uVar7 = 0;
  puVar11 = local_148;
LAB_1404443e9:
  puVar5 = puStack_140;
  puVar4 = puVar11;
  if (puVar11 != (undefined4 *)0x0) {
    for (; puVar11 != puVar5; puVar11 = puVar11 + 0x18) {
      FUN_1404370d0((longlong)puVar11);
      puVar4 = local_148;
    }
    puVar11 = puVar4;
    if ((0xfff < (ulonglong)(((local_138 - (longlong)puVar4) / 0x60) * 0x60)) &&
       (puVar11 = *(undefined4 **)(puVar4 + -2),
       0x1f < (ulonglong)((longlong)puVar4 + (-8 - (longlong)puVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar11);
  }
  return uVar7;
}

/* [VA: 0x1404444a0 | MOBILeditForensic.exe.c:704680] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Globals starting with '_' overlap smaller symbols at the same address

undefined8 FUN_1404444a0(longlong param_1,uint *param_2)

{
  undefined1 *puVar1;
  uint uVar2;
  void *pvVar3;
  ulonglong ***pppuVar4;
  size_t _Size;
  char cVar5;
  bool bVar6;
  char *pcVar7;
  int *piVar8;
  undefined1 *puVar9;
  undefined8 ***pppuVar10;
  longlong *plVar11;
  uint ****ppppuVar12;
  uint **ppuVar13;
  uint *puVar14;
  ulonglong ****ppppuVar15;
  longlong *plVar16;
  uint *puVar17;
  void *pvVar18;
  undefined8 uVar19;
  uint ****ppppuVar20;
  undefined8 ****ppppuVar21;
  ulonglong uVar22;
  ulonglong uVar23;
  code *pcVar24;
  undefined1 auStackY_4a8 [32];
  byte local_468;
  size_t local_448;
  ulonglong local_440;
  uint ***local_438;
  undefined4 *local_430;
  undefined4 *local_428;
  undefined4 *local_420;
  uint *local_418;
  uint *local_410;
  uint *local_408;
  uint **local_400;
  uint *local_3f8;
  int *local_3f0;
  uint *local_3e8;
  longlong *local_3e0;
  uint *local_3d8;
  int *local_3d0;
  longlong local_3c8 [4];
  longlong local_3a8 [4];
  undefined8 local_388;
  ulonglong **ppuStack_380;
  ulonglong **local_378;
  ulonglong **ppuStack_370;
  undefined8 local_368;
  ulonglong ***local_360;
  undefined8 uStack_358;
  uint ***local_350;
  ulonglong uStack_348;
  undefined8 ***local_340;
  longlong lStack_338;
  size_t local_330;
  ulonglong uStack_328;
  uint local_318 [2];
  undefined8 ***local_310;
  undefined8 uStack_308;
  ulonglong local_300;
  ulonglong uStack_2f8;
  undefined1 local_2f0;
  void *local_2e8;
  undefined8 local_2e0;
  void *local_2d8;
  undefined8 uStack_2d0;
  undefined8 local_2c8;
  ulonglong local_2c0;
  undefined8 ***local_2b8;
  longlong lStack_2b0;
  ulonglong local_2a8;
  ulonglong uStack_2a0;
  undefined8 ***local_298;
  undefined8 uStack_290;
  ulonglong local_288;
  ulonglong uStack_280;
  uint *local_278 [2];
  size_t local_268;
  ulonglong local_260;
  longlong local_258 [2];
  size_t local_248;
  ulonglong local_240;
  undefined8 ***local_238;
  longlong lStack_230;
  size_t local_228;
  ulonglong uStack_220;
  uint ***local_218 [2];
  size_t local_208;
  ulonglong local_200;
  void *local_1f8;
  longlong lStack_1f0;
  longlong local_1e8;
  ulonglong uStack_1e0;
  void *local_1d8;
  longlong lStack_1d0;
  longlong local_1c8;
  ulonglong uStack_1c0;
  void *local_1b8;
  longlong lStack_1b0;
  longlong local_1a8;
  ulonglong uStack_1a0;
  void *local_198;
  longlong lStack_190;
  longlong local_188;
  ulonglong uStack_180;
  undefined8 **local_178;
  undefined8 **ppuStack_170;
  undefined8 **local_168;
  undefined8 **ppuStack_160;
  void *local_158;
  longlong lStack_150;
  longlong local_148;
  ulonglong uStack_140;
  undefined8 ***local_138;
  undefined8 uStack_130;
  longlong local_128;
  ulonglong local_120;
  uint local_118 [2];
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined4 local_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined4 local_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined4 local_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  uint local_78 [8];
  uint ***local_58 [2];
  char local_43 [3];
  ulonglong local_40;
  
  local_40 = DAT_143526600 ^ (ulonglong)auStackY_4a8;
  local_3e8 = param_2;
  if ((*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
               0x74) < DAT_143665fc8) && (FUN_140e3681c(&DAT_143665fc8), DAT_143665fc8 == -1)) {
    local_118[0] = 0;
    local_110 = 0;
    uStack_108 = 0;
    local_100 = 0;
    local_f8 = 0;
    FUN_1400ff800(&local_110,"USRPKEY",7);
    local_f0 = 0;
    local_e8 = 0;
    uStack_e0 = 0;
    local_d8 = 0;
    uStack_d0 = 0;
    FUN_1400ff800(&local_e8,"USRSKEY",7);
    local_c8 = 2;
    local_c0 = 0;
    uStack_b8 = 0;
    local_b0 = 0;
    local_a8 = 0;
    FUN_1400ff800(&local_c0,"CACERT",6);
    local_a0 = 1;
    local_98 = 0;
    uStack_90 = 0;
    local_88 = 0;
    uStack_80 = 0;
    FUN_1400ff800(&local_98,"USRCERT",7);
    DAT_143665fb0 = (uint *)0x0;
    DAT_143665fb8 = (uint *)0x0;
    _DAT_143665fc0 = (uint *)0x0;
    puVar17 = (uint *)FUN_1400ea8f0(0xa0);
    _DAT_143665fc0 = puVar17 + 0x28;
    local_58[0] = (uint ***)&DAT_143665fb0;
    puVar14 = local_118;
    local_400 = &DAT_143665fb0;
    DAT_143665fb0 = puVar17;
    DAT_143665fb8 = puVar17;
    local_410 = puVar17;
    do {
      *puVar17 = *puVar14;
      local_408 = puVar17;
      FUN_140293c50((undefined8 *)(puVar17 + 2),(undefined8 *)(puVar14 + 2));
      puVar17 = puVar17 + 10;
      puVar14 = puVar14 + 10;
    } while (puVar14 != local_78);
    DAT_143665fb8 = puVar17;
    local_408 = puVar17;
    _eh_vector_destructor_iterator_(local_118,0x28,4,FUN_140436d00);
    atexit(FUN_1418c48e0);
    _Init_thread_footer(&DAT_143665fc8);
  }
  local_430 = (undefined4 *)0x0;
  local_428 = (undefined4 *)0x0;
  local_420 = (undefined4 *)0x0;
  uVar22 = *(ulonglong *)(param_2 + 2);
  if ((longlong)uVar22 < 0) {
    pcVar7 = FUN_140387a40(local_43,-uVar22);
    pcVar7 = pcVar7 + -1;
    *pcVar7 = '-';
  }
  else {
    pcVar7 = FUN_140387a40(local_43,uVar22);
  }
  FUN_14041c8a0(local_278,pcVar7,local_43);
  FUN_140441ca0(param_1,local_258,(byte *)(param_2 + 4));
  local_408 = (uint *)(param_1 + 0x40);
  local_410 = (uint *)0xffffffffffffffff;
  local_400 = local_278;
  local_3f0 = FUN_140421ca0(*(int **)local_408,*(int **)(param_1 + 0x48),(longlong *)&local_400);
  local_410 = (uint *)((longlong)local_3f0 - *(longlong *)local_408 >> 5);
  local_3d0 = *(int **)((longlong)local_408 + 8);
  if (local_3f0 != local_3d0) {
    local_58[0] = (uint ***)(param_1 + 0x20);
    do {
      if (0x7fffffffffffffffU - (longlong)local_58[0][2] < *(ulonglong *)(local_3f0 + 4)) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      ppppuVar20 = (uint ****)local_58[0];
      if ((uint ***)0xf < local_58[0][3]) {
        ppppuVar20 = (uint ****)*local_58[0];
      }
      piVar8 = local_3f0;
      if (0xf < *(ulonglong *)(local_3f0 + 6)) {
        piVar8 = *(int **)local_3f0;
      }
      FUN_140434dc0(local_218,(ulonglong)local_468,local_58[0],ppppuVar20,(size_t)local_58[0][2],
                    piVar8,*(ulonglong *)(local_3f0 + 4));
      local_418 = DAT_143665fb0;
      local_3d8 = DAT_143665fb8;
      local_438 = local_218[0];
      local_440 = local_200;
      if (DAT_143665fb0 != DAT_143665fb8) {
        local_448 = local_208;
        do {
          _Size = local_268;
          local_3f8 = local_418 + 2;
          if (local_268 == 0x7fffffffffffffff) {
                    // WARNING: Subroutine does not return
            FUN_1400e7ad0();
          }
          ppuVar13 = local_278;
          if (0xf < local_260) {
            ppuVar13 = (uint **)CONCAT71(local_278[0]._1_7_,local_278[0]._0_1_);
          }
          local_138 = (undefined8 ****)0x0;
          uStack_130 = 0;
          local_128 = 0;
          local_120 = 0;
          uVar22 = 0xf;
          ppppuVar21 = &local_138;
          if (0xf < local_268 + 1) {
            uVar22 = local_268 + 1 | 0xf;
            if (uVar22 < 0x8000000000000000) {
              if (uVar22 < 0x16) {
                uVar22 = 0x16;
              }
              puVar1 = (undefined1 *)(uVar22 + 1);
              if (puVar1 == (undefined1 *)0x0) {
                ppppuVar21 = (undefined8 ****)0x0;
                local_138 = ppppuVar21;
              }
              else {
                if ((undefined1 *)0xfff < puVar1) {
                  puVar9 = (undefined1 *)(uVar22 + 0x28);
                  if (puVar9 <= puVar1) {
                    // WARNING: Subroutine does not return
                    FUN_1400eab20();
                  }
                  goto LAB_140444767;
                }
                ppppuVar21 = (undefined8 ****)FUN_140e361a4((size_t)puVar1);
                local_138 = ppppuVar21;
              }
            }
            else {
              uVar22 = 0x7fffffffffffffff;
              puVar9 = &DAT_8000000000000027;
LAB_140444767:
              pppuVar10 = (undefined8 ***)FUN_140e361a4((size_t)puVar9);
              if (pppuVar10 == (undefined8 ***)0x0) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              ppppuVar21 = (undefined8 ****)((longlong)pppuVar10 + 0x27U & 0xffffffffffffffe0);
              ppppuVar21[-1] = pppuVar10;
              local_138 = ppppuVar21;
            }
          }
          local_128 = _Size + 1;
          local_120 = uVar22;
          memcpy(ppppuVar21,ppuVar13,_Size);
          *(undefined2 *)((longlong)ppppuVar21 + _Size) = 0x5f;
          puVar14 = local_3f8;
          if (0xf < *(ulonglong *)(local_3f8 + 6)) {
            puVar14 = *(uint **)local_3f8;
          }
          plVar11 = FUN_1403137b0((longlong *)&local_138,puVar14,*(size_t *)(local_3f8 + 4));
          local_2b8 = (undefined8 ***)*plVar11;
          lStack_2b0 = plVar11[1];
          uVar22 = plVar11[2];
          uStack_2a0 = plVar11[3];
          plVar11[2] = 0;
          plVar11[3] = 0xf;
          *(undefined1 *)plVar11 = 0;
          if (uStack_2a0 == uVar22) {
            ppppuVar20 = (uint ****)&DAT_14192359c;
            local_2a8 = uVar22;
            ppppuVar21 = (undefined8 ****)
                         FUN_140305a70(&local_2b8,1,(ulonglong)local_468,&DAT_14192359c,1);
          }
          else {
            local_2a8 = uVar22 + 1;
            ppppuVar21 = &local_2b8;
            if (0xf < uStack_2a0) {
              ppppuVar21 = (undefined8 ****)local_2b8;
            }
            *(undefined2 *)((longlong)ppppuVar21 + uVar22) = 0x5f;
            ppppuVar21 = &local_2b8;
          }
          local_178 = (undefined8 **)0x0;
          ppuStack_170 = (undefined8 **)0x0;
          local_168 = (undefined8 **)0x0;
          ppuStack_160 = (undefined8 **)0x0;
          local_178 = *ppppuVar21;
          ppuStack_170 = ppppuVar21[1];
          local_168 = ppppuVar21[2];
          ppuStack_160 = ppppuVar21[3];
          ppppuVar21[2] = (undefined8 ***)0x0;
          ppppuVar21[3] = (undefined8 ***)0xf;
          *(undefined1 *)ppppuVar21 = 0;
          plVar11 = local_258;
          if (0xf < local_240) {
            plVar11 = (longlong *)CONCAT71(local_258[0]._1_7_,(undefined1)local_258[0]);
          }
          plVar11 = FUN_1403137b0((longlong *)&local_178,plVar11,local_248);
          local_340 = (undefined8 ***)*plVar11;
          lStack_338 = plVar11[1];
          local_330 = plVar11[2];
          uStack_328 = plVar11[3];
          plVar11[2] = 0;
          plVar11[3] = 0xf;
          *(undefined1 *)plVar11 = 0;
          if ((undefined8 ***)0xf < ppuStack_160) {
            pppuVar10 = (undefined8 ***)local_178;
            if ((0xfff < (longlong)ppuStack_160 + 1U) &&
               (pppuVar10 = (undefined8 ***)local_178[-1],
               0x1f < (ulonglong)((longlong)local_178 + (-8 - (longlong)pppuVar10)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pppuVar10);
          }
          local_168 = (undefined8 **)0x0;
          ppuStack_160 = (undefined8 **)0xf;
          local_178 = (undefined8 **)((ulonglong)local_178 & 0xffffffffffffff00);
          if (0xf < uStack_2a0) {
            ppppuVar21 = (undefined8 ****)local_2b8;
            if ((0xfff < uStack_2a0 + 1) &&
               (ppppuVar21 = (undefined8 ****)local_2b8[-1],
               0x1f < (ulonglong)((longlong)local_2b8 + (-8 - (longlong)ppppuVar21)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(ppppuVar21);
          }
          local_2a8 = 0;
          uStack_2a0 = 0xf;
          local_2b8 = (undefined8 ***)((ulonglong)local_2b8 & 0xffffffffffffff00);
          if (0xf < local_120) {
            ppppuVar21 = (undefined8 ****)local_138;
            if ((0xfff < local_120 + 1) &&
               (ppppuVar21 = (undefined8 ****)local_138[-1],
               0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)ppppuVar21)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(ppppuVar21);
          }
          uStack_358 = 0;
          local_350 = (uint ***)0x0;
          uStack_348 = 0xf;
          local_360 = (ulonglong ***)0x0;
          local_3e0 = *(longlong **)(param_1 + 8);
          pcVar24 = *(code **)(*local_3e0 + 0x10);
          if (local_448 == 0x7fffffffffffffff) {
                    // WARNING: Subroutine does not return
            FUN_1400e7ad0();
          }
          ppppuVar12 = local_218;
          if (0xf < local_440) {
            ppppuVar12 = (uint ****)local_438;
          }
          local_298 = (undefined8 ****)0x0;
          uStack_290 = 0;
          local_288 = 0;
          uStack_280 = 0;
          uVar22 = local_448 + 1;
          uVar23 = 0xf;
          ppppuVar21 = &local_298;
          if (0xf < uVar22) {
            uVar23 = uVar22 | 0xf;
            if (uVar23 < 0x8000000000000000) {
              if (uVar23 < 0x16) {
                uVar23 = 0x16;
              }
              puVar1 = (undefined1 *)(uVar23 + 1);
              if (puVar1 == (undefined1 *)0x0) {
                ppppuVar21 = (undefined8 ****)0x0;
                local_298 = ppppuVar21;
              }
              else {
                if ((undefined1 *)0xfff < puVar1) {
                  puVar9 = (undefined1 *)(uVar23 + 0x28);
                  if (puVar9 <= puVar1) {
                    // WARNING: Subroutine does not return
                    FUN_1400eab20();
                  }
                  goto LAB_140444b19;
                }
                ppppuVar21 = (undefined8 ****)FUN_140e361a4((size_t)puVar1);
                local_298 = ppppuVar21;
              }
            }
            else {
              uVar23 = 0x7fffffffffffffff;
              puVar9 = &DAT_8000000000000027;
LAB_140444b19:
              pppuVar10 = (undefined8 ***)FUN_140e361a4((size_t)puVar9);
              if (pppuVar10 == (undefined8 ***)0x0) goto LAB_140445827;
              ppppuVar21 = (undefined8 ****)((longlong)pppuVar10 + 0x27U & 0xffffffffffffffe0);
              ppppuVar21[-1] = pppuVar10;
              local_298 = ppppuVar21;
            }
          }
          local_288 = uVar22;
          uStack_280 = uVar23;
          memcpy(ppppuVar21,ppppuVar12,local_448);
          *(undefined1 *)((longlong)ppppuVar21 + local_448) = 0x2f;
          *(undefined1 *)((longlong)ppppuVar21 + uVar22) = 0;
          ppppuVar21 = &local_340;
          if (0xf < uStack_328) {
            ppppuVar21 = (undefined8 ****)local_340;
          }
          plVar11 = FUN_1403137b0((longlong *)&local_298,ppppuVar21,local_330);
          local_158 = (void *)*plVar11;
          lStack_150 = plVar11[1];
          local_148 = plVar11[2];
          uStack_140 = plVar11[3];
          plVar11[2] = 0;
          plVar11[3] = 0xf;
          *(undefined1 *)plVar11 = 0;
          cVar5 = (*pcVar24)(local_3e0,&local_158,&local_360);
          if ((cVar5 == '\0') || ((uint ****)local_350 == (uint ****)0x0)) {
            bVar6 = true;
          }
          else {
            bVar6 = false;
          }
          if (0xf < uStack_140) {
            pvVar18 = local_158;
            if ((0xfff < uStack_140 + 1) &&
               (pvVar18 = *(void **)((longlong)local_158 + -8),
               0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)pvVar18)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar18);
          }
          local_148 = 0;
          uStack_140 = 0xf;
          local_158 = (void *)((ulonglong)local_158 & 0xffffffffffffff00);
          if (0xf < uStack_280) {
            ppppuVar21 = (undefined8 ****)local_298;
            if ((0xfff < uStack_280 + 1) &&
               (ppppuVar21 = (undefined8 ****)local_298[-1],
               0x1f < (ulonglong)((longlong)local_298 + (-8 - (longlong)ppppuVar21)))) {
LAB_140445827:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(ppppuVar21);
          }
          if (bVar6) {
LAB_140444ce8:
            if (0xf < uStack_348) {
              ppppuVar15 = (ulonglong ****)local_360;
              if ((0xfff < uStack_348 + 1) &&
                 (ppppuVar15 = (ulonglong ****)local_360[-1],
                 (undefined1 *)0x1f <
                 (undefined1 *)((longlong)local_360 + (-8 - (longlong)ppppuVar15))))
              goto LAB_14044583c;
              thunk_FUN_140e3676c(ppppuVar15);
            }
            local_360 = (ulonglong ***)((ulonglong)local_360 & 0xffffffffffffff00);
            uStack_348 = 0xf;
            local_350 = (uint ***)0x0;
            if (0xf < uStack_328) {
              ppppuVar21 = (undefined8 ****)local_340;
              if ((0xfff < uStack_328 + 1) &&
                 (ppppuVar21 = (undefined8 ****)local_340[-1],
                 0x1f < (ulonglong)((longlong)local_340 + (-8 - (longlong)ppppuVar21))))
              goto LAB_140445843;
              thunk_FUN_140e3676c(ppppuVar21);
            }
          }
          else {
            uStack_308 = 0;
            local_300 = 0;
            uStack_2f8 = 0xf;
            local_310 = (undefined8 ****)0x0;
            local_2e8 = (void *)0x0;
            local_2e0 = 0;
            local_2e8 = (void *)FUN_140e361a4(0x58);
            uVar22 = uStack_348;
            pppuVar4 = local_360;
            *(void **)local_2e8 = local_2e8;
            *(void **)((longlong)local_2e8 + 8) = local_2e8;
            *(void **)((longlong)local_2e8 + 0x10) = local_2e8;
            *(undefined2 *)((longlong)local_2e8 + 0x18) = 0x101;
            uStack_2d0 = 0;
            local_2c8 = 0;
            local_2c0 = 0xf;
            local_2d8 = (void *)0x0;
            uVar2 = *local_418;
            local_318[0] = uVar2;
            if (&DAT_00000027 < local_350) {
              ppppuVar15 = &local_360;
              if (0xf < uStack_348) {
                ppppuVar15 = (ulonglong ****)local_360;
              }
              local_388 = *ppppuVar15;
              ppuStack_380 = (ulonglong **)ppppuVar15[1];
              local_378 = (ulonglong **)ppppuVar15[2];
              ppuStack_370 = (ulonglong **)ppppuVar15[3];
              local_368 = ppppuVar15[4];
              FUN_140e33af0((undefined1 (*) [32])((longlong)&local_368 + 4),
                            (undefined1 (*) [32])&local_360);
              if (local_388._1_1_ == 4) {
                if (uVar2 == 0) {
LAB_1404450a4:
                  if ((((ulonglong)local_388 & 0x10000) != 0) ||
                     (local_2f0 = 0, ((ulonglong)local_388 & 0x40000) != 0)) {
                    local_2f0 = 1;
                  }
                  ppppuVar20 = (uint ****)(longlong)local_368._4_4_;
                  if (ppppuVar20 + 5 <= local_350) {
                    local_298 = (undefined8 ****)0x0;
                    uStack_290 = 0;
                    local_288 = 0;
                    uStack_280 = 0;
                    ppppuVar12 = ppppuVar20;
                    if (local_350 + -5 < ppppuVar20) {
                      ppppuVar12 = (uint ****)(local_350 + -5);
                    }
                    ppppuVar15 = &local_360;
                    if (0xf < uVar22) {
                      ppppuVar15 = (ulonglong ****)pppuVar4;
                    }
                    FUN_1400ff800(&local_298,ppppuVar15 + 5,(size_t)ppppuVar12);
                    if (0xf < uStack_2f8) {
                      ppppuVar21 = (undefined8 ****)local_310;
                      if ((0xfff < uStack_2f8 + 1) &&
                         (ppppuVar21 = (undefined8 ****)local_310[-1],
                         0x1f < (ulonglong)((longlong)local_310 + (-8 - (longlong)ppppuVar21)))) {
                    // WARNING: Subroutine does not return
                        _invalid_parameter_noinfo_noreturn();
                      }
                      thunk_FUN_140e3676c(ppppuVar21);
                    }
                    local_310 = local_298;
                    uStack_308 = uStack_290;
                    local_300 = local_288;
                    uStack_2f8 = uStack_280;
                    if (local_318[0] == 0) {
                      if (local_268 == 0x7fffffffffffffff) {
                    // WARNING: Subroutine does not return
                        FUN_1400e7ad0();
                      }
                      ppuVar13 = local_278;
                      if (0xf < local_260) {
                        ppuVar13 = (uint **)CONCAT71(local_278[0]._1_7_,local_278[0]._0_1_);
                      }
                      FUN_140434dc0((undefined8 *)local_78,(ulonglong)local_468,local_278,
                                    &DAT_141906344,1,ppuVar13,local_268);
                      plVar11 = FUN_1403137b0((longlong *)local_78,"_chr_",5);
                      local_1b8 = (void *)*plVar11;
                      lStack_1b0 = plVar11[1];
                      local_1a8 = plVar11[2];
                      uStack_1a0 = plVar11[3];
                      plVar11[2] = 0;
                      plVar11[3] = 0xf;
                      *(undefined1 *)plVar11 = 0;
                      puVar14 = local_3f8;
                      if (0xf < *(ulonglong *)(local_3f8 + 6)) {
                        puVar14 = *(uint **)local_3f8;
                      }
                      plVar11 = FUN_1403137b0((longlong *)&local_1b8,puVar14,
                                              *(size_t *)(local_3f8 + 4));
                      local_1d8 = (void *)*plVar11;
                      lStack_1d0 = plVar11[1];
                      local_1c8 = plVar11[2];
                      uStack_1c0 = plVar11[3];
                      plVar11[3] = 0xf;
                      plVar11[2] = 0;
                      *(undefined1 *)plVar11 = 0;
                      plVar11 = FUN_1403137b0((longlong *)&local_1d8,&DAT_14192359c,1);
                      local_1f8 = (void *)*plVar11;
                      lStack_1f0 = plVar11[1];
                      local_1e8 = plVar11[2];
                      uStack_1e0 = plVar11[3];
                      plVar11[2] = 0;
                      plVar11[3] = 0xf;
                      *(undefined1 *)plVar11 = 0;
                      plVar11 = local_258;
                      if (0xf < local_240) {
                        plVar11 = (longlong *)CONCAT71(local_258[0]._1_7_,(undefined1)local_258[0]);
                      }
                      plVar11 = FUN_1403137b0((longlong *)&local_1f8,plVar11,local_248);
                      local_238 = (undefined8 ***)*plVar11;
                      lStack_230 = plVar11[1];
                      local_228 = plVar11[2];
                      uStack_220 = plVar11[3];
                      plVar11[2] = 0;
                      plVar11[3] = 0xf;
                      *(undefined1 *)plVar11 = 0;
                      if (0xf < uStack_1e0) {
                        FUN_1400f47c0(&local_1f8,local_1f8,uStack_1e0);
                      }
                      local_1e8 = 0;
                      uStack_1e0 = 0xf;
                      local_1f8 = (void *)((ulonglong)local_1f8 & 0xffffffffffffff00);
                      if (0xf < uStack_1c0) {
                        FUN_1400f47c0(&local_1d8,local_1d8,uStack_1c0);
                      }
                      local_1c8 = 0;
                      uStack_1c0 = 0xf;
                      local_1d8 = (void *)((ulonglong)local_1d8 & 0xffffffffffffff00);
                      if (0xf < uStack_1a0) {
                        FUN_1400f47c0(&local_1b8,local_1b8,uStack_1a0);
                      }
                      local_1a8 = 0;
                      uStack_1a0 = 0xf;
                      local_1b8 = (void *)((ulonglong)local_1b8 & 0xffffffffffffff00);
                      FUN_1400f4840((longlong *)local_78);
                      local_350 = (uint ***)0x0;
                      ppppuVar15 = &local_360;
                      if (0xf < uStack_348) {
                        ppppuVar15 = (ulonglong ****)local_360;
                      }
                      *(undefined1 *)ppppuVar15 = 0;
                      plVar11 = *(longlong **)(param_1 + 8);
                      pcVar24 = *(code **)(*plVar11 + 0x10);
                      ppppuVar20 = local_218;
                      if (0xf < local_440) {
                        ppppuVar20 = (uint ****)local_438;
                      }
                      FUN_140434dc0(&local_388,(ulonglong)local_468,local_218,ppppuVar20,local_448,
                                    &DAT_1419069d8,1);
                      ppppuVar21 = &local_238;
                      if (0xf < uStack_220) {
                        ppppuVar21 = (undefined8 ****)local_238;
                      }
                      plVar16 = FUN_1403137b0(&local_388,ppppuVar21,local_228);
                      local_198 = (void *)*plVar16;
                      lStack_190 = plVar16[1];
                      local_188 = plVar16[2];
                      uStack_180 = plVar16[3];
                      plVar16[2] = 0;
                      plVar16[3] = 0xf;
                      *(undefined1 *)plVar16 = 0;
                      cVar5 = (*pcVar24)(plVar11,&local_198,&local_360);
                      if (((cVar5 == '\0') || ((uint ****)local_350 == (uint ****)0x0)) ||
                         (bVar6 = FUN_140446270(param_1,(longlong *)&local_360,
                                                (longlong *)&local_2e8,ppppuVar20), !bVar6)) {
                        bVar6 = true;
                      }
                      else {
                        bVar6 = false;
                      }
                      if (0xf < uStack_180) {
                        FUN_1400f47c0(&local_198,local_198,uStack_180);
                      }
                      local_188 = 0;
                      uStack_180 = 0xf;
                      local_198 = (void *)((ulonglong)local_198 & 0xffffffffffffff00);
                      FUN_1400f4840(&local_388);
                      if (bVar6) {
                        plVar11 = *(longlong **)(param_1 + 8);
                        pcVar24 = *(code **)(*plVar11 + 8);
                        ppppuVar21 = &local_238;
                        if (0xf < uStack_220) {
                          ppppuVar21 = (undefined8 ****)local_238;
                        }
                        plVar16 = FUN_140482120(&local_388,
                                                "Failed reading keystore chr file content: %s",
                                                ppppuVar21,ppppuVar20);
                        (*pcVar24)(plVar11,2,plVar16);
                      }
                      FUN_1400f4840((longlong *)&local_238);
                      local_440 = local_200;
                      local_448 = local_208;
                      local_438 = local_218[0];
                    }
                    if (local_428 == local_420) {
                      FUN_140421360((longlong *)&local_430,local_428,local_318);
                    }
                    else {
                      FUN_14042fef0(&local_430,local_428,local_318);
                      local_428 = local_428 + 0x18;
                    }
                    if (0xf < local_2c0) {
                      pvVar18 = local_2d8;
                      if ((0xfff < local_2c0 + 1) &&
                         (pvVar18 = *(void **)((longlong)local_2d8 + -8),
                         0x1f < (ulonglong)((longlong)local_2d8 + (-8 - (longlong)pvVar18))))
                      goto LAB_140445835;
                      thunk_FUN_140e3676c(pvVar18);
                    }
                    local_2c8 = 0;
                    local_2c0 = 0xf;
                    local_2d8 = (void *)((ulonglong)local_2d8 & 0xffffffffffffff00);
                    FUN_1403e9060(&local_2e8,&local_2e8,*(longlong **)((longlong)local_2e8 + 8));
                    thunk_FUN_140e3676c(local_2e8);
                    if (0xf < uStack_2f8) {
                      ppppuVar21 = (undefined8 ****)local_310;
                      if ((0xfff < uStack_2f8 + 1) &&
                         (ppppuVar21 = (undefined8 ****)local_310[-1],
                         0x1f < (ulonglong)((longlong)local_310 + (-8 - (longlong)ppppuVar21))))
                      goto LAB_140445835;
                      thunk_FUN_140e3676c(ppppuVar21);
                    }
                    local_300 = 0;
                    uStack_2f8 = 0xf;
                    local_310 = (undefined8 ***)((ulonglong)local_310 & 0xffffffffffffff00);
                    goto LAB_140444ce8;
                  }
                  plVar11 = *(longlong **)(param_1 + 8);
                  pcVar24 = *(code **)(*plVar11 + 8);
                  if (((ulonglong)local_388 & 0x40000) == 0) {
                    plVar16 = FUN_140482120(&local_388,
                                            "Keystore blob too small: %x, expected value length %x",
                                            local_350,ppppuVar20);
                  }
                  else {
                    plVar16 = FUN_140482120(&local_388,"Keystore blob is super encrypted",ppppuVar20
                                            ,ppppuVar20);
                  }
                  goto LAB_140444ea3;
                }
              }
              else if ((local_388._1_1_ == 1) && ((uVar2 == 1 || (uVar2 == 2)))) goto LAB_1404450a4;
              plVar11 = *(longlong **)(param_1 + 8);
              pcVar24 = *(code **)(*plVar11 + 8);
              ppppuVar20 = (uint ****)(ulonglong)local_388._1_1_;
              plVar16 = FUN_140482120(local_3a8,"Keystore type/subcomponent mismatch: %d/%d",
                                      (ulonglong)uVar2,ppppuVar20);
            }
            else {
              plVar11 = *(longlong **)(param_1 + 8);
              pcVar24 = *(code **)(*plVar11 + 8);
              plVar16 = FUN_140482120(&local_388,"Keystore blob too small: %x",local_350,ppppuVar20)
              ;
            }
LAB_140444ea3:
            (*pcVar24)(plVar11,3,plVar16);
            plVar11 = *(longlong **)(param_1 + 8);
            pcVar24 = *(code **)(*plVar11 + 8);
            ppppuVar21 = &local_340;
            if (0xf < uStack_328) {
              ppppuVar21 = (undefined8 ****)local_340;
            }
            plVar16 = FUN_140482120(local_3c8,"Failed parsing keystore file %s",ppppuVar21,
                                    ppppuVar20);
            (*pcVar24)(plVar11,2,plVar16);
            if (0xf < local_2c0) {
              pvVar18 = local_2d8;
              if ((0xfff < local_2c0 + 1) &&
                 (pvVar18 = *(void **)((longlong)local_2d8 + -8),
                 0x1f < (ulonglong)((longlong)local_2d8 + (-8 - (longlong)pvVar18))))
              goto LAB_140445835;
              thunk_FUN_140e3676c(pvVar18);
            }
            local_2c8 = 0;
            local_2c0 = 0xf;
            local_2d8 = (void *)((ulonglong)local_2d8 & 0xffffffffffffff00);
            FUN_1403e9060(&local_2e8,&local_2e8,*(longlong **)((longlong)local_2e8 + 8));
            thunk_FUN_140e3676c(local_2e8);
            if (0xf < uStack_2f8) {
              ppppuVar21 = (undefined8 ****)local_310;
              if ((0xfff < uStack_2f8 + 1) &&
                 (ppppuVar21 = (undefined8 ****)local_310[-1],
                 0x1f < (ulonglong)((longlong)local_310 + (-8 - (longlong)ppppuVar21)))) {
LAB_140445835:
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(ppppuVar21);
            }
            local_300 = 0;
            uStack_2f8 = 0xf;
            local_310 = (undefined8 ***)((ulonglong)local_310 & 0xffffffffffffff00);
            if (0xf < uStack_348) {
              ppppuVar15 = (ulonglong ****)local_360;
              if ((0xfff < uStack_348 + 1) &&
                 (ppppuVar15 = (ulonglong ****)local_360[-1],
                 (undefined1 *)0x1f <
                 (undefined1 *)((longlong)local_360 + (-8 - (longlong)ppppuVar15)))) {
LAB_14044583c:
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(ppppuVar15);
            }
            local_350 = (uint ***)0x0;
            uStack_348 = 0xf;
            local_360 = (ulonglong ***)((ulonglong)local_360 & 0xffffffffffffff00);
            if (0xf < uStack_328) {
              ppppuVar21 = (undefined8 ****)local_340;
              if ((0xfff < uStack_328 + 1) &&
                 (ppppuVar21 = (undefined8 ****)local_340[-1],
                 0x1f < (ulonglong)((longlong)local_340 + (-8 - (longlong)ppppuVar21)))) {
LAB_140445843:
                uStack_348 = 0xf;
                local_350 = (uint ***)0x0;
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(ppppuVar21);
            }
          }
          local_418 = local_418 + 10;
        } while (local_418 != local_3d8);
      }
      if (local_430 != local_428) {
        FUN_140420e40(*(longlong **)(param_1 + 0x18),(longlong *)local_58,local_3e8,
                      (longlong *)&local_430);
        if (0xf < local_440) {
          ppppuVar20 = (uint ****)local_438;
          if ((0xfff < local_440 + 1) &&
             (ppppuVar20 = (uint ****)local_438[-1],
             0x1f < (ulonglong)((longlong)local_438 + (-8 - (longlong)ppppuVar20)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppuVar20);
        }
        uVar19 = 1;
        goto LAB_1404458ed;
      }
      if (0xf < local_440) {
        FUN_1400f47c0(local_218,local_438,local_440);
      }
      local_3f0 = FUN_140421ca0(local_3f0 + 8,*(int **)((longlong)local_408 + 8),
                                (longlong *)&local_400);
      param_2 = local_3e8;
    } while (local_3f0 != local_3d0);
  }
  plVar11 = *(longlong **)(param_1 + 8);
  pcVar24 = *(code **)(*plVar11 + 8);
  puVar14 = param_2 + 4;
  if (0xf < *(ulonglong *)(param_2 + 10)) {
    puVar14 = *(uint **)puVar14;
  }
  plVar16 = FUN_140482120(local_3c8,"No keystore entry found for %d_%s",*(undefined8 *)(param_2 + 2)
                          ,puVar14);
  (*pcVar24)(plVar11,2,plVar16);
  uVar19 = 0;
LAB_1404458ed:
  if (0xf < local_240) {
    pvVar3 = (void *)CONCAT71(local_258[0]._1_7_,(undefined1)local_258[0]);
    pvVar18 = pvVar3;
    if ((0xfff < local_240 + 1) &&
       (pvVar18 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar18)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar18);
  }
  local_248 = 0;
  local_240 = 0xf;
  local_258[0]._0_1_ = 0;
  if (0xf < local_260) {
    pvVar3 = (void *)CONCAT71(local_278[0]._1_7_,local_278[0]._0_1_);
    pvVar18 = pvVar3;
    if ((0xfff < local_260 + 1) &&
       (pvVar18 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar18)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar18);
  }
  local_268 = 0;
  local_260 = 0xf;
  local_278[0]._0_1_ = 0;
  FUN_14043e3e0((longlong *)&local_430);
  return uVar19;
}

/* [VA: 0x140445cd0 | MOBILeditForensic.exe.c:705594] */
void * FUN_140445cd0(void *param_1,void *param_2,size_t param_3)

{
  memmove(param_1,param_2,param_3);
  return param_1;
}

/* [VA: 0x140445cf0 | MOBILeditForensic.exe.c:705603] */
void FUN_140445cf0(longlong param_1)

{
  if (-1 < *(longlong *)(param_1 + 0x18)) {
    *(longlong *)(param_1 + 0x18) = *(longlong *)(param_1 + 0x18) + 1;
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Can not switch from manual to automatic indexing");
}

/* [VA: 0x140445d30 | MOBILeditForensic.exe.c:705616] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_140445d30(longlong *param_1,longlong *param_2,longlong *param_3,undefined8 *param_4)

{
  undefined4 *puVar1;
  longlong lVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 *puVar5;
  void *pvVar6;
  longlong lVar7;
  uint uVar8;
  uint uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  bool bVar13;
  undefined1 auStack_128 [32];
  void *local_108;
  ulonglong local_100;
  longlong *local_f8;
  undefined8 *local_e8;
  uint uStack_e0;
  undefined4 uStack_dc;
  void **local_c0;
  undefined8 local_b8;
  uint local_a8;
  longlong local_a0;
  void *local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  ulonglong uStack_80;
  uint local_78 [2];
  uint local_70 [2];
  longlong local_68;
  undefined8 local_60 [4];
  ulonglong local_40;
  
  local_40 = DAT_143526600 ^ (ulonglong)auStack_128;
  lVar7 = *param_2;
  local_108 = (void *)0x0;
  local_100 = 0;
  plVar4 = param_3;
  local_f8 = param_1;
  local_108 = (void *)FUN_140e361a4(0x58);
  *(void **)local_108 = local_108;
  *(void **)((longlong)local_108 + 8) = local_108;
  *(void **)((longlong)local_108 + 0x10) = local_108;
  *(undefined2 *)((longlong)local_108 + 0x18) = 0x101;
  uStack_90 = 0;
  local_88 = 0;
  uStack_80 = 0xf;
  local_98 = (void *)0x0;
  local_f8 = (longlong *)CONCAT44(local_f8._4_4_,*(undefined4 *)(lVar7 + 4));
  uVar12 = (ulonglong)(*(int *)(lVar7 + 8) + 0xc);
  uVar10 = 0xc;
  if (0xc < uVar12) {
    do {
      uVar9 = *(uint *)(lVar7 + uVar10);
      uVar11 = uVar10 + 4;
      uVar8 = uVar9 & 0xf0000000;
      local_a8 = uVar9;
      if (uVar8 < 0x50000001) {
        if (uVar8 == 0x50000000) goto LAB_140445f3e;
        if ((uVar8 + 0xf0000000 & 0xcfffffff) == 0) {
          puVar1 = (undefined4 *)(lVar7 + uVar11);
          uVar11 = uVar10 + 8;
          if ((uVar8 + 0xf0000000 & 0xefffffff) == 0) {
            if (uVar9 < 0x100002bf) {
              if ((((uVar9 != 0x100002be) && (uVar9 != 0x10000002)) && (uVar9 != 0x1000000a)) &&
                 ((uVar9 != 0x1000012d && (uVar9 != 0x10000130)))) {
                bVar13 = uVar9 == 0x100001f8;
LAB_140445e77:
                if (!bVar13) {
                  if (param_3 == (longlong *)0x0) goto LAB_140446065;
                  pcVar3 = *(code **)(*param_3 + 8);
                  plVar4 = FUN_140482120((longlong *)local_78,"Unsupported enum type: %d",
                                         (ulonglong)uVar9,param_4);
                  (*pcVar3)(param_3,2);
                  goto LAB_140445ea9;
                }
              }
            }
            else if (((uVar9 != 0x20000001) && (uVar9 != 0x20000004)) && (uVar9 != 0x20000005)) {
              bVar13 = uVar9 == 0x20000006;
              goto LAB_140445e77;
            }
LAB_140445e2e:
            local_a0 = CONCAT44(local_a0._4_4_,*puVar1);
            lVar2 = local_a0;
            goto LAB_140445f66;
          }
          if ((uVar8 + 0xd0000000 & 0xefffffff) == 0) goto LAB_140445e2e;
LAB_140445ea9:
          if (param_3 != (longlong *)0x0) {
            pcVar3 = *(code **)(*param_3 + 8);
            plVar4 = FUN_140482120((longlong *)local_78,"\tParsing tag %x failed",(ulonglong)uVar9,
                                   param_4);
            (*pcVar3)(param_3,3);
          }
        }
        else {
LAB_140445f03:
          if (param_3 != (longlong *)0x0) {
            pcVar3 = *(code **)(*param_3 + 8);
            plVar4 = FUN_140482120((longlong *)local_78,"\tFound invalid parameters",plVar4,param_4)
            ;
            (*pcVar3)(param_3,2);
          }
        }
      }
      else {
        if (uVar8 == 0x60000000) {
LAB_140445f3e:
          lVar2 = *(longlong *)(lVar7 + uVar11);
          uVar11 = uVar10 + 0xc;
          if (((uVar8 != 0x50000000) && (uVar8 != 0x60000000)) && (uVar8 != 0xa0000000)) {
            *param_1 = 0;
            param_1[1] = 0;
            lVar7 = FUN_140e361a4(0x58);
            *(longlong *)lVar7 = lVar7;
            *(longlong *)(lVar7 + 8) = lVar7;
            *(longlong *)(lVar7 + 0x10) = lVar7;
            *(undefined2 *)(lVar7 + 0x18) = 0x101;
            *param_1 = lVar7;
            if (uStack_80 < 0x10) goto LAB_1404461b1;
            pvVar6 = local_98;
            if ((0xfff < uStack_80 + 1) &&
               (pvVar6 = *(void **)((longlong)local_98 + -8),
               0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar6))))
            goto LAB_140446128;
            thunk_FUN_140e3676c(pvVar6);
            goto LAB_1404461b1;
          }
        }
        else {
          if (uVar8 != 0x70000000) {
            if ((uVar8 + 0x80000000 & 0xefffffff) != 0) {
              if (uVar8 != 0xa0000000) goto LAB_140445f03;
              goto LAB_140445f3e;
            }
            *param_1 = 0;
            param_1[1] = 0;
            pvVar6 = (void *)FUN_140e361a4(0x58);
            *(void **)pvVar6 = pvVar6;
            *(void **)((longlong)pvVar6 + 8) = pvVar6;
            *(void **)((longlong)pvVar6 + 0x10) = pvVar6;
            *(undefined2 *)((longlong)pvVar6 + 0x18) = 0x101;
            *param_1 = (longlong)local_108;
            uVar10 = param_1[1];
            param_1[1] = local_100;
            local_108 = pvVar6;
            local_100 = uVar10;
            if (uStack_80 < 0x10) goto LAB_1404461b1;
            pvVar6 = local_98;
            if ((uStack_80 + 1 < 0x1000) ||
               (pvVar6 = *(void **)((longlong)local_98 + -8),
               (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar6)) < 0x20))
            goto LAB_1404461a7;
            goto LAB_140446128;
          }
          uVar11 = uVar10 + 5;
          local_a0 = CONCAT71(local_a0._1_7_,1);
          lVar2 = local_a0;
        }
LAB_140445f66:
        local_a0 = lVar2;
        local_68 = local_a0;
        local_78[0] = uVar9;
        local_70[0] = uVar9;
        FUN_140293c50(local_60,&local_98);
        pvVar6 = local_108;
        local_c0 = &local_108;
        local_b8 = (longlong *)0x0;
        plVar4 = (longlong *)FUN_140e361a4(0x58);
        *(uint *)(plVar4 + 4) = local_78[0];
        *(uint *)(plVar4 + 5) = local_70[0];
        plVar4[6] = local_68;
        local_b8 = plVar4;
        FUN_140293c50(plVar4 + 7,local_60);
        *plVar4 = (longlong)pvVar6;
        plVar4[1] = (longlong)pvVar6;
        plVar4[2] = (longlong)pvVar6;
        *(undefined2 *)(plVar4 + 3) = 0;
        param_4 = *(undefined8 **)((longlong)local_108 + 8);
        uVar9 = 0;
        if (*(char *)((longlong)param_4 + 0x19) == '\0') {
          puVar5 = param_4;
          do {
            param_4 = puVar5;
            if (*(uint *)(plVar4 + 4) < *(uint *)(param_4 + 4)) {
              puVar5 = (undefined8 *)*param_4;
            }
            else {
              puVar5 = (undefined8 *)param_4[2];
            }
            uVar9 = (uint)(*(uint *)(plVar4 + 4) < *(uint *)(param_4 + 4));
          } while (*(char *)((longlong)puVar5 + 0x19) == '\0');
        }
        _uStack_e0 = CONCAT44(local_b8._4_4_,uVar9);
        local_e8 = param_4;
        if (local_100 == 0x2e8ba2e8ba2e8ba) {
                    // WARNING: Subroutine does not return
          FUN_14010ca90();
        }
        local_b8 = (longlong *)0x0;
        FUN_14043d070((longlong *)&local_108,(longlong *)&local_e8,plVar4);
        FUN_1403ea910((longlong)local_70);
      }
LAB_140446065:
      uVar10 = uVar11;
    } while (uVar11 < uVar12);
  }
  if ((local_100 < ((ulonglong)local_f8 & 0xffffffff)) && (param_3 != (longlong *)0x0)) {
    pcVar3 = *(code **)(*param_3 + 8);
    plVar4 = FUN_140482120((longlong *)local_78,"\tNot all parameters were found",plVar4,param_4);
    (*pcVar3)(param_3,3,plVar4);
  }
  *param_1 = 0;
  param_1[1] = 0;
  pvVar6 = (void *)FUN_140e361a4(0x58);
  *(void **)pvVar6 = pvVar6;
  *(void **)((longlong)pvVar6 + 8) = pvVar6;
  *(void **)((longlong)pvVar6 + 0x10) = pvVar6;
  *(undefined2 *)((longlong)pvVar6 + 0x18) = 0x101;
  *param_1 = (longlong)local_108;
  uVar10 = param_1[1];
  param_1[1] = local_100;
  local_108 = pvVar6;
  local_100 = uVar10;
  if (0xf < uStack_80) {
    pvVar6 = local_98;
    if ((0xfff < uStack_80 + 1) &&
       (pvVar6 = *(void **)((longlong)local_98 + -8),
       0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)*(void **)((longlong)local_98 + -8)))
       )) {
LAB_140446128:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
LAB_1404461a7:
    thunk_FUN_140e3676c(pvVar6);
  }
LAB_1404461b1:
  FUN_1403e9060(&local_108,&local_108,*(longlong **)((longlong)local_108 + 8));
  thunk_FUN_140e3676c(local_108);
  return param_1;
}

/* [VA: 0x140446270 | MOBILeditForensic.exe.c:705868] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

bool FUN_140446270(longlong param_1,longlong *param_2,longlong *param_3,undefined8 *param_4)

{
  ulonglong uVar1;
  code *pcVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong *plVar5;
  size_t sVar6;
  undefined8 *puVar7;
  size_t sVar8;
  bool bVar9;
  undefined1 auStack_a8 [32];
  void *local_88 [2];
  undefined8 *local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  longlong lStack_60;
  longlong local_58;
  ulonglong uStack_50;
  undefined8 local_48;
  ulonglong local_40;
  
  local_40 = DAT_143526600 ^ (ulonglong)auStack_a8;
  uVar1 = param_2[2];
  if (uVar1 < 0x28) {
    plVar5 = *(longlong **)(param_1 + 8);
    pcVar2 = *(code **)(*plVar5 + 8);
    plVar4 = FUN_140482120(&local_68,"Keystore blob too small: %x",uVar1,param_4);
    (*pcVar2)(plVar5,3,plVar4);
    bVar9 = false;
  }
  else {
    plVar5 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      plVar5 = (longlong *)*param_2;
    }
    local_68 = (undefined8 *)*plVar5;
    lStack_60 = plVar5[1];
    local_58 = plVar5[2];
    uStack_50 = plVar5[3];
    local_48 = plVar5[4];
    plVar5 = param_3;
    FUN_140e33af0((undefined1 (*) [32])((longlong)&local_48 + 4),(undefined1 (*) [32])&local_40);
    if ((local_68._1_1_ == '\x05') || (local_68._1_1_ == '\x06')) {
      if (uVar1 != (longlong)local_48._4_4_ + 0x28U) {
        plVar4 = *(longlong **)(param_1 + 8);
        pcVar2 = *(code **)(*plVar4 + 8);
        plVar5 = FUN_140482120(&local_68,"Unexpected content length",plVar5,param_4);
        (*pcVar2)(plVar4,2,plVar5);
      }
      plVar5 = *(longlong **)(param_1 + 8);
      local_68 = (undefined8 *)0x0;
      lStack_60 = 0;
      local_58 = 0;
      uStack_50 = 0;
      if ((ulonglong)param_2[2] < 0x28) {
                    // WARNING: Subroutine does not return
        FUN_140313790();
      }
      sVar6 = param_2[2] - 0x28;
      sVar8 = 0xffffffffffffffff;
      if (sVar6 != 0xffffffffffffffff) {
        sVar8 = sVar6;
      }
      if (0xf < (ulonglong)param_2[3]) {
        param_2 = (longlong *)*param_2;
      }
      FUN_1400ff800(&local_68,param_2 + 5,sVar8);
      local_78 = &local_68;
      if (0xf < uStack_50) {
        local_78 = local_68;
      }
      uStack_70 = local_58;
      plVar5 = FUN_140445d30((longlong *)local_88,(longlong *)&local_78,plVar5,param_4);
      if (param_3 != plVar5) {
        lVar3 = *param_3;
        FUN_1403e9060(param_3,param_3,*(longlong **)(lVar3 + 8));
        *(longlong *)(lVar3 + 8) = lVar3;
        *(longlong *)lVar3 = lVar3;
        *(longlong *)(lVar3 + 0x10) = lVar3;
        param_3[1] = 0;
        lVar3 = *param_3;
        *param_3 = *plVar5;
        *plVar5 = lVar3;
        lVar3 = param_3[1];
        param_3[1] = plVar5[1];
        plVar5[1] = lVar3;
      }
      FUN_1403e9060(local_88,local_88,*(longlong **)((longlong)local_88[0] + 8));
      thunk_FUN_140e3676c(local_88[0]);
      if (0xf < uStack_50) {
        puVar7 = local_68;
        if ((0xfff < uStack_50 + 1) &&
           (puVar7 = (undefined8 *)local_68[-1],
           0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)puVar7)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(puVar7);
      }
      bVar9 = param_3[1] != 0;
    }
    else {
      plVar4 = *(longlong **)(param_1 + 8);
      pcVar2 = *(code **)(*plVar4 + 8);
      plVar5 = FUN_140482120(&local_68,"Unexpected blob type",plVar5,param_4);
      (*pcVar2)(plVar4,2,plVar5);
      bVar9 = false;
    }
  }
  return bVar9;
}

/* [VA: 0x1404464d0 | MOBILeditForensic.exe.c:705986] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_1404464d0(longlong param_1,ulonglong *param_2,uint *param_3,undefined8 param_4)

{
  undefined1 uVar1;
  longlong *plVar2;
  ulonglong *puVar3;
  ulonglong uVar4;
  longlong *plVar5;
  void *pvVar6;
  code *pcVar7;
  ulonglong uVar8;
  undefined1 auStack_78 [40];
  undefined8 local_50;
  ulonglong uStack_48;
  ulonglong local_40;
  ulonglong uStack_38;
  undefined8 local_30;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStack_78;
  if (param_2[2] < 0x28) {
    plVar5 = *(longlong **)(param_1 + 8);
    pcVar7 = *(code **)(*plVar5 + 8);
    plVar2 = FUN_140482120(&local_50,"Keystore blob too small: %x",param_2[2],param_4);
    goto LAB_140446581;
  }
  puVar3 = param_2;
  if (0xf < param_2[3]) {
    puVar3 = (ulonglong *)*param_2;
  }
  local_50 = (void *)*puVar3;
  uStack_48 = puVar3[1];
  local_40 = puVar3[2];
  uStack_38 = puVar3[3];
  local_30 = puVar3[4];
  FUN_140e33af0((undefined1 (*) [32])((longlong)&local_30 + 4),(undefined1 (*) [32])local_28);
  if (local_50._1_1_ == 4) {
    if (*param_3 == 0) {
LAB_1404465b3:
      if ((((ulonglong)local_50 & 0x10000) == 0) && (((ulonglong)local_50 & 0x40000) == 0)) {
        uVar1 = 0;
      }
      else {
        uVar1 = 1;
      }
      uVar8 = (ulonglong)local_30._4_4_;
      *(undefined1 *)(param_3 + 10) = uVar1;
      uVar4 = param_2[2];
      if (uVar8 + 0x28 <= uVar4) {
        local_50 = (void *)0x0;
        uStack_48 = 0;
        local_40 = 0;
        uStack_38 = 0;
        if (uVar4 < 0x28) {
                    // WARNING: Subroutine does not return
          FUN_140313790();
        }
        if (uVar4 - 0x28 < uVar8) {
          uVar8 = uVar4 - 0x28;
        }
        if (0xf < param_2[3]) {
          param_2 = (ulonglong *)*param_2;
        }
        FUN_1400ff800(&local_50,param_2 + 5,uVar8);
        plVar5 = FUN_14030e920((longlong *)(param_3 + 2),&local_50);
        if (0xf < uStack_38) {
          pvVar6 = local_50;
          if ((0xfff < uStack_38 + 1) &&
             (pvVar6 = *(void **)((longlong)local_50 + -8),
             0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          plVar5 = (longlong *)thunk_FUN_140e3676c(pvVar6);
        }
        return CONCAT71((int7)((ulonglong)plVar5 >> 8),1);
      }
      plVar5 = *(longlong **)(param_1 + 8);
      pcVar7 = *(code **)(*plVar5 + 8);
      if (((ulonglong)local_50 & 0x40000) == 0) {
        plVar2 = FUN_140482120(&local_50,"Keystore blob too small: %x, expected value length %x",
                               uVar4,uVar8);
      }
      else {
        plVar2 = FUN_140482120(&local_50,"Keystore blob is super encrypted",uVar8,uVar8);
      }
      goto LAB_140446581;
    }
  }
  else if ((local_50._1_1_ == 1) && (*param_3 - 1 < 2)) goto LAB_1404465b3;
  plVar5 = *(longlong **)(param_1 + 8);
  pcVar7 = *(code **)(*plVar5 + 8);
  plVar2 = FUN_140482120(&local_50,"Keystore type/subcomponent mismatch: %d/%d",(ulonglong)*param_3,
                         (ulonglong)local_50._1_1_);
LAB_140446581:
  uVar4 = (*pcVar7)(plVar5,3,plVar2);
  return uVar4 & 0xffffffffffffff00;
}

/* [VA: 0x1404466d0 | MOBILeditForensic.exe.c:706089] */
void FUN_1404466d0(undefined8 *param_1,undefined1 param_2)

{
  if ((ulonglong)param_1[3] < param_1[2] + 1) {
    (**(code **)*param_1)();
  }
  *(undefined1 *)(param_1[1] + param_1[2]) = param_2;
  param_1[2] = param_1[2] + 1;
  return;
}

/* [VA: 0x140446710 | MOBILeditForensic.exe.c:706102] */
void FUN_140446710(undefined8 *param_1,undefined1 param_2)

{
  ulonglong uVar1;
  byte local_res8;
  
  uVar1 = param_1[2];
  if (uVar1 < (ulonglong)param_1[3]) {
    param_1[2] = uVar1 + 1;
    if (0xf < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    *(undefined1 *)((longlong)param_1 + uVar1) = param_2;
    *(undefined1 *)((longlong)param_1 + uVar1 + 1) = 0;
    return;
  }
  FUN_140305c00(param_1,1,(ulonglong)local_res8,param_2);
  return;
}

/* [VA: 0x140446750 | MOBILeditForensic.exe.c:706124] */
void FUN_140446750(longlong *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)param_1[1];
  if (puVar1 != (undefined4 *)param_1[2]) {
    FUN_14042fef0(param_1,puVar1,param_2);
    param_1[1] = param_1[1] + 0x60;
    return;
  }
  FUN_140421360(param_1,puVar1,param_2);
  return;
}

/* [VA: 0x140446800 | MOBILeditForensic.exe.c:706141] */
void FUN_140446800(undefined8 *param_1,ulonglong param_2)

{
  longlong lVar1;
  
  if ((ulonglong)param_1[3] < param_2) {
    lVar1 = param_1[2];
    FUN_14030e560(param_1,param_2 - lVar1);
    param_1[2] = lVar1;
  }
  return;
}

/* [VA: 0x140446840 | MOBILeditForensic.exe.c:706156] */
void FUN_140446840(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = (longlong *)param_1[1];
  *param_1 = 0;
  param_1[1] = 0;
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

/* [VA: 0x1404468f0 | MOBILeditForensic.exe.c:706191] */
void FUN_1404468f0(longlong *param_1)

{
  longlong lVar1;
  size_t sVar2;
  void *pvVar3;
  ulonglong uVar4;
  void *pvVar5;
  void *pvVar6;
  
  if (0xf < (ulonglong)param_1[3]) {
    uVar4 = param_1[2];
    if (uVar4 < 0x10) {
      pvVar6 = (void *)*param_1;
      memcpy(param_1,pvVar6,uVar4 + 1);
      pvVar5 = pvVar6;
      if ((param_1[3] + 1U < 0x1000) ||
         (pvVar5 = *(void **)((longlong)pvVar6 + -8),
         (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar5)) < 0x20)) {
        thunk_FUN_140e3676c(pvVar5);
        param_1[3] = 0xf;
        return;
      }
LAB_140446a33:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    uVar4 = uVar4 | 0xf;
    if (0x7fffffffffffffff < uVar4) {
      uVar4 = 0x7fffffffffffffff;
    }
    if (uVar4 < (ulonglong)param_1[3]) {
      sVar2 = uVar4 + 1;
      if (sVar2 == 0) {
        pvVar6 = (void *)0x0;
      }
      else if (sVar2 < 0x1000) {
        pvVar6 = (void *)FUN_140e361a4(sVar2);
      }
      else {
        if (uVar4 + 0x28 <= sVar2) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar1 = FUN_140e361a4(uVar4 + 0x28);
        if (lVar1 == 0) goto LAB_140446a33;
        pvVar6 = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)pvVar6 - 8) = lVar1;
      }
      memcpy(pvVar6,(void *)*param_1,param_1[2] + 1);
      pvVar5 = (void *)*param_1;
      pvVar3 = pvVar5;
      if ((0xfff < param_1[3] + 1U) &&
         (pvVar3 = *(void **)((longlong)pvVar5 + -8),
         0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar3)))) goto LAB_140446a33;
      thunk_FUN_140e3676c(pvVar3);
      *param_1 = (longlong)pvVar6;
      param_1[3] = uVar4;
    }
  }
  return;
}

/* [VA: 0x140446a40 | MOBILeditForensic.exe.c:706256] */
bool FUN_140446a40(void)

{
  int iVar1;
  
  iVar1 = _fdsign();
  return iVar1 != 0;
}

/* [VA: 0x140446a60 | MOBILeditForensic.exe.c:706267] */
bool FUN_140446a60(void)

{
  int iVar1;
  
  iVar1 = _dsign();
  return iVar1 != 0;
}

/* [VA: 0x140446a80 | MOBILeditForensic.exe.c:706278] */
bool FUN_140446a80(void)

{
  int iVar1;
  
  iVar1 = _ldsign();
  return iVar1 != 0;
}

/* [VA: 0x140446b50 | MOBILeditForensic.exe.c:706289] */
ulonglong FUN_140446b50(undefined8 *param_1,void *param_2)

{
  int iVar1;
  undefined8 *_Buf1;
  undefined4 extraout_var;
  ulonglong _Size;
  
  _Buf1 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    _Buf1 = (undefined8 *)*param_1;
  }
  _Size = 0xffffffffffffffff;
  do {
    _Size = _Size + 1;
  } while (*(char *)((longlong)param_2 + _Size) != '\0');
  if ((ulonglong)param_1[2] < _Size) {
    return (ulonglong)_Buf1 & 0xffffffffffffff00;
  }
  iVar1 = memcmp(_Buf1,param_2,_Size);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar1) >> 8),iVar1 == 0);
}

/* [VA: 0x140446ba0 | MOBILeditForensic.exe.c:706314] */
ulonglong FUN_140446ba0(undefined8 *param_1,undefined8 *param_2)

{
  int iVar1;
  undefined8 *_Buf1;
  undefined4 extraout_var;
  
  _Buf1 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    _Buf1 = (undefined8 *)*param_1;
  }
  if ((ulonglong)param_1[2] < (ulonglong)param_2[1]) {
    return (ulonglong)_Buf1 & 0xffffffffffffff00;
  }
  iVar1 = memcmp(_Buf1,(void *)*param_2,param_2[1]);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar1) >> 8),iVar1 == 0);
}

/* [VA: 0x140446be0 | MOBILeditForensic.exe.c:706334] */
bool FUN_140446be0(undefined8 *param_1,void *param_2)

{
  int iVar1;
  ulonglong _Size;
  
  _Size = 0xffffffffffffffff;
  do {
    _Size = _Size + 1;
  } while (*(char *)((longlong)param_2 + _Size) != '\0');
  if ((ulonglong)param_1[1] < _Size) {
    return false;
  }
  iVar1 = memcmp((void *)*param_1,param_2,_Size);
  return iVar1 == 0;
}

/* [VA: 0x140446c20 | MOBILeditForensic.exe.c:706353] */
bool FUN_140446c20(undefined8 *param_1,undefined8 *param_2)

{
  int iVar1;
  
  if ((ulonglong)param_1[1] < (ulonglong)param_2[1]) {
    return false;
  }
  iVar1 = memcmp((void *)*param_1,(void *)*param_2,param_2[1]);
  return iVar1 == 0;
}

/* [VA: 0x140446c50 | MOBILeditForensic.exe.c:706367] */
void FUN_140446c50(char *param_1,longlong *param_2,int param_3)

{
  int *piVar1;
  char *local_res8;
  
  piVar1 = _errno();
  if (0xf < *(ulonglong *)(param_1 + 0x18)) {
    param_1 = *(char **)param_1;
  }
  *piVar1 = 0;
  strtol(param_1,&local_res8,param_3);
  if (param_1 != local_res8) {
    if (*piVar1 != 0x22) {
      if (param_2 != (longlong *)0x0) {
        *param_2 = (longlong)local_res8 - (longlong)param_1;
      }
      return;
    }
                    // WARNING: Subroutine does not return
    std::_Xout_of_range("stol argument out of range");
  }
                    // WARNING: Subroutine does not return
  std::_Xinvalid_argument("invalid stol argument");
}

/* [VA: 0x140446ce0 | MOBILeditForensic.exe.c:706395] */
undefined8 *
FUN_140446ce0(undefined8 *param_1,undefined8 *param_2,ulonglong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  if (param_3 <= (ulonglong)param_1[2]) {
    uVar1 = param_1[2] - param_3;
    if (uVar1 < param_4) {
      param_4 = uVar1;
    }
    if (0xf < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    FUN_1400ff800(param_2,(void *)((longlong)param_1 + param_3),param_4);
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_140313790();
}

/* [VA: 0x140446d60 | MOBILeditForensic.exe.c:706422] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

void FUN_140446d60(longlong *param_1,longlong *param_2)

{
  ulonglong uVar1;
  bool bVar2;
  undefined8 *puVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined8 *puVar8;
  uint uVar9;
  undefined8 *puVar10;
  void *pvVar11;
  ulonglong uVar12;
  undefined ***pppuVar13;
  size_t sVar14;
  undefined1 auStack_1e8 [32];
  undefined ***local_1c8;
  undefined8 *puStack_1c0;
  undefined8 local_1b8;
  undefined **local_1b0 [7];
  undefined ***local_178;
  undefined **local_170;
  uint *local_168;
  undefined8 *puStack_160;
  undefined ***local_138;
  undefined **local_130;
  uint *local_128;
  undefined8 *puStack_120;
  undefined ***local_f8;
  longlong *local_f0;
  undefined **local_e8;
  undefined ***local_e0;
  undefined8 *puStack_d8;
  undefined ***local_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 auStack_90 [4];
  undefined **local_70;
  undefined1 local_68;
  undefined7 uStack_67;
  void *local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  ulonglong uStack_48;
  ulonglong local_40;
  
  local_40 = DAT_143526600 ^ (ulonglong)auStack_1e8;
  uStack_58 = 0;
  local_50 = 0;
  uStack_48 = 0xf;
  local_60 = (void *)0x0;
  local_1b8 = local_1b0;
  local_1b0[0] = std::_Func_impl_no_alloc<>::vftable;
  local_1c8 = local_1b0;
  uStack_a0 = 0;
  local_98 = 3;
  auStack_90[0] = 0xf;
  local_a8 = 0x676174;
  puVar8 = (undefined8 *)((undefined8 *)*param_2)[1];
  cVar4 = *(char *)((longlong)puVar8 + 0x19);
  local_178 = local_1b0;
  puVar3 = (undefined8 *)*param_2;
  local_f0 = param_2;
  while (cVar4 == '\0') {
    puVar10 = puVar8 + 4;
    uVar1 = puVar8[6];
    if (0xf < (ulonglong)puVar8[7]) {
      puVar10 = (undefined8 *)*puVar10;
    }
    uVar12 = uVar1;
    if (3 < uVar1) {
      uVar12 = 3;
    }
    iVar5 = memcmp(puVar10,&local_a8,uVar12);
    if (iVar5 == 0) {
      if (uVar1 < 3) {
        cVar4 = -1;
        goto LAB_140446e5e;
      }
      if (3 < uVar1) goto LAB_140446e5c;
LAB_140446e68:
      puVar10 = (undefined8 *)*puVar8;
    }
    else {
      if (iVar5 < 0) {
        cVar4 = -1;
      }
      else {
LAB_140446e5c:
        cVar4 = '\x01';
      }
LAB_140446e5e:
      if (-1 < cVar4) goto LAB_140446e68;
      puVar10 = (undefined8 *)puVar8[2];
      puVar8 = puVar3;
    }
    puVar3 = puVar8;
    puVar8 = puVar10;
    cVar4 = *(char *)((longlong)puVar10 + 0x19);
  }
  if (*(char *)((longlong)puVar3 + 0x19) != '\0') goto LAB_1404473e8;
  puVar8 = puVar3 + 4;
  uVar1 = puVar3[6];
  if (0xf < (ulonglong)puVar3[7]) {
    puVar8 = (undefined8 *)*puVar8;
  }
  sVar14 = 3;
  if (uVar1 < 3) {
    sVar14 = uVar1;
  }
  iVar5 = memcmp(&local_a8,puVar8,sVar14);
  if (iVar5 == 0) {
    if (3 < uVar1) {
      cVar4 = -1;
      goto LAB_140446ebc;
    }
    if (uVar1 < 3) goto LAB_140446eba;
  }
  else {
    if (iVar5 < 0) {
      cVar4 = -1;
    }
    else {
LAB_140446eba:
      cVar4 = '\x01';
    }
LAB_140446ebc:
    if (cVar4 < '\0') {
LAB_1404473e8:
                    // WARNING: Subroutine does not return
      std::_Xout_of_range("invalid map<K, T> key");
    }
  }
  pppuVar13 = local_1b0;
  if ((((uint *)(puVar3 + 8) == (uint *)0x0) || (*(char *)(puVar3 + 0xc) != '\0')) ||
     (cVar4 = FUN_14043bac0(), pppuVar13 = local_178, cVar4 == '\0')) {
    if (pppuVar13 != (undefined ***)0x0) {
      (*(code *)(*pppuVar13)[4])(pppuVar13,pppuVar13 != local_1b0);
    }
    bVar2 = true;
  }
  else {
    local_70._0_4_ = *(uint *)(puVar3 + 8);
    if (local_178 != (undefined ***)0x0) {
      (*(code *)(*local_178)[4])
                (local_178,CONCAT71((int7)((ulonglong)local_1b0 >> 8),local_178 != local_1b0));
    }
    bVar2 = false;
  }
  if (bVar2) {
    if (uStack_48 < 0x10) goto LAB_140446f6d;
    pvVar11 = local_60;
    if (0xfff < uStack_48 + 1) {
      pvVar11 = *(void **)((longlong)local_60 + -8);
      lVar6 = (longlong)local_60 - (longlong)pvVar11;
joined_r0x0001404470c7:
      if (0x1f < lVar6 - 8U) {
LAB_1404470cd:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
  }
  else {
    uVar9 = (uint)local_70 & 0xf0000000;
    local_1b8 = (undefined ***)(CONCAT44(local_1b8._4_4_,(uint)local_70) & 0xfffffffff0000000);
    if (uVar9 < 0x50000001) {
      if (uVar9 == 0x50000000) goto LAB_140447106;
      if ((uVar9 + 0xf0000000 & 0xcfffffff) == 0) {
        local_1c8 = &local_70;
        puStack_1c0 = &local_1b8;
        local_e8 = std::_Func_impl_no_alloc<>::vftable;
        uStack_a0 = 0;
        local_98 = 4;
        auStack_90[0] = 0xf;
        local_a8 = 0x61746164;
        local_e0 = local_1c8;
        puStack_d8 = puStack_1c0;
        local_b0 = &local_e8;
        uVar7 = FUN_140431db0(param_2,&local_a8,0,(longlong *)&local_e8);
        if ((char)uVar7 != '\0') goto LAB_14044704d;
      }
LAB_140447275:
      FUN_1403ea910((longlong)&local_70);
      goto LAB_14044727f;
    }
    if (uVar9 == 0x60000000) {
LAB_140447106:
      local_168 = (uint *)&local_70;
      puStack_1c0 = &local_1b8;
      local_170 = std::_Func_impl_no_alloc<>::vftable;
      local_1c8 = &local_170;
      uStack_a0 = 0;
      local_98 = 4;
      auStack_90[0] = 0xf;
      local_a8 = 0x61746164;
      puVar8 = (undefined8 *)((undefined8 *)*param_2)[1];
      cVar4 = *(char *)((longlong)puVar8 + 0x19);
      puStack_160 = puStack_1c0;
      local_138 = &local_170;
      puVar3 = (undefined8 *)*param_2;
      while (cVar4 == '\0') {
        puVar10 = puVar8 + 4;
        uVar1 = puVar8[6];
        if (0xf < (ulonglong)puVar8[7]) {
          puVar10 = (undefined8 *)*puVar10;
        }
        uVar12 = uVar1;
        if (4 < uVar1) {
          uVar12 = 4;
        }
        iVar5 = memcmp(puVar10,&local_a8,uVar12);
        if (iVar5 == 0) {
          if (uVar1 < 4) {
            cVar4 = -1;
            goto LAB_1404472cb;
          }
          if (4 < uVar1) goto LAB_1404472c9;
LAB_1404472d5:
          puVar10 = (undefined8 *)*puVar8;
        }
        else {
          if (iVar5 < 0) {
            cVar4 = -1;
          }
          else {
LAB_1404472c9:
            cVar4 = '\x01';
          }
LAB_1404472cb:
          if (-1 < cVar4) goto LAB_1404472d5;
          puVar10 = (undefined8 *)puVar8[2];
          puVar8 = puVar3;
        }
        puVar3 = puVar8;
        puVar8 = puVar10;
        cVar4 = *(char *)((longlong)puVar10 + 0x19);
      }
      if (*(char *)((longlong)puVar3 + 0x19) != '\0') goto LAB_1404473db;
      puVar8 = puVar3 + 4;
      uVar1 = puVar3[6];
      if (0xf < (ulonglong)puVar3[7]) {
        puVar8 = (undefined8 *)*puVar8;
      }
      sVar14 = 4;
      if (uVar1 < 4) {
        sVar14 = uVar1;
      }
      iVar5 = memcmp(&local_a8,puVar8,sVar14);
      if (iVar5 == 0) {
        if (4 < uVar1) {
          cVar4 = -1;
          goto LAB_14044732d;
        }
        if (uVar1 < 4) goto LAB_14044732b;
      }
      else {
        if (iVar5 < 0) {
          cVar4 = -1;
        }
        else {
LAB_14044732b:
          cVar4 = '\x01';
        }
LAB_14044732d:
        if (cVar4 < '\0') {
LAB_1404473db:
                    // WARNING: Subroutine does not return
          std::_Xout_of_range("invalid map<K, T> key");
        }
      }
      pppuVar13 = &local_170;
      if (((puVar3 + 8 == (undefined8 *)0x0) || (*(char *)(puVar3 + 0xc) != '\0')) ||
         (lVar6 = FUN_14043ba40((longlong)&local_170,puVar3 + 8), pppuVar13 = local_138,
         (char)lVar6 == '\0')) {
        bVar2 = true;
      }
      else {
        bVar2 = false;
      }
      if (pppuVar13 != (undefined ***)0x0) {
        (*(code *)(*pppuVar13)[4])(pppuVar13,pppuVar13 != &local_170);
      }
      if (bVar2) {
        if (0xf < uStack_48) {
          pvVar11 = local_60;
          if ((0xfff < uStack_48 + 1) &&
             (pvVar11 = *(void **)((longlong)local_60 + -8),
             0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)pvVar11)))) goto LAB_1404470cd;
          thunk_FUN_140e3676c(pvVar11);
        }
        local_50 = 0;
        uStack_48 = 0xf;
        local_60 = (void *)((ulonglong)local_60 & 0xffffffffffffff00);
LAB_14044727f:
        FUN_140436bc0(param_2);
        return;
      }
    }
    else if (uVar9 == 0x70000000) {
      local_68 = 1;
    }
    else {
      if ((uVar9 + 0x80000000 & 0xefffffff) != 0) {
        if (uVar9 != 0xa0000000) goto LAB_140447275;
        goto LAB_140447106;
      }
      local_128 = (uint *)&local_70;
      puStack_1c0 = &local_1b8;
      local_130 = std::_Func_impl_no_alloc<>::vftable;
      local_f8 = &local_130;
      local_1c8 = &local_130;
      uStack_a0 = 0;
      local_98 = 4;
      auStack_90[0] = 0xf;
      local_a8 = 0x61746164;
      puStack_120 = puStack_1c0;
      puVar8 = FUN_140441180(param_2,&local_a8);
      if ((puVar8 == (undefined8 *)0x0) || (*(char *)(puVar8 + 4) != '\x03')) {
LAB_140447251:
        bVar2 = true;
      }
      else {
        if (local_f8 == (undefined ***)0x0) {
                    // WARNING: Subroutine does not return
          std::_Xbad_function_call();
        }
        cVar4 = (*(code *)(*local_f8)[2])(local_f8,puVar8);
        if (cVar4 == '\0') goto LAB_140447251;
        bVar2 = false;
      }
      if (local_f8 != (undefined ***)0x0) {
        (*(code *)(*local_f8)[4])
                  (local_f8,CONCAT71((int7)((ulonglong)&local_130 >> 8),local_f8 != &local_130));
      }
      if (bVar2) goto LAB_140447275;
    }
LAB_14044704d:
    local_a8 = CONCAT44(local_a8._4_4_,(uint)local_70);
    uStack_a0 = CONCAT44(uStack_a0._4_4_,(uint)local_70);
    local_98 = CONCAT71(uStack_67,local_68);
    FUN_140293c50(auStack_90,&local_60);
    FUN_140443b20(param_1,(undefined4 *)&local_a8);
    FUN_1403ea910((longlong)&uStack_a0);
    if (uStack_48 < 0x10) goto LAB_140446f6d;
    pvVar11 = local_60;
    if (0xfff < uStack_48 + 1) {
      pvVar11 = *(void **)((longlong)local_60 + -8);
      lVar6 = (longlong)local_60 - (longlong)pvVar11;
      goto joined_r0x0001404470c7;
    }
  }
  thunk_FUN_140e3676c(pvVar11);
LAB_140446f6d:
  local_50 = 0;
  uStack_48 = 0xf;
  local_60 = (void *)((ulonglong)local_60 & 0xffffffffffffff00);
  FUN_1404219c0(param_2,param_2,*(longlong **)(*param_2 + 8));
  thunk_FUN_140e3676c((void *)*param_2);
  return;
}

/* [VA: 0x140447400 | MOBILeditForensic.exe.c:706791] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_140447400(undefined8 *param_1,undefined8 param_2)

{
  undefined1 auStack_68 [32];
  ulonglong local_48;
  undefined8 *puStack_40;
  char *local_38;
  undefined8 uStack_30;
  undefined8 local_20;
  undefined8 local_18;
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_68;
  local_20 = 0x3000000000000000;
  puStack_40 = &local_20;
  local_48 = 1;
  local_38 = 
  "\n\t\t\t\t\tSELECT\n\t\t\t\t\t\tkp.tag,\n\t\t\t\t\t\tkp.data\n\t\t\t\t\tFROM keyparameter kp\n\t\t\t\t\tWHERE kp.keyentryid = {}"
  ;
  uStack_30 = 0x60;
  local_18 = param_2;
  FUN_140433830(param_1,(longlong *)&local_38,&local_48);
  return param_1;
}

/* [VA: 0x1404474b0 | MOBILeditForensic.exe.c:706820] */
longlong *
FUN_1404474b0(longlong *param_1,void *param_2,longlong param_3,ulonglong param_4,int param_5)

{
  FUN_140427200(param_1,param_2,param_3,param_4,param_5);
  return param_1;
}

/* [VA: 0x1404474d0 | MOBILeditForensic.exe.c:706830] */
undefined8 *
FUN_1404474d0(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,uint param_4,uint param_5)

{
  FUN_140427420(param_1,param_2,param_3,param_4,param_5);
  return param_1;
}

/* [VA: 0x1404474f0 | MOBILeditForensic.exe.c:706840] */
longlong *
FUN_1404474f0(longlong *param_1,void *param_2,longlong param_3,ulonglong param_4,uint param_5)

{
  FUN_140427650(param_1,param_2,param_3,param_4,param_5);
  return param_1;
}

/* [VA: 0x140447510 | MOBILeditForensic.exe.c:706850] */
longlong * FUN_140447510(longlong *param_1,char *param_2,char *param_3,uint param_4)

{
  ulonglong uVar1;
  uint uVar2;
  char *_Src;
  size_t _Size;
  char *local_18;
  undefined4 local_10;
  
  uVar2 = param_4;
  if ((int)param_4 < 0) {
    if (param_2 == param_3) {
      *(undefined4 *)(param_1 + 1) = 0x84;
      *param_1 = (longlong)param_3;
      return param_1;
    }
    *param_2 = '-';
    param_2 = param_2 + 1;
    uVar2 = param_4 & 0x7fffffff;
  }
  if ((uVar2 & 0x7f800000) == 0x7f800000) {
    uVar2 = uVar2 & 0x7fffff;
    if (uVar2 == 0) {
      _Src = "inf";
      _Size = 3;
    }
    else if (((int)param_4 < 0) && (uVar2 == 0x400000)) {
      _Src = "nan(ind)";
      _Size = 8;
    }
    else if (uVar2 >> 0x16 == 0) {
      _Src = "nan(snan)";
      _Size = 9;
    }
    else {
      _Src = "nan";
      _Size = 3;
    }
    if ((longlong)param_3 - (longlong)param_2 < (longlong)_Size) {
      *(undefined4 *)(param_1 + 1) = 0x84;
      *param_1 = (longlong)param_3;
    }
    else {
      memcpy(param_2,_Src,_Size);
      *(undefined4 *)(param_1 + 1) = 0;
      *param_1 = (longlong)(param_2 + _Size);
    }
  }
  else {
    if (uVar2 == 0) {
      if (param_2 == param_3) {
        local_10 = 0x84;
      }
      else {
        *param_2 = '0';
        param_3 = param_2 + 1;
        local_10 = 0;
      }
    }
    else {
      uVar1 = FUN_14043fb30(uVar2 & 0x7fffff,uVar2 >> 0x17);
      FUN_14042edb0((longlong *)&local_18,param_2,(longlong)param_3,uVar1,0,uVar2 & 0x7fffff,
                    uVar2 >> 0x17);
      param_3 = local_18;
    }
    *(undefined4 *)(param_1 + 1) = local_10;
    *param_1 = (longlong)param_3;
  }
  return param_1;
}

/* [VA: 0x140447690 | MOBILeditForensic.exe.c:706924] */
longlong * FUN_140447690(longlong *param_1,char *param_2,char *param_3,uint param_4,int param_5)

{
  uint uVar1;
  char *_Src;
  size_t _Size;
  
  uVar1 = param_4;
  if ((int)param_4 < 0) {
    if (param_2 == param_3) {
      *param_1 = (longlong)param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    *param_2 = '-';
    param_2 = param_2 + 1;
    uVar1 = param_4 & 0x7fffffff;
  }
  if ((uVar1 & 0x7f800000) == 0x7f800000) {
    uVar1 = uVar1 & 0x7fffff;
    if (uVar1 == 0) {
      _Src = "inf";
      _Size = 3;
    }
    else if (((int)param_4 < 0) && (uVar1 == 0x400000)) {
      _Src = "nan(ind)";
      _Size = 8;
    }
    else if (uVar1 >> 0x16 == 0) {
      _Src = "nan(snan)";
      _Size = 9;
    }
    else {
      _Src = "nan";
      _Size = 3;
    }
    if ((longlong)param_3 - (longlong)param_2 < (longlong)_Size) {
      *param_1 = (longlong)param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    memcpy(param_2,_Src,_Size);
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = (longlong)(param_2 + _Size);
    return param_1;
  }
  if (param_5 == 4) {
    FUN_1404234a0(param_1,param_2,param_3,uVar1);
    return param_1;
  }
  FUN_1404237f0(param_1,param_2,param_3,uVar1,param_5);
  return param_1;
}

/* [VA: 0x1404477d0 | MOBILeditForensic.exe.c:706980] */
longlong *
FUN_1404477d0(longlong *param_1,char *param_2,char *param_3,float param_4,int param_5,uint param_6)

{
  float fVar1;
  uint uVar2;
  char *_Src;
  size_t _Size;
  
  fVar1 = param_4;
  if ((int)param_4 < 0) {
    if (param_2 == param_3) {
      *param_1 = (longlong)param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    *param_2 = '-';
    param_2 = param_2 + 1;
    fVar1 = ABS(param_4);
  }
  if (((uint)fVar1 & 0x7f800000) == 0x7f800000) {
    uVar2 = (uint)fVar1 & 0x7fffff;
    if (uVar2 == 0) {
      _Src = "inf";
      _Size = 3;
    }
    else if (((int)param_4 < 0) && (uVar2 == 0x400000)) {
      _Src = "nan(ind)";
      _Size = 8;
    }
    else if (uVar2 >> 0x16 == 0) {
      _Src = "nan(snan)";
      _Size = 9;
    }
    else {
      _Src = "nan";
      _Size = 3;
    }
    if ((longlong)param_3 - (longlong)param_2 < (longlong)_Size) {
      *param_1 = (longlong)param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    memcpy(param_2,_Src,_Size);
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = (longlong)(param_2 + _Size);
    return param_1;
  }
  if (param_5 == 1) {
    FUN_140423930(param_1,param_2,param_3,fVar1,param_6);
    return param_1;
  }
  if (param_5 != 2) {
    if (param_5 != 3) {
      FUN_140423010(param_1,param_2,param_3,(uint)fVar1,param_6);
      return param_1;
    }
    FUN_1404229e0(param_1,param_2,param_3,fVar1,param_6);
    return param_1;
  }
  FUN_140422920(param_1,param_2,param_3,fVar1,param_6);
  return param_1;
}

/* [VA: 0x140447950 | MOBILeditForensic.exe.c:707046] */
longlong * FUN_140447950(longlong *param_1,char *param_2,char *param_3)

{
  FUN_1404227c0(param_1,param_2,param_3);
  return param_1;
}

/* [VA: 0x140447980 | MOBILeditForensic.exe.c:707055] */
longlong *
FUN_140447980(longlong *param_1,char *param_2,char *param_3,undefined8 param_4,int param_5)

{
  FUN_1404221b0(param_1,param_2,param_3,param_4,param_5);
  return param_1;
}

/* [VA: 0x1404479b0 | MOBILeditForensic.exe.c:707065] */
longlong *
FUN_1404479b0(longlong *param_1,char *param_2,char *param_3,undefined8 param_4,int param_5,
             uint param_6)

{
  FUN_1404224a0(param_1,param_2,param_3,param_4,param_5,param_6);
  return param_1;
}

/* [VA: 0x1404479e0 | MOBILeditForensic.exe.c:707076] */
longlong * FUN_1404479e0(longlong *param_1,char *param_2,char *param_3)

{
  FUN_1404227c0(param_1,param_2,param_3);
  return param_1;
}

/* [VA: 0x140447a10 | MOBILeditForensic.exe.c:707085] */
longlong *
FUN_140447a10(longlong *param_1,char *param_2,char *param_3,undefined8 param_4,int param_5)

{
  FUN_1404221b0(param_1,param_2,param_3,param_4,param_5);
  return param_1;
}

/* [VA: 0x140447a40 | MOBILeditForensic.exe.c:707095] */
longlong *
FUN_140447a40(longlong *param_1,char *param_2,char *param_3,undefined8 param_4,int param_5,
             uint param_6)

{
  FUN_1404224a0(param_1,param_2,param_3,param_4,param_5,param_6);
  return param_1;
}

/* [VA: 0x140447a70 | MOBILeditForensic.exe.c:707106] */
undefined8 *
FUN_140447a70(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,ulonglong param_4,
             int param_5)

{
  FUN_140427860(param_1,param_2,param_3,param_4,param_5);
  return param_1;
}

/* [VA: 0x140447a90 | MOBILeditForensic.exe.c:707117] */
longlong *
FUN_140447a90(longlong *param_1,void *param_2,longlong param_3,ulonglong param_4,int param_5)

{
  FUN_140427ab0(param_1,param_2,param_3,param_4,param_5);
  return param_1;
}

/* [VA: 0x140447ab0 | MOBILeditForensic.exe.c:707127] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_140447ab0(undefined8 *param_1,ulonglong param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  char *pcVar3;
  undefined1 auStack_58 [40];
  undefined8 *local_30;
  char local_15 [5];
  ulonglong local_10;
  char *pcVar4;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_58;
  pcVar3 = local_15 + 2;
  if ((longlong)param_2 < 0) {
    uVar2 = -param_2;
    do {
      pcVar4 = pcVar3;
      pcVar3 = pcVar4 + -1;
      uVar1 = uVar2 / 10;
      *pcVar3 = (char)uVar2 + (char)uVar1 * -10 + '0';
      uVar2 = uVar1;
    } while (uVar1 != 0);
    pcVar3 = pcVar4 + -2;
    *pcVar3 = '-';
  }
  else {
    do {
      pcVar3 = pcVar3 + -1;
      uVar2 = param_2 / 10;
      *pcVar3 = (char)param_2 + (char)uVar2 * -10 + '0';
      param_2 = uVar2;
    } while (uVar2 != 0);
  }
  local_30 = param_1;
  FUN_14041c8a0(param_1,pcVar3,local_15 + 2);
  return param_1;
}

/* [VA: 0x140447b90 | MOBILeditForensic.exe.c:707170] */
undefined8 FUN_140447b90(longlong *param_1,undefined8 param_2)

{
  (**(code **)(*param_1 + 0x38))();
  return param_2;
}

/* [VA: 0x140447bd0 | MOBILeditForensic.exe.c:707179] */
longlong FUN_140447bd0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x140447c00 | MOBILeditForensic.exe.c:707188] */
longlong FUN_140447c00(void *param_1,size_t param_2,void *param_3)

{
  memmove(param_3,param_1,param_2);
  return param_2 + (longlong)param_3;
}

/* [VA: 0x140447c40 | MOBILeditForensic.exe.c:707197] */
undefined4 FUN_140447c40(longlong *param_1,uint param_2)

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
      goto LAB_140447d87;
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
LAB_140447d87:
  if ((*(char *)((longlong)puVar8 + 0x19) != '\0') || (param_2 < *(uint *)(puVar8 + 4))) {
    puVar8 = puVar7;
  }
  return *(undefined4 *)(puVar8 + 6);
}

/* [VA: 0x140447db0 | MOBILeditForensic.exe.c:707324] */
longlong *
FUN_140447db0(longlong *param_1,longlong *param_2,longlong param_3,void *param_4,void *param_5)

{
  undefined1 *puVar1;
  undefined8 ****_Src;
  longlong *plVar2;
  undefined1 *puVar3;
  undefined8 ***pppuVar4;
  undefined8 ****ppppuVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  size_t _Size;
  undefined8 ***local_48;
  undefined8 uStack_40;
  ulonglong local_38;
  ulonglong local_30;
  
  plVar2 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    plVar2 = (longlong *)*param_1;
  }
  uVar8 = param_3 - (longlong)plVar2;
  local_48 = (undefined8 ****)0x0;
  uStack_40 = 0;
  local_30 = 0xf;
  if (param_4 == param_5) {
    local_38 = 0;
    local_48 = (undefined8 ****)0x0;
  }
  else {
    uVar6 = (longlong)param_5 - (longlong)param_4;
    local_38 = 0;
    if (0x7fffffffffffffff < uVar6) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    if (0xf < uVar6) {
      uVar7 = uVar6 | 0xf;
      if (uVar7 < 0x8000000000000000) {
        if (uVar7 < 0x16) {
          uVar7 = 0x16;
        }
        puVar1 = (undefined1 *)(uVar7 + 1);
        if (puVar1 == (undefined1 *)0x0) {
          local_48 = (undefined8 ****)0x0;
          local_30 = uVar7;
        }
        else {
          if ((undefined1 *)0xfff < puVar1) {
            puVar3 = (undefined1 *)(uVar7 + 0x28);
            if (puVar3 <= puVar1) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_140447e5c;
          }
          local_48 = (undefined8 ***)FUN_140e361a4((size_t)puVar1);
          local_30 = uVar7;
        }
      }
      else {
        uVar7 = 0x7fffffffffffffff;
        puVar3 = &DAT_8000000000000027;
LAB_140447e5c:
        pppuVar4 = (undefined8 ***)FUN_140e361a4((size_t)puVar3);
        if (pppuVar4 == (undefined8 ***)0x0) goto LAB_140447ff8;
        local_48 = (undefined8 ***)((longlong)pppuVar4 + 0x27U & 0xffffffffffffffe0);
        local_48[-1] = pppuVar4;
        local_30 = uVar7;
      }
    }
    ppppuVar5 = &local_48;
    if (0xf < local_30) {
      ppppuVar5 = (undefined8 ****)local_48;
    }
    memmove(ppppuVar5,param_4,uVar6);
    local_38 = uVar6;
    *(undefined1 *)((longlong)ppppuVar5 + uVar6) = 0;
  }
  uVar6 = local_38;
  ppppuVar5 = &local_48;
  if (0xf < local_30) {
    ppppuVar5 = (undefined8 ****)local_48;
  }
  uVar7 = param_1[2];
  if (uVar7 < uVar8) {
                    // WARNING: Subroutine does not return
    FUN_140313790();
  }
  if (param_1[3] - uVar7 < local_38) {
    FUN_140404e80(param_1,local_38,(ulonglong)param_5 & 0xff,uVar8,ppppuVar5,local_38);
  }
  else {
    param_1[2] = uVar7 + local_38;
    plVar2 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      plVar2 = (longlong *)*param_1;
    }
    _Src = (undefined8 ****)((longlong)plVar2 + uVar8);
    _Size = local_38;
    if (((_Src < (undefined8 ****)((longlong)ppppuVar5 + local_38)) &&
        (ppppuVar5 <= (undefined8 ****)((longlong)plVar2 + uVar7))) && (_Size = 0, ppppuVar5 < _Src)
       ) {
      _Size = (longlong)_Src - (longlong)ppppuVar5;
    }
    memmove((void *)((longlong)_Src + local_38),_Src,(uVar7 - uVar8) + 1);
    memcpy(_Src,ppppuVar5,_Size);
    memcpy((void *)(_Size + (longlong)_Src),(void *)((longlong)ppppuVar5 + uVar6 + _Size),
           uVar6 - _Size);
  }
  if (0xf < local_30) {
    ppppuVar5 = (undefined8 ****)local_48;
    if ((0xfff < local_30 + 1) &&
       (ppppuVar5 = (undefined8 ****)local_48[-1],
       0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)ppppuVar5)))) {
LAB_140447ff8:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar5);
  }
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (longlong *)*param_1;
  }
  *param_2 = (longlong)param_1 + uVar8;
  return param_2;
}

/* [VA: 0x14044ba70 | MOBILeditForensic.exe.c:710194] */
void FUN_14044ba70(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_1[5]) {
    pvVar1 = (void *)param_1[2];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[5] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[4] = 0;
  param_1[5] = 0xf;
  *(undefined1 *)(param_1 + 2) = 0;
  FUN_1403e9060(param_1,param_1,*(longlong **)(*param_1 + 8));
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}

/* [VA: 0x14044baf0 | MOBILeditForensic.exe.c:710221] */
void FUN_14044baf0(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < *(ulonglong *)(param_1 + 0x40)) {
    pvVar1 = *(void **)(param_1 + 0x28);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(param_1 + 0x40) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_14044bb95;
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
LAB_14044bb95:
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

/* [VA: 0x14044bba0 | MOBILeditForensic.exe.c:710258] */
void FUN_14044bba0(longlong *param_1,void *param_2)

{
  size_t sVar1;
  
  sVar1 = 0xffffffffffffffff;
  do {
    sVar1 = sVar1 + 1;
  } while (*(char *)((longlong)param_2 + sVar1) != '\0');
  FUN_140295800(param_1,param_2,sVar1);
  return;
}

/* [VA: 0x14044bbc0 | MOBILeditForensic.exe.c:710273] */
undefined4 * FUN_14044bbc0(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *(undefined1 *)(param_1 + 2) = *(undefined1 *)(param_2 + 2);
  *(undefined1 *)((longlong)param_1 + 9) = *(undefined1 *)((longlong)param_2 + 9);
  FUN_14030e920((longlong *)(param_1 + 4),(longlong *)(param_2 + 4));
  *(undefined8 *)(param_1 + 0xc) = *(undefined8 *)(param_2 + 0xc);
  *(undefined8 *)(param_1 + 0xe) = *(undefined8 *)(param_2 + 0xe);
  *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(param_2 + 0x10);
  FUN_14030e920((longlong *)(param_1 + 0x12),(longlong *)(param_2 + 0x12));
  FUN_14030e920((longlong *)(param_1 + 0x1a),(longlong *)(param_2 + 0x1a));
  *(undefined8 *)(param_1 + 0x22) = *(undefined8 *)(param_2 + 0x22);
  FUN_14030e920((longlong *)(param_1 + 0x24),(longlong *)(param_2 + 0x24));
  *(undefined1 *)(param_1 + 0x2c) = *(undefined1 *)(param_2 + 0x2c);
  FUN_14030e920((longlong *)(param_1 + 0x2e),(longlong *)(param_2 + 0x2e));
  FUN_14030e920((longlong *)(param_1 + 0x36),(longlong *)(param_2 + 0x36));
  FUN_14030e920((longlong *)(param_1 + 0x3e),(longlong *)(param_2 + 0x3e));
  return param_1;
}

/* [VA: 0x14044bca0 | MOBILeditForensic.exe.c:710297] */
undefined8 * FUN_14044bca0(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  FUN_14030e920(param_1 + 3,param_2 + 3);
  return param_1;
}

/* [FID Helper | MOBILeditForensic.exe.c:710309] */
// Library Function - Single Match
//  public: void __cdecl `public: class std::basic_string<char,struct std::char_traits<char>,class
// std::allocator<char> > & __ptr64 __cdecl std::basic_string<char,struct
// std::char_traits<char>,class std::allocator<char> >::append(unsigned __int64,char)
// __ptr64'::`2'::<lambda_1>::operator()(char * __ptr64 const,char const * __ptr64 const,unsigned
// __int64,unsigned __int64,char)const __ptr64
// 
// Library: Visual Studio 2019 Release

void __thiscall
`public:_class_std::basic_string<>&___ptr64___cdecl_std::basic_string<>::append(unsigned___int64,char)___ptr64'
::__l2::<lambda_1>::operator()
          (<lambda_1> *this,char *param_1,char *param_2,__uint64 param_3,__uint64 param_4,
          char param_5)

{
  memcpy(param_1,param_2,param_3);
  memset(param_1 + param_3,(int)param_5,param_4);
  (param_1 + param_3)[param_4] = '\0';
  return;
}

/* [VA: 0x14044bd40 | MOBILeditForensic.exe.c:710333] */
undefined4 FUN_14044bd40(undefined8 param_1,char *param_2,long *param_3)

{
  long lVar1;
  int *piVar2;
  char *local_res10;
  
  piVar2 = _errno();
  if (0xf < *(ulonglong *)(param_2 + 0x18)) {
    param_2 = *(char **)param_2;
  }
  *piVar2 = 0;
  lVar1 = strtol(param_2,&local_res10,10);
  if (param_2 != local_res10) {
    if (*piVar2 != 0x22) {
      *param_3 = lVar1;
      return CONCAT31((int3)((uint)lVar1 >> 8),1);
    }
                    // WARNING: Subroutine does not return
    std::_Xout_of_range("stoi argument out of range");
  }
                    // WARNING: Subroutine does not return
  std::_Xinvalid_argument("invalid stoi argument");
}

/* [VA: 0x14044bdd0 | MOBILeditForensic.exe.c:710360] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

void FUN_14044bdd0(undefined8 *param_1,undefined8 param_2,longlong *param_3,undefined8 param_4)

{
  ulonglong uVar1;
  longlong *plVar2;
  code *pcVar3;
  undefined8 *puVar4;
  char cVar5;
  int iVar6;
  int *piVar7;
  undefined8 uVar8;
  longlong *plVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  ulonglong _Size;
  size_t _Size_00;
  undefined1 auStack_88 [32];
  undefined8 *local_68;
  longlong *local_60;
  longlong local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 local_40;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStack_88;
  uStack_50 = 0;
  local_48 = 5;
  local_40 = 0xf;
  local_58 = 0x65756c6176;
  puVar11 = (undefined8 *)((undefined8 *)*param_3)[1];
  cVar5 = *(char *)((longlong)puVar11 + 0x19);
  puVar4 = (undefined8 *)*param_3;
  local_60 = param_3;
  while (cVar5 == '\0') {
    puVar10 = puVar11 + 4;
    uVar1 = puVar11[6];
    if (0xf < (ulonglong)puVar11[7]) {
      puVar10 = (undefined8 *)*puVar10;
    }
    _Size = uVar1;
    if (5 < uVar1) {
      _Size = 5;
    }
    iVar6 = memcmp(puVar10,&local_58,_Size);
    if (iVar6 == 0) {
      if (uVar1 < 5) {
        cVar5 = -1;
        goto LAB_14044be7f;
      }
      if (5 < uVar1) goto LAB_14044be7d;
LAB_14044be89:
      puVar10 = (undefined8 *)*puVar11;
    }
    else {
      if (iVar6 < 0) {
        cVar5 = -1;
      }
      else {
LAB_14044be7d:
        cVar5 = '\x01';
      }
LAB_14044be7f:
      if (-1 < cVar5) goto LAB_14044be89;
      puVar10 = (undefined8 *)puVar11[2];
      puVar11 = puVar4;
    }
    puVar4 = puVar11;
    puVar11 = puVar10;
    cVar5 = *(char *)((longlong)puVar10 + 0x19);
  }
  if (*(char *)((longlong)puVar4 + 0x19) != '\0') goto LAB_14044bfc5;
  puVar11 = puVar4 + 4;
  uVar1 = puVar4[6];
  if (0xf < (ulonglong)puVar4[7]) {
    puVar11 = (undefined8 *)*puVar11;
  }
  _Size_00 = 5;
  if (uVar1 < 5) {
    _Size_00 = uVar1;
  }
  iVar6 = memcmp(&local_58,puVar11,_Size_00);
  if (iVar6 == 0) {
    if (uVar1 < 6) {
      if (4 < uVar1) goto LAB_14044bee6;
      goto LAB_14044bedc;
    }
    cVar5 = -1;
  }
  else if (iVar6 < 0) {
    cVar5 = -1;
  }
  else {
LAB_14044bedc:
    cVar5 = '\x01';
  }
  if (-1 < cVar5) {
LAB_14044bee6:
    puVar11 = puVar4 + 8;
    if ((puVar11 == (undefined8 *)0x0) || (*(char *)(puVar4 + 0xc) != '\x02')) {
      puVar11 = (undefined8 *)0x0;
    }
    if (puVar11 != (undefined8 *)0x0) {
      piVar7 = _errno();
      if (0xf < (ulonglong)puVar11[3]) {
        puVar11 = (undefined8 *)*puVar11;
      }
      *piVar7 = 0;
      uVar8 = strtoull(puVar11,&local_68,10);
      if (puVar11 == local_68) {
                    // WARNING: Subroutine does not return
        std::_Xinvalid_argument("invalid stoull argument");
      }
      if (*piVar7 == 0x22) {
                    // WARNING: Subroutine does not return
        std::_Xout_of_range("stoull argument out of range");
      }
      *(undefined8 *)*param_1 = uVar8;
      plVar2 = *(longlong **)param_1[1];
      pcVar3 = *(code **)(*plVar2 + 8);
      plVar9 = FUN_140482120(&local_58,"Found sp-handle value: %.16llx",*(undefined8 *)*param_1,
                             param_4);
      (*pcVar3)(plVar2,0,plVar9);
    }
    FUN_1404219c0(param_3,param_3,*(longlong **)(*param_3 + 8));
    thunk_FUN_140e3676c((void *)*param_3);
    return;
  }
LAB_14044bfc5:
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid map<K, T> key");
}

/* [VA: 0x14044bff0 | MOBILeditForensic.exe.c:710497] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_14044bff0(longlong *param_1,longlong *param_2,size_t param_3)

{
  void *pvVar1;
  longlong *plVar2;
  void *pvVar3;
  undefined1 auStack_68 [32];
  void *local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  ulonglong uStack_30;
  void *local_28;
  
  local_28 = (void *)(DAT_143526600 ^ (ulonglong)auStack_68);
  pvVar3 = local_28;
  if (param_3 != 0) {
    pvVar1 = (void *)*param_1;
    pvVar3 = (void *)((longlong)pvVar1 + param_3);
    if (pvVar3 <= (void *)param_1[1]) {
      local_48 = (void *)0x0;
      uStack_40 = 0;
      local_38 = 0;
      uStack_30 = 0;
      if (pvVar1 == pvVar3) {
        uStack_30 = 0xf;
        local_48 = (void *)0x0;
      }
      else {
        FUN_1400ff800(&local_48,pvVar1,param_3);
      }
      plVar2 = FUN_14030e920(param_2,(longlong *)&local_48);
      if (0xf < uStack_30) {
        pvVar3 = local_48;
        if ((0xfff < uStack_30 + 1) &&
           (pvVar3 = *(void **)((longlong)local_48 + -8),
           0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        plVar2 = (longlong *)thunk_FUN_140e3676c(pvVar3);
      }
      *param_1 = *param_1 + param_3;
      return CONCAT71((int7)((ulonglong)plVar2 >> 8),1);
    }
  }
  return (ulonglong)pvVar3 & 0xffffffffffffff00;
}

/* [VA: 0x14044c0d0 | MOBILeditForensic.exe.c:710549] */
void FUN_14044c0d0(longlong *param_1,undefined8 *param_2)

{
  size_t *psVar1;
  
  psVar1 = param_2 + 2;
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  FUN_1403137b0(param_1,param_2,*psVar1);
  return;
}

/* [VA: 0x14044c0f0 | MOBILeditForensic.exe.c:710564] */
longlong * FUN_14044c0f0(longlong *param_1,uint param_2)

{
  FUN_1403ea9f0(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14044c180 | MOBILeditForensic.exe.c:710576] */
undefined8 * FUN_14044c180(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}

/* [VA: 0x14044c1a0 | MOBILeditForensic.exe.c:710590] */
void FUN_14044c1a0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}

/* [VA: 0x14044c1b0 | MOBILeditForensic.exe.c:710602] */
void FUN_14044c1b0(longlong param_1,undefined8 *param_2,longlong *param_3,undefined8 param_4)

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
  FUN_14044bdd0((undefined8 *)(param_1 + 8),*param_2,(longlong *)&local_28,param_4);
  return;
}

/* [VA: 0x14044c2b0 | MOBILeditForensic.exe.c:710658] */
longlong FUN_14044c2b0(undefined8 *param_1,undefined8 *param_2)

{
  size_t *psVar1;
  size_t _Size;
  int iVar2;
  uint7 uVar3;
  undefined4 extraout_var;
  
  psVar1 = param_2 + 2;
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  _Size = param_1[2];
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (undefined8 *)*param_1;
  }
  uVar3 = (uint7)(*psVar1 >> 8);
  if (_Size != *psVar1) {
    return (ulonglong)uVar3 << 8;
  }
  if (_Size == 0) {
    return CONCAT71(uVar3,1);
  }
  iVar2 = memcmp(param_1,param_2,_Size);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar2) >> 8),iVar2 == 0);
}

/* [VA: 0x14044c300 | MOBILeditForensic.exe.c:710688] */
longlong FUN_14044c300(longlong param_1)

{
  return param_1 + 8;
}

/* [VA: 0x14044c350 | MOBILeditForensic.exe.c:710696] */
undefined8 * FUN_14044c350(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}

/* [VA: 0x14044c390 | MOBILeditForensic.exe.c:710710] */
TypeDescriptor * FUN_14044c390(void)

{
  return &`public:_unsigned___int64___cdecl_androidDecrypt::support::CFileBased::findSyntheticPasswordHandle(unsigned_int)const___ptr64'
          ::__l6::<lambda_1>::RTTI_Type_Descriptor;
}

/* [VA: 0x14044c3e0 | MOBILeditForensic.exe.c:710719] */
ulonglong FUN_14044c3e0(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (param_2 < 0x155555555555556) {
    sVar3 = param_2 * 0xc0;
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

/* [VA: 0x14044c450 | MOBILeditForensic.exe.c:710752] */
longlong * FUN_14044c450(longlong *param_1,ulonglong param_2,char param_3)

{
  longlong lVar1;
  longlong *plVar2;
  byte local_res8;
  
  lVar1 = param_1[2];
  if (param_2 <= (ulonglong)(param_1[3] - lVar1)) {
    param_1[2] = lVar1 + param_2;
    plVar2 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      plVar2 = (longlong *)*param_1;
    }
    memset((void *)((longlong)plVar2 + lVar1),(int)param_3,param_2);
    *(undefined1 *)((longlong)plVar2 + lVar1 + param_2) = 0;
    return param_1;
  }
  plVar2 = FUN_14030e3d0(param_1,param_2,(ulonglong)local_res8,param_2,param_3);
  return plVar2;
}

/* [VA: 0x14044c4e0 | MOBILeditForensic.exe.c:710776] */
void * FUN_14044c4e0(void *param_1,size_t param_2,byte param_3)

{
  if (param_2 != 0) {
    memset(param_1,(uint)param_3,param_2);
  }
  return param_1;
}

/* [VA: 0x14044c540 | MOBILeditForensic.exe.c:710787] */
undefined8 * FUN_14044c540(longlong *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  undefined8 *puVar7;
  undefined8 *_Buf2;
  undefined8 *puVar8;
  undefined8 *puVar9;
  ulonglong _Size;
  
  puVar9 = (undefined8 *)*param_1;
  if (*(char *)((longlong)puVar9[1] + 0x19) == '\0') {
    uVar1 = param_2[2];
    uVar2 = param_2[3];
    puVar8 = (undefined8 *)puVar9[1];
    do {
      puVar7 = puVar8 + 4;
      _Buf2 = param_2;
      if (0xf < uVar2) {
        _Buf2 = (undefined8 *)*param_2;
      }
      uVar3 = puVar8[6];
      if (0xf < (ulonglong)puVar8[7]) {
        puVar7 = (undefined8 *)*puVar7;
      }
      _Size = uVar3;
      if (uVar1 < uVar3) {
        _Size = uVar1;
      }
      iVar5 = memcmp(puVar7,_Buf2,_Size);
      if (iVar5 == 0) {
        if (uVar3 < uVar1) {
          cVar4 = -1;
          goto LAB_14044c5c4;
        }
        if (uVar1 < uVar3) goto LAB_14044c5c2;
LAB_14044c5ce:
        puVar7 = (undefined8 *)*puVar8;
        puVar9 = puVar8;
      }
      else {
        if (iVar5 < 0) {
          cVar4 = -1;
        }
        else {
LAB_14044c5c2:
          cVar4 = '\x01';
        }
LAB_14044c5c4:
        if (-1 < cVar4) goto LAB_14044c5ce;
        puVar7 = (undefined8 *)puVar8[2];
      }
      puVar8 = puVar7;
    } while (*(char *)((longlong)puVar7 + 0x19) == '\0');
  }
  if ((*(char *)((longlong)puVar9 + 0x19) == '\0') &&
     (uVar6 = FUN_140439ee0(param_1,param_2,puVar9 + 4), (char)uVar6 == '\0')) {
    return puVar9 + 8;
  }
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid map<K, T> key");
}

/* [VA: 0x14044c680 | MOBILeditForensic.exe.c:710857] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong *
FUN_14044c680(undefined8 *param_1,longlong *param_2,undefined8 *param_3,undefined8 *param_4)

{
  longlong *plVar1;
  code *pcVar2;
  longlong lVar3;
  ulonglong uVar4;
  undefined8 ****ppppuVar5;
  longlong *plVar6;
  undefined8 ***pppuVar7;
  ulonglong _Size;
  size_t sVar8;
  undefined8 uVar10;
  undefined1 auStackY_148 [32];
  byte local_108;
  longlong local_f0 [4];
  undefined8 ***local_d0;
  longlong lStack_c8;
  ulonglong local_c0;
  ulonglong uStack_b8;
  char local_a8 [8];
  undefined8 local_a0 [4];
  undefined8 ***local_80 [3];
  ulonglong local_68;
  ulonglong local_58;
  size_t sVar9;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_148;
  if (param_3[2] == 0) {
    local_d0 = (undefined8 ****)0x0;
    lStack_c8 = 0;
    local_c0 = 0;
    uStack_b8 = 0;
    sVar9 = 0xffffffffffffffff;
    do {
      sVar8 = sVar9 + 1;
      lVar3 = sVar9 + 1;
      sVar9 = sVar8;
    } while ("default-password"[lVar3] != '\0');
    FUN_1400ff800(&local_d0,"default-password",sVar8);
    uVar4 = local_c0;
    if (local_c0 < 0x20) {
      _Size = 0x20 - local_c0;
      if (uStack_b8 - local_c0 < _Size) {
        FUN_14030e3d0(&local_d0,_Size,(ulonglong)local_108,_Size,'\0');
      }
      else {
        local_c0 = 0x20;
        ppppuVar5 = &local_d0;
        if (0xf < uStack_b8) {
          ppppuVar5 = (undefined8 ****)local_d0;
        }
        memset((void *)((longlong)ppppuVar5 + uVar4),0,_Size);
        *(undefined1 *)(_Size + (longlong)((longlong)ppppuVar5 + uVar4)) = 0;
      }
    }
    else {
      local_c0 = 0x20;
      ppppuVar5 = &local_d0;
      if (0xf < uStack_b8) {
        ppppuVar5 = (undefined8 ****)local_d0;
      }
      *(undefined1 *)(ppppuVar5 + 4) = 0;
    }
    *param_2 = (longlong)local_d0;
    param_2[1] = lStack_c8;
    param_2[2] = local_c0;
    param_2[3] = uStack_b8;
  }
  else {
    uVar10 = *param_4;
    FUN_140486e10(local_a8,param_3,param_4 + 3,uVar10,*(uint *)(param_4 + 1),*(uint *)(param_4 + 2),
                  0x20);
    if (local_a8[0] == '\0') {
      plVar1 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar1 + 8);
      ppppuVar5 = local_80;
      if (0xf < local_68) {
        ppppuVar5 = (undefined8 ****)local_80[0];
      }
      FUN_140482120((longlong *)&local_d0,"scrypt failure: %s",ppppuVar5,uVar10);
      (*pcVar2)(plVar1,3);
      plVar1 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar1 + 8);
      plVar6 = FUN_1404814b0((longlong *)&local_d0,(byte *)(param_4 + 3),'\0');
      if (0xf < (ulonglong)plVar6[3]) {
        plVar6 = (longlong *)*plVar6;
      }
      if (0xf < (ulonglong)param_3[3]) {
        param_3 = (undefined8 *)*param_3;
      }
      plVar6 = FUN_140482120(local_f0,"scrypt pwd %s salt %s N %u, r %u, p %u",param_3,plVar6);
      (*pcVar2)(plVar1,3,plVar6);
      if (0xf < uStack_b8) {
        pppuVar7 = local_d0;
        if ((0xfff < uStack_b8 + 1) &&
           (pppuVar7 = (undefined8 ***)local_d0[-1],
           0x1f < (ulonglong)((longlong)local_d0 + (-8 - (longlong)pppuVar7)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppuVar7);
      }
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
    }
    else {
      FUN_140293c50(param_2,local_a0);
    }
    FUN_14044baf0((longlong)local_a8);
  }
  return param_2;
}

/* [VA: 0x14044c920 | MOBILeditForensic.exe.c:710979] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *
FUN_14044c920(undefined8 *param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  int *piVar1;
  code *pcVar2;
  undefined8 *puVar3;
  void *pvVar4;
  undefined8 uVar5;
  bool bVar6;
  longlong *plVar7;
  longlong lVar8;
  undefined8 *puVar9;
  ulonglong uVar10;
  longlong *plVar11;
  undefined8 ****ppppuVar12;
  void *pvVar13;
  ulonglong uVar14;
  size_t sVar15;
  longlong **pplVar16;
  char **ppcVar17;
  char *pcVar18;
  undefined1 auStackY_1f8 [32];
  void *local_1b0;
  undefined8 uStack_1a8;
  undefined8 *local_1a0;
  void *local_190;
  undefined8 uStack_188;
  undefined8 local_180;
  ulonglong uStack_178;
  char *local_170;
  undefined8 uStack_168;
  undefined8 local_160;
  ulonglong uStack_158;
  undefined8 ***local_150 [2];
  ulonglong local_140;
  ulonglong local_138;
  void *local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  ulonglong uStack_118;
  void *local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  ulonglong uStack_f8;
  void *local_f0 [3];
  ulonglong local_d8;
  undefined1 local_d0;
  undefined7 uStack_cf;
  undefined8 local_c0;
  ulonglong uStack_b8;
  undefined1 local_b0;
  undefined7 uStack_af;
  undefined8 local_a0;
  ulonglong uStack_98;
  void *local_90 [3];
  ulonglong local_78;
  char local_5c [4];
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_1f8;
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_1b0 = (void *)*param_1;
  uStack_1a8 = param_1[1];
  plVar7 = param_4;
  local_1a0 = param_2;
  bVar6 = FUN_140443c20(param_3,&local_1b0,param_3,param_4);
  if (!bVar6) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    return param_2;
  }
  FUN_140450970(param_1,local_150,(ulonglong)param_4 & 0xffffffff);
  if (local_140 == 0) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (local_138 < 0x10) {
      return param_2;
    }
    ppppuVar12 = (undefined8 ****)local_150[0];
    if ((0xfff < local_138 + 1) &&
       (ppppuVar12 = (undefined8 ****)local_150[0][-1],
       0x1f < (ulonglong)((longlong)local_150[0] + (-8 - (longlong)ppppuVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    goto LAB_14044cab1;
  }
  uStack_188 = 0;
  local_180 = 0;
  uStack_178 = 0xf;
  local_190 = (void *)0x0;
  if (local_140 < 0x1c) {
    plVar11 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar11 + 8);
    plVar7 = FUN_140482120((longlong *)local_f0,"Key data in wrong format. Size: %d",local_140,
                           plVar7);
    (*pcVar2)(plVar11,0,plVar7);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
LAB_14044ca34:
    if (0xf < uStack_178) {
      pvVar13 = local_190;
      if ((0xfff < uStack_178 + 1) &&
         (pvVar13 = *(void **)((longlong)local_190 + -8),
         0x1f < (ulonglong)((longlong)local_190 + (-8 - (longlong)pvVar13)))) {
LAB_14044d167:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar13);
    }
    local_180 = 0;
    uStack_178 = 0xf;
    local_190 = (void *)((ulonglong)local_190 & 0xffffffffffffff00);
    if (local_138 < 0x10) {
      return param_2;
    }
    ppppuVar12 = (undefined8 ****)local_150[0];
    if (local_138 + 1 < 0x1000) goto LAB_14044cab1;
    ppppuVar12 = (undefined8 ****)local_150[0][-1];
    lVar8 = (longlong)local_150[0] - (longlong)ppppuVar12;
  }
  else {
    local_1b0 = (void *)0x0;
    uStack_1a8 = 0;
    local_1b0 = (void *)FUN_140e361a4(0x58);
    *(void **)local_1b0 = local_1b0;
    *(void **)((longlong)local_1b0 + 8) = local_1b0;
    *(void **)((longlong)local_1b0 + 0x10) = local_1b0;
    *(undefined2 *)((longlong)local_1b0 + 0x18) = 0x101;
    local_170 = (char *)0x0;
    uStack_168 = 0;
    local_160 = 0;
    uStack_158 = 0;
    local_170 = (char *)FUN_140e361a4(0x20);
    local_160 = 0x11;
    uStack_158 = 0x1f;
    builtin_strncpy(local_170,"AES/GCM/NoPadding",0x12);
    FUN_14047f720((longlong *)&local_1b0,&local_170,1);
    if (0xf < uStack_158) {
      pcVar18 = local_170;
      if ((0xfff < uStack_158 + 1) &&
         (pcVar18 = *(char **)(local_170 + -8), (char *)0x1f < local_170 + (-8 - (longlong)pcVar18))
         ) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pcVar18);
    }
    FUN_14047f570((longlong *)&local_1b0,0x300003eb,0x80);
    local_170 = (char *)0x0;
    uStack_168 = 0;
    local_160 = 0;
    uStack_158 = 0;
    sVar15 = 0xc;
    if (local_140 < 0xc) {
      sVar15 = local_140;
    }
    ppppuVar12 = local_150;
    if (0xf < local_138) {
      ppppuVar12 = (undefined8 ****)local_150[0];
    }
    FUN_1400ff800(&local_170,ppppuVar12,sVar15);
    FUN_14047f340((longlong *)&local_1b0,0x900003e9,&local_170);
    if (0xf < uStack_158) {
      pcVar18 = local_170;
      if ((0xfff < uStack_158 + 1) &&
         (pcVar18 = *(char **)(local_170 + -8), (char *)0x1f < local_170 + (-8 - (longlong)pcVar18))
         ) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pcVar18);
    }
    local_130 = (void *)0x0;
    uStack_128 = 0;
    local_120 = 0;
    uStack_118 = 0;
    if (local_140 < 0xc) {
                    // WARNING: Subroutine does not return
      FUN_140313790();
    }
    sVar15 = 0xffffffffffffffff;
    if (local_140 - 0xc != 0xffffffffffffffff) {
      sVar15 = local_140 - 0xc;
    }
    ppppuVar12 = local_150;
    if (0xf < local_138) {
      ppppuVar12 = (undefined8 ****)local_150[0];
    }
    FUN_1400ff800(&local_130,(void *)((longlong)ppppuVar12 + 0xc),sVar15);
    puVar3 = (undefined8 *)*param_3;
    puVar9 = FUN_140453da0(local_90,(uint)param_4);
    puVar9 = FUN_140443a30(puVar9,0,"profile_key_name_decrypt_",0x19);
    local_110 = (void *)*puVar9;
    uStack_108 = puVar9[1];
    local_100 = puVar9[2];
    uStack_f8 = puVar9[3];
    puVar9[2] = 0;
    puVar9[3] = 0xf;
    *(undefined1 *)puVar9 = 0;
    pcVar18 = local_5c + 1;
    uVar10 = 0x67;
    do {
      pcVar18 = pcVar18 + -1;
      uVar14 = uVar10 / 10;
      *pcVar18 = (char)uVar10 + (char)uVar14 * -10 + '0';
      uVar10 = uVar14;
    } while (uVar14 != 0);
    FUN_14041c8a0((undefined8 *)&local_d0,pcVar18,local_5c + 1);
    uVar10 = FUN_140440a10(puVar3,2,(longlong **)&local_d0,(uint *)&local_110,(longlong *)&local_1b0
                           ,&local_130,(longlong)&local_190);
    if (0xf < uStack_b8) {
      pvVar4 = (void *)CONCAT71(uStack_cf,local_d0);
      pvVar13 = pvVar4;
      if ((0xfff < uStack_b8 + 1) &&
         (pvVar13 = *(void **)((longlong)pvVar4 + -8),
         0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar13);
    }
    local_c0 = 0;
    uStack_b8 = 0xf;
    local_d0 = 0;
    if (0xf < uStack_f8) {
      pvVar13 = local_110;
      if ((0xfff < uStack_f8 + 1) &&
         (pvVar13 = *(void **)((longlong)local_110 + -8),
         0x1f < (ulonglong)((longlong)local_110 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar13);
    }
    local_100 = 0;
    uStack_f8 = 0xf;
    local_110 = (void *)((ulonglong)local_110 & 0xffffffffffffff00);
    if (0xf < local_78) {
      pvVar13 = local_90[0];
      if ((0xfff < local_78 + 1) &&
         (pvVar13 = *(void **)((longlong)local_90[0] + -8),
         0x1f < (ulonglong)((longlong)local_90[0] + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar13);
    }
    if ((char)uVar10 != '\0') {
LAB_14044ce4f:
      uVar10 = uStack_178;
      uVar5 = local_180;
      *param_2 = local_190;
      param_2[1] = uStack_188;
      local_190 = (void *)((ulonglong)local_190 & 0xffffffffffffff00);
      local_180 = 0;
      uStack_178 = 0xf;
      param_2[2] = uVar5;
      param_2[3] = uVar10;
      if (0xf < uStack_118) {
        pvVar13 = local_130;
        if ((0xfff < uStack_118 + 1) &&
           (pvVar13 = *(void **)((longlong)local_130 + -8),
           0x1f < (ulonglong)((longlong)local_130 + (-8 - (longlong)pvVar13)))) {
LAB_14044d0f7:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar13);
      }
      local_120 = 0;
      uStack_118 = 0xf;
      local_130 = (void *)((ulonglong)local_130 & 0xffffffffffffff00);
      FUN_1403e9060(&local_1b0,&local_1b0,*(longlong **)((longlong)local_1b0 + 8));
      thunk_FUN_140e3676c(local_1b0);
      goto LAB_14044ca34;
    }
    puVar3 = (undefined8 *)*param_3;
    puVar9 = FUN_140453da0(local_f0,(uint)param_4);
    puVar9 = FUN_140443a30(puVar9,0,"profile_key_name_decrypt_",0x19);
    local_170 = (char *)*puVar9;
    uStack_168 = puVar9[1];
    local_160 = puVar9[2];
    uStack_158 = puVar9[3];
    puVar9[2] = 0;
    puVar9[3] = 0xf;
    *(undefined1 *)puVar9 = 0;
    pcVar18 = local_5c + 1;
    uVar10 = 1000;
    do {
      pcVar18 = pcVar18 + -1;
      uVar14 = uVar10 / 10;
      *pcVar18 = (char)uVar10 + (char)uVar14 * -10 + '0';
      uVar10 = uVar14;
    } while ((int)uVar14 != 0);
    FUN_14041c8a0((undefined8 *)&local_b0,pcVar18,local_5c + 1);
    ppcVar17 = &local_170;
    pplVar16 = (longlong **)&local_b0;
    uVar10 = FUN_140440a10(puVar3,0,pplVar16,(uint *)ppcVar17,(longlong *)&local_1b0,&local_130,
                           (longlong)&local_190);
    if (0xf < uStack_98) {
      pvVar4 = (void *)CONCAT71(uStack_af,local_b0);
      pvVar13 = pvVar4;
      if ((0xfff < uStack_98 + 1) &&
         (pvVar13 = *(void **)((longlong)pvVar4 + -8),
         0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar13);
    }
    local_a0 = 0;
    uStack_98 = 0xf;
    local_b0 = 0;
    if (0xf < uStack_158) {
      pcVar18 = local_170;
      if ((0xfff < uStack_158 + 1) &&
         (pcVar18 = *(char **)(local_170 + -8), (char *)0x1f < local_170 + (-8 - (longlong)pcVar18))
         ) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pcVar18);
    }
    local_160 = 0;
    uStack_158 = 0xf;
    local_170 = (char *)((ulonglong)local_170 & 0xffffffffffffff00);
    if (0xf < local_d8) {
      pvVar13 = local_f0[0];
      if ((0xfff < local_d8 + 1) &&
         (pvVar13 = *(void **)((longlong)local_f0[0] + -8),
         0x1f < (ulonglong)((longlong)local_f0[0] + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar13);
    }
    if ((char)uVar10 != '\0') goto LAB_14044ce4f;
    plVar7 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar7 + 8);
    plVar11 = FUN_140482120((longlong *)local_f0,"Failed to decrypt profile key",pplVar16,ppcVar17);
    (*pcVar2)(plVar7,3,plVar11);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (0xf < uStack_118) {
      pvVar13 = local_130;
      if ((0xfff < uStack_118 + 1) &&
         (pvVar13 = *(void **)((longlong)local_130 + -8),
         0x1f < (ulonglong)((longlong)local_130 + (-8 - (longlong)pvVar13)))) goto LAB_14044d0f7;
      thunk_FUN_140e3676c(pvVar13);
    }
    local_120 = 0;
    uStack_118 = 0xf;
    local_130 = (void *)((ulonglong)local_130 & 0xffffffffffffff00);
    FUN_1403e9060(&local_1b0,&local_1b0,*(longlong **)((longlong)local_1b0 + 8));
    thunk_FUN_140e3676c(local_1b0);
    if (0xf < uStack_178) {
      pvVar13 = local_190;
      if ((0xfff < uStack_178 + 1) &&
         (pvVar13 = *(void **)((longlong)local_190 + -8),
         0x1f < (ulonglong)((longlong)local_190 + (-8 - (longlong)pvVar13)))) goto LAB_14044d167;
      thunk_FUN_140e3676c(pvVar13);
    }
    local_190 = (void *)((ulonglong)local_190 & 0xffffffffffffff00);
    if (local_138 < 0x10) {
      return param_2;
    }
    ppppuVar12 = (undefined8 ****)local_150[0];
    local_180 = 0;
    uStack_178 = 0xf;
    if (local_138 + 1 < 0x1000) goto LAB_14044cab1;
    ppppuVar12 = (undefined8 ****)local_150[0][-1];
    lVar8 = (longlong)local_150[0] - (longlong)ppppuVar12;
  }
  local_180 = 0;
  uStack_178 = 0xf;
  if (0x1f < lVar8 - 8U) {
    uStack_178 = 0xf;
    local_180 = 0;
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14044cab1:
  thunk_FUN_140e3676c(ppppuVar12);
  return param_2;
}

/* [VA: 0x14044d250 | MOBILeditForensic.exe.c:711389] */
ulonglong FUN_14044d250(undefined8 *param_1,void *param_2)

{
  int iVar1;
  undefined8 *puVar2;
  undefined4 extraout_var;
  size_t _Size;
  
  puVar2 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar2 = (undefined8 *)*param_1;
  }
  _Size = 0xffffffffffffffff;
  do {
    _Size = _Size + 1;
  } while (*(char *)((longlong)param_2 + _Size) != '\0');
  if ((ulonglong)param_1[2] < _Size) {
    return (ulonglong)puVar2 & 0xffffffffffffff00;
  }
  iVar1 = memcmp((void *)((param_1[2] - _Size) + (longlong)puVar2),param_2,_Size);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar1) >> 8),iVar1 == 0);
}

/* [VA: 0x14044d2a0 | MOBILeditForensic.exe.c:711414] */
ulonglong FUN_14044d2a0(longlong *param_1,void *param_2)

{
  ulonglong uVar1;
  int iVar2;
  undefined4 extraout_var;
  size_t _Size;
  
  _Size = 0xffffffffffffffff;
  do {
    _Size = _Size + 1;
  } while (*(char *)((longlong)param_2 + _Size) != '\0');
  uVar1 = param_1[1];
  if (uVar1 < _Size) {
    return uVar1 & 0xffffffffffffff00;
  }
  iVar2 = memcmp((void *)((*param_1 - _Size) + uVar1),param_2,_Size);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar2) >> 8),iVar2 == 0);
}

/* [VA: 0x14044d2f0 | MOBILeditForensic.exe.c:711436] */
ulonglong FUN_14044d2f0(longlong *param_1,undefined8 *param_2)

{
  ulonglong _Size;
  int iVar1;
  undefined4 extraout_var;
  
  _Size = param_2[1];
  if ((ulonglong)param_1[1] < _Size) {
    return (ulonglong)param_1 & 0xffffffffffffff00;
  }
  iVar1 = memcmp((void *)((param_1[1] - _Size) + *param_1),(void *)*param_2,_Size);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar1) >> 8),iVar1 == 0);
}

/* [VA: 0x14044d330 | MOBILeditForensic.exe.c:711453] */
ulonglong FUN_14044d330(undefined8 *param_1,char *param_2,ulonglong param_3)

{
  ulonglong *puVar1;
  char cVar2;
  int iVar3;
  void *_Buf1;
  ulonglong uVar4;
  ulonglong _Size;
  
  _Size = 0xffffffffffffffff;
  do {
    _Size = _Size + 1;
  } while (param_2[_Size] != '\0');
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

/* [VA: 0x14044d430 | MOBILeditForensic.exe.c:711494] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_14044d430(undefined8 *param_1,longlong *param_2,undefined8 param_3,uint *param_4)

{
  undefined1 *puVar1;
  char cVar2;
  code *pcVar3;
  void *pvVar4;
  longlong lVar5;
  undefined8 uVar6;
  longlong *plVar7;
  longlong lVar8;
  int *piVar9;
  ulonglong uVar10;
  undefined1 *puVar11;
  void *pvVar12;
  longlong *plVar13;
  undefined8 *puVar14;
  longlong **pplVar15;
  void *pvVar16;
  uint uVar17;
  size_t sVar18;
  undefined1 auStack_1e8 [32];
  uint local_1c8;
  undefined8 local_1c0;
  undefined8 uStack_1b8;
  longlong local_1b0 [7];
  longlong *local_178;
  undefined8 local_170;
  longlong **local_168;
  longlong **pplStack_160;
  undefined8 local_158;
  ulonglong uStack_150;
  void *local_148;
  longlong **pplStack_140;
  undefined8 local_138;
  ulonglong uStack_130;
  undefined1 local_128;
  undefined7 uStack_127;
  ulonglong local_118;
  ulonglong local_110;
  uint local_108 [2];
  undefined8 local_100;
  void *local_f8;
  undefined8 uStack_f0;
  ulonglong local_e8;
  ulonglong uStack_e0;
  longlong *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8 [4];
  longlong *local_a8;
  undefined8 uStack_a0;
  void *local_98;
  longlong **pplStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  uint local_78 [2];
  undefined8 local_70;
  undefined1 local_68;
  undefined7 uStack_67;
  undefined8 local_58;
  ulonglong uStack_50;
  ulonglong local_48;
  size_t sVar19;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_1e8;
  pvVar12 = (void *)0x0;
  local_1c8 = 0;
  if (param_1[1] != 0) {
    LOCK();
    piVar9 = (int *)(param_1[1] + 8);
    *piVar9 = *piVar9 + 1;
    UNLOCK();
  }
  local_1c0 = *param_1;
  uStack_1b8 = param_1[1];
  local_178 = param_2;
  FUN_140435b60(local_1b0,&local_1c0);
  local_168 = (longlong **)0x0;
  pplStack_160 = (longlong **)0x0;
  local_158 = 0;
  uStack_150 = 0;
  sVar19 = 0xffffffffffffffff;
  do {
    sVar18 = sVar19 + 1;
    lVar8 = sVar19 + 1;
    sVar19 = sVar18;
  } while ("/data/misc/keystore/"[lVar8] != '\0');
  FUN_1400ff800(&local_168,"/data/misc/keystore/",sVar18);
  uVar6 = FUN_140443680(local_1b0,(longlong *)&local_168,sVar18,(longlong *)param_4);
  if (0xf < uStack_150) {
    pplVar15 = local_168;
    if ((0xfff < uStack_150 + 1) &&
       (pplVar15 = (longlong **)local_168[-1],
       0x1f < (ulonglong)((longlong)local_168 + (-8 - (longlong)pplVar15)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pplVar15);
  }
  if ((char)uVar6 == '\0') {
    plVar13 = (longlong *)*param_1;
    pcVar3 = *(code **)(*plVar13 + 8);
    plVar7 = FUN_140482120((longlong *)&local_168,"Failed initialing keystore",sVar18,param_4);
    (*pcVar3)(plVar13,3,plVar7);
    *param_2 = 0;
    param_2[1] = 0;
    lVar8 = FUN_140e361a4(0x58);
    *(longlong *)lVar8 = lVar8;
    *(longlong *)(lVar8 + 8) = lVar8;
    *(longlong *)(lVar8 + 0x10) = lVar8;
    *(undefined2 *)(lVar8 + 0x18) = 0x101;
    *param_2 = lVar8;
    param_2[2] = 0;
    param_2[3] = 0;
    param_2[4] = 0;
    param_2[5] = 0xf;
    *(undefined1 *)(param_2 + 2) = 0;
    goto LAB_14044dacd;
  }
  local_178 = (longlong *)0x4000000000000000;
  pplStack_140 = &local_178;
  local_148 = (void *)0x1;
  local_168 = (longlong **)0x141cf1480;
  pplStack_160 = (longlong **)&DAT_00000017;
  local_170 = param_3;
  FUN_140433830((undefined8 *)&local_128,(longlong *)&local_168,(ulonglong *)&local_148);
  local_1c8 = 0x20;
  local_78[0] = 0;
  local_70 = 1000;
  FUN_140293c50((undefined8 *)&local_68,(undefined8 *)&local_128);
  piVar9 = FUN_1404432e0(local_1b0,local_78,0,param_4);
  if (0xf < uStack_50) {
    pvVar4 = (void *)CONCAT71(uStack_67,local_68);
    pvVar16 = pvVar4;
    if ((0xfff < uStack_50 + 1) &&
       (pvVar16 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar16)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar16);
  }
  local_58 = 0;
  uStack_50 = 0xf;
  local_68 = 0;
  if (piVar9 == (int *)0x0) {
    local_108[0] = 2;
    local_100 = 0x67;
    local_f8 = (void *)0x0;
    uStack_f0 = 0;
    local_e8 = 0;
    uStack_e0 = 0;
    puVar14 = (undefined8 *)&local_128;
    if (0xf < local_110) {
      puVar14 = (undefined8 *)CONCAT71(uStack_127,local_128);
    }
    if (0x7fffffffffffffff < local_118) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    if (local_118 < 0x10) {
      local_e8 = local_118;
      uStack_e0 = 0xf;
      local_f8 = (void *)*puVar14;
      uStack_f0 = puVar14[1];
    }
    else {
      uVar10 = local_118 | 0xf;
      if (uVar10 < 0x8000000000000000) {
        if (uVar10 < 0x16) {
          uVar10 = 0x16;
        }
        puVar1 = (undefined1 *)(uVar10 + 1);
        if (puVar1 != (undefined1 *)0x0) {
          if ((undefined1 *)0xfff < puVar1) {
            puVar11 = (undefined1 *)(uVar10 + 0x28);
            if (puVar11 <= puVar1) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_14044d713;
          }
          pvVar12 = (void *)FUN_140e361a4((size_t)puVar1);
        }
      }
      else {
        puVar11 = &DAT_8000000000000027;
        uVar10 = 0x7fffffffffffffff;
LAB_14044d713:
        lVar8 = FUN_140e361a4((size_t)puVar11);
        if (lVar8 == 0) goto LAB_14044d7d1;
        pvVar12 = (void *)(lVar8 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)pvVar12 - 8) = lVar8;
      }
      local_e8 = local_118;
      local_f8 = pvVar12;
      uStack_e0 = uVar10;
      memcpy(pvVar12,puVar14,local_118 + 1);
    }
    piVar9 = FUN_1404432e0(local_1b0,local_108,0,param_4);
    if (0xf < uStack_e0) {
      pvVar12 = local_f8;
      if ((0xfff < uStack_e0 + 1) &&
         (pvVar12 = *(void **)((longlong)local_f8 + -8),
         0x1f < (ulonglong)((longlong)local_f8 + (-8 - (longlong)pvVar12)))) {
LAB_14044d7d1:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar12);
    }
    local_e8 = 0;
    uStack_e0 = 0xf;
    local_f8 = (void *)((ulonglong)local_f8 & 0xffffffffffffff00);
    if (piVar9 != (int *)0x0) goto LAB_14044d8a9;
    pplStack_140 = (longlong **)0x0;
    local_138 = 0;
    uStack_130 = 0xf;
    local_148 = (void *)0x0;
    local_1c8 = 0x22;
    local_178 = (longlong *)0x0;
    local_170 = 0;
    local_178 = (longlong *)FUN_140e361a4(0x58);
    *local_178 = (longlong)local_178;
    local_178[1] = (longlong)local_178;
    local_178[2] = (longlong)local_178;
    *(undefined2 *)(local_178 + 3) = 0x101;
    local_1c8 = 0x26;
    local_a8 = (longlong *)0x0;
    uStack_a0 = 0;
    plVar13 = (longlong *)FUN_140e361a4(0x58);
    uVar6 = uStack_a0;
    *plVar13 = (longlong)plVar13;
    plVar13[1] = (longlong)plVar13;
    plVar13[2] = (longlong)plVar13;
    *(undefined2 *)(plVar13 + 3) = 0x101;
    local_a8 = local_178;
    uStack_a0 = local_170;
    local_170 = uVar6;
    local_98 = local_148;
    pplStack_90 = pplStack_140;
    local_88 = 0;
    uStack_80 = 0xf;
    local_138 = 0;
    uStack_130 = 0xf;
    local_148 = (void *)((ulonglong)local_148 & 0xffffffffffffff00);
    pplVar15 = &local_a8;
    uVar17 = 0x6e;
    local_178 = plVar13;
  }
  else {
LAB_14044d8a9:
    local_d8 = (longlong *)0x0;
    uStack_d0 = 0;
    local_168 = &local_d8;
    pplStack_160 = &local_d8;
    local_d8 = (longlong *)FUN_140e361a4(0x58);
    *local_d8 = (longlong)local_d8;
    local_d8[1] = (longlong)local_d8;
    local_d8[2] = (longlong)local_d8;
    *(undefined2 *)(local_d8 + 3) = 0x101;
    puVar14 = FUN_140420760(&local_d8,*(undefined8 **)(*(longlong *)(piVar9 + 0xc) + 8),local_d8,
                            param_4);
    local_d8[1] = (longlong)puVar14;
    uStack_d0 = *(undefined8 *)(piVar9 + 0xe);
    plVar13 = (longlong *)local_d8[1];
    if (*(char *)((longlong)plVar13 + 0x19) == '\0') {
      cVar2 = *(char *)(*plVar13 + 0x19);
      plVar7 = (longlong *)*plVar13;
      while (cVar2 == '\0') {
        cVar2 = *(char *)(*plVar7 + 0x19);
        plVar13 = plVar7;
        plVar7 = (longlong *)*plVar7;
      }
      *local_d8 = (longlong)plVar13;
      lVar8 = *(longlong *)(local_d8[1] + 0x10);
      cVar2 = *(char *)(lVar8 + 0x19);
      lVar5 = local_d8[1];
      while (cVar2 == '\0') {
        cVar2 = *(char *)(*(longlong *)(lVar8 + 0x10) + 0x19);
        lVar5 = lVar8;
        lVar8 = *(longlong *)(lVar8 + 0x10);
      }
      local_d8[2] = lVar5;
    }
    else {
      *local_d8 = (longlong)local_d8;
      local_d8[2] = (longlong)local_d8;
    }
    FUN_140293c50(local_c8,(undefined8 *)(piVar9 + 2));
    pplVar15 = &local_d8;
    uVar17 = 0xb0;
  }
  *param_2 = 0;
  param_2[1] = 0;
  local_1c8 = uVar17;
  plVar13 = (longlong *)FUN_140e361a4(0x58);
  *plVar13 = (longlong)plVar13;
  plVar13[1] = (longlong)plVar13;
  plVar13[2] = (longlong)plVar13;
  *(undefined2 *)(plVar13 + 3) = 0x101;
  *param_2 = (longlong)*pplVar15;
  *pplVar15 = plVar13;
  plVar13 = (longlong *)param_2[1];
  param_2[1] = (longlong)pplVar15[1];
  pplVar15[1] = plVar13;
  plVar13 = pplVar15[3];
  param_2[2] = (longlong)pplVar15[2];
  param_2[3] = (longlong)plVar13;
  plVar13 = pplVar15[5];
  param_2[4] = (longlong)pplVar15[4];
  param_2[5] = (longlong)plVar13;
  pplVar15[4] = (longlong *)0x0;
  pplVar15[5] = (longlong *)0xf;
  *(undefined1 *)(pplVar15 + 2) = 0;
  if ((uVar17 & 0x10) != 0) {
    uVar17 = uVar17 & 0xffffffef;
    FUN_14044ba70((longlong *)&local_d8);
  }
  if ((uVar17 & 8) != 0) {
    uVar17 = uVar17 & 0xfffffff7;
    FUN_14044ba70((longlong *)&local_a8);
  }
  if ((uVar17 & 4) != 0) {
    uVar17 = uVar17 & 0xfffffffb;
    FUN_1403e9060(&local_178,&local_178,(longlong *)local_178[1]);
    thunk_FUN_140e3676c(local_178);
  }
  if (((uVar17 & 2) != 0) && (0xf < uStack_130)) {
    pvVar12 = local_148;
    if ((0xfff < uStack_130 + 1) &&
       (pvVar12 = *(void **)((longlong)local_148 + -8),
       0x1f < (ulonglong)((longlong)local_148 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  if (0xf < local_110) {
    pvVar16 = (void *)CONCAT71(uStack_127,local_128);
    pvVar12 = pvVar16;
    if ((0xfff < local_110 + 1) &&
       (pvVar12 = *(void **)((longlong)pvVar16 + -8),
       0x1f < (ulonglong)((longlong)pvVar16 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  local_118 = 0;
  local_110 = 0xf;
  local_128 = 0;
LAB_14044dacd:
  FUN_140436f70((longlong)local_1b0);
  return param_2;
}

/* [VA: 0x14044db20 | MOBILeditForensic.exe.c:711855] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 FUN_14044db20(undefined8 *param_1,uint param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  code *pcVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 uVar6;
  undefined8 *puVar7;
  void *pvVar8;
  char cVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  char *pcVar12;
  undefined1 auStack_128 [40];
  undefined8 local_100;
  undefined ***local_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0 [3];
  undefined **local_c8;
  undefined8 *local_c0;
  undefined8 *puStack_b8;
  undefined ***local_90;
  void *local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  ulonglong uStack_70;
  char *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  void *local_48 [3];
  ulonglong local_30;
  undefined8 *local_28;
  undefined8 *puStack_20;
  char local_14 [4];
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_128;
  uVar10 = 0;
  local_68 = (char *)0x0;
  uStack_60 = 0;
  local_58 = 0;
  uStack_50 = 0;
  local_68 = (char *)FUN_140e361a4(0x20);
  local_58 = 0x1c;
  uStack_50 = 0x1f;
  builtin_strncpy(local_68,"/data/system/locksettings.db",0x1d);
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_f0 = *param_1;
  uStack_e8 = param_1[1];
  FUN_140484800(local_e0,&local_f0,&local_68);
  if (0xf < uStack_50) {
    pcVar12 = local_68;
    if ((0xfff < uStack_50 + 1) &&
       (pcVar12 = *(char **)(local_68 + -8), (char *)0x1f < local_68 + (-8 - (longlong)pcVar12))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pcVar12);
  }
  local_58 = 0;
  uStack_50 = 0xf;
  local_68 = (char *)((ulonglong)local_68 & 0xffffffffffffff00);
  lVar4 = FUN_140484c70((longlong)local_e0);
  if ((char)lVar4 == '\0') {
    plVar2 = (longlong *)*param_1;
    pcVar3 = *(code **)(*plVar2 + 8);
    plVar5 = FUN_140482120((longlong *)local_48,"Failed to open %s","/data/system/locksettings.db",
                           param_4);
    (*pcVar3)(plVar2,3,plVar5);
    uVar11 = uVar10;
  }
  else {
    local_100 = 0;
    local_f8 = &local_c8;
    local_c0 = &local_100;
    local_c8 = std::_Func_impl_no_alloc<>::vftable;
    local_90 = &local_c8;
    pcVar12 = local_14 + 1;
    do {
      pcVar12 = pcVar12 + -1;
      cVar9 = (char)((ulonglong)param_2 / 10);
      *pcVar12 = (char)param_2 + cVar9 * -10 + '0';
      param_2 = (uint)((ulonglong)param_2 / 10);
    } while (param_2 != 0);
    puStack_b8 = param_1;
    local_28 = local_c0;
    puStack_20 = param_1;
    FUN_14041c8a0(local_48,pcVar12,local_14 + 1);
    pcVar12 = (char *)FUN_140443a30(local_48,0,
                                    "SELECT value FROM locksettings WHERE name=\'sp-handle\' and user="
                                    ,0x3f);
    local_88 = *(void **)pcVar12;
    uStack_80 = *(undefined8 *)(pcVar12 + 8);
    local_78 = *(undefined8 *)(pcVar12 + 0x10);
    uStack_70 = *(ulonglong *)(pcVar12 + 0x18);
    pcVar12[0x10] = '\0';
    pcVar12[0x11] = '\0';
    pcVar12[0x12] = '\0';
    pcVar12[0x13] = '\0';
    pcVar12[0x14] = '\0';
    pcVar12[0x15] = '\0';
    pcVar12[0x16] = '\0';
    pcVar12[0x17] = '\0';
    pcVar12[0x18] = '\x0f';
    pcVar12[0x19] = '\0';
    pcVar12[0x1a] = '\0';
    pcVar12[0x1b] = '\0';
    pcVar12[0x1c] = '\0';
    pcVar12[0x1d] = '\0';
    pcVar12[0x1e] = '\0';
    pcVar12[0x1f] = '\0';
    *pcVar12 = cVar9;
    uVar6 = FUN_140484540((longlong)local_e0,&local_88,(longlong *)&local_c8,0);
    if (0xf < uStack_70) {
      pvVar8 = local_88;
      if ((0xfff < uStack_70 + 1) &&
         (pvVar8 = *(void **)((longlong)local_88 + -8),
         0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_78 = 0;
    uStack_70 = 0xf;
    local_88 = (void *)((ulonglong)local_88 & 0xffffffffffffff00);
    if (0xf < local_30) {
      pvVar8 = local_48[0];
      if ((0xfff < local_30 + 1) &&
         (pvVar8 = *(void **)((longlong)local_48[0] + -8),
         0x1f < (ulonglong)((longlong)local_48[0] + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    uVar11 = local_100;
    if ((char)uVar6 == '\0') {
      plVar2 = (longlong *)*param_1;
      pcVar3 = *(code **)(*plVar2 + 8);
      puVar7 = FUN_140484c90((longlong)local_e0,local_48);
      if (0xf < (ulonglong)puVar7[3]) {
        puVar7 = (undefined8 *)*puVar7;
      }
      plVar5 = FUN_140482120((longlong *)&local_88,"Failed to get sp-handle from %s: %s",
                             "/data/system/locksettings.db",puVar7);
      (*pcVar3)(plVar2,3,plVar5);
      uVar11 = uVar10;
      if (0xf < local_30) {
        pvVar8 = local_48[0];
        if ((0xfff < local_30 + 1) &&
           (pvVar8 = *(void **)((longlong)local_48[0] + -8),
           0x1f < (ulonglong)((longlong)local_48[0] + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar8);
      }
    }
  }
  FUN_140483e80((longlong)local_e0);
  return uVar11;
}

/* [VA: 0x14044deb0 | MOBILeditForensic.exe.c:712032] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_14044deb0(undefined8 param_1,longlong *param_2,undefined8 *param_3)

{
  size_t *psVar1;
  void *pvVar2;
  ulonglong *puVar3;
  void *pvVar4;
  size_t sVar5;
  undefined1 auStack_c8 [40];
  longlong *local_a0;
  void *local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  ulonglong uStack_80;
  void *local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  ulonglong uStack_60;
  undefined1 local_58;
  undefined7 uStack_57;
  undefined8 local_48;
  ulonglong uStack_40;
  undefined1 local_38;
  undefined7 uStack_37;
  undefined8 local_28;
  ulonglong uStack_20;
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_c8;
  psVar1 = param_3 + 2;
  if (0xf < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  local_78 = (void *)0x0;
  uStack_70 = 0;
  local_68 = 0;
  uStack_60 = 0;
  local_a0 = param_2;
  FUN_1400ff800(&local_78,param_3,*psVar1);
  puVar3 = FUN_1404873b0((ulonglong *)&local_38,&local_78);
  puVar3 = FUN_1404873b0((ulonglong *)&local_58,puVar3);
  local_98 = (void *)0x0;
  uStack_90 = 0;
  local_88 = 0;
  uStack_80 = 0;
  sVar5 = 8;
  if (puVar3[2] < 8) {
    sVar5 = puVar3[2];
  }
  if (0xf < puVar3[3]) {
    puVar3 = (ulonglong *)*puVar3;
  }
  FUN_1400ff800(&local_98,puVar3,sVar5);
  FUN_1404814b0(param_2,(byte *)&local_98,'\x01');
  if (0xf < uStack_80) {
    pvVar4 = local_98;
    if ((0xfff < uStack_80 + 1) &&
       (pvVar4 = *(void **)((longlong)local_98 + -8),
       0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  local_88 = 0;
  uStack_80 = 0xf;
  local_98 = (void *)((ulonglong)local_98 & 0xffffffffffffff00);
  if (0xf < uStack_40) {
    pvVar2 = (void *)CONCAT71(uStack_57,local_58);
    pvVar4 = pvVar2;
    if ((0xfff < uStack_40 + 1) &&
       (pvVar4 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  local_48 = 0;
  uStack_40 = 0xf;
  local_58 = 0;
  if (0xf < uStack_20) {
    pvVar2 = (void *)CONCAT71(uStack_37,local_38);
    pvVar4 = pvVar2;
    if ((0xfff < uStack_20 + 1) &&
       (pvVar4 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  local_28 = 0;
  uStack_20 = 0xf;
  local_38 = 0;
  if (0xf < uStack_60) {
    pvVar4 = local_78;
    if ((0xfff < uStack_60 + 1) &&
       (pvVar4 = *(void **)((longlong)local_78 + -8),
       0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  return param_2;
}

/* [VA: 0x14044e0b0 | MOBILeditForensic.exe.c:712144] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *
FUN_14044e0b0(undefined8 *param_1,undefined8 *param_2,undefined8 *******param_3,longlong *param_4,
             undefined8 *param_5,undefined8 *param_6)

{
  bool bVar1;
  undefined8 *puVar2;
  int iVar3;
  undefined4 uVar4;
  ulonglong *******pppppppuVar5;
  ulonglong uVar6;
  longlong *plVar7;
  undefined8 ************ppppppppppppuVar8;
  longlong *plVar9;
  void *pvVar10;
  char *pcVar11;
  size_t sVar12;
  ulonglong ******ppppppuVar14;
  ulonglong ******ppppppuVar15;
  code *pcVar16;
  undefined8 *******pppppppuVar17;
  longlong lVar18;
  ulonglong ******ppppppuVar19;
  undefined1 auStackY_1f8 [32];
  byte local_1b8 [4];
  uint local_1b4 [3];
  ulonglong local_1a8;
  undefined8 *local_1a0;
  undefined8 *local_190;
  longlong local_188 [5];
  undefined8 *local_160;
  undefined8 ***********local_158;
  undefined8 uStack_150;
  ulonglong *****local_148;
  ulonglong uStack_140;
  char *local_138;
  longlong lStack_130;
  undefined8 local_128;
  ulonglong uStack_120;
  void *local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  ulonglong uStack_100;
  ulonglong ******local_f8;
  ulonglong *****pppppuStack_f0;
  ulonglong *****local_e8;
  ulonglong *****pppppuStack_e0;
  void *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  ulonglong uStack_c0;
  char local_b8 [8];
  undefined1 local_b0;
  undefined7 uStack_af;
  undefined8 uStack_a8;
  ulonglong *****local_a0;
  ulonglong uStack_98;
  undefined8 ******local_90 [3];
  ulonglong local_78;
  ulonglong local_68;
  size_t sVar13;
  
  local_68 = DAT_143526600 ^ (ulonglong)auStackY_1f8;
  local_160 = param_5;
  local_190 = param_6;
  ppppppuVar19 = (ulonglong ******)0x0;
  uStack_150 = 0;
  local_148 = (ulonglong *****)0x0;
  local_1a8 = 0xf;
  uStack_140 = 0xf;
  local_158 = (undefined8 ************)0x0;
  pppppuStack_f0 = (ulonglong *****)0x0;
  local_e8 = (ulonglong *****)0x0;
  pppppuStack_e0 = (ulonglong *****)0xf;
  local_f8 = (ulonglong ******)0x0;
  lVar18 = param_4[2];
  uVar6 = param_4[3];
  plVar7 = param_4;
  if (0xf < uVar6) {
    plVar7 = (longlong *)*param_4;
  }
  plVar9 = param_4;
  local_1a0 = param_1;
  ppppppuVar15 = ppppppuVar19;
  if (lVar18 == 10) {
    iVar3 = memcmp(plVar7,"nopassword",10);
    if (iVar3 == 0) {
      local_148 = (ulonglong *****)0x0;
      local_158 = (undefined8 ***********)((ulonglong)local_158 & 0xffffffffffffff00);
      uVar6 = local_1a8;
      goto LAB_14044e198;
    }
    uVar6 = param_4[3];
  }
  plVar7 = param_4;
  if (0xf < uVar6) {
    plVar7 = (longlong *)*param_4;
  }
  if ((lVar18 == 4) && (iVar3 = memcmp(plVar7,&DAT_141918f80,4), iVar3 == 0)) {
    uVar6 = local_1a8;
    if (&local_158 != (undefined8 ************)param_3) {
      pppppppuVar17 = param_3 + 2;
      if (&DAT_0000000f < param_3[3]) {
        param_3 = (undefined8 *******)*param_3;
      }
      FUN_140295800((longlong *)&local_158,param_3,(size_t)*pppppppuVar17);
      ppppppuVar15 = (ulonglong ******)local_148;
      uVar6 = uStack_140;
    }
LAB_14044e198:
    puVar2 = local_190;
    ppppppuVar14 = (ulonglong ******)0xf;
    if (local_190[2] != 0) {
      local_d8 = (void *)0x0;
      uStack_d0 = 0;
      local_c8 = 0;
      uStack_c0 = 0;
      sVar13 = 0xffffffffffffffff;
      do {
        sVar12 = sVar13 + 1;
        lVar18 = sVar13 + 1;
        sVar13 = sVar12;
      } while ("Android secdiscardable SHA512"[lVar18] != '\0');
      FUN_1400ff800(&local_d8,"Android secdiscardable SHA512",sVar12);
      pppppppuVar5 = (ulonglong *******)
                     FUN_14044ede0(local_1a0,(ulonglong *)&local_118,&local_d8,puVar2);
      if (&local_f8 != pppppppuVar5) {
        local_f8 = *pppppppuVar5;
        pppppuStack_f0 = (ulonglong *****)pppppppuVar5[1];
        ppppppuVar19 = pppppppuVar5[2];
        ppppppuVar14 = pppppppuVar5[3];
        pppppppuVar5[2] = (ulonglong ******)0x0;
        pppppppuVar5[3] = (ulonglong ******)0xf;
        *(undefined1 *)pppppppuVar5 = 0;
        local_e8 = (ulonglong *****)ppppppuVar19;
        pppppuStack_e0 = (ulonglong *****)ppppppuVar14;
      }
      if (0xf < uStack_100) {
        pvVar10 = local_118;
        if ((0xfff < uStack_100 + 1) &&
           (pvVar10 = *(void **)((longlong)local_118 + -8),
           0x1f < (ulonglong)((longlong)local_118 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      local_108 = 0;
      uStack_100 = 0xf;
      local_118 = (void *)((ulonglong)local_118 & 0xffffffffffffff00);
      if (0xf < uStack_c0) {
        pvVar10 = local_d8;
        if ((0xfff < uStack_c0 + 1) &&
           (pvVar10 = *(void **)((longlong)local_d8 + -8),
           0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
    }
    if ((ulonglong ******)(0x7fffffffffffffffU - (longlong)ppppppuVar19) < ppppppuVar15) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    pppppppuVar5 = &local_f8;
    if ((ulonglong ******)0xf < ppppppuVar14) {
      pppppppuVar5 = (ulonglong *******)local_f8;
    }
    ppppppppppppuVar8 = &local_158;
    if (0xf < uVar6) {
      ppppppppppppuVar8 = (undefined8 ************)local_158;
    }
    FUN_140434dc0(param_2,(ulonglong)local_1b8[0],&local_f8,pppppppuVar5,(size_t)ppppppuVar19,
                  ppppppppppppuVar8,(size_t)ppppppuVar15);
    if ((ulonglong ******)0xf < pppppuStack_e0) {
      pppppppuVar5 = (ulonglong *******)local_f8;
      if ((0xfff < (longlong)pppppuStack_e0 + 1U) &&
         (pppppppuVar5 = (ulonglong *******)local_f8[-1],
         0x1f < (ulonglong)((longlong)local_f8 + (-8 - (longlong)pppppppuVar5)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar5);
    }
    if (0xf < uStack_140) {
      ppppppppppppuVar8 = (undefined8 ************)local_158;
      if ((0xfff < uStack_140 + 1) &&
         (ppppppppppppuVar8 = (undefined8 ************)local_158[-1],
         0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)ppppppppppppuVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppppppppppuVar8);
    }
    return param_2;
  }
  lStack_130 = 0;
  local_128 = 7;
  uStack_120 = 0xf;
  local_138 = (char *)0x20747079726373;
  uVar4 = FUN_140482040(param_4,&local_138);
  if (0xf < uStack_120) {
    pcVar11 = local_138;
    if ((0xfff < uStack_120 + 1) &&
       (pcVar11 = *(char **)(local_138 + -8), (char *)0x1f < local_138 + (-8 - (longlong)pcVar11)))
    {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pcVar11);
  }
  if ((char)uVar4 == '\0') {
    plVar7 = (longlong *)*local_1a0;
    pcVar16 = *(code **)(*plVar7 + 8);
    if (0xf < (ulonglong)param_4[3]) {
      param_4 = (longlong *)*param_4;
    }
    pcVar11 = "Unknown stretching type: %s";
  }
  else {
    local_1b4[0] = 0;
    local_1a8 = local_1a8 & 0xffffffff00000000;
    local_1b4[1] = 0;
    local_d8 = (void *)0x0;
    uStack_d0 = 0;
    local_c8 = 0;
    uStack_c0 = 0;
    if ((ulonglong)param_4[2] < 7) {
                    // WARNING: Subroutine does not return
      FUN_140313790();
    }
    sVar12 = param_4[2] - 7;
    sVar13 = 0xffffffffffffffff;
    if (sVar12 != 0xffffffffffffffff) {
      sVar13 = sVar12;
    }
    plVar7 = param_4;
    if (0xf < (ulonglong)param_4[3]) {
      plVar7 = (longlong *)*param_4;
    }
    FUN_1400ff800(&local_d8,(void *)((longlong)plVar7 + 7),sVar13);
    uStack_110 = 0;
    local_108 = 1;
    uStack_100 = 0xf;
    local_118 = (void *)0x3a;
    plVar7 = FUN_140293c50(local_188,&local_d8);
    FUN_140482230((longlong *)&local_138,plVar7,(char *)&local_118);
    if (0xf < uStack_100) {
      pvVar10 = local_118;
      if ((0xfff < uStack_100 + 1) &&
         (pvVar10 = *(void **)((longlong)local_118 + -8),
         0x1f < (ulonglong)((longlong)local_118 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    local_108 = 0;
    uStack_100 = 0xf;
    local_118 = (void *)((ulonglong)local_118 & 0xffffffffffffff00);
    if ((lStack_130 - (longlong)local_138 & 0xffffffffffffffe0U) == 0x60) {
      uVar4 = FUN_14044bd40(local_1b8,local_138,(long *)local_1b4);
      if ((((char)uVar4 == '\0') ||
          (uVar4 = FUN_14044bd40(local_1b8,local_138 + 0x20,(long *)&local_1a8), (char)uVar4 == '\0'
          )) || (uVar4 = FUN_14044bd40(local_1b8,local_138 + 0x40,(long *)(local_1b4 + 1)),
                (char)uVar4 == '\0')) {
        bVar1 = true;
      }
      else {
        bVar1 = false;
      }
      ppppppuVar15 = (ulonglong ******)(ulonglong)local_1b4[0];
    }
    else {
      bVar1 = true;
    }
    FUN_14030e8b0((longlong *)&local_138);
    if (0xf < uStack_c0) {
      pvVar10 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pvVar10 = *(void **)((longlong)local_d8 + -8),
         0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    if (!bVar1) {
      lVar18 = (longlong)(1 << ((byte)ppppppuVar15 & 0x1f));
      FUN_140486e10(local_b8,param_3,local_160,lVar18,1 << ((byte)local_1a8 & 0x1f),
                    1 << ((byte)local_1b4[1] & 0x1f),0x40);
      uVar6 = uStack_98;
      ppppppuVar15 = (ulonglong ******)local_a0;
      puVar2 = local_1a0;
      if (local_b8[0] == '\0') {
        plVar7 = (longlong *)*local_1a0;
        pcVar16 = *(code **)(*plVar7 + 8);
        pppppppuVar17 = local_90;
        if (0xf < local_78) {
          pppppppuVar17 = (undefined8 *******)local_90[0];
        }
        plVar9 = FUN_140482120(local_188,"%s",pppppppuVar17,lVar18);
        (*pcVar16)(plVar7,3,plVar9);
        plVar7 = (longlong *)*puVar2;
        pcVar16 = *(code **)(*plVar7 + 8);
        if (0xf < (ulonglong)param_4[3]) {
          param_4 = (longlong *)*param_4;
        }
        plVar9 = FUN_140482120(local_188,"scrypt failed with params: %s",param_4,lVar18);
        (*pcVar16)(plVar7,3,plVar9);
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        FUN_14044baf0((longlong)local_b8);
        return param_2;
      }
      local_158 = (undefined8 ***********)CONCAT71(uStack_af,local_b0);
      uStack_150 = uStack_a8;
      local_148 = local_a0;
      uStack_140 = uStack_98;
      local_a0 = (ulonglong *****)0x0;
      uStack_98 = 0xf;
      local_b0 = 0;
      FUN_14044baf0((longlong)local_b8);
      goto LAB_14044e198;
    }
    plVar7 = (longlong *)*local_1a0;
    pcVar16 = *(code **)(*plVar7 + 8);
    if (0xf < (ulonglong)param_4[3]) {
      param_4 = (longlong *)*param_4;
    }
    pcVar11 = "Unable to parse scrypt params in stretching: %s";
  }
  plVar9 = FUN_140482120(local_188,pcVar11,param_4,plVar9);
  (*pcVar16)(plVar7,3,plVar9);
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  return param_2;
}

/* [VA: 0x14044e830 | MOBILeditForensic.exe.c:712494] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

longlong * FUN_14044e830(undefined8 *param_1,longlong *param_2)

{
  longlong *plVar1;
  code *pcVar2;
  long *plVar3;
  longlong lVar4;
  bool bVar5;
  char ****ppppcVar6;
  int iVar7;
  long lVar8;
  int *piVar9;
  char *pcVar10;
  ulonglong uVar11;
  char *pcVar12;
  char ****ppppcVar13;
  char *pcVar14;
  char *pcVar15;
  uint uVar16;
  ulonglong uVar17;
  char ****ppppcVar18;
  undefined1 auStack_d8 [32];
  uint local_b8;
  long local_b4;
  char *local_b0;
  char *local_a8;
  char *pcStack_a0;
  undefined8 local_98;
  char *local_90;
  longlong *local_88;
  char ***local_80;
  undefined8 uStack_78;
  longlong local_70;
  ulonglong local_68;
  char *local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  ulonglong uStack_48;
  ulonglong local_40;
  
  local_40 = DAT_143526600 ^ (ulonglong)auStack_d8;
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  uVar16 = 1;
  local_b8 = 1;
  local_a8 = (char *)0x0;
  pcStack_a0 = (char *)0x0;
  local_98 = 0;
  plVar1 = (longlong *)*param_1;
  pcVar2 = *(code **)(*plVar1 + 0x20);
  local_60 = (char *)0x0;
  uStack_58 = 0;
  local_50 = 0;
  uStack_48 = 0;
  local_88 = param_2;
  local_60 = (char *)FUN_140e361a4(0x20);
  local_50 = 0x12;
  uStack_48 = 0x1f;
  builtin_strncpy(local_60,"/data/system/users",0x13);
  (*pcVar2)(plVar1,&local_60,&local_a8);
  if (0xf < uStack_48) {
    pcVar12 = local_60;
    if ((0xfff < uStack_48 + 1) &&
       (pcVar12 = *(char **)(local_60 + -8), (char *)0x1f < local_60 + (-8 - (longlong)pcVar12))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pcVar12);
  }
  local_b0 = pcStack_a0;
  pcVar12 = local_a8;
  if (local_a8 != pcStack_a0) {
    do {
      pcVar10 = pcVar12;
      if (0xf < *(ulonglong *)(pcVar12 + 0x18)) {
        pcVar10 = *(char **)pcVar12;
      }
      uVar11 = *(ulonglong *)(pcVar12 + 0x10);
      ppppcVar13 = (char ****)local_80;
      uVar17 = local_68;
      if ((uVar11 < 4) || (*(int *)(pcVar10 + (uVar11 - 4)) != 0x6c6d782e)) {
LAB_14044ea5f:
        bVar5 = false;
      }
      else {
        pcVar10 = pcVar12;
        if (0xf < *(ulonglong *)(pcVar12 + 0x18)) {
          pcVar10 = *(char **)pcVar12;
        }
        for (piVar9 = memchr(pcVar10,0x2e,uVar11 - 3); piVar9 != (int *)0x0;
            piVar9 = memchr((void *)((longlong)piVar9 + 1),0x2e,
                            (size_t)(pcVar10 + ((uVar11 - 3) - ((longlong)piVar9 + 1))))) {
          if (*piVar9 == 0x6c6d782e) {
            uVar11 = (longlong)piVar9 - (longlong)pcVar10;
            goto LAB_14044e9cf;
          }
        }
        uVar11 = 0xffffffffffffffff;
LAB_14044e9cf:
        local_80 = (char ***)0x0;
        uStack_78 = 0;
        local_70 = 0;
        local_68 = 0;
        if (*(ulonglong *)(pcVar12 + 0x10) < uVar11) {
          uVar11 = *(size_t *)(pcVar12 + 0x10);
        }
        pcVar10 = pcVar12;
        if (0xf < *(ulonglong *)(pcVar12 + 0x18)) {
          pcVar10 = *(char **)pcVar12;
        }
        FUN_1400ff800(&local_80,pcVar10,uVar11);
        uVar17 = local_68;
        ppppcVar13 = (char ****)local_80;
        uVar16 = uVar16 | 6;
        ppppcVar18 = &local_80;
        if (0xf < local_68) {
          ppppcVar18 = (char ****)local_80;
        }
        ppppcVar18 = (char ****)((longlong)ppppcVar18 + local_70);
        local_b8 = uVar16;
        ppppcVar6 = &local_80;
        if (0xf < local_68) {
          ppppcVar6 = (char ****)local_80;
        }
        for (; ppppcVar6 != ppppcVar18; ppppcVar6 = (char ****)((longlong)ppppcVar6 + 1)) {
          iVar7 = isdigit((int)*(char *)ppppcVar6);
          if (iVar7 == 0) goto LAB_14044ea5f;
        }
        bVar5 = true;
      }
      if (((uVar16 & 2) != 0) && (uVar16 = uVar16 & 0xfffffffd, local_b8 = uVar16, 0xf < uVar17)) {
        ppppcVar18 = ppppcVar13;
        if ((0xfff < uVar17 + 1) &&
           (ppppcVar18 = (char ****)ppppcVar13[-1],
           (char *)0x1f < (char *)((longlong)ppppcVar13 + (-8 - (longlong)ppppcVar18)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppcVar18);
      }
      if (bVar5) {
        piVar9 = _errno();
        pcVar10 = pcVar12;
        if (0xf < *(ulonglong *)(pcVar12 + 0x18)) {
          pcVar10 = *(char **)pcVar12;
        }
        *piVar9 = 0;
        lVar8 = strtol(pcVar10,&local_90,10);
        if (pcVar10 == local_90) {
                    // WARNING: Subroutine does not return
          std::_Xinvalid_argument("invalid stoi argument");
        }
        if (*piVar9 == 0x22) {
                    // WARNING: Subroutine does not return
          std::_Xout_of_range("stoi argument out of range");
        }
        plVar3 = (long *)param_2[1];
        local_b4 = lVar8;
        if (plVar3 == (long *)param_2[2]) {
          FUN_1403cb540(param_2,plVar3,&local_b4);
        }
        else {
          *plVar3 = lVar8;
          param_2[1] = param_2[1] + 4;
        }
      }
      pcVar12 = pcVar12 + 0x20;
    } while (pcVar12 != local_b0);
  }
  pcVar10 = pcStack_a0;
  pcVar12 = local_a8;
  if (*param_2 == param_2[1]) {
    for (; pcVar12 != pcVar10; pcVar12 = pcVar12 + 0x20) {
      lVar4 = *(longlong *)(pcVar12 + 0x10);
      pcVar14 = pcVar12;
      pcVar15 = pcVar12;
      if (0xf < *(ulonglong *)(pcVar12 + 0x18)) {
        pcVar14 = *(char **)pcVar12;
        pcVar15 = *(char **)pcVar12;
      }
      for (; pcVar14 != pcVar15 + lVar4; pcVar14 = pcVar14 + 1) {
        iVar7 = isdigit((int)*pcVar14);
        if (iVar7 == 0) goto LAB_14044ebd5;
      }
      piVar9 = _errno();
      pcVar15 = pcVar12;
      if (0xf < *(ulonglong *)(pcVar12 + 0x18)) {
        pcVar15 = *(char **)pcVar12;
      }
      *piVar9 = 0;
      lVar8 = strtol(pcVar15,&local_b0,10);
      if (pcVar15 == local_b0) {
                    // WARNING: Subroutine does not return
        std::_Xinvalid_argument("invalid stoi argument");
      }
      if (*piVar9 == 0x22) {
                    // WARNING: Subroutine does not return
        std::_Xout_of_range("stoi argument out of range");
      }
      plVar3 = (long *)param_2[1];
      local_b4 = lVar8;
      if (plVar3 == (long *)param_2[2]) {
        FUN_1403cb540(param_2,plVar3,&local_b4);
      }
      else {
        *plVar3 = lVar8;
        param_2[1] = param_2[1] + 4;
      }
LAB_14044ebd5:
    }
  }
  FUN_14030e8b0((longlong *)&local_a8);
  return param_2;
}

/* [VA: 0x14044ec90 | MOBILeditForensic.exe.c:712714] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 FUN_14044ec90(undefined8 *param_1,long *param_2,long *param_3,long *param_4)

{
  undefined4 uVar1;
  longlong *plVar2;
  void *pvVar3;
  undefined8 uVar4;
  undefined1 auStack_a8 [32];
  undefined1 local_88 [8];
  char *local_80;
  longlong local_78;
  undefined8 local_60 [4];
  void *local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  ulonglong uStack_28;
  ulonglong local_20;
  
  local_20 = DAT_143526600 ^ (ulonglong)auStack_a8;
  uStack_38 = 0;
  local_30 = 1;
  uStack_28 = 0xf;
  local_40 = (void *)0x3a;
  plVar2 = FUN_140293c50(local_60,param_1);
  FUN_140482230((longlong *)&local_80,plVar2,(char *)&local_40);
  if (0xf < uStack_28) {
    pvVar3 = local_40;
    if ((0xfff < uStack_28 + 1) &&
       (pvVar3 = *(void **)((longlong)local_40 + -8),
       0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  local_30 = 0;
  uStack_28 = 0xf;
  local_40 = (void *)((ulonglong)local_40 & 0xffffffffffffff00);
  if ((local_78 - (longlong)local_80 & 0xffffffffffffffe0U) == 0x60) {
    uVar1 = FUN_14044bd40(local_88,local_80,param_2);
    if ((char)uVar1 != '\0') {
      uVar1 = FUN_14044bd40(local_88,local_80 + 0x20,param_3);
      if ((char)uVar1 != '\0') {
        uVar1 = FUN_14044bd40(local_88,local_80 + 0x40,param_4);
        if ((char)uVar1 != '\0') {
          uVar4 = 1;
          goto LAB_14044edab;
        }
      }
    }
  }
  uVar4 = 0;
LAB_14044edab:
  FUN_14030e8b0((longlong *)&local_80);
  return uVar4;
}

/* [VA: 0x14044ede0 | MOBILeditForensic.exe.c:712775] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong *
FUN_14044ede0(undefined8 param_1,ulonglong *param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined1 *puVar1;
  size_t sVar2;
  undefined8 ****ppppuVar3;
  undefined1 *puVar4;
  undefined8 ***pppuVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  undefined8 ****_Dst;
  undefined1 auStack_d8 [32];
  byte local_a8;
  undefined8 ***local_88 [2];
  size_t local_78;
  ulonglong local_70;
  undefined8 ***local_68;
  undefined8 uStack_60;
  longlong local_58;
  ulonglong uStack_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_d8;
  FUN_140293c50(local_88,param_3);
  sVar2 = local_78;
  if (local_78 < 0x80) {
    uVar7 = 0x80 - local_78;
    if (local_70 - local_78 < uVar7) {
      FUN_14030e3d0(local_88,uVar7,(ulonglong)local_a8,uVar7,'\0');
    }
    else {
      local_78 = 0x80;
      ppppuVar3 = local_88;
      if (0xf < local_70) {
        ppppuVar3 = (undefined8 ****)local_88[0];
      }
      memset((void *)((longlong)ppppuVar3 + sVar2),0,uVar7);
      *(undefined1 *)((longlong)((longlong)ppppuVar3 + sVar2) + uVar7) = 0;
    }
  }
  else {
    local_78 = 0x80;
    ppppuVar3 = local_88;
    if (0xf < local_70) {
      ppppuVar3 = (undefined8 ****)local_88[0];
    }
    *(undefined1 *)(ppppuVar3 + 0x10) = 0;
  }
  sVar2 = local_78;
  uVar7 = param_4[2];
  if (0x7fffffffffffffff - local_78 < uVar7) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  ppppuVar3 = local_88;
  if (0xf < local_70) {
    ppppuVar3 = (undefined8 ****)local_88[0];
  }
  if (0xf < (ulonglong)param_4[3]) {
    param_4 = (undefined8 *)*param_4;
  }
  local_68 = (undefined8 ****)0x0;
  uStack_60 = 0;
  local_58 = 0;
  uStack_50 = 0;
  uVar6 = 0xf;
  _Dst = &local_68;
  if (0xf < local_78 + uVar7) {
    uVar6 = local_78 + uVar7 | 0xf;
    if (uVar6 < 0x8000000000000000) {
      if (uVar6 < 0x16) {
        uVar6 = 0x16;
      }
      puVar1 = (undefined1 *)(uVar6 + 1);
      if (puVar1 == (undefined1 *)0x0) {
        _Dst = (undefined8 ****)0x0;
        local_68 = _Dst;
      }
      else {
        if ((undefined1 *)0xfff < puVar1) {
          puVar4 = (undefined1 *)(uVar6 + 0x28);
          if (puVar4 <= puVar1) {
                    // WARNING: Subroutine does not return
            FUN_1400eab20();
          }
          goto LAB_14044ef2e;
        }
        _Dst = (undefined8 ****)FUN_140e361a4((size_t)puVar1);
        local_68 = _Dst;
      }
    }
    else {
      uVar6 = 0x7fffffffffffffff;
      puVar4 = &DAT_8000000000000027;
LAB_14044ef2e:
      pppuVar5 = (undefined8 ***)FUN_140e361a4((size_t)puVar4);
      if (pppuVar5 == (undefined8 ***)0x0) goto LAB_14044efff;
      _Dst = (undefined8 ****)((longlong)pppuVar5 + 0x27U & 0xffffffffffffffe0);
      _Dst[-1] = pppuVar5;
      local_68 = _Dst;
    }
  }
  local_58 = sVar2 + uVar7;
  uStack_50 = uVar6;
  memcpy(_Dst,ppppuVar3,sVar2);
  memcpy((void *)(sVar2 + (longlong)_Dst),param_4,uVar7);
  *(undefined1 *)((longlong)_Dst + sVar2 + uVar7) = 0;
  FUN_1404873b0(param_2,&local_68);
  if (0xf < uStack_50) {
    ppppuVar3 = (undefined8 ****)local_68;
    if ((0xfff < uStack_50 + 1) &&
       (ppppuVar3 = (undefined8 ****)local_68[-1],
       0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)ppppuVar3)))) {
LAB_14044efff:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar3);
  }
  local_58 = 0;
  uStack_50 = 0xf;
  local_68 = (undefined8 ***)((ulonglong)local_68 & 0xffffffffffffff00);
  if (0xf < local_70) {
    ppppuVar3 = (undefined8 ****)local_88[0];
    if ((0xfff < local_70 + 1) &&
       (ppppuVar3 = (undefined8 ****)local_88[0][-1],
       0x1f < (ulonglong)((longlong)local_88[0] + (-8 - (longlong)ppppuVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar3);
  }
  return param_2;
}

/* [VA: 0x14044f0b0 | MOBILeditForensic.exe.c:712915] */
void FUN_14044f0b0(longlong *param_1,undefined8 *param_2)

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

/* [VA: 0x14044f0f0 | MOBILeditForensic.exe.c:712932] */
bool FUN_14044f0f0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 param_4)

{
  longlong *plVar1;
  code *pcVar2;
  longlong *plVar3;
  undefined8 uVar4;
  bool bVar5;
  longlong local_38 [4];
  
  plVar1 = (longlong *)*param_1;
  pcVar2 = *(code **)(*plVar1 + 8);
  plVar3 = FUN_140482120(local_38,"e4crypt_initialize_global_de",param_3,param_4);
  (*pcVar2)(plVar1,1,plVar3);
  uVar4 = FUN_14044f980(param_1,param_2,param_3);
  bVar5 = (char)uVar4 != '\0';
  if (!bVar5) {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar3 = FUN_140482120(local_38,"Failed reading system de key",param_3,param_4);
    (*pcVar2)(plVar1,3,plVar3);
  }
  return bVar5;
}

/* [VA: 0x14044f190 | MOBILeditForensic.exe.c:712959] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling

bool FUN_14044f190(undefined8 *param_1,longlong *param_2,undefined8 *param_3,undefined8 param_4)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  code *pcVar3;
  ulonglong _Size;
  void *pvVar4;
  size_t _Size_00;
  undefined8 *******pppppppuVar5;
  char cVar6;
  int iVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  undefined8 ******ppppppuVar10;
  undefined8 uVar11;
  void *pvVar12;
  undefined8 *******pppppppuVar13;
  ulonglong uVar14;
  longlong *plVar15;
  char *pcVar16;
  undefined8 *******_Dst;
  char *pcVar17;
  char *pcVar18;
  undefined8 *puVar19;
  undefined8 *puVar20;
  bool bVar21;
  undefined1 auStackY_208 [32];
  byte local_1c8;
  longlong *local_1c0;
  longlong *plStack_1b8;
  longlong local_1b0;
  char *local_1a8;
  char *local_1a0;
  longlong *local_198;
  undefined8 *local_190;
  char *local_188;
  char *pcStack_180;
  undefined8 local_178;
  longlong local_170 [4];
  undefined8 *******local_150;
  undefined8 uStack_148;
  ulonglong local_140;
  ulonglong local_138;
  undefined8 *******local_130 [2];
  size_t local_120;
  ulonglong local_118;
  longlong local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 local_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_208;
  plVar15 = (longlong *)*param_1;
  pcVar3 = *(code **)(*plVar15 + 8);
  local_198 = param_2;
  local_190 = param_1;
  plVar8 = FUN_140482120((longlong *)&local_150,"e4crypt_init_user0",param_3,param_4);
  (*pcVar3)(plVar15,1,plVar8);
  if (0x7fffffffffffffff - param_3[2] < 4) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  puVar19 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar19 = (undefined8 *)*param_3;
  }
  FUN_140434dc0(local_130,(ulonglong)local_1c8,param_3,puVar19,param_3[2],&DAT_141cf1744,4);
  local_188 = (char *)0x0;
  pcStack_180 = (char *)0x0;
  local_178 = 0;
  cVar6 = (**(code **)(*(longlong *)*param_1 + 0x20))((longlong *)*param_1,local_130,&local_188);
  if (cVar6 != '\0') {
    local_1a0 = pcStack_180;
    bVar21 = local_188 == pcStack_180;
    pcVar16 = local_188;
LAB_14044f2c0:
    do {
      _Size_00 = local_120;
      if (bVar21) goto LAB_14044f8e3;
      _Size = *(ulonglong *)(pcVar16 + 0x10);
      if (0x7fffffffffffffff - local_120 < _Size) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      pppppppuVar13 = local_130;
      if (0xf < local_118) {
        pppppppuVar13 = local_130[0];
      }
      local_1a8 = pcVar16;
      if (0xf < *(ulonglong *)(pcVar16 + 0x18)) {
        local_1a8 = *(char **)pcVar16;
      }
      local_150 = (undefined8 *******)0x0;
      uStack_148 = 0;
      local_140 = 0;
      local_138 = 0;
      uVar2 = local_120 + _Size;
      uVar14 = 0xf;
      _Dst = &local_150;
      pppppppuVar5 = local_150;
      if (0xf < uVar2) {
        uVar14 = uVar2 | 0xf;
        if (uVar14 < 0x8000000000000000) {
          if (uVar14 < 0x16) {
            uVar14 = 0x16;
          }
          puVar1 = (undefined1 *)(uVar14 + 1);
          _Dst = (undefined8 *******)0x0;
          pppppppuVar5 = (undefined8 *******)0x0;
          if (puVar1 != (undefined1 *)0x0) {
            if ((undefined1 *)0xfff < puVar1) {
              puVar9 = (undefined1 *)(uVar14 + 0x28);
              if (puVar9 <= puVar1) {
                    // WARNING: Subroutine does not return
                FUN_1400eab20();
              }
              goto LAB_14044f378;
            }
            _Dst = (undefined8 *******)FUN_140e361a4((size_t)puVar1);
            pppppppuVar5 = _Dst;
          }
        }
        else {
          uVar14 = 0x7fffffffffffffff;
          puVar9 = &DAT_8000000000000027;
LAB_14044f378:
          ppppppuVar10 = (undefined8 ******)FUN_140e361a4((size_t)puVar9);
          if (ppppppuVar10 == (undefined8 ******)0x0) goto LAB_14044f8dc;
          _Dst = (undefined8 *******)((longlong)ppppppuVar10 + 0x27U & 0xffffffffffffffe0);
          _Dst[-1] = ppppppuVar10;
          pppppppuVar5 = _Dst;
        }
      }
      local_150 = pppppppuVar5;
      local_140 = uVar2;
      local_138 = uVar14;
      memcpy(_Dst,pppppppuVar13,_Size_00);
      memcpy((void *)((longlong)_Dst + _Size_00),local_1a8,_Size);
      *(undefined1 *)((longlong)_Dst + uVar2) = 0;
      local_1c0 = (longlong *)0x0;
      plStack_1b8 = (longlong *)0x0;
      local_1b0 = 0;
      puVar20 = local_190;
      if (*(ulonglong *)(pcVar16 + 0x18) < 0x10) {
        pcVar17 = pcVar16 + *(longlong *)(pcVar16 + 0x10);
        pcVar18 = pcVar16;
      }
      else {
        pcVar17 = *(char **)pcVar16 + *(longlong *)(pcVar16 + 0x10);
        pcVar18 = *(char **)pcVar16;
      }
      for (; local_190 = puVar20, pcVar18 != pcVar17; pcVar18 = pcVar18 + 1) {
        iVar7 = isdigit((int)*pcVar18);
        puVar20 = local_190;
        if (iVar7 == 0) goto LAB_14044f672;
      }
      cVar6 = (**(code **)(*(longlong *)*puVar20 + 0x20))
                        ((longlong *)*puVar20,&local_150,&local_1c0);
      if ((cVar6 == '\0') || (local_1c0 == plStack_1b8)) {
LAB_14044f672:
        plVar15 = (longlong *)*puVar20;
        pcVar3 = *(code **)(*plVar15 + 8);
        pcVar18 = pcVar16;
        if (0xf < *(ulonglong *)(pcVar16 + 0x18)) {
          pcVar18 = *(char **)pcVar16;
        }
        plVar8 = FUN_140482120(local_170,"Skipping non-de-key %s",pcVar18,puVar19);
        (*pcVar3)(plVar15,0,plVar8);
        plVar8 = plStack_1b8;
        plVar15 = local_1c0;
        if (local_1c0 != (longlong *)0x0) {
          for (; plVar15 != plVar8; plVar15 = plVar15 + 4) {
            if (0xf < (ulonglong)plVar15[3]) {
              pvVar4 = (void *)*plVar15;
              pvVar12 = pvVar4;
              if ((0xfff < plVar15[3] + 1U) &&
                 (pvVar12 = *(void **)((longlong)pvVar4 + -8),
                 0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar12))))
              goto LAB_14044f8d5;
              thunk_FUN_140e3676c(pvVar12);
            }
            plVar15[2] = 0;
            plVar15[3] = 0xf;
            *(undefined1 *)plVar15 = 0;
          }
          plVar15 = local_1c0;
          if ((0xfff < (local_1b0 - (longlong)local_1c0 & 0xffffffffffffffe0U)) &&
             (plVar15 = (longlong *)local_1c0[-1],
             (undefined1 *)0x1f < (undefined1 *)((longlong)local_1c0 + (-8 - (longlong)plVar15))))
          goto LAB_14044f8d5;
          thunk_FUN_140e3676c(plVar15);
          local_1c0 = (longlong *)0x0;
          plStack_1b8 = (longlong *)0x0;
          local_1b0 = 0;
        }
        param_2 = local_198;
        if (0xf < local_138) {
          pppppppuVar13 = local_150;
          if ((0xfff < local_138 + 1) &&
             (pppppppuVar13 = (undefined8 *******)local_150[-1],
             0x1f < (ulonglong)((longlong)local_150 + (-8 - (longlong)pppppppuVar13))))
          goto LAB_14044f8dc;
          thunk_FUN_140e3676c(pppppppuVar13);
          param_2 = local_198;
        }
      }
      else {
        uStack_100 = 0;
        local_f8 = 0;
        local_f0 = 0xf;
        local_108 = 0;
        uStack_e0 = 0;
        local_d8 = 0;
        local_d0 = 0xf;
        local_e8 = 0;
        uStack_c0 = 0;
        local_b8 = 0;
        local_b0 = 0xf;
        local_c8 = 0;
        uStack_a0 = 0;
        local_98 = 0;
        local_90 = 0xf;
        local_a8 = 0;
        uStack_80 = 0;
        local_78 = 0;
        local_70 = 0xf;
        local_88 = 0;
        uStack_60 = 0;
        local_58 = 0;
        local_50 = 0xf;
        local_68 = 0;
        uVar11 = FUN_14044f980(puVar20,&local_108,&local_150);
        plVar15 = (longlong *)*puVar20;
        pcVar3 = *(code **)(*plVar15 + 8);
        if ((char)uVar11 == '\0') {
          if (0xf < *(ulonglong *)(pcVar16 + 0x18)) {
            pcVar16 = *(char **)pcVar16;
          }
          plVar8 = FUN_140482120(local_170,"Failed reading de key for user %s",pcVar16,puVar19);
          (*pcVar3)(plVar15,3,plVar8);
          FUN_1403ea9f0(&local_108);
          plVar8 = plStack_1b8;
          plVar15 = local_1c0;
          if (local_1c0 != (longlong *)0x0) goto joined_r0x00014044f7f7;
          goto LAB_14044f89a;
        }
        pcVar18 = pcVar16;
        if (0xf < *(ulonglong *)(pcVar16 + 0x18)) {
          pcVar18 = *(char **)pcVar16;
        }
        plVar8 = FUN_140482120(local_170,"Found de key for user %s",pcVar18,puVar19);
        (*pcVar3)(plVar15,1,plVar8);
        param_2 = local_198;
        puVar20 = (undefined8 *)local_198[1];
        if (puVar20 == (undefined8 *)local_198[2]) {
          FUN_1403e8e20(local_198,puVar20,&local_108);
        }
        else {
          FUN_1403e9f10(puVar20,&local_108);
          param_2[1] = param_2[1] + 0xc0;
        }
        FUN_1403ea9f0(&local_108);
        plVar8 = plStack_1b8;
        plVar15 = local_1c0;
        if (local_1c0 != (longlong *)0x0) {
          for (; plVar15 != plVar8; plVar15 = plVar15 + 4) {
            if (0xf < (ulonglong)plVar15[3]) {
              pvVar4 = (void *)*plVar15;
              pvVar12 = pvVar4;
              if ((0xfff < plVar15[3] + 1U) &&
                 (pvVar12 = *(void **)((longlong)pvVar4 + -8),
                 0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar12))))
              goto LAB_14044f8d5;
              thunk_FUN_140e3676c(pvVar12);
            }
            plVar15[2] = 0;
            plVar15[3] = 0xf;
            *(undefined1 *)plVar15 = 0;
          }
          plVar15 = local_1c0;
          if ((0xfff < (local_1b0 - (longlong)local_1c0 & 0xffffffffffffffe0U)) &&
             (plVar15 = (longlong *)local_1c0[-1],
             (undefined1 *)0x1f < (undefined1 *)((longlong)local_1c0 + (-8 - (longlong)plVar15))))
          goto LAB_14044f8d5;
          thunk_FUN_140e3676c(plVar15);
          local_1c0 = (longlong *)0x0;
          plStack_1b8 = (longlong *)0x0;
          local_1b0 = 0;
        }
        if (0xf < local_138) {
          pppppppuVar13 = local_150;
          if ((0xfff < local_138 + 1) &&
             (pppppppuVar13 = (undefined8 *******)local_150[-1],
             0x1f < (ulonglong)((longlong)local_150 + (-8 - (longlong)pppppppuVar13))))
          goto LAB_14044f8dc;
          thunk_FUN_140e3676c(pppppppuVar13);
          pcVar16 = pcVar16 + 0x20;
          bVar21 = pcVar16 == local_1a0;
          goto LAB_14044f2c0;
        }
      }
      pcVar16 = pcVar16 + 0x20;
      bVar21 = pcVar16 == local_1a0;
    } while( true );
  }
  plVar15 = (longlong *)*param_1;
  pcVar3 = *(code **)(*plVar15 + 8);
  pppppppuVar13 = local_130;
  if (0xf < local_118) {
    pppppppuVar13 = local_130[0];
  }
  plVar8 = FUN_140482120((longlong *)&local_150,"Unable to open de key directory: %s",pppppppuVar13,
                         puVar19);
  (*pcVar3)(plVar15,3,plVar8);
  bVar21 = false;
  goto LAB_14044f8ed;
joined_r0x00014044f7f7:
  if (plVar15 == plVar8) goto LAB_14044f857;
  if (0xf < (ulonglong)plVar15[3]) {
    pvVar4 = (void *)*plVar15;
    pvVar12 = pvVar4;
    if ((0xfff < plVar15[3] + 1U) &&
       (pvVar12 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar12)))) goto LAB_14044f8d5;
    thunk_FUN_140e3676c(pvVar12);
  }
  plVar15[2] = 0;
  plVar15[3] = 0xf;
  *(undefined1 *)plVar15 = 0;
  plVar15 = plVar15 + 4;
  goto joined_r0x00014044f7f7;
LAB_14044f8e3:
  bVar21 = *param_2 != param_2[1];
  goto LAB_14044f8ed;
LAB_14044f857:
  plVar15 = local_1c0;
  if ((0xfff < (local_1b0 - (longlong)local_1c0 & 0xffffffffffffffe0U)) &&
     (plVar15 = (longlong *)local_1c0[-1],
     (undefined1 *)0x1f < (undefined1 *)((longlong)local_1c0 + (-8 - (longlong)plVar15)))) {
LAB_14044f8d5:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(plVar15);
  local_1c0 = (longlong *)0x0;
  plStack_1b8 = (longlong *)0x0;
  local_1b0 = 0;
LAB_14044f89a:
  if (0xf < local_138) {
    pppppppuVar13 = local_150;
    if ((0xfff < local_138 + 1) &&
       (pppppppuVar13 = (undefined8 *******)local_150[-1],
       0x1f < (ulonglong)((longlong)local_150 + (-8 - (longlong)pppppppuVar13)))) {
LAB_14044f8dc:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar13);
  }
  bVar21 = false;
LAB_14044f8ed:
  FUN_14030e8b0((longlong *)&local_188);
  if (0xf < local_118) {
    pppppppuVar13 = local_130[0];
    if ((0xfff < local_118 + 1) &&
       (pppppppuVar13 = (undefined8 *******)local_130[0][-1],
       0x1f < (ulonglong)((longlong)local_130[0] + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar13);
  }
  return bVar21;
}

/* [VA: 0x14044f980 | MOBILeditForensic.exe.c:713361] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 FUN_14044f980(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  int iVar4;
  longlong *plVar5;
  ulonglong uVar6;
  undefined8 uVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  void *pvVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  bool bVar13;
  undefined1 auStackY_b8 [32];
  byte local_78;
  void *local_68 [3];
  ulonglong local_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_b8;
  plVar1 = (longlong *)*param_1;
  pcVar2 = *(code **)(*plVar1 + 0x10);
  if (0x7fffffffffffffff - param_3[2] < 8) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  puVar12 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar12 = (undefined8 *)*param_3;
  }
  FUN_140434dc0(local_68,(ulonglong)local_78,param_3,puVar12,param_3[2],"/version",8);
  puVar8 = param_2;
  cVar3 = (*pcVar2)(plVar1,local_68);
  if ((cVar3 == '\0') || (param_2[2] == 0)) {
    bVar13 = true;
  }
  else {
    bVar13 = false;
  }
  if (0xf < local_50) {
    pvVar10 = local_68[0];
    if ((0xfff < local_50 + 1) &&
       (pvVar10 = *(void **)((longlong)local_68[0] + -8),
       0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  if (bVar13) {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar5 = FUN_140482120((longlong *)local_68,"Failed to read key version",puVar8,puVar12);
    uVar6 = (*pcVar2)(plVar1,3,plVar5);
    return uVar6 & 0xffffffffffffff00;
  }
  uVar6 = param_2[3];
  puVar8 = param_2;
  if (0xf < uVar6) {
    puVar8 = (undefined8 *)*param_2;
  }
  if (param_2[2] == 1) {
    iVar4 = memcmp(puVar8,&DAT_141902860,1);
    bVar13 = iVar4 == 0;
  }
  else {
    bVar13 = false;
  }
  plVar1 = (longlong *)*param_1;
  if (!bVar13) {
    pcVar2 = *(code **)(*plVar1 + 8);
    if (0xf < uVar6) {
      param_2 = (undefined8 *)*param_2;
    }
    plVar5 = FUN_140482120((longlong *)local_68,"Key version mismatch, expected 1 got %s",param_2,
                           puVar12);
    uVar6 = (*pcVar2)(plVar1,3,plVar5);
    return uVar6 & 0xffffffffffffff00;
  }
  pcVar2 = *(code **)(*plVar1 + 0x10);
  if (0x7fffffffffffffff - param_3[2] < 0xe) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  puVar12 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar12 = (undefined8 *)*param_3;
  }
  FUN_140434dc0(local_68,(ulonglong)local_78,param_3,puVar12,param_3[2],"/encrypted_key",0xe);
  puVar8 = param_2 + 0x10;
  cVar3 = (*pcVar2)(plVar1,local_68);
  if ((cVar3 == '\0') || (param_2[0x12] == 0)) {
    bVar13 = true;
  }
  else {
    bVar13 = false;
  }
  if (0xf < local_50) {
    pvVar10 = local_68[0];
    if ((0xfff < local_50 + 1) &&
       (pvVar10 = *(void **)((longlong)local_68[0] + -8),
       0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  plVar1 = (longlong *)*param_1;
  if (bVar13) {
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar5 = FUN_140482120((longlong *)local_68,"Failed to read encrypted key",puVar8,puVar12);
    uVar6 = (*pcVar2)(plVar1,3,plVar5);
    return uVar6 & 0xffffffffffffff00;
  }
  pcVar2 = *(code **)(*plVar1 + 0x10);
  if (10 < 0x7fffffffffffffff - param_3[2]) {
    puVar12 = param_3;
    if (0xf < (ulonglong)param_3[3]) {
      puVar12 = (undefined8 *)*param_3;
    }
    FUN_140434dc0(local_68,(ulonglong)local_78,param_3,puVar12,param_3[2],"/stretching",0xb);
    puVar8 = param_2 + 8;
    cVar3 = (*pcVar2)(plVar1,local_68);
    if ((cVar3 == '\0') || (param_2[10] == 0)) {
      bVar13 = true;
    }
    else {
      bVar13 = false;
    }
    if (0xf < local_50) {
      pvVar10 = local_68[0];
      if ((0xfff < local_50 + 1) &&
         (pvVar10 = *(void **)((longlong)local_68[0] + -8),
         0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    if (bVar13) {
      plVar1 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar1 + 8);
      plVar5 = FUN_140482120((longlong *)local_68,
                             "Failed to read key stretching, defaulting to none",puVar8,puVar12);
      (*pcVar2)(plVar1,2,plVar5);
      FUN_140295800(param_2 + 8,&DAT_141918f80,4);
    }
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 0x10);
    if (4 < 0x7fffffffffffffff - param_3[2]) {
      puVar12 = param_3;
      if (0xf < (ulonglong)param_3[3]) {
        puVar12 = (undefined8 *)*param_3;
      }
      FUN_140434dc0(local_68,(ulonglong)local_78,param_3,puVar12,param_3[2],"/salt",5);
      puVar8 = param_2 + 0xc;
      cVar3 = (*pcVar2)(plVar1,local_68);
      if ((cVar3 == '\0') || (param_2[0xe] == 0)) {
        bVar13 = true;
      }
      else {
        bVar13 = false;
      }
      if (0xf < local_50) {
        pvVar10 = local_68[0];
        if ((0xfff < local_50 + 1) &&
           (pvVar10 = *(void **)((longlong)local_68[0] + -8),
           0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      if (bVar13) {
        puVar9 = param_2 + 8;
        puVar11 = (undefined8 *)param_2[10];
        uVar6 = param_2[0xb];
        if (0xf < uVar6) {
          puVar9 = (undefined8 *)*puVar9;
        }
        if ((puVar11 != (undefined8 *)0xa) ||
           (puVar8 = puVar11, iVar4 = memcmp(puVar9,"nopassword",10), iVar4 != 0)) {
          puVar9 = param_2 + 8;
          if (0xf < uVar6) {
            puVar9 = (undefined8 *)*puVar9;
          }
          if ((puVar11 != (undefined8 *)&DAT_00000004) ||
             (iVar4 = memcmp(puVar9,&DAT_141918f80,4), puVar8 = puVar11, iVar4 != 0)) {
            plVar1 = (longlong *)*param_1;
            pcVar2 = *(code **)(*plVar1 + 8);
            plVar5 = FUN_140482120((longlong *)local_68,"Failed to read key salt",puVar8,puVar12);
            uVar6 = (*pcVar2)(plVar1,3,plVar5);
            return uVar6 & 0xffffffffffffff00;
          }
        }
      }
      plVar1 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar1 + 0x10);
      if (0x7fffffffffffffff - param_3[2] < 0xf) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      puVar12 = param_3;
      if (0xf < (ulonglong)param_3[3]) {
        puVar12 = (undefined8 *)*param_3;
      }
      FUN_140434dc0(local_68,(ulonglong)local_78,param_3,puVar12,param_3[2],"/secdiscardable",0xf);
      (*pcVar2)(plVar1,local_68,param_2 + 4);
      if (0xf < local_50) {
        pvVar10 = local_68[0];
        if ((0xfff < local_50 + 1) &&
           (pvVar10 = *(void **)((longlong)local_68[0] + -8),
           0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      plVar1 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar1 + 0x10);
      if (0x7fffffffffffffff - param_3[2] < 0x13) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      puVar12 = param_3;
      if (0xf < (ulonglong)param_3[3]) {
        puVar12 = (undefined8 *)*param_3;
      }
      FUN_140434dc0(local_68,(ulonglong)local_78,param_3,puVar12,param_3[2],"/keymaster_key_blob",
                    0x13);
      uVar7 = (*pcVar2)(plVar1,local_68,param_2 + 0x14);
      if (0xf < local_50) {
        pvVar10 = local_68[0];
        if ((0xfff < local_50 + 1) &&
           (pvVar10 = *(void **)((longlong)local_68[0] + -8),
           0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        uVar7 = thunk_FUN_140e3676c(pvVar10);
      }
      return CONCAT71((int7)((ulonglong)uVar7 >> 8),1);
    }
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
                    // WARNING: Subroutine does not return
  FUN_1400e7ad0();
}

/* [VA: 0x14044ffc0 | MOBILeditForensic.exe.c:713618] */
undefined8
FUN_14044ffc0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 param_4)

{
  code *pcVar1;
  void *pvVar2;
  char cVar3;
  longlong *plVar4;
  undefined8 uVar5;
  void *pvVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *local_58;
  longlong *plStack_50;
  longlong local_48;
  longlong local_40 [5];
  
  plVar7 = (longlong *)*param_1;
  pcVar1 = *(code **)(*plVar7 + 8);
  plVar4 = FUN_140482120(local_40,"e4crypt_retrieve_metadata_encryption_key",param_3,param_4);
  (*pcVar1)(plVar7,1,plVar4);
  local_58 = (longlong *)0x0;
  plStack_50 = (longlong *)0x0;
  local_48 = 0;
  cVar3 = (**(code **)(*(longlong *)*param_1 + 0x20))((longlong *)*param_1,param_3,&local_58);
  if ((cVar3 == '\0') || (local_58 == plStack_50)) {
    plVar7 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar7 + 8);
    if (0xf < (ulonglong)param_3[3]) {
      param_3 = (undefined8 *)*param_3;
    }
    plVar4 = FUN_140482120(local_40,"Metadata encryption key does not exist: %s",param_3,param_4);
    (*pcVar1)(plVar7,3,plVar4);
  }
  else {
    plVar7 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar7 + 8);
    puVar8 = param_3;
    if (0xf < (ulonglong)param_3[3]) {
      puVar8 = (undefined8 *)*param_3;
    }
    plVar4 = FUN_140482120(local_40,"Metadata encryption key exists, using: %s",puVar8,param_4);
    (*pcVar1)(plVar7,1,plVar4);
    uVar5 = FUN_14044f980(param_1,param_2,param_3);
    if ((char)uVar5 != '\0') {
      uVar5 = 1;
      goto LAB_1404500ed;
    }
    plVar7 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar7 + 8);
    plVar4 = FUN_140482120(local_40,"Failed reading metadata encryption key",param_3,param_4);
    (*pcVar1)(plVar7,3,plVar4);
  }
  uVar5 = 0;
LAB_1404500ed:
  plVar4 = plStack_50;
  plVar7 = local_58;
  if (local_58 != (longlong *)0x0) {
    for (; plVar7 != plVar4; plVar7 = plVar7 + 4) {
      if (0xf < (ulonglong)plVar7[3]) {
        pvVar2 = (void *)*plVar7;
        pvVar6 = pvVar2;
        if ((0xfff < plVar7[3] + 1U) &&
           (pvVar6 = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar6)))) goto LAB_140450185;
        thunk_FUN_140e3676c(pvVar6);
      }
      plVar7[2] = 0;
      plVar7[3] = 0xf;
      *(undefined1 *)plVar7 = 0;
    }
    plVar7 = local_58;
    if ((0xfff < (local_48 - (longlong)local_58 & 0xffffffffffffffe0U)) &&
       (plVar7 = (longlong *)local_58[-1],
       (undefined1 *)0x1f < (undefined1 *)((longlong)local_58 + (-8 - (longlong)plVar7)))) {
LAB_140450185:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar7);
  }
  return uVar5;
}

/* [VA: 0x1404501c0 | MOBILeditForensic.exe.c:713704] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 FUN_1404501c0(undefined8 *param_1,int *param_2,int param_3,undefined8 ****param_4)

{
  ulonglong uVar1;
  undefined1 *puVar2;
  void *_Dst;
  undefined8 *puVar3;
  size_t sVar4;
  char cVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined8 ******ppppppuVar8;
  longlong *plVar9;
  undefined8 ****ppppuVar10;
  ulonglong uVar11;
  undefined8 uVar12;
  code *pcVar13;
  undefined8 *******pppppppuVar14;
  ulonglong uVar15;
  longlong *plVar16;
  undefined1 auStackY_258 [32];
  byte local_228;
  longlong local_220;
  int local_218;
  undefined8 *local_210;
  ulonglong local_208;
  undefined8 *puStack_200;
  undefined *local_1f8;
  undefined8 uStack_1f0;
  undefined8 ******local_1e8;
  undefined8 uStack_1e0;
  ulonglong local_1d8;
  ulonglong uStack_1d0;
  undefined8 ***local_1c8;
  undefined8 uStack_1c0;
  size_t local_1b8;
  ulonglong local_1b0;
  undefined8 ******local_1a8;
  undefined8 uStack_1a0;
  ulonglong local_198;
  ulonglong uStack_190;
  undefined8 local_188;
  int local_180;
  undefined4 local_178;
  undefined4 local_174;
  undefined8 local_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 local_68;
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_258;
  local_178 = 0;
  local_174 = 0xe;
  local_170 = 0;
  uStack_160 = 0;
  local_158 = 0;
  uStack_150 = 0xf;
  local_168 = 0;
  local_148 = 0;
  local_140 = 0;
  local_138 = 0;
  uStack_128 = 0;
  local_120 = 0;
  uVar15 = 0xf;
  local_118 = 0xf;
  local_130 = 0;
  uStack_108 = 0;
  local_100 = 0;
  local_f8 = 0xf;
  local_110 = 0;
  local_f0 = 0;
  uStack_e0 = 0;
  local_d8 = 0;
  uStack_d0 = 0xf;
  local_e8 = 0;
  local_c8 = 0;
  uStack_b8 = 0;
  local_b0 = 0;
  local_a8 = 0xf;
  local_c0 = 0;
  uStack_98 = 0;
  local_90 = 0;
  local_88 = 0xf;
  local_a0 = 0;
  uStack_78 = 0;
  local_70 = 0;
  local_68 = 0xf;
  local_80 = 0;
  local_218 = param_3;
  local_210 = param_1;
  FUN_14044bbc0(param_2,&local_178);
  FUN_1403eac00((longlong)&local_178);
  local_1b8 = 0xd;
  local_1b0 = 0xf;
  local_1c8 = (undefined8 ****)0x79732f617461642f;
  uStack_1c0 = 0x2f6d657473;
  if (param_3 != 0) {
    local_188 = 0x2000000000000000;
    puStack_200 = &local_188;
    local_208 = 1;
    local_1f8 = &DAT_141cf1a68;
    uStack_1f0 = 9;
    local_180 = param_3;
    FUN_140433830(&local_1e8,(longlong *)&local_1f8,&local_208);
    sVar4 = local_1b8;
    uVar1 = local_1d8;
    param_4 = &local_1e8;
    if (0xf < uStack_1d0) {
      param_4 = local_1e8;
    }
    if (local_1b0 - local_1b8 < local_1d8) {
      FUN_140305a70(&local_1c8,local_1d8,(ulonglong)local_228,param_4,local_1d8);
    }
    else {
      ppppuVar10 = &local_1c8;
      if (0xf < local_1b0) {
        ppppuVar10 = (undefined8 ****)local_1c8;
      }
      _Dst = (void *)((longlong)ppppuVar10 + local_1b8);
      local_1b8 = local_1d8 + local_1b8;
      memmove(_Dst,param_4,local_1d8);
      *(undefined1 *)((longlong)ppppuVar10 + sVar4 + uVar1) = 0;
    }
    if (0xf < uStack_1d0) {
      pppppppuVar14 = (undefined8 *******)local_1e8;
      if ((0xfff < uStack_1d0 + 1) &&
         (pppppppuVar14 = (undefined8 *******)local_1e8[-1],
         0x1f < (ulonglong)((longlong)local_1e8 + (-8 - (longlong)pppppppuVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar14);
    }
  }
  sVar4 = local_1b8;
  uStack_1a0 = 0;
  local_198 = 0;
  uStack_190 = 0xf;
  local_1a8 = (undefined8 *******)0x0;
  if (0x7fffffffffffffff - local_1b8 < 0x16) goto LAB_14045088d;
  ppppuVar10 = &local_1c8;
  if (0xf < local_1b0) {
    ppppuVar10 = (undefined8 ****)local_1c8;
  }
  local_1e8 = (undefined8 *******)0x0;
  uStack_1e0 = 0;
  uVar1 = local_1b8 + 0x16;
  uVar11 = 0xf;
  pppppppuVar14 = &local_1e8;
  if (0xf < uVar1) {
    uVar11 = uVar1 | 0xf;
    if (uVar11 < 0x8000000000000000) {
      if (uVar11 < 0x16) {
        uVar11 = 0x16;
      }
      puVar2 = (undefined1 *)(uVar11 + 1);
      if (puVar2 == (undefined1 *)0x0) {
        pppppppuVar14 = (undefined8 *******)0x0;
        local_1e8 = pppppppuVar14;
      }
      else {
        if ((undefined1 *)0xfff < puVar2) {
          puVar7 = (undefined1 *)(uVar11 + 0x28);
          if (puVar7 <= puVar2) goto LAB_140450893;
          goto LAB_1404504d4;
        }
        pppppppuVar14 = (undefined8 *******)FUN_140e361a4((size_t)puVar2);
        local_1e8 = pppppppuVar14;
      }
    }
    else {
      uVar11 = 0x7fffffffffffffff;
      puVar7 = &DAT_8000000000000027;
LAB_1404504d4:
      ppppppuVar8 = (undefined8 ******)FUN_140e361a4((size_t)puVar7);
      if (ppppppuVar8 == (undefined8 ******)0x0) goto LAB_1404506f9;
      pppppppuVar14 = (undefined8 *******)((longlong)ppppppuVar8 + 0x27U & 0xffffffffffffffe0);
      pppppppuVar14[-1] = ppppppuVar8;
      local_1e8 = pppppppuVar14;
    }
  }
  local_1d8 = uVar1;
  uStack_1d0 = uVar11;
  memcpy(pppppppuVar14,ppppuVar10,sVar4);
  builtin_strncpy((char *)((longlong)pppppppuVar14 + sVar4),"gatekeeper.patte",0x10);
  *(undefined4 *)((longlong)pppppppuVar14 + sVar4 + 0x10) = 0x6b2e6e72;
  *(undefined2 *)((longlong)pppppppuVar14 + sVar4 + 0x14) = 0x7965;
  *(undefined1 *)((longlong)pppppppuVar14 + uVar1) = 0;
  if (0xf < uStack_190) {
    pppppppuVar14 = (undefined8 *******)local_1a8;
    if ((0xfff < uStack_190 + 1) &&
       (pppppppuVar14 = (undefined8 *******)local_1a8[-1],
       0x1f < (ulonglong)((longlong)local_1a8 + (-8 - (longlong)pppppppuVar14))))
    goto LAB_1404506f9;
    thunk_FUN_140e3676c(pppppppuVar14);
  }
  puVar3 = local_210;
  local_1a8 = local_1e8;
  uStack_1a0 = uStack_1e0;
  local_198 = local_1d8;
  uStack_190 = uStack_1d0;
  local_220 = 0;
  cVar5 = (**(code **)(*(longlong *)*local_210 + 0x18))
                    ((longlong *)*local_210,&local_1a8,&local_220);
  sVar4 = local_1b8;
  if ((cVar5 == '\0') || (local_220 == 0)) {
    if (0x7fffffffffffffff - local_1b8 < 0x17) {
LAB_14045088d:
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    ppppuVar10 = &local_1c8;
    if (0xf < local_1b0) {
      ppppuVar10 = (undefined8 ****)local_1c8;
    }
    local_1e8 = (undefined8 *******)0x0;
    uStack_1e0 = 0;
    uVar1 = local_1b8 + 0x17;
    pppppppuVar14 = &local_1e8;
    if (0xf < uVar1) {
      uVar15 = uVar1 | 0xf;
      if (uVar15 < 0x8000000000000000) {
        if (uVar15 < 0x16) {
          uVar15 = 0x16;
        }
        puVar2 = (undefined1 *)(uVar15 + 1);
        if (puVar2 == (undefined1 *)0x0) {
          pppppppuVar14 = (undefined8 *******)0x0;
          local_1e8 = pppppppuVar14;
        }
        else {
          if ((undefined1 *)0xfff < puVar2) {
            puVar7 = (undefined1 *)(uVar15 + 0x28);
            if (puVar7 <= puVar2) {
LAB_140450893:
              uStack_1e0 = 0;
              local_1e8 = (undefined8 ******)0x0;
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_140450622;
          }
          pppppppuVar14 = (undefined8 *******)FUN_140e361a4((size_t)puVar2);
          local_1e8 = pppppppuVar14;
        }
      }
      else {
        uVar15 = 0x7fffffffffffffff;
        puVar7 = &DAT_8000000000000027;
LAB_140450622:
        ppppppuVar8 = (undefined8 ******)FUN_140e361a4((size_t)puVar7);
        if (ppppppuVar8 == (undefined8 ******)0x0) goto LAB_1404506f9;
        pppppppuVar14 = (undefined8 *******)((longlong)ppppppuVar8 + 0x27U & 0xffffffffffffffe0);
        pppppppuVar14[-1] = ppppppuVar8;
        local_1e8 = pppppppuVar14;
      }
    }
    local_1d8 = uVar1;
    uStack_1d0 = uVar15;
    memcpy(pppppppuVar14,ppppuVar10,sVar4);
    builtin_strncpy((char *)((longlong)pppppppuVar14 + sVar4),"gatekeeper.passw",0x10);
    *(undefined4 *)((longlong)pppppppuVar14 + sVar4 + 0x10) = 0x2e64726f;
    *(undefined2 *)((longlong)pppppppuVar14 + sVar4 + 0x14) = 0x656b;
    *(undefined1 *)((longlong)pppppppuVar14 + sVar4 + 0x16) = 0x79;
    *(undefined1 *)((longlong)pppppppuVar14 + uVar1) = 0;
    if (0xf < uStack_190) {
      pppppppuVar14 = (undefined8 *******)local_1a8;
      if ((0xfff < uStack_190 + 1) &&
         (pppppppuVar14 = (undefined8 *******)local_1a8[-1],
         0x1f < (ulonglong)((longlong)local_1a8 + (-8 - (longlong)pppppppuVar14)))) {
LAB_1404506f9:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar14);
    }
    local_1a8 = local_1e8;
    uStack_1a0 = uStack_1e0;
    local_198 = local_1d8;
    uStack_190 = uStack_1d0;
    local_220 = 0;
    plVar9 = &local_220;
    cVar5 = (**(code **)(*(longlong *)*puVar3 + 0x18))((longlong *)*puVar3,&local_1a8);
    if ((cVar5 != '\0') && (local_220 != 0)) {
      iVar6 = 6;
      goto LAB_140450743;
    }
    plVar16 = (longlong *)*puVar3;
    pcVar13 = *(code **)(*plVar16 + 8);
    plVar9 = FUN_140482120((longlong *)&local_1e8,"Failed finding non-synthetic password file",
                           plVar9,param_4);
  }
  else {
    iVar6 = 8;
LAB_140450743:
    param_2[1] = iVar6;
    cVar5 = (**(code **)(*(longlong *)*puVar3 + 0x10))((longlong *)*puVar3,&local_1a8,param_2 + 4);
    if ((cVar5 != '\0') && (*(longlong *)(param_2 + 8) != 0)) {
      *(undefined1 *)(param_2 + 2) = 0;
      *param_2 = local_218;
      uVar12 = 1;
      goto LAB_1404507cb;
    }
    plVar16 = (longlong *)*puVar3;
    pcVar13 = *(code **)(*plVar16 + 8);
    pppppppuVar14 = &local_1a8;
    if (0xf < uStack_190) {
      pppppppuVar14 = (undefined8 *******)local_1a8;
    }
    plVar9 = FUN_140482120((longlong *)&local_1e8,"Failed reading non-synthetic password file: %s",
                           pppppppuVar14,param_4);
  }
  (*pcVar13)(plVar16,3,plVar9);
  uVar12 = 0;
LAB_1404507cb:
  if (0xf < uStack_190) {
    pppppppuVar14 = (undefined8 *******)local_1a8;
    if ((0xfff < uStack_190 + 1) &&
       (pppppppuVar14 = (undefined8 *******)local_1a8[-1],
       0x1f < (ulonglong)((longlong)local_1a8 + (-8 - (longlong)pppppppuVar14)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar14);
  }
  local_198 = 0;
  uStack_190 = 0xf;
  local_1a8 = (undefined8 ******)((ulonglong)local_1a8 & 0xffffffffffffff00);
  if (0xf < local_1b0) {
    ppppuVar10 = (undefined8 ****)local_1c8;
    if ((0xfff < local_1b0 + 1) &&
       (ppppuVar10 = (undefined8 ****)local_1c8[-1],
       0x1f < (ulonglong)((longlong)local_1c8 + (-8 - (longlong)ppppuVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar10);
  }
  return uVar12;
}

/* [VA: 0x1404508a0 | MOBILeditForensic.exe.c:714080] */
undefined8
FUN_1404508a0(undefined8 *param_1,undefined8 ****param_2,ulonglong param_3,undefined8 ****param_4)

{
  longlong lVar1;
  undefined8 uVar2;
  longlong *plVar3;
  char *pcVar4;
  code *pcVar5;
  undefined8 ****ppppuVar6;
  longlong *plVar7;
  undefined8 ****ppppuVar8;
  longlong local_28 [4];
  
  ppppuVar6 = (undefined8 ****)(param_3 & 0xffffffff);
  lVar1 = FUN_14044db20(param_1,(uint)param_3,param_3,param_4);
  if (lVar1 != 0) {
    ppppuVar8 = param_2;
    param_4 = ppppuVar6;
    uVar2 = FUN_140451040(param_1,lVar1,(undefined4 *)param_2,ppppuVar6);
    if ((char)uVar2 != '\0') {
      plVar7 = (longlong *)*param_1;
      pcVar4 = "Using synthetic password";
      pcVar5 = *(code **)(*plVar7 + 8);
      ppppuVar6 = ppppuVar8;
      goto LAB_1404508f0;
    }
  }
  uVar2 = FUN_1404501c0(param_1,(int *)param_2,(uint)param_3,param_4);
  plVar7 = (longlong *)*param_1;
  pcVar5 = *(code **)(*plVar7 + 8);
  if ((char)uVar2 == '\0') {
    plVar3 = FUN_140482120(local_28,"Password data not found, trying default password",ppppuVar6,
                           param_4);
    uVar2 = (*pcVar5)(plVar7,1,plVar3);
    *(undefined4 *)((longlong)param_2 + 4) = 0;
    return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
  }
  pcVar4 = "Using non-synthetic password";
LAB_1404508f0:
  plVar3 = FUN_140482120(local_28,pcVar4,ppppuVar6,param_4);
  uVar2 = (*pcVar5)(plVar7,1,plVar3);
  return CONCAT71((int7)((ulonglong)uVar2 >> 8),1);
}

/* [VA: 0x140450970 | MOBILeditForensic.exe.c:714127] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_140450970(undefined8 *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined1 *puVar1;
  code *pcVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  void *pvVar5;
  undefined8 *puVar6;
  undefined8 ***_Size;
  int iVar7;
  longlong *plVar8;
  undefined8 *****pppppuVar9;
  undefined1 *puVar10;
  undefined8 ****ppppuVar11;
  void *pvVar12;
  undefined8 *_Buf1;
  undefined8 *puVar13;
  undefined8 *****_Dst;
  ulonglong uVar14;
  char *pcVar15;
  undefined1 auStackY_138 [32];
  byte local_108;
  undefined8 *local_e8;
  undefined8 *puStack_e0;
  undefined8 local_d8;
  undefined8 *local_d0;
  undefined8 ****local_c8;
  longlong lStack_c0;
  ulonglong local_b8;
  ulonglong uStack_b0;
  undefined8 ****local_a8;
  undefined8 ***pppuStack_a0;
  undefined8 ***local_98;
  undefined8 ***pppuStack_90;
  char *local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined1 local_68;
  undefined7 uStack_67;
  undefined8 local_58;
  ulonglong uStack_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_138;
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  uVar14 = 0xf;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  pcVar15 = (char *)((longlong)&local_78 + 5);
  do {
    pcVar15 = pcVar15 + -1;
    uVar3 = (param_3 & 0xffffffff) / 10;
    *pcVar15 = (char)param_3 + (char)uVar3 * -10 + '0';
    param_3 = uVar3;
  } while ((int)uVar3 != 0);
  local_d0 = param_2;
  FUN_14041c8a0((undefined8 *)&local_68,pcVar15,(void *)((longlong)&local_78 + 5));
  plVar8 = FUN_140443a30((undefined8 *)&local_68,0,"/data/system/users/",0x13);
  local_c8 = (undefined8 ****)*plVar8;
  lStack_c0 = plVar8[1];
  uVar3 = plVar8[2];
  uStack_b0 = plVar8[3];
  plVar8[2] = 0;
  plVar8[3] = 0xf;
  *(undefined1 *)plVar8 = 0;
  if (uStack_b0 == uVar3) {
    local_b8 = uVar3;
    pppppuVar9 = (undefined8 *****)FUN_140305a70(&local_c8,1,(ulonglong)local_108,&DAT_1419069d8,1);
  }
  else {
    local_b8 = uVar3 + 1;
    pppppuVar9 = &local_c8;
    if (0xf < uStack_b0) {
      pppppuVar9 = (undefined8 *****)local_c8;
    }
    *(undefined2 *)((longlong)pppppuVar9 + uVar3) = 0x2f;
    pppppuVar9 = &local_c8;
  }
  local_a8 = (undefined8 ****)0x0;
  pppuStack_a0 = (undefined8 ***)0x0;
  local_98 = (undefined8 ***)0x0;
  pppuStack_90 = (undefined8 ***)0x0;
  local_a8 = *pppppuVar9;
  pppuStack_a0 = pppppuVar9[1];
  local_98 = pppppuVar9[2];
  pppuStack_90 = pppppuVar9[3];
  pppppuVar9[2] = (undefined8 ****)0x0;
  pppppuVar9[3] = (undefined8 ****)0xf;
  *(undefined1 *)pppppuVar9 = 0;
  if (0xf < uStack_b0) {
    pppppuVar9 = (undefined8 *****)local_c8;
    if ((0xfff < uStack_b0 + 1) &&
       (pppppuVar9 = (undefined8 *****)local_c8[-1],
       0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pppppuVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppuVar9);
  }
  local_b8 = 0;
  uStack_b0 = 0xf;
  local_c8 = (undefined8 ****)((ulonglong)local_c8 & 0xffffffffffffff00);
  if (0xf < uStack_50) {
    pvVar5 = (void *)CONCAT71(uStack_67,local_68);
    pvVar12 = pvVar5;
    if ((0xfff < uStack_50 + 1) &&
       (pvVar12 = *(void **)((longlong)pvVar5 + -8),
       0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  local_58 = 0;
  uStack_50 = 0xf;
  local_68 = 0;
  local_88 = (char *)0x0;
  uStack_80 = 0;
  pcVar15 = (char *)FUN_140e361a4(0x20);
  local_78 = 0x16;
  local_70 = 0x1f;
  builtin_strncpy(pcVar15,"gatekeeper.profile.key",0x17);
  local_e8 = (undefined8 *)0x0;
  puStack_e0 = (undefined8 *)0x0;
  local_d8 = 0;
  local_88 = pcVar15;
  (**(code **)(*(longlong *)*param_1 + 0x20))((longlong *)*param_1,&local_a8,&local_e8);
  puVar6 = puStack_e0;
  puVar13 = local_e8;
  do {
    if (puVar13 == puVar6) {
LAB_140450db7:
      FUN_14030e8b0((longlong *)&local_e8);
      thunk_FUN_140e3676c(pcVar15);
      if ((undefined8 ****)0xf < pppuStack_90) {
        pppppuVar9 = (undefined8 *****)local_a8;
        if ((0xfff < (longlong)pppuStack_90 + 1U) &&
           (pppppuVar9 = (undefined8 *****)local_a8[-1],
           0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)pppppuVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppuVar9);
      }
      return param_2;
    }
    _Buf1 = puVar13;
    if (0xf < (ulonglong)puVar13[3]) {
      _Buf1 = (undefined8 *)*puVar13;
    }
    if ((puVar13[2] == 0x16) && (iVar7 = memcmp(_Buf1,pcVar15,0x16), _Size = local_98, iVar7 == 0))
    {
      plVar8 = (longlong *)*param_1;
      pcVar2 = *(code **)(*plVar8 + 0x10);
      if (0x7fffffffffffffffU - (longlong)local_98 < 0x16) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      pppppuVar9 = &local_a8;
      if ((undefined8 ****)0xf < pppuStack_90) {
        pppppuVar9 = (undefined8 *****)local_a8;
      }
      local_c8 = (undefined8 *****)0x0;
      lStack_c0 = 0;
      local_b8 = 0;
      uStack_b0 = 0;
      uVar3 = (longlong)local_98 + 0x16;
      _Dst = &local_c8;
      if (0xf < uVar3) {
        uVar14 = uVar3 | 0xf;
        if (uVar14 < 0x8000000000000000) {
          if (uVar14 < 0x16) {
            uVar14 = 0x16;
          }
          puVar1 = (undefined1 *)(uVar14 + 1);
          if (puVar1 == (undefined1 *)0x0) {
            _Dst = (undefined8 *****)0x0;
            local_c8 = _Dst;
          }
          else {
            if ((undefined1 *)0xfff < puVar1) {
              puVar10 = (undefined1 *)(uVar14 + 0x28);
              if (puVar10 <= puVar1) {
                    // WARNING: Subroutine does not return
                FUN_1400eab20();
              }
              goto LAB_140450cc4;
            }
            _Dst = (undefined8 *****)FUN_140e361a4((size_t)puVar1);
            local_c8 = _Dst;
          }
        }
        else {
          uVar14 = 0x7fffffffffffffff;
          puVar10 = &DAT_8000000000000027;
LAB_140450cc4:
          ppppuVar11 = (undefined8 ****)FUN_140e361a4((size_t)puVar10);
          if (ppppuVar11 == (undefined8 ****)0x0) goto LAB_140450daa;
          _Dst = (undefined8 *****)((longlong)ppppuVar11 + 0x27U & 0xffffffffffffffe0);
          _Dst[-1] = ppppuVar11;
          local_c8 = _Dst;
        }
      }
      local_b8 = uVar3;
      uStack_b0 = uVar14;
      memcpy(_Dst,pppppuVar9,(size_t)_Size);
      uVar4 = *(undefined8 *)(pcVar15 + 8);
      *(undefined8 *)((longlong)_Dst + (longlong)_Size) = *(undefined8 *)pcVar15;
      ((undefined8 *)((longlong)_Dst + (longlong)_Size))[1] = uVar4;
      *(undefined4 *)((longlong)_Dst + (longlong)(_Size + 2)) = *(undefined4 *)(pcVar15 + 0x10);
      *(undefined2 *)((longlong)_Dst + (longlong)_Size + 0x14) = *(undefined2 *)(pcVar15 + 0x14);
      *(undefined1 *)((longlong)_Dst + uVar3) = 0;
      (*pcVar2)(plVar8,&local_c8,param_2);
      if (0xf < uStack_b0) {
        pppppuVar9 = (undefined8 *****)local_c8;
        if ((0xfff < uStack_b0 + 1) &&
           (pppppuVar9 = (undefined8 *****)local_c8[-1],
           0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pppppuVar9)))) {
LAB_140450daa:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppuVar9);
      }
      goto LAB_140450db7;
    }
    puVar13 = puVar13 + 4;
  } while( true );
}

/* [VA: 0x140450e50 | MOBILeditForensic.exe.c:714365] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8
FUN_140450e50(undefined8 *param_1,undefined8 *param_2,undefined1 (*param_3) [32],longlong *param_4,
             longlong *param_5,longlong *param_6)

{
  size_t sVar1;
  longlong *plVar2;
  code *pcVar3;
  char cVar4;
  longlong *plVar5;
  undefined8 ****ppppuVar6;
  undefined8 uVar7;
  ulonglong uVar8;
  undefined8 ****ppppuVar9;
  undefined1 auStack_d8 [32];
  undefined1 local_b8;
  undefined1 local_b7 [7];
  undefined8 ***local_b0;
  undefined8 ***local_a8;
  longlong *local_a0;
  longlong local_98 [4];
  undefined8 ***local_78;
  undefined8 uStack_70;
  longlong local_68;
  ulonglong local_60;
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStack_d8;
  uStack_70 = 0;
  local_68 = 0;
  local_60 = 0xf;
  local_78 = (undefined8 ****)0x0;
  ppppuVar9 = &local_78;
  local_a0 = param_4;
  cVar4 = (**(code **)(*(longlong *)*param_1 + 0x10))();
  if ((cVar4 == '\0') || (local_68 == 0)) {
    plVar2 = (longlong *)*param_1;
    pcVar3 = *(code **)(*plVar2 + 8);
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (undefined8 *)*param_2;
    }
    plVar5 = FUN_140482120(local_98,"Cannot read file %s",param_2,param_4);
    (*pcVar3)(plVar2,3,plVar5);
    uVar7 = 0;
    uVar8 = local_60;
  }
  else {
    plVar2 = (longlong *)*param_1;
    pcVar3 = *(code **)(*plVar2 + 8);
    plVar5 = FUN_140482120(local_98,"Parsing synthetic password blob",ppppuVar9,param_4);
    (*pcVar3)(plVar2,0,plVar5);
    uVar8 = local_60;
    ppppuVar9 = &local_78;
    if (0xf < local_60) {
      ppppuVar9 = (undefined8 ****)local_78;
    }
    ppppuVar9 = (undefined8 ****)((longlong)ppppuVar9 + local_68);
    ppppuVar6 = &local_78;
    if (0xf < local_60) {
      ppppuVar6 = (undefined8 ****)local_78;
    }
    sVar1 = local_68 - 0x1e;
    local_b0 = ppppuVar6;
    local_a8 = ppppuVar9;
    if ((undefined8 ****)((longlong)ppppuVar6 + 1U) <= ppppuVar9) {
      (*param_3)[0] = *(undefined1 *)ppppuVar6;
      FUN_140e33af0(param_3,(undefined1 (*) [32])(*param_3 + 1));
      if ((undefined8 ****)((longlong)ppppuVar6 + 2U) <= ppppuVar9) {
        local_b8 = *(undefined1 *)((longlong)ppppuVar6 + 1U);
        local_b0 = (undefined8 ****)((longlong)ppppuVar6 + 2U);
        FUN_140e33af0((undefined1 (*) [32])&local_b8,(undefined1 (*) [32])local_b7);
        uVar7 = FUN_14044bff0((longlong *)&local_b0,local_a0,0xc);
        uVar8 = local_60;
        if ((((char)uVar7 != '\0') &&
            (uVar7 = FUN_14044bff0((longlong *)&local_b0,param_5,sVar1), uVar8 = local_60,
            (char)uVar7 != '\0')) &&
           (uVar7 = FUN_14044bff0((longlong *)&local_b0,param_6,0x10), uVar8 = local_60,
           (char)uVar7 != '\0')) {
          uVar7 = 1;
          goto LAB_140450fdf;
        }
      }
    }
    uVar7 = 0;
  }
LAB_140450fdf:
  if (0xf < uVar8) {
    ppppuVar9 = (undefined8 ****)local_78;
    if ((0xfff < uVar8 + 1) &&
       (ppppuVar9 = (undefined8 ****)local_78[-1],
       (undefined1 *)0x1f < (undefined1 *)((longlong)local_78 + (-8 - (longlong)ppppuVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar9);
  }
  return uVar7;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFileBased::loadSyntheticPasswordFiles (VA: 0x140451040)
 * Original Unit : Android FBE module
 * Source Line   : MOBILeditForensic.exe.c:714468
 * REA Evidence  : ev_e8f52adc7c998acf534a5b7b53c2e170380298e98cd2d69145b40d1c05d1e012
 * Role          : Loads /data/system_de/{uid}/spblob/{handle}.pwd/.spblob/.secdis (and detects hardware SE .weaver block)
 * ========================================================================== */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8
FUN_140451040(undefined8 *param_1,longlong param_2,undefined4 *param_3,undefined8 param_4)

{
  undefined1 *puVar1;
  void *pvVar2;
  bool bVar3;
  longlong lVar4;
  char cVar5;
  longlong *plVar6;
  undefined8 ***pppuVar7;
  undefined8 uVar8;
  undefined1 *puVar9;
  undefined8 ****ppppuVar10;
  longlong *plVar11;
  undefined8 **ppuVar12;
  ulonglong *puVar13;
  void *pvVar14;
  ulonglong uVar15;
  code *pcVar16;
  undefined8 ****ppppuVar17;
  size_t sVar18;
  undefined1 auStackY_418 [32];
  byte local_3d8;
  code *local_3b8;
  undefined8 uStack_3b0;
  longlong local_3a8 [4];
  undefined8 *local_388 [2];
  code *local_378;
  ulonglong local_370;
  undefined8 ***local_368 [2];
  size_t local_358;
  ulonglong local_350;
  undefined8 ***local_348;
  code **ppcStack_340;
  longlong local_338;
  ulonglong uStack_330;
  code *local_328;
  longlong local_320;
  void *local_318;
  longlong lStack_310;
  longlong local_308;
  ulonglong uStack_300;
  undefined8 ***local_2f8;
  undefined8 uStack_2f0;
  code *local_2e8;
  ulonglong uStack_2e0;
  undefined8 ***local_2d8;
  undefined8 uStack_2d0;
  code *local_2c8;
  ulonglong uStack_2c0;
  undefined8 ***local_2b8;
  undefined8 uStack_2b0;
  code *local_2a8;
  ulonglong uStack_2a0;
  void *local_298;
  undefined8 uStack_290;
  longlong local_288;
  ulonglong local_280;
  undefined8 ***local_278;
  undefined8 **ppuStack_270;
  undefined8 **local_268;
  undefined8 **ppuStack_260;
  ulonglong local_258 [4];
  undefined8 **local_238;
  undefined8 **ppuStack_230;
  undefined8 **local_228;
  undefined8 **ppuStack_220;
  undefined8 **local_218;
  undefined8 **ppuStack_210;
  undefined8 **local_208;
  undefined8 **ppuStack_200;
  void *local_1f8;
  longlong lStack_1f0;
  longlong local_1e8;
  ulonglong uStack_1e0;
  void *local_1d8 [3];
  ulonglong local_1c0;
  void *local_1b8 [3];
  ulonglong local_1a0;
  void *local_198 [3];
  ulonglong local_180;
  undefined4 local_178;
  undefined4 local_174;
  undefined8 local_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 local_140;
  undefined8 local_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 local_100;
  undefined8 local_f8;
  undefined8 local_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 local_68;
  ulonglong local_58;
  size_t sVar19;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_418;
  local_178 = 0;
  local_174 = 0xe;
  local_170 = 0;
  uStack_160 = 0;
  local_158 = 0;
  uStack_150 = 0xf;
  local_168 = 0;
  local_148 = 0;
  local_140 = 0;
  local_138 = 0;
  uStack_128 = 0;
  local_120 = 0;
  local_118 = 0xf;
  local_130 = 0;
  uStack_108 = 0;
  local_100 = 0;
  local_f8 = 0xf;
  local_110 = 0;
  local_f0 = 0;
  uStack_e0 = 0;
  local_d8 = 0;
  uStack_d0 = 0xf;
  local_e8 = 0;
  local_c8 = 0;
  uStack_b8 = 0;
  local_b0 = 0;
  local_a8 = 0xf;
  local_c0 = 0;
  uStack_98 = 0;
  local_90 = 0;
  local_88 = 0xf;
  local_a0 = 0;
  uStack_78 = 0;
  local_70 = 0;
  local_68 = 0xf;
  local_80 = 0;
  uVar8 = param_4;
  FUN_14044bbc0(param_3,&local_178);
  FUN_1403eac00((longlong)&local_178);
  *(longlong *)(param_3 + 0x22) = param_2;
  *(undefined1 *)(param_3 + 2) = 1;
  *param_3 = (int)param_4;
  local_320 = CONCAT44(local_320._4_4_,(int)param_4);
  local_328 = (code *)0x2000000000000000;
  ppcStack_340 = &local_328;
  local_348 = (undefined8 ***)0x1;
  local_3b8 = (code *)0x141cf1b08;
  uStack_3b0 = 0x1a;
  ppppuVar10 = &local_348;
  FUN_140433830(local_368,(longlong *)&local_3b8,(ulonglong *)ppppuVar10);
  if (param_2 == 0) {
    plVar11 = (longlong *)*param_1;
    pcVar16 = *(code **)(*plVar11 + 8);
    plVar6 = FUN_140482120((longlong *)local_1d8,"Cannot find synthetic password data",ppppuVar10,
                           uVar8);
    (*pcVar16)(plVar11,3,plVar6);
    uVar8 = 0;
    goto LAB_14045203e;
  }
  local_328 = (code *)0x4000000000000000;
  ppcStack_340 = &local_328;
  local_348 = (undefined8 ***)0x1;
  local_3b8 = (code *)&DAT_141cf1b50;
  uStack_3b0 = 7;
  local_320 = param_2;
  FUN_140433830(local_388,(longlong *)&local_3b8,(ulonglong *)&local_348);
  sVar19 = local_358;
  local_3b8 = local_378;
  if ((code *)(0x7fffffffffffffff - local_358) < local_378) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  ppppuVar10 = local_368;
  if (0xf < local_350) {
    ppppuVar10 = (undefined8 ****)local_368[0];
  }
  local_348 = (undefined8 ***)local_388;
  if (0xf < local_370) {
    local_348 = (undefined8 ***)CONCAT71(local_388[0]._1_7_,local_388[0]._0_1_);
  }
  local_2f8 = (undefined8 ****)0x0;
  uStack_2f0 = 0;
  local_2e8 = (code *)0x0;
  uStack_2e0 = 0;
  pcVar16 = local_378 + local_358;
  uVar15 = 0xf;
  ppppuVar17 = &local_2f8;
  if (&DAT_0000000f < pcVar16) {
    uVar15 = (ulonglong)pcVar16 | 0xf;
    if (uVar15 < 0x8000000000000000) {
      if (uVar15 < 0x16) {
        uVar15 = 0x16;
      }
      puVar1 = (undefined1 *)(uVar15 + 1);
      if (puVar1 == (undefined1 *)0x0) {
        ppppuVar17 = (undefined8 ****)0x0;
        local_2f8 = ppppuVar17;
      }
      else {
        if ((undefined1 *)0xfff < puVar1) {
          puVar9 = (undefined1 *)(uVar15 + 0x28);
          if (puVar9 <= puVar1) {
                    // WARNING: Subroutine does not return
            FUN_1400eab20();
          }
          goto LAB_140451344;
        }
        ppppuVar17 = (undefined8 ****)FUN_140e361a4((size_t)puVar1);
        local_2f8 = ppppuVar17;
      }
    }
    else {
      uVar15 = 0x7fffffffffffffff;
      puVar9 = &DAT_8000000000000027;
LAB_140451344:
      pppuVar7 = (undefined8 ***)FUN_140e361a4((size_t)puVar9);
      if (pppuVar7 == (undefined8 ***)0x0) goto LAB_140451523;
      ppppuVar17 = (undefined8 ****)((longlong)pppuVar7 + 0x27U & 0xffffffffffffffe0);
      ppppuVar17[-1] = pppuVar7;
      local_2f8 = ppppuVar17;
    }
  }
  local_2e8 = pcVar16;
  uStack_2e0 = uVar15;
  memcpy(ppppuVar17,ppppuVar10,sVar19);
  memcpy((void *)((longlong)ppppuVar17 + sVar19),local_348,(size_t)local_3b8);
  *(code *)((longlong)ppppuVar17 + (longlong)pcVar16) = (code)0x0;
  pcVar16 = local_2e8;
  if (uStack_2e0 - (longlong)local_2e8 < 4) {
    ppppuVar10 = (undefined8 ****)FUN_140305a70(&local_2f8,4,(ulonglong)local_3d8,&DAT_141cf1b58,4);
  }
  else {
    local_2e8 = local_2e8 + 4;
    ppppuVar10 = &local_2f8;
    if (0xf < uStack_2e0) {
      ppppuVar10 = (undefined8 ****)local_2f8;
    }
    *(undefined4 *)((longlong)ppppuVar10 + (longlong)pcVar16) = 0x6477702e;
    pcVar16[(longlong)ppppuVar10 + 4] = (code)0x0;
    ppppuVar10 = &local_2f8;
  }
  local_238 = (undefined8 **)0x0;
  ppuStack_230 = (undefined8 **)0x0;
  local_228 = (undefined8 **)0x0;
  ppuStack_220 = (undefined8 **)0x0;
  local_238 = *ppppuVar10;
  ppuStack_230 = ppppuVar10[1];
  local_228 = ppppuVar10[2];
  ppuStack_220 = ppppuVar10[3];
  ppppuVar10[2] = (undefined8 ***)0x0;
  ppppuVar10[3] = (undefined8 ***)0xf;
  *(undefined1 *)ppppuVar10 = 0;
  plVar11 = (longlong *)(param_3 + 0xc);
  uVar8 = FUN_1404520f0(param_1,&local_238,param_3 + 1,plVar11,(longlong *)(param_3 + 4),
                        (longlong *)(param_3 + 0x1a));
  if ((undefined8 ***)0xf < ppuStack_220) {
    pppuVar7 = (undefined8 ***)local_238;
    if ((0xfff < (longlong)ppuStack_220 + 1U) &&
       (pppuVar7 = (undefined8 ***)local_238[-1],
       0x1f < (ulonglong)((longlong)local_238 + (-8 - (longlong)pppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppuVar7);
  }
  local_228 = (undefined8 **)0x0;
  ppuStack_220 = (undefined8 **)0xf;
  local_238 = (undefined8 **)((ulonglong)local_238 & 0xffffffffffffff00);
  if (0xf < uStack_2e0) {
    ppppuVar10 = (undefined8 ****)local_2f8;
    if ((0xfff < uStack_2e0 + 1) &&
       (ppppuVar10 = (undefined8 ****)local_2f8[-1],
       0x1f < (ulonglong)((longlong)local_2f8 + (-8 - (longlong)ppppuVar10)))) {
LAB_140451523:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar10);
  }
  sVar19 = local_358;
  if ((char)uVar8 == '\0') {
    plVar6 = (longlong *)*param_1;
    local_328 = *(code **)(*plVar6 + 8);
    if ((code *)(0x7fffffffffffffff - local_358) < local_378) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    ppppuVar10 = local_368;
    if (0xf < local_350) {
      ppppuVar10 = (undefined8 ****)local_368[0];
    }
    local_348 = (undefined8 ***)local_388;
    if (0xf < local_370) {
      local_348 = (undefined8 ***)CONCAT71(local_388[0]._1_7_,local_388[0]._0_1_);
    }
    local_2d8 = (undefined8 ****)0x0;
    uStack_2d0 = 0;
    local_2c8 = (code *)0x0;
    uStack_2c0 = 0;
    pcVar16 = local_378 + local_358;
    uVar15 = 0xf;
    ppppuVar17 = &local_2d8;
    if (&DAT_0000000f < pcVar16) {
      uVar15 = (ulonglong)pcVar16 | 0xf;
      if (uVar15 < 0x8000000000000000) {
        if (uVar15 < 0x16) {
          uVar15 = 0x16;
        }
        puVar1 = (undefined1 *)(uVar15 + 1);
        if (puVar1 == (undefined1 *)0x0) {
          ppppuVar17 = (undefined8 ****)0x0;
          local_2d8 = ppppuVar17;
        }
        else {
          if ((undefined1 *)0xfff < puVar1) {
            puVar9 = (undefined1 *)(uVar15 + 0x28);
            if (puVar9 <= puVar1) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_1404515bf;
          }
          ppppuVar17 = (undefined8 ****)FUN_140e361a4((size_t)puVar1);
          local_2d8 = ppppuVar17;
        }
      }
      else {
        uVar15 = 0x7fffffffffffffff;
        puVar9 = &DAT_8000000000000027;
LAB_1404515bf:
        pppuVar7 = (undefined8 ***)FUN_140e361a4((size_t)puVar9);
        if (pppuVar7 == (undefined8 ***)0x0) goto LAB_1404517a4;
        ppppuVar17 = (undefined8 ****)((longlong)pppuVar7 + 0x27U & 0xffffffffffffffe0);
        ppppuVar17[-1] = pppuVar7;
        local_2d8 = ppppuVar17;
      }
    }
    local_2c8 = pcVar16;
    uStack_2c0 = uVar15;
    memcpy(ppppuVar17,ppppuVar10,local_358);
    memcpy((void *)(local_358 + (longlong)ppppuVar17),local_348,(size_t)local_378);
    *(code *)((longlong)ppppuVar17 + (longlong)pcVar16) = (code)0x0;
    pcVar16 = local_2c8;
    if (uStack_2c0 - (longlong)local_2c8 < 4) {
      plVar11 = (longlong *)&DAT_141cf1b58;
      ppppuVar10 = (undefined8 ****)
                   FUN_140305a70(&local_2d8,4,(ulonglong)local_3d8,&DAT_141cf1b58,4);
    }
    else {
      local_2c8 = local_2c8 + 4;
      ppppuVar10 = &local_2d8;
      if (0xf < uStack_2c0) {
        ppppuVar10 = (undefined8 ****)local_2d8;
      }
      *(undefined4 *)((longlong)ppppuVar10 + (longlong)pcVar16) = 0x6477702e;
      pcVar16[(longlong)ppppuVar10 + 4] = (code)0x0;
      ppppuVar10 = &local_2d8;
    }
    local_278 = (undefined8 ***)0x0;
    ppuStack_270 = (undefined8 **)0x0;
    local_268 = (undefined8 **)0x0;
    ppuStack_260 = (undefined8 **)0x0;
    local_278 = *ppppuVar10;
    ppuStack_270 = ppppuVar10[1];
    local_268 = ppppuVar10[2];
    ppuStack_260 = ppppuVar10[3];
    ppppuVar10[2] = (undefined8 ***)0x0;
    ppppuVar10[3] = (undefined8 ***)0xf;
    *(undefined1 *)ppppuVar10 = 0;
    ppppuVar10 = &local_278;
    if ((undefined8 ***)0xf < ppuStack_260) {
      ppppuVar10 = (undefined8 ****)local_278;
    }
    plVar11 = FUN_140482120(local_3a8,"Cannot read synthetic password struct: %s",ppppuVar10,plVar11
                           );
    (*local_328)(plVar6,3,plVar11);
    if ((undefined8 ***)0xf < ppuStack_260) {
      ppppuVar10 = (undefined8 ****)local_278;
      if ((0xfff < (longlong)ppuStack_260 + 1U) &&
         (ppppuVar10 = (undefined8 ****)local_278[-1],
         0x1f < (ulonglong)((longlong)local_278 + (-8 - (longlong)ppppuVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar10);
    }
    local_268 = (undefined8 **)0x0;
    ppuStack_260 = (undefined8 **)0xf;
    local_278 = (undefined8 ***)((ulonglong)local_278 & 0xffffffffffffff00);
    if (uStack_2c0 < 0x10) {
LAB_140451b8f:
      uVar8 = 0;
    }
    else {
      ppppuVar10 = (undefined8 ****)local_2d8;
      if ((0xfff < uStack_2c0 + 1) &&
         (ppppuVar10 = (undefined8 ****)local_2d8[-1],
         0x1f < (ulonglong)((longlong)local_2d8 + (-8 - (longlong)ppppuVar10)))) {
LAB_1404517a4:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar10);
      uVar8 = 0;
    }
  }
  else {
    local_328 = local_378;
    if ((code *)(0x7fffffffffffffff - local_358) < local_378) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    ppppuVar10 = local_368;
    if (0xf < local_350) {
      ppppuVar10 = (undefined8 ****)local_368[0];
    }
    local_348 = (undefined8 ***)local_388;
    if (0xf < local_370) {
      local_348 = (undefined8 ***)CONCAT71(local_388[0]._1_7_,local_388[0]._0_1_);
    }
    local_2b8 = (undefined8 ****)0x0;
    uStack_2b0 = 0;
    local_2a8 = (code *)0x0;
    uStack_2a0 = 0;
    pcVar16 = local_378 + local_358;
    uVar15 = 0xf;
    ppppuVar17 = &local_2b8;
    if (&DAT_0000000f < pcVar16) {
      uVar15 = (ulonglong)pcVar16 | 0xf;
      if (uVar15 < 0x8000000000000000) {
        if (uVar15 < 0x16) {
          uVar15 = 0x16;
        }
        puVar1 = (undefined1 *)(uVar15 + 1);
        if (puVar1 == (undefined1 *)0x0) {
          ppppuVar17 = (undefined8 ****)0x0;
          local_2b8 = ppppuVar17;
        }
        else {
          if ((undefined1 *)0xfff < puVar1) {
            puVar9 = (undefined1 *)(uVar15 + 0x28);
            if (puVar9 <= puVar1) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_140451839;
          }
          ppppuVar17 = (undefined8 ****)FUN_140e361a4((size_t)puVar1);
          local_2b8 = ppppuVar17;
        }
      }
      else {
        uVar15 = 0x7fffffffffffffff;
        puVar9 = &DAT_8000000000000027;
LAB_140451839:
        pppuVar7 = (undefined8 ***)FUN_140e361a4((size_t)puVar9);
        if (pppuVar7 == (undefined8 ***)0x0) goto LAB_140451a3e;
        ppppuVar17 = (undefined8 ****)((longlong)pppuVar7 + 0x27U & 0xffffffffffffffe0);
        ppppuVar17[-1] = pppuVar7;
        local_2b8 = ppppuVar17;
      }
    }
    local_2a8 = pcVar16;
    uStack_2a0 = uVar15;
    memcpy(ppppuVar17,ppppuVar10,sVar19);
    memcpy((void *)((longlong)ppppuVar17 + sVar19),local_348,(size_t)local_328);
    *(code *)((longlong)ppppuVar17 + (longlong)pcVar16) = (code)0x0;
    if (uStack_2a0 - (longlong)local_2a8 < 7) {
      ppppuVar10 = (undefined8 ****)FUN_140305a70(&local_2b8,7,(ulonglong)local_3d8,".spblob",7);
    }
    else {
      ppppuVar10 = &local_2b8;
      if (0xf < uStack_2a0) {
        ppppuVar10 = (undefined8 ****)local_2b8;
      }
      pcVar16 = (code *)((longlong)ppppuVar10 + (longlong)local_2a8);
      local_2a8 = local_2a8 + 7;
      memmove(pcVar16,".spblob",7);
      pcVar16[7] = (code)0x0;
      ppppuVar10 = &local_2b8;
    }
    local_218 = (undefined8 **)0x0;
    ppuStack_210 = (undefined8 **)0x0;
    local_208 = (undefined8 **)0x0;
    ppuStack_200 = (undefined8 **)0x0;
    local_218 = *ppppuVar10;
    ppuStack_210 = ppppuVar10[1];
    local_208 = ppppuVar10[2];
    ppuStack_200 = ppppuVar10[3];
    ppppuVar10[2] = (undefined8 ***)0x0;
    ppppuVar10[3] = (undefined8 ***)0xf;
    *(undefined1 *)ppppuVar10 = 0;
    uVar8 = FUN_140450e50(param_1,&local_218,(undefined1 (*) [32])(param_3 + 0x2c),
                          (longlong *)(param_3 + 0x2e),(longlong *)(param_3 + 0x36),
                          (longlong *)(param_3 + 0x3e));
    if ((undefined8 ***)0xf < ppuStack_200) {
      pppuVar7 = (undefined8 ***)local_218;
      if ((0xfff < (longlong)ppuStack_200 + 1U) &&
         (pppuVar7 = (undefined8 ***)local_218[-1],
         0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)pppuVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppuVar7);
    }
    local_208 = (undefined8 **)0x0;
    ppuStack_200 = (undefined8 **)0xf;
    local_218 = (undefined8 **)((ulonglong)local_218 & 0xffffffffffffff00);
    if (0xf < uStack_2a0) {
      ppppuVar10 = (undefined8 ****)local_2b8;
      if ((0xfff < uStack_2a0 + 1) &&
         (ppppuVar10 = (undefined8 ****)local_2b8[-1],
         0x1f < (ulonglong)((longlong)local_2b8 + (-8 - (longlong)ppppuVar10)))) {
LAB_140451a3e:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar10);
    }
    plVar11 = (longlong *)*param_1;
    if ((char)uVar8 == '\0') {
      pcVar16 = *(code **)(*plVar11 + 8);
      if ((code *)(0x7fffffffffffffff - local_358) < local_378) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      ppppuVar10 = local_368;
      if (0xf < local_350) {
        ppppuVar10 = (undefined8 ****)local_368[0];
      }
      ppuVar12 = local_388;
      if (0xf < local_370) {
        ppuVar12 = (undefined8 **)CONCAT71(local_388[0]._1_7_,local_388[0]._0_1_);
      }
      FUN_140434dc0(local_1b8,(ulonglong)local_3d8,local_368,ppppuVar10,local_358,ppuVar12,
                    (size_t)local_378);
      plVar6 = FUN_1403137b0((longlong *)local_1b8,".spblob",7);
      local_348 = (undefined8 ***)*plVar6;
      ppcStack_340 = (code **)plVar6[1];
      local_338 = plVar6[2];
      uStack_330 = plVar6[3];
      plVar6[2] = 0;
      plVar6[3] = 0xf;
      *(undefined1 *)plVar6 = 0;
      ppppuVar17 = &local_348;
      if (0xf < uStack_330) {
        ppppuVar17 = (undefined8 ****)local_348;
      }
      plVar6 = FUN_140482120((longlong *)local_258,"Cannot read synthetic password blob: %s",
                             ppppuVar17,ppppuVar10);
      (*pcVar16)(plVar11,3,plVar6);
      if (0xf < uStack_330) {
        ppppuVar10 = (undefined8 ****)local_348;
        if ((0xfff < uStack_330 + 1) &&
           (ppppuVar10 = (undefined8 ****)local_348[-1],
           0x1f < (ulonglong)((longlong)local_348 + (-8 - (longlong)ppppuVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar10);
      }
      local_338 = 0;
      uStack_330 = 0xf;
      local_348 = (undefined8 ***)((ulonglong)local_348 & 0xffffffffffffff00);
      if (0xf < local_1a0) {
        FUN_1400f47c0(local_1b8,local_1b8[0],local_1a0);
      }
      goto LAB_140451b8f;
    }
    uStack_290 = 0;
    local_288 = 0;
    local_280 = 0xf;
    local_298 = (void *)0x0;
    pcVar16 = *(code **)(*plVar11 + 0x10);
    if ((code *)(0x7fffffffffffffff - local_358) < local_378) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    ppppuVar10 = local_368;
    if (0xf < local_350) {
      ppppuVar10 = (undefined8 ****)local_368[0];
    }
    ppuVar12 = local_388;
    if (0xf < local_370) {
      ppuVar12 = (undefined8 **)CONCAT71(local_388[0]._1_7_,local_388[0]._0_1_);
    }
    FUN_140434dc0(local_198,(ulonglong)local_3d8,local_368,ppppuVar10,local_358,ppuVar12,
                  (size_t)local_378);
    plVar6 = FUN_1403137b0((longlong *)local_198,".secdis",7);
    local_1f8 = (void *)*plVar6;
    lStack_1f0 = plVar6[1];
    local_1e8 = plVar6[2];
    uStack_1e0 = plVar6[3];
    plVar6[2] = 0;
    plVar6[3] = 0xf;
    *(undefined1 *)plVar6 = 0;
    cVar5 = (*pcVar16)(plVar11,&local_1f8);
    if ((cVar5 == '\0') || (local_288 == 0)) {
      bVar3 = true;
    }
    else {
      bVar3 = false;
    }
    if (0xf < uStack_1e0) {
      pvVar14 = local_1f8;
      if ((0xfff < uStack_1e0 + 1) &&
         (pvVar14 = *(void **)((longlong)local_1f8 + -8),
         0x1f < (ulonglong)((longlong)local_1f8 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    local_1e8 = 0;
    uStack_1e0 = 0xf;
    local_1f8 = (void *)((ulonglong)local_1f8 & 0xffffffffffffff00);
    if (0xf < local_180) {
      FUN_1400f47c0(local_198,local_198[0],local_180);
    }
    plVar11 = (longlong *)*param_1;
    if (bVar3) {
      local_3b8 = (code *)0x0;
      pcVar16 = *(code **)(*plVar11 + 0x18);
      if ((code *)(0x7fffffffffffffff - local_358) < local_378) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      ppppuVar10 = local_368;
      if (0xf < local_350) {
        ppppuVar10 = (undefined8 ****)local_368[0];
      }
      ppuVar12 = local_388;
      if (0xf < local_370) {
        ppuVar12 = (undefined8 **)CONCAT71(local_388[0]._1_7_,local_388[0]._0_1_);
      }
      FUN_140434dc0(local_1d8,(ulonglong)local_3d8,local_368,ppppuVar10,local_358,ppuVar12,
                    (size_t)local_378);
      plVar6 = FUN_1403137b0((longlong *)local_1d8,".weaver",7);
      local_318 = (void *)*plVar6;
      lStack_310 = plVar6[1];
      local_308 = plVar6[2];
      uStack_300 = plVar6[3];
      plVar6[2] = 0;
      plVar6[3] = 0xf;
      *(undefined1 *)plVar6 = 0;
      cVar5 = (*pcVar16)(plVar11,&local_318);
      if ((cVar5 == '\0') || (local_3b8 == (code *)0x0)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      if (0xf < uStack_300) {
        pvVar14 = local_318;
        if ((0xfff < uStack_300 + 1) &&
           (pvVar14 = *(void **)((longlong)local_318 + -8),
           0x1f < (ulonglong)((longlong)local_318 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar14);
      }
      local_308 = 0;
      uStack_300 = 0xf;
      local_318 = (void *)((ulonglong)local_318 & 0xffffffffffffff00);
      if (0xf < local_1c0) {
        FUN_1400f47c0(local_1d8,local_1d8[0],local_1c0);
      }
      plVar11 = (longlong *)*param_1;
      pcVar16 = *(code **)(*plVar11 + 8);
      if (!bVar3) {
        plVar6 = FUN_140482120((longlong *)local_258,"Cannot read synthetic password secdis",
                               local_1c0,ppppuVar10);
        (*pcVar16)(plVar11,2,plVar6);
        goto LAB_140451f91;
      }
      plVar6 = FUN_140482120((longlong *)local_258,"Weaver synthetic password not supported",
                             local_1c0,ppppuVar10);
      (*pcVar16)(plVar11,3,plVar6);
      *(undefined1 *)((longlong)param_3 + 9) = 1;
      uVar8 = 0;
    }
    else {
      pcVar16 = *(code **)(*plVar11 + 8);
      plVar6 = FUN_140482120((longlong *)local_258,"Synthetic password - using secdis",local_180,
                             ppppuVar10);
      (*pcVar16)(plVar11,1,plVar6);
      local_318 = (void *)0x0;
      lStack_310 = 0;
      local_308 = 0;
      uStack_300 = 0;
      sVar19 = 0xffffffffffffffff;
      do {
        sVar18 = sVar19 + 1;
        lVar4 = sVar19 + 1;
        sVar19 = sVar18;
      } while ("secdiscardable-transform"[lVar4] != '\0');
      FUN_1400ff800(&local_318,"secdiscardable-transform",sVar18);
      puVar13 = FUN_14044ede0(param_1,local_258,&local_318,&local_298);
      FUN_14030e920((longlong *)(param_3 + 0x24),(longlong *)puVar13);
      FUN_1400f48a0((longlong *)local_258);
      if (0xf < uStack_300) {
        FUN_1400f47c0(&local_318,local_318,uStack_300);
      }
LAB_140451f91:
      uVar8 = 1;
    }
    if (0xf < local_280) {
      pvVar14 = local_298;
      if ((0xfff < local_280 + 1) &&
         (pvVar14 = *(void **)((longlong)local_298 + -8),
         0x1f < (ulonglong)((longlong)local_298 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    local_288 = 0;
    local_280 = 0xf;
    local_298 = (void *)((ulonglong)local_298 & 0xffffffffffffff00);
  }
  if (0xf < local_370) {
    pvVar2 = (void *)CONCAT71(local_388[0]._1_7_,local_388[0]._0_1_);
    pvVar14 = pvVar2;
    if ((0xfff < local_370 + 1) &&
       (pvVar14 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar14);
  }
  local_378 = (code *)0x0;
  local_370 = 0xf;
  local_388[0]._0_1_ = 0;
LAB_14045203e:
  if (0xf < local_350) {
    ppppuVar10 = (undefined8 ****)local_368[0];
    if ((0xfff < local_350 + 1) &&
       (ppppuVar10 = (undefined8 ****)local_368[0][-1],
       0x1f < (ulonglong)((longlong)local_368[0] + (-8 - (longlong)ppppuVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar10);
  }
  return uVar8;
}

/* [VA: 0x1404520f0 | MOBILeditForensic.exe.c:715243] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8
FUN_1404520f0(undefined8 *param_1,undefined8 *param_2,undefined4 *param_3,longlong *param_4,
             longlong *param_5,longlong *param_6)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  longlong *plVar4;
  byte ****ppppbVar5;
  undefined8 uVar6;
  size_t sVar7;
  longlong *plVar8;
  byte ****ppppbVar9;
  undefined1 auStack_c8 [32];
  byte local_a8;
  byte local_a7;
  byte local_a6;
  undefined1 local_a5;
  int local_a4;
  longlong *local_a0;
  byte ***local_98;
  byte ***local_90;
  int local_78;
  undefined1 local_74 [4];
  byte ***local_70;
  undefined8 uStack_68;
  longlong local_60;
  ulonglong local_58;
  ulonglong local_50;
  
  local_50 = DAT_143526600 ^ (ulonglong)auStack_c8;
  local_a0 = param_6;
  uStack_68 = 0;
  local_60 = 0;
  local_58 = 0xf;
  local_70 = (byte ***)0x0;
  ppppbVar9 = &local_70;
  plVar8 = param_4;
  cVar3 = (**(code **)(*(longlong *)*param_1 + 0x10))();
  if ((cVar3 == '\0') || (local_60 == 0)) {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (undefined8 *)*param_2;
    }
    plVar8 = FUN_140482120((longlong *)&local_98,
                           "Failed reading synthetic password data %s, defaulting to no password",
                           param_2,plVar8);
    (*pcVar2)(plVar1,2,plVar8);
    *param_3 = 0;
LAB_140452437:
    uVar6 = 1;
  }
  else {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar4 = FUN_140482120((longlong *)&local_98,"Parsing synthetic password data",ppppbVar9,plVar8)
    ;
    (*pcVar2)(plVar1,0);
    ppppbVar9 = &local_70;
    if (0xf < local_58) {
      ppppbVar9 = (byte ****)local_70;
    }
    ppppbVar9 = (byte ****)((longlong)ppppbVar9 + local_60);
    ppppbVar5 = &local_70;
    if (0xf < local_58) {
      ppppbVar5 = (byte ****)local_70;
    }
    local_98 = (byte ***)ppppbVar5;
    local_90 = (byte ***)ppppbVar9;
    if ((byte ****)((longlong)ppppbVar5 + 4U) <= ppppbVar9) {
      local_78 = *(int *)ppppbVar5;
      FUN_140e33af0((undefined1 (*) [32])&local_78,(undefined1 (*) [32])local_74);
      if ((byte ****)((longlong)ppppbVar5 + 5U) <= ppppbVar9) {
        local_a8 = *(byte *)((longlong)ppppbVar5 + 4U);
        FUN_140e33af0((undefined1 (*) [32])&local_a8,(undefined1 (*) [32])&local_a7);
        if ((byte ****)((longlong)ppppbVar5 + 6U) <= ppppbVar9) {
          local_a7 = *(byte *)((longlong)ppppbVar5 + 5U);
          FUN_140e33af0((undefined1 (*) [32])&local_a7,(undefined1 (*) [32])&local_a6);
          if ((byte ****)((longlong)ppppbVar5 + 7U) <= ppppbVar9) {
            local_a6 = *(byte *)((longlong)ppppbVar5 + 6U);
            FUN_140e33af0((undefined1 (*) [32])&local_a6,(undefined1 (*) [32])&local_a5);
            if ((byte ****)((longlong)ppppbVar5 + 0xbU) <= ppppbVar9) {
              local_a4 = *(int *)((longlong)ppppbVar5 + 7U);
              local_98 = (byte ***)((longlong)ppppbVar5 + 0xbU);
              FUN_140e33af0((undefined1 (*) [32])&local_a4,(undefined1 (*) [32])&local_a0);
              plVar4 = (longlong *)(longlong)local_a4;
              uVar6 = FUN_14044bff0((longlong *)&local_98,param_4 + 3,(size_t)plVar4);
              ppppbVar9 = (byte ****)local_90;
              if ((char)uVar6 != '\0') {
                ppppbVar5 = (byte ****)((longlong)local_98 + 4);
                if (local_90 < ppppbVar5) {
                  plVar1 = (longlong *)*param_1;
                  pcVar2 = *(code **)(*plVar1 + 8);
                  plVar8 = FUN_140482120((longlong *)&local_98,
                                         "Cannot load password data - missing handle",plVar4,plVar8)
                  ;
                  (*pcVar2)(plVar1,3,plVar8);
                  uVar6 = 0;
                  goto LAB_140452439;
                }
                local_a4 = *(int *)local_98;
                local_98 = (byte ***)ppppbVar5;
                FUN_140e33af0((undefined1 (*) [32])&local_a4,(undefined1 (*) [32])&local_a0);
                sVar7 = (size_t)local_a4;
                if ((0 < local_a4) &&
                   (uVar6 = FUN_14044bff0((longlong *)&local_98,param_5,sVar7),
                   ppppbVar9 = (byte ****)local_90, ppppbVar5 = (byte ****)local_98,
                   (char)uVar6 == '\0')) {
                  plVar1 = (longlong *)*param_1;
                  pcVar2 = *(code **)(*plVar1 + 8);
                  plVar8 = FUN_140482120((longlong *)&local_98,
                                         "Cannot load password data - handle content",sVar7,plVar8);
                  (*pcVar2)(plVar1,3,plVar8);
                  uVar6 = 0;
                  goto LAB_140452439;
                }
                sVar7 = (longlong)ppppbVar9 - (longlong)ppppbVar5;
                FUN_14044bff0((longlong *)&local_98,local_a0,sVar7);
                if (local_78 == -1) {
                  *param_3 = 0;
                }
                else if (local_78 == 1) {
                  *param_3 = 8;
                }
                else if (local_78 == 2) {
                  *param_3 = 6;
                }
                else if (local_78 == 3) {
                  *param_3 = 2;
                }
                else {
                  if (local_78 != 4) {
                    plVar1 = (longlong *)*param_1;
                    pcVar2 = *(code **)(*plVar1 + 8);
                    plVar8 = FUN_140482120((longlong *)&local_98,"Unknown password type",sVar7,
                                           plVar8);
                    (*pcVar2)(plVar1,3,plVar8);
                    uVar6 = 0;
                    goto LAB_140452439;
                  }
                  *param_3 = 4;
                }
                *param_4 = (longlong)(1 << (local_a8 & 0x1f));
                param_4[1] = (longlong)(1 << (local_a7 & 0x1f));
                param_4[2] = (longlong)(1 << (local_a6 & 0x1f));
                goto LAB_140452437;
              }
            }
          }
        }
      }
    }
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar8 = FUN_140482120((longlong *)&local_98,"Cannot load password data - content",plVar4,plVar8
                          );
    (*pcVar2)(plVar1,3,plVar8);
    uVar6 = 0;
  }
LAB_140452439:
  if (0xf < local_58) {
    ppppbVar9 = (byte ****)local_70;
    if ((0xfff < local_58 + 1) &&
       (ppppbVar9 = (byte ****)local_70[-1],
       (undefined1 *)0x1f < (undefined1 *)((longlong)local_70 + (-8 - (longlong)ppppbVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppbVar9);
  }
  return uVar6;
}

/* [VA: 0x1404524a0 | MOBILeditForensic.exe.c:715422] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling

undefined8 FUN_1404524a0(undefined8 *param_1,undefined8 *param_2,uint param_3,undefined8 *param_4)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  ulonglong _Size;
  void *pvVar3;
  char *pcVar4;
  size_t _Size_00;
  char cVar5;
  longlong *plVar6;
  undefined1 *puVar7;
  undefined8 ******ppppppuVar8;
  char *pcVar9;
  undefined8 uVar10;
  void *pvVar11;
  undefined8 *******pppppppuVar12;
  ulonglong uVar13;
  longlong *plVar14;
  code *pcVar15;
  undefined8 *******_Dst;
  undefined1 auStack_138 [32];
  uint local_118;
  longlong *local_110;
  longlong *plStack_108;
  longlong local_100;
  char *local_f8;
  longlong *plStack_f0;
  char *local_e8;
  undefined8 uStack_e0;
  undefined8 *local_d8;
  undefined8 *local_d0;
  char *local_c8;
  char *pcStack_c0;
  undefined8 local_b8;
  undefined8 *******local_b0;
  undefined8 uStack_a8;
  ulonglong local_a0;
  ulonglong local_98;
  undefined8 *******local_90 [2];
  size_t local_80;
  ulonglong local_78;
  longlong local_70;
  undefined8 local_68;
  undefined8 *local_60;
  undefined8 uStack_58;
  uint local_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_138;
  local_60 = param_4;
  if (0xf < (ulonglong)param_4[3]) {
    local_60 = (undefined8 *)*param_4;
  }
  uStack_58 = param_4[2];
  local_70 = -0x4000000000000000;
  local_68 = 0x2000000000000010;
  plStack_f0 = &local_70;
  local_f8 = (char *)0x2;
  local_e8 = "{}/ce/{}/";
  uStack_e0 = 9;
  local_118 = param_3;
  local_d8 = param_1;
  local_d0 = param_2;
  local_50 = param_3;
  FUN_140433830(local_90,(longlong *)&local_e8,(ulonglong *)&local_f8);
  local_c8 = (char *)0x0;
  pcStack_c0 = (char *)0x0;
  local_b8 = 0;
  cVar5 = (**(code **)(*(longlong *)*param_1 + 0x20))((longlong *)*param_1,local_90,&local_c8);
  if (cVar5 == '\0') {
    plVar14 = (longlong *)*param_1;
    pcVar15 = *(code **)(*plVar14 + 8);
    pppppppuVar12 = local_90;
    if (0xf < local_78) {
      pppppppuVar12 = local_90[0];
    }
    plVar6 = FUN_140482120((longlong *)&local_b0,"Unable to open ce key directory: %s",pppppppuVar12
                           ,param_4);
  }
  else {
    local_e8 = local_c8;
    local_f8 = pcStack_c0;
    if (local_c8 != pcStack_c0) {
      do {
        _Size_00 = local_80;
        _Size = *(ulonglong *)(local_e8 + 0x10);
        if (0x7fffffffffffffff - local_80 < _Size) {
                    // WARNING: Subroutine does not return
          FUN_1400e7ad0();
        }
        pppppppuVar12 = local_90;
        if (0xf < local_78) {
          pppppppuVar12 = local_90[0];
        }
        pcVar9 = local_e8;
        if (0xf < *(ulonglong *)(local_e8 + 0x18)) {
          pcVar9 = *(char **)local_e8;
        }
        local_b0 = (undefined8 *******)0x0;
        uStack_a8 = 0;
        local_a0 = 0;
        local_98 = 0;
        uVar2 = local_80 + _Size;
        uVar13 = 0xf;
        _Dst = &local_b0;
        if (0xf < uVar2) {
          uVar13 = uVar2 | 0xf;
          if (uVar13 < 0x8000000000000000) {
            if (uVar13 < 0x16) {
              uVar13 = 0x16;
            }
            puVar1 = (undefined1 *)(uVar13 + 1);
            if (puVar1 == (undefined1 *)0x0) {
              _Dst = (undefined8 *******)0x0;
              local_b0 = _Dst;
            }
            else {
              if ((undefined1 *)0xfff < puVar1) {
                puVar7 = (undefined1 *)(uVar13 + 0x28);
                if (puVar7 <= puVar1) {
                    // WARNING: Subroutine does not return
                  FUN_1400eab20();
                }
                goto LAB_14045268c;
              }
              _Dst = (undefined8 *******)FUN_140e361a4((size_t)puVar1);
              local_b0 = _Dst;
            }
          }
          else {
            uVar13 = 0x7fffffffffffffff;
            puVar7 = &DAT_8000000000000027;
LAB_14045268c:
            ppppppuVar8 = (undefined8 ******)FUN_140e361a4((size_t)puVar7);
            if (ppppppuVar8 == (undefined8 ******)0x0) goto LAB_140452adc;
            _Dst = (undefined8 *******)((longlong)ppppppuVar8 + 0x27U & 0xffffffffffffffe0);
            _Dst[-1] = ppppppuVar8;
            local_b0 = _Dst;
          }
        }
        local_a0 = uVar2;
        local_98 = uVar13;
        memcpy(_Dst,pppppppuVar12,_Size_00);
        memcpy((void *)((longlong)_Dst + _Size_00),pcVar9,_Size);
        param_1 = local_d8;
        pcVar4 = local_e8;
        *(undefined1 *)((longlong)_Dst + uVar2) = 0;
        local_110 = (longlong *)0x0;
        plStack_108 = (longlong *)0x0;
        local_100 = 0;
        pcVar9 = local_e8;
        if (0xf < *(ulonglong *)(local_e8 + 0x18)) {
          pcVar9 = *(char **)local_e8;
        }
        if (((*pcVar9 == 'c') &&
            (cVar5 = (**(code **)(*(longlong *)*local_d8 + 0x20))
                               ((longlong *)*local_d8,&local_b0,&local_110), cVar5 != '\0')) &&
           (local_110 != plStack_108)) {
          uVar10 = FUN_14044f980(param_1,local_d0,&local_b0);
          param_3 = local_118;
          plVar14 = (longlong *)*param_1;
          pcVar15 = *(code **)(*plVar14 + 8);
          if ((char)uVar10 != '\0') {
            plVar6 = FUN_140482120(&local_70,"Found ce key for user %d",(ulonglong)local_118,param_4
                                  );
            (*pcVar15)(plVar14,1,plVar6);
            plVar6 = plStack_108;
            plVar14 = local_110;
            if (local_110 != (longlong *)0x0) goto joined_r0x0001404529fe;
            goto LAB_140452a9a;
          }
          plVar6 = FUN_140482120(&local_70,"Failed to read ce key for user %d",(ulonglong)local_118,
                                 param_4);
          (*pcVar15)(plVar14,2,plVar6);
          plVar6 = plStack_108;
          plVar14 = local_110;
          if (local_110 != (longlong *)0x0) {
            for (; plVar14 != plVar6; plVar14 = plVar14 + 4) {
              if (0xf < (ulonglong)plVar14[3]) {
                pvVar3 = (void *)*plVar14;
                pvVar11 = pvVar3;
                if ((0xfff < plVar14[3] + 1U) &&
                   (pvVar11 = *(void **)((longlong)pvVar3 + -8),
                   0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar11))))
                goto LAB_140452ad5;
                thunk_FUN_140e3676c(pvVar11);
              }
              plVar14[2] = 0;
              plVar14[3] = 0xf;
              *(undefined1 *)plVar14 = 0;
            }
            plVar14 = local_110;
            if ((0xfff < (local_100 - (longlong)local_110 & 0xffffffffffffffe0U)) &&
               (plVar14 = (longlong *)local_110[-1],
               (undefined1 *)0x1f < (undefined1 *)((longlong)local_110 + (-8 - (longlong)plVar14))))
            goto LAB_140452ad5;
            thunk_FUN_140e3676c(plVar14);
            local_110 = (longlong *)0x0;
            plStack_108 = (longlong *)0x0;
            local_100 = 0;
          }
          if (0xf < local_98) {
            pppppppuVar12 = local_b0;
            if ((0xfff < local_98 + 1) &&
               (pppppppuVar12 = (undefined8 *******)local_b0[-1],
               0x1f < (ulonglong)((longlong)local_b0 + (-8 - (longlong)pppppppuVar12))))
            goto LAB_140452adc;
            thunk_FUN_140e3676c(pppppppuVar12);
          }
        }
        else {
          plVar14 = (longlong *)*param_1;
          pcVar15 = *(code **)(*plVar14 + 8);
          pcVar9 = pcVar4;
          if (0xf < *(ulonglong *)(pcVar4 + 0x18)) {
            pcVar9 = *(char **)pcVar4;
          }
          plVar6 = FUN_140482120(&local_70,"Skipping non-ce-key %s",pcVar9,param_4);
          (*pcVar15)(plVar14,0,plVar6);
          plVar6 = plStack_108;
          plVar14 = local_110;
          if (local_110 != (longlong *)0x0) {
            for (; plVar14 != plVar6; plVar14 = plVar14 + 4) {
              if (0xf < (ulonglong)plVar14[3]) {
                pvVar3 = (void *)*plVar14;
                pvVar11 = pvVar3;
                if ((0xfff < plVar14[3] + 1U) &&
                   (pvVar11 = *(void **)((longlong)pvVar3 + -8),
                   0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar11))))
                goto LAB_140452ad5;
                thunk_FUN_140e3676c(pvVar11);
              }
              plVar14[2] = 0;
              plVar14[3] = 0xf;
              *(undefined1 *)plVar14 = 0;
            }
            plVar14 = local_110;
            if ((0xfff < (local_100 - (longlong)local_110 & 0xffffffffffffffe0U)) &&
               (plVar14 = (longlong *)local_110[-1],
               (undefined1 *)0x1f < (undefined1 *)((longlong)local_110 + (-8 - (longlong)plVar14))))
            goto LAB_140452ad5;
            thunk_FUN_140e3676c(plVar14);
            local_110 = (longlong *)0x0;
            plStack_108 = (longlong *)0x0;
            local_100 = 0;
          }
          param_3 = local_118;
          if (0xf < local_98) {
            pppppppuVar12 = local_b0;
            if ((0xfff < local_98 + 1) &&
               (pppppppuVar12 = (undefined8 *******)local_b0[-1],
               0x1f < (ulonglong)((longlong)local_b0 + (-8 - (longlong)pppppppuVar12))))
            goto LAB_140452adc;
            thunk_FUN_140e3676c(pppppppuVar12);
            param_3 = local_118;
          }
        }
        local_e8 = pcVar4 + 0x20;
      } while (local_e8 != local_f8);
    }
    plVar14 = (longlong *)*param_1;
    pcVar15 = *(code **)(*plVar14 + 8);
    plVar6 = FUN_140482120(&local_70,"Failed to find ce key for user %d",(ulonglong)param_3,param_4)
    ;
  }
  (*pcVar15)(plVar14,3,plVar6);
  uVar10 = 0;
  goto LAB_140452b10;
joined_r0x0001404529fe:
  if (plVar14 == plVar6) goto LAB_140452a57;
  if (0xf < (ulonglong)plVar14[3]) {
    pvVar3 = (void *)*plVar14;
    pvVar11 = pvVar3;
    if ((0xfff < plVar14[3] + 1U) &&
       (pvVar11 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar11)))) goto LAB_140452ad5;
    thunk_FUN_140e3676c(pvVar11);
  }
  plVar14[2] = 0;
  plVar14[3] = 0xf;
  *(undefined1 *)plVar14 = 0;
  plVar14 = plVar14 + 4;
  goto joined_r0x0001404529fe;
LAB_140452a57:
  plVar14 = local_110;
  if ((0xfff < (local_100 - (longlong)local_110 & 0xffffffffffffffe0U)) &&
     (plVar14 = (longlong *)local_110[-1],
     (undefined1 *)0x1f < (undefined1 *)((longlong)local_110 + (-8 - (longlong)plVar14)))) {
LAB_140452ad5:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(plVar14);
  local_110 = (longlong *)0x0;
  plStack_108 = (longlong *)0x0;
  local_100 = 0;
LAB_140452a9a:
  if (0xf < local_98) {
    pppppppuVar12 = local_b0;
    if ((0xfff < local_98 + 1) &&
       (pppppppuVar12 = (undefined8 *******)local_b0[-1],
       0x1f < (ulonglong)((longlong)local_b0 + (-8 - (longlong)pppppppuVar12)))) {
LAB_140452adc:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar12);
  }
  uVar10 = 1;
LAB_140452b10:
  FUN_14030e8b0((longlong *)&local_c8);
  if (0xf < local_78) {
    pppppppuVar12 = local_90[0];
    if ((0xfff < local_78 + 1) &&
       (pppppppuVar12 = (undefined8 *******)local_90[0][-1],
       0x1f < (ulonglong)((longlong)local_90[0] + (-8 - (longlong)pppppppuVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar12);
  }
  return uVar10;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFileBased::decryptVoldUserKey (VA: 0x140452ba0)
 * Original Unit : Android FBE module
 * Source Line   : MOBILeditForensic.exe.c:715752
 * REA Evidence  : ev_80ff821205058680511289aecf87a1d86aa6681d58c0af5bc1c55ee92479a7cb
 * Role          : Unwraps /misc/vold/user_keys via Android secdiscardable SHA512 appId + AES-256-GCM (software SHA512 or TEE Keymaster)
 * ========================================================================== */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong *
FUN_140452ba0(undefined8 *param_1,ulonglong *param_2,longlong param_3,longlong param_4,
             undefined8 *******param_5)

{
  code *pcVar1;
  void *pvVar2;
  bool bVar3;
  char cVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  undefined8 *puVar10;
  ulonglong *puVar11;
  longlong *plVar12;
  char *pcVar13;
  void *pvVar14;
  undefined8 *******pppppppuVar15;
  void **ppvVar16;
  size_t sVar17;
  char **ppcVar19;
  undefined1 auStackY_1f8 [32];
  void *local_1b8;
  undefined8 local_1b0;
  ulonglong *local_1a8;
  undefined8 local_1a0;
  void *local_180;
  undefined8 uStack_178;
  undefined8 local_170;
  ulonglong uStack_168;
  void *local_160;
  ulonglong uStack_158;
  ulonglong local_150;
  ulonglong uStack_148;
  void *local_140 [2];
  longlong local_130;
  ulonglong local_128;
  undefined1 local_120;
  undefined7 uStack_11f;
  undefined8 local_110;
  ulonglong uStack_108;
  char *local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  ulonglong uStack_e8;
  undefined1 local_e0;
  undefined7 uStack_df;
  undefined8 local_d0;
  ulonglong uStack_c8;
  char local_b8 [8];
  undefined8 local_b0 [4];
  undefined8 ******local_90 [3];
  ulonglong local_78;
  ulonglong local_68;
  size_t sVar18;
  
  local_68 = DAT_143526600 ^ (ulonglong)auStackY_1f8;
  plVar5 = (longlong *)(param_3 + 0x40);
  pppppppuVar15 = param_5;
  local_1a8 = param_2;
  FUN_14044e0b0(param_1,local_140,param_5,plVar5,(undefined8 *)(param_3 + 0x60),
                (undefined8 *)(param_3 + 0x20));
  plVar12 = (longlong *)*param_1;
  if (local_130 == 0) {
    pcVar1 = *(code **)(*plVar12 + 8);
    plVar5 = FUN_140482120((longlong *)&local_120,"Failed generating app id",pppppppuVar15,plVar5);
    (*pcVar1)(plVar12,3,plVar5);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (local_128 < 0x10) {
      return param_2;
    }
    pvVar14 = local_140[0];
    if (local_128 + 1 < 0x1000) goto LAB_140452c92;
    pvVar14 = *(void **)((longlong)local_140[0] + -8);
    lVar6 = (longlong)local_140[0] - (longlong)pvVar14;
  }
  else {
    pcVar1 = *(code **)(*plVar12 + 8);
    plVar7 = FUN_1404814b0((longlong *)&local_120,(byte *)local_140,'\0');
    if (0xf < (ulonglong)plVar7[3]) {
      plVar7 = (longlong *)*plVar7;
    }
    plVar7 = FUN_140482120((longlong *)&local_e0,"Generated appID: %s",plVar7,plVar5);
    (*pcVar1)(plVar12,0,plVar7);
    if (0xf < uStack_108) {
      pvVar2 = (void *)CONCAT71(uStack_11f,local_120);
      pvVar14 = pvVar2;
      if ((0xfff < uStack_108 + 1) &&
         (pvVar14 = *(void **)((longlong)pvVar2 + -8),
         0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    local_1b8 = (void *)0x0;
    local_1b0 = 0;
    local_1b8 = (void *)FUN_140e361a4(0x58);
    *(void **)local_1b8 = local_1b8;
    *(void **)((longlong)local_1b8 + 8) = local_1b8;
    *(void **)((longlong)local_1b8 + 0x10) = local_1b8;
    *(undefined2 *)((longlong)local_1b8 + 0x18) = 0x101;
    local_100 = (char *)0x0;
    uStack_f8 = 0;
    local_f0 = 0;
    uStack_e8 = 0;
    local_100 = (char *)FUN_140e361a4(0x20);
    local_f0 = 0x11;
    uStack_e8 = 0x1f;
    builtin_strncpy(local_100,"AES/GCM/NoPadding",0x12);
    FUN_14047f720((longlong *)&local_1b8,&local_100,1);
    if (0xf < uStack_e8) {
      pcVar13 = local_100;
      if ((0xfff < uStack_e8 + 1) &&
         (pcVar13 = *(char **)(local_100 + -8), (char *)0x1f < local_100 + (-8 - (longlong)pcVar13))
         ) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pcVar13);
    }
    FUN_14047f340((longlong *)&local_1b8,0x90000259,local_140);
    uStack_178 = 0;
    local_170 = 0;
    uStack_168 = 0xf;
    local_180 = (void *)0x0;
    ppvVar16 = &local_180;
    uVar8 = FUN_140453a30((undefined8 *)(param_3 + 0x80),(longlong *)&local_1b8,(longlong *)ppvVar16
                         );
    if ((char)uVar8 != '\0') {
      if ((*(longlong *)(param_4 + 0x10) == 0) && (param_5[2] != (undefined8 ******)0x0)) {
        bVar3 = false;
      }
      else {
        bVar3 = true;
      }
      plVar12 = (longlong *)*param_1;
      pcVar1 = *(code **)(*plVar12 + 8);
      if (!bVar3) {
        plVar5 = FUN_140482120((longlong *)&local_120,"Decrypting without keymaster",ppvVar16,plVar5
                              );
        (*pcVar1)(plVar12,0,plVar5);
        puVar10 = FUN_14047ed10((longlong *)&local_1b8,(undefined8 *)&local_120,0x900003e9,
                                &PTR_143021428);
        local_160 = (void *)0x0;
        uStack_158 = 0;
        local_150 = 0;
        uStack_148 = 0;
        sVar18 = 0xffffffffffffffff;
        do {
          sVar17 = sVar18 + 1;
          lVar6 = sVar18 + 1;
          sVar18 = sVar17;
        } while ("Android key wrapping key generation SHA512"[lVar6] != '\0');
        FUN_1400ff800(&local_160,"Android key wrapping key generation SHA512",sVar17);
        puVar11 = FUN_14044ede0(param_1,(ulonglong *)&local_e0,&local_160,local_140);
        local_100 = (char *)0x0;
        uStack_f8 = 0;
        local_f0 = 0;
        uStack_e8 = 0;
        sVar18 = 0x20;
        if (puVar11[2] < 0x20) {
          sVar18 = puVar11[2];
        }
        if (0xf < puVar11[3]) {
          puVar11 = (ulonglong *)*puVar11;
        }
        FUN_1400ff800(&local_100,puVar11,sVar18);
        ppcVar19 = &local_100;
        FUN_1404858f0(local_b8,0,ppcVar19,puVar10,(char *)&local_180);
        if (0xf < uStack_e8) {
          pcVar13 = local_100;
          if ((0xfff < uStack_e8 + 1) &&
             (pcVar13 = *(char **)(local_100 + -8),
             (char *)0x1f < local_100 + (-8 - (longlong)pcVar13))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pcVar13);
        }
        local_f0 = 0;
        uStack_e8 = 0xf;
        local_100 = (char *)((ulonglong)local_100 & 0xffffffffffffff00);
        if (0xf < uStack_c8) {
          pvVar2 = (void *)CONCAT71(uStack_df,local_e0);
          pvVar14 = pvVar2;
          if ((0xfff < uStack_c8 + 1) &&
             (pvVar14 = *(void **)((longlong)pvVar2 + -8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar14);
        }
        local_d0 = 0;
        uStack_c8 = 0xf;
        local_e0 = 0;
        if (0xf < uStack_148) {
          pvVar14 = local_160;
          if ((0xfff < uStack_148 + 1) &&
             (pvVar14 = *(void **)((longlong)local_160 + -8),
             0x1f < (ulonglong)((longlong)local_160 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar14);
        }
        if (0xf < uStack_108) {
          pvVar2 = (void *)CONCAT71(uStack_11f,local_120);
          pvVar14 = pvVar2;
          if ((0xfff < uStack_108 + 1) &&
             (pvVar14 = *(void **)((longlong)pvVar2 + -8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar14);
        }
        local_110 = 0;
        uStack_108 = 0xf;
        local_120 = 0;
        if (local_b8[0] != '\0') {
          FUN_140293c50(param_2,local_b0);
          FUN_14044baf0((longlong)local_b8);
          if (0xf < uStack_168) {
            pvVar14 = local_180;
            if ((0xfff < uStack_168 + 1) &&
               (pvVar14 = *(void **)((longlong)local_180 + -8),
               0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)pvVar14)))) {
LAB_140453785:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar14);
          }
          local_170 = 0;
          uStack_168 = 0xf;
          local_180 = (void *)((ulonglong)local_180 & 0xffffffffffffff00);
          FUN_1403e9060(&local_1b8,&local_1b8,*(longlong **)((longlong)local_1b8 + 8));
          thunk_FUN_140e3676c(local_1b8);
          if (local_128 < 0x10) {
            return param_2;
          }
          pvVar14 = local_140[0];
          if ((0xfff < local_128 + 1) &&
             (pvVar14 = *(void **)((longlong)local_140[0] + -8),
             0x1f < (ulonglong)((longlong)local_140[0] + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          goto LAB_140452c92;
        }
        plVar5 = (longlong *)*param_1;
        pcVar1 = *(code **)(*plVar5 + 8);
        if (*(longlong *)(param_3 + 0xb0) != 0) {
          plVar12 = FUN_140482120((longlong *)&local_1a8,"Decrypt with keymaster fallback",ppcVar19,
                                  puVar10);
          (*pcVar1)(plVar5,0,plVar12);
          uStack_158 = 0;
          local_150 = 0;
          uStack_148 = 0xf;
          local_160 = (void *)0x0;
          plVar5 = (longlong *)*param_1;
          pcVar1 = *(code **)(*plVar5 + 0x28);
          local_1a8 = (ulonglong *)0x0;
          local_1a0 = 0;
          local_1a8 = (ulonglong *)FUN_140e361a4(0x58);
          *local_1a8 = (ulonglong)local_1a8;
          local_1a8[1] = (ulonglong)local_1a8;
          local_1a8[2] = (ulonglong)local_1a8;
          *(undefined2 *)(local_1a8 + 3) = 0x101;
          ppvVar16 = &local_1b8;
          cVar4 = (*pcVar1)(plVar5,1,param_3 + 0xa0);
          plVar5 = (longlong *)local_1a8[1];
          FUN_1403e9060(&local_1a8,&local_1a8,plVar5);
          thunk_FUN_140e3676c(local_1a8);
          if (cVar4 == '\0') {
            plVar12 = (longlong *)*param_1;
            pcVar1 = *(code **)(*plVar12 + 8);
            plVar5 = FUN_140482120((longlong *)&local_120,"Keymaster failed to decrypt key",plVar5,
                                   ppvVar16);
            (*pcVar1)(plVar12,3,plVar5);
            *param_2 = 0;
            param_2[1] = 0;
            param_2[2] = 0;
            param_2[3] = 0xf;
            *(undefined1 *)param_2 = 0;
            if (0xf < uStack_148) {
              FUN_1400f47c0(&local_160,local_160,uStack_148);
            }
          }
          else {
            *param_2 = (ulonglong)local_160;
            param_2[1] = uStack_158;
            param_2[2] = local_150;
            param_2[3] = uStack_148;
          }
          local_150 = 0;
          uStack_148 = 0xf;
          local_160 = (void *)((ulonglong)local_160 & 0xffffffffffffff00);
          FUN_14044baf0((longlong)local_b8);
          if (0xf < uStack_168) {
            FUN_1400f47c0(&local_180,local_180,uStack_168);
          }
          goto LAB_1404536e9;
        }
        pppppppuVar15 = local_90;
        if (0xf < local_78) {
          pppppppuVar15 = (undefined8 *******)local_90[0];
        }
        plVar12 = FUN_140482120((longlong *)&local_160,"%s",pppppppuVar15,puVar10);
        (*pcVar1)(plVar5,3,plVar12);
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        FUN_14044baf0((longlong)local_b8);
        if (uStack_168 < 0x10) goto LAB_1404536e9;
        pvVar14 = local_180;
        if ((0xfff < uStack_168 + 1) &&
           (pvVar14 = *(void **)((longlong)local_180 + -8),
           0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)pvVar14)))) goto LAB_140453785;
LAB_1404536e4:
        thunk_FUN_140e3676c(pvVar14);
LAB_1404536e9:
        local_170 = 0;
        uStack_168 = 0xf;
        local_180 = (void *)((ulonglong)local_180 & 0xffffffffffffff00);
        FUN_1403e9060(&local_1b8,&local_1b8,*(longlong **)((longlong)local_1b8 + 8));
        thunk_FUN_140e3676c(local_1b8);
        if (local_128 < 0x10) {
          return param_2;
        }
        FUN_1400f47c0(local_140,local_140[0],local_128);
        return param_2;
      }
      plVar7 = FUN_140482120((longlong *)&local_120,"Decrypting with keymaster",ppvVar16,plVar5);
      (*pcVar1)(plVar12,0);
      plVar12 = (longlong *)*param_1;
      if (*(longlong *)(param_3 + 0xb0) == 0) {
        pcVar1 = *(code **)(*plVar12 + 8);
        plVar5 = FUN_140482120((longlong *)&local_120,"Missing keymaster_key_blob",plVar7,plVar5);
        (*pcVar1)(plVar12,3,plVar5);
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        if (0xf < uStack_168) {
          pvVar14 = local_180;
          if ((0xfff < uStack_168 + 1) &&
             (pvVar14 = *(void **)((longlong)local_180 + -8),
             0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)pvVar14))))
          goto LAB_1404532f1;
          thunk_FUN_140e3676c(pvVar14);
        }
        local_170 = 0;
        uStack_168 = 0xf;
        local_180 = (void *)((ulonglong)local_180 & 0xffffffffffffff00);
        FUN_1403e9060(&local_1b8,&local_1b8,*(longlong **)((longlong)local_1b8 + 8));
        thunk_FUN_140e3676c(local_1b8);
        if (local_128 < 0x10) {
          return param_2;
        }
        pvVar14 = local_140[0];
        if (local_128 + 1 < 0x1000) goto LAB_140452c92;
        pvVar14 = *(void **)((longlong)local_140[0] + -8);
        uVar9 = (longlong)local_140[0] + (-8 - (longlong)pvVar14);
      }
      else {
        uStack_158 = 0;
        local_150 = 0;
        uStack_148 = 0xf;
        local_160 = (void *)0x0;
        pcVar1 = *(code **)(*plVar12 + 0x28);
        local_1a8 = (ulonglong *)0x0;
        local_1a0 = 0;
        local_1a8 = (ulonglong *)FUN_140e361a4(0x58);
        *local_1a8 = (ulonglong)local_1a8;
        local_1a8[1] = (ulonglong)local_1a8;
        local_1a8[2] = (ulonglong)local_1a8;
        *(undefined2 *)(local_1a8 + 3) = 0x101;
        ppvVar16 = &local_1b8;
        cVar4 = (*pcVar1)(plVar12,1,param_3 + 0xa0);
        plVar5 = (longlong *)local_1a8[1];
        FUN_1403e9060(&local_1a8,&local_1a8,plVar5);
        thunk_FUN_140e3676c(local_1a8);
        if (cVar4 != '\0') {
          *param_2 = (ulonglong)local_160;
          param_2[1] = uStack_158;
          param_2[2] = local_150;
          param_2[3] = uStack_148;
          local_150 = 0;
          uStack_148 = 0xf;
          local_160 = (void *)((ulonglong)local_160 & 0xffffffffffffff00);
          if (uStack_168 < 0x10) goto LAB_1404536e9;
          pvVar14 = local_180;
          if ((0xfff < uStack_168 + 1) &&
             (pvVar14 = *(void **)((longlong)local_180 + -8),
             0x1f < (ulonglong)
                    ((longlong)local_180 + (-8 - (longlong)*(void **)((longlong)local_180 + -8)))))
          goto LAB_1404532f1;
          goto LAB_1404536e4;
        }
        plVar12 = (longlong *)*param_1;
        pcVar1 = *(code **)(*plVar12 + 8);
        plVar5 = FUN_140482120((longlong *)&local_120,"Keymaster failed to decrypt key",plVar5,
                               ppvVar16);
        (*pcVar1)(plVar12,3,plVar5);
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        if (0xf < uStack_148) {
          FUN_1400f47c0(&local_160,local_160,uStack_148);
        }
        local_150 = 0;
        uStack_148 = 0xf;
        local_160 = (void *)((ulonglong)local_160 & 0xffffffffffffff00);
        if (0xf < uStack_168) {
          pvVar14 = local_180;
          if ((0xfff < uStack_168 + 1) &&
             (pvVar14 = *(void **)((longlong)local_180 + -8),
             0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)pvVar14)))) {
LAB_1404532f1:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar14);
        }
        local_170 = 0;
        uStack_168 = 0xf;
        local_180 = (void *)((ulonglong)local_180 & 0xffffffffffffff00);
        FUN_1403e9060(&local_1b8,&local_1b8,*(longlong **)((longlong)local_1b8 + 8));
        thunk_FUN_140e3676c(local_1b8);
        if (local_128 < 0x10) {
          return param_2;
        }
        pvVar14 = local_140[0];
        if (local_128 + 1 < 0x1000) goto LAB_140452c92;
        pvVar14 = *(void **)((longlong)local_140[0] + -8);
        uVar9 = (longlong)local_140[0] + (-8 - (longlong)pvVar14);
      }
      if (0x1f < uVar9) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      goto LAB_140452c92;
    }
    plVar12 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar12 + 8);
    plVar7 = FUN_1404814b0((longlong *)&local_120,(byte *)(param_3 + 0x80),'\0');
    if (0xf < (ulonglong)plVar7[3]) {
      plVar7 = (longlong *)*plVar7;
    }
    plVar5 = FUN_140482120((longlong *)&local_e0,"Encrypted key too small: %s",plVar7,plVar5);
    (*pcVar1)(plVar12,3,plVar5);
    if (0xf < uStack_108) {
      pvVar2 = (void *)CONCAT71(uStack_11f,local_120);
      pvVar14 = pvVar2;
      if ((0xfff < uStack_108 + 1) &&
         (pvVar14 = *(void **)((longlong)pvVar2 + -8),
         0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (0xf < uStack_168) {
      pvVar14 = local_180;
      if ((0xfff < uStack_168 + 1) &&
         (pvVar14 = *(void **)((longlong)local_180 + -8),
         0x1f < (ulonglong)((longlong)local_180 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    local_170 = 0;
    uStack_168 = 0xf;
    local_180 = (void *)((ulonglong)local_180 & 0xffffffffffffff00);
    FUN_1403e9060(&local_1b8,&local_1b8,*(longlong **)((longlong)local_1b8 + 8));
    thunk_FUN_140e3676c(local_1b8);
    if (local_128 < 0x10) {
      return param_2;
    }
    pvVar14 = local_140[0];
    if (local_128 + 1 < 0x1000) goto LAB_140452c92;
    pvVar14 = *(void **)((longlong)local_140[0] + -8);
    lVar6 = (longlong)local_140[0] - (longlong)pvVar14;
  }
  if (0x1f < lVar6 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140452c92:
  thunk_FUN_140e3676c(pvVar14);
  return param_2;
}

/* [VA: 0x140453820 | MOBILeditForensic.exe.c:716269] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_140453820(undefined8 *param_1,longlong *param_2,longlong *param_3,longlong *param_4)

{
  ulonglong uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong *plVar4;
  void *pvVar5;
  undefined8 *puVar6;
  size_t sVar7;
  undefined1 auStack_78 [40];
  void *local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  ulonglong uStack_38;
  ulonglong local_30;
  
  local_30 = DAT_143526600 ^ (ulonglong)auStack_78;
  uVar1 = param_1[2];
  if (uVar1 < 0x1c) {
    return uVar1 & 0xffffffffffffff00;
  }
  local_50 = (void *)0x0;
  uStack_48 = 0;
  local_40 = 0;
  uStack_38 = 0;
  puVar6 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar6 = (undefined8 *)*param_1;
  }
  FUN_1400ff800(&local_50,puVar6,0xc);
  FUN_14030e920(param_2,(longlong *)&local_50);
  if (0xf < uStack_38) {
    pvVar5 = local_50;
    if ((0xfff < uStack_38 + 1) &&
       (pvVar5 = *(void **)((longlong)local_50 + -8),
       0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)pvVar5)))) goto LAB_1404539f3;
    thunk_FUN_140e3676c(pvVar5);
  }
  local_50 = (void *)0x0;
  uStack_48 = 0;
  local_40 = 0;
  uStack_38 = 0;
  if (0xb < (ulonglong)param_1[2]) {
    uVar2 = param_1[2] - 0xc;
    uVar3 = uVar1 - 0x1c;
    if (uVar2 < uVar1 - 0x1c) {
      uVar3 = uVar2;
    }
    puVar6 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar6 = (undefined8 *)*param_1;
    }
    FUN_1400ff800(&local_50,(void *)((longlong)puVar6 + 0xc),uVar3);
    FUN_14030e920(param_3,(longlong *)&local_50);
    if (0xf < uStack_38) {
      pvVar5 = local_50;
      if ((0xfff < uStack_38 + 1) &&
         (pvVar5 = *(void **)((longlong)local_50 + -8),
         0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)pvVar5)))) goto LAB_1404539f3;
      thunk_FUN_140e3676c(pvVar5);
    }
    uVar1 = uVar1 - 0x10;
    local_50 = (void *)0x0;
    uStack_48 = 0;
    local_40 = 0;
    uStack_38 = 0;
    if (uVar1 <= (ulonglong)param_1[2]) {
      uVar3 = param_1[2] - uVar1;
      sVar7 = 0x10;
      if (uVar3 < 0x10) {
        sVar7 = uVar3;
      }
      if (0xf < (ulonglong)param_1[3]) {
        param_1 = (undefined8 *)*param_1;
      }
      FUN_1400ff800(&local_50,(void *)(uVar1 + (longlong)param_1),sVar7);
      plVar4 = FUN_14030e920(param_4,(longlong *)&local_50);
      if (0xf < uStack_38) {
        pvVar5 = local_50;
        if ((0xfff < uStack_38 + 1) &&
           (pvVar5 = *(void **)((longlong)local_50 + -8),
           0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)pvVar5)))) {
LAB_1404539f3:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        plVar4 = (longlong *)thunk_FUN_140e3676c(pvVar5);
      }
      return CONCAT71((int7)((ulonglong)plVar4 >> 8),1);
    }
  }
  uStack_38 = 0;
  local_40 = 0;
  uStack_48 = 0;
  local_50 = (void *)0x0;
                    // WARNING: Subroutine does not return
  FUN_140313790();
}

/* [VA: 0x140453a30 | MOBILeditForensic.exe.c:716373] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_140453a30(undefined8 *param_1,longlong *param_2,longlong *param_3)

{
  size_t sVar1;
  longlong *plVar2;
  void *pvVar3;
  undefined8 *puVar4;
  size_t sVar5;
  undefined1 auStack_68 [40];
  void *local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  ulonglong uStack_28;
  ulonglong local_20;
  
  local_20 = DAT_143526600 ^ (ulonglong)auStack_68;
  if ((ulonglong)param_1[2] < 0x1c) {
    local_20 = local_20 & 0xffffffffffffff00;
  }
  else {
    local_40 = (void *)0x0;
    uStack_38 = 0;
    local_30 = 0;
    uStack_28 = 0;
    puVar4 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar4 = (undefined8 *)*param_1;
    }
    FUN_1400ff800(&local_40,puVar4,0xc);
    FUN_14047f340(param_2,0x900003e9,&local_40);
    if (0xf < uStack_28) {
      pvVar3 = local_40;
      if ((0xfff < uStack_28 + 1) &&
         (pvVar3 = *(void **)((longlong)local_40 + -8),
         0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar3);
    }
    FUN_14047f570(param_2,0x300003eb,0x80);
    local_40 = (void *)0x0;
    uStack_38 = 0;
    local_30 = 0;
    uStack_28 = 0;
    if ((ulonglong)param_1[2] < 0xc) {
                    // WARNING: Subroutine does not return
      FUN_140313790();
    }
    sVar1 = param_1[2] - 0xc;
    sVar5 = 0xffffffffffffffff;
    if (sVar1 != 0xffffffffffffffff) {
      sVar5 = sVar1;
    }
    if (0xf < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    FUN_1400ff800(&local_40,(void *)((longlong)param_1 + 0xc),sVar5);
    plVar2 = FUN_14030e920(param_3,(longlong *)&local_40);
    if (0xf < uStack_28) {
      pvVar3 = local_40;
      if ((0xfff < uStack_28 + 1) &&
         (pvVar3 = *(void **)((longlong)local_40 + -8),
         0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      plVar2 = (longlong *)thunk_FUN_140e3676c(pvVar3);
    }
    local_20 = CONCAT71((int7)((ulonglong)plVar2 >> 8),1);
  }
  return local_20;
}

/* [VA: 0x140453bb0 | MOBILeditForensic.exe.c:716451] */
void FUN_140453bb0(char *param_1,longlong *param_2,int param_3)

{
  int *piVar1;
  char *local_res8;
  
  piVar1 = _errno();
  if (0xf < *(ulonglong *)(param_1 + 0x18)) {
    param_1 = *(char **)param_1;
  }
  *piVar1 = 0;
  strtol(param_1,&local_res8,param_3);
  if (param_1 != local_res8) {
    if (*piVar1 != 0x22) {
      if (param_2 != (longlong *)0x0) {
        *param_2 = (longlong)local_res8 - (longlong)param_1;
      }
      return;
    }
                    // WARNING: Subroutine does not return
    std::_Xout_of_range("stoi argument out of range");
  }
                    // WARNING: Subroutine does not return
  std::_Xinvalid_argument("invalid stoi argument");
}

/* [VA: 0x140453c40 | MOBILeditForensic.exe.c:716479] */
void FUN_140453c40(undefined8 *param_1,longlong *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined8 *local_res8;
  
  piVar1 = _errno();
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (undefined8 *)*param_1;
  }
  *piVar1 = 0;
  strtoull(param_1,&local_res8,param_3);
  if (param_1 != local_res8) {
    if (*piVar1 != 0x22) {
      if (param_2 != (longlong *)0x0) {
        *param_2 = (longlong)local_res8 - (longlong)param_1;
      }
      return;
    }
                    // WARNING: Subroutine does not return
    std::_Xout_of_range("stoull argument out of range");
  }
                    // WARNING: Subroutine does not return
  std::_Xinvalid_argument("invalid stoull argument");
}

/* [VA: 0x140453cd0 | MOBILeditForensic.exe.c:716507] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_140453cd0(undefined8 *param_1,uint param_2)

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

/* [VA: 0x140453da0 | MOBILeditForensic.exe.c:716547] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_140453da0(undefined8 *param_1,uint param_2)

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

/* [VA: 0x140453e30 | MOBILeditForensic.exe.c:716572] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8
FUN_140453e30(undefined8 *param_1,longlong param_2,undefined8 param_3,uint *param_4,
             longlong *param_5,void **param_6)

{
  undefined8 *puVar1;
  code *pcVar2;
  void *pvVar3;
  char cVar4;
  longlong *plVar5;
  longlong *plVar6;
  ulonglong uVar7;
  undefined8 uVar8;
  undefined8 *puVar9;
  void *pvVar10;
  char *pcVar11;
  uint *puVar12;
  void **ppvVar13;
  undefined8 *puVar14;
  undefined1 auStackY_128 [32];
  byte local_e8;
  void *local_d8;
  undefined8 local_d0;
  char *local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  ulonglong uStack_a8;
  void *local_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  ulonglong uStack_88;
  void *local_80 [2];
  undefined1 local_70;
  undefined7 uStack_6f;
  undefined8 local_60;
  ulonglong uStack_58;
  longlong *local_50;
  
  plVar5 = (longlong *)(DAT_143526600 ^ (ulonglong)auStackY_128);
  local_50 = plVar5;
  if (*(char *)(param_2 + 8) == '\0') {
    plVar5 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar5 + 8);
    plVar6 = FUN_140482120((longlong *)&local_c0,"Cannot unwrap non-synthetic password",param_3,
                           param_4);
    uVar7 = (*pcVar2)(plVar5,3,plVar6);
    return uVar7 & 0xffffffffffffff00;
  }
  cVar4 = *(char *)(param_2 + 0xb0);
  if (cVar4 == '\x01') {
    puVar12 = (uint *)(param_2 + 0xb8);
    if (param_4 != puVar12) {
      if (0xf < *(ulonglong *)(param_2 + 0xd0)) {
        puVar12 = *(uint **)puVar12;
      }
      plVar5 = FUN_140295800((longlong *)param_4,puVar12,*(size_t *)(param_2 + 200));
    }
    plVar6 = (longlong *)(param_2 + 0xd8);
    if (param_5 != plVar6) {
      if (0xf < *(ulonglong *)(param_2 + 0xf0)) {
        plVar6 = (longlong *)*plVar6;
      }
      plVar5 = FUN_140295800(param_5,plVar6,*(size_t *)(param_2 + 0xe8));
    }
    ppvVar13 = (void **)(param_2 + 0xf8);
    if (param_6 != ppvVar13) {
      if (0xf < *(ulonglong *)(param_2 + 0x110)) {
        ppvVar13 = *ppvVar13;
      }
      plVar5 = FUN_140295800((longlong *)param_6,ppvVar13,*(size_t *)(param_2 + 0x108));
    }
    return CONCAT71((int7)((ulonglong)plVar5 >> 8),1);
  }
  if ((cVar4 != '\x02') && (cVar4 != '\x03')) {
    plVar5 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar5 + 8);
    plVar6 = FUN_140482120((longlong *)&local_c0,"Unsupported spblob version",param_3,param_4);
    uVar7 = (*pcVar2)(plVar5,3,plVar6);
    return uVar7 & 0xffffffffffffff00;
  }
  FUN_14044d430(param_1,(longlong *)local_80,*(undefined8 *)(param_2 + 0x88),param_4);
  local_d8 = (void *)0x0;
  local_d0 = 0;
  local_d8 = (void *)FUN_140e361a4(0x58);
  *(void **)local_d8 = local_d8;
  *(void **)((longlong)local_d8 + 8) = local_d8;
  *(void **)((longlong)local_d8 + 0x10) = local_d8;
  *(undefined2 *)((longlong)local_d8 + 0x18) = 0x101;
  local_c0 = (char *)0x0;
  uStack_b8 = 0;
  local_b0 = 0;
  uStack_a8 = 0;
  local_c0 = (char *)FUN_140e361a4(0x20);
  local_b0 = 0x11;
  uStack_a8 = 0x1f;
  builtin_strncpy(local_c0,"AES/GCM/NoPadding",0x12);
  FUN_14047f720((longlong *)&local_d8,&local_c0,1);
  if (0xf < uStack_a8) {
    pcVar11 = local_c0;
    if ((0xfff < uStack_a8 + 1) &&
       (pcVar11 = *(char **)(local_c0 + -8), (char *)0x1f < local_c0 + (-8 - (longlong)pcVar11))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pcVar11);
  }
  FUN_14047f340((longlong *)&local_d8,0x900003e9,(undefined8 *)(param_2 + 0xb8));
  FUN_14047f570((longlong *)&local_d8,0x300003eb,*(longlong *)(param_2 + 0x108) << 3);
  uStack_98 = 0;
  local_90 = 0;
  uStack_88 = 0xf;
  local_a0 = (void *)0x0;
  plVar5 = (longlong *)*param_1;
  pcVar2 = *(code **)(*plVar5 + 0x28);
  puVar9 = (undefined8 *)(param_2 + 0xf8);
  puVar1 = (undefined8 *)(param_2 + 0xd8);
  if (0x7fffffffffffffff - *(size_t *)(param_2 + 0xe8) < *(ulonglong *)(param_2 + 0x108)) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  puVar14 = puVar1;
  if (0xf < *(ulonglong *)(param_2 + 0xf0)) {
    puVar14 = (undefined8 *)*puVar1;
  }
  if (0xf < *(ulonglong *)(param_2 + 0x110)) {
    puVar9 = (undefined8 *)*puVar9;
  }
  FUN_140434dc0(&local_c0,(ulonglong)local_e8,puVar1,puVar14,*(size_t *)(param_2 + 0xe8),puVar9,
                *(ulonglong *)(param_2 + 0x108));
  ppvVar13 = &local_d8;
  plVar6 = (longlong *)&local_70;
  cVar4 = (*pcVar2)(plVar5,1);
  if (0xf < uStack_a8) {
    pcVar11 = local_c0;
    if ((0xfff < uStack_a8 + 1) &&
       (pcVar11 = *(char **)(local_c0 + -8), (char *)0x1f < local_c0 + (-8 - (longlong)pcVar11))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pcVar11);
  }
  if (cVar4 == '\0') {
    pcVar11 = "Failed to create an intermediate key";
    param_5 = plVar6;
    param_6 = ppvVar13;
  }
  else {
    uVar8 = FUN_140453820(&local_a0,(longlong *)param_4,param_5,(longlong *)param_6);
    if ((char)uVar8 != '\0') {
      uVar8 = 1;
      goto LAB_14045413d;
    }
    pcVar11 = "Failed to split intermediate key";
  }
  plVar5 = (longlong *)*param_1;
  pcVar2 = *(code **)(*plVar5 + 8);
  plVar6 = FUN_140482120((longlong *)&local_c0,pcVar11,param_5,param_6);
  (*pcVar2)(plVar5,3,plVar6);
  uVar8 = 0;
LAB_14045413d:
  if (0xf < uStack_88) {
    pvVar10 = local_a0;
    if ((0xfff < uStack_88 + 1) &&
       (pvVar10 = *(void **)((longlong)local_a0 + -8),
       0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  local_90 = 0;
  uStack_88 = 0xf;
  local_a0 = (void *)((ulonglong)local_a0 & 0xffffffffffffff00);
  FUN_1403e9060(&local_d8,&local_d8,*(longlong **)((longlong)local_d8 + 8));
  thunk_FUN_140e3676c(local_d8);
  if (0xf < uStack_58) {
    pvVar3 = (void *)CONCAT71(uStack_6f,local_70);
    pvVar10 = pvVar3;
    if ((0xfff < uStack_58 + 1) &&
       (pvVar10 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  local_60 = 0;
  uStack_58 = 0xf;
  local_70 = 0;
  FUN_1403e9060(local_80,local_80,*(longlong **)((longlong)local_80[0] + 8));
  thunk_FUN_140e3676c(local_80[0]);
  return uVar8;
}

/* [VA: 0x1404542c0 | MOBILeditForensic.exe.c:716770] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong *
FUN_1404542c0(undefined8 *param_1,ulonglong *param_2,longlong param_3,uint *param_4,
             undefined8 *param_5)

{
  char *pcVar1;
  longlong *plVar2;
  code *pcVar3;
  char cVar4;
  longlong *plVar5;
  undefined8 uVar6;
  longlong lVar7;
  void *pvVar8;
  size_t sVar9;
  size_t sVar10;
  undefined8 ****ppppuVar11;
  void **ppvVar12;
  undefined1 *puVar13;
  uint *puVar14;
  undefined1 auStack_168 [32];
  char *local_148;
  uint *local_140;
  void **local_138;
  void **local_130;
  void *local_128;
  undefined8 local_120;
  ulonglong *local_118;
  void *local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  ulonglong uStack_f0;
  void *local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  ulonglong uStack_d0;
  void *local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  ulonglong uStack_b0;
  longlong local_a8;
  undefined8 local_a0;
  undefined1 local_98 [24];
  undefined8 ***local_80 [3];
  ulonglong local_68;
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStack_168;
  local_118 = param_2;
  if (*(char *)(param_3 + 8) == '\0') {
    plVar2 = (longlong *)*param_1;
    pcVar3 = *(code **)(*plVar2 + 8);
    plVar5 = FUN_140482120((longlong *)&local_c8,"Cannot unwrap non-synthetic password",param_3,
                           param_4);
    (*pcVar3)(plVar2,3,plVar5);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    return param_2;
  }
  cVar4 = *(char *)(param_3 + 0xb0);
  if (cVar4 != '\x01') {
    if (cVar4 != '\x02') {
      if (cVar4 != '\x03') {
        plVar2 = (longlong *)*param_1;
        pcVar3 = *(code **)(*plVar2 + 8);
        plVar5 = FUN_140482120((longlong *)&local_c8,"Unsupported spblob version",param_3,param_4);
        (*pcVar3)(plVar2,3,plVar5);
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        return param_2;
      }
      local_e8 = (void *)0x0;
      uStack_e0 = 0;
      local_d8 = 0;
      uStack_d0 = 0;
      sVar9 = 0xffffffffffffffff;
      do {
        sVar10 = sVar9 + 1;
        lVar7 = sVar9 + 1;
        sVar9 = sVar10;
      } while ("android-synthetic-password-personalization-context"[lVar7] != '\0');
      FUN_1400ff800(&local_e8,"android-synthetic-password-personalization-context",sVar10);
      local_108 = (void *)0x0;
      uStack_100 = 0;
      local_f8 = 0;
      uStack_f0 = 0;
      sVar9 = 0xffffffffffffffff;
      do {
        sVar10 = sVar9 + 1;
        pcVar1 = "be-key" + sVar9;
        sVar9 = sVar10;
      } while (*pcVar1 != '\0');
      FUN_1400ff800(&local_108,&DAT_141cf1398,sVar10);
      FUN_140487420((undefined1 *)&local_a8,&local_108,&local_e8,param_5);
      if (0xf < uStack_f0) {
        pvVar8 = local_108;
        if ((0xfff < uStack_f0 + 1) &&
           (pvVar8 = *(void **)((longlong)local_108 + -8),
           0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar8);
      }
      local_f8 = 0;
      uStack_f0 = 0xf;
      local_108 = (void *)((ulonglong)local_108 & 0xffffffffffffff00);
      if (0xf < uStack_d0) {
        pvVar8 = local_e8;
        if ((0xfff < uStack_d0 + 1) &&
           (pvVar8 = *(void **)((longlong)local_e8 + -8),
           0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar8);
      }
      local_d8 = 0;
      uStack_d0 = 0xf;
      local_e8 = (void *)((ulonglong)local_e8 & 0xffffffffffffff00);
      if ((char)local_a8 == '\0') {
        plVar2 = (longlong *)*param_1;
        pcVar3 = *(code **)(*plVar2 + 8);
        ppppuVar11 = local_80;
        if (0xf < local_68) {
          ppppuVar11 = (undefined8 ****)local_80[0];
        }
        plVar5 = FUN_140482120((longlong *)&local_c8,"SP800 failed: %s",ppppuVar11,param_5);
        (*pcVar3)(plVar2,3,plVar5);
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
        param_2[3] = 0xf;
        *(undefined1 *)param_2 = 0;
        FUN_14044baf0((longlong)&local_a8);
        return param_2;
      }
      FUN_140293c50(param_2,&local_a0);
      FUN_14044baf0((longlong)&local_a8);
      return param_2;
    }
    local_108 = (void *)0x0;
    uStack_100 = 0;
    local_f8 = 0;
    uStack_f0 = 0;
    sVar9 = 0xffffffffffffffff;
    do {
      sVar10 = sVar9 + 1;
      pcVar1 = "be-key" + sVar9;
      sVar9 = sVar10;
    } while (*pcVar1 != '\0');
    FUN_1400ff800(&local_108,&DAT_141cf1398,sVar10);
    FUN_14044ede0(param_1,param_2,&local_108,param_5);
    if (uStack_f0 < 0x10) {
      return param_2;
    }
    pvVar8 = local_108;
    if ((0xfff < uStack_f0 + 1) &&
       (pvVar8 = *(void **)((longlong)local_108 + -8),
       0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
    return param_2;
  }
  puVar14 = param_4;
  FUN_14044d430(param_1,&local_a8,*(undefined8 *)(param_3 + 0x88),param_4);
  local_128 = (void *)0x0;
  local_120 = 0;
  local_128 = (void *)FUN_140e361a4(0x58);
  *(void **)local_128 = local_128;
  *(void **)((longlong)local_128 + 8) = local_128;
  *(void **)((longlong)local_128 + 0x10) = local_128;
  *(undefined2 *)((longlong)local_128 + 0x18) = 0x101;
  uStack_100 = 0;
  local_f8 = 0;
  uStack_f0 = 0xf;
  local_108 = (void *)0x0;
  uStack_e0 = 0;
  local_d8 = 0;
  uStack_d0 = 0xf;
  local_e8 = (void *)0x0;
  ppvVar12 = &local_108;
  uVar6 = FUN_140453a30(param_5,(longlong *)&local_128,(longlong *)ppvVar12);
  plVar2 = (longlong *)*param_1;
  lVar7 = *plVar2;
  if ((char)uVar6 == '\0') {
    plVar5 = FUN_140482120((longlong *)&local_c8,"Failed to split intermediate secret",ppvVar12,
                           puVar14);
    (**(code **)(lVar7 + 8))(plVar2,3,plVar5);
LAB_140454679:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (0xf < uStack_d0) {
      pvVar8 = local_e8;
      if ((0xfff < uStack_d0 + 1) &&
         (pvVar8 = *(void **)((longlong)local_e8 + -8),
         0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar8)))) {
LAB_140454892:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_d8 = 0;
    uStack_d0 = 0xf;
    local_e8 = (void *)((ulonglong)local_e8 & 0xffffffffffffff00);
    if (uStack_f0 < 0x10) goto LAB_14045470f;
    pvVar8 = local_108;
    if (0xfff < uStack_f0 + 1) {
      pvVar8 = *(void **)((longlong)local_108 + -8);
      lVar7 = (longlong)local_108 - (longlong)pvVar8;
joined_r0x0001404548e1:
      if (0x1f < lVar7 - 8U) {
        uStack_d0 = 0xf;
        local_d8 = 0;
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
  }
  else {
    local_130 = &local_e8;
    local_138 = &local_108;
    local_148 = (char *)&local_a8;
    ppvVar12 = &local_128;
    puVar13 = local_98;
    local_140 = param_4;
    cVar4 = (**(code **)(lVar7 + 0x28))(plVar2,1);
    if (cVar4 == '\0') {
      plVar2 = (longlong *)*param_1;
      pcVar3 = *(code **)(*plVar2 + 8);
      plVar5 = FUN_140482120((longlong *)&local_c8,
                             "Failed to decrypt intermediate secret using keystore blob",puVar13,
                             ppvVar12);
      (*pcVar3)(plVar2,3,plVar5);
      goto LAB_140454679;
    }
    local_c8 = (void *)0x0;
    uStack_c0 = 0;
    local_b8 = 0;
    uStack_b0 = 0;
    sVar9 = 0xffffffffffffffff;
    do {
      sVar10 = sVar9 + 1;
      pcVar1 = "be-key" + sVar9;
      sVar9 = sVar10;
    } while (*pcVar1 != '\0');
    FUN_1400ff800(&local_c8,&DAT_141cf1398,sVar10);
    FUN_14044ede0(param_1,param_2,&local_c8,&local_e8);
    if (0xf < uStack_b0) {
      pvVar8 = local_c8;
      if ((0xfff < uStack_b0 + 1) &&
         (pvVar8 = *(void **)((longlong)local_c8 + -8),
         0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    if (0xf < uStack_d0) {
      pvVar8 = local_e8;
      if ((0xfff < uStack_d0 + 1) &&
         (pvVar8 = *(void **)((longlong)local_e8 + -8),
         0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar8)))) goto LAB_140454892;
      thunk_FUN_140e3676c(pvVar8);
    }
    local_e8 = (void *)((ulonglong)local_e8 & 0xffffffffffffff00);
    local_d8 = 0;
    uStack_d0 = 0xf;
    if (uStack_f0 < 0x10) goto LAB_14045470f;
    pvVar8 = local_108;
    if (0xfff < uStack_f0 + 1) {
      pvVar8 = *(void **)((longlong)local_108 + -8);
      lVar7 = (longlong)local_108 - (longlong)pvVar8;
      goto joined_r0x0001404548e1;
    }
  }
  uStack_d0 = 0xf;
  local_d8 = 0;
  thunk_FUN_140e3676c(pvVar8);
LAB_14045470f:
  local_f8 = 0;
  uStack_f0 = 0xf;
  local_108 = (void *)((ulonglong)local_108 & 0xffffffffffffff00);
  FUN_1403e9060(&local_128,&local_128,*(longlong **)((longlong)local_128 + 8));
  thunk_FUN_140e3676c(local_128);
  FUN_14044ba70(&local_a8);
  return param_2;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFileBased::unwrapSpblobToFbeKey (VA: 0x1404548f0)
 * Original Unit : Android FBE module
 * Source Line   : MOBILeditForensic.exe.c:717074
 * REA Evidence  : ev_e21a66e5635640dc7b615a8942f774e4cdcbe4047203d1f73e18db99fedfa0ca
 * Role          : Unwraps Keystore outer AES-GCM & inner application-id AES-256-GCM spblob layers to derive fbe-key
 * ========================================================================== */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong *
FUN_1404548f0(undefined8 *param_1,ulonglong *param_2,undefined8 *param_3,longlong param_4,
             uint *param_5)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  longlong *plVar3;
  code *pcVar4;
  ulonglong uVar5;
  longlong *plVar6;
  ulonglong *puVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  longlong lVar10;
  void ********ppppppppvVar11;
  undefined1 *puVar12;
  undefined8 ******ppppppuVar13;
  undefined8 *puVar14;
  void *******pppppppvVar15;
  undefined8 *******pppppppuVar16;
  void *pvVar17;
  undefined8 *******pppppppuVar18;
  ulonglong uVar19;
  undefined8 *******_Dst;
  size_t sVar20;
  size_t sVar21;
  uint *puVar22;
  undefined8 *puVar23;
  void **ppvVar24;
  undefined1 auStackY_218 [32];
  byte local_1d8;
  longlong local_198 [4];
  undefined8 ******local_178;
  undefined8 uStack_170;
  ulonglong local_168;
  ulonglong uStack_160;
  undefined8 ******local_158;
  undefined8 uStack_150;
  size_t local_148;
  ulonglong local_140;
  void *local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  ulonglong uStack_120;
  void *******local_118;
  undefined8 uStack_110;
  ulonglong local_108;
  ulonglong uStack_100;
  void *local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  ulonglong uStack_e0;
  void *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  ulonglong uStack_c0;
  char local_b8 [8];
  undefined1 local_b0;
  undefined7 uStack_af;
  undefined8 uStack_a8;
  undefined8 local_a0;
  ulonglong uStack_98;
  undefined8 ******local_90 [3];
  ulonglong local_78;
  ulonglong local_68;
  
  local_68 = DAT_143526600 ^ (ulonglong)auStackY_218;
  if (*(longlong *)(param_4 + 0xa0) == 0) {
    plVar3 = (longlong *)*param_1;
    pcVar4 = *(code **)(*plVar3 + 8);
    plVar6 = FUN_140482120((longlong *)&local_178,"Cannot unwrap synthetic password without secdis",
                           param_3,param_4);
    (*pcVar4)(plVar3,3,plVar6);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    return param_2;
  }
  puVar14 = (undefined8 *)(param_4 + 0x90);
  if (0x7fffffffffffffff - param_3[2] < *(ulonglong *)(param_4 + 0xa0)) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  puVar23 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    puVar23 = (undefined8 *)*param_3;
  }
  if (0xf < *(ulonglong *)(param_4 + 0xa8)) {
    puVar14 = (undefined8 *)*puVar14;
  }
  FUN_140434dc0(&local_158,(ulonglong)local_1d8,param_3,puVar23,param_3[2],puVar14,
                *(ulonglong *)(param_4 + 0xa0));
  local_178 = (undefined8 ******)0x0;
  uStack_170 = 0;
  local_168 = 0;
  uStack_160 = 0;
  sVar21 = 0xffffffffffffffff;
  do {
    sVar20 = sVar21 + 1;
    lVar10 = sVar21 + 1;
    sVar21 = sVar20;
  } while ("application-id"[lVar10] != '\0');
  FUN_1400ff800(&local_178,"application-id",sVar20);
  puVar7 = FUN_14044ede0(param_1,(ulonglong *)&local_118,&local_178,&local_158);
  local_f8 = (void *)0x0;
  uStack_f0 = 0;
  local_e8 = 0;
  uStack_e0 = 0;
  sVar21 = 0x20;
  if (puVar7[2] < 0x20) {
    sVar21 = puVar7[2];
  }
  if (0xf < puVar7[3]) {
    puVar7 = (ulonglong *)*puVar7;
  }
  FUN_1400ff800(&local_f8,puVar7,sVar21);
  if (0xf < uStack_100) {
    pppppppvVar15 = local_118;
    if ((0xfff < uStack_100 + 1) &&
       (pppppppvVar15 = local_118[-1],
       0x1f < (ulonglong)((longlong)local_118 + (-8 - (longlong)pppppppvVar15)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppvVar15);
  }
  local_108 = 0;
  uStack_100 = 0xf;
  local_118 = (void *******)((ulonglong)local_118 & 0xffffffffffffff00);
  if (0xf < uStack_160) {
    ppppppuVar13 = local_178;
    if ((0xfff < uStack_160 + 1) &&
       (ppppppuVar13 = (undefined8 ******)local_178[-1],
       0x1f < (ulonglong)((longlong)local_178 + (-8 - (longlong)ppppppuVar13)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppppuVar13);
  }
  if (0xf < local_140) {
    ppppppuVar13 = local_158;
    if ((0xfff < local_140 + 1) &&
       (ppppppuVar13 = (undefined8 ******)local_158[-1],
       0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)ppppppuVar13)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppppuVar13);
  }
  uStack_130 = 0;
  local_128 = 0;
  uStack_120 = 0xf;
  local_138 = (void *)0x0;
  uStack_150 = 0;
  local_148 = 0;
  local_140 = 0xf;
  local_158 = (undefined8 *******)0x0;
  uStack_110 = 0;
  local_108 = 0;
  uStack_100 = 0xf;
  local_118 = (void ********)0x0;
  ppvVar24 = &local_138;
  puVar22 = param_5;
  uVar8 = FUN_140453e30(param_1,param_4,param_5,(uint *)ppvVar24,(longlong *)&local_158,&local_118);
  uVar5 = uStack_100;
  pppppppvVar15 = local_118;
  uVar9 = local_140;
  pppppppuVar16 = (undefined8 *******)local_158;
  if ((char)uVar8 == '\0') {
    plVar3 = (longlong *)*param_1;
    pcVar4 = *(code **)(*plVar3 + 8);
    plVar6 = FUN_140482120((longlong *)&local_178,"Unwrap spblob password failed",puVar22,ppvVar24);
    (*pcVar4)(plVar3,3,plVar6);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (0xf < uStack_100) {
      ppppppppvVar11 = local_118;
      if ((0xfff < uStack_100 + 1) &&
         (ppppppppvVar11 = local_118[-1],
         0x1f < (ulonglong)((longlong)local_118 + (-8 - (longlong)ppppppppvVar11))))
      goto LAB_140455043;
      thunk_FUN_140e3676c(ppppppppvVar11);
    }
    if (0xf < local_140) {
      pppppppuVar16 = (undefined8 *******)local_158;
      if (0xfff < local_140 + 1) {
        pppppppuVar16 = (undefined8 *******)local_158[-1];
        uVar9 = (longlong)local_158 + (-8 - (longlong)pppppppuVar16);
joined_r0x000140454f70:
        if (0x1f < uVar9) {
LAB_14045507e:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
      }
LAB_140454c4b:
      thunk_FUN_140e3676c(pppppppuVar16);
    }
LAB_140454c51:
    if (0xf < uStack_120) {
      pvVar17 = local_138;
      if ((0xfff < uStack_120 + 1) &&
         (pvVar17 = *(void **)((longlong)local_138 + -8),
         0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)pvVar17)))) {
LAB_1404550c0:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar17);
    }
    local_138 = (void *)((ulonglong)local_138 & 0xffffffffffffff00);
    if (uStack_e0 < 0x10) {
      return param_2;
    }
    pvVar17 = local_f8;
    if (uStack_e0 + 1 < 0x1000) goto LAB_140454ccb;
    pvVar17 = *(void **)((longlong)local_f8 + -8);
    lVar10 = (longlong)local_f8 - (longlong)pvVar17;
  }
  else {
    if (0x7fffffffffffffff - local_148 < local_108) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    pppppppuVar18 = &local_158;
    if (0xf < local_140) {
      pppppppuVar18 = (undefined8 *******)local_158;
    }
    ppppppppvVar11 = &local_118;
    if (0xf < uStack_100) {
      ppppppppvVar11 = local_118;
    }
    local_178 = (undefined8 *******)0x0;
    uStack_170 = 0;
    local_168 = 0;
    uStack_160 = 0;
    uVar2 = local_108 + local_148;
    uVar19 = 0xf;
    _Dst = &local_178;
    if (0xf < uVar2) {
      uVar19 = uVar2 | 0xf;
      if (uVar19 < 0x8000000000000000) {
        if (uVar19 < 0x16) {
          uVar19 = 0x16;
        }
        puVar1 = (undefined1 *)(uVar19 + 1);
        if (puVar1 == (undefined1 *)0x0) {
          _Dst = (undefined8 *******)0x0;
          local_178 = _Dst;
        }
        else {
          if ((undefined1 *)0xfff < puVar1) {
            puVar12 = (undefined1 *)(uVar19 + 0x28);
            if (puVar12 <= puVar1) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_140454d98;
          }
          _Dst = (undefined8 *******)FUN_140e361a4((size_t)puVar1);
          local_178 = _Dst;
        }
      }
      else {
        uVar19 = 0x7fffffffffffffff;
        puVar12 = &DAT_8000000000000027;
LAB_140454d98:
        ppppppuVar13 = (undefined8 ******)FUN_140e361a4((size_t)puVar12);
        if (ppppppuVar13 == (undefined8 ******)0x0) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        _Dst = (undefined8 *******)((longlong)ppppppuVar13 + 0x27U & 0xffffffffffffffe0);
        _Dst[-1] = ppppppuVar13;
        local_178 = _Dst;
      }
    }
    local_168 = uVar2;
    uStack_160 = uVar19;
    memcpy(_Dst,pppppppuVar18,local_148);
    memcpy((void *)(local_148 + (longlong)_Dst),ppppppppvVar11,local_108);
    *(undefined1 *)((longlong)_Dst + uVar2) = 0;
    ppvVar24 = &local_138;
    FUN_1404858f0(local_b8,0,&local_f8,ppvVar24,(char *)&local_178);
    if (0xf < uStack_160) {
      pppppppuVar18 = (undefined8 *******)local_178;
      if ((0xfff < uStack_160 + 1) &&
         (pppppppuVar18 = (undefined8 *******)local_178[-1],
         0x1f < (ulonglong)((longlong)local_178 + (-8 - (longlong)pppppppuVar18)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar18);
    }
    local_168 = 0;
    uStack_160 = 0xf;
    local_178 = (undefined8 ******)((ulonglong)local_178 & 0xffffffffffffff00);
    if (local_b8[0] == '\0') {
      plVar3 = (longlong *)*param_1;
      pcVar4 = *(code **)(*plVar3 + 8);
      pppppppuVar18 = local_90;
      if (0xf < local_78) {
        pppppppuVar18 = (undefined8 *******)local_90[0];
      }
      plVar6 = FUN_140482120(local_198,"AES GCM decrypt failed: %s",pppppppuVar18,ppvVar24);
      (*pcVar4)(plVar3,3,plVar6);
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
      FUN_14044baf0((longlong)local_b8);
      if (0xf < uVar5) {
        ppppppppvVar11 = pppppppvVar15;
        if ((0xfff < uVar5 + 1) &&
           (ppppppppvVar11 = pppppppvVar15[-1],
           0x1f < (ulonglong)((longlong)pppppppvVar15 + (-8 - (longlong)ppppppppvVar11))))
        goto LAB_140455043;
        thunk_FUN_140e3676c(ppppppppvVar11);
      }
      if (0xf < uVar9) {
        if (0xfff < uVar9 + 1) {
          uVar9 = (longlong)pppppppuVar16 + (-8 - (longlong)pppppppuVar16[-1]);
          pppppppuVar16 = (undefined8 *******)pppppppuVar16[-1];
          goto joined_r0x000140454f70;
        }
        goto LAB_140454c4b;
      }
      goto LAB_140454c51;
    }
    local_d8 = (void *)CONCAT71(uStack_af,local_b0);
    uStack_d0 = uStack_a8;
    local_c8 = local_a0;
    uStack_c0 = uStack_98;
    local_a0 = 0;
    uStack_98 = 0xf;
    local_b0 = 0;
    FUN_1404542c0(param_1,param_2,param_4,param_5,&local_d8);
    if (0xf < uStack_c0) {
      pvVar17 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pvVar17 = *(void **)((longlong)local_d8 + -8),
         0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar17)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar17);
    }
    local_c8 = 0;
    uStack_c0 = 0xf;
    local_d8 = (void *)((ulonglong)local_d8 & 0xffffffffffffff00);
    FUN_14044baf0((longlong)local_b8);
    if (0xf < uVar5) {
      ppppppppvVar11 = pppppppvVar15;
      if ((0xfff < uVar5 + 1) &&
         (ppppppppvVar11 = pppppppvVar15[-1],
         0x1f < (ulonglong)((longlong)pppppppvVar15 + (-8 - (longlong)ppppppppvVar11)))) {
LAB_140455043:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppppppvVar11);
    }
    if (0xf < uVar9) {
      pppppppuVar18 = pppppppuVar16;
      if ((0xfff < uVar9 + 1) &&
         (pppppppuVar18 = (undefined8 *******)pppppppuVar16[-1],
         0x1f < (ulonglong)((longlong)pppppppuVar16 + (-8 - (longlong)pppppppuVar18))))
      goto LAB_14045507e;
      thunk_FUN_140e3676c(pppppppuVar18);
    }
    if (0xf < uStack_120) {
      pvVar17 = local_138;
      if ((0xfff < uStack_120 + 1) &&
         (pvVar17 = *(void **)((longlong)local_138 + -8),
         0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)pvVar17)))) goto LAB_1404550c0;
      thunk_FUN_140e3676c(pvVar17);
    }
    local_138 = (void *)((ulonglong)local_138 & 0xffffffffffffff00);
    if (uStack_e0 < 0x10) {
      return param_2;
    }
    pvVar17 = local_f8;
    if (uStack_e0 + 1 < 0x1000) goto LAB_140454ccb;
    pvVar17 = *(void **)((longlong)local_f8 + -8);
    lVar10 = (longlong)local_f8 - (longlong)pvVar17;
  }
  if (0x1f < lVar10 - 8U) {
    uStack_120 = 0xf;
    local_128 = 0;
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140454ccb:
  uStack_120 = 0xf;
  local_128 = 0;
  thunk_FUN_140e3676c(pvVar17);
  return param_2;
}

/* [VA: 0x14125c620 | MOBILeditForensic.exe.c:3268322] */
void FUN_14125c620(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::_anon_0060A80F::CAndroidDeviceKeystore::vftable;
  FUN_14040e620(param_1 + 3);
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
  return;
}

/* [VA: 0x14125c690 | MOBILeditForensic.exe.c:3268357] */
void FUN_14125c690(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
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

/* [VA: 0x14125c6e0 | MOBILeditForensic.exe.c:3268390] */
undefined8 * FUN_14125c6e0(undefined8 *param_1,uint param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::_anon_0060A80F::CAndroidDeviceKeystore::vftable;
  FUN_14040e620(param_1 + 3);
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
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14125c770 | MOBILeditForensic.exe.c:3268428] */
void * FUN_14125c770(void *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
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

/* [VA: 0x14125c7f0 | MOBILeditForensic.exe.c:3268464] */
void * FUN_14125c7f0(void *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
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

/* [VA: 0x14125c870 | MOBILeditForensic.exe.c:3268500] */
undefined8 *
FUN_14125c870(undefined8 *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  longlong *plVar7;
  TypeDescriptor *pTVar8;
  TypeDescriptor *pTVar9;
  undefined8 *local_res18;
  longlong *local_res20;
  longlong local_48;
  longlong *plStack_40;
  longlong local_38;
  longlong *plStack_30;
  
  lVar4 = FUN_140111d50(param_2,param_2,param_3,param_4);
  pTVar9 = &qsources::CDeviceSource::RTTI_Type_Descriptor;
  pTVar8 = &qsources::CSource::RTTI_Type_Descriptor;
  uVar6 = 0;
  lVar4 = __RTDynamicCast(lVar4);
  if (lVar4 == 0) {
    lVar4 = FUN_140111d50(param_2,uVar6,pTVar8,pTVar9);
    pTVar9 = &qunlocking::CPhysicalImageSource::RTTI_Type_Descriptor;
    pTVar8 = &qsources::CSource::RTTI_Type_Descriptor;
    lVar4 = __RTDynamicCast(lVar4,0,&qsources::CSource::RTTI_Type_Descriptor,
                            &qunlocking::CPhysicalImageSource::RTTI_Type_Descriptor,0);
    if (lVar4 == 0) {
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidKeystore.cpp"
                             ,0x45);
      QTextStream::operator<<((QTextStream *)*puVar5,"Source not supported");
      if (local_res18 != (undefined8 *)0x0) {
        (**(code **)*local_res18)(local_res18,1);
      }
      *param_1 = 0;
    }
    else {
      puVar5 = (undefined8 *)FUN_140e361a4(0x20);
      local_res18 = puVar5;
      if (puVar5 == (undefined8 *)0x0) {
        puVar5 = (undefined8 *)0x0;
      }
      else {
        if (param_2[1] != 0) {
          LOCK();
          piVar1 = (int *)(param_2[1] + 8);
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        local_48 = *param_2;
        plStack_40 = (longlong *)param_2[1];
        local_res20 = &local_38;
        if (plStack_40 != (longlong *)0x0) {
          LOCK();
          *(int *)(plStack_40 + 1) = (int)plStack_40[1] + 1;
          UNLOCK();
        }
        plVar7 = &local_48;
        local_38 = local_48;
        plStack_30 = plStack_40;
        FUN_14125c580(puVar5,plVar7);
        *puVar5 = qunlocking::_anon_0060A80F::CAndroidPhysicalImageKeystore::vftable;
        lVar4 = FUN_140111d50(&local_38,plVar7,pTVar8,pTVar9);
        lVar4 = __RTDynamicCast(lVar4,0,&qsources::CSource::RTTI_Type_Descriptor,
                                &qunlocking::CPhysicalImageSource::RTTI_Type_Descriptor,0);
        uVar6 = FUN_1403a5c80(lVar4);
        plVar7 = plStack_30;
        puVar5[3] = uVar6;
        if (plStack_30 != (longlong *)0x0) {
          LOCK();
          plVar2 = plStack_30 + 1;
          lVar4 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar4 == 1) {
            (**(code **)*plStack_30)(plStack_30);
            LOCK();
            piVar1 = (int *)((longlong)plVar7 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar7 + 8))(plVar7);
            }
          }
        }
      }
      *param_1 = puVar5;
    }
    FUN_140103ba0((longlong)param_2);
  }
  else {
    puVar5 = (undefined8 *)FUN_140e361a4(0x40);
    local_res18 = puVar5;
    if (puVar5 == (undefined8 *)0x0) {
      puVar5 = (undefined8 *)0x0;
    }
    else {
      if (param_2[1] != 0) {
        LOCK();
        piVar1 = (int *)(param_2[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_48 = *param_2;
      plStack_40 = (longlong *)param_2[1];
      local_res20 = &local_38;
      if (plStack_40 != (longlong *)0x0) {
        LOCK();
        *(int *)(plStack_40 + 1) = (int)plStack_40[1] + 1;
        UNLOCK();
      }
      local_38 = local_48;
      plStack_30 = plStack_40;
      FUN_14125c580(puVar5,&local_48);
      *puVar5 = qunlocking::_anon_0060A80F::CAndroidDeviceKeystore::vftable;
      if (plStack_30 != (longlong *)0x0) {
        LOCK();
        *(int *)(plStack_30 + 1) = (int)plStack_30[1] + 1;
        UNLOCK();
      }
      local_48 = local_38;
      plStack_40 = plStack_30;
      FUN_14040e410(puVar5 + 3,&local_48,1);
      plVar7 = plStack_30;
      if (plStack_30 != (longlong *)0x0) {
        LOCK();
        plVar2 = plStack_30 + 1;
        lVar4 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)*plStack_30)(plStack_30);
          LOCK();
          piVar1 = (int *)((longlong)plVar7 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar7 + 8))(plVar7);
          }
        }
      }
    }
    *param_1 = puVar5;
    plVar7 = (longlong *)param_2[1];
    if (plVar7 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar7 + 1;
      lVar4 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)*plVar7)(plVar7);
        LOCK();
        piVar1 = (int *)((longlong)plVar7 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar7 + 8))(plVar7);
        }
      }
    }
  }
  return param_1;
}

/* [VA: 0x14125cb60 | MOBILeditForensic.exe.c:3268676] */
ulonglong FUN_14125cb60(QTypedArrayData<> *param_1,QString *param_2,QString *param_3,
                       undefined8 param_4,undefined8 param_5,QString *param_6,longlong *param_7,
                       undefined8 param_8,undefined8 param_9,undefined8 param_10)

{
  QMapNodeBase *pQVar1;
  int *piVar2;
  QMapNodeBase QVar3;
  uint uVar4;
  char cVar5;
  byte bVar6;
  longlong lVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  QMapNodeBase *this;
  QString *pQVar10;
  ulonglong uVar11;
  QString *pQVar12;
  uint uVar13;
  void *pvVar14;
  bool bVar15;
  QTypedArrayData<> *local_res8;
  QString *local_res10;
  QString *local_res18;
  undefined8 local_res20;
  void *local_90;
  undefined8 local_88;
  QMapNodeBase *local_80;
  QString local_78 [8];
  void *local_70;
  undefined8 uStack_68;
  ulonglong local_58;
  char local_50;
  QString local_48 [16];
  
  local_res8 = param_1;
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  cVar5 = (**(code **)(*(longlong *)param_1 + 8))(param_1,param_10);
  if (cVar5 == '\0') {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidKeystore.cpp"
                           ,0x66);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Cannot init keystore");
    if (local_res8 != (QTypedArrayData<> *)0x0) {
      pQVar9 = (QTextStream *)(*(code *)**(undefined8 **)local_res8)(local_res8,1);
    }
    uVar11 = (ulonglong)pQVar9 & 0xffffffffffffff00;
  }
  else {
    local_90 = (void *)0x0;
    local_88 = 0;
    local_90 = (void *)FUN_140e361a4(0x58);
    *(void **)local_90 = local_90;
    *(void **)((longlong)local_90 + 8) = local_90;
    *(void **)((longlong)local_90 + 0x10) = local_90;
    *(undefined2 *)((longlong)local_90 + 0x18) = 0x101;
    puVar8 = (undefined8 *)QString::toStdString(param_6);
    FUN_14047f720((longlong *)&local_90,puVar8,1);
    if (0xf < local_58) {
      pvVar14 = local_70;
      if ((0xfff < local_58 + 1) &&
         (pvVar14 = *(void **)((longlong)local_70 + -8),
         0x1f < (ulonglong)((longlong)local_70 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    lVar7 = *param_7;
    if (*(longlong *)(lVar7 + 0x10) == 0) {
      this = (QMapNodeBase *)(lVar7 + 8);
    }
    else {
      this = *(QMapNodeBase **)(lVar7 + 0x20);
    }
    for (; local_80 = this, this != (QMapNodeBase *)(*param_7 + 8);
        this = QMapNodeBase::nextNode(this)) {
      uVar4 = *(uint *)(this + 0x18);
      pQVar1 = this + 0x20;
      local_50 = -1;
      QVar3 = this[0x40];
      if (QVar3 != (QMapNodeBase)0xff) {
        if (QVar3 == (QMapNodeBase)0x0) {
          FUN_140293c50(&local_70,(undefined8 *)pQVar1);
          local_50 = '\0';
        }
        else if (QVar3 == (QMapNodeBase)0x1) {
          local_70 = (void *)CONCAT44(local_70._4_4_,*(undefined4 *)pQVar1);
          local_50 = '\x01';
        }
        else {
          local_70 = *(void **)pQVar1;
          local_50 = '\x02';
        }
      }
      uVar13 = uVar4 & 0xf0000000;
      if (uVar13 < 0x60000001) {
        if (uVar13 != 0x60000000) {
          if ((uVar13 + 0xf0000000 & 0xcfffffff) == 0) goto LAB_14125cdb0;
          if (uVar13 != 0x50000000) goto LAB_14125cdd0;
        }
LAB_14125cd6e:
        if (local_50 != '\x02') {
                    // WARNING: Subroutine does not return
          FUN_1401ea010();
        }
        FUN_14047f570((longlong *)&local_90,uVar4,local_70);
      }
      else if (uVar13 == 0x70000000) {
LAB_14125cdb0:
        if (local_50 != '\x01') {
                    // WARNING: Subroutine does not return
          FUN_1401ea010();
        }
        FUN_14047f420((longlong *)&local_90,uVar4,(uint)local_70);
      }
      else if ((uVar13 + 0x80000000 & 0xefffffff) == 0) {
        if (local_50 != '\0') {
                    // WARNING: Subroutine does not return
          FUN_1401ea010();
        }
        FUN_14047f340((longlong *)&local_90,uVar4,&local_70);
      }
      else if (uVar13 == 0xa0000000) goto LAB_14125cd6e;
LAB_14125cdd0:
      if (((local_50 != -1) && (local_50 == '\0')) && (0xf < local_58)) {
        pvVar14 = local_70;
        if ((0xfff < local_58 + 1) &&
           (pvVar14 = *(void **)((longlong)local_70 + -8),
           0x1f < (ulonglong)((longlong)local_70 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar14);
      }
    }
    if (*(longlong *)(param_1 + 0x10) != 0) {
      LOCK();
      piVar2 = (int *)(*(longlong *)(param_1 + 0x10) + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    local_70 = *(void **)(param_1 + 8);
    uStack_68 = *(undefined8 *)(param_1 + 0x10);
    pQVar10 = FUN_14125dab0((QString *)&local_80,(longlong *)&local_70,local_res18,param_4);
    uVar11 = FUN_140bc9120(param_2);
    bVar15 = (char)uVar11 == '\0';
    if (bVar15) {
      pQVar12 = (QString *)QString::QString(local_78,param_2);
    }
    else {
      local_res8 = QString::fromAscii_helper((char *)&PTR_143021428,0);
      pQVar12 = (QString *)&local_res8;
    }
    FUN_140104000(local_48,pQVar12,pQVar10);
    if (bVar15) {
      QString::~QString(local_78);
    }
    else {
      QString::~QString((QString *)&local_res8);
    }
    QString::~QString((QString *)&local_80);
    bVar6 = (**(code **)(*(longlong *)param_1 + 0x10))
                      (param_1,local_48,local_res20,param_5,param_6,&local_90,param_8,param_9,
                       param_10);
    QString::~QString(local_48);
    FUN_1403e9060(&local_90,&local_90,*(longlong **)((longlong)local_90 + 8));
    thunk_FUN_140e3676c(local_90);
    uVar11 = (ulonglong)bVar6;
  }
  return uVar11;
}

/* [VA: 0x14125d000 | MOBILeditForensic.exe.c:3268854] */
undefined8
FUN_14125d000(longlong param_1,QString *param_2,QString *param_3,QString *param_4,QString *param_5,
             longlong *param_6,QByteArray *param_7,QByteArray *param_8)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  longlong lVar6;
  QString *pQVar7;
  QByteArray *this;
  QJsonDocument *this_00;
  char *pcVar8;
  longlong *plVar9;
  undefined8 extraout_RAX;
  void *pvVar10;
  longlong local_res8;
  undefined8 in_stack_fffffffffffffee8;
  uint uVar11;
  QTypedArrayData<> *local_108;
  longlong *local_100 [2];
  longlong *local_f0;
  QJsonValue local_e8 [24];
  QJsonObject local_d0 [24];
  longlong local_b8;
  longlong *plStack_b0;
  void *local_a8 [3];
  ulonglong local_90;
  longlong local_88;
  longlong *plStack_80;
  undefined **local_78 [3];
  QByteArray local_60 [8];
  undefined8 local_58 [2];
  longlong local_48;
  longlong local_40;
  void *local_30 [3];
  ulonglong local_18;
  
  uVar11 = (uint)((ulonglong)in_stack_fffffffffffffee8 >> 0x20);
  lVar6 = FUN_140111d50((longlong *)(param_1 + 8),param_2,param_3,param_4);
  lVar6 = __RTDynamicCast(lVar6,0,&qsources::CSource::RTTI_Type_Descriptor,
                          &qsources::CDeviceSource::RTTI_Type_Descriptor,(ulonglong)uVar11 << 0x20);
  QJsonObject::QJsonObject(local_d0);
  QJsonValue::QJsonValue(local_e8,param_2);
  local_108 = QString::fromAscii_helper("sourcePackageUID",0x10);
  QJsonObject::insert(local_d0,(QString *)local_100,(QJsonValue *)&local_108);
  QString::~QString((QString *)&local_108);
  QJsonValue::~QJsonValue(local_e8);
  QJsonValue::QJsonValue(local_e8,param_3);
  local_108 = QString::fromAscii_helper("keyStore",8);
  QJsonObject::insert(local_d0,(QString *)local_100,(QJsonValue *)&local_108);
  QString::~QString((QString *)&local_108);
  QJsonValue::~QJsonValue(local_e8);
  QJsonValue::QJsonValue(local_e8,param_4);
  local_108 = QString::fromAscii_helper("keyAlias",8);
  QJsonObject::insert(local_d0,(QString *)local_100,(QJsonValue *)&local_108);
  QString::~QString((QString *)&local_108);
  QJsonValue::~QJsonValue(local_e8);
  QJsonValue::QJsonValue(local_e8,param_5);
  local_108 = QString::fromAscii_helper("transformation",0xe);
  QJsonObject::insert(local_d0,(QString *)local_100,(QJsonValue *)&local_108);
  QString::~QString((QString *)&local_108);
  QJsonValue::~QJsonValue(local_e8);
  FUN_14047ed10(param_6,local_a8,0x900003e8,&PTR_143021428);
  pQVar7 = (QString *)QString::fromStdString((basic_string<> *)&local_b8);
  QJsonValue::QJsonValue(local_e8,pQVar7);
  local_108 = QString::fromAscii_helper("aad",3);
  QJsonObject::insert(local_d0,(QString *)local_100,(QJsonValue *)&local_108);
  QString::~QString((QString *)&local_108);
  QJsonValue::~QJsonValue(local_e8);
  QString::~QString((QString *)&local_b8);
  if (0xf < local_90) {
    pvVar10 = local_a8[0];
    if ((0xfff < local_90 + 1) &&
       (pvVar10 = *(void **)((longlong)local_a8[0] + -8),
       0x1f < (ulonglong)((longlong)local_a8[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  FUN_14047ed10(param_6,local_30,0x900003e9,&PTR_143021428);
  this = (QByteArray *)QByteArray::fromStdString((basic_string<> *)local_100);
  QByteArray::toBase64(this);
  pQVar7 = (QString *)QString::fromLocal8Bit((QByteArray *)&local_b8);
  QJsonValue::QJsonValue((QJsonValue *)local_a8,pQVar7);
  local_108 = QString::fromAscii_helper("iv",2);
  QJsonObject::insert(local_d0,(QString *)local_e8,(QJsonValue *)&local_108);
  QString::~QString((QString *)&local_108);
  QJsonValue::~QJsonValue((QJsonValue *)local_a8);
  QString::~QString((QString *)&local_b8);
  QByteArray::~QByteArray((QByteArray *)&local_f0);
  QByteArray::~QByteArray((QByteArray *)local_100);
  if (0xf < local_18) {
    pvVar10 = local_30[0];
    if ((0xfff < local_18 + 1) &&
       (pvVar10 = *(void **)((longlong)local_30[0] + -8),
       0x1f < (ulonglong)((longlong)local_30[0] + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  QByteArray::toBase64(param_7);
  pQVar7 = (QString *)QString::fromLocal8Bit((QByteArray *)local_100);
  QJsonValue::QJsonValue((QJsonValue *)local_a8,pQVar7);
  local_108 = QString::fromAscii_helper("data",4);
  QJsonObject::insert(local_d0,(QString *)local_e8,(QJsonValue *)&local_108);
  QString::~QString((QString *)&local_108);
  QJsonValue::~QJsonValue((QJsonValue *)local_a8);
  QString::~QString((QString *)local_100);
  QByteArray::~QByteArray((QByteArray *)&local_f0);
  this_00 = (QJsonDocument *)QJsonDocument::QJsonDocument((QJsonDocument *)local_100,local_d0);
  QJsonDocument::toJson(this_00,(JsonFormat)&local_res8);
  QJsonDocument::~QJsonDocument((QJsonDocument *)local_100);
  iVar3 = *(int *)(local_res8 + 4);
  pcVar8 = QByteArray::data((QByteArray *)&local_res8);
  FUN_140305580(local_58,(longlong)pcVar8,(longlong)iVar3);
  plVar4 = *(longlong **)(lVar6 + 0x48);
  local_f0 = plVar4;
  if (plVar4 == (longlong *)0x0) {
    plVar9 = FUN_140344f90(local_100);
    plVar9 = (longlong *)FUN_140111c70(plVar9);
    if (local_100[0] != (longlong *)0x0) {
      LOCK();
      plVar2 = local_100[0] + 2;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if (((int)lVar5 == 1) && (local_100[0] != (longlong *)0x0)) {
        (**(code **)(*local_100[0] + 0x18))(local_100[0],1);
      }
    }
  }
  else {
    LOCK();
    *(int *)(plVar4 + 2) = (int)plVar4[2] + 1;
    UNLOCK();
    plVar9 = plVar4;
  }
  FUN_140344b60(plVar9,&local_88);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar9 = plVar4 + 2;
    lVar5 = *plVar9;
    *(int *)plVar9 = (int)*plVar9 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar4 + 0x18))(plVar4,1);
    }
  }
  FUN_140301020(local_78);
  local_78[0] = qdrvman::CByteArrayOutputStream::vftable;
  QByteArray::QByteArray(local_60);
  plVar4 = *(longlong **)(lVar6 + 0x48);
  local_f0 = plVar4;
  if (plVar4 == (longlong *)0x0) {
    plVar9 = FUN_140344f90(local_100);
    FUN_140111c70(plVar9);
    if (local_100[0] != (longlong *)0x0) {
      LOCK();
      plVar9 = local_100[0] + 2;
      lVar6 = *plVar9;
      *(int *)plVar9 = (int)*plVar9 + -1;
      UNLOCK();
      if (((int)lVar6 == 1) && (local_100[0] != (longlong *)0x0)) {
        (**(code **)(*local_100[0] + 0x18))(local_100[0],1);
      }
    }
  }
  else {
    LOCK();
    *(int *)(plVar4 + 2) = (int)plVar4[2] + 1;
    UNLOCK();
  }
  if (plStack_80 != (longlong *)0x0) {
    LOCK();
    *(int *)(plStack_80 + 1) = (int)plStack_80[1] + 1;
    UNLOCK();
  }
  local_b8 = local_88;
  plStack_b0 = plStack_80;
  FUN_1403462e0(&local_b8,0xa000007,0,local_58,local_40 - local_48,local_78);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar9 = plVar4 + 2;
    lVar6 = *plVar9;
    *(int *)plVar9 = (int)*plVar9 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)(*plVar4 + 0x18))(plVar4,1);
    }
  }
  QByteArray::clear(param_8);
  QByteArray::QByteArray((QByteArray *)&local_108,local_60);
  QByteArray::append(param_8,(QByteArray *)&local_108);
  QByteArray::~QByteArray((QByteArray *)&local_108);
  QByteArray::~QByteArray(local_60);
  FUN_140301040(local_78);
  if (plStack_80 != (longlong *)0x0) {
    LOCK();
    plVar4 = plStack_80 + 1;
    lVar6 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plStack_80)(plStack_80);
      LOCK();
      piVar1 = (int *)((longlong)plStack_80 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plStack_80 + 8))(plStack_80);
      }
    }
  }
  FUN_140301430(local_58);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  QJsonObject::~QJsonObject(local_d0);
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}

/* [VA: 0x14125d750 | MOBILeditForensic.exe.c:3269081] */
longlong FUN_14125d750(longlong param_1,QString *param_2,QString *param_3,QString *param_4,
                      QString *param_5,longlong *param_6,QByteArray *param_7,QByteArray *param_8,
                      longlong param_9)

{
  int *piVar1;
  int iVar2;
  undefined8 uVar3;
  longlong lVar4;
  QString *pQVar5;
  QString *pQVar6;
  QString *pQVar7;
  longlong local_38;
  undefined8 uStack_30;
  
  pQVar5 = param_2;
  pQVar6 = param_3;
  pQVar7 = param_4;
  uVar3 = FUN_14040f3f0(param_1 + 0x18,param_2,param_3,param_4,param_5,param_6,param_7,param_8,
                        param_9);
  if ((char)uVar3 == '\0') {
    if (*(longlong *)(param_1 + 0x10) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(param_1 + 0x10) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_38 = *(longlong *)(param_1 + 8);
    uStack_30 = *(undefined8 *)(param_1 + 0x10);
    iVar2 = FUN_140cadb90(&local_38,pQVar5,pQVar6,pQVar7);
    if ((iVar2 - 1U & 0xfffffffb) == 0) {
      lVar4 = FUN_14125d000(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8);
    }
    else {
      lVar4 = (ulonglong)(uint3)(iVar2 - 1U >> 8) << 8;
    }
  }
  else {
    lVar4 = CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
  }
  return lVar4;
}

/* [VA: 0x14125d850 | MOBILeditForensic.exe.c:3269126] */
ulonglong FUN_14125d850(longlong param_1,QString *param_2,QString *param_3,QString *param_4,
                       undefined8 param_5,longlong *param_6,QByteArray *param_7,QByteArray *param_8)

{
  longlong lVar1;
  void *pvVar2;
  bool bVar3;
  byte bVar4;
  undefined7 extraout_var;
  undefined8 uVar6;
  uint *puVar7;
  longlong **pplVar8;
  QByteArray *pQVar9;
  void *pvVar10;
  basic_string<> local_res8 [8];
  void *local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  ulonglong uStack_80;
  undefined1 local_78;
  undefined7 uStack_77;
  undefined8 local_68;
  ulonglong uStack_60;
  undefined1 local_58;
  undefined7 uStack_57;
  undefined8 local_48;
  ulonglong uStack_40;
  void *local_38;
  ulonglong local_20;
  undefined1 *puVar5;
  
  puVar5 = (undefined1 *)register0x00000020;
  if (*(longlong *)(param_1 + 0x18) != 0) {
    bVar3 = QString::operator==(param_3,"AndroidKeyStore");
    puVar5 = (undefined1 *)CONCAT71(extraout_var,bVar3);
    if (bVar3) {
      uStack_90 = 0;
      local_88 = 0;
      uStack_80 = 0xf;
      local_98 = (void *)0x0;
      lVar1 = *(longlong *)(param_1 + 0x18);
      uVar6 = QByteArray::toStdString(param_7);
      puVar7 = (uint *)QString::toStdString(param_4);
      pplVar8 = (longlong **)QString::toStdString(param_2);
      bVar4 = FUN_1403ec270(lVar1,pplVar8,puVar7,param_6,uVar6,(longlong)&local_98);
      if (0xf < uStack_60) {
        pvVar2 = (void *)CONCAT71(uStack_77,local_78);
        pvVar10 = pvVar2;
        if ((0xfff < uStack_60 + 1) &&
           (pvVar10 = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      local_68 = 0;
      uStack_60 = 0xf;
      local_78 = 0;
      if (0xf < uStack_40) {
        pvVar2 = (void *)CONCAT71(uStack_57,local_58);
        pvVar10 = pvVar2;
        if ((0xfff < uStack_40 + 1) &&
           (pvVar10 = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      local_48 = 0;
      uStack_40 = 0xf;
      local_58 = 0;
      if (0xf < local_20) {
        pvVar10 = local_38;
        if ((0xfff < local_20 + 1) &&
           (pvVar10 = *(void **)((longlong)local_38 + -8),
           0x1f < (ulonglong)((longlong)local_38 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      pQVar9 = (QByteArray *)QByteArray::fromStdString(local_res8);
      QByteArray::operator=(param_8,pQVar9);
      QByteArray::~QByteArray((QByteArray *)local_res8);
      if (0xf < uStack_80) {
        pvVar10 = local_98;
        if ((0xfff < uStack_80 + 1) &&
           (pvVar10 = *(void **)((longlong)local_98 + -8),
           0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      return (ulonglong)bVar4;
    }
  }
  return (ulonglong)puVar5 & 0xffffffffffffff00;
}

/* [VA: 0x14125dab0 | MOBILeditForensic.exe.c:3269230] */
QString * FUN_14125dab0(QString *param_1,longlong *param_2,QString *param_3,undefined8 param_4)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  bool bVar4;
  longlong *plVar5;
  QListData *pQVar6;
  undefined8 *puVar7;
  void **ppvVar8;
  void **ppvVar9;
  longlong *plVar10;
  QString *pQVar11;
  undefined1 *puVar12;
  undefined2 *puVar13;
  longlong local_res20;
  Data *local_128;
  QTypedArrayData<> *local_120;
  QTypedArrayData<> *local_118;
  QString local_110 [8];
  QChar local_108 [8];
  Data *local_100;
  longlong *local_f8;
  QString local_f0 [8];
  longlong *local_e8;
  undefined **local_e0 [3];
  QByteArray local_c8 [16];
  QString local_b8 [8];
  QDateTime local_b0 [8];
  QDateTime local_a8 [8];
  QDateTime local_a0 [16];
  QByteArray local_90 [16];
  void *local_80 [4];
  undefined8 local_60 [5];
  
  local_128 = (Data *)shared_null_exref;
  plVar5 = (longlong *)FUN_140111d50(param_2,param_2,param_3,param_4);
  local_118 = QString::fromAscii_helper("/data/system",0xc);
  pQVar6 = FUN_140596ab0((QListData *)&local_120,(QString *)&local_118);
  local_res20._0_4_ = 0;
  plVar10 = &local_res20;
  pQVar11 = local_f0;
  puVar7 = (undefined8 *)FUN_140bbbdf0(plVar5,pQVar11,(int *)plVar10,pQVar6,0,&local_128,0);
  (**(code **)(*(longlong *)*puVar7 + 0xa8))();
  if (local_e8 != (longlong *)0x0) {
    LOCK();
    plVar5 = local_e8 + 1;
    lVar3 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*local_e8)(local_e8);
      LOCK();
      piVar1 = (int *)((longlong)local_e8 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_e8 + 8))(local_e8);
      }
    }
  }
  thunk_FUN_14010aaa0(&local_120);
  QString::~QString((QString *)&local_118);
  if (1 < *(uint *)local_128) {
    pQVar11 = (QString *)(ulonglong)*(uint *)(local_128 + 4);
    FUN_14015c320((QListData *)&local_128,*(uint *)(local_128 + 4));
  }
  ppvVar8 = QListData::begin((QListData *)&local_128);
  if (1 < *(uint *)local_128) {
    pQVar11 = (QString *)(ulonglong)*(uint *)(local_128 + 4);
    FUN_14015c320((QListData *)&local_128,*(uint *)(local_128 + 4));
  }
  ppvVar9 = QListData::end((QListData *)&local_128);
  do {
    if (ppvVar8 == ppvVar9) {
      pQVar11 = (QString *)
                QString::QString((QString *)&local_120,"package UID couldn\'t be retrieved. (%1)");
      puVar12 = FUN_140150b10((undefined1 *)&local_res20,0x20);
      puVar13 = (undefined2 *)QChar::QChar(local_108,*puVar12);
      pQVar11 = (QString *)QString::arg(pQVar11,&local_100,param_3,0,*puVar13);
      FUN_14010a2a0(local_60,pQVar11);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_60,(ThrowInfo *)&DAT_1434a1fe0);
    }
    plVar5 = *ppvVar8;
    plVar10 = (longlong *)FUN_140111d50(param_2,pQVar11,plVar10,pQVar6);
    pQVar6 = (QListData *)CONCAT71((int7)((ulonglong)pQVar6 >> 8),1);
    pQVar11 = (QString *)FUN_140bbb500(plVar10,local_b8,plVar5,'\x01');
    bVar4 = QString::operator==(pQVar11,"packages.list");
    plVar10 = *(longlong **)((longlong)local_80[0] + 8);
    FUN_14014ff90(local_80,local_80,plVar10);
    pQVar11 = (QString *)0x40;
    thunk_FUN_140e3676c(local_80[0]);
    QByteArray::~QByteArray(local_90);
    QDateTime::~QDateTime(local_a0);
    QDateTime::~QDateTime(local_a8);
    QDateTime::~QDateTime(local_b0);
    QString::~QString(local_b8);
    if (bVar4) {
      FUN_140301020(local_e0);
      local_e0[0] = qdrvman::CByteArrayOutputStream::vftable;
      QByteArray::QByteArray(local_c8);
      plVar10 = (longlong *)FUN_140111d50(param_2,pQVar11,plVar10,pQVar6);
      pQVar6 = (QListData *)local_e0;
      puVar7 = (undefined8 *)FUN_140bbca10(plVar10,&local_100,plVar5,pQVar6);
      (**(code **)(*(longlong *)*puVar7 + 0xa8))();
      plVar10 = local_f8;
      if (local_f8 != (longlong *)0x0) {
        LOCK();
        plVar5 = local_f8 + 1;
        lVar3 = *plVar5;
        *(int *)plVar5 = (int)*plVar5 + -1;
        UNLOCK();
        if ((int)lVar3 == 1) {
          (**(code **)*local_f8)(local_f8);
          LOCK();
          piVar1 = (int *)((longlong)plVar10 + 0xc);
          iVar2 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar2 == 1) {
            (**(code **)(*plVar10 + 8))(plVar10);
          }
        }
      }
      QByteArray::QByteArray((QByteArray *)&local_res20,local_c8);
      QString::QString((QString *)&local_118,(QByteArray *)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      QString::QString(local_110);
      plVar10 = (longlong *)&DAT_00000003;
      pQVar11 = (QString *)&local_118;
      QTextStream::QTextStream((QTextStream *)local_f0);
      bVar4 = QTextStream::atEnd((QTextStream *)local_f0);
      while (!bVar4) {
        pQVar11 = (QString *)QTextStream::readLine((QTextStream *)local_f0,(__int64)&local_120);
        QString::operator=(local_110,pQVar11);
        QString::~QString((QString *)&local_120);
        plVar10 = (longlong *)0x1;
        pQVar11 = param_3;
        bVar4 = QString::startsWith(local_110,param_3,1);
        if (bVar4) {
          local_120 = QString::fromAscii_helper(" ",1);
          pQVar6 = (QListData *)QString::split(local_110,&local_100,&local_120,0,1);
          pQVar11 = (QString *)QListData::at(pQVar6,1);
          QString::QString(param_1,pQVar11);
          if (*(int *)local_100 != 0) {
            if (*(int *)local_100 == -1) goto LAB_14125df1c;
            LOCK();
            iVar2 = *(int *)local_100;
            *(int *)local_100 = *(int *)local_100 + -1;
            UNLOCK();
            if (iVar2 != 1) goto LAB_14125df1c;
          }
          iVar2 = *(int *)(local_100 + 8);
          pQVar11 = (QString *)(local_100 + ((longlong)*(int *)(local_100 + 0xc) + 2) * 8);
          while (pQVar11 != (QString *)(local_100 + ((longlong)iVar2 + 2) * 8)) {
            pQVar11 = pQVar11 + -8;
            QString::~QString(pQVar11);
          }
          QListData::dispose(local_100);
LAB_14125df1c:
          QString::~QString((QString *)&local_120);
          QTextStream::~QTextStream((QTextStream *)local_f0);
          QString::~QString(local_110);
          QString::~QString((QString *)&local_118);
          QByteArray::~QByteArray(local_c8);
          FUN_140301040(local_e0);
          if (*(int *)local_128 != 0) {
            if (*(int *)local_128 == -1) goto LAB_14125df94;
            LOCK();
            iVar2 = *(int *)local_128;
            *(int *)local_128 = *(int *)local_128 + -1;
            UNLOCK();
            if (iVar2 != 1) goto LAB_14125df94;
          }
          FUN_14015be10(&local_128,local_128);
LAB_14125df94:
          plVar10 = (longlong *)param_2[1];
          if (plVar10 != (longlong *)0x0) {
            LOCK();
            plVar5 = plVar10 + 1;
            lVar3 = *plVar5;
            *(int *)plVar5 = (int)*plVar5 + -1;
            UNLOCK();
            if ((int)lVar3 == 1) {
              (**(code **)*plVar10)(plVar10);
              LOCK();
              piVar1 = (int *)((longlong)plVar10 + 0xc);
              iVar2 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar2 == 1) {
                (**(code **)(*plVar10 + 8))(plVar10);
              }
            }
          }
          return param_1;
        }
        bVar4 = QTextStream::atEnd((QTextStream *)local_f0);
      }
      QTextStream::~QTextStream((QTextStream *)local_f0);
      QString::~QString(local_110);
      QString::~QString((QString *)&local_118);
      QByteArray::~QByteArray(local_c8);
      FUN_140301040(local_e0);
    }
    ppvVar8 = ppvVar8 + 1;
  } while( true );
}

/* [VA: 0x14125e060 | MOBILeditForensic.exe.c:3269444] */
void FUN_14125e060(longlong param_1,longlong param_2)

{
  FUN_1404101f0(param_1 + 0x18,param_2);
  return;
}

/* [VA: 0x14125e070 | MOBILeditForensic.exe.c:3269453] */
undefined1 FUN_14125e070(void)

{
  return 1;
}

/* [VA: 0x14125e080 | MOBILeditForensic.exe.c:3269461] */
longlong FUN_14125e080(QDir *param_1,undefined8 *param_2)

{
  char *pcVar1;
  void *pvVar2;
  bool bVar3;
  uint7 extraout_var;
  QFileInfo *this;
  undefined8 *puVar4;
  wchar_t *pwVar5;
  undefined8 *puVar6;
  uint7 extraout_var_00;
  uint7 uVar7;
  uint7 extraout_var_01;
  void *pvVar8;
  longlong lVar9;
  longlong lVar10;
  undefined8 *puVar11;
  wchar_t *_Src;
  QString local_res18 [8];
  QTypedArrayData<> *local_res20;
  QString local_b8 [8];
  void *local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  ulonglong uStack_98;
  QFileInfo local_90 [8];
  undefined8 *local_88;
  undefined2 local_80;
  undefined6 uStack_7e;
  undefined8 local_70;
  ulonglong local_68;
  void *local_60;
  ulonglong local_48;
  
  bVar3 = QDir::exists(param_1);
  uVar7 = extraout_var;
  if (bVar3) {
    puVar11 = param_2 + 1;
    local_88 = puVar11;
    if (param_2 != puVar11) {
      do {
        pcVar1 = (char *)*param_2;
        if (pcVar1 == (char *)0x0) {
          lVar9 = 0xffffffff;
        }
        else {
          lVar9 = -1;
          do {
            lVar9 = lVar9 + 1;
          } while (pcVar1[lVar9] != '\0');
        }
        local_res20 = QString::fromAscii_helper(pcVar1,(int)lVar9);
        QDir::filePath(param_1,local_res18);
        QString::~QString((QString *)&local_res20);
        bVar3 = QDir::exists(param_1,local_res18);
        if (!bVar3) {
          QString::~QString(local_res18);
          uVar7 = extraout_var_01;
          goto LAB_14125e3df;
        }
        this = (QFileInfo *)QFileInfo::QFileInfo(local_90,local_res18);
        QFileInfo::fileName(this);
        QFileInfo::~QFileInfo(local_90);
        puVar4 = FUN_141262000();
        pwVar5 = (wchar_t *)QString::toStdWString(local_b8);
        lVar9 = *(longlong *)(pwVar5 + 8);
        if (*(ulonglong *)(pwVar5 + 0xc) - lVar9 < 10) {
          pwVar5 = (wchar_t *)
                   FUN_140150050((undefined8 *)pwVar5,10,(ulonglong)(byte)local_res18[0],0,
                                 L"Resources/",10);
        }
        else {
          *(longlong *)(pwVar5 + 8) = lVar9 + 10;
          _Src = pwVar5;
          if (7 < *(ulonglong *)(pwVar5 + 0xc)) {
            _Src = *(wchar_t **)pwVar5;
          }
          if (((wchar_t *)((longlong)L"Resources/" + 0x13) < _Src) || (_Src + lVar9 < L"Resources/")
             ) {
            lVar10 = 10;
          }
          else if (L"Resources/" < _Src) {
            lVar10 = (longlong)(_Src + -0xa17f5db0) >> 1;
          }
          else {
            lVar10 = 0;
          }
          memmove(_Src + 10,_Src,lVar9 * 2 + 2);
          memcpy(_Src,L"Resources/",lVar10 * 2);
          memcpy(_Src + lVar10,L"Resources/" + lVar10 + 10,(10 - lVar10) * 2);
          puVar11 = local_88;
        }
        local_b0 = *(void **)pwVar5;
        uStack_a8 = *(undefined8 *)(pwVar5 + 4);
        local_a0 = *(undefined8 *)(pwVar5 + 8);
        uStack_98 = *(ulonglong *)(pwVar5 + 0xc);
        pwVar5[8] = L'\0';
        pwVar5[9] = L'\0';
        pwVar5[10] = L'\0';
        pwVar5[0xb] = L'\0';
        pwVar5[0xc] = L'\a';
        pwVar5[0xd] = L'\0';
        pwVar5[0xe] = L'\0';
        pwVar5[0xf] = L'\0';
        *pwVar5 = L'\0';
        puVar6 = (undefined8 *)QString::toStdWString(local_res18);
        FUN_141261f00((longlong)puVar4,puVar6,&local_b0);
        if (7 < local_68) {
          pvVar2 = (void *)CONCAT62(uStack_7e,local_80);
          pvVar8 = pvVar2;
          if ((0xfff < local_68 * 2 + 2) &&
             (pvVar8 = *(void **)((longlong)pvVar2 + -8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar8);
        }
        local_70 = 0;
        local_68 = 7;
        local_80 = 0;
        if (7 < uStack_98) {
          pvVar8 = local_b0;
          if ((0xfff < uStack_98 * 2 + 2) &&
             (pvVar8 = *(void **)((longlong)local_b0 + -8),
             0x1f < (ulonglong)((longlong)local_b0 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar8);
        }
        local_a0 = 0;
        uStack_98 = 7;
        local_b0 = (void *)((ulonglong)local_b0 & 0xffffffffffff0000);
        if (7 < local_48) {
          pvVar8 = local_60;
          if ((0xfff < local_48 * 2 + 2) &&
             (pvVar8 = *(void **)((longlong)local_60 + -8),
             0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar8);
        }
        QString::~QString(local_b8);
        QString::~QString(local_res18);
        param_2 = param_2 + 1;
        uVar7 = extraout_var_00;
      } while (param_2 != puVar11);
    }
    lVar9 = CONCAT71(uVar7,1);
  }
  else {
LAB_14125e3df:
    lVar9 = (ulonglong)uVar7 << 8;
  }
  return lVar9;
}
