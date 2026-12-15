/*
 * File: 16_password_scheduler_generators_and_gpu.c
 * Subsystem: End-to-End Password Attack Scheduler, PIN/Pattern/Dictionary/Smart Generators & OpenCL GPU Password Cracker Engine
 * Original Units: PasswordScheduler.cpp, PasswordGenerator.cpp, DictionaryGenerator.cpp, CPinGenerator, CGestureGenerator, CSmartPasswordGenerator, GpuPasswordCracker.cpp, qunlocking.cpp
 * VA Ranges: 0x14037f5a0..0x1403883a0, 0x1403c12e0..0x1403c33a0, 0x1403cb380..0x1403d1f20, 0x140408740..0x14040e400
 * Module: F:\mobile_edit\android_unlocking (Complete End-to-End Android Unlocking Pipeline, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x14037f5a0 | MOBILeditForensic.exe.c:557489] */
undefined8 * FUN_14037f5a0(undefined8 *param_1,uint param_2)

{
  longlong *plVar1;
  
  *param_1 = qunlocking::CPasswordScheduler::vftable;
  plVar1 = (longlong *)param_1[1];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
  }
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x14037f5f0 | MOBILeditForensic.exe.c:557507] */
QObject * FUN_14037f5f0(QObject *param_1,uint param_2)

{
  FUN_14037ed50(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x14037f630 | MOBILeditForensic.exe.c:557519] */
void * FUN_14037f630(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x14037f660 | MOBILeditForensic.exe.c:557530] */
undefined8 * FUN_14037f660(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::exception::vftable;
  __std_exception_destroy(param_1 + 1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x14037f6b0 | MOBILeditForensic.exe.c:557543] */
undefined8 * FUN_14037f6b0(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::exception::vftable;
  __std_exception_destroy(param_1 + 1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x14037f700 | MOBILeditForensic.exe.c:557556] */
void FUN_14037f700(longlong *param_1)

{
  int iVar1;
  longlong *local_18;
  char local_10;
  
  if ((longlong *)param_1[0x21] == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
    std::_Xbad_function_call();
  }
  (**(code **)(*(longlong *)param_1[0x21] + 0x10))();
  local_18 = param_1 + 4;
  local_10 = 0;
  iVar1 = _Mtx_lock(local_18);
  if (iVar1 != 0) {
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(5);
  }
  if (*(int *)((longlong)param_1 + 0x6c) == 0x7fffffff) {
    *(undefined4 *)((longlong)param_1 + 0x6c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(6);
  }
  local_10 = '\x01';
  if (*(char *)((longlong)param_1 + 0xc1) == '\0') {
    *(undefined4 *)((longlong)param_1 + 0xc) = 1;
    (**(code **)(*param_1 + 0x28))(param_1,&local_18,0);
    if (local_10 != '\0') {
      _Mtx_unlock(local_18);
    }
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_140380560(3);
}


/* [VA: 0x14037f7c0 | MOBILeditForensic.exe.c:557595] */
ulonglong FUN_14037f7c0(longlong param_1,char param_2,char param_3,undefined8 param_4,
                       undefined8 *param_5)

{
  longlong lVar1;
  int *piVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong lVar5;
  int iVar6;
  ulonglong uVar7;
  undefined8 uVar8;
  int iVar9;
  undefined **local_58;
  longlong local_50;
  undefined ***local_20;
  
  lVar1 = param_1 + 0x20;
  iVar6 = _Mtx_lock(lVar1);
  if (iVar6 != 0) {
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(5);
  }
  if (*(int *)(param_1 + 0x6c) == 0x7fffffff) {
    *(undefined4 *)(param_1 + 0x6c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(6);
  }
  if (param_3 == '\0') {
    if ((*(int *)(param_1 + 8) == 3) || (*(int *)(param_1 + 8) == 4)) goto LAB_14037f89e;
    if (*(int *)(param_1 + 8) != 2) goto LAB_14037f871;
    if (param_2 == '\0') goto LAB_14037f89e;
  }
  else {
    if (*(int *)(param_1 + 8) == 4) {
LAB_14037f89e:
      uVar7 = _Mtx_unlock(lVar1);
      return uVar7 & 0xffffffffffffff00;
    }
    if (param_5[1] != 0) {
      LOCK();
      piVar2 = (int *)(param_5[1] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    uVar8 = param_5[1];
    *(undefined8 *)(param_1 + 0x10) = *param_5;
    plVar4 = *(longlong **)(param_1 + 0x18);
    *(undefined8 *)(param_1 + 0x18) = uVar8;
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar3 = plVar4 + 1;
      lVar5 = *plVar3;
      *(int *)plVar3 = (int)*plVar3 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar6 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
LAB_14037f871:
    if (param_2 == '\0') {
      iVar6 = *(int *)(param_1 + 8);
      iVar9 = 2;
      *(undefined4 *)(param_1 + 8) = 2;
      Concurrency::details::_TaskEventLogger::_LogCancelTask((_TaskEventLogger *)(param_1 + 0x160));
      if (iVar6 != 1) {
        iVar9 = 0;
      }
      goto LAB_14037f8dc;
    }
  }
  *(undefined4 *)(param_1 + 8) = 4;
  iVar9 = 1;
LAB_14037f8dc:
  uVar8 = _Mtx_unlock(lVar1);
  if (iVar9 == 1) {
    uVar8 = FUN_1400e85e0(param_1 + 0x88);
    if (*(longlong *)(param_1 + 0x70) != 0) {
      local_58 = std::_Func_impl_no_alloc<>::vftable;
      local_20 = &local_58;
      local_50 = param_1;
      uVar8 = FUN_1400e8b50((longlong)&local_58,0x10);
      if (local_20 != (undefined ***)0x0) {
        uVar8 = (*(code *)(*local_20)[4])
                          (local_20,CONCAT71((int7)((ulonglong)&local_58 >> 8),local_20 != &local_58
                                            ));
      }
    }
  }
  else if ((iVar9 == 2) && (*(longlong **)(param_1 + 0x1b0) != (longlong *)0x0)) {
    (**(code **)(**(longlong **)(param_1 + 0x1b0) + 0x10))();
    return 1;
  }
  return CONCAT71((int7)((ulonglong)uVar8 >> 8),1);
}


/* [VA: 0x14037f990 | MOBILeditForensic.exe.c:557701] */
undefined8 * FUN_14037f990(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x14037f9b0 | MOBILeditForensic.exe.c:557711] */
undefined8 * FUN_14037f9b0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x14037f9d0 | MOBILeditForensic.exe.c:557721] */
undefined8 * FUN_14037f9d0(longlong param_1)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  
  puVar2 = (undefined8 *)FUN_140e361a4(0x48);
  *puVar2 = std::_Func_impl_no_alloc<>::vftable;
  puVar2[8] = 0;
  puVar1 = *(undefined8 **)(param_1 + 0x40);
  if (puVar1 != (undefined8 *)0x0) {
    uVar3 = (**(code **)*puVar1)(puVar1,puVar2 + 1);
    puVar2[8] = uVar3;
  }
  return puVar2;
}


/* [VA: 0x14037fa40 | MOBILeditForensic.exe.c:557741] */
undefined8 * FUN_14037fa40(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x14037fa60 | MOBILeditForensic.exe.c:557751] */
void FUN_14037fa60(longlong param_1,undefined8 param_2)

{
  code *pcVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_1400eae40(0x20,param_2);
  FUN_14037cbf0(puVar2,(undefined4 *)(param_1 + 8));
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}


/* [VA: 0x14037fa80 | MOBILeditForensic.exe.c:557766] */
void FUN_14037fa80(longlong param_1,undefined8 param_2)

{
  code *pcVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_1400eae40(0x18,param_2);
  FUN_14037cc10(puVar2,(undefined8 *)(param_1 + 8));
  pcVar1 = (code *)swi(3);
  (*pcVar1)();
  return;
}


/* [VA: 0x14037faa0 | MOBILeditForensic.exe.c:557781] */
void FUN_14037faa0(undefined8 *param_1,longlong param_2,undefined8 *param_3)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong *local_58;
  longlong *plStack_50;
  undefined8 local_48;
  longlong *local_40;
  longlong *plStack_38;
  undefined8 local_30;
  
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_40 = (longlong *)*param_3;
  plStack_38 = (longlong *)param_3[1];
  local_30 = param_3[2];
  plVar5 = (longlong *)FUN_140e361a4(0x1c8);
  if (plVar5 == (longlong *)0x0) {
    plVar5 = (longlong *)0x0;
  }
  else {
    *plVar5 = 0;
    plVar5[1] = 0;
    *(undefined4 *)(plVar5 + 1) = 1;
    *(undefined4 *)((longlong)plVar5 + 0xc) = 1;
    *plVar5 = (longlong)std::_Ref_count_obj2<>::vftable;
    if (plStack_38 != (longlong *)0x0) {
      LOCK();
      *(int *)(plStack_38 + 1) = (int)plStack_38[1] + 1;
      UNLOCK();
    }
    local_58 = local_40;
    plStack_50 = plStack_38;
    local_48 = local_30;
    FUN_14037e1f0(plVar5 + 2,param_2,&local_58);
  }
  plVar3 = plStack_38;
  local_58 = plVar5 + 2;
  plStack_50 = plVar5;
  if (plStack_38 != (longlong *)0x0) {
    LOCK();
    plVar5 = plStack_38 + 1;
    lVar4 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*plStack_38)(plStack_38);
      LOCK();
      piVar1 = (int *)((longlong)plVar3 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar3 + 8))(plVar3);
      }
    }
  }
  FUN_14037ef50(param_1,&local_58);
  plVar5 = plStack_50;
  if (plStack_50 != (longlong *)0x0) {
    LOCK();
    plVar3 = plStack_50 + 1;
    lVar4 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*plStack_50)(plStack_50);
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  if (param_2 != 2) {
    plVar5 = (longlong *)*param_1;
    local_58 = (longlong *)0x0;
    plStack_50 = (longlong *)0x0;
    plVar3 = (longlong *)param_1[1];
    if (plVar3 != (longlong *)0x0) {
      LOCK();
      *(int *)((longlong)plVar3 + 0xc) = *(int *)((longlong)plVar3 + 0xc) + 1;
      UNLOCK();
      local_58 = plVar5;
      plStack_50 = plVar3;
    }
    FUN_1400e72f0((longlong)plVar5,(longlong *)&local_58);
  }
  plVar5 = (longlong *)param_3[1];
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar3 = plVar5 + 1;
    lVar4 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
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
  }
  return;
}


/* [VA: 0x14037fc60 | MOBILeditForensic.exe.c:557904] */
void FUN_14037fc60(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x14037fc70 | MOBILeditForensic.exe.c:557916] */
void FUN_14037fc70(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x14037fc80 | MOBILeditForensic.exe.c:557928] */
void FUN_14037fc80(void *param_1,char param_2)

{
  longlong *plVar1;
  undefined7 in_register_00000011;
  
  plVar1 = *(longlong **)((longlong)param_1 + 0x40);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))
              (plVar1,CONCAT71(in_register_00000011,plVar1 != (longlong *)((longlong)param_1 + 8)));
    *(undefined8 *)((longlong)param_1 + 0x40) = 0;
  }
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
  }
  return;
}


/* [VA: 0x14037fce0 | MOBILeditForensic.exe.c:557948] */
void FUN_14037fce0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x14037fcf0 | MOBILeditForensic.exe.c:557960] */
void FUN_14037fcf0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x14037fd00 | MOBILeditForensic.exe.c:557972] */
void FUN_14037fd00(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x14037fd10 | MOBILeditForensic.exe.c:557984] */
void FUN_14037fd10(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x00014037fd1d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x14037fd30 | MOBILeditForensic.exe.c:557998] */
void FUN_14037fd30(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x00014037fd3d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x14037fd50 | MOBILeditForensic.exe.c:558012] */
void FUN_14037fd50(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014037fd5a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)**(undefined8 **)(param_1 + 0x10))(param_1 + 0x10,0);
  return;
}


/* [VA: 0x14037fd60 | MOBILeditForensic.exe.c:558023] */
void FUN_14037fd60(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014037fd6a. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(*(longlong *)(param_1 + 0x10) + 0x18))(param_1 + 0x10,0);
  return;
}


/* [VA: 0x14037fd70 | MOBILeditForensic.exe.c:558034] */
void FUN_14037fd70(longlong param_1)

{
  FUN_14037f700(*(longlong **)(param_1 + 8));
  return;
}


/* [VA: 0x14037fd80 | MOBILeditForensic.exe.c:558043] */
void FUN_14037fd80(longlong param_1)

{
  FUN_14037f700(*(longlong **)(param_1 + 8));
  return;
}


/* [VA: 0x14037fd90 | MOBILeditForensic.exe.c:558052] */
ulonglong FUN_14037fd90(longlong param_1)

{
  ulonglong uVar1;
  
  if (*(longlong **)(param_1 + 0x40) != (longlong *)0x0) {
    uVar1 = (**(code **)(**(longlong **)(param_1 + 0x40) + 0x10))();
    return uVar1 & 0xffffffffffffff00;
  }
                    // WARNING: Subroutine does not return
  std::_Xbad_function_call();
}


/* [VA: 0x14037fdb0 | MOBILeditForensic.exe.c:558067] */
void FUN_14037fdb0(longlong param_1)

{
  FUN_1400ea090(*(longlong *)(param_1 + 8));
  return;
}


/* [VA: 0x14037fdc0 | MOBILeditForensic.exe.c:558076] */
void FUN_14037fdc0(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014037fdca. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(param_1 + 0x18))(*(undefined8 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 8));
  return;
}


/* [VA: 0x14037fdd0 | MOBILeditForensic.exe.c:558087] */
void FUN_14037fdd0(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014037fdd7. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(param_1 + 0x10))(*(undefined8 *)(param_1 + 8));
  return;
}


/* [VA: 0x14037fde0 | MOBILeditForensic.exe.c:558098] */
void FUN_14037fde0(longlong param_1,undefined8 *param_2,char param_3)

{
  undefined8 uVar1;
  
  *(undefined1 *)(param_1 + 0xc1) = 1;
  if (param_3 != '\0') {
    uVar1 = *param_2;
    *param_2 = 0;
    *(undefined1 *)(param_2 + 1) = 0;
    _Cnd_register_at_thread_exit(param_1 + 0x70,uVar1,(undefined4 *)(param_1 + 0xbc));
    return;
  }
  *(undefined4 *)(param_1 + 0xbc) = 1;
  _Cnd_broadcast(param_1 + 0x70);
  return;
}


/* [VA: 0x14037fe20 | MOBILeditForensic.exe.c:558118] */
void FUN_14037fe20(longlong param_1,undefined1 param_2)

{
  int iVar1;
  
  *(undefined1 *)(param_1 + 0x170) = param_2;
  iVar1 = _Mtx_lock(param_1 + 0x20);
  if (iVar1 != 0) {
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(5);
  }
  if (*(int *)(param_1 + 0x6c) != 0x7fffffff) {
    if (*(int *)(param_1 + 8) == 4) {
      _Mtx_unlock(param_1 + 0x20);
      return;
    }
    *(undefined4 *)(param_1 + 8) = 3;
    _Mtx_unlock(param_1 + 0x20);
    FUN_1400e85e0(param_1 + 0x88);
    FUN_1400ea090(param_1);
    return;
  }
  *(undefined4 *)(param_1 + 0x6c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
  std::_Throw_Cpp_error(6);
}


/* [VA: 0x14037feb0 | MOBILeditForensic.exe.c:558147] */
longlong FUN_14037feb0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x14037fec0 | MOBILeditForensic.exe.c:558155] */
longlong FUN_14037fec0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x14037fed0 | MOBILeditForensic.exe.c:558163] */
longlong FUN_14037fed0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x14037fee0 | MOBILeditForensic.exe.c:558171] */
longlong FUN_14037fee0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x14037fef0 | MOBILeditForensic.exe.c:558179] */
longlong FUN_14037fef0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x14037ff00 | MOBILeditForensic.exe.c:558187] */
longlong FUN_14037ff00(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x14037ff10 | MOBILeditForensic.exe.c:558195] */
longlong FUN_14037ff10(longlong *param_1,char param_2)

{
  bool bVar1;
  int iVar2;
  undefined8 *puVar3;
  longlong *local_28;
  char local_20;
  undefined8 local_18 [2];
  
  local_28 = param_1 + 4;
  local_20 = 0;
  iVar2 = _Mtx_lock(local_28);
  if (iVar2 != 0) {
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(5);
  }
  if (*(int *)((longlong)param_1 + 0x6c) == 0x7fffffff) {
    *(undefined4 *)((longlong)param_1 + 0x6c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(6);
  }
  local_20 = '\x01';
  if ((param_2 != '\0') && ((char)param_1[0x17] != '\0')) {
                    // WARNING: Subroutine does not return
    FUN_140380560(2);
  }
  bVar1 = __ExceptionPtrToBool(param_1 + 2);
  if (bVar1) {
    puVar3 = FUN_1400eb6a0(local_18,param_1 + 2);
                    // WARNING: Subroutine does not return
    FUN_1400eb690(puVar3);
  }
  *(undefined1 *)(param_1 + 0x17) = 1;
  if (*(char *)((longlong)param_1 + 0xc2) == '\0') {
    *(undefined1 *)((longlong)param_1 + 0xc2) = 1;
    (**(code **)(*param_1 + 0x20))(param_1,&local_28);
  }
  iVar2 = *(int *)((longlong)param_1 + 0xbc);
  while (iVar2 == 0) {
    _Cnd_wait(param_1 + 0xe,local_28);
    iVar2 = *(int *)((longlong)param_1 + 0xbc);
  }
  bVar1 = __ExceptionPtrToBool(param_1 + 2);
  if (!bVar1) {
    if (local_20 != '\0') {
      _Mtx_unlock(local_28);
    }
    return (longlong)param_1 + 0xc;
  }
  puVar3 = FUN_1400eb6a0(local_18,param_1 + 2);
                    // WARNING: Subroutine does not return
  FUN_1400eb690(puVar3);
}


/* [VA: 0x140380050 | MOBILeditForensic.exe.c:558252] */
longlong FUN_140380050(longlong *param_1,char param_2)

{
  bool bVar1;
  int iVar2;
  undefined8 *puVar3;
  longlong *local_28;
  char local_20;
  undefined8 local_18 [2];
  
  if (param_1[0x22] == 0) {
                    // WARNING: Subroutine does not return
    FUN_1400eb9d0();
  }
  FUN_1400eb750(param_1[0x22]);
  local_28 = param_1 + 4;
  local_20 = 0;
  iVar2 = _Mtx_lock(local_28);
  if (iVar2 != 0) {
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(5);
  }
  if (*(int *)((longlong)param_1 + 0x6c) == 0x7fffffff) {
    *(undefined4 *)((longlong)param_1 + 0x6c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(6);
  }
  local_20 = '\x01';
  if ((param_2 != '\0') && ((char)param_1[0x17] != '\0')) {
                    // WARNING: Subroutine does not return
    FUN_140380560(2);
  }
  bVar1 = __ExceptionPtrToBool(param_1 + 2);
  if (bVar1) {
    puVar3 = FUN_1400eb6a0(local_18,param_1 + 2);
                    // WARNING: Subroutine does not return
    FUN_1400eb690(puVar3);
  }
  *(undefined1 *)(param_1 + 0x17) = 1;
  if (*(char *)((longlong)param_1 + 0xc2) == '\0') {
    *(undefined1 *)((longlong)param_1 + 0xc2) = 1;
    (**(code **)(*param_1 + 0x20))(param_1,&local_28);
  }
  iVar2 = *(int *)((longlong)param_1 + 0xbc);
  while (iVar2 == 0) {
    _Cnd_wait(param_1 + 0xe,local_28);
    iVar2 = *(int *)((longlong)param_1 + 0xbc);
  }
  bVar1 = __ExceptionPtrToBool(param_1 + 2);
  if (!bVar1) {
    if (local_20 != '\0') {
      _Mtx_unlock(local_28);
    }
    return (longlong)param_1 + 0xc;
  }
  puVar3 = FUN_1400eb6a0(local_18,param_1 + 2);
                    // WARNING: Subroutine does not return
  FUN_1400eb690(puVar3);
}


/* [VA: 0x1403801b0 | MOBILeditForensic.exe.c:558314] */
undefined1 FUN_1403801b0(void)

{
  return 0;
}


/* [VA: 0x1403801c0 | MOBILeditForensic.exe.c:558322] */
bool FUN_1403801c0(longlong param_1)

{
  return *(char *)(param_1 + 0xc2) == '\0';
}


/* [VA: 0x1403801d0 | MOBILeditForensic.exe.c:558330] */
undefined8 * FUN_1403801d0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403801f0 | MOBILeditForensic.exe.c:558340] */
undefined8 * FUN_1403801f0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140380210 | MOBILeditForensic.exe.c:558350] */
undefined8 FUN_140380210(void)

{
  return 0;
}


/* [VA: 0x140380220 | MOBILeditForensic.exe.c:558358] */
undefined8 * FUN_140380220(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140380240 | MOBILeditForensic.exe.c:558368] */
undefined8 * FUN_140380240(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  *(undefined4 *)(param_2 + 1) = *(undefined4 *)(param_1 + 8);
  param_2[2] = *(undefined8 *)(param_1 + 0x10);
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* [VA: 0x140380270 | MOBILeditForensic.exe.c:558380] */
undefined8 * FUN_140380270(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = *(undefined8 *)(param_1 + 0x10);
  return param_2;
}


/* [VA: 0x140380290 | MOBILeditForensic.exe.c:558391] */
longlong FUN_140380290(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  longlong local_70 [7];
  longlong *local_38;
  
  local_38 = (longlong *)0x0;
  puVar2 = (undefined8 *)param_2[7];
  if (puVar2 != (undefined8 *)0x0) {
    local_38 = (longlong *)(**(code **)*puVar2)(puVar2,local_70);
  }
  *(undefined8 *)(param_1 + 0x38) = 0;
  puVar2 = (undefined8 *)FUN_140e361a4(0x48);
  *puVar2 = std::_Func_impl_no_alloc<>::vftable;
  puVar2[8] = 0;
  if (local_38 != (longlong *)0x0) {
    uVar3 = (**(code **)*local_38)(local_38,puVar2 + 1);
    puVar2[8] = uVar3;
  }
  *(undefined8 **)(param_1 + 0x38) = puVar2;
  if (local_38 != (longlong *)0x0) {
    (**(code **)(*local_38 + 0x20))
              (local_38,CONCAT71((int7)((ulonglong)local_70 >> 8),local_38 != local_70));
  }
  plVar1 = (longlong *)param_2[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_2);
    param_2[7] = 0;
  }
  return param_1;
}


/* [VA: 0x140380360 | MOBILeditForensic.exe.c:558428] */
void FUN_140380360(void)

{
  return;
}


/* [VA: 0x140380370 | MOBILeditForensic.exe.c:558436] */
void FUN_140380370(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  int iVar2;
  
  if ((*param_2 != 0) && ((char)param_2[1] != '\0')) {
    _Mtx_unlock();
    *(undefined1 *)(param_2 + 1) = 0;
    FUN_14037f700(param_1);
    lVar1 = *param_2;
    if (lVar1 != 0) {
      if ((char)param_2[1] != '\0') {
                    // WARNING: Subroutine does not return
        FUN_14012f610(0x24);
      }
      iVar2 = _Mtx_lock(lVar1);
      if (iVar2 == 0) {
        if (*(int *)(lVar1 + 0x4c) != 0x7fffffff) {
          *(undefined1 *)(param_2 + 1) = 1;
          return;
        }
        *(undefined4 *)(lVar1 + 0x4c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
        std::_Throw_Cpp_error(6);
      }
                    // WARNING: Subroutine does not return
      std::_Throw_Cpp_error(5);
    }
  }
                    // WARNING: Subroutine does not return
  FUN_14012f610(1);
}


/* [VA: 0x140380410 | MOBILeditForensic.exe.c:558472] */
void FUN_140380410(longlong *param_1,void *param_2,undefined1 param_3)

{
  int iVar1;
  undefined8 local_38;
  undefined8 uStack_30;
  longlong *local_28;
  char local_20;
  
  local_28 = param_1 + 4;
  local_20 = 0;
  iVar1 = _Mtx_lock(local_28);
  if (iVar1 != 0) {
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(5);
  }
  if (*(int *)((longlong)param_1 + 0x6c) != 0x7fffffff) {
    local_20 = '\x01';
    local_38 = 0;
    uStack_30 = 0;
    __ExceptionPtrCopy(&local_38,param_2);
    if (*(char *)((longlong)param_1 + 0xc1) == '\0') {
      __ExceptionPtrAssign(param_1 + 2,&local_38);
      (**(code **)(*param_1 + 0x28))(param_1,&local_28,param_3);
      __ExceptionPtrDestroy(&local_38);
      if (local_20 != '\0') {
        _Mtx_unlock(local_28);
      }
      __ExceptionPtrDestroy(param_2);
      return;
    }
                    // WARNING: Subroutine does not return
    FUN_140380560(3);
  }
  *(undefined4 *)((longlong)param_1 + 0x6c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
  std::_Throw_Cpp_error(6);
}


/* [VA: 0x140380500 | MOBILeditForensic.exe.c:558513] */
TypeDescriptor * FUN_140380500(void)

{
  return &`public:___cdecl_std::_Task_async_state<void>::_Task_async_state<void><>(std::_Fake_no_copy_callable_adapter<>&&___ptr64)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x140380510 | MOBILeditForensic.exe.c:558522] */
TypeDescriptor * FUN_140380510(void)

{
  return &`public:___cdecl_std::_Task_async_state<void>::_Task_async_state<void><>(std::_Fake_no_copy_callable_adapter<>&&___ptr64)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x140380520 | MOBILeditForensic.exe.c:558531] */
TypeDescriptor * FUN_140380520(void)

{
  return &`class_std::function<>___cdecl_Concurrency::details::_MakeVoidToUnitFunc(std::function<>_const&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x140380530 | MOBILeditForensic.exe.c:558540] */
TypeDescriptor * FUN_140380530(void)

{
  return &`public:_virtual_bool___cdecl_Concurrency::details::_Task_impl<>::_CancelAndRunContinuations(bool,bool,bool,std::shared_ptr<>_const&___ptr64)___ptr64'
          ::__l34::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x140380540 | MOBILeditForensic.exe.c:558549] */
TypeDescriptor * FUN_140380540(void)

{
  return &std::_Fake_no_copy_callable_adapter<>::RTTI_Type_Descriptor;
}


/* [VA: 0x140380550 | MOBILeditForensic.exe.c:558557] */
TypeDescriptor * FUN_140380550(void)

{
  return &std::_Fake_no_copy_callable_adapter<>::RTTI_Type_Descriptor;
}


/* [VA: 0x140380560 | MOBILeditForensic.exe.c:558565] */
void FUN_140380560(undefined4 param_1)

{
  undefined8 local_38 [7];
  
  FUN_14037e600(local_38,param_1);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a2420);
}


/* [VA: 0x140380590 | MOBILeditForensic.exe.c:558577] */
bool FUN_140380590(longlong param_1)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = _Mtx_lock(param_1 + 0x20);
  if (iVar1 != 0) {
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(5);
  }
  if (*(int *)(param_1 + 0x6c) != 0x7fffffff) {
    bVar2 = *(int *)(param_1 + 8) != 2;
    if (bVar2) {
      *(undefined4 *)(param_1 + 8) = 1;
    }
    _Mtx_unlock(param_1 + 0x20);
    return bVar2;
  }
  *(undefined4 *)(param_1 + 0x6c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
  std::_Throw_Cpp_error(6);
}


/* [VA: 0x140380600 | MOBILeditForensic.exe.c:558603] */
void FUN_140380600(longlong *param_1)

{
  int iVar1;
  longlong *local_18;
  char local_10;
  
  local_18 = param_1 + 4;
  local_10 = 0;
  iVar1 = _Mtx_lock(local_18);
  if (iVar1 != 0) {
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(5);
  }
  if (*(int *)((longlong)param_1 + 0x6c) == 0x7fffffff) {
    *(undefined4 *)((longlong)param_1 + 0x6c) = 0x7ffffffe;
                    // WARNING: Subroutine does not return
    std::_Throw_Cpp_error(6);
  }
  local_10 = '\x01';
  if (*(char *)((longlong)param_1 + 0xc2) == '\0') {
    *(undefined1 *)((longlong)param_1 + 0xc2) = 1;
    (**(code **)(*param_1 + 0x20))(param_1,&local_18);
  }
  iVar1 = *(int *)((longlong)param_1 + 0xbc);
  while (iVar1 == 0) {
    _Cnd_wait(param_1 + 0xe,local_18);
    iVar1 = *(int *)((longlong)param_1 + 0xbc);
  }
  if (local_10 != '\0') {
    _Mtx_unlock(local_18);
  }
  return;
}


/* [VA: 0x1403806b0 | MOBILeditForensic.exe.c:558640] */
void FUN_1403806b0(longlong param_1)

{
  if (*(longlong *)(param_1 + 0x110) != 0) {
    FUN_1400eb750(*(longlong *)(param_1 + 0x110));
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eb9d0();
}


/* [VA: 0x1403806d0 | MOBILeditForensic.exe.c:558653] */
void FUN_1403806d0(longlong *param_1,undefined8 *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  puVar1 = (uint *)*param_1;
  uVar3 = puVar1[2] & 0x7fffffff;
  uVar5 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar3 < uVar5)) {
    if (uVar3 < uVar5) {
      uVar4 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_140385a00(param_1,uVar4,-(uint)(uVar3 < uVar5) & 8);
  }
  lVar2 = *param_1;
  *(undefined8 *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2) =
       *param_2;
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140380750 | MOBILeditForensic.exe.c:558683] */
void FUN_140380750(longlong *param_1,QString *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  QString *this;
  uint uVar5;
  
  puVar1 = (uint *)*param_1;
  uVar5 = puVar1[2] & 0x7fffffff;
  uVar3 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar5 < uVar3)) {
    if (uVar5 < uVar3) {
      uVar4 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1401ad100(param_1,uVar4,-(uint)(uVar5 < uVar3) & 8);
  }
  lVar2 = *param_1;
  this = (QString *)((longlong)*(int *)(lVar2 + 4) * 0x10 + *(longlong *)(lVar2 + 0x10) + lVar2);
  QString::QString(this,param_2);
  this[8] = param_2[8];
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140380800 | MOBILeditForensic.exe.c:558715] */
longlong FUN_140380800(longlong param_1)

{
  return *(longlong *)(param_1 + 0x10) + param_1;
}


/* [VA: 0x140380810 | MOBILeditForensic.exe.c:558723] */
QArrayData * FUN_140380810(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (1 < *(uint *)*param_1) {
    uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar2 == 0) {
      pQVar1 = QArrayData::allocate(8,8,0,2);
      *param_1 = (longlong)pQVar1;
      return pQVar1 + *(longlong *)(pQVar1 + 0x10);
    }
    FUN_140385a00(param_1,uVar2,0);
  }
  return (QArrayData *)(*(longlong *)(*param_1 + 0x10) + *param_1);
}


/* [VA: 0x140380880 | MOBILeditForensic.exe.c:558743] */
QArrayData * FUN_140380880(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (1 < *(uint *)*param_1) {
    uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar2 == 0) {
      pQVar1 = QArrayData::allocate(0x10,8,0,2);
      *param_1 = (longlong)pQVar1;
      return pQVar1 + *(longlong *)(pQVar1 + 0x10);
    }
    FUN_140385cb0(param_1,uVar2,0);
  }
  return (QArrayData *)(*(longlong *)(*param_1 + 0x10) + *param_1);
}


/* [VA: 0x1403808f0 | MOBILeditForensic.exe.c:558763] */
void FUN_1403808f0(longlong param_1)

{
  int *piVar1;
  Data *pDVar2;
  int iVar3;
  QString *this;
  QString *pQVar4;
  QMutex *local_res10;
  Data *local_res18 [2];
  int local_38 [2];
  QString local_30 [8];
  
LAB_140380910:
  iVar3 = (**(code **)(**(longlong **)(param_1 + 0x100) + 0x28))();
  FUN_1403838a0(param_1,(QListData *)local_res18,iVar3);
  (**(code **)(**(longlong **)(param_1 + 0x100) + 0x18))
            (*(longlong **)(param_1 + 0x100),local_38,local_res18,*(undefined8 *)(param_1 + 0xa8));
  if (local_38[0] == 0) {
    local_res10 = (QMutex *)(param_1 + 0x38);
    if (local_res10 != (QMutex *)0x0) {
      QMutex::lock(local_res10);
      local_res10 = (QMutex *)((ulonglong)local_res10 | 1);
    }
    QString::operator=((QString *)(param_1 + 0x20),local_30);
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *(undefined4 *)(param_1 + 0x30) = 2;
    QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
    QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x48));
    QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res10);
  }
  else {
    if (local_38[0] == 1) {
      QString::~QString(local_30);
      pDVar2 = local_res18[0];
      if (*(int *)local_res18[0] != 0) goto code_r0x00014038098d;
      goto LAB_14038099e;
    }
    if ((local_38[0] == 2) || (local_38[0] == 3)) {
      *(int *)(param_1 + 0x2c) = local_38[0];
    }
  }
  QString::~QString(local_30);
  if (*(int *)local_res18[0] != 0) {
    if (*(int *)local_res18[0] == -1) goto LAB_140380aa5;
    LOCK();
    iVar3 = *(int *)local_res18[0];
    *(int *)local_res18[0] = *(int *)local_res18[0] + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_140380aa5;
  }
  iVar3 = *(int *)(local_res18[0] + 8);
  pQVar4 = (QString *)(local_res18[0] + ((longlong)*(int *)(local_res18[0] + 0xc) + 2) * 8);
  while (pQVar4 != (QString *)(local_res18[0] + ((longlong)iVar3 + 2) * 8)) {
    pQVar4 = pQVar4 + -8;
    QString::~QString(pQVar4);
  }
  QListData::dispose(local_res18[0]);
LAB_140380aa5:
  local_res10 = (QMutex *)(param_1 + 0x38);
  if (local_res10 != (QMutex *)0x0) {
    QMutex::lock(local_res10);
    local_res10 = (QMutex *)((ulonglong)local_res10 | 1);
  }
  piVar1 = (int *)(param_1 + 0x84);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    *(undefined4 *)(param_1 + 0x30) = 2;
  }
  QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res10);
  return;
code_r0x00014038098d:
  if (*(int *)local_res18[0] != -1) {
    LOCK();
    iVar3 = *(int *)local_res18[0];
    *(int *)local_res18[0] = *(int *)local_res18[0] + -1;
    UNLOCK();
    if (iVar3 == 1) {
LAB_14038099e:
      pQVar4 = (QString *)(local_res18[0] + ((longlong)*(int *)(local_res18[0] + 8) + 2) * 8);
      this = (QString *)(local_res18[0] + ((longlong)*(int *)(local_res18[0] + 0xc) + 2) * 8);
      while (this != pQVar4) {
        this = this + -8;
        QString::~QString(this);
      }
      QListData::dispose(pDVar2);
    }
  }
  goto LAB_140380910;
}


/* [VA: 0x140380b00 | MOBILeditForensic.exe.c:558857] */
void FUN_140380b00(longlong param_1,int param_2)

{
  int *piVar1;
  QObject *pQVar2;
  undefined8 *puVar3;
  Data *pDVar4;
  int iVar5;
  bool bVar6;
  int iVar7;
  longlong lVar8;
  undefined8 *puVar9;
  QArrayData **ppQVar10;
  QString *pQVar11;
  undefined2 *puVar12;
  QString *pQVar13;
  undefined8 *puVar14;
  uint uVar15;
  uint uVar16;
  longlong local_res8;
  int local_res10;
  QMutex *local_res18;
  Data *local_res20;
  undefined4 in_stack_ffffffffffffff78;
  undefined4 uVar17;
  undefined2 uVar18;
  QString local_78 [8];
  QString *local_70;
  QString local_68 [16];
  undefined8 local_58;
  undefined8 uStack_50;
  QUuid local_48 [24];
  
  local_res8 = param_1;
  local_res10 = param_2;
LAB_140380b20:
  iVar7 = (**(code **)(**(longlong **)(param_1 + 0x100) + 0x48))
                    (*(longlong **)(param_1 + 0x100),param_2);
  FUN_1403838a0(param_1,(QListData *)&local_res20,iVar7);
  bVar6 = QListData::isEmpty((QListData *)&local_res20);
  if (!bVar6) {
    (**(code **)(**(longlong **)(param_1 + 0x100) + 0x40))
              (*(longlong **)(param_1 + 0x100),&local_70,param_2,&local_res20);
    if ((int)local_70 != 0) {
      if ((int)local_70 != 1) {
        if (((int)local_70 == 2) || ((int)local_70 == 3)) {
          *(int *)(param_1 + 0x2c) = (int)local_70;
        }
        goto LAB_140380d43;
      }
      QString::~QString(local_68);
      pDVar4 = local_res20;
      if (*(int *)local_res20 != 0) goto code_r0x000140380c89;
      goto LAB_140380c9c;
    }
    local_res18 = (QMutex *)(param_1 + 0x38);
    if (local_res18 != (QMutex *)0x0) {
      QMutex::lock(local_res18);
      local_res18 = (QMutex *)((ulonglong)local_res18 | 1);
    }
    QString::operator=((QString *)(param_1 + 0x20),local_68);
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *(undefined4 *)(param_1 + 0x30) = 2;
    QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
    QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x48));
    QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
LAB_140380d43:
    QString::~QString(local_68);
    uVar18 = (undefined2)((uint)in_stack_ffffffffffffff78 >> 0x10);
    if (*(int *)local_res20 != 0) {
      if (*(int *)local_res20 == -1) goto LAB_140380dbc;
      LOCK();
      iVar7 = *(int *)local_res20;
      *(int *)local_res20 = *(int *)local_res20 + -1;
      UNLOCK();
      if (iVar7 != 1) goto LAB_140380dbc;
    }
    iVar7 = *(int *)(local_res20 + 8);
    pQVar11 = (QString *)(local_res20 + ((longlong)*(int *)(local_res20 + 0xc) + 2) * 8);
    while (pQVar11 != (QString *)(local_res20 + ((longlong)iVar7 + 2) * 8)) {
      pQVar11 = pQVar11 + -8;
      QString::~QString(pQVar11);
      uVar18 = (undefined2)((uint)in_stack_ffffffffffffff78 >> 0x10);
    }
    QListData::dispose(local_res20);
    goto LAB_140380dbc;
  }
  lVar8 = FUN_1400e1f80();
  uVar17 = 0;
  puVar9 = FUN_140565240(lVar8,&local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PasswordScheduler.cpp"
                         ,0x268);
  QTextStream::operator<<((QTextStream *)*puVar9,"No passwords available");
  if (local_res18 != (QMutex *)0x0) {
    (*(code *)**(undefined8 **)local_res18)();
  }
  uVar18 = (undefined2)((uint)uVar17 >> 0x10);
  if (*(int *)local_res20 != 0) {
    if (*(int *)local_res20 == -1) goto LAB_140380dbc;
    LOCK();
    iVar7 = *(int *)local_res20;
    *(int *)local_res20 = *(int *)local_res20 + -1;
    UNLOCK();
    if (iVar7 != 1) goto LAB_140380dbc;
  }
  iVar7 = *(int *)(local_res20 + 8);
  pQVar11 = (QString *)(local_res20 + ((longlong)*(int *)(local_res20 + 0xc) + 2) * 8);
  while (pQVar11 != (QString *)(local_res20 + ((longlong)iVar7 + 2) * 8)) {
    pQVar11 = pQVar11 + -8;
    QString::~QString(pQVar11);
    uVar18 = (undefined2)((uint)uVar17 >> 0x10);
  }
  QListData::dispose(local_res20);
LAB_140380dbc:
  uVar15 = 0;
  if (*(int *)(param_1 + 0x2c) == 3) {
    ppQVar10 = FUN_1403cdb80();
    iVar7 = -1;
    if (0 < *(int *)(*ppQVar10 + 4)) {
      puVar9 = *(undefined8 **)(param_1 + 0x90);
      do {
        puVar14 = puVar9;
        if (*(uint *)(puVar9 + 4) != 0) {
          uVar16 = uVar15 ^ *(uint *)((longlong)puVar9 + 0x24);
          puVar14 = (undefined8 *)
                    (puVar9[1] + ((ulonglong)uVar16 % (ulonglong)*(uint *)(puVar9 + 4)) * 8);
          for (puVar3 = (undefined8 *)*puVar14;
              (puVar3 != puVar9 &&
              ((uVar16 != *(uint *)(puVar3 + 1) || (uVar15 != *(uint *)((longlong)puVar3 + 0xc)))));
              puVar3 = (undefined8 *)*puVar3) {
            puVar14 = puVar3;
          }
          puVar14 = (undefined8 *)*puVar14;
        }
        iVar5 = iVar7 + 1;
        if (puVar14 == puVar9) {
          iVar5 = iVar7;
        }
        iVar7 = iVar5;
        if (iVar7 == param_2) {
          lVar8 = *(longlong *)(param_1 + 0x98);
          puVar9 = (undefined8 *)QUuid::QUuid(local_48);
          local_58 = *puVar9;
          uStack_50 = puVar9[1];
          pQVar11 = (QString *)QObject::tr((char *)local_78,"Failed to test on GPU: %1",0);
          puVar12 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
          pQVar11 = (QString *)
                    QString::arg(pQVar11,&local_res18,
                                 *ppQVar10 +
                                 *(longlong *)(*ppQVar10 + 0x10) +
                                 ((longlong)(int)uVar15 * 5 + 3) * 8,0,CONCAT22(uVar18,*puVar12));
          pQVar2 = *(QObject **)(lVar8 + 0x30);
          local_70 = pQVar11;
          pQVar13 = (QString *)QString::QString((QString *)&local_res20,pQVar11);
          FUN_1405903e0(pQVar2,pQVar13,2,&local_58);
          QString::~QString(pQVar11);
          QString::~QString(local_78);
          break;
        }
        uVar15 = uVar15 + 1;
      } while ((int)uVar15 < *(int *)(*ppQVar10 + 4));
    }
  }
  local_res18 = (QMutex *)(param_1 + 0x38);
  if (local_res18 != (QMutex *)0x0) {
    QMutex::lock(local_res18);
    local_res18 = (QMutex *)((ulonglong)local_res18 | 1);
  }
  piVar1 = (int *)(param_1 + 0x84);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    *(undefined4 *)(param_1 + 0x30) = 2;
  }
  QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
  return;
code_r0x000140380c89:
  if (*(int *)local_res20 != -1) {
    LOCK();
    iVar7 = *(int *)local_res20;
    *(int *)local_res20 = *(int *)local_res20 + -1;
    UNLOCK();
    if (iVar7 == 1) {
LAB_140380c9c:
      pQVar11 = (QString *)(local_res20 + ((longlong)*(int *)(local_res20 + 8) + 2) * 8);
      pQVar13 = (QString *)(local_res20 + ((longlong)*(int *)(local_res20 + 0xc) + 2) * 8);
      while (pQVar13 != pQVar11) {
        pQVar13 = pQVar13 + -8;
        QString::~QString(pQVar13);
      }
      QListData::dispose(pDVar4);
    }
  }
  goto LAB_140380b20;
}


/* [VA: 0x140380fa0 | MOBILeditForensic.exe.c:559055] */
ulonglong FUN_140380fa0(longlong param_1,longlong *param_2,void **param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  QString *pQVar4;
  longlong *plVar5;
  longlong lVar6;
  ulonglong uVar7;
  longlong local_18;
  longlong lStack_10;
  
  pQVar4 = *(QString **)(param_1 + 8);
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *param_2;
  lStack_10 = param_2[1];
  uVar7 = FUN_140381040(pQVar4,&local_18,param_3);
  plVar5 = (longlong *)param_2[1];
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar5 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
      uVar7 = uVar7 & 0xff;
    }
  }
  return uVar7;
}


/* [VA: 0x140381040 | MOBILeditForensic.exe.c:559103] */
ulonglong FUN_140381040(QString *param_1,longlong *param_2,void **param_3)

{
  longlong *plVar1;
  undefined2 uVar2;
  QHashData *pQVar3;
  longlong *plVar4;
  bool bVar5;
  Node *pNVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  undefined8 *puVar10;
  longlong lVar11;
  Node *pNVar12;
  char cVar13;
  int iVar14;
  int iVar15;
  char *pcVar16;
  QString *pQVar17;
  undefined2 *puVar18;
  void *pvVar19;
  char *pcVar20;
  longlong lVar21;
  longlong *plVar22;
  undefined8 uVar23;
  undefined8 *puVar24;
  ulonglong uVar25;
  QObject *pQVar26;
  QObject *pQVar27;
  longlong *plVar28;
  QArrayData **ppQVar29;
  QBasicMutex *pQVar30;
  QArrayData *pQVar31;
  QArrayData *pQVar32;
  QString *pQVar33;
  QThread *pQVar34;
  QObject *pQVar35;
  Node *pNVar36;
  QTypedArrayData<> *pQVar37;
  QChar *pQVar38;
  longlong *plVar39;
  undefined8 *puVar40;
  QVariant *pQVar41;
  int *piVar42;
  uint uVar43;
  uint uVar44;
  QUuid *pQVar45;
  uint uVar46;
  QArrayData *pQVar47;
  undefined8 local_res20;
  undefined8 in_stack_fffffffffffffd68;
  undefined4 uVar48;
  undefined8 in_stack_fffffffffffffd78;
  undefined4 uVar49;
  QArrayData *local_260;
  QObject *local_258;
  QObject *local_250;
  QChar *pQStack_248;
  QArrayData *local_240;
  QArrayData *local_238;
  undefined8 uStack_230;
  longlong *local_228;
  QObject *local_220;
  QChar *pQStack_218;
  QArrayData *local_210;
  Node *local_208;
  longlong local_200;
  QTypedArrayData<> *local_1f8;
  QArrayData **local_1f0;
  undefined8 local_1e8;
  longlong *plStack_1e0;
  QObject *local_1d8;
  QMutex *local_1d0;
  QTypedArrayData<> *local_1c8 [2];
  longlong *local_1b8;
  QChar *pQStack_1b0;
  QMutexLocker local_1a8 [8];
  longlong *local_1a0;
  QChar *local_198 [2];
  longlong *local_188;
  QChar *pQStack_180;
  longlong local_178;
  QChar *pQStack_170;
  QObject **local_168;
  QUuid *local_160;
  undefined8 local_158;
  longlong local_148;
  QChar *pQStack_140;
  QObject *local_138;
  QObject *local_130;
  QChar *pQStack_128;
  longlong local_118;
  longlong lStack_110;
  QChar *local_108;
  undefined8 uStack_100;
  longlong local_f8;
  longlong lStack_f0;
  QChar *local_e8;
  undefined8 uStack_e0;
  QUuid local_d8 [16];
  QUuid local_c8 [8];
  QObject *local_c0;
  QChar *pQStack_b8;
  longlong *local_b0;
  longlong *local_a8;
  QUuid local_a0 [16];
  undefined4 local_90 [4];
  longlong local_80 [9];
  
  uVar49 = (undefined4)((ulonglong)in_stack_fffffffffffffd78 >> 0x20);
  uVar48 = (undefined4)((ulonglong)in_stack_fffffffffffffd68 >> 0x20);
  pQVar35 = (QObject *)0x0;
  local_228 = param_2;
  pcVar16 = FUN_1405bafe0();
  pQVar17 = (QString *)QString::QString((QString *)&local_240,"thread (%1)");
  puVar18 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
  uVar2 = *puVar18;
  pvVar19 = QThread::currentThreadId();
  pQVar17 = (QString *)QString::arg(pQVar17,&local_1f0,pvVar19,0,CONCAT44(uVar48,0x10),uVar2);
  pcVar20 = (char *)QString::toStdString(pQVar17);
  local_108 = (QChar *)0xb;
  uStack_100 = 0xf;
  local_118 = 0x6f66206574757242;
  lStack_110 = 0x656372;
  lStack_f0 = 0;
  local_e8 = (QChar *)0x0;
  uStack_e0 = 0xf;
  local_f8 = 0;
  FUN_1405bb060(pcVar16,local_80,(char *)&local_f8,(char *)&local_118,pcVar20,0);
  FUN_1400f48a0(&local_f8);
  FUN_1400f48a0(&local_118);
  FUN_1400f48a0((longlong *)&local_138);
  QString::~QString((QString *)&local_1f0);
  QString::~QString((QString *)&local_240);
  lVar21 = FUN_140128a30();
  plVar22 = FUN_14053c880(lVar21,&local_1b8);
  uVar23 = FUN_140541250(plVar22,0x1e);
  if (pQStack_1b0 != (QChar *)0x0) {
    FUN_1400ec010((longlong *)pQStack_1b0);
  }
  if ((char)uVar23 == '\0') {
    lVar21 = FUN_1400e1f80();
    puVar24 = FUN_140565240(lVar21,&local_1f8,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PasswordScheduler.cpp"
                            ,0x1b1);
    QTextStream::operator<<((QTextStream *)*puVar24,"Invalid license");
LAB_140381268:
    if (local_1f8 != (QTypedArrayData<> *)0x0) {
      (*(code *)**(undefined8 **)local_1f8)(local_1f8,1);
    }
    FUN_1405b9e60(local_80);
    uVar25 = FUN_140103bf0((longlong)param_2);
    return uVar25 & 0xffffffffffffff00;
  }
  if (*param_2 == 0) {
    lVar21 = FUN_1400e1f80();
    puVar24 = FUN_140565240(lVar21,&local_1f8,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PasswordScheduler.cpp"
                            ,0x1b5);
    QTextStream::operator<<((QTextStream *)*puVar24,"Servant is required");
    goto LAB_140381268;
  }
  *(void ***)(param_1 + 0xa8) = param_3;
  if (param_2[1] != 0) {
    LOCK();
    piVar42 = (int *)(param_2[1] + 8);
    *piVar42 = *piVar42 + 1;
    UNLOCK();
  }
  lVar21 = param_2[1];
  *(longlong *)(param_1 + 0x98) = *param_2;
  plVar22 = *(longlong **)(param_1 + 0xa0);
  *(longlong *)(param_1 + 0xa0) = lVar21;
  if (plVar22 != (longlong *)0x0) {
    FUN_1400ec010(plVar22);
  }
  *(undefined4 *)(param_1 + 0x30) = 1;
  *(undefined8 *)(param_1 + 0xe0) = 0;
  local_250 = (QObject *)CONCAT44(local_250._4_4_,*(undefined4 *)(param_1 + 0x108));
  QString::QString((QString *)&pQStack_248,param_1 + 0x110);
  if (*(longlong *)(param_1 + 0xf0) != 0) {
    LOCK();
    piVar42 = (int *)(*(longlong *)(param_1 + 0xf0) + 8);
    *piVar42 = *piVar42 + 1;
    UNLOCK();
  }
  local_220 = *(QObject **)(param_1 + 0xe8);
  pQStack_218 = *(QChar **)(param_1 + 0xf0);
  FUN_14039cd20((QString *)&local_200,(longlong *)&local_220,(int *)&local_250,0);
  local_res20 = FUN_140382cd0;
  local_1f0 = (QArrayData **)FUN_1405667f0;
  local_258 = (QObject *)FUN_140e361a4(0x18);
  pQVar27 = pQVar35;
  if (local_258 != (QObject *)0x0) {
    *(undefined4 *)local_258 = 1;
    *(undefined1 **)(local_258 + 8) = &LAB_140384950;
    *(code **)(local_258 + 0x10) = local_res20;
    pQVar27 = local_258;
  }
  pQVar17 = param_1;
  QObject::connectImpl
            ((QObject *)&local_260,param_3,(QObject *)&local_1f0,(void **)param_1,
             (QSlotObjectBase *)&local_res20,(ConnectionType)pQVar27,(int *)CONCAT44(uVar49,1),
             (QMetaObject *)0x0);
  QMetaObject::Connection::operator_void____ptr64_QMetaObject__Connection______ptr64
            ((Connection *)&local_260);
  QMetaObject::Connection::~Connection((Connection *)&local_260);
  lVar21 = *param_2;
  pQVar26 = (QObject *)FUN_140e361a4(0xa8);
  pQVar27 = pQVar35;
  local_258 = pQVar26;
  if (pQVar26 != (QObject *)0x0) {
    local_210 = (QArrayData *)CONCAT44(local_210._4_4_,2);
    pQVar17 = (QString *)QObject::tr((char *)&local_240,"Preparing password breaking for %1...",0);
    puVar18 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
    pQVar17 = (QString *)QString::arg(pQVar17,&local_1f0,&local_200,0,*puVar18);
    puVar24 = (undefined8 *)QUuid::QUuid((QUuid *)&local_1e8);
    pQVar27 = FUN_1401508b0(pQVar26,puVar24,(QObject)0x1,pQVar17,(QObject)0x0,(QObject)0x0,
                            (undefined4 *)&local_210,(QObject)0x1);
  }
  plVar28 = FUN_14014ff10(&local_1b8,pQVar27);
  plVar22 = (longlong *)CONCAT71((int7)((ulonglong)pQVar17 >> 8),1);
  FUN_1405936c0(lVar21,(undefined4 *)local_d8,plVar28,'\x01');
  if (pQVar26 != (QObject *)0x0) {
    QString::~QString((QString *)&local_1f0);
    QString::~QString((QString *)&local_240);
  }
  ppQVar29 = FUN_1403cdb80();
  local_1f0 = ppQVar29;
  pQVar30 = (QBasicMutex *)FUN_1403ced70();
  QMutexLocker::QMutexLocker(local_1a8,pQVar30);
  pQVar17 = param_1 + 0x90;
  if (0 < *(int *)(*ppQVar29 + 4)) {
    do {
      puVar24 = *(undefined8 **)pQVar17;
      uVar43 = (uint)pQVar35;
      if (*(uint *)(puVar24 + 4) != 0) {
        uVar46 = uVar43 ^ *(uint *)((longlong)puVar24 + 0x24);
        plVar22 = (longlong *)(ulonglong)uVar46;
        puVar40 = (undefined8 *)
                  (puVar24[1] + ((ulonglong)plVar22 % (ulonglong)*(uint *)(puVar24 + 4)) * 8);
        for (puVar10 = (undefined8 *)*puVar40;
            (puVar10 != puVar24 &&
            ((uVar46 != *(uint *)(puVar10 + 1) || (uVar43 != *(uint *)((longlong)puVar10 + 0xc)))));
            puVar10 = (undefined8 *)*puVar10) {
          puVar40 = puVar10;
        }
        if ((undefined8 *)*puVar40 != puVar24) {
          lVar21 = FUN_14037efd0((longlong *)ppQVar29,uVar43);
          if (*(char *)(lVar21 + 0x20) == '\0') {
            lVar21 = FUN_14037efd0((longlong *)ppQVar29,uVar43);
            *(undefined1 *)(lVar21 + 0x20) = 1;
          }
          else if (*(int *)(*(longlong *)pQVar17 + 0x14) != 0) {
            if (1 < *(uint *)(*(longlong *)pQVar17 + 0x10)) {
              FUN_140382ec0((longlong *)pQVar17);
            }
            plVar28 = *(longlong **)pQVar17;
            if (*(uint *)(plVar28 + 4) != 0) {
              uVar46 = uVar43 ^ *(uint *)((longlong)plVar28 + 0x24);
              plVar22 = (longlong *)(ulonglong)uVar46;
              plVar39 = (longlong *)
                        (plVar28[1] + ((ulonglong)plVar22 % (ulonglong)*(uint *)(plVar28 + 4)) * 8);
              for (plVar4 = (longlong *)*plVar39;
                  (plVar4 != plVar28 &&
                  ((uVar46 != *(uint *)(plVar4 + 1) || (uVar43 != *(uint *)((longlong)plVar4 + 0xc))
                   ))); plVar4 = (longlong *)*plVar4) {
                plVar39 = plVar4;
              }
              if ((longlong *)*plVar39 != plVar28) {
                do {
                  plVar28 = (longlong *)*plVar39;
                  pQVar3 = (QHashData *)*plVar28;
                  if ((pQVar3 == *(QHashData **)pQVar17) ||
                     (*(int *)(pQVar3 + 0xc) != *(int *)((longlong)plVar28 + 0xc))) {
                    bVar5 = false;
                  }
                  else {
                    bVar5 = true;
                  }
                  QHashData::freeNode(*(QHashData **)pQVar17,plVar28);
                  *plVar39 = (longlong)pQVar3;
                  *(int *)(*(longlong *)pQVar17 + 0x14) = *(int *)(*(longlong *)pQVar17 + 0x14) + -1
                  ;
                } while (bVar5);
                QHashData::hasShrunk(*(QHashData **)pQVar17);
                ppQVar29 = local_1f0;
              }
            }
          }
        }
      }
      pQVar35 = (QObject *)(ulonglong)(uVar43 + 1);
    } while ((int)(uVar43 + 1) < *(int *)(*ppQVar29 + 4));
  }
  QMutexLocker::unlock(local_1a8);
  local_res20 = (code *)CONCAT71(local_res20._1_7_,1);
  *(undefined8 *)(param_1 + 0x78) = 0;
  pQVar31 = FUN_140380880((longlong *)(param_1 + 0xf8));
  local_210 = pQVar31;
  pQVar32 = (QArrayData *)FUN_140382f40((longlong *)(param_1 + 0xf8));
  local_238 = pQVar32;
  if (pQVar31 != pQVar32) {
    do {
      if (*(longlong *)(pQVar31 + 8) != 0) {
        LOCK();
        piVar42 = (int *)(*(longlong *)(pQVar31 + 8) + 8);
        *piVar42 = *piVar42 + 1;
        UNLOCK();
      }
      plVar28 = *(longlong **)pQVar31;
      pQVar38 = *(QChar **)(pQVar31 + 8);
      local_1b8 = plVar28;
      pQStack_1b0 = pQVar38;
      local_1a0 = plVar28;
      local_198[0] = pQVar38;
      cVar13 = (**(code **)(*plVar28 + 8))(plVar28);
      if (cVar13 == '\0') {
        local_res20 = (code *)((ulonglong)local_res20 & 0xffffffffffffff00);
        lVar21 = *local_228;
        plVar22 = (longlong *)QUuid::QUuid((QUuid *)&local_1e8);
        lVar11 = *plVar22;
        pQVar38 = (QChar *)plVar22[1];
        pQVar17 = (QString *)QObject::tr((char *)local_1c8,"Failed to init %1 for %2",0);
        pQVar33 = (QString *)FUN_1403c2a10((longlong)plVar28,(char *)&local_1f8);
        iVar14 = QString::size(pQVar17);
        pQStack_140 = QString::data(pQVar17);
        local_148 = (longlong)iVar14;
        iVar14 = QString::size((QString *)&local_200);
        pQStack_248 = QString::data((QString *)&local_200);
        local_c8[0] = (QUuid)0x2;
        local_250 = (QObject *)(longlong)iVar14;
        local_c0 = (QObject *)(longlong)iVar14;
        pQStack_b8 = pQStack_248;
        iVar14 = QString::size(pQVar33);
        pQStack_218 = QString::data(pQVar33);
        local_138 = (QObject *)CONCAT71(local_138._1_7_,2);
        local_168 = &local_138;
        local_160 = local_c8;
        local_158 = 0;
        local_178 = local_148;
        pQStack_170 = pQStack_140;
        local_220 = (QObject *)(longlong)iVar14;
        local_130 = (QObject *)(longlong)iVar14;
        pQStack_128 = pQStack_218;
        QtPrivate::argToQString(&local_260,&local_178,2,&local_168);
        local_258 = (QObject *)&local_260;
        pQVar35 = *(QObject **)(lVar21 + 0x30);
        pQVar17 = (QString *)QString::QString((QString *)&local_240,(QString *)&local_260);
        plVar22 = &local_178;
        local_178 = lVar11;
        pQStack_170 = pQVar38;
        FUN_1405903e0(pQVar35,pQVar17,2,plVar22);
        QString::~QString((QString *)&local_260);
        QString::~QString((QString *)&local_1f8);
        QString::~QString((QString *)local_1c8);
        plVar28 = local_1a0;
        pQVar38 = local_198[0];
        pQVar31 = local_210;
        pQVar32 = local_238;
      }
      lVar21 = (**(code **)(*plVar28 + 0x10))(plVar28);
      *(longlong *)(param_1 + 0x78) = *(longlong *)(param_1 + 0x78) + lVar21;
      if (pQVar38 != (QChar *)0x0) {
        FUN_1400ec010((longlong *)pQVar38);
      }
      pQVar31 = pQVar31 + 0x10;
      local_210 = pQVar31;
    } while (pQVar31 != pQVar32);
  }
  pQVar31 = QArrayData::sharedNull();
  local_260 = pQVar31;
  (**(code **)(**(longlong **)(param_1 + 0x100) + 0x38))
            (*(longlong **)(param_1 + 0x100),&local_208,param_1 + 0x90);
  iVar15 = QThread::idealThreadCount();
  iVar14 = *(int *)(param_1 + 0x80) + *(int *)(local_208 + 0x14);
  if (iVar15 < *(int *)(param_1 + 0x80) + *(int *)(local_208 + 0x14)) {
    iVar14 = iVar15;
  }
  *(int *)(param_1 + 0x84) = iVar14;
  iVar15 = *(int *)(local_208 + 0x14);
  if (local_res20._0_1_ == (QChar)0x0) {
    lVar21 = *local_228;
    QString::QString((QString *)&local_res20,(char *)&PTR_143021428);
    FUN_140595050(lVar21,local_d8,(QString *)&local_res20);
    QString::~QString((QString *)&local_res20);
  }
  else {
    FUN_140595260(*local_228,local_d8);
  }
  (**(code **)((longlong)*param_3 + 0x58))(param_3,0);
  if (0 < iVar14 - iVar15) {
    uVar25 = (ulonglong)(uint)(iVar14 - iVar15);
    do {
      iVar14 = (**(code **)(**(longlong **)(param_1 + 0x100) + 0x28))();
      local_res20 = (code *)param_1;
      if (iVar14 == 1) {
        local_238 = (QArrayData *)FUN_140382b10;
        pQVar34 = FUN_14037d9d0(&local_238,&local_res20);
        uVar43 = *(uint *)(pQVar31 + 8) & 0x7fffffff;
        uVar46 = *(uint *)(pQVar31 + 4) + 1;
        plVar22 = (longlong *)(ulonglong)uVar46;
        if ((1 < *(uint *)pQVar31) || (uVar43 < uVar46)) {
          if (uVar43 < uVar46) {
            uVar44 = *(uint *)(pQVar31 + 4) + 1;
          }
          else {
            uVar44 = *(uint *)(pQVar31 + 8) & 0x7fffffff;
          }
          FUN_140385a00((longlong *)&local_260,uVar44,-(uint)(uVar43 < uVar46) & 8);
          pQVar31 = local_260;
        }
        pvVar19 = QArrayData::data(pQVar31);
        *(QThread **)((longlong)pvVar19 + (longlong)*(int *)(pQVar31 + 4) * 8) = pQVar34;
      }
      else {
        local_238 = (QArrayData *)FUN_1403808f0;
        pQVar34 = FUN_14037d9d0(&local_238,&local_res20);
        uVar43 = *(uint *)(pQVar31 + 8) & 0x7fffffff;
        uVar46 = *(uint *)(pQVar31 + 4) + 1;
        plVar22 = (longlong *)(ulonglong)uVar46;
        if ((1 < *(uint *)pQVar31) || (uVar43 < uVar46)) {
          if (uVar43 < uVar46) {
            uVar44 = *(uint *)(pQVar31 + 4) + 1;
          }
          else {
            uVar44 = *(uint *)(pQVar31 + 8) & 0x7fffffff;
          }
          FUN_140385a00((longlong *)&local_260,uVar44,-(uint)(uVar43 < uVar46) & 8);
          pQVar31 = local_260;
        }
        *(QThread **)
         (pQVar31 + *(longlong *)(pQVar31 + 0x10) + (longlong)(int)*(uint *)(pQVar31 + 4) * 8) =
             pQVar34;
      }
      *(uint *)(pQVar31 + 4) = *(uint *)(pQVar31 + 4) + 1;
      uVar25 = uVar25 - 1;
    } while (uVar25 != 0);
  }
  if (1 < *(uint *)(local_208 + 0x10)) {
    FUN_140382ec0((longlong *)&local_208);
  }
  plVar28 = *(longlong **)(local_208 + 8);
  iVar14 = *(int *)(local_208 + 0x20);
  while (pNVar36 = local_208, iVar14 != 0) {
    iVar14 = iVar14 + -1;
    pNVar36 = (Node *)*plVar28;
    if ((Node *)*plVar28 != local_208) break;
    plVar28 = plVar28 + 1;
  }
  pNVar6 = local_208;
  if (1 < *(uint *)(local_208 + 0x10)) {
    FUN_140382ec0((longlong *)&local_208);
    pNVar6 = local_208;
  }
  while( true ) {
    pNVar12 = local_208;
    bVar9 = false;
    bVar8 = false;
    bVar7 = false;
    bVar5 = false;
    if (pNVar36 == local_208) break;
    local_res20._4_4_ = (undefined4)((ulonglong)local_res20 >> 0x20);
    local_res20 = (code *)CONCAT44(local_res20._4_4_,*(undefined4 *)(pNVar36 + 0xc));
    local_208 = pNVar6;
    pQVar35 = (QObject *)FUN_140e361a4(0x110);
    local_1d8 = pQVar35;
    if (pQVar35 == (QObject *)0x0) {
      local_138 = (QObject *)0x0;
    }
    else {
      FUN_14037e110((undefined8 *)pQVar35,0);
      *(undefined ***)(pQVar35 + 0xd0) = std::_Func_impl_no_alloc<>::vftable;
      *(undefined4 *)(pQVar35 + 0xd8) = (undefined4)local_res20;
      *(QString **)(pQVar35 + 0xe0) = param_1;
      *(code **)(pQVar35 + 0xe8) = FUN_140380b00;
      *(QObject **)(pQVar35 + 0x108) = pQVar35 + 0xd0;
      *(undefined ***)pQVar35 = std::_Deferred_async_state<void>::vftable;
      local_138 = pQVar35;
    }
    local_130 = (QObject *)((ulonglong)local_130 & 0xffffffffffffff00);
    pQStack_128 = (QChar *)((ulonglong)pQStack_128 & 0xffffffffffffff00);
    if (local_138 == (QObject *)0x0) {
                    // WARNING: Subroutine does not return
      FUN_140380560(4);
    }
    pQStack_248 = (QChar *)CONCAT71(pQStack_248._1_7_,1);
    LOCK();
    *(int *)(local_138 + 8) = *(int *)(local_138 + 8) + 1;
    UNLOCK();
    LOCK();
    pQVar35 = local_138 + 8;
    iVar14 = *(int *)pQVar35;
    *(int *)pQVar35 = *(int *)pQVar35 + -1;
    UNLOCK();
    local_250 = local_138;
    if (iVar14 == 1) {
      puVar24 = *(undefined8 **)(local_138 + 200);
      if (puVar24 == (undefined8 *)0x0) {
        (*(code *)**(undefined8 **)local_138)(local_138,1);
      }
      else {
        (**(code **)*puVar24)(puVar24,local_138);
      }
    }
    pQVar34 = QThread::createThreadImpl((future<void> *)&local_250);
    if (local_250 != (QObject *)0x0) {
      LOCK();
      pQVar35 = local_250 + 8;
      iVar14 = *(int *)pQVar35;
      *(int *)pQVar35 = *(int *)pQVar35 + -1;
      UNLOCK();
      if (iVar14 == 1) {
        puVar24 = *(undefined8 **)(local_250 + 200);
        if (puVar24 == (undefined8 *)0x0) {
          (*(code *)**(undefined8 **)local_250)(local_250,1);
        }
        else {
          (**(code **)*puVar24)(puVar24,local_250);
        }
      }
    }
    uVar43 = *(uint *)(pQVar31 + 8) & 0x7fffffff;
    uVar46 = *(uint *)(pQVar31 + 4) + 1;
    if ((1 < *(uint *)pQVar31) || (uVar43 < uVar46)) {
      if (uVar43 < uVar46) {
        uVar44 = *(uint *)(pQVar31 + 4) + 1;
      }
      else {
        uVar44 = *(uint *)(pQVar31 + 8) & 0x7fffffff;
      }
      FUN_140385a00((longlong *)&local_260,uVar44,-(uint)(uVar43 < uVar46) & 8);
      pQVar31 = local_260;
    }
    *(QThread **)
     (pQVar31 + *(longlong *)(pQVar31 + 0x10) + (longlong)(int)*(uint *)(pQVar31 + 4) * 8) = pQVar34
    ;
    *(uint *)(pQVar31 + 4) = *(uint *)(pQVar31 + 4) + 1;
    pNVar36 = QHashData::nextNode(pNVar36);
    pNVar6 = local_208;
    local_208 = pNVar12;
  }
  local_208 = pNVar6;
  pQVar31 = FUN_140380810((longlong *)&local_260);
  FUN_140382e60((longlong *)&local_260);
  pQVar17 = (QString *)(longlong)(int)*(uint *)(local_260 + 4);
  pQVar32 = local_260 + *(longlong *)(local_260 + 0x10) + (longlong)pQVar17 * 8;
  for (; pQVar31 != pQVar32; pQVar31 = pQVar31 + 8) {
    QThread::start(*(QThread **)pQVar31,7);
  }
  *(undefined8 *)(param_1 + 0x70) = 0;
  QElapsedTimer::start((QElapsedTimer *)(param_1 + 0xd0));
  local_1d0 = (QMutex *)(param_1 + 0x38);
  if (local_1d0 != (QMutex *)0x0) {
    QMutex::lock(local_1d0);
    local_1d0 = (QMutex *)((ulonglong)local_1d0 | 1);
  }
  pQVar33 = param_1 + 0xf8;
  pQVar31 = FUN_140380880((longlong *)pQVar33);
  pQVar45 = (QUuid *)(ulonglong)**(uint **)pQVar33;
  local_240 = pQVar31;
  if (1 < **(uint **)pQVar33) {
    uVar43 = *(uint *)(*(longlong *)pQVar33 + 8) & 0x7fffffff;
    pQVar45 = (QUuid *)(ulonglong)uVar43;
    if (uVar43 == 0) {
      plVar22 = (longlong *)0x2;
      pQVar17 = (QString *)0x0;
      pQVar45 = (QUuid *)&DAT_00000008;
      pQVar32 = QArrayData::allocate(0x10);
      *(QArrayData **)pQVar33 = pQVar32;
    }
    else {
      pQVar17 = (QString *)0x0;
      FUN_140385cb0((longlong *)pQVar33,uVar43,0);
    }
  }
  lVar21 = *(longlong *)pQVar33;
  local_258 = (QObject *)
              ((longlong)*(int *)(lVar21 + 4) * 0x10 + *(longlong *)(lVar21 + 0x10) + lVar21);
  if (pQVar31 != (QArrayData *)local_258) {
LAB_140381d50:
    if (*(longlong *)(pQVar31 + 8) != 0) {
      LOCK();
      piVar42 = (int *)(*(longlong *)(pQVar31 + 8) + 8);
      *piVar42 = *piVar42 + 1;
      UNLOCK();
    }
    plVar28 = *(longlong **)pQVar31;
    plVar39 = *(longlong **)(pQVar31 + 8);
    local_1a0 = plVar39;
    local_b0 = plVar28;
    local_a8 = plVar39;
    if (*(int *)(param_1 + 0x30) - 2U < 2) goto LAB_14038243d;
    if (plVar39 != (longlong *)0x0) {
      LOCK();
      *(int *)(plVar39 + 1) = (int)plVar39[1] + 1;
      UNLOCK();
    }
    *(longlong **)(param_1 + 0x50) = plVar28;
    plVar4 = *(longlong **)(param_1 + 0x58);
    *(longlong **)(param_1 + 0x58) = plVar39;
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar4 + 1;
      lVar21 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar21 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar42 = (int *)((longlong)plVar4 + 0xc);
        iVar14 = *piVar42;
        *piVar42 = *piVar42 + -1;
        UNLOCK();
        if (iVar14 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
    lVar21 = (**(code **)(*plVar28 + 0x10))(plVar28);
    *(longlong *)(param_1 + 0x68) = lVar21;
    if (lVar21 != 0) {
      *(undefined8 *)(param_1 + 0x60) = 0;
      pQVar31 = (QArrayData *)*local_228;
      local_238 = pQVar31;
      pQVar35 = (QObject *)FUN_140e361a4(0xa8);
      local_1d8 = pQVar35;
      if (pQVar35 == (QObject *)0x0) {
        pQVar35 = (QObject *)0x0;
      }
      else {
        local_res20 = (code *)QString::fromAscii_helper("%1: %2...",9);
        pQVar17 = (QString *)FUN_1403c2a10((longlong)plVar28,(char *)local_198);
        iVar14 = *(int *)(local_res20 + 4);
        pQStack_1b0 = QString::data((QString *)&local_res20);
        iVar15 = *(int *)(*(longlong *)pQVar17 + 4);
        local_1b8 = (longlong *)(longlong)iVar14;
        pQStack_140 = QString::data(pQVar17);
        local_118 = CONCAT71(local_118._1_7_,2);
        iVar14 = *(int *)(local_200 + 4);
        local_148 = (longlong)iVar15;
        lStack_110 = (longlong)iVar15;
        local_108 = pQStack_140;
        pQStack_170 = QString::data((QString *)&local_200);
        local_f8 = CONCAT71(local_f8._1_7_,2);
        local_138 = (QObject *)&local_f8;
        local_130 = (QObject *)&local_118;
        pQStack_128 = (QChar *)0x0;
        local_188 = local_1b8;
        pQStack_180 = pQStack_1b0;
        local_178 = (longlong)iVar14;
        lStack_f0 = (longlong)iVar14;
        local_e8 = pQStack_170;
        QtPrivate::argToQString(&local_210,&local_188,2,&local_138);
        bVar8 = true;
        bVar7 = true;
        bVar5 = true;
        puVar24 = (undefined8 *)QUuid::QUuid(local_a0);
        QObject::QObject(pQVar35,(QObject *)0x0);
        *(undefined ***)pQVar35 = qutils::CServantTask::vftable;
        QUuid::createUuid();
        uVar23 = puVar24[1];
        *(undefined8 *)(pQVar35 + 0x20) = *puVar24;
        *(undefined8 *)(pQVar35 + 0x28) = uVar23;
        *(undefined8 *)(pQVar35 + 0x30) = 1;
        *(undefined8 *)(pQVar35 + 0x38) = 2;
        *(undefined8 *)(pQVar35 + 0x40) = 0;
        *(undefined4 *)(pQVar35 + 0x48) = 0x1000000;
        *(undefined2 *)(pQVar35 + 0x4c) = 0;
        QColor::QColor((QColor *)(pQVar35 + 0x50),2);
        *(undefined8 *)(pQVar35 + 0x60) = 0;
        *(undefined8 *)(pQVar35 + 0x68) = 0;
        *(undefined8 *)(pQVar35 + 0x70) = 0xbff0000000000000;
        *(undefined8 *)(pQVar35 + 0x78) = 0xbff0000000000000;
        QString::QString((QString *)(pQVar35 + 0x80));
        QString::QString((QString *)(pQVar35 + 0x88),(QString *)&local_210);
        pQVar37 = QString::fromAscii_helper((char *)&PTR_143021428,0);
        *(QTypedArrayData<> **)(pQVar35 + 0x90) = pQVar37;
        QString::QString((QString *)(pQVar35 + 0x98));
        QMutex::QMutex((QMutex *)(pQVar35 + 0xa0));
        LOCK();
        pQVar35[0x48] = (QObject)0x1;
        UNLOCK();
        pQVar31 = local_238;
      }
      pQVar38 = (QChar *)0x0;
      local_250 = (QObject *)0x0;
      pQStack_248 = (QChar *)0x0;
      local_238 = (QArrayData *)pQVar35;
      local_238 = (QArrayData *)FUN_140e361a4(0x18);
      if (local_238 != (QArrayData *)0x0) {
        *(undefined8 *)local_238 = 0;
        *(undefined8 *)(local_238 + 8) = 0;
        *(undefined4 *)(local_238 + 8) = 1;
        *(undefined4 *)(local_238 + 0xc) = 1;
        *(undefined ***)local_238 = std::_Ref_count<>::vftable;
        *(QObject **)(local_238 + 0x10) = pQVar35;
        pQVar38 = (QChar *)local_238;
      }
      local_250 = pQVar35;
      pQStack_248 = pQVar38;
      puVar24 = (undefined8 *)
                FUN_1405936c0((longlong)pQVar31,local_90,(longlong *)&local_250,'\x01');
      uVar23 = puVar24[1];
      *(undefined8 *)(param_1 + 0xc0) = *puVar24;
      *(undefined8 *)(param_1 + 200) = uVar23;
      if (bVar5) {
        bVar5 = false;
        QString::~QString((QString *)&local_210);
      }
      if (bVar7) {
        bVar7 = false;
        QString::~QString((QString *)local_198);
      }
      if (bVar8) {
        bVar8 = false;
        QString::~QString((QString *)&local_res20);
      }
      plVar28 = local_228;
      local_188 = *(longlong **)(param_1 + 0xc0);
      pQStack_180 = *(QChar **)(param_1 + 200);
      lVar21 = *(longlong *)(param_1 + 0x68);
      FUN_1405944f0(*local_228,(QUuid *)&local_188,0,lVar21);
      pQVar35 = (QObject *)FUN_140e361a4(0xa8);
      local_220 = pQVar35;
      if (pQVar35 == (QObject *)0x0) {
        pQVar35 = (QObject *)0x0;
      }
      else {
        local_1c8[0] = QString::fromAscii_helper((char *)&PTR_143021428,0);
        bVar9 = true;
        puVar24 = (undefined8 *)QUuid::QUuid(local_c8);
        QObject::QObject(pQVar35,(QObject *)0x0);
        *(undefined ***)pQVar35 = qutils::CServantTask::vftable;
        QUuid::createUuid();
        uVar23 = puVar24[1];
        *(undefined8 *)(pQVar35 + 0x20) = *puVar24;
        *(undefined8 *)(pQVar35 + 0x28) = uVar23;
        *(undefined8 *)(pQVar35 + 0x30) = 1;
        *(undefined8 *)(pQVar35 + 0x38) = 2;
        *(undefined8 *)(pQVar35 + 0x40) = 0;
        *(undefined4 *)(pQVar35 + 0x48) = 0x1000100;
        *(undefined2 *)(pQVar35 + 0x4c) = 0;
        QColor::QColor((QColor *)(pQVar35 + 0x50),2);
        *(undefined8 *)(pQVar35 + 0x60) = 0;
        *(undefined8 *)(pQVar35 + 0x68) = 0;
        *(undefined8 *)(pQVar35 + 0x70) = 0xbff0000000000000;
        *(undefined8 *)(pQVar35 + 0x78) = 0xbff0000000000000;
        QString::QString((QString *)(pQVar35 + 0x80));
        QString::QString((QString *)(pQVar35 + 0x88),(QString *)local_1c8);
        pQVar37 = QString::fromAscii_helper((char *)&PTR_143021428,0);
        *(QTypedArrayData<> **)(pQVar35 + 0x90) = pQVar37;
        QString::QString((QString *)(pQVar35 + 0x98));
        QMutex::QMutex((QMutex *)(pQVar35 + 0xa0));
        LOCK();
        pQVar35[0x48] = (QObject)0x0;
        UNLOCK();
      }
      pQVar31 = (QArrayData *)0x0;
      local_238 = (QArrayData *)pQVar35;
      local_238 = (QArrayData *)FUN_140e361a4(0x18);
      if (local_238 != (QArrayData *)0x0) {
        *(undefined8 *)local_238 = 0;
        *(undefined8 *)(local_238 + 8) = 0;
        *(undefined4 *)(local_238 + 8) = 1;
        *(undefined4 *)(local_238 + 0xc) = 1;
        *(undefined ***)local_238 = std::_Ref_count<>::vftable;
        *(QObject **)(local_238 + 0x10) = pQVar35;
        pQVar31 = local_238;
      }
      *(QObject **)(param_1 + 0xb0) = pQVar35;
      plVar22 = *(longlong **)(param_1 + 0xb8);
      *(QArrayData **)(param_1 + 0xb8) = pQVar31;
      if (plVar22 != (longlong *)0x0) {
        LOCK();
        plVar39 = plVar22 + 1;
        lVar11 = *plVar39;
        *(int *)plVar39 = (int)*plVar39 + -1;
        UNLOCK();
        if ((int)lVar11 == 1) {
          (**(code **)*plVar22)(plVar22);
          LOCK();
          piVar42 = (int *)((longlong)plVar22 + 0xc);
          iVar14 = *piVar42;
          *piVar42 = *piVar42 + -1;
          UNLOCK();
          if (iVar14 == 1) {
            (**(code **)(*plVar22 + 8))(plVar22);
          }
        }
      }
      if (bVar9) {
        bVar9 = false;
        QString::~QString((QString *)local_1c8);
      }
      lVar11 = *plVar28;
      if (*(longlong *)(param_1 + 0xb8) != 0) {
        LOCK();
        piVar42 = (int *)(*(longlong *)(param_1 + 0xb8) + 8);
        *piVar42 = *piVar42 + 1;
        UNLOCK();
      }
      local_238 = *(QArrayData **)(param_1 + 0xb0);
      uStack_230 = *(undefined8 *)(param_1 + 0xb8);
      plVar22 = (longlong *)CONCAT71((int7)((ulonglong)lVar21 >> 8),1);
      pQVar17 = (QString *)&local_238;
      FUN_1405936c0(lVar11,(undefined4 *)&local_1e8,(longlong *)pQVar17,'\x01');
      *(undefined4 *)(param_1 + 0x30) = 0;
      QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x48));
      do {
        if (*(int *)(param_1 + 0x30) == 1) {
          if (*(int *)(param_1 + 0x84) <= *(int *)(param_1 + 0x88)) goto LAB_140382311;
        }
        else if (*(int *)(param_1 + 0x30) != 0) goto LAB_140382311;
        plVar39 = (longlong *)QDeadlineTimer::QDeadlineTimer((QDeadlineTimer *)&local_168,0,1);
        local_188 = (longlong *)*plVar39;
        pQStack_180 = (QChar *)plVar39[1];
        pQVar17 = (QString *)&local_188;
        QWaitCondition::wait((QWaitCondition *)(param_1 + 0x40));
      } while( true );
    }
    goto LAB_140382361;
  }
LAB_14038246d:
  uVar25 = 0;
  iVar14 = *(int *)(param_1 + 0x2c);
  if (iVar14 == 0) {
    lVar21 = FUN_140111d50((longlong *)(param_1 + 0xe8),pQVar45,pQVar17,plVar22);
    local_250 = (QObject *)CONCAT44(local_250._4_4_,*(undefined4 *)(param_1 + 0x108));
    QString::QString((QString *)&pQStack_248,param_1 + 0x110);
    pQVar17 = FUN_14039b480((QString *)&local_res20,param_1 + 0x20,(int *)&local_250);
    uVar23 = 0x10;
    puVar24 = &local_1e8;
    puVar40 = FUN_140bba4b0(lVar21,puVar24,0x10,pQVar17);
    FUN_1401191c0((longlong *)*puVar40);
    if (plStack_1e0 != (longlong *)0x0) {
      LOCK();
      plVar22 = plStack_1e0 + 1;
      lVar21 = *plVar22;
      *(int *)plVar22 = (int)*plVar22 + -1;
      UNLOCK();
      if ((int)lVar21 == 1) {
        (**(code **)*plStack_1e0)(plStack_1e0);
        LOCK();
        piVar42 = (int *)((longlong)plStack_1e0 + 0xc);
        iVar14 = *piVar42;
        *piVar42 = *piVar42 + -1;
        UNLOCK();
        if (iVar14 == 1) {
          (**(code **)(*plStack_1e0 + 8))(plStack_1e0);
        }
      }
    }
    param_1[0x28] = (QString)0x1;
    lVar21 = FUN_140111d50((longlong *)(param_1 + 0xe8),puVar24,uVar23,pQVar17);
    local_res20 = (code *)CONCAT44(local_res20._4_4_,0x5e);
    pQVar41 = (QVariant *)FUN_140bbcf00(lVar21,&local_188);
    plVar22 = (longlong *)FUN_14037e050(pQVar41,(undefined *)&local_258);
    plVar22 = FUN_14039d270(plVar22,(longlong *)&local_240);
    pQStack_248 = (QChar *)0x0;
    local_250 = (QObject *)0x1;
    QString::QString((QString *)&pQStack_248);
    piVar42 = FUN_1403877f0(plVar22,(undefined4 *)&local_1e8,(int *)(param_1 + 0x108),
                            (undefined4 *)&local_250);
    iVar14 = *piVar42;
    QString::~QString((QString *)&plStack_1e0);
    QString::~QString((QString *)&pQStack_248);
    pQVar31 = local_240;
    if (*(int *)local_240 == 0) {
LAB_1403826c3:
      lVar21 = *(longlong *)(local_240 + 0x10);
      if (lVar21 != 0) {
        QString::~QString((QString *)(lVar21 + 0x20));
        QString::~QString((QString *)(lVar21 + 0x30));
        if (*(longlong *)(lVar21 + 8) != 0) {
          FUN_140188470(*(longlong *)(lVar21 + 8));
        }
        if (*(longlong *)(lVar21 + 0x10) != 0) {
          FUN_140188470(*(longlong *)(lVar21 + 0x10));
        }
        QMapDataBase::freeTree((QMapDataBase *)pQVar31,*(QMapNodeBase **)(pQVar31 + 0x10),8);
      }
      QMapDataBase::freeData((QMapDataBase *)pQVar31);
    }
    else if (*(int *)local_240 != -1) {
      LOCK();
      iVar15 = *(int *)local_240;
      *(int *)local_240 = *(int *)local_240 + -1;
      UNLOCK();
      if (iVar15 == 1) goto LAB_1403826c3;
    }
    FUN_14017eea0(&local_258);
    QVariant::~QVariant((QVariant *)&local_188);
    lVar21 = *local_228;
    puVar24 = (undefined8 *)QUuid::QUuid((QUuid *)&local_168);
    local_1e8 = *puVar24;
    plStack_1e0 = (longlong *)puVar24[1];
    if (iVar14 == 0) {
      pQVar17 = (QString *)
                QObject::tr((char *)&local_238,"%1 was successfully decrypted. Password: %2",0);
      pQVar17 = (QString *)FUN_1401f5cf0(pQVar17,&local_res20,(QString *)&local_200,param_1 + 0x20);
      pQVar35 = *(QObject **)(lVar21 + 0x30);
      local_220 = (QObject *)pQVar17;
      pQVar33 = (QString *)QString::QString((QString *)&local_258,pQVar17);
      FUN_1405903e0(pQVar35,pQVar33,0,&local_1e8);
      QString::~QString(pQVar17);
      QString::~QString((QString *)&local_238);
      uVar25 = 1;
    }
    else {
      pQVar17 = (QString *)
                QObject::tr((char *)&local_238,
                            "Password for %1 is correct but decryption failed: %2",0x41cde660);
      pQVar17 = (QString *)FUN_1401f5cf0(pQVar17,&local_res20,(QString *)&local_200,param_1 + 0x20);
      pQVar35 = *(QObject **)(lVar21 + 0x30);
      local_220 = (QObject *)pQVar17;
      pQVar33 = (QString *)QString::QString((QString *)&local_258,pQVar17);
      FUN_1405903e0(pQVar35,pQVar33,2,&local_1e8);
      QString::~QString(pQVar17);
      QString::~QString((QString *)&local_238);
      uVar25 = 0;
    }
  }
  else if (iVar14 == 2) {
    lVar21 = *local_228;
    puVar24 = (undefined8 *)QUuid::QUuid((QUuid *)&local_168);
    uVar23 = *puVar24;
    plVar22 = (longlong *)puVar24[1];
    pQVar17 = (QString *)
              QObject::tr((char *)&local_res20,
                          "Password breaking is not possible because of device security",0);
    pQVar35 = *(QObject **)(lVar21 + 0x30);
    local_220 = (QObject *)pQVar17;
    pQVar33 = (QString *)QString::QString((QString *)&local_258,pQVar17);
    local_1e8 = uVar23;
    plStack_1e0 = plVar22;
    FUN_1405903e0(pQVar35,pQVar33,2,&local_1e8);
    QString::~QString(pQVar17);
  }
  else if (iVar14 == 3) {
    lVar21 = *local_228;
    puVar24 = (undefined8 *)QUuid::QUuid((QUuid *)&local_168);
    uVar23 = *puVar24;
    plVar22 = (longlong *)puVar24[1];
    pQVar17 = (QString *)QObject::tr((char *)&local_res20,"Password breaking is not possible",0);
    pQVar35 = *(QObject **)(lVar21 + 0x30);
    local_220 = (QObject *)pQVar17;
    pQVar33 = (QString *)QString::QString((QString *)&local_258,pQVar17);
    local_1e8 = uVar23;
    plStack_1e0 = plVar22;
    FUN_1405903e0(pQVar35,pQVar33,2,&local_1e8);
    QString::~QString(pQVar17);
  }
  (**(code **)((longlong)*param_3 + 0x70))();
  if (*(int *)(param_1 + 0x30) != 3) {
    *(undefined4 *)(param_1 + 0x30) = 2;
    QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x48));
    QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
  }
  QMutexLocker::unlock((QMutexLocker *)&local_1d0);
  pQVar31 = FUN_140380810((longlong *)&local_260);
  if (1 < *(uint *)local_260) {
    if ((*(uint *)(local_260 + 8) & 0x7fffffff) == 0) {
      local_260 = QArrayData::allocate(8,8,0,2);
    }
    else {
      FUN_140385a00((longlong *)&local_260,*(uint *)(local_260 + 8) & 0x7fffffff,0);
    }
  }
  pQVar32 = local_260;
  pQVar47 = local_260 + *(longlong *)(local_260 + 0x10) + (longlong)*(int *)(local_260 + 4) * 8;
  for (; pQVar31 != pQVar47; pQVar31 = pQVar31 + 8) {
    pQVar34 = *(QThread **)pQVar31;
    puVar24 = (undefined8 *)QDeadlineTimer::QDeadlineTimer((QDeadlineTimer *)&local_168,0,1);
    local_1e8 = *puVar24;
    plStack_1e0 = (longlong *)puVar24[1];
    QThread::wait(pQVar34);
    if (pQVar34 != (QThread *)0x0) {
      (**(code **)(*(longlong *)pQVar34 + 0x18))(pQVar34);
    }
  }
  QMutexLocker::relock(local_1a8);
  ppQVar29 = local_1f0;
  uVar43 = 0;
  if (0 < *(int *)(*local_1f0 + 4)) {
    lVar21 = 0;
    do {
      plVar22 = *(longlong **)(param_1 + 0x90);
      if (*(uint *)(plVar22 + 4) != 0) {
        uVar46 = uVar43 ^ *(uint *)((longlong)plVar22 + 0x24);
        plVar28 = (longlong *)
                  (plVar22[1] + ((ulonglong)uVar46 % (ulonglong)*(uint *)(plVar22 + 4)) * 8);
        for (plVar39 = (longlong *)*plVar28;
            (plVar39 != plVar22 &&
            ((uVar46 != *(uint *)(plVar39 + 1) || (uVar43 != *(uint *)((longlong)plVar39 + 0xc)))));
            plVar39 = (longlong *)*plVar39) {
          plVar28 = plVar39;
        }
        if (*plVar28 != *(longlong *)(param_1 + 0x90)) {
          if (1 < *(uint *)*ppQVar29) {
            if ((*(uint *)(*ppQVar29 + 8) & 0x7fffffff) == 0) {
              pQVar31 = QArrayData::allocate(0x28,8,0,2);
              *ppQVar29 = pQVar31;
            }
            else {
              FUN_140385ac0((longlong *)ppQVar29,*(uint *)(*ppQVar29 + 8) & 0x7fffffff,0);
            }
          }
          (*ppQVar29)[lVar21 + *(longlong *)(*ppQVar29 + 0x10) + 0x20] = (QArrayData)0x0;
        }
      }
      uVar43 = uVar43 + 1;
      lVar21 = lVar21 + 0x28;
    } while ((int)uVar43 < *(int *)(*ppQVar29 + 4));
  }
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_1d0);
  if (*(int *)(local_208 + 0x10) == 0) {
LAB_140382a38:
    QHashData::free_helper((QHashData *)local_208,(_func_void_Node_ptr *)&DAT_1401abaa0);
  }
  else if (*(int *)(local_208 + 0x10) != -1) {
    LOCK();
    pQVar3 = (QHashData *)(local_208 + 0x10);
    iVar14 = *(int *)pQVar3;
    *(int *)pQVar3 = *(int *)pQVar3 + -1;
    UNLOCK();
    if (iVar14 == 1) goto LAB_140382a38;
  }
  if (*(int *)pQVar32 != 0) {
    if (*(int *)pQVar32 == -1) goto LAB_140382a78;
    LOCK();
    iVar14 = *(int *)pQVar32;
    *(int *)pQVar32 = *(int *)pQVar32 + -1;
    UNLOCK();
    if (iVar14 != 1) goto LAB_140382a78;
  }
  QArrayData::deallocate(pQVar32,8,8);
LAB_140382a78:
  QMutexLocker::~QMutexLocker(local_1a8);
  QString::~QString((QString *)&local_200);
  FUN_1405b9e60(local_80);
  plVar22 = (longlong *)local_228[1];
  if (plVar22 == (longlong *)0x0) {
    return uVar25;
  }
  LOCK();
  plVar28 = plVar22 + 1;
  lVar21 = *plVar28;
  *(int *)plVar28 = (int)*plVar28 + -1;
  UNLOCK();
  if ((int)lVar21 != 1) {
    return uVar25;
  }
  (**(code **)*plVar22)(plVar22);
  LOCK();
  piVar42 = (int *)((longlong)plVar22 + 0xc);
  iVar14 = *piVar42;
  *piVar42 = *piVar42 + -1;
  UNLOCK();
  if (iVar14 != 1) {
    return uVar25;
  }
  (**(code **)(*plVar22 + 8))(plVar22);
  return uVar25;
LAB_140382311:
  FUN_140595260(*plVar28,(QUuid *)&local_1e8);
  plVar39 = local_1a0;
  if (*(int *)(param_1 + 0x30) != 1) {
    if (*(int *)(param_1 + 0x2c) == 0) {
      pQVar45 = (QUuid *)(param_1 + 0xc0);
      FUN_140595260(*plVar28,pQVar45);
    }
    else {
      lVar21 = *plVar28;
      local_res20 = (code *)QString::fromAscii_helper((char *)&PTR_143021428,0);
      pQVar17 = (QString *)&local_res20;
      pQVar45 = (QUuid *)(param_1 + 0xc0);
      FUN_140595050(lVar21,pQVar45,pQVar17);
      QString::~QString((QString *)&local_res20);
    }
LAB_14038243d:
    if (plVar39 != (longlong *)0x0) {
      LOCK();
      plVar28 = plVar39 + 1;
      lVar21 = *plVar28;
      *(int *)plVar28 = (int)*plVar28 + -1;
      UNLOCK();
      if ((int)lVar21 == 1) {
        (**(code **)*plVar39)(plVar39);
        LOCK();
        piVar42 = (int *)((longlong)plVar39 + 0xc);
        iVar14 = *piVar42;
        *piVar42 = *piVar42 + -1;
        UNLOCK();
        if (iVar14 == 1) {
          (**(code **)(*plVar39 + 8))(plVar39);
        }
      }
    }
    goto LAB_14038246d;
  }
  lVar21 = *plVar28;
  local_1f8 = QString::fromAscii_helper((char *)&PTR_143021428,0);
  pQVar17 = (QString *)&local_1f8;
  pQVar45 = (QUuid *)(param_1 + 0xc0);
  FUN_140595050(lVar21,pQVar45,pQVar17);
  QString::~QString((QString *)&local_1f8);
LAB_140382361:
  if (plVar39 != (longlong *)0x0) {
    LOCK();
    plVar28 = plVar39 + 1;
    lVar21 = *plVar28;
    *(int *)plVar28 = (int)*plVar28 + -1;
    UNLOCK();
    if ((int)lVar21 == 1) {
      (**(code **)*plVar39)(plVar39);
      LOCK();
      piVar42 = (int *)((longlong)plVar39 + 0xc);
      iVar14 = *piVar42;
      *piVar42 = *piVar42 + -1;
      UNLOCK();
      if (iVar14 == 1) {
        (**(code **)(*plVar39 + 8))(plVar39);
      }
    }
  }
  pQVar31 = local_240 + 0x10;
  local_240 = pQVar31;
  if (pQVar31 == (QArrayData *)local_258) goto LAB_14038246d;
  goto LAB_140381d50;
}


/* [VA: 0x140382b10 | MOBILeditForensic.exe.c:560238] */
void FUN_140382b10(longlong param_1)

{
  QMutex *this;
  int *piVar1;
  int iVar2;
  QMutex *local_res10;
  QMutex *local_res18;
  QMutex *local_res20;
  
  local_res10 = (QMutex *)((ulonglong)local_res10 & 0xffffffff00000000);
  while( true ) {
    this = (QMutex *)(param_1 + 0x38);
    local_res18 = this;
    local_res20 = this;
    if (this != (QMutex *)0x0) {
      QMutex::lock(this);
      local_res18 = (QMutex *)((ulonglong)local_res18 | 1);
    }
    FUN_1403835c0(param_1,(QString *)&local_res10,'\x01');
    QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
    iVar2 = (**(code **)(**(longlong **)(param_1 + 0x100) + 0x10))
                      (*(longlong **)(param_1 + 0x100),&local_res10,*(undefined8 *)(param_1 + 0xa8),
                       0);
    if (iVar2 == 0) break;
    if (iVar2 != 1) {
      if ((iVar2 == 2) || (iVar2 == 3)) {
        *(int *)(param_1 + 0x2c) = iVar2;
      }
LAB_140382c0e:
      QString::~QString((QString *)&local_res10);
      local_res10 = this;
      if (this != (QMutex *)0x0) {
        QMutex::lock(this);
        local_res10 = (QMutex *)((ulonglong)local_res10 | 1);
      }
      piVar1 = (int *)(param_1 + 0x84);
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        *(undefined4 *)(param_1 + 0x30) = 2;
      }
      QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
      QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res10);
      return;
    }
    QString::~QString((QString *)&local_res10);
  }
  local_res18 = this;
  if (this != (QMutex *)0x0) {
    QMutex::lock(this);
    local_res18 = (QMutex *)((ulonglong)local_res18 | 1);
  }
  QString::operator=((QString *)(param_1 + 0x20),(QString *)&local_res10);
  *(undefined4 *)(param_1 + 0x2c) = 0;
  *(undefined4 *)(param_1 + 0x30) = 2;
  QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
  QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x48));
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
  goto LAB_140382c0e;
}


/* [VA: 0x140382c70 | MOBILeditForensic.exe.c:560301] */
void FUN_140382c70(longlong param_1)

{
  longlong lVar1;
  QMutex *local_res8 [4];
  
  lVar1 = *(longlong *)(param_1 + 8);
  local_res8[0] = (QMutex *)(lVar1 + 0x38);
  if (local_res8[0] != (QMutex *)0x0) {
    QMutex::lock(local_res8[0]);
    local_res8[0] = (QMutex *)((ulonglong)local_res8[0] | 1);
  }
  *(undefined4 *)(lVar1 + 0x30) = 3;
  QWaitCondition::wakeAll((QWaitCondition *)(lVar1 + 0x48));
  QWaitCondition::wakeAll((QWaitCondition *)(lVar1 + 0x40));
  QMutexLocker::~QMutexLocker((QMutexLocker *)local_res8);
  return;
}


/* [VA: 0x140382cd0 | MOBILeditForensic.exe.c:560322] */
void FUN_140382cd0(longlong param_1)

{
  QMutex *local_res8 [4];
  
  local_res8[0] = (QMutex *)(param_1 + 0x38);
  if (local_res8[0] != (QMutex *)0x0) {
    QMutex::lock(local_res8[0]);
    local_res8[0] = (QMutex *)((ulonglong)local_res8[0] | 1);
  }
  *(undefined4 *)(param_1 + 0x30) = 3;
  QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x48));
  QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
  QMutexLocker::~QMutexLocker((QMutexLocker *)local_res8);
  return;
}


/* [VA: 0x140382d20 | MOBILeditForensic.exe.c:560341] */
void FUN_140382d20(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x000140382d28. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,8,8);
  return;
}


/* [VA: 0x140382d30 | MOBILeditForensic.exe.c:560352] */
void FUN_140382d30(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x000140382d3b. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,0x28,8);
  return;
}


/* [VA: 0x140382d50 | MOBILeditForensic.exe.c:560363] */
void FUN_140382d50(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x000140382d5b. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,0x10,8);
  return;
}


/* [VA: 0x140382de0 | MOBILeditForensic.exe.c:560374] */
void FUN_140382de0(undefined8 param_1,longlong param_2,longlong param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  while (param_2 != param_3) {
    plVar4 = *(longlong **)(param_2 + 8);
    param_2 = param_2 + 0x10;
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
  }
  return;
}


/* [VA: 0x140382e60 | MOBILeditForensic.exe.c:560410] */
void FUN_140382e60(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (*(uint *)*param_1 < 2) {
    return;
  }
  uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
  if (uVar2 == 0) {
    pQVar1 = QArrayData::allocate(8,8,0,2);
    *param_1 = (longlong)pQVar1;
    return;
  }
  FUN_140385a00(param_1,uVar2,0);
  return;
}


/* [VA: 0x140382ec0 | MOBILeditForensic.exe.c:560431] */
void FUN_140382ec0(longlong *param_1)

{
  int *piVar1;
  int iVar2;
  QHashData *pQVar3;
  
  pQVar3 = QHashData::detach_helper
                     ((QHashData *)*param_1,(_func_void_Node_ptr_void_ptr *)&LAB_1401abb80,
                      (_func_void_Node_ptr *)&DAT_1401abaa0,0x10,8);
  iVar2 = *(int *)(*param_1 + 0x10);
  if (iVar2 != 0) {
    if (iVar2 == -1) goto LAB_140382f23;
    LOCK();
    piVar1 = (int *)(*param_1 + 0x10);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_140382f23;
  }
  QHashData::free_helper((QHashData *)*param_1,(_func_void_Node_ptr *)&DAT_1401abaa0);
LAB_140382f23:
  *param_1 = (longlong)pQVar3;
  return;
}


/* [VA: 0x140382f40 | MOBILeditForensic.exe.c:560459] */
longlong FUN_140382f40(longlong *param_1)

{
  longlong lVar1;
  QArrayData *pQVar2;
  uint uVar3;
  
  if (1 < *(uint *)*param_1) {
    uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar3 == 0) {
      pQVar2 = QArrayData::allocate(0x10,8,0,2);
      *param_1 = (longlong)pQVar2;
    }
    else {
      FUN_140385cb0(param_1,uVar3,0);
    }
  }
  lVar1 = *param_1;
  return (longlong)*(int *)(lVar1 + 4) * 0x10 + *(longlong *)(lVar1 + 0x10) + lVar1;
}


/* [VA: 0x140382fa0 | MOBILeditForensic.exe.c:560482] */
void FUN_140382fa0(longlong param_1)

{
  int *piVar1;
  QMutex *local_res10 [3];
  
  local_res10[0] = (QMutex *)(param_1 + 0x38);
  if (local_res10[0] != (QMutex *)0x0) {
    QMutex::lock(local_res10[0]);
    local_res10[0] = (QMutex *)((ulonglong)local_res10[0] | 1);
  }
  piVar1 = (int *)(param_1 + 0x84);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    *(undefined4 *)(param_1 + 0x30) = 2;
  }
  QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
  QMutexLocker::~QMutexLocker((QMutexLocker *)local_res10);
  return;
}


/* [VA: 0x140382ff0 | MOBILeditForensic.exe.c:560505] */
QString * FUN_140382ff0(longlong param_1,QString *param_2)

{
  QString::QString(param_2,(QString *)(*(longlong *)(param_1 + 8) + 0x20));
  return param_2;
}


/* [VA: 0x140383020 | MOBILeditForensic.exe.c:560514] */
QString * FUN_140383020(longlong param_1,QString *param_2)

{
  QString::QString(param_2,(QString *)(param_1 + 0x20));
  return param_2;
}


/* [VA: 0x140383060 | MOBILeditForensic.exe.c:560523] */
void FUN_140383060(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  QArrayData *pQVar4;
  
  lVar2 = *(longlong *)(param_2 + 0x10);
  iVar1 = *(int *)(param_2 + 4);
  pQVar4 = param_2 + lVar2;
  while (pQVar3 = pQVar4, pQVar3 != param_2 + lVar2 + (longlong)iVar1 * 0x28) {
    pQVar4 = pQVar3 + 0x28;
    QString::~QString((QString *)(pQVar3 + 0x18));
    if ((*(longlong *)(pQVar3 + 8) != 0) && (pQVar3[0x10] != (QArrayData)0x0)) {
      clReleaseDevice();
    }
  }
                    // WARNING: Could not recover jumptable at 0x0001403830df. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,0x28,8);
  return;
}


/* [VA: 0x1403830f0 | MOBILeditForensic.exe.c:560549] */
void FUN_1403830f0(undefined8 param_1,QArrayData *param_2)

{
  FUN_140382de0(param_1,(longlong)(param_2 + *(longlong *)(param_2 + 0x10)),
                (longlong)
                (param_2 + (longlong)*(int *)(param_2 + 4) * 0x10 + *(longlong *)(param_2 + 0x10)));
                    // WARNING: Could not recover jumptable at 0x000140383124. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,0x10,8);
  return;
}


/* [VA: 0x140383130 | MOBILeditForensic.exe.c:560563] */
longlong * FUN_140383130(longlong *param_1)

{
  QArrayData *pQVar1;
  int iVar2;
  longlong lVar3;
  longlong lVar4;
  uint *puVar5;
  QArrayData *pQVar6;
  QArrayData **ppQVar7;
  QArrayData *pQVar8;
  uint uVar9;
  uint uVar10;
  QString *this;
  uint uVar11;
  undefined4 uVar12;
  QString local_20 [8];
  QArrayData local_18;
  
  pQVar6 = QArrayData::sharedNull();
  *param_1 = (longlong)pQVar6;
  uVar12 = 1;
  ppQVar7 = FUN_1403cdb80();
  if (1 < *(uint *)*ppQVar7) {
    if ((*(uint *)(*ppQVar7 + 8) & 0x7fffffff) == 0) {
      pQVar6 = QArrayData::allocate(0x28,8,0,2,uVar12);
      *ppQVar7 = pQVar6;
    }
    else {
      FUN_140385ac0((longlong *)ppQVar7,*(uint *)(*ppQVar7 + 8) & 0x7fffffff,0);
    }
  }
  pQVar6 = *ppQVar7;
  lVar3 = *(longlong *)(pQVar6 + 0x10);
  if (1 < *(uint *)pQVar6) {
    if ((*(uint *)(*ppQVar7 + 8) & 0x7fffffff) == 0) {
      pQVar8 = QArrayData::allocate(0x28,8,0,2,uVar12);
      *ppQVar7 = pQVar8;
    }
    else {
      FUN_140385ac0((longlong *)ppQVar7,*(uint *)(*ppQVar7 + 8) & 0x7fffffff,0);
    }
  }
  pQVar8 = *ppQVar7;
  iVar2 = *(int *)(pQVar8 + 4);
  lVar4 = *(longlong *)(pQVar8 + 0x10);
  if (pQVar6 + lVar3 != pQVar8 + lVar4 + (longlong)iVar2 * 0x28) {
    pQVar6 = pQVar6 + lVar3 + 0x20;
    do {
      QString::QString(local_20,(QString *)(pQVar6 + -8));
      local_18 = *pQVar6;
      puVar5 = (uint *)*param_1;
      uVar9 = puVar5[2] & 0x7fffffff;
      uVar11 = puVar5[1] + 1;
      if ((1 < *puVar5) || (uVar9 < uVar11)) {
        if (uVar9 < uVar11) {
          uVar10 = *(int *)(*param_1 + 4) + 1;
        }
        else {
          uVar10 = *(uint *)(*param_1 + 8) & 0x7fffffff;
        }
        FUN_1401ad100(param_1,uVar10,-(uint)(uVar9 < uVar11) & 8);
      }
      lVar3 = *param_1;
      this = (QString *)((longlong)*(int *)(lVar3 + 4) * 0x10 + *(longlong *)(lVar3 + 0x10) + lVar3)
      ;
      QString::QString(this,local_20);
      *(QArrayData *)(this + 8) = local_18;
      *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
      QString::~QString(local_20);
      pQVar1 = pQVar6 + 8;
      pQVar6 = pQVar6 + 0x28;
    } while (pQVar1 != pQVar8 + lVar4 + (longlong)iVar2 * 0x28);
  }
  return param_1;
}


/* [VA: 0x1403832e0 | MOBILeditForensic.exe.c:560642] */
undefined8 FUN_1403832e0(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong lVar2;
  QString *pQVar3;
  undefined2 *puVar4;
  QString local_res8 [8];
  undefined8 local_res10;
  QString local_res18 [8];
  longlong local_30;
  undefined8 uStack_28;
  int local_20 [2];
  QString local_18 [16];
  
  lVar2 = *(longlong *)(param_1 + 8);
  local_20[0] = *(int *)(lVar2 + 0x108);
  local_res10 = param_2;
  QString::QString(local_18,(QString *)(lVar2 + 0x110));
  if (*(longlong *)(lVar2 + 0xf0) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(lVar2 + 0xf0) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_30 = *(longlong *)(lVar2 + 0xe8);
  uStack_28 = *(undefined8 *)(lVar2 + 0xf0);
  FUN_14039cd20(local_res8,&local_30,local_20,CONCAT71((int7)((ulonglong)param_4 >> 8),1));
  if (*(int *)(*(longlong *)(lVar2 + 0xf8) + 4) == 0) {
    pQVar3 = (QString *)QObject::tr((char *)local_res18,"Please enter the password for %1",0);
    puVar4 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
    QString::arg(pQVar3,param_2,local_res8,0,*puVar4);
  }
  else {
    pQVar3 = (QString *)QObject::tr((char *)local_res18,"Password not found for %1",0);
    puVar4 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
    QString::arg(pQVar3,param_2,local_res8,0,*puVar4);
  }
  QString::~QString(local_res18);
  QString::~QString(local_res8);
  return param_2;
}


/* [VA: 0x140383420 | MOBILeditForensic.exe.c:560687] */
undefined8 FUN_140383420(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  QString *pQVar2;
  undefined2 *puVar3;
  QChar local_res8 [8];
  QString local_res18 [8];
  QString local_res20 [8];
  longlong local_30;
  undefined8 uStack_28;
  int local_20 [2];
  QString local_18 [16];
  
  local_20[0] = *(int *)(param_1 + 0x108);
  QString::QString(local_18,(QString *)(param_1 + 0x110));
  if (*(longlong *)(param_1 + 0xf0) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0xf0) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_30 = *(longlong *)(param_1 + 0xe8);
  uStack_28 = *(undefined8 *)(param_1 + 0xf0);
  FUN_14039cd20(local_res18,&local_30,local_20,CONCAT71((int7)((ulonglong)param_4 >> 8),1));
  if (*(int *)(*(longlong *)(param_1 + 0xf8) + 4) == 0) {
    pQVar2 = (QString *)QObject::tr((char *)local_res20,"Please enter the password for %1",0);
    puVar3 = (undefined2 *)QChar::QChar(local_res8,0x20);
    QString::arg(pQVar2,param_2,local_res18,0,*puVar3);
  }
  else {
    pQVar2 = (QString *)QObject::tr((char *)local_res20,"Password not found for %1",0);
    puVar3 = (undefined2 *)QChar::QChar(local_res8,0x20);
    QString::arg(pQVar2,param_2,local_res18,0,*puVar3);
  }
  QString::~QString(local_res20);
  QString::~QString(local_res18);
  return param_2;
}


/* [VA: 0x140383560 | MOBILeditForensic.exe.c:560729] */
QString * FUN_140383560(longlong param_1,QString *param_2)

{
  QMutex *local_res10 [3];
  
  local_res10[0] = (QMutex *)(param_1 + 0x38);
  if (local_res10[0] != (QMutex *)0x0) {
    QMutex::lock(local_res10[0]);
    local_res10[0] = (QMutex *)((ulonglong)local_res10[0] | 1);
  }
  FUN_1403835c0(param_1,param_2,'\x01');
  QMutexLocker::~QMutexLocker((QMutexLocker *)local_res10);
  return param_2;
}


/* [VA: 0x1403835c0 | MOBILeditForensic.exe.c:560746] */
QString * FUN_1403835c0(longlong param_1,QString *param_2,char param_3)

{
  int iVar1;
  longlong *plVar2;
  code *pcVar3;
  QObject *pQVar4;
  bool bVar5;
  undefined8 *puVar6;
  __int64 _Var7;
  __int64 _Var8;
  QString *pQVar9;
  undefined2 *puVar10;
  QChar local_res8 [8];
  QString local_res20 [8];
  QString local_a0 [8];
  QString local_98 [16];
  undefined8 local_88;
  undefined8 uStack_80;
  QDeadlineTimer local_78 [16];
  undefined8 local_68 [8];
  
  while( true ) {
    while( true ) {
      iVar1 = *(int *)(param_1 + 0x30);
      if (iVar1 == 1) {
        if (param_3 == '\0') {
          QString::QString(param_2);
          return param_2;
        }
        *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + 1;
        QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
        puVar6 = (undefined8 *)QDeadlineTimer::QDeadlineTimer(local_78,0,1);
        local_88 = *puVar6;
        uStack_80 = puVar6[1];
        QWaitCondition::wait((QWaitCondition *)(param_1 + 0x48),param_1 + 0x38,&local_88);
        *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + -1;
      }
      else if ((iVar1 == 2) || (iVar1 == 3)) {
        QString::QString((QString *)local_res8,"Finished");
        FUN_14010a2a0(local_68,(QString *)local_res8);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_68,(ThrowInfo *)&DAT_1434a1fe0);
      }
      if (*(longlong *)(param_1 + 0x60) != *(longlong *)(param_1 + 0x68)) break;
      if (1 < *(int *)(param_1 + 0x30) - 2U) {
        *(undefined4 *)(param_1 + 0x30) = 1;
      }
      QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
    }
    *(longlong *)(param_1 + 0x60) = *(longlong *)(param_1 + 0x60) + 1;
    *(longlong *)(param_1 + 0x70) = *(longlong *)(param_1 + 0x70) + 1;
    _Var7 = QElapsedTimer::elapsed((QElapsedTimer *)(param_1 + 0xd0));
    (**(code **)(**(longlong **)(param_1 + 0x50) + 0x18))
              (*(longlong **)(param_1 + 0x50),local_res20);
    if (1000 < _Var7 - *(longlong *)(param_1 + 0xe0)) {
      local_88 = *(undefined8 *)(param_1 + 0xc0);
      uStack_80 = *(undefined8 *)(param_1 + 200);
      FUN_1405942f0(*(longlong *)(param_1 + 0x98),(QUuid *)&local_88,*(undefined8 *)(param_1 + 0x60)
                   );
      (**(code **)(**(longlong **)(param_1 + 0xa8) + 0x60))
                (*(longlong **)(param_1 + 0xa8),*(undefined8 *)(param_1 + 0x70));
      plVar2 = *(longlong **)(param_1 + 0xa8);
      pcVar3 = *(code **)(*plVar2 + 0x80);
      _Var8 = QElapsedTimer::elapsed((QElapsedTimer *)(param_1 + 0xd0));
      (*pcVar3)(plVar2,(int)((double)(*(longlong *)(param_1 + 0x78) - *(longlong *)(param_1 + 0x70))
                            * (((double)_Var8 / 1000.0) / (double)*(longlong *)(param_1 + 0x70))));
      pQVar4 = *(QObject **)(param_1 + 0xb0);
      pQVar9 = (QString *)QObject::tr((char *)local_98,"Testing: %1",0);
      puVar10 = (undefined2 *)QChar::QChar(local_res8,0x20);
      pQVar9 = (QString *)QString::arg(pQVar9,local_a0,local_res20,0,*puVar10);
      FUN_140594080(pQVar4,pQVar9,'\x01');
      QString::~QString(local_a0);
      QString::~QString(local_98);
      *(__int64 *)(param_1 + 0xe0) = _Var7;
    }
    bVar5 = QtPrivate::QStringList_contains((QStringList *)(param_1 + 0x10),local_res20,1);
    if (!bVar5) break;
    QString::~QString(local_res20);
  }
  QString::QString(param_2,local_res20);
  QString::~QString(local_res20);
  return param_2;
}


/* [VA: 0x1403838a0 | MOBILeditForensic.exe.c:560833] */
QListData * FUN_1403838a0(longlong param_1,QListData *param_2,int param_3)

{
  int iVar1;
  longlong *plVar2;
  code *pcVar3;
  QObject *pQVar4;
  bool bVar5;
  undefined8 *puVar6;
  __int64 _Var7;
  __int64 _Var8;
  QString *pQVar9;
  undefined2 *puVar10;
  int iVar11;
  QChar local_res8 [8];
  QListData *local_res10;
  int local_res18;
  QString local_res20 [8];
  longlong local_d0;
  QMutex *local_c8;
  QString local_c0 [8];
  QString local_b8 [16];
  undefined8 local_a8;
  undefined8 uStack_a0;
  QDeadlineTimer local_98 [16];
  undefined8 local_88 [9];
  
  iVar11 = 0;
  *(code **)param_2 = shared_null_exref;
  local_c8 = (QMutex *)(param_1 + 0x38);
  local_res10 = param_2;
  local_res18 = param_3;
  if (local_c8 != (QMutex *)0x0) {
    QMutex::lock(local_c8);
    local_c8 = (QMutex *)((ulonglong)local_c8 | 1);
  }
  if (0 < param_3) {
LAB_140383915:
    do {
      iVar1 = *(int *)(param_1 + 0x30);
      if (iVar1 == 1) {
        if (iVar11 == 0) {
          *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + 1;
          QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
          puVar6 = (undefined8 *)QDeadlineTimer::QDeadlineTimer(local_98,0,1);
          local_a8 = *puVar6;
          uStack_a0 = puVar6[1];
          QWaitCondition::wait((QWaitCondition *)(param_1 + 0x48),param_1 + 0x38,&local_a8);
          *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + -1;
          goto LAB_14038397a;
        }
        QString::QString((QString *)&local_d0);
      }
      else {
        if ((iVar1 == 2) || (iVar1 == 3)) {
          QString::QString((QString *)local_res8,"Finished");
          FUN_14010a2a0(local_88,(QString *)local_res8);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_88,(ThrowInfo *)&DAT_1434a1fe0);
        }
LAB_14038397a:
        if (*(longlong *)(param_1 + 0x60) == *(longlong *)(param_1 + 0x68)) {
          if (1 < *(int *)(param_1 + 0x30) - 2U) {
            *(undefined4 *)(param_1 + 0x30) = 1;
          }
          QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
          goto LAB_140383915;
        }
        *(longlong *)(param_1 + 0x60) = *(longlong *)(param_1 + 0x60) + 1;
        *(longlong *)(param_1 + 0x70) = *(longlong *)(param_1 + 0x70) + 1;
        _Var7 = QElapsedTimer::elapsed((QElapsedTimer *)(param_1 + 0xd0));
        (**(code **)(**(longlong **)(param_1 + 0x50) + 0x18))
                  (*(longlong **)(param_1 + 0x50),local_res20);
        if (1000 < _Var7 - *(longlong *)(param_1 + 0xe0)) {
          local_a8 = *(undefined8 *)(param_1 + 0xc0);
          uStack_a0 = *(undefined8 *)(param_1 + 200);
          FUN_1405942f0(*(longlong *)(param_1 + 0x98),(QUuid *)&local_a8,
                        *(undefined8 *)(param_1 + 0x60));
          (**(code **)(**(longlong **)(param_1 + 0xa8) + 0x60))
                    (*(longlong **)(param_1 + 0xa8),*(undefined8 *)(param_1 + 0x70));
          plVar2 = *(longlong **)(param_1 + 0xa8);
          pcVar3 = *(code **)(*plVar2 + 0x80);
          _Var8 = QElapsedTimer::elapsed((QElapsedTimer *)(param_1 + 0xd0));
          (*pcVar3)(plVar2,(int)((double)(*(longlong *)(param_1 + 0x78) -
                                         *(longlong *)(param_1 + 0x70)) *
                                (((double)_Var8 / 1000.0) / (double)*(longlong *)(param_1 + 0x70))))
          ;
          pQVar4 = *(QObject **)(param_1 + 0xb0);
          pQVar9 = (QString *)QObject::tr((char *)local_b8,"Testing: %1",0);
          puVar10 = (undefined2 *)QChar::QChar(local_res8,0x20);
          pQVar9 = (QString *)QString::arg(pQVar9,local_c0,local_res20,0,*puVar10);
          FUN_140594080(pQVar4,pQVar9,'\x01');
          QString::~QString(local_c0);
          QString::~QString(local_b8);
          *(__int64 *)(param_1 + 0xe0) = _Var7;
        }
        bVar5 = QtPrivate::QStringList_contains((QStringList *)(param_1 + 0x10),local_res20,1);
        if (bVar5) {
          QString::~QString(local_res20);
          goto LAB_140383915;
        }
        QString::QString((QString *)&local_d0,local_res20);
        QString::~QString(local_res20);
      }
      param_2 = local_res10;
      if (*(int *)(local_d0 + 4) == 0) {
        QString::~QString((QString *)&local_d0);
        param_2 = local_res10;
        break;
      }
      FUN_14010cec0(local_res10,(QString *)&local_d0);
      QString::~QString((QString *)&local_d0);
      iVar11 = iVar11 + 1;
    } while (iVar11 < local_res18);
  }
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_c8);
  return param_2;
}


/* [VA: 0x140383bf0 | MOBILeditForensic.exe.c:560954] */
undefined8 * FUN_140383bf0(longlong param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong lVar2;
  
  lVar2 = *(longlong *)(param_1 + 8);
  *param_2 = 0;
  param_2[1] = 0;
  if (*(longlong *)(lVar2 + 0xf0) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(lVar2 + 0xf0) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *param_2 = *(undefined8 *)(lVar2 + 0xe8);
  param_2[1] = *(undefined8 *)(lVar2 + 0xf0);
  return param_2;
}


/* [VA: 0x140383c30 | MOBILeditForensic.exe.c:560976] */
undefined8 * FUN_140383c30(longlong param_1,undefined8 *param_2)

{
  int *piVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  if (*(longlong *)(param_1 + 0xf0) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0xf0) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *param_2 = *(undefined8 *)(param_1 + 0xe8);
  param_2[1] = *(undefined8 *)(param_1 + 0xf0);
  return param_2;
}


/* [VA: 0x140383c70 | MOBILeditForensic.exe.c:560996] */
longlong * FUN_140383c70(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(*(longlong *)(param_1 + 8) + 0x90);
  *param_2 = lVar1;
  if (1 < *(int *)(lVar1 + 0x10) + 1U) {
    LOCK();
    *(int *)(lVar1 + 0x10) = *(int *)(lVar1 + 0x10) + 1;
    UNLOCK();
  }
  if (((*(byte *)(*param_2 + 0x28) & 1) == 0) && (1 < *(uint *)(*param_2 + 0x10))) {
    FUN_140382ec0(param_2);
  }
  return param_2;
}


/* [VA: 0x140383cc0 | MOBILeditForensic.exe.c:561016] */
longlong * FUN_140383cc0(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x90);
  *param_2 = lVar1;
  if (1 < *(int *)(lVar1 + 0x10) + 1U) {
    LOCK();
    *(int *)(lVar1 + 0x10) = *(int *)(lVar1 + 0x10) + 1;
    UNLOCK();
  }
  if (((*(byte *)(*param_2 + 0x28) & 1) == 0) && (1 < *(uint *)(*param_2 + 0x10))) {
    FUN_140382ec0(param_2);
  }
  return param_2;
}


/* [VA: 0x140383d10 | MOBILeditForensic.exe.c:561036] */
undefined4 FUN_140383d10(longlong param_1)

{
  return *(undefined4 *)(*(longlong *)(param_1 + 8) + 0x80);
}


/* [VA: 0x140383d30 | MOBILeditForensic.exe.c:561044] */
ulonglong FUN_140383d30(longlong *param_1,longlong *param_2,QObject *param_3,QObject param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  ulonglong uVar6;
  longlong local_38;
  longlong lStack_30;
  longlong local_28;
  longlong lStack_20;
  
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_28 = *param_2;
  lStack_20 = param_2[1];
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_38 = *param_1;
  lStack_30 = param_1[1];
  uVar6 = FUN_140383e30(&local_38,&local_28,param_3,param_4);
  plVar4 = (longlong *)param_1[1];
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
  plVar4 = (longlong *)param_2[1];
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
  return uVar6 & 0xffffffff;
}


/* [VA: 0x140383e30 | MOBILeditForensic.exe.c:561118] */
undefined8 FUN_140383e30(longlong *param_1,longlong *param_2,QObject *param_3,QObject param_4)

{
  int iVar1;
  QObject *pQVar2;
  longlong lVar3;
  longlong lVar4;
  undefined8 uVar5;
  undefined1 uVar6;
  char cVar7;
  int *piVar8;
  longlong *plVar9;
  QString *pQVar10;
  undefined2 *puVar11;
  QString *pQVar12;
  longlong lVar13;
  undefined8 *puVar14;
  QVariant *pQVar15;
  longlong *plVar16;
  char *pcVar17;
  undefined8 uVar18;
  char *pcVar19;
  QObject local_res20 [8];
  undefined4 in_stack_fffffffffffffec8;
  undefined2 uVar21;
  undefined4 uVar20;
  undefined2 uVar22;
  undefined8 *local_128;
  undefined4 local_120 [2];
  QString local_118 [8];
  QString local_110 [8];
  QString local_108 [8];
  QString *local_100;
  QString local_f8 [16];
  longlong local_e8;
  longlong *plStack_e0;
  longlong local_d8;
  longlong *plStack_d0;
  undefined4 local_c8 [4];
  undefined8 local_b8;
  undefined8 uStack_b0;
  QString local_a8 [8];
  longlong local_a0;
  longlong local_98;
  longlong *plStack_90;
  undefined8 local_78 [8];
  
  uVar21 = (undefined2)((uint)in_stack_fffffffffffffec8 >> 0x10);
  local_res20[0] = param_4;
  FUN_14037dd70(&local_98,param_1,local_res20);
  lVar13 = *param_2;
  if (plStack_90 != (longlong *)0x0) {
    LOCK();
    *(int *)(plStack_90 + 1) = (int)plStack_90[1] + 1;
    UNLOCK();
  }
  local_d8 = local_98;
  plStack_d0 = plStack_90;
  local_120[0] = 7;
  FUN_140593cf0(lVar13,local_120,&local_d8);
  FUN_14058e200(local_98,2);
  local_e8 = CONCAT44(local_e8._4_4_,*(undefined4 *)(*(longlong *)(*param_1 + 8) + 0x108));
  QString::QString((QString *)&plStack_e0,(QString *)(*(longlong *)(*param_1 + 8) + 0x110));
  lVar13 = *(longlong *)(*param_1 + 8);
  if (*(longlong *)(lVar13 + 0xf0) != 0) {
    LOCK();
    piVar8 = (int *)(*(longlong *)(lVar13 + 0xf0) + 8);
    *piVar8 = *piVar8 + 1;
    UNLOCK();
  }
  local_d8 = *(longlong *)(lVar13 + 0xe8);
  plStack_d0 = *(longlong **)(lVar13 + 0xf0);
  FUN_14039cd20(local_108,&local_d8,(int *)&local_e8,0);
  piVar8 = FUN_140bf16a0(local_98,local_120);
  if (*piVar8 == 4) {
    uVar6 = FUN_140bf1650(local_98);
    *(undefined1 *)(*(longlong *)(*param_1 + 8) + 0x28) = uVar6;
    cVar7 = FUN_140bf1650(local_98);
    lVar13 = *param_2;
    if (cVar7 == '\0') {
      plVar9 = (longlong *)QUuid::QUuid((QUuid *)&local_b8);
      lVar3 = *plVar9;
      lVar4 = plVar9[1];
      pQVar10 = (QString *)QObject::tr((char *)local_118,"%1 was successfully decrypted",0);
      puVar11 = (undefined2 *)QChar::QChar((QChar *)local_120,0x20);
      pQVar10 = (QString *)QString::arg(pQVar10,&local_128,local_108,0,CONCAT22(uVar21,*puVar11));
      pQVar2 = *(QObject **)(lVar13 + 0x30);
      local_100 = pQVar10;
      pQVar12 = (QString *)QString::QString(local_110,pQVar10);
      local_e8 = lVar3;
      plStack_e0 = (longlong *)lVar4;
      FUN_1405903e0(pQVar2,pQVar12,0,&local_e8);
      QString::~QString(pQVar10);
      pQVar10 = local_118;
    }
    else {
      plVar9 = (longlong *)QUuid::QUuid((QUuid *)&local_b8);
      lVar3 = *plVar9;
      lVar4 = plVar9[1];
      pQVar10 = (QString *)
                QObject::tr((char *)&local_128,"%1 was successfully decrypted. Password: %2",0);
      puVar11 = (undefined2 *)QChar::QChar((QChar *)local_c8,0x20);
      uVar20 = CONCAT22(uVar21,*puVar11);
      pQVar10 = (QString *)QString::arg(pQVar10,local_110,local_108,0,uVar20);
      uVar22 = (undefined2)((uint)uVar20 >> 0x10);
      puVar11 = (undefined2 *)QChar::QChar((QChar *)local_120,0x20);
      uVar21 = *puVar11;
      QString::QString(local_a8,(QString *)(*(longlong *)(*param_1 + 8) + 0x20));
      pQVar10 = (QString *)QString::arg(pQVar10,local_f8,local_a8,0,CONCAT22(uVar22,uVar21));
      pQVar2 = *(QObject **)(lVar13 + 0x30);
      local_100 = pQVar10;
      pQVar12 = (QString *)QString::QString(local_118,pQVar10);
      local_e8 = lVar3;
      plStack_e0 = (longlong *)lVar4;
      FUN_1405903e0(pQVar2,pQVar12,0,&local_e8);
      QString::~QString(pQVar10);
      QString::~QString(local_a8);
      QString::~QString(local_110);
      pQVar10 = (QString *)&local_128;
    }
    QString::~QString(pQVar10);
    QString::~QString(local_108);
    if (plStack_90 != (longlong *)0x0) {
      LOCK();
      plVar9 = plStack_90 + 1;
      lVar13 = *plVar9;
      *(int *)plVar9 = (int)*plVar9 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*plStack_90)(plStack_90);
        LOCK();
        piVar8 = (int *)((longlong)plStack_90 + 0xc);
        iVar1 = *piVar8;
        *piVar8 = *piVar8 + -1;
        UNLOCK();
        if (iVar1 == 1) {
          (**(code **)(*plStack_90 + 8))(plStack_90);
        }
      }
    }
    plVar9 = (longlong *)param_1[1];
    if (plVar9 != (longlong *)0x0) {
      LOCK();
      plVar16 = plVar9 + 1;
      lVar13 = *plVar16;
      *(int *)plVar16 = (int)*plVar16 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*plVar9)(plVar9);
        LOCK();
        piVar8 = (int *)((longlong)plVar9 + 0xc);
        iVar1 = *piVar8;
        *piVar8 = *piVar8 + -1;
        UNLOCK();
        if (iVar1 == 1) {
          (**(code **)(*plVar9 + 8))(plVar9);
        }
      }
    }
    plVar9 = (longlong *)param_2[1];
    if (plVar9 != (longlong *)0x0) {
      LOCK();
      plVar16 = plVar9 + 1;
      lVar13 = *plVar16;
      *(int *)plVar16 = (int)*plVar16 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*plVar9)(plVar9);
        LOCK();
        piVar8 = (int *)((longlong)plVar9 + 0xc);
        iVar1 = *piVar8;
        *piVar8 = *piVar8 + -1;
        UNLOCK();
        if (iVar1 == 1) {
          (**(code **)(*plVar9 + 8))(plVar9);
        }
      }
    }
    return 0;
  }
  piVar8 = FUN_140bf16a0(local_98,local_120);
  if (*piVar8 == 5) {
    param_3[0x10] = (QObject)0x1;
    (**(code **)(*(longlong *)param_3 + 0xb0))(param_3);
    FUN_1405667f0(param_3);
    lVar13 = *param_2;
    plVar9 = (longlong *)QUuid::QUuid((QUuid *)&local_b8);
    lVar3 = *plVar9;
    plVar9 = (longlong *)plVar9[1];
    pQVar10 = (QString *)QObject::tr((char *)local_118,"Decryption of %1 was canceled",0);
    puVar11 = (undefined2 *)QChar::QChar((QChar *)local_120,0x20);
    pQVar10 = (QString *)QString::arg(pQVar10,&local_128,local_108,0,CONCAT22(uVar21,*puVar11));
    pQVar2 = *(QObject **)(lVar13 + 0x30);
    local_100 = pQVar10;
    pQVar12 = (QString *)QString::QString(local_110,pQVar10);
    local_e8 = lVar3;
    plStack_e0 = plVar9;
    FUN_1405903e0(pQVar2,pQVar12,2,&local_e8);
    QString::~QString(pQVar10);
    pQVar10 = local_118;
  }
  else {
    piVar8 = FUN_140bf16a0(local_98,local_120);
    if (*piVar8 == 0x13) {
      lVar13 = *param_2;
      plVar9 = (longlong *)QUuid::QUuid((QUuid *)&local_b8);
      lVar3 = *plVar9;
      plVar9 = (longlong *)plVar9[1];
      pQVar10 = (QString *)QObject::tr((char *)local_118,"Decryption of %1 was skipped",0);
      puVar11 = (undefined2 *)QChar::QChar((QChar *)local_120,0x20);
      pQVar10 = (QString *)QString::arg(pQVar10,&local_128,local_108,0,CONCAT22(uVar21,*puVar11));
      pQVar2 = *(QObject **)(lVar13 + 0x30);
      local_100 = pQVar10;
      pQVar12 = (QString *)QString::QString(local_110,pQVar10);
      local_e8 = lVar3;
      plStack_e0 = plVar9;
      FUN_1405903e0(pQVar2,pQVar12,2,&local_e8);
      QString::~QString(pQVar10);
      QString::~QString(local_118);
      QString::~QString(local_108);
      if (plStack_90 != (longlong *)0x0) {
        LOCK();
        plVar9 = plStack_90 + 1;
        lVar13 = *plVar9;
        *(int *)plVar9 = (int)*plVar9 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*plStack_90)(plStack_90);
          LOCK();
          piVar8 = (int *)((longlong)plStack_90 + 0xc);
          iVar1 = *piVar8;
          *piVar8 = *piVar8 + -1;
          UNLOCK();
          if (iVar1 == 1) {
            (**(code **)(*plStack_90 + 8))(plStack_90);
          }
        }
      }
      goto LAB_14038442b;
    }
    piVar8 = FUN_140bf16a0(local_98,local_120);
    if (*piVar8 == 0x15) {
      QString::~QString(local_108);
      if (plStack_90 != (longlong *)0x0) {
        LOCK();
        plVar9 = plStack_90 + 1;
        lVar13 = *plVar9;
        *(int *)plVar9 = (int)*plVar9 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*plStack_90)(plStack_90);
          LOCK();
          piVar8 = (int *)((longlong)plStack_90 + 0xc);
          iVar1 = *piVar8;
          *piVar8 = *piVar8 + -1;
          UNLOCK();
          if (iVar1 == 1) {
            (**(code **)(*plStack_90 + 8))(plStack_90);
          }
        }
      }
      FUN_14014a820((longlong)param_1);
      FUN_140103bf0((longlong)param_2);
      return 6;
    }
    piVar8 = FUN_140bf16a0(local_98,local_120);
    if (*piVar8 != 6) {
      QString::QString((QString *)&local_128,"Unknown option");
      FUN_14010a2a0(local_78,(QString *)&local_128);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_78,(ThrowInfo *)&DAT_1434a1fe0);
    }
    lVar13 = FUN_1400e1f80();
    uVar21 = 0;
    pcVar19 = 
    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PasswordScheduler.cpp";
    uVar18 = 2;
    puVar14 = FUN_140565240(lVar13,&local_128,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PasswordScheduler.cpp"
                            ,0x2fc);
    pcVar17 = "Password cannot be decrypted";
    QTextStream::operator<<((QTextStream *)*puVar14,"Password cannot be decrypted");
    if (local_128 != (undefined8 *)0x0) {
      pcVar17 = (char *)0x1;
      (**(code **)*local_128)();
    }
    lVar13 = *(longlong *)(*param_1 + 8);
    if (*(longlong *)(lVar13 + 0xf0) != 0) {
      LOCK();
      piVar8 = (int *)(*(longlong *)(lVar13 + 0xf0) + 8);
      *piVar8 = *piVar8 + 1;
      UNLOCK();
    }
    local_e8 = *(longlong *)(lVar13 + 0xe8);
    plVar9 = *(longlong **)(lVar13 + 0xf0);
    plStack_e0 = plVar9;
    lVar13 = FUN_140111d50(&local_e8,pcVar17,uVar18,pcVar19);
    local_c8[0] = 0x5e;
    pQVar15 = (QVariant *)FUN_140bbcf00(lVar13,&local_b8);
    plVar16 = (longlong *)FUN_14037e050(pQVar15,local_110);
    plVar16 = FUN_14039d270(plVar16,(longlong *)&local_128);
    plStack_d0 = (longlong *)0x0;
    local_d8 = 1;
    QString::QString((QString *)&plStack_d0);
    FUN_1403877f0(plVar16,(undefined4 *)local_a8,(int *)(*(longlong *)(*param_1 + 8) + 0x108),
                  (undefined4 *)&local_d8);
    QString::~QString((QString *)&plStack_d0);
    FUN_14017eea0(&local_128);
    FUN_14017eea0((undefined8 *)local_110);
    QVariant::~QVariant((QVariant *)&local_b8);
    if (plVar9 != (longlong *)0x0) {
      LOCK();
      plVar16 = plVar9 + 1;
      lVar13 = *plVar16;
      *(int *)plVar16 = (int)*plVar16 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*plVar9)(plVar9);
        LOCK();
        piVar8 = (int *)((longlong)plVar9 + 0xc);
        iVar1 = *piVar8;
        *piVar8 = *piVar8 + -1;
        UNLOCK();
        if (iVar1 == 1) {
          (**(code **)(*plVar9 + 8))(plVar9);
        }
      }
    }
    if (*(int *)(local_a0 + 4) == 0) {
      lVar13 = *param_2;
      puVar14 = (undefined8 *)QUuid::QUuid((QUuid *)&local_e8);
      uVar18 = *puVar14;
      uVar5 = puVar14[1];
      pQVar10 = (QString *)QObject::tr((char *)local_f8,"Decryption of %1 failed",0);
      puVar11 = (undefined2 *)QChar::QChar((QChar *)local_120,0x20);
      pQVar10 = (QString *)QString::arg(pQVar10,local_118,local_108,0,CONCAT22(uVar21,*puVar11));
      pQVar2 = *(QObject **)(lVar13 + 0x30);
      local_100 = pQVar10;
      pQVar12 = (QString *)QString::QString((QString *)&local_128,pQVar10);
      local_b8 = uVar18;
      uStack_b0 = uVar5;
      FUN_1405903e0(pQVar2,pQVar12,2,&local_b8);
      QString::~QString(pQVar10);
    }
    else {
      cVar7 = FUN_140bf1650(local_98);
      if (cVar7 == '\0') {
        lVar13 = *param_2;
        puVar14 = (undefined8 *)QUuid::QUuid((QUuid *)&local_e8);
        uVar18 = *puVar14;
        uVar5 = puVar14[1];
        pQVar10 = (QString *)
                  QObject::tr((char *)local_f8,"Password for %1 is correct but decryption failed",0)
        ;
        puVar11 = (undefined2 *)QChar::QChar((QChar *)local_120,0x20);
        pQVar10 = (QString *)QString::arg(pQVar10,local_118,local_108,0,CONCAT22(uVar21,*puVar11));
        pQVar2 = *(QObject **)(lVar13 + 0x30);
        local_100 = pQVar10;
        pQVar12 = (QString *)QString::QString((QString *)&local_128,pQVar10);
        local_b8 = uVar18;
        uStack_b0 = uVar5;
        FUN_1405903e0(pQVar2,pQVar12,2,&local_b8);
        QString::~QString(pQVar10);
      }
      else {
        lVar13 = *param_2;
        puVar14 = (undefined8 *)QUuid::QUuid((QUuid *)&local_e8);
        uVar18 = *puVar14;
        uVar5 = puVar14[1];
        pQVar10 = (QString *)
                  QObject::tr((char *)local_f8,
                              "Password for %1 is correct but decryption failed: %2",0x41cde660);
        pQVar10 = (QString *)FUN_1401f5cf0(pQVar10,local_118,local_108,(QString *)&local_a0);
        pQVar2 = *(QObject **)(lVar13 + 0x30);
        local_100 = pQVar10;
        pQVar12 = (QString *)QString::QString((QString *)&local_128,pQVar10);
        local_b8 = uVar18;
        uStack_b0 = uVar5;
        FUN_1405903e0(pQVar2,pQVar12,2,&local_b8);
        QString::~QString(pQVar10);
      }
    }
    QString::~QString(local_f8);
    pQVar10 = (QString *)&local_a0;
  }
  QString::~QString(pQVar10);
  QString::~QString(local_108);
  if (plStack_90 != (longlong *)0x0) {
    LOCK();
    plVar9 = plStack_90 + 1;
    lVar13 = *plVar9;
    *(int *)plVar9 = (int)*plVar9 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      (**(code **)*plStack_90)(plStack_90);
      LOCK();
      piVar8 = (int *)((longlong)plStack_90 + 0xc);
      iVar1 = *piVar8;
      *piVar8 = *piVar8 + -1;
      UNLOCK();
      if (iVar1 == 1) {
        (**(code **)(*plStack_90 + 8))(plStack_90);
      }
    }
  }
LAB_14038442b:
  FUN_14014a820((longlong)param_1);
  FUN_140103bf0((longlong)param_2);
  return 2;
}


/* [VA: 0x1403848a0 | MOBILeditForensic.exe.c:561531] */
undefined8 FUN_1403848a0(longlong param_1,int param_2,QString *param_3)

{
  undefined8 in_RAX;
  uint7 uVar1;
  undefined8 extraout_RAX;
  QMutex *local_res20;
  
  if (param_2 == 0) {
    local_res20 = (QMutex *)(param_1 + 0x38);
    if (local_res20 != (QMutex *)0x0) {
      QMutex::lock(local_res20);
      local_res20 = (QMutex *)((ulonglong)local_res20 | 1);
    }
    QString::operator=((QString *)(param_1 + 0x20),param_3);
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *(undefined4 *)(param_1 + 0x30) = 2;
    QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x40));
    QWaitCondition::wakeAll((QWaitCondition *)(param_1 + 0x48));
    QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res20);
    in_RAX = extraout_RAX;
  }
  else {
    uVar1 = (uint7)((ulonglong)in_RAX >> 8);
    if (param_2 == 1) {
      return (ulonglong)uVar1 << 8;
    }
    if ((param_2 == 2) || (param_2 == 3)) {
      *(int *)(param_1 + 0x2c) = param_2;
      return CONCAT71(uVar1,1);
    }
  }
  return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
}


/* [VA: 0x140384990 | MOBILeditForensic.exe.c:561568] */
void FUN_140384990(longlong param_1,longlong *param_2,longlong param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong local_18;
  longlong lStack_10;
  
  lVar4 = *(longlong *)(param_1 + 8);
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *param_2;
  lStack_10 = param_2[1];
  FUN_140384a20(lVar4,&local_18,param_3);
  plVar5 = (longlong *)param_2[1];
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar5 + 1;
    lVar4 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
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
  return;
}


/* [VA: 0x140384a20 | MOBILeditForensic.exe.c:561613] */
void FUN_140384a20(longlong param_1,longlong *param_2,longlong param_3)

{
  longlong *plVar1;
  QHashData *pQVar2;
  code *pcVar3;
  int iVar4;
  uint uVar5;
  QHashData *pQVar6;
  code *this;
  char cVar7;
  int iVar8;
  QString *pQVar9;
  undefined2 *puVar10;
  undefined8 *puVar11;
  QObject *pQVar12;
  longlong *plVar13;
  longlong lVar14;
  QVariant *pQVar15;
  int *piVar16;
  QString *pQVar17;
  QArrayData **ppQVar18;
  QArrayData *pQVar19;
  QUuid *pQVar20;
  QHashData *pQVar21;
  uint uVar22;
  QObject *pQVar23;
  uint uVar24;
  QObject *pQVar25;
  undefined8 uVar26;
  QHashData *pQVar27;
  undefined4 local_res20 [2];
  QString local_198 [8];
  QString local_190 [8];
  longlong local_188;
  undefined8 uStack_180;
  undefined4 local_178;
  QMutex *local_170;
  QString *local_168 [2];
  QString local_158 [16];
  undefined8 local_148;
  longlong *plStack_140;
  longlong local_138;
  undefined8 uStack_130;
  int local_128 [2];
  QString local_120 [8];
  QUuid local_118 [64];
  QUuid local_d8 [16];
  undefined8 local_c8 [5];
  undefined8 local_a0 [5];
  undefined8 local_78 [8];
  
  pQVar25 = (QObject *)0x0;
  local_178 = 0;
  if ((*param_2 == 0) || (param_3 == 0)) {
    QString::QString((QString *)local_res20,"Servant and task are required");
    FUN_14010a2a0(local_78,(QString *)local_res20);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_78,(ThrowInfo *)&DAT_1434a1fe0);
  }
  local_128[0] = *(int *)(param_1 + 0x108);
  QString::QString(local_120,(QString *)(param_1 + 0x110));
  if (*(longlong *)(param_1 + 0xf0) != 0) {
    LOCK();
    piVar16 = (int *)(*(longlong *)(param_1 + 0xf0) + 8);
    *piVar16 = *piVar16 + 1;
    UNLOCK();
  }
  local_138 = *(longlong *)(param_1 + 0xe8);
  uStack_130 = *(undefined8 *)(param_1 + 0xf0);
  pQVar9 = (QString *)0x0;
  FUN_14039cd20(local_158,&local_138,local_128,0);
  local_188 = *param_2;
  local_168[0] = (QString *)FUN_140e361a4(0xa8);
  pQVar12 = pQVar25;
  pQVar23 = pQVar25;
  if (local_168[0] != (QString *)0x0) {
    local_170 = (QMutex *)CONCAT44(local_170._4_4_,2);
    pQVar9 = (QString *)QObject::tr((char *)local_190,"Preparing decryption for %1...",0);
    local_178 = 1;
    puVar10 = (undefined2 *)QChar::QChar((QChar *)local_res20,0x20);
    pQVar9 = (QString *)QString::arg(pQVar9,local_198,local_158,0,*puVar10);
    local_178 = 3;
    puVar11 = (undefined8 *)QUuid::QUuid(local_d8);
    pQVar12 = FUN_1401508b0((QObject *)local_168[0],puVar11,(QObject)0x1,pQVar9,(QObject)0x0,
                            (QObject)0x0,(undefined4 *)&local_170,(QObject)0x1);
    pQVar23 = (QObject *)&DAT_00000003;
  }
  iVar8 = 1;
  plVar13 = FUN_14014ff10(&local_148,pQVar12);
  uVar26 = CONCAT71((int7)((ulonglong)pQVar9 >> 8),1);
  pQVar20 = local_118;
  FUN_1405936c0(local_188,(undefined4 *)pQVar20,plVar13,'\x01');
  if (((ulonglong)pQVar23 & 2) != 0) {
    pQVar23 = (QObject *)(ulonglong)((uint)pQVar23 & 0xfffffffd);
    QString::~QString(local_198);
  }
  if (((ulonglong)pQVar23 & 1) != 0) {
    QString::~QString(local_190);
  }
  lVar14 = FUN_140111d50((longlong *)(param_1 + 0xe8),pQVar20,plVar13,uVar26);
  local_188 = CONCAT44(local_188._4_4_,*(undefined4 *)(param_1 + 0x108));
  QString::QString((QString *)&uStack_180,(QString *)(param_1 + 0x110));
  pQVar9 = (QString *)QString::QString(local_190);
  pQVar9 = FUN_14039b480((QString *)local_res20,pQVar9,(int *)&local_188);
  uVar26 = 0x10;
  puVar11 = FUN_140bba4b0(lVar14,&local_148,0x10,pQVar9);
  FUN_1401191c0((longlong *)*puVar11);
  plVar13 = plStack_140;
  if (plStack_140 != (longlong *)0x0) {
    LOCK();
    plVar1 = plStack_140 + 1;
    lVar14 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar14 == 1) {
      (**(code **)*plStack_140)(plStack_140);
      LOCK();
      piVar16 = (int *)((longlong)plVar13 + 0xc);
      iVar4 = *piVar16;
      *piVar16 = *piVar16 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*plVar13 + 8))(plVar13);
      }
    }
  }
  QString::~QString(local_190);
  plVar13 = *(longlong **)(param_1 + 0x100);
  cVar7 = (**(code **)(*plVar13 + 8))(plVar13);
  *(undefined1 *)(plVar13 + 1) = 1;
  if (cVar7 == '\0') {
    lVar14 = FUN_14014ff80(param_2);
    QString::QString((QString *)local_res20,(char *)&PTR_143021428);
    FUN_140595050(lVar14,local_118,(QString *)local_res20);
    QString::~QString((QString *)local_res20);
    QString::QString((QString *)local_res20,"Password cracker init failed");
    FUN_14010a2a0(local_c8,(QString *)local_res20);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_c8,(ThrowInfo *)&DAT_1434a1fe0);
  }
  lVar14 = FUN_140111d50((longlong *)(param_1 + 0xe8),param_3,uVar26,pQVar9);
  local_res20[0] = 0x5e;
  pQVar15 = (QVariant *)FUN_140bbcf00(lVar14,local_168);
  plVar13 = (longlong *)FUN_14037e050(pQVar15,local_198);
  plVar13 = FUN_14039d270(plVar13,(longlong *)local_190);
  uStack_180 = 0;
  local_188 = 1;
  QString::QString((QString *)&uStack_180);
  piVar16 = FUN_1403877f0(plVar13,(undefined4 *)&local_148,(int *)(param_1 + 0x108),
                          (undefined4 *)&local_188);
  iVar4 = *piVar16;
  QString::~QString((QString *)&plStack_140);
  QString::~QString((QString *)&uStack_180);
  FUN_14017eea0((undefined8 *)local_190);
  FUN_14017eea0((undefined8 *)local_198);
  QVariant::~QVariant((QVariant *)local_168);
  if (iVar4 == 2) {
    lVar14 = FUN_14014ff80(param_2);
    QString::QString((QString *)local_res20,(char *)&PTR_143021428);
    FUN_140595050(lVar14,local_118,(QString *)local_res20);
    QString::~QString((QString *)local_res20);
    QString::QString((QString *)local_res20,"Failed to decrypt with default password");
    FUN_14010a2a0(local_a0,(QString *)local_res20);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_a0,(ThrowInfo *)&DAT_1434a1fe0);
  }
  FUN_140595260(*param_2,local_118);
  if (iVar4 == 0) {
    lVar14 = *param_2;
    puVar11 = (undefined8 *)QUuid::QUuid(local_d8);
    uVar26 = *puVar11;
    plVar13 = (longlong *)puVar11[1];
    pQVar9 = (QString *)QObject::tr((char *)&local_188,"%1 was successfully decrypted",0);
    puVar10 = (undefined2 *)QChar::QChar((QChar *)local_res20,0x20);
    pQVar9 = (QString *)QString::arg(pQVar9,local_190,local_158,0,*puVar10);
    pQVar25 = *(QObject **)(lVar14 + 0x30);
    local_168[0] = pQVar9;
    pQVar17 = (QString *)QString::QString(local_198,pQVar9);
    local_148 = uVar26;
    plStack_140 = plVar13;
    FUN_1405903e0(pQVar25,pQVar17,0,&local_148);
    QString::~QString(pQVar9);
    QString::~QString((QString *)&local_188);
    goto LAB_14038505f;
  }
  cVar7 = (**(code **)(**(longlong **)(param_1 + 0x100) + 0x20))();
  if (cVar7 != '\0') {
    iVar8 = QThread::idealThreadCount();
  }
  *(int *)(param_1 + 0x80) = iVar8;
  ppQVar18 = FUN_1403cdb80();
  local_170 = (QMutex *)FUN_1403ced70();
  if (local_170 != (QMutex *)0x0) {
    QMutex::lock(local_170);
    local_170 = (QMutex *)((ulonglong)local_170 | 1);
  }
  this = shared_null_exref;
  pQVar27 = (QHashData *)(param_1 + 0x90);
  pQVar21 = *(QHashData **)pQVar27;
  *(code **)pQVar27 = shared_null_exref;
  if (*(int *)(pQVar21 + 0x10) == 0) {
LAB_140384ef4:
    QHashData::free_helper(pQVar21,(_func_void_Node_ptr *)&DAT_1401abaa0);
  }
  else if (*(int *)(pQVar21 + 0x10) != -1) {
    LOCK();
    pQVar2 = pQVar21 + 0x10;
    iVar8 = *(int *)pQVar2;
    *(int *)pQVar2 = *(int *)pQVar2 + -1;
    UNLOCK();
    if (iVar8 == 1) goto LAB_140384ef4;
  }
  if (*(int *)(this + 0x10) == 0) {
LAB_140384f1f:
    QHashData::free_helper((QHashData *)this,(_func_void_Node_ptr *)&DAT_1401abaa0);
  }
  else if (*(int *)(this + 0x10) != -1) {
    LOCK();
    pcVar3 = this + 0x10;
    iVar8 = *(int *)pcVar3;
    *(int *)pcVar3 = *(int *)pcVar3 + -1;
    UNLOCK();
    if (iVar8 == 1) goto LAB_140384f1f;
  }
  pQVar19 = *ppQVar18;
  pQVar12 = pQVar25;
  if (0 < *(int *)(pQVar19 + 4)) {
    do {
      uVar24 = (uint)pQVar25;
      if ((pQVar19 + *(longlong *)(pQVar19 + 0x10) + 0x20)[(longlong)pQVar12] == (QArrayData)0x0) {
        if (1 < *(uint *)(*(longlong *)pQVar27 + 0x10)) {
          FUN_140382ec0((longlong *)pQVar27);
        }
        pQVar2 = *(QHashData **)pQVar27;
        uVar5 = *(uint *)(pQVar2 + 0x20);
        uVar22 = uVar24 ^ *(uint *)(pQVar2 + 0x24);
        pQVar21 = pQVar27;
        if (uVar5 != 0) {
          pQVar21 = (QHashData *)
                    (*(longlong *)(pQVar2 + 8) + ((ulonglong)uVar22 % (ulonglong)uVar5) * 8);
          for (pQVar6 = *(QHashData **)pQVar21;
              (pQVar6 != pQVar2 &&
              ((uVar22 != *(uint *)(pQVar6 + 8) || (uVar24 != *(uint *)(pQVar6 + 0xc)))));
              pQVar6 = *(QHashData **)pQVar6) {
            pQVar21 = pQVar6;
          }
          if (*(QHashData **)pQVar21 != pQVar2) goto LAB_140385040;
        }
        if ((int)uVar5 <= *(int *)(pQVar2 + 0x14)) {
          QHashData::rehash(pQVar2,*(short *)(pQVar2 + 0x1e) + 1);
          pQVar2 = *(QHashData **)pQVar27;
          pQVar21 = pQVar27;
          if (*(uint *)(pQVar2 + 0x20) != 0) {
            pQVar21 = (QHashData *)
                      (*(longlong *)(pQVar2 + 8) +
                      ((ulonglong)uVar22 % (ulonglong)*(uint *)(pQVar2 + 0x20)) * 8);
            for (pQVar6 = *(QHashData **)pQVar21;
                (pQVar6 != pQVar2 &&
                ((uVar22 != *(uint *)(pQVar6 + 8) || (uVar24 != *(uint *)(pQVar6 + 0xc)))));
                pQVar6 = *(QHashData **)pQVar6) {
              pQVar21 = pQVar6;
            }
          }
        }
        puVar11 = QHashData::allocateNode(*(QHashData **)pQVar27,8);
        *puVar11 = *(undefined8 *)pQVar21;
        *(uint *)(puVar11 + 1) = uVar22;
        *(uint *)((longlong)puVar11 + 0xc) = uVar24;
        *(undefined8 **)pQVar21 = puVar11;
        *(int *)(*(longlong *)pQVar27 + 0x14) = *(int *)(*(longlong *)pQVar27 + 0x14) + 1;
      }
LAB_140385040:
      pQVar25 = (QObject *)(ulonglong)(uVar24 + 1);
      pQVar19 = *ppQVar18;
      pQVar12 = pQVar12 + 0x28;
    } while ((int)(uVar24 + 1) < *(int *)(pQVar19 + 4));
  }
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_170);
LAB_14038505f:
  QString::~QString(local_158);
  FUN_140103bf0((longlong)param_2);
  return;
}


/* [VA: 0x1403851f0 | MOBILeditForensic.exe.c:561900] */
void FUN_1403851f0(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  bool bVar5;
  undefined1 uVar6;
  longlong *plVar7;
  undefined **local_a8;
  undefined8 local_a0;
  undefined ***local_70;
  undefined1 local_68 [64];
  
  plVar1 = (longlong *)(param_1 + 8);
  bVar5 = FUN_140380590(*plVar1);
  if (!bVar5) {
    plVar1 = (longlong *)*plVar1;
    (**(code **)(*plVar1 + 8))(plVar1,1,0,0,plVar1 + 2);
    return;
  }
  lVar2 = *plVar1;
  local_a8 = std::_Func_impl_no_alloc<>::vftable;
  local_a0 = *(undefined8 *)(param_1 + 0x18);
  local_70 = &local_a8;
  plVar7 = (longlong *)FUN_140380290((longlong)local_68,(longlong *)&local_a8);
  lVar3 = *plVar1;
  Concurrency::details::_TaskEventLogger::_LogWorkItemStarted((_TaskEventLogger *)(lVar3 + 0x160));
  if ((longlong *)plVar7[7] != (longlong *)0x0) {
    uVar6 = (**(code **)(*(longlong *)plVar7[7] + 0x10))();
    Concurrency::details::_TaskEventLogger::_LogWorkItemCompleted
              ((_TaskEventLogger *)(lVar3 + 0x160));
    plVar4 = (longlong *)plVar7[7];
    if (plVar4 != (longlong *)0x0) {
      (**(code **)(*plVar4 + 0x20))(plVar4,plVar4 != plVar7);
      plVar7[7] = 0;
    }
    FUN_14037fe20(lVar2,uVar6);
    Concurrency::details::_TaskEventLogger::_LogTaskExecutionCompleted
              ((_TaskEventLogger *)(*plVar1 + 0x160));
    return;
  }
                    // WARNING: Subroutine does not return
  std::_Xbad_function_call();
}


/* [VA: 0x140385320 | MOBILeditForensic.exe.c:561949] */
void FUN_140385320(longlong param_1)

{
  longlong *plVar1;
  longlong lVar2;
  longlong lVar3;
  longlong *plVar4;
  bool bVar5;
  undefined1 uVar6;
  longlong *plVar7;
  undefined **local_a8;
  undefined8 local_a0;
  undefined ***local_70;
  undefined1 local_68 [64];
  
  plVar1 = (longlong *)(param_1 + 8);
  bVar5 = FUN_140380590(*plVar1);
  if (!bVar5) {
    plVar1 = (longlong *)*plVar1;
    (**(code **)(*plVar1 + 8))(plVar1,1,0,0,plVar1 + 2);
    return;
  }
  lVar2 = *plVar1;
  local_a8 = std::_Func_impl_no_alloc<>::vftable;
  local_a0 = *(undefined8 *)(param_1 + 0x18);
  local_70 = &local_a8;
  plVar7 = (longlong *)FUN_140380290((longlong)local_68,(longlong *)&local_a8);
  lVar3 = *plVar1;
  Concurrency::details::_TaskEventLogger::_LogWorkItemStarted((_TaskEventLogger *)(lVar3 + 0x160));
  if ((longlong *)plVar7[7] != (longlong *)0x0) {
    uVar6 = (**(code **)(*(longlong *)plVar7[7] + 0x10))();
    Concurrency::details::_TaskEventLogger::_LogWorkItemCompleted
              ((_TaskEventLogger *)(lVar3 + 0x160));
    plVar4 = (longlong *)plVar7[7];
    if (plVar4 != (longlong *)0x0) {
      (**(code **)(*plVar4 + 0x20))(plVar4,plVar4 != plVar7);
      plVar7[7] = 0;
    }
    FUN_14037fe20(lVar2,uVar6);
    Concurrency::details::_TaskEventLogger::_LogTaskExecutionCompleted
              ((_TaskEventLogger *)(*plVar1 + 0x160));
    return;
  }
                    // WARNING: Subroutine does not return
  std::_Xbad_function_call();
}


/* [VA: 0x140385450 | MOBILeditForensic.exe.c:561998] */
undefined1 FUN_140385450(longlong param_1)

{
  return *(undefined1 *)(*(longlong *)(*(longlong *)(param_1 + 8) + 0x100) + 0x18);
}


/* [VA: 0x140385470 | MOBILeditForensic.exe.c:562006] */
undefined1 FUN_140385470(longlong param_1)

{
  return *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x18);
}


/* [VA: 0x140385490 | MOBILeditForensic.exe.c:562014] */
undefined8 * FUN_140385490(undefined8 param_1,undefined8 *param_2,int param_3)

{
  char *pcVar1;
  size_t sVar2;
  
  if (param_3 == 1) {
    pcVar1 = "broken promise";
  }
  else if (param_3 == 2) {
    pcVar1 = "future already retrieved";
  }
  else if (param_3 == 3) {
    pcVar1 = "promise already satisfied";
  }
  else {
    if (param_3 != 4) {
      pcVar1 = std::_Syserror_map(param_3);
      sVar2 = 0xffffffffffffffff;
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0;
      do {
        sVar2 = sVar2 + 1;
      } while (pcVar1[sVar2] != '\0');
      goto LAB_140385529;
    }
    pcVar1 = "no state";
  }
  sVar2 = 0xffffffffffffffff;
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  param_2[3] = 0;
  do {
    sVar2 = sVar2 + 1;
  } while (pcVar1[sVar2] != '\0');
LAB_140385529:
  FUN_1400ff800(param_2,pcVar1,sVar2);
  return param_2;
}


/* [VA: 0x140385540 | MOBILeditForensic.exe.c:562059] */
char * FUN_140385540(void)

{
  return "future";
}


/* [VA: 0x140385550 | MOBILeditForensic.exe.c:562067] */
QString * FUN_140385550(longlong param_1,QString *param_2)

{
  FUN_140385570(*(longlong *)(param_1 + 8),param_2);
  return param_2;
}


/* [VA: 0x140385570 | MOBILeditForensic.exe.c:562076] */
QString * FUN_140385570(longlong param_1,QString *param_2)

{
  undefined2 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  bool bVar6;
  QString *pQVar7;
  undefined2 *puVar8;
  QChar *pQVar9;
  QString *pQVar10;
  Data *pDVar11;
  QString local_res8 [16];
  QChar local_res18 [8];
  QStringList local_res20 [8];
  undefined4 in_stack_ffffffffffffff88;
  undefined2 uVar12;
  Data *local_60;
  QStringList local_58 [8];
  QTypedArrayData<> *local_50;
  QString local_48 [8];
  QString local_40 [8];
  
  uVar12 = (undefined2)((uint)in_stack_ffffffffffffff88 >> 0x10);
  lVar5 = *(longlong *)(param_1 + 0x100);
  uVar2 = *(uint *)(lVar5 + 0xc);
  iVar3 = *(int *)(lVar5 + 0x14);
  if ((uVar2 == 0) && (iVar3 == 0)) {
    QString::QString(param_2);
    return param_2;
  }
  local_60 = (Data *)shared_null_exref;
  iVar4 = *(int *)(lVar5 + 0x10);
  if (iVar3 == 0x60000) {
    if (uVar2 != 0) goto LAB_1403856bd;
    pQVar7 = (QString *)QObject::tr((char *)local_res8,"Complex password",0);
    FUN_14010cec0((QListData *)&local_60,pQVar7);
  }
  else if (iVar3 == 0x50000) {
    pQVar7 = (QString *)
             QObject::tr((char *)local_res8,
                         "Password containing both numeric and alphabetic (or other symbol) characters"
                         ,0);
    FUN_14010cec0((QListData *)&local_60,pQVar7);
  }
  else if (iVar3 == 0x40000) {
    pQVar7 = (QString *)QObject::tr((char *)local_res8,"Password",0);
    FUN_14010cec0((QListData *)&local_60,pQVar7);
  }
  else if (iVar3 == 0x30000) {
    pQVar7 = (QString *)
             QObject::tr((char *)local_res8,"PIN with no repeating or ordered sequences",0);
    FUN_14010cec0((QListData *)&local_60,pQVar7);
  }
  else {
    if (iVar3 != 0x20000) goto LAB_1403856bd;
    pQVar7 = (QString *)QObject::tr((char *)local_res8,"PIN",0);
    FUN_14010cec0((QListData *)&local_60,pQVar7);
  }
  QString::~QString(local_res8);
LAB_1403856bd:
  bVar6 = QListData::isEmpty((QListData *)&local_60);
  if (bVar6) {
    if ((uVar2 & 4) != 0) {
      pQVar7 = (QString *)QObject::tr((char *)local_res8,"Pattern",0x4190d038);
      FUN_14010cec0((QListData *)&local_60,pQVar7);
      QString::~QString(local_res8);
    }
    if ((uVar2 & 1) != 0) {
      pQVar7 = (QString *)QObject::tr((char *)local_res8,"Password",0);
      FUN_14010cec0((QListData *)&local_60,pQVar7);
      QString::~QString(local_res8);
    }
    if ((uVar2 & 2) != 0) {
      pQVar7 = (QString *)QObject::tr((char *)local_res8,"PIN",0);
      FUN_14010cec0((QListData *)&local_60,pQVar7);
      QString::~QString(local_res8);
    }
  }
  bVar6 = QListData::isEmpty((QListData *)&local_60);
  if ((bVar6) && (iVar3 == 0x10000)) {
    pQVar7 = (QString *)QObject::tr((char *)local_res8,"Pattern",0x4190d038);
    FUN_14010cec0((QListData *)&local_60,pQVar7);
    QString::~QString(local_res8);
  }
  if (iVar4 == 0) {
    pQVar7 = (QString *)QObject::tr((char *)local_40,"Expecting: %1",0x41cde550);
    puVar8 = (undefined2 *)QChar::QChar((QChar *)local_res8,0x20);
    uVar1 = *puVar8;
    local_50 = QString::fromAscii_helper(", ",2);
    pQVar9 = QString::constData((QString *)&local_50);
    QtPrivate::QStringList_join(local_res20,(QChar *)&local_60,(int)pQVar9);
    QString::arg(pQVar7,param_2,local_res20,0,CONCAT22(uVar12,uVar1));
    QString::~QString((QString *)local_res20);
    QString::~QString((QString *)&local_50);
    QString::~QString(local_40);
    pDVar11 = local_60;
    if (*(int *)local_60 != 0) {
      if (*(int *)local_60 == -1) {
        return param_2;
      }
      LOCK();
      iVar3 = *(int *)local_60;
      *(int *)local_60 = *(int *)local_60 + -1;
      UNLOCK();
      if (iVar3 != 1) {
        return param_2;
      }
    }
    pQVar7 = (QString *)(local_60 + ((longlong)*(int *)(local_60 + 8) + 2) * 8);
    pQVar10 = (QString *)(local_60 + ((longlong)*(int *)(local_60 + 0xc) + 2) * 8);
    while (pQVar10 != pQVar7) {
      pQVar10 = pQVar10 + -8;
      QString::~QString(pQVar10);
    }
  }
  else {
    pQVar7 = (QString *)QObject::tr((char *)local_40,"Expecting: %1 (%2 characters)",0x41cde550);
    puVar8 = (undefined2 *)QChar::QChar((QChar *)local_res8,0x20);
    uVar1 = *puVar8;
    local_50 = QString::fromAscii_helper(", ",2);
    pQVar9 = QString::constData((QString *)&local_50);
    QtPrivate::QStringList_join(local_58,(QChar *)&local_60,(int)pQVar9);
    pQVar7 = (QString *)QString::arg(pQVar7,local_48,local_58,0,CONCAT22(uVar12,uVar1));
    puVar8 = (undefined2 *)QChar::QChar(local_res18,0x20);
    QString::arg(pQVar7,param_2,iVar4,0,10,*puVar8);
    QString::~QString(local_48);
    QString::~QString((QString *)local_58);
    QString::~QString((QString *)&local_50);
    QString::~QString(local_40);
    pDVar11 = local_60;
    if (*(int *)local_60 != 0) {
      if (*(int *)local_60 == -1) {
        return param_2;
      }
      LOCK();
      iVar3 = *(int *)local_60;
      *(int *)local_60 = *(int *)local_60 + -1;
      UNLOCK();
      if (iVar3 != 1) {
        return param_2;
      }
    }
    pQVar7 = (QString *)(local_60 + ((longlong)*(int *)(local_60 + 8) + 2) * 8);
    pQVar10 = (QString *)(local_60 + ((longlong)*(int *)(local_60 + 0xc) + 2) * 8);
    while (pQVar10 != pQVar7) {
      pQVar10 = pQVar10 + -8;
      QString::~QString(pQVar10);
    }
  }
  QListData::dispose(pDVar11);
  return param_2;
}


/* [VA: 0x140385a00 | MOBILeditForensic.exe.c:562234] */
void FUN_140385a00(longlong *param_1,int param_2,undefined4 param_3)

{
  void *_Src;
  int iVar1;
  longlong lVar2;
  int *piVar3;
  QArrayData *pQVar4;
  
  pQVar4 = QArrayData::allocate(8,8,(longlong)param_2,param_3);
  if (pQVar4 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar4 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar2 = *param_1;
  _Src = (void *)(*(longlong *)(lVar2 + 0x10) + lVar2);
  memcpy(pQVar4 + *(longlong *)(pQVar4 + 0x10),_Src,
         (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2) - (longlong)_Src
         & 0xfffffffffffffff8);
  *(uint *)(pQVar4 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar4 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar3 = (int *)*param_1;
  if (*piVar3 != 0) {
    if (*piVar3 == -1) goto LAB_140385aad;
    LOCK();
    iVar1 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140385aad;
  }
  QArrayData::deallocate((QArrayData *)*param_1,8,8);
LAB_140385aad:
  *param_1 = (longlong)pQVar4;
  return;
}


/* [VA: 0x140385ac0 | MOBILeditForensic.exe.c:562272] */
void FUN_140385ac0(longlong *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  int *piVar4;
  QArrayData *pQVar5;
  QArrayData *pQVar6;
  QArrayData *pQVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  QArrayData *pQVar10;
  undefined8 *puVar11;
  
  uVar2 = *(uint *)*param_1;
  pQVar6 = QArrayData::allocate(0x28,8,(longlong)param_2,param_3);
  if (pQVar6 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar6 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar3 = *param_1;
  puVar8 = (undefined8 *)(*(longlong *)(lVar3 + 0x10) + lVar3);
  puVar11 = (undefined8 *)
            (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 0x28 + lVar3);
  pQVar10 = pQVar6 + *(longlong *)(pQVar6 + 0x10);
  if (puVar8 != puVar11) {
    if (uVar2 < 2) {
      do {
        puVar9 = puVar8 + 5;
        *(undefined8 *)pQVar10 = *puVar8;
        *puVar8 = 0;
        *(undefined8 *)(pQVar10 + 8) = puVar8[1];
        pQVar10[0x10] = *(QArrayData *)(puVar8 + 2);
        puVar8[1] = 0;
        *(undefined1 *)(puVar8 + 2) = 0;
        QString::QString((QString *)(pQVar10 + 0x18),(QString *)(puVar8 + 3));
        pQVar10[0x20] = *(QArrayData *)(puVar8 + 4);
        puVar8 = puVar9;
        pQVar10 = pQVar10 + 0x28;
      } while (puVar9 != puVar11);
    }
    else {
      do {
        puVar9 = puVar8 + 5;
        *(undefined8 *)pQVar10 = *puVar8;
        lVar3 = puVar8[1];
        *(longlong *)(pQVar10 + 8) = lVar3;
        pQVar10[0x10] = (QArrayData)0x1;
        if (lVar3 != 0) {
          clRetainDevice();
        }
        QString::QString((QString *)(pQVar10 + 0x18),(QString *)(puVar8 + 3));
        pQVar10[0x20] = *(QArrayData *)(puVar8 + 4);
        puVar8 = puVar9;
        pQVar10 = pQVar10 + 0x28;
      } while (puVar9 != puVar11);
    }
  }
  *(uint *)(pQVar6 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar6 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar4 = (int *)*param_1;
  if (*piVar4 != 0) {
    if (*piVar4 == -1) goto LAB_140385c8e;
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140385c8e;
  }
  pQVar10 = (QArrayData *)*param_1;
  lVar3 = *(longlong *)(pQVar10 + 0x10);
  iVar1 = *(int *)(pQVar10 + 4);
  pQVar7 = pQVar10 + lVar3;
  while (pQVar5 = pQVar7, pQVar5 != pQVar10 + lVar3 + (longlong)iVar1 * 0x28) {
    pQVar7 = pQVar5 + 0x28;
    QString::~QString((QString *)(pQVar5 + 0x18));
    if ((*(longlong *)(pQVar5 + 8) != 0) && (pQVar5[0x10] != (QArrayData)0x0)) {
      clReleaseDevice();
    }
  }
  QArrayData::deallocate(pQVar10,0x28,8);
LAB_140385c8e:
  *param_1 = (longlong)pQVar6;
  return;
}


/* [VA: 0x140385cb0 | MOBILeditForensic.exe.c:562361] */
void FUN_140385cb0(longlong *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  int *piVar4;
  QArrayData *pQVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  QArrayData *pQVar8;
  undefined8 *puVar9;
  
  uVar2 = *(uint *)*param_1;
  pQVar5 = QArrayData::allocate(0x10,8,(longlong)param_2,param_3);
  if (pQVar5 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar5 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar3 = *param_1;
  puVar6 = (undefined8 *)(*(longlong *)(lVar3 + 0x10) + lVar3);
  puVar9 = (undefined8 *)
           ((longlong)*(int *)(lVar3 + 4) * 0x10 + *(longlong *)(lVar3 + 0x10) + lVar3);
  pQVar8 = pQVar5 + *(longlong *)(pQVar5 + 0x10);
  if (puVar6 != puVar9) {
    if (uVar2 < 2) {
      do {
        puVar7 = puVar6 + 2;
        *(undefined8 *)pQVar8 = 0;
        *(undefined8 *)(pQVar8 + 8) = 0;
        *(undefined8 *)pQVar8 = *puVar6;
        *(undefined8 *)(pQVar8 + 8) = puVar6[1];
        *puVar6 = 0;
        puVar6[1] = 0;
        puVar6 = puVar7;
        pQVar8 = pQVar8 + 0x10;
      } while (puVar7 != puVar9);
    }
    else {
      do {
        puVar7 = puVar6 + 2;
        *(undefined8 *)pQVar8 = 0;
        *(undefined8 *)(pQVar8 + 8) = 0;
        if (puVar6[1] != 0) {
          LOCK();
          piVar4 = (int *)(puVar6[1] + 8);
          *piVar4 = *piVar4 + 1;
          UNLOCK();
        }
        *(undefined8 *)pQVar8 = *puVar6;
        *(undefined8 *)(pQVar8 + 8) = puVar6[1];
        puVar6 = puVar7;
        pQVar8 = pQVar8 + 0x10;
      } while (puVar7 != puVar9);
    }
  }
  *(uint *)(pQVar5 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar5 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar4 = (int *)*param_1;
  if (*piVar4 != 0) {
    if (*piVar4 == -1) goto LAB_140385e1f;
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140385e1f;
  }
  pQVar8 = (QArrayData *)*param_1;
  FUN_140382de0(param_1,(longlong)(pQVar8 + *(longlong *)(pQVar8 + 0x10)),
                (longlong)
                (pQVar8 + (longlong)*(int *)(pQVar8 + 4) * 0x10 + *(longlong *)(pQVar8 + 0x10)));
  QArrayData::deallocate(pQVar8,0x10,8);
LAB_140385e1f:
  *param_1 = (longlong)pQVar5;
  return;
}


/* [VA: 0x140385e30 | MOBILeditForensic.exe.c:562440] */
ulonglong FUN_140385e30(undefined8 *param_1,longlong *param_2,QObject *param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  ulonglong uVar6;
  longlong local_38;
  longlong lStack_30;
  longlong *local_28;
  undefined8 uStack_20;
  
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_38 = *param_2;
  lStack_30 = param_2[1];
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_28 = (longlong *)*param_1;
  uStack_20 = param_1[1];
  uVar6 = FUN_140385f30(&local_28,&local_38,param_3,param_4);
  plVar4 = (longlong *)param_1[1];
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
  plVar4 = (longlong *)param_2[1];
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
  return uVar6 & 0xff;
}


/* [VA: 0x140385f30 | MOBILeditForensic.exe.c:562514] */
ulonglong FUN_140385f30(longlong **param_1,longlong *param_2,QObject *param_3,undefined8 param_4)

{
  longlong *plVar1;
  int iVar2;
  QString *pQVar3;
  longlong *plVar4;
  bool bVar5;
  QMapDataBase *this;
  int iVar6;
  longlong lVar7;
  longlong *plVar8;
  undefined8 uVar9;
  QVariant *pQVar10;
  int *piVar11;
  ulonglong uVar12;
  bool bVar13;
  QObject *pQVar14;
  TypeDescriptor *pTVar15;
  undefined8 uVar16;
  longlong **local_res20;
  longlong *local_168;
  longlong *plStack_160;
  QMapDataBase *local_158;
  undefined8 local_150;
  longlong local_148;
  longlong *plStack_140;
  longlong local_138;
  longlong *plStack_130;
  undefined1 local_128 [8];
  longlong *plStack_120;
  longlong *local_118;
  longlong *plStack_110;
  longlong local_108;
  longlong *local_100;
  undefined4 local_d8 [2];
  QString local_d0 [8];
  QVariant local_c8 [16];
  undefined8 local_b8 [5];
  undefined8 local_90 [5];
  undefined8 local_68 [6];
  
  bVar13 = false;
  local_res20 = (longlong **)((ulonglong)local_res20 & 0xffffffff00000000);
  lVar7 = FUN_140111d50((longlong *)((*param_1)[1] + 0xe8),param_2,param_3,param_4);
  pTVar15 = &qunlocking::CPhysicalImageSource::RTTI_Type_Descriptor;
  lVar7 = __RTDynamicCast(lVar7,0,&qsources::CSource::RTTI_Type_Descriptor,
                          &qunlocking::CPhysicalImageSource::RTTI_Type_Descriptor,0);
  if (lVar7 != 0) {
    lVar7 = FUN_140128a30();
    plVar8 = FUN_14053c880(lVar7,&local_108);
    bVar13 = true;
    local_res20 = (longlong **)CONCAT44(local_res20._4_4_,1);
    uVar9 = FUN_140541250(plVar8,0x1f);
    if ((char)uVar9 == '\0') {
      bVar5 = true;
      goto LAB_140385fcd;
    }
  }
  bVar5 = false;
LAB_140385fcd:
  plVar8 = local_100;
  if ((bVar13) && (local_100 != (longlong *)0x0)) {
    LOCK();
    plVar4 = local_100 + 1;
    lVar7 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*local_100)(local_100);
      LOCK();
      piVar11 = (int *)((longlong)plVar8 + 0xc);
      iVar6 = *piVar11;
      *piVar11 = *piVar11 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar8 + 8))(plVar8);
      }
    }
  }
  if (bVar5) {
    QString::QString((QString *)&local_res20,"Invalid license");
    FUN_14010a2a0(local_b8,(QString *)&local_res20);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_b8,(ThrowInfo *)&DAT_1434a1fe0);
  }
  if ((*param_2 == 0) || (param_3 == (QObject *)0x0)) {
    QString::QString((QString *)&local_res20,"Missing servant or parentTask");
    FUN_14010a2a0(local_68,(QString *)&local_res20);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_68,(ThrowInfo *)&DAT_1434a1fe0);
  }
  plVar8 = *param_1;
  if (param_2[1] != 0) {
    LOCK();
    piVar11 = (int *)(param_2[1] + 8);
    *piVar11 = *piVar11 + 1;
    UNLOCK();
  }
  local_168 = (longlong *)*param_2;
  plStack_160 = (longlong *)param_2[1];
  local_res20 = &local_168;
  lVar7 = plVar8[1];
  if (plStack_160 != (longlong *)0x0) {
    LOCK();
    *(int *)(plStack_160 + 1) = (int)plStack_160[1] + 1;
    UNLOCK();
  }
  plVar8 = (longlong *)local_128;
  pQVar14 = param_3;
  local_128 = (undefined1  [8])local_168;
  plStack_120 = plStack_160;
  FUN_140384a20(lVar7,plVar8,(longlong)param_3);
  plVar4 = plStack_160;
  if (plStack_160 != (longlong *)0x0) {
    LOCK();
    plVar1 = plStack_160 + 1;
    lVar7 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plStack_160)(plStack_160);
      LOCK();
      piVar11 = (int *)((longlong)plVar4 + 0xc);
      iVar6 = *piVar11;
      *piVar11 = *piVar11 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  local_res20 = param_1;
  iVar6 = FUN_14037f040(&local_res20,plVar8,pQVar14,pTVar15);
  do {
    if (iVar6 != 1) {
      FUN_14014a820((longlong)param_1);
      FUN_140103bf0((longlong)param_2);
      return (ulonglong)(iVar6 == 0);
    }
    if (param_2[1] != 0) {
      LOCK();
      piVar11 = (int *)(param_2[1] + 8);
      *piVar11 = *piVar11 + 1;
      UNLOCK();
    }
    local_148 = *param_2;
    plStack_140 = (longlong *)param_2[1];
    if (param_1[1] != (longlong *)0x0) {
      LOCK();
      plVar8 = param_1[1] + 1;
      *(int *)plVar8 = (int)*plVar8 + 1;
      UNLOCK();
    }
    local_118 = *param_1;
    plStack_110 = param_1[1];
    uVar16 = CONCAT71((int7)((ulonglong)pTVar15 >> 8),1);
    plVar8 = &local_148;
    pQVar14 = param_3;
    uVar9 = FUN_140383e30((longlong *)&local_118,plVar8,param_3,(QObject)0x1);
    if ((int)uVar9 == 6) {
      plVar8 = *param_1;
      if (param_2[1] != 0) {
        LOCK();
        piVar11 = (int *)(param_2[1] + 8);
        *piVar11 = *piVar11 + 1;
        UNLOCK();
      }
      local_148 = *param_2;
      plStack_140 = (longlong *)param_2[1];
      local_168 = &local_148;
      pQVar3 = (QString *)plVar8[1];
      if (plStack_140 != (longlong *)0x0) {
        LOCK();
        *(int *)(plStack_140 + 1) = (int)plStack_140[1] + 1;
        UNLOCK();
      }
      plVar8 = &local_138;
      pQVar14 = param_3;
      local_138 = local_148;
      plStack_130 = plStack_140;
      FUN_140381040(pQVar3,plVar8,(void **)param_3);
      plVar4 = plStack_140;
      if (plStack_140 != (longlong *)0x0) {
        LOCK();
        plVar1 = plStack_140 + 1;
        lVar7 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)*plStack_140)(plStack_140);
          LOCK();
          piVar11 = (int *)((longlong)plVar4 + 0xc);
          iVar6 = *piVar11;
          *piVar11 = *piVar11 + -1;
          UNLOCK();
          if (iVar6 == 1) {
            (**(code **)(*plVar4 + 8))(plVar4);
          }
        }
      }
    }
    if (param_3[0x10] != (QObject)0x0) break;
    if ((int)uVar9 == 2) {
      QString::QString((QString *)&local_res20,"Scheduler failed");
      FUN_14010a2a0(local_90,(QString *)&local_res20);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_90,(ThrowInfo *)&DAT_1434a1fe0);
    }
    lVar7 = (*param_1)[1];
    if (*(longlong *)(lVar7 + 0xf0) != 0) {
      LOCK();
      piVar11 = (int *)(*(longlong *)(lVar7 + 0xf0) + 8);
      *piVar11 = *piVar11 + 1;
      UNLOCK();
    }
    local_108 = *(longlong *)(lVar7 + 0xe8);
    plVar4 = *(longlong **)(lVar7 + 0xf0);
    local_100 = plVar4;
    lVar7 = FUN_140111d50(&local_108,plVar8,pQVar14,uVar16);
    local_res20 = (longlong **)CONCAT44(local_res20._4_4_,0x5e);
    pQVar10 = (QVariant *)FUN_140bbcf00(lVar7,local_c8);
    plVar8 = (longlong *)FUN_14037e050(pQVar10,(undefined *)&local_150);
    plVar8 = FUN_14039d270(plVar8,(longlong *)&local_158);
    plStack_120 = (longlong *)0x0;
    local_128 = (undefined1  [8])0x1;
    QString::QString((QString *)&plStack_120);
    pTVar15 = (TypeDescriptor *)local_128;
    piVar11 = FUN_1403877f0(plVar8,local_d8,(int *)((*param_1)[1] + 0x108),(undefined4 *)pTVar15);
    iVar6 = *piVar11;
    QString::~QString(local_d0);
    QString::~QString((QString *)&plStack_120);
    this = local_158;
    if (*(int *)local_158 == 0) {
LAB_14038630e:
      lVar7 = *(longlong *)(local_158 + 0x10);
      if (lVar7 != 0) {
        QString::~QString((QString *)(lVar7 + 0x20));
        QString::~QString((QString *)(lVar7 + 0x30));
        if (*(longlong *)(lVar7 + 8) != 0) {
          FUN_140188470(*(longlong *)(lVar7 + 8));
        }
        if (*(longlong *)(lVar7 + 0x10) != 0) {
          FUN_140188470(*(longlong *)(lVar7 + 0x10));
        }
        QMapDataBase::freeTree(this,*(QMapNodeBase **)(this + 0x10),8);
      }
      QMapDataBase::freeData(this);
    }
    else if (*(int *)local_158 != -1) {
      LOCK();
      *(int *)local_158 = *(int *)local_158 + -1;
      UNLOCK();
      if (*(int *)local_158 == 0) goto LAB_14038630e;
    }
    FUN_14017eea0(&local_150);
    QVariant::~QVariant(local_c8);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar8 = plVar4 + 1;
      lVar7 = *plVar8;
      *(int *)plVar8 = (int)*plVar8 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar11 = (int *)((longlong)plVar4 + 0xc);
        iVar2 = *piVar11;
        *piVar11 = *piVar11 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
  } while (iVar6 != 2);
  FUN_14014a820((longlong)param_1);
  uVar12 = FUN_140103bf0((longlong)param_2);
  return uVar12 & 0xffffffffffffff00;
}


/* [VA: 0x1403864d0 | MOBILeditForensic.exe.c:562797] */
void FUN_1403864d0(longlong param_1,QJsonArray *param_2)

{
  FUN_1403864e0(*(longlong *)(param_1 + 8),param_2);
  return;
}


/* [VA: 0x1403864e0 | MOBILeditForensic.exe.c:562806] */
void FUN_1403864e0(longlong param_1,QJsonArray *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  longlong *plVar7;
  QArrayData *pQVar8;
  QArrayData *pQVar9;
  QArrayData *local_res18;
  
  plVar7 = FUN_1403c12e0((longlong *)&local_res18,param_2);
  lVar5 = *plVar7;
  pQVar8 = QArrayData::sharedNull();
  *plVar7 = (longlong)pQVar8;
  pQVar8 = *(QArrayData **)(param_1 + 0xf8);
  *(longlong *)(param_1 + 0xf8) = lVar5;
  if (*(int *)pQVar8 != 0) {
    if (*(int *)pQVar8 == -1) goto LAB_1403865a6;
    LOCK();
    iVar3 = *(int *)pQVar8;
    *(int *)pQVar8 = *(int *)pQVar8 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403865a6;
  }
  lVar5 = *(longlong *)(pQVar8 + 0x10);
  iVar3 = *(int *)(pQVar8 + 4);
  pQVar9 = pQVar8 + lVar5;
  while (pQVar9 != pQVar8 + (longlong)iVar3 * 0x10 + lVar5) {
    plVar7 = *(longlong **)(pQVar9 + 8);
    pQVar9 = pQVar9 + 0x10;
    if (plVar7 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar7 + 1;
      lVar6 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar6 == 1) {
        (**(code **)*plVar7)(plVar7);
        LOCK();
        piVar2 = (int *)((longlong)plVar7 + 0xc);
        iVar4 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plVar7 + 8))(plVar7);
        }
      }
    }
  }
  QArrayData::deallocate(pQVar8,0x10,8);
LAB_1403865a6:
  if (*(int *)local_res18 != 0) {
    if (*(int *)local_res18 == -1) {
      return;
    }
    LOCK();
    iVar3 = *(int *)local_res18;
    *(int *)local_res18 = *(int *)local_res18 + -1;
    UNLOCK();
    if (iVar3 != 1) {
      return;
    }
  }
  lVar5 = *(longlong *)(local_res18 + 0x10);
  iVar3 = *(int *)(local_res18 + 4);
  pQVar8 = local_res18 + lVar5;
  while (pQVar8 != local_res18 + (longlong)iVar3 * 0x10 + lVar5) {
    plVar7 = *(longlong **)(pQVar8 + 8);
    pQVar8 = pQVar8 + 0x10;
    if (plVar7 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar7 + 1;
      lVar6 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar6 == 1) {
        (**(code **)*plVar7)(plVar7);
        LOCK();
        piVar2 = (int *)((longlong)plVar7 + 0xc);
        iVar4 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plVar7 + 8))(plVar7);
        }
      }
    }
  }
  QArrayData::deallocate(local_res18,0x10,8);
  return;
}


/* [VA: 0x140386670 | MOBILeditForensic.exe.c:562904] */
void FUN_140386670(longlong param_1,undefined1 param_2)

{
  *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x18) = param_2;
  return;
}


/* [VA: 0x140386690 | MOBILeditForensic.exe.c:562913] */
void FUN_140386690(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 local_18;
  undefined8 uStack_10;
  
  lVar4 = *(longlong *)(param_1 + 8);
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *param_2;
  uStack_10 = param_2[1];
  FUN_140386720(lVar4,&local_18,param_3,param_4);
  plVar5 = (longlong *)param_2[1];
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar5 + 1;
    lVar4 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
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
  return;
}


/* [VA: 0x140386720 | MOBILeditForensic.exe.c:562958] */
void FUN_140386720(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  longlong lVar6;
  QVariant *this;
  int *piVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  undefined8 uVar12;
  TypeDescriptor *pTVar13;
  TypeDescriptor *pTVar14;
  undefined8 *local_res8;
  undefined8 *local_res10;
  undefined4 local_res18;
  longlong *local_e8;
  longlong *plStack_e0;
  longlong *local_d8;
  longlong *local_d0;
  undefined4 local_c8 [2];
  QString local_c0 [40];
  undefined8 local_98 [5];
  undefined8 local_70 [7];
  
  plVar9 = (longlong *)0x0;
  if (param_2[1] != 0) {
    LOCK();
    piVar7 = (int *)(param_2[1] + 8);
    *piVar7 = *piVar7 + 1;
    UNLOCK();
  }
  uVar12 = param_2[1];
  *(undefined8 *)(param_1 + 0xe8) = *param_2;
  plVar4 = *(longlong **)(param_1 + 0xf0);
  *(undefined8 *)(param_1 + 0xf0) = uVar12;
  puVar8 = param_2;
  local_res10 = param_2;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar11 = plVar4 + 1;
    lVar5 = *plVar11;
    *(int *)plVar11 = (int)*plVar11 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar7 = (int *)((longlong)plVar4 + 0xc);
      iVar2 = *piVar7;
      *piVar7 = *piVar7 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  if (*(int *)(param_1 + 0x108) == 4) {
    local_res8 = (undefined8 *)FUN_140e361a4(0x48);
    if (local_res8 != (undefined8 *)0x0) {
      if (param_2[1] != 0) {
        LOCK();
        piVar7 = (int *)(param_2[1] + 8);
        *piVar7 = *piVar7 + 1;
        UNLOCK();
      }
      local_e8 = (longlong *)*param_2;
      plStack_e0 = (longlong *)param_2[1];
      plVar9 = FUN_1403d6dd0(local_res8,&local_e8);
    }
  }
  else {
    lVar5 = *(longlong *)(param_1 + 0xe8);
    if (lVar5 == 0) {
      plVar4 = FUN_140bbc000(&local_d8,puVar8,param_3,param_4);
      lVar5 = FUN_140111d50(plVar4,puVar8,param_3,param_4);
      plVar4 = local_d0;
      if (local_d0 != (longlong *)0x0) {
        LOCK();
        plVar11 = local_d0 + 1;
        lVar6 = *plVar11;
        *(int *)plVar11 = (int)*plVar11 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)*local_d0)(local_d0);
          LOCK();
          piVar7 = (int *)((longlong)plVar4 + 0xc);
          iVar2 = *piVar7;
          *piVar7 = *piVar7 + -1;
          UNLOCK();
          if (iVar2 == 1) {
            (**(code **)(*plVar4 + 8))(plVar4);
          }
        }
      }
    }
    pTVar14 = &qsources::CDeviceSource::RTTI_Type_Descriptor;
    pTVar13 = &qsources::CSource::RTTI_Type_Descriptor;
    uVar12 = 0;
    lVar6 = __RTDynamicCast(lVar5);
    lVar5 = *(longlong *)(param_1 + 0xe8);
    if (lVar6 == 0) {
      if (lVar5 == 0) {
        plVar4 = FUN_140bbc000(&local_d8,uVar12,pTVar13,pTVar14);
        lVar5 = FUN_140111d50(plVar4,uVar12,pTVar13,pTVar14);
        plVar4 = local_d0;
        if (local_d0 != (longlong *)0x0) {
          LOCK();
          plVar11 = local_d0 + 1;
          lVar6 = *plVar11;
          *(int *)plVar11 = (int)*plVar11 + -1;
          UNLOCK();
          if ((int)lVar6 == 1) {
            (**(code **)*local_d0)(local_d0);
            LOCK();
            piVar7 = (int *)((longlong)plVar4 + 0xc);
            iVar2 = *piVar7;
            *piVar7 = *piVar7 + -1;
            UNLOCK();
            if (iVar2 == 1) {
              (**(code **)(*plVar4 + 8))(plVar4);
            }
          }
        }
      }
      pTVar14 = &qunlocking::CPhysicalImageSource::RTTI_Type_Descriptor;
      pTVar13 = &qsources::CSource::RTTI_Type_Descriptor;
      uVar12 = 0;
      lVar5 = __RTDynamicCast(lVar5);
      plVar4 = plVar9;
      if (lVar5 == 0) {
        lVar5 = *(longlong *)(param_1 + 0xe8);
        if (lVar5 == 0) {
          plVar11 = FUN_140bbc000(&local_d8,uVar12,pTVar13,pTVar14);
          lVar5 = FUN_140111d50(plVar11,uVar12,pTVar13,pTVar14);
          plVar11 = local_d0;
          if (local_d0 != (longlong *)0x0) {
            LOCK();
            plVar10 = local_d0 + 1;
            lVar6 = *plVar10;
            *(int *)plVar10 = (int)*plVar10 + -1;
            UNLOCK();
            if ((int)lVar6 == 1) {
              (**(code **)*local_d0)(local_d0);
              LOCK();
              piVar7 = (int *)((longlong)plVar11 + 0xc);
              iVar2 = *piVar7;
              *piVar7 = *piVar7 + -1;
              UNLOCK();
              if (iVar2 == 1) {
                (**(code **)(*plVar11 + 8))(plVar11);
              }
            }
          }
        }
        pTVar14 = &qsources::CITunesBackupSource::RTTI_Type_Descriptor;
        pTVar13 = &qsources::CSource::RTTI_Type_Descriptor;
        uVar12 = 0;
        lVar5 = __RTDynamicCast(lVar5);
        if (lVar5 == 0) {
          lVar5 = *(longlong *)(param_1 + 0xe8);
          if (lVar5 == 0) {
            plVar11 = FUN_140bbc000(&local_d8,uVar12,pTVar13,pTVar14);
            lVar5 = FUN_140111d50(plVar11,uVar12,pTVar13,pTVar14);
            plVar11 = local_d0;
            if (local_d0 != (longlong *)0x0) {
              LOCK();
              plVar10 = local_d0 + 1;
              lVar6 = *plVar10;
              *(int *)plVar10 = (int)*plVar10 + -1;
              UNLOCK();
              if ((int)lVar6 == 1) {
                (**(code **)*local_d0)(local_d0);
                LOCK();
                piVar7 = (int *)((longlong)plVar11 + 0xc);
                iVar2 = *piVar7;
                *piVar7 = *piVar7 + -1;
                UNLOCK();
                if (iVar2 == 1) {
                  (**(code **)(*plVar11 + 8))(plVar11);
                }
              }
            }
          }
          pTVar14 = &qsources::CVirtualAdbBackupSource::RTTI_Type_Descriptor;
          pTVar13 = &qsources::CSource::RTTI_Type_Descriptor;
          uVar12 = 0;
          lVar5 = __RTDynamicCast(lVar5);
          if (lVar5 == 0) {
            lVar5 = *(longlong *)(param_1 + 0xe8);
            if (lVar5 == 0) {
              plVar11 = FUN_140bbc000(&local_d8,uVar12,pTVar13,pTVar14);
              lVar5 = FUN_140111d50(plVar11,uVar12,pTVar13,pTVar14);
              plVar11 = local_d0;
              if (local_d0 != (longlong *)0x0) {
                LOCK();
                plVar10 = local_d0 + 1;
                lVar6 = *plVar10;
                *(int *)plVar10 = (int)*plVar10 + -1;
                UNLOCK();
                if ((int)lVar6 == 1) {
                  (**(code **)*local_d0)(local_d0);
                  LOCK();
                  piVar7 = (int *)((longlong)plVar11 + 0xc);
                  iVar2 = *piVar7;
                  *piVar7 = *piVar7 + -1;
                  UNLOCK();
                  if (iVar2 == 1) {
                    (**(code **)(*plVar11 + 8))(plVar11);
                  }
                }
              }
            }
            pTVar14 = &qsources::CHuaweiBackupSource::RTTI_Type_Descriptor;
            pTVar13 = &qsources::CSource::RTTI_Type_Descriptor;
            uVar12 = 0;
            lVar5 = __RTDynamicCast(lVar5);
            if (lVar5 != 0) {
              local_res8 = (undefined8 *)FUN_140e361a4(0x30);
              if (local_res8 != (undefined8 *)0x0) {
                if (param_2[1] != 0) {
                  LOCK();
                  piVar7 = (int *)(param_2[1] + 8);
                  *piVar7 = *piVar7 + 1;
                  UNLOCK();
                }
                local_e8 = (longlong *)*param_2;
                plStack_e0 = (longlong *)param_2[1];
                plVar9 = FUN_1403d6bb0(local_res8,&local_e8);
              }
              goto LAB_1403870eb;
            }
            lVar5 = *(longlong *)(param_1 + 0xe8);
            if (lVar5 == 0) {
              plVar11 = FUN_140bbc000(&local_d8,uVar12,pTVar13,pTVar14);
              lVar5 = FUN_140111d50(plVar11,uVar12,pTVar13,pTVar14);
              plVar11 = local_d0;
              if (local_d0 != (longlong *)0x0) {
                LOCK();
                plVar10 = local_d0 + 1;
                lVar6 = *plVar10;
                *(int *)plVar10 = (int)*plVar10 + -1;
                UNLOCK();
                if ((int)lVar6 == 1) {
                  (**(code **)*local_d0)(local_d0);
                  LOCK();
                  piVar7 = (int *)((longlong)plVar11 + 0xc);
                  iVar2 = *piVar7;
                  *piVar7 = *piVar7 + -1;
                  UNLOCK();
                  if (iVar2 == 1) {
                    (**(code **)(*plVar11 + 8))(plVar11);
                  }
                }
              }
            }
            lVar5 = __RTDynamicCast(lVar5,0,&qsources::CSource::RTTI_Type_Descriptor,
                                    &qsources::CSmartSwitchMobileBackupSource::RTTI_Type_Descriptor,
                                    0);
            if (lVar5 == 0) {
              QString::QString((QString *)&local_res8,"Unsupported source");
              FUN_14010a2a0(local_70,(QString *)&local_res8);
                    // WARNING: Subroutine does not return
              _CxxThrowException(local_70,(ThrowInfo *)&DAT_1434a1fe0);
            }
            plVar10 = (longlong *)
                      __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                                      &qsources::CSmartSwitchMobileBackupSource::
                                       RTTI_Type_Descriptor,0);
            plVar11 = plVar9;
            if (plVar10 != (longlong *)0x0) {
              if (param_2[1] != 0) {
                LOCK();
                piVar7 = (int *)(param_2[1] + 8);
                *piVar7 = *piVar7 + 1;
                UNLOCK();
              }
              plVar4 = (longlong *)param_2[1];
              plVar11 = plVar10;
            }
            local_e8 = plVar11;
            plStack_e0 = plVar4;
            if (plVar4 != (longlong *)0x0) {
              LOCK();
              *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
              UNLOCK();
              LOCK();
              plVar10 = plVar4 + 1;
              lVar5 = *plVar10;
              *(int *)plVar10 = (int)*plVar10 + -1;
              UNLOCK();
              if ((int)lVar5 == 1) {
                (**(code **)*plVar4)(plVar4);
                LOCK();
                piVar7 = (int *)((longlong)plVar4 + 0xc);
                iVar2 = *piVar7;
                *piVar7 = *piVar7 + -1;
                UNLOCK();
                if (iVar2 == 1) {
                  (**(code **)(*plVar4 + 8))(plVar4);
                }
              }
            }
            local_res8 = (undefined8 *)FUN_140e361a4(0x30);
            if (local_res8 != (undefined8 *)0x0) {
              local_e8 = (longlong *)0x0;
              plStack_e0 = (longlong *)0x0;
              local_d8 = plVar11;
              local_d0 = plVar4;
              plVar9 = FUN_1403ddf00(local_res8,&local_d8);
              plVar4 = (longlong *)0x0;
            }
            puVar8 = *(undefined8 **)(param_1 + 0x100);
            *(longlong **)(param_1 + 0x100) = plVar9;
            if (puVar8 != (undefined8 *)0x0) {
              (**(code **)*puVar8)(puVar8,1);
            }
          }
          else {
            plVar10 = (longlong *)
                      __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                                      &qsources::CVirtualAdbBackupSource::RTTI_Type_Descriptor,0);
            plVar11 = plVar9;
            if (plVar10 != (longlong *)0x0) {
              if (param_2[1] != 0) {
                LOCK();
                piVar7 = (int *)(param_2[1] + 8);
                *piVar7 = *piVar7 + 1;
                UNLOCK();
              }
              plVar4 = (longlong *)param_2[1];
              plVar11 = plVar10;
            }
            local_e8 = plVar11;
            plStack_e0 = plVar4;
            if (plVar4 != (longlong *)0x0) {
              LOCK();
              *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
              UNLOCK();
              LOCK();
              plVar10 = plVar4 + 1;
              lVar5 = *plVar10;
              *(int *)plVar10 = (int)*plVar10 + -1;
              UNLOCK();
              if ((int)lVar5 == 1) {
                (**(code **)*plVar4)(plVar4);
                LOCK();
                piVar7 = (int *)((longlong)plVar4 + 0xc);
                iVar2 = *piVar7;
                *piVar7 = *piVar7 + -1;
                UNLOCK();
                if (iVar2 == 1) {
                  (**(code **)(*plVar4 + 8))(plVar4);
                }
              }
            }
            local_res8 = (undefined8 *)FUN_140e361a4(0xa8);
            if (local_res8 != (undefined8 *)0x0) {
              local_e8 = (longlong *)0x0;
              plStack_e0 = (longlong *)0x0;
              local_d8 = plVar11;
              local_d0 = plVar4;
              plVar9 = FUN_1403d1a90(local_res8,&local_d8);
              plVar4 = (longlong *)0x0;
            }
            puVar8 = *(undefined8 **)(param_1 + 0x100);
            *(longlong **)(param_1 + 0x100) = plVar9;
            if (puVar8 != (undefined8 *)0x0) {
              (**(code **)*puVar8)(puVar8,1);
            }
          }
        }
        else {
          plVar10 = (longlong *)
                    __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                                    &qsources::CITunesBackupSource::RTTI_Type_Descriptor,0);
          plVar11 = plVar9;
          if (plVar10 != (longlong *)0x0) {
            if (param_2[1] != 0) {
              LOCK();
              piVar7 = (int *)(param_2[1] + 8);
              *piVar7 = *piVar7 + 1;
              UNLOCK();
            }
            plVar4 = (longlong *)param_2[1];
            plVar11 = plVar10;
          }
          local_e8 = plVar11;
          plStack_e0 = plVar4;
          if (plVar4 != (longlong *)0x0) {
            LOCK();
            *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
            UNLOCK();
            LOCK();
            plVar10 = plVar4 + 1;
            lVar5 = *plVar10;
            *(int *)plVar10 = (int)*plVar10 + -1;
            UNLOCK();
            if ((int)lVar5 == 1) {
              (**(code **)*plVar4)(plVar4);
              LOCK();
              piVar7 = (int *)((longlong)plVar4 + 0xc);
              iVar2 = *piVar7;
              *piVar7 = *piVar7 + -1;
              UNLOCK();
              if (iVar2 == 1) {
                (**(code **)(*plVar4 + 8))(plVar4);
              }
            }
          }
          local_res8 = (undefined8 *)FUN_140e361a4(0x100);
          if (local_res8 != (undefined8 *)0x0) {
            local_e8 = (longlong *)0x0;
            plStack_e0 = (longlong *)0x0;
            local_d8 = plVar11;
            local_d0 = plVar4;
            plVar9 = FUN_1403d3db0(local_res8,&local_d8);
            plVar4 = (longlong *)0x0;
          }
          puVar8 = *(undefined8 **)(param_1 + 0x100);
          *(longlong **)(param_1 + 0x100) = plVar9;
          if (puVar8 != (undefined8 *)0x0) {
            (**(code **)*puVar8)(puVar8,1);
          }
        }
      }
      else {
        plVar10 = (longlong *)
                  __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                                  &qunlocking::CPhysicalImageSource::RTTI_Type_Descriptor,0);
        plVar11 = plVar9;
        if (plVar10 != (longlong *)0x0) {
          if (param_2[1] != 0) {
            LOCK();
            piVar7 = (int *)(param_2[1] + 8);
            *piVar7 = *piVar7 + 1;
            UNLOCK();
          }
          plVar4 = (longlong *)param_2[1];
          plVar11 = plVar10;
        }
        local_e8 = plVar11;
        plStack_e0 = plVar4;
        if (plVar4 != (longlong *)0x0) {
          LOCK();
          *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
          UNLOCK();
          LOCK();
          plVar10 = plVar4 + 1;
          lVar5 = *plVar10;
          *(int *)plVar10 = (int)*plVar10 + -1;
          UNLOCK();
          if ((int)lVar5 == 1) {
            (**(code **)*plVar4)(plVar4);
            LOCK();
            piVar7 = (int *)((longlong)plVar4 + 0xc);
            iVar2 = *piVar7;
            *piVar7 = *piVar7 + -1;
            UNLOCK();
            if (iVar2 == 1) {
              (**(code **)(*plVar4 + 8))(plVar4);
            }
          }
        }
        local_res8 = (undefined8 *)FUN_140e361a4(0x48);
        if (local_res8 != (undefined8 *)0x0) {
          local_c8[0] = *(undefined4 *)(param_1 + 0x108);
          QString::QString(local_c0,(QString *)(param_1 + 0x110));
          local_e8 = (longlong *)0x0;
          plStack_e0 = (longlong *)0x0;
          local_d8 = plVar11;
          local_d0 = plVar4;
          plVar9 = FUN_1403d8930(local_res8,&local_d8,local_c8);
          plVar4 = (longlong *)0x0;
        }
        puVar8 = *(undefined8 **)(param_1 + 0x100);
        *(longlong **)(param_1 + 0x100) = plVar9;
        if (puVar8 != (undefined8 *)0x0) {
          (**(code **)*puVar8)(puVar8,1);
        }
      }
      if (plVar4 != (longlong *)0x0) {
        LOCK();
        plVar9 = plVar4 + 1;
        lVar5 = *plVar9;
        *(int *)plVar9 = (int)*plVar9 + -1;
        UNLOCK();
        if ((int)lVar5 == 1) {
          (**(code **)*plVar4)(plVar4);
          LOCK();
          piVar7 = (int *)((longlong)plVar4 + 0xc);
          iVar2 = *piVar7;
          *piVar7 = *piVar7 + -1;
          UNLOCK();
          if (iVar2 == 1) {
            (**(code **)(*plVar4 + 8))(plVar4);
          }
        }
      }
      goto LAB_140387108;
    }
    if (lVar5 == 0) {
      plVar4 = FUN_140bbc000(&local_d8,uVar12,pTVar13,pTVar14);
      lVar5 = FUN_140111d50(plVar4,uVar12,pTVar13,pTVar14);
      plVar4 = local_d0;
      if (local_d0 != (longlong *)0x0) {
        LOCK();
        plVar11 = local_d0 + 1;
        lVar6 = *plVar11;
        *(int *)plVar11 = (int)*plVar11 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)*local_d0)(local_d0);
          LOCK();
          piVar7 = (int *)((longlong)plVar4 + 0xc);
          iVar2 = *piVar7;
          *piVar7 = *piVar7 + -1;
          UNLOCK();
          if (iVar2 == 1) {
            (**(code **)(*plVar4 + 8))(plVar4);
          }
        }
      }
    }
    local_res18 = 0x32;
    this = (QVariant *)FUN_140bbcf00(lVar5,&local_e8);
    iVar2 = FUN_1401079c0();
    iVar3 = QVariant::userType(this);
    if (iVar2 == iVar3) {
      piVar7 = QVariant::constData(this);
      iVar2 = *piVar7;
    }
    else {
      local_res8 = (undefined8 *)((ulonglong)local_res8 & 0xffffffff00000000);
      bVar1 = QVariant::convert(this,iVar2,&local_res8);
      iVar2 = 0;
      if (bVar1) {
        iVar2 = (int)local_res8;
      }
    }
    QVariant::~QVariant((QVariant *)&local_e8);
    if (iVar2 == 7) {
      puVar8 = (undefined8 *)FUN_140e361a4(0x58);
      local_res8 = puVar8;
      if (puVar8 != (undefined8 *)0x0) {
        local_c8[0] = *(undefined4 *)(param_1 + 0x108);
        QString::QString(local_c0,(QString *)(param_1 + 0x110));
        if (param_2[1] != 0) {
          LOCK();
          piVar7 = (int *)(param_2[1] + 8);
          *piVar7 = *piVar7 + 1;
          UNLOCK();
        }
        local_e8 = (longlong *)*param_2;
        plStack_e0 = (longlong *)param_2[1];
        plVar9 = FUN_1403d34a0(puVar8,(longlong *)&local_e8,local_c8,pTVar14);
      }
    }
    else {
      if (iVar2 != 5) {
        QString::QString((QString *)&local_res8,"Unsupported source");
        FUN_14010a2a0(local_98,(QString *)&local_res8);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_98,(ThrowInfo *)&DAT_1434a1fe0);
      }
      local_res8 = (undefined8 *)FUN_140e361a4(0x38);
      if (local_res8 != (undefined8 *)0x0) {
        if (param_2[1] != 0) {
          LOCK();
          piVar7 = (int *)(param_2[1] + 8);
          *piVar7 = *piVar7 + 1;
          UNLOCK();
        }
        local_e8 = (longlong *)*param_2;
        plStack_e0 = (longlong *)param_2[1];
        plVar9 = FUN_1403d6860(local_res8,&local_e8);
      }
    }
  }
LAB_1403870eb:
  puVar8 = *(undefined8 **)(param_1 + 0x100);
  *(longlong **)(param_1 + 0x100) = plVar9;
  if (puVar8 != (undefined8 *)0x0) {
    (**(code **)*puVar8)(puVar8,1);
  }
LAB_140387108:
  QString::clear((QString *)(param_1 + 0x20));
  *(undefined4 *)(param_1 + 0x2c) = 1;
  *(undefined4 *)(param_1 + 0x30) = 1;
  plVar9 = (longlong *)param_2[1];
  if (plVar9 != (longlong *)0x0) {
    LOCK();
    plVar4 = plVar9 + 1;
    lVar5 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar9)(plVar9);
      LOCK();
      piVar7 = (int *)((longlong)plVar9 + 0xc);
      iVar2 = *piVar7;
      *piVar7 = *piVar7 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar9 + 8))(plVar9);
      }
    }
  }
  return;
}


/* [VA: 0x1403871f0 | MOBILeditForensic.exe.c:563575] */
void FUN_1403871f0(longlong param_1,longlong *param_2)

{
  int *piVar1;
  QHashData *pQVar2;
  int iVar3;
  longlong lVar4;
  QHashData *local_res18;
  QHashData **local_res20;
  
  lVar4 = *(longlong *)(param_1 + 8);
  local_res18 = (QHashData *)*param_2;
  if (1 < *(int *)(local_res18 + 0x10) + 1U) {
    LOCK();
    *(int *)(local_res18 + 0x10) = *(int *)(local_res18 + 0x10) + 1;
    UNLOCK();
  }
  if ((((byte)local_res18[0x28] & 1) == 0) && (1 < *(uint *)(local_res18 + 0x10))) {
    FUN_140382ec0((longlong *)&local_res18);
  }
  pQVar2 = local_res18;
  local_res20 = &local_res18;
  if (*(QHashData **)(lVar4 + 0x90) != local_res18) {
    if (1 < *(int *)(local_res18 + 0x10) + 1U) {
      LOCK();
      *(int *)(local_res18 + 0x10) = *(int *)(local_res18 + 0x10) + 1;
      UNLOCK();
    }
    iVar3 = *(int *)(*(longlong *)(lVar4 + 0x90) + 0x10);
    if (iVar3 == 0) {
LAB_140387281:
      QHashData::free_helper(*(QHashData **)(lVar4 + 0x90),(_func_void_Node_ptr *)&DAT_1401abaa0);
    }
    else if (iVar3 != -1) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(lVar4 + 0x90) + 0x10);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) goto LAB_140387281;
    }
    *(QHashData **)(lVar4 + 0x90) = pQVar2;
    if (((byte)pQVar2[0x28] & 1) == 0) {
      FUN_140382ec0((longlong *)(lVar4 + 0x90));
    }
  }
  if (*(int *)(local_res18 + 0x10) != 0) {
    if (*(int *)(local_res18 + 0x10) == -1) goto LAB_1403872de;
    LOCK();
    pQVar2 = local_res18 + 0x10;
    iVar3 = *(int *)pQVar2;
    *(int *)pQVar2 = *(int *)pQVar2 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403872de;
  }
  QHashData::free_helper(local_res18,(_func_void_Node_ptr *)&DAT_1401abaa0);
LAB_1403872de:
  iVar3 = *(int *)(*param_2 + 0x10);
  if (iVar3 != 0) {
    if (iVar3 == -1) {
      return;
    }
    LOCK();
    piVar1 = (int *)(*param_2 + 0x10);
    iVar3 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar3 != 1) {
      return;
    }
  }
  QHashData::free_helper((QHashData *)*param_2,(_func_void_Node_ptr *)&DAT_1401abaa0);
  return;
}


/* [VA: 0x140387320 | MOBILeditForensic.exe.c:563652] */
void FUN_140387320(longlong param_1,longlong *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  
  plVar2 = (longlong *)(param_1 + 0x90);
  lVar4 = *param_2;
  if (*plVar2 == lVar4) goto LAB_140387393;
  if (1 < *(int *)(lVar4 + 0x10) + 1U) {
    LOCK();
    *(int *)(lVar4 + 0x10) = *(int *)(lVar4 + 0x10) + 1;
    UNLOCK();
  }
  iVar3 = *(int *)(*plVar2 + 0x10);
  if (iVar3 == 0) {
LAB_140387371:
    QHashData::free_helper((QHashData *)*plVar2,(_func_void_Node_ptr *)&DAT_1401abaa0);
  }
  else if (iVar3 != -1) {
    LOCK();
    piVar1 = (int *)(*plVar2 + 0x10);
    iVar3 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar3 == 1) goto LAB_140387371;
  }
  *plVar2 = lVar4;
  if ((*(byte *)(lVar4 + 0x28) & 1) == 0) {
    FUN_140382ec0(plVar2);
  }
LAB_140387393:
  iVar3 = *(int *)(*param_2 + 0x10);
  if (iVar3 != 0) {
    if (iVar3 == -1) {
      return;
    }
    LOCK();
    piVar1 = (int *)(*param_2 + 0x10);
    iVar3 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar3 != 1) {
      return;
    }
  }
  QHashData::free_helper((QHashData *)*param_2,(_func_void_Node_ptr *)&DAT_1401abaa0);
  return;
}


/* [VA: 0x1403873d0 | MOBILeditForensic.exe.c:563706] */
void FUN_1403873d0(longlong param_1,undefined4 param_2)

{
  *(undefined4 *)(*(longlong *)(param_1 + 8) + 0x80) = param_2;
  return;
}


/* [VA: 0x1403873f0 | MOBILeditForensic.exe.c:563715] */
undefined1 FUN_1403873f0(longlong param_1)

{
  return *(undefined1 *)(*(longlong *)(param_1 + 8) + 0x28);
}


/* [VA: 0x140387410 | MOBILeditForensic.exe.c:563723] */
void FUN_140387410(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014038741e. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(**(longlong **)(*(longlong *)(param_1 + 8) + 0x100) + 0x30))();
  return;
}


/* [VA: 0x140387440 | MOBILeditForensic.exe.c:563734] */
void FUN_140387440(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014038744e. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(**(longlong **)(*(longlong *)(param_1 + 8) + 0x100) + 0x20))();
  return;
}


/* [VA: 0x140387470 | MOBILeditForensic.exe.c:563745] */
ulonglong FUN_140387470(longlong param_1,QString *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  QString *pQVar2;
  ulonglong uVar3;
  QString local_res8 [8];
  QString *local_res10;
  
  lVar1 = *(longlong *)(param_1 + 8);
  local_res10 = param_2;
  pQVar2 = (QString *)QString::QString(local_res8,param_2);
  uVar3 = FUN_1403874d0(lVar1,pQVar2,param_3,param_4);
  QString::~QString(param_2);
  return uVar3 & 0xffffffff;
}


/* [VA: 0x1403874d0 | MOBILeditForensic.exe.c:563764] */
undefined8 FUN_1403874d0(longlong param_1,QString *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  bool bVar2;
  int iVar3;
  undefined8 uVar4;
  void **ppvVar5;
  void **ppvVar6;
  longlong lVar7;
  QString *pQVar8;
  undefined8 *puVar9;
  QVariant *pQVar10;
  longlong *plVar11;
  int *piVar12;
  undefined4 local_res8 [2];
  QString *local_res10;
  longlong local_78;
  longlong *local_70;
  undefined8 local_68;
  int local_60 [2];
  undefined8 uStack_58;
  undefined4 local_50 [2];
  QString local_48 [8];
  QVariant local_40 [24];
  
  local_res10 = param_2;
  bVar2 = QtPrivate::QStringList_contains((QStringList *)(param_1 + 0x10),param_2,1);
  if (bVar2) {
    QString::~QString(param_2);
    uVar4 = 3;
  }
  else {
    FUN_14010cec0((QListData *)(param_1 + 0x10),param_2);
    iVar3 = (**(code **)(**(longlong **)(param_1 + 0x100) + 0x10))
                      (*(longlong **)(param_1 + 0x100),param_2);
    if (iVar3 == 0) {
      pQVar8 = param_2;
      QString::operator=((QString *)(param_1 + 0x20),param_2);
      lVar7 = FUN_140111d50((longlong *)(param_1 + 0xe8),pQVar8,param_3,param_4);
      local_60[0] = *(undefined4 *)(param_1 + 0x108);
      QString::QString((QString *)&uStack_58,(QString *)(param_1 + 0x110));
      pQVar8 = FUN_14039b480((QString *)local_res8,param_2,local_60);
      uVar4 = 0x10;
      plVar11 = &local_78;
      puVar9 = FUN_140bba4b0(lVar7,plVar11,0x10,pQVar8);
      FUN_1401191c0((longlong *)*puVar9);
      if (local_70 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_70 + 1;
        lVar7 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)*local_70)(local_70);
          LOCK();
          piVar12 = (int *)((longlong)local_70 + 0xc);
          iVar3 = *piVar12;
          *piVar12 = *piVar12 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*local_70 + 8))(local_70);
          }
        }
      }
      lVar7 = FUN_140111d50((longlong *)(param_1 + 0xe8),plVar11,uVar4,pQVar8);
      local_res8[0] = 0x5e;
      pQVar10 = (QVariant *)FUN_140bbcf00(lVar7,local_40);
      plVar11 = (longlong *)FUN_14037e050(pQVar10,(undefined *)&local_68);
      plVar11 = FUN_14039d270(plVar11,&local_78);
      uStack_58 = 0;
      local_60[0] = 1;
      local_60[1] = 0;
      QString::QString((QString *)&uStack_58);
      piVar12 = FUN_1403877f0(plVar11,local_50,(int *)(param_1 + 0x108),local_60);
      iVar3 = *piVar12;
      QString::~QString(local_48);
      QString::~QString((QString *)&uStack_58);
      FUN_14017eea0(&local_78);
      FUN_14017eea0(&local_68);
      QVariant::~QVariant(local_40);
      QString::~QString(param_2);
      if (iVar3 == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = 4;
      }
    }
    else {
      if (iVar3 == 2) {
        if (1 < **(uint **)(param_1 + 0x10)) {
          FUN_1401108f0((QListData *)(param_1 + 0x10),*(int *)(*(longlong *)(param_1 + 0x10) + 4));
        }
        ppvVar5 = QListData::end((QListData *)(param_1 + 0x10));
        pQVar8 = (QString *)(ppvVar5 + -1);
        if (1 < **(uint **)(param_1 + 0x10)) {
          ppvVar5 = QListData::begin((QListData *)(param_1 + 0x10));
          if (1 < **(uint **)(param_1 + 0x10)) {
            FUN_1401108f0((QListData *)(param_1 + 0x10),*(int *)(*(longlong *)(param_1 + 0x10) + 4))
            ;
          }
          ppvVar6 = QListData::begin((QListData *)(param_1 + 0x10));
          pQVar8 = (QString *)(ppvVar6 + (int)((longlong)pQVar8 - (longlong)ppvVar5 >> 3));
        }
        QString::~QString(pQVar8);
        QListData::erase((QListData *)(param_1 + 0x10),(void **)pQVar8);
      }
      else {
        if (iVar3 == 3) {
          QString::~QString(param_2);
          return 2;
        }
        if (iVar3 == 6) {
          QString::operator=((QString *)(param_1 + 0x20),param_2);
          QString::~QString(param_2);
          return 5;
        }
      }
      QString::~QString(param_2);
      uVar4 = 1;
    }
  }
  return uVar4;
}


/* [VA: 0x1403877a0 | MOBILeditForensic.exe.c:563892] */
QListData * FUN_1403877a0(longlong param_1,QListData *param_2)

{
  FUN_140109840(param_2,(QListData *)(*(longlong *)(param_1 + 8) + 0x10));
  return param_2;
}


/* [VA: 0x1403877d0 | MOBILeditForensic.exe.c:563901] */
QListData * FUN_1403877d0(longlong param_1,QListData *param_2)

{
  FUN_140109840(param_2,(QListData *)(param_1 + 0x10));
  return param_2;
}


/* [VA: 0x1403877f0 | MOBILeditForensic.exe.c:563910] */
undefined4 * FUN_1403877f0(longlong *param_1,undefined4 *param_2,int *param_3,undefined4 *param_4)

{
  bool bVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  
  lVar4 = 0;
  lVar2 = *(longlong *)(*param_1 + 0x10);
  if (*(longlong *)(*param_1 + 0x10) != 0) {
    do {
      if (*(int *)(lVar2 + 0x18) < *param_3) {
LAB_140387845:
        lVar3 = *(longlong *)(lVar2 + 0x10);
      }
      else {
        if (*(int *)(lVar2 + 0x18) <= *param_3) {
          bVar1 = operator<((QString *)(lVar2 + 0x20),(QString *)(param_3 + 2));
          if (bVar1) goto LAB_140387845;
        }
        lVar3 = *(longlong *)(lVar2 + 8);
        lVar4 = lVar2;
      }
      lVar2 = lVar3;
    } while (lVar3 != 0);
    if (lVar4 != 0) {
      if (*(int *)(lVar4 + 0x18) <= *param_3) {
        if (*param_3 <= *(int *)(lVar4 + 0x18)) {
          bVar1 = operator<((QString *)(param_3 + 2),(QString *)(lVar4 + 0x20));
          if (bVar1) goto LAB_140387872;
        }
        param_4 = (undefined4 *)(lVar4 + 0x28);
      }
    }
  }
LAB_140387872:
  *param_2 = *param_4;
  QString::QString((QString *)(param_2 + 2),(QString *)(param_4 + 2));
  return param_2;
}



// Library Function - Single Match
//  public: virtual char const * __ptr64 __cdecl std::future_error::what(void)const __ptr64
// 
// Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release

char * __thiscall std::future_error::what(future_error *this)

{
  int iVar1;
  
  iVar1 = *(int *)(this + 0x18);
  if (iVar1 == 1) {
    return "broken promise";
  }
  if (iVar1 == 2) {
    return "future already retrieved";
  }
  if (iVar1 == 3) {
    return "promise already satisfied";
  }
  if (iVar1 != 4) {
    return (char *)0x0;
  }
  return "no state";
}


/* [VA: 0x1403878f0 | MOBILeditForensic.exe.c:563982] */
undefined8 * FUN_1403878f0(undefined8 *param_1,undefined8 *param_2,void *param_3)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  size_t _Size;
  undefined1 *puVar3;
  longlong lVar4;
  ulonglong _Size_00;
  undefined8 *puVar5;
  undefined8 *_Dst;
  ulonglong uVar6;
  
  puVar5 = (undefined8 *)0x0;
  _Size_00 = 0xffffffffffffffff;
  _Size = param_2[2];
  do {
    _Size_00 = _Size_00 + 1;
  } while (*(char *)(_Size_00 + (longlong)param_3) != '\0');
  if (0x7fffffffffffffff - _Size < _Size_00) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  uVar2 = _Size_00 + _Size;
  *param_1 = 0;
  param_1[1] = 0;
  uVar6 = 0xf;
  param_1[2] = 0;
  param_1[3] = 0;
  _Dst = param_1;
  if (uVar2 < 0x10) goto LAB_1403879e6;
  uVar6 = uVar2 | 0xf;
  if (uVar6 < 0x8000000000000000) {
    if (uVar6 < 0x16) {
      uVar6 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar6 + 1);
    if (puVar1 != (undefined1 *)0x0) {
      if ((undefined1 *)0xfff < puVar1) {
        puVar3 = (undefined1 *)(uVar6 + 0x28);
        if (puVar3 <= puVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_14038798b;
      }
      puVar5 = (undefined8 *)FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    uVar6 = 0x7fffffffffffffff;
    puVar3 = &DAT_8000000000000027;
LAB_14038798b:
    lVar4 = FUN_140e361a4((size_t)puVar3);
    if (lVar4 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    puVar5 = (undefined8 *)(lVar4 + 0x27U & 0xffffffffffffffe0);
    puVar5[-1] = lVar4;
  }
  *param_1 = puVar5;
  _Dst = puVar5;
LAB_1403879e6:
  param_1[2] = uVar2;
  param_1[3] = uVar6;
  memcpy(_Dst,param_2,_Size);
  memcpy((void *)((longlong)_Dst + _Size),param_3,_Size_00);
  *(undefined1 *)((longlong)_Dst + uVar2) = 0;
  return param_1;
}


/* [VA: 0x140387a40 | MOBILeditForensic.exe.c:564059] */
char * FUN_140387a40(char *param_1,ulonglong param_2)

{
  ulonglong uVar1;
  
  do {
    param_1 = param_1 + -1;
    uVar1 = param_2 / 10;
    *param_1 = (char)param_2 + (char)uVar1 * -10 + '0';
    param_2 = uVar1;
  } while (uVar1 != 0);
  return param_1;
}


/* [VA: 0x140387a80 | MOBILeditForensic.exe.c:564075] */
undefined8 * FUN_140387a80(undefined8 *param_1,ulonglong param_2)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  longlong lVar3;
  ulonglong uVar4;
  char *_Size;
  void *_Dst;
  char *_Src;
  char local_c [4];
  
  _Src = local_c + 1;
  _Dst = (void *)0x0;
  do {
    _Src = _Src + -1;
    uVar4 = param_2 / 10;
    *_Src = (char)param_2 + (char)uVar4 * -10 + '0';
    param_2 = uVar4;
  } while (uVar4 != 0);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (_Src == local_c + 1) {
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    return param_1;
  }
  _Size = local_c + (1 - (longlong)_Src);
  if ((char *)0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (_Size < (char *)0x10) {
    param_1[2] = _Size;
    param_1[3] = 0xf;
    memcpy(param_1,_Src,(size_t)_Size);
    _Size[(longlong)param_1] = '\0';
    return param_1;
  }
  uVar4 = (ulonglong)_Size | 0xf;
  if (uVar4 < 0x8000000000000000) {
    if (uVar4 < 0x16) {
      uVar4 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar4 + 1);
    if (puVar1 == (undefined1 *)0x0) goto LAB_140387bc4;
    if (puVar1 < (undefined1 *)0x1000) {
      _Dst = (void *)FUN_140e361a4((size_t)puVar1);
      goto LAB_140387bc4;
    }
    puVar2 = (undefined1 *)(uVar4 + 0x28);
    if (puVar2 <= puVar1) {
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
  }
  else {
    puVar2 = &DAT_8000000000000027;
    uVar4 = 0x7fffffffffffffff;
  }
  lVar3 = FUN_140e361a4((size_t)puVar2);
  if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  _Dst = (void *)(lVar3 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)_Dst - 8) = lVar3;
LAB_140387bc4:
  *param_1 = _Dst;
  param_1[2] = _Size;
  param_1[3] = uVar4;
  memcpy(_Dst,_Src,(size_t)_Size);
  *(char *)((longlong)_Dst + (longlong)_Size) = '\0';
  return param_1;
}


/* [VA: 0x140387c10 | MOBILeditForensic.exe.c:564156] */
int FUN_140387c10(undefined8 param_1,longlong param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  QByteArray local_res10 [24];
  
  QMetaObject::normalizedType((char *)local_res10);
  if (param_2 == 0) {
    iVar1 = FUN_1403946f0();
    if (iVar1 != -1) {
      iVar1 = QMetaType::registerNormalizedTypedef(local_res10,iVar1);
      goto LAB_140387c88;
    }
  }
  uVar2 = 0x103;
  if (param_3 == 0) {
    uVar2 = 3;
  }
  iVar1 = QMetaType::registerNormalizedType(local_res10,FUN_140388d50,FUN_140388cb0,0x18,uVar2,0);
LAB_140387c88:
  QByteArray::~QByteArray(local_res10);
  return iVar1;
}


/* [VA: 0x140387cb0 | MOBILeditForensic.exe.c:564183] */
int FUN_140387cb0(undefined8 param_1,longlong param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  QByteArray local_res10 [24];
  
  QMetaObject::normalizedType((char *)local_res10);
  if (param_2 == 0) {
    iVar1 = FUN_140394760();
    if (iVar1 != -1) {
      iVar1 = QMetaType::registerNormalizedTypedef(local_res10,iVar1);
      goto LAB_140387d28;
    }
  }
  uVar2 = 0x107;
  if (param_3 == 0) {
    uVar2 = 7;
  }
  iVar1 = QMetaType::registerNormalizedType(local_res10,&LAB_140388d90,FUN_140388d20,8,uVar2,0);
LAB_140387d28:
  QByteArray::~QByteArray(local_res10);
  return iVar1;
}


/* [VA: 0x140387d50 | MOBILeditForensic.exe.c:564210] */
void FUN_140387d50(QByteArray *param_1,longlong param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == 0) {
    iVar1 = FUN_1403946f0();
    if (iVar1 != -1) {
                    // WARNING: Could not recover jumptable at 0x000140387d7e. Too many branches
                    // WARNING: Treating indirect jump as call
      QMetaType::registerNormalizedTypedef(param_1,iVar1);
      return;
    }
  }
  uVar2 = 0x103;
  if (param_3 == 0) {
    uVar2 = 3;
  }
  QMetaType::registerNormalizedType(param_1,FUN_140388d50,FUN_140388cb0,0x18,uVar2,0);
  return;
}


/* [VA: 0x140387dd0 | MOBILeditForensic.exe.c:564235] */
void FUN_140387dd0(QByteArray *param_1,longlong param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_2 == 0) {
    iVar1 = FUN_140394760();
    if (iVar1 != -1) {
                    // WARNING: Could not recover jumptable at 0x000140387dfe. Too many branches
                    // WARNING: Treating indirect jump as call
      QMetaType::registerNormalizedTypedef(param_1,iVar1);
      return;
    }
  }
  uVar2 = 0x107;
  if (param_3 == 0) {
    uVar2 = 7;
  }
  QMetaType::registerNormalizedType(param_1,&LAB_140388d90,FUN_140388d20,8,uVar2,0);
  return;
}


/* [VA: 0x140387e50 | MOBILeditForensic.exe.c:564260] */
longlong * FUN_140387e50(longlong *param_1,longlong *param_2)

{
  int *piVar1;
  QMapDataBase *pQVar2;
  QMapNodeBase *pQVar3;
  
  piVar1 = (int *)*param_2;
  if (*piVar1 != 0) {
    if (*piVar1 != -1) {
      LOCK();
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    *param_1 = *param_2;
    return param_1;
  }
  pQVar2 = QMapDataBase::createData();
  *param_1 = (longlong)pQVar2;
  if (*(Color **)(*param_2 + 0x10) != (Color *)0x0) {
    pQVar3 = FUN_14038a420(*(Color **)(*param_2 + 0x10),pQVar2);
    *(QMapNodeBase **)(*param_1 + 0x10) = pQVar3;
    QMapNodeBase::setParent(*(QMapNodeBase **)(*param_1 + 0x10),(QMapNodeBase *)(*param_1 + 8));
    QMapDataBase::recalcMostLeftNode((QMapDataBase *)*param_1);
  }
  return param_1;
}


/* [VA: 0x140387ee0 | MOBILeditForensic.exe.c:564290] */
longlong * FUN_140387ee0(longlong *param_1,longlong *param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  longlong *plVar10;
  longlong *plVar11;
  undefined4 *puVar12;
  QArrayData *pQVar13;
  undefined4 *puVar14;
  longlong *plVar15;
  longlong *plVar16;
  
  piVar4 = (int *)*param_2;
  if (*piVar4 == 0) {
    uVar1 = *(uint *)(*param_2 + 8);
    if ((int)uVar1 < 0) {
      pQVar13 = QArrayData::allocate(8,8,uVar1 & 0x7fffffff,0);
      *param_1 = (longlong)pQVar13;
      if (pQVar13 == (QArrayData *)0x0) {
        qBadAlloc();
      }
      *(uint *)(*param_1 + 8) = *(uint *)(*param_1 + 8) | 0x80000000;
    }
    else {
      pQVar13 = QArrayData::allocate(8,8,(longlong)*(int *)(*param_2 + 4),0);
      *param_1 = (longlong)pQVar13;
      if (pQVar13 == (QArrayData *)0x0) {
        qBadAlloc();
      }
    }
    lVar5 = *param_1;
    if ((*(uint *)(lVar5 + 8) & 0x7fffffff) != 0) {
      lVar6 = *param_2;
      lVar7 = *(longlong *)(lVar6 + 0x10);
      iVar2 = *(int *)(lVar6 + 4);
      plVar15 = (longlong *)(*(longlong *)(lVar5 + 0x10) + lVar5);
      plVar16 = (longlong *)(lVar7 + lVar6);
      while (plVar11 = plVar16, plVar10 = plVar15,
            plVar11 != (longlong *)(lVar7 + (longlong)iVar2 * 8 + lVar6)) {
        plVar15 = plVar10 + 1;
        plVar16 = plVar11 + 1;
        piVar4 = (int *)*plVar11;
        if (*piVar4 == 0) {
          uVar1 = *(uint *)(*plVar11 + 8);
          if ((int)uVar1 < 0) {
            pQVar13 = QArrayData::allocate(0x20,8,uVar1 & 0x7fffffff,0);
            *plVar10 = (longlong)pQVar13;
            if (pQVar13 == (QArrayData *)0x0) {
              qBadAlloc();
            }
            *(uint *)(*plVar10 + 8) = *(uint *)(*plVar10 + 8) | 0x80000000;
          }
          else {
            pQVar13 = QArrayData::allocate(0x20,8,(longlong)*(int *)(*plVar11 + 4),0);
            *plVar10 = (longlong)pQVar13;
            if (pQVar13 == (QArrayData *)0x0) {
              qBadAlloc();
            }
          }
          lVar5 = *plVar10;
          if ((*(uint *)(lVar5 + 8) & 0x7fffffff) != 0) {
            lVar8 = *plVar11;
            lVar9 = *(longlong *)(lVar8 + 0x10);
            iVar3 = *(int *)(lVar8 + 4);
            puVar12 = (undefined4 *)(*(longlong *)(lVar5 + 0x10) + lVar5);
            for (puVar14 = (undefined4 *)(lVar9 + lVar8);
                puVar14 != (undefined4 *)((longlong)iVar3 * 0x20 + lVar9 + lVar8);
                puVar14 = puVar14 + 8) {
              *puVar12 = *puVar14;
              QByteArray::QByteArray((QByteArray *)(puVar12 + 2),(QByteArray *)(puVar14 + 2));
              puVar12[4] = puVar14[4];
              QString::QString((QString *)(puVar12 + 6),(QString *)(puVar14 + 6));
              puVar12 = puVar12 + 8;
            }
            *(undefined4 *)(*plVar10 + 4) = *(undefined4 *)(*plVar11 + 4);
          }
        }
        else {
          if (*piVar4 != -1) {
            LOCK();
            *piVar4 = *piVar4 + 1;
            UNLOCK();
          }
          *plVar10 = *plVar11;
        }
      }
      *(undefined4 *)(*param_1 + 4) = *(undefined4 *)(*param_2 + 4);
      return param_1;
    }
  }
  else {
    if (*piVar4 != -1) {
      LOCK();
      *piVar4 = *piVar4 + 1;
      UNLOCK();
    }
    *param_1 = *param_2;
  }
  return param_1;
}


/* [VA: 0x140388140 | MOBILeditForensic.exe.c:564401] */
undefined8 *
FUN_140388140(undefined8 *param_1,undefined8 param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  size_t _Size;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  undefined1 *puVar7;
  longlong lVar8;
  void *pvVar9;
  
  pvVar9 = (void *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  _Size = param_3[2];
  uVar3 = param_4[2];
  uVar2 = uVar3 + _Size;
  if ((uVar3 <= param_3[3] - _Size) && ((ulonglong)param_4[3] <= (ulonglong)param_3[3])) {
    uVar4 = param_3[1];
    *param_1 = *param_3;
    param_1[1] = uVar4;
    uVar4 = param_3[3];
    param_1[2] = param_3[2];
    param_1[3] = uVar4;
    param_3[2] = 0;
    param_3[3] = 0xf;
    *(undefined1 *)param_3 = 0;
    puVar5 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar5 = (undefined8 *)*param_1;
    }
    if (0xf < (ulonglong)param_4[3]) {
      param_4 = (undefined8 *)*param_4;
    }
    memcpy((void *)((longlong)puVar5 + _Size),param_4,uVar3 + 1);
    param_1[2] = uVar2;
    return param_1;
  }
  if (_Size <= param_4[3] - uVar3) {
    uVar4 = param_4[1];
    *param_1 = *param_4;
    param_1[1] = uVar4;
    uVar4 = param_4[3];
    param_1[2] = param_4[2];
    param_1[3] = uVar4;
    param_4[2] = 0;
    param_4[3] = 0xf;
    *(undefined1 *)param_4 = 0;
    pvVar9 = (void *)*param_1;
    memmove((void *)((longlong)pvVar9 + _Size),pvVar9,uVar3 + 1);
    if (0xf < (ulonglong)param_3[3]) {
      param_3 = (undefined8 *)*param_3;
    }
    memcpy(pvVar9,param_3,_Size);
    param_1[2] = uVar2;
    return param_1;
  }
  if (0x7fffffffffffffff - _Size < uVar3) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  uVar6 = uVar2 | 0xf;
  if (uVar6 < 0x8000000000000000) {
    if (uVar6 < 0x16) {
      uVar6 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar6 + 1);
    if (puVar1 == (undefined1 *)0x0) goto LAB_1403882cf;
    if (puVar1 < (undefined1 *)0x1000) {
      pvVar9 = (void *)FUN_140e361a4((size_t)puVar1);
      goto LAB_1403882cf;
    }
    puVar7 = (undefined1 *)(uVar6 + 0x28);
    if (puVar7 <= puVar1) {
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
  }
  else {
    puVar7 = &DAT_8000000000000027;
    uVar6 = 0x7fffffffffffffff;
  }
  lVar8 = FUN_140e361a4((size_t)puVar7);
  if (lVar8 == 0) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  pvVar9 = (void *)(lVar8 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)pvVar9 - 8) = lVar8;
LAB_1403882cf:
  *param_1 = pvVar9;
  param_1[2] = uVar2;
  param_1[3] = uVar6;
  if (0xf < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  memcpy(pvVar9,param_3,_Size);
  if (0xf < (ulonglong)param_4[3]) {
    param_4 = (undefined8 *)*param_4;
  }
  memcpy((void *)((longlong)pvVar9 + _Size),param_4,uVar3 + 1);
  return param_1;
}


/* [VA: 0x140388340 | MOBILeditForensic.exe.c:564513] */
QString * FUN_140388340(QString *param_1,QString *param_2)

{
  param_1[0x10] = (QString)0xff;
  if (param_2[0x10] != (QString)0xff) {
    if (param_2[0x10] != (QString)0x0) {
      QIcon::QIcon((QIcon *)param_1,(QIcon *)param_2);
      QString::QString(param_1 + 8,param_2 + 8);
      param_1[0x10] = (QString)0x1;
      return param_1;
    }
    QString::QString(param_1,param_2);
    param_1[0x10] = (QString)0x0;
  }
  return param_1;
}


/* [VA: 0x1403c12e0 | MOBILeditForensic.exe.c:607279] */
longlong * FUN_1403c12e0(longlong *param_1,QJsonArray *param_2)

{
  int *piVar1;
  uint *puVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  bool bVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  bool bVar16;
  bool bVar17;
  bool bVar18;
  bool bVar19;
  bool bVar20;
  int iVar21;
  int iVar22;
  QArrayData *pQVar23;
  QJsonValue *pQVar24;
  undefined8 *puVar25;
  QString *pQVar26;
  longlong *plVar27;
  longlong *plVar28;
  longlong *plVar29;
  longlong lVar30;
  QTextStream *this;
  longlong lVar31;
  uint uVar32;
  uint uVar33;
  uint uVar34;
  byte bVar35;
  QArrayData *local_res18;
  QString local_res20 [8];
  QJsonObject local_1f0 [24];
  longlong *local_1d8;
  longlong *plStack_1d0;
  QString local_1c8 [32];
  longlong *local_1a8;
  longlong *plStack_1a0;
  QTypedArrayData<> *local_188;
  QTypedArrayData<> *local_180;
  QTypedArrayData<> *local_178;
  QTypedArrayData<> *local_170;
  QTypedArrayData<> *local_168;
  QTypedArrayData<> *local_160;
  QTypedArrayData<> *local_158;
  QTypedArrayData<> *local_150;
  QTypedArrayData<> *local_148;
  QTypedArrayData<> *local_140;
  QTypedArrayData<> *local_138;
  QTypedArrayData<> *local_130;
  QTypedArrayData<> *local_128;
  QTypedArrayData<> *local_120;
  QTypedArrayData<> *local_118;
  QTypedArrayData<> *local_110;
  QJsonArray *local_108;
  int local_100;
  QString local_f8 [8];
  QString local_f0 [8];
  undefined8 *local_e8 [2];
  QJsonValue local_d8 [32];
  int local_b8;
  undefined8 *local_b0;
  undefined8 *local_a8;
  undefined8 *local_a0;
  undefined8 *local_98;
  QString local_90 [24];
  QString local_78 [24];
  QString local_60 [32];
  
  pQVar23 = QArrayData::sharedNull();
  *param_1 = (longlong)pQVar23;
  bVar35 = 1;
  bVar17 = false;
  bVar16 = false;
  bVar15 = false;
  bVar14 = false;
  bVar13 = false;
  bVar12 = false;
  bVar11 = false;
  bVar10 = false;
  bVar9 = false;
  bVar8 = false;
  bVar7 = false;
  bVar6 = false;
  bVar5 = false;
  bVar4 = false;
  bVar3 = false;
  QJsonArray::begin(param_2);
  QJsonArray::end(param_2);
  if (local_100 != local_b8) {
    do {
      plVar29 = (longlong *)0x0;
      QJsonArray::at(local_108,(int)local_d8);
      bVar18 = QJsonValue::isObject(local_d8);
      if (bVar18) {
        QJsonValue::toObject(local_d8);
        local_188 = QString::fromAscii_helper("type",4);
        pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,(QString *)&local_1a8);
        QJsonValue::toString(pQVar24);
        QJsonValue::~QJsonValue((QJsonValue *)&local_1a8);
        QString::~QString((QString *)&local_188);
        local_1d8 = (longlong *)0x0;
        plStack_1d0 = (longlong *)0x0;
        bVar18 = QString::operator==(local_res20,"pin");
        plVar27 = plVar29;
        if (bVar18) {
          puVar25 = (undefined8 *)FUN_140e361a4(0x48);
          local_98 = puVar25;
          if (puVar25 != (undefined8 *)0x0) {
            local_178 = QString::fromAscii_helper("pattern",7);
            pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
            pQVar26 = (QString *)QJsonValue::toString(pQVar24);
            local_180 = QString::fromAscii_helper("size",4);
            pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,(QString *)&local_1a8);
            bVar35 = bVar35 | 0x1e;
            iVar21 = QJsonValue::toInt(pQVar24,0);
            plVar27 = FUN_140409700(puVar25,iVar21,pQVar26);
          }
          plVar28 = (longlong *)FUN_140e361a4(0x18);
          if (plVar28 != (longlong *)0x0) {
            *plVar28 = 0;
            plVar28[1] = 0;
            *(undefined4 *)(plVar28 + 1) = 1;
            *(undefined4 *)((longlong)plVar28 + 0xc) = 1;
            *plVar28 = (longlong)std::_Ref_count<>::vftable;
            plVar28[2] = (longlong)plVar27;
            plVar29 = plVar28;
          }
          local_1d8 = plVar27;
          plStack_1d0 = plVar29;
          if ((bVar35 & 0x10) != 0) {
            bVar35 = bVar35 & 0xef;
            QJsonValue::~QJsonValue((QJsonValue *)&local_1a8);
          }
          if ((bVar35 & 8) != 0) {
            bVar35 = bVar35 & 0xf7;
            QString::~QString((QString *)&local_180);
          }
          if ((bVar35 & 4) != 0) {
            bVar35 = bVar35 & 0xfb;
            QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
          }
          if ((bVar35 & 2) != 0) {
            bVar35 = bVar35 & 0xfd;
            QString::~QString((QString *)&local_178);
          }
LAB_1403c1fdb:
          if (plVar27 != (longlong *)0x0) {
            QJsonObject::operator=((QJsonObject *)(plVar27 + 1),local_1f0);
            puVar2 = (uint *)*param_1;
            uVar32 = puVar2[2] & 0x7fffffff;
            uVar34 = puVar2[1] + 1;
            if ((*puVar2 < 2) && (uVar34 <= uVar32)) {
              lVar30 = *param_1;
              puVar25 = (undefined8 *)
                        ((longlong)*(int *)(lVar30 + 4) * 0x10 + *(longlong *)(lVar30 + 0x10) +
                        lVar30);
              *puVar25 = 0;
              puVar25[1] = 0;
              if (plVar29 != (longlong *)0x0) {
                LOCK();
                *(int *)(plVar29 + 1) = (int)plVar29[1] + 1;
                UNLOCK();
              }
              *puVar25 = plVar27;
              puVar25[1] = plVar29;
              *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
            }
            else {
              if (plVar29 != (longlong *)0x0) {
                LOCK();
                *(int *)(plVar29 + 1) = (int)plVar29[1] + 1;
                UNLOCK();
              }
              local_1a8 = local_1d8;
              plStack_1a0 = plStack_1d0;
              if (uVar32 < uVar34) {
                uVar33 = *(int *)(*param_1 + 4) + 1;
              }
              else {
                uVar33 = *(uint *)(*param_1 + 8) & 0x7fffffff;
              }
              FUN_140385cb0(param_1,uVar33,-(uint)(uVar32 < uVar34) & 8);
              lVar30 = *param_1;
              lVar31 = (longlong)*(int *)(lVar30 + 4) * 0x10 + *(longlong *)(lVar30 + 0x10);
              *(longlong **)(lVar31 + lVar30) = plVar27;
              *(longlong **)(lVar31 + 8 + lVar30) = plVar29;
              local_1a8 = (longlong *)0x0;
              plStack_1a0 = (longlong *)0x0;
              *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
            }
          }
        }
        else {
          bVar18 = QString::operator==(local_res20,"dictionary");
          if (bVar18) {
            puVar25 = (undefined8 *)FUN_140e361a4(0x30);
            local_b0 = puVar25;
            if (puVar25 != (undefined8 *)0x0) {
              local_170 = QString::fromAscii_helper("path",4);
              pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
              pQVar26 = (QString *)QJsonValue::toString(pQVar24);
              bVar35 = bVar35 | 0xe0;
              plVar27 = FUN_140408740(puVar25,pQVar26);
            }
            plVar28 = (longlong *)FUN_140e361a4(0x18);
            if (plVar28 != (longlong *)0x0) {
              *plVar28 = 0;
              plVar28[1] = 0;
              *(undefined4 *)(plVar28 + 1) = 1;
              *(undefined4 *)((longlong)plVar28 + 0xc) = 1;
              *plVar28 = (longlong)std::_Ref_count<>::vftable;
              plVar28[2] = (longlong)plVar27;
              plVar29 = plVar28;
            }
            local_1d8 = plVar27;
            plStack_1d0 = plVar29;
            if ((char)bVar35 < '\0') {
              bVar35 = bVar35 & 0x7f;
              QString::~QString(local_f8);
            }
            if ((bVar35 & 0x40) != 0) {
              bVar35 = bVar35 & 0xbf;
              QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
            }
            if ((bVar35 & 0x20) != 0) {
              bVar35 = bVar35 & 0xdf;
              QString::~QString((QString *)&local_170);
            }
            goto LAB_1403c1fdb;
          }
          bVar18 = QString::operator==(local_res20,"gesture");
          if (bVar18) {
            puVar25 = (undefined8 *)FUN_140e361a4(0x40);
            local_a8 = puVar25;
            if (puVar25 != (undefined8 *)0x0) {
              local_160 = QString::fromAscii_helper("maxSize",7);
              pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,(QString *)&local_1a8);
              iVar21 = QJsonValue::toInt(pQVar24,0);
              local_168 = QString::fromAscii_helper("minSize",7);
              pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
              bVar6 = true;
              bVar5 = true;
              bVar4 = true;
              bVar3 = true;
              iVar22 = QJsonValue::toInt(pQVar24,0);
              plVar27 = FUN_140408ca0(puVar25,iVar22,iVar21);
            }
            plVar28 = (longlong *)FUN_140e361a4(0x18);
            if (plVar28 != (longlong *)0x0) {
              *plVar28 = 0;
              plVar28[1] = 0;
              *(undefined4 *)(plVar28 + 1) = 1;
              *(undefined4 *)((longlong)plVar28 + 0xc) = 1;
              *plVar28 = (longlong)std::_Ref_count<>::vftable;
              plVar28[2] = (longlong)plVar27;
              plVar29 = plVar28;
            }
            local_1d8 = plVar27;
            plStack_1d0 = plVar29;
            if (bVar3) {
              bVar3 = false;
              QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
            }
            if (bVar4) {
              bVar4 = false;
              QString::~QString((QString *)&local_168);
            }
            if (bVar5) {
              bVar5 = false;
              QJsonValue::~QJsonValue((QJsonValue *)&local_1a8);
            }
            if (bVar6) {
              bVar6 = false;
              QString::~QString((QString *)&local_160);
            }
            goto LAB_1403c1fdb;
          }
          bVar18 = QString::operator==(local_res20,"smart");
          if (bVar18) {
            local_res18 = QArrayData::sharedNull();
            local_158 = QString::fromAscii_helper("caseSensitive",0xd);
            pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
            bVar18 = QJsonValue::toBool(pQVar24,false);
            QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
            QString::~QString((QString *)&local_158);
            if (bVar18) {
              uVar32 = *(uint *)(local_res18 + 8) & 0x7fffffff;
              uVar34 = *(uint *)(local_res18 + 4) + 1;
              if ((1 < *(uint *)local_res18) || (uVar32 < uVar34)) {
                if (uVar32 < uVar34) {
                  uVar33 = *(uint *)(local_res18 + 4) + 1;
                }
                else {
                  uVar33 = *(uint *)(local_res18 + 8) & 0x7fffffff;
                }
                FUN_1403c3000((longlong *)&local_res18,uVar33,-(uint)(uVar32 < uVar34) & 8);
              }
              *(undefined4 *)
               (local_res18 +
               *(longlong *)(local_res18 + 0x10) + (longlong)(int)*(uint *)(local_res18 + 4) * 4) =
                   0;
              *(uint *)(local_res18 + 4) = *(uint *)(local_res18 + 4) + 1;
            }
            local_150 = QString::fromAscii_helper("camelCase",9);
            pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
            bVar18 = QJsonValue::toBool(pQVar24,false);
            QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
            QString::~QString((QString *)&local_150);
            if (bVar18) {
              uVar32 = *(uint *)(local_res18 + 8) & 0x7fffffff;
              uVar34 = *(uint *)(local_res18 + 4) + 1;
              if ((1 < *(uint *)local_res18) || (uVar32 < uVar34)) {
                if (uVar32 < uVar34) {
                  uVar33 = *(uint *)(local_res18 + 4) + 1;
                }
                else {
                  uVar33 = *(uint *)(local_res18 + 8) & 0x7fffffff;
                }
                FUN_1403c3000((longlong *)&local_res18,uVar33,-(uint)(uVar32 < uVar34) & 8);
              }
              *(undefined4 *)
               (local_res18 +
               *(longlong *)(local_res18 + 0x10) + (longlong)(int)*(uint *)(local_res18 + 4) * 4) =
                   2;
              *(uint *)(local_res18 + 4) = *(uint *)(local_res18 + 4) + 1;
            }
            local_148 = QString::fromAscii_helper("lowerCase",9);
            pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
            bVar18 = QJsonValue::toBool(pQVar24,false);
            QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
            QString::~QString((QString *)&local_148);
            if (bVar18) {
              uVar32 = *(uint *)(local_res18 + 8) & 0x7fffffff;
              uVar34 = *(uint *)(local_res18 + 4) + 1;
              if ((1 < *(uint *)local_res18) || (uVar32 < uVar34)) {
                if (uVar32 < uVar34) {
                  uVar33 = *(uint *)(local_res18 + 4) + 1;
                }
                else {
                  uVar33 = *(uint *)(local_res18 + 8) & 0x7fffffff;
                }
                FUN_1403c3000((longlong *)&local_res18,uVar33,-(uint)(uVar32 < uVar34) & 8);
              }
              *(undefined4 *)
               (local_res18 +
               *(longlong *)(local_res18 + 0x10) + (longlong)(int)*(uint *)(local_res18 + 4) * 4) =
                   1;
              *(uint *)(local_res18 + 4) = *(uint *)(local_res18 + 4) + 1;
            }
            local_140 = QString::fromAscii_helper("upperCase",9);
            pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
            bVar18 = QJsonValue::toBool(pQVar24,false);
            QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
            QString::~QString((QString *)&local_140);
            if (bVar18) {
              uVar32 = *(uint *)(local_res18 + 8) & 0x7fffffff;
              uVar34 = *(uint *)(local_res18 + 4) + 1;
              if ((1 < *(uint *)local_res18) || (uVar32 < uVar34)) {
                if (uVar32 < uVar34) {
                  uVar33 = *(uint *)(local_res18 + 4) + 1;
                }
                else {
                  uVar33 = *(uint *)(local_res18 + 8) & 0x7fffffff;
                }
                FUN_1403c3000((longlong *)&local_res18,uVar33,-(uint)(uVar32 < uVar34) & 8);
              }
              *(undefined4 *)
               (local_res18 +
               *(longlong *)(local_res18 + 0x10) + (longlong)(int)*(uint *)(local_res18 + 4) * 4) =
                   3;
              *(uint *)(local_res18 + 4) = *(uint *)(local_res18 + 4) + 1;
            }
            local_138 = QString::fromAscii_helper("isFile",6);
            pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
            bVar18 = QJsonValue::toBool(pQVar24,false);
            QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
            QString::~QString((QString *)&local_138);
            puVar25 = (undefined8 *)FUN_140e361a4(0x78);
            local_a0 = puVar25;
            if (puVar25 != (undefined8 *)0x0) {
              local_110 = QString::fromAscii_helper("mangleNumbers",0xd);
              pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_60);
              bVar19 = QJsonValue::toBool(pQVar24,false);
              local_118 = QString::fromAscii_helper("mangleWords",0xb);
              pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_78);
              bVar20 = QJsonValue::toBool(pQVar24,false);
              local_120 = QString::fromAscii_helper("maxSize",7);
              pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_90);
              iVar21 = QJsonValue::toInt(pQVar24,0);
              local_128 = QString::fromAscii_helper("minSize",7);
              pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,(QString *)&local_1a8);
              iVar22 = QJsonValue::toInt(pQVar24,0);
              local_130 = QString::fromAscii_helper("data",4);
              pQVar24 = (QJsonValue *)QJsonObject::value(local_1f0,local_1c8);
              pQVar26 = (QString *)QJsonValue::toString(pQVar24);
              bVar17 = true;
              bVar16 = true;
              bVar15 = true;
              bVar14 = true;
              bVar13 = true;
              bVar12 = true;
              bVar11 = true;
              bVar10 = true;
              bVar9 = true;
              bVar8 = true;
              bVar7 = true;
              plVar27 = FUN_14040ac50(puVar25,pQVar26,(longlong *)&local_res18,iVar22,iVar21,bVar18,
                                      bVar20,bVar19);
            }
            plVar29 = (longlong *)FUN_140e361a4(0x18);
            if (plVar29 == (longlong *)0x0) {
              plVar29 = (longlong *)0x0;
            }
            else {
              *plVar29 = 0;
              plVar29[1] = 0;
              *(undefined4 *)(plVar29 + 1) = 1;
              *(undefined4 *)((longlong)plVar29 + 0xc) = 1;
              *plVar29 = (longlong)std::_Ref_count<>::vftable;
              plVar29[2] = (longlong)plVar27;
            }
            local_1d8 = plVar27;
            plStack_1d0 = plVar29;
            if (bVar7) {
              bVar7 = false;
              QString::~QString(local_f0);
            }
            if (bVar8) {
              bVar8 = false;
              QJsonValue::~QJsonValue((QJsonValue *)local_1c8);
            }
            if (bVar9) {
              bVar9 = false;
              QString::~QString((QString *)&local_130);
            }
            if (bVar10) {
              bVar10 = false;
              QJsonValue::~QJsonValue((QJsonValue *)&local_1a8);
            }
            if (bVar11) {
              bVar11 = false;
              QString::~QString((QString *)&local_128);
            }
            if (bVar12) {
              bVar12 = false;
              QJsonValue::~QJsonValue((QJsonValue *)local_90);
            }
            if (bVar13) {
              bVar13 = false;
              QString::~QString((QString *)&local_120);
            }
            if (bVar14) {
              bVar14 = false;
              QJsonValue::~QJsonValue((QJsonValue *)local_78);
            }
            if (bVar15) {
              bVar15 = false;
              QString::~QString((QString *)&local_118);
            }
            if (bVar16) {
              bVar16 = false;
              QJsonValue::~QJsonValue((QJsonValue *)local_60);
            }
            if (bVar17) {
              bVar17 = false;
              QString::~QString((QString *)&local_110);
            }
            if (*(int *)local_res18 == 0) {
LAB_1403c1fb5:
              QArrayData::deallocate(local_res18,4,8);
            }
            else if (*(int *)local_res18 != -1) {
              LOCK();
              *(int *)local_res18 = *(int *)local_res18 + -1;
              UNLOCK();
              if (*(int *)local_res18 == 0) goto LAB_1403c1fb5;
            }
            goto LAB_1403c1fdb;
          }
          lVar30 = FUN_1400e1f80();
          puVar25 = FUN_140565240(lVar30,local_e8,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PasswordGenerator.cpp"
                                  ,0x7a);
          this = QTextStream::operator<<((QTextStream *)*puVar25,"Unknown generator type: ");
          QTextStream::operator<<(this,local_res20);
          plVar29 = plStack_1d0;
          if (local_e8[0] != (undefined8 *)0x0) {
            (**(code **)*local_e8[0])(local_e8[0],1);
            plVar29 = plStack_1d0;
          }
        }
        if (plVar29 != (longlong *)0x0) {
          LOCK();
          plVar27 = plVar29 + 1;
          lVar30 = *plVar27;
          *(int *)plVar27 = (int)*plVar27 + -1;
          UNLOCK();
          if ((int)lVar30 == 1) {
            (**(code **)*plVar29)(plVar29);
            LOCK();
            piVar1 = (int *)((longlong)plVar29 + 0xc);
            iVar21 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar21 == 1) {
              (**(code **)(*plVar29 + 8))(plVar29);
            }
          }
        }
        QString::~QString(local_res20);
        QJsonObject::~QJsonObject(local_1f0);
      }
      QJsonValue::~QJsonValue(local_d8);
      local_100 = local_100 + 1;
    } while (local_100 != local_b8);
  }
  return param_1;
}


/* [VA: 0x1403c2190 | MOBILeditForensic.exe.c:607810] */
void FUN_1403c2190(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403c219b. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,4,8);
  return;
}


/* [VA: 0x1403c21e0 | MOBILeditForensic.exe.c:607821] */
QString * FUN_1403c21e0(longlong param_1,QString *param_2)

{
  FUN_1403c2200(param_2,(QJsonObject *)(param_1 + 8));
  return param_2;
}


/* [VA: 0x1403c2200 | MOBILeditForensic.exe.c:607830] */
QString * FUN_1403c2200(QString *param_1,QJsonObject *param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  QJsonValue *pQVar4;
  undefined2 *puVar5;
  QString *pQVar6;
  QLocale *this;
  undefined8 uVar7;
  longlong lVar8;
  undefined8 *puVar9;
  QTextStream *this_00;
  QTypedArrayData<> *pQVar10;
  QTypedArrayData<> *local_res18;
  QTypedArrayData<> *local_res20;
  undefined2 uVar11;
  undefined2 uVar12;
  undefined4 uVar13;
  QTypedArrayData<> *local_c0;
  QString local_b8 [8];
  QString local_b0 [8];
  QTypedArrayData<> *local_a8;
  QString local_a0 [8];
  longlong local_98;
  QString local_90 [8];
  QTypedArrayData<> *local_88;
  QString local_80 [24];
  QTypedArrayData<> *local_68;
  QLocale local_60 [8];
  QString local_58 [24];
  QString local_40 [24];
  
  QString::QString(local_b8);
  local_68 = QString::fromAscii_helper("type",4);
  pQVar4 = (QJsonValue *)QJsonObject::value(param_2,local_58);
  QJsonValue::toString(pQVar4);
  QJsonValue::~QJsonValue((QJsonValue *)local_58);
  QString::~QString((QString *)&local_68);
  bVar1 = QString::operator==(local_a0,"pin");
  if (bVar1) {
    local_88 = QString::fromAscii_helper("pattern",7);
    pQVar4 = (QJsonValue *)QJsonObject::value(param_2,local_40);
    QJsonValue::toString(pQVar4);
    QJsonValue::~QJsonValue((QJsonValue *)local_40);
    QString::~QString((QString *)&local_88);
    if (*(int *)(local_98 + 4) == 0) {
      QCoreApplication::translate
                ((char *)&local_a8,"CPasswordGenerator","Test all PINs of length %1",0x41ce3438);
      uVar13 = 8;
      puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
      uVar11 = *puVar5;
      local_res20 = QString::fromAscii_helper("size",4);
      pQVar4 = (QJsonValue *)QJsonObject::value(param_2,local_80);
      iVar2 = QJsonValue::toInt(pQVar4,0);
      uVar12 = 0;
      pQVar6 = (QString *)QString::arg((QString *)&local_a8,&local_c0,iVar2,0,10,uVar11,uVar13);
      QString::operator=(local_b8,pQVar6);
      QString::~QString((QString *)&local_c0);
      QJsonValue::~QJsonValue((QJsonValue *)local_80);
      QString::~QString((QString *)&local_res20);
      pQVar6 = (QString *)&local_a8;
    }
    else {
      QCoreApplication::translate
                ((char *)&local_c0,"CPasswordGenerator",
                 "Test all PINs of length %1 matching mask %2",0);
      uVar13 = 0x10;
      puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
      uVar12 = *puVar5;
      local_a8 = QString::fromAscii_helper("size",4);
      pQVar4 = (QJsonValue *)QJsonObject::value(param_2,local_80);
      iVar2 = QJsonValue::toInt(pQVar4,0);
      uVar11 = 0;
      pQVar6 = (QString *)QString::arg((QString *)&local_c0,local_b0,iVar2,0,10,uVar12,uVar13);
      puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
      uVar13 = CONCAT22(uVar11,*puVar5);
      pQVar6 = (QString *)QString::arg(pQVar6,local_90,&local_98,0,uVar13);
      uVar12 = (undefined2)((uint)uVar13 >> 0x10);
      QString::operator=(local_b8,pQVar6);
      QString::~QString(local_90);
      QString::~QString(local_b0);
      QJsonValue::~QJsonValue((QJsonValue *)local_80);
      QString::~QString((QString *)&local_a8);
      pQVar6 = (QString *)&local_c0;
    }
    QString::~QString(pQVar6);
    pQVar6 = (QString *)&local_98;
  }
  else {
    bVar1 = QString::operator==(local_a0,"gesture");
    if (bVar1) {
      local_res18 = QString::fromAscii_helper("minSize",7);
      pQVar4 = (QJsonValue *)QJsonObject::value(param_2,local_80);
      iVar2 = QJsonValue::toInt(pQVar4,0);
      QJsonValue::~QJsonValue((QJsonValue *)local_80);
      QString::~QString((QString *)&local_res18);
      local_res18 = QString::fromAscii_helper("maxSize",7);
      pQVar4 = (QJsonValue *)QJsonObject::value(param_2,local_80);
      iVar3 = QJsonValue::toInt(pQVar4,0);
      QJsonValue::~QJsonValue((QJsonValue *)local_80);
      QString::~QString((QString *)&local_res18);
      if (iVar2 == iVar3) {
        QCoreApplication::translate
                  ((char *)&local_res20,"CPasswordGenerator",
                   "Test all patterns fitting in grid 3x3 of exact length %1",0);
        uVar13 = 0x40;
        puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
        uVar12 = 0;
        pQVar6 = (QString *)QString::arg((QString *)&local_res20,local_b0,iVar2,0,10,*puVar5,uVar13)
        ;
        QString::operator=(local_b8,pQVar6);
        QString::~QString(local_b0);
        pQVar6 = (QString *)&local_res20;
      }
      else {
        QCoreApplication::translate
                  ((char *)&local_c0,"CPasswordGenerator",
                   "Test all patterns fitting in grid 3x3 of minimal length %1 and maximal length %2"
                   ,0);
        uVar13 = 0x20;
        puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
        pQVar6 = (QString *)QString::arg((QString *)&local_c0,local_90,iVar2,0,10,*puVar5,uVar13);
        puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
        uVar12 = 0;
        pQVar6 = (QString *)QString::arg(pQVar6,local_b0,iVar3,0,10,*puVar5);
        QString::operator=(local_b8,pQVar6);
        QString::~QString(local_b0);
        QString::~QString(local_90);
        pQVar6 = (QString *)&local_c0;
      }
    }
    else {
      bVar1 = QString::operator==(local_a0,"dictionary");
      if (bVar1) {
        uVar11 = 0xffff;
        QCoreApplication::translate
                  ((char *)&local_c0,"CPasswordGenerator","Test all passwords from dictionary: %1",
                   0x41ce3658);
        puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
        uVar12 = *puVar5;
        local_res20 = QString::fromAscii_helper("path",4);
        pQVar4 = (QJsonValue *)QJsonObject::value(param_2,local_80);
        uVar7 = QJsonValue::toString(pQVar4);
        uVar13 = CONCAT22(uVar11,uVar12);
        pQVar6 = (QString *)QString::arg((QString *)&local_c0,local_b0,uVar7,0,uVar13);
        uVar12 = (undefined2)((uint)uVar13 >> 0x10);
        QString::operator=(local_b8,pQVar6);
        QString::~QString(local_b0);
        QString::~QString(local_90);
        QJsonValue::~QJsonValue((QJsonValue *)local_80);
        QString::~QString((QString *)&local_res20);
        pQVar6 = (QString *)&local_c0;
      }
      else {
        bVar1 = QString::operator==(local_a0,"smart");
        if (!bVar1) {
          lVar8 = FUN_1400e1f80();
          puVar9 = FUN_140565240(lVar8,&local_res18,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PasswordGenerator.cpp"
                                 ,0x42);
          this_00 = QTextStream::operator<<((QTextStream *)*puVar9,"Unknown type: ");
          QTextStream::operator<<(this_00,local_a0);
          if (local_res18 != (QTypedArrayData<> *)0x0) {
            (*(code *)**(undefined8 **)local_res18)();
          }
          pQVar10 = QString::fromAscii_helper((char *)&PTR_143021428,0);
          *(QTypedArrayData<> **)param_1 = pQVar10;
          goto LAB_1403c29de;
        }
        uVar12 = 0xffff;
        QCoreApplication::translate
                  ((char *)&local_res18,"CPasswordGenerator",
                   "Test passwords generated using personal information",0);
        QString::operator=(local_b8,(QString *)&local_res18);
        pQVar6 = (QString *)&local_res18;
      }
    }
  }
  QString::~QString(pQVar6);
  local_res18 = QString::fromAscii_helper("count",5);
  bVar1 = QJsonObject::contains(param_2,(QString *)&local_res18);
  QString::~QString((QString *)&local_res18);
  if (bVar1) {
    local_a8 = QString::fromAscii_helper("%1 passwords",0xc);
    puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
    uVar11 = *puVar5;
    this = (QLocale *)QLocale::QLocale(local_60);
    local_c0 = QString::fromAscii_helper("count",5);
    pQVar4 = (QJsonValue *)QJsonObject::value(param_2,local_80);
    QJsonValue::toInt(pQVar4,0);
    uVar7 = QLocale::toString(this,(int)&local_88);
    pQVar6 = (QString *)QString::arg((QString *)&local_a8,local_90,uVar7,0,CONCAT22(uVar12,uVar11));
    QString::fromUtf8((char *)&local_98,0x418fc39c);
    QString::append((QString *)&local_98,pQVar6);
    QString::QString((QString *)&local_res20,(QString *)&local_98);
    pQVar6 = (QString *)QString::fromUtf8((char *)local_b0,0x418fc398);
    QString::append((QString *)&local_res20,pQVar6);
    QString::~QString(local_b0);
    QString::append(local_b8,(QString *)&local_res20);
    QString::~QString((QString *)&local_res20);
    QString::~QString((QString *)&local_98);
    QString::~QString(local_90);
    QString::~QString((QString *)&local_88);
    QJsonValue::~QJsonValue((QJsonValue *)local_80);
    QString::~QString((QString *)&local_c0);
    QLocale::~QLocale(local_60);
    QString::~QString((QString *)&local_a8);
  }
  QString::QString(param_1,local_b8);
LAB_1403c29de:
  QString::~QString(local_a0);
  QString::~QString(local_b8);
  return param_1;
}


/* [VA: 0x1403c2a10 | MOBILeditForensic.exe.c:608049] */
char * FUN_1403c2a10(longlong param_1,char *param_2)

{
  FUN_1403c2a30(param_2,(QJsonObject *)(param_1 + 8));
  return param_2;
}


/* [VA: 0x1403c2a30 | MOBILeditForensic.exe.c:608058] */
char * FUN_1403c2a30(char *param_1,QJsonObject *param_2)

{
  undefined2 uVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  QJsonValue *pQVar5;
  undefined2 *puVar6;
  QString *pQVar7;
  QFileInfo *this;
  undefined8 uVar8;
  longlong lVar9;
  undefined8 *puVar10;
  QTextStream *this_00;
  QTypedArrayData<> *pQVar11;
  QTypedArrayData<> *local_res18;
  QTypedArrayData<> *local_res20;
  undefined2 uVar12;
  QString local_88 [8];
  QTypedArrayData<> *local_80;
  QString local_78 [8];
  longlong local_70;
  QString local_68 [8];
  QTypedArrayData<> *local_60;
  QString local_58 [32];
  QString local_38 [32];
  
  local_80 = QString::fromAscii_helper("type",4);
  pQVar5 = (QJsonValue *)QJsonObject::value(param_2,local_38);
  QJsonValue::toString(pQVar5);
  QJsonValue::~QJsonValue((QJsonValue *)local_38);
  QString::~QString((QString *)&local_80);
  bVar2 = QString::operator==(local_88,"pin");
  if (bVar2) {
    local_60 = QString::fromAscii_helper("pattern",7);
    pQVar5 = (QJsonValue *)QJsonObject::value(param_2,local_58);
    QJsonValue::toString(pQVar5);
    QJsonValue::~QJsonValue((QJsonValue *)local_58);
    QString::~QString((QString *)&local_60);
    if (*(int *)(local_70 + 4) == 0) {
      QCoreApplication::translate((char *)&local_80,"CPasswordGenerator","PIN %1 digits",0x41ce3438)
      ;
      puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
      uVar1 = *puVar6;
      local_res20 = QString::fromAscii_helper("size",4);
      pQVar5 = (QJsonValue *)QJsonObject::value(param_2,local_38);
      iVar3 = QJsonValue::toInt(pQVar5,0);
      QString::arg((QString *)&local_80,param_1,iVar3,0,10,uVar1);
      QJsonValue::~QJsonValue((QJsonValue *)local_38);
      QString::~QString((QString *)&local_res20);
      pQVar7 = (QString *)&local_80;
    }
    else {
      QCoreApplication::translate
                ((char *)local_78,"CPasswordGenerator","PIN %1 digits (%2)",0x41ce3458);
      puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
      uVar1 = *puVar6;
      local_80 = QString::fromAscii_helper("size",4);
      pQVar5 = (QJsonValue *)QJsonObject::value(param_2,local_38);
      iVar3 = QJsonValue::toInt(pQVar5,0);
      uVar12 = 0;
      pQVar7 = (QString *)QString::arg(local_78,local_68,iVar3,0,10,uVar1);
      puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
      QString::arg(pQVar7,param_1,&local_70,0,CONCAT22(uVar12,*puVar6));
      QString::~QString(local_68);
      QJsonValue::~QJsonValue((QJsonValue *)local_38);
      QString::~QString((QString *)&local_80);
      pQVar7 = local_78;
    }
    QString::~QString(pQVar7);
    QString::~QString((QString *)&local_70);
  }
  else {
    bVar2 = QString::operator==(local_88,"gesture");
    if (bVar2) {
      local_res18 = QString::fromAscii_helper("minSize",7);
      pQVar5 = (QJsonValue *)QJsonObject::value(param_2,local_58);
      iVar3 = QJsonValue::toInt(pQVar5,0);
      QJsonValue::~QJsonValue((QJsonValue *)local_58);
      QString::~QString((QString *)&local_res18);
      local_res18 = QString::fromAscii_helper("maxSize",7);
      pQVar5 = (QJsonValue *)QJsonObject::value(param_2,local_58);
      iVar4 = QJsonValue::toInt(pQVar5,0);
      QJsonValue::~QJsonValue((QJsonValue *)local_58);
      QString::~QString((QString *)&local_res18);
      if (iVar3 == iVar4) {
        QCoreApplication::translate
                  ((char *)&local_res20,"CPasswordGenerator","Pattern 3x3 (%1)",0x41ce3488);
        puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
        QString::arg((QString *)&local_res20,param_1,iVar3,0,10,*puVar6);
        QString::~QString((QString *)&local_res20);
      }
      else {
        QCoreApplication::translate
                  ((char *)local_78,"CPasswordGenerator","Pattern 3x3 (%1-%2)",0x41ce3488);
        puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
        pQVar7 = (QString *)QString::arg(local_78,local_68,iVar3,0,10,*puVar6);
        puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
        QString::arg(pQVar7,param_1,iVar4,0,10,*puVar6);
        QString::~QString(local_68);
        QString::~QString(local_78);
      }
    }
    else {
      bVar2 = QString::operator==(local_88,"dictionary");
      if (bVar2) {
        uVar12 = 0xffff;
        QCoreApplication::translate
                  ((char *)local_78,"CPasswordGenerator","Dictionary %1",0x41ce34d0);
        puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
        uVar1 = *puVar6;
        local_res20 = QString::fromAscii_helper("path",4);
        pQVar5 = (QJsonValue *)QJsonObject::value(param_2,local_58);
        pQVar7 = (QString *)QJsonValue::toString(pQVar5);
        this = (QFileInfo *)QFileInfo::QFileInfo((QFileInfo *)&local_60,pQVar7);
        uVar8 = QFileInfo::baseName(this);
        QString::arg(local_78,param_1,uVar8,0,CONCAT22(uVar12,uVar1));
        QString::~QString(local_68);
        QFileInfo::~QFileInfo((QFileInfo *)&local_60);
        QString::~QString((QString *)&local_70);
        QJsonValue::~QJsonValue((QJsonValue *)local_58);
        QString::~QString((QString *)&local_res20);
        QString::~QString(local_78);
      }
      else {
        bVar2 = QString::operator==(local_88,"smart");
        if (bVar2) {
          QCoreApplication::translate(param_1,"CPasswordGenerator","Known identifiers",0);
        }
        else {
          lVar9 = FUN_1400e1f80();
          puVar10 = FUN_140565240(lVar9,&local_res18,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PasswordGenerator.cpp"
                                  ,0x24);
          this_00 = QTextStream::operator<<((QTextStream *)*puVar10,"Unknown type: ");
          QTextStream::operator<<(this_00,local_88);
          if (local_res18 != (QTypedArrayData<> *)0x0) {
            (*(code *)**(undefined8 **)local_res18)(local_res18,1);
          }
          pQVar11 = QString::fromAscii_helper("Unknown",7);
          *(QTypedArrayData<> **)param_1 = pQVar11;
        }
      }
    }
  }
  QString::~QString(local_88);
  return param_1;
}


/* [VA: 0x1403c3000 | MOBILeditForensic.exe.c:608210] */
void FUN_1403c3000(longlong *param_1,int param_2,undefined4 param_3)

{
  void *_Src;
  int iVar1;
  longlong lVar2;
  int *piVar3;
  QArrayData *pQVar4;
  
  pQVar4 = QArrayData::allocate(4,8,(longlong)param_2,param_3);
  if (pQVar4 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar4 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar2 = *param_1;
  _Src = (void *)(*(longlong *)(lVar2 + 0x10) + lVar2);
  memcpy(pQVar4 + *(longlong *)(pQVar4 + 0x10),_Src,
         (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 4 + lVar2) - (longlong)_Src
         & 0xfffffffffffffffc);
  *(uint *)(pQVar4 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar4 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar3 = (int *)*param_1;
  if (*piVar3 != 0) {
    if (*piVar3 == -1) goto LAB_1403c30b3;
    LOCK();
    iVar1 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1403c30b3;
  }
  QArrayData::deallocate((QArrayData *)*param_1,4,8);
LAB_1403c30b3:
  *param_1 = (longlong)pQVar4;
  return;
}


/* [VA: 0x1403c30d0 | MOBILeditForensic.exe.c:608248] */
void FUN_1403c30d0(longlong *param_1,longlong param_2,longlong param_3)

{
  int iVar1;
  
  FUN_1403c49a0(param_1);
  iVar1 = (int)(param_3 - param_2 >> 2);
  if (iVar1 < 1) {
    iVar1 = 1;
  }
                    // WARNING: Could not recover jumptable at 0x0001403c3107. Too many branches
                    // WARNING: Treating indirect jump as call
  QHashData::rehash((QHashData *)*param_1,-iVar1);
  return;
}


/* [VA: 0x1403c3110 | MOBILeditForensic.exe.c:608266] */
undefined8 * FUN_1403c3110(undefined8 *param_1,longlong *param_2)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong *plVar5;
  longlong *plVar6;
  
  plVar6 = (longlong *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  plVar4 = (longlong *)FUN_140e361a4(0x18);
  plVar5 = plVar6;
  if (plVar4 != (longlong *)0x0) {
    *plVar4 = 0;
    plVar4[1] = 0;
    *(undefined4 *)(plVar4 + 1) = 1;
    *(undefined4 *)((longlong)plVar4 + 0xc) = 1;
    *plVar4 = (longlong)std::_Ref_count<>::vftable;
    plVar4[2] = (longlong)param_2;
    plVar5 = plVar4;
  }
  *param_1 = param_2;
  param_1[1] = plVar5;
  if ((param_2 != (longlong *)0x0) && ((param_2[3] == 0 || (*(int *)(param_2[3] + 8) == 0)))) {
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      *(int *)(plVar5 + 1) = (int)plVar5[1] + 1;
      UNLOCK();
    }
    plVar5 = (longlong *)param_1[1];
    plVar4 = plVar6;
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      *(int *)((longlong)plVar5 + 0xc) = *(int *)((longlong)plVar5 + 0xc) + 1;
      UNLOCK();
      plVar6 = plVar5;
      plVar4 = param_2;
    }
    param_2[2] = (longlong)plVar4;
    plVar4 = (longlong *)param_2[3];
    param_2[3] = (longlong)plVar6;
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar4 + 8))();
      }
    }
    if (plVar5 != (longlong *)0x0) {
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
    }
  }
  return param_1;
}


/* [VA: 0x1403c3230 | MOBILeditForensic.exe.c:608344] */
longlong * FUN_1403c3230(longlong *param_1,longlong *param_2)

{
  QJsonObject *pQVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  QJsonObject *this;
  QJsonObject *pQVar8;
  QArrayData *pQVar9;
  QMapDataBase *pQVar10;
  QMapNodeBase *pQVar11;
  QJsonObject *pQVar12;
  QJsonObject *pQVar13;
  
  piVar4 = (int *)*param_2;
  if (*piVar4 == 0) {
    uVar2 = *(uint *)(*param_2 + 8);
    if ((int)uVar2 < 0) {
      pQVar9 = QArrayData::allocate(0x18,8,uVar2 & 0x7fffffff,0);
      *param_1 = (longlong)pQVar9;
      if (pQVar9 == (QArrayData *)0x0) {
        qBadAlloc();
      }
      *(uint *)(*param_1 + 8) = *(uint *)(*param_1 + 8) | 0x80000000;
    }
    else {
      pQVar9 = QArrayData::allocate(0x18,8,(longlong)*(int *)(*param_2 + 4),0);
      *param_1 = (longlong)pQVar9;
      if (pQVar9 == (QArrayData *)0x0) {
        qBadAlloc();
      }
    }
    lVar5 = *param_1;
    if ((*(uint *)(lVar5 + 8) & 0x7fffffff) != 0) {
      lVar6 = *param_2;
      lVar7 = *(longlong *)(lVar6 + 0x10);
      iVar3 = *(int *)(lVar6 + 4);
      pQVar12 = (QJsonObject *)(*(longlong *)(lVar5 + 0x10) + lVar5);
      pQVar8 = (QJsonObject *)(lVar7 + lVar6);
      while (this = pQVar12, pQVar8 != (QJsonObject *)(lVar7 + (longlong)iVar3 * 0x18 + lVar6)) {
        pQVar12 = this + 0x18;
        pQVar13 = pQVar8 + 0x18;
        QJsonObject::QJsonObject(this,pQVar8);
        piVar4 = *(int **)(pQVar8 + 0x10);
        if (*piVar4 == 0) {
          pQVar10 = QMapDataBase::createData();
          *(QMapDataBase **)(this + 0x10) = pQVar10;
          pQVar1 = pQVar8 + 0x10;
          pQVar8 = pQVar13;
          if (*(Color **)(*(longlong *)pQVar1 + 0x10) != (Color *)0x0) {
            pQVar11 = FUN_14038a420(*(Color **)(*(longlong *)pQVar1 + 0x10),pQVar10);
            *(QMapNodeBase **)(*(longlong *)(this + 0x10) + 0x10) = pQVar11;
            QMapNodeBase::setParent
                      (*(QMapNodeBase **)(*(longlong *)(this + 0x10) + 0x10),
                       (QMapNodeBase *)(*(longlong *)(this + 0x10) + 8));
            QMapDataBase::recalcMostLeftNode(*(QMapDataBase **)(this + 0x10));
          }
        }
        else {
          if (*piVar4 != -1) {
            LOCK();
            *piVar4 = *piVar4 + 1;
            UNLOCK();
          }
          *(undefined8 *)(this + 0x10) = *(undefined8 *)(pQVar8 + 0x10);
          pQVar8 = pQVar13;
        }
      }
      *(undefined4 *)(*param_1 + 4) = *(undefined4 *)(*param_2 + 4);
    }
  }
  else {
    if (*piVar4 != -1) {
      LOCK();
      *piVar4 = *piVar4 + 1;
      UNLOCK();
    }
    *param_1 = *param_2;
  }
  return param_1;
}


/* [VA: 0x1403cb380 | MOBILeditForensic.exe.c:614886] */
void FUN_1403cb380(void)

{
  undefined8 *puVar1;
  QFileInfo *pQVar2;
  QDir *this;
  QString *pQVar3;
  QTypedArrayData<> *local_res8;
  QTypedArrayData<> *local_res10;
  QFileInfo local_res18 [8];
  QString local_res20 [8];
  QDir local_38 [8];
  QFileInfo local_30 [8];
  undefined8 *local_28;
  undefined1 local_20;
  
  FUN_14040e3e0();
  if (DAT_143665cc0 == (undefined8 *)0x0) {
    local_28 = (undefined8 *)&DAT_143665cc8;
    local_20 = 1;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665cc8);
    if (DAT_143665cc0 == (undefined8 *)0x0) {
      DAT_143665cc0 = (undefined8 *)FUN_140e361a4(8);
      if (DAT_143665cc0 != (undefined8 *)0x0) {
        *DAT_143665cc0 = qutils::CResourcesManager::vftable;
      }
      DAT_143665cf0 = 1;
      local_28 = DAT_143665cc0;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665cc8);
  }
  puVar1 = DAT_143665cc0;
  local_res10 = QString::fromAscii_helper
                          ("c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\qunlocking.cpp"
                           ,0x47);
  pQVar2 = (QFileInfo *)QFileInfo::QFileInfo(local_30,(QString *)&local_res10);
  this = (QDir *)QFileInfo::dir(pQVar2);
  local_res8 = QString::fromAscii_helper("qunlocking.qrc",0xe);
  pQVar3 = (QString *)QDir::absoluteFilePath(this,local_res20);
  pQVar2 = (QFileInfo *)QFileInfo::QFileInfo(local_res18,pQVar3);
  FUN_1405daad0(puVar1,pQVar2);
  QString::~QString(local_res20);
  QString::~QString((QString *)&local_res8);
  QDir::~QDir(local_38);
  QFileInfo::~QFileInfo(local_30);
  QString::~QString((QString *)&local_res10);
  return;
}


/* [VA: 0x1403cb4c0 | MOBILeditForensic.exe.c:614937] */
void FUN_1403cb4c0(longlong *param_1,longlong *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 6) {
    FUN_1403cce30(param_1);
  }
  return;
}


/* [VA: 0x1403cb500 | MOBILeditForensic.exe.c:614948] */
void FUN_1403cb500(longlong *param_1,longlong *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 2) {
    if ((*param_1 != 0) && ((char)param_1[1] != '\0')) {
      clReleaseDevice();
    }
  }
  return;
}


/* [VA: 0x1403cb540 | MOBILeditForensic.exe.c:614961] */
undefined4 * FUN_1403cb540(longlong *param_1,void *param_2,undefined4 *param_3)

{
  ulonglong uVar1;
  undefined4 *puVar2;
  longlong lVar3;
  void *pvVar4;
  longlong lVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  undefined4 *_Dst;
  void *pvVar8;
  undefined4 *_Dst_00;
  size_t _Size;
  
  lVar3 = *param_1;
  lVar5 = param_1[1] - lVar3 >> 2;
  if (lVar5 == 0x3fffffffffffffff) {
                    // WARNING: Subroutine does not return
    FUN_1400f4140();
  }
  uVar1 = lVar5 + 1;
  uVar6 = param_1[2] - lVar3 >> 2;
  if (0x3fffffffffffffff - (uVar6 >> 1) < uVar6) {
LAB_1403cb6c4:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar6 = (uVar6 >> 1) + uVar6;
  uVar7 = uVar1;
  if (uVar1 <= uVar6) {
    uVar7 = uVar6;
  }
  if (0x3fffffffffffffff < uVar7) goto LAB_1403cb6c4;
  uVar6 = uVar7 * 4;
  if (uVar6 == 0) {
    _Dst_00 = (undefined4 *)0x0;
  }
  else if (uVar6 < 0x1000) {
    _Dst_00 = (undefined4 *)FUN_140e361a4(uVar6);
  }
  else {
    if (uVar6 + 0x27 <= uVar6) goto LAB_1403cb6c4;
    lVar5 = FUN_140e361a4(uVar6 + 0x27);
    if (lVar5 == 0) goto LAB_1403cb6bd;
    _Dst_00 = (undefined4 *)(lVar5 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)(_Dst_00 + -2) = lVar5;
  }
  puVar2 = _Dst_00 + ((longlong)param_2 - lVar3 >> 2);
  *puVar2 = *param_3;
  pvVar4 = (void *)*param_1;
  if (param_2 == (void *)param_1[1]) {
    _Size = param_1[1] - (longlong)pvVar4;
    _Dst = _Dst_00;
    param_2 = pvVar4;
  }
  else {
    memmove(_Dst_00,pvVar4,(longlong)param_2 - (longlong)pvVar4);
    _Dst = puVar2 + 1;
    _Size = param_1[1] - (longlong)param_2;
  }
  memmove(_Dst,param_2,_Size);
  pvVar4 = (void *)*param_1;
  if (pvVar4 != (void *)0x0) {
    pvVar8 = pvVar4;
    if ((0xfff < (param_1[2] - (longlong)pvVar4 & 0xfffffffffffffffcU)) &&
       (pvVar8 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar8)))) {
LAB_1403cb6bd:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  *param_1 = (longlong)_Dst_00;
  param_1[1] = (longlong)(_Dst_00 + uVar1);
  param_1[2] = (longlong)(_Dst_00 + uVar7);
  return puVar2;
}


/* [VA: 0x1403cb6d0 | MOBILeditForensic.exe.c:615043] */
undefined8 * FUN_1403cb6d0(longlong *param_1,undefined1 *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  longlong *plVar2;
  void *pvVar3;
  code *pcVar4;
  longlong lVar5;
  undefined8 uVar6;
  longlong lVar7;
  ulonglong uVar8;
  undefined1 *puVar9;
  longlong lVar10;
  undefined1 *puVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  undefined8 *puVar14;
  void *pvVar15;
  undefined8 *puVar16;
  ulonglong uVar17;
  
  lVar7 = *param_1;
  lVar10 = ((longlong)param_2 - lVar7) / 6 + ((longlong)param_2 - lVar7 >> 0x3f);
  lVar5 = (param_1[1] - lVar7) / 0x30;
  if (lVar5 == 0x555555555555555) {
    FUN_1403cd470();
    pcVar4 = (code *)swi(3);
    puVar14 = (undefined8 *)(*pcVar4)();
    return puVar14;
  }
  uVar1 = lVar5 + 1;
  uVar17 = (param_1[2] - lVar7) / 0x30;
  if (0x555555555555555 - (uVar17 >> 1) < uVar17) {
LAB_1403cb962:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar17 = (uVar17 >> 1) + uVar17;
  uVar8 = uVar1;
  if (uVar1 <= uVar17) {
    uVar8 = uVar17;
  }
  if (0x555555555555555 < uVar8) goto LAB_1403cb962;
  uVar17 = uVar8 * 0x30;
  if (uVar17 == 0) {
    puVar14 = (undefined8 *)0x0;
  }
  else if (uVar17 < 0x1000) {
    puVar14 = (undefined8 *)FUN_140e361a4(uVar17);
  }
  else {
    if (uVar17 + 0x27 <= uVar17) goto LAB_1403cb962;
    lVar7 = FUN_140e361a4(uVar17 + 0x27);
    if (lVar7 == 0) goto LAB_1403cb95b;
    puVar14 = (undefined8 *)(lVar7 + 0x27U & 0xffffffffffffffe0);
    puVar14[-1] = lVar7;
  }
  puVar16 = puVar14 + ((lVar10 >> 3) - (lVar10 >> 0x3f)) * 6;
  *puVar16 = *param_3;
  *(undefined1 *)(puVar16 + 1) = *(undefined1 *)(param_3 + 1);
  *param_3 = 0;
  *(undefined1 *)(param_3 + 1) = 0;
  puVar16[2] = 0;
  puVar16[3] = 0;
  puVar16[4] = 0;
  puVar16[5] = 0;
  uVar6 = param_3[3];
  puVar16[2] = param_3[2];
  puVar16[3] = uVar6;
  uVar6 = param_3[5];
  puVar16[4] = param_3[4];
  puVar16[5] = uVar6;
  param_3[4] = 0;
  param_3[5] = 0xf;
  *(undefined1 *)(param_3 + 2) = 0;
  puVar11 = (undefined1 *)param_1[1];
  puVar9 = (undefined1 *)*param_1;
  puVar12 = puVar14;
  if (param_2 != puVar11) {
    FUN_1403cbee0(puVar9,param_2,puVar14);
    puVar11 = (undefined1 *)param_1[1];
    puVar9 = param_2;
    puVar12 = puVar16 + 6;
  }
  FUN_1403cbee0(puVar9,puVar11,puVar12);
  plVar13 = (longlong *)*param_1;
  if (plVar13 != (longlong *)0x0) {
    plVar2 = (longlong *)param_1[1];
    for (; plVar13 != plVar2; plVar13 = plVar13 + 6) {
      FUN_1403cce30(plVar13);
    }
    pvVar3 = (void *)*param_1;
    pvVar15 = pvVar3;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar3) / 0x30) * 0x30)) &&
       (pvVar15 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar15)))) {
LAB_1403cb95b:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar15);
  }
  *param_1 = (longlong)puVar14;
  param_1[1] = (longlong)(puVar14 + uVar1 * 6);
  param_1[2] = (longlong)(puVar14 + uVar8 * 6);
  return puVar16;
}


/* [VA: 0x1403cb970 | MOBILeditForensic.exe.c:615153] */
undefined8 * FUN_1403cb970(longlong *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong lVar1;
  void *pvVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  longlong *plVar6;
  void *pvVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong lVar11;
  ulonglong uVar12;
  undefined8 *puVar13;
  
  lVar1 = *param_1;
  lVar11 = param_1[1] - lVar1 >> 5;
  if (lVar11 == 0x7ffffffffffffff) {
                    // WARNING: Subroutine does not return
    FUN_140313770();
  }
  uVar12 = lVar11 + 1;
  uVar4 = param_1[2] - lVar1 >> 5;
  if (0x7ffffffffffffff - (uVar4 >> 1) < uVar4) {
LAB_1403cbb5b:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar4 = (uVar4 >> 1) + uVar4;
  uVar5 = uVar12;
  if (uVar12 <= uVar4) {
    uVar5 = uVar4;
  }
  if (0x7ffffffffffffff < uVar5) goto LAB_1403cbb5b;
  uVar4 = uVar5 * 0x20;
  if (uVar4 == 0) {
    plVar9 = (longlong *)0x0;
  }
  else if (uVar4 < 0x1000) {
    plVar9 = (longlong *)FUN_140e361a4(uVar4);
  }
  else {
    if (uVar4 + 0x27 <= uVar4) goto LAB_1403cbb5b;
    lVar11 = FUN_140e361a4(uVar4 + 0x27);
    if (lVar11 == 0) goto LAB_1403cbb54;
    plVar9 = (longlong *)(lVar11 + 0x27U & 0xffffffffffffffe0);
    plVar9[-1] = lVar11;
  }
  puVar13 = (undefined8 *)(((longlong)param_2 - lVar1 & 0xffffffffffffffe0U) + (longlong)plVar9);
  *puVar13 = 0;
  puVar13[1] = 0;
  puVar13[2] = 0;
  puVar13[3] = 0;
  uVar3 = param_3[1];
  *puVar13 = *param_3;
  puVar13[1] = uVar3;
  uVar3 = param_3[3];
  puVar13[2] = param_3[2];
  puVar13[3] = uVar3;
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  plVar8 = (longlong *)param_1[1];
  plVar6 = (longlong *)*param_1;
  plVar10 = plVar9;
  if (param_2 != plVar8) {
    FUN_14030e6b0(plVar6,param_2,plVar9);
    plVar8 = (longlong *)param_1[1];
    plVar6 = param_2;
    plVar10 = puVar13 + 4;
  }
  FUN_14030e6b0(plVar6,plVar8,plVar10);
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_14030de00((longlong *)*param_1,(longlong *)param_1[1]);
    pvVar2 = (void *)*param_1;
    pvVar7 = pvVar2;
    if ((0xfff < (param_1[2] - (longlong)pvVar2 & 0xffffffffffffffe0U)) &&
       (pvVar7 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar7)))) {
LAB_1403cbb54:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  *param_1 = (longlong)plVar9;
  param_1[1] = (longlong)(plVar9 + uVar12 * 4);
  param_1[2] = (longlong)(plVar9 + uVar5 * 4);
  return puVar13;
}


/* [VA: 0x1403cbb70 | MOBILeditForensic.exe.c:615248] */
void FUN_1403cbb70(longlong *param_1,ulonglong param_2)

{
  undefined8 *puVar1;
  longlong *plVar2;
  void *pvVar3;
  code *pcVar4;
  longlong lVar5;
  ulonglong uVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  void *pvVar9;
  longlong lVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  ulonglong uVar13;
  
  if (0xfffffffffffffff < param_2) {
    FUN_1403cd490();
    pcVar4 = (code *)swi(3);
    (*pcVar4)();
    return;
  }
  lVar10 = param_1[1] - *param_1 >> 4;
  uVar6 = param_1[2] - *param_1 >> 4;
  if ((0xfffffffffffffff - (uVar6 >> 1) < uVar6) ||
     ((uVar6 = (uVar6 >> 1) + uVar6, uVar13 = param_2, param_2 <= uVar6 &&
      (uVar13 = uVar6, 0xfffffffffffffff < uVar6)))) {
LAB_1403cbd51:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar6 = uVar13 * 0x10;
  if (uVar6 == 0) {
    puVar12 = (undefined8 *)0x0;
  }
  else if (uVar6 < 0x1000) {
    puVar12 = (undefined8 *)FUN_140e361a4(uVar6);
  }
  else {
    if (uVar6 + 0x27 <= uVar6) goto LAB_1403cbd51;
    lVar5 = FUN_140e361a4(uVar6 + 0x27);
    if (lVar5 == 0) goto LAB_1403cbd4a;
    puVar12 = (undefined8 *)(lVar5 + 0x27U & 0xffffffffffffffe0);
    puVar12[-1] = lVar5;
  }
  puVar7 = puVar12 + lVar10 * 2;
  for (lVar10 = param_2 - lVar10; lVar10 != 0; lVar10 = lVar10 + -1) {
    *puVar7 = 0;
    *(undefined1 *)(puVar7 + 1) = 0;
    puVar7 = puVar7 + 2;
  }
  puVar1 = (undefined8 *)param_1[1];
  puVar7 = puVar12;
  for (puVar8 = (undefined8 *)*param_1; puVar8 != puVar1; puVar8 = puVar8 + 2) {
    *puVar7 = *puVar8;
    *(undefined1 *)(puVar7 + 1) = *(undefined1 *)(puVar8 + 1);
    *puVar8 = 0;
    *(undefined1 *)(puVar8 + 1) = 0;
    puVar7 = puVar7 + 2;
  }
  plVar11 = (longlong *)*param_1;
  if (plVar11 != (longlong *)0x0) {
    plVar2 = (longlong *)param_1[1];
    for (; plVar11 != plVar2; plVar11 = plVar11 + 2) {
      if ((*plVar11 != 0) && ((char)plVar11[1] != '\0')) {
        clReleaseDevice();
      }
    }
    pvVar3 = (void *)*param_1;
    pvVar9 = pvVar3;
    if ((0xfff < (param_1[2] - (longlong)pvVar3 & 0xfffffffffffffff0U)) &&
       (pvVar9 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar9)))) {
LAB_1403cbd4a:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar9);
  }
  *param_1 = (longlong)puVar12;
  param_1[1] = (longlong)(puVar12 + param_2 * 2);
  param_1[2] = (longlong)(puVar12 + uVar13 * 2);
  return;
}


/* [VA: 0x1403cbd60 | MOBILeditForensic.exe.c:615336] */
void FUN_1403cbd60(longlong *param_1,ulonglong param_2)

{
  undefined8 *puVar1;
  void *pvVar2;
  code *pcVar3;
  undefined8 *puVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  undefined8 *puVar7;
  void *pvVar8;
  undefined8 *puVar9;
  longlong lVar10;
  longlong lVar11;
  
  if (0x1fffffffffffffff < param_2) {
    FUN_1403cd4b0();
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  lVar11 = param_1[1] - *param_1 >> 3;
  uVar6 = param_1[2] - *param_1 >> 3;
  if ((0x1fffffffffffffff - (uVar6 >> 1) < uVar6) ||
     ((uVar6 = (uVar6 >> 1) + uVar6, uVar5 = param_2, param_2 <= uVar6 &&
      (uVar5 = uVar6, 0x1fffffffffffffff < uVar6)))) {
LAB_1403cbeca:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar6 = uVar5 * 8;
  if (uVar6 == 0) {
    puVar9 = (undefined8 *)0x0;
  }
  else if (uVar6 < 0x1000) {
    puVar9 = (undefined8 *)FUN_140e361a4(uVar6);
  }
  else {
    if (uVar6 + 0x27 <= uVar6) goto LAB_1403cbeca;
    lVar10 = FUN_140e361a4(uVar6 + 0x27);
    if (lVar10 == 0) goto LAB_1403cbec3;
    puVar9 = (undefined8 *)(lVar10 + 0x27U & 0xffffffffffffffe0);
    puVar9[-1] = lVar10;
  }
  lVar10 = param_2 - lVar11;
  if (lVar10 != 0) {
    memset(puVar9 + lVar11,0,lVar10 * 8);
  }
  puVar1 = (undefined8 *)param_1[1];
  puVar4 = puVar9;
  for (puVar7 = (undefined8 *)*param_1; puVar7 != puVar1; puVar7 = puVar7 + 1) {
    *puVar4 = *puVar7;
    *puVar7 = 0;
    puVar4 = puVar4 + 1;
  }
  pvVar2 = (void *)*param_1;
  if (pvVar2 != (void *)0x0) {
    pvVar8 = pvVar2;
    if ((0xfff < (param_1[2] - (longlong)pvVar2 & 0xfffffffffffffff8U)) &&
       (pvVar8 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar8)))) {
LAB_1403cbec3:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  *param_1 = (longlong)puVar9;
  param_1[1] = (longlong)(puVar9 + param_2);
  param_1[2] = (longlong)(puVar9 + uVar5);
  return;
}


/* [VA: 0x1403cbee0 | MOBILeditForensic.exe.c:615411] */
undefined8 * FUN_1403cbee0(undefined1 *param_1,undefined1 *param_2,undefined8 *param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined8 uVar3;
  undefined1 *puVar4;
  undefined8 *puVar5;
  
  puVar5 = param_3;
  if (param_1 != param_2) {
    puVar4 = param_1 + 8;
    do {
      puVar1 = puVar4 + 0x30;
      *puVar5 = *(undefined8 *)(puVar4 + -8);
      puVar2 = puVar4 + 0x28;
      puVar1[(longlong)param_3 + (-0x30 - (longlong)param_1)] = *puVar4;
      puVar5 = puVar5 + 6;
      *(undefined8 *)(puVar4 + -8) = 0;
      *puVar4 = 0;
      *(undefined8 *)(puVar1 + (longlong)param_3 + (-0x28 - (longlong)param_1)) = 0;
      *(undefined8 *)((longlong)(puVar1 + (longlong)param_3 + (-0x28 - (longlong)param_1)) + 8) = 0;
      *(undefined8 *)(puVar1 + (longlong)param_3 + (-0x18 - (longlong)param_1)) = 0;
      *(undefined8 *)(puVar1 + (longlong)param_3 + (-0x10 - (longlong)param_1)) = 0;
      uVar3 = *(undefined8 *)(puVar4 + 0x10);
      *(undefined8 *)(puVar1 + (longlong)param_3 + (-0x28 - (longlong)param_1)) =
           *(undefined8 *)(puVar4 + 8);
      *(undefined8 *)((longlong)(puVar1 + (longlong)param_3 + (-0x28 - (longlong)param_1)) + 8) =
           uVar3;
      uVar3 = *(undefined8 *)(puVar4 + 0x20);
      *(undefined8 *)(puVar1 + (longlong)param_3 + (-0x18 - (longlong)param_1)) =
           *(undefined8 *)(puVar4 + 0x18);
      *(undefined8 *)((longlong)(puVar1 + (longlong)param_3 + (-0x18 - (longlong)param_1)) + 8) =
           uVar3;
      *(undefined8 *)(puVar4 + 0x18) = 0;
      *(undefined8 *)(puVar4 + 0x20) = 0xf;
      puVar4[8] = 0;
      puVar4 = puVar1;
    } while (puVar2 != param_2);
  }
  return puVar5;
}


/* [VA: 0x1403cbf70 | MOBILeditForensic.exe.c:615456] */
void * FUN_1403cbf70(void *param_1,longlong param_2)

{
  if (param_2 != 0) {
    memset(param_1,0,param_2 * 8);
    return (void *)(param_2 * 8 + (longlong)param_1);
  }
  return param_1;
}


/* [VA: 0x1403cbfc0 | MOBILeditForensic.exe.c:615468] */
longlong FUN_1403cbfc0(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 - (longlong)param_1);
  return param_2;
}


/* [VA: 0x1403cbfe0 | MOBILeditForensic.exe.c:615477] */
longlong FUN_1403cbfe0(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 - (longlong)param_1);
  return param_2;
}


/* [VA: 0x1403cc000 | MOBILeditForensic.exe.c:615486] */
longlong FUN_1403cc000(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 - (longlong)param_1);
  return param_2;
}


/* [VA: 0x1403cc020 | MOBILeditForensic.exe.c:615495] */
longlong * FUN_1403cc020(undefined8 *param_1,longlong *param_2,int *param_3)

{
  longlong *plVar1;
  void *pvVar2;
  int iVar3;
  longlong lVar4;
  void *pvVar5;
  void *pvVar6;
  ulonglong uVar7;
  longlong *plVar8;
  longlong *plVar9;
  char cVar10;
  int local_res20 [2];
  longlong *local_b8;
  longlong *local_b0;
  longlong local_a8;
  undefined4 local_a0;
  ulonglong local_98;
  void *local_90;
  char local_88;
  undefined7 uStack_87;
  undefined1 local_80;
  undefined7 uStack_7f;
  longlong lStack_78;
  longlong local_70;
  ulonglong uStack_68;
  void *local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  ulonglong local_48;
  
  local_a0 = 1;
  local_res20[0] = 0;
  FUN_1403cc4d0(param_1,(longlong *)&local_b8,local_res20);
  plVar9 = local_b0;
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  local_a0 = 1;
  if (local_res20[0] == 0) {
    iVar3 = 0;
    for (plVar8 = local_b8; plVar8 != plVar9; plVar8 = plVar8 + 2) {
      uStack_58 = 0;
      local_50 = 0;
      local_48 = 0xf;
      local_60 = (void *)0x0;
      iVar3 = clGetProgramBuildInfo(*param_1,*plVar8,0x1183,0,0,&local_98);
      if (iVar3 == 0) {
        if (local_98 == 0) {
          local_50 = 0;
          local_60 = (void *)((ulonglong)local_60 & 0xffffffffffffff00);
        }
        else {
          FUN_14033c8c0((ulonglong *)&local_90,local_98);
          pvVar6 = local_90;
          iVar3 = clGetProgramBuildInfo(*param_1,*plVar8,0x1183,local_98,local_90,0);
          if (iVar3 != 0) {
            if (pvVar6 != (void *)0x0) {
              pvVar5 = pvVar6;
              if ((0xfff < (ulonglong)(CONCAT71(uStack_7f,local_80) - (longlong)pvVar6)) &&
                 (pvVar5 = *(void **)((longlong)pvVar6 + -8),
                 0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar5))))
              goto LAB_1403cc363;
              thunk_FUN_140e3676c(pvVar5);
            }
            goto LAB_1403cc255;
          }
          FUN_140295800((longlong *)&local_60,pvVar6,
                        (CONCAT71(uStack_87,local_88) + -1) - (longlong)pvVar6);
          if (pvVar6 != (void *)0x0) {
            pvVar5 = pvVar6;
            if ((0xfff < (ulonglong)(CONCAT71(uStack_7f,local_80) - (longlong)pvVar6)) &&
               (pvVar5 = *(void **)((longlong)pvVar6 + -8),
               0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar5)))) {
LAB_1403cc363:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar5);
          }
        }
        iVar3 = 0;
      }
LAB_1403cc255:
      local_90 = (void *)*plVar8;
      local_88 = '\x01';
      if (local_90 != (void *)0x0) {
        clRetainDevice();
      }
      FUN_140293c50((undefined8 *)&local_80,&local_60);
      plVar1 = (longlong *)param_2[1];
      if (plVar1 == (longlong *)param_2[2]) {
        FUN_1403cb6d0(param_2,(undefined1 *)plVar1,&local_90);
        uVar7 = uStack_68;
        pvVar6 = local_90;
        cVar10 = local_88;
      }
      else {
        *plVar1 = (longlong)local_90;
        *(char *)(plVar1 + 1) = local_88;
        plVar1[2] = CONCAT71(uStack_7f,local_80);
        plVar1[3] = lStack_78;
        plVar1[4] = local_70;
        plVar1[5] = uStack_68;
        local_80 = 0;
        param_2[1] = param_2[1] + 0x30;
        uVar7 = 0xf;
        pvVar6 = (void *)0x0;
        cVar10 = '\0';
      }
      if (0xf < uVar7) {
        pvVar2 = (void *)CONCAT71(uStack_7f,local_80);
        pvVar5 = pvVar2;
        if ((0xfff < uVar7 + 1) &&
           (pvVar5 = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar5);
      }
      if ((pvVar6 != (void *)0x0) && (cVar10 != '\0')) {
        clReleaseDevice(pvVar6);
      }
      if (iVar3 != 0) {
        if (0xf < local_48) {
          pvVar6 = local_60;
          if ((0xfff < local_48 + 1) &&
             (pvVar6 = *(void **)((longlong)local_60 + -8),
             0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)pvVar6)))) {
LAB_1403cc39f:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar6);
        }
        break;
      }
      if (0xf < local_48) {
        pvVar6 = local_60;
        if ((0xfff < local_48 + 1) &&
           (pvVar6 = *(void **)((longlong)local_60 + -8),
           0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)pvVar6)))) goto LAB_1403cc39f;
        thunk_FUN_140e3676c(pvVar6);
      }
    }
    if (param_3 != (int *)0x0) {
      *param_3 = iVar3;
    }
    if (iVar3 != 0) {
      plVar9 = (longlong *)*param_2;
      plVar8 = (longlong *)param_2[1];
      if (plVar9 != plVar8) {
        do {
          FUN_1403cce30(plVar9);
          plVar9 = plVar9 + 6;
        } while (plVar9 != plVar8);
        param_2[1] = *param_2;
      }
    }
    plVar9 = local_b8;
    if (local_b8 == (longlong *)0x0) {
      return param_2;
    }
    for (; plVar9 != local_b0; plVar9 = plVar9 + 2) {
      if ((*plVar9 != 0) && ((char)plVar9[1] != '\0')) {
        clReleaseDevice();
      }
    }
    if ((local_a8 - (longlong)local_b8 & 0xfffffffffffffff0U) < 0x1000) goto LAB_1403cc0f1;
    lVar4 = (longlong)local_b8 - local_b8[-1];
    local_b8 = (longlong *)local_b8[-1];
  }
  else {
    if (param_3 != (int *)0x0) {
      *param_3 = local_res20[0];
    }
    plVar9 = local_b8;
    if (local_b8 == (longlong *)0x0) {
      return param_2;
    }
    for (; plVar9 != local_b0; plVar9 = plVar9 + 2) {
      if ((*plVar9 != 0) && ((char)plVar9[1] != '\0')) {
        clReleaseDevice();
      }
    }
    if ((local_a8 - (longlong)local_b8 & 0xfffffffffffffff0U) < 0x1000) goto LAB_1403cc0f1;
    lVar4 = (longlong)local_b8 - local_b8[-1];
    local_b8 = (longlong *)local_b8[-1];
  }
  if (0x1f < lVar4 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_1403cc0f1:
  thunk_FUN_140e3676c(local_b8);
  return param_2;
}


/* [VA: 0x1403cc460 | MOBILeditForensic.exe.c:615697] */
longlong * FUN_1403cc460(undefined8 param_1,longlong *param_2,undefined4 *param_3)

{
  ulonglong uVar1;
  undefined *local_18;
  undefined8 local_10;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  local_18 = &DAT_140e382aa;
  local_10 = param_1;
  uVar1 = FUN_1403cc690(&local_18,0x1081,param_2);
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = (int)uVar1;
  }
  return param_2;
}


/* [VA: 0x1403cc4d0 | MOBILeditForensic.exe.c:615718] */
longlong * FUN_1403cc4d0(undefined8 param_1,longlong *param_2,undefined4 *param_3)

{
  ulonglong uVar1;
  undefined *local_18;
  undefined8 local_10;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  local_18 = &DAT_140e382ce;
  local_10 = param_1;
  uVar1 = FUN_1403cca50(&local_18,0x1163,param_2);
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = (int)uVar1;
  }
  return param_2;
}


/* [VA: 0x1403cc540 | MOBILeditForensic.exe.c:615739] */
int FUN_1403cc540(undefined8 *param_1,ulonglong param_2,longlong *param_3)

{
  int iVar1;
  void *pvVar2;
  ulonglong local_res20;
  void *local_38;
  longlong local_30;
  longlong local_28;
  
  iVar1 = clGetDeviceInfo(*param_1,param_2,0,0,&local_res20);
  if (iVar1 == 0) {
    if (local_res20 == 0) {
      if (param_3 != (longlong *)0x0) {
        FUN_140295800(param_3,&PTR_143021428,0);
      }
    }
    else {
      FUN_14033c8c0((ulonglong *)&local_38,local_res20);
      iVar1 = clGetDeviceInfo(*param_1,param_2 & 0xffffffff,local_res20,local_38,0);
      if (iVar1 != 0) {
        if (local_38 == (void *)0x0) {
          return iVar1;
        }
        pvVar2 = local_38;
        if (((ulonglong)(local_28 - (longlong)local_38) < 0x1000) ||
           (pvVar2 = *(void **)((longlong)local_38 + -8),
           (ulonglong)((longlong)local_38 + (-8 - (longlong)pvVar2)) < 0x20)) {
          thunk_FUN_140e3676c(pvVar2);
          return iVar1;
        }
LAB_1403cc64b:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      if (param_3 != (longlong *)0x0) {
        FUN_140295800(param_3,local_38,(local_30 + -1) - (longlong)local_38);
      }
      if (local_38 != (void *)0x0) {
        pvVar2 = local_38;
        if ((0xfff < (ulonglong)(local_28 - (longlong)local_38)) &&
           (pvVar2 = *(void **)((longlong)local_38 + -8),
           0x1f < (ulonglong)((longlong)local_38 + (-8 - (longlong)pvVar2)))) goto LAB_1403cc64b;
        thunk_FUN_140e3676c(pvVar2);
      }
    }
    iVar1 = 0;
  }
  return iVar1;
}


/* [VA: 0x1403cc690 | MOBILeditForensic.exe.c:615792] */
ulonglong FUN_1403cc690(undefined8 *param_1,ulonglong param_2,longlong *param_3)

{
  code *pcVar1;
  undefined8 *puVar2;
  longlong lVar3;
  void *pvVar4;
  uint uVar5;
  ulonglong uVar6;
  longlong *plVar7;
  ulonglong uVar8;
  void *_Dst;
  void *pvVar9;
  longlong lVar10;
  ulonglong local_res8;
  longlong local_58 [2];
  void *local_48;
  void *pvStack_40;
  void *local_38;
  
  pcVar1 = (code *)*param_1;
  puVar2 = (undefined8 *)param_1[1];
  uVar6 = (*pcVar1)(*puVar2,param_2,0,0,&local_res8);
  if ((int)uVar6 == 0) {
    uVar8 = local_res8 >> 3;
    local_48 = (void *)0x0;
    pvStack_40 = (void *)0x0;
    local_38 = (void *)0x0;
    if (uVar8 == 0) {
      _Dst = (void *)0x0;
    }
    else {
      uVar6 = uVar8 * 8;
      if (uVar8 == 0) {
        _Dst = (void *)0x0;
      }
      else if (uVar6 < 0x1000) {
        _Dst = (void *)FUN_140e361a4(uVar6);
      }
      else {
        if (uVar6 + 0x27 <= uVar6) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar10 = FUN_140e361a4(uVar6 + 0x27);
        if (lVar10 == 0) goto LAB_1403cc836;
        _Dst = (void *)(lVar10 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)_Dst - 8) = lVar10;
      }
      local_48 = _Dst;
      local_38 = (void *)(uVar6 + (longlong)_Dst);
      memset(_Dst,0,uVar6);
      pvStack_40 = (void *)(uVar6 + (longlong)_Dst);
    }
    pvVar4 = pvStack_40;
    uVar5 = (*pcVar1)(*puVar2,param_2 & 0xffffffff,local_res8,_Dst,0);
    uVar6 = (ulonglong)uVar5;
    if (uVar5 == 0) {
      if (param_3 != (longlong *)0x0) {
        FUN_1403d0e60(param_3,uVar8);
        uVar6 = 0;
        if (uVar8 != 0) {
          lVar10 = 0;
          do {
            lVar3 = *(longlong *)((longlong)_Dst + uVar6 * 8);
            if (lVar3 != 0) {
              clRetainDevice(lVar3);
            }
            plVar7 = (longlong *)(*param_3 + lVar10);
            if (plVar7 == local_58) {
              if (lVar3 != 0) {
                clReleaseDevice(lVar3);
              }
            }
            else {
              if ((*plVar7 != 0) && ((char)plVar7[1] != '\0')) {
                clReleaseDevice();
              }
              *plVar7 = lVar3;
              *(undefined1 *)(plVar7 + 1) = 1;
            }
            uVar6 = uVar6 + 1;
            lVar10 = lVar10 + 0x10;
          } while (uVar6 < uVar8);
        }
      }
      uVar6 = 0;
    }
    if (_Dst != (void *)0x0) {
      pvVar9 = _Dst;
      if ((0xfff < ((longlong)pvVar4 - (longlong)_Dst & 0xfffffffffffffff8U)) &&
         (pvVar9 = *(void **)((longlong)_Dst + -8),
         0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)pvVar9)))) {
LAB_1403cc836:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar9);
    }
  }
  return uVar6;
}


/* [VA: 0x1403cc870 | MOBILeditForensic.exe.c:615897] */
ulonglong FUN_1403cc870(undefined8 *param_1,ulonglong param_2,void **param_3)

{
  ulonglong _Size;
  code *pcVar1;
  undefined8 *puVar2;
  uint uVar3;
  ulonglong uVar4;
  longlong lVar5;
  void *pvVar6;
  void *_Dst;
  void *pvVar7;
  void *pvVar8;
  ulonglong local_res8;
  void *local_48;
  void *pvStack_40;
  void *local_38;
  
  pcVar1 = (code *)*param_1;
  puVar2 = (undefined8 *)param_1[1];
  uVar4 = (*pcVar1)(*puVar2,param_2,0,0,&local_res8);
  if ((int)uVar4 == 0) {
    uVar4 = local_res8 >> 3;
    local_48 = (void *)0x0;
    pvStack_40 = (void *)0x0;
    local_38 = (void *)0x0;
    if (uVar4 == 0) {
      _Dst = (void *)0x0;
    }
    else {
      _Size = uVar4 * 8;
      if (uVar4 == 0) {
        _Dst = (void *)0x0;
      }
      else if (_Size < 0x1000) {
        _Dst = (void *)FUN_140e361a4(_Size);
      }
      else {
        if (_Size + 0x27 <= _Size) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar5 = FUN_140e361a4(_Size + 0x27);
        if (lVar5 == 0) goto LAB_1403cca09;
        _Dst = (void *)(lVar5 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)_Dst - 8) = lVar5;
      }
      local_48 = _Dst;
      local_38 = (void *)(_Size + (longlong)_Dst);
      memset(_Dst,0,_Size);
      pvStack_40 = (void *)(_Size + (longlong)_Dst);
    }
    pvVar8 = pvStack_40;
    uVar3 = (*pcVar1)(*puVar2,param_2 & 0xffffffff,local_res8,_Dst,0);
    uVar4 = (ulonglong)uVar3;
    if (uVar3 == 0) {
      if ((param_3 != (void **)0x0) && (param_3 != &local_48)) {
        pvVar7 = *param_3;
        if (pvVar7 != (void *)0x0) {
          pvVar6 = pvVar7;
          if ((0xfff < (ulonglong)(((longlong)param_3[2] - (longlong)pvVar7 >> 3) * 8)) &&
             (pvVar6 = *(void **)((longlong)pvVar7 + -8),
             0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar6);
        }
        *param_3 = _Dst;
        param_3[1] = pvVar8;
        param_3[2] = pvVar8;
        _Dst = (void *)0x0;
        pvVar8 = (void *)0x0;
      }
      uVar4 = 0;
    }
    if (_Dst != (void *)0x0) {
      pvVar7 = _Dst;
      if ((0xfff < ((longlong)pvVar8 - (longlong)_Dst & 0xfffffffffffffff8U)) &&
         (pvVar7 = *(void **)((longlong)_Dst + -8),
         0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)pvVar7)))) {
LAB_1403cca09:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
  }
  return uVar4;
}


/* [VA: 0x1403cca50 | MOBILeditForensic.exe.c:615990] */
ulonglong FUN_1403cca50(undefined8 *param_1,ulonglong param_2,longlong *param_3)

{
  code *pcVar1;
  undefined8 *puVar2;
  longlong lVar3;
  void *pvVar4;
  uint uVar5;
  ulonglong uVar6;
  longlong *plVar7;
  ulonglong uVar8;
  void *_Dst;
  void *pvVar9;
  longlong lVar10;
  ulonglong local_res8;
  longlong local_58 [2];
  void *local_48;
  void *pvStack_40;
  void *local_38;
  
  pcVar1 = (code *)*param_1;
  puVar2 = (undefined8 *)param_1[1];
  uVar6 = (*pcVar1)(*puVar2,param_2,0,0,&local_res8);
  if ((int)uVar6 == 0) {
    uVar8 = local_res8 >> 3;
    local_48 = (void *)0x0;
    pvStack_40 = (void *)0x0;
    local_38 = (void *)0x0;
    if (uVar8 == 0) {
      _Dst = (void *)0x0;
    }
    else {
      uVar6 = uVar8 * 8;
      if (uVar8 == 0) {
        _Dst = (void *)0x0;
      }
      else if (uVar6 < 0x1000) {
        _Dst = (void *)FUN_140e361a4(uVar6);
      }
      else {
        if (uVar6 + 0x27 <= uVar6) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar10 = FUN_140e361a4(uVar6 + 0x27);
        if (lVar10 == 0) goto LAB_1403ccbf6;
        _Dst = (void *)(lVar10 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)_Dst - 8) = lVar10;
      }
      local_48 = _Dst;
      local_38 = (void *)(uVar6 + (longlong)_Dst);
      memset(_Dst,0,uVar6);
      pvStack_40 = (void *)(uVar6 + (longlong)_Dst);
    }
    pvVar4 = pvStack_40;
    uVar5 = (*pcVar1)(*puVar2,param_2 & 0xffffffff,local_res8,_Dst,0);
    uVar6 = (ulonglong)uVar5;
    if (uVar5 == 0) {
      if (param_3 != (longlong *)0x0) {
        FUN_1403d0e60(param_3,uVar8);
        uVar6 = 0;
        if (uVar8 != 0) {
          lVar10 = 0;
          do {
            lVar3 = *(longlong *)((longlong)_Dst + uVar6 * 8);
            if (lVar3 != 0) {
              clRetainDevice(lVar3);
            }
            plVar7 = (longlong *)(*param_3 + lVar10);
            if (plVar7 == local_58) {
              if (lVar3 != 0) {
                clReleaseDevice(lVar3);
              }
            }
            else {
              if ((*plVar7 != 0) && ((char)plVar7[1] != '\0')) {
                clReleaseDevice();
              }
              *plVar7 = lVar3;
              *(undefined1 *)(plVar7 + 1) = 1;
            }
            uVar6 = uVar6 + 1;
            lVar10 = lVar10 + 0x10;
          } while (uVar6 < uVar8);
        }
      }
      uVar6 = 0;
    }
    if (_Dst != (void *)0x0) {
      pvVar9 = _Dst;
      if ((0xfff < ((longlong)pvVar4 - (longlong)_Dst & 0xfffffffffffffff8U)) &&
         (pvVar9 = *(void **)((longlong)_Dst + -8),
         0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)pvVar9)))) {
LAB_1403ccbf6:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar9);
    }
  }
  return uVar6;
}


/* [VA: 0x1403ccc30 | MOBILeditForensic.exe.c:616095] */
undefined8 * FUN_1403ccc30(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,int *param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  ulonglong uVar3;
  longlong *plVar4;
  int local_res10 [2];
  undefined8 uVar5;
  undefined *local_48;
  undefined8 *local_40;
  longlong *local_38;
  longlong *plStack_30;
  longlong local_28;
  
  *param_1 = 0;
  local_38 = (longlong *)0x0;
  plStack_30 = (longlong *)0x0;
  local_28 = 0;
  local_48 = &DAT_140e382aa;
  uVar5 = 0;
  local_40 = param_2;
  uVar3 = FUN_1403cc690(&local_48,0x1081,(longlong *)&local_38);
  plVar1 = plStack_30;
  plVar4 = local_38;
  local_res10[0] = (int)uVar3;
  if (local_res10[0] == 0) {
    uVar5 = clCreateCommandQueue(*param_2,*local_38,param_3,local_res10,uVar5);
    plVar2 = plStack_30;
    *param_1 = uVar5;
    plVar1 = plVar4;
    if (param_4 != (int *)0x0) {
      *param_4 = local_res10[0];
    }
    for (; plVar1 != plVar2; plVar1 = plVar1 + 2) {
      if ((*plVar1 != 0) && ((char)plVar1[1] != '\0')) {
        clReleaseDevice();
      }
    }
    if ((local_28 - (longlong)plVar4 & 0xfffffffffffffff0U) < 0x1000) goto LAB_1403ccda3;
    plVar1 = (longlong *)plVar4[-1];
  }
  else {
    if (param_4 != (int *)0x0) {
      *param_4 = local_res10[0];
    }
    plVar2 = local_38;
    if (local_38 == (longlong *)0x0) {
      return param_1;
    }
    for (; plVar2 != plVar1; plVar2 = plVar2 + 2) {
      if ((*plVar2 != 0) && ((char)plVar2[1] != '\0')) {
        clReleaseDevice();
      }
    }
    if ((local_28 - (longlong)plVar4 & 0xfffffffffffffff0U) < 0x1000) goto LAB_1403ccda3;
    plVar1 = (longlong *)plVar4[-1];
  }
  uVar3 = (longlong)plVar4 + (-8 - (longlong)plVar1);
  plVar4 = plVar1;
  if (0x1f < uVar3) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_1403ccda3:
  thunk_FUN_140e3676c(plVar4);
  return param_1;
}


/* [VA: 0x1403cce30 | MOBILeditForensic.exe.c:616166] */
void FUN_1403cce30(longlong *param_1)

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
  if ((*param_1 != 0) && ((char)param_1[1] != '\0')) {
    clReleaseDevice();
    return;
  }
  return;
}


/* [VA: 0x1403cceb0 | MOBILeditForensic.exe.c:616195] */
void FUN_1403cceb0(longlong param_1)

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



// Library Function - Multiple Matches With Different Base Names
//  public: __cdecl std::priority_queue<unsigned __int64,class std::vector<unsigned __int64,struct
// std::_Parallelism_allocator<unsigned __int64> >,struct std::greater<void>
// >::~priority_queue<unsigned __int64,class std::vector<unsigned __int64,struct
// std::_Parallelism_allocator<unsigned __int64> >,struct std::greater<void> >(void) __ptr64
//  public: __cdecl std::vector<struct CHN * __ptr64,class std::allocator<struct CHN * __ptr64>
// >::~vector<struct CHN * __ptr64,class std::allocator<struct CHN * __ptr64> >(void) __ptr64
//  public: __cdecl std::vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned
// __int64> >::~vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned __int64> >(void)
// __ptr64
//  public: __cdecl std::vector<unsigned __int64,class std::allocator<unsigned __int64>
// >::~vector<unsigned __int64,class std::allocator<unsigned __int64> >(void) __ptr64
//   7 names - too many to list
// 
// Library: Visual Studio 2019 Release

void FID_conflict__vector<>(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffff8U)) &&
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



// Library Function - Multiple Matches With Different Base Names
//  public: __cdecl std::priority_queue<unsigned __int64,class std::vector<unsigned __int64,struct
// std::_Parallelism_allocator<unsigned __int64> >,struct std::greater<void>
// >::~priority_queue<unsigned __int64,class std::vector<unsigned __int64,struct
// std::_Parallelism_allocator<unsigned __int64> >,struct std::greater<void> >(void) __ptr64
//  public: __cdecl std::vector<struct CHN * __ptr64,class std::allocator<struct CHN * __ptr64>
// >::~vector<struct CHN * __ptr64,class std::allocator<struct CHN * __ptr64> >(void) __ptr64
//  public: __cdecl std::vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned
// __int64> >::~vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned __int64> >(void)
// __ptr64
//  public: __cdecl std::vector<unsigned __int64,class std::allocator<unsigned __int64>
// >::~vector<unsigned __int64,class std::allocator<unsigned __int64> >(void) __ptr64
//   7 names - too many to list
// 
// Library: Visual Studio 2019 Release

void FID_conflict__vector<>(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffff8U)) &&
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



void thunk_FUN_1403cd390(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  longlong *plVar3;
  void *pvVar4;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar3 != plVar1; plVar3 = plVar3 + 6) {
      FUN_1403cce30(plVar3);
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


/* [VA: 0x1403ccfd0 | MOBILeditForensic.exe.c:616342] */
void FUN_1403ccfd0(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  void *pvVar3;
  longlong *plVar4;
  
  plVar4 = (longlong *)*param_1;
  if (plVar4 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar4 != plVar1; plVar4 = plVar4 + 2) {
      if ((*plVar4 != 0) && ((char)plVar4[1] != '\0')) {
        clReleaseDevice();
      }
    }
    pvVar2 = (void *)*param_1;
    pvVar3 = pvVar2;
    if ((0xfff < (param_1[2] - (longlong)pvVar2 & 0xfffffffffffffff0U)) &&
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



// Library Function - Multiple Matches With Different Base Names
//  public: __cdecl std::priority_queue<unsigned __int64,class std::vector<unsigned __int64,struct
// std::_Parallelism_allocator<unsigned __int64> >,struct std::greater<void>
// >::~priority_queue<unsigned __int64,class std::vector<unsigned __int64,struct
// std::_Parallelism_allocator<unsigned __int64> >,struct std::greater<void> >(void) __ptr64
//  public: __cdecl std::vector<struct CHN * __ptr64,class std::allocator<struct CHN * __ptr64>
// >::~vector<struct CHN * __ptr64,class std::allocator<struct CHN * __ptr64> >(void) __ptr64
//  public: __cdecl std::vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned
// __int64> >::~vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned __int64> >(void)
// __ptr64
//  public: __cdecl std::vector<unsigned __int64,class std::allocator<unsigned __int64>
// >::~vector<unsigned __int64,class std::allocator<unsigned __int64> >(void) __ptr64
//   7 names - too many to list
// 
// Library: Visual Studio 2019 Release

void FID_conflict__vector<>(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffff8U)) &&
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


/* [VA: 0x1403cd100 | MOBILeditForensic.exe.c:616417] */
void FUN_1403cd100(longlong *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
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
  if (param_1[1] != 0) {
    clReleaseKernel();
  }
  if (*param_1 == 0) {
    return;
  }
  clReleaseContext();
  return;
}


/* [VA: 0x1403cd180 | MOBILeditForensic.exe.c:616457] */
void FUN_1403cd180(longlong param_1)

{
  QString::~QString((QString *)(param_1 + 0x18));
  if ((*(longlong *)(param_1 + 8) != 0) && (*(char *)(param_1 + 0x10) != '\0')) {
    clReleaseDevice();
    return;
  }
  return;
}


/* [VA: 0x1403cd1c0 | MOBILeditForensic.exe.c:616470] */
longlong FUN_1403cd1c0(longlong *param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  longlong lVar7;
  longlong local_res8;
  longlong local_38;
  longlong lStack_30;
  undefined8 local_28;
  undefined8 uStack_20;
  longlong *local_18;
  
  FUN_1403cd880(param_1);
  if (*(longlong *)(*param_1 + 0x10) != 0) {
    lVar7 = 0;
    lVar4 = *(longlong *)(*param_1 + 0x10);
    do {
      if (*(int *)(lVar4 + 0x18) < *param_2) {
        lVar5 = *(longlong *)(lVar4 + 0x10);
      }
      else {
        lVar5 = *(longlong *)(lVar4 + 8);
        lVar7 = lVar4;
      }
      lVar4 = lVar5;
    } while (lVar5 != 0);
    if ((lVar7 != 0) && (*(int *)(lVar7 + 0x18) <= *param_2)) goto LAB_1403cd216;
  }
  lVar7 = 0;
LAB_1403cd216:
  if (lVar7 == 0) {
    local_38 = 0;
    lStack_30 = 0;
    local_28 = 0x100000000;
    uStack_20 = 0;
    local_18 = (longlong *)0x0;
    plVar6 = FUN_1403d0720(param_1,&local_res8,param_2,(QMapNodeBase *)&local_38);
    plVar3 = local_18;
    lVar4 = *plVar6;
    if (local_18 != (longlong *)0x0) {
      LOCK();
      plVar6 = local_18 + 1;
      lVar7 = *plVar6;
      *(int *)plVar6 = (int)*plVar6 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)*local_18)(local_18);
        LOCK();
        piVar1 = (int *)((longlong)plVar3 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar3 + 8))(plVar3);
        }
      }
    }
    if (lStack_30 != 0) {
      clReleaseKernel();
    }
    if (local_38 != 0) {
      clReleaseContext();
    }
    return lVar4 + 0x20;
  }
  return lVar7 + 0x20;
}


/* [VA: 0x1403cd2e0 | MOBILeditForensic.exe.c:616545] */
undefined8 * FUN_1403cd2e0(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403cd310 | MOBILeditForensic.exe.c:616557] */
void FUN_1403cd310(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403cd31d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403cd330 | MOBILeditForensic.exe.c:616571] */
void FUN_1403cd330(longlong param_1)

{
  if (*(longlong *)(param_1 + 0x30) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x28) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x20) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x18) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x10) != 0) {
    clReleaseCommandQueue();
    return;
  }
  return;
}


/* [VA: 0x1403cd390 | MOBILeditForensic.exe.c:616595] */
void FUN_1403cd390(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  longlong *plVar3;
  void *pvVar4;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar3 != plVar1; plVar3 = plVar3 + 6) {
      FUN_1403cce30(plVar3);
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


/* [VA: 0x1403cd450 | MOBILeditForensic.exe.c:616627] */
void FUN_1403cd450(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1403cd470 | MOBILeditForensic.exe.c:616636] */
void FUN_1403cd470(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1403cd490 | MOBILeditForensic.exe.c:616645] */
void FUN_1403cd490(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1403cd4b0 | MOBILeditForensic.exe.c:616654] */
void FUN_1403cd4b0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1403cd4d0 | MOBILeditForensic.exe.c:616663] */
void FUN_1403cd4d0(longlong *param_1,undefined8 *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  undefined8 *puVar4;
  uint uVar5;
  uint uVar6;
  
  puVar1 = (uint *)*param_1;
  uVar5 = puVar1[2] & 0x7fffffff;
  uVar6 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar5 < uVar6)) {
    if (uVar5 < uVar6) {
      uVar3 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_140385ac0(param_1,uVar3,-(uint)(uVar5 < uVar6) & 8);
  }
  lVar2 = *param_1;
  puVar4 = (undefined8 *)
           (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 0x28 + lVar2);
  *puVar4 = *param_2;
  *param_2 = 0;
  puVar4[1] = param_2[1];
  *(undefined1 *)(puVar4 + 2) = *(undefined1 *)(param_2 + 2);
  param_2[1] = 0;
  *(undefined1 *)(param_2 + 2) = 0;
  QString::QString((QString *)(puVar4 + 3),(QString *)(param_2 + 3));
  *(undefined1 *)(puVar4 + 4) = *(undefined1 *)(param_2 + 4);
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x1403cd590 | MOBILeditForensic.exe.c:616702] */
QMapNodeBase * FUN_1403cd590(Color *param_1,QMapDataBase *param_2)

{
  QMapNodeBase *this;
  QMapNodeBase *pQVar1;
  
  this = FUN_1403cd6e0(param_2,param_1 + 6,(longlong *)(param_1 + 8),(QMapNodeBase *)0x0,false);
  QMapNodeBase::setColor(this,*param_1 & 1);
  if (*(Color **)(param_1 + 2) == (Color *)0x0) {
    *(undefined8 *)(this + 8) = 0;
  }
  else {
    pQVar1 = FUN_1403cd590(*(Color **)(param_1 + 2),param_2);
    *(QMapNodeBase **)(this + 8) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
  }
  if (*(Color **)(param_1 + 4) != (Color *)0x0) {
    pQVar1 = FUN_1403cd590(*(Color **)(param_1 + 4),param_2);
    *(QMapNodeBase **)(this + 0x10) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
    return this;
  }
  *(undefined8 *)(this + 0x10) = 0;
  return this;
}


/* [VA: 0x1403cd650 | MOBILeditForensic.exe.c:616730] */
void FUN_1403cd650(undefined8 param_1,undefined8 *param_2,undefined8 *param_3,longlong param_4)

{
  undefined8 *puVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  
  if (param_2 != param_3) {
    puVar3 = param_2;
    do {
      puVar1 = (undefined8 *)((param_4 - (longlong)param_2) + (longlong)puVar3);
      puVar4 = puVar3 + 5;
      *puVar1 = *puVar3;
      lVar2 = puVar3[1];
      puVar1[1] = lVar2;
      *(undefined1 *)(puVar1 + 2) = 1;
      if (lVar2 != 0) {
        clRetainDevice();
      }
      QString::QString((QString *)(puVar1 + 3),(QString *)(puVar3 + 3));
      *(undefined1 *)(puVar1 + 4) = *(undefined1 *)(puVar3 + 4);
      puVar3 = puVar4;
    } while (puVar4 != param_3);
  }
  return;
}


/* [VA: 0x1403cd6e0 | MOBILeditForensic.exe.c:616760] */
QMapNodeBase *
FUN_1403cd6e0(QMapDataBase *param_1,undefined4 *param_2,longlong *param_3,QMapNodeBase *param_4,
             bool param_5)

{
  int *piVar1;
  longlong lVar2;
  QMapNodeBase *pQVar3;
  
  pQVar3 = QMapDataBase::createNode(param_1,0x48,8,param_4,param_5);
  *(undefined4 *)(pQVar3 + 0x18) = *param_2;
  lVar2 = *param_3;
  *(longlong *)(pQVar3 + 0x20) = lVar2;
  if (lVar2 != 0) {
    clRetainContext();
  }
  lVar2 = param_3[1];
  *(longlong *)(pQVar3 + 0x28) = lVar2;
  if (lVar2 != 0) {
    clRetainKernel();
  }
  *(int *)(pQVar3 + 0x30) = (int)param_3[2];
  *(undefined4 *)(pQVar3 + 0x34) = *(undefined4 *)((longlong)param_3 + 0x14);
  *(undefined8 *)(pQVar3 + 0x38) = 0;
  *(undefined8 *)(pQVar3 + 0x40) = 0;
  if (param_3[4] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[4] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *(longlong *)(pQVar3 + 0x38) = param_3[3];
  *(longlong *)(pQVar3 + 0x40) = param_3[4];
  return pQVar3;
}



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


/* [VA: 0x1403cd7e0 | MOBILeditForensic.exe.c:616826] */
void FUN_1403cd7e0(undefined8 param_1,void *param_2,longlong param_3)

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


/* [VA: 0x1403cd880 | MOBILeditForensic.exe.c:616887] */
void FUN_1403cd880(longlong *param_1)

{
  int iVar1;
  int *piVar2;
  QMapDataBase *this;
  longlong lVar3;
  QMapDataBase *this_00;
  QMapNodeBase *this_01;
  
  if (*(uint *)*param_1 < 2) {
    return;
  }
  this_00 = QMapDataBase::createData();
  if (*(Color **)(*param_1 + 0x10) != (Color *)0x0) {
    this_01 = FUN_1403cd590(*(Color **)(*param_1 + 0x10),this_00);
    *(QMapNodeBase **)(this_00 + 0x10) = this_01;
    QMapNodeBase::setParent(this_01,(QMapNodeBase *)(this_00 + 8));
  }
  piVar2 = (int *)*param_1;
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_1403cd947;
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1403cd947;
  }
  this = (QMapDataBase *)*param_1;
  lVar3 = *(longlong *)(this + 0x10);
  if (lVar3 != 0) {
    FUN_1403cd100((longlong *)(lVar3 + 0x20));
    if (*(longlong *)(lVar3 + 8) != 0) {
      FUN_14039bba0(*(longlong *)(lVar3 + 8));
    }
    if (*(longlong *)(lVar3 + 0x10) != 0) {
      FUN_14039bba0(*(longlong *)(lVar3 + 0x10));
    }
    QMapDataBase::freeTree(this,*(QMapNodeBase **)(this + 0x10),8);
  }
  QMapDataBase::freeData(this);
LAB_1403cd947:
  *param_1 = (longlong)this_00;
  QMapDataBase::recalcMostLeftNode(this_00);
  return;
}


/* [VA: 0x1403cd9a0 | MOBILeditForensic.exe.c:616936] */
ulonglong FUN_1403cd9a0(longlong *param_1)

{
  undefined8 *puVar1;
  void *pvVar2;
  int iVar3;
  longlong lVar4;
  void *pvVar5;
  uint uVar6;
  ulonglong uVar7;
  void *_Dst;
  ulonglong uVar8;
  ulonglong unaff_R15;
  uint local_res10 [2];
  undefined8 local_48;
  void *local_40;
  void *pvStack_38;
  void *local_30;
  
  local_res10[0] = 0;
  if (param_1 == (longlong *)0x0) {
    return unaff_R15;
  }
  iVar3 = clGetPlatformIDs(0,0,local_res10);
  if (iVar3 != 0) {
    return unaff_R15;
  }
  local_40 = (void *)0x0;
  pvStack_38 = (void *)0x0;
  local_30 = (void *)0x0;
  if (local_res10[0] == 0) {
    _Dst = (void *)0x0;
    uVar6 = 0;
  }
  else {
    uVar7 = (ulonglong)local_res10[0] * 8;
    if ((ulonglong)local_res10[0] == 0) {
      _Dst = (void *)0x0;
    }
    else if (uVar7 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(uVar7);
    }
    else {
      if (uVar7 + 0x27 <= uVar7) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar4 = FUN_140e361a4(uVar7 + 0x27);
      if (lVar4 == 0) goto LAB_1403cdb50;
      _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar4;
    }
    local_40 = _Dst;
    local_30 = (void *)(uVar7 + (longlong)_Dst);
    memset(_Dst,0,uVar7);
    pvStack_38 = (void *)(uVar7 + (longlong)_Dst);
    uVar6 = local_res10[0];
  }
  pvVar2 = pvStack_38;
  iVar3 = clGetPlatformIDs(uVar6,_Dst,0);
  if (iVar3 == 0) {
    uVar8 = (longlong)pvVar2 - (longlong)_Dst >> 3;
    lVar4 = *param_1;
    uVar7 = param_1[1] - lVar4 >> 3;
    if (uVar8 < uVar7) {
      pvVar5 = (void *)(lVar4 + uVar8 * 8);
LAB_1403cdae9:
      param_1[1] = (longlong)pvVar5;
    }
    else if (uVar7 < uVar8) {
      if (uVar8 <= (ulonglong)(param_1[2] - lVar4 >> 3)) {
        pvVar5 = FUN_1403cbf70((void *)param_1[1],uVar8 - uVar7);
        goto LAB_1403cdae9;
      }
      FUN_1403cbd60(param_1,uVar8);
    }
    uVar7 = 0;
    if (uVar8 != 0) {
      do {
        puVar1 = (undefined8 *)(*param_1 + uVar7 * 8);
        if (puVar1 != &local_48) {
          *puVar1 = *(undefined8 *)((longlong)_Dst + uVar7 * 8);
        }
        uVar7 = uVar7 + 1;
      } while (uVar7 < (ulonglong)((longlong)pvVar2 - (longlong)_Dst >> 3));
    }
  }
  if (_Dst != (void *)0x0) {
    pvVar5 = _Dst;
    if ((0xfff < ((longlong)pvVar2 - (longlong)_Dst & 0xfffffffffffffff8U)) &&
       (pvVar5 = *(void **)((longlong)_Dst + -8),
       0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)pvVar5)))) {
LAB_1403cdb50:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  return unaff_R15;
}


/* [VA: 0x1403cdb80 | MOBILeditForensic.exe.c:617039] */
QArrayData ** FUN_1403cdb80(void)

{
  int iVar1;
  __uint64 *p_Var2;
  int extraout_EAX;
  int extraout_EAX_00;
  longlong lVar3;
  longlong *plVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  QTextStream *pQVar7;
  QString *pQVar8;
  void *pvVar9;
  __uint64 *p_Var10;
  uint uVar11;
  uint uVar12;
  int *piVar13;
  QArrayData *pQVar14;
  longlong *plVar15;
  longlong *plVar16;
  LPCRITICAL_SECTION lpCriticalSection;
  uint uVar17;
  ulonglong uVar18;
  uint local_res10 [2];
  undefined *local_res18;
  basic_string<> local_res20 [8];
  __uint64 *local_218;
  undefined8 uStack_210;
  longlong local_208;
  ulonglong local_200;
  void *local_1f8;
  longlong lStack_1f0;
  ulonglong local_1e8;
  ulonglong local_1e0;
  QArrayData local_1d8;
  ulonglong local_1d0;
  void *local_1c8;
  longlong lStack_1c0;
  longlong local_1b8;
  longlong *local_1b0;
  longlong *plStack_1a8;
  longlong local_1a0;
  code *local_198;
  longlong *local_190;
  basic_string<> local_188 [8];
  undefined8 *local_180;
  undefined8 *local_178;
  basic_string<> local_170 [8];
  undefined8 *local_168;
  __uint64 local_160;
  undefined8 *local_158;
  undefined8 *local_150;
  undefined8 *local_148;
  __uint64 local_140;
  undefined8 *local_138;
  __uint64 local_130;
  undefined8 *local_128;
  __uint64 local_120;
  undefined8 *local_118;
  undefined8 *local_110;
  undefined8 *local_108;
  undefined8 *local_100;
  undefined8 *local_f8;
  undefined8 *local_f0;
  LPCRITICAL_SECTION local_e8;
  undefined1 local_e0;
  LPCRITICAL_SECTION local_d8;
  undefined1 local_d0;
  LPCRITICAL_SECTION local_c8;
  undefined1 local_c0;
  LPCRITICAL_SECTION local_b8;
  undefined1 local_b0;
  LPCRITICAL_SECTION local_a8;
  undefined1 local_a0;
  LPCRITICAL_SECTION local_98;
  undefined1 local_90;
  undefined8 *local_88;
  undefined1 local_80;
  undefined8 *local_78;
  undefined1 local_70;
  undefined8 *local_68;
  undefined1 local_60;
  undefined8 *local_58;
  undefined8 *local_50;
  undefined8 *local_48;
  undefined8 *local_40;
  
  piVar13 = (int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
                   0x74);
  if ((*piVar13 < DAT_143665d20) && (FUN_140e3681c(&DAT_143665d20), DAT_143665d20 == -1)) {
    atexit(FUN_1418c3940);
    _Init_thread_footer(&DAT_143665d20);
  }
  local_res18 = &DAT_143665cf8;
  QMutex::lock((QMutex *)&DAT_143665cf8);
  local_res18 = (undefined *)((ulonglong)local_res18 | 1);
  if ((*piVar13 < DAT_143665d30) && (FUN_140e3681c(&DAT_143665d30), DAT_143665d30 == -1)) {
    DAT_143665d28 = QArrayData::sharedNull();
    atexit(FUN_1418c3880);
    _Init_thread_footer(&DAT_143665d30);
  }
  if (*(int *)(DAT_143665d28 + 4) == 0) {
    lVar3 = FUN_140128a30();
    plVar4 = FUN_14053c880(lVar3,&local_198);
    uVar5 = FUN_140541250(plVar4,0x1e);
    plVar4 = local_190;
    if (local_190 != (longlong *)0x0) {
      LOCK();
      plVar15 = local_190 + 1;
      lVar3 = *plVar15;
      *(int *)plVar15 = (int)*plVar15 + -1;
      UNLOCK();
      if ((int)lVar3 == 1) {
        (**(code **)*local_190)(local_190);
        LOCK();
        piVar13 = (int *)((longlong)plVar4 + 0xc);
        iVar1 = *piVar13;
        *piVar13 = *piVar13 + -1;
        UNLOCK();
        if (iVar1 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
    if ((char)uVar5 != '\0') {
      local_1c8 = (void *)0x0;
      lStack_1c0 = 0;
      local_1b8 = 0;
      FUN_1403cd9a0((longlong *)&local_1c8);
      if (extraout_EAX == 0) {
        local_1d0 = 0;
LAB_1403cdd0b:
        do {
          uVar18 = 0;
          if ((ulonglong)(lStack_1c0 - (longlong)local_1c8 >> 3) <= local_1d0) goto LAB_1403cea73;
          local_1b0 = (longlong *)0x0;
          plStack_1a8 = (longlong *)0x0;
          local_1a0 = 0;
          lpCriticalSection =
               (LPCRITICAL_SECTION)
               FUN_1403ceb60((undefined8 *)((longlong)local_1c8 + local_1d0 * 8),4,
                             (longlong *)&local_1b0);
          plVar15 = plStack_1a8;
          plVar4 = local_1b0;
          if (extraout_EAX_00 == 0) {
            for (; puVar6 = (undefined8 *)0x0,
                uVar18 < (ulonglong)((longlong)plVar15 - (longlong)plVar4 >> 4); uVar18 = uVar18 + 1
                ) {
              plVar16 = plVar4 + uVar18 * 2;
              lStack_1f0 = 0;
              local_1e8 = 0;
              local_1e0 = 0xf;
              local_1f8 = (void *)0x0;
              FUN_1403cc540(plVar16,0x102b,(longlong *)&local_1f8);
              QString::fromStdString(local_res20);
              if (0xf < local_1e0) {
                pvVar9 = local_1f8;
                if ((0xfff < local_1e0 + 1) &&
                   (pvVar9 = *(void **)((longlong)local_1f8 + -8),
                   0x1f < (ulonglong)((longlong)local_1f8 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(pvVar9);
              }
              local_1e8 = 0;
              local_1e0 = 0xf;
              local_1f8 = (void *)((ulonglong)local_1f8 & 0xffffffffffffff00);
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_e0 = 1;
                local_e8 = lpCriticalSection;
                EnterCriticalSection(lpCriticalSection);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_f0 = (undefined8 *)FUN_140e361a4(0x58);
                  if (local_f0 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_f0);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection(lpCriticalSection);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_180,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x27);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU device vendor: ");
              uStack_210 = 0;
              local_208 = 0;
              local_200 = 0xf;
              local_218 = (__uint64 *)0x0;
              FUN_1403cc540(plVar16,0x102c,(longlong *)&local_218);
              pQVar8 = (QString *)QString::fromStdString(local_188);
              QTextStream::operator<<(pQVar7,pQVar8);
              QString::~QString((QString *)local_188);
              if (0xf < local_200) {
                p_Var10 = local_218;
                if ((0xfff < local_200 + 1) &&
                   (p_Var10 = (__uint64 *)local_218[-1],
                   0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)p_Var10)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(p_Var10);
              }
              local_208 = 0;
              local_200 = 0xf;
              local_218 = (__uint64 *)((ulonglong)local_218 & 0xffffffffffffff00);
              if (local_180 != (undefined8 *)0x0) {
                (**(code **)*local_180)(local_180,1);
              }
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_d0 = 1;
                local_d8 = lpCriticalSection;
                EnterCriticalSection(lpCriticalSection);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_58 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar6 = (undefined8 *)0x0;
                  if (local_58 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_58);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection(lpCriticalSection);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_178,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x28);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU device name: ");
              QTextStream::operator<<(pQVar7,(QString *)local_res20);
              if (local_178 != (undefined8 *)0x0) {
                (**(code **)*local_178)(local_178,1);
              }
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_c0 = 1;
                local_c8 = lpCriticalSection;
                EnterCriticalSection(lpCriticalSection);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_48 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar6 = (undefined8 *)0x0;
                  if (local_48 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_48);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection(lpCriticalSection);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_168,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x29);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU device version: ");
              uStack_210 = 0;
              local_208 = 0;
              local_200 = 0xf;
              local_218 = (__uint64 *)0x0;
              FUN_1403cc540(plVar16,0x102f,(longlong *)&local_218);
              pQVar8 = (QString *)QString::fromStdString(local_170);
              QTextStream::operator<<(pQVar7,pQVar8);
              QString::~QString((QString *)local_170);
              if (0xf < local_200) {
                p_Var10 = local_218;
                if ((0xfff < local_200 + 1) &&
                   (p_Var10 = (__uint64 *)local_218[-1],
                   0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)p_Var10)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(p_Var10);
              }
              local_208 = 0;
              local_200 = 0xf;
              local_218 = (__uint64 *)((ulonglong)local_218 & 0xffffffffffffff00);
              if (local_168 != (undefined8 *)0x0) {
                (**(code **)*local_168)(local_168,1);
              }
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_b0 = 1;
                local_b8 = lpCriticalSection;
                EnterCriticalSection(lpCriticalSection);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_40 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar6 = (undefined8 *)0x0;
                  if (local_40 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_40);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection(lpCriticalSection);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_158,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x2a);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU max memory: ");
              clGetDeviceInfo(*plVar16,0x1010,8,&local_160,0);
              QTextStream::operator<<(pQVar7,local_160);
              if (local_158 != (undefined8 *)0x0) {
                (**(code **)*local_158)(local_158,1);
              }
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_a0 = 1;
                local_a8 = lpCriticalSection;
                EnterCriticalSection(lpCriticalSection);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_50 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar6 = (undefined8 *)0x0;
                  if (local_50 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_50);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection(lpCriticalSection);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_150,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x2b);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU max compute units: ");
              clGetDeviceInfo(*plVar16,0x1002,4,local_res10,0);
              QTextStream::operator<<(pQVar7,local_res10[0]);
              if (local_150 != (undefined8 *)0x0) {
                (**(code **)*local_150)(local_150,1);
              }
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_90 = 1;
                local_98 = lpCriticalSection;
                EnterCriticalSection(lpCriticalSection);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_110 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar6 = (undefined8 *)0x0;
                  if (local_110 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_110);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection(lpCriticalSection);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_148,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x2c);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU max work item sizes: ");
              local_218 = (__uint64 *)0x0;
              uStack_210 = 0;
              local_208 = 0;
              local_198 = clGetDeviceInfo;
              local_190 = plVar16;
              FUN_1403cc870(&local_198,0x1005,&local_218);
              p_Var2 = local_218;
              QTextStream::operator<<(pQVar7,*local_218);
              p_Var10 = p_Var2;
              if ((0xfff < (ulonglong)((local_208 - (longlong)p_Var2 >> 3) * 8)) &&
                 (p_Var10 = (__uint64 *)p_Var2[-1],
                 0x1f < (ulonglong)((longlong)p_Var2 + (-8 - (longlong)p_Var10)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(p_Var10);
              if (local_148 != (undefined8 *)0x0) {
                (**(code **)*local_148)(local_148,1);
              }
              lpCriticalSection = (LPCRITICAL_SECTION)&DAT_143676a68;
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_88 = &DAT_143676a68;
                local_80 = 1;
                EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_108 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar6 = (undefined8 *)0x0;
                  if (local_108 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_108);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_138,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x2d);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU max work group size: ");
              clGetDeviceInfo(*plVar16,0x1004,8,&local_140,0);
              QTextStream::operator<<(pQVar7,local_140);
              if (local_138 != (undefined8 *)0x0) {
                (**(code **)*local_138)(local_138,1);
              }
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_78 = &DAT_143676a68;
                local_70 = 1;
                EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_100 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar6 = (undefined8 *)0x0;
                  if (local_100 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_100);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_128,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x2e);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU max parameter size: ");
              clGetDeviceInfo(*plVar16,0x1017,8,&local_130,0);
              QTextStream::operator<<(pQVar7,local_130);
              if (local_128 != (undefined8 *)0x0) {
                (**(code **)*local_128)(local_128,1);
              }
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_68 = &DAT_143676a68;
                local_60 = 1;
                EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_f8 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar6 = (undefined8 *)0x0;
                  if (local_f8 != (undefined8 *)0x0) {
                    puVar6 = FUN_1405643d0(local_f8);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar6;
                }
                LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
              }
              puVar6 = FUN_140565240((longlong)DAT_143676a10,&local_118,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                     ,0x2f);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"GPU local memory size: ");
              clGetDeviceInfo(*plVar16,0x1023,8,&local_120,0);
              QTextStream::operator<<(pQVar7,local_120);
              if (local_118 != (undefined8 *)0x0) {
                (**(code **)*local_118)(local_118,1);
              }
              local_1f8 = *(void **)((longlong)local_1c8 + local_1d0 * 8);
              lStack_1f0 = *plVar16;
              local_1e8 = CONCAT71(local_1e8._1_7_,1);
              if (lStack_1f0 != 0) {
                clRetainDevice();
              }
              QString::QString((QString *)&local_1e0,(QString *)local_res20);
              local_1d8 = (QArrayData)0x0;
              uVar11 = *(uint *)(DAT_143665d28 + 8) & 0x7fffffff;
              uVar17 = *(int *)(DAT_143665d28 + 4) + 1;
              if ((1 < *(uint *)DAT_143665d28) || (uVar11 < uVar17)) {
                if (uVar11 < uVar17) {
                  uVar12 = *(int *)(DAT_143665d28 + 4) + 1;
                }
                else {
                  uVar12 = *(uint *)(DAT_143665d28 + 8) & 0x7fffffff;
                }
                FUN_140385ac0((longlong *)&DAT_143665d28,uVar12,-(uint)(uVar11 < uVar17) & 8);
              }
              pQVar14 = DAT_143665d28 +
                        *(longlong *)(DAT_143665d28 + 0x10) +
                        (longlong)*(int *)(DAT_143665d28 + 4) * 0x28;
              *(void **)pQVar14 = local_1f8;
              local_1f8 = (void *)0x0;
              *(longlong *)(pQVar14 + 8) = lStack_1f0;
              pQVar14[0x10] = local_1e8._0_1_;
              lStack_1f0 = 0;
              local_1e8 = local_1e8 & 0xffffffffffffff00;
              QString::QString((QString *)(pQVar14 + 0x18),(QString *)&local_1e0);
              pQVar14[0x20] = local_1d8;
              *(int *)(DAT_143665d28 + 4) = *(int *)(DAT_143665d28 + 4) + 1;
              QString::~QString((QString *)&local_1e0);
              if ((lStack_1f0 != 0) && (local_1e8._0_1_ != (QArrayData)0x0)) {
                clReleaseDevice();
              }
              QString::~QString((QString *)local_res20);
            }
            plVar16 = plVar4;
            if (plVar4 != (longlong *)0x0) {
              for (; plVar16 != plVar15; plVar16 = plVar16 + 2) {
                if ((*plVar16 != 0) && ((char)plVar16[1] != '\0')) {
                  clReleaseDevice();
                }
              }
              plVar15 = plVar4;
              if ((0xfff < (local_1a0 - (longlong)plVar4 & 0xfffffffffffffff0U)) &&
                 (plVar15 = (longlong *)plVar4[-1],
                 0x1f < (ulonglong)((longlong)plVar4 + (-8 - (longlong)plVar15))))
              goto LAB_1403cea50;
              thunk_FUN_140e3676c(plVar15);
            }
          }
          else {
            plVar16 = local_1b0;
            if (local_1b0 != (longlong *)0x0) {
              for (; plVar16 != plVar15; plVar16 = plVar16 + 2) {
                if ((*plVar16 != 0) && ((char)plVar16[1] != '\0')) {
                  clReleaseDevice();
                }
              }
              plVar15 = plVar4;
              if ((0xfff < (local_1a0 - (longlong)plVar4 & 0xfffffffffffffff0U)) &&
                 (plVar15 = (longlong *)plVar4[-1],
                 0x1f < (ulonglong)((longlong)plVar4 + (-8 - (longlong)plVar15)))) {
LAB_1403cea50:
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(plVar15);
              local_1d0 = local_1d0 + 1;
              goto LAB_1403cdd0b;
            }
          }
          local_1d0 = local_1d0 + 1;
        } while( true );
      }
      if (local_1c8 != (void *)0x0) {
        pvVar9 = local_1c8;
        if ((0xfff < (ulonglong)((local_1b8 - (longlong)local_1c8 >> 3) * 8)) &&
           (pvVar9 = *(void **)((longlong)local_1c8 + -8),
           0x1f < (ulonglong)((longlong)local_1c8 + (-8 - (longlong)pvVar9)))) goto LAB_1403ceab0;
        thunk_FUN_140e3676c(pvVar9);
      }
      QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
      goto LAB_1403cead2;
    }
  }
LAB_1403ceabd:
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
LAB_1403cead2:
  return &DAT_143665d28;
LAB_1403cea73:
  if (local_1c8 != (void *)0x0) {
    pvVar9 = local_1c8;
    if ((0xfff < (ulonglong)((local_1b8 - (longlong)local_1c8 >> 3) * 8)) &&
       (pvVar9 = *(void **)((longlong)local_1c8 + -8),
       0x1f < (ulonglong)((longlong)local_1c8 + (-8 - (longlong)pvVar9)))) {
LAB_1403ceab0:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar9);
  }
  goto LAB_1403ceabd;
}


/* [VA: 0x1403ceb60 | MOBILeditForensic.exe.c:617583] */
ulonglong FUN_1403ceb60(undefined8 *param_1,ulonglong param_2,longlong *param_3)

{
  longlong lVar1;
  void *pvVar2;
  int iVar3;
  ulonglong uVar4;
  void *pvVar5;
  void *_Dst;
  ulonglong unaff_RDI;
  longlong *plVar6;
  uint uVar7;
  longlong lVar8;
  uint local_res18 [2];
  longlong local_58 [2];
  void *local_48;
  void *pvStack_40;
  void *local_38;
  
  pvVar5 = (void *)0x0;
  local_res18[0] = 0;
  if ((param_3 != (longlong *)0x0) &&
     (iVar3 = clGetDeviceIDs(*param_1,param_2,0,0,local_res18), iVar3 + 1U < 2)) {
    local_48 = (void *)0x0;
    pvStack_40 = (void *)0x0;
    local_38 = (void *)0x0;
    if (local_res18[0] == 0) {
      _Dst = (void *)0x0;
      uVar7 = 0;
    }
    else {
      uVar4 = (ulonglong)local_res18[0] * 8;
      _Dst = pvVar5;
      if ((ulonglong)local_res18[0] != 0) {
        if (uVar4 < 0x1000) {
          _Dst = (void *)FUN_140e361a4(uVar4);
        }
        else {
          if (uVar4 + 0x27 <= uVar4) {
                    // WARNING: Subroutine does not return
            FUN_1400eab20();
          }
          lVar8 = FUN_140e361a4(uVar4 + 0x27);
          if (lVar8 == 0) goto LAB_1403ced36;
          _Dst = (void *)(lVar8 + 0x27U & 0xffffffffffffffe0);
          *(longlong *)((longlong)_Dst - 8) = lVar8;
        }
      }
      local_48 = _Dst;
      local_38 = (void *)(uVar4 + (longlong)_Dst);
      memset(_Dst,0,uVar4);
      pvStack_40 = (void *)(uVar4 + (longlong)_Dst);
      uVar7 = local_res18[0];
    }
    pvVar2 = pvStack_40;
    if (((uVar7 == 0) || (iVar3 = clGetDeviceIDs(*param_1,param_2,uVar7,_Dst,0), iVar3 == 0)) &&
       (uVar4 = (longlong)pvVar2 - (longlong)_Dst >> 3, FUN_1403d0e60(param_3,uVar4), uVar4 != 0)) {
      lVar8 = 0;
      do {
        lVar1 = *(longlong *)((longlong)_Dst + (longlong)pvVar5 * 8);
        if (lVar1 != 0) {
          clRetainDevice(lVar1);
        }
        plVar6 = (longlong *)(*param_3 + lVar8);
        if (plVar6 == local_58) {
          if (lVar1 != 0) {
            clReleaseDevice(lVar1);
          }
        }
        else {
          if ((*plVar6 != 0) && ((char)plVar6[1] != '\0')) {
            clReleaseDevice();
          }
          *plVar6 = lVar1;
          *(undefined1 *)(plVar6 + 1) = 1;
        }
        pvVar5 = (void *)((longlong)pvVar5 + 1);
        lVar8 = lVar8 + 0x10;
      } while (pvVar5 < (void *)((longlong)pvVar2 - (longlong)_Dst >> 3));
    }
    if (_Dst != (void *)0x0) {
      pvVar5 = _Dst;
      if ((0xfff < ((longlong)pvVar2 - (longlong)_Dst & 0xfffffffffffffff8U)) &&
         (pvVar5 = *(void **)((longlong)_Dst + -8),
         0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)pvVar5)))) {
LAB_1403ced36:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar5);
    }
  }
  return unaff_RDI;
}


/* [VA: 0x1403ced70 | MOBILeditForensic.exe.c:617680] */
undefined * FUN_1403ced70(void)

{
  if (*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) + 0x74
              ) < DAT_143665d20) {
    FUN_140e3681c(&DAT_143665d20);
    if (DAT_143665d20 == -1) {
      atexit(FUN_1418c3940);
      _Init_thread_footer(&DAT_143665d20);
      return &DAT_143665cf8;
    }
  }
  return &DAT_143665cf8;
}


/* [VA: 0x1403cede0 | MOBILeditForensic.exe.c:617697] */
QByteArray * FUN_1403cede0(undefined8 param_1,QByteArray *param_2,QByteArray *param_3,uint param_4)

{
  QByteArray *pQVar1;
  QByteArray *pQVar2;
  uint uVar3;
  ulonglong uVar4;
  longlong local_40;
  QByteArray local_38 [8];
  QByteArray local_30 [8];
  QByteArray local_28 [8];
  QByteArray local_20 [8];
  
  uVar4 = (ulonglong)param_4;
  pQVar1 = (QByteArray *)QByteArray::QByteArray(local_20,4,'\0');
  pQVar2 = (QByteArray *)QByteArray::QByteArray(local_28,0x40,'\0');
  pQVar2 = (QByteArray *)QByteArray::QByteArray(local_30,pQVar2);
  pQVar2 = QByteArray::append(pQVar2,param_3);
  QByteArray::QByteArray(local_38,pQVar2);
  QByteArray::~QByteArray(local_30);
  pQVar2 = (QByteArray *)QByteArray::QByteArray(local_30,local_38);
  pQVar1 = QByteArray::append(pQVar2,pQVar1);
  QByteArray::QByteArray((QByteArray *)&local_40,pQVar1);
  QByteArray::~QByteArray(local_30);
  QByteArray::~QByteArray(local_38);
  QByteArray::~QByteArray(local_28);
  QByteArray::~QByteArray(local_20);
  uVar3 = *(uint *)(local_40 + 4) & 0x80000003;
  if ((int)uVar3 < 0) {
    uVar3 = (uVar3 - 1 | 0xfffffffc) + 1;
  }
  if (uVar3 != 0) {
    pQVar1 = (QByteArray *)QByteArray::QByteArray(local_30,4 - uVar3,'\0');
    QByteArray::append((QByteArray *)&local_40,pQVar1);
    QByteArray::~QByteArray(local_30);
  }
  QByteArray::QByteArray(param_2);
  if (param_4 != 0) {
    do {
      QByteArray::append(param_2,(QByteArray *)&local_40);
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
  }
  QByteArray::~QByteArray((QByteArray *)&local_40);
  return param_2;
}


/* [VA: 0x1403cef80 | MOBILeditForensic.exe.c:617746] */
undefined8 * FUN_1403cef80(longlong *param_1,undefined8 *param_2,longlong *param_3)

{
  int *piVar1;
  code *pcVar2;
  undefined8 *puVar3;
  QHashData *pQVar4;
  uint uVar5;
  Node *pNVar6;
  QArrayData *pQVar7;
  QArrayData *pQVar8;
  undefined8 *puVar9;
  QHashData *pQVar10;
  char cVar11;
  bool bVar12;
  int iVar13;
  longlong lVar14;
  longlong *plVar15;
  undefined8 uVar16;
  longlong lVar17;
  Node *pNVar18;
  QString *pQVar19;
  QString *pQVar20;
  QString *pQVar21;
  QByteArray *this;
  longlong *plVar22;
  QArrayData **ppQVar23;
  QArrayData *pQVar24;
  longlong *plVar25;
  QMapNodeBase *pQVar26;
  undefined8 *puVar27;
  QTextStream *pQVar28;
  longlong lVar29;
  longlong *plVar30;
  void *pvVar31;
  QHashData *pQVar32;
  QMapNodeBase *pQVar33;
  longlong *plVar34;
  char *pcVar35;
  QMapNodeBase *pQVar36;
  void *pvVar37;
  void *pvVar38;
  QArrayData *pQVar39;
  ulonglong uVar40;
  uint uVar41;
  ulonglong uVar42;
  longlong *local_res8;
  undefined8 *local_res10;
  longlong *local_res18;
  undefined8 local_res20;
  Data *local_178;
  QHashData *local_170;
  uint local_168;
  uint local_164;
  longlong local_160;
  QArrayData *local_158;
  longlong *local_150;
  longlong *plStack_148;
  longlong *local_140;
  ulonglong local_138;
  longlong *local_130;
  longlong *plStack_128;
  longlong *local_120;
  longlong *local_118;
  undefined8 *local_110;
  QFile local_108 [8];
  longlong *local_100;
  longlong local_f8;
  longlong lStack_f0;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined8 local_e0;
  longlong *plStack_d8;
  longlong local_d0;
  char local_c8;
  char local_c0;
  undefined7 uStack_bf;
  undefined8 local_b0;
  ulonglong local_a8;
  undefined1 local_9c [4];
  undefined1 local_98 [8];
  undefined8 *local_90;
  undefined8 *local_88;
  undefined1 local_80;
  undefined8 *local_78;
  undefined8 *local_70;
  undefined1 local_68;
  undefined8 *local_60;
  undefined1 local_58;
  
  local_res8 = param_1;
  local_res10 = param_2;
  local_res18 = param_3;
  cVar11 = (**(code **)(*param_1 + 0x30))();
  if (cVar11 == '\0') {
LAB_1403cefc1:
    *param_2 = shared_null_exref;
    return param_2;
  }
  lVar14 = FUN_140128a30();
  plVar15 = FUN_14053c880(lVar14,(undefined8 *)local_108);
  uVar16 = FUN_140541250(plVar15,0x1e);
  if (local_100 != (longlong *)0x0) {
    FUN_1400ec010(local_100);
  }
  if ((char)uVar16 == '\0') goto LAB_1403cefc1;
  local_170 = (QHashData *)shared_null_exref;
  pNVar6 = (Node *)*param_3;
  plVar15 = *(longlong **)(pNVar6 + 8);
  iVar13 = *(int *)(pNVar6 + 0x20);
  while (iVar13 != 0) {
    iVar13 = iVar13 + -1;
    pNVar18 = (Node *)*plVar15;
    if (pNVar18 != pNVar6) goto LAB_1403cf040;
    plVar15 = plVar15 + 1;
  }
  goto LAB_1403cf0a2;
code_r0x0001403cf202:
  this = (QByteArray *)QIODevice::readAll((QIODevice *)local_108);
  plVar22 = (longlong *)QByteArray::toStdString(this);
  if (plStack_128 == plVar15) {
    FUN_1403cb970((longlong *)&local_130,plStack_128,plVar22);
    local_118 = local_120;
    plVar15 = local_120;
  }
  else {
    *plStack_128 = 0;
    plStack_128[1] = 0;
    plStack_128[2] = 0;
    plStack_128[3] = 0;
    lVar14 = plVar22[1];
    *plStack_128 = *plVar22;
    plStack_128[1] = lVar14;
    lVar14 = plVar22[3];
    plStack_128[2] = plVar22[2];
    plStack_128[3] = lVar14;
    plVar22[2] = 0;
    plVar22[3] = 0xf;
    *(undefined1 *)plVar22 = 0;
    plStack_128 = plStack_128 + 4;
  }
  if (0xf < local_138) {
    FUN_1400f47c0(&local_150,local_150,local_138);
  }
  local_140 = (longlong *)0x0;
  local_138 = 0xf;
  local_150 = (longlong *)((ulonglong)local_150 & 0xffffffffffffff00);
  QByteArray::~QByteArray((QByteArray *)&local_160);
  QFileDevice::close((QFileDevice *)local_108);
  QFile::~QFile(local_108);
  pQVar19 = pQVar19 + 8;
  if (pQVar19 == pQVar20) goto LAB_1403cf2da;
  goto LAB_1403cf150;
LAB_1403cf040:
  do {
    local_164 = *(uint *)(pNVar18 + 0xc);
    if (*(longlong *)(param_1[4] + 0x10) != 0) {
      lVar29 = 0;
      lVar14 = *(longlong *)(param_1[4] + 0x10);
      do {
        if (*(int *)(lVar14 + 0x18) < (int)local_164) {
          lVar17 = *(longlong *)(lVar14 + 0x10);
        }
        else {
          lVar17 = *(longlong *)(lVar14 + 8);
          lVar29 = lVar14;
        }
        lVar14 = lVar17;
      } while (lVar17 != 0);
      if ((lVar29 != 0) && (*(int *)(lVar29 + 0x18) <= (int)local_164)) {
        FUN_1401acb30((QHashData *)&local_170,&local_110,&local_164);
      }
    }
    pNVar18 = QHashData::nextNode(pNVar18);
  } while (pNVar18 != pNVar6);
LAB_1403cf0a2:
  if (*(int *)(*param_3 + 0x14) == *(int *)(local_170 + 0x14)) goto LAB_1403cff4e;
  local_130 = (longlong *)0x0;
  plStack_128 = (longlong *)0x0;
  plVar15 = (longlong *)0x0;
  local_118 = (longlong *)0x0;
  local_120 = (longlong *)0x0;
  (**(code **)(*param_1 + 0x60))(param_1);
  if (1 < *(uint *)local_178) {
    FUN_1401108f0((QListData *)&local_178,*(uint *)(local_178 + 4));
  }
  pQVar19 = (QString *)QListData::begin((QListData *)&local_178);
  if (1 < *(uint *)local_178) {
    FUN_1401108f0((QListData *)&local_178,*(uint *)(local_178 + 4));
  }
  pQVar20 = (QString *)QListData::end((QListData *)&local_178);
  if (pQVar19 != pQVar20) {
LAB_1403cf150:
    if (DAT_143665cc0 == (undefined8 *)0x0) {
      local_88 = (undefined8 *)&DAT_143665cc8;
      local_80 = 1;
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665cc8);
      if (DAT_143665cc0 == (undefined8 *)0x0) {
        DAT_143665cc0 = (undefined8 *)FUN_140e361a4(8);
        if (DAT_143665cc0 != (undefined8 *)0x0) {
          *DAT_143665cc0 = qutils::CResourcesManager::vftable;
        }
        DAT_143665cf0 = 1;
        local_110 = DAT_143665cc0;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665cc8);
    }
    puVar27 = DAT_143665cc0;
    pQVar21 = FUN_140151350((QString *)&local_res20,0x41ce4660,pQVar19);
    pQVar21 = FUN_1405daae0(puVar27,(QString *)&local_158,pQVar21);
    QFile::QFile(local_108,pQVar21);
    QString::~QString((QString *)&local_158);
    bVar12 = QFile::open(local_108,1);
    if (bVar12) goto code_r0x0001403cf202;
    lVar14 = FUN_1400e1f80();
    puVar27 = FUN_140565240(lVar14,&local_118,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                            ,0x59);
    pQVar28 = QTextStream::operator<<((QTextStream *)*puVar27,"Cannot read gpu source: ");
    pQVar28 = QTextStream::operator<<(pQVar28,pQVar19);
    pQVar28 = QTextStream::operator<<(pQVar28,", ");
    pQVar19 = (QString *)QIODevice::errorString((QIODevice *)local_108);
    QTextStream::operator<<(pQVar28,pQVar19);
    QString::~QString((QString *)&local_res8);
    if (local_118 != (longlong *)0x0) {
      (**(code **)*local_118)(local_118,1);
    }
    *param_2 = shared_null_exref;
    QFile::~QFile(local_108);
    if (*(int *)local_178 != 0) {
      if (*(int *)local_178 == -1) goto LAB_1403cf4ac;
      LOCK();
      *(int *)local_178 = *(int *)local_178 + -1;
      UNLOCK();
      if (*(int *)local_178 != 0) goto LAB_1403cf4ac;
    }
    iVar13 = *(int *)(local_178 + 8);
    pQVar19 = (QString *)(local_178 + ((longlong)*(int *)(local_178 + 0xc) + 2) * 8);
    while (pQVar19 != (QString *)(local_178 + ((longlong)iVar13 + 2) * 8)) {
      pQVar19 = pQVar19 + -8;
      QString::~QString(pQVar19);
    }
    QListData::dispose(local_178);
LAB_1403cf4ac:
    plVar34 = plStack_128;
    plVar30 = local_130;
    plVar22 = local_130;
    if (local_130 != (longlong *)0x0) {
      for (; plVar22 != plVar34; plVar22 = plVar22 + 4) {
        FUN_1400f48a0(plVar22);
      }
      plVar22 = plVar30;
      if ((0xfff < ((longlong)plVar15 - (longlong)plVar30 & 0xffffffffffffffe0U)) &&
         (plVar22 = (longlong *)plVar30[-1],
         0x1f < (ulonglong)((longlong)plVar30 + (-8 - (longlong)plVar22)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(plVar22);
    }
    if (*(int *)(local_170 + 0x10) == 0) goto LAB_1403cff7e;
    if (*(int *)(local_170 + 0x10) == -1) {
      return param_2;
    }
    LOCK();
    pQVar32 = local_170 + 0x10;
    *(int *)pQVar32 = *(int *)pQVar32 + -1;
    iVar13 = *(int *)pQVar32;
    UNLOCK();
    goto LAB_1403cff77;
  }
LAB_1403cf2da:
  if (*(int *)local_178 == 0) {
LAB_1403cf2fa:
    iVar13 = *(int *)(local_178 + 8);
    pQVar19 = (QString *)(local_178 + ((longlong)*(int *)(local_178 + 0xc) + 2) * 8);
    while (pQVar19 != (QString *)(local_178 + ((longlong)iVar13 + 2) * 8)) {
      pQVar19 = pQVar19 + -8;
      QString::~QString(pQVar19);
    }
    QListData::dispose(local_178);
  }
  else if (*(int *)local_178 != -1) {
    LOCK();
    iVar13 = *(int *)local_178;
    *(int *)local_178 = *(int *)local_178 + -1;
    UNLOCK();
    if (iVar13 == 1) goto LAB_1403cf2fa;
  }
  ppQVar23 = FUN_1403cdb80();
  pQVar24 = *ppQVar23;
  if (*(int *)pQVar24 == 0) {
    uVar5 = *(uint *)(*ppQVar23 + 8);
    if ((int)uVar5 < 0) {
      pQVar24 = QArrayData::allocate(0x28,8,uVar5 & 0x7fffffff,0);
      local_158 = pQVar24;
      if (pQVar24 == (QArrayData *)0x0) {
        qBadAlloc();
      }
      *(uint *)(pQVar24 + 8) = *(uint *)(pQVar24 + 8) | 0x80000000;
    }
    else {
      pQVar24 = QArrayData::allocate(0x28,8,(longlong)*(int *)(*ppQVar23 + 4),0);
      local_158 = pQVar24;
      if (pQVar24 == (QArrayData *)0x0) {
        qBadAlloc();
      }
    }
    if ((*(uint *)(pQVar24 + 8) & 0x7fffffff) != 0) {
      pQVar39 = *ppQVar23;
      lVar14 = *(longlong *)(pQVar39 + 0x10);
      iVar13 = *(int *)(pQVar39 + 4);
      pQVar7 = pQVar24 + *(longlong *)(pQVar24 + 0x10);
      pQVar8 = pQVar39 + lVar14;
      while (pQVar8 != pQVar39 + lVar14 + (longlong)iVar13 * 0x28) {
        *(undefined8 *)pQVar7 = *(undefined8 *)pQVar8;
        lVar29 = *(longlong *)(pQVar8 + 8);
        *(longlong *)(pQVar7 + 8) = lVar29;
        pQVar7[0x10] = (QArrayData)0x1;
        if (lVar29 != 0) {
          clRetainDevice();
        }
        QString::QString((QString *)(pQVar7 + 0x18),(QString *)(pQVar8 + 0x18));
        pQVar7[0x20] = pQVar8[0x20];
        pQVar7 = pQVar7 + 0x28;
        pQVar8 = pQVar8 + 0x28;
      }
      *(uint *)(pQVar24 + 4) = *(uint *)(*ppQVar23 + 4);
    }
  }
  else {
    if (*(int *)pQVar24 != -1) {
      LOCK();
      *(int *)pQVar24 = *(int *)pQVar24 + 1;
      UNLOCK();
    }
    pQVar24 = *ppQVar23;
    local_158 = pQVar24;
  }
  local_164 = 0;
  plVar15 = local_res18;
  pQVar32 = local_170;
  plVar22 = local_130;
  if (0 < (int)*(uint *)(pQVar24 + 4)) {
    do {
      uVar5 = local_164;
      puVar27 = (undefined8 *)*plVar15;
      local_168 = local_164;
      if (*(uint *)(puVar27 + 4) != 0) {
        uVar41 = local_164 ^ *(uint *)((longlong)puVar27 + 0x24);
        puVar3 = (undefined8 *)
                 (puVar27[1] + ((ulonglong)uVar41 % (ulonglong)*(uint *)(puVar27 + 4)) * 8);
        for (puVar9 = (undefined8 *)*puVar3;
            (puVar9 != puVar27 &&
            ((uVar41 != *(uint *)(puVar9 + 1) || (local_164 != *(uint *)((longlong)puVar9 + 0xc)))))
            ; puVar9 = (undefined8 *)*puVar9) {
          puVar3 = puVar9;
        }
        plVar15 = local_res18;
        if ((undefined8 *)*puVar3 != puVar27) {
          if (*(uint *)(pQVar32 + 0x20) != 0) {
            pQVar4 = (QHashData *)
                     (*(longlong *)(pQVar32 + 8) +
                     ((ulonglong)(local_164 ^ *(uint *)(pQVar32 + 0x24)) %
                     (ulonglong)*(uint *)(pQVar32 + 0x20)) * 8);
            for (pQVar10 = *(QHashData **)pQVar4; pQVar10 != pQVar32;
                pQVar10 = *(QHashData **)pQVar10) {
              if (((local_164 ^ *(uint *)(pQVar32 + 0x24)) == *(uint *)(pQVar10 + 8)) &&
                 (local_164 == *(uint *)(pQVar10 + 0xc))) {
                if (*(QHashData **)pQVar4 != pQVar32) goto LAB_1403cfc49;
                break;
              }
              pQVar4 = pQVar10;
            }
          }
          local_f8 = 0;
          lStack_f0 = 0;
          local_e8 = 0;
          local_e4 = 1;
          local_e0 = 0;
          plStack_d8 = (longlong *)0x0;
          if (1 < *(uint *)pQVar24) {
            if ((*(uint *)(pQVar24 + 8) & 0x7fffffff) == 0) {
              local_158 = QArrayData::allocate(0x28,8,0,2);
              pQVar24 = local_158;
            }
            else {
              FUN_140385ac0((longlong *)&local_158,*(uint *)(pQVar24 + 8) & 0x7fffffff,0);
              pQVar24 = local_158;
            }
          }
          local_res20 = *(undefined8 *)
                         (pQVar24 + *(longlong *)(pQVar24 + 0x10) + (longlong)(int)uVar5 * 0x28 + 8)
          ;
          local_f8 = clCreateContext(0,1,&local_res20,0,0,local_9c);
          local_160 = 0;
          uVar42 = (longlong)plStack_128 - (longlong)plVar22 >> 5;
          local_150 = (longlong *)0x0;
          plStack_148 = (longlong *)0x0;
          local_140 = (longlong *)0x0;
          if (uVar42 == 0) {
            plVar15 = (longlong *)0x0;
          }
          else {
            if (0x1fffffffffffffff < uVar42) {
                    // WARNING: Subroutine does not return
              FUN_1400f3840();
            }
            uVar40 = uVar42 * 8;
            if (uVar40 == 0) {
              plVar15 = (longlong *)0x0;
            }
            else if (uVar40 < 0x1000) {
              plVar15 = (longlong *)FUN_140e361a4(uVar40);
            }
            else {
              if (uVar40 + 0x27 <= uVar40) goto LAB_1403cffae;
              lVar14 = FUN_140e361a4(uVar40 + 0x27);
              if (lVar14 == 0) goto LAB_1403cff2a;
              plVar15 = (longlong *)(lVar14 + 0x27U & 0xffffffffffffffe0);
              plVar15[-1] = lVar14;
            }
            local_150 = plVar15;
            local_140 = plVar15 + uVar42;
            memset(plVar15,0,uVar40);
            plStack_148 = plVar15 + uVar42;
          }
          plVar22 = plStack_148;
          uVar40 = uVar42 * 8;
          pvVar37 = (void *)0x0;
          pvVar31 = (void *)0x0;
          if (uVar42 != 0) {
            if (0x1fffffffffffffff < uVar42) {
              FUN_1403cd450();
LAB_1403cffae:
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            if (uVar40 != 0) {
              if (uVar40 < 0x1000) {
                pvVar37 = (void *)FUN_140e361a4(uVar40);
              }
              else {
                if (uVar40 + 0x27 <= uVar40) {
                    // WARNING: Subroutine does not return
                  FUN_1400eab20();
                }
                lVar14 = FUN_140e361a4(uVar40 + 0x27);
                if (lVar14 == 0) goto LAB_1403cff23;
                pvVar37 = (void *)(lVar14 + 0x27U & 0xffffffffffffffe0);
                *(longlong *)((longlong)pvVar37 - 8) = lVar14;
              }
            }
            pvVar31 = (void *)((longlong)pvVar37 + uVar40);
            memset(pvVar37,0,(longlong)pvVar31 - (longlong)pvVar37);
          }
          lVar14 = local_f8;
          uVar40 = 0;
          if (uVar42 != 0) {
            plVar30 = plVar15;
            do {
              plVar25 = local_130 + (longlong)(int)uVar40 * 4;
              plVar34 = plVar25;
              if (0xf < (ulonglong)plVar25[3]) {
                plVar34 = (longlong *)*plVar25;
              }
              *(longlong **)((longlong)plVar30 + ((longlong)pvVar37 - (longlong)plVar15)) = plVar34;
              *plVar30 = plVar25[2];
              uVar40 = uVar40 + 1;
              plVar30 = plVar30 + 1;
            } while (uVar40 < uVar42);
          }
          local_160 = clCreateProgramWithSource
                                (local_f8,uVar42 & 0xffffffff,pvVar37,plVar15,local_98);
          if (pvVar37 != (void *)0x0) {
            pvVar38 = pvVar37;
            if ((0xfff < (ulonglong)(((longlong)pvVar31 - (longlong)pvVar37 >> 3) * 8)) &&
               (pvVar38 = *(void **)((longlong)pvVar37 + -8),
               0x1f < (ulonglong)((longlong)pvVar37 + (-8 - (longlong)pvVar38)))) {
LAB_1403cff23:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar38);
          }
          if (plVar15 != (longlong *)0x0) {
            plVar30 = plVar15;
            if ((0xfff < (ulonglong)(((longlong)plVar22 - (longlong)plVar15 >> 3) * 8)) &&
               (plVar30 = (longlong *)plVar15[-1],
               0x1f < (ulonglong)((longlong)plVar15 + (-8 - (longlong)plVar30)))) {
LAB_1403cff2a:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(plVar30);
          }
          pQVar36 = (QMapNodeBase *)0x0;
          iVar13 = clBuildProgram(local_160,0,0,0,0,0);
          FUN_1403cc020(&local_160,(longlong *)&local_150,(int *)0x0);
          FUN_1403cd390((longlong *)&local_150);
          plVar15 = local_res8;
          if (iVar13 == 0) {
            puVar27 = (undefined8 *)(**(code **)(*local_res8 + 0x58))(local_res8,&local_150);
            if (0xf < (ulonglong)puVar27[3]) {
              puVar27 = (undefined8 *)*puVar27;
            }
            lVar14 = clCreateKernel(local_160,puVar27,&local_178);
            lStack_f0 = lVar14;
            if (0xf < local_138) {
              plVar22 = local_150;
              if ((0xfff < local_138 + 1) &&
                 (plVar22 = (longlong *)local_150[-1],
                 0x1f < (ulonglong)((longlong)local_150 + (-8 - (longlong)plVar22)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(plVar22);
            }
            FUN_1403cd880(plVar15 + 4);
            uVar5 = local_168;
            pQVar33 = *(QMapNodeBase **)(plVar15[4] + 0x10);
            pQVar26 = (QMapNodeBase *)(plVar15[4] + 8);
            bVar12 = true;
            if (pQVar33 == (QMapNodeBase *)0x0) {
LAB_1403cfeac:
              FUN_1403cd6e0((QMapDataBase *)plVar15[4],&local_164,&local_f8,pQVar26,bVar12);
              lVar14 = lStack_f0;
            }
            else {
              do {
                pQVar26 = pQVar33;
                if (*(int *)(pQVar26 + 0x18) < (int)local_168) {
                  pQVar33 = *(QMapNodeBase **)(pQVar26 + 0x10);
                }
                else {
                  pQVar33 = *(QMapNodeBase **)(pQVar26 + 8);
                  pQVar36 = pQVar26;
                }
                bVar12 = *(int *)(pQVar26 + 0x18) >= (int)local_168;
              } while (pQVar33 != (QMapNodeBase *)0x0);
              if ((pQVar36 == (QMapNodeBase *)0x0) || ((int)local_168 < *(int *)(pQVar36 + 0x18)))
              goto LAB_1403cfeac;
              pQVar26 = pQVar36 + 0x20;
              if (pQVar26 != (QMapNodeBase *)&local_f8) {
                if (*(longlong *)pQVar26 != 0) {
                  clReleaseContext();
                }
                *(longlong *)pQVar26 = local_f8;
                if (local_f8 != 0) {
                  clRetainContext(local_f8);
                }
              }
              pQVar26 = pQVar36 + 0x28;
              if (pQVar26 != (QMapNodeBase *)&lStack_f0) {
                if (*(longlong *)pQVar26 != 0) {
                  clReleaseKernel();
                }
                *(longlong *)pQVar26 = lVar14;
                if (lVar14 != 0) {
                  clRetainKernel(lVar14);
                }
              }
              *(undefined4 *)(pQVar36 + 0x30) = 0;
              *(undefined4 *)(pQVar36 + 0x34) = 1;
              *(undefined8 *)(pQVar36 + 0x38) = 0;
              plVar15 = *(longlong **)(pQVar36 + 0x40);
              *(undefined8 *)(pQVar36 + 0x40) = 0;
              if (plVar15 != (longlong *)0x0) {
                LOCK();
                plVar22 = plVar15 + 1;
                lVar29 = *plVar22;
                *(int *)plVar22 = (int)*plVar22 + -1;
                UNLOCK();
                if ((int)lVar29 == 1) {
                  (**(code **)*plVar15)(plVar15);
                  LOCK();
                  piVar1 = (int *)((longlong)plVar15 + 0xc);
                  iVar13 = *piVar1;
                  *piVar1 = *piVar1 + -1;
                  UNLOCK();
                  if (iVar13 == 1) {
                    (**(code **)(*plVar15 + 8))(plVar15);
                  }
                }
              }
            }
            FUN_1401acb30((QHashData *)&local_170,(undefined8 *)local_108,&local_164);
            if (local_160 != 0) {
              clReleaseProgram();
            }
            if (plStack_d8 != (longlong *)0x0) {
              FUN_1400ec010(plStack_d8);
            }
            if (lVar14 != 0) {
              clReleaseKernel(lVar14);
            }
            plVar15 = local_res18;
            pQVar32 = local_170;
            plVar22 = local_130;
            if (local_f8 != 0) {
              clReleaseContext();
              plVar15 = local_res18;
              pQVar32 = local_170;
              plVar22 = local_130;
              local_168 = uVar5;
            }
          }
          else {
            if (DAT_143676a10 == (QMapNodeBase *)0x0) {
              local_70 = &DAT_143676a68;
              local_68 = 1;
              EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
              if (DAT_143676a10 == (QMapNodeBase *)0x0) {
                local_78 = (undefined8 *)FUN_140e361a4(0x58);
                pQVar26 = pQVar36;
                if (local_78 != (undefined8 *)0x0) {
                  pQVar26 = (QMapNodeBase *)FUN_1405643d0(local_78);
                }
                DAT_143676a90 = 1;
                DAT_143676a10 = pQVar26;
              }
              LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
            }
            puVar27 = FUN_140565240((longlong)DAT_143676a10,&local_90,5,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                    ,0x69);
            pQVar28 = QTextStream::operator<<((QTextStream *)*puVar27,"Build error status: ");
            QTextStream::operator<<(pQVar28,iVar13);
            if (local_90 != (undefined8 *)0x0) {
              (**(code **)*local_90)(local_90,1);
            }
            FUN_1403cc020(&local_160,(longlong *)&local_150,(int *)0x0);
            plVar22 = plStack_148;
            for (plVar15 = local_150; plVar15 != plVar22; plVar15 = plVar15 + 6) {
              local_d0 = *plVar15;
              local_c8 = '\x01';
              if (local_d0 != 0) {
                clRetainDevice();
              }
              FUN_140293c50((undefined8 *)&local_c0,plVar15 + 2);
              if (DAT_143676a10 == (QMapNodeBase *)0x0) {
                local_60 = &DAT_143676a68;
                local_58 = 1;
                EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
                if (DAT_143676a10 == (QMapNodeBase *)0x0) {
                  local_88 = (undefined8 *)FUN_140e361a4(0x58);
                  pQVar26 = pQVar36;
                  if (local_88 != (undefined8 *)0x0) {
                    pQVar26 = (QMapNodeBase *)FUN_1405643d0(local_88);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = pQVar26;
                }
                LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
              }
              puVar27 = FUN_140565240((longlong)DAT_143676a10,&local_110,5,
                                      "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                      ,0x6b);
              pQVar28 = QTextStream::operator<<((QTextStream *)*puVar27,"Build error: ");
              pcVar35 = &local_c0;
              if (0xf < local_a8) {
                pcVar35 = (char *)CONCAT71(uStack_bf,local_c0);
              }
              QTextStream::operator<<(pQVar28,pcVar35);
              if (local_110 != (undefined8 *)0x0) {
                (**(code **)*local_110)(local_110,1);
              }
              if (0xf < local_a8) {
                pvVar37 = (void *)CONCAT71(uStack_bf,local_c0);
                pvVar31 = pvVar37;
                if ((0xfff < local_a8 + 1) &&
                   (pvVar31 = *(void **)((longlong)pvVar37 + -8),
                   0x1f < (ulonglong)((longlong)pvVar37 + (-8 - (longlong)pvVar31)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(pvVar31);
              }
              local_b0 = 0;
              local_a8 = 0xf;
              local_c0 = '\0';
              if ((local_d0 != 0) && (local_c8 != '\0')) {
                clReleaseDevice();
              }
            }
            FUN_1403cd390((longlong *)&local_150);
            if (local_160 != 0) {
              clReleaseProgram();
            }
            plVar15 = local_res18;
            pQVar32 = local_170;
            plVar22 = local_130;
            if (lVar14 != 0) {
              clReleaseContext(lVar14);
              plVar15 = local_res18;
              pQVar32 = local_170;
              plVar22 = local_130;
            }
          }
        }
      }
LAB_1403cfc49:
      local_164 = local_168 + 1;
    } while ((int)local_164 < (int)*(uint *)(pQVar24 + 4));
  }
  local_168 = local_164;
  if (*(int *)pQVar24 == 0) {
LAB_1403cfc7c:
    lVar14 = *(longlong *)(pQVar24 + 0x10);
    iVar13 = *(int *)(pQVar24 + 4);
    pQVar39 = pQVar24 + lVar14;
    while (pQVar7 = pQVar39, pQVar7 != pQVar24 + lVar14 + (longlong)iVar13 * 0x28) {
      pQVar39 = pQVar7 + 0x28;
      QString::~QString((QString *)(pQVar7 + 0x18));
      if ((*(longlong *)(pQVar7 + 8) != 0) && (pQVar7[0x10] != (QArrayData)0x0)) {
        clReleaseDevice();
      }
    }
    QArrayData::deallocate(pQVar24,0x28,8);
  }
  else if (*(int *)pQVar24 != -1) {
    LOCK();
    *(int *)pQVar24 = *(int *)pQVar24 + -1;
    UNLOCK();
    if (*(int *)pQVar24 == 0) goto LAB_1403cfc7c;
  }
  param_2 = local_res10;
  if (plVar22 != (longlong *)0x0) {
    FUN_14030de00(plVar22,plStack_128);
    plVar15 = plVar22;
    if ((0xfff < ((longlong)local_118 - (longlong)plVar22 & 0xffffffffffffffe0U)) &&
       (plVar15 = (longlong *)plVar22[-1],
       0x1f < (ulonglong)((longlong)plVar22 + (-8 - (longlong)plVar15)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar15);
    param_2 = local_res10;
  }
LAB_1403cff4e:
  *param_2 = local_170;
  local_170 = (QHashData *)shared_null_exref;
  if (*(int *)(shared_null_exref + 0x10) != 0) {
    if (*(int *)(shared_null_exref + 0x10) == -1) {
      return param_2;
    }
    LOCK();
    pcVar2 = shared_null_exref + 0x10;
    iVar13 = *(int *)pcVar2;
    *(int *)pcVar2 = *(int *)pcVar2 + -1;
    UNLOCK();
    iVar13 = iVar13 + -1;
LAB_1403cff77:
    if (iVar13 != 0) {
      return param_2;
    }
  }
LAB_1403cff7e:
  QHashData::free_helper(local_170,(_func_void_Node_ptr *)&DAT_1401abaa0);
  return param_2;
}


/* [VA: 0x1403cffc0 | MOBILeditForensic.exe.c:618510] */
undefined4 FUN_1403cffc0(longlong *param_1,int param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  char cVar3;
  undefined4 uVar4;
  longlong lVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  longlong *plVar9;
  undefined4 local_res8;
  undefined4 uStackX_c;
  int local_res10 [2];
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined *local_78;
  longlong local_70;
  longlong *local_68;
  longlong *plStack_60;
  longlong local_58;
  
  local_res8 = 0;
  plVar9 = param_1 + 4;
  local_res10[0] = param_2;
  lVar5 = FUN_1403cd1c0(plVar9,local_res10);
  if (*(int *)(lVar5 + 0x10) == 0) {
    uVar4 = (**(code **)(*param_1 + 0x68))(param_1,param_2);
    *(undefined4 *)(lVar5 + 0x10) = uVar4;
    cVar3 = (**(code **)(*param_1 + 0x78))(param_1,param_2);
    if (cVar3 == '\0') {
      *(undefined4 *)(lVar5 + 0x10) = 0;
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0x7f);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Failed to prepare buffers for gpu(");
      pQVar8 = QTextStream::operator<<(pQVar8,param_2);
      QTextStream::operator<<(pQVar8,")");
      puVar7 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
      if (puVar7 != (undefined8 *)0x0) {
        (**(code **)*puVar7)(puVar7,1);
      }
    }
    local_70 = FUN_1403cd1c0(plVar9,local_res10);
    local_68 = (longlong *)0x0;
    plStack_60 = (longlong *)0x0;
    local_58 = 0;
    local_res8 = 1;
    local_78 = &DAT_140e382aa;
    FUN_1403cc690(&local_78,0x1081,(longlong *)&local_68);
    plVar2 = plStack_60;
    plVar1 = local_68;
    lVar6 = FUN_1400e1f80();
    if (plVar1 == plVar2) {
      puVar7 = FUN_140565240(lVar6,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0x89);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Cannot get GPU devices: ");
      QTextStream::operator<<(pQVar8,param_2);
      local_res20 = local_res18;
    }
    else {
      puVar7 = FUN_140565240(lVar6,&local_res18,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0x83);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"GPU batch size (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_2);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      lVar6 = FUN_1403cd1c0(plVar9,local_res10);
      QTextStream::operator<<(pQVar8,*(int *)(lVar6 + 0x10));
      if (local_res18 != (undefined8 *)0x0) {
        (**(code **)*local_res18)(local_res18,1);
      }
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res20,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0x84);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"GPU preferred group size (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_2);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      lVar6 = FUN_1403cd1c0(plVar9,local_res10);
      clGetKernelWorkGroupInfo(*(undefined8 *)(lVar6 + 8),*plVar1,0x11b3,8,&local_res18,0);
      QTextStream::operator<<(pQVar8,(__uint64)local_res18);
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res20,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0x85);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"GPU max group size (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_2);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      lVar6 = FUN_1403cd1c0(plVar9,local_res10);
      clGetKernelWorkGroupInfo(*(undefined8 *)(lVar6 + 8),*plVar1,0x11b0,8,&local_res18,0);
      QTextStream::operator<<(pQVar8,(__uint64)local_res18);
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res20,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0x86);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"GPU min private memory size (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_2);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      lVar6 = FUN_1403cd1c0(plVar9,local_res10);
      clGetKernelWorkGroupInfo(*(undefined8 *)(lVar6 + 8),*plVar1,0x11b4,8,&local_res18,0);
      QTextStream::operator<<(pQVar8,(__uint64)local_res18);
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res20,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0x87);
      pQVar8 = QTextStream::operator<<
                         ((QTextStream *)*puVar7,"GPU required local memory for kernel (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_2);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      lVar6 = FUN_1403cd1c0(plVar9,local_res10);
      clGetKernelWorkGroupInfo(*(undefined8 *)(lVar6 + 8),*plVar1,0x11b2,8,&local_res18,0);
      QTextStream::operator<<(pQVar8,(__uint64)local_res18);
    }
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    plVar9 = plVar1;
    if (plVar1 != (longlong *)0x0) {
      for (; plVar9 != plVar2; plVar9 = plVar9 + 2) {
        if ((*plVar9 != 0) && ((char)plVar9[1] != '\0')) {
          clReleaseDevice();
        }
      }
      plVar9 = plVar1;
      if ((0xfff < (local_58 - (longlong)plVar1 & 0xfffffffffffffff0U)) &&
         (plVar9 = (longlong *)plVar1[-1],
         0x1f < (ulonglong)((longlong)plVar1 + (-8 - (longlong)plVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(plVar9);
    }
  }
  return *(undefined4 *)(lVar5 + 0x10);
}


/* [VA: 0x1403d04c0 | MOBILeditForensic.exe.c:618661] */
uint FUN_1403d04c0(longlong *param_1,int param_2)

{
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  longlong *plVar5;
  uint uVar6;
  int local_res8;
  undefined4 uStackX_c;
  int local_res10 [2];
  undefined4 local_res18 [4];
  longlong *local_48;
  longlong *local_40;
  longlong local_38;
  
  uVar6 = 0;
  plVar5 = param_1 + 4;
  local_res10[0] = param_2;
  lVar2 = FUN_1403cd1c0(plVar5,local_res10);
  FUN_1403cc460(lVar2,(longlong *)&local_48,(undefined4 *)0x0);
  if (local_48 == local_40) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,(undefined8 *)&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                           ,0x98);
    QTextStream::operator<<((QTextStream *)*puVar3,"No GPU device found");
    puVar3 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
    if (puVar3 != (undefined8 *)0x0) {
      (**(code **)*puVar3)(puVar3,1);
    }
  }
  else {
    clGetDeviceInfo(*local_48,0x1002,4,&local_res8,0);
    lVar2 = FUN_1403cd1c0(plVar5,local_res10);
    clGetKernelWorkGroupInfo(*(undefined8 *)(lVar2 + 8),*local_48,0x11b3,8,local_res18,0);
    lVar2 = FUN_1403cd1c0(plVar5,local_res10);
    *(undefined4 *)(lVar2 + 0x14) = local_res18[0];
    lVar2 = FUN_1403cd1c0(plVar5,local_res10);
    uVar6 = local_res8 * *(int *)(lVar2 + 0x14) * 2;
    clGetDeviceInfo(*local_48,0x1010,8,&local_res8,0);
    uVar4 = (**(code **)(*param_1 + 0x70))(param_1);
    if ((double)CONCAT44(uStackX_c,local_res8) * 0.9 < (double)(uVar6 * uVar4)) {
      lVar2 = FUN_1403cd1c0(plVar5,local_res10);
      iVar1 = *(int *)(lVar2 + 0x14);
      lVar2 = FUN_1403cd1c0(plVar5,local_res10);
      uVar6 = (int)((((CONCAT44(uStackX_c,local_res8) / 10) * 9) / uVar4) /
                   (ulonglong)(longlong)iVar1) * *(int *)(lVar2 + 0x14);
    }
  }
  plVar5 = local_48;
  if (local_48 != (longlong *)0x0) {
    for (; plVar5 != local_40; plVar5 = plVar5 + 2) {
      if ((*plVar5 != 0) && ((char)plVar5[1] != '\0')) {
        clReleaseDevice();
      }
    }
    plVar5 = local_48;
    if ((0xfff < (local_38 - (longlong)local_48 & 0xfffffffffffffff0U)) &&
       (plVar5 = (longlong *)local_48[-1],
       0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)plVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar5);
  }
  return uVar6;
}


/* [VA: 0x1403d0720 | MOBILeditForensic.exe.c:618733] */
longlong * FUN_1403d0720(longlong *param_1,longlong *param_2,int *param_3,QMapNodeBase *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  QMapDataBase *pQVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 uVar7;
  QMapNodeBase *pQVar8;
  QMapNodeBase *pQVar9;
  bool bVar10;
  QMapDataBase *pQVar11;
  
  FUN_1403cd880(param_1);
  pQVar4 = (QMapDataBase *)*param_1;
  pQVar9 = (QMapNodeBase *)0x0;
  bVar10 = true;
  pQVar11 = pQVar4 + 8;
  if (*(QMapNodeBase **)(pQVar4 + 0x10) != (QMapNodeBase *)0x0) {
    iVar3 = *param_3;
    pQVar8 = *(QMapNodeBase **)(pQVar4 + 0x10);
    do {
      pQVar11 = (QMapDataBase *)pQVar8;
      if (*(int *)(pQVar11 + 0x18) < iVar3) {
        pQVar8 = *(QMapNodeBase **)(pQVar11 + 0x10);
      }
      else {
        pQVar8 = *(QMapNodeBase **)(pQVar11 + 8);
        pQVar9 = (QMapNodeBase *)pQVar11;
      }
      bVar10 = iVar3 <= *(int *)(pQVar11 + 0x18);
    } while (pQVar8 != (QMapNodeBase *)0x0);
    if ((pQVar9 != (QMapNodeBase *)0x0) && (*(int *)(pQVar9 + 0x18) <= iVar3)) {
      pQVar8 = pQVar9 + 0x20;
      if (pQVar8 != param_4) {
        if (*(longlong *)pQVar8 != 0) {
          clReleaseContext();
        }
        lVar5 = *(longlong *)param_4;
        *(longlong *)pQVar8 = lVar5;
        if (lVar5 != 0) {
          clRetainContext();
        }
      }
      pQVar8 = pQVar9 + 0x28;
      if (pQVar8 != param_4 + 8) {
        if (*(longlong *)pQVar8 != 0) {
          clReleaseKernel();
        }
        lVar5 = *(longlong *)(param_4 + 8);
        *(longlong *)pQVar8 = lVar5;
        if (lVar5 != 0) {
          clRetainKernel();
        }
      }
      *(undefined4 *)(pQVar9 + 0x30) = *(undefined4 *)(param_4 + 0x10);
      *(undefined4 *)(pQVar9 + 0x34) = *(undefined4 *)(param_4 + 0x14);
      if (*(longlong *)(param_4 + 0x20) != 0) {
        LOCK();
        piVar1 = (int *)(*(longlong *)(param_4 + 0x20) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      plVar6 = *(longlong **)(pQVar9 + 0x40);
      uVar7 = *(undefined8 *)(param_4 + 0x20);
      *(undefined8 *)(pQVar9 + 0x38) = *(undefined8 *)(param_4 + 0x18);
      *(undefined8 *)(pQVar9 + 0x40) = uVar7;
      if (plVar6 != (longlong *)0x0) {
        LOCK();
        plVar2 = plVar6 + 1;
        lVar5 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar5 == 1) {
          (**(code **)*plVar6)(plVar6);
          LOCK();
          piVar1 = (int *)((longlong)plVar6 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar6 + 8))(plVar6);
          }
        }
      }
      *param_2 = (longlong)pQVar9;
      return param_2;
    }
  }
  pQVar9 = FUN_1403cd6e0(pQVar4,param_3,(longlong *)param_4,(QMapNodeBase *)pQVar11,bVar10);
  *param_2 = (longlong)pQVar9;
  return param_2;
}


/* [VA: 0x1403d0880 | MOBILeditForensic.exe.c:618831] */
undefined8 * FUN_1403d0880(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0xe;
  param_2[3] = 0xf;
  *param_2 = 0x6f736c65706d6f63;
  *(undefined4 *)(param_2 + 1) = 0x616d5f6e;
  *(undefined2 *)((longlong)param_2 + 0xc) = 0x6e69;
  *(undefined1 *)((longlong)param_2 + 0xe) = 0;
  return param_2;
}


/* [VA: 0x1403d08d0 | MOBILeditForensic.exe.c:618847] */
undefined8 FUN_1403d08d0(longlong param_1,int param_2)

{
  longlong *plVar1;
  int *piVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong *plVar5;
  int iVar6;
  longlong lVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  QTextStream *pQVar10;
  undefined8 uVar11;
  longlong lVar12;
  undefined4 local_res8 [2];
  int local_res10 [2];
  undefined8 *local_res18;
  longlong local_68;
  longlong local_60;
  longlong local_58;
  longlong local_50;
  longlong *local_48;
  longlong *local_40;
  
  puVar8 = (undefined8 *)0x0;
  plVar1 = (longlong *)(param_1 + 0x20);
  local_res10[0] = param_2;
  lVar7 = FUN_1403cd1c0(plVar1,local_res10);
  if (*(longlong *)(lVar7 + 0x18) == 0) {
    local_res18 = (undefined8 *)FUN_140e361a4(0x38);
    if (local_res18 != (undefined8 *)0x0) {
      *local_res18 = 0;
      local_res18[1] = 0;
      *(undefined4 *)(local_res18 + 1) = 1;
      *(undefined4 *)((longlong)local_res18 + 0xc) = 1;
      *local_res18 = std::_Ref_count_obj2<>::vftable;
      local_res18[2] = 0;
      local_res18[3] = 0;
      local_res18[4] = 0;
      local_res18[5] = 0;
      local_res18[2] = 0;
      local_res18[3] = 0;
      local_res18[4] = 0;
      local_res18[5] = 0;
      local_res18[6] = 0;
      puVar8 = local_res18;
    }
    local_48 = puVar8 + 2;
    local_40 = puVar8;
    lVar7 = FUN_1403cd1c0(plVar1,local_res10);
    *(undefined8 **)(lVar7 + 0x18) = puVar8 + 2;
    plVar4 = *(longlong **)(lVar7 + 0x20);
    *(undefined8 **)(lVar7 + 0x20) = puVar8;
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar5 = plVar4 + 1;
      lVar7 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar6 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
  }
  lVar7 = FUN_1403cd1c0(plVar1,local_res10);
  if (*(longlong *)(lVar7 + 0x20) != 0) {
    LOCK();
    piVar2 = (int *)(*(longlong *)(lVar7 + 0x20) + 8);
    *piVar2 = *piVar2 + 1;
    UNLOCK();
  }
  plVar4 = *(longlong **)(lVar7 + 0x18);
  plVar5 = *(longlong **)(lVar7 + 0x20);
  local_48 = plVar4;
  local_40 = plVar5;
  lVar7 = FUN_1403cd1c0(plVar1,local_res10);
  iVar6 = *(int *)(lVar7 + 0x10);
  puVar8 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  plVar9 = FUN_1403ccc30(&local_res18,puVar8,0,(int *)0x0);
  if (plVar4 != plVar9) {
    if (*plVar4 != 0) {
      clReleaseCommandQueue();
    }
    *plVar4 = *plVar9;
    *plVar9 = 0;
  }
  if (local_res18 != (undefined8 *)0x0) {
    clReleaseCommandQueue();
  }
  puVar8 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  lVar7 = clCreateBuffer(*puVar8,4,iVar6 * 0xc,0,&local_res18);
  plVar9 = plVar4 + 1;
  if (plVar9 == &local_68) {
    if (lVar7 != 0) {
      clReleaseMemObject(lVar7);
    }
  }
  else {
    if (*plVar9 != 0) {
      clReleaseMemObject();
    }
    *plVar9 = lVar7;
  }
  puVar8 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  lVar12 = (longlong)iVar6 << 2;
  lVar7 = clCreateBuffer(*puVar8,4,lVar12,0,&local_res18);
  plVar9 = plVar4 + 2;
  if (plVar9 == &local_60) {
    if (lVar7 != 0) {
      clReleaseMemObject(lVar7);
    }
  }
  else {
    if (*plVar9 != 0) {
      clReleaseMemObject();
    }
    *plVar9 = lVar7;
  }
  puVar8 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  lVar7 = clCreateBuffer(*puVar8,4,lVar12,0,&local_res18);
  plVar9 = plVar4 + 3;
  if (plVar9 == &local_58) {
    if (lVar7 != 0) {
      clReleaseMemObject(lVar7);
    }
  }
  else {
    if (*plVar9 != 0) {
      clReleaseMemObject();
    }
    *plVar9 = lVar7;
  }
  puVar8 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  lVar7 = clCreateBuffer(*puVar8,1,4,0,&local_res18);
  plVar3 = plVar4 + 4;
  if (plVar3 == &local_50) {
    if (lVar7 != 0) {
      clReleaseMemObject(lVar7);
    }
  }
  else {
    if (*plVar3 != 0) {
      clReleaseMemObject();
    }
    *plVar3 = lVar7;
  }
  lVar7 = FUN_1403cd1c0(plVar1,local_res10);
  iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),0,8,plVar4 + 1);
  if (iVar6 == 0) {
    lVar7 = FUN_1403cd1c0(plVar1,local_res10);
    iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),1,8,plVar4 + 2);
    if (iVar6 == 0) {
      lVar7 = FUN_1403cd1c0(plVar1,local_res10);
      iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),2,8,plVar9);
      if (iVar6 == 0) {
        lVar7 = FUN_1403cd1c0(plVar1,local_res10);
        iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),3,8,plVar3);
        if (iVar6 == 0) {
          local_res8[0] = 0;
          iVar6 = clEnqueueWriteBuffer(*plVar4,*plVar3,1,0,4,local_res8,0,0,0);
          if (iVar6 == 0) {
            uVar11 = 1;
            goto LAB_1403d0e13;
          }
          lVar7 = FUN_1400e1f80();
          puVar8 = FUN_140565240(lVar7,&local_res18,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                 ,0xba);
          pQVar10 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
          QTextStream::operator<<(pQVar10,iVar6);
        }
        else {
          lVar7 = FUN_1400e1f80();
          puVar8 = FUN_140565240(lVar7,&local_res18,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                                 ,0xb8);
          pQVar10 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
          QTextStream::operator<<(pQVar10,iVar6);
        }
      }
      else {
        lVar7 = FUN_1400e1f80();
        puVar8 = FUN_140565240(lVar7,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                               ,0xb7);
        pQVar10 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
        QTextStream::operator<<(pQVar10,iVar6);
      }
    }
    else {
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0xb6);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar6);
    }
  }
  else {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                           ,0xb5);
    pQVar10 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
    QTextStream::operator<<(pQVar10,iVar6);
  }
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  uVar11 = 0;
LAB_1403d0e13:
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
      iVar6 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  return uVar11;
}


/* [VA: 0x1403d0e60 | MOBILeditForensic.exe.c:619090] */
void FUN_1403d0e60(longlong *param_1,ulonglong param_2)

{
  ulonglong uVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  
  plVar2 = (longlong *)param_1[1];
  lVar4 = *param_1;
  uVar1 = (longlong)plVar2 - lVar4 >> 4;
  if (param_2 < uVar1) {
    plVar3 = (longlong *)(param_2 * 0x10 + lVar4);
    for (plVar5 = plVar3; plVar5 != plVar2; plVar5 = plVar5 + 2) {
      if ((*plVar5 != 0) && ((char)plVar5[1] != '\0')) {
        clReleaseDevice();
      }
    }
    param_1[1] = (longlong)plVar3;
    return;
  }
  if (uVar1 < param_2) {
    if ((ulonglong)(param_1[2] - lVar4 >> 4) < param_2) {
      FUN_1403cbb70(param_1,param_2);
      return;
    }
    for (lVar4 = param_2 - uVar1; lVar4 != 0; lVar4 = lVar4 + -1) {
      *plVar2 = 0;
      *(undefined1 *)(plVar2 + 1) = 0;
      plVar2 = plVar2 + 2;
    }
    param_1[1] = (longlong)plVar2;
  }
  return;
}


/* [VA: 0x1403d0f40 | MOBILeditForensic.exe.c:619129] */
undefined1 FUN_1403d0f40(void)

{
  return 1;
}


/* [VA: 0x1403d0f50 | MOBILeditForensic.exe.c:619137] */
undefined1 FUN_1403d0f50(void)

{
  return 1;
}


/* [VA: 0x1403d0f60 | MOBILeditForensic.exe.c:619145] */
undefined4 *
FUN_1403d0f60(longlong param_1,undefined4 *param_2,int param_3,QByteArray *param_4,longlong *param_5
             ,longlong *param_6)

{
  int *piVar1;
  longlong *plVar2;
  longlong lVar3;
  int iVar4;
  longlong lVar5;
  char *pcVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  longlong lVar9;
  longlong *plVar10;
  QString *this;
  undefined8 *puVar11;
  int local_res8 [2];
  int local_res18 [2];
  QByteArray *local_res20;
  QByteArray local_c8 [16];
  QByteArray local_b8 [8];
  longlong local_b0 [3];
  int local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  int local_78;
  longlong local_70 [3];
  undefined4 local_58;
  undefined8 *local_50;
  longlong *local_48;
  
  plVar10 = (longlong *)(param_1 + 0x20);
  local_res18[0] = param_3;
  local_res20 = param_4;
  lVar5 = FUN_1403cd1c0(plVar10,local_res18);
  if (*(longlong *)(lVar5 + 0x20) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(lVar5 + 0x20) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  puVar7 = *(undefined8 **)(lVar5 + 0x18);
  plVar2 = *(longlong **)(lVar5 + 0x20);
  local_50 = puVar7;
  local_48 = plVar2;
  pcVar6 = QByteArray::data(param_4);
  iVar4 = clEnqueueWriteBuffer
                    (*puVar7,puVar7[1],1,0,(longlong)*(int *)(*(longlong *)param_4 + 4),pcVar6,0,0,0
                    );
  if (iVar4 == 0) {
    iVar4 = clEnqueueWriteBuffer
                      (*puVar7,puVar7[2],1,0,param_5[1] - *param_5 & 0xfffffffffffffffc,*param_5,0,0
                       ,0);
    if (iVar4 != 0) {
      lVar5 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar5,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0xf3);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"openCL fail (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_3);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      QTextStream::operator<<(pQVar8,iVar4);
      goto LAB_1403d1066;
    }
    iVar4 = clEnqueueWriteBuffer
                      (*puVar7,puVar7[3],1,0,param_6[1] - *param_6 & 0xfffffffffffffffc,*param_6,0,0
                       ,0);
    if (iVar4 != 0) {
      lVar5 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar5,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0xf4);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"openCL fail (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_3);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      QTextStream::operator<<(pQVar8,iVar4);
      goto LAB_1403d1066;
    }
    lVar5 = param_5[1];
    lVar3 = *param_5;
    lVar9 = FUN_1403cd1c0(plVar10,local_res18);
    if ((ulonglong)(lVar5 - lVar3 >> 2) % (ulonglong)(longlong)*(int *)(lVar9 + 0x14) == 0) {
      lVar5 = FUN_1403cd1c0(plVar10,local_res18);
      iVar4 = *(int *)(lVar5 + 0x14);
    }
    else {
      iVar4 = 1;
    }
    local_98 = 1;
    local_b0[0] = (longlong)iVar4;
    local_b0[1] = 1;
    local_b0[2] = 1;
    local_58 = 1;
    local_70[0] = param_5[1] - *param_5 >> 2;
    local_70[1] = 1;
    local_70[2] = 1;
    local_78 = 1;
    local_90 = 0;
    local_88 = 1;
    local_80 = 1;
    lVar5 = FUN_1403cd1c0(plVar10,local_res18);
    plVar10 = local_b0;
    if (local_98 == 0) {
      plVar10 = (longlong *)0x0;
    }
    puVar11 = &local_90;
    if (local_78 == 0) {
      puVar11 = (undefined8 *)0x0;
    }
    iVar4 = clEnqueueNDRangeKernel
                      (*puVar7,*(undefined8 *)(lVar5 + 8),local_58,puVar11,local_70,plVar10,0,0,0);
    if (iVar4 != 0) {
      lVar5 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar5,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0xf6);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"openCL fail (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_3);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      QTextStream::operator<<(pQVar8,iVar4);
      goto LAB_1403d1066;
    }
    iVar4 = clEnqueueReadBuffer(*puVar7,puVar7[4],1,0,4,local_res8,0,0,0);
    if (iVar4 != 0) {
      lVar5 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar5,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                             ,0xf8);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"openCL fail (");
      pQVar8 = QTextStream::operator<<(pQVar8,param_3);
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      QTextStream::operator<<(pQVar8,iVar4);
      goto LAB_1403d1066;
    }
    if (local_res8[0] != 0) {
      QByteArray::mid(local_res20,(int)local_b8,
                      *(int *)(*param_5 + (ulonglong)(local_res8[0] - 1) * 4));
      QString::fromUtf8(local_c8);
      QByteArray::~QByteArray(local_b8);
      *param_2 = 0;
      QString::QString((QString *)(param_2 + 2),(QString *)local_c8);
      this = (QString *)local_c8;
      goto LAB_1403d1470;
    }
    local_res20 = (QByteArray *)QString::fromAscii_helper((char *)&PTR_143021428,0);
    *param_2 = 1;
  }
  else {
    lVar5 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar5,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\GpuPasswordCracker.cpp"
                           ,0xf2);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"openCL fail (");
    pQVar8 = QTextStream::operator<<(pQVar8,param_3);
    pQVar8 = QTextStream::operator<<(pQVar8,"): ");
    QTextStream::operator<<(pQVar8,iVar4);
LAB_1403d1066:
    if (local_res20 != (QByteArray *)0x0) {
      (*(code *)**(undefined8 **)local_res20)();
    }
    local_res20 = (QByteArray *)QString::fromAscii_helper((char *)&PTR_143021428,0);
    *param_2 = 3;
  }
  QString::QString((QString *)(param_2 + 2),(QString *)&local_res20);
  this = (QString *)&local_res20;
LAB_1403d1470:
  QString::~QString(this);
  if (plVar2 != (longlong *)0x0) {
    LOCK();
    plVar10 = plVar2 + 1;
    lVar5 = *plVar10;
    *(int *)plVar10 = (int)*plVar10 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar2)(plVar2);
      LOCK();
      piVar1 = (int *)((longlong)plVar2 + 0xc);
      iVar4 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*plVar2 + 8))(plVar2);
      }
    }
  }
  return param_2;
}


/* [VA: 0x1403d14d0 | MOBILeditForensic.exe.c:619337] */
int * FUN_1403d14d0(longlong *param_1,int *param_2,int param_3,QListData *param_4)

{
  longlong lVar1;
  QString *this;
  QString *pQVar2;
  QByteArray *pQVar3;
  uint uVar4;
  undefined4 *puVar5;
  longlong lVar6;
  ulonglong uVar7;
  int iVar8;
  undefined4 local_res8 [2];
  int local_res18 [2];
  int local_res20 [2];
  longlong local_98;
  undefined4 *local_90;
  undefined4 *puStack_88;
  undefined4 *local_80;
  undefined4 *local_78;
  undefined4 *puStack_70;
  undefined4 *local_68;
  longlong local_60;
  int local_58 [2];
  QString local_50 [16];
  QByteArray local_40 [8];
  
  local_res18[0] = param_3;
  lVar1 = FUN_1403cd1c0(param_1 + 4,local_res18);
  iVar8 = *(int *)(lVar1 + 0x10);
  local_res20[0] = iVar8;
  QByteArray::QByteArray((QByteArray *)&local_98);
  local_90 = (undefined4 *)0x0;
  puStack_88 = (undefined4 *)0x0;
  local_80 = (undefined4 *)0x0;
  local_78 = (undefined4 *)0x0;
  puStack_70 = (undefined4 *)0x0;
  local_68 = (undefined4 *)0x0;
  this = (QString *)QListData::begin(param_4);
  pQVar2 = (QString *)QListData::end(param_4);
  iVar8 = iVar8 * 0xc;
  do {
    if (this == pQVar2) {
      lVar6 = (longlong)puStack_88 - (longlong)local_90;
      lVar1 = FUN_1403cd1c0(param_1 + 4,local_res18);
      if (((ulonglong)(lVar6 >> 2) % (ulonglong)(longlong)*(int *)(lVar1 + 0x14) != 0) &&
         (*(int *)(local_98 + 4) + 4 < iVar8)) {
        lVar6 = (longlong)puStack_88 - (longlong)local_90;
        lVar1 = FUN_1403cd1c0(param_1 + 4,local_res18);
        iVar8 = *(int *)(lVar1 + 0x14);
        lVar1 = FUN_1403cd1c0(param_1 + 4,local_res18);
        uVar7 = (longlong)*(int *)(lVar1 + 0x14) -
                (ulonglong)(lVar6 >> 2) % (ulonglong)(longlong)iVar8;
        if (((longlong)puStack_88 - (longlong)local_90 >> 2) + uVar7 <=
            (ulonglong)(longlong)local_res20[0]) {
          iVar8 = 0;
          if (uVar7 != 0) {
            local_res20[0] = 4;
            do {
              local_res8[0] = *(undefined4 *)(local_98 + 4);
              if (puStack_88 == local_80) {
                FUN_1403cb540((longlong *)&local_90,puStack_88,local_res8);
              }
              else {
                *puStack_88 = local_res8[0];
                puStack_88 = puStack_88 + 1;
              }
              if (puStack_70 == local_68) {
                FUN_1403cb540((longlong *)&local_78,puStack_70,local_res20);
              }
              else {
                *puStack_70 = 4;
                puStack_70 = puStack_70 + 1;
              }
              iVar8 = iVar8 + 1;
            } while ((ulonglong)(longlong)iVar8 < uVar7);
          }
          pQVar3 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_res8,4,'\0');
          QByteArray::append((QByteArray *)&local_98,pQVar3);
          QByteArray::~QByteArray((QByteArray *)local_res8);
        }
      }
      (**(code **)(*param_1 + 0x50))(param_1,param_2,param_3,&local_98,&local_90,&local_78);
      if (local_78 != (undefined4 *)0x0) {
        puVar5 = local_78;
        if ((0xfff < (ulonglong)(((longlong)local_68 - (longlong)local_78 >> 2) * 4)) &&
           (puVar5 = *(undefined4 **)(local_78 + -2),
           0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)puVar5)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(puVar5);
        local_78 = (undefined4 *)0x0;
        puStack_70 = (undefined4 *)0x0;
        local_68 = (undefined4 *)0x0;
      }
      if (local_90 != (undefined4 *)0x0) {
        puVar5 = local_90;
        if ((0xfff < (ulonglong)(((longlong)local_80 - (longlong)local_90 >> 2) * 4)) &&
           (puVar5 = *(undefined4 **)(local_90 + -2),
           0x1f < (ulonglong)((longlong)local_90 + (-8 - (longlong)*(undefined4 **)(local_90 + -2)))
           )) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
LAB_1403d1983:
        thunk_FUN_140e3676c(puVar5);
        local_90 = (undefined4 *)0x0;
        puStack_88 = (undefined4 *)0x0;
        local_80 = (undefined4 *)0x0;
      }
LAB_1403d1998:
      QByteArray::~QByteArray((QByteArray *)&local_98);
      return param_2;
    }
    QString::toUtf8(this);
    if (iVar8 < *(int *)(local_60 + 4) + 4 + *(int *)(local_98 + 4)) {
      (**(code **)(*param_1 + 0x50))(param_1,local_58,param_3,&local_98,&local_90,&local_78);
      if (local_58[0] != 1) {
        *param_2 = local_58[0];
        QString::QString((QString *)(param_2 + 2),local_50);
        QString::~QString(local_50);
        QByteArray::~QByteArray((QByteArray *)&local_60);
        if (local_78 != (undefined4 *)0x0) {
          puVar5 = local_78;
          if ((0xfff < (ulonglong)(((longlong)local_68 - (longlong)local_78 >> 2) * 4)) &&
             (puVar5 = *(undefined4 **)(local_78 + -2),
             0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)puVar5)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(puVar5);
          local_78 = (undefined4 *)0x0;
          puStack_70 = (undefined4 *)0x0;
          local_68 = (undefined4 *)0x0;
        }
        if (local_90 == (undefined4 *)0x0) goto LAB_1403d1998;
        puVar5 = local_90;
        if ((0xfff < (ulonglong)(((longlong)local_80 - (longlong)local_90 >> 2) * 4)) &&
           (puVar5 = *(undefined4 **)(local_90 + -2),
           0x1f < (ulonglong)((longlong)local_90 + (-8 - (longlong)puVar5)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        goto LAB_1403d1983;
      }
      QByteArray::clear((QByteArray *)&local_98);
      if (local_90 != puStack_88) {
        puStack_88 = local_90;
      }
      if (local_78 != puStack_70) {
        puStack_70 = local_78;
      }
      QString::~QString(local_50);
    }
    local_res8[0] = *(undefined4 *)(local_98 + 4);
    if (puStack_88 == local_80) {
      FUN_1403cb540((longlong *)&local_90,puStack_88,local_res8);
    }
    else {
      *puStack_88 = local_res8[0];
      puStack_88 = puStack_88 + 1;
    }
    local_res8[0] = *(undefined4 *)(local_60 + 4);
    if (puStack_70 == local_68) {
      FUN_1403cb540((longlong *)&local_78,puStack_70,local_res8);
    }
    else {
      *puStack_70 = local_res8[0];
      puStack_70 = puStack_70 + 1;
    }
    QByteArray::append((QByteArray *)&local_98,(QByteArray *)&local_60);
    uVar4 = *(uint *)(local_98 + 4) & 0x80000003;
    if ((int)uVar4 < 0) {
      uVar4 = (uVar4 - 1 | 0xfffffffc) + 1;
    }
    if (uVar4 != 0) {
      pQVar3 = (QByteArray *)QByteArray::QByteArray(local_40,4 - uVar4,'\0');
      QByteArray::append((QByteArray *)&local_98,pQVar3);
      QByteArray::~QByteArray(local_40);
    }
    QByteArray::~QByteArray((QByteArray *)&local_60);
    this = this + 8;
  } while( true );
}


/* [VA: 0x1403d19c0 | MOBILeditForensic.exe.c:619525] */
undefined8 *
FUN_1403d19c0(undefined8 *param_1,int param_2,undefined8 *param_3,undefined8 *param_4,
             undefined8 *param_5,byte param_6)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  FUN_1403d2fd0(param_1,(ulonglong)param_6 * 0x10 + param_3[1],'\0');
  puVar2 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar2 = (undefined8 *)*param_1;
  }
  uVar1 = FUN_1405db000(param_2,(void *)*param_3,param_3[1],*param_4,param_4[1],puVar2,
                        (undefined8 *)param_1[2],*param_5,param_6);
  FUN_1403d2fd0(param_1,uVar1,'\0');
  return param_1;
}


/* [VA: 0x1403d1a90 | MOBILeditForensic.exe.c:619551] */
undefined8 * FUN_1403d1a90(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *(undefined1 *)(param_1 + 1) = 0;
  *param_1 = qunlocking::CGpuPasswordCracker::vftable;
  *(undefined8 *)((longlong)param_1 + 0xc) = 0;
  *(undefined4 *)((longlong)param_1 + 0x14) = 0;
  *(undefined1 *)(param_1 + 3) = 1;
  param_1[4] = shared_null_exref;
  *param_1 = qunlocking::CAndroidBackupCracker::vftable;
  param_1[5] = 0;
  param_1[6] = 0;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  param_1[5] = *param_2;
  param_1[6] = param_2[1];
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0xf;
  *(undefined1 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  plVar4 = (longlong *)param_2[1];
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
    return param_1;
  }
  return param_1;
}


/* [VA: 0x1403d1bb0 | MOBILeditForensic.exe.c:619617] */
void FUN_1403d1bb0(longlong param_1)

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


/* [VA: 0x1403d1c00 | MOBILeditForensic.exe.c:619650] */
void FUN_1403d1c00(undefined8 *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)*param_1;
  if (plVar1 != (longlong *)0x0) {
    FUN_1403d1df0(plVar1);
    thunk_FUN_140e3676c(plVar1);
    return;
  }
  return;
}


/* [VA: 0x1403d1c30 | MOBILeditForensic.exe.c:619666] */
void FUN_1403d1c30(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  void *pvVar4;
  longlong *plVar5;
  longlong lVar6;
  void *pvVar7;
  
  if (0xf < (ulonglong)param_1[0x13]) {
    pvVar4 = (void *)param_1[0x10];
    pvVar7 = pvVar4;
    if ((0xfff < param_1[0x13] + 1) &&
       (pvVar7 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar7)))) goto LAB_1403d1de4;
    thunk_FUN_140e3676c(pvVar7);
  }
  param_1[0x12] = 0;
  param_1[0x13] = 0xf;
  *(undefined1 *)(param_1 + 0x10) = 0;
  pvVar4 = (void *)param_1[0xd];
  if (pvVar4 != (void *)0x0) {
    pvVar7 = pvVar4;
    if ((0xfff < (ulonglong)(param_1[0xf] - (longlong)pvVar4)) &&
       (pvVar7 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar7)))) goto LAB_1403d1de4;
    thunk_FUN_140e3676c(pvVar7);
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
  }
  pvVar4 = (void *)param_1[10];
  if (pvVar4 != (void *)0x0) {
    pvVar7 = pvVar4;
    if ((0xfff < (ulonglong)(param_1[0xc] - (longlong)pvVar4)) &&
       (pvVar7 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar7)))) goto LAB_1403d1de4;
    thunk_FUN_140e3676c(pvVar7);
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
  }
  pvVar4 = (void *)param_1[7];
  if (pvVar4 != (void *)0x0) {
    pvVar7 = pvVar4;
    if ((0xfff < (ulonglong)(param_1[9] - (longlong)pvVar4)) &&
       (pvVar7 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar7)))) {
LAB_1403d1de4:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
  }
  plVar5 = (longlong *)param_1[6];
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
  piVar2 = (int *)param_1[4];
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_1403d1dca;
    LOCK();
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403d1dca;
  }
  FUN_1403d20c0((QMapDataBase *)param_1[4]);
LAB_1403d1dca:
  *param_1 = qunlocking::CPasswordCracker::vftable;
  return;
}


/* [VA: 0x1403d1df0 | MOBILeditForensic.exe.c:619761] */
void FUN_1403d1df0(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)param_1[9];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0xb] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403d1f18;
    thunk_FUN_140e3676c(pvVar2);
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
  }
  pvVar1 = (void *)param_1[6];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[8] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403d1f18;
    thunk_FUN_140e3676c(pvVar2);
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
  }
  pvVar1 = (void *)param_1[3];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[5] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1403d1f18;
    thunk_FUN_140e3676c(pvVar2);
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
  }
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[2] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_1403d1f18:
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


/* [VA: 0x1403d1f20 | MOBILeditForensic.exe.c:619820] */
undefined8 * FUN_1403d1f20(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140408740 | MOBILeditForensic.exe.c:660268] */
undefined8 * FUN_140408740(undefined8 *param_1,QString *param_2)

{
  *param_1 = qunlocking::CPasswordGenerator::vftable;
  QJsonObject::QJsonObject((QJsonObject *)(param_1 + 1));
  *param_1 = qunlocking::CDictionaryGenerator::vftable;
  QString::QString((QString *)(param_1 + 3),param_2);
  param_1[4] = shared_null_exref;
  *(undefined4 *)(param_1 + 5) = 0xffffffff;
  return param_1;
}


/* [VA: 0x1404087c0 | MOBILeditForensic.exe.c:660282] */
undefined8 * FUN_1404087c0(undefined8 *param_1,uint param_2)

{
  FUN_14010aaa0(param_1 + 4);
  QString::~QString((QString *)(param_1 + 3));
  *param_1 = qunlocking::CPasswordGenerator::vftable;
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 1));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140408820 | MOBILeditForensic.exe.c:660297] */
undefined8 * FUN_140408820(undefined8 *param_1,uint param_2)

{
  *param_1 = qunlocking::CPasswordGenerator::vftable;
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 1));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140408870 | MOBILeditForensic.exe.c:660310] */
longlong FUN_140408870(longlong param_1)

{
  int iVar1;
  
  iVar1 = QListData::size((QListData *)(param_1 + 0x20));
  return (longlong)iVar1;
}


/* [VA: 0x140408890 | MOBILeditForensic.exe.c:660321] */
QString * FUN_140408890(longlong param_1,QString *param_2)

{
  int iVar1;
  QString *pQVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  QTypedArrayData<> *pQVar5;
  int iVar6;
  undefined8 *local_res8;
  
  puVar4 = (undefined8 *)0x0;
  iVar6 = *(int *)(param_1 + 0x28) + 1;
  *(int *)(param_1 + 0x28) = iVar6;
  iVar1 = QListData::size((QListData *)(param_1 + 0x20));
  if (iVar6 < iVar1) {
    iVar1 = *(int *)(param_1 + 0x28);
    if (1 < **(uint **)(param_1 + 0x20)) {
      FUN_1401108f0((QListData *)(param_1 + 0x20),*(int *)(*(longlong *)(param_1 + 0x20) + 4));
    }
    pQVar2 = (QString *)QListData::at((QListData *)(param_1 + 0x20),iVar1);
    QString::QString(param_2,pQVar2);
  }
  else {
    if (DAT_143676a10 == (undefined8 *)0x0) {
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        puVar3 = (undefined8 *)FUN_140e361a4(0x58);
        if (puVar3 != (undefined8 *)0x0) {
          puVar4 = FUN_1405643d0(puVar3);
        }
        DAT_143676a90 = 1;
        DAT_143676a10 = puVar4;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    }
    puVar4 = FUN_140565240((longlong)DAT_143676a10,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\DictionaryGenerator.cpp"
                           ,0x31);
    QTextStream::operator<<((QTextStream *)*puVar4,"Dictionary out of range");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)();
    }
    pQVar5 = QString::fromAscii_helper((char *)&PTR_143021428,0);
    *(QTypedArrayData<> **)param_2 = pQVar5;
  }
  return param_2;
}


/* [VA: 0x1404089e0 | MOBILeditForensic.exe.c:660372] */
bool FUN_1404089e0(longlong param_1)

{
  bool bVar1;
  bool bVar2;
  QFileInfo *this;
  undefined8 *puVar3;
  QString *pQVar4;
  undefined8 *puVar5;
  undefined8 *local_res8;
  longlong local_res10;
  QString local_res18 [8];
  QTypedArrayData<> *local_res20;
  QString local_68 [8];
  undefined *local_60;
  undefined1 local_58;
  QTextStream local_50 [16];
  QFile local_40 [24];
  
  puVar5 = (undefined8 *)0x0;
  local_res8 = (undefined8 *)((ulonglong)local_res8 & 0xffffffff00000000);
  QString::QString(local_res18);
  this = (QFileInfo *)QFileInfo::QFileInfo((QFileInfo *)&local_res8,(QString *)(param_1 + 0x18));
  bVar1 = QFileInfo::isRelative(this);
  QFileInfo::~QFileInfo((QFileInfo *)&local_res8);
  if (bVar1) {
    if (DAT_143664e90 == (undefined8 *)0x0) {
      local_60 = &DAT_143664ef8;
      local_58 = 1;
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664ef8);
      if (DAT_143664e90 == (undefined8 *)0x0) {
        local_res8 = (undefined8 *)FUN_140e361a4(0x78);
        puVar3 = puVar5;
        if (local_res8 != (undefined8 *)0x0) {
          puVar3 = FUN_1405a76c0(local_res8);
        }
        DAT_143664f20 = 1;
        DAT_143664e90 = puVar3;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664ef8);
    }
    QString::QString(local_68,(QString *)(DAT_143664e90 + 0xb));
    QString::QString((QString *)&local_res20,local_68);
    local_res8._0_4_ = 2;
    pQVar4 = (QString *)QString::fromUtf8((char *)&local_60,0x41ce8170);
    QString::append((QString *)&local_res20,pQVar4);
    QString::~QString((QString *)&local_60);
    QString::QString((QString *)&local_res10,(QString *)&local_res20);
    local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,6);
    QString::append((QString *)&local_res10,(QString *)(param_1 + 0x18));
    QString::operator=(local_res18,(QString *)&local_res10);
    QString::~QString((QString *)&local_res10);
    QString::~QString((QString *)&local_res20);
    QString::~QString(local_68);
  }
  else {
    QString::operator=(local_res18,(QString *)(param_1 + 0x18));
  }
  QFile::QFile(local_40,local_res18);
  bVar1 = QFile::open(local_40,1);
  if (bVar1) {
    bVar1 = false;
    QTextStream::QTextStream(local_50,(QIODevice *)local_40);
    bVar2 = QTextStream::atEnd(local_50);
    while (!bVar2) {
      QTextStream::readLine(local_50,(__int64)&local_res10);
      if (*(int *)(local_res10 + 4) == 0) {
LAB_140408bf9:
        bVar2 = true;
      }
      else {
        if (!bVar1) {
          local_res20 = QString::fromAscii_helper("//",2);
          puVar5 = (undefined8 *)0x1;
          local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,1);
          bVar2 = QString::startsWith((QString *)&local_res10,(QString *)&local_res20,1);
          if (bVar2) goto LAB_140408bf9;
        }
        bVar2 = false;
      }
      if (puVar5 != (undefined8 *)0x0) {
        puVar5 = (undefined8 *)0x0;
        QString::~QString((QString *)&local_res20);
      }
      if (!bVar2) {
        bVar1 = true;
        FUN_14010cec0((QListData *)(param_1 + 0x20),(QString *)&local_res10);
      }
      QString::~QString((QString *)&local_res10);
      bVar2 = QTextStream::atEnd(local_50);
    }
    QFileDevice::close((QFileDevice *)local_40);
    bVar1 = QListData::isEmpty((QListData *)(param_1 + 0x20));
    bVar1 = !bVar1;
    QTextStream::~QTextStream(local_50);
  }
  else {
    bVar1 = false;
  }
  QFile::~QFile(local_40);
  QString::~QString(local_res18);
  return bVar1;
}


/* [VA: 0x140408c90 | MOBILeditForensic.exe.c:660478] */
undefined1 FUN_140408c90(void)

{
  return 1;
}


/* [VA: 0x140408ca0 | MOBILeditForensic.exe.c:660486] */
undefined8 * FUN_140408ca0(undefined8 *param_1,undefined4 param_2,undefined4 param_3)

{
  QArrayData *pQVar1;
  
  *param_1 = qunlocking::CPasswordGenerator::vftable;
  QJsonObject::QJsonObject((QJsonObject *)(param_1 + 1));
  *(undefined4 *)(param_1 + 3) = 3;
  *param_1 = qunlocking::CGestureGenerator::vftable;
  *(undefined4 *)((longlong)param_1 + 0x1c) = param_2;
  *(undefined4 *)(param_1 + 4) = param_3;
  pQVar1 = QArrayData::sharedNull();
  param_1[6] = pQVar1;
  param_1[7] = 0;
  *(int *)(param_1 + 7) = *(int *)((longlong)param_1 + 0x1c) + -1;
  return param_1;
}


/* [VA: 0x140408d10 | MOBILeditForensic.exe.c:660506] */
QString * FUN_140408d10(QString *param_1,QString *param_2,undefined2 param_3)

{
  QString::QString(param_1,param_2);
  QString::operator+=(param_1,param_3);
  return param_1;
}


/* [VA: 0x140408d60 | MOBILeditForensic.exe.c:660516] */
undefined8 * FUN_140408d60(undefined8 *param_1,uint param_2)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)param_1[6];
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_140408d9a;
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140408d9a;
  }
  FUN_140408f00(param_1 + 6,(QArrayData *)param_1[6]);
LAB_140408d9a:
  *param_1 = qunlocking::CPasswordGenerator::vftable;
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 1));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140408dd0 | MOBILeditForensic.exe.c:660543] */
void FUN_140408dd0(longlong *param_1,undefined8 *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  puVar1 = (uint *)*param_1;
  uVar3 = puVar1[2] & 0x7fffffff;
  uVar5 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar3 < uVar5)) {
    if (uVar3 < uVar5) {
      uVar4 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1404095d0(param_1,uVar4,-(uint)(uVar3 < uVar5) & 8);
  }
  lVar2 = *param_1;
  *(undefined8 *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2) =
       *param_2;
  *param_2 = shared_null_exref;
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140408e60 | MOBILeditForensic.exe.c:660574] */
longlong FUN_140408e60(longlong param_1)

{
  return *(longlong *)(param_1 + 0x10) + param_1;
}


/* [VA: 0x140408e80 | MOBILeditForensic.exe.c:660582] */
void FUN_140408e80(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x000140408e88. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,8,8);
  return;
}


/* [VA: 0x140408ea0 | MOBILeditForensic.exe.c:660593] */
void FUN_140408ea0(undefined8 param_1,undefined8 *param_2,undefined8 *param_3)

{
  for (; param_2 != param_3; param_2 = param_2 + 1) {
    FUN_14010aaa0(param_2);
  }
  return;
}


/* [VA: 0x140408f00 | MOBILeditForensic.exe.c:660604] */
void FUN_140408f00(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  
  lVar2 = *(longlong *)(param_2 + 0x10);
  iVar1 = *(int *)(param_2 + 4);
  for (pQVar3 = param_2 + lVar2; pQVar3 != param_2 + lVar2 + (longlong)iVar1 * 8;
      pQVar3 = pQVar3 + 8) {
    FUN_14010aaa0((undefined8 *)pQVar3);
  }
                    // WARNING: Could not recover jumptable at 0x000140408f5b. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,8,8);
  return;
}


/* [VA: 0x140408f70 | MOBILeditForensic.exe.c:660625] */
void FUN_140408f70(longlong param_1,int param_2,int param_3,QString *param_4)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  QArrayData *pQVar4;
  uint uVar5;
  int iVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  undefined2 local_res8 [4];
  int local_res10;
  int local_res18;
  QString local_res20 [8];
  
  if (*(int *)(*(longlong *)param_4 + 4) != *(int *)(param_1 + 0x20)) {
    puVar7 = (undefined8 *)
             (*(longlong *)(DAT_143665f78 + 0x10) + (longlong)*(int *)(DAT_143665f78 + 4) * 8 +
             DAT_143665f78);
    local_res10 = param_2;
    local_res18 = param_3;
    for (puVar8 = (undefined8 *)(*(longlong *)(DAT_143665f78 + 0x10) + DAT_143665f78);
        puVar8 != puVar7; puVar8 = puVar8 + 1) {
      uVar1 = *puVar8;
      iVar6 = param_3;
      iVar2 = param_2;
      do {
        iVar2 = (int)((ulonglong)uVar1 >> 0x20) + iVar2;
        if ((((iVar2 < 0) ||
             (iVar6 = (int)uVar1 + iVar6, param_2 = local_res10, param_3 = local_res18, iVar6 < 0))
            || (iVar3 = *(int *)(param_1 + 0x18), iVar3 <= iVar2)) || (iVar3 <= iVar6))
        goto LAB_1404090ff;
        QChar::QChar((QChar *)local_res8,iVar3 * iVar2 + 0x31 + iVar6);
        iVar3 = QString::indexOf(param_4,local_res8[0],0,1);
        param_2 = local_res10;
        param_3 = local_res18;
      } while (iVar3 != -1);
      FUN_140408d10(local_res20,param_4,local_res8[0]);
      iVar3 = *(int *)(*(longlong *)param_4 + 4);
      if (1 < **(uint **)(param_1 + 0x30)) {
        uVar5 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
        if (uVar5 == 0) {
          pQVar4 = QArrayData::allocate(8,8,0,2);
          *(QArrayData **)(param_1 + 0x30) = pQVar4;
        }
        else {
          FUN_1404095d0((longlong *)(param_1 + 0x30),uVar5,0);
        }
      }
      FUN_14010cec0((QListData *)
                    (*(longlong *)(*(longlong *)(param_1 + 0x30) + 0x10) + (longlong)iVar3 * 8 +
                    *(longlong *)(param_1 + 0x30)),local_res20);
      FUN_140408f70(param_1,iVar2,iVar6,local_res20);
      QString::~QString(local_res20);
      param_2 = local_res10;
      param_3 = local_res18;
LAB_1404090ff:
    }
  }
  return;
}


/* [VA: 0x140409120 | MOBILeditForensic.exe.c:660690] */
undefined8 FUN_140409120(longlong param_1)

{
  return *(undefined8 *)(param_1 + 0x28);
}


/* [VA: 0x140409130 | MOBILeditForensic.exe.c:660698] */
QString * FUN_140409130(longlong param_1,QString *param_2)

{
  int iVar1;
  int iVar2;
  QArrayData *pQVar3;
  QString *pQVar4;
  uint uVar5;
  QListData *this;
  
  iVar2 = *(int *)(param_1 + 0x38);
  if (1 < **(uint **)(param_1 + 0x30)) {
    uVar5 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
    if (uVar5 == 0) {
      pQVar3 = QArrayData::allocate(8,8,0,2);
      *(QArrayData **)(param_1 + 0x30) = pQVar3;
    }
    else {
      FUN_1404095d0((longlong *)(param_1 + 0x30),uVar5,0);
    }
  }
  iVar2 = QListData::size((QListData *)
                          (*(longlong *)(*(longlong *)(param_1 + 0x30) + 0x10) +
                           *(longlong *)(param_1 + 0x30) + (longlong)iVar2 * 8));
  if (iVar2 == *(int *)(param_1 + 0x3c)) {
    *(int *)(param_1 + 0x38) = *(int *)(param_1 + 0x38) + 1;
    *(undefined4 *)(param_1 + 0x3c) = 0;
  }
  iVar2 = *(int *)(param_1 + 0x38);
  if (1 < **(uint **)(param_1 + 0x30)) {
    uVar5 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
    if (uVar5 == 0) {
      pQVar3 = QArrayData::allocate(8,8,0,2);
      *(QArrayData **)(param_1 + 0x30) = pQVar3;
    }
    else {
      FUN_1404095d0((longlong *)(param_1 + 0x30),uVar5,0);
    }
  }
  iVar1 = *(int *)(param_1 + 0x3c);
  this = (QListData *)
         (*(longlong *)(*(longlong *)(param_1 + 0x30) + 0x10) + (longlong)iVar2 * 8 +
         *(longlong *)(param_1 + 0x30));
  *(int *)(param_1 + 0x3c) = iVar1 + 1;
  if (1 < **(uint **)this) {
    FUN_1401108f0(this,*(int *)(*(longlong *)this + 4));
  }
  pQVar4 = (QString *)QListData::at(this,iVar1);
  QString::QString(param_2,pQVar4);
  return param_2;
}


/* [VA: 0x140409270 | MOBILeditForensic.exe.c:660752] */
undefined8 FUN_140409270(longlong param_1)

{
  int *piVar1;
  uint *puVar2;
  longlong lVar3;
  longlong lVar4;
  code *pcVar5;
  QArrayData *pQVar6;
  ulonglong uVar7;
  undefined4 extraout_var;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined8 *puVar11;
  int iVar12;
  QString *this;
  int iVar13;
  code *local_res8;
  QString local_res10 [8];
  QString local_res18 [8];
  
  if ((*(uint **)(param_1 + 0x30))[1] != 0) {
    if (1 < **(uint **)(param_1 + 0x30)) {
      uVar8 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
      if (uVar8 == 0) {
        pQVar6 = QArrayData::allocate(8,8,0,2);
        *(QArrayData **)(param_1 + 0x30) = pQVar6;
      }
      else {
        FUN_1404095d0((longlong *)(param_1 + 0x30),uVar8,0);
      }
    }
    puVar2 = *(uint **)(param_1 + 0x30);
    uVar8 = puVar2[1];
    lVar3 = *(longlong *)(puVar2 + 4);
    if (1 < *puVar2) {
      uVar9 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
      if (uVar9 == 0) {
        pQVar6 = QArrayData::allocate(8,8,0,2);
        *(QArrayData **)(param_1 + 0x30) = pQVar6;
      }
      else {
        FUN_1404095d0((longlong *)(param_1 + 0x30),uVar9,0);
      }
    }
    for (puVar11 = (undefined8 *)
                   (*(longlong *)(*(longlong *)(param_1 + 0x30) + 0x10) +
                   *(longlong *)(param_1 + 0x30));
        puVar11 != (undefined8 *)(lVar3 + (longlong)(int)uVar8 * 8 + (longlong)puVar2);
        puVar11 = puVar11 + 1) {
      FUN_14010aaa0(puVar11);
    }
    *(undefined4 *)(*(longlong *)(param_1 + 0x30) + 4) = 0;
  }
  iVar13 = 0;
  if (0 < *(int *)(param_1 + 0x20)) {
    do {
      pcVar5 = shared_null_exref;
      local_res8 = shared_null_exref;
      puVar2 = *(uint **)(param_1 + 0x30);
      uVar8 = puVar2[2] & 0x7fffffff;
      uVar9 = puVar2[1] + 1;
      if ((1 < *puVar2) || (uVar8 < uVar9)) {
        if (uVar8 < uVar9) {
          uVar10 = *(int *)(*(longlong *)(param_1 + 0x30) + 4) + 1;
        }
        else {
          uVar10 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
        }
        FUN_1404095d0((longlong *)(param_1 + 0x30),uVar10,-(uint)(uVar8 < uVar9) & 8);
      }
      lVar3 = *(longlong *)(param_1 + 0x30);
      *(code **)(*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3) = pcVar5;
      pcVar5 = shared_null_exref;
      piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 4);
      *piVar1 = *piVar1 + 1;
      if (*(int *)pcVar5 == 0) {
LAB_1404093f0:
        iVar12 = *(int *)(pcVar5 + 8);
        this = (QString *)(pcVar5 + ((longlong)*(int *)(pcVar5 + 0xc) + 2) * 8);
        while (this != (QString *)(pcVar5 + ((longlong)iVar12 + 2) * 8)) {
          this = this + -8;
          QString::~QString(this);
        }
        QListData::dispose((Data *)pcVar5);
      }
      else if (*(int *)pcVar5 != -1) {
        LOCK();
        iVar12 = *(int *)pcVar5;
        *(int *)pcVar5 = *(int *)pcVar5 + -1;
        UNLOCK();
        if (iVar12 == 1) goto LAB_1404093f0;
      }
      iVar13 = iVar13 + 1;
    } while (iVar13 < *(int *)(param_1 + 0x20));
  }
  iVar13 = 0;
  uVar7 = (ulonglong)*(uint *)(param_1 + 0x18);
  if (0 < (int)*(uint *)(param_1 + 0x18)) {
    do {
      iVar12 = 0;
      if (0 < (int)uVar7) {
        do {
          QChar::QChar((QChar *)&local_res8,(int)uVar7 * iVar13 + 0x31 + iVar12);
          if (1 < **(uint **)(param_1 + 0x30)) {
            uVar8 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
            if (uVar8 == 0) {
              pQVar6 = QArrayData::allocate(8,8,0,2);
              *(QArrayData **)(param_1 + 0x30) = pQVar6;
            }
            else {
              FUN_1404095d0((longlong *)(param_1 + 0x30),uVar8,0);
            }
          }
          lVar3 = *(longlong *)(param_1 + 0x30);
          lVar4 = *(longlong *)(lVar3 + 0x10);
          QString::QString(local_res10,(ulonglong)local_res8 & 0xffff);
          FUN_14010cec0((QListData *)(lVar4 + lVar3),local_res10);
          QString::~QString(local_res10);
          QString::QString(local_res18,(ulonglong)local_res8 & 0xffff);
          FUN_140408f70(param_1,iVar13,iVar12,local_res18);
          QString::~QString(local_res18);
          iVar12 = iVar12 + 1;
          uVar7 = (ulonglong)*(uint *)(param_1 + 0x18);
        } while (iVar12 < (int)*(uint *)(param_1 + 0x18));
      }
      iVar13 = iVar13 + 1;
    } while (iVar13 < (int)uVar7);
  }
  *(undefined8 *)(param_1 + 0x28) = 0;
  iVar13 = *(int *)(param_1 + 0x1c) + -1;
  if (iVar13 < *(int *)(param_1 + 0x20)) {
    do {
      if (1 < **(uint **)(param_1 + 0x30)) {
        uVar8 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
        if (uVar8 == 0) {
          pQVar6 = QArrayData::allocate(8,8,0,2);
          *(QArrayData **)(param_1 + 0x30) = pQVar6;
        }
        else {
          FUN_1404095d0((longlong *)(param_1 + 0x30),uVar8,0);
        }
      }
      iVar12 = QListData::size((QListData *)
                               (*(longlong *)(*(longlong *)(param_1 + 0x30) + 0x10) +
                                *(longlong *)(param_1 + 0x30) + (longlong)iVar13 * 8));
      uVar7 = CONCAT44(extraout_var,iVar12);
      *(longlong *)(param_1 + 0x28) = *(longlong *)(param_1 + 0x28) + (longlong)iVar12;
      iVar13 = iVar13 + 1;
    } while (iVar13 < *(int *)(param_1 + 0x20));
  }
  return CONCAT71((int7)(uVar7 >> 8),1);
}


/* [VA: 0x1404095d0 | MOBILeditForensic.exe.c:660909] */
void FUN_1404095d0(longlong *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  int *piVar4;
  QArrayData *pQVar5;
  QListData *_Src;
  QListData *pQVar6;
  QArrayData *pQVar7;
  
  uVar2 = *(uint *)*param_1;
  pQVar5 = QArrayData::allocate(8,8,(longlong)param_2,param_3);
  if (pQVar5 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar5 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar3 = *param_1;
  _Src = (QListData *)(*(longlong *)(lVar3 + 0x10) + lVar3);
  pQVar6 = (QListData *)(*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3);
  pQVar7 = pQVar5 + *(longlong *)(pQVar5 + 0x10);
  if (1 < uVar2) {
    for (; _Src != pQVar6; _Src = _Src + 8) {
      FUN_140109840((QListData *)pQVar7,_Src);
      pQVar7 = (QArrayData *)(pQVar7 + 8);
    }
  }
  else {
    memcpy(pQVar5 + *(longlong *)(pQVar5 + 0x10),_Src,
           (longlong)pQVar6 - (longlong)_Src & 0xfffffffffffffff8);
  }
  *(uint *)(pQVar5 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar5 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar4 = (int *)*param_1;
  if (*piVar4 != 0) {
    if (*piVar4 == -1) goto LAB_1404096e6;
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1404096e6;
  }
  if ((param_2 == 0) || (1 < uVar2)) {
    FUN_140408f00(param_1,(QArrayData *)*param_1);
  }
  else {
    QArrayData::deallocate((QArrayData *)*param_1,8,8);
  }
LAB_1404096e6:
  *param_1 = (longlong)pQVar5;
  return;
}


/* [VA: 0x140409700 | MOBILeditForensic.exe.c:660965] */
undefined8 * FUN_140409700(undefined8 *param_1,int param_2,QString *param_3)

{
  short sVar1;
  undefined4 *puVar2;
  int *piVar3;
  char cVar4;
  undefined2 *puVar5;
  QString *pQVar6;
  short *psVar7;
  QCharRef *pQVar8;
  int iVar9;
  QChar local_res10 [8];
  QString *local_res18;
  QString local_res20 [8];
  int local_58 [2];
  undefined1 local_50 [16];
  undefined1 local_40 [24];
  
  *param_1 = qunlocking::CPasswordGenerator::vftable;
  local_res18 = param_3;
  QJsonObject::QJsonObject((QJsonObject *)(param_1 + 1));
  *param_1 = qunlocking::CPinGenerator::vftable;
  *(int *)(param_1 + 3) = param_2;
  iVar9 = 0;
  *(undefined4 *)((longlong)param_1 + 0x1c) = 0;
  param_1[4] = 0;
  *(undefined4 *)(param_1 + 5) = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  if (param_2 != *(int *)(*(longlong *)param_3 + 4)) {
    puVar5 = (undefined2 *)QChar::QChar(local_res10,0x3f);
    pQVar6 = (QString *)QString::QString(local_res20,param_2,*puVar5);
    QString::operator=(param_3,pQVar6);
    QString::~QString(local_res20);
  }
  *(undefined4 *)((longlong)param_1 + 0x1c) = 0;
  param_1[4] = 1;
  if (0 < *(int *)(param_1 + 3)) {
    do {
      psVar7 = (short *)QChar::QChar(local_res10,0x3f);
      sVar1 = *psVar7;
      pQVar8 = (QCharRef *)QString::operator[](param_3,(int)local_50);
      psVar7 = (short *)QCharRef::operator_class_QChar(pQVar8);
      if (*psVar7 == sVar1) {
        local_58[0] = -1;
        puVar2 = (undefined4 *)param_1[7];
        if (puVar2 == (undefined4 *)param_1[8]) {
          FUN_1403170b0(param_1 + 6,puVar2,local_58);
        }
        else {
          *puVar2 = 0xffffffff;
          param_1[7] = param_1[7] + 4;
        }
        param_1[4] = param_1[4] * 10;
        *(int *)((longlong)param_1 + 0x1c) = *(int *)((longlong)param_1 + 0x1c) + 1;
      }
      else {
        pQVar8 = (QCharRef *)QString::operator[](param_3,(int)local_40);
        cVar4 = QCharRef::toLatin1(pQVar8);
        local_58[0] = (int)cVar4;
        piVar3 = (int *)param_1[7];
        if (piVar3 == (int *)param_1[8]) {
          FUN_1403170b0(param_1 + 6,piVar3,local_58);
        }
        else {
          *piVar3 = local_58[0];
          param_1[7] = param_1[7] + 4;
        }
      }
      iVar9 = iVar9 + 1;
    } while (iVar9 < *(int *)(param_1 + 3));
  }
  QString::~QString(param_3);
  return param_1;
}


/* [VA: 0x1404098b0 | MOBILeditForensic.exe.c:661045] */
undefined8 * FUN_1404098b0(undefined8 *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)param_1[6];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[8] - (longlong)pvVar1 & 0xfffffffffffffffcU)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
  }
  *param_1 = qunlocking::CPasswordGenerator::vftable;
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 1));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140409950 | MOBILeditForensic.exe.c:661075] */
undefined8 FUN_140409950(longlong param_1)

{
  return *(undefined8 *)(param_1 + 0x20);
}


/* [VA: 0x140409960 | MOBILeditForensic.exe.c:661083] */
QString * FUN_140409960(longlong param_1,QString *param_2)

{
  int iVar1;
  QCharRef *pQVar2;
  int iVar3;
  longlong lVar4;
  int iVar5;
  undefined1 local_40 [16];
  undefined1 local_30 [24];
  
  QString::QString(param_2);
  QString::resize(param_2,*(int *)(param_1 + 0x18));
  iVar5 = *(int *)(param_1 + 0x28);
  *(int *)(param_1 + 0x28) = iVar5 + 1;
  iVar3 = (int)(*(longlong *)(param_1 + 0x38) - *(longlong *)(param_1 + 0x30) >> 2) + -1;
  if (-1 < iVar3) {
    lVar4 = (longlong)iVar3 * 4;
    do {
      iVar1 = *(int *)(lVar4 + *(longlong *)(param_1 + 0x30));
      if (iVar1 < 0) {
        pQVar2 = (QCharRef *)QString::operator[](param_2,(int)local_30);
        QCharRef::operator=(pQVar2,iVar5 % 10 + 0x30);
        iVar5 = iVar5 / 10;
      }
      else {
        pQVar2 = (QCharRef *)QString::operator[](param_2,(int)local_40);
        QCharRef::operator=(pQVar2,iVar1);
      }
      lVar4 = lVar4 + -4;
      iVar3 = iVar3 + -1;
    } while (-1 < iVar3);
  }
  return param_2;
}


/* [VA: 0x140409a60 | MOBILeditForensic.exe.c:661121] */
QListData * FUN_140409a60(QListData *param_1,undefined2 *param_2,undefined2 *param_3)

{
  code *pcVar1;
  int iVar2;
  
  pcVar1 = shared_null_exref;
  *(code **)param_1 = shared_null_exref;
  iVar2 = (int)((longlong)param_3 - (longlong)param_2 >> 1);
  if (*(int *)(pcVar1 + 4) < iVar2) {
    if (*(uint *)pcVar1 < 2) {
      QListData::realloc(param_1,iVar2);
    }
    else {
      FUN_14040bd80(param_1,iVar2);
    }
  }
  for (; param_2 != param_3; param_2 = param_2 + 1) {
    FUN_14040b5a0(param_1,param_2);
  }
  return param_1;
}


/* [VA: 0x140409ae0 | MOBILeditForensic.exe.c:661146] */
void FUN_140409ae0(QString *param_1,QString *param_2,QString *param_3,undefined *param_4)

{
  char cVar1;
  
  cVar1 = (*(code *)param_4)(param_2,param_1);
  if (cVar1 != '\0') {
    QString::swap(param_2,param_1);
  }
  cVar1 = (*(code *)param_4)(param_3,param_2);
  if (cVar1 != '\0') {
    QString::swap(param_3,param_2);
    cVar1 = (*(code *)param_4)(param_2,param_1);
    if (cVar1 != '\0') {
      QString::swap(param_2,param_1);
    }
  }
  return;
}


/* [VA: 0x140409b60 | MOBILeditForensic.exe.c:661168] */
void FUN_140409b60(QString *param_1,QString *param_2,QString *param_3)

{
  bool bVar1;
  
  bVar1 = operator<(param_2,param_1);
  if (bVar1) {
    QString::swap(param_2,param_1);
  }
  bVar1 = operator<(param_3,param_2);
  if (bVar1) {
    QString::swap(param_3,param_2);
    bVar1 = operator<(param_2,param_1);
    if (bVar1) {
      QString::swap(param_2,param_1);
    }
  }
  return;
}


/* [VA: 0x140409be0 | MOBILeditForensic.exe.c:661190] */
void FUN_140409be0(undefined8 *param_1,QString *param_2,QString *param_3,undefined *param_4)

{
  char cVar1;
  longlong lVar2;
  QString *this;
  QString *pQVar3;
  QString *this_00;
  QString *pQVar4;
  QString *pQVar5;
  
  this_00 = param_2 + ((longlong)param_3 - (longlong)param_2 >> 4) * 8;
  if ((longlong)(param_3 + (-8 - (longlong)param_2)) >> 3 < 0x29) {
    pQVar4 = param_3 + -8;
    pQVar5 = param_2;
  }
  else {
    lVar2 = ((longlong)(param_3 + (-8 - (longlong)param_2)) >> 3) + 1 >> 3;
    FUN_140409ae0(param_2,param_2 + lVar2 * 8,param_2 + lVar2 * 0x10,param_4);
    FUN_140409ae0(this_00 + lVar2 * -8,this_00,this_00 + lVar2 * 8,param_4);
    pQVar4 = param_3 + lVar2 * -8 + -8;
    FUN_140409ae0(param_3 + lVar2 * -0x10 + -8,pQVar4,param_3 + -8,param_4);
    pQVar5 = param_2 + lVar2 * 8;
  }
  FUN_140409ae0(pQVar5,this_00,pQVar4,param_4);
  pQVar4 = this_00;
  while (pQVar5 = pQVar4, param_2 < pQVar5) {
    pQVar4 = pQVar5 + -8;
    cVar1 = (*(code *)param_4)(pQVar4,pQVar5);
    if ((cVar1 != '\0') || (cVar1 = (*(code *)param_4)(pQVar5,pQVar4), cVar1 != '\0')) break;
  }
  do {
    this_00 = this_00 + 8;
    pQVar4 = this_00;
    this = pQVar5;
    if (param_3 <= this_00) break;
    cVar1 = (*(code *)param_4)(this_00,pQVar5);
    if ((cVar1 != '\0') || (cVar1 = (*(code *)param_4)(pQVar5,this_00), cVar1 != '\0')) break;
  } while( true );
joined_r0x000140409d03:
  pQVar3 = pQVar5;
  if (param_3 <= pQVar4) {
joined_r0x000140409d40:
    for (; param_2 < pQVar5; pQVar5 = pQVar5 + -8) {
      pQVar3 = pQVar3 + -8;
      cVar1 = (*(code *)param_4)(pQVar3,this);
      if (cVar1 == '\0') {
        cVar1 = (*(code *)param_4)(this,pQVar3);
        if (cVar1 != '\0') break;
        this = this + -8;
        if (this != pQVar3) {
          QString::swap(this,pQVar3);
        }
      }
    }
    if (pQVar5 == param_2) {
      if (pQVar4 == param_3) {
        *param_1 = this;
        param_1[1] = this_00;
        return;
      }
      if (this_00 != pQVar4) {
        QString::swap(this,this_00);
      }
      this_00 = this_00 + 8;
      QString::swap(this,pQVar4);
      pQVar4 = pQVar4 + 8;
      this = this + 8;
    }
    else {
      pQVar5 = pQVar5 + -8;
      if (pQVar4 == param_3) {
        this = this + -8;
        if (pQVar5 != this) {
          QString::swap(pQVar5,this);
        }
        this_00 = this_00 + -8;
        QString::swap(this,this_00);
      }
      else {
        QString::swap(pQVar4,pQVar5);
        pQVar4 = pQVar4 + 8;
      }
    }
    goto joined_r0x000140409d03;
  }
  cVar1 = (*(code *)param_4)(this,pQVar4);
  if (cVar1 == '\0') {
    cVar1 = (*(code *)param_4)(pQVar4,this);
    if (cVar1 != '\0') goto joined_r0x000140409d40;
    if (this_00 != pQVar4) {
      QString::swap(this_00,pQVar4);
    }
    this_00 = this_00 + 8;
  }
  pQVar4 = pQVar4 + 8;
  goto joined_r0x000140409d03;
}


/* [VA: 0x140409e30 | MOBILeditForensic.exe.c:661291] */
undefined8 * FUN_140409e30(undefined8 *param_1,QString *param_2,QString *param_3)

{
  bool bVar1;
  longlong lVar2;
  QString *this;
  QString *pQVar3;
  QString *pQVar4;
  QString *this_00;
  QString *pQVar5;
  
  pQVar5 = param_3 + -8;
  this = param_2 + ((longlong)param_3 - (longlong)param_2 >> 4) * 8;
  lVar2 = (longlong)pQVar5 - (longlong)param_2 >> 3;
  pQVar4 = this;
  if (lVar2 < 0x29) {
    FUN_140409b60(param_2,this,pQVar5);
  }
  else {
    lVar2 = lVar2 + 1 >> 3;
    FUN_140409b60(param_2,param_2 + lVar2 * 8,param_2 + lVar2 * 0x10);
    FUN_140409b60(this + lVar2 * -8,this,this + lVar2 * 8);
    FUN_140409b60(param_3 + -8 + lVar2 * -0x10,pQVar5 + lVar2 * -8,param_3 + -8);
    FUN_140409b60(param_2 + lVar2 * 8,this,pQVar5 + lVar2 * -8);
  }
  while (pQVar5 = pQVar4, param_2 < pQVar5) {
    pQVar4 = pQVar5 + -8;
    bVar1 = operator<(pQVar4,pQVar5);
    if ((bVar1) || (bVar1 = operator<(pQVar5,pQVar4), bVar1)) break;
  }
  do {
    this = this + 8;
    pQVar4 = this;
    this_00 = pQVar5;
    if (param_3 <= this) break;
    bVar1 = operator<(this,pQVar5);
    if ((bVar1) || (bVar1 = operator<(pQVar5,this), bVar1)) break;
  } while( true );
joined_r0x000140409f73:
  pQVar3 = pQVar5;
  if (param_3 <= this) {
joined_r0x000140409fc1:
    for (; param_2 < pQVar5; pQVar5 = pQVar5 + -8) {
      pQVar3 = pQVar3 + -8;
      bVar1 = operator<(pQVar3,this_00);
      if (!bVar1) {
        bVar1 = operator<(this_00,pQVar3);
        if (bVar1) break;
        this_00 = this_00 + -8;
        if (this_00 != pQVar3) {
          QString::swap(this_00,pQVar3);
        }
      }
    }
    if (pQVar5 == param_2) {
      if (this == param_3) {
        param_1[1] = pQVar4;
        *param_1 = this_00;
        return param_1;
      }
      if (pQVar4 != this) {
        QString::swap(this_00,pQVar4);
      }
      QString::swap(this_00,this);
      this = this + 8;
      pQVar4 = pQVar4 + 8;
      this_00 = this_00 + 8;
    }
    else {
      pQVar5 = pQVar5 + -8;
      if (this == param_3) {
        this_00 = this_00 + -8;
        if (pQVar5 != this_00) {
          QString::swap(pQVar5,this_00);
        }
        QString::swap(this_00,pQVar4 + -8);
        pQVar4 = pQVar4 + -8;
      }
      else {
        QString::swap(this,pQVar5);
        this = this + 8;
      }
    }
    goto joined_r0x000140409f73;
  }
  bVar1 = operator<(this_00,this);
  if (!bVar1) {
    bVar1 = operator<(this,this_00);
    if (bVar1) goto joined_r0x000140409fc1;
    if (pQVar4 != this) {
      QString::swap(pQVar4,this);
    }
    pQVar4 = pQVar4 + 8;
  }
  this = this + 8;
  goto joined_r0x000140409f73;
}


/* [VA: 0x14040a0c0 | MOBILeditForensic.exe.c:661391] */
void FUN_14040a0c0(longlong param_1,longlong param_2,ulonglong param_3,QString *param_4,
                  undefined *param_5)

{
  longlong lVar1;
  QString *pQVar2;
  char cVar3;
  longlong lVar4;
  longlong lVar5;
  
  lVar5 = (longlong)(param_3 - 1) >> 1;
  lVar1 = param_2;
  while (lVar1 < lVar5) {
    lVar4 = param_1 + 0x10 + lVar1 * 0x10;
    cVar3 = (*(code *)param_5)(lVar4,lVar4 + -8);
    lVar4 = lVar1 * 2 + (2 - (ulonglong)(cVar3 != '\0'));
    QString::operator=((QString *)(param_1 + lVar1 * 8),(QString *)(param_1 + lVar4 * 8));
    lVar1 = lVar4;
  }
  if ((lVar1 == lVar5) && ((param_3 & 1) == 0)) {
    QString::operator=((QString *)(param_1 + lVar1 * 8),(QString *)(param_1 + (param_3 - 1) * 8));
    lVar1 = param_3 - 1;
  }
  while (param_2 < lVar1) {
    lVar5 = lVar1 + -1 >> 1;
    pQVar2 = (QString *)(param_1 + lVar5 * 8);
    cVar3 = (*(code *)param_5)(pQVar2,param_4);
    if (cVar3 == '\0') break;
    QString::operator=((QString *)(param_1 + lVar1 * 8),pQVar2);
    lVar1 = lVar5;
  }
                    // WARNING: Could not recover jumptable at 0x00014040a1b0. Too many branches
                    // WARNING: Treating indirect jump as call
  QString::operator=((QString *)(param_1 + lVar1 * 8),param_4);
  return;
}


/* [VA: 0x14040a1c0 | MOBILeditForensic.exe.c:661430] */
void FUN_14040a1c0(longlong param_1,longlong param_2,ulonglong param_3,QString *param_4)

{
  longlong lVar1;
  QString *pQVar2;
  bool bVar3;
  longlong lVar4;
  longlong lVar5;
  
  lVar5 = (longlong)(param_3 - 1) >> 1;
  lVar4 = param_2;
  while (lVar4 < lVar5) {
    pQVar2 = (QString *)(param_1 + 0x10 + lVar4 * 0x10);
    bVar3 = operator<(pQVar2,pQVar2 + -8);
    lVar1 = lVar4 * 8;
    lVar4 = lVar4 * 2 + ((ulonglong)bVar3 ^ 1) + 1;
    QString::operator=((QString *)(param_1 + lVar1),(QString *)(param_1 + lVar4 * 8));
  }
  if ((lVar4 == lVar5) && ((param_3 & 1) == 0)) {
    QString::operator=((QString *)(param_1 + lVar4 * 8),(QString *)(param_1 + (param_3 - 1) * 8));
    lVar4 = param_3 - 1;
  }
  while (param_2 < lVar4) {
    lVar5 = lVar4 + -1 >> 1;
    pQVar2 = (QString *)(param_1 + lVar5 * 8);
    bVar3 = operator<(pQVar2,param_4);
    if (!bVar3) break;
    QString::operator=((QString *)(param_1 + lVar4 * 8),pQVar2);
    lVar4 = lVar5;
  }
                    // WARNING: Could not recover jumptable at 0x00014040a2b3. Too many branches
                    // WARNING: Treating indirect jump as call
  QString::operator=((QString *)(param_1 + lVar4 * 8),param_4);
  return;
}


/* [VA: 0x14040a2c0 | MOBILeditForensic.exe.c:661468] */
void FUN_14040a2c0(QString *param_1,QString *param_2,longlong param_3,undefined *param_4)

{
  QString *pQVar1;
  QString *pQVar2;
  char cVar3;
  ulonglong uVar4;
  QString *pQVar5;
  QString *pQVar6;
  QString *pQVar7;
  QString *pQVar8;
  QString local_res8 [8];
  QString *local_res10;
  QString *local_48;
  QString *local_40;
  
  uVar4 = (longlong)param_2 - (longlong)param_1;
  local_res10 = param_2;
  while( true ) {
    if ((longlong)(uVar4 & 0xfffffffffffffff8) < 0x101) {
      pQVar7 = param_1;
      pQVar8 = param_1;
      if (param_1 != param_2) {
        while (pQVar8 = pQVar8 + 8, pQVar8 != param_2) {
          QString::QString((QString *)&local_res10,pQVar8);
          cVar3 = (*(code *)param_4)(&local_res10,param_1);
          pQVar1 = pQVar8;
          if (cVar3 == '\0') {
            cVar3 = (*(code *)param_4)(&local_res10,pQVar7);
            pQVar6 = pQVar8;
            pQVar1 = pQVar7;
            while (cVar3 != '\0') {
              QString::operator=(pQVar6,pQVar1);
              cVar3 = (*(code *)param_4)(&local_res10,pQVar1 + -8);
              pQVar6 = pQVar1;
              pQVar1 = pQVar1 + -8;
            }
          }
          else {
            while (pQVar6 = param_1, pQVar1 != param_1) {
              QString::operator=(pQVar1,pQVar1 + -8);
              pQVar1 = pQVar1 + -8;
            }
          }
          QString::operator=(pQVar6,(QString *)&local_res10);
          QString::~QString((QString *)&local_res10);
          pQVar7 = pQVar7 + 8;
        }
      }
      return;
    }
    if (param_3 < 1) break;
    FUN_140409be0(&local_48,param_1,param_2,param_4);
    pQVar7 = local_40;
    pQVar8 = local_48;
    param_3 = (param_3 >> 1) + (param_3 >> 2);
    if ((longlong)((longlong)local_48 - (longlong)param_1 & 0xfffffffffffffff8U) <
        (longlong)((longlong)param_2 - (longlong)local_40 & 0xfffffffffffffff8U)) {
      FUN_14040a2c0(param_1,local_48,param_3,param_4);
      param_1 = pQVar7;
      pQVar8 = param_2;
    }
    else {
      FUN_14040a2c0(local_40,param_2,param_3,param_4);
      local_res10 = pQVar8;
    }
    uVar4 = (longlong)pQVar8 - (longlong)param_1;
    param_2 = pQVar8;
  }
  pQVar8 = (QString *)((longlong)param_2 - (longlong)param_1 >> 3);
  pQVar7 = (QString *)((longlong)param_2 - (longlong)param_1 >> 4);
  local_48 = pQVar8;
  if (0 < (longlong)pQVar7) {
    pQVar1 = pQVar8 + -1;
    pQVar6 = param_1 + (longlong)pQVar7 * 8;
    do {
      pQVar7 = pQVar7 + -1;
      pQVar6 = pQVar6 + -8;
      QString::QString(local_res8,pQVar6);
      pQVar2 = pQVar7;
      while ((longlong)pQVar2 < (longlong)pQVar1 >> 1) {
        cVar3 = (*(code *)param_4)(param_1 + ((longlong)pQVar2 * 2 + 2) * 8,
                                   param_1 + ((longlong)pQVar2 * 2 + 2) * 8 + -8);
        pQVar5 = (QString *)((longlong)pQVar2 * 2 + (2 - (ulonglong)(cVar3 != '\0')));
        QString::operator=(param_1 + (longlong)pQVar2 * 8,param_1 + (longlong)pQVar5 * 8);
        pQVar2 = pQVar5;
      }
      if ((pQVar2 == (QString *)((longlong)pQVar1 >> 1)) && (((ulonglong)pQVar8 & 1) == 0)) {
        QString::operator=(param_1 + (longlong)pQVar2 * 8,param_1 + (longlong)(pQVar8 + -1) * 8);
        pQVar2 = pQVar8 + -1;
      }
      while ((longlong)pQVar7 < (longlong)pQVar2) {
        cVar3 = (*(code *)param_4)(param_1 + ((longlong)(pQVar2 + -1) >> 1) * 8,local_res8);
        pQVar8 = local_48;
        if (cVar3 == '\0') break;
        QString::operator=(param_1 + (longlong)pQVar2 * 8,
                           param_1 + ((longlong)(pQVar2 + -1) >> 1) * 8);
        pQVar2 = (QString *)((longlong)(pQVar2 + -1) >> 1);
        pQVar8 = local_48;
      }
      QString::operator=(param_1 + (longlong)pQVar2 * 8,local_res8);
      QString::~QString(local_res8);
      param_2 = local_res10;
    } while (0 < (longlong)pQVar7);
  }
  if ((longlong)pQVar8 < 2) {
    return;
  }
  pQVar8 = param_2 + -8;
  do {
    QString::QString((QString *)&local_res10,pQVar8);
    QString::operator=(pQVar8,param_1);
    FUN_14040a0c0((longlong)param_1,0,(longlong)pQVar8 - (longlong)param_1 >> 3,
                  (QString *)&local_res10,param_4);
    QString::~QString((QString *)&local_res10);
    pQVar8 = pQVar8 + -8;
  } while (0xf < (longlong)((ulonglong)(pQVar8 + (8 - (longlong)param_1)) & 0xfffffffffffffff8));
  return;
}


/* [VA: 0x14040a630 | MOBILeditForensic.exe.c:661590] */
void FUN_14040a630(QString *param_1,QString *param_2,longlong param_3,undefined1 param_4)

{
  QString *pQVar1;
  longlong lVar2;
  bool bVar3;
  ulonglong uVar4;
  QString *pQVar5;
  QString *pQVar6;
  QString *pQVar7;
  QString *pQVar8;
  QString *pQVar9;
  QString local_res8 [8];
  QString *local_res10;
  QString *local_48;
  QString *local_40;
  
  uVar4 = (longlong)param_2 - (longlong)param_1;
  local_res10 = param_2;
  while( true ) {
    if ((longlong)(uVar4 & 0xfffffffffffffff8) < 0x101) {
      pQVar8 = param_1;
      pQVar9 = param_1;
      if (param_1 != param_2) {
        while (pQVar9 = pQVar9 + 8, pQVar9 != param_2) {
          QString::QString((QString *)&local_res10,pQVar9);
          bVar3 = operator<((QString *)&local_res10,param_1);
          pQVar1 = pQVar9;
          if (bVar3) {
            while (pQVar5 = param_1, pQVar1 != param_1) {
              QString::operator=(pQVar1,pQVar1 + -8);
              pQVar1 = pQVar1 + -8;
            }
          }
          else {
            bVar3 = operator<((QString *)&local_res10,pQVar8);
            pQVar5 = pQVar9;
            pQVar1 = pQVar8;
            pQVar6 = pQVar9;
            if (bVar3) {
              do {
                pQVar5 = pQVar1;
                QString::operator=(pQVar6,pQVar5);
                bVar3 = operator<((QString *)&local_res10,pQVar5 + -8);
                pQVar1 = pQVar5 + -8;
                pQVar6 = pQVar5;
              } while (bVar3);
            }
          }
          QString::operator=(pQVar5,(QString *)&local_res10);
          QString::~QString((QString *)&local_res10);
          pQVar8 = pQVar8 + 8;
        }
      }
      return;
    }
    if (param_3 < 1) break;
    FUN_140409e30(&local_48,param_1,param_2);
    pQVar8 = local_40;
    pQVar9 = local_48;
    param_3 = (param_3 >> 1) + (param_3 >> 2);
    if ((longlong)((longlong)local_48 - (longlong)param_1 & 0xfffffffffffffff8U) <
        (longlong)((longlong)param_2 - (longlong)local_40 & 0xfffffffffffffff8U)) {
      FUN_14040a630(param_1,local_48,param_3,param_4);
      param_1 = pQVar8;
      pQVar9 = param_2;
    }
    else {
      FUN_14040a630(local_40,param_2,param_3,param_4);
      local_res10 = pQVar9;
    }
    uVar4 = (longlong)pQVar9 - (longlong)param_1;
    param_2 = pQVar9;
  }
  pQVar9 = (QString *)((longlong)param_2 - (longlong)param_1 >> 3);
  pQVar8 = (QString *)((longlong)param_2 - (longlong)param_1 >> 4);
  local_48 = pQVar9;
  if (0 < (longlong)pQVar8) {
    pQVar6 = param_1 + (longlong)pQVar8 * 8;
    pQVar1 = pQVar9 + -1;
    pQVar5 = pQVar9 + -1;
    do {
      pQVar6 = pQVar6 + -8;
      pQVar8 = pQVar8 + -1;
      QString::QString(local_res8,pQVar6);
      pQVar7 = pQVar8;
      while ((longlong)pQVar7 < (longlong)pQVar1 >> 1) {
        bVar3 = operator<(param_1 + ((longlong)pQVar7 * 2 + 2) * 8,
                          param_1 + ((longlong)pQVar7 * 2 + 2) * 8 + -8);
        lVar2 = (longlong)pQVar7 * 8;
        pQVar7 = (QString *)((longlong)pQVar7 * 2 + ((ulonglong)bVar3 ^ 1) + 1);
        QString::operator=(param_1 + lVar2,param_1 + (longlong)pQVar7 * 8);
      }
      if ((pQVar7 == (QString *)((longlong)pQVar1 >> 1)) && (((ulonglong)pQVar9 & 1) == 0)) {
        QString::operator=(param_1 + (longlong)pQVar7 * 8,param_1 + (longlong)(pQVar9 + -1) * 8);
        pQVar7 = pQVar5;
      }
      while ((longlong)pQVar8 < (longlong)pQVar7) {
        bVar3 = operator<(param_1 + ((longlong)(pQVar7 + -1) >> 1) * 8,local_res8);
        pQVar9 = local_48;
        if (!bVar3) break;
        QString::operator=(param_1 + (longlong)pQVar7 * 8,
                           param_1 + ((longlong)(pQVar7 + -1) >> 1) * 8);
        pQVar7 = (QString *)((longlong)(pQVar7 + -1) >> 1);
        pQVar9 = local_48;
      }
      QString::operator=(param_1 + (longlong)pQVar7 * 8,local_res8);
      QString::~QString(local_res8);
      param_2 = local_res10;
    } while (0 < (longlong)pQVar8);
  }
  if ((longlong)pQVar9 < 2) {
    return;
  }
  pQVar9 = param_2 + -8;
  do {
    QString::QString((QString *)&local_res10,pQVar9);
    QString::operator=(pQVar9,param_1);
    FUN_14040a1c0((longlong)param_1,0,(longlong)pQVar9 - (longlong)param_1 >> 3,
                  (QString *)&local_res10);
    QString::~QString((QString *)&local_res10);
    pQVar9 = pQVar9 + -8;
  } while (0xf < (longlong)((ulonglong)(pQVar9 + (8 - (longlong)param_1)) & 0xfffffffffffffff8));
  return;
}


/* [VA: 0x14040aa10 | MOBILeditForensic.exe.c:661718] */
QListData * FUN_14040aa10(QListData *param_1,QListData *param_2)

{
  int *piVar1;
  void **ppvVar2;
  void **ppvVar3;
  void **ppvVar4;
  
  piVar1 = *(int **)param_2;
  *(int **)param_1 = piVar1;
  if (*piVar1 == 0) {
    QListData::detach(param_1,*(int *)(*(longlong *)param_1 + 4));
    ppvVar2 = QListData::begin(param_2);
    ppvVar3 = QListData::end(param_1);
    ppvVar4 = QListData::begin(param_1);
    FUN_14040d6b0(param_1,(undefined2 *)ppvVar4,(undefined2 *)ppvVar3,(longlong)ppvVar2);
  }
  else if (*piVar1 != -1) {
    LOCK();
    *piVar1 = *piVar1 + 1;
    UNLOCK();
    return param_1;
  }
  return param_1;
}


/* [VA: 0x14040aab0 | MOBILeditForensic.exe.c:661746] */
longlong * FUN_14040aab0(longlong *param_1,undefined8 *param_2)

{
  int iVar1;
  ushort uVar2;
  ushort *puVar3;
  int *piVar4;
  QMapDataBase *pQVar5;
  Data *pDVar6;
  QMapDataBase *pQVar7;
  QMapNodeBase *pQVar8;
  QMapNodeBase *pQVar9;
  bool bVar10;
  ushort *puVar11;
  Data *local_res10;
  
  *param_1 = (longlong)shared_null_exref;
  puVar11 = (ushort *)*param_2;
  puVar3 = (ushort *)param_2[1];
  do {
    if (puVar11 == puVar3) {
      return param_1;
    }
    if (1 < *(uint *)*param_1) {
      pQVar7 = QMapDataBase::createData();
      if (*(Color **)(*param_1 + 0x10) != (Color *)0x0) {
        pQVar8 = FUN_14040b8c0(*(Color **)(*param_1 + 0x10),pQVar7);
        *(QMapNodeBase **)(pQVar7 + 0x10) = pQVar8;
        QMapNodeBase::setParent(pQVar8,(QMapNodeBase *)(pQVar7 + 8));
      }
      piVar4 = (int *)*param_1;
      if (*piVar4 == 0) {
LAB_14040ab38:
        pQVar5 = (QMapDataBase *)*param_1;
        if (*(longlong *)(pQVar5 + 0x10) != 0) {
          FUN_14040bcb0(*(longlong *)(pQVar5 + 0x10));
          QMapDataBase::freeTree(pQVar5,*(QMapNodeBase **)(pQVar5 + 0x10),8);
        }
        QMapDataBase::freeData(pQVar5);
      }
      else if (*piVar4 != -1) {
        LOCK();
        iVar1 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        if (iVar1 == 1) goto LAB_14040ab38;
      }
      *param_1 = (longlong)pQVar7;
      QMapDataBase::recalcMostLeftNode(pQVar7);
    }
    pQVar5 = (QMapDataBase *)*param_1;
    pQVar7 = pQVar5 + 8;
    pQVar8 = (QMapNodeBase *)0x0;
    bVar10 = true;
    if (*(QMapNodeBase **)(pQVar5 + 0x10) == (QMapNodeBase *)0x0) {
LAB_14040ac0d:
      FUN_14040baa0(pQVar5,puVar11,(QListData *)(puVar11 + 4),(QMapNodeBase *)pQVar7,bVar10);
    }
    else {
      uVar2 = *puVar11;
      pQVar9 = *(QMapNodeBase **)(pQVar5 + 0x10);
      do {
        pQVar7 = (QMapDataBase *)pQVar9;
        if (*(ushort *)(pQVar7 + 0x18) < uVar2) {
          pQVar9 = *(QMapNodeBase **)(pQVar7 + 0x10);
        }
        else {
          pQVar9 = *(QMapNodeBase **)(pQVar7 + 8);
          pQVar8 = (QMapNodeBase *)pQVar7;
        }
        bVar10 = *(ushort *)(pQVar7 + 0x18) >= uVar2;
      } while (pQVar9 != (QMapNodeBase *)0x0);
      if ((pQVar8 == (QMapNodeBase *)0x0) || (uVar2 < *(ushort *)(pQVar8 + 0x18)))
      goto LAB_14040ac0d;
      if (*(longlong *)(pQVar8 + 0x20) != *(longlong *)(puVar11 + 4)) {
        FUN_14040aa10((QListData *)&local_res10,(QListData *)(puVar11 + 4));
        pDVar6 = *(Data **)(pQVar8 + 0x20);
        *(Data **)(pQVar8 + 0x20) = local_res10;
        local_res10 = pDVar6;
        if (*(int *)pDVar6 == 0) {
LAB_14040abff:
          QListData::dispose(pDVar6);
        }
        else if (*(int *)pDVar6 != -1) {
          LOCK();
          iVar1 = *(int *)pDVar6;
          *(int *)pDVar6 = *(int *)pDVar6 + -1;
          UNLOCK();
          if (iVar1 == 1) goto LAB_14040abff;
        }
      }
    }
    puVar11 = puVar11 + 8;
  } while( true );
}


/* [VA: 0x14040ac50 | MOBILeditForensic.exe.c:661844] */
undefined8 *
FUN_14040ac50(undefined8 *param_1,QString *param_2,longlong *param_3,undefined4 param_4,
             undefined4 param_5,char param_6,undefined1 param_7,undefined1 param_8)

{
  uint uVar1;
  int *piVar2;
  longlong lVar3;
  longlong lVar4;
  QArrayData *pQVar5;
  QString *this;
  void *_Src;
  
  *param_1 = qunlocking::CPasswordGenerator::vftable;
  QJsonObject::QJsonObject((QJsonObject *)(param_1 + 1));
  *param_1 = qunlocking::CSmartPasswordGenerator::vftable;
  QString::QString((QString *)(param_1 + 3));
  QString::QString((QString *)(param_1 + 4));
  pQVar5 = QArrayData::sharedNull();
  param_1[5] = pQVar5;
  pQVar5 = QArrayData::sharedNull();
  param_1[6] = pQVar5;
  piVar2 = (int *)*param_3;
  if (*piVar2 == 0) {
    uVar1 = *(uint *)(*param_3 + 8);
    if ((int)uVar1 < 0) {
      pQVar5 = QArrayData::allocate(4,8,uVar1 & 0x7fffffff,0);
      param_1[7] = pQVar5;
      if (pQVar5 == (QArrayData *)0x0) {
        qBadAlloc();
      }
      *(uint *)(param_1[7] + 8) = *(uint *)(param_1[7] + 8) | 0x80000000;
    }
    else {
      pQVar5 = QArrayData::allocate(4,8,(longlong)*(int *)(*param_3 + 4),0);
      param_1[7] = pQVar5;
      if (pQVar5 == (QArrayData *)0x0) {
        qBadAlloc();
      }
    }
    lVar3 = param_1[7];
    if ((*(uint *)(lVar3 + 8) & 0x7fffffff) != 0) {
      lVar4 = *param_3;
      _Src = (void *)(*(longlong *)(lVar4 + 0x10) + lVar4);
      memcpy((void *)(lVar3 + *(longlong *)(lVar3 + 0x10)),_Src,
             (*(longlong *)(lVar4 + 0x10) + (longlong)*(int *)(lVar4 + 4) * 4 + lVar4) -
             (longlong)_Src & 0xfffffffffffffffc);
      *(undefined4 *)(param_1[7] + 4) = *(undefined4 *)(*param_3 + 4);
    }
  }
  else {
    if (*piVar2 != -1) {
      LOCK();
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    param_1[7] = *param_3;
  }
  *(undefined4 *)(param_1 + 8) = param_4;
  *(undefined4 *)((longlong)param_1 + 0x44) = param_5;
  pQVar5 = QArrayData::sharedNull();
  param_1[10] = pQVar5;
  pQVar5 = QArrayData::sharedNull();
  param_1[0xd] = pQVar5;
  *(undefined1 *)(param_1 + 0xe) = param_7;
  *(undefined1 *)((longlong)param_1 + 0x71) = param_8;
  this = (QString *)(param_1 + 4);
  if (param_6 == '\0') {
    this = (QString *)(param_1 + 3);
  }
  QString::operator=(this,param_2);
  return param_1;
}


/* [VA: 0x14040ade0 | MOBILeditForensic.exe.c:661920] */
void FUN_14040ade0(undefined8 *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  if (*piVar2 != 0) {
    if (*piVar2 == -1) {
      return;
    }
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return;
    }
  }
  QListData::dispose((Data *)*param_1);
  return;
}


/* [VA: 0x14040ae10 | MOBILeditForensic.exe.c:661945] */
void FUN_14040ae10(longlong param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = *(int **)(param_1 + 8);
  if (*piVar2 != 0) {
    if (*piVar2 == -1) {
      return;
    }
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return;
    }
  }
  QListData::dispose(*(Data **)(param_1 + 8));
  return;
}


/* [VA: 0x14040ae50 | MOBILeditForensic.exe.c:661970] */
void FUN_14040ae50(undefined8 *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)param_1[0xd];
  if (*piVar2 == 0) {
LAB_14040ae7f:
    FUN_1401cd200(param_1 + 0xd,(QArrayData *)param_1[0xd]);
  }
  else if (*piVar2 != -1) {
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 == 1) goto LAB_14040ae7f;
  }
  piVar2 = (int *)param_1[10];
  if (*piVar2 == 0) {
LAB_14040aea0:
    QArrayData::deallocate((QArrayData *)param_1[10],8,8);
  }
  else if (*piVar2 != -1) {
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 == 1) goto LAB_14040aea0;
  }
  piVar2 = (int *)param_1[7];
  if (*piVar2 == 0) {
LAB_14040aecb:
    QArrayData::deallocate((QArrayData *)param_1[7],4,8);
  }
  else if (*piVar2 != -1) {
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 == 1) goto LAB_14040aecb;
  }
  piVar2 = (int *)param_1[6];
  if (*piVar2 == 0) {
LAB_14040aefd:
    FUN_1401cd200(param_1 + 6,(QArrayData *)param_1[6]);
  }
  else if (*piVar2 != -1) {
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 == 1) goto LAB_14040aefd;
  }
  piVar2 = (int *)param_1[5];
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_14040af28;
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_14040af28;
  }
  FUN_1401cd200(param_1 + 5,(QArrayData *)param_1[5]);
LAB_14040af28:
  QString::~QString((QString *)(param_1 + 4));
  QString::~QString((QString *)(param_1 + 3));
  *param_1 = qunlocking::CPasswordGenerator::vftable;
                    // WARNING: Could not recover jumptable at 0x00014040af54. Too many branches
                    // WARNING: Treating indirect jump as call
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 1));
  return;
}


/* [VA: 0x14040af60 | MOBILeditForensic.exe.c:662046] */
longlong * FUN_14040af60(longlong *param_1,longlong *param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  longlong lVar4;
  longlong lVar5;
  QArrayData *pQVar6;
  QString *this;
  QArrayData *pQVar7;
  QString *pQVar8;
  
  piVar3 = (int *)*param_2;
  if (piVar3 == (int *)*param_1) {
    return param_1;
  }
  if (*piVar3 == 0) {
    uVar1 = *(uint *)(*param_2 + 8);
    if ((int)uVar1 < 0) {
      pQVar7 = QArrayData::allocate(8,8,uVar1 & 0x7fffffff,0);
      if (pQVar7 == (QArrayData *)0x0) {
        qBadAlloc();
      }
      *(uint *)(pQVar7 + 8) = *(uint *)(pQVar7 + 8) | 0x80000000;
    }
    else {
      pQVar7 = QArrayData::allocate(8,8,(longlong)*(int *)(*param_2 + 4),0);
      if (pQVar7 == (QArrayData *)0x0) {
        qBadAlloc();
      }
    }
    if ((*(uint *)(pQVar7 + 8) & 0x7fffffff) != 0) {
      lVar4 = *param_2;
      lVar5 = *(longlong *)(lVar4 + 0x10);
      iVar2 = *(int *)(lVar4 + 4);
      this = (QString *)(pQVar7 + *(longlong *)(pQVar7 + 0x10));
      for (pQVar8 = (QString *)(lVar5 + lVar4);
          pQVar8 != (QString *)(lVar5 + (longlong)iVar2 * 8 + lVar4); pQVar8 = pQVar8 + 8) {
        QString::QString(this,pQVar8);
        this = this + 8;
      }
      *(undefined4 *)(pQVar7 + 4) = *(undefined4 *)(*param_2 + 4);
    }
  }
  else {
    if (*piVar3 != -1) {
      LOCK();
      *piVar3 = *piVar3 + 1;
      UNLOCK();
    }
    pQVar7 = (QArrayData *)*param_2;
  }
  pQVar6 = (QArrayData *)*param_1;
  *param_1 = (longlong)pQVar7;
  if (*(int *)pQVar6 != 0) {
    if (*(int *)pQVar6 == -1) {
      return param_1;
    }
    LOCK();
    iVar2 = *(int *)pQVar6;
    *(int *)pQVar6 = *(int *)pQVar6 + -1;
    UNLOCK();
    if (iVar2 != 1) {
      return param_1;
    }
  }
  lVar4 = *(longlong *)(pQVar6 + 0x10);
  iVar2 = *(int *)(pQVar6 + 4);
  for (pQVar7 = pQVar6 + lVar4; pQVar7 != pQVar6 + lVar4 + (longlong)iVar2 * 8; pQVar7 = pQVar7 + 8)
  {
    QString::~QString((QString *)pQVar7);
  }
  QArrayData::deallocate(pQVar6,8,8);
  return param_1;
}


/* [VA: 0x14040b0e0 | MOBILeditForensic.exe.c:662125] */
longlong FUN_14040b0e0(longlong *param_1,int param_2)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (1 < *(uint *)*param_1) {
    uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar2 == 0) {
      pQVar1 = QArrayData::allocate(8,8,0,2);
      *param_1 = (longlong)pQVar1;
    }
    else {
      FUN_14040df10(param_1,uVar2,0);
    }
  }
  return *(longlong *)(*param_1 + 0x10) + (longlong)param_2 * 8 + *param_1;
}


/* [VA: 0x14040b150 | MOBILeditForensic.exe.c:662146] */
undefined8 * FUN_14040b150(undefined8 *param_1,ulonglong param_2)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_14040b185;
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_14040b185;
  }
  QListData::dispose((Data *)*param_1);
LAB_14040b185:
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x14040b1b0 | MOBILeditForensic.exe.c:662171] */
undefined8 * FUN_14040b1b0(undefined8 *param_1,uint param_2)

{
  FUN_14040ae50(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x14040b1f0 | MOBILeditForensic.exe.c:662183] */
void FUN_14040b1f0(longlong param_1)

{
  int iVar1;
  longlong lVar2;
  longlong lVar3;
  QString *pQVar4;
  QArrayData *pQVar5;
  QString *pQVar6;
  uint uVar7;
  QString local_res8 [8];
  QArrayData *local_res10 [3];
  
  local_res10[0] = QArrayData::sharedNull();
  pQVar4 = (QString *)FUN_14040b7c0((longlong *)(param_1 + 0x30));
  if (1 < **(uint **)(param_1 + 0x30)) {
    uVar7 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
    if (uVar7 == 0) {
      pQVar5 = QArrayData::allocate(8,8,0);
      *(QArrayData **)(param_1 + 0x30) = pQVar5;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x30),uVar7,0);
    }
  }
  lVar2 = *(longlong *)(param_1 + 0x30);
  iVar1 = *(int *)(lVar2 + 4);
  lVar3 = *(longlong *)(lVar2 + 0x10);
  for (; pQVar4 != (QString *)(lVar3 + (longlong)iVar1 * 8 + lVar2); pQVar4 = pQVar4 + 8) {
    pQVar6 = (QString *)QString::QString(local_res8,pQVar4);
    FUN_14040cfe0(param_1,pQVar6,(longlong *)local_res10,0,&DAT_143665f88);
  }
  FUN_14040af60((longlong *)(param_1 + 0x30),(longlong *)local_res10);
  pQVar5 = local_res10[0];
  if (*(int *)local_res10[0] != 0) {
    if (*(int *)local_res10[0] == -1) {
      return;
    }
    LOCK();
    iVar1 = *(int *)local_res10[0];
    *(int *)local_res10[0] = *(int *)local_res10[0] + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return;
    }
  }
  pQVar6 = (QString *)
           (local_res10[0] +
           *(longlong *)(local_res10[0] + 0x10) + (longlong)*(int *)(local_res10[0] + 4) * 8);
  for (pQVar4 = (QString *)(local_res10[0] + *(longlong *)(local_res10[0] + 0x10)); pQVar4 != pQVar6
      ; pQVar4 = pQVar4 + 8) {
    QString::~QString(pQVar4);
  }
  QArrayData::deallocate(pQVar5,8,8);
  return;
}


/* [VA: 0x14040b330 | MOBILeditForensic.exe.c:662242] */
void FUN_14040b330(longlong param_1)

{
  int iVar1;
  longlong lVar2;
  longlong lVar3;
  QString *pQVar4;
  QArrayData *pQVar5;
  QString *pQVar6;
  uint uVar7;
  QString local_res8 [8];
  QArrayData *local_res10 [3];
  
  local_res10[0] = QArrayData::sharedNull();
  pQVar4 = (QString *)FUN_14040b7c0((longlong *)(param_1 + 0x28));
  if (1 < **(uint **)(param_1 + 0x28)) {
    uVar7 = *(uint *)(*(longlong *)(param_1 + 0x28) + 8) & 0x7fffffff;
    if (uVar7 == 0) {
      pQVar5 = QArrayData::allocate(8,8,0);
      *(QArrayData **)(param_1 + 0x28) = pQVar5;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x28),uVar7,0);
    }
  }
  lVar2 = *(longlong *)(param_1 + 0x28);
  iVar1 = *(int *)(lVar2 + 4);
  lVar3 = *(longlong *)(lVar2 + 0x10);
  for (; pQVar4 != (QString *)(lVar3 + (longlong)iVar1 * 8 + lVar2); pQVar4 = pQVar4 + 8) {
    pQVar6 = (QString *)QString::QString(local_res8,pQVar4);
    FUN_14040cfe0(param_1,pQVar6,(longlong *)local_res10,0,&DAT_143665f80);
  }
  FUN_14040af60((longlong *)(param_1 + 0x28),(longlong *)local_res10);
  pQVar5 = local_res10[0];
  if (*(int *)local_res10[0] != 0) {
    if (*(int *)local_res10[0] == -1) {
      return;
    }
    LOCK();
    iVar1 = *(int *)local_res10[0];
    *(int *)local_res10[0] = *(int *)local_res10[0] + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return;
    }
  }
  pQVar6 = (QString *)
           (local_res10[0] +
           *(longlong *)(local_res10[0] + 0x10) + (longlong)*(int *)(local_res10[0] + 4) * 8);
  for (pQVar4 = (QString *)(local_res10[0] + *(longlong *)(local_res10[0] + 0x10)); pQVar4 != pQVar6
      ; pQVar4 = pQVar4 + 8) {
    QString::~QString(pQVar4);
  }
  QArrayData::deallocate(pQVar5,8,8);
  return;
}


/* [VA: 0x14040b470 | MOBILeditForensic.exe.c:662301] */
ulonglong FUN_14040b470(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  longlong lVar4;
  longlong lVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  longlong lVar9;
  
  pQVar3 = *(QArrayData **)(param_1 + 0x28);
  iVar6 = *(int *)(param_1 + 0x48) + 1;
  *(int *)(param_1 + 0x48) = iVar6;
  if (iVar6 <= (int)*(uint *)(pQVar3 + 4)) {
    iVar8 = 0;
    if (0 < iVar6) {
      lVar9 = 0;
      do {
        if (1 < **(uint **)(param_1 + 0x28)) {
          uVar7 = *(uint *)(*(longlong *)(param_1 + 0x28) + 8) & 0x7fffffff;
          if (uVar7 == 0) {
            pQVar3 = QArrayData::allocate(8,8,0,2);
            *(QArrayData **)(param_1 + 0x28) = pQVar3;
          }
          else {
            FUN_1401d9f10((longlong *)(param_1 + 0x28),uVar7,0);
          }
        }
        lVar1 = *(longlong *)(param_1 + 0x28);
        lVar4 = (longlong)iVar8;
        lVar2 = *(longlong *)(lVar1 + 0x10);
        pQVar3 = *(QArrayData **)(param_1 + 0x50);
        if (1 < *(uint *)pQVar3) {
          uVar7 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
          if (uVar7 == 0) {
            pQVar3 = QArrayData::allocate(8,8,0,2);
            *(QArrayData **)(param_1 + 0x50) = pQVar3;
          }
          else {
            pQVar3 = (QArrayData *)FUN_14040df10((longlong *)(param_1 + 0x50),uVar7,0);
          }
        }
        iVar8 = iVar8 + 1;
        lVar5 = *(longlong *)(*(longlong *)(param_1 + 0x50) + 0x10) + lVar9;
        lVar9 = lVar9 + 8;
        *(longlong *)(lVar5 + *(longlong *)(param_1 + 0x50)) = lVar2 + lVar4 * 8 + lVar1;
      } while (iVar8 < *(int *)(param_1 + 0x48));
    }
    return CONCAT71((int7)((ulonglong)pQVar3 >> 8),1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}


/* [VA: 0x14040b5a0 | MOBILeditForensic.exe.c:662359] */
void FUN_14040b5a0(QListData *param_1,undefined2 *param_2)

{
  undefined2 uVar1;
  void **ppvVar2;
  undefined6 uStackX_1a;
  
  if (1 < **(uint **)param_1) {
    ppvVar2 = FUN_14040be10(param_1,0x7fffffff,1);
    *(undefined2 *)ppvVar2 = *param_2;
    return;
  }
  uVar1 = *param_2;
  ppvVar2 = QListData::append(param_1);
  *ppvVar2 = (void *)CONCAT62(uStackX_1a,uVar1);
  return;
}


/* [VA: 0x14040b600 | MOBILeditForensic.exe.c:662379] */
void FUN_14040b600(longlong *param_1,QString *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  puVar1 = (uint *)*param_1;
  uVar3 = puVar1[2] & 0x7fffffff;
  uVar5 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar3 < uVar5)) {
    if (uVar3 < uVar5) {
      uVar4 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(param_1,uVar4,-(uint)(uVar3 < uVar5) & 8);
  }
  lVar2 = *param_1;
  QString::QString((QString *)
                   (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2),param_2
                  );
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x14040b690 | MOBILeditForensic.exe.c:662410] */
void FUN_14040b690(longlong *param_1,QString *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  QString local_res8 [8];
  
  puVar1 = (uint *)*param_1;
  uVar5 = puVar1[2] & 0x7fffffff;
  uVar4 = puVar1[1] + 1;
  if ((*puVar1 < 2) && (uVar4 <= uVar5)) {
    lVar2 = *param_1;
    QString::QString((QString *)
                     (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2),
                     param_2);
  }
  else {
    QString::QString(local_res8,param_2);
    if (uVar5 < uVar4) {
      uVar3 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(param_1,uVar3,-(uint)(uVar5 < uVar4) & 8);
    lVar2 = *param_1;
    QString::QString((QString *)
                     (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2),
                     local_res8);
    QString::~QString(local_res8);
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x14040b750 | MOBILeditForensic.exe.c:662450] */
QArrayData * FUN_14040b750(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (1 < *(uint *)*param_1) {
    uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar2 == 0) {
      pQVar1 = QArrayData::allocate(8,8,0,2);
      *param_1 = (longlong)pQVar1;
      return pQVar1 + *(longlong *)(pQVar1 + 0x10);
    }
    FUN_14040df10(param_1,uVar2,0);
  }
  return (QArrayData *)(*(longlong *)(*param_1 + 0x10) + *param_1);
}


/* [VA: 0x14040b7c0 | MOBILeditForensic.exe.c:662470] */
QArrayData * FUN_14040b7c0(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (1 < *(uint *)*param_1) {
    uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar2 == 0) {
      pQVar1 = QArrayData::allocate(8,8,0,2);
      *param_1 = (longlong)pQVar1;
      return pQVar1 + *(longlong *)(pQVar1 + 0x10);
    }
    FUN_1401d9f10(param_1,uVar2,0);
  }
  return (QArrayData *)(*(longlong *)(*param_1 + 0x10) + *param_1);
}


/* [VA: 0x14040b830 | MOBILeditForensic.exe.c:662490] */
QArrayData * FUN_14040b830(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (1 < *(uint *)*param_1) {
    uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar2 == 0) {
      pQVar1 = QArrayData::allocate(4,8,0,2);
      *param_1 = (longlong)pQVar1;
      return pQVar1 + *(longlong *)(pQVar1 + 0x10);
    }
    FUN_1403c3000(param_1,uVar2,0);
  }
  return (QArrayData *)(*(longlong *)(*param_1 + 0x10) + *param_1);
}


/* [VA: 0x14040b8c0 | MOBILeditForensic.exe.c:662510] */
QMapNodeBase * FUN_14040b8c0(Color *param_1,QMapDataBase *param_2)

{
  QMapNodeBase *this;
  QMapNodeBase *pQVar1;
  
  this = FUN_14040baa0(param_2,(undefined2 *)(param_1 + 6),(QListData *)(param_1 + 8),
                       (QMapNodeBase *)0x0,false);
  QMapNodeBase::setColor(this,*param_1 & 1);
  if (*(Color **)(param_1 + 2) == (Color *)0x0) {
    *(undefined8 *)(this + 8) = 0;
  }
  else {
    pQVar1 = FUN_14040b8c0(*(Color **)(param_1 + 2),param_2);
    *(QMapNodeBase **)(this + 8) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
  }
  if (*(Color **)(param_1 + 4) != (Color *)0x0) {
    pQVar1 = FUN_14040b8c0(*(Color **)(param_1 + 4),param_2);
    *(QMapNodeBase **)(this + 0x10) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
    return this;
  }
  *(undefined8 *)(this + 0x10) = 0;
  return this;
}


/* [VA: 0x14040b990 | MOBILeditForensic.exe.c:662539] */
int FUN_14040b990(longlong param_1,int param_2,int param_3,char param_4,int param_5,int param_6)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  longlong *plVar4;
  int iVar5;
  longlong *plVar6;
  
  iVar5 = 0;
  iVar3 = iVar5;
  if (param_4 != '\0') {
    lVar1 = *(longlong *)(param_1 + 0x30);
    plVar6 = (longlong *)(*(longlong *)(lVar1 + 0x10) + lVar1);
    plVar4 = (longlong *)(*(longlong *)(lVar1 + 0x10) + (longlong)*(int *)(lVar1 + 4) * 8 + lVar1);
    iVar3 = 0;
    if (plVar6 != plVar4) {
      do {
        iVar2 = *(int *)(*plVar6 + 4) + param_2;
        iVar3 = iVar5;
        if (*(int *)(param_1 + 0x44) < iVar2) break;
        if (*(int *)(param_1 + 0x40) <= iVar2) {
          if (param_6 == 0) {
            iVar3 = 1;
          }
          else {
            iVar3 = param_5 * *(int *)(*(longlong *)(param_1 + 0x38) + 4);
          }
          iVar5 = iVar5 + iVar3;
        }
        plVar6 = plVar6 + 1;
        iVar3 = iVar5;
      } while (plVar6 != plVar4);
    }
  }
  lVar1 = *(longlong *)(param_1 + 0x28);
  if ((param_3 < *(int *)(lVar1 + 4)) &&
     (iVar5 = *(int *)(*(longlong *)(*(longlong *)(lVar1 + 0x10) + (longlong)param_3 * 8 + lVar1) +
                      4) + param_2, iVar5 <= *(int *)(param_1 + 0x44))) {
    iVar5 = FUN_14040b990(param_1,iVar5,param_3 + 1,'\x01',(param_6 + 1) * param_5,param_6 + 1);
    iVar2 = FUN_14040b990(param_1,param_2,param_3 + 1,'\0',param_5,param_6);
    iVar3 = iVar2 + iVar3 + iVar5;
  }
  return iVar3;
}


/* [VA: 0x14040baa0 | MOBILeditForensic.exe.c:662588] */
QMapNodeBase *
FUN_14040baa0(QMapDataBase *param_1,undefined2 *param_2,QListData *param_3,QMapNodeBase *param_4,
             bool param_5)

{
  QMapNodeBase *pQVar1;
  
  pQVar1 = QMapDataBase::createNode(param_1,0x28,8,param_4,param_5);
  *(undefined2 *)(pQVar1 + 0x18) = *param_2;
  FUN_14040aa10((QListData *)(pQVar1 + 0x20),param_3);
  return pQVar1;
}


/* [VA: 0x14040bb10 | MOBILeditForensic.exe.c:662603] */
void FUN_14040bb10(longlong param_1)

{
  longlong *plVar1;
  QString *pQVar2;
  QString *pQVar3;
  QArrayData *pQVar4;
  uint uVar5;
  int iVar6;
  longlong lVar7;
  
  plVar1 = (longlong *)(param_1 + 0x68);
  if (*(int *)(*(longlong *)(param_1 + 0x68) + 4) != 0) {
    pQVar2 = (QString *)FUN_14040bfc0(plVar1);
    for (pQVar3 = (QString *)FUN_14040b7c0(plVar1); pQVar3 != pQVar2; pQVar3 = pQVar3 + 8) {
      QString::~QString(pQVar3);
    }
    *(undefined4 *)(*plVar1 + 4) = 0;
  }
  iVar6 = 0;
  if (0 < *(int *)(param_1 + 0x48)) {
    lVar7 = 0;
    do {
      if (1 < **(uint **)(param_1 + 0x50)) {
        uVar5 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
        if (uVar5 == 0) {
          pQVar4 = QArrayData::allocate(8);
          *(QArrayData **)(param_1 + 0x50) = pQVar4;
        }
        else {
          FUN_14040df10((longlong *)(param_1 + 0x50),uVar5,0);
        }
      }
      FUN_14040b690(plVar1,*(QString **)
                            (*(longlong *)(*(longlong *)(param_1 + 0x50) + 0x10) + lVar7 +
                            *(longlong *)(param_1 + 0x50)));
      iVar6 = iVar6 + 1;
      lVar7 = lVar7 + 8;
    } while (iVar6 < *(int *)(param_1 + 0x48));
  }
  if (1 < *(uint *)*plVar1) {
    uVar5 = *(uint *)(*plVar1 + 8) & 0x7fffffff;
    if (uVar5 == 0) {
      pQVar4 = QArrayData::allocate(8,8,0);
      *plVar1 = (longlong)pQVar4;
    }
    else {
      FUN_1401d9f10(plVar1,uVar5,0);
    }
  }
  lVar7 = *plVar1;
  pQVar3 = (QString *)(*(longlong *)(lVar7 + 0x10) + (longlong)*(int *)(lVar7 + 4) * 8 + lVar7);
  pQVar4 = FUN_14040b7c0(plVar1);
  FUN_14040a630((QString *)pQVar4,pQVar3,(longlong)pQVar3 - (longlong)pQVar4 >> 3,0);
  return;
}


/* [VA: 0x14040bc80 | MOBILeditForensic.exe.c:662662] */
void FUN_14040bc80(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014040bc88. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,8,8);
  return;
}


/* [VA: 0x14040bcb0 | MOBILeditForensic.exe.c:662673] */
void FUN_14040bcb0(longlong param_1)

{
  int iVar1;
  int *piVar2;
  
  do {
    piVar2 = *(int **)(param_1 + 0x20);
    if (*piVar2 == 0) {
LAB_14040bcdd:
      QListData::dispose(*(Data **)(param_1 + 0x20));
    }
    else if (*piVar2 != -1) {
      LOCK();
      iVar1 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar1 == 1) goto LAB_14040bcdd;
    }
    if (*(longlong *)(param_1 + 8) != 0) {
      FUN_14040bcb0(*(longlong *)(param_1 + 8));
    }
    param_1 = *(longlong *)(param_1 + 0x10);
    if (param_1 == 0) {
      return;
    }
  } while( true );
}


/* [VA: 0x14040bd20 | MOBILeditForensic.exe.c:662704] */
void FUN_14040bd20(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (*(uint *)*param_1 < 2) {
    return;
  }
  uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
  if (uVar2 == 0) {
    pQVar1 = QArrayData::allocate(8,8,0,2);
    *param_1 = (longlong)pQVar1;
    return;
  }
  FUN_1401d9f10(param_1,uVar2,0);
  return;
}


/* [VA: 0x14040bd80 | MOBILeditForensic.exe.c:662725] */
void FUN_14040bd80(QListData *param_1,int param_2)

{
  int iVar1;
  void **ppvVar2;
  Data *pDVar3;
  void **ppvVar4;
  void **ppvVar5;
  
  ppvVar2 = QListData::begin(param_1);
  pDVar3 = QListData::detach(param_1,param_2);
  ppvVar4 = QListData::end(param_1);
  ppvVar5 = QListData::begin(param_1);
  FUN_14040d6b0(param_1,(undefined2 *)ppvVar5,(undefined2 *)ppvVar4,(longlong)ppvVar2);
  if (*(int *)pDVar3 != 0) {
    if (*(int *)pDVar3 == -1) {
      return;
    }
    LOCK();
    iVar1 = *(int *)pDVar3;
    *(int *)pDVar3 = *(int *)pDVar3 + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return;
    }
  }
  QListData::dispose(pDVar3);
  return;
}


/* [VA: 0x14040be10 | MOBILeditForensic.exe.c:662757] */
void ** FUN_14040be10(QListData *param_1,int param_2,int param_3)

{
  int iVar1;
  void **ppvVar2;
  Data *pDVar3;
  void **ppvVar4;
  void **ppvVar5;
  longlong lVar6;
  int local_res10 [4];
  Data *local_res20;
  
  local_res10[0] = param_2;
  ppvVar2 = QListData::begin(param_1);
  pDVar3 = QListData::detach_grow(param_1,local_res10,param_3);
  local_res20 = pDVar3;
  ppvVar4 = QListData::begin(param_1);
  lVar6 = (longlong)local_res10[0];
  ppvVar5 = QListData::begin(param_1);
  FUN_14040d6b0(param_1,(undefined2 *)ppvVar5,(undefined2 *)(ppvVar4 + lVar6),(longlong)ppvVar2);
  lVar6 = (longlong)local_res10[0];
  ppvVar4 = QListData::end(param_1);
  ppvVar5 = QListData::begin(param_1);
  FUN_14040d6b0(param_1,(undefined2 *)(ppvVar5 + (longlong)local_res10[0] + (longlong)param_3),
                (undefined2 *)ppvVar4,(longlong)(ppvVar2 + lVar6));
  if (*(int *)pDVar3 != 0) {
    if (*(int *)pDVar3 == -1) goto LAB_14040bed4;
    LOCK();
    iVar1 = *(int *)pDVar3;
    *(int *)pDVar3 = *(int *)pDVar3 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_14040bed4;
  }
  QListData::dispose(pDVar3);
LAB_14040bed4:
  ppvVar2 = QListData::begin(param_1);
  return ppvVar2 + local_res10[0];
}


/* [VA: 0x14040bf00 | MOBILeditForensic.exe.c:662798] */
void FUN_14040bf00(longlong param_1)

{
  longlong lVar1;
  
  while( true ) {
    lVar1 = *(longlong *)(param_1 + 8);
    if (lVar1 != 0) {
      FUN_14040b150((undefined8 *)(lVar1 + 0x20),0);
      FUN_14040bf00(lVar1);
    }
    param_1 = *(longlong *)(param_1 + 0x10);
    if (param_1 == 0) break;
    FUN_14040b150((undefined8 *)(param_1 + 0x20),0);
  }
  return;
}


/* [VA: 0x14040bf60 | MOBILeditForensic.exe.c:662818] */
longlong FUN_14040bf60(longlong *param_1)

{
  longlong lVar1;
  QArrayData *pQVar2;
  uint uVar3;
  
  if (1 < *(uint *)*param_1) {
    uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar3 == 0) {
      pQVar2 = QArrayData::allocate(8,8,0,2);
      *param_1 = (longlong)pQVar2;
    }
    else {
      FUN_14040df10(param_1,uVar3,0);
    }
  }
  lVar1 = *param_1;
  return *(longlong *)(lVar1 + 0x10) + (longlong)*(int *)(lVar1 + 4) * 8 + lVar1;
}


/* [VA: 0x14040bfc0 | MOBILeditForensic.exe.c:662841] */
longlong FUN_14040bfc0(longlong *param_1)

{
  longlong lVar1;
  QArrayData *pQVar2;
  uint uVar3;
  
  if (1 < *(uint *)*param_1) {
    uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar3 == 0) {
      pQVar2 = QArrayData::allocate(8,8,0,2);
      *param_1 = (longlong)pQVar2;
    }
    else {
      FUN_1401d9f10(param_1,uVar3,0);
    }
  }
  lVar1 = *param_1;
  return *(longlong *)(lVar1 + 0x10) + (longlong)*(int *)(lVar1 + 4) * 8 + lVar1;
}


/* [VA: 0x14040c020 | MOBILeditForensic.exe.c:662864] */
longlong FUN_14040c020(longlong *param_1,longlong param_2,longlong param_3)

{
  longlong lVar1;
  longlong lVar2;
  QString *this;
  longlong lVar3;
  longlong lVar4;
  QString *_Dst;
  
  lVar3 = param_3 - param_2 >> 3;
  if (lVar3 == 0) {
    return param_2;
  }
  lVar2 = *param_1;
  lVar4 = (param_2 - *(longlong *)(lVar2 + 0x10)) - lVar2 >> 3;
  lVar1 = lVar4 * 8;
  if ((*(uint *)(lVar2 + 8) & 0x7fffffff) != 0) {
    FUN_14040bd20(param_1);
    _Dst = (QString *)(*(longlong *)(*param_1 + 0x10) + lVar1 + *param_1);
    for (this = _Dst; this != _Dst + lVar3 * 8; this = this + 8) {
      QString::~QString(this);
    }
    memmove(_Dst,_Dst + lVar3 * 8,((*(int *)(*param_1 + 4) - lVar4) - lVar3) * 8);
    *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) - (int)lVar3;
  }
  return *(longlong *)(*param_1 + 0x10) + lVar1 + *param_1;
}


/* [VA: 0x14040c160 | MOBILeditForensic.exe.c:662895] */
longlong FUN_14040c160(longlong param_1)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  longlong *plVar5;
  longlong *plVar6;
  
  lVar1 = *(longlong *)(param_1 + 0x30);
  iVar4 = 0;
  plVar5 = (longlong *)(*(longlong *)(lVar1 + 0x10) + lVar1);
  plVar6 = (longlong *)(*(longlong *)(lVar1 + 0x10) + (longlong)*(int *)(lVar1 + 4) * 8 + lVar1);
  if (plVar5 != plVar6) {
    do {
      lVar1 = *plVar5;
      if (*(int *)(param_1 + 0x44) < *(int *)(lVar1 + 4)) break;
      plVar5 = plVar5 + 1;
      iVar2 = iVar4 + 1;
      if (*(int *)(lVar1 + 4) < *(int *)(param_1 + 0x40)) {
        iVar2 = iVar4;
      }
      iVar4 = iVar2;
    } while (plVar5 != plVar6);
  }
  lVar1 = *(longlong *)(param_1 + 0x28);
  if ((0 < *(int *)(lVar1 + 4)) &&
     (iVar2 = *(int *)(*(longlong *)(*(longlong *)(lVar1 + 0x10) + lVar1) + 4),
     iVar2 <= *(int *)(param_1 + 0x44))) {
    iVar2 = FUN_14040b990(param_1,iVar2,1,'\x01',1,1);
    iVar3 = FUN_14040b990(param_1,0,1,'\0',1,0);
    return (longlong)(iVar3 + iVar4 + iVar2);
  }
  return (longlong)iVar4;
}


/* [VA: 0x14040c230 | MOBILeditForensic.exe.c:662934] */
QString * FUN_14040c230(longlong param_1,QString *param_2)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  longlong lVar5;
  longlong lVar6;
  QString *this;
  bool bVar7;
  QArrayData *pQVar8;
  QString *pQVar9;
  QCharRef *pQVar10;
  undefined2 *puVar11;
  uint uVar12;
  QString *pQVar13;
  QString *pQVar14;
  QString *this_00;
  QString local_res18 [8];
  QString local_res20 [8];
  undefined4 uVar15;
  QString local_70 [8];
  QString local_68 [8];
  undefined1 local_60 [16];
  undefined1 local_50 [24];
  
  QString::QString(param_2);
  uVar15 = 1;
LAB_14040c270:
  QString::operator=(param_2,(char *)&PTR_143021428);
  if (1 < **(uint **)(param_1 + 0x68)) {
    uVar12 = *(uint *)(*(longlong *)(param_1 + 0x68) + 8) & 0x7fffffff;
    if (uVar12 == 0) {
      pQVar8 = QArrayData::allocate(8,8,0,2,uVar15);
      *(QArrayData **)(param_1 + 0x68) = pQVar8;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x68),uVar12,0);
    }
  }
  puVar4 = *(uint **)(param_1 + 0x68);
  pQVar14 = (QString *)(*(longlong *)(puVar4 + 4) + (longlong)puVar4);
  if (1 < *puVar4) {
    uVar12 = *(uint *)(*(longlong *)(param_1 + 0x68) + 8) & 0x7fffffff;
    if (uVar12 == 0) {
      pQVar8 = QArrayData::allocate(8,8,0,2,uVar15);
      *(QArrayData **)(param_1 + 0x68) = pQVar8;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x68),uVar12,0);
    }
  }
  lVar5 = *(longlong *)(param_1 + 0x68);
  iVar2 = *(int *)(lVar5 + 4);
  lVar6 = *(longlong *)(lVar5 + 0x10);
  for (; pQVar14 != (QString *)(lVar6 + (longlong)iVar2 * 8 + lVar5); pQVar14 = pQVar14 + 8) {
    QString::QString(local_res18);
    iVar3 = **(int **)(param_1 + 0x60);
    pQVar9 = pQVar14;
    if (iVar3 == 0) {
LAB_14040c442:
      QString::append(param_2,pQVar9);
    }
    else if (iVar3 == 1) {
      pQVar9 = (QString *)QString::toLower(pQVar14);
      QString::append(param_2,pQVar9);
      QString::~QString(local_68);
    }
    else {
      if (iVar3 == 2) {
        pQVar9 = (QString *)QString::toLower(pQVar14);
        QString::operator=(local_res18,pQVar9);
        QString::~QString(local_70);
        pQVar10 = (QCharRef *)QString::operator[](local_res18,(int)local_60);
        puVar11 = (undefined2 *)QCharRef::toUpper(pQVar10);
        uVar1 = *puVar11;
        pQVar10 = (QCharRef *)QString::operator[](local_res18,(int)local_50);
        QCharRef::operator=(pQVar10,uVar1);
        pQVar9 = local_res18;
        goto LAB_14040c442;
      }
      if (iVar3 == 3) {
        pQVar9 = (QString *)QString::toUpper(pQVar14);
        QString::append(param_2,pQVar9);
        QString::~QString(local_res20);
      }
    }
    QString::~QString(local_res18);
  }
  QString::append(param_2,*(QString **)(param_1 + 0x58));
  if (*(int *)(param_1 + 0x48) == 0) {
LAB_14040c4ef:
    *(longlong *)(param_1 + 0x58) = *(longlong *)(param_1 + 0x58) + 8;
    if (1 < **(uint **)(param_1 + 0x30)) {
      uVar12 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
      if (uVar12 == 0) {
        pQVar8 = QArrayData::allocate(8,8,0,2);
        *(QArrayData **)(param_1 + 0x30) = pQVar8;
      }
      else {
        FUN_1401d9f10((longlong *)(param_1 + 0x30),uVar12,0);
      }
    }
    lVar5 = *(longlong *)(param_1 + 0x30);
    if (*(longlong *)(param_1 + 0x58) !=
        *(longlong *)(lVar5 + 0x10) + (longlong)*(int *)(lVar5 + 4) * 8 + lVar5) goto LAB_14040c6cb;
    pQVar8 = FUN_14040b7c0((longlong *)(param_1 + 0x30));
    *(QArrayData **)(param_1 + 0x58) = pQVar8;
    if (*(int *)(param_1 + 0x48) != 0) {
      if (1 < **(uint **)(param_1 + 0x68)) {
        uVar12 = *(uint *)(*(longlong *)(param_1 + 0x68) + 8) & 0x7fffffff;
        if (uVar12 == 0) {
          pQVar8 = QArrayData::allocate(8,8,0,2);
          *(QArrayData **)(param_1 + 0x68) = pQVar8;
        }
        else {
          FUN_1401d9f10((longlong *)(param_1 + 0x68),uVar12,0);
        }
      }
      puVar4 = *(uint **)(param_1 + 0x68);
      pQVar14 = (QString *)
                (*(longlong *)(puVar4 + 4) + (longlong)(int)puVar4[1] * 8 + (longlong)puVar4);
      if (1 < *puVar4) {
        uVar12 = *(uint *)(*(longlong *)(param_1 + 0x68) + 8) & 0x7fffffff;
        if (uVar12 == 0) {
          pQVar8 = QArrayData::allocate(8,8,0,2);
          *(QArrayData **)(param_1 + 0x68) = pQVar8;
        }
        else {
          FUN_1401d9f10((longlong *)(param_1 + 0x68),uVar12,0);
        }
      }
      pQVar9 = (QString *)
               (*(longlong *)(*(longlong *)(param_1 + 0x68) + 0x10) + *(longlong *)(param_1 + 0x68))
      ;
      if ((pQVar9 != pQVar14) && (this_00 = pQVar14 + -8, pQVar9 != this_00)) {
        bVar7 = operator<(pQVar14 + -0x10,this_00);
        this = pQVar14 + -0x10;
        while (pQVar13 = pQVar14, !bVar7) {
          if (this == pQVar9) goto LAB_14040c6a5;
          bVar7 = operator<(this + -8,this);
          this_00 = this;
          this = this + -8;
        }
        do {
          pQVar13 = pQVar13 + -8;
          bVar7 = operator<(this,pQVar13);
        } while (!bVar7);
        QString::swap(this,pQVar13);
        if (this_00 != pQVar14) {
          do {
            pQVar14 = pQVar14 + -8;
            if (this_00 == pQVar14) break;
            QString::swap(this_00,pQVar14);
            this_00 = this_00 + 8;
          } while (this_00 != pQVar14);
        }
        goto LAB_14040c6cb;
      }
    }
    goto LAB_14040c6c3;
  }
  *(longlong *)(param_1 + 0x60) = *(longlong *)(param_1 + 0x60) + 4;
  if (1 < **(uint **)(param_1 + 0x38)) {
    uVar12 = *(uint *)(*(longlong *)(param_1 + 0x38) + 8) & 0x7fffffff;
    if (uVar12 == 0) {
      pQVar8 = QArrayData::allocate(4,8,0,2);
      *(QArrayData **)(param_1 + 0x38) = pQVar8;
    }
    else {
      FUN_1403c3000((longlong *)(param_1 + 0x38),uVar12,0);
    }
  }
  lVar5 = *(longlong *)(param_1 + 0x38);
  if (*(longlong *)(param_1 + 0x60) ==
      *(longlong *)(lVar5 + 0x10) + (longlong)*(int *)(lVar5 + 4) * 4 + lVar5) {
    pQVar8 = FUN_14040b830((longlong *)(param_1 + 0x38));
    *(QArrayData **)(param_1 + 0x60) = pQVar8;
    goto LAB_14040c4ef;
  }
  goto LAB_14040c6cb;
  while( true ) {
    QString::swap(pQVar9,pQVar14);
    pQVar9 = pQVar9 + 8;
    if (pQVar9 == pQVar14) break;
LAB_14040c6a5:
    pQVar14 = pQVar14 + -8;
    if (pQVar9 == pQVar14) break;
  }
LAB_14040c6c3:
  FUN_14040d4c0(param_1);
LAB_14040c6cb:
  if ((*(int *)(param_1 + 0x40) <= *(int *)(*(longlong *)param_2 + 4)) &&
     (*(int *)(*(longlong *)param_2 + 4) <= *(int *)(param_1 + 0x44))) {
    return param_2;
  }
  goto LAB_14040c270;
}



// WARNING: Type propagation algorithm not settling


/* [VA: 0x14040c700 | MOBILeditForensic.exe.c:663138] */
ulonglong FUN_14040c700(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  longlong lVar3;
  longlong lVar4;
  bool bVar5;
  int iVar6;
  ulonglong extraout_RAX;
  ulonglong uVar7;
  QString *pQVar8;
  QArrayData *pQVar9;
  QString *pQVar10;
  void *_Dst;
  longlong lVar11;
  undefined8 extraout_RAX_00;
  uint uVar12;
  uint uVar13;
  uint *puVar14;
  QString *this;
  undefined4 uVar15;
  uint uVar16;
  QString *pQVar17;
  QTypedArrayData<> *local_res8;
  QArrayData *local_res10;
  QTypedArrayData<> *local_res18;
  longlong local_res20;
  QTextStream local_78 [16];
  QFile local_68 [16];
  QTextStream local_58 [24];
  
  bVar5 = QString::operator!=((QString *)(param_1 + 0x20),(char *)&PTR_143021428);
  if (bVar5) {
    QFile::QFile(local_68,(QString *)(param_1 + 0x20));
    bVar5 = QFile::open(local_68,1);
    if (!bVar5) {
      QFile::~QFile(local_68);
      uVar7 = extraout_RAX;
      goto LAB_14040c75c;
    }
    QTextStream::QTextStream(local_78,(QIODevice *)local_68);
    pQVar8 = (QString *)QTextStream::readAll(local_78);
    QString::operator=((QString *)(param_1 + 0x18),pQVar8);
    QString::~QString((QString *)&local_res8);
    QTextStream::~QTextStream(local_78);
    QFile::~QFile(local_68);
  }
  uVar7 = *(ulonglong *)(param_1 + 0x18);
  if (*(int *)(uVar7 + 4) == 0) {
LAB_14040c75c:
    return uVar7 & 0xffffffffffffff00;
  }
  QTextStream::QTextStream(local_58,(ulonglong *)(param_1 + 0x18));
  bVar5 = QTextStream::atEnd(local_58);
  while (!bVar5) {
    QTextStream::readLine(local_58,(__int64)&local_res10);
    if (*(int *)(local_res10 + 4) != 0) {
      local_res18 = QString::fromAscii_helper("dd.MM.yyyy",10);
      QDate::fromString((QString *)&local_res20,(QString *)&local_res10);
      QString::~QString((QString *)&local_res18);
      if (local_res20 + 0xb69eeff91fU < 0x16d3e147974) {
        FUN_14040dae0(param_1,local_res20);
      }
      else {
        iVar6 = QString::toInt((QString *)&local_res10,(bool *)&local_res8,10);
        if (local_res8._0_1_ == (QString)0x0) {
          pQVar8 = (QString *)QString::trimmed((QString *)&local_res10);
          FUN_14040de80((longlong *)(param_1 + 0x28),pQVar8);
          pQVar8 = (QString *)local_68;
        }
        else {
          pQVar8 = (QString *)QString::number((int)local_78,iVar6);
          FUN_14040de80((longlong *)(param_1 + 0x30),pQVar8);
          pQVar8 = (QString *)local_78;
        }
        QString::~QString(pQVar8);
      }
    }
    QString::~QString((QString *)&local_res10);
    bVar5 = QTextStream::atEnd(local_58);
  }
  if (*(char *)(param_1 + 0x70) != '\0') {
    local_res10 = QArrayData::sharedNull();
    pQVar8 = (QString *)FUN_14040b7c0((longlong *)(param_1 + 0x28));
    if (1 < **(uint **)(param_1 + 0x28)) {
      uVar12 = *(uint *)(*(longlong *)(param_1 + 0x28) + 8) & 0x7fffffff;
      if (uVar12 == 0) {
        pQVar9 = QArrayData::allocate(8,8,0);
        *(QArrayData **)(param_1 + 0x28) = pQVar9;
      }
      else {
        FUN_1401d9f10((longlong *)(param_1 + 0x28),uVar12,0);
      }
    }
    lVar11 = *(longlong *)(param_1 + 0x28);
    iVar6 = *(int *)(lVar11 + 4);
    lVar3 = *(longlong *)(lVar11 + 0x10);
    for (; pQVar8 != (QString *)(lVar3 + (longlong)iVar6 * 8 + lVar11); pQVar8 = pQVar8 + 8) {
      pQVar10 = (QString *)QString::QString((QString *)&local_res8,pQVar8);
      FUN_14040cfe0(param_1,pQVar10,(longlong *)&local_res10,0,&DAT_143665f80);
    }
    FUN_14040af60((longlong *)(param_1 + 0x28),(longlong *)&local_res10);
    pQVar9 = local_res10;
    if (*(int *)local_res10 == 0) {
LAB_14040c9cb:
      pQVar10 = (QString *)
                (local_res10 +
                *(longlong *)(local_res10 + 0x10) + (longlong)*(int *)(local_res10 + 4) * 8);
      for (pQVar8 = (QString *)(local_res10 + *(longlong *)(local_res10 + 0x10)); pQVar8 != pQVar10;
          pQVar8 = pQVar8 + 8) {
        QString::~QString(pQVar8);
      }
      QArrayData::deallocate(pQVar9,8,8);
    }
    else if (*(int *)local_res10 != -1) {
      LOCK();
      iVar6 = *(int *)local_res10;
      *(int *)local_res10 = *(int *)local_res10 + -1;
      UNLOCK();
      if (iVar6 == 1) goto LAB_14040c9cb;
    }
  }
  pQVar8 = (QString *)FUN_14040bfc0((longlong *)(param_1 + 0x28));
  pQVar9 = FUN_14040b7c0((longlong *)(param_1 + 0x28));
  FUN_14040a2c0((QString *)pQVar9,pQVar8,(longlong)pQVar8 - (longlong)pQVar9 >> 3,&LAB_14040b8a0);
  *(undefined4 *)(param_1 + 0x48) = 0;
  uVar12 = *(uint *)(*(longlong *)(param_1 + 0x28) + 4);
  puVar14 = *(uint **)(param_1 + 0x50);
  if (uVar12 == puVar14[1]) {
    if (1 < *puVar14) {
      uVar12 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
      if (uVar12 == 0) {
        pQVar9 = QArrayData::allocate(8,8,0,2);
        *(QArrayData **)(param_1 + 0x50) = pQVar9;
      }
      else {
        FUN_14040df10((longlong *)(param_1 + 0x50),uVar12,0);
      }
    }
  }
  else {
    if ((int)(puVar14[2] & 0x7fffffff) < (int)uVar12) {
LAB_14040cab6:
      uVar15 = 0;
      uVar16 = puVar14[2] & 0x7fffffff;
      if ((int)(puVar14[2] & 0x7fffffff) < (int)uVar12) {
        uVar15 = 8;
        uVar16 = uVar12;
      }
      FUN_14040df10((longlong *)(param_1 + 0x50),uVar16,uVar15);
    }
    else if (1 < *puVar14) {
      puVar14 = *(uint **)(param_1 + 0x50);
      goto LAB_14040cab6;
    }
    if ((int)uVar12 < *(int *)(*(longlong *)(param_1 + 0x50) + 4)) {
      FUN_14040bf60((longlong *)(param_1 + 0x50));
      FUN_14040b750((longlong *)(param_1 + 0x50));
    }
    else {
      pQVar9 = FUN_14040b750((longlong *)(param_1 + 0x50));
      _Dst = (void *)FUN_14040bf60((longlong *)(param_1 + 0x50));
      memset(_Dst,0,(ulonglong)(pQVar9 + ((longlong)(int)uVar12 * 8 - (longlong)_Dst)) &
                    0xfffffffffffffff8);
    }
    *(uint *)(*(longlong *)(param_1 + 0x50) + 4) = uVar12;
  }
  pQVar9 = FUN_14040b830((longlong *)(param_1 + 0x38));
  *(QArrayData **)(param_1 + 0x60) = pQVar9;
  local_res8 = QString::fromAscii_helper((char *)&PTR_143021428,0);
  puVar14 = *(uint **)(param_1 + 0x30);
  uVar12 = puVar14[2] & 0x7fffffff;
  uVar16 = puVar14[1] + 1;
  if ((1 < *puVar14) || (uVar12 < uVar16)) {
    if (uVar12 < uVar16) {
      uVar13 = *(int *)(*(longlong *)(param_1 + 0x30) + 4) + 1;
    }
    else {
      uVar13 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
    }
    FUN_1401d9f10((longlong *)(param_1 + 0x30),uVar13,-(uint)(uVar12 < uVar16) & 8);
  }
  plVar1 = (longlong *)(param_1 + 0x30);
  lVar11 = *plVar1;
  QString::QString((QString *)
                   (*(longlong *)(lVar11 + 0x10) + (longlong)*(int *)(lVar11 + 4) * 8 + lVar11),
                   (QString *)&local_res8);
  piVar2 = (int *)(*(longlong *)(param_1 + 0x30) + 4);
  *piVar2 = *piVar2 + 1;
  QString::~QString((QString *)&local_res8);
  FUN_14040d700(param_1);
  if (1 < **(uint **)(param_1 + 0x30)) {
    uVar12 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
    if (uVar12 == 0) {
      pQVar9 = QArrayData::allocate(8,8,0);
      *(QArrayData **)(param_1 + 0x30) = pQVar9;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x30),uVar12,0);
    }
  }
  lVar11 = *(longlong *)(param_1 + 0x30);
  pQVar8 = (QString *)(*(longlong *)(lVar11 + 0x10) + (longlong)*(int *)(lVar11 + 4) * 8 + lVar11);
  pQVar9 = FUN_14040b7c0((longlong *)(param_1 + 0x30));
  FUN_14040a630((QString *)pQVar9,pQVar8,(longlong)pQVar8 - (longlong)pQVar9 >> 3,0);
  lVar11 = FUN_14040bfc0(plVar1);
  pQVar8 = (QString *)FUN_14040bfc0(plVar1);
  pQVar10 = (QString *)FUN_14040b7c0(plVar1);
  if (pQVar10 != pQVar8) {
    pQVar17 = pQVar10 + 8;
    do {
      this = pQVar10;
      pQVar10 = pQVar17;
      if (pQVar10 == pQVar8) goto LAB_14040cccd;
      pQVar17 = pQVar10 + 8;
      bVar5 = operator==(this,pQVar10);
    } while (!bVar5);
    for (; pQVar17 != pQVar8; pQVar17 = pQVar17 + 8) {
      bVar5 = operator==(this,pQVar17);
      if (!bVar5) {
        this = this + 8;
        QString::operator=(this,pQVar17);
      }
    }
    pQVar8 = this + 8;
  }
LAB_14040cccd:
  lVar11 = lVar11 - (longlong)pQVar8 >> 3;
  if (lVar11 != 0) {
    lVar3 = *plVar1;
    lVar4 = *(longlong *)(lVar3 + 0x10);
    if ((*(uint *)(lVar3 + 8) & 0x7fffffff) != 0) {
      FUN_14040bd20(plVar1);
      pQVar17 = (QString *)
                (*(longlong *)(*plVar1 + 0x10) + ((longlong)(pQVar8 + (-lVar3 - lVar4)) >> 3) * 8 +
                *plVar1);
      for (pQVar10 = pQVar17; pQVar10 != pQVar17 + lVar11 * 8; pQVar10 = pQVar10 + 8) {
        QString::~QString(pQVar10);
      }
      memmove(pQVar17,pQVar17 + lVar11 * 8,
              (((longlong)*(int *)(*plVar1 + 4) - ((longlong)(pQVar8 + (-lVar3 - lVar4)) >> 3)) -
              lVar11) * 8);
      *(int *)(*plVar1 + 4) = *(int *)(*plVar1 + 4) - (int)lVar11;
    }
  }
  if (*(char *)(param_1 + 0x71) == '\0') goto LAB_14040ce83;
  local_res10 = QArrayData::sharedNull();
  pQVar8 = (QString *)FUN_14040b7c0((longlong *)(param_1 + 0x30));
  if (1 < **(uint **)(param_1 + 0x30)) {
    uVar12 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
    if (uVar12 == 0) {
      pQVar9 = QArrayData::allocate(8);
      *(QArrayData **)(param_1 + 0x30) = pQVar9;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x30),uVar12,0);
    }
  }
  lVar11 = *(longlong *)(param_1 + 0x30);
  iVar6 = *(int *)(lVar11 + 4);
  lVar3 = *(longlong *)(lVar11 + 0x10);
  for (; pQVar8 != (QString *)(lVar3 + (longlong)iVar6 * 8 + lVar11); pQVar8 = pQVar8 + 8) {
    pQVar10 = (QString *)QString::QString((QString *)&local_res8,pQVar8);
    FUN_14040cfe0(param_1,pQVar10,(longlong *)&local_res10,0,&DAT_143665f88);
  }
  FUN_14040af60((longlong *)(param_1 + 0x30),(longlong *)&local_res10);
  pQVar9 = local_res10;
  if (*(int *)local_res10 != 0) {
    if (*(int *)local_res10 == -1) goto LAB_14040ce83;
    LOCK();
    iVar6 = *(int *)local_res10;
    *(int *)local_res10 = *(int *)local_res10 + -1;
    UNLOCK();
    if (iVar6 != 1) goto LAB_14040ce83;
  }
  pQVar10 = (QString *)
            (local_res10 +
            *(longlong *)(local_res10 + 0x10) + (longlong)*(int *)(local_res10 + 4) * 8);
  for (pQVar8 = (QString *)(local_res10 + *(longlong *)(local_res10 + 0x10)); pQVar8 != pQVar10;
      pQVar8 = pQVar8 + 8) {
    QString::~QString(pQVar8);
  }
  QArrayData::deallocate(pQVar9,8,8);
LAB_14040ce83:
  pQVar8 = (QString *)FUN_14040bfc0((longlong *)(param_1 + 0x30));
  if (1 < **(uint **)(param_1 + 0x30)) {
    uVar12 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
    if (uVar12 == 0) {
      pQVar9 = QArrayData::allocate(8,8,0,2);
      *(QArrayData **)(param_1 + 0x30) = pQVar9;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x30),uVar12,0);
    }
  }
  pQVar10 = (QString *)
            (*(longlong *)(param_1 + 0x30) + *(longlong *)(*(longlong *)(param_1 + 0x30) + 0x10));
  FUN_14040a2c0(pQVar10,pQVar8,(longlong)pQVar8 - (longlong)pQVar10 >> 3,&LAB_14040b8a0);
  pQVar9 = FUN_14040b7c0((longlong *)(param_1 + 0x30));
  *(QArrayData **)(param_1 + 0x58) = pQVar9;
  QTextStream::~QTextStream(local_58);
  return CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
}


/* [VA: 0x14040cf20 | MOBILeditForensic.exe.c:663445] */
undefined4 FUN_14040cf20(longlong param_1)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  longlong lVar4;
  undefined8 *puVar5;
  longlong lVar6;
  int iVar7;
  longlong lVar8;
  longlong lVar9;
  
  lVar3 = (longlong)*(int *)(param_1 + 0x48);
  iVar2 = 0;
  iVar7 = 0;
  iVar1 = 0;
  lVar4 = 0;
  if (lVar3 < 2) {
    iVar1 = 0;
    if (lVar3 < 1) goto LAB_14040cfb0;
    lVar8 = *(longlong *)(param_1 + 0x50);
    lVar9 = *(longlong *)(lVar8 + 0x10);
  }
  else {
    lVar8 = *(longlong *)(param_1 + 0x50);
    lVar6 = (lVar3 - 2U >> 1) + 1;
    lVar9 = *(longlong *)(lVar8 + 0x10);
    lVar4 = lVar6 * 2;
    puVar5 = (undefined8 *)(lVar9 + lVar8);
    iVar2 = 0;
    iVar7 = 0;
    do {
      iVar2 = iVar2 + *(int *)(*(longlong *)*puVar5 + 4);
      iVar7 = iVar7 + *(int *)(*(longlong *)puVar5[1] + 4);
      lVar6 = lVar6 + -1;
      puVar5 = puVar5 + 2;
    } while (lVar6 != 0);
    if (lVar3 <= lVar4) goto LAB_14040cfb0;
  }
  iVar1 = *(int *)(**(longlong **)(lVar9 + lVar4 * 8 + lVar8) + 4);
LAB_14040cfb0:
  iVar1 = iVar7 + iVar2 + iVar1;
  return CONCAT31((int3)((uint)iVar1 >> 8),*(int *)(param_1 + 0x44) < iVar1);
}


/* [VA: 0x14040cfe0 | MOBILeditForensic.exe.c:663493] */
void FUN_14040cfe0(undefined8 param_1,QString *param_2,longlong *param_3,int param_4,
                  longlong *param_5)

{
  int iVar1;
  undefined2 uVar2;
  QString *pQVar3;
  QCharRef *pQVar4;
  ushort *puVar5;
  void **ppvVar6;
  void **ppvVar7;
  longlong lVar8;
  longlong lVar9;
  QListData *pQVar10;
  longlong lVar11;
  QString local_70 [8];
  Data *local_68;
  Data *local_60;
  undefined1 local_58 [16];
  undefined1 local_48 [16];
  
  lVar11 = 0;
  if (param_4 == *(int *)(*(longlong *)param_2 + 4)) {
    FUN_14040b690(param_3,param_2);
    goto LAB_14040d1b9;
  }
  pQVar3 = (QString *)QString::QString((QString *)&local_60,param_2);
  FUN_14040cfe0(param_1,pQVar3,param_3,param_4 + 1,param_5);
  pQVar4 = (QCharRef *)QString::operator[](param_2,(int)local_58);
  puVar5 = (ushort *)QCharRef::toLower(pQVar4);
  local_60 = (Data *)shared_null_exref;
  if (*(longlong *)(*param_5 + 0x10) == 0) {
LAB_14040d0b7:
    pQVar10 = (QListData *)&local_60;
  }
  else {
    lVar8 = *(longlong *)(*param_5 + 0x10);
    do {
      if (*(ushort *)(lVar8 + 0x18) < *puVar5) {
        lVar9 = *(longlong *)(lVar8 + 0x10);
      }
      else {
        lVar9 = *(longlong *)(lVar8 + 8);
        lVar11 = lVar8;
      }
      lVar8 = lVar9;
    } while (lVar9 != 0);
    if ((lVar11 == 0) ||
       (pQVar10 = (QListData *)(lVar11 + 0x20), *puVar5 < *(ushort *)(lVar11 + 0x18)))
    goto LAB_14040d0b7;
  }
  FUN_14040aa10((QListData *)&local_68,pQVar10);
  if (*(int *)local_60 == 0) {
LAB_14040d0ed:
    QListData::dispose(local_60);
  }
  else if (*(int *)local_60 != -1) {
    LOCK();
    iVar1 = *(int *)local_60;
    *(int *)local_60 = *(int *)local_60 + -1;
    UNLOCK();
    if (iVar1 == 1) goto LAB_14040d0ed;
  }
  ppvVar6 = QListData::begin((QListData *)&local_68);
  ppvVar7 = QListData::end((QListData *)&local_68);
  for (; ppvVar6 != ppvVar7; ppvVar6 = ppvVar6 + 1) {
    uVar2 = *(undefined2 *)ppvVar6;
    QString::QString((QString *)&local_60,param_2);
    pQVar4 = (QCharRef *)QString::operator[]((QString *)&local_60,(int)local_48);
    QCharRef::operator=(pQVar4,uVar2);
    pQVar3 = (QString *)QString::QString(local_70,(QString *)&local_60);
    FUN_14040cfe0(param_1,pQVar3,param_3,param_4 + 1,param_5);
    QString::~QString((QString *)&local_60);
  }
  if (*(int *)local_68 != 0) {
    if (*(int *)local_68 == -1) goto LAB_14040d1b9;
    LOCK();
    iVar1 = *(int *)local_68;
    *(int *)local_68 = *(int *)local_68 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_14040d1b9;
  }
  QListData::dispose(local_68);
LAB_14040d1b9:
                    // WARNING: Could not recover jumptable at 0x00014040d1d3. Too many branches
                    // WARNING: Treating indirect jump as call
  QString::~QString(param_2);
  return;
}


/* [VA: 0x14040d1e0 | MOBILeditForensic.exe.c:663585] */
ulonglong FUN_14040d1e0(longlong param_1,int param_2)

{
  longlong *plVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  uint *puVar7;
  QArrayData *pQVar8;
  ulonglong uVar9;
  uint uVar10;
  
  iVar2 = *(int *)(param_1 + 0x48);
  if (1 < **(uint **)(param_1 + 0x50)) {
    uVar10 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
    if (uVar10 == 0) {
      pQVar8 = QArrayData::allocate(8,8,0,2);
      *(QArrayData **)(param_1 + 0x50) = pQVar8;
    }
    else {
      FUN_14040df10((longlong *)(param_1 + 0x50),uVar10,0);
    }
  }
  plVar1 = (longlong *)
           (*(longlong *)(*(longlong *)(param_1 + 0x50) + 0x10) + (longlong)(iVar2 - param_2) * 8 +
            -8 + *(longlong *)(param_1 + 0x50));
  *plVar1 = *plVar1 + 8;
  iVar2 = *(int *)(param_1 + 0x48);
  if (1 < **(uint **)(param_1 + 0x50)) {
    uVar10 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
    if (uVar10 == 0) {
      pQVar8 = QArrayData::allocate(8,8,0,2);
      *(QArrayData **)(param_1 + 0x50) = pQVar8;
    }
    else {
      FUN_14040df10((longlong *)(param_1 + 0x50),uVar10,0);
    }
  }
  lVar4 = *(longlong *)(param_1 + 0x50);
  lVar5 = *(longlong *)(lVar4 + 0x10);
  if (1 < **(uint **)(param_1 + 0x28)) {
    uVar10 = *(uint *)(*(longlong *)(param_1 + 0x28) + 8) & 0x7fffffff;
    if (uVar10 == 0) {
      pQVar8 = QArrayData::allocate(8,8,0,2);
      *(QArrayData **)(param_1 + 0x28) = pQVar8;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x28),uVar10,0);
    }
  }
  lVar6 = *(longlong *)(param_1 + 0x28);
  uVar9 = *(ulonglong *)(lVar6 + 0x10);
  if (*(longlong *)(lVar5 + (longlong)(iVar2 - param_2) * 8 + lVar4 + -8) ==
      uVar9 + (longlong)*(int *)(lVar6 + 4) * 8 + lVar6) {
LAB_14040d49b:
    uVar9 = uVar9 & 0xffffffffffffff00;
  }
  else {
    for (; 0 < param_2; param_2 = param_2 + -1) {
      iVar2 = *(int *)(param_1 + 0x48);
      if (1 < **(uint **)(param_1 + 0x50)) {
        uVar10 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
        if (uVar10 == 0) {
          pQVar8 = QArrayData::allocate(8,8,0,2);
          *(QArrayData **)(param_1 + 0x50) = pQVar8;
        }
        else {
          FUN_14040df10((longlong *)(param_1 + 0x50),uVar10,0);
        }
      }
      puVar7 = *(uint **)(param_1 + 0x50);
      iVar3 = *(int *)(param_1 + 0x48);
      lVar4 = *(longlong *)
               (*(longlong *)(puVar7 + 4) + (longlong)(iVar2 - param_2) * 8 + -8 + (longlong)puVar7)
      ;
      if (1 < *puVar7) {
        uVar10 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
        if (uVar10 == 0) {
          pQVar8 = QArrayData::allocate(8,8,0,2);
          *(QArrayData **)(param_1 + 0x50) = pQVar8;
        }
        else {
          FUN_14040df10((longlong *)(param_1 + 0x50),uVar10,0);
        }
      }
      *(longlong *)
       (*(longlong *)(*(longlong *)(param_1 + 0x50) + 0x10) + (longlong)(iVar3 - param_2) * 8 +
       *(longlong *)(param_1 + 0x50)) = lVar4 + 8;
      iVar2 = *(int *)(param_1 + 0x48);
      if (1 < **(uint **)(param_1 + 0x50)) {
        uVar10 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
        if (uVar10 == 0) {
          pQVar8 = QArrayData::allocate(8,8,0,2);
          *(QArrayData **)(param_1 + 0x50) = pQVar8;
        }
        else {
          FUN_14040df10((longlong *)(param_1 + 0x50),uVar10,0);
        }
      }
      lVar4 = *(longlong *)(param_1 + 0x50);
      lVar5 = *(longlong *)(lVar4 + 0x10);
      if (1 < **(uint **)(param_1 + 0x28)) {
        uVar10 = *(uint *)(*(longlong *)(param_1 + 0x28) + 8) & 0x7fffffff;
        if (uVar10 == 0) {
          pQVar8 = QArrayData::allocate(8,8,0,2);
          *(QArrayData **)(param_1 + 0x28) = pQVar8;
        }
        else {
          FUN_1401d9f10((longlong *)(param_1 + 0x28),uVar10,0);
        }
      }
      lVar6 = *(longlong *)(param_1 + 0x28);
      uVar9 = *(ulonglong *)(lVar6 + 0x10);
      if (*(longlong *)(lVar5 + (longlong)(iVar2 - param_2) * 8 + lVar4) ==
          uVar9 + (longlong)*(int *)(lVar6 + 4) * 8 + lVar6) goto LAB_14040d49b;
    }
    uVar9 = CONCAT71((int7)(uVar9 >> 8),1);
  }
  return uVar9;
}


/* [VA: 0x14040d4c0 | MOBILeditForensic.exe.c:663710] */
ulonglong FUN_14040d4c0(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  QArrayData *pQVar6;
  undefined8 *puVar7;
  undefined4 extraout_var;
  longlong *plVar8;
  longlong lVar9;
  ulonglong uVar10;
  undefined4 extraout_var_00;
  undefined8 uVar11;
  longlong lVar12;
  longlong lVar13;
  uint uVar14;
  int iVar15;
  
  if (*(int *)(param_1 + 0x48) == 0) {
    uVar10 = *(ulonglong *)(param_1 + 0x28);
    if (*(int *)(uVar10 + 4) == 0) goto LAB_14040d510;
    *(undefined4 *)(param_1 + 0x48) = 1;
    pQVar6 = FUN_14040b7c0((longlong *)(param_1 + 0x28));
    puVar7 = (undefined8 *)FUN_14040b0e0((longlong *)(param_1 + 0x50),0);
    *puVar7 = pQVar6;
    uVar4 = FUN_14040cf20(param_1);
    uVar10 = CONCAT44(extraout_var,uVar4);
    cVar3 = (char)uVar4;
  }
  else {
    plVar8 = (longlong *)FUN_14040b0e0((longlong *)(param_1 + 0x50),*(int *)(param_1 + 0x48) + -1);
    *plVar8 = *plVar8 + 8;
    plVar8 = (longlong *)FUN_14040b0e0((longlong *)(param_1 + 0x50),*(int *)(param_1 + 0x48) + -1);
    lVar9 = FUN_14040bfc0((longlong *)(param_1 + 0x28));
    if ((*plVar8 != lVar9) && (uVar4 = FUN_14040cf20(param_1), (char)uVar4 == '\0'))
    goto LAB_14040d68f;
    iVar5 = *(int *)(param_1 + 0x48);
    iVar15 = 1;
    if (1 < iVar5) {
      do {
        uVar10 = FUN_14040d1e0(param_1,iVar15);
        if (((char)uVar10 != '\0') && (uVar4 = FUN_14040cf20(param_1), (char)uVar4 == '\0'))
        goto LAB_14040d68f;
        iVar5 = *(int *)(param_1 + 0x48);
        iVar15 = iVar15 + 1;
      } while (iVar15 < iVar5);
    }
    iVar5 = iVar5 + 1;
    uVar10 = *(ulonglong *)(param_1 + 0x28);
    *(int *)(param_1 + 0x48) = iVar5;
    if (*(int *)(uVar10 + 4) < iVar5) goto LAB_14040d510;
    iVar15 = 0;
    if (0 < iVar5) {
      lVar9 = 0;
      do {
        if (1 < **(uint **)(param_1 + 0x28)) {
          uVar14 = *(uint *)(*(longlong *)(param_1 + 0x28) + 8) & 0x7fffffff;
          if (uVar14 == 0) {
            pQVar6 = QArrayData::allocate(8,8,0,2);
            *(QArrayData **)(param_1 + 0x28) = pQVar6;
          }
          else {
            FUN_1401d9f10((longlong *)(param_1 + 0x28),uVar14,0);
          }
        }
        lVar1 = *(longlong *)(param_1 + 0x28);
        lVar12 = (longlong)iVar15;
        lVar2 = *(longlong *)(lVar1 + 0x10);
        if (1 < **(uint **)(param_1 + 0x50)) {
          uVar14 = *(uint *)(*(longlong *)(param_1 + 0x50) + 8) & 0x7fffffff;
          if (uVar14 == 0) {
            pQVar6 = QArrayData::allocate(8,8,0,2);
            *(QArrayData **)(param_1 + 0x50) = pQVar6;
          }
          else {
            FUN_14040df10((longlong *)(param_1 + 0x50),uVar14,0);
          }
        }
        iVar15 = iVar15 + 1;
        lVar13 = *(longlong *)(*(longlong *)(param_1 + 0x50) + 0x10) + lVar9;
        lVar9 = lVar9 + 8;
        *(longlong *)(lVar13 + *(longlong *)(param_1 + 0x50)) = lVar2 + lVar12 * 8 + lVar1;
      } while (iVar15 < *(int *)(param_1 + 0x48));
    }
    uVar4 = FUN_14040cf20(param_1);
    uVar10 = CONCAT44(extraout_var_00,uVar4);
    cVar3 = (char)uVar4;
  }
  if (cVar3 == '\0') {
LAB_14040d68f:
    uVar11 = FUN_14040bb10(param_1);
    return CONCAT71((int7)((ulonglong)uVar11 >> 8),1);
  }
LAB_14040d510:
  return uVar10 & 0xffffffffffffff00;
}


/* [VA: 0x14040d6b0 | MOBILeditForensic.exe.c:663812] */
void FUN_14040d6b0(undefined8 param_1,undefined2 *param_2,undefined2 *param_3,longlong param_4)

{
  longlong lVar1;
  
  if (param_2 != param_3) {
    lVar1 = param_4 - (longlong)param_2;
    do {
      *param_2 = *(undefined2 *)(lVar1 + (longlong)param_2);
      param_2 = param_2 + 4;
    } while (param_2 != param_3);
  }
  return;
}


/* [VA: 0x14040d6e0 | MOBILeditForensic.exe.c:663829] */
void FUN_14040d6e0(void)

{
  return;
}


/* [VA: 0x14040d6f0 | MOBILeditForensic.exe.c:663837] */
void FUN_14040d6f0(void)

{
  return;
}


/* [VA: 0x14040d700 | MOBILeditForensic.exe.c:663845] */
void FUN_14040d700(longlong param_1)

{
  longlong *plVar1;
  uint *puVar2;
  longlong lVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  QTypedArrayData<> *local_res8 [4];
  
  plVar1 = (longlong *)(param_1 + 0x30);
  local_res8[0] = QString::fromAscii_helper("1",1);
  puVar2 = (uint *)*plVar1;
  uVar4 = puVar2[2] & 0x7fffffff;
  uVar6 = puVar2[1] + 1;
  if ((1 < *puVar2) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*plVar1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*plVar1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(plVar1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar3 = *plVar1;
  QString::QString((QString *)
                   (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3),
                   (QString *)local_res8);
  *(int *)(*plVar1 + 4) = *(int *)(*plVar1 + 4) + 1;
  QString::~QString((QString *)local_res8);
  local_res8[0] = QString::fromAscii_helper("12",2);
  puVar2 = (uint *)*plVar1;
  uVar4 = puVar2[2] & 0x7fffffff;
  uVar6 = puVar2[1] + 1;
  if ((1 < *puVar2) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*plVar1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*plVar1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(plVar1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar3 = *plVar1;
  QString::QString((QString *)
                   (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3),
                   (QString *)local_res8);
  *(int *)(*plVar1 + 4) = *(int *)(*plVar1 + 4) + 1;
  QString::~QString((QString *)local_res8);
  local_res8[0] = QString::fromAscii_helper("123",3);
  puVar2 = (uint *)*plVar1;
  uVar4 = puVar2[2] & 0x7fffffff;
  uVar6 = puVar2[1] + 1;
  if ((1 < *puVar2) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*plVar1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*plVar1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(plVar1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar3 = *plVar1;
  QString::QString((QString *)
                   (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3),
                   (QString *)local_res8);
  *(int *)(*plVar1 + 4) = *(int *)(*plVar1 + 4) + 1;
  QString::~QString((QString *)local_res8);
  local_res8[0] = QString::fromAscii_helper("1234",4);
  puVar2 = (uint *)*plVar1;
  uVar4 = puVar2[2] & 0x7fffffff;
  uVar6 = puVar2[1] + 1;
  if ((1 < *puVar2) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*plVar1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*plVar1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(plVar1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar3 = *plVar1;
  QString::QString((QString *)
                   (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3),
                   (QString *)local_res8);
  *(int *)(*plVar1 + 4) = *(int *)(*plVar1 + 4) + 1;
  QString::~QString((QString *)local_res8);
  local_res8[0] = QString::fromAscii_helper("111",3);
  puVar2 = (uint *)*plVar1;
  uVar4 = puVar2[2] & 0x7fffffff;
  uVar6 = puVar2[1] + 1;
  if ((1 < *puVar2) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*plVar1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*plVar1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(plVar1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar3 = *plVar1;
  QString::QString((QString *)
                   (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3),
                   (QString *)local_res8);
  *(int *)(*plVar1 + 4) = *(int *)(*plVar1 + 4) + 1;
  QString::~QString((QString *)local_res8);
  local_res8[0] = QString::fromAscii_helper("11",2);
  puVar2 = (uint *)*plVar1;
  uVar4 = puVar2[2] & 0x7fffffff;
  uVar6 = puVar2[1] + 1;
  if ((1 < *puVar2) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*plVar1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*plVar1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(plVar1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar3 = *plVar1;
  QString::QString((QString *)
                   (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3),
                   (QString *)local_res8);
  *(int *)(*plVar1 + 4) = *(int *)(*plVar1 + 4) + 1;
  QString::~QString((QString *)local_res8);
  local_res8[0] = QString::fromAscii_helper("69",2);
  puVar2 = (uint *)*plVar1;
  uVar4 = puVar2[2] & 0x7fffffff;
  uVar6 = puVar2[1] + 1;
  if ((1 < *puVar2) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*plVar1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*plVar1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(plVar1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar3 = *plVar1;
  QString::QString((QString *)
                   (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3),
                   (QString *)local_res8);
  *(int *)(*plVar1 + 4) = *(int *)(*plVar1 + 4) + 1;
  QString::~QString((QString *)local_res8);
  return;
}


/* [VA: 0x14040dae0 | MOBILeditForensic.exe.c:663995] */
void FUN_14040dae0(longlong param_1,undefined8 param_2)

{
  longlong *plVar1;
  QString *pQVar2;
  QTypedArrayData<> *local_res8;
  undefined8 local_res10;
  QString local_res18 [8];
  
  plVar1 = (longlong *)(param_1 + 0x30);
  local_res10 = param_2;
  local_res8 = QString::fromAscii_helper("ddMMyyyy",8);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("dMyyyy",6);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("ddMMyy",6);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("dMyy",4);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("yyyyMMdd",8);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("yyyyMd",6);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("yyMMdd",6);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("yyMd",4);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("ddMM",4);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("dM",2);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("yyyy",4);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  local_res8 = QString::fromAscii_helper("yy",2);
  pQVar2 = (QString *)QDate::toString((QDate *)&local_res10,local_res18);
  FUN_14040de80(plVar1,pQVar2);
  QString::~QString(local_res18);
  QString::~QString((QString *)&local_res8);
  return;
}


/* [VA: 0x14040de80 | MOBILeditForensic.exe.c:664071] */
void FUN_14040de80(longlong *param_1,QString *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  puVar1 = (uint *)*param_1;
  uVar3 = puVar1[2] & 0x7fffffff;
  uVar5 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar3 < uVar5)) {
    if (uVar3 < uVar5) {
      uVar4 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1401d9f10(param_1,uVar4,-(uint)(uVar3 < uVar5) & 8);
  }
  lVar2 = *param_1;
  QString::QString((QString *)
                   (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2),param_2
                  );
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x14040df10 | MOBILeditForensic.exe.c:664102] */
void FUN_14040df10(longlong *param_1,int param_2,undefined4 param_3)

{
  void *_Src;
  int iVar1;
  longlong lVar2;
  int *piVar3;
  QArrayData *pQVar4;
  
  pQVar4 = QArrayData::allocate(8,8,(longlong)param_2,param_3);
  if (pQVar4 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar4 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar2 = *param_1;
  _Src = (void *)(*(longlong *)(lVar2 + 0x10) + lVar2);
  memcpy(pQVar4 + *(longlong *)(pQVar4 + 0x10),_Src,
         (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2) - (longlong)_Src
         & 0xfffffffffffffff8);
  *(uint *)(pQVar4 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar4 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar3 = (int *)*param_1;
  if (*piVar3 != 0) {
    if (*piVar3 == -1) goto LAB_14040dfbd;
    LOCK();
    iVar1 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_14040dfbd;
  }
  QArrayData::deallocate((QArrayData *)*param_1,8,8);
LAB_14040dfbd:
  *param_1 = (longlong)pQVar4;
  return;
}


/* [VA: 0x14040dfd0 | MOBILeditForensic.exe.c:664140] */
void FUN_14040dfd0(longlong *param_1,uint param_2)

{
  uint *puVar1;
  undefined4 uVar2;
  QArrayData *pQVar3;
  void *_Dst;
  uint uVar4;
  
  puVar1 = (uint *)*param_1;
  if (param_2 == puVar1[1]) {
    if (1 < *puVar1) {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
      if (uVar4 != 0) {
        FUN_14040df10(param_1,uVar4,0);
        return;
      }
      pQVar3 = QArrayData::allocate(8,8,0,2);
      *param_1 = (longlong)pQVar3;
      return;
    }
  }
  else {
    if (((int)(puVar1[2] & 0x7fffffff) < (int)param_2) || (1 < *puVar1)) {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
      uVar2 = 0;
      if ((int)uVar4 < (int)param_2) {
        uVar4 = param_2;
        uVar2 = 8;
      }
      FUN_14040df10(param_1,uVar4,uVar2);
    }
    if ((int)param_2 < *(int *)(*param_1 + 4)) {
      FUN_14040bf60(param_1);
      FUN_14040b750(param_1);
      *(uint *)(*param_1 + 4) = param_2;
      return;
    }
    pQVar3 = FUN_14040b750(param_1);
    _Dst = (void *)FUN_14040bf60(param_1);
    memset(_Dst,0,(ulonglong)(pQVar3 + ((longlong)(int)param_2 * 8 - (longlong)_Dst)) &
                  0xfffffffffffffff8);
    *(uint *)(*param_1 + 4) = param_2;
  }
  return;
}


/* [VA: 0x14040e0e0 | MOBILeditForensic.exe.c:664189] */
undefined8 FUN_14040e0e0(longlong param_1)

{
  longlong lVar1;
  QArrayData *pQVar2;
  uint uVar3;
  
  *(longlong *)(param_1 + 0x60) = *(longlong *)(param_1 + 0x60) + 4;
  if (1 < **(uint **)(param_1 + 0x38)) {
    uVar3 = *(uint *)(*(longlong *)(param_1 + 0x38) + 8) & 0x7fffffff;
    if (uVar3 == 0) {
      pQVar2 = QArrayData::allocate(4,8,0,2);
      *(QArrayData **)(param_1 + 0x38) = pQVar2;
    }
    else {
      FUN_1403c3000((longlong *)(param_1 + 0x38),uVar3,0);
    }
  }
  lVar1 = *(longlong *)(param_1 + 0x38);
  if (*(longlong *)(param_1 + 0x60) ==
      *(ulonglong *)(lVar1 + 0x10) + (longlong)*(int *)(lVar1 + 4) * 4 + lVar1) {
    pQVar2 = FUN_14040b830((longlong *)(param_1 + 0x38));
    *(QArrayData **)(param_1 + 0x60) = pQVar2;
    return CONCAT71((int7)((ulonglong)pQVar2 >> 8),1);
  }
  return *(ulonglong *)(lVar1 + 0x10) & 0xffffffffffffff00;
}


/* [VA: 0x14040e180 | MOBILeditForensic.exe.c:664219] */
undefined8 FUN_14040e180(longlong param_1)

{
  longlong lVar1;
  QArrayData *pQVar2;
  uint uVar3;
  
  *(longlong *)(param_1 + 0x58) = *(longlong *)(param_1 + 0x58) + 8;
  if (1 < **(uint **)(param_1 + 0x30)) {
    uVar3 = *(uint *)(*(longlong *)(param_1 + 0x30) + 8) & 0x7fffffff;
    if (uVar3 == 0) {
      pQVar2 = QArrayData::allocate(8,8,0,2);
      *(QArrayData **)(param_1 + 0x30) = pQVar2;
    }
    else {
      FUN_1401d9f10((longlong *)(param_1 + 0x30),uVar3,0);
    }
  }
  lVar1 = *(longlong *)(param_1 + 0x30);
  if (*(longlong *)(param_1 + 0x58) ==
      *(ulonglong *)(lVar1 + 0x10) + (longlong)*(int *)(lVar1 + 4) * 8 + lVar1) {
    pQVar2 = FUN_14040b7c0((longlong *)(param_1 + 0x30));
    *(QArrayData **)(param_1 + 0x58) = pQVar2;
    return CONCAT71((int7)((ulonglong)pQVar2 >> 8),1);
  }
  return *(ulonglong *)(lVar1 + 0x10) & 0xffffffffffffff00;
}


/* [VA: 0x14040e220 | MOBILeditForensic.exe.c:664249] */
ulonglong FUN_14040e220(longlong param_1)

{
  undefined4 uVar1;
  ulonglong in_RAX;
  undefined4 extraout_var;
  int iVar2;
  
  iVar2 = 1;
  if (1 < *(int *)(param_1 + 0x48)) {
    do {
      in_RAX = FUN_14040d1e0(param_1,iVar2);
      if ((char)in_RAX != '\0') {
        uVar1 = FUN_14040cf20(param_1);
        in_RAX = CONCAT44(extraout_var,uVar1);
        if ((char)uVar1 == '\0') {
          return CONCAT71((int7)(in_RAX >> 8),1);
        }
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < *(int *)(param_1 + 0x48));
  }
  return in_RAX & 0xffffffffffffff00;
}


/* [VA: 0x14040e290 | MOBILeditForensic.exe.c:664276] */
undefined ** FUN_14040e290(longlong param_1)

{
  QMetaObject *pQVar1;
  
  if (*(longlong *)(*(QObjectData **)(param_1 + 8) + 0x28) != 0) {
                    // WARNING: Could not recover jumptable at 0x00014040e29b. Too many branches
                    // WARNING: Treating indirect jump as call
    pQVar1 = QObjectData::dynamicMetaObject(*(QObjectData **)(param_1 + 8));
    return (undefined **)pQVar1;
  }
  return &PTR_PTR_141ce8390;
}



int thunk_FUN_140c92e70(QObject *param_1,Call param_2,int param_3,void **param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = QObject::qt_metacall(param_1,param_2,param_3,param_4);
  if (iVar1 < 0) {
    return iVar1;
  }
  if (param_2 == 0) {
    if (iVar1 < 3) {
      if (iVar1 == 0) {
        iVar2 = 0;
      }
      else {
        if (iVar1 != 1) {
          if (iVar1 == 2) {
            (**(code **)(*(longlong *)param_1 + 0x260))(param_1);
          }
          goto LAB_140c92ef2;
        }
        iVar2 = 1;
      }
      QMetaObject::activate(param_1,(QMetaObject *)&PTR_DAT_142f640f0,iVar2,(void **)0x0);
    }
  }
  else {
    if (param_2 != 0xc) {
      return iVar1;
    }
    if (iVar1 < 3) {
      *(undefined4 *)*param_4 = 0xffffffff;
    }
  }
LAB_140c92ef2:
  return iVar1 + -3;
}


/* [VA: 0x14040e2c0 | MOBILeditForensic.exe.c:664333] */
QObject * FUN_14040e2c0(QObject *param_1,char *param_2)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  QObject *pQVar4;
  
  if (param_2 == (char *)0x0) {
    return (QObject *)0x0;
  }
  pcVar3 = param_2;
  do {
    cVar1 = *pcVar3;
    cVar2 = pcVar3[(longlong)s_qunlocking__CSpreadtrumSource_1434e87b0 - (longlong)param_2];
    if (cVar1 != cVar2) break;
    pcVar3 = pcVar3 + 1;
  } while (cVar2 != '\0');
  if (cVar1 == cVar2) {
    return param_1;
  }
  pQVar4 = FUN_140c92f10(param_1,param_2);
  return pQVar4;
}


/* [VA: 0x14040e320 | MOBILeditForensic.exe.c:664360] */
undefined ** FUN_14040e320(longlong param_1)

{
  QMetaObject *pQVar1;
  
  if (*(longlong *)(*(QObjectData **)(param_1 + 8) + 0x28) != 0) {
                    // WARNING: Could not recover jumptable at 0x00014040e32b. Too many branches
                    // WARNING: Treating indirect jump as call
    pQVar1 = QObjectData::dynamicMetaObject(*(QObjectData **)(param_1 + 8));
    return (undefined **)pQVar1;
  }
  return &PTR_PTR_141ce8400;
}



int thunk_FUN_140c92e70(QObject *param_1,Call param_2,int param_3,void **param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = QObject::qt_metacall(param_1,param_2,param_3,param_4);
  if (iVar1 < 0) {
    return iVar1;
  }
  if (param_2 == 0) {
    if (iVar1 < 3) {
      if (iVar1 == 0) {
        iVar2 = 0;
      }
      else {
        if (iVar1 != 1) {
          if (iVar1 == 2) {
            (**(code **)(*(longlong *)param_1 + 0x260))(param_1);
          }
          goto LAB_140c92ef2;
        }
        iVar2 = 1;
      }
      QMetaObject::activate(param_1,(QMetaObject *)&PTR_DAT_142f640f0,iVar2,(void **)0x0);
    }
  }
  else {
    if (param_2 != 0xc) {
      return iVar1;
    }
    if (iVar1 < 3) {
      *(undefined4 *)*param_4 = 0xffffffff;
    }
  }
LAB_140c92ef2:
  return iVar1 + -3;
}


/* [VA: 0x14040e350 | MOBILeditForensic.exe.c:664417] */
QObject * FUN_14040e350(QObject *param_1,char *param_2)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  QObject *pQVar4;
  
  if (param_2 == (char *)0x0) {
    return (QObject *)0x0;
  }
  pcVar3 = param_2;
  do {
    cVar1 = *pcVar3;
    cVar2 = pcVar3[(longlong)s_qunlocking__CEdlSource_1434e87e8 - (longlong)param_2];
    if (cVar1 != cVar2) break;
    pcVar3 = pcVar3 + 1;
  } while (cVar2 != '\0');
  if (cVar1 == cVar2) {
    return param_1;
  }
  pQVar4 = FUN_140c92f10(param_1,param_2);
  return pQVar4;
}


/* [VA: 0x14040e3a0 | MOBILeditForensic.exe.c:664444] */
undefined8 FUN_14040e3a0(void)

{
  byte bVar1;
  
  bVar1 = qResourceFeatureZlib();
  qUnregisterResourceData(bVar1 + 3,"","","");
  return 1;
}


/* [VA: 0x14040e3e0 | MOBILeditForensic.exe.c:664456] */
undefined8 FUN_14040e3e0(void)

{
  qRegisterResourceData(3,"","","");
  return 1;
}


