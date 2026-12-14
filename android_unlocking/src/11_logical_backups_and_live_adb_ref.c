/*
 * File: 11_logical_backups_and_live_adb_ref.c
 * Subsystem: Case 1 Logical Backup & Live-ADB Verifiers (ADB .ab Backup, CAndroidDeviceCracker, Xiaomi MIUI AppLock & Samsung SmartSwitch)
 * Original Units: AndroidBackupCracker.cpp, CAndroidDeviceCracker, MiuiAppLockCracker.cpp, CSmartSwitchBackupCracker
 * VA Ranges: 0x1403d1f50..0x1403d8920, 0x1403ddf00..0x1403de280
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x1403d1f50 | MOBILeditForensic.exe.c:619832] */
undefined8 * FUN_1403d1f50(undefined8 *param_1,uint param_2)

{
  FUN_1403d1c30(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403d1f90 | MOBILeditForensic.exe.c:619844] */
undefined8 * FUN_1403d1f90(undefined8 *param_1,uint param_2)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)param_1[4];
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_1403d1fc6;
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1403d1fc6;
  }
  FUN_1403d20c0((QMapDataBase *)param_1[4]);
LAB_1403d1fc6:
  *param_1 = qunlocking::CPasswordCracker::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403d2000 | MOBILeditForensic.exe.c:619870] */
void FUN_1403d2000(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403d200d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403d2020 | MOBILeditForensic.exe.c:619884] */
void FUN_1403d2020(longlong param_1)

{
  if (*(longlong *)(param_1 + 0x58) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x50) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x48) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x40) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x38) != 0) {
    clReleaseMemObject();
  }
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

/* [VA: 0x1403d20c0 | MOBILeditForensic.exe.c:619923] */
void FUN_1403d20c0(QMapDataBase *param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 != 0) {
    FUN_1403cd100((longlong *)(lVar1 + 0x20));
    if (*(longlong *)(lVar1 + 8) != 0) {
      FUN_14039bba0(*(longlong *)(lVar1 + 8));
    }
    if (*(longlong *)(lVar1 + 0x10) != 0) {
      FUN_14039bba0(*(longlong *)(lVar1 + 0x10));
    }
    QMapDataBase::freeTree(param_1,*(QMapNodeBase **)(param_1 + 0x10),8);
  }
                    // WARNING: Could not recover jumptable at 0x0001403d211b. Too many branches
                    // WARNING: Treating indirect jump as call
  QMapDataBase::freeData(param_1);
  return;
}

/* [VA: 0x1403d2130 | MOBILeditForensic.exe.c:619947] */
QListData * FUN_1403d2130(undefined8 param_1,QListData *param_2)

{
  code *pcVar1;
  QString *pQVar2;
  QTypedArrayData<> *local_30;
  QTypedArrayData<> *local_28;
  QTypedArrayData<> *local_20;
  QTypedArrayData<> *local_18;
  QTypedArrayData<> *local_10;
  
  local_30 = QString::fromAscii_helper("utils.cl",8);
  local_28 = QString::fromAscii_helper("sha.cl",6);
  local_20 = QString::fromAscii_helper("aes.cl",6);
  local_18 = QString::fromAscii_helper("pbkdf2.cl",9);
  local_10 = QString::fromAscii_helper("androidBackup.cl",0x10);
  pcVar1 = shared_null_exref;
  *(code **)param_2 = shared_null_exref;
  if (*(int *)(pcVar1 + 4) < 5) {
    if (*(uint *)pcVar1 < 2) {
      QListData::realloc(param_2,5);
    }
    else {
      FUN_1401108f0(param_2,5);
    }
  }
  pQVar2 = (QString *)&local_30;
  do {
    FUN_14010cec0(param_2,pQVar2);
    pQVar2 = pQVar2 + 8;
  } while (pQVar2 != (QString *)&stack0xfffffffffffffff8);
  _eh_vector_destructor_iterator_(&local_30,8,5,~QString_exref);
  return param_2;
}

/* [VA: 0x1403d2240 | MOBILeditForensic.exe.c:619984] */
longlong FUN_1403d2240(longlong param_1)

{
  return (((*(longlong *)(param_1 + 0x90) * 3 + *(longlong *)(param_1 + 0x58) +
           *(longlong *)(param_1 + 0x40)) - *(longlong *)(param_1 + 0x50)) -
         *(longlong *)(param_1 + 0x38)) + 0x94;
}

/* [VA: 0x1403d2270 | MOBILeditForensic.exe.c:619994] */
undefined8 FUN_1403d2270(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined1 *puVar1;
  void **ppvVar2;
  longlong lVar3;
  undefined1 *puVar4;
  void *pvVar5;
  void *pvVar6;
  ulonglong *puVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  undefined8 uVar10;
  ulonglong *local_res8;
  void *local_48;
  undefined8 uStack_40;
  ulonglong local_38;
  ulonglong uStack_30;
  
  lVar3 = FUN_14016fb00((longlong *)(param_1 + 0x28),param_2,param_3,param_4);
  FUN_140c8bb50(lVar3,&local_res8);
  puVar7 = local_res8;
  if (local_res8 != (ulonglong *)0x0) {
    FUN_1400e1e10((ulonglong *)(param_1 + 0x38),local_res8);
    FUN_1400e1e10((ulonglong *)(param_1 + 0x50),local_res8 + 3);
    FUN_1400e1e10((ulonglong *)(param_1 + 0x68),local_res8 + 6);
    puVar7 = local_res8;
    pvVar5 = (void *)local_res8[9];
    uVar8 = local_res8[10] - (longlong)pvVar5;
    local_48 = (void *)0x0;
    uStack_40 = 0;
    if (0x7fffffffffffffff < uVar8) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    if (uVar8 < 0x10) {
      uStack_30 = 0xf;
      local_38 = uVar8;
      memcpy(&local_48,pvVar5,uVar8);
      *(undefined1 *)((longlong)&local_48 + uVar8) = 0;
      uVar9 = uStack_30;
    }
    else {
      uVar9 = uVar8 | 0xf;
      if (uVar9 < 0x8000000000000000) {
        if (uVar9 < 0x16) {
          uVar9 = 0x16;
        }
        puVar1 = (undefined1 *)(uVar9 + 1);
        if (puVar1 == (undefined1 *)0x0) {
          pvVar6 = (void *)0x0;
        }
        else {
          if ((undefined1 *)0xfff < puVar1) {
            puVar4 = (undefined1 *)(uVar9 + 0x28);
            if (puVar4 <= puVar1) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_1403d235c;
          }
          pvVar6 = (void *)FUN_140e361a4((size_t)puVar1);
        }
      }
      else {
        puVar4 = &DAT_8000000000000027;
        uVar9 = 0x7fffffffffffffff;
LAB_1403d235c:
        lVar3 = FUN_140e361a4((size_t)puVar4);
        if (lVar3 == 0) goto LAB_1403d2484;
        pvVar6 = (void *)(lVar3 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)pvVar6 - 8) = lVar3;
      }
      local_48 = pvVar6;
      local_38 = uVar8;
      uStack_30 = uVar9;
      memcpy(pvVar6,pvVar5,uVar8);
      *(undefined1 *)((longlong)pvVar6 + uVar8) = 0;
      puVar7 = local_res8;
    }
    ppvVar2 = (void **)(param_1 + 0x80);
    if (ppvVar2 != &local_48) {
      if (0xf < *(ulonglong *)(param_1 + 0x98)) {
        pvVar5 = *ppvVar2;
        pvVar6 = pvVar5;
        if ((0xfff < *(ulonglong *)(param_1 + 0x98) + 1) &&
           (pvVar6 = *(void **)((longlong)pvVar5 + -8),
           0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar6)))) goto LAB_1403d2484;
        thunk_FUN_140e3676c(pvVar6);
        puVar7 = local_res8;
      }
      *(undefined8 *)(param_1 + 0x90) = 0;
      *(undefined8 *)(param_1 + 0x98) = 0xf;
      *ppvVar2 = local_48;
      *(undefined8 *)(param_1 + 0x88) = uStack_40;
      *(ulonglong *)(param_1 + 0x90) = local_38;
      *(ulonglong *)(param_1 + 0x98) = uStack_30;
      uVar9 = 0xf;
      local_48 = (void *)((ulonglong)local_48 & 0xffffffffffffff00);
    }
    if (0xf < uVar9) {
      pvVar5 = local_48;
      if ((0xfff < uVar9 + 1) &&
         (pvVar5 = *(void **)((longlong)local_48 + -8),
         0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar5)))) {
LAB_1403d2484:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar5);
      puVar7 = local_res8;
    }
    uVar8 = puVar7[0xc];
    *(int *)(param_1 + 0xa0) = (int)uVar8;
    if ((((0 < (int)uVar8) && (*(longlong *)(param_1 + 0x90) != 0)) &&
        (*(longlong *)(param_1 + 0x50) != *(longlong *)(param_1 + 0x58))) &&
       ((*(longlong *)(param_1 + 0x68) != *(longlong *)(param_1 + 0x70) &&
        (*(longlong *)(param_1 + 0x38) != *(longlong *)(param_1 + 0x40))))) {
      uVar10 = 1;
      goto LAB_1403d24d2;
    }
  }
  uVar10 = 0;
LAB_1403d24d2:
  if (puVar7 != (ulonglong *)0x0) {
    FUN_1403d1df0((longlong *)puVar7);
    thunk_FUN_140e3676c(puVar7);
  }
  return uVar10;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CAndroidBackupCracker::setupGpuBuffers (VA: 0x1403d2520)
 * Original Unit : AndroidBackupCracker.cpp
 * Source Line   : MOBILeditForensic.exe.c:620127
 * REA Evidence  : ev_38ee69143f7c6e8524b8869cf83cbf80aafc9d1dd990f68c297088412ea07a44
 * Role          : ADB .ab backup PBKDF2 dual-salt pad precomputation & androidBackup.cl OpenCL buffer setup
 * ========================================================================== */
undefined8 FUN_1403d2520(longlong param_1,int param_2)

{
  longlong *plVar1;
  int *piVar2;
  uint uVar3;
  longlong *plVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  QByteArray *pQVar8;
  undefined8 *puVar9;
  QTextStream *pQVar10;
  longlong lVar11;
  char *pcVar12;
  longlong *plVar13;
  longlong *plVar14;
  longlong *local_res8;
  int local_res10 [2];
  QByteArray local_res18 [8];
  longlong local_res20;
  longlong local_98;
  QByteArray local_90 [8];
  longlong local_88;
  longlong local_80;
  longlong local_78;
  longlong local_70;
  longlong local_68;
  longlong *local_60;
  longlong *local_58;
  
  plVar14 = (longlong *)0x0;
  local_res10[0] = param_2;
  local_res8 = (longlong *)FUN_140e361a4(0x60);
  if (local_res8 != (longlong *)0x0) {
    *local_res8 = 0;
    local_res8[1] = 0;
    *(undefined4 *)(local_res8 + 1) = 1;
    *(undefined4 *)((longlong)local_res8 + 0xc) = 1;
    *local_res8 = (longlong)std::_Ref_count_obj2<>::vftable;
    local_res8[2] = 0;
    local_res8[3] = 0;
    local_res8[4] = 0;
    local_res8[5] = 0;
    local_res8[6] = 0;
    local_res8[7] = 0;
    local_res8[8] = 0;
    local_res8[9] = 0;
    local_res8[10] = 0;
    local_res8[0xb] = 0;
    local_res8[2] = 0;
    local_res8[3] = 0;
    local_res8[4] = 0;
    local_res8[5] = 0;
    local_res8[6] = 0;
    local_res8[7] = 0;
    local_res8[8] = 0;
    local_res8[9] = 0;
    local_res8[10] = 0;
    local_res8[0xb] = 0;
    plVar14 = local_res8;
  }
  plVar1 = plVar14 + 2;
  local_60 = plVar1;
  local_58 = plVar14;
  lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
  if (plVar14 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar14 + 1) = (int)plVar14[1] + 1;
    UNLOCK();
  }
  *(longlong **)(lVar6 + 0x18) = plVar1;
  plVar4 = *(longlong **)(lVar6 + 0x20);
  *(longlong **)(lVar6 + 0x20) = plVar14;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar13 = plVar4 + 1;
    lVar6 = *plVar13;
    *(int *)plVar13 = (int)*plVar13 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar5 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  uVar7 = FUN_1403d08d0(param_1,param_2);
  if ((char)uVar7 == '\0') {
    uVar7 = 0;
    goto LAB_1403d2f84;
  }
  lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
  uVar3 = *(uint *)(lVar6 + 0x10);
  local_res8 = (longlong *)CONCAT44(local_res8._4_4_,uVar3);
  pQVar8 = (QByteArray *)
           QByteArray::QByteArray
                     (local_res18,*(char **)(param_1 + 0x38),
                      *(int *)(param_1 + 0x40) - *(int *)(param_1 + 0x38));
  FUN_1403cede0(param_1,(QByteArray *)&local_98,pQVar8,uVar3);
  QByteArray::~QByteArray(local_res18);
  pQVar8 = (QByteArray *)
           QByteArray::QByteArray
                     (local_90,*(char **)(param_1 + 0x50),
                      *(int *)(param_1 + 0x58) - *(int *)(param_1 + 0x50));
  FUN_1403cede0(param_1,(QByteArray *)&local_res20,pQVar8,uVar3);
  QByteArray::~QByteArray(local_90);
  if (*(longlong *)(param_1 + 0x70) - *(longlong *)(param_1 + 0x68) == 0x10) {
    iVar5 = *(int *)(local_98 + 4);
    puVar9 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    lVar6 = clCreateBuffer(*puVar9,1,(longlong)iVar5,0,local_res18);
    plVar4 = plVar14 + 7;
    if (plVar4 == &local_88) {
      if (lVar6 != 0) {
        clReleaseMemObject(lVar6);
      }
    }
    else {
      if (*plVar4 != 0) {
        clReleaseMemObject();
      }
      *plVar4 = lVar6;
    }
    puVar9 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    lVar6 = clCreateBuffer(*puVar9,4,0x10,0,local_res18);
    plVar4 = plVar14 + 8;
    if (plVar4 == &local_80) {
      if (lVar6 != 0) {
        clReleaseMemObject(lVar6);
      }
    }
    else {
      if (*plVar4 != 0) {
        clReleaseMemObject();
      }
      *plVar4 = lVar6;
    }
    uVar7 = *(undefined8 *)(param_1 + 0x90);
    puVar9 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    lVar6 = clCreateBuffer(*puVar9,4,uVar7,0,local_res18);
    plVar4 = plVar14 + 9;
    if (plVar4 == &local_78) {
      if (lVar6 != 0) {
        clReleaseMemObject(lVar6);
      }
    }
    else {
      if (*plVar4 != 0) {
        clReleaseMemObject();
      }
      *plVar4 = lVar6;
    }
    iVar5 = *(int *)(local_res20 + 4);
    puVar9 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    lVar6 = clCreateBuffer(*puVar9,1,(longlong)iVar5,0,local_res18);
    plVar4 = plVar14 + 10;
    if (plVar4 == &local_70) {
      if (lVar6 != 0) {
        clReleaseMemObject(lVar6);
      }
    }
    else {
      if (*plVar4 != 0) {
        clReleaseMemObject();
      }
      *plVar4 = lVar6;
    }
    lVar11 = (longlong)(int)local_res8;
    lVar6 = *(longlong *)(param_1 + 0x90);
    puVar9 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    lVar6 = clCreateBuffer(*puVar9,1,lVar11 * lVar6 * 3,0,&local_res8);
    if (plVar14 + 0xb == &local_68) {
      if (lVar6 != 0) {
        clReleaseMemObject(lVar6);
      }
    }
    else {
      if (plVar14[0xb] != 0) {
        clReleaseMemObject();
      }
      plVar14[0xb] = lVar6;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),4,8,plVar14 + 7);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x74);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    local_res8 = (longlong *)
                 CONCAT44(local_res8._4_4_,*(int *)(param_1 + 0x40) - *(int *)(param_1 + 0x38));
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),5,4,&local_res8);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x75);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    local_res8 = (longlong *)CONCAT44(local_res8._4_4_,*(undefined4 *)(param_1 + 0xa0));
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),6,4,&local_res8);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x76);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),7,8,plVar14 + 8);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x77);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),8,8,plVar14 + 9);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x78);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    local_res8 = (longlong *)CONCAT44(local_res8._4_4_,*(undefined4 *)(param_1 + 0x90));
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),9,4,&local_res8);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x79);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),10,8,plVar4);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x7a);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    local_res8 = (longlong *)
                 CONCAT44(local_res8._4_4_,*(int *)(param_1 + 0x58) - *(int *)(param_1 + 0x50));
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xb,4,&local_res8);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x7b);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xc,8,plVar14 + 0xb);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x7c);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    pcVar12 = QByteArray::data((QByteArray *)&local_98);
    iVar5 = clEnqueueWriteBuffer
                      (*plVar1,plVar14[7],1,0,(longlong)*(int *)(local_98 + 4),pcVar12,0,0,0);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x7e);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    iVar5 = clEnqueueWriteBuffer(*plVar1,plVar14[8],1,0,0x10,*(undefined8 *)(param_1 + 0x68),0,0,0);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x7f);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    plVar13 = (longlong *)(param_1 + 0x80);
    if (0xf < *(ulonglong *)(param_1 + 0x98)) {
      plVar13 = (longlong *)*plVar13;
    }
    iVar5 = clEnqueueWriteBuffer
                      (*plVar1,plVar14[9],1,0,*(undefined8 *)(param_1 + 0x90),plVar13,0,0,0);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x80);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    pcVar12 = QByteArray::data((QByteArray *)&local_res20);
    iVar5 = clEnqueueWriteBuffer
                      (*plVar1,*plVar4,1,0,(longlong)*(int *)(local_res20 + 4),pcVar12,0,0,0);
    if (iVar5 != 0) {
      lVar6 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                             ,0x81);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"openCL fail: ");
      QTextStream::operator<<(pQVar10,iVar5);
      goto LAB_1403d2f55;
    }
    uVar7 = 1;
  }
  else {
    lVar6 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidBackupCracker.cpp"
                           ,0x6a);
    pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Invalid iv size: ");
    QTextStream::operator<<(pQVar10,*(longlong *)(param_1 + 0x70) - *(longlong *)(param_1 + 0x68));
LAB_1403d2f55:
    if (local_res8 != (longlong *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    uVar7 = 0;
  }
  QByteArray::~QByteArray((QByteArray *)&local_res20);
  QByteArray::~QByteArray((QByteArray *)&local_98);
LAB_1403d2f84:
  if (plVar14 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar14 + 1;
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar14)(plVar14);
      LOCK();
      piVar2 = (int *)((longlong)plVar14 + 0xc);
      iVar5 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar14 + 8))(plVar14);
      }
    }
  }
  return uVar7;
}

/* [VA: 0x1403d2fd0 | MOBILeditForensic.exe.c:620509] */
void FUN_1403d2fd0(undefined8 *param_1,ulonglong param_2,char param_3)

{
  ulonglong uVar1;
  ulonglong _Size;
  byte local_res8;
  
  uVar1 = param_1[2];
  if (param_2 <= uVar1) {
    param_1[2] = param_2;
    if (0xf < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    *(undefined1 *)((longlong)param_1 + param_2) = 0;
    return;
  }
  _Size = param_2 - uVar1;
  if (_Size <= param_1[3] - uVar1) {
    param_1[2] = param_2;
    if (0xf < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    memset((void *)((longlong)param_1 + uVar1),(int)param_3,_Size);
    *(undefined1 *)((longlong)((longlong)param_1 + uVar1) + _Size) = 0;
    return;
  }
  FUN_14030e3d0(param_1,_Size,(ulonglong)local_res8,_Size,param_3);
  return;
}

/* [VA: 0x1403d3070 | MOBILeditForensic.exe.c:620541] */
undefined8 FUN_1403d3070(longlong param_1,QString *param_2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  undefined4 uVar4;
  void *pvVar5;
  undefined8 ****ppppuVar6;
  undefined8 uVar7;
  char *pcVar8;
  undefined8 *_Buf1;
  undefined8 *puVar9;
  void *pvVar10;
  byte *pbVar11;
  int iVar12;
  undefined8 uVar13;
  byte *pbVar14;
  byte *pbVar15;
  undefined8 in_stack_fffffffffffffef8;
  undefined4 uVar17;
  longlong *plVar16;
  undefined4 uVar18;
  longlong local_e8;
  undefined8 ***local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  ulonglong local_c8;
  void *local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  ulonglong uStack_a8;
  byte local_a0;
  undefined7 uStack_9f;
  ulonglong local_90;
  ulonglong local_88;
  undefined8 local_80 [2];
  ulonglong local_70;
  ulonglong uStack_68;
  longlong local_60;
  longlong local_58;
  undefined8 ***local_50;
  undefined8 local_48;
  longlong local_40;
  undefined8 local_38;
  
  uVar17 = (undefined4)((ulonglong)in_stack_fffffffffffffef8 >> 0x20);
  QString::toUtf8(param_2);
  local_e0 = (undefined8 ***)0x0;
  uStack_d8 = 0;
  local_d0 = 0;
  local_c8 = 0;
  ppppuVar6 = (undefined8 ****)FUN_140e361a4(0x30);
  local_d0 = 0x20;
  local_c8 = 0x2f;
  *ppppuVar6 = (undefined8 ***)0x0;
  ppppuVar6[1] = (undefined8 ***)0x0;
  ppppuVar6[2] = (undefined8 ***)0x0;
  ppppuVar6[3] = (undefined8 ***)0x0;
  *(undefined1 *)(ppppuVar6 + 4) = 0;
  local_e0 = ppppuVar6;
  uVar7 = EVP_sha1();
  uVar18 = *(undefined4 *)(param_1 + 0xa0);
  iVar12 = *(int *)(param_1 + 0x40);
  iVar3 = *(int *)(param_1 + 0x38);
  uVar13 = *(undefined8 *)(param_1 + 0x38);
  uVar4 = *(undefined4 *)(local_e8 + 4);
  pcVar8 = QByteArray::data((QByteArray *)&local_e8);
  PKCS5_PBKDF2_HMAC(pcVar8,uVar4,uVar13,iVar12 - iVar3,CONCAT44(uVar17,uVar18),uVar7,0x20,ppppuVar6)
  ;
  local_60 = *(longlong *)(param_1 + 0x68);
  local_58 = *(longlong *)(param_1 + 0x70) - local_60;
  local_50 = &local_e0;
  if (0xf < local_c8) {
    local_50 = local_e0;
  }
  local_48 = local_d0;
  local_40 = param_1 + 0x80;
  if (0xf < *(ulonglong *)(param_1 + 0x98)) {
    local_40 = *(longlong *)(param_1 + 0x80);
  }
  local_38 = *(undefined8 *)(param_1 + 0x90);
  plVar16 = &local_60;
  uVar13 = 1;
  FUN_1403d19c0((undefined8 *)&local_a0,1,&local_40,&local_50,plVar16,0);
  uVar18 = (undefined4)((ulonglong)plVar16 >> 0x20);
  pbVar14 = (byte *)CONCAT71(uStack_9f,local_a0);
  pbVar11 = &local_a0;
  if (0xf < local_88) {
    pbVar11 = pbVar14;
  }
  bVar1 = *pbVar11;
  if ((bVar1 != 0) && (bVar1 + 2 <= local_90)) {
    bVar2 = pbVar11[bVar1 + 1];
    pbVar11 = pbVar11 + (bVar1 + 1) + 1;
    iVar12 = bVar1 + 1 + (uint)bVar2;
    if ((bVar2 != 0) && (iVar12 + 2 <= local_90)) {
      pbVar15 = pbVar11 + bVar2;
      bVar1 = *pbVar15;
      if ((bVar1 != 0) && (iVar12 + 2 + (uint)bVar1 <= local_90)) {
        local_c0 = (void *)0x0;
        uStack_b8 = 0;
        local_b0 = 0;
        uStack_a8 = 0;
        if (pbVar11 == pbVar15) {
          local_b0 = 0;
          uStack_a8 = 7;
          local_c0 = (void *)0x0;
        }
        else {
          FUN_140366230((short *)&local_c0,(char *)pbVar11,pbVar15,(ulonglong)bVar2);
        }
        FUN_140312950(local_80,&local_c0);
        _Buf1 = (undefined8 *)FUN_140e361a4(0x20);
        *_Buf1 = 0;
        _Buf1[1] = 0;
        _Buf1[2] = 0;
        _Buf1[3] = 0;
        uVar7 = EVP_sha1();
        puVar9 = local_80;
        if (0xf < uStack_68) {
          puVar9 = (undefined8 *)CONCAT71(local_80[0]._1_7_,(undefined1)local_80[0]);
        }
        PKCS5_PBKDF2_HMAC(puVar9,local_70 & 0xffffffff,*(undefined8 *)(param_1 + 0x50),
                          *(int *)(param_1 + 0x58) - *(int *)(param_1 + 0x50),
                          CONCAT44(uVar18,*(undefined4 *)(param_1 + 0xa0)),uVar7,0x20,_Buf1);
        if ((bVar1 == 0x20) && (iVar12 = memcmp(_Buf1,pbVar15 + 1,0x20), iVar12 == 0)) {
          uVar13 = 0;
        }
        if (_Buf1 != (undefined8 *)0x0) {
          thunk_FUN_140e3676c(_Buf1);
        }
        if (0xf < uStack_68) {
          pvVar5 = (void *)CONCAT71(local_80[0]._1_7_,(undefined1)local_80[0]);
          pvVar10 = pvVar5;
          if ((0xfff < uStack_68 + 1) &&
             (pvVar10 = *(void **)((longlong)pvVar5 + -8),
             0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar10);
        }
        local_70 = 0;
        uStack_68 = 0xf;
        local_80[0]._0_1_ = 0;
        if (7 < uStack_a8) {
          pvVar10 = local_c0;
          if ((0xfff < uStack_a8 * 2 + 2) &&
             (pvVar10 = *(void **)((longlong)local_c0 + -8),
             0x1f < (ulonglong)((longlong)local_c0 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar10);
        }
        local_b0 = 0;
        uStack_a8 = 7;
        local_c0 = (void *)((ulonglong)local_c0 & 0xffffffffffff0000);
        pbVar14 = (byte *)CONCAT71(uStack_9f,local_a0);
      }
    }
  }
  if (0xf < local_88) {
    pbVar11 = pbVar14;
    if ((0xfff < local_88 + 1) &&
       (pbVar11 = *(byte **)(pbVar14 + -8), (byte *)0x1f < pbVar14 + (-8 - (longlong)pbVar11))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pbVar11);
  }
  local_90 = 0;
  local_88 = 0xf;
  local_a0 = 0;
  if (0xf < local_c8) {
    ppppuVar6 = (undefined8 ****)local_e0;
    if ((0xfff < local_c8 + 1) &&
       (ppppuVar6 = (undefined8 ****)local_e0[-1],
       0x1f < (ulonglong)((longlong)local_e0 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar6);
  }
  local_d0 = 0;
  local_c8 = 0xf;
  local_e0 = (undefined8 ***)((ulonglong)local_e0 & 0xffffffffffffff00);
  QByteArray::~QByteArray((QByteArray *)&local_e8);
  return uVar13;
}

/* [VA: 0x1403d34a0 | MOBILeditForensic.exe.c:620735] */
undefined8 *
FUN_1403d34a0(undefined8 *param_1,longlong *param_2,undefined4 *param_3,undefined8 param_4)

{
  int *piVar1;
  QString *this;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  QString *pQVar7;
  QString local_res20 [8];
  longlong local_70;
  longlong *local_68;
  undefined8 local_50 [5];
  
  *(undefined1 *)(param_1 + 1) = 0;
  *(undefined8 *)((longlong)param_1 + 0xc) = 0;
  *(undefined4 *)((longlong)param_1 + 0x14) = 0;
  *(undefined1 *)(param_1 + 3) = 1;
  *param_1 = qunlocking::CAndroidDeviceCracker::vftable;
  param_1[4] = 0;
  param_1[5] = 0;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  param_1[4] = *param_2;
  param_1[5] = param_2[1];
  param_1[6] = 0;
  param_1[7] = 0;
  *(undefined4 *)(param_1 + 8) = 1;
  *(undefined4 *)(param_1 + 9) = *param_3;
  this = (QString *)(param_3 + 2);
  pQVar7 = this;
  QString::QString((QString *)(param_1 + 10),this);
  lVar5 = FUN_140111d50(param_2,pQVar7,param_3,param_4);
  lVar5 = __RTDynamicCast(lVar5,0,&qsources::CSource::RTTI_Type_Descriptor,
                          &qsources::CDeviceSource::RTTI_Type_Descriptor,0);
  if (lVar5 != 0) {
    plVar6 = FUN_140bd48a0(lVar5,&local_70);
    lVar5 = *plVar6;
    lVar4 = plVar6[1];
    *plVar6 = 0;
    plVar6[1] = 0;
    param_1[6] = lVar5;
    plVar6 = (longlong *)param_1[7];
    param_1[7] = lVar4;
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
    if (local_68 != (longlong *)0x0) {
      LOCK();
      plVar6 = local_68 + 1;
      lVar5 = *plVar6;
      *(int *)plVar6 = (int)*plVar6 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*local_68)(local_68);
        LOCK();
        piVar1 = (int *)((longlong)local_68 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_68 + 8))(local_68);
        }
      }
    }
    plVar6 = (longlong *)param_2[1];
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
    QString::~QString(this);
    return param_1;
  }
  QString::QString(local_res20,"Only device source is supported");
  FUN_14010a2a0(local_50,local_res20);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_50,(ThrowInfo *)&DAT_1434a1fe0);
}

/* [VA: 0x1403d3680 | MOBILeditForensic.exe.c:620852] */
void FUN_1403d3680(longlong param_1)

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

/* [VA: 0x1403d36d0 | MOBILeditForensic.exe.c:620885] */
void FUN_1403d36d0(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::CAndroidDeviceCracker::vftable;
  QString::~QString((QString *)(param_1 + 10));
  plVar4 = (longlong *)param_1[7];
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
  plVar4 = (longlong *)param_1[5];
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
  *param_1 = qunlocking::CPasswordCracker::vftable;
  return;
}

/* [VA: 0x1403d6c60 | MOBILeditForensic.exe.c:623146] */
undefined8 * FUN_1403d6c60(undefined8 *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = (longlong *)param_1[5];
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
  *param_1 = qunlocking::CPasswordCracker::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403d6cf0 | MOBILeditForensic.exe.c:623183] */
undefined8 FUN_1403d6cf0(longlong param_1,QString *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  QString *pQVar5;
  undefined8 *puVar6;
  QTypedArrayData<> *local_res8;
  QString local_38 [16];
  int local_28 [2];
  QString local_20 [8];
  undefined8 local_18;
  longlong *local_10;
  
  lVar4 = FUN_140111d50((longlong *)(param_1 + 0x20),param_2,param_3,param_4);
  local_res8 = QString::fromAscii_helper("huawei",6);
  local_28[0] = 2;
  QString::QString(local_20,(QString *)&local_res8);
  pQVar5 = FUN_14039b480(local_38,param_2,local_28);
  puVar6 = FUN_140bba4b0(lVar4,&local_18,0x10,pQVar5);
  (**(code **)(*(longlong *)*puVar6 + 0xa8))();
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_10 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_10)(local_10);
      LOCK();
      piVar2 = (int *)((longlong)local_10 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  QString::~QString((QString *)&local_res8);
  return 0;
}

/* [VA: 0x1403d6dd0 | MOBILeditForensic.exe.c:623230] */
undefined8 * FUN_1403d6dd0(undefined8 *param_1,undefined8 *param_2)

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
  *param_1 = qunlocking::CMiuiPasswordCracker::vftable;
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
  QByteArray::QByteArray((QByteArray *)(param_1 + 7));
  QByteArray::QByteArray((QByteArray *)(param_1 + 8));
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

/* [VA: 0x1403d6ec0 | MOBILeditForensic.exe.c:623283] */
void FUN_1403d6ec0(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}

/* [VA: 0x1403d6ef0 | MOBILeditForensic.exe.c:623298] */
void FUN_1403d6ef0(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}

/* [VA: 0x1403d6f20 | MOBILeditForensic.exe.c:623313] */
void FUN_1403d6f20(longlong param_1)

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

/* [VA: 0x1403d6f90 | MOBILeditForensic.exe.c:623346] */
undefined8 * FUN_1403d6f90(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403d6fc0 | MOBILeditForensic.exe.c:623358] */
undefined8 * FUN_1403d6fc0(undefined8 *param_1,uint param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  QByteArray::~QByteArray((QByteArray *)(param_1 + 8));
  QByteArray::~QByteArray((QByteArray *)(param_1 + 7));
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
  piVar2 = (int *)param_1[4];
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_1403d7047;
    LOCK();
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403d7047;
  }
  FUN_1403d20c0((QMapDataBase *)param_1[4]);
LAB_1403d7047:
  *param_1 = qunlocking::CPasswordCracker::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403d7080 | MOBILeditForensic.exe.c:623408] */
undefined8 * FUN_1403d7080(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}

/* [VA: 0x1403d7090 | MOBILeditForensic.exe.c:623417] */
undefined8 * FUN_1403d7090(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}

/* [VA: 0x1403d70b0 | MOBILeditForensic.exe.c:623427] */
void FUN_1403d70b0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}

/* [VA: 0x1403d70c0 | MOBILeditForensic.exe.c:623439] */
void FUN_1403d70c0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}

/* [VA: 0x1403d70d0 | MOBILeditForensic.exe.c:623451] */
void FUN_1403d70d0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403d70dd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403d70f0 | MOBILeditForensic.exe.c:623465] */
void FUN_1403d70f0(longlong param_1)

{
  if (*(longlong *)(param_1 + 0x40) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x38) != 0) {
    clReleaseMemObject();
  }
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

/* [VA: 0x1403d7170 | MOBILeditForensic.exe.c:623495] */
void FUN_1403d7170(void)

{
  return;
}

/* [VA: 0x1403d7180 | MOBILeditForensic.exe.c:623503] */
void FUN_1403d7180(longlong param_1,QListData *param_2)

{
  void **ppvVar1;
  QString *this;
  __int64 _Var2;
  QByteArray *pQVar3;
  QByteArray local_res8 [8];
  QString local_res10 [24];
  
  ppvVar1 = QListData::at(param_2,0);
  this = (QString *)QVariant::toString(*ppvVar1);
  _Var2 = QString::toLongLong(this,(bool *)0x0,10);
  pQVar3 = (QByteArray *)QByteArray::number((__int64)local_res8,(int)_Var2);
  QByteArray::operator=((QByteArray *)(*(longlong *)(param_1 + 8) + 0x40),pQVar3);
  QByteArray::~QByteArray(local_res8);
  QString::~QString(local_res10);
  return;
}

/* [VA: 0x1403d7200 | MOBILeditForensic.exe.c:623525] */
longlong FUN_1403d7200(longlong param_1)

{
  return param_1 + 8;
}

/* [VA: 0x1403d7210 | MOBILeditForensic.exe.c:623533] */
longlong FUN_1403d7210(longlong param_1)

{
  return param_1 + 8;
}

/* [VA: 0x1403d7220 | MOBILeditForensic.exe.c:623541] */
undefined8 * FUN_1403d7220(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}

/* [VA: 0x1403d7230 | MOBILeditForensic.exe.c:623550] */
undefined8 * FUN_1403d7230(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}

/* [VA: 0x1403d7250 | MOBILeditForensic.exe.c:623560] */
TypeDescriptor * FUN_1403d7250(void)

{
  return &`private:_bool___cdecl_qunlocking::CMiuiPasswordCracker::getSalt(void)___ptr64'::__l3::
          <lambda_1>::RTTI_Type_Descriptor;
}

/* [VA: 0x1403d7260 | MOBILeditForensic.exe.c:623569] */
TypeDescriptor * FUN_1403d7260(void)

{
  return &`private:_bool___cdecl_qunlocking::CMiuiPasswordCracker::getSalt(void)___ptr64'::__l3::
          <lambda_2>::RTTI_Type_Descriptor;
}

/* [VA: 0x1403d7270 | MOBILeditForensic.exe.c:623578] */
QListData * FUN_1403d7270(undefined8 param_1,QListData *param_2)

{
  code *pcVar1;
  QString *pQVar2;
  QTypedArrayData<> *local_20;
  QTypedArrayData<> *local_18;
  QTypedArrayData<> *local_10;
  
  local_20 = QString::fromAscii_helper("utils.cl",8);
  local_18 = QString::fromAscii_helper("sha.cl",6);
  local_10 = QString::fromAscii_helper("miuiAppLock.cl",0xe);
  pcVar1 = shared_null_exref;
  *(code **)param_2 = shared_null_exref;
  if (*(int *)(pcVar1 + 4) < 3) {
    if (*(uint *)pcVar1 < 2) {
      QListData::realloc(param_2,3);
    }
    else {
      FUN_1401108f0(param_2,3);
    }
  }
  pQVar2 = (QString *)&local_20;
  do {
    FUN_14010cec0(param_2,pQVar2);
    pQVar2 = pQVar2 + 8;
  } while (pQVar2 != (QString *)&stack0xfffffffffffffff8);
  _eh_vector_destructor_iterator_(&local_20,8,3,~QString_exref);
  return param_2;
}

/* [VA: 0x1403d7350 | MOBILeditForensic.exe.c:623611] */
ulonglong FUN_1403d7350(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  QTypedArrayData<> *local_res8;
  undefined8 *local_res10;
  undefined ***local_res18;
  undefined ***local_res20;
  longlong local_a8;
  undefined8 uStack_a0;
  undefined **local_98;
  longlong local_90;
  undefined ***local_60;
  undefined **local_58 [7];
  undefined ***local_20;
  
  if (*(longlong *)(param_1 + 0x30) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_a8 = *(longlong *)(param_1 + 0x28);
  uStack_a0 = *(undefined8 *)(param_1 + 0x30);
  puVar3 = FUN_140411ae0(param_1,&local_res10,&local_a8,param_4);
  puVar2 = local_res10;
  if (local_res10 == (undefined8 *)0x0) {
    uVar4 = (ulonglong)puVar3 & 0xffffffffffffff00;
  }
  else {
    local_res18 = &local_98;
    local_98 = std::_Func_impl_no_alloc<>::vftable;
    local_60 = &local_98;
    local_res20 = local_58;
    local_58[0] = std::_Func_impl_no_alloc<>::vftable;
    local_20 = local_58;
    local_90 = param_1;
    local_res8 = QString::fromAscii_helper
                           ("SELECT value FROM \'locksettings\' WHERE name=\'lockscreen.password_salt\';"
                            ,0x47);
    uVar5 = FUN_1405de890((longlong)puVar2,(QString *)&local_res8,(longlong *)local_58,
                          (longlong *)&local_98);
    if (local_res10 != (undefined8 *)0x0) {
      uVar5 = (**(code **)*local_res10)(local_res10,1);
    }
    uVar4 = CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
  }
  return uVar4;
}

/* [VA: 0x1403d7460 | MOBILeditForensic.exe.c:623667] */
undefined8 FUN_1403d7460(longlong param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 != 1) {
    if (iVar1 == 2) {
      return 0xc;
    }
    if (iVar1 != 4) {
      return 0;
    }
  }
  return 0x14;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CMiuiPasswordCracker::loadAccessControlKeys (VA: 0x1403d7490)
 * Original Unit : MiuiAppLockCracker.cpp
 * Source Line   : MOBILeditForensic.exe.c:623686
 * REA Evidence  : ev_bbb2b5fefe4f1bc5efa807b5230a4e615be055b86657a120ae71b6f40455615f
 * Role          : Xiaomi MIUI AppLock access_control.key parser (20B SHA-1 pattern vs 72B hex + lockscreen.password_salt)
 * ========================================================================== */
undefined8 FUN_1403d7490(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong lVar8;
  ulonglong extraout_RAX;
  ulonglong uVar9;
  undefined8 *puVar10;
  QString *this;
  QTextStream *pQVar11;
  QByteArray *pQVar12;
  undefined8 uVar13;
  char *pcVar14;
  int *piVar15;
  undefined8 uVar16;
  undefined ***pppuVar17;
  int local_res8;
  undefined4 uStackX_c;
  int local_res18;
  undefined4 uStackX_1c;
  QTypedArrayData<> *local_res20;
  QTypedArrayData<> *local_118;
  QByteArray local_110 [8];
  longlong *local_108;
  undefined **local_100 [3];
  QByteArray local_e8 [8];
  longlong local_e0;
  longlong *local_d8;
  undefined **local_d0 [3];
  QByteArray local_b8 [8];
  longlong local_b0 [3];
  longlong *local_98;
  longlong local_90 [3];
  longlong *local_78;
  QString local_70 [8];
  QDateTime local_68 [8];
  QDateTime local_60 [8];
  QDateTime local_58 [16];
  QByteArray local_48 [16];
  void *local_38 [2];
  
  plVar5 = (longlong *)FUN_140111d50((longlong *)(param_1 + 0x28),param_2,param_3,param_4);
  local_res20 = QString::fromAscii_helper("/data/system/access_control_password_type.key",0x2d);
  plVar6 = FUN_14059d840(&local_e0,(QString *)&local_res20);
  local_res8 = 0;
  piVar15 = &local_res8;
  plVar7 = local_b0;
  FUN_140bbc330(plVar5,plVar7,piVar15,(longlong)plVar6);
  QString::~QString((QString *)&local_d8);
  FUN_14010aaa0(&local_e0);
  QString::~QString((QString *)&local_res20);
  plVar7 = (longlong *)FUN_140111d50((longlong *)(param_1 + 0x28),plVar7,piVar15,plVar6);
  uVar16 = CONCAT71((int7)((ulonglong)plVar6 >> 8),1);
  lVar8 = FUN_140bbb500(plVar7,local_70,local_b0,'\x01');
  lVar8 = *(longlong *)(lVar8 + 0x20);
  plVar7 = *(longlong **)((longlong)local_38[0] + 8);
  FUN_14014ff90(local_38,local_38,plVar7);
  uVar13 = 0x40;
  thunk_FUN_140e3676c(local_38[0]);
  QByteArray::~QByteArray(local_48);
  QDateTime::~QDateTime(local_58);
  QDateTime::~QDateTime(local_60);
  QDateTime::~QDateTime(local_68);
  QString::~QString(local_70);
  if (lVar8 == 0) {
    uVar9 = extraout_RAX;
    if (local_98 != (longlong *)0x0) {
      LOCK();
      puVar1 = (uint *)(local_98 + 1);
      uVar2 = *puVar1;
      uVar9 = (ulonglong)uVar2;
      *puVar1 = *puVar1 - 1;
      UNLOCK();
      if (uVar2 == 1) {
        uVar9 = (**(code **)*local_98)(local_98);
        LOCK();
        piVar15 = (int *)((longlong)local_98 + 0xc);
        iVar3 = *piVar15;
        *piVar15 = *piVar15 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          uVar9 = (**(code **)(*local_98 + 8))(local_98);
        }
      }
    }
    return uVar9 & 0xffffffffffffff00;
  }
  FUN_140301020(local_d0);
  local_d0[0] = qdrvman::CByteArrayOutputStream::vftable;
  QByteArray::QByteArray(local_b8);
  plVar5 = (longlong *)FUN_140111d50((longlong *)(param_1 + 0x28),uVar13,plVar7,uVar16);
  pppuVar17 = local_d0;
  plVar7 = local_b0;
  puVar10 = (undefined8 *)FUN_140bbca10(plVar5,local_110,plVar7,pppuVar17);
  (**(code **)(*(longlong *)*puVar10 + 0xa8))();
  if (local_108 != (longlong *)0x0) {
    LOCK();
    plVar5 = local_108 + 1;
    lVar8 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar8 == 1) {
      (**(code **)*local_108)(local_108);
      LOCK();
      piVar15 = (int *)((longlong)local_108 + 0xc);
      iVar3 = *piVar15;
      *piVar15 = *piVar15 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_108 + 8))(local_108);
      }
    }
  }
  QByteArray::QByteArray((QByteArray *)&local_118,local_b8);
  this = (QString *)QString::fromUtf8(local_110);
  QString::toLower(this);
  QString::~QString((QString *)local_110);
  QByteArray::~QByteArray((QByteArray *)&local_118);
  pcVar14 = "mixed";
  bVar4 = QString::operator==((QString *)&local_res18,"mixed");
  if (bVar4) {
    *(undefined4 *)(param_1 + 0xc) = 1;
  }
  else {
    pcVar14 = "numeric";
    bVar4 = QString::operator==((QString *)&local_res18,"numeric");
    if (bVar4) {
      *(undefined4 *)(param_1 + 0xc) = 2;
      *(undefined4 *)(param_1 + 0x10) = 4;
    }
    else {
      pcVar14 = "pattern";
      bVar4 = QString::operator==((QString *)&local_res18,"pattern");
      if (!bVar4) {
        lVar8 = FUN_1400e1f80();
        puVar10 = FUN_140565240(lVar8,(undefined8 *)&local_res8,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
                                ,0x3c);
        QTextStream::operator<<((QTextStream *)*puVar10,"Failed to parse password type");
        puVar10 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
        if (puVar10 != (undefined8 *)0x0) {
          (**(code **)*puVar10)(puVar10,1);
        }
        QString::~QString((QString *)&local_res18);
        QByteArray::~QByteArray(local_b8);
        uVar9 = FUN_140301040(local_d0);
        if (local_98 != (longlong *)0x0) {
          LOCK();
          puVar1 = (uint *)(local_98 + 1);
          uVar2 = *puVar1;
          uVar9 = (ulonglong)uVar2;
          *puVar1 = *puVar1 - 1;
          UNLOCK();
          if (uVar2 == 1) {
            uVar9 = (**(code **)*local_98)(local_98);
            LOCK();
            piVar15 = (int *)((longlong)local_98 + 0xc);
            iVar3 = *piVar15;
            *piVar15 = *piVar15 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              uVar9 = (**(code **)(*local_98 + 8))(local_98);
            }
          }
        }
        return uVar9 & 0xffffffffffffff00;
      }
      *(undefined4 *)(param_1 + 0xc) = 4;
    }
  }
  QString::~QString((QString *)&local_res18);
  QByteArray::~QByteArray(local_b8);
  FUN_140301040(local_d0);
  plVar5 = (longlong *)FUN_140111d50((longlong *)(param_1 + 0x28),pcVar14,plVar7,pppuVar17);
  local_118 = QString::fromAscii_helper("/data/system/access_control.key",0x1f);
  plVar6 = FUN_14059d840((longlong *)local_110,(QString *)&local_118);
  local_res18 = 0;
  piVar15 = &local_res18;
  plVar7 = local_90;
  FUN_140bbc330(plVar5,plVar7,piVar15,(longlong)plVar6);
  QString::~QString((QString *)&local_108);
  FUN_14010aaa0((undefined8 *)local_110);
  QString::~QString((QString *)&local_118);
  FUN_140301020(local_100);
  local_100[0] = qdrvman::CByteArrayOutputStream::vftable;
  QByteArray::QByteArray(local_e8);
  plVar5 = (longlong *)FUN_140111d50((longlong *)(param_1 + 0x28),plVar7,piVar15,plVar6);
  pppuVar17 = local_100;
  plVar7 = local_90;
  puVar10 = (undefined8 *)FUN_140bbca10(plVar5,&local_e0,plVar7,pppuVar17);
  (**(code **)(*(longlong *)*puVar10 + 0xa8))();
  if (local_d8 != (longlong *)0x0) {
    LOCK();
    plVar5 = local_d8 + 1;
    lVar8 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar8 == 1) {
      (**(code **)*local_d8)(local_d8);
      LOCK();
      piVar15 = (int *)((longlong)local_d8 + 0xc);
      iVar3 = *piVar15;
      *piVar15 = *piVar15 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_d8 + 8))(local_d8);
      }
    }
  }
  if (*(int *)(param_1 + 0xc) == 4) {
    QByteArray::QByteArray((QByteArray *)&local_res8,local_e8);
    QByteArray::operator=((QByteArray *)(param_1 + 0x38),(QByteArray *)&local_res8);
    QByteArray::~QByteArray((QByteArray *)&local_res8);
    if (*(int *)(*(longlong *)(param_1 + 0x38) + 4) != 0x14) {
      lVar8 = FUN_1400e1f80();
      puVar10 = FUN_140565240(lVar8,(undefined8 *)&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
                              ,0x47);
      pQVar11 = QTextStream::operator<<((QTextStream *)*puVar10,"Unexpected length of the key: ");
      QTextStream::operator<<(pQVar11,*(int *)(*(longlong *)(param_1 + 0x38) + 4));
      puVar10 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
      if (puVar10 != (undefined8 *)0x0) {
        (**(code **)*puVar10)(puVar10,1);
      }
      QByteArray::~QByteArray(local_e8);
      uVar9 = FUN_140301040(local_100);
      if (local_78 != (longlong *)0x0) {
        LOCK();
        puVar1 = (uint *)(local_78 + 1);
        uVar2 = *puVar1;
        uVar9 = (ulonglong)uVar2;
        *puVar1 = *puVar1 - 1;
        UNLOCK();
        if (uVar2 == 1) {
          (**(code **)*local_78)(local_78);
          LOCK();
          puVar1 = (uint *)((longlong)local_78 + 0xc);
          uVar2 = *puVar1;
          uVar9 = (ulonglong)uVar2;
          *puVar1 = *puVar1 - 1;
          UNLOCK();
          if (uVar2 == 1) {
            uVar9 = (**(code **)(*local_78 + 8))(local_78);
          }
        }
      }
      if (local_98 != (longlong *)0x0) {
        LOCK();
        puVar1 = (uint *)(local_98 + 1);
        uVar2 = *puVar1;
        uVar9 = (ulonglong)uVar2;
        *puVar1 = *puVar1 - 1;
        UNLOCK();
        if (uVar2 == 1) {
          uVar9 = (**(code **)*local_98)(local_98);
          LOCK();
          piVar15 = (int *)((longlong)local_98 + 0xc);
          iVar3 = *piVar15;
          *piVar15 = *piVar15 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            uVar9 = (**(code **)(*local_98 + 8))(local_98);
          }
        }
      }
      return uVar9 & 0xffffffffffffff00;
    }
  }
  else {
    QByteArray::QByteArray((QByteArray *)&local_res8,local_e8);
    if (*(int *)(CONCAT44(uStackX_c,local_res8) + 4) != 0x48) {
      lVar8 = FUN_1400e1f80();
      puVar10 = FUN_140565240(lVar8,(undefined8 *)&local_res18,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
                              ,0x4d);
      pQVar11 = QTextStream::operator<<((QTextStream *)*puVar10,"Unexpected length of the key: ");
      QTextStream::operator<<(pQVar11,*(int *)(CONCAT44(uStackX_c,local_res8) + 4));
      puVar10 = (undefined8 *)CONCAT44(uStackX_1c,local_res18);
      if (puVar10 != (undefined8 *)0x0) {
        (**(code **)*puVar10)(puVar10,1);
      }
      QByteArray::~QByteArray((QByteArray *)&local_res8);
      QByteArray::~QByteArray(local_e8);
      uVar9 = FUN_140301040(local_100);
      if (local_78 != (longlong *)0x0) {
        LOCK();
        puVar1 = (uint *)(local_78 + 1);
        uVar2 = *puVar1;
        uVar9 = (ulonglong)uVar2;
        *puVar1 = *puVar1 - 1;
        UNLOCK();
        if (uVar2 == 1) {
          (**(code **)*local_78)(local_78);
          LOCK();
          puVar1 = (uint *)((longlong)local_78 + 0xc);
          uVar2 = *puVar1;
          uVar9 = (ulonglong)uVar2;
          *puVar1 = *puVar1 - 1;
          UNLOCK();
          if (uVar2 == 1) {
            uVar9 = (**(code **)(*local_78 + 8))(local_78);
          }
        }
      }
      if (local_98 != (longlong *)0x0) {
        LOCK();
        puVar1 = (uint *)(local_98 + 1);
        uVar2 = *puVar1;
        uVar9 = (ulonglong)uVar2;
        *puVar1 = *puVar1 - 1;
        UNLOCK();
        if (uVar2 == 1) {
          uVar9 = (**(code **)*local_98)(local_98);
          LOCK();
          piVar15 = (int *)((longlong)local_98 + 0xc);
          iVar3 = *piVar15;
          *piVar15 = *piVar15 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            uVar9 = (**(code **)(*local_98 + 8))(local_98);
          }
        }
      }
      return uVar9 & 0xffffffffffffff00;
    }
    QByteArray::chop((QByteArray *)&local_res8,0x20);
    pQVar12 = (QByteArray *)QByteArray::fromHex((QByteArray *)&local_res18);
    QByteArray::operator=((QByteArray *)(param_1 + 0x38),pQVar12);
    QByteArray::~QByteArray((QByteArray *)&local_res18);
    uVar13 = FUN_1403d7350(param_1,pQVar12,plVar7,pppuVar17);
    if ((char)uVar13 == '\0') {
      lVar8 = FUN_1400e1f80();
      puVar10 = FUN_140565240(lVar8,(undefined8 *)&local_res18,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
                              ,0x54);
      QTextStream::operator<<((QTextStream *)*puVar10,"Failed to read salt");
      puVar10 = (undefined8 *)CONCAT44(uStackX_1c,local_res18);
      if (puVar10 != (undefined8 *)0x0) {
        (**(code **)*puVar10)(puVar10,1);
      }
      QByteArray::~QByteArray((QByteArray *)&local_res8);
      QByteArray::~QByteArray(local_e8);
      uVar9 = FUN_140301040(local_100);
      if (local_78 != (longlong *)0x0) {
        LOCK();
        puVar1 = (uint *)(local_78 + 1);
        uVar2 = *puVar1;
        uVar9 = (ulonglong)uVar2;
        *puVar1 = *puVar1 - 1;
        UNLOCK();
        if (uVar2 == 1) {
          (**(code **)*local_78)(local_78);
          LOCK();
          puVar1 = (uint *)((longlong)local_78 + 0xc);
          uVar2 = *puVar1;
          uVar9 = (ulonglong)uVar2;
          *puVar1 = *puVar1 - 1;
          UNLOCK();
          if (uVar2 == 1) {
            uVar9 = (**(code **)(*local_78 + 8))(local_78);
          }
        }
      }
      if (local_98 != (longlong *)0x0) {
        LOCK();
        puVar1 = (uint *)(local_98 + 1);
        uVar2 = *puVar1;
        uVar9 = (ulonglong)uVar2;
        *puVar1 = *puVar1 - 1;
        UNLOCK();
        if (uVar2 == 1) {
          uVar9 = (**(code **)*local_98)(local_98);
          LOCK();
          piVar15 = (int *)((longlong)local_98 + 0xc);
          iVar3 = *piVar15;
          *piVar15 = *piVar15 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            uVar9 = (**(code **)(*local_98 + 8))(local_98);
          }
        }
      }
      return uVar9 & 0xffffffffffffff00;
    }
    QByteArray::~QByteArray((QByteArray *)&local_res8);
  }
  QByteArray::~QByteArray(local_e8);
  uVar9 = FUN_140301040(local_100);
  if (local_78 != (longlong *)0x0) {
    LOCK();
    puVar1 = (uint *)(local_78 + 1);
    uVar2 = *puVar1;
    uVar9 = (ulonglong)uVar2;
    *puVar1 = *puVar1 - 1;
    UNLOCK();
    if (uVar2 == 1) {
      (**(code **)*local_78)(local_78);
      LOCK();
      puVar1 = (uint *)((longlong)local_78 + 0xc);
      uVar2 = *puVar1;
      uVar9 = (ulonglong)uVar2;
      *puVar1 = *puVar1 - 1;
      UNLOCK();
      if (uVar2 == 1) {
        uVar9 = (**(code **)(*local_78 + 8))(local_78);
      }
    }
  }
  if (local_98 != (longlong *)0x0) {
    LOCK();
    puVar1 = (uint *)(local_98 + 1);
    uVar2 = *puVar1;
    uVar9 = (ulonglong)uVar2;
    *puVar1 = *puVar1 - 1;
    UNLOCK();
    if (uVar2 == 1) {
      uVar9 = (**(code **)*local_98)(local_98);
      LOCK();
      piVar15 = (int *)((longlong)local_98 + 0xc);
      iVar3 = *piVar15;
      *piVar15 = *piVar15 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        uVar9 = (**(code **)(*local_98 + 8))(local_98);
      }
    }
  }
  return CONCAT71((int7)(uVar9 >> 8),1);
}

/* [VA: 0x1403d7d70 | MOBILeditForensic.exe.c:624124] */
bool FUN_1403d7d70(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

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
  char *pcVar12;
  int iVar13;
  longlong local_res10;
  Data *local_res18;
  QTypedArrayData<> *local_res20;
  QListData local_98 [8];
  char local_90 [8];
  longlong *local_88;
  QString local_80 [8];
  QDateTime local_78 [8];
  QDateTime local_70 [8];
  QDateTime local_68 [16];
  QByteArray local_58 [16];
  void *local_48 [3];
  
  iVar13 = 0;
  local_res18 = (Data *)shared_null_exref;
  plVar5 = (longlong *)FUN_140111d50(param_1,param_2,param_3,param_4);
  local_res20 = QString::fromAscii_helper("/data/system",0xc);
  pQVar6 = FUN_140596ab0(local_98,(QString *)&local_res20);
  local_res10._0_4_ = 0;
  plVar10 = &local_res10;
  pcVar12 = local_90;
  puVar7 = (undefined8 *)FUN_140bbbdf0(plVar5,pcVar12,(int *)plVar10,pQVar6,0,&local_res18,0);
  (**(code **)(*(longlong *)*puVar7 + 0xa8))();
  if (local_88 != (longlong *)0x0) {
    LOCK();
    plVar5 = local_88 + 1;
    lVar3 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*local_88)(local_88);
      LOCK();
      piVar1 = (int *)((longlong)local_88 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_88 + 8))(local_88);
      }
    }
  }
  FUN_14010aaa0((undefined8 *)local_98);
  QString::~QString((QString *)&local_res20);
  if (1 < *(uint *)local_res18) {
    pcVar12 = (char *)(ulonglong)*(uint *)(local_res18 + 4);
    FUN_14015c320((QListData *)&local_res18,*(uint *)(local_res18 + 4));
  }
  ppvVar8 = QListData::begin((QListData *)&local_res18);
  if (1 < *(uint *)local_res18) {
    pcVar12 = (char *)(ulonglong)*(uint *)(local_res18 + 4);
    FUN_14015c320((QListData *)&local_res18,*(uint *)(local_res18 + 4));
  }
  ppvVar9 = QListData::end((QListData *)&local_res18);
  for (; ppvVar8 != ppvVar9; ppvVar8 = ppvVar8 + 1) {
    plVar5 = *ppvVar8;
    plVar10 = (longlong *)FUN_140111d50(param_1,pcVar12,plVar10,pQVar6);
    pQVar6 = (QListData *)CONCAT71((int7)((ulonglong)pQVar6 >> 8),1);
    pQVar11 = (QString *)FUN_140bbb500(plVar10,local_80,plVar5,'\x01');
    QString::QString((QString *)&local_res10,pQVar11);
    plVar10 = *(longlong **)((longlong)local_48[0] + 8);
    FUN_14014ff90(local_48,local_48,plVar10);
    thunk_FUN_140e3676c(local_48[0]);
    QByteArray::~QByteArray(local_58);
    QDateTime::~QDateTime(local_68);
    QDateTime::~QDateTime(local_70);
    QDateTime::~QDateTime(local_78);
    QString::~QString(local_80);
    pcVar12 = "access_control_password_type.key";
    bVar4 = QString::operator==((QString *)&local_res10,"access_control_password_type.key");
    if (bVar4) {
LAB_1403d7faf:
      iVar13 = iVar13 + 1;
    }
    else {
      pcVar12 = "access_control.key";
      bVar4 = QString::operator==((QString *)&local_res10,"access_control.key");
      if (bVar4) goto LAB_1403d7faf;
    }
    QString::~QString((QString *)&local_res10);
  }
  if (*(int *)local_res18 != 0) {
    if (*(int *)local_res18 == -1) goto LAB_1403d8004;
    LOCK();
    iVar2 = *(int *)local_res18;
    *(int *)local_res18 = *(int *)local_res18 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403d8004;
  }
  FUN_14015be10(&local_res18,local_res18);
LAB_1403d8004:
  plVar10 = (longlong *)param_1[1];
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
  return iVar13 == 2;
}

/* [VA: 0x1403d8060 | MOBILeditForensic.exe.c:624254] */
undefined8 * FUN_1403d8060(longlong param_1,undefined8 *param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if ((iVar1 != 1) && (iVar1 != 2)) {
    if (iVar1 != 4) {
      FUN_1402a5460(param_2,&PTR_143021428);
      return param_2;
    }
    FUN_1402a5460(param_2,"miuiAppLockPattern");
    return param_2;
  }
  FUN_1402a5460(param_2,"miuiAppLockPassword");
  return param_2;
}

/* [VA: 0x1403d80c0 | MOBILeditForensic.exe.c:624274] */
undefined8 FUN_1403d80c0(longlong param_1,int param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  int *piVar3;
  longlong *plVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  char *pcVar10;
  longlong *plVar11;
  longlong *local_res8;
  int local_res10 [2];
  longlong local_58;
  longlong *local_50;
  longlong *local_48;
  
  plVar11 = (longlong *)0x0;
  local_res10[0] = param_2;
  local_res8 = (longlong *)FUN_140e361a4(0x48);
  if (local_res8 != (longlong *)0x0) {
    *local_res8 = 0;
    local_res8[1] = 0;
    *(undefined4 *)(local_res8 + 1) = 1;
    *(undefined4 *)((longlong)local_res8 + 0xc) = 1;
    *local_res8 = (longlong)std::_Ref_count_obj2<>::vftable;
    local_res8[2] = 0;
    local_res8[3] = 0;
    local_res8[4] = 0;
    local_res8[5] = 0;
    local_res8[6] = 0;
    local_res8[7] = 0;
    local_res8[2] = 0;
    local_res8[3] = 0;
    local_res8[4] = 0;
    local_res8[5] = 0;
    local_res8[6] = 0;
    local_res8[7] = 0;
    local_res8[8] = 0;
    plVar11 = local_res8;
  }
  plVar1 = plVar11 + 2;
  local_50 = plVar1;
  local_48 = plVar11;
  lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
  if (plVar11 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar11 + 1) = (int)plVar11[1] + 1;
    UNLOCK();
  }
  *(longlong **)(lVar6 + 0x18) = plVar1;
  plVar4 = *(longlong **)(lVar6 + 0x20);
  *(longlong **)(lVar6 + 0x20) = plVar11;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar3 = (int *)((longlong)plVar4 + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  uVar7 = FUN_1403d08d0(param_1,param_2);
  if ((char)uVar7 != '\0') {
    iVar5 = *(int *)(*(longlong *)(param_1 + 0x38) + 4);
    puVar8 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    lVar6 = clCreateBuffer(*puVar8,4,(longlong)iVar5,0,&local_res8);
    plVar4 = plVar11 + 8;
    if (plVar4 == &local_58) {
      if (lVar6 != 0) {
        clReleaseMemObject(lVar6);
      }
    }
    else {
      if (*plVar4 != 0) {
        clReleaseMemObject();
      }
      *plVar4 = lVar6;
    }
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),4,8,plVar4);
    if (iVar5 == 0) {
      pcVar10 = QByteArray::data((QByteArray *)(param_1 + 0x38));
      iVar5 = clEnqueueWriteBuffer
                        (*plVar1,*plVar4,1,0,(longlong)*(int *)(*(longlong *)(param_1 + 0x38) + 4),
                         pcVar10,0,0,0);
      if (iVar5 == 0) {
        if (1 < *(int *)(param_1 + 0xc) - 1U) {
LAB_1403d8514:
          uVar7 = 1;
          goto LAB_1403d843b;
        }
        iVar5 = *(int *)(*(longlong *)(param_1 + 0x40) + 4);
        puVar8 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar8,4,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar11 + 7,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),5,8,plVar11 + 7);
        if (iVar5 == 0) {
          pcVar10 = QByteArray::data((QByteArray *)(param_1 + 0x40));
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar11[7],1,0,
                             (longlong)*(int *)(*(longlong *)(param_1 + 0x40) + 4),pcVar10,0,0,0);
          if (iVar5 == 0) goto LAB_1403d8514;
          lVar6 = FUN_1400e1f80();
          puVar8 = FUN_140565240(lVar6,&local_res8,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
                                 ,0xb3);
          pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
          QTextStream::operator<<(pQVar9,iVar5);
        }
        else {
          lVar6 = FUN_1400e1f80();
          puVar8 = FUN_140565240(lVar6,&local_res8,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
                                 ,0xb2);
          pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
          QTextStream::operator<<(pQVar9,iVar5);
        }
      }
      else {
        lVar6 = FUN_1400e1f80();
        puVar8 = FUN_140565240(lVar6,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
                               ,0xae);
        pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
        QTextStream::operator<<(pQVar9,iVar5);
      }
    }
    else {
      lVar6 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MiuiAppLockCracker.cpp"
                             ,0xad);
      pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"openCL fail: ");
      QTextStream::operator<<(pQVar9,iVar5);
    }
    if (local_res8 != (longlong *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
  }
  uVar7 = 0;
LAB_1403d843b:
  if (plVar11 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar11 + 1;
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar11)(plVar11);
      LOCK();
      piVar3 = (int *)((longlong)plVar11 + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar11 + 8))(plVar11);
      }
    }
  }
  return uVar7;
}

/* [VA: 0x1403d8520 | MOBILeditForensic.exe.c:624455] */
ulonglong FUN_1403d8520(longlong param_1,QString *param_2)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  QByteArray local_res8 [8];
  longlong local_18 [2];
  
  QString::toUtf8(param_2);
  uVar6 = 0;
  if (*(int *)(param_1 + 0xc) == 4) {
    pcVar2 = QByteArray::begin(local_res8);
    pcVar3 = QByteArray::end(local_res8);
    uVar4 = (longlong)pcVar3 - (longlong)pcVar2;
    if (pcVar3 < pcVar2) {
      uVar4 = uVar6;
    }
    if ((uVar4 != 0) && (0x3f < uVar4)) {
      uVar5 = uVar6;
      do {
        *pcVar2 = *pcVar2 + -0x31;
        pcVar2[1] = pcVar2[1] + -0x31;
        pcVar2[2] = pcVar2[2] + -0x31;
        pcVar2[3] = pcVar2[3] + -0x31;
        pcVar2[4] = pcVar2[4] + -0x31;
        pcVar2[5] = pcVar2[5] + -0x31;
        pcVar2[6] = pcVar2[6] + -0x31;
        pcVar2[7] = pcVar2[7] + -0x31;
        pcVar2[8] = pcVar2[8] + -0x31;
        pcVar2[9] = pcVar2[9] + -0x31;
        pcVar2[10] = pcVar2[10] + -0x31;
        pcVar2[0xb] = pcVar2[0xb] + -0x31;
        pcVar2[0xc] = pcVar2[0xc] + -0x31;
        pcVar2[0xd] = pcVar2[0xd] + -0x31;
        pcVar2[0xe] = pcVar2[0xe] + -0x31;
        pcVar2[0xf] = pcVar2[0xf] + -0x31;
        pcVar2[0x10] = pcVar2[0x10] + -0x31;
        pcVar2[0x11] = pcVar2[0x11] + -0x31;
        pcVar2[0x12] = pcVar2[0x12] + -0x31;
        pcVar2[0x13] = pcVar2[0x13] + -0x31;
        pcVar2[0x14] = pcVar2[0x14] + -0x31;
        pcVar2[0x15] = pcVar2[0x15] + -0x31;
        pcVar2[0x16] = pcVar2[0x16] + -0x31;
        pcVar2[0x17] = pcVar2[0x17] + -0x31;
        pcVar2[0x18] = pcVar2[0x18] + -0x31;
        pcVar2[0x19] = pcVar2[0x19] + -0x31;
        pcVar2[0x1a] = pcVar2[0x1a] + -0x31;
        pcVar2[0x1b] = pcVar2[0x1b] + -0x31;
        pcVar2[0x1c] = pcVar2[0x1c] + -0x31;
        pcVar2[0x1d] = pcVar2[0x1d] + -0x31;
        pcVar2[0x1e] = pcVar2[0x1e] + -0x31;
        pcVar2[0x1f] = pcVar2[0x1f] + -0x31;
        pcVar2[0x20] = pcVar2[0x20] + -0x31;
        pcVar2[0x21] = pcVar2[0x21] + -0x31;
        pcVar2[0x22] = pcVar2[0x22] + -0x31;
        pcVar2[0x23] = pcVar2[0x23] + -0x31;
        pcVar2[0x24] = pcVar2[0x24] + -0x31;
        pcVar2[0x25] = pcVar2[0x25] + -0x31;
        pcVar2[0x26] = pcVar2[0x26] + -0x31;
        pcVar2[0x27] = pcVar2[0x27] + -0x31;
        pcVar2[0x28] = pcVar2[0x28] + -0x31;
        pcVar2[0x29] = pcVar2[0x29] + -0x31;
        pcVar2[0x2a] = pcVar2[0x2a] + -0x31;
        pcVar2[0x2b] = pcVar2[0x2b] + -0x31;
        pcVar2[0x2c] = pcVar2[0x2c] + -0x31;
        pcVar2[0x2d] = pcVar2[0x2d] + -0x31;
        pcVar2[0x2e] = pcVar2[0x2e] + -0x31;
        pcVar2[0x2f] = pcVar2[0x2f] + -0x31;
        pcVar2[0x30] = pcVar2[0x30] + -0x31;
        pcVar2[0x31] = pcVar2[0x31] + -0x31;
        pcVar2[0x32] = pcVar2[0x32] + -0x31;
        pcVar2[0x33] = pcVar2[0x33] + -0x31;
        pcVar2[0x34] = pcVar2[0x34] + -0x31;
        pcVar2[0x35] = pcVar2[0x35] + -0x31;
        pcVar2[0x36] = pcVar2[0x36] + -0x31;
        pcVar2[0x37] = pcVar2[0x37] + -0x31;
        pcVar2[0x38] = pcVar2[0x38] + -0x31;
        pcVar2[0x39] = pcVar2[0x39] + -0x31;
        pcVar2[0x3a] = pcVar2[0x3a] + -0x31;
        pcVar2[0x3b] = pcVar2[0x3b] + -0x31;
        pcVar2[0x3c] = pcVar2[0x3c] + -0x31;
        pcVar2[0x3d] = pcVar2[0x3d] + -0x31;
        pcVar2[0x3e] = pcVar2[0x3e] + -0x31;
        pcVar2[0x3f] = pcVar2[0x3f] + -0x31;
        pcVar2 = pcVar2 + 0x40;
        uVar5 = uVar5 + 0x40;
      } while (uVar5 != (uVar4 & 0xffffffffffffffc0));
    }
    for (; pcVar2 != pcVar3; pcVar2 = pcVar2 + 1) {
      *pcVar2 = *pcVar2 + -0x31;
    }
  }
  else {
    QByteArray::append(local_res8,(QByteArray *)(param_1 + 0x40));
  }
  QCryptographicHash::hash((QByteArray *)local_18,(Algorithm)local_res8);
  iVar1 = *(int *)(local_18[0] + 4);
  if (iVar1 == *(int *)(*(longlong *)(param_1 + 0x38) + 4)) {
    pcVar2 = QByteArray::constData((QByteArray *)(param_1 + 0x38));
    pcVar3 = QByteArray::constData((QByteArray *)local_18);
    iVar1 = memcmp(pcVar3,pcVar2,(longlong)iVar1);
    if (iVar1 == 0) goto LAB_1403d8650;
  }
  uVar6 = 1;
LAB_1403d8650:
  QByteArray::~QByteArray((QByteArray *)local_18);
  QByteArray::~QByteArray(local_res8);
  return uVar6;
}

/* [VA: 0x1403d8680 | MOBILeditForensic.exe.c:624571] */
longlong FUN_1403d8680(undefined8 *param_1,undefined8 *param_2)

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

/* [VA: 0x1403d86d0 | MOBILeditForensic.exe.c:624601] */
undefined8 * FUN_1403d86d0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined1 *puVar1;
  ulonglong _Size;
  size_t _Size_00;
  undefined1 *puVar2;
  longlong lVar3;
  ulonglong uVar4;
  undefined8 *puVar5;
  undefined8 *_Dst;
  ulonglong uVar6;
  
  _Size = param_3[2];
  puVar5 = (undefined8 *)0x0;
  _Size_00 = param_2[2];
  if (0x7fffffffffffffff - _Size_00 < _Size) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  if (0xf < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  *param_1 = 0;
  param_1[1] = 0;
  uVar6 = _Size_00 + _Size;
  param_1[2] = 0;
  uVar4 = 0xf;
  param_1[3] = 0;
  _Dst = param_1;
  if (uVar6 < 0x10) goto LAB_1403d87c6;
  uVar4 = uVar6 | 0xf;
  if (uVar4 < 0x8000000000000000) {
    if (uVar4 < 0x16) {
      uVar4 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar4 + 1);
    if (puVar1 != (undefined1 *)0x0) {
      if ((undefined1 *)0xfff < puVar1) {
        puVar2 = (undefined1 *)(uVar4 + 0x28);
        if (puVar2 <= puVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_1403d876b;
      }
      puVar5 = (undefined8 *)FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    uVar4 = 0x7fffffffffffffff;
    puVar2 = &DAT_8000000000000027;
LAB_1403d876b:
    lVar3 = FUN_140e361a4((size_t)puVar2);
    if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    puVar5 = (undefined8 *)(lVar3 + 0x27U & 0xffffffffffffffe0);
    puVar5[-1] = lVar3;
  }
  *param_1 = puVar5;
  _Dst = puVar5;
LAB_1403d87c6:
  param_1[2] = uVar6;
  param_1[3] = uVar4;
  memcpy(_Dst,param_2,_Size_00);
  memcpy((void *)((longlong)_Dst + _Size_00),param_3,_Size);
  *(undefined1 *)((longlong)_Dst + uVar6) = 0;
  return param_1;
}

/* [VA: 0x1403d8820 | MOBILeditForensic.exe.c:624678] */
undefined8 *
FUN_1403d8820(undefined8 *param_1,int param_2,undefined8 *param_3,undefined8 *param_4,
             longlong *param_5,longlong *param_6,longlong *param_7)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  FUN_1403d2fd0(param_1,param_3[1],'\0');
  puVar2 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar2 = (undefined8 *)*param_1;
  }
  uVar1 = FUN_1405db0c0(param_2,*param_3,(undefined8 *)param_3[1],*param_4,(undefined8 *)param_4[1],
                        puVar2,(undefined8 *)param_1[2],*param_5,param_5[1],*param_6,param_6[1],
                        *param_7,param_7[1]);
  FUN_1403d2fd0(param_1,uVar1,'\0');
  return param_1;
}

/* [VA: 0x1403ddf00 | MOBILeditForensic.exe.c:627790] */
undefined8 * FUN_1403ddf00(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *(undefined1 *)(param_1 + 1) = 0;
  *(undefined8 *)((longlong)param_1 + 0xc) = 0;
  *(undefined4 *)((longlong)param_1 + 0x14) = 0;
  *(undefined1 *)(param_1 + 3) = 1;
  *param_1 = qunlocking::CSmartSwitchBackupCracker::vftable;
  param_1[4] = 0;
  param_1[5] = 0;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  param_1[4] = *param_2;
  param_1[5] = param_2[1];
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

/* [VA: 0x1403ddfb0 | MOBILeditForensic.exe.c:627839] */
undefined8 * FUN_1403ddfb0(undefined8 *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = (longlong *)param_1[5];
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
  *param_1 = qunlocking::CPasswordCracker::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403de040 | MOBILeditForensic.exe.c:627876] */
undefined1 FUN_1403de040(void)

{
  return 0;
}

/* [VA: 0x1403de050 | MOBILeditForensic.exe.c:627884] */
undefined8 FUN_1403de050(longlong param_1,QString *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  QString *pQVar5;
  undefined8 *puVar6;
  QTypedArrayData<> *local_res8;
  QString local_38 [16];
  int local_28 [2];
  QString local_20 [8];
  undefined8 local_18;
  longlong *local_10;
  
  lVar4 = FUN_14016fa80((longlong *)(param_1 + 0x20),param_2,param_3,param_4);
  local_res8 = QString::fromAscii_helper("smartswitch",0xb);
  local_28[0] = 2;
  QString::QString(local_20,(QString *)&local_res8);
  pQVar5 = FUN_14039b480(local_38,param_2,local_28);
  puVar6 = FUN_140bba4b0(lVar4,&local_18,0x10,pQVar5);
  (**(code **)(*(longlong *)*puVar6 + 0xa8))();
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_10 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_10)(local_10);
      LOCK();
      piVar2 = (int *)((longlong)local_10 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  QString::~QString((QString *)&local_res8);
  return 0;
}

/* [VA: 0x1403de130 | MOBILeditForensic.exe.c:627931] */
QMetaObject * FUN_1403de130(longlong param_1)

{
  QMetaObject *pQVar1;
  
  if (*(longlong *)(*(QObjectData **)(param_1 + 8) + 0x28) != 0) {
                    // WARNING: Could not recover jumptable at 0x0001403de13b. Too many branches
                    // WARNING: Treating indirect jump as call
    pQVar1 = QObjectData::dynamicMetaObject(*(QObjectData **)(param_1 + 8));
    return pQVar1;
  }
  return (QMetaObject *)&DAT_1434e8248;
}

/* [VA: 0x1403de150 | MOBILeditForensic.exe.c:627947] */
int FUN_1403de150(QObject *param_1,Call param_2,int param_3,void **param_4)

{
  int iVar1;
  QString *pQVar2;
  QString local_18 [16];
  
  iVar1 = QObject::qt_metacall(param_1,param_2,param_3,param_4);
  if (-1 < iVar1) {
    if (param_2 == 0) {
      if (iVar1 < 2) {
        if (iVar1 == 0) {
          pQVar2 = (QString *)QString::QString(local_18,param_4[1]);
          FUN_140393580((longlong)param_1,pQVar2);
        }
        else if (iVar1 == 1) {
          FUN_140393560((longlong)param_1);
        }
      }
    }
    else {
      if (param_2 != 0xc) {
        return iVar1;
      }
      if (iVar1 < 2) {
        *(undefined4 *)*param_4 = 0xffffffff;
      }
    }
    iVar1 = iVar1 + -2;
  }
  return iVar1;
}

/* [VA: 0x1403de1e0 | MOBILeditForensic.exe.c:627982] */
QObject * FUN_1403de1e0(QObject *param_1,char *param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  char *pcVar4;
  QObject *pQVar5;
  
  if (param_2 == (char *)0x0) {
    return (QObject *)0x0;
  }
  pcVar4 = param_2;
  do {
    cVar1 = *pcVar4;
    cVar2 = pcVar4[(longlong)s_qunlocking__CUnlockingPackage_1434e81f8 - (longlong)param_2];
    if (cVar1 != cVar2) break;
    pcVar4 = pcVar4 + 1;
  } while (cVar2 != '\0');
  if (cVar1 == cVar2) {
    return param_1;
  }
  iVar3 = strcmp(param_2,"qutils::CSingleton<CUnlockingPackage>");
  if (iVar3 == 0) {
    pQVar5 = param_1 + 0x10;
    if (param_1 == (QObject *)0x0) {
      pQVar5 = (QObject *)0x0;
    }
    return pQVar5;
  }
                    // WARNING: Could not recover jumptable at 0x0001403de270. Too many branches
                    // WARNING: Treating indirect jump as call
  pQVar5 = QObject::qt_metacast(param_1,param_2);
  return pQVar5;
}

/* [VA: 0x1403de280 | MOBILeditForensic.exe.c:628020] */
void FUN_1403de280(longlong param_1,int param_2,int param_3,longlong param_4)

{
  QString *pQVar1;
  QString local_18 [16];
  
  if (param_2 == 0) {
    if (param_3 == 0) {
      pQVar1 = (QString *)QString::QString(local_18,*(QString **)(param_4 + 8));
      FUN_140393580(param_1,pQVar1);
    }
    else if (param_3 == 1) {
      FUN_140393560(param_1);
      return;
    }
  }
  return;
}
