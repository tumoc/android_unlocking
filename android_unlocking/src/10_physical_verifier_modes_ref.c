/*
 * File: 10_physical_verifier_modes_ref.c
 * Subsystem: Case 2 Physical Dump Verification Reference (Modes 2..8: TEE Gatekeeper HMAC, spblob AES-GCM, FDE RSA-2048)
 * Original Units: PhysicalCracker.cpp
 * VA Ranges: 0x1403d8930..0x1403dcf60
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x1403d8930 | MOBILeditForensic.exe.c:624705] */
undefined8 * FUN_1403d8930(undefined8 *param_1,undefined8 *param_2,undefined4 *param_3)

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
  *param_1 = qunlocking::CPhysicalCracker::vftable;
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
  *(undefined4 *)(param_1 + 7) = *param_3;
  QString::QString((QString *)(param_1 + 8),(QString *)(param_3 + 2));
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
  QString::~QString((QString *)(param_3 + 2));
  return param_1;
}

/* [VA: 0x1403d8a10 | MOBILeditForensic.exe.c:624758] */
void FUN_1403d8a10(QByteArray *param_1)

{
  QByteArray::~QByteArray(param_1 + 8);
                    // WARNING: Could not recover jumptable at 0x0001403d8a2b. Too many branches
                    // WARNING: Treating indirect jump as call
  QByteArray::~QByteArray(param_1);
  return;
}

/* [VA: 0x1403d8a50 | MOBILeditForensic.exe.c:624770] */
void FUN_1403d8a50(longlong param_1)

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

/* [VA: 0x1403d8aa0 | MOBILeditForensic.exe.c:624803] */
void FUN_1403d8aa0(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::CPhysicalCracker::vftable;
  QString::~QString((QString *)(param_1 + 8));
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
    if (*piVar2 == -1) goto LAB_1403d8b20;
    LOCK();
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403d8b20;
  }
  FUN_1403d20c0((QMapDataBase *)param_1[4]);
LAB_1403d8b20:
  *param_1 = qunlocking::CPasswordCracker::vftable;
  return;
}

/* [VA: 0x1403d8b40 | MOBILeditForensic.exe.c:624850] */
undefined8 * FUN_1403d8b40(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403d8b70 | MOBILeditForensic.exe.c:624862] */
undefined8 * FUN_1403d8b70(undefined8 *param_1,uint param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::CPhysicalCracker::vftable;
  QString::~QString((QString *)(param_1 + 8));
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
    if (*piVar2 == -1) goto LAB_1403d8bf7;
    LOCK();
    iVar3 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403d8bf7;
  }
  FUN_1403d20c0((QMapDataBase *)param_1[4]);
LAB_1403d8bf7:
  *param_1 = qunlocking::CPasswordCracker::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x1403d8c30 | MOBILeditForensic.exe.c:624912] */
void FUN_1403d8c30(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403d8c3d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x1403d8c50 | MOBILeditForensic.exe.c:624926] */
void FUN_1403d8c50(longlong param_1)

{
  if (*(longlong *)(param_1 + 0x78) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x70) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x68) != 0) {
    clReleaseMemObject();
  }
  if (*(longlong *)(param_1 + 0x60) != 0) {
    clReleaseMemObject();
  }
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

/* [VA: 0x1403d8d30 | MOBILeditForensic.exe.c:624977] */
undefined8 * FUN_1403d8d30(undefined8 *param_1,undefined8 *param_2)

{
  size_t _Size;
  longlong lVar1;
  undefined8 *puVar2;
  byte local_res8;
  
  _Size = param_2[2];
  if (0xf < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  lVar1 = param_1[2];
  if (_Size <= (ulonglong)(param_1[3] - lVar1)) {
    param_1[2] = _Size + lVar1;
    puVar2 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar2 = (undefined8 *)*param_1;
    }
    memmove((void *)((longlong)puVar2 + lVar1),param_2,_Size);
    *(undefined1 *)((longlong)puVar2 + lVar1 + _Size) = 0;
    return param_1;
  }
  puVar2 = FUN_140305a70(param_1,_Size,(ulonglong)local_res8,param_2,_Size);
  return puVar2;
}

/* [VA: 0x1403d8de0 | MOBILeditForensic.exe.c:625006] */
QListData * FUN_1403d8de0(undefined8 param_1,QListData *param_2)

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
  local_20 = QString::fromAscii_helper("pbkdf2.cl",9);
  local_18 = QString::fromAscii_helper("scrypt.cl",9);
  local_10 = QString::fromAscii_helper("androidPhysical.cl",0x12);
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

/* [VA: 0x1403d8ef0 | MOBILeditForensic.exe.c:625043] */
QByteArray * FUN_1403d8ef0(longlong param_1,QByteArray *param_2,uint param_3,int param_4)

{
  byte bVar1;
  uint uVar2;
  Algorithm AVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined *puVar6;
  QByteArray *pQVar7;
  QByteRef *pQVar8;
  int iVar9;
  ulonglong uVar10;
  int iVar11;
  longlong local_res8;
  QByteArray *local_res10;
  QByteArray local_60 [8];
  QByteArray local_58 [8];
  QByteArray local_50 [8];
  QByteArray local_48 [8];
  basic_string<> local_40 [24];
  
  uVar10 = (ulonglong)param_3;
  iVar11 = 0;
  local_res10 = param_2;
  QByteArray::QByteArray((QByteArray *)&local_res8);
  lVar4 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar5 = (longlong *)FUN_1403a5c80(lVar4);
  uVar2 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  puVar6 = FUN_1403ec310(plVar5,uVar2);
  if (*(ulonglong *)(puVar6 + 0x50) < 0x41) {
    pQVar7 = (QByteArray *)QByteArray::fromStdString(local_40);
    QByteArray::operator=((QByteArray *)&local_res8,pQVar7);
    QByteArray::~QByteArray((QByteArray *)local_40);
    pQVar7 = (QByteArray *)
             QByteArray::QByteArray((QByteArray *)local_40,0x40 - *(int *)(local_res8 + 4),'\0');
    QByteArray::append((QByteArray *)&local_res8,pQVar7);
  }
  else {
    AVar3 = QByteArray::fromStdString(local_40);
    pQVar7 = (QByteArray *)QCryptographicHash::hash(local_48,AVar3);
    QByteArray::operator=((QByteArray *)&local_res8,pQVar7);
    QByteArray::~QByteArray(local_48);
  }
  QByteArray::~QByteArray((QByteArray *)local_40);
  QByteArray::QByteArray(local_60);
  iVar9 = 0;
  do {
    pQVar8 = (QByteRef *)QByteArray::operator[]((QByteArray *)&local_res8,(int)local_40);
    bVar1 = QByteRef::operator_char(pQVar8);
    QByteArray::append(local_60,bVar1 ^ 0x5c);
    iVar9 = iVar9 + 1;
  } while (iVar9 < 0x40);
  pQVar7 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_40,0x20,'\0');
  QByteArray::append(local_60,pQVar7);
  QByteArray::~QByteArray((QByteArray *)local_40);
  QByteArray::QByteArray((QByteArray *)&local_res10);
  do {
    pQVar8 = (QByteRef *)QByteArray::operator[]((QByteArray *)&local_res8,(int)local_40);
    bVar1 = QByteRef::operator_char(pQVar8);
    QByteArray::append((QByteArray *)&local_res10,bVar1 ^ 0x36);
    iVar11 = iVar11 + 1;
  } while (iVar11 < 0x40);
  pQVar7 = (QByteArray *)QByteArray::fromStdString(local_40);
  QByteArray::append((QByteArray *)&local_res10,pQVar7);
  QByteArray::~QByteArray((QByteArray *)local_40);
  pQVar7 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_40,param_4,'\0');
  QByteArray::append((QByteArray *)&local_res10,pQVar7);
  QByteArray::~QByteArray((QByteArray *)local_40);
  pQVar7 = (QByteArray *)QByteArray::fromStdString(local_40);
  QByteArray::append((QByteArray *)&local_res10,pQVar7);
  QByteArray::~QByteArray((QByteArray *)local_40);
  uVar2 = *(uint *)(local_res10 + 4) & 0x80000003;
  if ((int)uVar2 < 0) {
    uVar2 = (uVar2 - 1 | 0xfffffffc) + 1;
  }
  if (uVar2 != 0) {
    pQVar7 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_40,4 - uVar2,'\0');
    QByteArray::append((QByteArray *)&local_res10,pQVar7);
    QByteArray::~QByteArray((QByteArray *)local_40);
  }
  QByteArray::QByteArray(local_50);
  QByteArray::QByteArray(local_58);
  if (0 < (int)param_3) {
    do {
      QByteArray::append(local_50,local_60);
      QByteArray::append(local_58,(QByteArray *)&local_res10);
      uVar10 = uVar10 - 1;
    } while (uVar10 != 0);
  }
  QByteArray::QByteArray(param_2,local_50);
  QByteArray::QByteArray(param_2 + 8,local_58);
  QByteArray::~QByteArray(local_58);
  QByteArray::~QByteArray(local_50);
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  QByteArray::~QByteArray(local_60);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  return param_2;
}

/* [VA: 0x1403d9210 | MOBILeditForensic.exe.c:625145] */
QByteArray * FUN_1403d9210(longlong param_1,QByteArray *param_2,uint param_3,int param_4)

{
  uint uVar1;
  longlong lVar2;
  longlong *plVar3;
  QByteArray *pQVar4;
  QByteArray *pQVar5;
  ulonglong uVar6;
  longlong local_res8;
  QByteArray *local_res10;
  QByteArray local_30 [8];
  basic_string<> local_28 [8];
  QByteArray local_20 [8];
  
  uVar6 = (ulonglong)param_3;
  local_res10 = param_2;
  lVar2 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar3 = (longlong *)FUN_1403a5c80(lVar2);
  uVar1 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  FUN_1403ec310(plVar3,uVar1);
  pQVar4 = (QByteArray *)QByteArray::QByteArray(local_20,param_4,'\0');
  pQVar5 = (QByteArray *)QByteArray::fromStdString(local_28);
  pQVar5 = (QByteArray *)QByteArray::QByteArray(local_30,pQVar5);
  pQVar4 = QByteArray::append(pQVar5,pQVar4);
  QByteArray::QByteArray((QByteArray *)&local_res8,pQVar4);
  QByteArray::~QByteArray(local_30);
  QByteArray::~QByteArray((QByteArray *)local_28);
  QByteArray::~QByteArray(local_20);
  uVar1 = *(uint *)(local_res8 + 4) & 0x80000003;
  if ((int)uVar1 < 0) {
    uVar1 = (uVar1 - 1 | 0xfffffffc) + 1;
  }
  if (uVar1 != 0) {
    QByteArray::insert((QByteArray *)&local_res8,*(uint *)(local_res8 + 4),4 - uVar1,'\0');
  }
  QByteArray::QByteArray(param_2);
  if (0 < (int)param_3) {
    do {
      QByteArray::append(param_2,(QByteArray *)&local_res8);
      uVar6 = uVar6 - 1;
    } while (uVar6 != 0);
  }
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  return param_2;
}

/* [VA: 0x1403d9370 | MOBILeditForensic.exe.c:625194] */
longlong FUN_1403d9370(longlong param_1)

{
  uint uVar1;
  longlong lVar2;
  longlong *plVar3;
  undefined4 *puVar4;
  undefined8 *puVar5;
  undefined8 *local_res8;
  
  lVar2 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar3 = (longlong *)FUN_1403a5c80(lVar2);
  uVar1 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  puVar4 = (undefined4 *)FUN_1403ec310(plVar3,uVar1);
  lVar2 = *(longlong *)(puVar4 + 0xc) + 0xc4 +
          (*(longlong *)(puVar4 + 2) + *(longlong *)(puVar4 + 6) + 1) * *(longlong *)(puVar4 + 4) *
          0x80;
  switch(*puVar4) {
  case 0:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x176);
    QTextStream::operator<<((QTextStream *)*puVar5,"Unsupported brute force option");
    break;
  default:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x17a);
    QTextStream::operator<<((QTextStream *)*puVar5,"Unknown brute force option");
    if (local_res8 == (undefined8 *)0x0) {
      return 1;
    }
    (**(code **)*local_res8)(local_res8,1);
    return 1;
  case 2:
    return *(longlong *)(puVar4 + 0x1c) + 0xc0;
  case 3:
    return *(longlong *)(puVar4 + 0x1c) + 0xe0 + *(longlong *)(puVar4 + 0x24);
  case 4:
    return *(longlong *)(puVar4 + 0x1c) + 0xf4 + lVar2;
  case 5:
    return *(longlong *)(puVar4 + 0x24) + 0x114 + *(longlong *)(puVar4 + 0x1c) + lVar2;
  case 6:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x168);
    QTextStream::operator<<((QTextStream *)*puVar5,"FbeSyntheticWithoutGatekeeper is not supported")
    ;
    break;
  case 7:
    return lVar2 + 0x14;
  case 8:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x16e);
    QTextStream::operator<<((QTextStream *)*puVar5,"FdeScryptKeymaster is not supported");
    break;
  case 9:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x172);
    QTextStream::operator<<((QTextStream *)*puVar5,"FdePbkdf2 is not supported");
  }
  if (local_res8 == (undefined8 *)0x0) {
    return 1;
  }
  (**(code **)*local_res8)(local_res8,1);
  return 1;
}

/* [VA: 0x1403d9610 | MOBILeditForensic.exe.c:625271] */
ulonglong FUN_1403d9610(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  uint uVar2;
  uint uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  longlong *plVar7;
  int *piVar8;
  undefined8 *local_res8;
  undefined8 local_18;
  undefined8 uStack_10;
  
  lVar4 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  lVar4 = FUN_1403a5c80(lVar4);
  if (lVar4 == 0) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x38);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"No AndroidDecrypt");
  }
  else {
    uVar3 = QString::toUInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
    lVar4 = FUN_14019fd10((longlong *)(param_1 + 0x28));
    plVar7 = (longlong *)FUN_1403a5c80(lVar4);
    piVar8 = (int *)FUN_1403ec310(plVar7,uVar3);
    if (*piVar8 != 1) {
      if (*(longlong *)(param_1 + 0x30) != 0) {
        LOCK();
        piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_18 = *(undefined8 *)(param_1 + 0x28);
      uStack_10 = *(undefined8 *)(param_1 + 0x30);
      FUN_140412dc0(param_1,&local_18,uVar3,param_4);
      uVar3 = piVar8[1];
      if (uVar3 == 0xe) {
        uVar3 = 0;
      }
      else {
        uVar2 = uVar3 & 2 | 1;
        if ((uVar3 & 4) == 0) {
          uVar2 = uVar3 & 2;
        }
        uVar3 = uVar2 | 4;
        if ((*(byte *)(piVar8 + 1) & 8) == 0) {
          uVar3 = uVar2;
        }
      }
      *(uint *)(param_1 + 0xc) = uVar3;
    }
    switch(*piVar8) {
    case 0:
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                             ,0x53);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Cannot init brute force params");
      break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
      return CONCAT71((int7)(int3)((uint)*piVar8 >> 8),1);
    case 9:
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                             ,0x4f);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"FdePbkdf2 is not supported");
      break;
    default:
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                             ,0x57);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Unknown brute force option");
    }
  }
  if (local_res8 != (undefined8 *)0x0) {
    pQVar6 = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
  }
  return (ulonglong)pQVar6 & 0xffffffffffffff00;
}

/* [VA: 0x1403d9850 | MOBILeditForensic.exe.c:625366] */
undefined8 * FUN_1403d9850(longlong param_1,undefined8 *param_2)

{
  uint uVar1;
  longlong lVar2;
  longlong *plVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined8 *puVar6;
  undefined8 *local_res8;
  
  lVar2 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar3 = (longlong *)FUN_1403a5c80(lVar2);
  uVar1 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  puVar4 = (undefined4 *)FUN_1403ec310(plVar3,uVar1);
  switch(*puVar4) {
  case 0:
    lVar2 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x14a);
    QTextStream::operator<<((QTextStream *)*puVar6,"Unsupported brute force option");
    goto LAB_1403d9b6d;
  default:
    lVar2 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x14e);
    QTextStream::operator<<((QTextStream *)*puVar6,"Unknown brute force option");
    goto LAB_1403d9b6d;
  case 2:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    pcVar5 = (char *)FUN_140e361a4(0x20);
    *param_2 = pcVar5;
    param_2[2] = 0x13;
    param_2[3] = 0x1f;
    builtin_strncpy(pcVar5,"testFbeNonSynthetic",0x14);
    break;
  case 3:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    pcVar5 = (char *)FUN_140e361a4(0x20);
    *param_2 = pcVar5;
    param_2[2] = 0x14;
    param_2[3] = 0x1f;
    builtin_strncpy(pcVar5,"testFbeNonSynthetic2",0x15);
    break;
  case 4:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    pcVar5 = (char *)FUN_140e361a4(0x20);
    *param_2 = pcVar5;
    param_2[2] = 0x10;
    param_2[3] = 0x1f;
    builtin_strncpy(pcVar5,"testFbeSynthetic",0x11);
    break;
  case 5:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    pcVar5 = (char *)FUN_140e361a4(0x20);
    *param_2 = pcVar5;
    param_2[2] = 0x11;
    param_2[3] = 0x1f;
    builtin_strncpy(pcVar5,"testFbeSynthetic2",0x12);
    break;
  case 6:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    pcVar5 = (char *)FUN_140e361a4(0x30);
    *param_2 = pcVar5;
    param_2[2] = 0x21;
    param_2[3] = 0x2f;
    builtin_strncpy(pcVar5,"testFbeSyntheticWithoutGatekeeper",0x22);
    break;
  case 7:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0xd;
    param_2[3] = 0xf;
    *param_2 = 0x5365644674736574;
    *(undefined4 *)(param_2 + 1) = 0x70797263;
    *(undefined1 *)((longlong)param_2 + 0xc) = 0x74;
    *(undefined1 *)((longlong)param_2 + 0xd) = 0;
    break;
  case 8:
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0;
    pcVar5 = (char *)FUN_140e361a4(0x20);
    *param_2 = pcVar5;
    param_2[2] = 0x16;
    param_2[3] = 0x1f;
    builtin_strncpy(pcVar5,"testFdeScryptKeymaster",0x17);
    break;
  case 9:
    lVar2 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x146);
    QTextStream::operator<<((QTextStream *)*puVar6,"FdePbkdf2 is not supported");
LAB_1403d9b6d:
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  return param_2;
}

/* [VA: 0x1403d9be0 | MOBILeditForensic.exe.c:625493] */
void FUN_1403d9be0(longlong param_1,longlong *param_2)

{
  ulonglong uVar1;
  uint uVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 uVar5;
  char ****ppppcVar6;
  ulonglong _Size;
  byte local_res8;
  char ***local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  ulonglong local_10;
  
  lVar3 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar4 = (longlong *)FUN_1403a5c80(lVar3);
  uVar2 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  FUN_1403ec310(plVar4,uVar2);
  local_28 = (char ***)0x0;
  uStack_20 = 0;
  local_18 = 0;
  local_10 = 0;
  local_28 = (char ***)FUN_140e361a4(0x20);
  local_18 = 0x16;
  local_10 = 0x1f;
  *local_28 = (char **)0x2d6b672d72657375;
  local_28[1] = (char **)0x69746e6568747561;
  *(undefined4 *)(local_28 + 2) = 0x69746163;
  ((char *)((longlong)local_28 + 0x14))[0] = 'o';
  ((char *)((longlong)local_28 + 0x14))[1] = 'n';
  *(char *)((longlong)local_28 + 0x16) = '\0';
  FUN_14030e3d0(&local_28,0x8a,(ulonglong)local_res8,0x8a,'\0');
  uVar5 = FUN_1405e1990();
  if ((char)uVar5 == '\0') {
    param_2[2] = 0;
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (longlong *)*param_2;
    }
    *(undefined1 *)param_2 = 0;
  }
  else {
    uVar1 = param_2[2];
    if (uVar1 < 0x40) {
      _Size = 0x40 - uVar1;
      if (param_2[3] - uVar1 < _Size) {
        FUN_14030e3d0(param_2,_Size,(ulonglong)local_res8,_Size,'\0');
      }
      else {
        param_2[2] = 0x40;
        plVar4 = param_2;
        if (0xf < (ulonglong)param_2[3]) {
          plVar4 = (longlong *)*param_2;
        }
        memset((void *)((longlong)plVar4 + uVar1),0,_Size);
        *(undefined1 *)(_Size + (longlong)((longlong)plVar4 + uVar1)) = 0;
      }
    }
    else {
      param_2[2] = 0x40;
      plVar4 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        plVar4 = (longlong *)*param_2;
      }
      *(undefined1 *)(plVar4 + 8) = 0;
    }
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (longlong *)*param_2;
    }
    ppppcVar6 = &local_28;
    if (0xf < local_10) {
      ppppcVar6 = (char ****)local_28;
    }
    SHA512(ppppcVar6,local_18,param_2);
  }
  if (0xf < local_10) {
    ppppcVar6 = (char ****)local_28;
    if ((0xfff < local_10 + 1) &&
       (ppppcVar6 = (char ****)local_28[-1],
       (char *)0x1f < (char *)((longlong)local_28 + (-8 - (longlong)ppppcVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppcVar6);
  }
  return;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CPhysicalCracker::setupGpuBuffersAndArgs (VA: 0x1403d9e00)
 * Original Unit : PhysicalCracker.cpp
 * Source Line   : MOBILeditForensic.exe.c:625584
 * REA Evidence  : ev_f811974f91f6b8398c5060cd9633082e0d7e2ffd02df936f3d93e191c12ebb45
 * Role          : Configures OpenCL buffers/args for GPU-supported physical modes (2, 3, 4, 5, 7) and rejects CPU-only modes (6, 8)
 * ========================================================================== */
undefined8 FUN_1403d9e00(longlong param_1,int param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  longlong *plVar8;
  undefined4 *puVar9;
  char *pcVar10;
  QTextStream *pQVar11;
  undefined8 *puVar12;
  void *pvVar13;
  longlong *plVar14;
  longlong *local_res8;
  int local_res10 [2];
  longlong local_res18;
  void **ppvVar15;
  undefined4 *puVar16;
  longlong local_88;
  longlong local_80;
  longlong *local_78;
  longlong *local_70;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  
  plVar14 = (longlong *)0x0;
  local_res10[0] = param_2;
  local_res8 = (longlong *)FUN_140e361a4(0x80);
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
    local_res8[0xc] = 0;
    local_res8[0xd] = 0;
    local_res8[0xe] = 0;
    local_res8[0xf] = 0;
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
    local_res8[0xc] = 0;
    local_res8[0xd] = 0;
    local_res8[0xe] = 0;
    local_res8[0xf] = 0;
    plVar14 = local_res8;
  }
  plVar1 = plVar14 + 2;
  local_78 = plVar1;
  local_70 = plVar14;
  lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
  if (plVar14 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar14 + 1) = (int)plVar14[1] + 1;
    UNLOCK();
  }
  *(longlong **)(lVar6 + 0x18) = plVar1;
  plVar8 = *(longlong **)(lVar6 + 0x20);
  *(longlong **)(lVar6 + 0x20) = plVar14;
  if (plVar8 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar8 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar8)(plVar8);
      LOCK();
      piVar3 = (int *)((longlong)plVar8 + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar8 + 8))(plVar8);
      }
    }
  }
  uVar7 = FUN_1403d08d0(param_1,param_2);
  if ((char)uVar7 != '\0') {
    lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
    local_res8 = (longlong *)CONCAT44(local_res8._4_4_,*(undefined4 *)(lVar6 + 0x10));
    lVar6 = FUN_14019fd10((longlong *)(param_1 + 0x28));
    plVar8 = (longlong *)FUN_1403a5c80(lVar6);
    uVar4 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
    puVar9 = (undefined4 *)FUN_1403ec310(plVar8,uVar4);
    switch(*puVar9) {
    case 0:
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x215);
      QTextStream::operator<<((QTextStream *)*puVar12,"Unsupported brute force option");
      break;
    default:
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x219);
      QTextStream::operator<<((QTextStream *)*puVar12,"Unknown brute force option");
      break;
    case 2:
      if (*(longlong *)(puVar9 + 0x2c) == 0x20) {
        uStack_60 = 0;
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)0x0;
        ppvVar15 = &local_68;
        FUN_1403d8ef0(param_1,(QByteArray *)&local_88,(uint)local_res8,0xc);
        if (0xf < uStack_50) {
          pvVar13 = local_68;
          if ((0xfff < uStack_50 + 1) &&
             (pvVar13 = *(void **)((longlong)local_68 + -8),
             0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar13);
        }
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,4,0x20,0,&local_res8,ppvVar15);
        FUN_1403d4180(plVar14 + 7,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        iVar5 = *(int *)(local_88 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar14 + 8,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        iVar5 = *(int *)(local_80 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar14 + 9,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),4,8,plVar14 + 7);
        if (iVar5 == 0) {
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),5,8,plVar14 + 8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x197);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403da4df;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),6,8,plVar14 + 9);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x198);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403da4df;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          local_res8 = (longlong *)CONCAT44(local_res8._4_4_,puVar9[0x1c]);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),7,4,&local_res8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x199);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403da4df;
          }
          plVar8 = (longlong *)(puVar9 + 0x28);
          if (0xf < *(ulonglong *)(puVar9 + 0x2e)) {
            plVar8 = (longlong *)*plVar8;
          }
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[7],1,0,*(undefined8 *)(puVar9 + 0x2c),plVar8,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x19b);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403da4df;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_88);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[8],1,0,(longlong)*(int *)(local_88 + 4),pcVar10,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x19c);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403da4df;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_80);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[9],1,0,(longlong)*(int *)(local_80 + 4),pcVar10,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x19d);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403da4df;
          }
          uVar7 = 1;
        }
        else {
          lVar6 = FUN_1400e1f80();
          puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                  ,0x196);
          pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
          QTextStream::operator<<(pQVar11,iVar5);
LAB_1403da4df:
          if (local_res8 != (longlong *)0x0) {
            (**(code **)*local_res8)(local_res8,1);
          }
          uVar7 = 0;
        }
        QByteArray::~QByteArray((QByteArray *)&local_80);
        QByteArray::~QByteArray((QByteArray *)&local_88);
        goto LAB_1403dbc95;
      }
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x18c);
      pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"Invalid hmac signature size: ");
      QTextStream::operator<<(pQVar11,*(__uint64 *)(puVar9 + 0x2c));
      break;
    case 3:
      if (*(longlong *)(puVar9 + 0x2c) == 0x20) {
        FUN_1403d9210(param_1,(QByteArray *)&local_res18,(uint)local_res8,0xc);
        uStack_60 = 0;
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)0x0;
        puVar16 = puVar9 + 0x20;
        FUN_1403d8ef0(param_1,(QByteArray *)&local_88,(uint)local_res8,0x20);
        if (0xf < uStack_50) {
          pvVar13 = local_68;
          if ((0xfff < uStack_50 + 1) &&
             (pvVar13 = *(void **)((longlong)local_68 + -8),
             0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar13);
        }
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
        iVar5 = *(int *)(local_res18 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8,puVar16);
        FUN_1403d4180(plVar14 + 0xf,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,4,0x20,0,&local_res8);
        FUN_1403d4180(plVar14 + 7,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        iVar5 = *(int *)(local_88 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar14 + 8,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        iVar5 = *(int *)(local_80 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar14 + 9,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),4,8,plVar14 + 0xf);
        if (iVar5 == 0) {
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          local_res8 = (longlong *)CONCAT44(local_res8._4_4_,puVar9[0x1c]);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),5,4,&local_res8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b0);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),6,8,plVar14 + 7);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b1);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),7,8,plVar14 + 8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b2);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),8,8,plVar14 + 9);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b3);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          local_res8 = (longlong *)CONCAT44(local_res8._4_4_,puVar9[0x24] + 0x60);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),9,4,&local_res8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b4);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_res18);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[0xf],1,0,(longlong)*(int *)(local_res18 + 4),pcVar10,0,
                             0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b6);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          plVar8 = (longlong *)(puVar9 + 0x28);
          if (0xf < *(ulonglong *)(puVar9 + 0x2e)) {
            plVar8 = (longlong *)*plVar8;
          }
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[7],1,0,*(undefined8 *)(puVar9 + 0x2c),plVar8,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b7);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_88);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[8],1,0,(longlong)*(int *)(local_88 + 4),pcVar10,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b8);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_80);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[9],1,0,(longlong)*(int *)(local_80 + 4),pcVar10,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1b9);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403dac42;
          }
          uVar7 = 1;
        }
        else {
          lVar6 = FUN_1400e1f80();
          puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                  ,0x1af);
          pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
          QTextStream::operator<<(pQVar11,iVar5);
LAB_1403dac42:
          if (local_res8 != (longlong *)0x0) {
            (**(code **)*local_res8)(local_res8,1);
          }
          uVar7 = 0;
        }
        QByteArray::~QByteArray((QByteArray *)&local_80);
        QByteArray::~QByteArray((QByteArray *)&local_88);
        QByteArray::~QByteArray((QByteArray *)&local_res18);
        goto LAB_1403dbc95;
      }
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x1a3);
      pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"Invalid hmac signature size: ");
      QTextStream::operator<<(pQVar11,*(__uint64 *)(puVar9 + 0x2c));
      break;
    case 4:
      if (*(longlong *)(puVar9 + 0x2c) == 0x20) {
        uVar7 = FUN_1403dbd20(param_1,param_2);
        if ((char)uVar7 == '\0') goto LAB_1403dbc93;
        uStack_60 = 0;
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)0x0;
        ppvVar15 = &local_68;
        FUN_1403d8ef0(param_1,(QByteArray *)&local_88,(uint)local_res8,0x40);
        if (0xf < uStack_50) {
          pvVar13 = local_68;
          if ((0xfff < uStack_50 + 1) &&
             (pvVar13 = *(void **)((longlong)local_68 + -8),
             0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar13);
        }
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,4,0x20,0,&local_res8,ppvVar15);
        FUN_1403d4180(plVar14 + 7,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        iVar5 = *(int *)(local_88 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar14 + 8,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        iVar5 = *(int *)(local_80 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar14 + 9,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xc,8,plVar14 + 7);
        if (iVar5 == 0) {
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xd,8,plVar14 + 8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1cd);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db1dc;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xe,8,plVar14 + 9);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1ce);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db1dc;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          local_res8 = (longlong *)CONCAT44(local_res8._4_4_,puVar9[0x1c]);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xf,4,&local_res8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1cf);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db1dc;
          }
          plVar8 = (longlong *)(puVar9 + 0x28);
          if (0xf < *(ulonglong *)(puVar9 + 0x2e)) {
            plVar8 = (longlong *)*plVar8;
          }
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[7],1,0,*(undefined8 *)(puVar9 + 0x2c),plVar8,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1d1);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db1dc;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_88);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[8],1,0,(longlong)*(int *)(local_88 + 4),pcVar10,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1d2);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db1dc;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_80);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[9],1,0,(longlong)*(int *)(local_80 + 4),pcVar10,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1d3);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db1dc;
          }
          uVar7 = 1;
        }
        else {
          lVar6 = FUN_1400e1f80();
          puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                  ,0x1cc);
          pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
          QTextStream::operator<<(pQVar11,iVar5);
LAB_1403db1dc:
          if (local_res8 != (longlong *)0x0) {
            (**(code **)*local_res8)(local_res8,1);
          }
          uVar7 = 0;
        }
        QByteArray::~QByteArray((QByteArray *)&local_80);
        QByteArray::~QByteArray((QByteArray *)&local_88);
        goto LAB_1403dbc95;
      }
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x1bf);
      pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"Invalid hmac signature size: ");
      QTextStream::operator<<(pQVar11,*(__uint64 *)(puVar9 + 0x2c));
      break;
    case 5:
      if (*(longlong *)(puVar9 + 0x2c) == 0x20) {
        uVar7 = FUN_1403dbd20(param_1,param_2);
        if ((char)uVar7 == '\0') goto LAB_1403dbc93;
        FUN_1403d9210(param_1,(QByteArray *)&local_res18,(uint)local_res8,0x40);
        uStack_60 = 0;
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)0x0;
        puVar16 = puVar9 + 0x20;
        FUN_1403d8ef0(param_1,(QByteArray *)&local_88,(uint)local_res8,0x20);
        if (0xf < uStack_50) {
          pvVar13 = local_68;
          if ((0xfff < uStack_50 + 1) &&
             (pvVar13 = *(void **)((longlong)local_68 + -8),
             0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar13);
        }
        local_58 = 0;
        uStack_50 = 0xf;
        local_68 = (void *)((ulonglong)local_68 & 0xffffffffffffff00);
        iVar5 = *(int *)(local_res18 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8,puVar16);
        FUN_1403d4180(plVar14 + 0xf,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,4,0x20,0,&local_res8);
        FUN_1403d4180(plVar14 + 7,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        iVar5 = *(int *)(local_88 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar14 + 8,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        iVar5 = *(int *)(local_80 + 4);
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,1,(longlong)iVar5,0,&local_res8);
        FUN_1403d4180(plVar14 + 9,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xc,8,plVar14 + 0xf);
        if (iVar5 == 0) {
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          local_res8 = (longlong *)CONCAT44(local_res8._4_4_,puVar9[0x1c]);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xd,4,&local_res8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1e9);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xe,8,plVar14 + 7);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1ea);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xf,8,plVar14 + 8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1eb);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0x10,8,plVar14 + 9);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1ec);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
          local_res8 = (longlong *)CONCAT44(local_res8._4_4_,puVar9[0x24] + 0x60);
          iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0x11,4,&local_res8);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1ed);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_res18);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[0xf],1,0,(longlong)*(int *)(local_res18 + 4),pcVar10,0,
                             0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1ef);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          plVar8 = (longlong *)(puVar9 + 0x28);
          if (0xf < *(ulonglong *)(puVar9 + 0x2e)) {
            plVar8 = (longlong *)*plVar8;
          }
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[7],1,0,*(undefined8 *)(puVar9 + 0x2c),plVar8,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1f0);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_88);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[8],1,0,(longlong)*(int *)(local_88 + 4),pcVar10,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1f1);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          pcVar10 = QByteArray::data((QByteArray *)&local_80);
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[9],1,0,(longlong)*(int *)(local_80 + 4),pcVar10,0,0,0);
          if (iVar5 != 0) {
            lVar6 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x1f2);
            pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
            QTextStream::operator<<(pQVar11,iVar5);
            goto LAB_1403db955;
          }
          uVar7 = 1;
        }
        else {
          lVar6 = FUN_1400e1f80();
          puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                  ,0x1e8);
          pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
          QTextStream::operator<<(pQVar11,iVar5);
LAB_1403db955:
          if (local_res8 != (longlong *)0x0) {
            (**(code **)*local_res8)(local_res8,1);
          }
          uVar7 = 0;
        }
        QByteArray::~QByteArray((QByteArray *)&local_80);
        QByteArray::~QByteArray((QByteArray *)&local_88);
        QByteArray::~QByteArray((QByteArray *)&local_res18);
        goto LAB_1403dbc95;
      }
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x1d9);
      pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"Invalid hmac signature size: ");
      QTextStream::operator<<(pQVar11,*(__uint64 *)(puVar9 + 0x2c));
      break;
    case 6:
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x1f8);
      QTextStream::operator<<
                ((QTextStream *)*puVar12,"FbeSyntheticWithoutGatekeeper is not supported");
      break;
    case 7:
      if (*(longlong *)(puVar9 + 0x54) == 0x20) {
        uVar7 = FUN_1403dbd20(param_1,param_2);
        if ((char)uVar7 == '\0') goto LAB_1403dbc93;
        puVar12 = (undefined8 *)FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        local_res8 = (longlong *)clCreateBuffer(*puVar12,4,0x20,0,&local_res8);
        FUN_1403d4180(plVar14 + 0xe,(longlong *)&local_res8);
        if (local_res8 != (longlong *)0x0) {
          clReleaseMemObject();
        }
        lVar6 = FUN_1403cd1c0((longlong *)(param_1 + 0x20),local_res10);
        iVar5 = clSetKernelArg(*(undefined8 *)(lVar6 + 8),0xc,8,plVar14 + 0xe);
        if (iVar5 == 0) {
          plVar8 = (longlong *)(puVar9 + 0x50);
          if (0xf < *(ulonglong *)(puVar9 + 0x56)) {
            plVar8 = (longlong *)*plVar8;
          }
          iVar5 = clEnqueueWriteBuffer
                            (*plVar1,plVar14[0xe],1,0,*(undefined8 *)(puVar9 + 0x54),plVar8,0,0,0);
          if (iVar5 == 0) {
            uVar7 = 1;
            goto LAB_1403dbc95;
          }
          lVar6 = FUN_1400e1f80();
          puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                  ,0x207);
          pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
          QTextStream::operator<<(pQVar11,iVar5);
        }
        else {
          lVar6 = FUN_1400e1f80();
          puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                  ,0x205);
          pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"openCL fail: ");
          QTextStream::operator<<(pQVar11,iVar5);
        }
      }
      else {
        lVar6 = FUN_1400e1f80();
        puVar12 = FUN_140565240(lVar6,&local_res8,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                ,0x1fc);
        pQVar11 = QTextStream::operator<<((QTextStream *)*puVar12,"Invalid scrypted ikey size: ");
        QTextStream::operator<<(pQVar11,*(__uint64 *)(puVar9 + 0x54));
      }
      break;
    case 8:
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x20d);
      QTextStream::operator<<((QTextStream *)*puVar12,"FdeScryptKeymaster is not supported");
      break;
    case 9:
      lVar6 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar6,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,0x211);
      QTextStream::operator<<((QTextStream *)*puVar12,"FdePbkdf2 is not supported");
    }
    if (local_res8 != (longlong *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
  }
LAB_1403dbc93:
  uVar7 = 0;
LAB_1403dbc95:
  if (plVar14 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar14 + 1;
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar14)(plVar14);
      LOCK();
      piVar3 = (int *)((longlong)plVar14 + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar14 + 8))(plVar14);
      }
    }
  }
  return uVar7;
}

/* [VA: 0x1403dbd20 | MOBILeditForensic.exe.c:626473] */
undefined8 FUN_1403dbd20(longlong param_1,int param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  uint uVar3;
  longlong lVar4;
  uint uVar5;
  int iVar6;
  longlong lVar7;
  longlong *plVar8;
  undefined *puVar9;
  QByteArray *pQVar10;
  QByteArray *pQVar11;
  QByteArray *pQVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  QTextStream *pQVar15;
  char *pcVar16;
  ulonglong uVar17;
  undefined8 uVar18;
  longlong *plVar19;
  longlong *plVar20;
  longlong lVar21;
  undefined8 *local_res8;
  int local_res10 [2];
  longlong local_res18;
  longlong local_res20;
  QByteArray local_98 [8];
  undefined8 *local_90;
  QByteArray local_88 [8];
  basic_string<> local_80 [8];
  QByteArray local_78 [8];
  longlong local_70;
  longlong local_68;
  longlong local_60;
  longlong local_58 [3];
  
  plVar1 = (longlong *)(param_1 + 0x20);
  local_res10[0] = param_2;
  lVar7 = FUN_1403cd1c0(plVar1,local_res10);
  puVar14 = *(undefined8 **)(lVar7 + 0x18);
  local_90 = puVar14;
  lVar7 = FUN_1403cd1c0(plVar1,local_res10);
  uVar3 = *(uint *)(lVar7 + 0x10);
  lVar21 = (longlong)(int)uVar3;
  lVar7 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar8 = (longlong *)FUN_1403a5c80(lVar7);
  uVar5 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  puVar9 = FUN_1403ec310(plVar8,uVar5);
  pQVar10 = (QByteArray *)QByteArray::QByteArray(local_78,4,'\0');
  pQVar11 = (QByteArray *)QByteArray::fromStdString(local_80);
  pQVar12 = (QByteArray *)QByteArray::QByteArray(local_88,0x40,'\0');
  pQVar12 = (QByteArray *)QByteArray::QByteArray(local_98,pQVar12);
  pQVar11 = QByteArray::append(pQVar12,pQVar11);
  QByteArray::QByteArray((QByteArray *)&local_res8,pQVar11);
  QByteArray::~QByteArray(local_98);
  pQVar11 = (QByteArray *)QByteArray::QByteArray(local_98,(QByteArray *)&local_res8);
  pQVar10 = QByteArray::append(pQVar11,pQVar10);
  QByteArray::QByteArray((QByteArray *)&local_res20,pQVar10);
  QByteArray::~QByteArray(local_98);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  QByteArray::~QByteArray(local_88);
  QByteArray::~QByteArray((QByteArray *)local_80);
  QByteArray::~QByteArray(local_78);
  uVar5 = *(uint *)(local_res20 + 4) & 0x80000003;
  if ((int)uVar5 < 0) {
    uVar5 = (uVar5 - 1 | 0xfffffffc) + 1;
  }
  if (uVar5 != 0) {
    pQVar10 = (QByteArray *)QByteArray::QByteArray(local_98,4 - uVar5,'\0');
    QByteArray::append((QByteArray *)&local_res20,pQVar10);
    QByteArray::~QByteArray(local_98);
  }
  QByteArray::QByteArray((QByteArray *)&local_res18);
  if (0 < (int)uVar3) {
    uVar17 = (ulonglong)uVar3;
    do {
      QByteArray::append((QByteArray *)&local_res18,(QByteArray *)&local_res20);
      uVar17 = uVar17 - 1;
    } while (uVar17 != 0);
  }
  iVar6 = *(int *)(local_res18 + 4);
  puVar13 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  lVar7 = clCreateBuffer(*puVar13,1,(longlong)iVar6,0,&local_res8);
  plVar8 = puVar14 + 8;
  if (plVar8 == &local_70) {
    if (lVar7 != 0) {
      clReleaseMemObject(lVar7);
    }
  }
  else {
    if (*plVar8 != 0) {
      clReleaseMemObject();
    }
    *plVar8 = lVar7;
  }
  lVar7 = *(longlong *)(puVar9 + 0x10);
  lVar4 = *(longlong *)(puVar9 + 0x18);
  puVar13 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  lVar7 = clCreateBuffer(*puVar13,0x201,(lVar7 * lVar4 + 1) * lVar21 * 0x80,0,&local_res8);
  plVar2 = puVar14 + 9;
  if (plVar2 == &local_68) {
    if (lVar7 != 0) {
      clReleaseMemObject(lVar7);
    }
  }
  else {
    if (*plVar2 != 0) {
      clReleaseMemObject();
    }
    *plVar2 = lVar7;
  }
  lVar7 = *(longlong *)(puVar9 + 0x10);
  lVar4 = *(longlong *)(puVar9 + 8);
  puVar13 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  lVar7 = clCreateBuffer(*puVar13,0x201,lVar21 * lVar7 * lVar4 * 0x80,0,&local_res8);
  plVar20 = puVar14 + 10;
  if (plVar20 == &local_60) {
    if (lVar7 != 0) {
      clReleaseMemObject(lVar7);
    }
  }
  else {
    if (*plVar20 != 0) {
      clReleaseMemObject();
    }
    *plVar20 = lVar7;
  }
  lVar7 = *(longlong *)(puVar9 + 0x10);
  puVar14 = (undefined8 *)FUN_1403cd1c0(plVar1,local_res10);
  lVar7 = clCreateBuffer(*puVar14,0x201,lVar21 * lVar7 * 0x80,0,&local_res8);
  plVar19 = local_90 + 0xb;
  if (plVar19 == local_58) {
    if (lVar7 != 0) {
      clReleaseMemObject(lVar7);
    }
  }
  else {
    if (*plVar19 != 0) {
      clReleaseMemObject();
    }
    *plVar19 = lVar7;
  }
  lVar7 = FUN_1403cd1c0(plVar1,local_res10);
  iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),4,8,plVar8);
  if (iVar6 == 0) {
    lVar7 = FUN_1403cd1c0(plVar1,local_res10);
    local_res8 = (undefined8 *)CONCAT44(local_res8._4_4_,*(undefined4 *)(puVar9 + 0x30));
    iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),5,4,&local_res8);
    if (iVar6 == 0) {
      lVar7 = FUN_1403cd1c0(plVar1,local_res10);
      local_res8 = *(undefined8 **)(puVar9 + 8);
      iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),6,8,&local_res8);
      if (iVar6 == 0) {
        lVar7 = FUN_1403cd1c0(plVar1,local_res10);
        local_res8 = *(undefined8 **)(puVar9 + 0x10);
        iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),7,8,&local_res8);
        if (iVar6 == 0) {
          lVar7 = FUN_1403cd1c0(plVar1,local_res10);
          local_res8 = *(undefined8 **)(puVar9 + 0x18);
          iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),8,8,&local_res8);
          if (iVar6 == 0) {
            lVar7 = FUN_1403cd1c0(plVar1,local_res10);
            iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),9,8,plVar2);
            if (iVar6 == 0) {
              lVar7 = FUN_1403cd1c0(plVar1,local_res10);
              iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),10,8,plVar20);
              if (iVar6 == 0) {
                lVar7 = FUN_1403cd1c0(plVar1,local_res10);
                iVar6 = clSetKernelArg(*(undefined8 *)(lVar7 + 8),0xb,8,plVar19);
                if (iVar6 == 0) {
                  pcVar16 = QByteArray::data((QByteArray *)&local_res18);
                  iVar6 = clEnqueueWriteBuffer
                                    (*local_90,*plVar8,1,0,(longlong)*(int *)(local_res18 + 4),
                                     pcVar16,0,0,0);
                  if (iVar6 == 0) {
                    uVar18 = 1;
                    goto LAB_1403dc4c1;
                  }
                  lVar7 = FUN_1400e1f80();
                  puVar14 = FUN_140565240(lVar7,&local_res8,2,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                          ,0x260);
                  pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
                  QTextStream::operator<<(pQVar15,iVar6);
                }
                else {
                  lVar7 = FUN_1400e1f80();
                  puVar14 = FUN_140565240(lVar7,&local_res8,2,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                          ,0x25e);
                  pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
                  QTextStream::operator<<(pQVar15,iVar6);
                }
              }
              else {
                lVar7 = FUN_1400e1f80();
                puVar14 = FUN_140565240(lVar7,&local_res8,2,
                                        "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                        ,0x25d);
                pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
                QTextStream::operator<<(pQVar15,iVar6);
              }
            }
            else {
              lVar7 = FUN_1400e1f80();
              puVar14 = FUN_140565240(lVar7,&local_res8,2,
                                      "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                      ,0x25c);
              pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
              QTextStream::operator<<(pQVar15,iVar6);
            }
          }
          else {
            lVar7 = FUN_1400e1f80();
            puVar14 = FUN_140565240(lVar7,&local_res8,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                    ,0x25b);
            pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
            QTextStream::operator<<(pQVar15,iVar6);
          }
        }
        else {
          lVar7 = FUN_1400e1f80();
          puVar14 = FUN_140565240(lVar7,&local_res8,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                  ,0x25a);
          pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
          QTextStream::operator<<(pQVar15,iVar6);
        }
      }
      else {
        lVar7 = FUN_1400e1f80();
        puVar14 = FUN_140565240(lVar7,&local_res8,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                                ,0x259);
        pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
        QTextStream::operator<<(pQVar15,iVar6);
      }
    }
    else {
      lVar7 = FUN_1400e1f80();
      puVar14 = FUN_140565240(lVar7,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                              ,600);
      pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
      QTextStream::operator<<(pQVar15,iVar6);
    }
  }
  else {
    lVar7 = FUN_1400e1f80();
    puVar14 = FUN_140565240(lVar7,&local_res8,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                            ,599);
    pQVar15 = QTextStream::operator<<((QTextStream *)*puVar14,"openCL fail: ");
    QTextStream::operator<<(pQVar15,iVar6);
  }
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  uVar18 = 0;
LAB_1403dc4c1:
  QByteArray::~QByteArray((QByteArray *)&local_res18);
  QByteArray::~QByteArray((QByteArray *)&local_res20);
  return uVar18;
}

/* [VA: 0x1403dc4f0 | MOBILeditForensic.exe.c:626743] */
ulonglong FUN_1403dc4f0(longlong param_1)

{
  uint uVar1;
  longlong lVar2;
  longlong *plVar3;
  undefined4 *puVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  undefined8 *local_res8;
  
  lVar2 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar3 = (longlong *)FUN_1403a5c80(lVar2);
  uVar1 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  puVar4 = (undefined4 *)FUN_1403ec310(plVar3,uVar1);
  switch(*puVar4) {
  case 0:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x76);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Unsupported brute force option");
    break;
  default:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x7a);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Unknown brute force option");
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 7:
    return CONCAT71((int7)((ulonglong)puVar4 >> 8),1);
  case 6:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x6a);
    pQVar6 = QTextStream::operator<<
                       ((QTextStream *)*puVar5,"FbeSyntheticWithoutGatekeeper is not supported");
    break;
  case 8:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x6e);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"FdeScryptKeymaster is not supported");
    break;
  case 9:
    lVar2 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                           ,0x72);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"FdePbkdf2 is not supported");
  }
  if (local_res8 != (undefined8 *)0x0) {
    pQVar6 = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
  }
  return (ulonglong)pQVar6 & 0xffffffffffffff00;
}

/* [VA: 0x1403dc6d0 | MOBILeditForensic.exe.c:626809] */
bool FUN_1403dc6d0(longlong param_1,undefined8 *param_2)

{
  undefined4 uVar1;
  ulonglong uVar2;
  undefined8 ***pppuVar3;
  uint uVar4;
  int iVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined *puVar8;
  undefined8 ****ppppuVar9;
  undefined8 uVar10;
  undefined8 ****ppppuVar11;
  undefined8 *puVar12;
  void *_Dst;
  bool bVar13;
  undefined4 local_res8 [2];
  undefined8 ***local_88;
  undefined8 uStack_80;
  longlong local_78;
  ulonglong local_70;
  undefined8 ***local_68;
  undefined8 local_60;
  size_t local_58;
  ulonglong local_50;
  undefined8 ***local_48 [2];
  undefined8 local_38;
  ulonglong local_30;
  
  lVar6 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar7 = (longlong *)FUN_1403a5c80(lVar6);
  uVar4 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  puVar8 = FUN_1403ec310(plVar7,uVar4);
  FUN_1403d86d0(local_48,(undefined8 *)(puVar8 + 0x60),param_2);
  local_88 = (undefined8 ***)0x0;
  uStack_80 = 0;
  local_78 = 0;
  local_70 = 0;
  local_88 = (undefined8 ***)FUN_140e361a4(0x30);
  local_78 = 0x20;
  local_70 = 0x2f;
  *local_88 = (undefined8 ***)0x0;
  local_88[1] = (undefined8 ***)0x0;
  local_88[2] = (undefined8 ***)0x0;
  local_88[3] = (undefined8 ***)0x0;
  *(undefined1 *)(local_88 + 4) = 0;
  ppppuVar11 = local_48;
  if (0xf < local_30) {
    ppppuVar11 = (undefined8 ****)local_48[0];
  }
  SHA256(ppppuVar11,local_38,local_88);
  puVar12 = (undefined8 *)(puVar8 + 0x80);
  uVar2 = *(ulonglong *)(puVar8 + 0x90);
  if (0xf < *(ulonglong *)(puVar8 + 0x98)) {
    puVar12 = (undefined8 *)*puVar12;
  }
  if (local_70 - local_78 < uVar2) {
    FUN_140305a70(&local_88,uVar2,(ulonglong)(byte)local_res8[0],puVar12,uVar2);
  }
  else {
    ppppuVar11 = &local_88;
    if (0xf < local_70) {
      ppppuVar11 = (undefined8 ****)local_88;
    }
    _Dst = (void *)((longlong)ppppuVar11 + local_78);
    local_78 = uVar2 + local_78;
    memmove(_Dst,puVar12,uVar2);
    *(undefined1 *)((longlong)_Dst + uVar2) = 0;
  }
  local_60 = 0;
  ppppuVar9 = (undefined8 ****)FUN_140e361a4(0x30);
  lVar6 = local_78;
  local_58 = 0x20;
  local_50 = 0x2f;
  *ppppuVar9 = (undefined8 ***)0x0;
  ppppuVar9[1] = (undefined8 ***)0x0;
  ppppuVar9[2] = (undefined8 ***)0x0;
  ppppuVar9[3] = (undefined8 ***)0x0;
  *(undefined1 *)(ppppuVar9 + 4) = 0;
  local_res8[0] = 0;
  ppppuVar11 = &local_88;
  if (0xf < local_70) {
    ppppuVar11 = (undefined8 ****)local_88;
  }
  uVar1 = *(undefined4 *)(puVar8 + 0x50);
  plVar7 = (longlong *)(puVar8 + 0x40);
  if (0xf < *(ulonglong *)(puVar8 + 0x58)) {
    plVar7 = (longlong *)*plVar7;
  }
  local_68 = ppppuVar9;
  uVar10 = EVP_sha256();
  HMAC(uVar10,plVar7,uVar1,ppppuVar11,lVar6,ppppuVar9,local_res8);
  uVar2 = local_50;
  pppuVar3 = local_68;
  puVar12 = (undefined8 *)(puVar8 + 0xa0);
  if (0xf < *(ulonglong *)(puVar8 + 0xb8)) {
    puVar12 = (undefined8 *)*puVar12;
  }
  ppppuVar11 = &local_68;
  if (0xf < local_50) {
    ppppuVar11 = (undefined8 ****)local_68;
  }
  if (local_58 == *(size_t *)(puVar8 + 0xb0)) {
    if (local_58 == 0) {
      bVar13 = true;
    }
    else {
      iVar5 = memcmp(ppppuVar11,puVar12,local_58);
      bVar13 = iVar5 == 0;
    }
  }
  else {
    bVar13 = false;
  }
  if (0xf < uVar2) {
    ppppuVar11 = (undefined8 ****)pppuVar3;
    if ((0xfff < uVar2 + 1) &&
       (ppppuVar11 = (undefined8 ****)pppuVar3[-1],
       0x1f < (ulonglong)((longlong)pppuVar3 + (-8 - (longlong)ppppuVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar11);
  }
  local_58 = 0;
  local_50 = 0xf;
  local_68 = (undefined8 ***)((ulonglong)local_68 & 0xffffffffffffff00);
  if (0xf < local_70) {
    ppppuVar11 = (undefined8 ****)local_88;
    if ((0xfff < local_70 + 1) &&
       (ppppuVar11 = (undefined8 ****)local_88[-1],
       0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)ppppuVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar11);
  }
  local_78 = 0;
  local_70 = 0xf;
  local_88 = (undefined8 ***)((ulonglong)local_88 & 0xffffffffffffff00);
  if (0xf < local_30) {
    ppppuVar11 = (undefined8 ****)local_48[0];
    if ((0xfff < local_30 + 1) &&
       (ppppuVar11 = (undefined8 ****)local_48[0][-1],
       0x1f < (ulonglong)((longlong)local_48[0] + (-8 - (longlong)ppppuVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar11);
  }
  return bVar13;
}

/* [VA: 0x1403dc9f0 | MOBILeditForensic.exe.c:626965] */
bool FUN_1403dc9f0(longlong param_1,undefined8 *param_2)

{
  undefined4 uVar1;
  undefined8 ***pppuVar2;
  ulonglong uVar3;
  uint uVar4;
  int iVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined *puVar8;
  undefined8 ****ppppuVar9;
  undefined8 uVar10;
  undefined8 ****ppppuVar11;
  undefined8 *_Buf2;
  bool bVar12;
  undefined4 local_res8 [2];
  undefined8 ***local_58;
  undefined8 local_50;
  size_t local_48;
  ulonglong local_40;
  undefined8 ***local_38 [2];
  undefined8 local_28;
  ulonglong local_20;
  
  lVar6 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar7 = (longlong *)FUN_1403a5c80(lVar6);
  uVar4 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  puVar8 = FUN_1403ec310(plVar7,uVar4);
  FUN_1403d86d0(local_38,(undefined8 *)(puVar8 + 0x60),param_2);
  local_50 = 0;
  ppppuVar9 = (undefined8 ****)FUN_140e361a4(0x30);
  local_48 = 0x20;
  local_40 = 0x2f;
  *ppppuVar9 = (undefined8 ***)0x0;
  ppppuVar9[1] = (undefined8 ***)0x0;
  ppppuVar9[2] = (undefined8 ***)0x0;
  ppppuVar9[3] = (undefined8 ***)0x0;
  *(undefined1 *)(ppppuVar9 + 4) = 0;
  local_res8[0] = 0;
  ppppuVar11 = local_38;
  if (0xf < local_20) {
    ppppuVar11 = (undefined8 ****)local_38[0];
  }
  uVar1 = *(undefined4 *)(puVar8 + 0x50);
  plVar7 = (longlong *)(puVar8 + 0x40);
  if (0xf < *(ulonglong *)(puVar8 + 0x58)) {
    plVar7 = (longlong *)*plVar7;
  }
  local_58 = ppppuVar9;
  uVar10 = EVP_sha256();
  HMAC(uVar10,plVar7,uVar1,ppppuVar11,local_28,ppppuVar9,local_res8);
  uVar3 = local_40;
  pppuVar2 = local_58;
  _Buf2 = (undefined8 *)(puVar8 + 0xa0);
  if (0xf < *(ulonglong *)(puVar8 + 0xb8)) {
    _Buf2 = (undefined8 *)*_Buf2;
  }
  ppppuVar11 = &local_58;
  if (0xf < local_40) {
    ppppuVar11 = (undefined8 ****)local_58;
  }
  if (local_48 == *(size_t *)(puVar8 + 0xb0)) {
    if (local_48 == 0) {
      bVar12 = true;
    }
    else {
      iVar5 = memcmp(ppppuVar11,_Buf2,local_48);
      bVar12 = iVar5 == 0;
    }
  }
  else {
    bVar12 = false;
  }
  if (0xf < uVar3) {
    ppppuVar11 = (undefined8 ****)pppuVar2;
    if ((0xfff < uVar3 + 1) &&
       (ppppuVar11 = (undefined8 ****)pppuVar2[-1],
       0x1f < (ulonglong)((longlong)pppuVar2 + (-8 - (longlong)ppppuVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar11);
  }
  local_48 = 0;
  local_40 = 0xf;
  local_58 = (undefined8 ***)((ulonglong)local_58 & 0xffffffffffffff00);
  if (0xf < local_20) {
    ppppuVar11 = (undefined8 ****)local_38[0];
    if ((0xfff < local_20 + 1) &&
       (ppppuVar11 = (undefined8 ****)local_38[0][-1],
       0x1f < (ulonglong)((longlong)local_38[0] + (-8 - (longlong)ppppuVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar11);
  }
  return bVar12;
}

/* [VA: 0x1403dcc10 | MOBILeditForensic.exe.c:627067] */
int * FUN_1403dcc10(longlong *param_1,int *param_2,int param_3,QListData *param_4)

{
  code *pcVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  longlong *plVar7;
  int *piVar8;
  void **ppvVar9;
  QString *pQVar10;
  Data *local_30;
  QTypedArrayData<> *local_28 [2];
  
  lVar6 = FUN_14019fd10(param_1 + 5);
  plVar7 = (longlong *)FUN_1403a5c80(lVar6);
  uVar3 = QString::toInt((QString *)(param_1 + 8),(bool *)0x0,10);
  piVar8 = (int *)FUN_1403ec310(plVar7,uVar3);
  if (1 < *piVar8 - 2U) {
    FUN_1403d14d0(param_1,param_2,param_3,param_4);
    return param_2;
  }
  FUN_140109840((QListData *)&local_30,param_4);
  iVar4 = QListData::size((QListData *)&local_30);
  do {
    do {
      iVar4 = iVar4 + -1;
      if (iVar4 < 0) {
        bVar2 = QListData::isEmpty((QListData *)&local_30);
        if (bVar2) {
          local_28[0] = QString::fromAscii_helper((char *)&PTR_143021428,0);
          *param_2 = 1;
          QString::QString((QString *)(param_2 + 2),(QString *)local_28);
          QString::~QString((QString *)local_28);
          if (*(uint *)local_30 != 0) {
            if (*(uint *)local_30 == 0xffffffff) {
              return param_2;
            }
            LOCK();
            uVar3 = *(uint *)local_30;
            *(uint *)local_30 = *(uint *)local_30 - 1;
            UNLOCK();
            if (uVar3 != 1) {
              return param_2;
            }
          }
          uVar3 = *(uint *)(local_30 + 8);
          pQVar10 = (QString *)(local_30 + ((longlong)(int)*(uint *)(local_30 + 0xc) + 2) * 8);
          while (pQVar10 != (QString *)(local_30 + ((longlong)(int)uVar3 + 2) * 8)) {
            pQVar10 = pQVar10 + -8;
            QString::~QString(pQVar10);
          }
        }
        else {
          FUN_1403d14d0(param_1,param_2,param_3,(QListData *)&local_30);
          if (*(uint *)local_30 != 0) {
            if (*(uint *)local_30 == 0xffffffff) {
              return param_2;
            }
            LOCK();
            uVar3 = *(uint *)local_30;
            *(uint *)local_30 = *(uint *)local_30 - 1;
            UNLOCK();
            if (uVar3 != 1) {
              return param_2;
            }
          }
          uVar3 = *(uint *)(local_30 + 8);
          pQVar10 = (QString *)(local_30 + ((longlong)(int)*(uint *)(local_30 + 0xc) + 2) * 8);
          while (pQVar10 != (QString *)(local_30 + ((longlong)(int)uVar3 + 2) * 8)) {
            pQVar10 = pQVar10 + -8;
            QString::~QString(pQVar10);
          }
        }
LAB_1403dcf32:
        QListData::dispose(local_30);
        return param_2;
      }
      if (1 < *(uint *)local_30) {
        FUN_1401108f0((QListData *)&local_30,*(uint *)(local_30 + 4));
      }
      ppvVar9 = QListData::at((QListData *)&local_30,iVar4);
    } while (*(uint *)((longlong)*ppvVar9 + 4) < 0xd);
    pcVar1 = *(code **)(*param_1 + 0x10);
    if (1 < *(uint *)local_30) {
      FUN_1401108f0((QListData *)&local_30,*(uint *)(local_30 + 4));
    }
    ppvVar9 = QListData::at((QListData *)&local_30,iVar4);
    iVar5 = (*pcVar1)(param_1,ppvVar9,0,0);
    if (iVar5 != 1) {
      if (1 < *(uint *)local_30) {
        FUN_1401108f0((QListData *)&local_30,*(uint *)(local_30 + 4));
      }
      pQVar10 = (QString *)QListData::at((QListData *)&local_30,iVar4);
      *param_2 = iVar5;
      QString::QString((QString *)(param_2 + 2),pQVar10);
      if (*(uint *)local_30 != 0) {
        if (*(uint *)local_30 == 0xffffffff) {
          return param_2;
        }
        LOCK();
        uVar3 = *(uint *)local_30;
        *(uint *)local_30 = *(uint *)local_30 - 1;
        UNLOCK();
        if (uVar3 != 1) {
          return param_2;
        }
      }
      uVar3 = *(uint *)(local_30 + 8);
      pQVar10 = (QString *)(local_30 + ((longlong)(int)*(uint *)(local_30 + 0xc) + 2) * 8);
      while (pQVar10 != (QString *)(local_30 + ((longlong)(int)uVar3 + 2) * 8)) {
        pQVar10 = pQVar10 + -8;
        QString::~QString(pQVar10);
      }
      goto LAB_1403dcf32;
    }
    iVar5 = QListData::size((QListData *)&local_30);
    if (iVar4 < iVar5) {
      if (1 < *(uint *)local_30) {
        FUN_1401108f0((QListData *)&local_30,*(uint *)(local_30 + 4));
      }
      pQVar10 = (QString *)QListData::at((QListData *)&local_30,iVar4);
      QString::~QString(pQVar10);
      QListData::remove((QListData *)&local_30,iVar4);
    }
  } while( true );
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CPhysicalCracker::verifyCandidateCpu (VA: 0x1403dcf60)
 * Original Unit : PhysicalCracker.cpp
 * Source Line   : MOBILeditForensic.exe.c:627199
 * REA Evidence  : ev_5dc319ff47681c6a0570dd719c4ce4f768d06c517d035388934b280dbea06a4d
 * Role          : CPU verifier for all Android physical modes including Mode 6 (spblob AES-GCM without Gatekeeper) & Mode 8 (FDE RSA-2048)
 * ========================================================================== */
// WARNING: Type propagation algorithm not settling

undefined8 FUN_1403dcf60(longlong param_1,QString *param_2)

{
  ulonglong uVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined4 *puVar7;
  undefined8 *******pppppppuVar8;
  QByteArray *pQVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  undefined4 *puVar12;
  undefined8 *******pppppppuVar13;
  undefined8 uVar14;
  QByteArray local_res8;
  undefined7 uStackX_9;
  undefined8 *******local_108;
  undefined8 uStack_100;
  longlong local_f8;
  ulonglong uStack_f0;
  undefined8 *******local_e8;
  undefined8 uStack_e0;
  size_t local_d8;
  ulonglong uStack_d0;
  undefined8 *******local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  ulonglong uStack_b0;
  undefined4 *local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  ulonglong uStack_90;
  undefined8 *******local_88;
  undefined8 local_80;
  undefined8 local_78;
  ulonglong uStack_70;
  longlong local_68 [2];
  undefined4 *local_58;
  undefined8 local_50;
  undefined4 *local_48;
  undefined8 local_40;
  
  uVar14 = 0;
  lVar5 = FUN_14019fd10((longlong *)(param_1 + 0x28));
  plVar6 = (longlong *)FUN_1403a5c80(lVar5);
  uVar3 = QString::toInt((QString *)(param_1 + 0x40),(bool *)0x0,10);
  puVar7 = (undefined4 *)FUN_1403ec310(plVar6,uVar3);
  switch(*puVar7) {
  case 0:
    lVar5 = FUN_1400e1f80();
    puVar11 = FUN_140565240(lVar5,(undefined8 *)&local_res8,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                            ,0xe7);
    QTextStream::operator<<((QTextStream *)*puVar11,"Unsupported brute force option");
    break;
  default:
    lVar5 = FUN_1400e1f80();
    puVar11 = FUN_140565240(lVar5,(undefined8 *)&local_res8,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                            ,0xeb);
    QTextStream::operator<<((QTextStream *)*puVar11,"Unknown brute force option");
    break;
  case 2:
    pQVar9 = (QByteArray *)QString::toUtf8(param_2);
    puVar11 = (undefined8 *)QByteArray::toStdString(pQVar9);
    bVar2 = FUN_1403dc9f0(param_1,puVar11);
    if (0xf < uStack_f0) {
      pppppppuVar8 = local_108;
      if ((0xfff < uStack_f0 + 1) &&
         (pppppppuVar8 = (undefined8 *******)local_108[-1],
         0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar8);
    }
    local_f8 = 0;
    uStack_f0 = 0xf;
    local_108 = (undefined8 *******)((ulonglong)local_108 & 0xffffffffffffff00);
    QByteArray::~QByteArray(&local_res8);
    if (bVar2) {
      return 0;
    }
    return 1;
  case 3:
    pQVar9 = (QByteArray *)QString::toUtf8(param_2);
    puVar11 = (undefined8 *)QByteArray::toStdString(pQVar9);
    bVar2 = FUN_1403dc6d0(param_1,puVar11);
    if (0xf < uStack_f0) {
      pppppppuVar8 = local_108;
      if ((0xfff < uStack_f0 + 1) &&
         (pppppppuVar8 = (undefined8 *******)local_108[-1],
         0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar8);
    }
    local_f8 = 0;
    uStack_f0 = 0xf;
    local_108 = (undefined8 *******)((ulonglong)local_108 & 0xffffffffffffff00);
    QByteArray::~QByteArray(&local_res8);
    if (!bVar2) {
      return 1;
    }
    return 0;
  case 4:
    pQVar9 = (QByteArray *)QString::toUtf8(param_2);
    QByteArray::toStdString(pQVar9);
    QByteArray::~QByteArray(&local_res8);
    FUN_1403d9be0(param_1,(longlong *)&local_108);
    if (local_f8 == 0) {
      uVar14 = 3;
    }
    else {
      bVar2 = FUN_1403dc9f0(param_1,&local_108);
      if (!bVar2) {
        if (uStack_f0 < 0x10) {
          return 1;
        }
        pppppppuVar8 = local_108;
        if ((uStack_f0 + 1 < 0x1000) ||
           (pppppppuVar8 = (undefined8 *******)local_108[-1],
           (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8)) < 0x20)) {
LAB_1403dddd8:
          thunk_FUN_140e3676c(pppppppuVar8);
          return 1;
        }
        goto LAB_1403dd1ed;
      }
    }
    if (uStack_f0 < 0x10) {
      return uVar14;
    }
    pppppppuVar8 = local_108;
    if ((uStack_f0 + 1 < 0x1000) ||
       (pppppppuVar8 = (undefined8 *******)local_108[-1],
       (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8)) < 0x20)) {
      thunk_FUN_140e3676c(pppppppuVar8);
      return uVar14;
    }
LAB_1403dd1ed:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  case 5:
    pQVar9 = (QByteArray *)QString::toUtf8(param_2);
    QByteArray::toStdString(pQVar9);
    QByteArray::~QByteArray(&local_res8);
    FUN_1403d9be0(param_1,(longlong *)&local_108);
    if (local_f8 == 0) {
      uVar14 = 3;
    }
    else {
      bVar2 = FUN_1403dc6d0(param_1,&local_108);
      if (!bVar2) {
        if (uStack_f0 < 0x10) {
          return 1;
        }
        pppppppuVar8 = local_108;
        if ((uStack_f0 + 1 < 0x1000) ||
           (pppppppuVar8 = (undefined8 *******)local_108[-1],
           (ulonglong)((longlong)local_108 + (-8 - (longlong)local_108[-1])) < 0x20))
        goto LAB_1403dddd8;
        goto LAB_1403dd2cf;
      }
    }
    if (uStack_f0 < 0x10) {
      return uVar14;
    }
    pppppppuVar8 = local_108;
    if ((uStack_f0 + 1 < 0x1000) ||
       (pppppppuVar8 = (undefined8 *******)local_108[-1],
       (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8)) < 0x20)) {
      thunk_FUN_140e3676c(pppppppuVar8);
      return uVar14;
    }
LAB_1403dd2cf:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  case 6:
    local_d8 = 0xe;
    uStack_d0 = 0xf;
    local_e8 = (undefined8 *******)0x746163696c707061;
    uStack_e0 = 0x64692d6e6f69;
    FUN_14030e3d0(&local_e8,0x92,(ulonglong)(byte)local_res8,0x92,'\0');
    FUN_1403d8d30(&local_e8,(undefined8 *)(puVar7 + 0x30));
    pQVar9 = (QByteArray *)QString::toUtf8(param_2);
    QByteArray::toStdString(pQVar9);
    uVar10 = FUN_1405e1990();
    if (0xf < uStack_90) {
      puVar12 = local_a8;
      if ((0xfff < uStack_90 + 1) &&
         (puVar12 = *(undefined4 **)(local_a8 + -2),
         0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)puVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(puVar12);
    }
    local_98 = 0;
    uStack_90 = 0xf;
    local_a8 = (undefined4 *)((ulonglong)local_a8 & 0xffffffffffffff00);
    QByteArray::~QByteArray(&local_res8);
    if ((char)uVar10 == '\0') {
      uVar14 = 3;
    }
    else {
      local_c8 = (undefined8 *******)0x0;
      uStack_c0 = 0;
      local_b8 = 0;
      uStack_b0 = 0;
      local_c8 = (undefined8 *******)FUN_140e361a4(0x50);
      local_b8 = 0x40;
      uStack_b0 = 0x4f;
      *local_c8 = (undefined8 ******)0x0;
      local_c8[1] = (undefined8 ******)0x0;
      local_c8[2] = (undefined8 ******)0x0;
      local_c8[3] = (undefined8 ******)0x0;
      local_c8[4] = (undefined8 ******)0x0;
      local_c8[5] = (undefined8 ******)0x0;
      local_c8[6] = (undefined8 ******)0x0;
      local_c8[7] = (undefined8 ******)0x0;
      *(undefined1 *)(local_c8 + 8) = 0;
      pppppppuVar8 = &local_e8;
      if (0xf < uStack_d0) {
        pppppppuVar8 = local_e8;
      }
      SHA512(pppppppuVar8,local_d8);
      FUN_1403d2fd0(&local_c8,0x20,'\0');
      local_68[0] = 0;
      local_68[1] = 0;
      local_58 = puVar7 + 0x48;
      if (0xf < *(ulonglong *)(puVar7 + 0x4e)) {
        local_58 = *(undefined4 **)(puVar7 + 0x48);
      }
      local_50 = *(undefined8 *)(puVar7 + 0x4c);
      local_48 = puVar7 + 0x38;
      if (0xf < *(ulonglong *)(puVar7 + 0x3e)) {
        local_48 = *(undefined4 **)(puVar7 + 0x38);
      }
      local_40 = *(undefined8 *)(puVar7 + 0x3c);
      local_88 = &local_c8;
      if (0xf < uStack_b0) {
        local_88 = local_c8;
      }
      local_80 = local_b8;
      local_a8 = puVar7 + 0x40;
      if (0xf < *(ulonglong *)(puVar7 + 0x46)) {
        local_a8 = *(undefined4 **)(puVar7 + 0x40);
      }
      local_a0 = *(undefined8 *)(puVar7 + 0x44);
      FUN_1403d8820(&local_108,0,&local_a8,&local_88,(longlong *)&local_48,(longlong *)&local_58,
                    local_68);
      if (local_f8 == 0) {
        if (0xf < uStack_f0) {
          pppppppuVar8 = local_108;
          if ((0xfff < uStack_f0 + 1) &&
             (pppppppuVar8 = (undefined8 *******)local_108[-1],
             0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8))))
          goto LAB_1403dd679;
          thunk_FUN_140e3676c(pppppppuVar8);
        }
        local_f8 = 0;
        uStack_f0 = 0xf;
        local_108 = (undefined8 *******)((ulonglong)local_108 & 0xffffffffffffff00);
        if (0xf < uStack_b0) {
          pppppppuVar8 = local_c8;
          if ((0xfff < uStack_b0 + 1) &&
             (pppppppuVar8 = (undefined8 *******)local_c8[-1],
             0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pppppppuVar8))))
          goto LAB_1403dd6ca;
          thunk_FUN_140e3676c(pppppppuVar8);
        }
        local_b8 = 0;
        uStack_b0 = 0xf;
        local_c8 = (undefined8 *******)((ulonglong)local_c8 & 0xffffffffffffff00);
        if (uStack_d0 < 0x10) {
          return 1;
        }
        pppppppuVar8 = local_e8;
        if ((uStack_d0 + 1 < 0x1000) ||
           (pppppppuVar8 = (undefined8 *******)local_e8[-1],
           (ulonglong)((longlong)local_e8 + (-8 - (longlong)local_e8[-1])) < 0x20))
        goto LAB_1403dddd8;
        goto LAB_1403dd726;
      }
      if (0xf < uStack_f0) {
        pppppppuVar8 = local_108;
        if ((0xfff < uStack_f0 + 1) &&
           (pppppppuVar8 = (undefined8 *******)local_108[-1],
           0x1f < (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8)))) {
LAB_1403dd679:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppppuVar8);
      }
      local_f8 = 0;
      uStack_f0 = 0xf;
      local_108 = (undefined8 *******)((ulonglong)local_108 & 0xffffffffffffff00);
      if (0xf < uStack_b0) {
        pppppppuVar8 = local_c8;
        if ((0xfff < uStack_b0 + 1) &&
           (pppppppuVar8 = (undefined8 *******)local_c8[-1],
           0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pppppppuVar8)))) {
LAB_1403dd6ca:
          uStack_f0 = 0xf;
          local_f8 = 0;
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppppuVar8);
      }
      local_b8 = 0;
      uStack_b0 = 0xf;
      local_c8 = (undefined8 *******)((ulonglong)local_c8 & 0xffffffffffffff00);
    }
    if (uStack_d0 < 0x10) {
      return uVar14;
    }
    pppppppuVar8 = local_e8;
    if ((uStack_d0 + 1 < 0x1000) ||
       (pppppppuVar8 = (undefined8 *******)local_e8[-1],
       (ulonglong)((longlong)local_e8 + (-8 - (longlong)pppppppuVar8)) < 0x20)) {
      thunk_FUN_140e3676c(pppppppuVar8);
      return uVar14;
    }
LAB_1403dd726:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  case 7:
    local_108 = (undefined8 *******)0x0;
    uStack_100 = 0;
    local_f8 = 0;
    uStack_f0 = 0;
    local_108 = (undefined8 *******)FUN_140e361a4(0x20);
    local_f8 = 0x10;
    uStack_f0 = 0x1f;
    *local_108 = (undefined8 ******)0x0;
    local_108[1] = (undefined8 ******)0x0;
    *(undefined1 *)(local_108 + 2) = 0;
    pQVar9 = (QByteArray *)QString::toUtf8(param_2);
    QByteArray::toStdString(pQVar9);
    uVar10 = FUN_1405e1990();
    if (0xf < uStack_b0) {
      pppppppuVar8 = local_c8;
      if ((0xfff < uStack_b0 + 1) &&
         (pppppppuVar8 = (undefined8 *******)local_c8[-1],
         0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pppppppuVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar8);
    }
    local_b8 = 0;
    uStack_b0 = 0xf;
    local_c8 = (undefined8 *******)((ulonglong)local_c8 & 0xffffffffffffff00);
    QByteArray::~QByteArray(&local_res8);
    if ((char)uVar10 == '\0') {
      uVar14 = 3;
    }
    else {
      local_e8 = (undefined8 *******)0x0;
      uStack_e0 = 0;
      local_d8 = 0;
      uStack_d0 = 0;
      local_e8 = (undefined8 *******)FUN_140e361a4(0x30);
      local_d8 = 0x20;
      uStack_d0 = 0x2f;
      *local_e8 = (undefined8 ******)0x0;
      local_e8[1] = (undefined8 ******)0x0;
      local_e8[2] = (undefined8 ******)0x0;
      local_e8[3] = (undefined8 ******)0x0;
      *(undefined1 *)(local_e8 + 4) = 0;
      uVar10 = FUN_1405e1990();
      uVar1 = uStack_d0;
      pppppppuVar8 = local_e8;
      if ((char)uVar10 == '\0') {
        uVar14 = 3;
      }
      else {
        puVar11 = (undefined8 *)(puVar7 + 0x50);
        if (0xf < *(ulonglong *)(puVar7 + 0x56)) {
          puVar11 = (undefined8 *)*puVar11;
        }
        pppppppuVar13 = &local_e8;
        if (0xf < uStack_d0) {
          pppppppuVar13 = local_e8;
        }
        if ((local_d8 != *(size_t *)(puVar7 + 0x54)) ||
           ((local_d8 != 0 && (iVar4 = memcmp(pppppppuVar13,puVar11,local_d8), iVar4 != 0)))) {
          if (0xf < uVar1) {
            pppppppuVar13 = pppppppuVar8;
            if ((0xfff < uVar1 + 1) &&
               (pppppppuVar13 = (undefined8 *******)pppppppuVar8[-1],
               0x1f < (ulonglong)((longlong)pppppppuVar8 + (-8 - (longlong)pppppppuVar13))))
            goto LAB_1403dd9c7;
            thunk_FUN_140e3676c(pppppppuVar13);
          }
          local_d8 = 0;
          uStack_d0 = 0xf;
          local_e8 = (undefined8 *******)((ulonglong)local_e8 & 0xffffffffffffff00);
          if (uStack_f0 < 0x10) {
            return 1;
          }
          pppppppuVar8 = local_108;
          if ((uStack_f0 + 1 < 0x1000) ||
             (pppppppuVar8 = (undefined8 *******)local_108[-1],
             (ulonglong)((longlong)local_108 + (-8 - (longlong)local_108[-1])) < 0x20))
          goto LAB_1403dddd8;
          goto LAB_1403dda29;
        }
      }
      if (0xf < uVar1) {
        pppppppuVar13 = pppppppuVar8;
        if ((0xfff < uVar1 + 1) &&
           (pppppppuVar13 = (undefined8 *******)pppppppuVar8[-1],
           0x1f < (ulonglong)((longlong)pppppppuVar8 + (-8 - (longlong)pppppppuVar13)))) {
LAB_1403dd9c7:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppppuVar13);
      }
      local_d8 = 0;
      uStack_d0 = 0xf;
      local_e8 = (undefined8 *******)((ulonglong)local_e8 & 0xffffffffffffff00);
    }
    if (uStack_f0 < 0x10) {
      return uVar14;
    }
    pppppppuVar8 = local_108;
    if ((uStack_f0 + 1 < 0x1000) ||
       (pppppppuVar8 = (undefined8 *******)local_108[-1],
       (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8)) < 0x20)) {
      thunk_FUN_140e3676c(pppppppuVar8);
      return uVar14;
    }
LAB_1403dda29:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  case 8:
    local_108 = (undefined8 *******)0x0;
    uStack_100 = 0;
    local_f8 = 0;
    uStack_f0 = 0;
    pppppppuVar8 = (undefined8 *******)FUN_140e361a4(0x110);
    local_f8 = 0x100;
    uStack_f0 = 0x10f;
    local_108 = pppppppuVar8;
    memset(pppppppuVar8,0,0x100);
    *(undefined1 *)(pppppppuVar8 + 0x20) = 0;
    pQVar9 = (QByteArray *)QString::toUtf8(param_2);
    QByteArray::toStdString(pQVar9);
    uVar10 = FUN_1405e1990();
    if (0xf < uStack_70) {
      pppppppuVar8 = local_88;
      if ((0xfff < uStack_70 + 1) &&
         (pppppppuVar8 = (undefined8 *******)local_88[-1],
         0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pppppppuVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar8);
    }
    local_78 = 0;
    uStack_70 = 0xf;
    local_88 = (undefined8 *******)((ulonglong)local_88 & 0xffffffffffffff00);
    QByteArray::~QByteArray(&local_res8);
    if ((char)uVar10 == '\0') {
      uVar14 = 3;
    }
    else {
      uStack_c0 = 0;
      local_b8 = 0;
      uStack_b0 = 0xf;
      local_c8 = (undefined8 *******)0x0;
      uVar10 = FUN_1405e14a0((undefined8 *)(puVar7 + 0x58),(undefined8 *)(puVar7 + 0x60),&local_108,
                             &local_c8);
      if ((char)uVar10 == '\0') {
        uVar14 = 3;
      }
      else {
        FUN_14036d7c0(&local_e8,0x10,'\0');
        uVar10 = FUN_1405e1990();
        if ((char)uVar10 == '\0') {
          uVar14 = 3;
        }
        else {
          FUN_14036d7c0(&local_a8,0x20,'\0');
          uVar10 = FUN_1405e1990();
          if ((char)uVar10 == '\0') {
            uVar14 = 3;
          }
          else {
            lVar5 = FUN_1403d8680(&local_a8,(undefined8 *)(puVar7 + 0x50));
            if ((char)lVar5 == '\0') {
              FUN_1400f48a0((longlong *)&local_a8);
              if (0xf < uStack_d0) {
                pppppppuVar8 = local_e8;
                if ((0xfff < uStack_d0 + 1) &&
                   (pppppppuVar8 = (undefined8 *******)local_e8[-1],
                   0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pppppppuVar8)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(pppppppuVar8);
              }
              local_d8 = 0;
              uStack_d0 = 0xf;
              local_e8 = (undefined8 *******)((ulonglong)local_e8 & 0xffffffffffffff00);
              if (0xf < uStack_b0) {
                pppppppuVar8 = local_c8;
                if ((0xfff < uStack_b0 + 1) &&
                   (pppppppuVar8 = (undefined8 *******)local_c8[-1],
                   0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pppppppuVar8))))
                goto LAB_1403ddd88;
                thunk_FUN_140e3676c(pppppppuVar8);
              }
              local_b8 = 0;
              uStack_b0 = 0xf;
              local_c8 = (undefined8 *******)((ulonglong)local_c8 & 0xffffffffffffff00);
              if (uStack_f0 < 0x10) {
                return 1;
              }
              pppppppuVar8 = local_108;
              if ((uStack_f0 + 1 < 0x1000) ||
                 (pppppppuVar8 = (undefined8 *******)local_108[-1],
                 (ulonglong)((longlong)local_108 + (-8 - (longlong)local_108[-1])) < 0x20))
              goto LAB_1403dddd8;
              goto LAB_1403dddd1;
            }
          }
          FUN_1400f48a0((longlong *)&local_a8);
        }
        if (0xf < uStack_d0) {
          FUN_1400f47c0(&local_e8,local_e8,uStack_d0);
        }
        local_d8 = 0;
        uStack_d0 = 0xf;
        local_e8 = (undefined8 *******)((ulonglong)local_e8 & 0xffffffffffffff00);
      }
      if (0xf < uStack_b0) {
        pppppppuVar8 = local_c8;
        if ((0xfff < uStack_b0 + 1) &&
           (pppppppuVar8 = (undefined8 *******)local_c8[-1],
           0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)pppppppuVar8)))) {
LAB_1403ddd88:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppppuVar8);
      }
      local_b8 = 0;
      uStack_b0 = 0xf;
      local_c8 = (undefined8 *******)((ulonglong)local_c8 & 0xffffffffffffff00);
    }
    if (uStack_f0 < 0x10) {
      return uVar14;
    }
    pppppppuVar8 = local_108;
    if ((uStack_f0 + 1 < 0x1000) ||
       (pppppppuVar8 = (undefined8 *******)local_108[-1],
       (ulonglong)((longlong)local_108 + (-8 - (longlong)pppppppuVar8)) < 0x20)) {
      thunk_FUN_140e3676c(pppppppuVar8);
      return uVar14;
    }
LAB_1403dddd1:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  case 9:
    lVar5 = FUN_1400e1f80();
    puVar11 = FUN_140565240(lVar5,(undefined8 *)&local_res8,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\PhysicalCracker.cpp"
                            ,0xe3);
    QTextStream::operator<<((QTextStream *)*puVar11,"FdePbkdf2 is not supported");
  }
  puVar11 = (undefined8 *)CONCAT71(uStackX_9,local_res8);
  if (puVar11 != (undefined8 *)0x0) {
    (**(code **)*puVar11)(puVar11,1);
  }
  return 3;
}
