/*
 * File: 07_fde_fulldisk_and_mtk_lba.c
 * Subsystem: Full-Disk Encryption (crypt_mnt_ftr 0xD0B5B1C4), TEE RSA-2048 Signing, Standard & MediaTek LBA ESSIV Block Decryptors
 * Original Units: CFullDisk, BlockDecryptor.cpp, PhysicalEncryptionInfo.cpp, CFbeMetadataBlockDecryptor
 * VA Ranges: 0x140455130..0x140457330, 0x140468df0..0x14046b0a0
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x140455130 | MOBILeditForensic.exe.c:717484] */
void FUN_140455130(undefined8 *param_1,char param_2,size_t param_3)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  undefined1 *puVar3;
  longlong lVar4;
  void *_Dst;
  
  if (0x7fffffffffffffff < param_3) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (param_3 < 0x10) {
    param_1[2] = param_3;
    param_1[3] = 0xf;
    memset(param_1,(int)param_2,param_3);
    *(undefined1 *)(param_3 + (longlong)param_1) = 0;
    return;
  }
  uVar2 = param_3 | 0xf;
  if (uVar2 < 0x8000000000000000) {
    if (uVar2 < 0x16) {
      uVar2 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar2 + 1);
    if (puVar1 == (undefined1 *)0x0) {
      _Dst = (void *)0x0;
      goto LAB_1404551fd;
    }
    if (puVar1 < (undefined1 *)0x1000) {
      _Dst = (void *)FUN_140e361a4((size_t)puVar1);
      goto LAB_1404551fd;
    }
    puVar3 = (undefined1 *)(uVar2 + 0x28);
    if (puVar3 <= puVar1) {
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
  }
  else {
    puVar3 = &DAT_8000000000000027;
    uVar2 = 0x7fffffffffffffff;
  }
  lVar4 = FUN_140e361a4((size_t)puVar3);
  if (lVar4 == 0) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)_Dst - 8) = lVar4;
LAB_1404551fd:
  *param_1 = _Dst;
  param_1[2] = param_3;
  param_1[3] = uVar2;
  memset(_Dst,(int)param_2,param_3);
  *(undefined1 *)((longlong)_Dst + param_3) = 0;
  return;
}

/* [VA: 0x140455240 | MOBILeditForensic.exe.c:717546] */
undefined8 * FUN_140455240(undefined8 *param_1,void *param_2,ulonglong param_3,longlong param_4)

{
  if (0x930U - param_4 < param_3) {
    param_3 = 0x930U - param_4;
  }
  FUN_140481480(param_1,param_2,param_3);
  return param_1;
}

/* [VA: 0x1404552a0 | MOBILeditForensic.exe.c:717558] */
undefined8 * FUN_1404552a0(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = 0;
  param_1[1] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *param_2 = 0;
  param_2[1] = 0;
  return param_1;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFullDisk::deriveScryptKeymasterKey (VA: 0x1404552d0)
 * Original Unit : Android FDE module
 * Source Line   : MOBILeditForensic.exe.c:717572
 * REA Evidence  : ev_fb5040ec3a0435d33774db09aedab8ec1899bb3803fb091498e31d2c700d126f
 * Role          : Derives FDE intermediate key via scrypt + TEE RSA-2048 signing, verifies scrypted_intermediate_key & unwraps master key
 * ========================================================================== */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 FUN_1404552d0(undefined8 *param_1,undefined8 *param_2,int *param_3,longlong *param_4)

{
  longlong *plVar1;
  code *pcVar2;
  int iVar3;
  longlong *plVar4;
  undefined8 ****ppppuVar5;
  void *pvVar6;
  int *piVar7;
  undefined8 uVar8;
  size_t sVar9;
  void **ppvVar10;
  undefined1 auStackY_198 [32];
  longlong local_160 [4];
  undefined8 ***local_140 [2];
  ulonglong local_130;
  ulonglong local_128;
  void *local_120;
  undefined8 uStack_118;
  undefined8 local_110;
  ulonglong uStack_108;
  void *local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  ulonglong uStack_e8;
  undefined8 ***local_e0 [2];
  size_t local_d0;
  ulonglong local_c8;
  char local_b8 [8];
  longlong local_b0 [4];
  undefined8 ***local_90 [3];
  ulonglong local_78;
  ulonglong local_68;
  
  local_68 = DAT_143526600 ^ (ulonglong)auStackY_198;
  uVar8 = 0;
  piVar7 = param_3;
  FUN_140455640(param_1,local_140,param_2,param_3);
  if (local_130 == 0) {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar4 = FUN_140482120((longlong *)local_e0,"Failed computing intermediate key",param_2,piVar7);
    (*pcVar2)(plVar1,3,plVar4);
    uVar8 = 4;
    goto LAB_1404555cc;
  }
  local_120 = (void *)0x0;
  uStack_118 = 0;
  local_110 = 0;
  uStack_108 = 0;
  sVar9 = 0x10;
  if (local_130 < 0x10) {
    sVar9 = local_130;
  }
  ppppuVar5 = local_140;
  if (0xf < local_128) {
    ppppuVar5 = (undefined8 ****)local_140[0];
  }
  FUN_1400ff800(&local_120,ppppuVar5,sVar9);
  piVar7 = param_3;
  FUN_1404558b0(param_1,local_e0,&local_120,(longlong)param_3);
  if (local_d0 == 0) {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar4 = FUN_140482120(local_160,"Failed computing scrypted intermediate key",0,piVar7);
    (*pcVar2)(plVar1,3,plVar4);
    uVar8 = 4;
  }
  else {
    piVar7 = param_3 + 0x18;
    if (0xf < *(ulonglong *)(param_3 + 0x1e)) {
      piVar7 = *(int **)piVar7;
    }
    ppppuVar5 = local_e0;
    if (0xf < local_c8) {
      ppppuVar5 = (undefined8 ****)local_e0[0];
    }
    if (local_d0 == *(size_t *)(param_3 + 0x1c)) {
      iVar3 = memcmp(ppppuVar5,piVar7,local_d0);
      if (iVar3 == 0) {
        local_100 = (void *)0x0;
        uStack_f8 = 0;
        local_f0 = 0;
        uStack_e8 = 0;
        if (local_130 < 0x10) {
                    // WARNING: Subroutine does not return
          FUN_140313790();
        }
        sVar9 = 0x10;
        if (local_130 - 0x10 < 0x10) {
          sVar9 = local_130 - 0x10;
        }
        ppppuVar5 = local_140;
        if (0xf < local_128) {
          ppppuVar5 = (undefined8 ****)local_140[0];
        }
        FUN_1400ff800(&local_100,ppppuVar5 + 2,sVar9);
        ppvVar10 = &local_100;
        FUN_1404858f0(local_b8,1,&local_120,ppvVar10,(char *)(param_3 + 0x20));
        if (local_b8[0] == '\0') {
          plVar1 = (longlong *)*param_1;
          pcVar2 = *(code **)(*plVar1 + 8);
          ppppuVar5 = local_90;
          if (0xf < local_78) {
            ppppuVar5 = (undefined8 ****)local_90[0];
          }
          plVar4 = FUN_140482120(local_160,"Failed decrypting master key",ppppuVar5,ppvVar10);
          (*pcVar2)(plVar1,3,plVar4);
        }
        else {
          FUN_14030e920(param_4,local_b0);
        }
        FUN_14044baf0((longlong)local_b8);
        if (0xf < uStack_e8) {
          pvVar6 = local_100;
          if ((0xfff < uStack_e8 + 1) &&
             (pvVar6 = *(void **)((longlong)local_100 + -8),
             0x1f < (ulonglong)((longlong)local_100 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar6);
        }
        local_f0 = 0;
        uStack_e8 = 0xf;
        local_100 = (void *)((ulonglong)local_100 & 0xffffffffffffff00);
        goto LAB_140455539;
      }
    }
    uVar8 = 2;
  }
LAB_140455539:
  if (0xf < local_c8) {
    ppppuVar5 = (undefined8 ****)local_e0[0];
    if ((0xfff < local_c8 + 1) &&
       (ppppuVar5 = (undefined8 ****)local_e0[0][-1],
       0x1f < (ulonglong)((longlong)local_e0[0] + (-8 - (longlong)ppppuVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar5);
  }
  if (0xf < uStack_108) {
    pvVar6 = local_120;
    if ((0xfff < uStack_108 + 1) &&
       (pvVar6 = *(void **)((longlong)local_120 + -8),
       0x1f < (ulonglong)((longlong)local_120 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar6);
  }
  local_110 = 0;
  uStack_108 = 0xf;
  local_120 = (void *)((ulonglong)local_120 & 0xffffffffffffff00);
LAB_1404555cc:
  if (0xf < local_128) {
    ppppuVar5 = (undefined8 ****)local_140[0];
    if ((0xfff < local_128 + 1) &&
       (ppppuVar5 = (undefined8 ****)local_140[0][-1],
       0x1f < (ulonglong)((longlong)local_140[0] + (-8 - (longlong)ppppuVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar5);
  }
  return uVar8;
}

/* [VA: 0x140455640 | MOBILeditForensic.exe.c:717746] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 * FUN_140455640(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,int *param_4)

{
  int iVar1;
  longlong *plVar2;
  code *pcVar3;
  longlong *plVar4;
  undefined8 ***pppuVar5;
  undefined8 uVar6;
  undefined1 auStackY_e8 [32];
  longlong local_a8 [4];
  char local_88 [8];
  undefined1 local_80;
  undefined7 uStack_7f;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 **local_60 [3];
  ulonglong local_48;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStackY_e8;
  iVar1 = *param_4;
  if (iVar1 == 1) {
    uVar6 = 2000;
    FUN_140486a40(local_88,param_3,(undefined8 *)(param_4 + 8),2000,0x20);
    if (local_88[0] == '\0') {
      plVar2 = (longlong *)*param_1;
      pcVar3 = *(code **)(*plVar2 + 8);
      pppuVar5 = local_60;
      if (0xf < local_48) {
        pppuVar5 = (undefined8 ***)local_60[0];
      }
      plVar4 = FUN_140482120(local_a8,"Failed computing pbkdf2: %s",pppuVar5,uVar6);
      (*pcVar3)(plVar2,3,plVar4);
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
    }
    else {
      *param_2 = CONCAT71(uStack_7f,local_80);
      param_2[1] = uStack_78;
      param_2[2] = local_70;
      param_2[3] = uStack_68;
      local_70 = 0;
      uStack_68 = 0xf;
      local_80 = 0;
    }
    FUN_14044baf0((longlong)local_88);
  }
  else if (iVar1 == 2) {
    FUN_1404558b0(param_1,param_2,param_3,(longlong)param_4);
  }
  else if (iVar1 == 5) {
    FUN_1404559d0(param_1,param_2,param_3,(longlong)param_4);
  }
  else {
    plVar2 = (longlong *)*param_1;
    pcVar3 = *(code **)(*plVar2 + 8);
    plVar4 = FUN_140482120(local_a8,"Unknown KDF type",param_3,param_4);
    (*pcVar3)(plVar2,3,plVar4);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  return param_2;
}

/* [VA: 0x1404557b0 | MOBILeditForensic.exe.c:717822] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *
FUN_1404557b0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,longlong param_4)

{
  longlong *plVar1;
  code *pcVar2;
  longlong *plVar3;
  undefined8 ***pppuVar4;
  undefined8 uVar5;
  undefined1 auStackY_e8 [32];
  longlong local_a8 [4];
  char local_88 [8];
  undefined1 local_80;
  undefined7 uStack_7f;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 **local_60 [3];
  ulonglong local_48;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStackY_e8;
  uVar5 = 2000;
  FUN_140486a40(local_88,param_3,(undefined8 *)(param_4 + 0x20),2000,0x20);
  if (local_88[0] == '\0') {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    pppuVar4 = local_60;
    if (0xf < local_48) {
      pppuVar4 = (undefined8 ***)local_60[0];
    }
    plVar3 = FUN_140482120(local_a8,"Failed computing pbkdf2: %s",pppuVar4,uVar5);
    (*pcVar2)(plVar1,3,plVar3);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  else {
    *param_2 = CONCAT71(uStack_7f,local_80);
    param_2[1] = uStack_78;
    param_2[2] = local_70;
    param_2[3] = uStack_68;
    local_70 = 0;
    uStack_68 = 0xf;
    local_80 = 0;
  }
  FUN_14044baf0((longlong)local_88);
  return param_2;
}

/* [VA: 0x1404558b0 | MOBILeditForensic.exe.c:717878] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *
FUN_1404558b0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,longlong param_4)

{
  longlong *plVar1;
  code *pcVar2;
  longlong *plVar3;
  undefined8 ***pppuVar4;
  undefined8 uVar5;
  undefined1 auStackY_f8 [32];
  longlong local_a8 [4];
  char local_88 [8];
  undefined1 local_80;
  undefined7 uStack_7f;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 **local_60 [3];
  ulonglong local_48;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStackY_f8;
  uVar5 = *(undefined8 *)(param_4 + 8);
  FUN_140486e10(local_88,param_3,(undefined8 *)(param_4 + 0x20),uVar5,*(uint *)(param_4 + 0x10),
                *(uint *)(param_4 + 0x18),0x20);
  if (local_88[0] == '\0') {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    pppuVar4 = local_60;
    if (0xf < local_48) {
      pppuVar4 = (undefined8 ***)local_60[0];
    }
    plVar3 = FUN_140482120(local_a8,"Failed computing scrypt: %s",pppuVar4,uVar5);
    (*pcVar2)(plVar1,3,plVar3);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  else {
    *param_2 = CONCAT71(uStack_7f,local_80);
    param_2[1] = uStack_78;
    param_2[2] = local_70;
    param_2[3] = uStack_68;
    local_70 = 0;
    uStack_68 = 0xf;
    local_80 = 0;
  }
  FUN_14044baf0((longlong)local_88);
  return param_2;
}

/* [VA: 0x1404559d0 | MOBILeditForensic.exe.c:717935] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

undefined8 *
FUN_1404559d0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3,longlong param_4)

{
  code *pcVar1;
  longlong *plVar2;
  char cVar3;
  undefined8 *******pppppppuVar4;
  longlong *plVar5;
  undefined8 *******pppppppuVar6;
  void *pvVar7;
  undefined8 **ppuVar8;
  void **ppvVar9;
  undefined1 auStack_148 [32];
  undefined8 **local_128;
  void **local_120;
  undefined8 ******local_118;
  void **local_110;
  void *local_108;
  undefined8 local_100;
  undefined8 *local_f8;
  undefined8 local_f0;
  undefined8 *local_e0;
  undefined8 ******local_d8;
  undefined8 uStack_d0;
  longlong local_c8;
  ulonglong local_c0;
  void *local_b8;
  undefined8 uStack_b0;
  longlong local_a8;
  ulonglong local_a0;
  void *local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  ulonglong uStack_80;
  undefined8 ******local_78 [2];
  undefined8 *local_68;
  ulonglong local_60;
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStack_148;
  local_f8 = param_2;
  FUN_1404558b0(param_1,local_78,param_3,param_4);
  if (local_68 == (undefined8 *)0x0) {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (local_60 < 0x10) {
      return param_2;
    }
    pppppppuVar4 = (undefined8 *******)local_78[0];
    if ((0xfff < local_60 + 1) &&
       (pppppppuVar4 = (undefined8 *******)local_78[0][-1],
       0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)pppppppuVar4))))
    goto LAB_140455ecb;
    goto LAB_140455d87;
  }
  uStack_b0 = 0;
  local_a8 = 0;
  local_a0 = 0xf;
  local_b8 = (void *)0x0;
  local_d8 = (undefined8 ******)0x0;
  uStack_d0 = 0;
  local_c8 = 0;
  local_c0 = 0;
  pppppppuVar4 = (undefined8 *******)FUN_140e361a4(0x110);
  local_c8 = 0x100;
  local_c0 = 0x10f;
  local_d8 = pppppppuVar4;
  memset(pppppppuVar4,0,0x100);
  *(undefined1 *)(pppppppuVar4 + 0x20) = 0;
  local_e0 = local_68;
  local_f8 = (undefined8 *)(local_c8 - 1U);
  ppuVar8 = &local_e0;
  if ((undefined8 *)(local_c8 - 1U) <= local_68) {
    ppuVar8 = &local_f8;
  }
  pppppppuVar4 = local_78;
  if (0xf < local_60) {
    pppppppuVar4 = (undefined8 *******)local_78[0];
  }
  pppppppuVar6 = &local_d8;
  if (0xf < local_c0) {
    pppppppuVar6 = (undefined8 *******)local_d8;
  }
  memcpy((void *)((longlong)pppppppuVar6 + 1),pppppppuVar4,(size_t)*ppuVar8);
  local_108 = (void *)0x0;
  local_100 = 0;
  local_108 = (void *)FUN_140e361a4(0x58);
  *(void **)local_108 = local_108;
  *(void **)((longlong)local_108 + 8) = local_108;
  *(void **)((longlong)local_108 + 0x10) = local_108;
  *(undefined2 *)((longlong)local_108 + 0x18) = 0x101;
  FUN_14047f420((longlong *)&local_108,0x10000002,1);
  plVar5 = (longlong *)*param_1;
  pcVar1 = *(code **)(*plVar5 + 0x28);
  uStack_90 = 0;
  local_88 = 0;
  uStack_80 = 0xf;
  local_98 = (void *)0x0;
  local_f8 = (undefined8 *)0x0;
  local_f0 = 0;
  local_f8 = (undefined8 *)FUN_140e361a4(0x58);
  *local_f8 = local_f8;
  local_f8[1] = local_f8;
  local_f8[2] = local_f8;
  *(undefined2 *)(local_f8 + 3) = 0x101;
  local_110 = &local_b8;
  local_118 = &local_d8;
  local_120 = &local_98;
  local_128 = &local_f8;
  ppvVar9 = &local_108;
  cVar3 = (*pcVar1)(plVar5,2,param_4 + 0x40);
  plVar5 = (longlong *)local_f8[1];
  FUN_1403e9060(&local_f8,&local_f8,plVar5);
  thunk_FUN_140e3676c(local_f8);
  if (0xf < uStack_80) {
    pvVar7 = local_98;
    if ((0xfff < uStack_80 + 1) &&
       (pvVar7 = *(void **)((longlong)local_98 + -8),
       0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  pppppppuVar4 = (undefined8 *******)local_78[0];
  if (cVar3 == '\0') {
    plVar2 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar2 + 8);
    plVar5 = FUN_140482120((longlong *)&local_98,"Keymaster failed computing RSA signature",plVar5,
                           ppvVar9);
    (*pcVar1)(plVar2,3,plVar5);
LAB_140455c7f:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    FUN_1403e9060(&local_108,&local_108,*(longlong **)((longlong)local_108 + 8));
    thunk_FUN_140e3676c(local_108);
    if (0xf < local_c0) {
      pppppppuVar6 = (undefined8 *******)local_d8;
      if ((0xfff < local_c0 + 1) &&
         (pppppppuVar6 = (undefined8 *******)local_d8[-1],
         0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pppppppuVar6)))) {
LAB_140455e28:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar6);
    }
    local_d8 = (undefined8 ******)((ulonglong)local_d8 & 0xffffffffffffff00);
    local_c0 = 0xf;
    local_c8 = 0;
    if (0xf < local_a0) {
      pvVar7 = local_b8;
      if ((0xfff < local_a0 + 1) &&
         (pvVar7 = *(void **)((longlong)local_b8 + -8),
         0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar7)))) {
LAB_140455e78:
        local_c0 = 0xf;
        local_c8 = 0;
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    local_b8 = (void *)((ulonglong)local_b8 & 0xffffffffffffff00);
    if (local_60 < 0x10) {
      return param_2;
    }
    if (0xfff < local_60 + 1) {
      pppppppuVar4 = (undefined8 *******)local_78[0][-1];
joined_r0x000140455ec5:
      local_a0 = 0xf;
      local_a8 = 0;
      if (0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)pppppppuVar4))) {
LAB_140455ecb:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
  }
  else {
    if (local_a8 == 0) goto LAB_140455c7f;
    FUN_1404558b0(param_1,param_2,&local_b8,param_4);
    FUN_1403e9060(&local_108,&local_108,*(longlong **)((longlong)local_108 + 8));
    thunk_FUN_140e3676c(local_108);
    if (0xf < local_c0) {
      pppppppuVar6 = (undefined8 *******)local_d8;
      if ((0xfff < local_c0 + 1) &&
         (pppppppuVar6 = (undefined8 *******)local_d8[-1],
         0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pppppppuVar6))))
      goto LAB_140455e28;
      thunk_FUN_140e3676c(pppppppuVar6);
    }
    local_c8 = 0;
    local_c0 = 0xf;
    local_d8 = (undefined8 ******)((ulonglong)local_d8 & 0xffffffffffffff00);
    if (0xf < local_a0) {
      pvVar7 = local_b8;
      if ((0xfff < local_a0 + 1) &&
         (pvVar7 = *(void **)((longlong)local_b8 + -8),
         0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar7)))) goto LAB_140455e78;
      thunk_FUN_140e3676c(pvVar7);
    }
    local_b8 = (void *)((ulonglong)local_b8 & 0xffffffffffffff00);
    if (local_60 < 0x10) {
      return param_2;
    }
    if (0xfff < local_60 + 1) {
      pppppppuVar4 = (undefined8 *******)local_78[0][-1];
      goto joined_r0x000140455ec5;
    }
  }
  local_a0 = 0xf;
  local_a8 = 0;
LAB_140455d87:
  thunk_FUN_140e3676c(pppppppuVar4);
  return param_2;
}

/* [VA: 0x140455f60 | MOBILeditForensic.exe.c:718164] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_140455f60(undefined8 *param_1,undefined8 *param_2,longlong *param_3)

{
  code *pcVar1;
  longlong *plVar2;
  ulonglong uVar3;
  size_t sVar4;
  longlong *plVar5;
  void *pvVar6;
  undefined1 auStack_9a8 [40];
  void *local_980 [3];
  ulonglong local_968;
  undefined1 local_958 [12];
  uint local_94c;
  longlong local_940;
  char local_934 [156];
  longlong local_898;
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_9a8;
  memset(local_958,0,0x930);
  if ((ulonglong)param_2[2] < 0x930) {
    plVar5 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar5 + 8);
    plVar2 = FUN_140482120((longlong *)local_980,
                           "Crypto footer too small: %zu bytes, expected %zu bytes",param_2[2],0x930
                          );
    uVar3 = (*pcVar1)(plVar5,3,plVar2);
    uVar3 = uVar3 & 0xffffffffffffff00;
  }
  else {
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (undefined8 *)*param_2;
    }
    memcpy(local_958,param_2,0x930);
    sVar4 = strnlen(local_934,0x40);
    plVar5 = FUN_140481480(local_980,local_934,sVar4);
    FUN_14030e920(param_3,plVar5);
    if (0xf < local_968) {
      pvVar6 = local_980[0];
      if ((0xfff < local_968 + 1) &&
         (pvVar6 = *(void **)((longlong)local_980[0] + -8),
         0x1f < (ulonglong)((longlong)local_980[0] + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar6);
    }
    param_3[4] = local_940;
    param_3[5] = local_898;
    param_3[6] = (ulonglong)local_94c;
    uVar3 = CONCAT71((uint7)(uint3)(local_94c >> 8),1);
  }
  return uVar3;
}

/* [VA: 0x1404560a0 | MOBILeditForensic.exe.c:718224] */
ulonglong FUN_1404560a0(undefined8 *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong *plVar1;
  code *pcVar2;
  longlong *plVar3;
  ulonglong uVar4;
  longlong local_958 [4];
  undefined1 local_938 [8];
  undefined4 local_930;
  
  if ((ulonglong)param_2[2] < 0x930) {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar3 = FUN_140482120(local_958,"Crypto footer too small: %zu bytes, expected %zu bytes",
                           param_2[2],0x930);
    uVar4 = (*pcVar2)(plVar1,3,plVar3);
    return uVar4 & 0xffffffffffffff00;
  }
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  memcpy(local_938,param_2,0x930);
  *param_3 = local_938._0_4_;
  *(short *)(param_3 + 1) = local_938._4_2_;
  param_3[2] = local_930;
  *(short *)((longlong)param_3 + 6) = local_938._6_2_;
  return CONCAT71((uint7)(uint3)((uint)local_930 >> 8),1);
}

/* [VA: 0x140456150 | MOBILeditForensic.exe.c:718256] */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_140456150(undefined8 *param_1,undefined8 *param_2,undefined4 *param_3)

{
  code *pcVar1;
  undefined4 uVar2;
  longlong *plVar3;
  ulonglong uVar4;
  longlong *plVar5;
  longlong lVar6;
  void *pvVar7;
  longlong lVar8;
  size_t sVar9;
  longlong lVar10;
  undefined1 auStack_9c8 [32];
  undefined8 local_9a8;
  undefined1 local_988 [16];
  uint local_978;
  undefined1 local_920 [48];
  undefined1 local_8f0 [36];
  char local_8cc;
  byte local_8cb;
  byte local_8ca;
  byte local_8c9;
  undefined1 local_8a0 [2048];
  uint local_a0;
  undefined1 local_9c [68];
  void *local_58 [3];
  ulonglong local_40;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStack_9c8;
  memset(local_988,0,0x930);
  if ((ulonglong)param_2[2] < 0x930) {
    plVar5 = (longlong *)*param_1;
    pcVar1 = *(code **)(*plVar5 + 8);
    plVar3 = FUN_140482120((longlong *)local_58,
                           "Crypto footer too small: %zu bytes, expected %zu bytes",param_2[2],0x930
                          );
    uVar4 = (*pcVar1)(plVar5,3,plVar3);
    uVar4 = uVar4 & 0xffffffffffffff00;
  }
  else {
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (undefined8 *)*param_2;
    }
    memcpy(local_988,param_2,0x930);
    lVar10 = -1;
    if (local_8cc == '\x01') {
      uVar2 = 1;
    }
    else if (local_8cc == '\x02') {
      uVar2 = 2;
    }
    else if (local_8cc == '\x05') {
      uVar2 = 5;
    }
    else {
      uVar2 = 0xffffffff;
    }
    *param_3 = uVar2;
    plVar5 = FUN_140481480(local_58,local_8f0,0x10);
    FUN_14030e920((longlong *)(param_3 + 8),plVar5);
    if (0xf < local_40) {
      pvVar7 = local_58[0];
      if ((0xfff < local_40 + 1) &&
         (pvVar7 = *(void **)((longlong)local_58[0] + -8),
         0x1f < (ulonglong)((longlong)local_58[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    if (((local_8cb < 0x40) && (local_8ca < 0x40)) && (local_8c9 < 0x40)) {
      lVar10 = (longlong)(1 << (local_8c9 & 0x1f));
      lVar8 = (longlong)(1 << (local_8ca & 0x1f));
      lVar6 = (longlong)(1 << (local_8cb & 0x1f));
    }
    else {
      plVar5 = (longlong *)*param_1;
      pcVar1 = *(code **)(*plVar5 + 8);
      local_9a8 = *(undefined8 *)(param_3 + 6);
      plVar3 = FUN_140482120((longlong *)local_58,"Footer params too high for scrypt: %d, %d, %d",
                             *(undefined8 *)(param_3 + 2),*(undefined8 *)(param_3 + 4));
      (*pcVar1)(plVar5,2,plVar3);
      lVar8 = -1;
      lVar6 = -1;
    }
    *(longlong *)(param_3 + 2) = lVar6;
    *(longlong *)(param_3 + 4) = lVar8;
    *(longlong *)(param_3 + 6) = lVar10;
    sVar9 = (size_t)local_a0;
    if (0x848 < sVar9) {
      sVar9 = 0x848;
    }
    FUN_140481480(local_58,local_8a0,sVar9);
    FUN_14030e920((longlong *)(param_3 + 0x10),(longlong *)local_58);
    if (0xf < local_40) {
      pvVar7 = local_58[0];
      if ((0xfff < local_40 + 1) &&
         (pvVar7 = *(void **)((longlong)local_58[0] + -8),
         0x1f < (ulonglong)((longlong)local_58[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    plVar5 = FUN_140481480(local_58,local_9c,0x20);
    FUN_14030e920((longlong *)(param_3 + 0x18),plVar5);
    if (0xf < local_40) {
      pvVar7 = local_58[0];
      if ((0xfff < local_40 + 1) &&
         (pvVar7 = *(void **)((longlong)local_58[0] + -8),
         0x1f < (ulonglong)((longlong)local_58[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    sVar9 = (size_t)local_978;
    if (0x8c8 < sVar9) {
      sVar9 = 0x8c8;
    }
    FUN_140481480(local_58,local_920,sVar9);
    plVar5 = FUN_14030e920((longlong *)(param_3 + 0x20),(longlong *)local_58);
    if (0xf < local_40) {
      pvVar7 = local_58[0];
      if ((0xfff < local_40 + 1) &&
         (pvVar7 = *(void **)((longlong)local_58[0] + -8),
         0x1f < (ulonglong)((longlong)local_58[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      plVar5 = (longlong *)thunk_FUN_140e3676c(pvVar7);
    }
    uVar4 = CONCAT71((int7)((ulonglong)plVar5 >> 8),1);
  }
  return uVar4;
}

/* [VA: 0x1404564a0 | MOBILeditForensic.exe.c:718399] */
ulonglong FUN_1404564a0(undefined8 *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong *plVar1;
  code *pcVar2;
  longlong *plVar3;
  ulonglong uVar4;
  longlong local_958 [4];
  undefined1 local_938 [20];
  int iStack_924;
  
  if ((ulonglong)param_2[2] < 0x930) {
    plVar1 = (longlong *)*param_1;
    pcVar2 = *(code **)(*plVar1 + 8);
    plVar3 = FUN_140482120(local_958,"Crypto footer too small: %zu bytes, expected %zu bytes",
                           param_2[2],0x930);
    uVar4 = (*pcVar2)(plVar1,3,plVar3);
    return uVar4 & 0xffffffffffffff00;
  }
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  memcpy(local_938,param_2,0x930);
  if (iStack_924 == 0) {
    *param_3 = 4;
    return 1;
  }
  if (iStack_924 == 1) {
    *param_3 = 0;
    return 1;
  }
  if (iStack_924 != 2) {
    if (iStack_924 != 3) {
      *param_3 = 0xe;
      return 1;
    }
    *param_3 = 2;
    return 1;
  }
  *param_3 = 8;
  return 1;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFullDisk::parseCryptoFooter (VA: 0x140456590)
 * Original Unit : Android FDE module
 * Source Line   : MOBILeditForensic.exe.c:718444
 * REA Evidence  : ev_446b885a16c2f5bc8e430a78632c34d50948e8ca2edc71663a6baf16a3986c93
 * Role          : Validates Android FDE crypt_mnt_ftr (>= 0x930 bytes, magic 0xD0B5B1C4, scrypt params, keysize <= 0x30, km_blob <= 0x800)
 * ========================================================================== */
// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie

ulonglong FUN_140456590(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,
                       undefined8 param_4)

{
  longlong *plVar1;
  ulonglong uVar2;
  longlong *plVar3;
  undefined8 uVar4;
  size_t sVar5;
  void **ppvVar6;
  void *pvVar7;
  void *pvVar8;
  undefined8 *puVar9;
  char *pcVar10;
  code *pcVar11;
  ulonglong uVar12;
  void *pvVar13;
  undefined1 auStack_a98 [40];
  void *local_a70;
  void *pvStack_a68;
  void *local_a60;
  void *pvStack_a58;
  ulonglong local_a50;
  ulonglong uStack_a48;
  ulonglong local_a40;
  void *local_a38 [3];
  ulonglong local_a20;
  undefined8 local_a18;
  longlong local_a10;
  longlong local_a08;
  longlong local_a00;
  undefined8 local_9f8;
  undefined8 uStack_9f0;
  undefined8 local_9e8;
  undefined8 uStack_9e0;
  void *local_9d8;
  undefined8 uStack_9d0;
  ulonglong local_9c8;
  ulonglong local_9c0;
  void *local_9b8;
  undefined8 uStack_9b0;
  undefined8 local_9a8;
  ulonglong uStack_9a0;
  void *local_998;
  undefined8 uStack_990;
  ulonglong local_988;
  ulonglong local_980;
  ulonglong local_978;
  uint local_970;
  uint local_96c;
  undefined8 local_968;
  int iStack_964;
  ulonglong local_960;
  char local_954 [156];
  ulonglong local_8b8;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_a98;
  uVar2 = param_2[2];
  if (uVar2 < 0x930) {
    plVar3 = (longlong *)*param_1;
    pcVar11 = *(code **)(*plVar3 + 8);
    plVar1 = FUN_140482120((longlong *)local_a38,
                           "Crypto footer too small: %zu bytes, expected %zu bytes",uVar2,0x930);
    uVar2 = (*pcVar11)(plVar3,3,plVar1);
    return uVar2 & 0xffffffffffffff00;
  }
  puVar9 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar9 = (undefined8 *)*param_2;
  }
  memcpy(&local_978,puVar9,0x930);
  if ((int)local_978 != -0x2f4a4e3c) {
    plVar3 = (longlong *)*param_1;
    pcVar11 = *(code **)(*plVar3 + 8);
    plVar1 = FUN_140482120((longlong *)local_a38,"Invalid footer magic: %x",local_978,param_4);
    uVar2 = (*pcVar11)(plVar3,3,plVar1);
    return uVar2 & 0xffffffffffffff00;
  }
  if (((short)(local_978 >> 0x20) != 1) && ((short)(local_978 >> 0x30) != 3)) {
    plVar3 = (longlong *)*param_1;
    pcVar11 = *(code **)(*plVar3 + 8);
    plVar1 = FUN_140482120((longlong *)local_a38,"Invalid footer version: %d.%d",
                           local_978 >> 0x20 & 0xffff,local_978 >> 0x30);
    uVar2 = (*pcVar11)(plVar3,3,plVar1);
    return uVar2 & 0xffffffffffffff00;
  }
  uVar12 = (ulonglong)local_970;
  if ((local_970 - 0x910 & 0xffffffdf) != 0) {
    plVar3 = (longlong *)*param_1;
    pcVar11 = *(code **)(*plVar3 + 8);
    if (uVar2 < uVar12) {
      plVar1 = FUN_140482120((longlong *)local_a38,"Invalid footer size: %x",uVar12,param_4);
      uVar2 = (*pcVar11)(plVar3,3,plVar1);
      return uVar2 & 0xffffffffffffff00;
    }
    plVar1 = FUN_140482120((longlong *)local_a38,"Unknown footer size: %x",uVar12,param_4);
    (*pcVar11)(plVar3,2,plVar1);
  }
  if ((ulonglong)param_2[2] < 0x930) {
    plVar1 = (longlong *)*param_1;
    pcVar11 = *(code **)(*plVar1 + 8);
    param_4 = 0x930;
    plVar3 = FUN_140482120((longlong *)local_a38,
                           "Crypto footer too small: %zu bytes, expected %zu bytes",param_2[2],0x930
                          );
    (*pcVar11)(plVar1,3);
LAB_140456789:
    plVar1 = (longlong *)*param_1;
    pcVar11 = *(code **)(*plVar1 + 8);
    plVar3 = FUN_140482120((longlong *)local_a38,"Unknown footer crypt type",plVar3,param_4);
    uVar2 = (*pcVar11)(plVar1,3,plVar3);
    return uVar2 & 0xffffffffffffff00;
  }
  puVar9 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar9 = (undefined8 *)*param_2;
  }
  plVar3 = (longlong *)0x930;
  memcpy(&local_978,puVar9,0x930);
  if ((((iStack_964 != 0) && (iStack_964 != 1)) && (iStack_964 != 2)) && (iStack_964 != 3))
  goto LAB_140456789;
  local_a18 = 0;
  pvVar8 = (void *)0x0;
  local_a10 = 0;
  local_a08 = 0;
  local_a00 = 0;
  uStack_9f0 = 0;
  local_9e8 = 0;
  uStack_9e0 = 0xf;
  local_9f8 = 0;
  uStack_9d0 = 0;
  local_9c8 = 0;
  local_9c0 = 0xf;
  local_9d8 = (void *)0x0;
  uStack_9b0 = 0;
  local_9a8 = 0;
  uStack_9a0 = 0xf;
  local_9b8 = (void *)0x0;
  uStack_990 = 0;
  local_988 = 0;
  local_980 = 0xf;
  local_998 = (void *)0x0;
  puVar9 = &local_a18;
  uVar4 = FUN_140456150(param_1,param_2,(undefined4 *)puVar9);
  if ((char)uVar4 == '\0') {
LAB_140456af5:
    uVar2 = 0;
  }
  else {
    if ((int)local_a18 == -1) {
      pcVar10 = "Unknown footer kdf type";
LAB_140456acc:
      plVar3 = (longlong *)*param_1;
      pcVar11 = *(code **)(*plVar3 + 8);
      plVar1 = FUN_140482120((longlong *)local_a38,pcVar10,puVar9,param_4);
LAB_140456ae0:
      (*pcVar11)(plVar3,3,plVar1);
      goto LAB_140456af5;
    }
    if (((local_a10 == -1) || (local_a08 == -1)) || (local_a00 == -1)) {
      pcVar10 = "Invalid footer scrypt params";
      goto LAB_140456acc;
    }
    if (0x800 < local_9c8) {
      plVar3 = (longlong *)*param_1;
      pcVar11 = *(code **)(*plVar3 + 8);
      plVar1 = FUN_140482120((longlong *)local_a38,"Invalid keymaster blob size: %x",local_9c8,
                             param_4);
      goto LAB_140456ae0;
    }
    if (((local_988 & 0xf) != 0) || (0x30 < local_988)) {
      plVar3 = (longlong *)*param_1;
      pcVar11 = *(code **)(*plVar3 + 8);
      plVar1 = FUN_140482120((longlong *)local_a38,"Invalid footer key size: %x",local_988,param_4);
      goto LAB_140456ae0;
    }
    pvStack_a68 = (void *)0x0;
    local_a60 = (void *)0x0;
    pvVar13 = (void *)0xf;
    pvStack_a58 = (void *)0xf;
    local_a70 = (void *)0x0;
    local_a50 = 0;
    uStack_a48 = 0;
    local_a40 = 0;
    memset(&local_978,0,0x930);
    if ((ulonglong)param_2[2] < 0x930) {
      plVar3 = (longlong *)*param_1;
      pcVar11 = *(code **)(*plVar3 + 8);
      plVar1 = FUN_140482120((longlong *)local_a38,
                             "Crypto footer too small: %zu bytes, expected %zu bytes",param_2[2],
                             0x930);
      (*pcVar11)(plVar3,3,plVar1);
      uVar2 = 0;
    }
    else {
      if (0xf < (ulonglong)param_2[3]) {
        param_2 = (undefined8 *)*param_2;
      }
      memcpy(&local_978,param_2,0x930);
      sVar5 = strnlen(local_954,0x40);
      ppvVar6 = (void **)FUN_140481480(local_a38,local_954,sVar5);
      if (&local_a70 != ppvVar6) {
        local_a70 = *ppvVar6;
        pvStack_a68 = ppvVar6[1];
        pvVar8 = ppvVar6[2];
        pvVar13 = ppvVar6[3];
        ppvVar6[2] = (void *)0x0;
        ppvVar6[3] = (void *)0xf;
        *(undefined1 *)ppvVar6 = 0;
        local_a60 = pvVar8;
        pvStack_a58 = pvVar13;
      }
      if (0xf < local_a20) {
        pvVar7 = local_a38[0];
        if ((0xfff < local_a20 + 1) &&
           (pvVar7 = *(void **)((longlong)local_a38[0] + -8),
           0x1f < (ulonglong)((longlong)local_a38[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar7);
      }
      local_a50 = local_960;
      uStack_a48 = local_8b8;
      local_a40 = (ulonglong)local_96c;
      if (local_960 < local_8b8) {
        plVar3 = (longlong *)*param_1;
        pcVar11 = *(code **)(*plVar3 + 8);
        plVar1 = FUN_140482120((longlong *)local_a38,
                               "Mismatch in footer encrypted_upto and fs_size: %x / %x",local_8b8,
                               local_960);
        (*pcVar11)(plVar3,3,plVar1);
        uVar2 = 0;
      }
      else if (pvVar8 < (void *)0x40) {
        uVar2 = 1;
      }
      else {
        plVar3 = (longlong *)*param_1;
        pcVar11 = *(code **)(*plVar3 + 8);
        plVar1 = FUN_140482120((longlong *)local_a38,"Invalid footer crypto type name length",
                               local_8b8,local_960);
        (*pcVar11)(plVar3,3,plVar1);
        uVar2 = 0;
      }
    }
    if ((void *)0xf < pvVar13) {
      pvVar8 = local_a70;
      if ((0xfff < (longlong)pvVar13 + 1U) &&
         (pvVar8 = *(void **)((longlong)local_a70 + -8),
         0x1f < (ulonglong)((longlong)local_a70 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
  }
  if (0xf < local_980) {
    pvVar8 = local_998;
    if ((0xfff < local_980 + 1) &&
       (pvVar8 = *(void **)((longlong)local_998 + -8),
       0x1f < (ulonglong)((longlong)local_998 + (-8 - (longlong)pvVar8)))) goto LAB_140456bc4;
    thunk_FUN_140e3676c(pvVar8);
  }
  local_988 = 0;
  local_980 = 0xf;
  local_998 = (void *)((ulonglong)local_998 & 0xffffffffffffff00);
  if (0xf < uStack_9a0) {
    pvVar8 = local_9b8;
    if ((0xfff < uStack_9a0 + 1) &&
       (pvVar8 = *(void **)((longlong)local_9b8 + -8),
       0x1f < (ulonglong)((longlong)local_9b8 + (-8 - (longlong)pvVar8)))) goto LAB_140456bc4;
    thunk_FUN_140e3676c(pvVar8);
  }
  local_9a8 = 0;
  uStack_9a0 = 0xf;
  local_9b8 = (void *)((ulonglong)local_9b8 & 0xffffffffffffff00);
  if (0xf < local_9c0) {
    pvVar8 = local_9d8;
    if ((0xfff < local_9c0 + 1) &&
       (pvVar8 = *(void **)((longlong)local_9d8 + -8),
       0x1f < (ulonglong)((longlong)local_9d8 + (-8 - (longlong)pvVar8)))) {
LAB_140456bc4:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_9c8 = 0;
  local_9c0 = 0xf;
  local_9d8 = (void *)((ulonglong)local_9d8 & 0xffffffffffffff00);
  FUN_1403eb050((longlong)&local_a10);
  return uVar2;
}

/* [VA: 0x140456c20 | MOBILeditForensic.exe.c:718744] */
void FUN_140456c20(longlong *param_1,longlong *param_2)

{
  undefined8 *puVar1;
  
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    puVar1 = (undefined8 *)*param_1;
    if (puVar1 != (undefined8 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
  }
  return;
}

/* [VA: 0x140456c60 | MOBILeditForensic.exe.c:718760] */
void FUN_140456c60(longlong *param_1,longlong *param_2)

{
  undefined8 *puVar1;
  
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    puVar1 = (undefined8 *)*param_1;
    if (puVar1 != (undefined8 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
  }
  return;
}

/* [VA: 0x140456ca0 | MOBILeditForensic.exe.c:718776] */
undefined8 * FUN_140456ca0(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  void *pvVar5;
  code *pcVar6;
  undefined8 *puVar7;
  longlong lVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  undefined8 *puVar11;
  void *pvVar12;
  longlong *plVar13;
  undefined8 *puVar14;
  longlong lVar15;
  longlong lVar16;
  
  lVar15 = *param_1;
  lVar16 = (longlong)param_2 - lVar15 >> 3;
  lVar8 = param_1[1] - lVar15 >> 3;
  if (lVar8 == 0x1fffffffffffffff) {
    FUN_140457180();
    pcVar6 = (code *)swi(3);
    puVar14 = (undefined8 *)(*pcVar6)();
    return puVar14;
  }
  uVar1 = lVar8 + 1;
  uVar9 = param_1[2] - lVar15 >> 3;
  if (0x1fffffffffffffff - (uVar9 >> 1) < uVar9) {
LAB_140456ed6:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar9 = (uVar9 >> 1) + uVar9;
  uVar10 = uVar1;
  if (uVar1 <= uVar9) {
    uVar10 = uVar9;
  }
  if (0x1fffffffffffffff < uVar10) goto LAB_140456ed6;
  uVar9 = uVar10 * 8;
  if (uVar9 == 0) {
    puVar14 = (undefined8 *)0x0;
  }
  else if (uVar9 < 0x1000) {
    puVar14 = (undefined8 *)FUN_140e361a4(uVar9);
  }
  else {
    if (uVar9 + 0x27 <= uVar9) goto LAB_140456ed6;
    lVar15 = FUN_140e361a4(uVar9 + 0x27);
    if (lVar15 == 0) goto LAB_140456ecf;
    puVar14 = (undefined8 *)(lVar15 + 0x27U & 0xffffffffffffffe0);
    puVar14[-1] = lVar15;
  }
  uVar2 = *param_3;
  *param_3 = 0;
  puVar14[lVar16] = uVar2;
  puVar3 = (undefined8 *)param_1[1];
  puVar11 = (undefined8 *)*param_1;
  puVar7 = puVar14;
  if (param_2 == puVar3) {
    for (; puVar11 != puVar3; puVar11 = puVar11 + 1) {
      uVar2 = *puVar11;
      *puVar11 = 0;
      *puVar7 = uVar2;
      puVar7 = puVar7 + 1;
    }
  }
  else {
    for (; puVar11 != param_2; puVar11 = puVar11 + 1) {
      uVar2 = *puVar11;
      *puVar11 = 0;
      *puVar7 = uVar2;
      puVar7 = puVar7 + 1;
    }
    puVar3 = (undefined8 *)param_1[1];
    if (param_2 != puVar3) {
      lVar15 = lVar16 * 8 - (longlong)param_2;
      do {
        uVar2 = *param_2;
        *param_2 = 0;
        *(undefined8 *)((longlong)puVar14 + lVar15 + 8 + (longlong)param_2) = uVar2;
        param_2 = param_2 + 1;
      } while (param_2 != puVar3);
    }
  }
  plVar13 = (longlong *)*param_1;
  if (plVar13 != (longlong *)0x0) {
    plVar4 = (longlong *)param_1[1];
    for (; plVar13 != plVar4; plVar13 = plVar13 + 1) {
      puVar3 = (undefined8 *)*plVar13;
      if (puVar3 != (undefined8 *)0x0) {
        (**(code **)*puVar3)(puVar3,1);
      }
    }
    pvVar5 = (void *)*param_1;
    pvVar12 = pvVar5;
    if ((0xfff < (param_1[2] - (longlong)pvVar5 & 0xfffffffffffffff8U)) &&
       (pvVar12 = *(void **)((longlong)pvVar5 + -8),
       0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar12)))) {
LAB_140456ecf:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  *param_1 = (longlong)puVar14;
  param_1[1] = (longlong)(puVar14 + uVar1);
  param_1[2] = (longlong)(puVar14 + uVar10);
  return puVar14 + lVar16;
}

/* [VA: 0x140456ef0 | MOBILeditForensic.exe.c:718892] */
undefined8 * FUN_140456ef0(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  void *pvVar5;
  code *pcVar6;
  undefined8 *puVar7;
  longlong lVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  undefined8 *puVar11;
  void *pvVar12;
  longlong *plVar13;
  undefined8 *puVar14;
  longlong lVar15;
  longlong lVar16;
  
  lVar15 = *param_1;
  lVar16 = (longlong)param_2 - lVar15 >> 3;
  lVar8 = param_1[1] - lVar15 >> 3;
  if (lVar8 == 0x1fffffffffffffff) {
    FUN_1404571a0();
    pcVar6 = (code *)swi(3);
    puVar14 = (undefined8 *)(*pcVar6)();
    return puVar14;
  }
  uVar1 = lVar8 + 1;
  uVar9 = param_1[2] - lVar15 >> 3;
  if (0x1fffffffffffffff - (uVar9 >> 1) < uVar9) {
LAB_140457126:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar9 = (uVar9 >> 1) + uVar9;
  uVar10 = uVar1;
  if (uVar1 <= uVar9) {
    uVar10 = uVar9;
  }
  if (0x1fffffffffffffff < uVar10) goto LAB_140457126;
  uVar9 = uVar10 * 8;
  if (uVar9 == 0) {
    puVar14 = (undefined8 *)0x0;
  }
  else if (uVar9 < 0x1000) {
    puVar14 = (undefined8 *)FUN_140e361a4(uVar9);
  }
  else {
    if (uVar9 + 0x27 <= uVar9) goto LAB_140457126;
    lVar15 = FUN_140e361a4(uVar9 + 0x27);
    if (lVar15 == 0) goto LAB_14045711f;
    puVar14 = (undefined8 *)(lVar15 + 0x27U & 0xffffffffffffffe0);
    puVar14[-1] = lVar15;
  }
  uVar2 = *param_3;
  *param_3 = 0;
  puVar14[lVar16] = uVar2;
  puVar3 = (undefined8 *)param_1[1];
  puVar11 = (undefined8 *)*param_1;
  puVar7 = puVar14;
  if (param_2 == puVar3) {
    for (; puVar11 != puVar3; puVar11 = puVar11 + 1) {
      uVar2 = *puVar11;
      *puVar11 = 0;
      *puVar7 = uVar2;
      puVar7 = puVar7 + 1;
    }
  }
  else {
    for (; puVar11 != param_2; puVar11 = puVar11 + 1) {
      uVar2 = *puVar11;
      *puVar11 = 0;
      *puVar7 = uVar2;
      puVar7 = puVar7 + 1;
    }
    puVar3 = (undefined8 *)param_1[1];
    if (param_2 != puVar3) {
      lVar15 = lVar16 * 8 - (longlong)param_2;
      do {
        uVar2 = *param_2;
        *param_2 = 0;
        *(undefined8 *)((longlong)puVar14 + lVar15 + 8 + (longlong)param_2) = uVar2;
        param_2 = param_2 + 1;
      } while (param_2 != puVar3);
    }
  }
  plVar13 = (longlong *)*param_1;
  if (plVar13 != (longlong *)0x0) {
    plVar4 = (longlong *)param_1[1];
    for (; plVar13 != plVar4; plVar13 = plVar13 + 1) {
      puVar3 = (undefined8 *)*plVar13;
      if (puVar3 != (undefined8 *)0x0) {
        (**(code **)*puVar3)(puVar3,1);
      }
    }
    pvVar5 = (void *)*param_1;
    pvVar12 = pvVar5;
    if ((0xfff < (param_1[2] - (longlong)pvVar5 & 0xfffffffffffffff8U)) &&
       (pvVar12 = *(void **)((longlong)pvVar5 + -8),
       0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar12)))) {
LAB_14045711f:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  *param_1 = (longlong)puVar14;
  param_1[1] = (longlong)(puVar14 + uVar1);
  param_1[2] = (longlong)(puVar14 + uVar10);
  return puVar14 + lVar16;
}

/* [VA: 0x140457180 | MOBILeditForensic.exe.c:719008] */
void FUN_140457180(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x1404571a0 | MOBILeditForensic.exe.c:719017] */
void FUN_1404571a0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x1404571c0 | MOBILeditForensic.exe.c:719026] */
void FUN_1404571c0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid string_view position");
}

/* [VA: 0x1404571e0 | MOBILeditForensic.exe.c:719035] */
void FUN_1404571e0(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  undefined8 *puVar3;
  
  plVar1 = *(longlong **)(param_1 + 0x48);
  if (plVar1 == *(longlong **)(param_1 + 0x50)) {
    FUN_140456ca0((longlong *)(param_1 + 0x40),plVar1,param_2);
  }
  else {
    lVar2 = *param_2;
    *param_2 = 0;
    *plVar1 = lVar2;
    *(longlong *)(param_1 + 0x48) = *(longlong *)(param_1 + 0x48) + 8;
  }
  puVar3 = (undefined8 *)*param_2;
  if (puVar3 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x00014045722d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar3)(puVar3,1);
    return;
  }
  return;
}

/* [VA: 0x140457240 | MOBILeditForensic.exe.c:719064] */
void FUN_140457240(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  undefined8 *puVar3;
  
  plVar1 = *(longlong **)(param_1 + 0x30);
  if (plVar1 == *(longlong **)(param_1 + 0x38)) {
    FUN_140456ef0((longlong *)(param_1 + 0x28),plVar1,param_2);
  }
  else {
    lVar2 = *param_2;
    *param_2 = 0;
    *plVar1 = lVar2;
    *(longlong *)(param_1 + 0x30) = *(longlong *)(param_1 + 0x30) + 8;
  }
  puVar3 = (undefined8 *)*param_2;
  if (puVar3 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x00014045728d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar3)(puVar3,1);
    return;
  }
  return;
}

/* [FID Helper | MOBILeditForensic.exe.c:719093] */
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

/* [FID Helper | MOBILeditForensic.exe.c:719136] */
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

/* [VA: 0x140468df0 | MOBILeditForensic.exe.c:732543] */
undefined8 * FUN_140468df0(undefined8 *param_1,longlong *param_2)

{
  undefined1 *puVar1;
  ulonglong _Size;
  ulonglong uVar2;
  undefined1 *puVar3;
  longlong lVar4;
  void *pvVar5;
  void *pvVar6;
  
  param_1[1] = 0x1000;
  pvVar6 = (void *)0x0;
  param_1[2] = 0;
  *param_1 = filesystem_library::CFbeMetadataBlockDecryptor::vftable;
  FUN_140293c50(param_1 + 3,param_2);
  _Size = param_1[1];
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  if (0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (_Size < 0x10) {
    param_1[9] = _Size;
    param_1[10] = 0xf;
    memset(param_1 + 7,0,_Size);
    *(undefined1 *)((longlong)param_1 + _Size + 0x38) = 0;
    goto LAB_140468f20;
  }
  uVar2 = _Size | 0xf;
  if (uVar2 < 0x8000000000000000) {
    if (uVar2 < 0x16) {
      uVar2 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar2 + 1);
    if (puVar1 != (undefined1 *)0x0) {
      if ((undefined1 *)0xfff < puVar1) {
        puVar3 = (undefined1 *)(uVar2 + 0x28);
        if (puVar3 <= puVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_140468ea4;
      }
      pvVar6 = (void *)FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    puVar3 = &DAT_8000000000000027;
    uVar2 = 0x7fffffffffffffff;
LAB_140468ea4:
    lVar4 = FUN_140e361a4((size_t)puVar3);
    if (lVar4 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    pvVar6 = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)pvVar6 - 8) = lVar4;
  }
  param_1[7] = pvVar6;
  param_1[9] = _Size;
  param_1[10] = uVar2;
  memset(pvVar6,0,_Size);
  *(undefined1 *)((longlong)pvVar6 + _Size) = 0;
LAB_140468f20:
  if (0xf < (ulonglong)param_2[3]) {
    pvVar6 = (void *)*param_2;
    pvVar5 = pvVar6;
    if ((0xfff < param_2[3] + 1U) &&
       (pvVar5 = *(void **)((longlong)pvVar6 + -8),
       0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  return param_1;
}

/* [VA: 0x140468fa0 | MOBILeditForensic.exe.c:732630] */
undefined8 * FUN_140468fa0(undefined8 *param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  Algorithm AVar3;
  QByteArray *this;
  longlong *plVar4;
  void *pvVar5;
  void *pvVar6;
  QByteArray local_res18 [8];
  basic_string<> local_res20 [8];
  undefined1 local_48;
  undefined7 uStack_47;
  ulonglong uStack_30;
  
  param_1[1] = 0x200;
  param_1[2] = 0;
  *param_1 = filesystem_library::CFdeBlockDecryptor::vftable;
  FUN_140293c50(param_1 + 3,param_2);
  plVar1 = param_1 + 7;
  *plVar1 = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0xf;
  *(undefined1 *)plVar1 = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0xf;
  *(undefined1 *)(param_1 + 0xb) = 0;
  AVar3 = QByteArray::fromStdString(local_res20);
  this = (QByteArray *)QCryptographicHash::hash(local_res18,AVar3);
  plVar4 = (longlong *)QByteArray::toStdString(this);
  if (plVar1 != plVar4) {
    if (0xf < (ulonglong)param_1[10]) {
      pvVar5 = (void *)*plVar1;
      pvVar6 = pvVar5;
      if ((0xfff < param_1[10] + 1) &&
         (pvVar6 = *(void **)((longlong)pvVar5 + -8),
         0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar6)))) goto LAB_1404690e0;
      thunk_FUN_140e3676c(pvVar6);
    }
    param_1[9] = 0;
    param_1[10] = 0xf;
    *(undefined1 *)plVar1 = 0;
    lVar2 = plVar4[1];
    *plVar1 = *plVar4;
    param_1[8] = lVar2;
    lVar2 = plVar4[3];
    param_1[9] = plVar4[2];
    param_1[10] = lVar2;
    plVar4[2] = 0;
    plVar4[3] = 0xf;
    *(undefined1 *)plVar4 = 0;
  }
  if (0xf < uStack_30) {
    pvVar6 = (void *)CONCAT71(uStack_47,local_48);
    pvVar5 = pvVar6;
    if ((0xfff < uStack_30 + 1) &&
       (pvVar5 = *(void **)((longlong)pvVar6 + -8),
       0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar5)))) {
LAB_1404690e0:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  QByteArray::~QByteArray(local_res18);
  QByteArray::~QByteArray((QByteArray *)local_res20);
  if (0xf < (ulonglong)param_2[3]) {
    pvVar5 = (void *)*param_2;
    pvVar6 = pvVar5;
    if ((0xfff < param_2[3] + 1U) &&
       (pvVar6 = *(void **)((longlong)pvVar5 + -8),
       0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar6)))) {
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

/* [VA: 0x140469180 | MOBILeditForensic.exe.c:732719] */
undefined8 * FUN_140469180(undefined8 *param_1,longlong *param_2,longlong *param_3)

{
  longlong *plVar1;
  undefined1 *puVar2;
  ulonglong uVar3;
  size_t _Size;
  ulonglong _Size_00;
  longlong lVar4;
  Algorithm AVar5;
  undefined1 *puVar6;
  undefined8 ***pppuVar7;
  QByteArray *this;
  longlong *plVar8;
  void *pvVar9;
  void *pvVar10;
  ulonglong uVar11;
  undefined8 ****ppppuVar12;
  longlong *local_a8;
  QByteArray local_98 [8];
  basic_string<> local_90 [8];
  undefined8 ***local_88;
  undefined8 uStack_80;
  ulonglong local_78;
  ulonglong uStack_70;
  undefined1 local_68;
  undefined7 uStack_67;
  undefined8 local_58;
  ulonglong uStack_50;
  
  param_1[1] = 0x200;
  param_1[2] = 0;
  *param_1 = filesystem_library::CFdeMtkBlockDecryptor::vftable;
  FUN_140293c50(param_1 + 3,param_3);
  plVar1 = param_1 + 7;
  *plVar1 = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0xf;
  *(undefined1 *)plVar1 = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0xf;
  *(undefined1 *)(param_1 + 0xb) = 0;
  _Size = param_2[2];
  _Size_00 = param_3[2];
  if (0x7fffffffffffffff - _Size < _Size_00) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  local_a8 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    local_a8 = (longlong *)*param_2;
  }
  plVar8 = param_3;
  if (0xf < (ulonglong)param_3[3]) {
    plVar8 = (longlong *)*param_3;
  }
  local_88 = (undefined8 ****)0x0;
  uStack_80 = 0;
  local_78 = 0;
  uStack_70 = 0;
  uVar3 = _Size_00 + _Size;
  uVar11 = 0xf;
  ppppuVar12 = &local_88;
  if (0xf < uVar3) {
    uVar11 = uVar3 | 0xf;
    if (uVar11 < 0x8000000000000000) {
      if (uVar11 < 0x16) {
        uVar11 = 0x16;
      }
      puVar2 = (undefined1 *)(uVar11 + 1);
      if (puVar2 == (undefined1 *)0x0) {
        ppppuVar12 = (undefined8 ****)0x0;
        local_88 = ppppuVar12;
      }
      else {
        if ((undefined1 *)0xfff < puVar2) {
          puVar6 = (undefined1 *)(uVar11 + 0x28);
          if (puVar6 <= puVar2) {
                    // WARNING: Subroutine does not return
            FUN_1400eab20();
          }
          goto LAB_14046928f;
        }
        ppppuVar12 = (undefined8 ****)FUN_140e361a4((size_t)puVar2);
        local_88 = ppppuVar12;
      }
    }
    else {
      uVar11 = 0x7fffffffffffffff;
      puVar6 = &DAT_8000000000000027;
LAB_14046928f:
      pppuVar7 = (undefined8 ***)FUN_140e361a4((size_t)puVar6);
      if (pppuVar7 == (undefined8 ***)0x0) goto LAB_140469473;
      ppppuVar12 = (undefined8 ****)((longlong)pppuVar7 + 0x27U & 0xffffffffffffffe0);
      ppppuVar12[-1] = pppuVar7;
      local_88 = ppppuVar12;
    }
  }
  local_78 = uVar3;
  uStack_70 = uVar11;
  memcpy(ppppuVar12,local_a8,_Size);
  memcpy((void *)(_Size + (longlong)ppppuVar12),plVar8,_Size_00);
  *(undefined1 *)((longlong)ppppuVar12 + uVar3) = 0;
  AVar5 = QByteArray::fromStdString(local_90);
  this = (QByteArray *)QCryptographicHash::hash(local_98,AVar5);
  plVar8 = (longlong *)QByteArray::toStdString(this);
  if (plVar1 != plVar8) {
    if (0xf < (ulonglong)param_1[10]) {
      pvVar9 = (void *)*plVar1;
      pvVar10 = pvVar9;
      if ((0xfff < param_1[10] + 1) &&
         (pvVar10 = *(void **)((longlong)pvVar9 + -8),
         0x1f < (ulonglong)((longlong)pvVar9 + (-8 - (longlong)pvVar10)))) goto LAB_140469408;
      thunk_FUN_140e3676c(pvVar10);
    }
    param_1[9] = 0;
    param_1[10] = 0xf;
    *(undefined1 *)plVar1 = 0;
    lVar4 = plVar8[1];
    *plVar1 = *plVar8;
    param_1[8] = lVar4;
    lVar4 = plVar8[3];
    param_1[9] = plVar8[2];
    param_1[10] = lVar4;
    plVar8[2] = 0;
    plVar8[3] = 0xf;
    *(undefined1 *)plVar8 = 0;
  }
  if (0xf < uStack_50) {
    pvVar10 = (void *)CONCAT71(uStack_67,local_68);
    pvVar9 = pvVar10;
    if ((0xfff < uStack_50 + 1) &&
       (pvVar9 = *(void **)((longlong)pvVar10 + -8),
       0x1f < (ulonglong)((longlong)pvVar10 + (-8 - (longlong)pvVar9)))) {
LAB_140469408:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar9);
  }
  local_58 = 0;
  uStack_50 = 0xf;
  local_68 = 0;
  QByteArray::~QByteArray(local_98);
  QByteArray::~QByteArray((QByteArray *)local_90);
  if (0xf < uStack_70) {
    ppppuVar12 = (undefined8 ****)local_88;
    if ((0xfff < uStack_70 + 1) &&
       (ppppuVar12 = (undefined8 ****)local_88[-1],
       0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)ppppuVar12)))) {
LAB_140469473:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar12);
  }
  if (0xf < (ulonglong)param_2[3]) {
    pvVar9 = (void *)*param_2;
    pvVar10 = pvVar9;
    if ((0xfff < param_2[3] + 1U) &&
       (pvVar10 = *(void **)((longlong)pvVar9 + -8),
       0x1f < (ulonglong)((longlong)pvVar9 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  if (0xf < (ulonglong)param_3[3]) {
    pvVar9 = (void *)*param_3;
    pvVar10 = pvVar9;
    if ((0xfff < param_3[3] + 1U) &&
       (pvVar10 = *(void **)((longlong)pvVar9 + -8),
       0x1f < (ulonglong)((longlong)pvVar9 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  return param_1;
}

/* [VA: 0x140469540 | MOBILeditForensic.exe.c:732911] */
undefined8 FUN_140469540(longlong param_1)

{
  return *(undefined8 *)(param_1 + 8);
}

/* [VA: 0x140469550 | MOBILeditForensic.exe.c:732919] */
void FUN_140469550(longlong param_1,void *param_2,undefined8 param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  QString *pQVar3;
  longlong *plVar4;
  QString local_res8 [8];
  undefined8 *local_res18 [2];
  undefined8 local_18;
  undefined8 local_10;
  
  local_10 = 0;
  plVar4 = (longlong *)(param_1 + 0x18);
  if (0xf < *(ulonglong *)(param_1 + 0x30)) {
    plVar4 = (longlong *)*plVar4;
  }
  local_18 = param_3;
  lVar1 = FUN_1405db000(2,param_2,*(ulonglong *)(param_1 + 8),plVar4,*(longlong *)(param_1 + 0x28),
                        param_2,(undefined8 *)*(ulonglong *)(param_1 + 8),&local_18,0);
  if (lVar1 != *(longlong *)(param_1 + 8)) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\BlockDecryptor.cpp"
                           ,0x48);
    this = QTextStream::operator<<((QTextStream *)*puVar2,"Cannot decrypt block ");
    pQVar3 = (QString *)QString::number((__uint64)local_res8,(int)param_3);
    QTextStream::operator<<(this,pQVar3);
    QString::~QString(local_res8);
    if (local_res18[0] != (undefined8 *)0x0) {
      (**(code **)*local_res18[0])(local_res18[0],1);
    }
  }
  return;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFdeBlockDecryptor::decryptSector (VA: 0x140469650)
 * Original Unit : BlockDecryptor.cpp
 * Source Line   : MOBILeditForensic.exe.c:732958
 * REA Evidence  : ev_12e6c4b4cb3ec6104c48f2466e7031b50fc82a3ec82defde86b208952d00c2af
 * Role          : Standard AOSP dm-crypt FDE sector decryptor (ESSIV-SHA256 with relative partition sector index)
 * ========================================================================== */
void FUN_140469650(longlong param_1,void *param_2,undefined8 ****param_3)

{
  void *pvVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *this;
  QString *pQVar4;
  void *pvVar5;
  undefined8 *******pppppppuVar6;
  longlong *plVar7;
  QString local_res8 [8];
  undefined8 *local_res20;
  undefined8 local_88;
  undefined8 local_80;
  longlong local_78;
  undefined8 local_70;
  undefined8 ******local_68;
  undefined8 local_60;
  undefined8 ******local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  ulonglong local_40;
  undefined8 local_38 [2];
  undefined8 local_28;
  ulonglong uStack_20;
  
  local_48 = 8;
  local_40 = 0xf;
  uStack_50 = 0;
  local_58 = (undefined8 ******)param_3;
  FUN_14030e3d0(&local_58,8,(ulonglong)(byte)local_res8[0],8,'\0');
  local_88 = 0;
  local_80 = 0;
  local_78 = param_1 + 0x38;
  if (0xf < *(ulonglong *)(param_1 + 0x50)) {
    local_78 = *(longlong *)(param_1 + 0x38);
  }
  local_70 = *(undefined8 *)(param_1 + 0x48);
  local_68 = &local_58;
  if (0xf < local_40) {
    local_68 = local_58;
  }
  local_60 = local_48;
  FUN_1403e88e0(local_38,0,&local_68,&local_78,&local_88,0);
  puVar3 = local_38;
  if (0xf < uStack_20) {
    puVar3 = (undefined8 *)CONCAT71(local_38[0]._1_7_,(undefined1)local_38[0]);
  }
  plVar7 = (longlong *)(param_1 + 0x18);
  if (0xf < *(ulonglong *)(param_1 + 0x30)) {
    plVar7 = (longlong *)*plVar7;
  }
  lVar2 = FUN_1405db000(1,param_2,*(ulonglong *)(param_1 + 8),plVar7,*(longlong *)(param_1 + 0x28),
                        param_2,(undefined8 *)*(ulonglong *)(param_1 + 8),puVar3,0);
  if (lVar2 != *(longlong *)(param_1 + 8)) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\BlockDecryptor.cpp"
                           ,0x27);
    this = QTextStream::operator<<((QTextStream *)*puVar3,"Cannot decrypt block ");
    pQVar4 = (QString *)QString::number((__uint64)local_res8,(int)param_3);
    QTextStream::operator<<(this,pQVar4);
    QString::~QString(local_res8);
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
  }
  if (0xf < uStack_20) {
    pvVar1 = (void *)CONCAT71(local_38[0]._1_7_,(undefined1)local_38[0]);
    pvVar5 = pvVar1;
    if ((0xfff < uStack_20 + 1) &&
       (pvVar5 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  local_28 = 0;
  uStack_20 = 0xf;
  local_38[0]._0_1_ = 0;
  if (0xf < local_40) {
    pppppppuVar6 = (undefined8 *******)local_58;
    if ((0xfff < local_40 + 1) &&
       (pppppppuVar6 = (undefined8 *******)local_58[-1],
       0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pppppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar6);
  }
  return;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CFdeMtkBlockDecryptor::decryptSector (VA: 0x140469880)
 * Original Unit : BlockDecryptor.cpp
 * Source Line   : MOBILeditForensic.exe.c:733055
 * REA Evidence  : ev_c4d195917d8e27d9d0bc4e5c665fe542f62ea37512b2acc6a57490f4a57cb640
 * Role          : MediaTek FDE sector decryptor (adds physical partition start LBA offset self+0x10 to sector index for ESSIV-SHA256)
 * ========================================================================== */
void FUN_140469880(longlong param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *this;
  QString *pQVar4;
  void *pvVar5;
  undefined8 ****ppppuVar6;
  longlong *plVar7;
  QString local_res8 [8];
  undefined8 *local_res18 [2];
  undefined8 local_88;
  undefined8 local_80;
  longlong local_78;
  undefined8 local_70;
  undefined8 ***local_68;
  undefined8 local_60;
  undefined8 ***local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  ulonglong local_40;
  undefined8 local_38 [2];
  undefined8 local_28;
  ulonglong uStack_20;
  
  local_58 = (undefined8 ***)(*(longlong *)(param_1 + 0x10) + param_3);
  local_48 = 8;
  local_40 = 0xf;
  uStack_50 = 0;
  FUN_14030e3d0(&local_58,8,(ulonglong)(byte)local_res8[0],8,'\0');
  local_88 = 0;
  local_80 = 0;
  local_78 = param_1 + 0x38;
  if (0xf < *(ulonglong *)(param_1 + 0x50)) {
    local_78 = *(longlong *)(param_1 + 0x38);
  }
  local_70 = *(undefined8 *)(param_1 + 0x48);
  local_68 = &local_58;
  if (0xf < local_40) {
    local_68 = local_58;
  }
  local_60 = local_48;
  FUN_1403e88e0(local_38,0,&local_68,&local_78,&local_88,0);
  puVar3 = local_38;
  if (0xf < uStack_20) {
    puVar3 = (undefined8 *)CONCAT71(local_38[0]._1_7_,(undefined1)local_38[0]);
  }
  plVar7 = (longlong *)(param_1 + 0x18);
  if (0xf < *(ulonglong *)(param_1 + 0x30)) {
    plVar7 = (longlong *)*plVar7;
  }
  lVar2 = FUN_1405db000(1,param_2,*(ulonglong *)(param_1 + 8),plVar7,*(longlong *)(param_1 + 0x28),
                        param_2,(undefined8 *)*(ulonglong *)(param_1 + 8),puVar3,0);
  if (lVar2 != *(longlong *)(param_1 + 8)) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\BlockDecryptor.cpp"
                           ,0x3a);
    this = QTextStream::operator<<((QTextStream *)*puVar3,"Cannot decrypt block ");
    pQVar4 = (QString *)QString::number((__uint64)local_res8,(int)param_3);
    QTextStream::operator<<(this,pQVar4);
    QString::~QString(local_res8);
    if (local_res18[0] != (undefined8 *)0x0) {
      (**(code **)*local_res18[0])(local_res18[0],1);
    }
  }
  if (0xf < uStack_20) {
    pvVar1 = (void *)CONCAT71(local_38[0]._1_7_,(undefined1)local_38[0]);
    pvVar5 = pvVar1;
    if ((0xfff < uStack_20 + 1) &&
       (pvVar5 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  local_28 = 0;
  uStack_20 = 0xf;
  local_38[0]._0_1_ = 0;
  if (0xf < local_40) {
    ppppuVar6 = (undefined8 ****)local_58;
    if ((0xfff < local_40 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_58[-1],
       0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar6);
  }
  return;
}

/* [VA: 0x140469ac0 | MOBILeditForensic.exe.c:733152] */
void FUN_140469ac0(longlong param_1,ulonglong param_2)

{
  *(ulonglong *)(param_1 + 0x10) = param_2 / *(ulonglong *)(param_1 + 8);
  return;
}

/* [VA: 0x140469ad0 | MOBILeditForensic.exe.c:733161] */
void FUN_140469ad0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  undefined8 local_res18;
  undefined8 local_res20;
  
  local_res18 = param_3;
  local_res20 = param_4;
  puVar1 = (undefined8 *)FUN_1400fd2d0();
  __stdio_common_vfwprintf(*puVar1,param_1,param_2,0,&local_res18);
  return;
}

/* [VA: 0x140469b20 | MOBILeditForensic.exe.c:733177] */
void FUN_140469b20(longlong param_1)

{
  if (param_1 != 0) {
    DeleteCriticalSection((LPCRITICAL_SECTION)(param_1 + 0x30));
    (**(code **)(param_1 + 0x2002e0))(param_1);
  }
  return;
}

/* [VA: 0x140469b50 | MOBILeditForensic.exe.c:733189] */
undefined4 * FUN_140469b50(uint param_1,longlong *param_2,ulonglong param_3,ulonglong param_4)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  longlong *plVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  
  uVar5 = param_3 & 0xffffffff;
  plVar4 = param_2;
  uVar6 = param_3;
  uVar7 = param_4;
  FUN_14048fd70();
  if ((param_1 == 0) || (*param_2 == 0)) {
    FUN_14048fd70();
    FUN_14048fda0(0x2000000);
    FUN_14048fdc0("tsk_img_open",plVar4,uVar6,uVar7);
  }
  else if ((int)param_4 - 1U < 0x1ff) {
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("sector size is less than 512 bytes (%d)",param_4 & 0xffffffff,uVar6,uVar7);
  }
  else if ((param_4 & 0x1ff) == 0) {
    iVar1 = (int)param_3;
    if (DAT_14366603c != 0) {
      uVar2 = __acrt_iob_func(2);
      uVar7 = (ulonglong)param_1;
      FUN_140469ad0(uVar2,L"tsk_img_open: Type: %d   NumImg: %d  Img1: %ls\n",uVar5,uVar7);
      uVar6 = uVar5;
    }
    if (iVar1 == 0) {
      FUN_14048fd70();
      puVar3 = FUN_140490cd0(param_1,param_2,(wchar_t *)(param_4 & 0xffffffff),uVar7);
      if (puVar3 != (undefined4 *)0x0) {
        InitializeCriticalSection((LPCRITICAL_SECTION)(puVar3 + 0xc));
        return puVar3;
      }
      iVar1 = FUN_14048fca0();
      if (iVar1 == 0) {
        FUN_14048fd70();
        FUN_14048fda0(0x2000002);
      }
    }
    else {
      if (iVar1 == 1) {
        puVar3 = FUN_140490cd0(param_1,param_2,(wchar_t *)(param_4 & 0xffffffff),uVar7);
      }
      else {
        if (iVar1 != 0x8000) {
          FUN_14048fd70();
          FUN_14048fda0(0x2000003);
          FUN_14048fdc0(&DAT_141cf3de0,param_3 & 0xffffffff,uVar6,uVar7);
          return (undefined4 *)0x0;
        }
        puVar3 = FUN_140491cc0(param_1,param_2,param_4 & 0xffffffff,uVar7);
      }
      if (puVar3 != (undefined4 *)0x0) {
        InitializeCriticalSection((LPCRITICAL_SECTION)(puVar3 + 0xc));
        return puVar3;
      }
    }
  }
  else {
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("sector size is not a multiple of 512 (%d)",param_4 & 0xffffffff,uVar6,uVar7);
  }
  return (undefined4 *)0x0;
}

/* [VA: 0x140469d00 | MOBILeditForensic.exe.c:733265] */
undefined4 *
FUN_140469d00(undefined4 *param_1,undefined8 param_2,uint param_3,longlong param_4,longlong param_5,
             longlong param_6)

{
  uint uVar1;
  undefined8 uVar2;
  
  if (param_1 == (undefined4 *)0x0) {
    uVar2 = param_2;
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("external image info pointer was null",param_2,uVar2,param_4);
    return (undefined4 *)0x0;
  }
  if (param_4 == 0) {
    uVar2 = param_2;
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("external image read pointer was null",param_2,uVar2,param_4);
    return (undefined4 *)0x0;
  }
  if (param_5 == 0) {
    uVar2 = param_2;
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("external image close pointer was null",param_2,uVar2,param_4);
    return (undefined4 *)0x0;
  }
  if (param_6 == 0) {
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("external image imgstat pointer was null",param_6,param_2,param_4);
    return (undefined4 *)0x0;
  }
  if (param_3 - 1 < 0x1ff) {
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("sector size is less than 512 bytes (%d)",(ulonglong)param_3,param_2,param_4);
    return (undefined4 *)0x0;
  }
  if ((param_3 & 0x1ff) != 0) {
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("sector size is not a multiple of 512 (%d)",(ulonglong)param_3,param_2,param_4);
    return (undefined4 *)0x0;
  }
  *(longlong *)(param_1 + 0x800b8) = param_5;
  *param_1 = 0x39204231;
  uVar1 = 0x200;
  if (param_3 != 0) {
    uVar1 = param_3;
  }
  param_1[1] = 0x1000;
  param_1[5] = uVar1;
  *(undefined8 *)(param_1 + 2) = param_2;
  *(longlong *)(param_1 + 0x800b6) = param_4;
  *(longlong *)(param_1 + 0x800ba) = param_6;
  InitializeCriticalSection((LPCRITICAL_SECTION)(param_1 + 0xc));
  return param_1;
}

/* [VA: 0x140469e90 | MOBILeditForensic.exe.c:733329] */
void FUN_140469e90(longlong param_1,uint param_2,uint param_3)

{
  longlong local_res8 [4];
  
  local_res8[0] = param_1;
  FUN_140469b50(1,local_res8,(ulonglong)param_2,(ulonglong)param_3);
  return;
}

/* [VA: 0x140469ec0 | MOBILeditForensic.exe.c:733341] */
undefined4 * FUN_140469ec0(uint param_1,byte *param_2,undefined2 **param_3,short *param_4)

{
  char *pcVar1;
  uint uVar2;
  longlong *_Memory;
  undefined2 *puVar3;
  undefined4 *puVar4;
  byte *pbVar5;
  longlong lVar6;
  undefined4 *puVar7;
  byte *pbVar8;
  undefined4 *puVar9;
  undefined2 **ppuVar10;
  short *psVar11;
  undefined2 *local_58;
  longlong local_50;
  longlong local_48 [2];
  
  puVar9 = (undefined4 *)0x0;
  pbVar5 = param_2;
  ppuVar10 = param_3;
  psVar11 = param_4;
  _Memory = FUN_140490a50((longlong)(int)param_1 * 8,param_2,param_3,param_4);
  if (_Memory == (longlong *)0x0) {
    return (undefined4 *)0x0;
  }
  if (0 < (int)param_1) {
    local_50 = (longlong)_Memory - (longlong)param_2;
    puVar7 = puVar9;
    pbVar8 = param_2;
    do {
      lVar6 = -1;
      do {
        pcVar1 = (char *)(*(longlong *)pbVar8 + 1 + lVar6);
        lVar6 = lVar6 + 1;
      } while (*pcVar1 != '\0');
      puVar3 = FUN_140490a50(lVar6 * 2 + 2,pbVar5,ppuVar10,psVar11);
      *(undefined2 **)(pbVar8 + local_50) = puVar3;
      puVar4 = puVar9;
      if (puVar3 == (undefined2 *)0x0) goto LAB_140469fd4;
      local_48[0] = *(longlong *)pbVar8;
      psVar11 = puVar3 + lVar6;
      ppuVar10 = &local_58;
      pbVar5 = (byte *)(lVar6 + local_48[0]);
      local_58 = puVar3;
      uVar2 = FUN_140490550(local_48,pbVar5,ppuVar10,psVar11,1);
      if (uVar2 != 0) {
        FUN_14048fda0(0x200000c);
        FUN_14048fdc0("tsk_img_open_utf8: Error converting image %s %d",
                      *(undefined8 *)(param_2 + (longlong)(int)puVar7 * 8),(ulonglong)uVar2,psVar11)
        ;
        puVar4 = (undefined4 *)0x0;
        goto LAB_140469fd4;
      }
      uVar2 = (int)puVar7 + 1;
      puVar7 = (undefined4 *)(ulonglong)uVar2;
      pbVar8 = pbVar8 + 8;
      *local_58 = 0;
    } while ((int)uVar2 < (int)param_1);
  }
  puVar4 = FUN_140469b50(param_1,_Memory,(ulonglong)param_3 & 0xffffffff,
                         (ulonglong)param_4 & 0xffffffff);
LAB_140469fd4:
  if (0 < (int)param_1) {
    do {
      free((void *)_Memory[(longlong)puVar9]);
      puVar9 = (undefined4 *)((longlong)puVar9 + 1);
    } while ((longlong)puVar9 < (longlong)(int)param_1);
  }
  free(_Memory);
  if (puVar4 != (undefined4 *)0x0) {
    InitializeCriticalSection((LPCRITICAL_SECTION)(puVar4 + 0xc));
  }
  return puVar4;
}

/* [VA: 0x14046a050 | MOBILeditForensic.exe.c:733420] */
undefined4 * FUN_14046a050(longlong param_1,byte *param_2,undefined2 **param_3,short *param_4)

{
  char *pcVar1;
  longlong lVar2;
  uint uVar3;
  longlong *_Memory;
  undefined2 *puVar4;
  undefined4 *puVar5;
  longlong lVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined2 *local_res8;
  uint local_res10;
  longlong local_res20;
  longlong local_48 [2];
  
  local_res10 = (uint)param_2;
  uVar7 = (ulonglong)param_3 & 0xffffffff;
  puVar5 = (undefined4 *)0x0;
  local_res20 = param_1;
  _Memory = FUN_140490a50(8,param_2,param_3,param_4);
  if (_Memory != (longlong *)0x0) {
    plVar8 = _Memory;
    do {
      lVar2 = *(longlong *)(((longlong)&local_res20 - (longlong)_Memory) + (longlong)plVar8);
      lVar6 = -1;
      do {
        pcVar1 = (char *)(lVar2 + 1 + lVar6);
        lVar6 = lVar6 + 1;
      } while (*pcVar1 != '\0');
      puVar4 = FUN_140490a50(lVar6 * 2 + 2,param_2,param_3,param_4);
      *plVar8 = (longlong)puVar4;
      if (puVar4 == (undefined2 *)0x0) {
LAB_14046a188:
        free((void *)*_Memory);
        free(_Memory);
        return (undefined4 *)0x0;
      }
      param_4 = puVar4 + lVar6;
      param_2 = (byte *)(lVar2 + lVar6);
      param_3 = &local_res8;
      local_res8 = puVar4;
      local_48[0] = lVar2;
      uVar3 = FUN_140490550(local_48,param_2,param_3,param_4,1);
      if (uVar3 != 0) {
        FUN_14048fda0(0x200000c);
        FUN_14048fdc0("tsk_img_open_utf8: Error converting image %s %d",lVar2,(ulonglong)uVar3,
                      param_4);
        goto LAB_14046a188;
      }
      uVar3 = (int)puVar5 + 1;
      puVar5 = (undefined4 *)(ulonglong)uVar3;
      plVar8 = plVar8 + 1;
      *local_res8 = 0;
    } while ((int)uVar3 < 1);
    puVar5 = FUN_140469b50(1,_Memory,(ulonglong)local_res10,uVar7);
    free((void *)*_Memory);
    free(_Memory);
    if (puVar5 != (undefined4 *)0x0) {
      InitializeCriticalSection((LPCRITICAL_SECTION)(puVar5 + 0xc));
    }
  }
  return puVar5;
}

/* [VA: 0x14046a1d0 | MOBILeditForensic.exe.c:733488] */
size_t FUN_14046a1d0(longlong param_1,ulonglong param_2,void *param_3,size_t param_4,
                    undefined1 param_5)

{
  LPCRITICAL_SECTION lpCriticalSection;
  int iVar1;
  size_t sVar2;
  longlong lVar3;
  ulonglong uVar4;
  longlong lVar5;
  int iVar6;
  longlong lVar7;
  void *pvVar8;
  longlong *plVar9;
  size_t sVar10;
  int iVar11;
  int *piVar12;
  longlong local_res8;
  
  sVar2 = 0;
  iVar11 = 0;
  if (param_1 == 0) {
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("tsk_img_read: a_img_info: NULL",param_2,param_3,param_4);
    return 0xffffffffffffffff;
  }
  if (param_3 == (void *)0x0) {
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("tsk_img_read: a_buf: NULL",param_2,param_3,param_4);
    return 0xffffffffffffffff;
  }
  if ((longlong)param_2 < 0) {
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("tsk_img_read: a_off: %lld",param_2,param_3,param_4);
    return 0xffffffffffffffff;
  }
  if ((longlong)param_4 < 0) {
    sVar2 = param_4;
    FUN_14048fd70();
    FUN_14048fda0(0x2000009);
    FUN_14048fdc0("tsk_img_read: a_len: %zd",param_4,param_3,sVar2);
    return 0xffffffffffffffff;
  }
  lpCriticalSection = (LPCRITICAL_SECTION)(param_1 + 0x30);
  pvVar8 = param_3;
  sVar10 = param_4;
  EnterCriticalSection(lpCriticalSection);
  if ((((uint)param_2 & 0x1ff) + param_4 < 0x10001) && ((*(byte *)(param_1 + 0x20) & 2) == 0)) {
    lVar7 = *(longlong *)(param_1 + 8);
    if ((longlong)param_2 < lVar7) {
      if ((lVar7 < (longlong)param_4) ||
         (sVar10 = param_4, (longlong)(lVar7 - param_4) <= (longlong)param_2)) {
        sVar10 = lVar7 - param_2;
      }
      piVar12 = (int *)(param_1 + 0x20015c);
      local_res8 = 0x20000;
      plVar9 = (longlong *)(param_1 + 0x200058);
      iVar6 = 2;
      do {
        if (plVar9[0x30] == 0) {
LAB_14046a431:
          iVar11 = iVar6 + -2;
        }
        else if (((sVar2 == 0) && (lVar7 = *plVar9, lVar7 <= (longlong)param_2)) &&
                (param_2 + sVar10 <= (ulonglong)(plVar9[0x30] + lVar7))) {
          memcpy(param_3,(void *)(param_1 + -0x1ffa8 + (local_res8 - lVar7) + param_2),sVar10);
          piVar12[-1] = 1000;
          sVar2 = sVar10;
        }
        else {
          iVar1 = piVar12[-1];
          piVar12[-1] = iVar1 + -1;
          if ((*(longlong *)(param_1 + 0x2001d8 + (longlong)iVar11 * 8) != 0) &&
             (iVar1 + -1 < *(int *)(param_1 + 0x200158 + (longlong)iVar11 * 4))) goto LAB_14046a431;
        }
        if (plVar9[0x31] == 0) {
LAB_14046a4a9:
          iVar11 = iVar6 + -1;
        }
        else if (((sVar2 == 0) && (lVar7 = plVar9[1], lVar7 <= (longlong)param_2)) &&
                (param_2 + sVar10 <= (ulonglong)(lVar7 + plVar9[0x31]))) {
          memcpy(param_3,(void *)(param_1 + -0xffa8 + (local_res8 - lVar7) + param_2),sVar10);
          *piVar12 = 1000;
          sVar2 = sVar10;
        }
        else {
          iVar1 = *piVar12;
          *piVar12 = iVar1 + -1;
          if ((*(longlong *)(param_1 + 0x2001d8 + (longlong)iVar11 * 8) != 0) &&
             (iVar1 + -1 < *(int *)(param_1 + 0x200158 + (longlong)iVar11 * 4))) goto LAB_14046a4a9;
        }
        if (plVar9[0x32] == 0) {
LAB_14046a529:
          iVar11 = iVar6;
        }
        else if (((sVar2 == 0) && (lVar7 = plVar9[2], lVar7 <= (longlong)param_2)) &&
                (param_2 + sVar10 <= (ulonglong)(lVar7 + plVar9[0x32]))) {
          memcpy(param_3,(void *)(param_1 + 0x58 + (local_res8 - lVar7) + param_2),sVar10);
          piVar12[1] = 1000;
          sVar2 = sVar10;
        }
        else {
          iVar1 = piVar12[1];
          piVar12[1] = iVar1 + -1;
          if ((*(longlong *)(param_1 + 0x2001d8 + (longlong)iVar11 * 8) != 0) &&
             (iVar1 + -1 < *(int *)(param_1 + 0x200158 + (longlong)iVar11 * 4))) goto LAB_14046a529;
        }
        if (plVar9[0x33] == 0) {
LAB_14046a5ab:
          iVar11 = iVar6 + 1;
        }
        else if (((sVar2 == 0) && (lVar7 = plVar9[3], lVar7 <= (longlong)param_2)) &&
                (param_2 + sVar10 <= (ulonglong)(lVar7 + plVar9[0x33]))) {
          memcpy(param_3,(void *)(param_1 + 0x10058 + (local_res8 - lVar7) + param_2),sVar10);
          piVar12[2] = 1000;
          sVar2 = sVar10;
        }
        else {
          iVar1 = piVar12[2];
          piVar12[2] = iVar1 + -1;
          if ((*(longlong *)(param_1 + 0x2001d8 + (longlong)iVar11 * 8) != 0) &&
             (iVar1 + -1 < *(int *)(param_1 + 0x200158 + (longlong)iVar11 * 4))) goto LAB_14046a5ab;
        }
        local_res8 = local_res8 + 0x40000;
        plVar9 = plVar9 + 4;
        piVar12 = piVar12 + 4;
        iVar1 = iVar6 + 2;
        iVar6 = iVar6 + 4;
      } while (iVar1 < 0x20);
      if (sVar2 == 0) {
        lVar7 = (longlong)iVar11;
        uVar4 = param_2 & 0xfffffffffffffe00;
        *(ulonglong *)(param_1 + 0x200058 + lVar7 * 8) = uVar4;
        if (*(longlong *)(param_1 + 8) < (longlong)(uVar4 + 0x10000)) {
          lVar3 = *(longlong *)(param_1 + 8) - uVar4;
        }
        else {
          lVar3 = 0x10000;
        }
        lVar3 = (**(code **)(param_1 + 0x2002d8))
                          (param_1,uVar4,param_1 + 0x58 + lVar7 * 0x10000,lVar3,param_5);
        if (lVar3 < 1) {
          *(undefined8 *)(param_1 + 0x2001d8 + lVar7 * 8) = 0;
          *(undefined4 *)(param_1 + 0x200158 + lVar7 * 4) = 0;
          *(undefined8 *)(param_1 + 0x200058 + lVar7 * 8) = 0;
          sVar2 = FUN_14046a700(param_1,param_2,param_3,param_4,param_5);
        }
        else {
          *(undefined4 *)(param_1 + 0x200158 + lVar7 * 4) = 1000;
          lVar5 = param_2 - *(longlong *)(param_1 + 0x200058 + lVar7 * 8);
          *(longlong *)(param_1 + 0x2001d8 + lVar7 * 8) = lVar3;
          if (lVar3 < lVar5) {
            sVar2 = 0;
          }
          else {
            sVar2 = lVar3 - lVar5;
            if ((longlong)(lVar5 + sVar10) <= lVar3) {
              sVar2 = sVar10;
            }
            if (sVar2 != 0) {
              memcpy(param_3,(void *)(lVar5 + 0x58 + lVar7 * 0x10000 + param_1),sVar2);
            }
          }
        }
      }
      LeaveCriticalSection(lpCriticalSection);
    }
    else {
      LeaveCriticalSection(lpCriticalSection);
      FUN_14048fd70();
      FUN_14048fda0(0x2000008);
      FUN_14048fdc0("tsk_img_read - %lld",param_2,pvVar8,sVar10);
      sVar2 = 0xffffffffffffffff;
    }
  }
  else {
    sVar2 = FUN_14046a700(param_1,param_2,param_3,param_4,param_5);
    LeaveCriticalSection(lpCriticalSection);
  }
  return sVar2;
}

/* [VA: 0x14046a700 | MOBILeditForensic.exe.c:733675] */
size_t FUN_14046a700(longlong param_1,undefined8 param_2,void *param_3,size_t param_4,
                    undefined1 param_5)

{
  uint uVar1;
  void *_Src;
  ulonglong uVar2;
  ulonglong uVar3;
  size_t sVar4;
  
  uVar1 = *(uint *)(param_1 + 0x14);
  if ((uVar1 == 0) || (param_4 % (ulonglong)uVar1 == 0)) {
    param_4 = (**(code **)(param_1 + 0x2002d8))(param_1,param_2,param_3,param_4,param_5);
  }
  else {
    uVar3 = (uVar1 - 1) + param_4;
    uVar2 = uVar3 % (ulonglong)uVar1;
    sVar4 = uVar3 - uVar2;
    _Src = FUN_140490a50(sVar4,uVar2,(ulonglong)uVar1,param_4);
    if (_Src == (void *)0x0) {
      param_4 = 0xffffffffffffffff;
    }
    else {
      sVar4 = (**(code **)(param_1 + 0x2002d8))(param_1,param_2,_Src,sVar4,param_5);
      if (((longlong)sVar4 < 1) || ((longlong)param_4 <= (longlong)sVar4)) {
        memcpy(param_3,_Src,param_4);
        free(_Src);
      }
      else {
        memcpy(param_3,_Src,sVar4);
        free(_Src);
        param_4 = sVar4;
      }
    }
  }
  return param_4;
}

/* [VA: 0x14046a810 | MOBILeditForensic.exe.c:733715] */
longlong FUN_14046a810(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x14046a840 | MOBILeditForensic.exe.c:733724] */
undefined8 * FUN_14046a840(longlong *param_1,void *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  void *pvVar4;
  code *pcVar5;
  longlong lVar6;
  undefined8 uVar7;
  longlong lVar8;
  ulonglong uVar9;
  undefined8 *_Dst;
  longlong lVar10;
  undefined8 *puVar11;
  size_t _Size;
  void *pvVar12;
  
  lVar8 = *param_1;
  lVar10 = ((longlong)param_2 - lVar8) / 0x12 + ((longlong)param_2 - lVar8 >> 0x3f);
  lVar6 = (param_1[1] - lVar8) / 0x48;
  if (lVar6 == 0x38e38e38e38e38e) {
    FUN_14046ad80();
    pcVar5 = (code *)swi(3);
    puVar11 = (undefined8 *)(*pcVar5)();
    return puVar11;
  }
  uVar1 = lVar6 + 1;
  uVar2 = (param_1[2] - lVar8) / 0x48;
  if (0x38e38e38e38e38e - (uVar2 >> 1) < uVar2) {
LAB_14046aa5f:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar2 = (uVar2 >> 1) + uVar2;
  uVar9 = uVar1;
  if (uVar1 <= uVar2) {
    uVar9 = uVar2;
  }
  if (0x38e38e38e38e38e < uVar9) goto LAB_14046aa5f;
  uVar2 = uVar9 * 0x48;
  if (uVar2 == 0) {
    puVar11 = (undefined8 *)0x0;
  }
  else if (uVar2 < 0x1000) {
    puVar11 = (undefined8 *)FUN_140e361a4(uVar2);
  }
  else {
    if (uVar2 + 0x27 <= uVar2) goto LAB_14046aa5f;
    lVar8 = FUN_140e361a4(uVar2 + 0x27);
    if (lVar8 == 0) goto LAB_14046aa58;
    puVar11 = (undefined8 *)(lVar8 + 0x27U & 0xffffffffffffffe0);
    puVar11[-1] = lVar8;
  }
  puVar3 = puVar11 + ((lVar10 >> 2) - (lVar10 >> 0x3f)) * 9;
  uVar7 = param_3[1];
  *puVar3 = *param_3;
  puVar3[1] = uVar7;
  uVar7 = param_3[3];
  puVar3[2] = param_3[2];
  puVar3[3] = uVar7;
  uVar7 = param_3[5];
  puVar3[4] = param_3[4];
  puVar3[5] = uVar7;
  uVar7 = param_3[7];
  puVar3[6] = param_3[6];
  puVar3[7] = uVar7;
  puVar3[8] = param_3[8];
  pvVar4 = (void *)*param_1;
  if (param_2 == (void *)param_1[1]) {
    _Size = param_1[1] - (longlong)pvVar4;
    _Dst = puVar11;
    param_2 = pvVar4;
  }
  else {
    memmove(puVar11,pvVar4,(longlong)param_2 - (longlong)pvVar4);
    _Dst = puVar3 + 9;
    _Size = param_1[1] - (longlong)param_2;
  }
  memmove(_Dst,param_2,_Size);
  pvVar4 = (void *)*param_1;
  if (pvVar4 != (void *)0x0) {
    pvVar12 = pvVar4;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar4) / 0x48) * 0x48)) &&
       (pvVar12 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar12)))) {
LAB_14046aa58:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  *param_1 = (longlong)puVar11;
  param_1[1] = (longlong)(puVar11 + uVar1 * 9);
  param_1[2] = (longlong)(puVar11 + uVar9 * 9);
  return puVar3;
}

/* [VA: 0x14046aa70 | MOBILeditForensic.exe.c:733824] */
undefined8 * FUN_14046aa70(undefined8 *param_1,undefined8 param_2)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  *param_1 = filesystem_library::CPhysicalEncryptionInfo::vftable;
  puVar2 = (undefined8 *)0x0;
  param_1[1] = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x88);
  if (puVar1 != (undefined8 *)0x0) {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    puVar1[5] = 0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    puVar1[10] = 0;
    puVar1[0xb] = 0;
    puVar1[0xc] = 0;
    puVar1[0xd] = 0;
    puVar1[0xe] = 0;
    puVar1[0xf] = 0;
    puVar1[0x10] = 0;
    puVar1[6] = 0;
    puVar1[7] = 0;
    puVar1[8] = 0;
    puVar1[9] = 0;
    puVar1[10] = 0;
    puVar1[0xb] = 0xf;
    *(undefined1 *)(puVar1 + 8) = 0;
    puVar1[0xc] = 0;
    puVar1[0xd] = 0;
    QByteArray::QByteArray((QByteArray *)(puVar1 + 0xe));
    *(undefined1 *)(puVar1 + 0xf) = 0;
    QByteArray::QByteArray((QByteArray *)(puVar1 + 0x10));
    puVar2 = puVar1;
  }
  param_1[1] = puVar2;
  puVar2[4] = param_1;
  *(code **)param_1[1] = FUN_14046b0a0;
  *(undefined1 **)(param_1[1] + 8) = &LAB_14046b290;
  *(undefined1 **)(param_1[1] + 0x10) = &LAB_14046b270;
  *(undefined1 **)(param_1[1] + 0x18) = &LAB_14046b260;
  *(undefined8 *)(param_1[1] + 0x68) = param_2;
  return param_1;
}

/* [FID Helper | MOBILeditForensic.exe.c:733876] */
// Library Function - Multiple Matches With Different Base Names
//  public: __cdecl std::vector<struct GSISymbolEntry,class std::allocator<struct GSISymbolEntry>
// >::~vector<struct GSISymbolEntry,class std::allocator<struct GSISymbolEntry> >(void) __ptr64
//  private: void __cdecl std::vector<struct GSISymbolEntry,class std::allocator<struct
// GSISymbolEntry> >::_Tidy(void) __ptr64
// 
// Library: Visual Studio 2019 Release

void FID_conflict__vector<>(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar1) / 0x48) * 0x48)) &&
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
  return;
}

/* [VA: 0x14046ac00 | MOBILeditForensic.exe.c:733909] */
void FUN_14046ac00(undefined8 *param_1)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  
  pvVar1 = (void *)param_1[1];
  *param_1 = filesystem_library::CPhysicalEncryptionInfo::vftable;
  if (pvVar1 == (void *)0x0) {
    return;
  }
  QByteArray::~QByteArray((QByteArray *)((longlong)pvVar1 + 0x80));
  QByteArray::~QByteArray((QByteArray *)((longlong)pvVar1 + 0x70));
  if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x58)) {
    pvVar2 = *(void **)((longlong)pvVar1 + 0x40);
    pvVar3 = pvVar2;
    if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x58) + 1) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  *(undefined8 *)((longlong)pvVar1 + 0x50) = 0;
  *(undefined8 *)((longlong)pvVar1 + 0x58) = 0xf;
  *(undefined1 *)((longlong)pvVar1 + 0x40) = 0;
  FID_conflict__vector<>((longlong *)((longlong)pvVar1 + 0x28));
  thunk_FUN_140e3676c(pvVar1);
  return;
}

/* [VA: 0x14046acb0 | MOBILeditForensic.exe.c:733944] */
undefined8 * FUN_14046acb0(undefined8 *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  void *pvVar3;
  
  pvVar1 = (void *)param_1[1];
  *param_1 = filesystem_library::CPhysicalEncryptionInfo::vftable;
  if (pvVar1 != (void *)0x0) {
    QByteArray::~QByteArray((QByteArray *)((longlong)pvVar1 + 0x80));
    QByteArray::~QByteArray((QByteArray *)((longlong)pvVar1 + 0x70));
    if (0xf < *(ulonglong *)((longlong)pvVar1 + 0x58)) {
      pvVar2 = *(void **)((longlong)pvVar1 + 0x40);
      pvVar3 = pvVar2;
      if ((0xfff < *(ulonglong *)((longlong)pvVar1 + 0x58) + 1) &&
         (pvVar3 = *(void **)((longlong)pvVar2 + -8),
         0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar3);
    }
    *(undefined8 *)((longlong)pvVar1 + 0x50) = 0;
    *(undefined8 *)((longlong)pvVar1 + 0x58) = 0xf;
    *(undefined1 *)((longlong)pvVar1 + 0x40) = 0;
    FID_conflict__vector<>((longlong *)((longlong)pvVar1 + 0x28));
    thunk_FUN_140e3676c(pvVar1);
  }
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x14046ad80 | MOBILeditForensic.exe.c:733981] */
void FUN_14046ad80(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x14046ada0 | MOBILeditForensic.exe.c:733990] */
void FUN_14046ada0(longlong param_1,QByteArray *param_2)

{
  int iVar1;
  longlong lVar2;
  char *pcVar3;
  char *pcVar4;
  
  lVar2 = *(longlong *)(param_1 + 8);
  iVar1 = *(int *)(*(longlong *)param_2 + 4);
  pcVar3 = QByteArray::data(param_2);
  pcVar4 = QByteArray::data(param_2);
  FUN_140295800((longlong *)(lVar2 + 0x40),pcVar4,
                (size_t)(pcVar3 + ((longlong)iVar1 - (longlong)pcVar4)));
  return;
}

/* [VA: 0x14046ae00 | MOBILeditForensic.exe.c:734009] */
void FUN_14046ae00(longlong param_1,QByteArray *param_2,QByteArray *param_3)

{
  int iVar1;
  longlong lVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  void *pvVar5;
  QTextStream *pQVar6;
  longlong lVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  longlong lVar10;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  
  if (((*(int *)(*(longlong *)param_3 + 4) == 0) || (0x40 < *(int *)(*(longlong *)param_3 + 4))) ||
     (*(int *)(*(longlong *)param_2 + 4) != 8)) {
    if (DAT_143676a10 == (undefined8 *)0x0) {
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        local_res20 = (undefined8 *)FUN_140e361a4(0x58);
        if (local_res20 == (undefined8 *)0x0) {
          DAT_143676a10 = (undefined8 *)0x0;
        }
        else {
          DAT_143676a10 = FUN_1405643d0(local_res20);
        }
        DAT_143676a90 = 1;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    }
    puVar4 = FUN_140565240((longlong)DAT_143676a10,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalEncryptionInfo.cpp"
                           ,0x5c);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar4,"Invalid key size: ");
    pQVar6 = QTextStream::operator<<(pQVar6,*(int *)(*(longlong *)param_3 + 4));
    pQVar6 = QTextStream::operator<<(pQVar6,", or descriptor size: ");
    QTextStream::operator<<(pQVar6,*(int *)(*(longlong *)param_2 + 4));
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
  }
  else {
    uVar8 = 0;
    lVar10 = *(longlong *)(param_1 + 8);
    lVar7 = *(longlong *)(lVar10 + 0x30) - *(longlong *)(lVar10 + 0x28);
    lVar2 = lVar7 >> 0x3f;
    uVar9 = uVar8;
    if (lVar7 / 0x48 + lVar2 != lVar2) {
      do {
        lVar10 = *(longlong *)(lVar10 + 0x28);
        plVar3 = QByteArray::operator_void_const____ptr64(param_2);
        if (*(longlong *)(lVar10 + uVar8) == *plVar3) {
          iVar1 = *(int *)(*(longlong *)param_3 + 4);
          lVar10 = *(longlong *)(*(longlong *)(param_1 + 8) + 0x28);
          pvVar5 = QByteArray::operator_void_const____ptr64(param_3);
          memcpy((void *)(lVar10 + uVar9 * 0x48 + 8),pvVar5,(longlong)iVar1);
          return;
        }
        uVar9 = uVar9 + 1;
        uVar8 = uVar8 + 0x48;
        lVar10 = *(longlong *)(param_1 + 8);
      } while (uVar9 < (ulonglong)
                       ((*(longlong *)(lVar10 + 0x30) - *(longlong *)(lVar10 + 0x28)) / 0x48));
    }
    puVar4 = QByteArray::operator_void_const____ptr64(param_2);
    local_78 = *puVar4;
    iVar1 = *(int *)(*(longlong *)param_3 + 4);
    pvVar5 = QByteArray::operator_void_const____ptr64(param_3);
    memcpy(&uStack_70,pvVar5,(longlong)iVar1);
    lVar10 = *(longlong *)(param_1 + 8);
    puVar4 = *(undefined8 **)(lVar10 + 0x30);
    if (puVar4 == *(undefined8 **)(lVar10 + 0x38)) {
      FUN_14046a840((longlong *)(lVar10 + 0x28),puVar4,&local_78);
    }
    else {
      *puVar4 = local_78;
      puVar4[1] = uStack_70;
      puVar4[2] = local_68;
      puVar4[3] = uStack_60;
      puVar4[4] = local_58;
      puVar4[5] = uStack_50;
      puVar4[6] = local_48;
      puVar4[7] = uStack_40;
      puVar4[8] = local_38;
      *(longlong *)(lVar10 + 0x30) = *(longlong *)(lVar10 + 0x30) + 0x48;
    }
  }
  return;
}

/* [VA: 0x14046b0a0 | MOBILeditForensic.exe.c:734112] */
longlong * FUN_14046b0a0(longlong param_1,undefined8 *param_2,ushort param_3,undefined4 param_4)

{
  longlong lVar1;
  longlong lVar2;
  undefined4 uVar3;
  longlong lVar4;
  longlong *plVar5;
  
  if (param_1 != 0) {
    lVar1 = *(longlong *)(param_1 + 0x20);
    lVar2 = *(longlong *)(lVar1 + 8);
    lVar4 = lVar2 + 0x80;
    if (*(char *)(lVar2 + 0x78) == '\0') {
      lVar4 = 0;
    }
    plVar5 = FUN_140492900(param_2,param_3,(longlong *)(lVar2 + 0x28),lVar2 + 0x40,param_4,
                           *(undefined8 *)(lVar2 + 0x68),(QByteArray *)(lVar2 + 0x70),
                           *(uint *)(lVar2 + 100),lVar4);
    if ((plVar5 != (longlong *)0x0) && (*(int *)(*(longlong *)(lVar1 + 8) + 0x60) == 0)) {
      uVar3 = FUN_140494bc0((longlong)plVar5);
      *(undefined4 *)(*(longlong *)(lVar1 + 8) + 0x60) = uVar3;
    }
    return plVar5;
  }
  return (longlong *)0x0;
}
