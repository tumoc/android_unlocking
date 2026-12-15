/*
 * File: 14_soc_mtk_unisoc_exynos_and_packages.c
 * Subsystem: UnlockingPackage SQLite/Payload Manager & MediaTek / Unisoc (Spreadtrum) / Exynos / EDL Source & CryptoEngine Plugin Bridges
 * Original Units: UnlockingPackage.cpp, ExynosSource.cpp, MTKSource.cpp, CMtkCryptoEngine, SpreadtrumSource.cpp, SpreadtrumCryptoEngine.cpp, SpreadtrumImporterParser.cpp, EdlSource.cpp
 * VA Ranges: 0x1403883b0..0x140397d00, 0x1403b2ff0..0x1403b7920, 0x1403c33b0..0x1403c9a00, 0x140406690..0x140407350, 0x140477200..0x14047b670
 * Module: F:\mobile_edit\android_unlocking (Complete End-to-End Android Unlocking Pipeline, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x1403883b0 | MOBILeditForensic.exe.c:564532] */
QObject * FUN_1403883b0(QObject *param_1)

{
  uint uVar1;
  QObject *pQVar2;
  QObject *pQVar3;
  QObject *pQVar4;
  longlong lVar5;
  undefined8 uVar6;
  QTypedArrayData<> *local_res10;
  QObject *local_res18;
  uint in_stack_ffffffffffffff7c;
  code *local_48;
  longlong lStack_40;
  code *local_38;
  longlong lStack_30;
  code *local_28;
  undefined8 uStack_20;
  
  pQVar4 = (QObject *)0x0;
  QObject::QObject(param_1,(QObject *)0x0);
  *(undefined ***)param_1 = qunlocking::CUnlockingPackage::vftable;
  *(undefined ***)(param_1 + 0x10) = qunlocking::CUnlockingPackage::vftable;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0xf;
  param_1[0x28] = (QObject)0x0;
  *(undefined8 *)(param_1 + 0x48) = 0;
  if (DAT_143664900 == (QObject *)0x0) {
    local_38 = (code *)&DAT_1436649d8;
    lStack_30 = CONCAT71(lStack_30._1_7_,1);
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
    if (DAT_143664900 == (QObject *)0x0) {
      local_res18 = (QObject *)FUN_140e361a4(0x50);
      pQVar2 = pQVar4;
      if (local_res18 != (QObject *)0x0) {
        pQVar2 = FUN_140531310(local_res18);
      }
      DAT_143664a00 = 1;
      DAT_143664900 = pQVar2;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
  }
  pQVar2 = DAT_143664900;
  lStack_40 = (ulonglong)uStack_20._4_4_ << 0x20;
  local_48 = FUN_140393580;
  uStack_20 = (ulonglong)uStack_20._4_4_ << 0x20;
  local_28 = FUN_1405360a0;
  local_res18 = (QObject *)FUN_140e361a4(0x20);
  pQVar3 = pQVar4;
  if (local_res18 != (QObject *)0x0) {
    *(undefined4 *)local_res18 = 1;
    *(code **)(local_res18 + 8) = FUN_14038d700;
    *(code **)(local_res18 + 0x10) = local_48;
    *(longlong *)(local_res18 + 0x18) = lStack_40;
    pQVar3 = local_res18;
  }
  QObject::connectImpl
            ((QObject *)&local_res10,(void **)pQVar2,(QObject *)&local_28,(void **)param_1,
             (QSlotObjectBase *)&local_48,(ConnectionType)pQVar3,
             (int *)((ulonglong)in_stack_ffffffffffffff7c << 0x20),(QMetaObject *)0x0);
  if (local_res10 != (QTypedArrayData<> *)0x0) {
    QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
  }
  QMetaObject::Connection::~Connection((Connection *)&local_res10);
  uVar1 = uStack_20._4_4_;
  if (DAT_143664ae0 == (QObject *)0x0) {
    local_28 = (code *)&DAT_143664b50;
    uStack_20 = CONCAT71(uStack_20._1_7_,1);
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
    if (DAT_143664ae0 == (QObject *)0x0) {
      local_res18 = (QObject *)FUN_140e361a4(0x20);
      pQVar2 = pQVar4;
      if (local_res18 != (QObject *)0x0) {
        pQVar2 = FUN_140537740(local_res18);
      }
      DAT_143664b78 = 1;
      DAT_143664ae0 = pQVar2;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
  }
  pQVar2 = DAT_143664ae0;
  lStack_40 = (ulonglong)uVar1 << 0x20;
  local_48 = FUN_140393560;
  lStack_30 = (ulonglong)uVar1 << 0x20;
  local_38 = FUN_140544390;
  local_res18 = (QObject *)FUN_140e361a4(0x20);
  if (local_res18 != (QObject *)0x0) {
    *(undefined4 *)local_res18 = 1;
    *(undefined1 **)(local_res18 + 8) = &LAB_14038d7c0;
    *(code **)(local_res18 + 0x10) = local_48;
    *(longlong *)(local_res18 + 0x18) = lStack_40;
    pQVar4 = local_res18;
  }
  QObject::connectImpl
            ((QObject *)&local_res10,(void **)pQVar2,(QObject *)&local_38,(void **)param_1,
             (QSlotObjectBase *)&local_48,(ConnectionType)pQVar4,
             (int *)((ulonglong)in_stack_ffffffffffffff7c << 0x20),(QMetaObject *)0x0);
  if (local_res10 != (QTypedArrayData<> *)0x0) {
    QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
  }
  QMetaObject::Connection::~Connection((Connection *)&local_res10);
  lVar5 = FUN_140115500();
  local_res10 = QString::fromAscii_helper("UNL",3);
  uVar6 = FUN_140534e30(lVar5,(QString *)&local_res10);
  QString::~QString((QString *)&local_res10);
  if ((char)uVar6 != '\0') {
    FUN_14038f4e0((longlong)param_1);
  }
  return param_1;
}


/* [VA: 0x1403886c0 | MOBILeditForensic.exe.c:564649] */
undefined4 * FUN_1403886c0(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  QByteArray::QByteArray((QByteArray *)(param_1 + 2),(QByteArray *)(param_2 + 2));
  param_1[4] = param_2[4];
  QString::QString((QString *)(param_1 + 6),(QString *)(param_2 + 6));
  return param_1;
}


/* [VA: 0x140388740 | MOBILeditForensic.exe.c:564661] */
void FUN_140388740(undefined8 *param_1)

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
  FUN_14038a7e0((QMapDataBase *)*param_1);
  return;
}


/* [VA: 0x1403887a0 | MOBILeditForensic.exe.c:564686] */
void FUN_1403887a0(undefined8 *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  if (*piVar2 != 0) {
    if (*piVar2 != -1) {
      LOCK();
      iVar1 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar1 == 1) goto LAB_1403887bc;
    }
    return;
  }
LAB_1403887bc:
  FUN_14038ae10(param_1,(QArrayData *)*param_1);
  return;
}


/* [VA: 0x140388800 | MOBILeditForensic.exe.c:564710] */
void FUN_140388800(undefined8 *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)*param_1;
  if (*piVar2 != 0) {
    if (*piVar2 != -1) {
      LOCK();
      iVar1 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar1 == 1) goto LAB_14038881c;
    }
    return;
  }
LAB_14038881c:
  FUN_14038af10(param_1,(QArrayData *)*param_1);
  return;
}


/* [VA: 0x140388830 | MOBILeditForensic.exe.c:564734] */
void FUN_140388830(QString *param_1)

{
  if (param_1[0x10] == (QString)0xff) {
    return;
  }
  if (param_1[0x10] != (QString)0x0) {
    QString::~QString(param_1 + 8);
                    // WARNING: Could not recover jumptable at 0x00014038885c. Too many branches
                    // WARNING: Treating indirect jump as call
    QIcon::~QIcon((QIcon *)param_1);
    return;
  }
                    // WARNING: Could not recover jumptable at 0x000140388868. Too many branches
                    // WARNING: Treating indirect jump as call
  QString::~QString(param_1);
  return;
}


/* [VA: 0x140388880 | MOBILeditForensic.exe.c:564755] */
void FUN_140388880(QObject *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  void *pvVar4;
  longlong *plVar5;
  longlong lVar6;
  void *pvVar7;
  
  *(undefined ***)param_1 = qunlocking::CUnlockingPackage::vftable;
  *(undefined ***)(param_1 + 0x10) = qunlocking::CUnlockingPackage::vftable;
  FUN_140395100((longlong)param_1);
  if (0xf < *(ulonglong *)(param_1 + 0x40)) {
    pvVar4 = *(void **)(param_1 + 0x28);
    pvVar7 = pvVar4;
    if ((0xfff < *(ulonglong *)(param_1 + 0x40) + 1) &&
       (pvVar7 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0xf;
  param_1[0x28] = (QObject)0x0;
  plVar5 = *(longlong **)(param_1 + 0x20);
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
  *(undefined ***)(param_1 + 0x10) = qutils::CSingleton<>::vftable;
                    // WARNING: Could not recover jumptable at 0x000140388949. Too many branches
                    // WARNING: Treating indirect jump as call
  QObject::~QObject(param_1);
  return;
}


/* [VA: 0x140388970 | MOBILeditForensic.exe.c:564811] */
void FUN_140388970(longlong param_1)

{
  QString::~QString((QString *)(param_1 + 0x18));
                    // WARNING: Could not recover jumptable at 0x00014038898c. Too many branches
                    // WARNING: Treating indirect jump as call
  QByteArray::~QByteArray((QByteArray *)(param_1 + 8));
  return;
}


/* [VA: 0x1403889a0 | MOBILeditForensic.exe.c:564823] */
void FUN_1403889a0(QIcon *param_1)

{
  QString::~QString((QString *)(param_1 + 8));
                    // WARNING: Could not recover jumptable at 0x0001403889bb. Too many branches
                    // WARNING: Treating indirect jump as call
  QIcon::~QIcon(param_1);
  return;
}


/* [VA: 0x1403889d0 | MOBILeditForensic.exe.c:564835] */
void FUN_1403889d0(QString *param_1)

{
  FUN_1401e8770((undefined8 *)(param_1 + 8));
                    // WARNING: Could not recover jumptable at 0x0001403889ea. Too many branches
                    // WARNING: Treating indirect jump as call
  QString::~QString(param_1);
  return;
}


/* [VA: 0x140388a20 | MOBILeditForensic.exe.c:564847] */
void FUN_140388a20(QJsonObject *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = *(int **)(param_1 + 0x10);
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_140388a50;
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140388a50;
  }
  FUN_14038a7e0(*(QMapDataBase **)(param_1 + 0x10));
LAB_140388a50:
                    // WARNING: Could not recover jumptable at 0x000140388a58. Too many branches
                    // WARNING: Treating indirect jump as call
  QJsonObject::~QJsonObject(param_1);
  return;
}


/* [VA: 0x140388a60 | MOBILeditForensic.exe.c:564872] */
longlong * FUN_140388a60(longlong *param_1,longlong *param_2)

{
  int iVar1;
  QArrayData *pQVar2;
  longlong lVar3;
  QIcon *this;
  QArrayData *pQVar4;
  longlong local_res8;
  
  if (*param_2 == *param_1) {
    return param_1;
  }
  FUN_1401e78d0(&local_res8,param_2);
  pQVar2 = (QArrayData *)*param_1;
  *param_1 = local_res8;
  if (*(int *)pQVar2 == 0) {
LAB_140388ab7:
    lVar3 = *(longlong *)(pQVar2 + 0x10);
    iVar1 = *(int *)(pQVar2 + 4);
    pQVar4 = pQVar2 + lVar3;
    while (this = (QIcon *)pQVar4, this != (QIcon *)(pQVar2 + lVar3 + (longlong)iVar1 * 0x18)) {
      pQVar4 = (QArrayData *)(this + 0x18);
      if (this[0x10] != (QIcon)0xff) {
        if (this[0x10] == (QIcon)0x0) {
          QString::~QString((QString *)this);
        }
        else {
          QString::~QString((QString *)(this + 8));
          QIcon::~QIcon(this);
        }
      }
    }
    QArrayData::deallocate(pQVar2,0x18,8);
    return param_1;
  }
  if (*(int *)pQVar2 != -1) {
    LOCK();
    iVar1 = *(int *)pQVar2;
    *(int *)pQVar2 = *(int *)pQVar2 + -1;
    UNLOCK();
    if (iVar1 == 1) goto LAB_140388ab7;
  }
  return param_1;
}


/* [VA: 0x140388b68 | MOBILeditForensic.exe.c:564920] */
void FUN_140388b68(longlong param_1,uint param_2)

{
  FUN_140388bb0((QObject *)(param_1 + -0x10),param_2);
  return;
}


/* [VA: 0x140388b80 | MOBILeditForensic.exe.c:564929] */
undefined8 * FUN_140388b80(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = qutils::CSingleton<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140388bb0 | MOBILeditForensic.exe.c:564941] */
QObject * FUN_140388bb0(QObject *param_1,uint param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  void *pvVar4;
  longlong *plVar5;
  longlong lVar6;
  void *pvVar7;
  
  *(undefined ***)param_1 = qunlocking::CUnlockingPackage::vftable;
  *(undefined ***)(param_1 + 0x10) = qunlocking::CUnlockingPackage::vftable;
  FUN_140395100((longlong)param_1);
  if (0xf < *(ulonglong *)(param_1 + 0x40)) {
    pvVar4 = *(void **)(param_1 + 0x28);
    pvVar7 = pvVar4;
    if ((0xfff < *(ulonglong *)(param_1 + 0x40) + 1) &&
       (pvVar7 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0xf;
  param_1[0x28] = (QObject)0x0;
  plVar5 = *(longlong **)(param_1 + 0x20);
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
  *(undefined ***)(param_1 + 0x10) = qutils::CSingleton<>::vftable;
  QObject::~QObject(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140388cb0 | MOBILeditForensic.exe.c:564998] */
QJsonObject * FUN_140388cb0(QJsonObject *param_1,QJsonObject *param_2)

{
  if (param_2 != (QJsonObject *)0x0) {
    QJsonObject::QJsonObject(param_1,param_2);
    FUN_140387e50((longlong *)(param_1 + 0x10),(longlong *)(param_2 + 0x10));
    return param_1;
  }
  QJsonObject::QJsonObject(param_1);
  *(code **)(param_1 + 0x10) = shared_null_exref;
  return param_1;
}


/* [VA: 0x140388d20 | MOBILeditForensic.exe.c:565013] */
longlong * FUN_140388d20(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  QArrayData *pQVar2;
  
  if (param_2 != (longlong *)0x0) {
    plVar1 = FUN_140387ee0(param_1,param_2);
    return plVar1;
  }
  pQVar2 = QArrayData::sharedNull();
  *param_1 = (longlong)pQVar2;
  return param_1;
}


/* [VA: 0x140388d50 | MOBILeditForensic.exe.c:565030] */
void FUN_140388d50(QJsonObject *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = *(int **)(param_1 + 0x10);
  if (*piVar2 != 0) {
    if (*piVar2 == -1) goto LAB_140388d80;
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140388d80;
  }
  FUN_14038a7e0(*(QMapDataBase **)(param_1 + 0x10));
LAB_140388d80:
                    // WARNING: Could not recover jumptable at 0x000140388d88. Too many branches
                    // WARNING: Treating indirect jump as call
  QJsonObject::~QJsonObject(param_1);
  return;
}


/* [VA: 0x140388dc0 | MOBILeditForensic.exe.c:565055] */
void FUN_140388dc0(longlong *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint *puVar2;
  longlong lVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint uVar7;
  QByteArray local_20 [8];
  undefined4 local_18;
  QString local_10 [8];
  
  puVar2 = (uint *)*param_1;
  uVar5 = puVar2[2] & 0x7fffffff;
  uVar7 = puVar2[1] + 1;
  if ((*puVar2 < 2) && (uVar7 <= uVar5)) {
    lVar3 = *param_1;
    FUN_1403886c0((undefined4 *)
                  ((longlong)*(int *)(lVar3 + 4) * 0x20 + *(longlong *)(lVar3 + 0x10) + lVar3),
                  param_2);
  }
  else {
    uVar1 = *param_2;
    QByteArray::QByteArray(local_20,(QByteArray *)(param_2 + 2));
    local_18 = param_2[4];
    QString::QString(local_10,(QString *)(param_2 + 6));
    if (uVar5 < uVar7) {
      uVar4 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1403947d0(param_1,uVar4,-(uint)(uVar5 < uVar7) & 8);
    lVar3 = *param_1;
    puVar6 = (undefined4 *)
             ((longlong)*(int *)(lVar3 + 4) * 0x20 + *(longlong *)(lVar3 + 0x10) + lVar3);
    *puVar6 = uVar1;
    QByteArray::QByteArray((QByteArray *)(puVar6 + 2),local_20);
    puVar6[4] = local_18;
    QString::QString((QString *)(puVar6 + 6),local_10);
    QString::~QString(local_10);
    QByteArray::~QByteArray(local_20);
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140388ee0 | MOBILeditForensic.exe.c:565106] */
void FUN_140388ee0(longlong *param_1,QString *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  QString *pQVar5;
  uint uVar6;
  QString local_28 [8];
  QArrayData *local_20;
  undefined4 local_18;
  
  puVar1 = (uint *)*param_1;
  uVar4 = puVar1[2] & 0x7fffffff;
  uVar6 = puVar1[1] + 1;
  if ((*puVar1 < 2) && (uVar6 <= uVar4)) {
    lVar2 = *param_1;
    pQVar5 = (QString *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 0x18 + lVar2)
    ;
    QString::QString(pQVar5,param_2);
    FUN_1401e78d0((longlong *)(pQVar5 + 8),(longlong *)(param_2 + 8));
    *(undefined4 *)(pQVar5 + 0x10) = *(undefined4 *)(param_2 + 0x10);
  }
  else {
    QString::QString(local_28,param_2);
    FUN_1401e78d0((longlong *)&local_20,(longlong *)(param_2 + 8));
    local_18 = *(undefined4 *)(param_2 + 0x10);
    if (uVar4 < uVar6) {
      uVar3 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1401f0c80(param_1,uVar3,-(uint)(uVar4 < uVar6) & 8);
    lVar2 = *param_1;
    pQVar5 = (QString *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 0x18 + lVar2)
    ;
    QString::QString(pQVar5,local_28);
    *(QArrayData **)(pQVar5 + 8) = local_20;
    local_20 = QArrayData::sharedNull();
    *(undefined4 *)(pQVar5 + 0x10) = local_18;
    FUN_1401e8770(&local_20);
    QString::~QString(local_28);
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140389010 | MOBILeditForensic.exe.c:565157] */
void FUN_140389010(longlong *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint *puVar2;
  longlong lVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  QJsonObject local_20 [24];
  
  puVar2 = (uint *)*param_1;
  uVar7 = puVar2[2] & 0x7fffffff;
  uVar6 = puVar2[1] + 1;
  if ((*puVar2 < 2) && (uVar6 <= uVar7)) {
    lVar3 = *param_1;
    puVar4 = (undefined4 *)
             (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 0x18 + lVar3);
    *puVar4 = *param_2;
    QJsonObject::QJsonObject((QJsonObject *)(puVar4 + 2),(QJsonObject *)(param_2 + 2));
  }
  else {
    uVar1 = *param_2;
    QJsonObject::QJsonObject(local_20,(QJsonObject *)(param_2 + 2));
    if (uVar7 < uVar6) {
      uVar5 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_140394ab0(param_1,uVar5,-(uint)(uVar7 < uVar6) & 8);
    lVar3 = *param_1;
    puVar4 = (undefined4 *)
             (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 0x18 + lVar3);
    *puVar4 = uVar1;
    QJsonObject::QJsonObject((QJsonObject *)(puVar4 + 2),local_20);
    QJsonObject::~QJsonObject(local_20);
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140389100 | MOBILeditForensic.exe.c:565202] */
void FUN_140389100(longlong *param_1,undefined8 *param_2)

{
  uint *puVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  puVar1 = (uint *)*param_1;
  uVar4 = puVar1[2] & 0x7fffffff;
  uVar6 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_140394bf0(param_1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar2 = *param_1;
  *(undefined8 *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2) =
       *param_2;
  pQVar3 = QArrayData::sharedNull();
  *param_2 = pQVar3;
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140389190 | MOBILeditForensic.exe.c:565235] */
void FUN_140389190(longlong *param_1,undefined8 *param_2)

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
    FUN_1401f55b0(param_1,uVar3,-(uint)(uVar5 < uVar6) & 8);
  }
  lVar2 = *param_1;
  puVar4 = (undefined8 *)
           ((longlong)*(int *)(lVar2 + 4) * 0x20 + *(longlong *)(lVar2 + 0x10) + lVar2);
  *puVar4 = *param_2;
  QString::QString((QString *)(puVar4 + 1),(QString *)(param_2 + 1));
  QString::QString((QString *)(puVar4 + 2),(QString *)(param_2 + 2));
  QString::QString((QString *)(puVar4 + 3),(QString *)(param_2 + 3));
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140389250 | MOBILeditForensic.exe.c:565270] */
void FUN_140389250(longlong *param_1,QIcon *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  QIcon *this;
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
    FUN_1401f0f50(param_1,uVar4,-(uint)(uVar3 < uVar5) & 8);
  }
  lVar2 = *param_1;
  this = (QIcon *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 0x18 + lVar2);
  this[0x10] = (QIcon)0xff;
  if (param_2[0x10] != (QIcon)0xff) {
    if (param_2[0x10] == (QIcon)0x0) {
      QString::QString((QString *)this,(QString *)param_2);
      this[0x10] = (QIcon)0x0;
    }
    else {
      QIcon::QIcon(this,param_2);
      QString::QString((QString *)(this + 8),(QString *)(param_2 + 8));
      this[0x10] = (QIcon)0x1;
    }
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140389320 | MOBILeditForensic.exe.c:565312] */
void FUN_140389320(longlong *param_1,QByteArray *param_2)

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
    FUN_140394e60(param_1,uVar4,-(uint)(uVar3 < uVar5) & 8);
  }
  lVar2 = *param_1;
  QByteArray::QByteArray
            ((QByteArray *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2)
             ,param_2);
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x1403893b0 | MOBILeditForensic.exe.c:565343] */
QString * FUN_1403893b0(QString *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  Data *pDVar4;
  longlong lVar5;
  QArrayData *pQVar6;
  QArrayData *pQVar7;
  undefined8 uVar8;
  QChar *pQVar9;
  QString *pQVar10;
  QString *this;
  Data *local_res10;
  QStringList local_res18 [8];
  QTypedArrayData<> *local_res20;
  QString local_60 [8];
  QString local_58 [8];
  longlong local_50;
  longlong *local_48;
  undefined4 local_40;
  QString local_38 [8];
  int local_30;
  
  local_res10 = (Data *)shared_null_exref;
  lVar5 = FUN_140128a30();
  FUN_14053c880(lVar5,&local_50);
  pQVar6 = FUN_140389600(&DAT_143665ae0);
  pQVar7 = (QArrayData *)FUN_14038ab00(&DAT_143665ae0);
  for (; pQVar6 != pQVar7; pQVar6 = pQVar6 + 0x18) {
    local_40 = *(undefined4 *)pQVar6;
    QString::QString(local_38,(QString *)(pQVar6 + 8));
    local_30 = *(int *)(pQVar6 + 0x10);
    uVar8 = FUN_140541250(&local_50,local_30);
    if ((char)uVar8 != '\0') {
      FUN_14010cec0((QListData *)&local_res10,local_38);
    }
    QString::~QString(local_38);
  }
  local_res20 = QString::fromAscii_helper("\", \"",4);
  pQVar9 = QString::constData((QString *)&local_res20);
  QtPrivate::QStringList_join(local_res18,(QChar *)&local_res10,(int)pQVar9);
  pQVar10 = FUN_140151350(local_58,0x41911678,(QString *)local_res18);
  QString::QString(param_1,pQVar10);
  pQVar10 = (QString *)QString::fromUtf8((char *)local_60,0x41911678);
  QString::append(param_1,pQVar10);
  QString::~QString(local_60);
  QString::~QString(local_58);
  QString::~QString((QString *)local_res18);
  QString::~QString((QString *)&local_res20);
  if (local_48 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_48 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_48)(local_48);
      LOCK();
      piVar2 = (int *)((longlong)local_48 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_48 + 8))(local_48);
      }
    }
  }
  pDVar4 = local_res10;
  if (*(int *)local_res10 != 0) {
    if (*(int *)local_res10 == -1) {
      return param_1;
    }
    LOCK();
    iVar3 = *(int *)local_res10;
    *(int *)local_res10 = *(int *)local_res10 + -1;
    UNLOCK();
    if (iVar3 != 1) {
      return param_1;
    }
  }
  pQVar10 = (QString *)(local_res10 + ((longlong)*(int *)(local_res10 + 8) + 2) * 8);
  this = (QString *)(local_res10 + ((longlong)*(int *)(local_res10 + 0xc) + 2) * 8);
  while (this != pQVar10) {
    this = this + -8;
    QString::~QString(this);
  }
  QListData::dispose(pDVar4);
  return param_1;
}


/* [VA: 0x1403895b0 | MOBILeditForensic.exe.c:565437] */
longlong FUN_1403895b0(longlong param_1)

{
  return *(longlong *)(param_1 + 0x10) + param_1;
}


/* [VA: 0x140389600 | MOBILeditForensic.exe.c:565445] */
QArrayData * FUN_140389600(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (1 < *(uint *)*param_1) {
    uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar2 == 0) {
      pQVar1 = QArrayData::allocate(0x18,8,0,2);
      *param_1 = (longlong)pQVar1;
      return pQVar1 + *(longlong *)(pQVar1 + 0x10);
    }
    FUN_140394950(param_1,uVar2,0);
  }
  return (QArrayData *)(*(longlong *)(*param_1 + 0x10) + *param_1);
}


/* [VA: 0x140389670 | MOBILeditForensic.exe.c:565465] */
ulonglong FUN_140389670(longlong param_1,QString *param_2,longlong *param_3)

{
  uint *puVar1;
  int *piVar2;
  longlong *plVar3;
  uint uVar4;
  int iVar5;
  QObject *pQVar6;
  bool bVar7;
  longlong lVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  QString *pQVar11;
  QString *pQVar12;
  QCoreApplication *pQVar13;
  QThread *pQVar14;
  QThread *pQVar15;
  ulonglong extraout_RAX;
  ulonglong uVar16;
  undefined8 uVar17;
  bool bVar18;
  QTypedArrayData<> *local_res8 [2];
  longlong *local_res18;
  QTypedArrayData<> *local_res20;
  QString local_a8 [8];
  QString *local_a0;
  longlong local_98 [2];
  longlong local_88;
  longlong *plStack_80;
  QString local_78 [8];
  longlong local_70;
  longlong local_68;
  QString *local_60;
  QString local_58 [8];
  QTypedArrayData<> *local_50;
  QString *local_48;
  longlong lStack_40;
  QString **local_38 [2];
  
  bVar18 = false;
  local_res8[0] = (QTypedArrayData<> *)((ulonglong)local_res8[0] & 0xffffffff00000000);
  local_res18 = param_3;
  if (*(longlong *)(param_1 + 0x18) == 0) {
    lVar8 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar8,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x377);
    QTextStream::operator<<((QTextStream *)*puVar9,"Unlocking package not installed");
    if (local_res20 != (QTypedArrayData<> *)0x0) {
      (*(code *)**(undefined8 **)local_res20)(local_res20,1);
    }
    QMetaObject::tr((QMetaObject *)&DAT_1434e8248,(char *)local_res8,
                    "Invalid unlocking package loaded",0);
    lVar8 = *param_3;
    if (lVar8 == 0) {
      pQVar13 = QCoreApplication::instance();
      pQVar14 = QObject::thread((QObject *)pQVar13);
      pQVar15 = QThread::currentThread();
      if (pQVar15 == pQVar14) {
        local_a0 = (QString *)&local_res20;
        local_res20 = QString::fromAscii_helper((char *)&PTR_143021428,0);
        local_50 = (QTypedArrayData<> *)local_a8;
        pQVar11 = (QString *)QString::QString(local_a8,(QString *)local_res8);
        local_60 = (QString *)local_98;
        QMetaObject::tr((QMetaObject *)&DAT_1434e8248,(char *)local_98,"Error",0);
        lVar8 = FUN_14038ba10();
        FUN_14095f130(lVar8,(QString *)local_98,pQVar11,(QString *)&local_res20);
      }
    }
    else {
      plVar10 = (longlong *)QUuid::QUuid((QUuid *)&local_48);
      local_88 = *plVar10;
      plStack_80 = (longlong *)plVar10[1];
      pQVar11 = (QString *)QString::QString((QString *)&local_res20,(QString *)local_res8);
      pQVar6 = *(QObject **)(lVar8 + 0x30);
      local_a0 = pQVar11;
      pQVar12 = (QString *)QString::QString(local_a8,pQVar11);
      FUN_1405903e0(pQVar6,pQVar12,2,&local_88);
      QString::~QString(pQVar11);
    }
    QString::~QString((QString *)local_res8);
    plVar10 = (longlong *)param_3[1];
    uVar16 = extraout_RAX;
    if (plVar10 != (longlong *)0x0) {
      LOCK();
      puVar1 = (uint *)(plVar10 + 1);
      uVar4 = *puVar1;
      uVar16 = (ulonglong)uVar4;
      *puVar1 = *puVar1 - 1;
      UNLOCK();
      if (uVar4 == 1) {
        uVar16 = (**(code **)*plVar10)(plVar10);
        LOCK();
        piVar2 = (int *)((longlong)plVar10 + 0xc);
        iVar5 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          uVar16 = (**(code **)(*plVar10 + 8))(plVar10);
          return uVar16 & 0xffffffffffffff00;
        }
      }
    }
    goto LAB_140389cdd;
  }
  bVar7 = FUN_14052da40(*(longlong *)(param_1 + 0x18),param_2);
  if (bVar7) goto LAB_140389965;
  FUN_140394340(param_1,local_78,param_2);
  if ((*(int *)(local_68 + 4) == 0) || (*(int *)(local_70 + 4) == 0)) {
    lVar8 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar8,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x394);
    QTextStream::operator<<((QTextStream *)*puVar9,"Broken unlocking path");
    if (local_res8[0] != (QTypedArrayData<> *)0x0) {
      (*(code *)**(undefined8 **)local_res8[0])(local_res8[0],1);
    }
    QMetaObject::tr((QMetaObject *)&DAT_1434e8248,(char *)local_58,
                    "Invalid unlocking package loaded",0);
    lVar8 = *param_3;
    if (lVar8 == 0) {
      pQVar13 = QCoreApplication::instance();
      pQVar14 = QObject::thread((QObject *)pQVar13);
      pQVar15 = QThread::currentThread();
      if (pQVar15 == pQVar14) {
        local_48 = (QString *)local_res8;
        local_res8[0] = QString::fromAscii_helper((char *)&PTR_143021428,0);
        local_38[0] = &local_a0;
        pQVar11 = (QString *)QString::QString((QString *)&local_a0,local_58);
        local_60 = (QString *)&local_res20;
        QMetaObject::tr((QMetaObject *)&DAT_1434e8248,(char *)&local_res20,"Error",0);
        lVar8 = FUN_14038ba10();
        FUN_14095f130(lVar8,(QString *)&local_res20,pQVar11,(QString *)local_res8);
      }
    }
    else {
      plVar10 = (longlong *)QUuid::QUuid((QUuid *)local_38);
      local_88 = *plVar10;
      plStack_80 = (longlong *)plVar10[1];
      pQVar11 = (QString *)QString::QString((QString *)local_res8,local_58);
      pQVar6 = *(QObject **)(lVar8 + 0x30);
      local_48 = pQVar11;
      pQVar12 = (QString *)QString::QString((QString *)&local_res20,pQVar11);
      FUN_1405903e0(pQVar6,pQVar12,2,&local_88);
      QString::~QString(pQVar11);
    }
    QString::~QString(local_58);
  }
  else {
    lVar8 = FUN_140115500();
    FUN_140533060(lVar8,&local_88,(QString *)&local_68);
    if (local_88 == 0) {
LAB_1403898f9:
      bVar7 = false;
    }
    else {
      pQVar11 = (QString *)FUN_14052fb00(local_88,local_a8);
      bVar18 = true;
      local_res8[0] = (QTypedArrayData<> *)CONCAT44(local_res8[0]._4_4_,1);
      bVar7 = operator<(pQVar11,(QString *)&local_70);
      if (bVar7) goto LAB_1403898f9;
      bVar7 = FUN_14052da40(local_88,local_78);
      if (!bVar7) goto LAB_1403898f9;
      bVar7 = true;
    }
    if (bVar18) {
      QString::~QString(local_a8);
    }
    if (bVar7) {
      if (plStack_80 != (longlong *)0x0) {
        LOCK();
        plVar10 = plStack_80 + 1;
        lVar8 = *plVar10;
        *(int *)plVar10 = (int)*plVar10 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*plStack_80)(plStack_80);
          LOCK();
          piVar2 = (int *)((longlong)plStack_80 + 0xc);
          iVar5 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar5 == 1) {
            (**(code **)(*plStack_80 + 8))(plStack_80);
          }
        }
      }
      QString::~QString((QString *)&local_68);
      QString::~QString((QString *)&local_70);
      QString::~QString(local_78);
LAB_140389965:
      uVar17 = FUN_140103bf0((longlong)param_3);
      return CONCAT71((int7)((ulonglong)uVar17 >> 8),1);
    }
    FUN_14052f670(*(longlong *)(param_1 + 0x18),local_98);
    QMetaObject::tr((QMetaObject *)&DAT_1434e8248,(char *)local_res8,
                    "%1 %2 package is required to continue.",0x41cdf898);
    pQVar11 = (QString *)&local_68;
    if (*(int *)(local_98[0] + 4) != 0) {
      pQVar11 = (QString *)local_98;
    }
    FUN_1401f5cf0((QString *)local_res8,&local_res20,pQVar11,(QString *)&local_70);
    QString::~QString((QString *)local_res8);
    lVar8 = *param_3;
    if (lVar8 == 0) {
      pQVar13 = QCoreApplication::instance();
      pQVar14 = QObject::thread((QObject *)pQVar13);
      pQVar15 = QThread::currentThread();
      if (pQVar15 == pQVar14) {
        local_60 = (QString *)&local_50;
        local_50 = QString::fromAscii_helper((char *)&PTR_143021428,0);
        local_38[0] = &local_a0;
        pQVar11 = (QString *)QString::QString((QString *)&local_a0,(QString *)&local_res20);
        local_48 = local_a8;
        QMetaObject::tr((QMetaObject *)&DAT_1434e8248,(char *)local_a8,"Missing package",0);
        lVar8 = FUN_14038ba10();
        FUN_14095f130(lVar8,local_a8,pQVar11,(QString *)&local_50);
      }
    }
    else {
      plVar10 = (longlong *)QUuid::QUuid((QUuid *)local_38);
      local_48 = (QString *)*plVar10;
      lStack_40 = plVar10[1];
      pQVar11 = (QString *)QString::QString((QString *)local_res8,(QString *)&local_res20);
      pQVar6 = *(QObject **)(lVar8 + 0x30);
      local_60 = pQVar11;
      pQVar12 = (QString *)QString::QString(local_a8,pQVar11);
      FUN_1405903e0(pQVar6,pQVar12,2,&local_48);
      QString::~QString(pQVar11);
    }
    QString::~QString((QString *)&local_res20);
    QString::~QString((QString *)local_98);
    plVar10 = plStack_80;
    if (plStack_80 != (longlong *)0x0) {
      LOCK();
      plVar3 = plStack_80 + 1;
      lVar8 = *plVar3;
      *(int *)plVar3 = (int)*plVar3 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        (**(code **)*plStack_80)(plStack_80);
        LOCK();
        piVar2 = (int *)((longlong)plVar10 + 0xc);
        iVar5 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          (**(code **)(*plVar10 + 8))(plVar10);
        }
      }
    }
  }
  QString::~QString((QString *)&local_68);
  QString::~QString((QString *)&local_70);
  QString::~QString(local_78);
  uVar16 = FUN_140103bf0((longlong)param_3);
LAB_140389cdd:
  return uVar16 & 0xffffffffffffff00;
}


/* [VA: 0x140389cf0 | MOBILeditForensic.exe.c:565728] */
undefined8 FUN_140389cf0(longlong param_1,QJsonObject *param_2,longlong *param_3)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  QJsonValue *pQVar6;
  longlong lVar7;
  undefined8 uVar8;
  ulonglong extraout_RAX;
  ulonglong uVar9;
  ulonglong extraout_RAX_00;
  QString local_res20 [8];
  QTypedArrayData<> *local_b8;
  QTypedArrayData<> *local_b0;
  longlong local_a8;
  longlong lStack_a0;
  QJsonArray *local_90;
  int local_88;
  QJsonArray local_80 [16];
  QJsonObject local_70 [32];
  QString local_50 [24];
  QString local_38 [32];
  
  local_b8 = QString::fromAscii_helper("payloads",8);
  pQVar6 = (QJsonValue *)QJsonObject::value(param_2,local_50);
  QJsonValue::toArray(pQVar6);
  QJsonValue::~QJsonValue((QJsonValue *)local_50);
  QString::~QString((QString *)&local_b8);
  QJsonArray::constBegin(local_80);
  lVar7 = QJsonArray::constEnd(local_80);
  if (local_88 != *(int *)(lVar7 + 8)) {
    do {
      QJsonArray::at(local_90,(int)&local_a8);
      QJsonValue::toObject((QJsonValue *)&local_a8);
      QJsonValue::~QJsonValue((QJsonValue *)&local_a8);
      local_b0 = QString::fromAscii_helper("path",4);
      pQVar6 = (QJsonValue *)QJsonObject::value(local_70,local_38);
      QJsonValue::toString(pQVar6);
      QJsonValue::~QJsonValue((QJsonValue *)local_38);
      QString::~QString((QString *)&local_b0);
      if (param_3[1] != 0) {
        LOCK();
        piVar1 = (int *)(param_3[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_a8 = *param_3;
      lStack_a0 = param_3[1];
      uVar8 = FUN_140389670(param_1,local_res20,&local_a8);
      if ((char)uVar8 == '\0') {
        QString::~QString(local_res20);
        QJsonObject::~QJsonObject(local_70);
        QJsonArray::~QJsonArray(local_80);
        plVar5 = (longlong *)param_3[1];
        uVar9 = extraout_RAX_00;
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          puVar2 = (uint *)(plVar5 + 1);
          uVar3 = *puVar2;
          uVar9 = (ulonglong)uVar3;
          *puVar2 = *puVar2 - 1;
          UNLOCK();
          if (uVar3 == 1) {
            uVar9 = (**(code **)*plVar5)(plVar5);
            LOCK();
            piVar1 = (int *)((longlong)plVar5 + 0xc);
            iVar4 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              uVar9 = (**(code **)(*plVar5 + 8))(plVar5);
            }
          }
        }
        return uVar9 & 0xffffffffffffff00;
      }
      QString::~QString(local_res20);
      QJsonObject::~QJsonObject(local_70);
      local_88 = local_88 + 1;
      lVar7 = QJsonArray::constEnd(local_80);
    } while (local_88 != *(int *)(lVar7 + 8));
  }
  QJsonArray::~QJsonArray(local_80);
  plVar5 = (longlong *)param_3[1];
  uVar9 = extraout_RAX;
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    puVar2 = (uint *)(plVar5 + 1);
    uVar3 = *puVar2;
    uVar9 = (ulonglong)uVar3;
    *puVar2 = *puVar2 - 1;
    UNLOCK();
    if (uVar3 == 1) {
      uVar9 = (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar4 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        uVar9 = (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  return CONCAT71((int7)(uVar9 >> 8),1);
}


/* [VA: 0x140389f20 | MOBILeditForensic.exe.c:565840] */
QListData * FUN_140389f20(longlong param_1,QListData *param_2,undefined8 param_3,int param_4)

{
  undefined2 *puVar1;
  undefined8 uVar2;
  QListData *local_res10;
  QTypedArrayData<> *local_20;
  QString local_18 [16];
  
  local_res10 = param_2;
  local_20 = QString::fromAscii_helper("AND chipsetId=%1",0x10);
  puVar1 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  uVar2 = QString::arg((QString *)&local_20,local_18,param_3,0,10,*puVar1);
  FUN_14038af80(param_1,param_2,param_4,uVar2);
  QString::~QString(local_18);
  QString::~QString((QString *)&local_20);
  return param_2;
}


/* [VA: 0x140389fe0 | MOBILeditForensic.exe.c:565861] */
QListData * FUN_140389fe0(QListData *param_1,undefined8 param_2,int param_3)

{
  longlong lVar1;
  undefined2 *puVar2;
  undefined8 uVar3;
  QListData *local_res8;
  QTypedArrayData<> *local_res20;
  QString local_20 [8];
  
  local_res8 = param_1;
  lVar1 = FUN_14038db40();
  local_res20 = QString::fromAscii_helper("AND chipsetId=%1",0x10);
  puVar2 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar3 = QString::arg((QString *)&local_res20,local_20,param_2,0,10,*puVar2);
  FUN_14038af80(lVar1,param_1,param_3,uVar3);
  QString::~QString(local_20);
  QString::~QString((QString *)&local_res20);
  return param_1;
}


/* [VA: 0x14038a090 | MOBILeditForensic.exe.c:565884] */
QHashData * FUN_14038a090(longlong param_1,QHashData *param_2,undefined8 param_3)

{
  QHashData *local_res10;
  
  local_res10 = param_2;
  local_res10 = (QHashData *)QString::fromAscii_helper("chipsetId",9);
  FUN_140393200(param_1,param_2,(QString *)&local_res10,param_3);
  return param_2;
}


/* [VA: 0x14038a0f0 | MOBILeditForensic.exe.c:565897] */
QHashData * FUN_14038a0f0(QHashData *param_1,undefined8 param_2)

{
  longlong lVar1;
  QHashData *local_res8;
  
  local_res8 = param_1;
  lVar1 = FUN_14038db40();
  local_res8 = (QHashData *)QString::fromAscii_helper("chipsetId",9);
  FUN_140393200(lVar1,param_1,(QString *)&local_res8,param_2);
  return param_1;
}


/* [VA: 0x14038a150 | MOBILeditForensic.exe.c:565912] */
longlong *
FUN_14038a150(longlong param_1,longlong *param_2,undefined8 param_3,int param_4,QListData *param_5)

{
  undefined2 *puVar1;
  undefined8 uVar2;
  longlong *local_res10;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  QTypedArrayData<> *local_20;
  QString local_18 [16];
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  local_res10 = param_2;
  local_20 = QString::fromAscii_helper("AND chipsetId=%1",0x10);
  puVar1 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  uVar2 = QString::arg((QString *)&local_20,local_18,param_3,0,CONCAT44(uVar3,10),*puVar1);
  FUN_14038ceb0(param_1,param_2,param_4,uVar2,param_5);
  QString::~QString(local_18);
  QString::~QString((QString *)&local_20);
  return param_2;
}


/* [VA: 0x14038a210 | MOBILeditForensic.exe.c:565937] */
longlong * FUN_14038a210(longlong *param_1,undefined8 param_2,int param_3,QListData *param_4)

{
  longlong lVar1;
  undefined2 *puVar2;
  undefined8 uVar3;
  longlong *local_res8;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar4;
  QTypedArrayData<> *local_30;
  QString local_28 [16];
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  local_res8 = param_1;
  lVar1 = FUN_14038db40();
  local_30 = QString::fromAscii_helper("AND chipsetId=%1",0x10);
  puVar2 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar3 = QString::arg((QString *)&local_30,local_28,param_2,0,CONCAT44(uVar4,10),*puVar2);
  FUN_14038ceb0(lVar1,param_1,param_3,uVar3,param_4);
  QString::~QString(local_28);
  QString::~QString((QString *)&local_30);
  return param_1;
}


/* [VA: 0x14038a2d0 | MOBILeditForensic.exe.c:565963] */
longlong * FUN_14038a2d0(longlong param_1,longlong *param_2)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  QString *pQVar3;
  longlong *local_res10;
  QTypedArrayData<> *local_res18;
  QString local_res20 [8];
  QString local_20 [8];
  
  local_res10 = param_2;
  local_res18 = QString::fromAscii_helper
                          ("SELECT DISTINCT vendor, name, chipsets.chipsetId FROM chipsets JOIN unlockings ON chipsets.chipsetId = unlockings.chipsetId WHERE unlockingMethod IN (%1) ORDER BY vendor COLLATE NOCASE, name COLLATE NOCASE"
                           ,0xcd);
  puVar2 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  uVar1 = *puVar2;
  pQVar3 = FUN_1403893b0(local_20);
  pQVar3 = (QString *)QString::arg((QString *)&local_res18,local_res20,pQVar3,0,uVar1);
  FUN_140392eb0(param_1,param_2,pQVar3,'\0');
  QString::~QString(local_res20);
  QString::~QString(local_20);
  QString::~QString((QString *)&local_res18);
  return param_2;
}


/* [VA: 0x14038a370 | MOBILeditForensic.exe.c:565991] */
longlong * FUN_14038a370(longlong *param_1)

{
  undefined2 uVar1;
  longlong lVar2;
  undefined2 *puVar3;
  QString *pQVar4;
  longlong *local_res8;
  QTypedArrayData<> *local_res10;
  QString local_res18 [8];
  QString local_res20 [8];
  
  local_res8 = param_1;
  lVar2 = FUN_14038db40();
  local_res10 = QString::fromAscii_helper
                          ("SELECT DISTINCT vendor, name, chipsets.chipsetId FROM chipsets JOIN unlockings ON chipsets.chipsetId = unlockings.chipsetId WHERE unlockingMethod IN (%1) ORDER BY vendor COLLATE NOCASE, name COLLATE NOCASE"
                           ,0xcd);
  puVar3 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar1 = *puVar3;
  pQVar4 = FUN_1403893b0(local_res20);
  pQVar4 = (QString *)QString::arg((QString *)&local_res10,local_res18,pQVar4,0,uVar1);
  FUN_140392eb0(lVar2,param_1,pQVar4,'\0');
  QString::~QString(local_res18);
  QString::~QString(local_res20);
  QString::~QString((QString *)&local_res10);
  return param_1;
}


/* [VA: 0x14038a420 | MOBILeditForensic.exe.c:566021] */
QMapNodeBase * FUN_14038a420(Color *param_1,QMapDataBase *param_2)

{
  QMapNodeBase *this;
  QMapNodeBase *pQVar1;
  
  this = FUN_14038a6f0(param_2,(QString *)(param_1 + 6),(QByteArray *)(param_1 + 8),
                       (QMapNodeBase *)0x0,false);
  QMapNodeBase::setColor(this,*param_1 & 1);
  if (*(Color **)(param_1 + 2) == (Color *)0x0) {
    *(undefined8 *)(this + 8) = 0;
  }
  else {
    pQVar1 = FUN_14038a420(*(Color **)(param_1 + 2),param_2);
    *(QMapNodeBase **)(this + 8) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
  }
  if (*(Color **)(param_1 + 4) != (Color *)0x0) {
    pQVar1 = FUN_14038a420(*(Color **)(param_1 + 4),param_2);
    *(QMapNodeBase **)(this + 0x10) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
    return this;
  }
  *(undefined8 *)(this + 0x10) = 0;
  return this;
}


/* [VA: 0x14038a4e0 | MOBILeditForensic.exe.c:566050] */
void FUN_14038a4e0(undefined8 param_1,undefined4 *param_2,undefined4 *param_3,longlong param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  if (param_2 != param_3) {
    puVar2 = param_2;
    do {
      puVar1 = (undefined4 *)((param_4 - (longlong)param_2) + (longlong)puVar2);
      puVar3 = puVar2 + 8;
      *puVar1 = *puVar2;
      QByteArray::QByteArray((QByteArray *)(puVar1 + 2),(QByteArray *)(puVar2 + 2));
      puVar1[4] = puVar2[4];
      QString::QString((QString *)(puVar1 + 6),(QString *)(puVar2 + 6));
      puVar2 = puVar3;
    } while (puVar3 != param_3);
  }
  return;
}


/* [VA: 0x14038a570 | MOBILeditForensic.exe.c:566074] */
void FUN_14038a570(undefined8 param_1,longlong *param_2,longlong *param_3,longlong param_4)

{
  longlong *plVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  undefined4 *puVar8;
  QArrayData *pQVar9;
  undefined4 *puVar10;
  longlong *plVar11;
  longlong *plVar12;
  
  if (param_2 != param_3) {
    plVar11 = param_2;
    do {
      plVar1 = (longlong *)((param_4 - (longlong)param_2) + (longlong)plVar11);
      plVar12 = plVar11 + 1;
      piVar4 = (int *)*plVar11;
      if (*piVar4 == 0) {
        uVar2 = *(uint *)(*plVar11 + 8);
        if ((int)uVar2 < 0) {
          pQVar9 = QArrayData::allocate(0x20,8,uVar2 & 0x7fffffff,0);
          *plVar1 = (longlong)pQVar9;
          if (pQVar9 == (QArrayData *)0x0) {
            qBadAlloc();
          }
          *(uint *)(*plVar1 + 8) = *(uint *)(*plVar1 + 8) | 0x80000000;
        }
        else {
          pQVar9 = QArrayData::allocate(0x20,8,(longlong)*(int *)(*plVar11 + 4),0);
          *plVar1 = (longlong)pQVar9;
          if (pQVar9 == (QArrayData *)0x0) {
            qBadAlloc();
          }
        }
        lVar5 = *plVar1;
        if ((*(uint *)(lVar5 + 8) & 0x7fffffff) != 0) {
          lVar6 = *plVar11;
          lVar7 = *(longlong *)(lVar6 + 0x10);
          iVar3 = *(int *)(lVar6 + 4);
          puVar8 = (undefined4 *)(*(longlong *)(lVar5 + 0x10) + lVar5);
          for (puVar10 = (undefined4 *)(lVar7 + lVar6);
              puVar10 != (undefined4 *)((longlong)iVar3 * 0x20 + lVar7 + lVar6);
              puVar10 = puVar10 + 8) {
            *puVar8 = *puVar10;
            QByteArray::QByteArray((QByteArray *)(puVar8 + 2),(QByteArray *)(puVar10 + 2));
            puVar8[4] = puVar10[4];
            QString::QString((QString *)(puVar8 + 6),(QString *)(puVar10 + 6));
            puVar8 = puVar8 + 8;
          }
          *(undefined4 *)(*plVar1 + 4) = *(undefined4 *)(*plVar11 + 4);
        }
      }
      else {
        if (*piVar4 != -1) {
          LOCK();
          *piVar4 = *piVar4 + 1;
          UNLOCK();
        }
        *plVar1 = *plVar11;
      }
      plVar11 = plVar12;
    } while (plVar12 != param_3);
  }
  return;
}


/* [VA: 0x14038a6f0 | MOBILeditForensic.exe.c:566147] */
QMapNodeBase *
FUN_14038a6f0(QMapDataBase *param_1,QString *param_2,QByteArray *param_3,QMapNodeBase *param_4,
             bool param_5)

{
  QMapNodeBase *pQVar1;
  
  pQVar1 = QMapDataBase::createNode(param_1,0x28,8,param_4,param_5);
  QString::QString((QString *)(pQVar1 + 0x18),param_2);
  QByteArray::QByteArray((QByteArray *)(pQVar1 + 0x20),param_3);
  return pQVar1;
}


/* [VA: 0x14038a760 | MOBILeditForensic.exe.c:566162] */
void FUN_14038a760(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014038a76b. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,0x20,8);
  return;
}


/* [VA: 0x14038a780 | MOBILeditForensic.exe.c:566173] */
void FUN_14038a780(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014038a78b. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,0x18,8);
  return;
}


/* [VA: 0x14038a7a0 | MOBILeditForensic.exe.c:566184] */
void FUN_14038a7a0(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014038a7ab. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,0x18,8);
  return;
}


/* [VA: 0x14038a7c0 | MOBILeditForensic.exe.c:566195] */
void FUN_14038a7c0(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014038a7c8. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,8,8);
  return;
}


/* [VA: 0x14038a7d0 | MOBILeditForensic.exe.c:566206] */
void FUN_14038a7d0(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014038a7d8. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,8,8);
  return;
}


/* [VA: 0x14038a7e0 | MOBILeditForensic.exe.c:566217] */
void FUN_14038a7e0(QMapDataBase *param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 != 0) {
    QString::~QString((QString *)(lVar1 + 0x18));
    QByteArray::~QByteArray((QByteArray *)(lVar1 + 0x20));
    if (*(longlong *)(lVar1 + 8) != 0) {
      FUN_14038a850(*(longlong *)(lVar1 + 8));
    }
    if (*(longlong *)(lVar1 + 0x10) != 0) {
      FUN_14038a850(*(longlong *)(lVar1 + 0x10));
    }
    QMapDataBase::freeTree(param_1,*(QMapNodeBase **)(param_1 + 0x10),8);
  }
                    // WARNING: Could not recover jumptable at 0x00014038a846. Too many branches
                    // WARNING: Treating indirect jump as call
  QMapDataBase::freeData(param_1);
  return;
}


/* [VA: 0x14038a850 | MOBILeditForensic.exe.c:566242] */
void FUN_14038a850(longlong param_1)

{
  do {
    QString::~QString((QString *)(param_1 + 0x18));
    QByteArray::~QByteArray((QByteArray *)(param_1 + 0x20));
    if (*(longlong *)(param_1 + 8) != 0) {
      FUN_14038a850(*(longlong *)(param_1 + 8));
    }
    param_1 = *(longlong *)(param_1 + 0x10);
  } while (param_1 != 0);
  return;
}


/* [VA: 0x14038a8a0 | MOBILeditForensic.exe.c:566258] */
void FUN_14038a8a0(undefined8 param_1,longlong param_2,longlong param_3)

{
  for (; param_2 != param_3; param_2 = param_2 + 0x20) {
    QString::~QString((QString *)(param_2 + 0x18));
    QByteArray::~QByteArray((QByteArray *)(param_2 + 8));
  }
  return;
}


/* [VA: 0x14038aa10 | MOBILeditForensic.exe.c:566270] */
void FUN_14038aa10(longlong *param_1)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (*(uint *)*param_1 < 2) {
    return;
  }
  uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
  if (uVar2 == 0) {
    pQVar1 = QArrayData::allocate(0x18,8,0,2);
    *param_1 = (longlong)pQVar1;
    return;
  }
  FUN_1401f0f50(param_1,uVar2,0);
  return;
}


/* [VA: 0x14038aa70 | MOBILeditForensic.exe.c:566291] */
void FUN_14038aa70(QListData *param_1,int param_2)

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
  FUN_14020b250(param_1,ppvVar5,(longlong)ppvVar4,ppvVar2);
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


/* [VA: 0x14038ab00 | MOBILeditForensic.exe.c:566323] */
longlong FUN_14038ab00(longlong *param_1)

{
  longlong lVar1;
  QArrayData *pQVar2;
  uint uVar3;
  
  if (1 < *(uint *)*param_1) {
    uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar3 == 0) {
      pQVar2 = QArrayData::allocate(0x18,8,0,2);
      *param_1 = (longlong)pQVar2;
    }
    else {
      FUN_140394950(param_1,uVar3,0);
    }
  }
  lVar1 = *param_1;
  return *(longlong *)(lVar1 + 0x10) + (longlong)*(int *)(lVar1 + 4) * 0x18 + lVar1;
}


/* [VA: 0x14038ab70 | MOBILeditForensic.exe.c:566346] */
longlong FUN_14038ab70(longlong *param_1,longlong param_2,longlong param_3)

{
  QIcon *pQVar1;
  int iVar2;
  longlong lVar3;
  longlong lVar4;
  QIcon *this;
  QIcon *pQVar5;
  longlong lVar6;
  QIcon *pQVar7;
  longlong lVar8;
  QIcon *pQVar9;
  
  lVar6 = (param_3 - param_2) / 6 + (param_3 - param_2 >> 0x3f);
  lVar6 = (lVar6 >> 2) - (lVar6 >> 0x3f);
  if (lVar6 != 0) {
    lVar3 = *param_1;
    lVar8 = (param_2 - *(longlong *)(lVar3 + 0x10)) - lVar3;
    lVar8 = lVar8 / 6 + (lVar8 >> 0x3f);
    lVar8 = (lVar8 >> 2) - (lVar8 >> 0x3f);
    if ((*(uint *)(lVar3 + 8) & 0x7fffffff) != 0) {
      FUN_14038aa10(param_1);
      lVar3 = *param_1;
      lVar4 = *(longlong *)(lVar3 + 0x10);
      pQVar7 = (QIcon *)(lVar4 + lVar8 * 0x18 + lVar3);
      iVar2 = *(int *)(lVar3 + 4);
      pQVar9 = pQVar7 + lVar6 * 0x18;
      while (pQVar5 = pQVar9, this = pQVar7,
            pQVar5 != (QIcon *)(lVar4 + (longlong)iVar2 * 0x18 + lVar3)) {
        pQVar1 = this + 0x10;
        if (*pQVar1 != (QIcon)0xff) {
          if (*pQVar1 == (QIcon)0x0) {
            QString::~QString((QString *)this);
          }
          else {
            QString::~QString((QString *)(this + 8));
            QIcon::~QIcon(this);
          }
        }
        pQVar7 = this + 0x18;
        pQVar9 = pQVar5 + 0x18;
        *pQVar1 = (QIcon)0xff;
        if (pQVar5[0x10] != (QIcon)0xff) {
          if (pQVar5[0x10] == (QIcon)0x0) {
            QString::QString((QString *)this,(QString *)pQVar5);
            *pQVar1 = (QIcon)0x0;
          }
          else {
            QIcon::QIcon(this,pQVar5);
            QString::QString((QString *)(this + 8),(QString *)(pQVar5 + 8));
            *pQVar1 = (QIcon)0x1;
          }
        }
      }
      lVar3 = *param_1;
      pQVar7 = (QIcon *)(*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 0x18 + lVar3)
      ;
      if (this < pQVar7) {
        FUN_1401ebf40(param_1,this,pQVar7);
      }
      *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) - (int)lVar6;
    }
    param_2 = *(longlong *)(*param_1 + 0x10) + lVar8 * 0x18 + *param_1;
  }
  return param_2;
}


/* [VA: 0x14038ad20 | MOBILeditForensic.exe.c:566416] */
void FUN_14038ad20(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  
  lVar2 = *(longlong *)(param_2 + 0x10);
  iVar1 = *(int *)(param_2 + 4);
  for (pQVar3 = param_2 + lVar2; pQVar3 != param_2 + (longlong)iVar1 * 0x20 + lVar2;
      pQVar3 = pQVar3 + 0x20) {
    QString::~QString((QString *)(pQVar3 + 0x18));
    QByteArray::~QByteArray((QByteArray *)(pQVar3 + 8));
  }
                    // WARNING: Could not recover jumptable at 0x00014038ad94. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,0x20,8);
  return;
}


/* [VA: 0x14038ada0 | MOBILeditForensic.exe.c:566438] */
void FUN_14038ada0(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  
  lVar2 = *(longlong *)(param_2 + 0x10);
  iVar1 = *(int *)(param_2 + 4);
  for (pQVar3 = param_2 + lVar2; pQVar3 != param_2 + lVar2 + (longlong)iVar1 * 0x18;
      pQVar3 = pQVar3 + 0x18) {
    QString::~QString((QString *)(pQVar3 + 8));
  }
                    // WARNING: Could not recover jumptable at 0x00014038ae03. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,0x18,8);
  return;
}


/* [VA: 0x14038ae10 | MOBILeditForensic.exe.c:566459] */
void FUN_14038ae10(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  
  lVar2 = *(longlong *)(param_2 + 0x10);
  iVar1 = *(int *)(param_2 + 4);
  for (pQVar3 = param_2 + lVar2; pQVar3 != param_2 + lVar2 + (longlong)iVar1 * 0x18;
      pQVar3 = pQVar3 + 0x18) {
    QJsonObject::~QJsonObject((QJsonObject *)(pQVar3 + 8));
  }
                    // WARNING: Could not recover jumptable at 0x00014038ae73. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,0x18,8);
  return;
}


/* [VA: 0x14038ae80 | MOBILeditForensic.exe.c:566480] */
void FUN_14038ae80(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  int *piVar4;
  QArrayData *pQVar5;
  QArrayData *pQVar6;
  
  lVar3 = *(longlong *)(param_2 + 0x10);
  iVar2 = *(int *)(param_2 + 4);
  pQVar6 = param_2 + lVar3;
joined_r0x00014038aea8:
  pQVar5 = pQVar6;
  if (pQVar5 == param_2 + lVar3 + (longlong)iVar2 * 8) {
                    // WARNING: Could not recover jumptable at 0x00014038aefa. Too many branches
                    // WARNING: Treating indirect jump as call
    QArrayData::deallocate(param_2,8,8);
    return;
  }
  pQVar6 = pQVar5 + 8;
  piVar4 = *(int **)pQVar5;
  if (*piVar4 != 0) goto code_r0x00014038aec0;
  goto LAB_14038aed3;
code_r0x00014038aec0:
  if (*piVar4 != -1) {
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 == 1) {
LAB_14038aed3:
      FUN_14038ad20(pQVar5,*(QArrayData **)pQVar5);
    }
  }
  goto joined_r0x00014038aea8;
}


/* [VA: 0x14038af10 | MOBILeditForensic.exe.c:566521] */
void FUN_14038af10(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  longlong lVar2;
  QByteArray *this;
  
  lVar2 = *(longlong *)(param_2 + 0x10);
  iVar1 = *(int *)(param_2 + 4);
  for (this = (QByteArray *)(param_2 + lVar2);
      this != (QByteArray *)(param_2 + lVar2 + (longlong)iVar1 * 8); this = this + 8) {
    QByteArray::~QByteArray(this);
  }
                    // WARNING: Could not recover jumptable at 0x00014038af6c. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,8,8);
  return;
}


/* [VA: 0x14038af80 | MOBILeditForensic.exe.c:566542] */
QListData * FUN_14038af80(longlong param_1,QListData *param_2,int param_3,undefined8 param_4)

{
  undefined2 uVar1;
  int iVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined2 *puVar5;
  QString *pQVar6;
  QTextStream *this;
  char *pcVar7;
  undefined8 ****ppppuVar8;
  undefined8 *local_res8;
  QListData *local_res10;
  undefined8 *local_88;
  undefined8 local_80;
  QChar local_78 [4];
  undefined4 local_74;
  QTypedArrayData<> *local_70;
  QString local_68 [8];
  QString local_60 [8];
  QString local_58 [8];
  undefined8 ***local_50 [3];
  ulonglong local_38;
  
  *(code **)param_2 = shared_null_exref;
  local_74 = 1;
  local_res10 = param_2;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x32c);
    QTextStream::operator<<((QTextStream *)*puVar4,"Database has to be opened to get criteria");
    if (local_res8 == (undefined8 *)0x0) {
      return param_2;
    }
    (**(code **)*local_res8)(local_res8,1);
    return param_2;
  }
  local_70 = QString::fromAscii_helper
                       ("SELECT DISTINCT criteria FROM unlockings WHERE unlockingMethod=\'%1\' %2",
                        0x46);
  puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar1 = *puVar5;
  pQVar6 = FUN_140394fa0(local_58,param_3);
  pQVar6 = (QString *)QString::arg((QString *)&local_70,local_60,pQVar6,0,uVar1);
  puVar5 = (undefined2 *)QChar::QChar(local_78,0x20);
  pQVar6 = (QString *)QString::arg(pQVar6,local_68,param_4,0,*puVar5);
  QString::toStdString(pQVar6);
  QString::~QString(local_68);
  QString::~QString(local_60);
  QString::~QString(local_58);
  QString::~QString((QString *)&local_70);
  ppppuVar8 = local_50;
  if (0xf < local_38) {
    ppppuVar8 = (undefined8 ****)local_50[0];
  }
  iVar2 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),ppppuVar8,0xffffffff,&local_80,0);
  if (iVar2 == 0) {
    iVar2 = sqlite3_step(local_80);
    while (iVar2 == 100) {
      iVar2 = sqlite3_column_text(local_80,0);
      QString::fromUtf8((char *)&local_88,iVar2);
      if (*(int *)((longlong)local_88 + 4) != 0) {
        FUN_14010cec0(param_2,(QString *)&local_88);
      }
      QString::~QString((QString *)&local_88);
      iVar2 = sqlite3_step(local_80);
    }
    sqlite3_finalize(local_80);
    if (local_38 < 0x10) {
      return param_2;
    }
    if (local_38 + 1 < 0x1000) goto LAB_14038b197;
    lVar3 = (longlong)local_50[0] - (longlong)local_50[0][-1];
    local_50[0] = (undefined8 ***)local_50[0][-1];
  }
  else {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_88,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x333);
    this = QTextStream::operator<<((QTextStream *)*puVar4,"Cannot prepare statement for criteria: ")
    ;
    pcVar7 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar7);
    if (local_88 != (undefined8 *)0x0) {
      (**(code **)*local_88)(local_88,1);
    }
    if (local_38 < 0x10) {
      return param_2;
    }
    if (local_38 + 1 < 0x1000) goto LAB_14038b197;
    lVar3 = (longlong)local_50[0] - (longlong)local_50[0][-1];
    local_50[0] = (undefined8 ***)local_50[0][-1];
  }
  if (0x1f < lVar3 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14038b197:
  thunk_FUN_140e3676c(local_50[0]);
  return param_2;
}


/* [VA: 0x14038b270 | MOBILeditForensic.exe.c:566650] */
undefined8 *
FUN_14038b270(longlong param_1,undefined8 *param_2,QString *param_3,undefined4 param_4,short param_5
             ,short param_6,undefined4 param_7,longlong *param_8)

{
  int *piVar1;
  longlong *plVar2;
  undefined2 uVar3;
  longlong *plVar4;
  void *pvVar5;
  int iVar6;
  longlong lVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  undefined2 *puVar10;
  QString *pQVar11;
  QTypedArrayData<> **ppQVar12;
  QArrayData *pQVar13;
  undefined8 uVar14;
  QByteArray *pQVar15;
  QArrayData *pQVar16;
  void *pvVar17;
  uint uVar18;
  uint uVar19;
  char *pcVar20;
  undefined1 *puVar21;
  uint uVar22;
  undefined8 *local_res8;
  undefined8 in_stack_fffffffffffffef8;
  undefined4 uVar23;
  undefined2 uVar24;
  undefined4 uVar25;
  QString local_f0 [8];
  undefined8 local_e8;
  QTypedArrayData<> *local_e0;
  QChar local_d8 [2];
  QChar local_d6 [2];
  QChar local_d4 [2];
  QChar local_d2 [2];
  QChar local_d0 [2];
  QChar local_ce [2];
  QChar local_cc [4];
  longlong local_c8;
  longlong lStack_c0;
  QString local_b8 [8];
  QTypedArrayData<> *local_b0;
  QTypedArrayData<> *local_a8;
  QTypedArrayData<> *local_a0;
  QTypedArrayData<> *local_98;
  undefined1 local_90;
  undefined7 uStack_8f;
  undefined8 local_80;
  ulonglong uStack_78;
  QString local_70 [8];
  QString local_68 [8];
  QString local_60 [8];
  QString local_58 [8];
  QString local_50 [8];
  QString local_48 [16];
  
  QString::QString(local_f0);
  uVar23 = (undefined4)((ulonglong)in_stack_fffffffffffffef8 >> 0x20);
  iVar6 = *(int *)(*(longlong *)param_3 + 4);
  if (iVar6 == 0x28) {
    pcVar20 = "Sha1";
  }
  else {
    if (iVar6 != 0x40) {
      if (iVar6 == 0x60) {
        pcVar20 = "Sha384";
        goto LAB_14038b337;
      }
      lVar7 = FUN_1400e1f80();
      in_stack_fffffffffffffef8 = CONCAT44(uVar23,0x3ca);
      puVar8 = FUN_140565240(lVar7,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                             ,0x3ca);
      pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Unknown type of root hash: ");
      QTextStream::operator<<(pQVar9,param_3);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    pcVar20 = "Sha256";
  }
LAB_14038b337:
  QString::operator=(local_f0,pcVar20);
  local_e0 = QString::fromAscii_helper
                       ("SELECT DISTINCT path FROM edl WHERE edl.root%1=\'%2\' AND (edl.hwIdMsm=%3 OR edl.hwIdMsm=0)%4%5 AND edl.swIdVersion>=%6 ORDER BY edl.hwIdMsm DESC, edl.hwIdOem DESC, edl.hwIdModel DESC"
                        ,0xb5);
  puVar10 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar14 = CONCAT62((int6)((ulonglong)in_stack_fffffffffffffef8 >> 0x10),*puVar10);
  pQVar11 = (QString *)QString::arg((QString *)&local_e0,local_b8,local_f0,0,uVar14);
  puVar10 = (undefined2 *)QChar::QChar(local_d8,0x20);
  uVar14 = CONCAT62((int6)((ulonglong)uVar14 >> 0x10),*puVar10);
  pQVar11 = (QString *)QString::arg(pQVar11,&local_c8,param_3,0,uVar14);
  uVar23 = (undefined4)((ulonglong)uVar14 >> 0x20);
  puVar10 = (undefined2 *)QChar::QChar(local_d6,0x20);
  uVar24 = *puVar10;
  uVar14 = CONCAT44(uVar23,10);
  pQVar11 = (QString *)QString::arg(pQVar11,local_48,param_4,0,uVar14,uVar24);
  puVar10 = (undefined2 *)QChar::QChar(local_d4);
  uVar23 = (undefined4)((ulonglong)uVar14 >> 0x20);
  uVar3 = *puVar10;
  if (param_5 == 0) {
    local_98 = QString::fromAscii_helper((char *)&PTR_143021428,0);
    ppQVar12 = &local_98;
    uVar22 = 1;
  }
  else {
    local_a0 = QString::fromAscii_helper(" AND (edl.hwIdOem=%1 OR edl.hwIdOem=0)",0x26);
    uVar25 = 2;
    puVar10 = (undefined2 *)QChar::QChar(local_d2,0x20);
    uVar24 = *puVar10;
    uVar14 = CONCAT44(uVar23,10);
    ppQVar12 = (QTypedArrayData<> **)
               QString::arg((QString *)&local_a0,local_50,param_5,0,uVar14,uVar24,uVar25);
    uVar22 = 6;
  }
  uVar14 = CONCAT62((int6)((ulonglong)uVar14 >> 0x10),uVar3);
  pQVar11 = (QString *)QString::arg(pQVar11,local_58,ppQVar12,0,uVar14,uVar24,uVar22);
  puVar10 = (undefined2 *)QChar::QChar(local_d0);
  uVar23 = (undefined4)((ulonglong)uVar14 >> 0x20);
  uVar3 = *puVar10;
  if (param_6 == 0) {
    local_a8 = QString::fromAscii_helper((char *)&PTR_143021428,0);
    ppQVar12 = &local_a8;
    uVar22 = uVar22 | 8;
  }
  else {
    local_b0 = QString::fromAscii_helper(" AND (edl.hwIdModel=%1 OR edl.hwIdModel=0)",0x2a);
    uVar18 = uVar22 | 0x10;
    puVar10 = (undefined2 *)QChar::QChar(local_ce,0x20);
    uVar24 = *puVar10;
    uVar14 = CONCAT44(uVar23,10);
    ppQVar12 = (QTypedArrayData<> **)
               QString::arg((QString *)&local_b0,local_60,param_6,0,uVar14,uVar24,uVar18);
    uVar22 = uVar22 | 0x30;
  }
  uVar14 = CONCAT62((int6)((ulonglong)uVar14 >> 0x10),uVar3);
  pQVar11 = (QString *)QString::arg(pQVar11,local_68,ppQVar12,0,uVar14,uVar24,uVar22);
  uVar23 = (undefined4)((ulonglong)uVar14 >> 0x20);
  puVar10 = (undefined2 *)QChar::QChar(local_cc,0x20);
  pQVar11 = (QString *)QString::arg(pQVar11,local_70,param_7,0,CONCAT44(uVar23,10),*puVar10);
  QString::toStdString(pQVar11);
  QString::~QString(local_70);
  QString::~QString(local_68);
  if ((uVar22 & 0x20) != 0) {
    uVar22 = uVar22 & 0xffffffdf;
    QString::~QString(local_60);
  }
  if ((uVar22 & 0x10) != 0) {
    uVar22 = uVar22 & 0xffffffef;
    QString::~QString((QString *)&local_b0);
  }
  if ((uVar22 & 8) != 0) {
    uVar22 = uVar22 & 0xfffffff7;
    QString::~QString((QString *)&local_a8);
  }
  QString::~QString(local_58);
  if ((uVar22 & 4) != 0) {
    uVar22 = uVar22 & 0xfffffffb;
    QString::~QString(local_50);
  }
  if ((uVar22 & 2) != 0) {
    uVar22 = uVar22 & 0xfffffffd;
    QString::~QString((QString *)&local_a0);
  }
  if ((uVar22 & 1) != 0) {
    QString::~QString((QString *)&local_98);
  }
  QString::~QString(local_48);
  QString::~QString((QString *)&local_c8);
  QString::~QString(local_b8);
  QString::~QString((QString *)&local_e0);
  pQVar13 = QArrayData::sharedNull();
  local_e8 = 0;
  puVar21 = &local_90;
  if (0xf < uStack_78) {
    puVar21 = (undefined1 *)CONCAT71(uStack_8f,local_90);
  }
  local_e0 = (QTypedArrayData<> *)pQVar13;
  iVar6 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),puVar21,0xffffffff,&local_e8,0);
  if (iVar6 == 0) {
    iVar6 = sqlite3_step(local_e8);
    while (iVar6 == 100) {
      iVar6 = sqlite3_column_text(local_e8,0);
      QString::fromUtf8((char *)&local_res8,iVar6);
      if (param_8[1] != 0) {
        LOCK();
        piVar1 = (int *)(param_8[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_c8 = *param_8;
      lStack_c0 = param_8[1];
      uVar14 = FUN_140389670(param_1,(QString *)&local_res8,&local_c8);
      if ((char)uVar14 == '\0') {
        sqlite3_finalize(local_e8);
        pQVar16 = QArrayData::sharedNull();
        *param_2 = pQVar16;
        QString::~QString((QString *)&local_res8);
        if (*(int *)pQVar13 != 0) {
          if (*(int *)pQVar13 == -1) goto LAB_14038b814;
          LOCK();
          iVar6 = *(int *)pQVar13;
          *(int *)pQVar13 = *(int *)pQVar13 + -1;
          UNLOCK();
          if (iVar6 != 1) goto LAB_14038b814;
        }
        lVar7 = *(longlong *)(pQVar13 + 0x10);
        iVar6 = *(int *)(pQVar13 + 4);
        for (pQVar16 = pQVar13 + lVar7; pQVar16 != pQVar13 + lVar7 + (longlong)iVar6 * 8;
            pQVar16 = pQVar16 + 8) {
          QByteArray::~QByteArray((QByteArray *)pQVar16);
        }
        QArrayData::deallocate(pQVar13,8,8);
LAB_14038b814:
        if (0xf < uStack_78) {
          pvVar5 = (void *)CONCAT71(uStack_8f,local_90);
          pvVar17 = pvVar5;
          if ((0xfff < uStack_78 + 1) &&
             (pvVar17 = *(void **)((longlong)pvVar5 + -8),
             0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar17)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar17);
        }
        local_80 = 0;
        uStack_78 = 0xf;
        local_90 = 0;
        QString::~QString(local_f0);
        QString::~QString(param_3);
        FUN_140103bf0((longlong)param_8);
        return param_2;
      }
      pQVar15 = FUN_14038faa0(param_1,(QByteArray *)local_b8,(QString *)&local_res8);
      uVar18 = *(uint *)(pQVar13 + 8) & 0x7fffffff;
      uVar22 = *(int *)(pQVar13 + 4) + 1;
      if ((1 < *(uint *)pQVar13) || (uVar18 < uVar22)) {
        if (uVar18 < uVar22) {
          uVar19 = *(int *)(pQVar13 + 4) + 1;
        }
        else {
          uVar19 = *(uint *)(pQVar13 + 8) & 0x7fffffff;
        }
        FUN_140394e60((longlong *)&local_e0,uVar19,-(uint)(uVar18 < uVar22) & 8);
        pQVar13 = (QArrayData *)local_e0;
      }
      QByteArray::QByteArray
                ((QByteArray *)
                 (pQVar13 + *(longlong *)(pQVar13 + 0x10) + (longlong)*(int *)(pQVar13 + 4) * 8),
                 pQVar15);
      *(int *)(pQVar13 + 4) = *(int *)(pQVar13 + 4) + 1;
      QByteArray::~QByteArray((QByteArray *)local_b8);
      QString::~QString((QString *)&local_res8);
      iVar6 = sqlite3_step(local_e8);
    }
    sqlite3_finalize(local_e8);
  }
  else {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x3e4);
    pQVar9 = QTextStream::operator<<
                       ((QTextStream *)*puVar8,"Cannot prepare statement to select programmer: ");
    pcVar20 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(pQVar9,pcVar20);
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
  }
  *param_2 = pQVar13;
  pQVar13 = QArrayData::sharedNull();
  if (*(int *)pQVar13 != 0) {
    if (*(int *)pQVar13 == -1) goto LAB_14038b954;
    LOCK();
    iVar6 = *(int *)pQVar13;
    *(int *)pQVar13 = *(int *)pQVar13 + -1;
    UNLOCK();
    if (iVar6 != 1) goto LAB_14038b954;
  }
  lVar7 = *(longlong *)(pQVar13 + 0x10);
  iVar6 = *(int *)(pQVar13 + 4);
  for (pQVar15 = (QByteArray *)(pQVar13 + lVar7);
      pQVar15 != (QByteArray *)(pQVar13 + lVar7 + (longlong)iVar6 * 8); pQVar15 = pQVar15 + 8) {
    QByteArray::~QByteArray(pQVar15);
  }
  QArrayData::deallocate(pQVar13,8,8);
LAB_14038b954:
  if (0xf < uStack_78) {
    pvVar5 = (void *)CONCAT71(uStack_8f,local_90);
    pvVar17 = pvVar5;
    if ((0xfff < uStack_78 + 1) &&
       (pvVar17 = *(void **)((longlong)pvVar5 + -8),
       0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar17)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar17);
  }
  local_80 = 0;
  uStack_78 = 0xf;
  local_90 = 0;
  QString::~QString(local_f0);
  QString::~QString(param_3);
  plVar4 = (longlong *)param_8[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar7 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar6 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return param_2;
}


/* [VA: 0x14038ba10 | MOBILeditForensic.exe.c:566982] */
longlong FUN_14038ba10(void)

{
  int iVar1;
  void **ppvVar2;
  void **ppvVar3;
  longlong lVar4;
  Data *local_res10;
  
  QApplication::topLevelWidgets();
  lVar4 = 0;
  if (1 < *(uint *)local_res10) {
    FUN_14038aa70((QListData *)&local_res10,*(uint *)(local_res10 + 4));
  }
  ppvVar2 = QListData::begin((QListData *)&local_res10);
  if (1 < *(uint *)local_res10) {
    FUN_14038aa70((QListData *)&local_res10,*(uint *)(local_res10 + 4));
  }
  ppvVar3 = QListData::end((QListData *)&local_res10);
  while ((ppvVar2 != ppvVar3 &&
         (lVar4 = __RTDynamicCast(*ppvVar2,0,&QWidget::RTTI_Type_Descriptor,
                                  &QMainWindow::RTTI_Type_Descriptor,0), lVar4 == 0))) {
    ppvVar2 = ppvVar2 + 1;
  }
  if (*(int *)local_res10 != 0) {
    if (*(int *)local_res10 == -1) {
      return lVar4;
    }
    LOCK();
    iVar1 = *(int *)local_res10;
    *(int *)local_res10 = *(int *)local_res10 + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return lVar4;
    }
  }
  QListData::dispose(local_res10);
  return lVar4;
}


/* [VA: 0x14038bb00 | MOBILeditForensic.exe.c:567024] */
QString * FUN_14038bb00(longlong param_1,QString *param_2,undefined8 param_3)

{
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined2 *puVar4;
  QString *pQVar5;
  QTextStream *this;
  char *pcVar6;
  QString *pQVar7;
  QString *pQVar8;
  undefined8 ****ppppuVar9;
  undefined8 *local_res8;
  QString *local_res10;
  undefined8 in_stack_ffffffffffffff58;
  undefined4 uVar10;
  undefined8 local_98;
  undefined8 *local_90;
  QTypedArrayData<> *local_88;
  QString local_80 [8];
  QString local_78 [8];
  QString local_70 [8];
  QString local_68 [8];
  QString local_60 [8];
  QString local_58 [8];
  undefined8 ***local_50 [3];
  ulonglong local_38;
  
  uVar10 = (undefined4)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
  local_res10 = param_2;
  QString::QString(param_2);
  QString::QString(param_2 + 8);
  QString::QString(param_2 + 0x10);
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x41f);
    QTextStream::operator<<
              ((QTextStream *)*puVar3,"Database has to be opened to get manufacturer and model");
    if (local_res8 == (undefined8 *)0x0) {
      return param_2;
    }
    (**(code **)*local_res8)(local_res8,1);
    return param_2;
  }
  local_88 = QString::fromAscii_helper
                       ("SELECT manufacturer, model, modelVariant FROM phones WHERE phoneId=%1",0x45
                       );
  puVar4 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  pQVar5 = (QString *)
           QString::arg((QString *)&local_88,local_68,param_3,0,CONCAT44(uVar10,10),*puVar4);
  QString::toStdString(pQVar5);
  QString::~QString(local_68);
  QString::~QString((QString *)&local_88);
  ppppuVar9 = local_50;
  if (0xf < local_38) {
    ppppuVar9 = (undefined8 ****)local_50[0];
  }
  iVar1 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),ppppuVar9,0xffffffff,&local_98,0);
  if (iVar1 == 0) {
    iVar1 = sqlite3_step(local_98);
    if (iVar1 == 100) {
      iVar1 = sqlite3_column_text(local_98,0);
      pQVar5 = (QString *)QString::fromUtf8((char *)local_58,iVar1);
      iVar1 = sqlite3_column_text(local_98,1);
      pQVar7 = (QString *)QString::fromUtf8((char *)local_60,iVar1);
      iVar1 = sqlite3_column_text(local_98,2);
      pQVar8 = (QString *)QString::fromUtf8((char *)&local_90,iVar1);
      QString::QString(local_80,pQVar8);
      QString::QString(local_78,pQVar7);
      QString::QString(local_70,pQVar5);
      QString::operator=(param_2 + 0x10,local_70);
      QString::operator=(param_2 + 8,local_78);
      QString::operator=(param_2,local_80);
      QString::~QString(local_70);
      QString::~QString(local_78);
      QString::~QString(local_80);
      QString::~QString((QString *)&local_90);
      QString::~QString(local_60);
      QString::~QString(local_58);
    }
    sqlite3_finalize(local_98);
    if (local_38 < 0x10) {
      return param_2;
    }
    if (local_38 + 1 < 0x1000) goto LAB_14038bce3;
    lVar2 = (longlong)local_50[0] - (longlong)local_50[0][-1];
    local_50[0] = (undefined8 ***)local_50[0][-1];
  }
  else {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_90,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x426);
    this = QTextStream::operator<<
                     ((QTextStream *)*puVar3,
                      "Cannot prepare statement to get manufacturer and model: ");
    pcVar6 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar6);
    if (local_90 != (undefined8 *)0x0) {
      (**(code **)*local_90)(local_90,1);
    }
    if (local_38 < 0x10) {
      return param_2;
    }
    if (local_38 + 1 < 0x1000) goto LAB_14038bce3;
    lVar2 = (longlong)local_50[0] - (longlong)local_50[0][-1];
    local_50[0] = (undefined8 ***)local_50[0][-1];
  }
  if (0x1f < lVar2 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14038bce3:
  thunk_FUN_140e3676c(local_50[0]);
  return param_2;
}


/* [VA: 0x14038be60 | MOBILeditForensic.exe.c:567146] */
QString * FUN_14038be60(QString *param_1,undefined8 param_2)

{
  longlong lVar1;
  
  lVar1 = FUN_14038db40();
  FUN_14038bb00(lVar1,param_1,param_2);
  return param_1;
}


/* [VA: 0x14038bea0 | MOBILeditForensic.exe.c:567158] */
undefined8 FUN_14038bea0(longlong param_1,undefined8 param_2)

{
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined2 *puVar4;
  QString *this;
  QTextStream *this_00;
  char *pcVar5;
  undefined8 ****ppppuVar6;
  undefined8 uVar7;
  undefined8 *local_res8 [2];
  undefined8 local_res18;
  QTypedArrayData<> *local_res20;
  QString local_48 [8];
  undefined8 *local_40;
  undefined8 ***local_38 [3];
  ulonglong local_20;
  
  uVar7 = 0xffffffffffffffff;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x409);
    QTextStream::operator<<
              ((QTextStream *)*puVar3,"Database has to be opened to get model from code name");
    if (local_res8[0] != (undefined8 *)0x0) {
      (**(code **)*local_res8[0])(local_res8[0],1);
      return 0xffffffffffffffff;
    }
  }
  else {
    local_res20 = QString::fromAscii_helper
                            ("SELECT phoneId FROM phones WHERE modelVariant=\'%1\'",0x32);
    puVar4 = (undefined2 *)QChar::QChar((QChar *)local_res8,0x20);
    this = (QString *)QString::arg((QString *)&local_res20,local_48,param_2,0,*puVar4);
    QString::toStdString(this);
    QString::~QString(local_48);
    QString::~QString((QString *)&local_res20);
    ppppuVar6 = local_38;
    if (0xf < local_20) {
      ppppuVar6 = (undefined8 ****)local_38[0];
    }
    iVar1 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),ppppuVar6,0xffffffff,&local_res18,0);
    if (iVar1 == 0) {
      iVar1 = sqlite3_step(local_res18);
      if (iVar1 == 100) {
        uVar7 = sqlite3_column_int64(local_res18,0);
      }
      sqlite3_finalize(local_res18);
    }
    else {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_40,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                             ,0x410);
      this_00 = QTextStream::operator<<
                          ((QTextStream *)*puVar3,
                           "Cannot prepare statement to get model from code name: ");
      pcVar5 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
      QTextStream::operator<<(this_00,pcVar5);
      if (local_40 != (undefined8 *)0x0) {
        (**(code **)*local_40)(local_40,1);
      }
    }
    if (0xf < local_20) {
      ppppuVar6 = (undefined8 ****)local_38[0];
      if ((0xfff < local_20 + 1) &&
         (ppppuVar6 = (undefined8 ****)local_38[0][-1],
         0x1f < (ulonglong)((longlong)local_38[0] + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar6);
    }
  }
  return uVar7;
}


/* [VA: 0x14038c0b0 | MOBILeditForensic.exe.c:567241] */
void FUN_14038c0b0(undefined8 param_1)

{
  longlong lVar1;
  
  lVar1 = FUN_14038db40();
  FUN_14038bea0(lVar1,param_1);
  return;
}


/* [VA: 0x14038c0d0 | MOBILeditForensic.exe.c:567253] */
undefined8 FUN_14038c0d0(longlong param_1,undefined8 param_2,char param_3)

{
  void *pvVar1;
  int iVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined2 *puVar5;
  QString *pQVar6;
  undefined8 ****ppppuVar7;
  QTextStream *this;
  char *pcVar8;
  undefined8 ****ppppuVar9;
  void *pvVar10;
  undefined8 uVar11;
  undefined8 *local_res8;
  undefined8 local_res20;
  QTypedArrayData<> *local_68;
  QString local_60 [8];
  undefined8 ***local_58;
  undefined8 **ppuStack_50;
  undefined8 **local_48;
  undefined8 **ppuStack_40;
  undefined1 local_38;
  undefined7 uStack_37;
  undefined8 local_28;
  ulonglong uStack_20;
  
  uVar11 = 0xffffffffffffffff;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x3ee);
    QTextStream::operator<<
              ((QTextStream *)*puVar4,"Database has to be opened to get model from variant");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
  }
  else {
    ppuStack_50 = (undefined8 ***)0x0;
    local_48 = (undefined8 ***)0x0;
    ppuStack_40 = (undefined8 ***)0xf;
    local_58 = (undefined8 ****)0x0;
    if (param_3 == '\0') {
      local_68 = QString::fromAscii_helper
                           ("SELECT phoneId FROM phones WHERE modelVariant LIKE \'%%1%\'",0x39);
      puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
      pQVar6 = (QString *)QString::arg((QString *)&local_68,local_60,param_2,0,*puVar5);
      ppppuVar7 = (undefined8 ****)QString::toStdString(pQVar6);
      if (&local_58 != ppppuVar7) {
        if ((undefined8 ***)0xf < ppuStack_40) {
          ppppuVar9 = (undefined8 ****)local_58;
          if ((0xfff < (longlong)ppuStack_40 + 1U) &&
             (ppppuVar9 = (undefined8 ****)local_58[-1],
             0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)ppppuVar9))))
          goto LAB_14038c395;
          thunk_FUN_140e3676c(ppppuVar9);
        }
        local_58 = *ppppuVar7;
        ppuStack_50 = ppppuVar7[1];
        local_48 = ppppuVar7[2];
        ppuStack_40 = ppppuVar7[3];
        ppppuVar7[2] = (undefined8 ***)0x0;
        ppppuVar7[3] = (undefined8 ***)0xf;
        *(undefined1 *)ppppuVar7 = 0;
      }
      if (0xf < uStack_20) {
        pvVar1 = (void *)CONCAT71(uStack_37,local_38);
        pvVar10 = pvVar1;
        if ((0xfff < uStack_20 + 1) &&
           (pvVar10 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar10)))) {
LAB_14038c395:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      local_28 = 0;
      uStack_20 = 0xf;
      local_38 = 0;
      QString::~QString(local_60);
    }
    else {
      local_68 = QString::fromAscii_helper
                           ("SELECT phoneId FROM phones WHERE modelVariant = \'%1\'",0x34);
      puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
      pQVar6 = (QString *)QString::arg((QString *)&local_68,local_60,param_2,0,*puVar5);
      ppppuVar7 = (undefined8 ****)QString::toStdString(pQVar6);
      if (&local_58 != ppppuVar7) {
        if ((undefined8 ***)0xf < ppuStack_40) {
          ppppuVar9 = (undefined8 ****)local_58;
          if ((0xfff < (longlong)ppuStack_40 + 1U) &&
             (ppppuVar9 = (undefined8 ****)local_58[-1],
             0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)ppppuVar9))))
          goto LAB_14038c26a;
          thunk_FUN_140e3676c(ppppuVar9);
        }
        local_58 = *ppppuVar7;
        ppuStack_50 = ppppuVar7[1];
        local_48 = ppppuVar7[2];
        ppuStack_40 = ppppuVar7[3];
        ppppuVar7[2] = (undefined8 ***)0x0;
        ppppuVar7[3] = (undefined8 ***)0xf;
        *(undefined1 *)ppppuVar7 = 0;
      }
      if (0xf < uStack_20) {
        pvVar1 = (void *)CONCAT71(uStack_37,local_38);
        pvVar10 = pvVar1;
        if ((0xfff < uStack_20 + 1) &&
           (pvVar10 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar10)))) {
LAB_14038c26a:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar10);
      }
      local_28 = 0;
      uStack_20 = 0xf;
      local_38 = 0;
      QString::~QString(local_60);
    }
    QString::~QString((QString *)&local_68);
    ppppuVar7 = &local_58;
    if ((undefined8 ***)0xf < ppuStack_40) {
      ppppuVar7 = (undefined8 ****)local_58;
    }
    iVar2 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),ppppuVar7,0xffffffff,&local_res20,0);
    if (iVar2 == 0) {
      iVar2 = sqlite3_step(local_res20);
      if (iVar2 == 100) {
        uVar11 = sqlite3_column_int64(local_res20,0);
      }
      sqlite3_finalize(local_res20);
    }
    else {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                             ,0x3fa);
      this = QTextStream::operator<<
                       ((QTextStream *)*puVar4,
                        "Cannot prepare statement to get model from variant: ");
      pcVar8 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
      QTextStream::operator<<(this,pcVar8);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    if ((undefined8 ***)0xf < ppuStack_40) {
      ppppuVar7 = (undefined8 ****)local_58;
      if ((0xfff < (longlong)ppuStack_40 + 1U) &&
         (ppppuVar7 = (undefined8 ****)local_58[-1],
         0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppuVar7);
    }
  }
  return uVar11;
}


/* [VA: 0x14038c4e0 | MOBILeditForensic.exe.c:567421] */
void FUN_14038c4e0(undefined8 param_1,char param_2)

{
  longlong lVar1;
  
  lVar1 = FUN_14038db40();
  FUN_14038c0d0(lVar1,param_1,param_2);
  return;
}


/* [VA: 0x14038c510 | MOBILeditForensic.exe.c:567433] */
QByteArray * FUN_14038c510(longlong param_1,QByteArray *param_2,undefined2 param_3)

{
  undefined2 *puVar1;
  QString *pQVar2;
  QByteArray *local_res10;
  QTypedArrayData<> *local_res20;
  QString local_10 [8];
  
  local_res10 = param_2;
  local_res20 = QString::fromAscii_helper("SELECT data FROM mtkChipConfig WHERE hwCode=%1",0x2e);
  puVar1 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  pQVar2 = (QString *)QString::arg((QString *)&local_res20,local_10,param_3,0,10,*puVar1);
  FUN_14038c5c0(param_1,param_2,pQVar2);
  QString::~QString(local_10);
  QString::~QString((QString *)&local_res20);
  return param_2;
}


/* [VA: 0x14038c5c0 | MOBILeditForensic.exe.c:567454] */
QByteArray * FUN_14038c5c0(longlong param_1,QByteArray *param_2,QString *param_3)

{
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *this;
  char *pcVar4;
  undefined8 ****ppppuVar5;
  undefined8 local_res20;
  undefined8 *local_48;
  undefined8 ***local_40 [3];
  ulonglong local_28;
  
  QByteArray::QByteArray(param_2);
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_48,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x45f);
    QTextStream::operator<<((QTextStream *)*puVar3,"Database has to be opened to get MTK data");
    if (local_48 == (undefined8 *)0x0) {
      return param_2;
    }
    (**(code **)*local_48)(local_48,1);
    return param_2;
  }
  QString::toStdString(param_3);
  ppppuVar5 = local_40;
  if (0xf < local_28) {
    ppppuVar5 = (undefined8 ****)local_40[0];
  }
  iVar1 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),ppppuVar5,0xffffffff,&local_res20,0);
  if (iVar1 == 0) {
    iVar1 = sqlite3_step(local_res20);
    if (iVar1 == 100) {
      pcVar4 = (char *)sqlite3_column_text(local_res20,0);
      QByteArray::operator=(param_2,pcVar4);
    }
    sqlite3_finalize(local_res20);
    if (local_28 < 0x10) {
      return param_2;
    }
    if (local_28 + 1 < 0x1000) goto LAB_14038c738;
    lVar2 = (longlong)local_40[0] - (longlong)local_40[0][-1];
    local_40[0] = (undefined8 ***)local_40[0][-1];
  }
  else {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_48,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x466);
    this = QTextStream::operator<<
                     ((QTextStream *)*puVar3,"Cannot prepare statement to get MTK data: ");
    pcVar4 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar4);
    if (local_48 != (undefined8 *)0x0) {
      (**(code **)*local_48)(local_48,1);
    }
    if (local_28 < 0x10) {
      return param_2;
    }
    if (local_28 + 1 < 0x1000) goto LAB_14038c738;
    lVar2 = (longlong)local_40[0] - (longlong)local_40[0][-1];
    local_40[0] = (undefined8 ***)local_40[0][-1];
  }
  if (0x1f < lVar2 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14038c738:
  thunk_FUN_140e3676c(local_40[0]);
  return param_2;
}


/* [VA: 0x14038c7c0 | MOBILeditForensic.exe.c:567531] */
QByteArray *
FUN_14038c7c0(longlong param_1,QByteArray *param_2,undefined2 param_3,undefined2 param_4,
             undefined2 param_5,undefined2 param_6)

{
  undefined2 *puVar1;
  QString *pQVar2;
  QByteArray *local_res10;
  QChar local_48 [2];
  QChar local_46 [2];
  QChar local_44 [4];
  QTypedArrayData<> *local_40 [2];
  QString local_30 [8];
  QString local_28 [8];
  QString local_20 [8];
  QString local_18 [16];
  
  local_res10 = param_2;
  local_40[0] = QString::fromAscii_helper
                          ("SELECT data FROM mtkDownloadAgent WHERE daCode=%1 ORDER BY CASE WHEN hwVer=%2 THEN 1 ELSE 0 END + CASE WHEN swVer=%3 THEN 1 ELSE 0 END + CASE WHEN hwSubCode=%4 THEN 1 ELSE 0 END DESC"
                           ,0xb6);
  puVar1 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  pQVar2 = (QString *)QString::arg((QString *)local_40,local_18,param_3,0,10,*puVar1);
  puVar1 = (undefined2 *)QChar::QChar(local_48,0x20);
  pQVar2 = (QString *)QString::arg(pQVar2,local_20,param_4,0,10,*puVar1);
  puVar1 = (undefined2 *)QChar::QChar(local_46,0x20);
  pQVar2 = (QString *)QString::arg(pQVar2,local_28,param_5,0,10,*puVar1);
  puVar1 = (undefined2 *)QChar::QChar(local_44,0x20);
  pQVar2 = (QString *)QString::arg(pQVar2,local_30,param_6,0,10,*puVar1);
  FUN_14038c5c0(param_1,param_2,pQVar2);
  QString::~QString(local_30);
  QString::~QString(local_28);
  QString::~QString(local_20);
  QString::~QString(local_18);
  QString::~QString((QString *)local_40);
  return param_2;
}


/* [VA: 0x14038c950 | MOBILeditForensic.exe.c:567571] */
QString * FUN_14038c950(QString *param_1,undefined8 param_2)

{
  longlong lVar1;
  QJsonValue *pQVar2;
  QString *pQVar3;
  double dVar4;
  QString *local_res8 [2];
  QTypedArrayData<> *local_res18;
  QString local_res20 [8];
  QJsonObject local_60 [16];
  QString local_50 [24];
  QString local_38 [32];
  
  local_res8[0] = param_1;
  lVar1 = FUN_14038db40();
  FUN_140395340(lVar1,local_60,param_2);
  local_res18 = QString::fromAscii_helper("name",4);
  pQVar2 = (QJsonValue *)QJsonObject::value(local_60,local_38);
  pQVar3 = (QString *)QJsonValue::toString(pQVar2);
  local_res8[0] = (QString *)QString::fromAscii_helper("description",0xb);
  pQVar2 = (QJsonValue *)QJsonObject::value(local_60,local_50);
  dVar4 = QJsonValue::toDouble(pQVar2,0.0);
  QString::QString(param_1,pQVar3);
  *(longlong *)(param_1 + 8) = (longlong)dVar4;
  QJsonValue::~QJsonValue((QJsonValue *)local_50);
  QString::~QString((QString *)local_res8);
  QString::~QString(local_res20);
  QJsonValue::~QJsonValue((QJsonValue *)local_38);
  QString::~QString((QString *)&local_res18);
  QJsonObject::~QJsonObject(local_60);
  return param_1;
}


/* [VA: 0x14038ca70 | MOBILeditForensic.exe.c:567607] */
longlong * FUN_14038ca70(longlong param_1,longlong *param_2,QJsonObject *param_3)

{
  int iVar1;
  int *piVar2;
  bool bVar3;
  bool bVar4;
  QJsonValue *pQVar5;
  longlong lVar6;
  QString *pQVar7;
  QMapDataBase *this;
  QMapNodeBase *pQVar8;
  undefined8 *puVar9;
  QTextStream *this_00;
  QJsonDocument *this_01;
  QByteArray *pQVar10;
  QMapNodeBase *pQVar11;
  QMapNodeBase *pQVar12;
  longlong local_120;
  longlong local_118;
  QTypedArrayData<> *local_110;
  QTypedArrayData<> *local_108;
  QTypedArrayData<> *local_100;
  QJsonArray *local_f8;
  int local_f0;
  QJsonObject local_e8 [16];
  QJsonArray local_d8 [16];
  QString local_c8 [8];
  QByteArray local_c0 [8];
  QJsonDocument local_b8 [8];
  undefined8 *local_b0;
  QJsonValue local_a8 [24];
  undefined8 *local_90;
  undefined8 *local_88;
  undefined1 local_80;
  QString local_68 [24];
  QString local_50 [24];
  
  *param_2 = (longlong)shared_null_exref;
  local_110 = QString::fromAscii_helper("payloads",8);
  pQVar5 = (QJsonValue *)QJsonObject::value(param_3,local_68);
  QJsonValue::toArray(pQVar5);
  QJsonValue::~QJsonValue((QJsonValue *)local_68);
  QString::~QString((QString *)&local_110);
  QJsonArray::constBegin(local_d8);
  lVar6 = QJsonArray::constEnd(local_d8);
  if (local_f0 != *(int *)(lVar6 + 8)) {
    do {
      QJsonArray::at(local_f8,(int)local_a8);
      QJsonValue::toObject(local_a8);
      QJsonValue::~QJsonValue(local_a8);
      local_108 = QString::fromAscii_helper("type",4);
      pQVar5 = (QJsonValue *)QJsonObject::value(local_e8,local_50);
      QJsonValue::toString(pQVar5);
      QJsonValue::~QJsonValue((QJsonValue *)local_50);
      QString::~QString((QString *)&local_108);
      local_100 = QString::fromAscii_helper("path",4);
      pQVar5 = (QJsonValue *)QJsonObject::value(local_e8,(QString *)local_a8);
      pQVar7 = (QString *)QJsonValue::toString(pQVar5);
      FUN_14038faa0(param_1,(QByteArray *)&local_118,pQVar7);
      QString::~QString(local_c8);
      QJsonValue::~QJsonValue(local_a8);
      QString::~QString((QString *)&local_100);
      if ((*(int *)(local_120 + 4) == 0) || (*(int *)(local_118 + 4) == 0)) {
        if (DAT_143676a10 == (undefined8 *)0x0) {
          local_88 = &DAT_143676a68;
          local_80 = 1;
          EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
          if (DAT_143676a10 == (undefined8 *)0x0) {
            local_90 = (undefined8 *)FUN_140e361a4(0x58);
            puVar9 = (undefined8 *)0x0;
            if (local_90 != (undefined8 *)0x0) {
              puVar9 = FUN_1405643d0(local_90);
            }
            DAT_143676a90 = 1;
            DAT_143676a10 = puVar9;
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        }
        puVar9 = FUN_140565240((longlong)DAT_143676a10,&local_b0,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                               ,0x2ea);
        this_00 = QTextStream::operator<<
                            ((QTextStream *)*puVar9,
                             "Not all payload data could be loaded from json: ");
        this_01 = (QJsonDocument *)QJsonDocument::QJsonDocument(local_b8,local_e8);
        pQVar10 = (QByteArray *)QJsonDocument::toJson(this_01);
        QTextStream::operator<<(this_00,pQVar10);
        QByteArray::~QByteArray(local_c0);
        QJsonDocument::~QJsonDocument(local_b8);
        if (local_b0 != (undefined8 *)0x0) {
          (**(code **)*local_b0)(local_b0,1);
        }
      }
      else {
        if (1 < *(uint *)*param_2) {
          this = QMapDataBase::createData();
          if (*(Color **)(*param_2 + 0x10) != (Color *)0x0) {
            pQVar8 = FUN_14038a420(*(Color **)(*param_2 + 0x10),this);
            *(QMapNodeBase **)(this + 0x10) = pQVar8;
            QMapNodeBase::setParent(pQVar8,(QMapNodeBase *)(this + 8));
          }
          piVar2 = (int *)*param_2;
          if (*piVar2 == 0) {
LAB_14038cca4:
            FUN_14038a7e0((QMapDataBase *)*param_2);
          }
          else if (*piVar2 != -1) {
            LOCK();
            iVar1 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar1 == 1) goto LAB_14038cca4;
          }
          *param_2 = (longlong)this;
          QMapDataBase::recalcMostLeftNode(this);
        }
        pQVar11 = *(QMapNodeBase **)(*param_2 + 0x10);
        pQVar8 = (QMapNodeBase *)(*param_2 + 8);
        pQVar12 = (QMapNodeBase *)0x0;
        bVar3 = true;
        if (pQVar11 != (QMapNodeBase *)0x0) {
          do {
            pQVar8 = pQVar11;
            bVar3 = operator<((QString *)(pQVar8 + 0x18),(QString *)&local_120);
            if (bVar3) {
              pQVar11 = *(QMapNodeBase **)(pQVar8 + 0x10);
            }
            else {
              pQVar11 = *(QMapNodeBase **)(pQVar8 + 8);
              pQVar12 = pQVar8;
            }
            bVar3 = !bVar3;
          } while (pQVar11 != (QMapNodeBase *)0x0);
          if ((pQVar12 != (QMapNodeBase *)0x0) &&
             (bVar4 = operator<((QString *)&local_120,(QString *)(pQVar12 + 0x18)), !bVar4)) {
            QByteArray::operator=((QByteArray *)(pQVar12 + 0x20),(QByteArray *)&local_118);
            goto LAB_14038ce33;
          }
        }
        FUN_14038a6f0((QMapDataBase *)*param_2,(QString *)&local_120,(QByteArray *)&local_118,pQVar8
                      ,bVar3);
      }
LAB_14038ce33:
      QByteArray::~QByteArray((QByteArray *)&local_118);
      QString::~QString((QString *)&local_120);
      QJsonObject::~QJsonObject(local_e8);
      local_f0 = local_f0 + 1;
      lVar6 = QJsonArray::constEnd(local_d8);
    } while (local_f0 != *(int *)(lVar6 + 8));
  }
  QJsonArray::~QJsonArray(local_d8);
  return param_2;
}


/* [VA: 0x14038ceb0 | MOBILeditForensic.exe.c:567764] */
longlong *
FUN_14038ceb0(longlong param_1,longlong *param_2,int param_3,undefined8 param_4,QListData *param_5)

{
  undefined2 uVar1;
  uint *puVar2;
  bool bVar3;
  int iVar4;
  QArrayData *pQVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QChar *pQVar8;
  QString *pQVar9;
  undefined2 *puVar10;
  QTextStream *this;
  char *pcVar11;
  undefined8 uVar12;
  void *pvVar13;
  uint uVar14;
  undefined1 *puVar15;
  uint uVar16;
  uint uVar17;
  undefined8 *local_res8;
  longlong *local_res10;
  QString local_90 [8];
  QTypedArrayData<> *local_88;
  undefined8 local_80;
  QStringList local_78 [8];
  QChar local_70 [2];
  QChar local_6e [6];
  QString local_68 [8];
  QString local_60 [8];
  undefined1 local_58;
  undefined7 uStack_57;
  undefined8 local_48;
  ulonglong uStack_40;
  QString local_38 [8];
  undefined8 *local_30;
  
  local_res10 = param_2;
  pQVar5 = QArrayData::sharedNull();
  *param_2 = (longlong)pQVar5;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x345);
    QTextStream::operator<<((QTextStream *)*puVar7,"Database has to be opened to get unlocking ids")
    ;
    if (local_res8 == (undefined8 *)0x0) {
      return param_2;
    }
    (**(code **)*local_res8)(local_res8,1);
    return param_2;
  }
  QString::QString(local_68);
  bVar3 = QListData::isEmpty(param_5);
  if (!bVar3) {
    local_88 = QString::fromAscii_helper("\', \'",4);
    pQVar8 = QString::constData((QString *)&local_88);
    QtPrivate::QStringList_join(local_78,(QChar *)param_5,(int)pQVar8);
    QString::fromUtf8((char *)local_90,0x41cdf760);
    QString::append(local_90,(QString *)local_78);
    QString::QString((QString *)&local_res8,local_90);
    pQVar9 = (QString *)QString::fromUtf8((char *)local_60,0x41cdf750);
    QString::append((QString *)&local_res8,pQVar9);
    QString::~QString(local_60);
    QString::operator=(local_68,(QString *)&local_res8);
    QString::~QString((QString *)&local_res8);
    QString::~QString(local_90);
    QString::~QString((QString *)local_78);
    QString::~QString((QString *)&local_88);
  }
  local_88 = QString::fromAscii_helper
                       ("SELECT DISTINCT unlockingsDataId FROM unlockings WHERE unlockingMethod=\'%1\' %2 AND (%3criteria IS NULL) ORDER BY unlockingsDataId"
                        ,0x81);
  puVar10 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar1 = *puVar10;
  pQVar9 = FUN_140394fa0(local_38,param_3);
  pQVar9 = (QString *)QString::arg((QString *)&local_88,local_90,pQVar9,0,uVar1);
  puVar10 = (undefined2 *)QChar::QChar(local_70,0x20);
  pQVar9 = (QString *)QString::arg(pQVar9,local_78,param_4,0,*puVar10);
  puVar10 = (undefined2 *)QChar::QChar(local_6e,0x20);
  pQVar9 = (QString *)QString::arg(pQVar9,local_60,local_68,0,*puVar10);
  QString::toStdString(pQVar9);
  QString::~QString(local_60);
  QString::~QString((QString *)local_78);
  QString::~QString(local_90);
  QString::~QString(local_38);
  QString::~QString((QString *)&local_88);
  puVar15 = &local_58;
  if (0xf < uStack_40) {
    puVar15 = (undefined1 *)CONCAT71(uStack_57,local_58);
  }
  iVar4 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),puVar15,0xffffffff,&local_80,0);
  if (iVar4 == 0) {
    iVar4 = sqlite3_step(local_80);
    while (iVar4 == 100) {
      uVar12 = sqlite3_column_int64(local_80,0);
      puVar2 = (uint *)*param_2;
      uVar16 = puVar2[2] & 0x7fffffff;
      uVar17 = puVar2[1] + 1;
      if ((1 < *puVar2) || (uVar16 < uVar17)) {
        if (uVar16 < uVar17) {
          uVar14 = *(int *)(*param_2 + 4) + 1;
        }
        else {
          uVar14 = *(uint *)(*param_2 + 8) & 0x7fffffff;
        }
        FUN_140161110(param_2,uVar14,-(uint)(uVar16 < uVar17) & 8);
      }
      lVar6 = *param_2;
      *(undefined8 *)(*(longlong *)(lVar6 + 0x10) + (longlong)*(int *)(lVar6 + 4) * 8 + lVar6) =
           uVar12;
      *(int *)(*param_2 + 4) = *(int *)(*param_2 + 4) + 1;
      iVar4 = sqlite3_step(local_80);
    }
    sqlite3_finalize(local_80);
    if (uStack_40 < 0x10) goto LAB_14038d20e;
    pvVar13 = (void *)CONCAT71(uStack_57,local_58);
    if (0xfff < uStack_40 + 1) {
      lVar6 = (longlong)pvVar13 - (longlong)*(void **)((longlong)pvVar13 + -8);
      pvVar13 = *(void **)((longlong)pvVar13 + -8);
      goto joined_r0x00014038d311;
    }
  }
  else {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_30,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x354);
    this = QTextStream::operator<<
                     ((QTextStream *)*puVar7,"Cannot prepare statement for unlocking ids: ");
    pcVar11 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar11);
    if (local_30 != (undefined8 *)0x0) {
      (**(code **)*local_30)(local_30,1);
    }
    if (uStack_40 < 0x10) goto LAB_14038d20e;
    pvVar13 = (void *)CONCAT71(uStack_57,local_58);
    if (0xfff < uStack_40 + 1) {
      lVar6 = (longlong)pvVar13 - (longlong)*(void **)((longlong)pvVar13 + -8);
      pvVar13 = *(void **)((longlong)pvVar13 + -8);
joined_r0x00014038d311:
      if (0x1f < lVar6 - 8U) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
  }
  thunk_FUN_140e3676c(pvVar13);
LAB_14038d20e:
  local_48 = 0;
  uStack_40 = 0xf;
  local_58 = 0;
  QString::~QString(local_68);
  return param_2;
}


/* [VA: 0x14038d320 | MOBILeditForensic.exe.c:567925] */
longlong * FUN_14038d320(longlong param_1,longlong *param_2,undefined8 param_3)

{
  uint *puVar1;
  int iVar2;
  QArrayData *pQVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined2 *puVar6;
  QString *pQVar7;
  QTextStream *this;
  char *pcVar8;
  QJsonDocument *this_00;
  QJsonObject *pQVar9;
  undefined4 *puVar10;
  uint uVar11;
  undefined8 *******pppppppuVar12;
  uint uVar13;
  uint uVar14;
  undefined8 *local_res8;
  longlong *local_res10;
  undefined8 in_stack_ffffffffffffff48;
  undefined4 uVar15;
  undefined8 local_a8;
  undefined8 *local_a0;
  QTypedArrayData<> *local_98;
  undefined4 local_90;
  QJsonObject local_88 [16];
  QString local_78 [8];
  QString local_70 [8];
  QByteArray local_68 [8];
  undefined8 ******local_60 [3];
  ulonglong local_48;
  undefined4 local_40;
  QJsonObject local_38 [16];
  QJsonObject local_28 [16];
  
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffff48 >> 0x20);
  local_res10 = param_2;
  pQVar3 = QArrayData::sharedNull();
  *param_2 = (longlong)pQVar3;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x436);
    QTextStream::operator<<
              ((QTextStream *)*puVar5,"Database has to be opened to get unlocking for model");
    if (local_res8 == (undefined8 *)0x0) {
      return param_2;
    }
    (**(code **)*local_res8)(local_res8,1);
    return param_2;
  }
  local_98 = QString::fromAscii_helper
                       ("SELECT unlockingMethod, data FROM unlockings JOIN unlockingsData ON unlockings.unlockingsDataId=unlockingsData.unlockingsDataId WHERE phoneId=%1"
                        ,0x90);
  puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  pQVar7 = (QString *)
           QString::arg((QString *)&local_98,local_78,param_3,0,CONCAT44(uVar15,10),*puVar6);
  QString::toStdString(pQVar7);
  QString::~QString(local_78);
  QString::~QString((QString *)&local_98);
  pppppppuVar12 = local_60;
  if (0xf < local_48) {
    pppppppuVar12 = (undefined8 *******)local_60[0];
  }
  iVar2 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),pppppppuVar12,0xffffffff,&local_a8,0);
  if (iVar2 == 0) {
    iVar2 = sqlite3_step(local_a8);
    while (iVar2 == 100) {
      QJsonObject::QJsonObject(local_88);
      iVar2 = sqlite3_column_text(local_a8,0);
      pQVar7 = (QString *)QString::fromUtf8((char *)local_70,iVar2);
      local_90 = FUN_140391ce0(pQVar7);
      QString::~QString(local_70);
      pcVar8 = (char *)sqlite3_column_text(local_a8,1);
      QByteArray::QByteArray((QByteArray *)&local_a0,pcVar8,-1);
      this_00 = (QJsonDocument *)QJsonDocument::fromJson(local_68,(QJsonParseError *)&local_a0);
      pQVar9 = (QJsonObject *)QJsonDocument::object(this_00);
      QJsonObject::operator=(local_88,pQVar9);
      QJsonObject::~QJsonObject(local_28);
      QJsonDocument::~QJsonDocument((QJsonDocument *)local_68);
      QByteArray::~QByteArray((QByteArray *)&local_a0);
      puVar1 = (uint *)*param_2;
      uVar13 = puVar1[2] & 0x7fffffff;
      uVar14 = puVar1[1] + 1;
      if ((*puVar1 < 2) && (uVar14 <= uVar13)) {
        lVar4 = *param_2;
        puVar10 = (undefined4 *)
                  (*(longlong *)(lVar4 + 0x10) + (longlong)*(int *)(lVar4 + 4) * 0x18 + lVar4);
        *puVar10 = local_90;
        QJsonObject::QJsonObject((QJsonObject *)(puVar10 + 2),local_88);
      }
      else {
        local_40 = local_90;
        QJsonObject::QJsonObject(local_38,local_88);
        if (uVar13 < uVar14) {
          uVar11 = *(int *)(*param_2 + 4) + 1;
        }
        else {
          uVar11 = *(uint *)(*param_2 + 8) & 0x7fffffff;
        }
        FUN_140394ab0(param_2,uVar11,-(uint)(uVar13 < uVar14) & 8);
        lVar4 = *param_2;
        puVar10 = (undefined4 *)
                  (*(longlong *)(lVar4 + 0x10) + (longlong)*(int *)(lVar4 + 4) * 0x18 + lVar4);
        *puVar10 = local_40;
        QJsonObject::QJsonObject((QJsonObject *)(puVar10 + 2),local_38);
        QJsonObject::~QJsonObject(local_38);
      }
      *(int *)(*param_2 + 4) = *(int *)(*param_2 + 4) + 1;
      QJsonObject::~QJsonObject(local_88);
      iVar2 = sqlite3_step(local_a8);
    }
    sqlite3_finalize(local_a8);
    if (local_48 < 0x10) {
      return param_2;
    }
    if (local_48 + 1 < 0x1000) goto LAB_14038d4ea;
    lVar4 = (longlong)local_60[0] - (longlong)local_60[0][-1];
    local_60[0] = (undefined8 ******)local_60[0][-1];
  }
  else {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_a0,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x43e);
    this = QTextStream::operator<<
                     ((QTextStream *)*puVar5,"Cannot prepare statement to get unlocking for model: "
                     );
    pcVar8 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar8);
    if (local_a0 != (undefined8 *)0x0) {
      (**(code **)*local_a0)(local_a0,1);
    }
    if (local_48 < 0x10) {
      return param_2;
    }
    if (local_48 + 1 < 0x1000) goto LAB_14038d4ea;
    lVar4 = (longlong)local_60[0] - (longlong)local_60[0][-1];
    local_60[0] = (undefined8 ******)local_60[0][-1];
  }
  if (0x1f < lVar4 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14038d4ea:
  thunk_FUN_140e3676c(local_60[0]);
  return param_2;
}


/* [VA: 0x14038d700 | MOBILeditForensic.exe.c:568079] */
void FUN_14038d700(int param_1,void *param_2,longlong param_3,longlong *param_4,undefined1 *param_5)

{
  undefined8 uVar1;
  QString local_28 [16];
  code *local_18;
  undefined8 uStack_10;
  
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else {
    if (param_1 == 1) {
      local_18 = *(code **)((longlong)param_2 + 0x10);
      uStack_10 = *(undefined8 *)((longlong)param_2 + 0x18);
      uVar1 = QString::QString(local_28,(QString *)param_4[1]);
      (*local_18)((int)uStack_10 + param_3,uVar1);
      return;
    }
    if (param_1 == 2) {
      if ((*param_4 == *(longlong *)((longlong)param_2 + 0x10)) &&
         ((*param_4 == 0 || ((int)param_4[1] == *(int *)((longlong)param_2 + 0x18))))) {
        *param_5 = 1;
        return;
      }
      *param_5 = 0;
      return;
    }
  }
  return;
}


/* [VA: 0x14038d820 | MOBILeditForensic.exe.c:568116] */
undefined8 * FUN_14038d820(QHashData *param_1,undefined8 *param_2,uint *param_3)

{
  int *piVar1;
  int iVar2;
  ulonglong uVar3;
  QHashData *pQVar4;
  QHashData *pQVar5;
  QHashData *pQVar6;
  QHashData *pQVar7;
  uint uVar8;
  
  if (1 < *(uint *)(*(longlong *)param_1 + 0x10)) {
    pQVar5 = QHashData::detach_helper
                       (*(QHashData **)param_1,(_func_void_Node_ptr_void_ptr *)&LAB_140189e10,
                        (_func_void_Node_ptr *)&DAT_140188150,0x10,8);
    iVar2 = *(int *)(*(longlong *)param_1 + 0x10);
    if (iVar2 == 0) {
LAB_14038d88f:
      QHashData::free_helper(*(QHashData **)param_1,(_func_void_Node_ptr *)&DAT_140188150);
    }
    else if (iVar2 != -1) {
      LOCK();
      piVar1 = (int *)(*(longlong *)param_1 + 0x10);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) goto LAB_14038d88f;
    }
    *(QHashData **)param_1 = pQVar5;
  }
  pQVar5 = *(QHashData **)param_1;
  uVar8 = *param_3 ^ *(uint *)(pQVar5 + 0x24);
  pQVar6 = param_1;
  if (*(uint *)(pQVar5 + 0x20) != 0) {
    uVar3 = (ulonglong)uVar8 % (ulonglong)*(uint *)(pQVar5 + 0x20);
    pQVar7 = *(QHashData **)(*(longlong *)(pQVar5 + 8) + uVar3 * 8);
    pQVar6 = (QHashData *)(*(longlong *)(pQVar5 + 8) + uVar3 * 8);
    while ((pQVar4 = pQVar7, pQVar4 != pQVar5 &&
           ((uVar8 != *(uint *)(pQVar4 + 8) || (*param_3 != *(uint *)(pQVar4 + 0xc)))))) {
      pQVar6 = pQVar4;
      pQVar7 = *(QHashData **)pQVar4;
    }
    pQVar7 = *(QHashData **)pQVar6;
    if (pQVar7 != pQVar5) goto LAB_14038d957;
  }
  if (*(int *)(pQVar5 + 0x20) <= *(int *)(pQVar5 + 0x14)) {
    QHashData::rehash(pQVar5,*(short *)(pQVar5 + 0x1e) + 1);
    pQVar5 = *(QHashData **)param_1;
    pQVar6 = (QHashData *)FUN_1401f6b20((longlong *)param_1,(int *)param_3,uVar8);
  }
  pQVar7 = QHashData::allocateNode(pQVar5,8);
  *(undefined8 *)pQVar7 = *(undefined8 *)pQVar6;
  *(uint *)(pQVar7 + 8) = uVar8;
  *(uint *)(pQVar7 + 0xc) = *param_3;
  *(QHashData **)pQVar6 = pQVar7;
  *(int *)(*(longlong *)param_1 + 0x14) = *(int *)(*(longlong *)param_1 + 0x14) + 1;
LAB_14038d957:
  *param_2 = pQVar7;
  return param_2;
}


/* [VA: 0x14038d980 | MOBILeditForensic.exe.c:568180] */
undefined8 *
FUN_14038d980(longlong *param_1,undefined8 *param_2,QString *param_3,QByteArray *param_4)

{
  int iVar1;
  int *piVar2;
  bool bVar3;
  bool bVar4;
  QMapDataBase *this;
  QMapNodeBase *pQVar5;
  QMapNodeBase *pQVar6;
  QMapNodeBase *pQVar7;
  
  if (*(uint *)*param_1 < 2) goto LAB_14038da12;
  this = QMapDataBase::createData();
  if (*(Color **)(*param_1 + 0x10) != (Color *)0x0) {
    pQVar5 = FUN_14038a420(*(Color **)(*param_1 + 0x10),this);
    *(QMapNodeBase **)(this + 0x10) = pQVar5;
    QMapNodeBase::setParent(pQVar5,(QMapNodeBase *)(this + 8));
  }
  piVar2 = (int *)*param_1;
  if (*piVar2 == 0) {
LAB_14038d9fe:
    FUN_14038a7e0((QMapDataBase *)*param_1);
  }
  else if (*piVar2 != -1) {
    LOCK();
    iVar1 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar1 == 1) goto LAB_14038d9fe;
  }
  *param_1 = (longlong)this;
  QMapDataBase::recalcMostLeftNode(this);
LAB_14038da12:
  pQVar7 = (QMapNodeBase *)0x0;
  bVar3 = true;
  pQVar6 = *(QMapNodeBase **)(*param_1 + 0x10);
  pQVar5 = (QMapNodeBase *)(*param_1 + 8);
  if (pQVar6 != (QMapNodeBase *)0x0) {
    do {
      pQVar5 = pQVar6;
      bVar3 = operator<((QString *)(pQVar5 + 0x18),param_3);
      if (bVar3) {
        pQVar6 = *(QMapNodeBase **)(pQVar5 + 0x10);
      }
      else {
        pQVar6 = *(QMapNodeBase **)(pQVar5 + 8);
        pQVar7 = pQVar5;
      }
      bVar3 = !bVar3;
    } while (pQVar6 != (QMapNodeBase *)0x0);
    if ((pQVar7 != (QMapNodeBase *)0x0) &&
       (bVar4 = operator<(param_3,(QString *)(pQVar7 + 0x18)), !bVar4)) {
      QByteArray::operator=((QByteArray *)(pQVar7 + 0x20),param_4);
      *param_2 = pQVar7;
      return param_2;
    }
  }
  pQVar5 = FUN_14038a6f0((QMapDataBase *)*param_1,param_3,param_4,pQVar5,bVar3);
  *param_2 = pQVar5;
  return param_2;
}


/* [VA: 0x14038dac0 | MOBILeditForensic.exe.c:568246] */
undefined8 * FUN_14038dac0(void)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  if (DAT_143665a68 == (undefined8 *)0x0) {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665ab0);
    if (DAT_143665a68 == (undefined8 *)0x0) {
      puVar1 = (undefined8 *)FUN_140e361a4(0x1c8);
      puVar2 = (undefined8 *)0x0;
      if (puVar1 != (undefined8 *)0x0) {
        puVar2 = FUN_1405d5180(puVar1);
      }
      DAT_143665ad8 = 1;
      DAT_143665a68 = puVar2;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665ab0);
  }
  return DAT_143665a68;
}


/* [VA: 0x14038db40 | MOBILeditForensic.exe.c:568270] */
QObject * FUN_14038db40(void)

{
  QObject *pQVar1;
  QObject *pQVar2;
  
  if (DAT_143665a70 == (QObject *)0x0) {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665a78);
    if (DAT_143665a70 == (QObject *)0x0) {
      pQVar1 = (QObject *)FUN_140e361a4(0x50);
      pQVar2 = (QObject *)0x0;
      if (pQVar1 != (QObject *)0x0) {
        pQVar2 = FUN_1403883b0(pQVar1);
      }
      DAT_143665aa0 = 1;
      DAT_143665a70 = pQVar2;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665a78);
  }
  return DAT_143665a70;
}


/* [VA: 0x14038dbc0 | MOBILeditForensic.exe.c:568294] */
longlong * FUN_14038dbc0(undefined8 *param_1,longlong *param_2,QString *param_3,QString *param_4)

{
  uint *puVar1;
  Data *pDVar2;
  int iVar3;
  bool bVar4;
  char cVar5;
  bool bVar6;
  int iVar7;
  int iVar8;
  QArrayData *pQVar9;
  longlong lVar10;
  undefined8 *puVar11;
  QTextStream *pQVar12;
  char *pcVar13;
  QJsonDocument *this;
  QJsonValue *pQVar14;
  QString *pQVar15;
  void *pvVar16;
  QChar *this_00;
  QMapDataBase *this_01;
  QMapNodeBase *pQVar17;
  QString *pQVar18;
  QString *pQVar19;
  undefined8 *puVar20;
  uint uVar21;
  uint uVar22;
  uint uVar23;
  undefined8 ******ppppppuVar24;
  Data *this_02;
  QIcon *pQVar25;
  QMapDataBase *pQVar26;
  int iVar27;
  int iVar28;
  QMapNodeBase *pQVar29;
  longlong lVar30;
  longlong lVar31;
  undefined8 *local_res8;
  longlong *local_res10;
  QString *local_res18;
  QString *local_res20;
  QString *local_260;
  QString local_258 [8];
  QArrayData *local_250;
  uint local_248;
  QJsonValue local_240 [8];
  QArrayData *local_238;
  uint local_230;
  QString local_228 [8];
  int local_220;
  QJsonObject local_218 [16];
  QJsonValue local_208 [32];
  undefined1 local_1e8 [8];
  QString local_1e0 [8];
  QString local_1d8 [8];
  QIcon local_1d0 [8];
  longlong local_1c8;
  undefined8 local_1c0;
  QIcon local_1b8 [8];
  QString local_1b0 [8];
  QJsonArray *local_1a8;
  int local_1a0;
  QByteArray local_198 [8];
  QString local_190 [8];
  QString local_188 [8];
  QString local_180 [8];
  QString local_178 [8];
  QString local_170 [8];
  QString local_168 [8];
  QTypedArrayData<> *local_160;
  QString local_158 [8];
  QString local_150 [8];
  QString local_148 [8];
  QMapDataBase *local_140;
  QJsonArray local_138 [16];
  QString local_128 [8];
  QByteArray local_120 [8];
  QString local_118 [8];
  QString local_110 [8];
  QString local_108 [8];
  QString local_100 [8];
  QString local_f8 [8];
  QString local_f0 [8];
  undefined8 *local_e8;
  QString local_e0 [8];
  undefined8 *local_d8;
  QString local_d0 [8];
  QString local_c8 [8];
  QString local_c0 [8];
  QTextDocument local_b8 [16];
  QString local_a8 [8];
  QString local_a0 [8];
  QString local_98 [8];
  undefined8 *****local_90 [3];
  ulonglong local_78;
  undefined8 *local_70;
  undefined8 *local_68;
  undefined1 local_60;
  
  local_res8 = param_1;
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  pQVar9 = QArrayData::sharedNull();
  *param_2 = (longlong)pQVar9;
  if (param_1[9] == 0) {
    lVar10 = FUN_1400e1f80();
    puVar11 = FUN_140565240(lVar10,&local_res8,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                            ,0x267);
    QTextStream::operator<<((QTextStream *)*puVar11,"Database has to be opened to get instructions")
    ;
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
  }
  else {
    QString::toStdString(param_3);
    ppppppuVar24 = local_90;
    if (0xf < local_78) {
      ppppppuVar24 = (undefined8 ******)local_90[0];
    }
    iVar7 = sqlite3_prepare_v2(param_1[9],ppppppuVar24,0xffffffff,&local_1c0,0);
    if (iVar7 == 0) {
      iVar7 = sqlite3_step(local_1c0);
      if (iVar7 == 100) {
        pcVar13 = (char *)sqlite3_column_text(local_1c0,0);
        QByteArray::QByteArray(local_198,pcVar13,-1);
        this = (QJsonDocument *)QJsonDocument::fromJson(local_120,(QJsonParseError *)local_198);
        QJsonDocument::array(this);
        QJsonDocument::~QJsonDocument((QJsonDocument *)local_120);
        QByteArray::~QByteArray(local_198);
        QJsonArray::constBegin(local_138);
        lVar10 = QJsonArray::constEnd(local_138);
        if (local_1a0 != *(int *)(lVar10 + 8)) {
          do {
            pQVar14 = (QJsonValue *)QJsonArray::at(local_1a8,(int)local_208);
            QJsonValue::QJsonValue(local_240,pQVar14);
            QJsonValue::~QJsonValue(local_208);
            bVar4 = QJsonValue::isObject(local_240);
            QJsonValue::~QJsonValue(local_240);
            if (bVar4) {
              pQVar14 = (QJsonValue *)QJsonArray::at(local_1a8,(int)local_208);
              QJsonValue::QJsonValue(local_240,pQVar14);
              QJsonValue::~QJsonValue(local_208);
              QJsonValue::toObject(local_240);
              QJsonValue::~QJsonValue(local_240);
              QString::QString(local_258);
              local_250 = QArrayData::sharedNull();
              local_248 = 0;
              QString::QString(local_228);
              QString::fromUtf8((char *)local_1e0,0x41cdf4ac);
              QString::operator+=(local_1e0,param_4);
              bVar4 = QJsonObject::contains(local_218,local_1e0);
              QString::~QString(local_1e0);
              if (bVar4) {
                QString::fromUtf8((char *)local_1d8,0x41cdf4ac);
                QString::operator+=(local_1d8,param_4);
                pQVar14 = (QJsonValue *)QJsonObject::value(local_218,(QString *)local_208);
                pQVar15 = (QString *)QJsonValue::toString(pQVar14);
                QString::operator=(local_258,pQVar15);
                QString::~QString(local_d0);
                QJsonValue::~QJsonValue(local_208);
                pQVar15 = local_1d8;
LAB_14038e0fa:
                QString::~QString(pQVar15);
              }
              else {
                QString::QString(local_190,"key_en");
                bVar4 = QJsonObject::contains(local_218,local_190);
                QString::~QString(local_190);
                if (bVar4) {
                  QString::QString(local_188,"key_en");
                  pQVar14 = (QJsonValue *)QJsonObject::value(local_218,(QString *)local_208);
                  pQVar15 = (QString *)QJsonValue::toString(pQVar14);
                  QString::operator=(local_258,pQVar15);
                  QString::~QString(local_c8);
                  QJsonValue::~QJsonValue(local_208);
                  pQVar15 = local_188;
                  goto LAB_14038e0fa;
                }
                QString::QString(local_180,"key");
                bVar4 = QJsonObject::contains(local_218,local_180);
                QString::~QString(local_180);
                if (bVar4) {
                  QString::QString(local_178,"key");
                  pQVar14 = (QJsonValue *)QJsonObject::value(local_218,(QString *)local_208);
                  pQVar15 = (QString *)QJsonValue::toString(pQVar14);
                  QString::operator=(local_258,pQVar15);
                  QString::~QString(local_c0);
                  QJsonValue::~QJsonValue(local_208);
                  pQVar15 = local_178;
                  goto LAB_14038e0fa;
                }
              }
              QTextDocument::QTextDocument(local_b8,(QObject *)0x0);
              QTextDocument::setHtml(local_b8,local_258);
              pQVar15 = (QString *)QTextDocument::toPlainText(local_b8);
              QString::operator=(local_258,pQVar15);
              QString::~QString(local_a8);
              bVar4 = QJsonObject::contains(local_218,param_4);
              if (bVar4) {
                pQVar14 = (QJsonValue *)QJsonObject::value(local_218,(QString *)local_208);
                pQVar15 = (QString *)QJsonValue::toString(pQVar14);
                QString::operator=(local_228,pQVar15);
                QString::~QString(local_a0);
                QJsonValue::~QJsonValue(local_208);
              }
              else {
                QString::QString(local_170,"en");
                bVar4 = QJsonObject::contains(local_218,local_170);
                QString::~QString(local_170);
                if (bVar4) {
                  QString::QString(local_168,"en");
                  pQVar14 = (QJsonValue *)QJsonObject::value(local_218,(QString *)local_208);
                  pQVar15 = (QString *)QJsonValue::toString(pQVar14);
                  QString::operator=(local_228,pQVar15);
                  QString::~QString(local_98);
                  QJsonValue::~QJsonValue(local_208);
                  QString::~QString(local_168);
                }
              }
              iVar7 = 0;
LAB_14038e250:
              local_160 = QString::fromAscii_helper("<img",4);
              iVar8 = QString::indexOf(local_228,(QString *)&local_160,iVar7,1);
              QString::~QString((QString *)&local_160);
              iVar27 = iVar7;
              if (iVar8 != -1) {
                pQVar15 = (QString *)QString::mid(local_228,(int)local_128,iVar7);
                QString::QString((QString *)local_240,pQVar15);
                local_230 = local_230 & 0xffffff00;
                uVar21 = *(uint *)(local_250 + 8) & 0x7fffffff;
                uVar22 = *(uint *)(local_250 + 4) + 1;
                if ((1 < *(uint *)local_250) || (uVar21 < uVar22)) {
                  if (uVar21 < uVar22) {
                    uVar23 = *(uint *)(local_250 + 4) + 1;
                  }
                  else {
                    uVar23 = *(uint *)(local_250 + 8) & 0x7fffffff;
                  }
                  FUN_1401f0f50((longlong *)&local_250,uVar23,-(uint)(uVar21 < uVar22) & 8);
                }
                pQVar9 = local_250;
                pvVar16 = QArrayData::data(local_250);
                FUN_140388340((QString *)((longlong)pvVar16 + (longlong)*(int *)(pQVar9 + 4) * 0x18)
                              ,(QString *)local_240);
                *(uint *)(local_250 + 4) = *(uint *)(local_250 + 4) + 1;
                if ((char)local_230 != -1) {
                  if ((char)local_230 == '\0') {
                    QString::~QString((QString *)local_240);
                  }
                  else {
                    QString::~QString((QString *)&local_238);
                    QIcon::~QIcon((QIcon *)local_240);
                  }
                }
                QString::~QString(local_128);
                iVar28 = iVar8 + 4;
                QString::QString(local_158,"/>");
                iVar7 = QString::indexOf(local_228,local_158,iVar28,1);
                iVar7 = iVar7 + 2;
                local_220 = iVar7;
                QString::~QString(local_158);
                iVar27 = iVar8;
                if (iVar28 < iVar7) {
                  iVar8 = -1;
                  local_140 = (QMapDataBase *)shared_null_exref;
                  pQVar26 = (QMapDataBase *)shared_null_exref;
                  iVar27 = iVar28;
                  do {
                    this_00 = (QChar *)QString::at(local_228,(int)local_1e8);
                    cVar5 = QChar::toLatin1(this_00);
                    iVar3 = iVar8;
                    if ((cVar5 == '\"') && (iVar3 = iVar27, iVar8 != -1)) {
                      pQVar15 = (QString *)QString::mid(local_228,(int)local_100,iVar8 + 1);
                      local_260 = (QString *)QString::trimmed(pQVar15);
                      pQVar15 = (QString *)QString::mid(local_228,(int)local_110,iVar28);
                      pQVar15 = (QString *)QString::trimmed(pQVar15);
                      this_01 = pQVar26;
                      if (1 < *(uint *)pQVar26) {
                        this_01 = QMapDataBase::createData();
                        if (*(Color **)(pQVar26 + 0x10) != (Color *)0x0) {
                          pQVar17 = FUN_14012f9d0(*(Color **)(pQVar26 + 0x10),this_01);
                          *(QMapNodeBase **)(this_01 + 0x10) = pQVar17;
                          QMapNodeBase::setParent(pQVar17,(QMapNodeBase *)(this_01 + 8));
                        }
                        if (*(int *)pQVar26 == 0) {
LAB_14038e4bc:
                          FUN_1401cc900(pQVar26);
                        }
                        else if (*(int *)pQVar26 != -1) {
                          LOCK();
                          *(int *)pQVar26 = *(int *)pQVar26 + -1;
                          UNLOCK();
                          if (*(int *)pQVar26 == 0) goto LAB_14038e4bc;
                        }
                        local_140 = this_01;
                        QMapDataBase::recalcMostLeftNode(this_01);
                      }
                      pQVar26 = this_01 + 8;
                      pQVar29 = (QMapNodeBase *)0x0;
                      bVar4 = true;
                      pQVar17 = *(QMapNodeBase **)(this_01 + 0x10);
                      if (*(QMapNodeBase **)(this_01 + 0x10) == (QMapNodeBase *)0x0) {
LAB_14038e544:
                        FUN_14012fb70(this_01,pQVar15,local_260,(QMapNodeBase *)pQVar26,bVar4);
                      }
                      else {
                        do {
                          pQVar26 = (QMapDataBase *)pQVar17;
                          bVar4 = operator<((QString *)(pQVar26 + 0x18),pQVar15);
                          if (bVar4) {
                            pQVar17 = *(QMapNodeBase **)(pQVar26 + 0x10);
                          }
                          else {
                            pQVar17 = *(QMapNodeBase **)(pQVar26 + 8);
                            pQVar29 = (QMapNodeBase *)pQVar26;
                          }
                          bVar4 = !bVar4;
                        } while (pQVar17 != (QMapNodeBase *)0x0);
                        if ((pQVar29 == (QMapNodeBase *)0x0) ||
                           (bVar6 = operator<(pQVar15,(QString *)(pQVar29 + 0x18)), bVar6))
                        goto LAB_14038e544;
                        QString::operator=((QString *)(pQVar29 + 0x20),local_260);
                      }
                      QString::~QString(local_118);
                      QString::~QString(local_110);
                      QString::~QString(local_108);
                      QString::~QString(local_100);
                      iVar28 = iVar27 + 1;
                      pQVar26 = this_01;
                      iVar3 = -1;
                      iVar7 = local_220;
                    }
                    iVar8 = iVar3;
                    iVar27 = iVar27 + 1;
                  } while (iVar27 < iVar7);
                  QIcon::QIcon(local_1b8);
                  QString::QString(local_1b0);
                  local_260 = (QString *)shared_null_exref;
                  iVar27 = *(int *)(pQVar26 + 4);
                  if (*(int *)(shared_null_exref + 4) < iVar27) {
                    if (*(uint *)shared_null_exref < 2) {
                      QListData::realloc((QListData *)&local_260,iVar27);
                    }
                    else {
                      FUN_1401108f0((QListData *)&local_260,iVar27);
                    }
                  }
                  if (*(longlong *)(pQVar26 + 0x10) != 0) {
                    for (pQVar17 = *(QMapNodeBase **)(pQVar26 + 0x20);
                        pQVar17 != (QMapNodeBase *)(pQVar26 + 8);
                        pQVar17 = QMapNodeBase::nextNode(pQVar17)) {
                      FUN_14010cec0((QListData *)&local_260,(QString *)(pQVar17 + 0x18));
                    }
                  }
                  if (1 < *(uint *)local_260) {
                    FUN_1401108f0((QListData *)&local_260,*(uint *)(local_260 + 4));
                  }
                  pQVar15 = (QString *)QListData::begin((QListData *)&local_260);
                  if (1 < *(uint *)local_260) {
                    FUN_1401108f0((QListData *)&local_260,*(uint *)(local_260 + 4));
                  }
                  pQVar18 = (QString *)QListData::end((QListData *)&local_260);
                  puVar11 = local_res8;
                  pDVar2 = (Data *)local_260;
                  for (; local_260 = (QString *)pDVar2, pQVar15 != pQVar18; pQVar15 = pQVar15 + 8) {
                    bVar4 = QString::operator==(pQVar15,"alt");
                    if (bVar4) {
                      pQVar19 = (QString *)QString::QString(local_f8);
                      if (*(longlong *)(pQVar26 + 0x10) != 0) {
                        lVar31 = 0;
                        lVar10 = *(longlong *)(pQVar26 + 0x10);
                        do {
                          bVar4 = operator<((QString *)(lVar10 + 0x18),pQVar15);
                          if (bVar4) {
                            lVar30 = *(longlong *)(lVar10 + 0x10);
                          }
                          else {
                            lVar30 = *(longlong *)(lVar10 + 8);
                            lVar31 = lVar10;
                          }
                          lVar10 = lVar30;
                        } while (lVar30 != 0);
                        if ((lVar31 != 0) &&
                           (bVar4 = operator<(pQVar15,(QString *)(lVar31 + 0x18)), !bVar4)) {
                          pQVar19 = (QString *)(lVar31 + 0x20);
                        }
                      }
                      QString::QString(local_150,pQVar19);
                      QString::operator=(local_1b0,local_150);
                      QString::~QString(local_150);
                      QString::~QString(local_f8);
                    }
                    else {
                      bVar4 = QString::operator==(pQVar15,"src");
                      if (bVar4) {
                        pQVar19 = (QString *)QString::QString(local_f0);
                        if (*(longlong *)(pQVar26 + 0x10) != 0) {
                          lVar31 = 0;
                          lVar10 = *(longlong *)(pQVar26 + 0x10);
                          do {
                            bVar4 = operator<((QString *)(lVar10 + 0x18),pQVar15);
                            if (bVar4) {
                              lVar30 = *(longlong *)(lVar10 + 0x10);
                            }
                            else {
                              lVar30 = *(longlong *)(lVar10 + 8);
                              lVar31 = lVar10;
                            }
                            lVar10 = lVar30;
                          } while (lVar30 != 0);
                          if ((lVar31 != 0) &&
                             (bVar4 = operator<(pQVar15,(QString *)(lVar31 + 0x18)), !bVar4)) {
                            pQVar19 = (QString *)(lVar31 + 0x20);
                          }
                        }
                        QString::QString(local_148,pQVar19);
                        FUN_14038faa0((longlong)puVar11,(QByteArray *)&local_1c8,local_148);
                        QString::~QString(local_148);
                        QString::~QString(local_f0);
                        if (*(int *)(local_1c8 + 4) != 0) {
                          QPixmap::QPixmap((QPixmap *)local_208);
                          QPixmap::loadFromData((QPixmap *)local_208,&local_1c8,0,0);
                          QIcon::QIcon(local_1d0);
                          QIcon::addPixmap(local_1d0,(QPixmap *)local_208,0,1);
                          QIcon::operator=(local_1b8,local_1d0);
                          QIcon::~QIcon(local_1d0);
                          QPixmap::~QPixmap((QPixmap *)local_208);
                        }
                        QByteArray::~QByteArray((QByteArray *)&local_1c8);
                      }
                      else {
                        if (DAT_143676a10 == (undefined8 *)0x0) {
                          local_68 = &DAT_143676a68;
                          local_60 = 1;
                          EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
                          if (DAT_143676a10 == (undefined8 *)0x0) {
                            local_70 = (undefined8 *)FUN_140e361a4(0x58);
                            puVar20 = (undefined8 *)0x0;
                            if (local_70 != (undefined8 *)0x0) {
                              puVar20 = FUN_1405643d0(local_70);
                            }
                            DAT_143676a90 = 1;
                            DAT_143676a10 = puVar20;
                          }
                          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
                        }
                        puVar20 = FUN_140565240((longlong)DAT_143676a10,&local_e8,2,
                                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                                                ,0x2c0);
                        QTextStream::operator<<((QTextStream *)*puVar20,"Unknown image parameter");
                        if (local_e8 != (undefined8 *)0x0) {
                          (**(code **)*local_e8)(local_e8,1);
                        }
                      }
                    }
                    pDVar2 = (Data *)local_260;
                    iVar7 = local_220;
                  }
                  if (*(int *)pDVar2 == 0) {
LAB_14038e989:
                    iVar27 = *(int *)(pDVar2 + 8);
                    this_02 = pDVar2 + ((longlong)*(int *)(pDVar2 + 0xc) + 2) * 8;
                    while (this_02 != pDVar2 + ((longlong)iVar27 + 2) * 8) {
                      this_02 = this_02 + -8;
                      QString::~QString((QString *)this_02);
                    }
                    QListData::dispose(pDVar2);
                  }
                  else if (*(int *)pDVar2 != -1) {
                    LOCK();
                    *(int *)pDVar2 = *(int *)pDVar2 + -1;
                    UNLOCK();
                    if (*(int *)pDVar2 == 0) goto LAB_14038e989;
                  }
                  QIcon::QIcon((QIcon *)local_240,local_1b8);
                  QString::QString((QString *)&local_238,local_1b0);
                  local_230 = CONCAT31(local_230._1_3_,1);
                  uVar21 = *(uint *)(local_250 + 8) & 0x7fffffff;
                  uVar22 = *(uint *)(local_250 + 4) + 1;
                  if ((1 < *(uint *)local_250) || (uVar21 < uVar22)) {
                    if (uVar21 < uVar22) {
                      uVar23 = *(uint *)(local_250 + 4) + 1;
                    }
                    else {
                      uVar23 = *(uint *)(local_250 + 8) & 0x7fffffff;
                    }
                    FUN_1401f0f50((longlong *)&local_250,uVar23,-(uint)(uVar21 < uVar22) & 8);
                  }
                  pQVar25 = (QIcon *)(local_250 +
                                     *(longlong *)(local_250 + 0x10) +
                                     (longlong)(int)*(uint *)(local_250 + 4) * 0x18);
                  pQVar25[0x10] = (QIcon)0xff;
                  if ((char)local_230 != -1) {
                    if ((char)local_230 == '\0') {
                      QString::QString((QString *)pQVar25,(QString *)local_240);
                      pQVar25[0x10] = (QIcon)0x0;
                    }
                    else {
                      QIcon::QIcon(pQVar25,(QIcon *)local_240);
                      QString::QString((QString *)(pQVar25 + 8),(QString *)&local_238);
                      pQVar25[0x10] = (QIcon)0x1;
                    }
                  }
                  *(uint *)(local_250 + 4) = *(uint *)(local_250 + 4) + 1;
                  if ((char)local_230 != -1) {
                    if ((char)local_230 == '\0') {
                      QString::~QString((QString *)local_240);
                    }
                    else {
                      QString::~QString((QString *)&local_238);
                      QIcon::~QIcon((QIcon *)local_240);
                    }
                  }
                  local_248 = local_248 + 1;
                  QString::~QString(local_1b0);
                  QIcon::~QIcon(local_1b8);
                  if (*(int *)pQVar26 != 0) goto code_r0x00014038eaec;
                  goto LAB_14038eafc;
                }
              }
              pQVar15 = (QString *)QString::mid(local_228,(int)local_e0,iVar27);
              QString::QString((QString *)local_240,pQVar15);
              local_230 = local_230 & 0xffffff00;
              uVar21 = *(uint *)(local_250 + 8) & 0x7fffffff;
              uVar22 = *(uint *)(local_250 + 4) + 1;
              if ((1 < *(uint *)local_250) || (uVar21 < uVar22)) {
                if (uVar21 < uVar22) {
                  uVar23 = *(uint *)(local_250 + 4) + 1;
                }
                else {
                  uVar23 = *(uint *)(local_250 + 8) & 0x7fffffff;
                }
                FUN_1401f0f50((longlong *)&local_250,uVar23,-(uint)(uVar21 < uVar22) & 8);
              }
              pQVar25 = (QIcon *)(local_250 +
                                 *(longlong *)(local_250 + 0x10) +
                                 (longlong)(int)*(uint *)(local_250 + 4) * 0x18);
              pQVar25[0x10] = (QIcon)0xff;
              if ((char)local_230 != -1) {
                if ((char)local_230 == '\0') {
                  QString::QString((QString *)pQVar25,(QString *)local_240);
                  pQVar25[0x10] = (QIcon)0x0;
                }
                else {
                  QIcon::QIcon(pQVar25,(QIcon *)local_240);
                  QString::QString((QString *)(pQVar25 + 8),(QString *)&local_238);
                  pQVar25[0x10] = (QIcon)0x1;
                }
              }
              *(uint *)(local_250 + 4) = *(uint *)(local_250 + 4) + 1;
              if ((char)local_230 != -1) {
                if ((char)local_230 == '\0') {
                  QString::~QString((QString *)local_240);
                }
                else {
                  QString::~QString((QString *)&local_238);
                  QIcon::~QIcon((QIcon *)local_240);
                }
              }
              QString::~QString(local_e0);
              iVar7 = *(uint *)(local_250 + 4) - 1;
              if (-1 < iVar7) {
                lVar10 = (longlong)iVar7 * 0x18;
                do {
                  if (1 < *(uint *)local_250) {
                    if ((*(uint *)(local_250 + 8) & 0x7fffffff) == 0) {
                      local_250 = QArrayData::allocate(0x18,8,0,2);
                    }
                    else {
                      FUN_1401f0f50((longlong *)&local_250,*(uint *)(local_250 + 8) & 0x7fffffff,0);
                    }
                  }
                  if (local_250[*(longlong *)(local_250 + 0x10) + lVar10 + 0x10] == (QArrayData)0x0)
                  {
                    if (1 < *(uint *)local_250) {
                      if ((*(uint *)(local_250 + 8) & 0x7fffffff) == 0) {
                        local_250 = QArrayData::allocate(0x18,8,0,2);
                      }
                      else {
                        FUN_1401f0f50((longlong *)&local_250,*(uint *)(local_250 + 8) & 0x7fffffff,0
                                     );
                      }
                    }
                    lVar31 = lVar10 + *(longlong *)(local_250 + 0x10);
                    if (local_250[lVar31 + 0x10] != (QArrayData)0x0) {
                    // WARNING: Subroutine does not return
                      FUN_1401ea010();
                    }
                    if (*(int *)(*(longlong *)(local_250 + lVar31) + 4) == 0) {
                      FUN_14038ab70((longlong *)&local_250,
                                    (longlong)
                                    (local_250 +
                                    *(longlong *)(local_250 + 0x10) + (longlong)iVar7 * 0x18),
                                    (longlong)
                                    (local_250 +
                                     *(longlong *)(local_250 + 0x10) + (longlong)iVar7 * 0x18 + 0x18
                                    ));
                    }
                  }
                  lVar10 = lVar10 + -0x18;
                  iVar7 = iVar7 + -1;
                } while (-1 < iVar7);
              }
              param_2 = local_res10;
              puVar1 = (uint *)*local_res10;
              uVar21 = puVar1[2] & 0x7fffffff;
              uVar22 = puVar1[1] + 1;
              if ((*puVar1 < 2) && (uVar22 <= uVar21)) {
                lVar10 = *local_res10;
                pQVar15 = (QString *)
                          (*(longlong *)(lVar10 + 0x10) + (longlong)*(int *)(lVar10 + 4) * 0x18 +
                          lVar10);
                local_140 = (QMapDataBase *)pQVar15;
                QString::QString(pQVar15,local_258);
                FUN_1401e78d0((longlong *)(pQVar15 + 8),(longlong *)&local_250);
                *(uint *)(pQVar15 + 0x10) = local_248;
              }
              else {
                QString::QString((QString *)local_240,local_258);
                FUN_1401e78d0((longlong *)&local_238,(longlong *)&local_250);
                local_230 = local_248;
                if (uVar21 < uVar22) {
                  uVar23 = *(int *)(*param_2 + 4) + 1;
                }
                else {
                  uVar23 = *(uint *)(*param_2 + 8) & 0x7fffffff;
                }
                FUN_1401f0c80(param_2,uVar23,-(uint)(uVar21 < uVar22) & 8);
                lVar10 = *param_2;
                pQVar15 = (QString *)
                          (*(longlong *)(lVar10 + 0x10) + (longlong)*(int *)(lVar10 + 4) * 0x18 +
                          lVar10);
                QString::QString(pQVar15,(QString *)local_240);
                *(QArrayData **)(pQVar15 + 8) = local_238;
                local_238 = QArrayData::sharedNull();
                *(uint *)(pQVar15 + 0x10) = local_230;
                FUN_1401e8770(&local_238);
                QString::~QString((QString *)local_240);
              }
              *(int *)(*param_2 + 4) = *(int *)(*param_2 + 4) + 1;
              QTextDocument::~QTextDocument(local_b8);
              QString::~QString(local_228);
              FUN_1401e8770(&local_250);
              QString::~QString(local_258);
              QJsonObject::~QJsonObject(local_218);
              param_4 = local_res20;
              param_3 = local_res18;
            }
            else {
              lVar10 = FUN_1400e1f80();
              puVar11 = FUN_140565240(lVar10,&local_d8,2,
                                      "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                                      ,0x276);
              pQVar12 = QTextStream::operator<<((QTextStream *)*puVar11,"Broken instructions for: ")
              ;
              QTextStream::operator<<(pQVar12,param_3);
              if (local_d8 != (undefined8 *)0x0) {
                (**(code **)*local_d8)(local_d8,1);
              }
            }
            local_1a0 = local_1a0 + 1;
            lVar10 = QJsonArray::constEnd(local_138);
          } while (local_1a0 != *(int *)(lVar10 + 8));
        }
        QJsonArray::~QJsonArray(local_138);
      }
      sqlite3_finalize(local_1c0);
    }
    else {
      lVar10 = FUN_1400e1f80();
      puVar11 = FUN_140565240(lVar10,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                              ,0x26e);
      pQVar12 = QTextStream::operator<<
                          ((QTextStream *)*puVar11,"Cannot prepare statement to get instructions: ")
      ;
      pcVar13 = (char *)sqlite3_errmsg(param_1[9]);
      QTextStream::operator<<(pQVar12,pcVar13);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    FUN_1400f48a0((longlong *)local_90);
  }
  return param_2;
code_r0x00014038eaec:
  if (*(int *)pQVar26 != -1) {
    LOCK();
    *(int *)pQVar26 = *(int *)pQVar26 + -1;
    UNLOCK();
    if (*(int *)pQVar26 == 0) {
LAB_14038eafc:
      FUN_1401cc900(pQVar26);
    }
  }
  goto LAB_14038e250;
}


/* [VA: 0x14038eef0 | MOBILeditForensic.exe.c:568998] */
longlong *
FUN_14038eef0(undefined8 *param_1,longlong *param_2,longlong param_3,longlong param_4,int param_5,
             QString *param_6)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  QString *pQVar3;
  QTypedArrayData<> **ppQVar4;
  QString *pQVar5;
  uint uVar6;
  uint uVar7;
  longlong *local_res10;
  QChar local_res18 [8];
  QChar local_res20 [8];
  undefined4 uVar8;
  QChar local_94 [2];
  QChar local_92 [2];
  QTypedArrayData<> *local_90;
  QTypedArrayData<> *local_88;
  QTypedArrayData<> *local_80;
  QTypedArrayData<> *local_78;
  QTypedArrayData<> *local_70;
  QString local_68 [8];
  QString local_60 [8];
  QString local_58 [8];
  QString local_50 [8];
  QString local_48 [8];
  QString local_40 [8];
  
  local_res10 = param_2;
  local_70 = QString::fromAscii_helper
                       ("SELECT data FROM unlockings JOIN instructionsData ON unlockings.instructionsDataId=instructionsData.instructionsDataId WHERE phoneId%1 AND chipsetId%2 AND unlockingMethod=\'%3\'"
                        ,0xaf);
  puVar2 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  uVar1 = *puVar2;
  if (param_3 == -1) {
    local_78 = QString::fromAscii_helper(" IS NULL",8);
    ppQVar4 = &local_78;
    uVar6 = 1;
  }
  else {
    local_80 = QString::fromAscii_helper("=%1",3);
    uVar8 = 2;
    puVar2 = (undefined2 *)QChar::QChar(local_res18,0x20);
    ppQVar4 = (QTypedArrayData<> **)
              QString::arg((QString *)&local_80,local_40,param_3,0,10,*puVar2,uVar8);
    uVar6 = 6;
  }
  pQVar3 = (QString *)QString::arg((QString *)&local_70,local_48,ppQVar4,0,uVar1);
  puVar2 = (undefined2 *)QChar::QChar(local_res20,0x20);
  uVar1 = *puVar2;
  if (param_4 != -1) {
    local_90 = QString::fromAscii_helper("=%1",3);
    uVar7 = uVar6 | 0x10;
    puVar2 = (undefined2 *)QChar::QChar(local_94,0x20);
    ppQVar4 = (QTypedArrayData<> **)
              QString::arg((QString *)&local_90,local_50,param_4,0,10,*puVar2,uVar7);
    uVar6 = uVar6 | 0x30;
  }
  else {
    local_88 = QString::fromAscii_helper(" IS NULL",8);
    ppQVar4 = &local_88;
    uVar6 = uVar6 | 8;
  }
  pQVar3 = (QString *)QString::arg(pQVar3,local_58,ppQVar4,0,uVar1);
  puVar2 = (undefined2 *)QChar::QChar(local_92,0x20);
  uVar1 = *puVar2;
  pQVar5 = FUN_140394fa0(local_60,param_5);
  pQVar3 = (QString *)QString::arg(pQVar3,local_68,pQVar5,0,uVar1);
  FUN_14038dbc0(param_1,param_2,pQVar3,param_6);
  QString::~QString(local_68);
  QString::~QString(local_60);
  QString::~QString(local_58);
  if ((uVar6 & 0x20) != 0) {
    uVar6 = uVar6 & 0xffffffdf;
    QString::~QString(local_50);
  }
  if (param_4 != -1) {
    uVar6 = uVar6 & 0xffffffef;
    QString::~QString((QString *)&local_90);
  }
  if ((uVar6 & 8) != 0) {
    uVar6 = uVar6 & 0xfffffff7;
    QString::~QString((QString *)&local_88);
  }
  QString::~QString(local_48);
  if ((uVar6 & 4) != 0) {
    uVar6 = uVar6 & 0xfffffffb;
    QString::~QString(local_40);
  }
  if ((uVar6 & 2) != 0) {
    uVar6 = uVar6 & 0xfffffffd;
    QString::~QString((QString *)&local_80);
  }
  if ((uVar6 & 1) != 0) {
    QString::~QString((QString *)&local_78);
  }
  QString::~QString((QString *)&local_70);
  return param_2;
}


/* [VA: 0x14038f190 | MOBILeditForensic.exe.c:569102] */
longlong * FUN_14038f190(undefined8 *param_1,longlong *param_2,undefined8 param_3,QString *param_4)

{
  undefined2 *puVar1;
  QString *pQVar2;
  longlong *local_res10;
  QTypedArrayData<> *local_20;
  QString local_18 [16];
  
  local_res10 = param_2;
  local_20 = QString::fromAscii_helper
                       ("SELECT data FROM instructionsData WHERE instructionsDataId=%1",0x3d);
  puVar1 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  pQVar2 = (QString *)QString::arg((QString *)&local_20,local_18,param_3,0,10,*puVar1);
  FUN_14038dbc0(param_1,param_2,pQVar2,param_4);
  QString::~QString(local_18);
  QString::~QString((QString *)&local_20);
  return param_2;
}


/* [VA: 0x14038f250 | MOBILeditForensic.exe.c:569124] */
longlong *
FUN_14038f250(longlong *param_1,longlong param_2,longlong param_3,int param_4,QString *param_5)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_14038db40();
  FUN_14038eef0(puVar1,param_1,param_2,param_3,param_4,param_5);
  return param_1;
}


/* [VA: 0x14038f2b0 | MOBILeditForensic.exe.c:569137] */
longlong * FUN_14038f2b0(longlong *param_1,undefined8 param_2,QString *param_3)

{
  undefined8 *puVar1;
  undefined2 *puVar2;
  QString *pQVar3;
  longlong *local_res8;
  QTypedArrayData<> *local_res20;
  QString local_20 [8];
  
  local_res8 = param_1;
  puVar1 = (undefined8 *)FUN_14038db40();
  local_res20 = QString::fromAscii_helper
                          ("SELECT data FROM instructionsData WHERE instructionsDataId=%1",0x3d);
  puVar2 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  pQVar3 = (QString *)QString::arg((QString *)&local_res20,local_20,param_2,0,10,*puVar2);
  FUN_14038dbc0(puVar1,param_1,pQVar3,param_3);
  QString::~QString(local_20);
  QString::~QString((QString *)&local_res20);
  return param_1;
}


/* [VA: 0x14038f360 | MOBILeditForensic.exe.c:569161] */
bool FUN_14038f360(undefined8 param_1)

{
  bool bVar1;
  longlong lVar2;
  QJsonValue *this;
  QTypedArrayData<> *local_res10 [3];
  QJsonObject local_38 [16];
  QString local_28 [32];
  
  lVar2 = FUN_14038db40();
  FUN_140395340(lVar2,local_38,param_1);
  local_res10[0] = QString::fromAscii_helper("possibleReboot",0xe);
  this = (QJsonValue *)QJsonObject::value(local_38,local_28);
  bVar1 = QJsonValue::toBool(this,true);
  QJsonValue::~QJsonValue((QJsonValue *)local_28);
  QString::~QString((QString *)local_res10);
  QJsonObject::~QJsonObject(local_38);
  return bVar1;
}


/* [VA: 0x14038f3f0 | MOBILeditForensic.exe.c:569184] */
bool FUN_14038f3f0(undefined8 param_1)

{
  bool bVar1;
  longlong lVar2;
  QJsonValue *this;
  QTypedArrayData<> *local_res10 [3];
  QJsonObject local_38 [16];
  QString local_28 [32];
  
  lVar2 = FUN_14038db40();
  FUN_140395340(lVar2,local_38,param_1);
  local_res10[0] = QString::fromAscii_helper("possibleBoot",0xc);
  this = (QJsonValue *)QJsonObject::value(local_38,local_28);
  bVar1 = QJsonValue::toBool(this,true);
  QJsonValue::~QJsonValue((QJsonValue *)local_28);
  QString::~QString((QString *)local_res10);
  QJsonObject::~QJsonObject(local_38);
  return bVar1;
}


/* [VA: 0x14038f480 | MOBILeditForensic.exe.c:569207] */
longlong FUN_14038f480(longlong *param_1)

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
      FUN_140394bf0(param_1,uVar3,0);
    }
  }
  lVar1 = *param_1;
  return lVar1 + -8 + *(longlong *)(lVar1 + 0x10) + (longlong)*(int *)(lVar1 + 4) * 8;
}


/* [VA: 0x14038f4e0 | MOBILeditForensic.exe.c:569230] */
undefined8 FUN_14038f4e0(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  undefined1 *puVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  int iVar6;
  longlong lVar7;
  undefined8 *puVar8;
  ULONGLONG UVar9;
  undefined8 uVar10;
  longlong *plVar11;
  ulonglong uVar12;
  undefined1 *puVar13;
  undefined8 ******ppppppuVar14;
  undefined8 *******pppppppuVar15;
  QTextStream *this;
  char *pcVar16;
  void *pvVar17;
  undefined8 unaff_RBX;
  longlong *plVar18;
  undefined8 *local_res8;
  QTypedArrayData<> *local_res10;
  undefined8 *local_res18;
  longlong local_res20;
  void *local_b8;
  longlong *plStack_b0;
  undefined8 local_a8;
  ulonglong uStack_a0;
  undefined8 ******local_98;
  longlong lStack_90;
  ulonglong local_88;
  ulonglong uStack_80;
  void *local_78 [3];
  ulonglong local_60;
  void *local_58 [3];
  ulonglong local_40;
  
  pppppppuVar15 = (undefined8 *******)0x0;
  plVar1 = (longlong *)(param_1 + 0x48);
  if (*plVar1 != 0) {
    return unaff_RBX;
  }
  lVar7 = FUN_140115500();
  local_res10 = QString::fromAscii_helper("UNL",3);
  puVar8 = FUN_140533060(lVar7,&local_b8,(QString *)&local_res10);
  uVar10 = *puVar8;
  uVar4 = puVar8[1];
  *puVar8 = 0;
  puVar8[1] = 0;
  *(undefined8 *)(param_1 + 0x18) = uVar10;
  plVar18 = *(longlong **)(param_1 + 0x20);
  *(undefined8 *)(param_1 + 0x20) = uVar4;
  if (plVar18 != (longlong *)0x0) {
    LOCK();
    plVar11 = plVar18 + 1;
    lVar7 = *plVar11;
    *(int *)plVar11 = (int)*plVar11 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar18)(plVar18);
      LOCK();
      piVar2 = (int *)((longlong)plVar18 + 0xc);
      iVar6 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar18 + 8))(plVar18);
      }
    }
  }
  plVar18 = plStack_b0;
  if (plStack_b0 != (longlong *)0x0) {
    LOCK();
    plVar11 = plStack_b0 + 1;
    lVar7 = *plVar11;
    *(int *)plVar11 = (int)*plVar11 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plStack_b0)(plStack_b0);
      LOCK();
      piVar2 = (int *)((longlong)plVar18 + 0xc);
      iVar6 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar18 + 8))(plVar18);
      }
    }
  }
  QString::~QString((QString *)&local_res10);
  lVar7 = *(longlong *)(param_1 + 0x18);
  if (lVar7 == 0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x1b1);
    QTextStream::operator<<((QTextStream *)*puVar8,"Cannot load package with unlocking");
    if (local_res10 == (QTypedArrayData<> *)0x0) {
      return unaff_RBX;
    }
    (*(code *)**(undefined8 **)local_res10)(local_res10,1);
    return unaff_RBX;
  }
  local_res10 = QString::fromAscii_helper("unlocking.db",0xc);
  FUN_14052f960(lVar7,&local_res8,(QString *)&local_res10);
  QString::~QString((QString *)&local_res10);
  if (local_res8 == (undefined8 *)0x0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x1b7);
    QTextStream::operator<<((QTextStream *)*puVar8,"Cannot load db from unlocking package");
  }
  else {
    UVar9 = GetTickCount64();
    FUN_140387a80(local_58,UVar9);
    local_a8 = 0xc;
    uStack_a0 = 0xf;
    local_b8 = (void *)0x74736566696e616d;
    plStack_b0 = (longlong *)0x5f62645f;
    FUN_140388140(local_78,(ulonglong)local_res8 & 0xff,&local_b8,local_58);
    plVar18 = (longlong *)(param_1 + 0x28);
    FUN_14030e920(plVar18,(longlong *)local_78);
    if (0xf < local_60) {
      pvVar17 = local_78[0];
      if ((0xfff < local_60 + 1) &&
         (pvVar17 = *(void **)((longlong)local_78[0] + -8),
         0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)pvVar17)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar17);
    }
    if (0xf < uStack_a0) {
      pvVar17 = local_b8;
      if ((0xfff < uStack_a0 + 1) &&
         (pvVar17 = *(void **)((longlong)local_b8 + -8),
         0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar17)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar17);
    }
    if (0xf < local_40) {
      pvVar17 = local_58[0];
      if ((0xfff < local_40 + 1) &&
         (pvVar17 = *(void **)((longlong)local_58[0] + -8),
         0x1f < (ulonglong)((longlong)local_58[0] + (-8 - (longlong)pvVar17)))) goto LAB_14038fa4e;
      thunk_FUN_140e3676c(pvVar17);
    }
    local_res20 = 0;
    lVar7 = FUN_14038dac0();
    local_res18 = local_res8;
    local_res8 = (undefined8 *)0x0;
    uVar10 = FUN_1405d7350(lVar7,plVar18,(longlong *)&local_res18,&local_res20);
    if ((int)uVar10 == 0) {
      lVar7 = FUN_14038dac0();
      plVar11 = (longlong *)FUN_1405d7df0(lVar7);
      local_98 = (undefined8 *******)0x0;
      lStack_90 = 0;
      local_88 = 0;
      uStack_80 = 0;
      uVar5 = plVar11[2];
      if (0xf < (ulonglong)plVar11[3]) {
        plVar11 = (longlong *)*plVar11;
      }
      if (0x7fffffffffffffff < uVar5) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      if (uVar5 < 0x10) {
        uStack_80 = 0xf;
        local_98 = (undefined8 ******)*plVar11;
        lStack_90 = plVar11[1];
        local_88 = uVar5;
      }
      else {
        uVar12 = uVar5 | 0xf;
        if (uVar12 < 0x8000000000000000) {
          if (uVar12 < 0x16) {
            uVar12 = 0x16;
          }
          puVar3 = (undefined1 *)(uVar12 + 1);
          if (puVar3 != (undefined1 *)0x0) {
            if ((undefined1 *)0xfff < puVar3) {
              puVar13 = (undefined1 *)(uVar12 + 0x28);
              if (puVar13 <= puVar3) {
                    // WARNING: Subroutine does not return
                FUN_1400eab20();
              }
              goto LAB_14038f8a9;
            }
            pppppppuVar15 = (undefined8 *******)FUN_140e361a4((size_t)puVar3);
          }
        }
        else {
          puVar13 = &DAT_8000000000000027;
          uVar12 = 0x7fffffffffffffff;
LAB_14038f8a9:
          ppppppuVar14 = (undefined8 ******)FUN_140e361a4((size_t)puVar13);
          if (ppppppuVar14 == (undefined8 ******)0x0) goto LAB_14038fa4e;
          pppppppuVar15 = (undefined8 *******)((longlong)ppppppuVar14 + 0x27U & 0xffffffffffffffe0);
          pppppppuVar15[-1] = ppppppuVar14;
        }
        local_98 = pppppppuVar15;
        local_88 = uVar5;
        uStack_80 = uVar12;
        memcpy(pppppppuVar15,plVar11,uVar5 + 1);
      }
      pppppppuVar15 = &local_98;
      if (0xf < uStack_80) {
        pppppppuVar15 = (undefined8 *******)local_98;
      }
      if (0xf < *(ulonglong *)(param_1 + 0x40)) {
        plVar18 = (longlong *)*plVar18;
      }
      iVar6 = sqlite3_open_v2(plVar18,plVar1,1,pppppppuVar15);
      if (iVar6 != 0) {
        if (*plVar1 == 0) {
          lVar7 = FUN_1400e1f80();
          puVar8 = FUN_140565240(lVar7,&local_res10,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                                 ,0x1ca);
          QTextStream::operator<<((QTextStream *)*puVar8,"Cannot open db with unlocking");
          if (local_res10 != (QTypedArrayData<> *)0x0) {
            (*(code *)**(undefined8 **)local_res10)(local_res10,1);
          }
        }
        else {
          lVar7 = FUN_1400e1f80();
          puVar8 = FUN_140565240(lVar7,&local_res10,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                                 ,0x1c6);
          this = QTextStream::operator<<((QTextStream *)*puVar8,"Cannot open db with unlocking: ");
          pcVar16 = (char *)sqlite3_errmsg(*plVar1);
          QTextStream::operator<<(this,pcVar16);
          if (local_res10 != (QTypedArrayData<> *)0x0) {
            (*(code *)**(undefined8 **)local_res10)(local_res10,1);
          }
          sqlite3_close(*plVar1);
          *plVar1 = 0;
        }
      }
      if (0xf < uStack_80) {
        pppppppuVar15 = (undefined8 *******)local_98;
        if ((0xfff < uStack_80 + 1) &&
           (pppppppuVar15 = (undefined8 *******)local_98[-1],
           0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pppppppuVar15)))) {
LAB_14038fa4e:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppppuVar15);
      }
      local_88 = 0;
      uStack_80 = 0xf;
      local_98 = (undefined8 ******)((ulonglong)local_98 & 0xffffffffffffff00);
      goto LAB_14038fa6b;
    }
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x1bf);
    QTextStream::operator<<((QTextStream *)*puVar8,"Cannot add db to virtual filesystem");
  }
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
LAB_14038fa6b:
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  return unaff_RBX;
}


/* [VA: 0x14038faa0 | MOBILeditForensic.exe.c:569510] */
QByteArray * FUN_14038faa0(longlong param_1,QByteArray *param_2,QString *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  longlong lVar6;
  QString *pQVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  undefined8 *local_res8;
  longlong local_40;
  longlong *local_38;
  QString local_30 [8];
  longlong local_28;
  longlong local_20;
  
  bVar4 = false;
  if (*(longlong *)(param_1 + 0x18) == 0) {
    QByteArray::QByteArray(param_2);
    return param_2;
  }
  bVar5 = FUN_14052da40(*(longlong *)(param_1 + 0x18),param_3);
  if (bVar5) {
    FUN_14052ea70(*(longlong *)(param_1 + 0x18),param_2,param_3);
    return param_2;
  }
  FUN_140394340(param_1,local_30,param_3);
  if ((*(int *)(local_20 + 4) != 0) && (*(int *)(local_28 + 4) != 0)) {
    lVar6 = FUN_140115500();
    FUN_140533060(lVar6,&local_40,(QString *)&local_20);
    if (local_40 == 0) {
LAB_14038fb7b:
      bVar5 = false;
    }
    else {
      pQVar7 = (QString *)FUN_14052fb00(local_40,&local_res8);
      bVar4 = true;
      bVar5 = operator<(pQVar7,(QString *)&local_28);
      if ((bVar5) || (bVar5 = FUN_14052da40(local_40,local_30), !bVar5)) goto LAB_14038fb7b;
      bVar5 = true;
    }
    if (bVar4) {
      QString::~QString((QString *)&local_res8);
    }
    if (bVar5) {
      FUN_14052ea70(local_40,param_2,local_30);
      if (local_38 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_38 + 1;
        lVar6 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)*local_38)(local_38);
          LOCK();
          piVar2 = (int *)((longlong)local_38 + 0xc);
          iVar3 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*local_38 + 8))(local_38);
          }
        }
      }
      goto LAB_14038fc9d;
    }
    if (local_38 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_38 + 1;
      lVar6 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar6 == 1) {
        (**(code **)*local_38)(local_38);
        LOCK();
        piVar2 = (int *)((longlong)local_38 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_38 + 8))(local_38);
        }
      }
    }
  }
  lVar6 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar6,&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                         ,0x36f);
  pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Trying to access invalid package ");
  pQVar9 = QTextStream::operator<<(pQVar9,(QString *)&local_20);
  pQVar9 = QTextStream::operator<<(pQVar9,", ");
  QTextStream::operator<<(pQVar9,(QString *)&local_28);
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  QByteArray::QByteArray(param_2);
LAB_14038fc9d:
  QString::~QString((QString *)&local_20);
  QString::~QString((QString *)&local_28);
  QString::~QString(local_30);
  return param_2;
}


/* [VA: 0x14038fce0 | MOBILeditForensic.exe.c:569619] */
QVariant * FUN_14038fce0(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QJsonValue *this;
  undefined8 uVar6;
  QByteArray *pQVar7;
  QString local_res20 [8];
  QTypedArrayData<> *local_50;
  longlong local_48;
  longlong lStack_40;
  QJsonObject local_38 [16];
  QString local_28 [32];
  
  lVar5 = FUN_14038db40();
  FUN_140395340(lVar5,local_38,param_2);
  local_50 = QString::fromAscii_helper("path",4);
  this = (QJsonValue *)QJsonObject::value(local_38,local_28);
  QJsonValue::toString(this);
  QJsonValue::~QJsonValue((QJsonValue *)local_28);
  QString::~QString((QString *)&local_50);
  lVar5 = FUN_14038db40();
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_48 = *param_3;
  lStack_40 = param_3[1];
  uVar6 = FUN_140389670(lVar5,local_res20,&local_48);
  if ((char)uVar6 == '\0') {
    QVariant::QVariant(param_1);
  }
  else {
    lVar5 = FUN_14038db40();
    pQVar7 = FUN_14038faa0(lVar5,(QByteArray *)&local_48,local_res20);
    QVariant::QVariant(param_1,pQVar7);
    QByteArray::~QByteArray((QByteArray *)&local_48);
  }
  QString::~QString(local_res20);
  QJsonObject::~QJsonObject(local_38);
  plVar4 = (longlong *)param_3[1];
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
  return param_1;
}


/* [VA: 0x14038fe60 | MOBILeditForensic.exe.c:569689] */
QVariant * FUN_14038fe60(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  QMapDataBase *pQVar3;
  QObject *pQVar4;
  longlong lVar5;
  QMapDataBase *pQVar6;
  bool bVar7;
  int iVar8;
  longlong lVar9;
  QJsonObject *pQVar10;
  undefined8 uVar11;
  longlong *plVar12;
  undefined8 *puVar13;
  QByteArray *pQVar14;
  QString *pQVar15;
  QString *pQVar16;
  QCoreApplication *this;
  QThread *pQVar17;
  QThread *pQVar18;
  QTypedArrayData<> *local_res20;
  QTypedArrayData<> *local_218;
  QByteArray local_210 [8];
  QMapDataBase *local_208;
  QJsonObject local_200 [16];
  QMapDataBase *local_1f0;
  QString *local_1e8;
  QTypedArrayData<> *local_1e0;
  QByteArray *local_1d8;
  longlong lStack_1d0;
  undefined8 local_1c8;
  ulonglong local_1c0;
  longlong local_1b8;
  longlong *local_1b0;
  longlong local_1a8;
  longlong *local_1a0;
  QByteArray local_198 [32];
  longlong local_178 [20];
  undefined8 local_d8 [22];
  
  QJsonObject::QJsonObject(local_200);
  local_1f0 = (QMapDataBase *)shared_null_exref;
  lVar9 = FUN_14038db40();
  pQVar10 = FUN_140395340(lVar9,(QJsonObject *)&local_1d8,param_2);
  QJsonObject::operator=(local_200,pQVar10);
  QJsonObject::~QJsonObject((QJsonObject *)&local_1d8);
  lVar9 = FUN_14038db40();
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_1d8 = (QByteArray *)*param_3;
  lStack_1d0 = param_3[1];
  uVar11 = FUN_140389cf0(lVar9,local_200,(longlong *)&local_1d8);
  if ((char)uVar11 == '\0') {
    QVariant::QVariant(param_1);
    if (*(int *)local_1f0 != 0) {
      if (*(int *)local_1f0 == -1) goto LAB_140390587;
      LOCK();
      *(int *)local_1f0 = *(int *)local_1f0 + -1;
      UNLOCK();
      if (*(int *)local_1f0 != 0) goto LAB_140390587;
    }
    FUN_14038a7e0(local_1f0);
    goto LAB_140390587;
  }
  lVar9 = FUN_14038db40();
  plVar12 = FUN_14038ca70(lVar9,(longlong *)&local_208,local_200);
  pQVar6 = local_1f0;
  pQVar3 = (QMapDataBase *)*plVar12;
  *plVar12 = (longlong)shared_null_exref;
  if (*(int *)local_1f0 == 0) {
LAB_14038ff98:
    local_1f0 = pQVar3;
    FUN_14038a7e0(pQVar6);
    pQVar3 = local_1f0;
  }
  else if (*(int *)local_1f0 != -1) {
    LOCK();
    *(int *)local_1f0 = *(int *)local_1f0 + -1;
    UNLOCK();
    if (*(int *)local_1f0 == 0) goto LAB_14038ff98;
  }
  local_1f0 = pQVar3;
  if (*(int *)local_208 == 0) {
LAB_14038ffb9:
    FUN_14038a7e0(local_208);
  }
  else if (*(int *)local_208 != -1) {
    LOCK();
    *(int *)local_208 = *(int *)local_208 + -1;
    UNLOCK();
    if (*(int *)local_208 == 0) goto LAB_14038ffb9;
  }
  lVar9 = FUN_140115500();
  local_res20 = QString::fromAscii_helper("EXN",3);
  FUN_140533060(lVar9,&local_1b8,(QString *)&local_res20);
  QString::~QString((QString *)&local_res20);
  lVar9 = FUN_140115500();
  local_218 = QString::fromAscii_helper("UNL",3);
  FUN_140533060(lVar9,&local_1a8,(QString *)&local_218);
  QString::~QString((QString *)&local_218);
  if ((local_1b8 == 0) || (local_1a8 == 0)) {
    QObject::tr((char *)&local_208,"Exynos package is required to continue.",0);
    lVar9 = *param_3;
    if (lVar9 == 0) {
      this = QCoreApplication::instance();
      pQVar17 = QObject::thread((QObject *)this);
      pQVar18 = QThread::currentThread();
      if (pQVar18 == pQVar17) {
        local_1e8 = (QString *)&local_res20;
        local_res20 = QString::fromAscii_helper((char *)&PTR_143021428,0);
        local_218 = (QTypedArrayData<> *)local_210;
        pQVar15 = (QString *)QString::QString((QString *)local_210,(QString *)&local_208);
        local_1d8 = local_198;
        pQVar16 = (QString *)QObject::tr((char *)local_198,"Missing package",0);
        lVar9 = FUN_14038ba10();
        FUN_14095f130(lVar9,pQVar16,pQVar15,(QString *)&local_res20);
      }
    }
    else {
      plVar12 = (longlong *)QUuid::QUuid((QUuid *)local_198);
      pQVar14 = (QByteArray *)*plVar12;
      lVar5 = plVar12[1];
      pQVar15 = (QString *)QString::QString((QString *)&local_res20,(QString *)&local_208);
      pQVar4 = *(QObject **)(lVar9 + 0x30);
      local_1e8 = pQVar15;
      pQVar16 = (QString *)QString::QString((QString *)local_210,pQVar15);
      local_1d8 = pQVar14;
      lStack_1d0 = lVar5;
      FUN_1405903e0(pQVar4,pQVar16,2,&local_1d8);
      QString::~QString(pQVar15);
    }
    QVariant::QVariant(param_1);
    QString::~QString((QString *)&local_208);
    if (local_1a0 != (longlong *)0x0) {
      LOCK();
      plVar12 = local_1a0 + 1;
      lVar9 = *plVar12;
      *(int *)plVar12 = (int)*plVar12 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_1a0)(local_1a0);
        LOCK();
        piVar1 = (int *)((longlong)local_1a0 + 0xc);
        iVar8 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar8 == 1) {
          (**(code **)(*local_1a0 + 8))(local_1a0);
        }
      }
    }
    if (local_1b0 != (longlong *)0x0) {
      LOCK();
      plVar12 = local_1b0 + 1;
      lVar9 = *plVar12;
      *(int *)plVar12 = (int)*plVar12 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_1b0)(local_1b0);
        LOCK();
        piVar1 = (int *)((longlong)local_1b0 + 0xc);
        iVar8 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar8 == 1) {
          (**(code **)(*local_1b0 + 8))(local_1b0);
        }
      }
    }
    if (*(int *)local_1f0 != 0) {
      if (*(int *)local_1f0 == -1) goto LAB_140390587;
      LOCK();
      *(int *)local_1f0 = *(int *)local_1f0 + -1;
      UNLOCK();
      if (*(int *)local_1f0 != 0) goto LAB_140390587;
    }
    FUN_14038a7e0(local_1f0);
    goto LAB_140390587;
  }
  local_1e0 = QString::fromAscii_helper("ramdisks/",9);
  FUN_14052d7f0(local_1b8,local_178);
  puVar13 = FUN_14052e710(local_1b8,local_d8);
  bVar7 = FUN_1403633c0((longlong)local_178,puVar13);
  if (bVar7) {
    do {
      plVar12 = FUN_140363690(local_178);
      plVar12 = FUN_14036c980((longlong)plVar12,&local_218);
      FUN_1403603b0(plVar12,(short *)&local_1d8,0x2f);
      QString::fromStdWString((basic_string<> *)&local_res20);
      if (7 < local_1c0) {
        pQVar14 = local_1d8;
        if ((0xfff < local_1c0 * 2 + 2) &&
           (pQVar14 = *(QByteArray **)(local_1d8 + -8),
           (QByteArray *)0x1f < local_1d8 + (-8 - (longlong)pQVar14))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pQVar14);
      }
      local_1c8 = 0;
      local_1c0 = 7;
      local_1d8 = (QByteArray *)((ulonglong)local_1d8 & 0xffffffffffff0000);
      FUN_14035f140(&local_218);
      bVar7 = QString::startsWith((QString *)&local_res20,(QString *)&local_1e0,1);
      if (bVar7) {
        pQVar14 = FUN_14052ea70(local_1b8,local_198,(QString *)&local_res20);
        pQVar15 = (QString *)
                  QString::mid((QString *)&local_res20,(int)&local_208,*(int *)(local_1e0 + 4));
        FUN_14038d980((longlong *)&local_1f0,&local_1e8,pQVar15,pQVar14);
        QString::~QString((QString *)&local_208);
        QByteArray::~QByteArray(local_198);
      }
      QString::~QString((QString *)&local_res20);
      FUN_140363930(local_178);
      puVar13 = FUN_14052e710(local_1b8,local_d8);
      bVar7 = FUN_1403633c0((longlong)local_178,puVar13);
    } while (bVar7);
  }
  FUN_140362ad0((longlong)local_178);
  lVar9 = local_1a8;
  local_218 = QString::fromAscii_helper("obexserver/obexserver-pie-arm",0x1d);
  pQVar14 = FUN_14052ea70(lVar9,local_210,(QString *)&local_218);
  local_res20 = QString::fromAscii_helper("obexserver32",0xc);
  FUN_14038d980((longlong *)&local_1f0,&local_1e8,(QString *)&local_res20,pQVar14);
  QString::~QString((QString *)&local_res20);
  QByteArray::~QByteArray(local_210);
  QString::~QString((QString *)&local_218);
  local_218 = QString::fromAscii_helper("obexserver/obexserver-arm-64",0x1c);
  pQVar14 = FUN_14052ea70(local_1a8,local_210,(QString *)&local_218);
  local_res20 = QString::fromAscii_helper("obexserver64",0xc);
  FUN_14038d980((longlong *)&local_1f0,&local_1e8,(QString *)&local_res20,pQVar14);
  QString::~QString((QString *)&local_res20);
  QByteArray::~QByteArray(local_210);
  QString::~QString((QString *)&local_218);
  iVar8 = FUN_140394610();
  QVariant::QVariant(param_1,iVar8,local_200,0);
  QString::~QString((QString *)&local_1e0);
  if (local_1a0 != (longlong *)0x0) {
    LOCK();
    plVar12 = local_1a0 + 1;
    lVar9 = *plVar12;
    *(int *)plVar12 = (int)*plVar12 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (**(code **)*local_1a0)(local_1a0);
      LOCK();
      piVar1 = (int *)((longlong)local_1a0 + 0xc);
      iVar8 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar8 == 1) {
        (**(code **)(*local_1a0 + 8))(local_1a0);
      }
    }
  }
  if (local_1b0 != (longlong *)0x0) {
    LOCK();
    plVar12 = local_1b0 + 1;
    lVar9 = *plVar12;
    *(int *)plVar12 = (int)*plVar12 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (**(code **)*local_1b0)(local_1b0);
      LOCK();
      piVar1 = (int *)((longlong)local_1b0 + 0xc);
      iVar8 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar8 == 1) {
        (**(code **)(*local_1b0 + 8))(local_1b0);
      }
    }
  }
  if (*(int *)local_1f0 != 0) {
    if (*(int *)local_1f0 == -1) goto LAB_140390587;
    LOCK();
    *(int *)local_1f0 = *(int *)local_1f0 + -1;
    UNLOCK();
    if (*(int *)local_1f0 != 0) goto LAB_140390587;
  }
  FUN_14038a7e0(local_1f0);
LAB_140390587:
  QJsonObject::~QJsonObject(local_200);
  plVar12 = (longlong *)param_3[1];
  if (plVar12 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar12 + 1;
    lVar9 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (**(code **)*plVar12)(plVar12);
      LOCK();
      piVar1 = (int *)((longlong)plVar12 + 0xc);
      iVar8 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar8 == 1) {
        (**(code **)(*plVar12 + 8))(plVar12);
      }
    }
  }
  return param_1;
}


/* [VA: 0x1403905f0 | MOBILeditForensic.exe.c:570002] */
QVariant * FUN_1403905f0(QVariant *param_1,undefined8 param_2)

{
  int iVar1;
  QVariant QVar2;
  longlong lVar3;
  QJsonValue *pQVar4;
  QObject *pQVar5;
  QString *pQVar6;
  undefined8 *puVar7;
  QTextStream *this;
  QArrayData *pQVar8;
  QArrayData *pQVar9;
  QArrayData *pQVar10;
  QTypedArrayData<> *local_res18;
  QArrayData *local_res20;
  longlong local_d8;
  QTypedArrayData<> *local_d0;
  QTypedArrayData<> *local_c8 [2];
  QString local_b8 [8];
  QString local_b0 [8];
  undefined8 *local_a8;
  undefined8 *local_a0 [2];
  QString local_90 [24];
  QObject *local_78;
  undefined *local_70;
  undefined1 local_68;
  undefined8 *local_60;
  undefined1 local_58;
  QString local_50 [24];
  
  lVar3 = FUN_14038db40();
  FUN_14038d320(lVar3,(longlong *)&local_res20,param_2);
  if (1 < *(uint *)local_res20) {
    if ((*(uint *)(local_res20 + 8) & 0x7fffffff) == 0) {
      local_res20 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394ab0((longlong *)&local_res20,*(uint *)(local_res20 + 8) & 0x7fffffff,0);
    }
  }
  pQVar9 = local_res20 + *(longlong *)(local_res20 + 0x10);
  if (1 < *(uint *)local_res20) {
    if ((*(uint *)(local_res20 + 8) & 0x7fffffff) == 0) {
      local_res20 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394ab0((longlong *)&local_res20,*(uint *)(local_res20 + 8) & 0x7fffffff,0);
    }
  }
  pQVar8 = local_res20 +
           *(longlong *)(local_res20 + 0x10) + (longlong)(int)*(uint *)(local_res20 + 4) * 0x18;
  if (pQVar9 != pQVar8) {
    pQVar9 = pQVar9 + 8;
    do {
      if (*(int *)(pQVar9 + -8) == 0x13) {
        local_res18 = QString::fromAscii_helper("possibleBoot",0xc);
        pQVar4 = (QJsonValue *)QJsonObject::value((QJsonObject *)pQVar9,local_90);
        QVar2 = (QVariant)QJsonValue::toBool(pQVar4,true);
        QJsonValue::~QJsonValue((QJsonValue *)local_90);
        QString::~QString((QString *)&local_res18);
        if (DAT_143665a70 == (QObject *)0x0) {
          local_70 = &DAT_143665a78;
          local_68 = 1;
          EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665a78);
          if (DAT_143665a70 == (QObject *)0x0) {
            local_78 = (QObject *)FUN_140e361a4(0x50);
            pQVar5 = (QObject *)0x0;
            if (local_78 != (QObject *)0x0) {
              pQVar5 = FUN_1403883b0(local_78);
            }
            DAT_143665aa0 = 1;
            DAT_143665a70 = pQVar5;
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665a78);
        }
        pQVar5 = DAT_143665a70;
        local_d0 = QString::fromAscii_helper("twrp",4);
        pQVar4 = (QJsonValue *)QJsonObject::value((QJsonObject *)pQVar9,local_90);
        pQVar6 = (QString *)QJsonValue::toString(pQVar4);
        FUN_14038faa0((longlong)pQVar5,(QByteArray *)&local_d8,pQVar6);
        QString::~QString(local_b8);
        QJsonValue::~QJsonValue((QJsonValue *)local_90);
        QString::~QString((QString *)&local_d0);
        if (*(int *)(local_d8 + 4) != 0) {
          QVariant::QVariant((QVariant *)local_a0,(QByteArray *)&local_d8);
          QVariant::QVariant(param_1,(QVariant *)local_a0);
          param_1[0x10] = QVar2;
          QVariant::~QVariant((QVariant *)local_a0);
          QByteArray::~QByteArray((QByteArray *)&local_d8);
          pQVar9 = local_res20;
          if (*(int *)local_res20 != 0) {
            if (*(int *)local_res20 == -1) {
              return param_1;
            }
            LOCK();
            iVar1 = *(int *)local_res20;
            *(int *)local_res20 = *(int *)local_res20 + -1;
            UNLOCK();
            if (iVar1 != 1) {
              return param_1;
            }
          }
          pQVar10 = local_res20 +
                    *(longlong *)(local_res20 + 0x10) + (longlong)*(int *)(local_res20 + 4) * 0x18;
          for (pQVar8 = local_res20 + *(longlong *)(local_res20 + 0x10); pQVar8 != pQVar10;
              pQVar8 = pQVar8 + 0x18) {
            QJsonObject::~QJsonObject((QJsonObject *)(pQVar8 + 8));
          }
          QArrayData::deallocate(pQVar9,0x18,8);
          return param_1;
        }
        if (DAT_143676a10 == (undefined8 *)0x0) {
          local_60 = &DAT_143676a68;
          local_58 = 1;
          EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
          if (DAT_143676a10 == (undefined8 *)0x0) {
            local_a0[0] = (undefined8 *)FUN_140e361a4(0x58);
            puVar7 = (undefined8 *)0x0;
            if (local_a0[0] != (undefined8 *)0x0) {
              puVar7 = FUN_1405643d0(local_a0[0]);
            }
            DAT_143676a90 = 1;
            DAT_143676a10 = puVar7;
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        }
        puVar7 = FUN_140565240((longlong)DAT_143676a10,&local_a8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                               ,299);
        this = QTextStream::operator<<((QTextStream *)*puVar7,"Cannot load data from package: ");
        local_c8[0] = QString::fromAscii_helper("twrp",4);
        pQVar4 = (QJsonValue *)QJsonObject::value((QJsonObject *)pQVar9,local_50);
        pQVar6 = (QString *)QJsonValue::toString(pQVar4);
        QTextStream::operator<<(this,pQVar6);
        QString::~QString(local_b0);
        QJsonValue::~QJsonValue((QJsonValue *)local_50);
        QString::~QString((QString *)local_c8);
        if (local_a8 != (undefined8 *)0x0) {
          (**(code **)*local_a8)(local_a8,1);
        }
        QByteArray::~QByteArray((QByteArray *)&local_d8);
      }
      pQVar10 = pQVar9 + 0x10;
      pQVar9 = (QArrayData *)(pQVar9 + 0x18);
    } while (pQVar10 != pQVar8);
  }
  pQVar9 = local_res20;
  if (*(int *)local_res20 != 0) {
    if (*(int *)local_res20 == -1) goto LAB_1403909aa;
    LOCK();
    iVar1 = *(int *)local_res20;
    *(int *)local_res20 = *(int *)local_res20 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1403909aa;
  }
  pQVar10 = local_res20 +
            *(longlong *)(local_res20 + 0x10) + (longlong)*(int *)(local_res20 + 4) * 0x18;
  for (pQVar8 = local_res20 + *(longlong *)(local_res20 + 0x10); pQVar8 != pQVar10;
      pQVar8 = pQVar8 + 0x18) {
    QJsonObject::~QJsonObject((QJsonObject *)(pQVar8 + 8));
  }
  QArrayData::deallocate(pQVar9,0x18,8);
LAB_1403909aa:
  QVariant::QVariant(param_1);
  param_1[0x10] = (QVariant)0x0;
  return param_1;
}


/* [VA: 0x140390a80 | MOBILeditForensic.exe.c:570173] */
QVariant *
FUN_140390a80(QVariant *param_1,QJsonObject *param_2,undefined8 param_3,longlong *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  QJsonValue *this;
  longlong lVar5;
  undefined8 uVar6;
  QByteArray *pQVar7;
  longlong local_40;
  longlong local_38;
  longlong lStack_30;
  QString local_28 [32];
  
  this = (QJsonValue *)QJsonObject::value(param_2,local_28);
  QJsonValue::toString(this);
  QJsonValue::~QJsonValue((QJsonValue *)local_28);
  if (*(int *)(local_40 + 4) != 0) {
    lVar5 = FUN_14038db40();
    if (param_4[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_4[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_38 = *param_4;
    lStack_30 = param_4[1];
    uVar6 = FUN_140389670(lVar5,(QString *)&local_40,&local_38);
    if ((char)uVar6 != '\0') {
      lVar5 = FUN_14038db40();
      pQVar7 = FUN_14038faa0(lVar5,(QByteArray *)&local_38,(QString *)&local_40);
      QVariant::QVariant(param_1,pQVar7);
      QByteArray::~QByteArray((QByteArray *)&local_38);
      QString::~QString((QString *)&local_40);
      FUN_140103bf0((longlong)param_4);
      return param_1;
    }
  }
  QVariant::QVariant(param_1);
  QString::~QString((QString *)&local_40);
  plVar4 = (longlong *)param_4[1];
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
  return param_1;
}


/* [VA: 0x140390bd0 | MOBILeditForensic.exe.c:570240] */
QVariant *
FUN_140390bd0(QVariant *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
             longlong *param_5)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  bool bVar5;
  longlong lVar6;
  QVariant *pQVar7;
  longlong local_50;
  longlong lStack_48;
  QJsonObject local_40 [16];
  QVariant local_30 [24];
  
  QVariant::QVariant(param_1);
  QVariant::QVariant(param_1 + 0x10);
  lVar6 = FUN_14038db40();
  FUN_140395340(lVar6,local_40,param_4);
  if (param_5[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_5[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_50 = *param_5;
  lStack_48 = param_5[1];
  pQVar7 = FUN_140390a80(local_30,local_40,param_2,&local_50);
  QVariant::operator=(param_1,pQVar7);
  QVariant::~QVariant(local_30);
  bVar5 = QVariant::isNull(param_1);
  if (!bVar5) {
    if (param_5[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_5[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_50 = *param_5;
    lStack_48 = param_5[1];
    pQVar7 = FUN_140390a80(local_30,local_40,param_3,&local_50);
    QVariant::operator=(param_1 + 0x10,pQVar7);
    QVariant::~QVariant(local_30);
  }
  QJsonObject::~QJsonObject(local_40);
  plVar4 = (longlong *)param_5[1];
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
  return param_1;
}


/* [VA: 0x140390d50 | MOBILeditForensic.exe.c:570311] */
QVariant * FUN_140390d50(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  longlong *plVar3;
  QArrayData *pQVar4;
  int iVar5;
  longlong lVar6;
  QJsonValue *pQVar7;
  QJsonObject *pQVar8;
  undefined8 uVar9;
  QByteArray *pQVar10;
  QArrayData *pQVar11;
  QArrayData *pQVar12;
  QArrayData *pQVar13;
  QArrayData *local_res20;
  longlong local_b8;
  longlong lStack_b0;
  longlong local_a8;
  QTypedArrayData<> *local_a0;
  QTypedArrayData<> *local_98;
  QJsonObject local_90 [16];
  longlong *local_80 [3];
  QString local_68 [24];
  QJsonObject local_50 [24];
  
  lVar6 = FUN_14038db40();
  FUN_140395340(lVar6,local_90,param_2);
  local_res20 = QArrayData::sharedNull();
  local_80[0] = &local_b8;
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_b8 = *param_3;
  lStack_b0 = param_3[1];
  local_a0 = QString::fromAscii_helper("actions",7);
  pQVar7 = (QJsonValue *)QJsonObject::value(local_90,local_68);
  pQVar8 = (QJsonObject *)QJsonValue::toObject(pQVar7);
  local_98 = QString::fromAscii_helper("switchToDeviceFastboot",0x16);
  uVar9 = FUN_1403935d0(&local_98,pQVar8,(longlong *)&local_res20,&local_b8);
  QString::~QString((QString *)&local_98);
  QJsonObject::~QJsonObject(local_50);
  QJsonValue::~QJsonValue((QJsonValue *)local_68);
  QString::~QString((QString *)&local_a0);
  if ((char)uVar9 == '\0') {
    QVariant::QVariant(param_1);
    QVariant::QVariant(param_1 + 0x10);
    pQVar13 = local_res20;
    if (*(int *)local_res20 != 0) {
      if (*(int *)local_res20 == -1) goto LAB_14039113e;
      LOCK();
      iVar5 = *(int *)local_res20;
      *(int *)local_res20 = *(int *)local_res20 + -1;
      UNLOCK();
      if (iVar5 != 1) goto LAB_14039113e;
    }
    pQVar11 = local_res20 +
              *(longlong *)(local_res20 + 0x10) + (longlong)*(int *)(local_res20 + 4) * 8;
    pQVar12 = local_res20 + *(longlong *)(local_res20 + 0x10);
joined_r0x000140390eb1:
    pQVar4 = pQVar12;
    if (pQVar4 != pQVar11) {
      pQVar12 = pQVar4 + 8;
      piVar1 = *(int **)pQVar4;
      if (*piVar1 != 0) goto code_r0x000140390ed0;
      goto LAB_140390edf;
    }
LAB_14039112c:
    QArrayData::deallocate(pQVar13,8,8);
  }
  else {
    local_a0 = QString::fromAscii_helper("recovery",8);
    pQVar7 = (QJsonValue *)QJsonObject::value(local_90,local_68);
    QJsonValue::toString(pQVar7);
    QJsonValue::~QJsonValue((QJsonValue *)local_68);
    QString::~QString((QString *)&local_a0);
    if (*(int *)(local_a8 + 4) != 0) {
      lVar6 = FUN_14038db40();
      if (param_3[1] != 0) {
        LOCK();
        piVar1 = (int *)(param_3[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_b8 = *param_3;
      lStack_b0 = param_3[1];
      uVar9 = FUN_140389670(lVar6,(QString *)&local_a8,&local_b8);
      if ((char)uVar9 != '\0') {
        iVar5 = FUN_140394680();
        QVariant::QVariant((QVariant *)local_80,iVar5,&local_res20,0);
        lVar6 = FUN_14038db40();
        pQVar10 = FUN_14038faa0(lVar6,(QByteArray *)&local_98,(QString *)&local_a8);
        QVariant::QVariant((QVariant *)&local_b8,pQVar10);
        QVariant::QVariant(param_1,(QVariant *)local_80);
        QVariant::QVariant(param_1 + 0x10,(QVariant *)&local_b8);
        QVariant::~QVariant((QVariant *)&local_b8);
        QByteArray::~QByteArray((QByteArray *)&local_98);
        QVariant::~QVariant((QVariant *)local_80);
        QString::~QString((QString *)&local_a8);
        pQVar13 = local_res20;
        if (*(int *)local_res20 != 0) {
          if (*(int *)local_res20 == -1) goto LAB_14039108e;
          LOCK();
          iVar5 = *(int *)local_res20;
          *(int *)local_res20 = *(int *)local_res20 + -1;
          UNLOCK();
          if (iVar5 != 1) goto LAB_14039108e;
        }
        pQVar11 = local_res20 +
                  *(longlong *)(local_res20 + 0x10) + (longlong)*(int *)(local_res20 + 4) * 8;
        pQVar12 = local_res20 + *(longlong *)(local_res20 + 0x10);
joined_r0x00014039107a:
        pQVar4 = pQVar12;
        if (pQVar4 != pQVar11) {
          pQVar12 = pQVar4 + 8;
          piVar1 = *(int **)pQVar4;
          if (*piVar1 != 0) goto code_r0x000140391060;
          goto LAB_14039106f;
        }
        QArrayData::deallocate(pQVar13,8,8);
LAB_14039108e:
        QJsonObject::~QJsonObject(local_90);
        FUN_140103bf0((longlong)param_3);
        return param_1;
      }
    }
    QVariant::QVariant(param_1);
    QVariant::QVariant(param_1 + 0x10);
    QString::~QString((QString *)&local_a8);
    pQVar13 = local_res20;
    if (*(int *)local_res20 == 0) {
LAB_1403910e3:
      pQVar11 = local_res20 +
                *(longlong *)(local_res20 + 0x10) + (longlong)*(int *)(local_res20 + 4) * 8;
      pQVar12 = local_res20 + *(longlong *)(local_res20 + 0x10);
joined_r0x0001403910fd:
      pQVar4 = pQVar12;
      if (pQVar4 != pQVar11) {
        pQVar12 = pQVar4 + 8;
        piVar1 = *(int **)pQVar4;
        if (*piVar1 != 0) goto code_r0x000140391110;
        goto LAB_14039111f;
      }
      goto LAB_14039112c;
    }
    if (*(int *)local_res20 != -1) {
      LOCK();
      iVar5 = *(int *)local_res20;
      *(int *)local_res20 = *(int *)local_res20 + -1;
      UNLOCK();
      if (iVar5 == 1) goto LAB_1403910e3;
    }
  }
LAB_14039113e:
  QJsonObject::~QJsonObject(local_90);
  plVar3 = (longlong *)param_3[1];
  if (plVar3 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar3 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar3)(plVar3);
      LOCK();
      piVar1 = (int *)((longlong)plVar3 + 0xc);
      iVar5 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar3 + 8))(plVar3);
      }
    }
  }
  return param_1;
code_r0x000140391060:
  if (*piVar1 != -1) {
    LOCK();
    iVar5 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar5 == 1) {
LAB_14039106f:
      FUN_14038ad20(pQVar4,*(QArrayData **)pQVar4);
    }
  }
  goto joined_r0x00014039107a;
code_r0x000140391110:
  if (*piVar1 != -1) {
    LOCK();
    iVar5 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar5 == 1) {
LAB_14039111f:
      FUN_14038ad20(pQVar4,*(QArrayData **)pQVar4);
    }
  }
  goto joined_r0x0001403910fd;
code_r0x000140390ed0:
  if (*piVar1 != -1) {
    LOCK();
    iVar5 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar5 == 1) {
LAB_140390edf:
      FUN_14038ad20(pQVar4,*(QArrayData **)pQVar4);
    }
  }
  goto joined_r0x000140390eb1;
}


/* [VA: 0x140391190 | MOBILeditForensic.exe.c:570530] */
QVariant * FUN_140391190(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  longlong *plVar3;
  QArrayData *pQVar4;
  int iVar5;
  longlong lVar6;
  QJsonValue *this;
  QJsonObject *pQVar7;
  undefined8 uVar8;
  QArrayData *pQVar9;
  QArrayData *pQVar10;
  QArrayData *pQVar11;
  QArrayData *local_res20;
  QTypedArrayData<> *local_98;
  QTypedArrayData<> *local_90;
  longlong local_88;
  longlong lStack_80;
  QJsonObject local_70 [16];
  longlong *local_60;
  QJsonObject local_58 [16];
  QString local_48 [32];
  
  lVar6 = FUN_14038db40();
  FUN_140395340(lVar6,local_70,param_2);
  local_res20 = QArrayData::sharedNull();
  local_60 = &local_88;
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_88 = *param_3;
  lStack_80 = param_3[1];
  local_90 = QString::fromAscii_helper("actions",7);
  this = (QJsonValue *)QJsonObject::value(local_70,local_48);
  pQVar7 = (QJsonObject *)QJsonValue::toObject(this);
  local_98 = QString::fromAscii_helper("switchToDeviceFastboot",0x16);
  uVar8 = FUN_1403935d0(&local_98,pQVar7,(longlong *)&local_res20,&local_88);
  QString::~QString((QString *)&local_98);
  QJsonObject::~QJsonObject(local_58);
  QJsonValue::~QJsonValue((QJsonValue *)local_48);
  QString::~QString((QString *)&local_90);
  if ((char)uVar8 != '\0') {
    iVar5 = FUN_140394680();
    QVariant::QVariant(param_1,iVar5,&local_res20,0);
    pQVar11 = local_res20;
    if (*(int *)local_res20 == 0) {
LAB_140391354:
      pQVar10 = local_res20 +
                *(longlong *)(local_res20 + 0x10) + (longlong)*(int *)(local_res20 + 4) * 8;
      pQVar9 = local_res20 + *(longlong *)(local_res20 + 0x10);
joined_r0x00014039136e:
      pQVar4 = pQVar9;
      if (pQVar4 != pQVar10) {
        pQVar9 = pQVar4 + 8;
        piVar1 = *(int **)pQVar4;
        if (*piVar1 != 0) goto code_r0x000140391380;
        goto LAB_14039138f;
      }
      goto LAB_14039139c;
    }
    if (*(int *)local_res20 != -1) {
      LOCK();
      iVar5 = *(int *)local_res20;
      *(int *)local_res20 = *(int *)local_res20 + -1;
      UNLOCK();
      if (iVar5 == 1) goto LAB_140391354;
    }
    goto LAB_1403913ae;
  }
  QVariant::QVariant(param_1);
  pQVar11 = local_res20;
  if (*(int *)local_res20 != 0) {
    if (*(int *)local_res20 == -1) goto LAB_1403913ae;
    LOCK();
    iVar5 = *(int *)local_res20;
    *(int *)local_res20 = *(int *)local_res20 + -1;
    UNLOCK();
    if (iVar5 != 1) goto LAB_1403913ae;
  }
  pQVar10 = local_res20 +
            *(longlong *)(local_res20 + 0x10) + (longlong)*(int *)(local_res20 + 4) * 8;
  pQVar9 = local_res20 + *(longlong *)(local_res20 + 0x10);
joined_r0x0001403912e9:
  pQVar4 = pQVar9;
  if (pQVar4 != pQVar10) {
    pQVar9 = pQVar4 + 8;
    piVar1 = *(int **)pQVar4;
    if (*piVar1 != 0) goto code_r0x000140391300;
    goto LAB_14039130f;
  }
LAB_14039139c:
  QArrayData::deallocate(pQVar11,8,8);
LAB_1403913ae:
  QJsonObject::~QJsonObject(local_70);
  plVar3 = (longlong *)param_3[1];
  if (plVar3 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar3 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar3)(plVar3);
      LOCK();
      piVar1 = (int *)((longlong)plVar3 + 0xc);
      iVar5 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar3 + 8))(plVar3);
      }
    }
  }
  return param_1;
code_r0x000140391380:
  if (*piVar1 != -1) {
    LOCK();
    iVar5 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar5 == 1) {
LAB_14039138f:
      FUN_14038ad20(pQVar4,*(QArrayData **)pQVar4);
    }
  }
  goto joined_r0x00014039136e;
code_r0x000140391300:
  if (*piVar1 != -1) {
    LOCK();
    iVar5 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar5 == 1) {
LAB_14039130f:
      FUN_14038ad20(pQVar4,*(QArrayData **)pQVar4);
    }
  }
  goto joined_r0x0001403912e9;
}


/* [VA: 0x140391410 | MOBILeditForensic.exe.c:570677] */
QVariant * FUN_140391410(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QVariant *local_res8 [2];
  longlong *local_res18;
  QTypedArrayData<> *local_res20;
  longlong local_28;
  longlong lStack_20;
  
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_28 = *param_3;
  lStack_20 = param_3[1];
  local_res8[0] = param_1;
  local_res18 = param_3;
  local_res20 = QString::fromAscii_helper("stockRecovery",0xd);
  local_res8[0] = (QVariant *)QString::fromAscii_helper("twrp",4);
  FUN_140390bd0(param_1,local_res8,&local_res20,param_2,&local_28);
  QString::~QString((QString *)local_res8);
  QString::~QString((QString *)&local_res20);
  plVar4 = (longlong *)param_3[1];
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
  return param_1;
}


/* [VA: 0x140391510 | MOBILeditForensic.exe.c:570730] */
QString * FUN_140391510(QString *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QJsonValue *pQVar6;
  undefined8 uVar7;
  QString *pQVar8;
  QByteArray *pQVar9;
  QString local_res20 [8];
  longlong local_88;
  longlong lStack_80;
  QTypedArrayData<> *local_78;
  QTypedArrayData<> *local_70;
  QJsonObject local_68 [24];
  QByteArray local_50 [8];
  QString local_48 [24];
  QString local_30 [24];
  
  lVar5 = FUN_14038db40();
  FUN_140395340(lVar5,local_68,param_2);
  local_78 = QString::fromAscii_helper("path",4);
  pQVar6 = (QJsonValue *)QJsonObject::value(local_68,local_48);
  QJsonValue::toString(pQVar6);
  QJsonValue::~QJsonValue((QJsonValue *)local_48);
  QString::~QString((QString *)&local_78);
  lVar5 = FUN_14038db40();
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_88 = *param_3;
  lStack_80 = param_3[1];
  uVar7 = FUN_140389670(lVar5,local_res20,&local_88);
  if ((char)uVar7 == '\0') {
    QString::QString(param_1);
    QByteArray::QByteArray((QByteArray *)(param_1 + 8));
  }
  else {
    local_70 = QString::fromAscii_helper("name",4);
    pQVar6 = (QJsonValue *)QJsonObject::value(local_68,local_30);
    pQVar8 = (QString *)QJsonValue::toString(pQVar6);
    lVar5 = FUN_14038db40();
    pQVar9 = FUN_14038faa0(lVar5,local_50,local_res20);
    QString::QString(param_1,pQVar8);
    QByteArray::QByteArray((QByteArray *)(param_1 + 8),pQVar9);
    QByteArray::~QByteArray(local_50);
    QString::~QString((QString *)&local_88);
    QJsonValue::~QJsonValue((QJsonValue *)local_30);
    QString::~QString((QString *)&local_70);
  }
  QString::~QString(local_res20);
  QJsonObject::~QJsonObject(local_68);
  plVar4 = (longlong *)param_3[1];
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
  return param_1;
}


/* [VA: 0x1403916f0 | MOBILeditForensic.exe.c:570812] */
QVariant * FUN_1403916f0(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QVariant *local_res8 [2];
  longlong *local_res18;
  QTypedArrayData<> *local_res20;
  longlong local_28;
  longlong lStack_20;
  
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_28 = *param_3;
  lStack_20 = param_3[1];
  local_res8[0] = param_1;
  local_res18 = param_3;
  local_res20 = QString::fromAscii_helper("stockSer",8);
  local_res8[0] = (QVariant *)QString::fromAscii_helper("ser",3);
  FUN_140390bd0(param_1,local_res8,&local_res20,param_2,&local_28);
  QString::~QString((QString *)local_res8);
  QString::~QString((QString *)&local_res20);
  plVar4 = (longlong *)param_3[1];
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
  return param_1;
}


/* [VA: 0x1403917f0 | MOBILeditForensic.exe.c:570865] */
QVariant * FUN_1403917f0(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  longlong *plVar3;
  code *pcVar4;
  int iVar5;
  longlong lVar6;
  undefined8 uVar7;
  QMapNodeBase *this;
  QMapDataBase *local_60;
  QJsonObject local_58 [16];
  longlong local_48;
  longlong lStack_40;
  QMapDataBase *local_38;
  QJsonObject local_30 [16];
  QMapDataBase *local_20;
  
  lVar6 = FUN_14038db40();
  FUN_140395340(lVar6,local_58,param_2);
  lVar6 = FUN_14038db40();
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_48 = *param_3;
  lStack_40 = param_3[1];
  uVar7 = FUN_140389cf0(lVar6,local_58,&local_48);
  if ((char)uVar7 == '\0') {
    QVariant::QVariant(param_1);
    QJsonObject::~QJsonObject(local_58);
    plVar3 = (longlong *)param_3[1];
    goto joined_r0x0001403919e2;
  }
  lVar6 = FUN_14038db40();
  FUN_14038ca70(lVar6,(longlong *)&local_60,local_58);
  QJsonObject::QJsonObject((QJsonObject *)&local_48,local_58);
  if (*(int *)local_60 == 0) {
    local_38 = QMapDataBase::createData();
    if (*(Color **)(local_60 + 0x10) != (Color *)0x0) {
      this = FUN_14038a420(*(Color **)(local_60 + 0x10),local_38);
      *(QMapNodeBase **)(local_38 + 0x10) = this;
      QMapNodeBase::setParent(this,(QMapNodeBase *)(local_38 + 8));
      QMapDataBase::recalcMostLeftNode(local_38);
    }
  }
  else {
    if (*(int *)local_60 != -1) {
      LOCK();
      *(int *)local_60 = *(int *)local_60 + 1;
      UNLOCK();
    }
    local_38 = local_60;
  }
  QJsonObject::QJsonObject(local_30,(QJsonObject *)&local_48);
  pcVar4 = shared_null_exref;
  local_20 = local_38;
  local_38 = (QMapDataBase *)shared_null_exref;
  if (*(int *)shared_null_exref == 0) {
LAB_140391951:
    FUN_14038a7e0((QMapDataBase *)pcVar4);
  }
  else if (*(int *)shared_null_exref != -1) {
    LOCK();
    iVar5 = *(int *)shared_null_exref;
    *(int *)shared_null_exref = *(int *)shared_null_exref + -1;
    UNLOCK();
    if (iVar5 == 1) goto LAB_140391951;
  }
  QJsonObject::~QJsonObject((QJsonObject *)&local_48);
  iVar5 = FUN_140394610();
  QVariant::QVariant(param_1,iVar5,local_30,0);
  if (*(int *)local_20 == 0) {
LAB_140391997:
    FUN_14038a7e0(local_20);
  }
  else if (*(int *)local_20 != -1) {
    LOCK();
    iVar5 = *(int *)local_20;
    *(int *)local_20 = *(int *)local_20 + -1;
    UNLOCK();
    if (iVar5 == 1) goto LAB_140391997;
  }
  QJsonObject::~QJsonObject(local_30);
  if (*(int *)local_60 == 0) {
LAB_1403919c6:
    FUN_14038a7e0(local_60);
  }
  else if (*(int *)local_60 != -1) {
    LOCK();
    iVar5 = *(int *)local_60;
    *(int *)local_60 = *(int *)local_60 + -1;
    UNLOCK();
    if (iVar5 == 1) goto LAB_1403919c6;
  }
  QJsonObject::~QJsonObject(local_58);
  plVar3 = (longlong *)param_3[1];
joined_r0x0001403919e2:
  if (plVar3 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar3 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar3)(plVar3);
      LOCK();
      piVar1 = (int *)((longlong)plVar3 + 0xc);
      iVar5 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar3 + 8))(plVar3);
      }
    }
  }
  return param_1;
}


/* [VA: 0x140391a20 | MOBILeditForensic.exe.c:570989] */
QVariant * FUN_140391a20(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QJsonObject *pQVar6;
  QVariant *local_res8 [2];
  longlong *local_res18;
  longlong *local_res20;
  longlong local_40;
  longlong lStack_38;
  QJsonObject local_30 [24];
  
  local_res20 = &local_40;
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_40 = *param_3;
  lStack_38 = param_3[1];
  local_res8[0] = param_1;
  local_res18 = param_3;
  local_res8[0] = (QVariant *)QString::fromAscii_helper("stockSer",8);
  lVar5 = FUN_14038db40();
  pQVar6 = FUN_140395340(lVar5,local_30,param_2);
  FUN_140390a80(param_1,pQVar6,local_res8,&local_40);
  QJsonObject::~QJsonObject(local_30);
  QString::~QString((QString *)local_res8);
  plVar4 = (longlong *)param_3[1];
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
  return param_1;
}


/* [VA: 0x140391b10 | MOBILeditForensic.exe.c:571046] */
QVariant * FUN_140391b10(QVariant *param_1,undefined8 param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QJsonObject *pQVar6;
  QVariant *local_res8 [2];
  longlong *local_res18;
  longlong *local_res20;
  longlong local_40;
  longlong lStack_38;
  QJsonObject local_30 [24];
  
  local_res20 = &local_40;
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_40 = *param_3;
  lStack_38 = param_3[1];
  local_res8[0] = param_1;
  local_res18 = param_3;
  local_res8[0] = (QVariant *)QString::fromAscii_helper("stockRecovery",0xd);
  lVar5 = FUN_14038db40();
  pQVar6 = FUN_140395340(lVar5,local_30,param_2);
  FUN_140390a80(param_1,pQVar6,local_res8,&local_40);
  QJsonObject::~QJsonObject(local_30);
  QString::~QString((QString *)local_res8);
  plVar4 = (longlong *)param_3[1];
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
  return param_1;
}


/* [VA: 0x140391c00 | MOBILeditForensic.exe.c:571103] */
QListData * FUN_140391c00(longlong param_1,QListData *param_2,int param_3)

{
  QListData *local_res10;
  
  local_res10 = param_2;
  local_res10 = (QListData *)
                QString::fromAscii_helper("AND phoneId IS NULL AND chipsetId IS NULL",0x29);
  FUN_14038af80(param_1,param_2,param_3,&local_res10);
  QString::~QString((QString *)&local_res10);
  return param_2;
}


/* [VA: 0x140391c70 | MOBILeditForensic.exe.c:571118] */
QListData * FUN_140391c70(QListData *param_1,int param_2)

{
  longlong lVar1;
  QListData *local_res8;
  
  local_res8 = param_1;
  lVar1 = FUN_14038db40();
  local_res8 = (QListData *)
               QString::fromAscii_helper("AND phoneId IS NULL AND chipsetId IS NULL",0x29);
  FUN_14038af80(lVar1,param_1,param_2,&local_res8);
  QString::~QString((QString *)&local_res8);
  return param_1;
}


/* [VA: 0x140391ce0 | MOBILeditForensic.exe.c:571135] */
undefined4 FUN_140391ce0(QString *param_1)

{
  bool bVar1;
  QArrayData *pQVar2;
  QArrayData *pQVar3;
  QString local_res10 [8];
  QString *local_res18;
  QString local_20 [8];
  undefined4 local_18;
  
  local_res18 = local_res10;
  QString::QString(local_res10,param_1);
  if (1 < *(uint *)DAT_143665ae0) {
    if ((*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff) == 0) {
      DAT_143665ae0 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394950((longlong *)&DAT_143665ae0,*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff,0);
    }
  }
  pQVar3 = DAT_143665ae0 +
           *(longlong *)(DAT_143665ae0 + 0x10) + (longlong)*(int *)(DAT_143665ae0 + 4) * 0x18;
  if (1 < *(uint *)DAT_143665ae0) {
    if ((*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff) == 0) {
      DAT_143665ae0 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394950((longlong *)&DAT_143665ae0,*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff,0);
    }
  }
  for (pQVar2 = DAT_143665ae0 + *(longlong *)(DAT_143665ae0 + 0x10); pQVar2 != pQVar3;
      pQVar2 = pQVar2 + 0x18) {
    QString::QString(local_20,(QString *)(pQVar2 + 8));
    local_18 = *(undefined4 *)(pQVar2 + 0x10);
    bVar1 = operator==(local_20,local_res10);
    QString::~QString(local_20);
    if (bVar1) break;
  }
  QString::~QString(local_res10);
  return *(undefined4 *)pQVar2;
}


/* [VA: 0x140391e50 | MOBILeditForensic.exe.c:571180] */
bool FUN_140391e50(QString *param_1)

{
  bool bVar1;
  QArrayData *pQVar2;
  QArrayData *pQVar3;
  QArrayData *pQVar4;
  QString local_res10 [8];
  QString *local_res18;
  QString local_30 [8];
  undefined4 local_28;
  
  local_res18 = local_res10;
  QString::QString(local_res10,param_1);
  if (1 < *(uint *)DAT_143665ae0) {
    if ((*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff) == 0) {
      DAT_143665ae0 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394950((longlong *)&DAT_143665ae0,*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff,0);
    }
  }
  pQVar3 = DAT_143665ae0 +
           *(longlong *)(DAT_143665ae0 + 0x10) + (longlong)*(int *)(DAT_143665ae0 + 4) * 0x18;
  if (1 < *(uint *)DAT_143665ae0) {
    if ((*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff) == 0) {
      DAT_143665ae0 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394950((longlong *)&DAT_143665ae0,*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff,0);
    }
  }
  pQVar4 = DAT_143665ae0 + *(longlong *)(DAT_143665ae0 + 0x10);
  if (1 < *(uint *)DAT_143665ae0) {
    if ((*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff) == 0) {
      DAT_143665ae0 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394950((longlong *)&DAT_143665ae0,*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff,0);
    }
  }
  pQVar2 = DAT_143665ae0 +
           *(longlong *)(DAT_143665ae0 + 0x10) + (longlong)*(int *)(DAT_143665ae0 + 4) * 0x18;
  for (; pQVar4 != pQVar3; pQVar4 = pQVar4 + 0x18) {
    QString::QString(local_30,(QString *)(pQVar4 + 8));
    local_28 = *(undefined4 *)(pQVar4 + 0x10);
    bVar1 = operator==(local_30,local_res10);
    QString::~QString(local_30);
    if (bVar1) break;
  }
  QString::~QString(local_res10);
  return pQVar4 != pQVar2;
}


/* [VA: 0x140392020 | MOBILeditForensic.exe.c:571236] */
QTypedArrayData<> *
FUN_140392020(longlong param_1,QTypedArrayData<> *param_2,int param_3,QListData *param_4)

{
  QTypedArrayData<> *local_res10;
  
  local_res10 = param_2;
  local_res10 = QString::fromAscii_helper
                          ("AND unlockingsDataId IS NOT NULL AND phoneId IS NULL AND chipsetId IS NULL"
                           ,0x4a);
  FUN_14038ceb0(param_1,(longlong *)param_2,param_3,&local_res10,param_4);
  QString::~QString((QString *)&local_res10);
  return param_2;
}


/* [VA: 0x1403920a0 | MOBILeditForensic.exe.c:571253] */
QTypedArrayData<> * FUN_1403920a0(QTypedArrayData<> *param_1,int param_2,QListData *param_3)

{
  longlong lVar1;
  QTypedArrayData<> *local_res8;
  
  local_res8 = param_1;
  lVar1 = FUN_14038db40();
  local_res8 = QString::fromAscii_helper
                         ("AND unlockingsDataId IS NOT NULL AND phoneId IS NULL AND chipsetId IS NULL"
                          ,0x4a);
  FUN_14038ceb0(lVar1,(longlong *)param_1,param_2,&local_res8,param_3);
  QString::~QString((QString *)&local_res8);
  return param_1;
}


/* [VA: 0x140392120 | MOBILeditForensic.exe.c:571271] */
QListData * FUN_140392120(longlong param_1,QListData *param_2,undefined8 param_3,int param_4)

{
  undefined2 *puVar1;
  undefined8 uVar2;
  QListData *local_res10;
  QTypedArrayData<> *local_20;
  QString local_18 [16];
  
  local_res10 = param_2;
  local_20 = QString::fromAscii_helper("AND phoneId=%1",0xe);
  puVar1 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  uVar2 = QString::arg((QString *)&local_20,local_18,param_3,0,10,*puVar1);
  FUN_14038af80(param_1,param_2,param_4,uVar2);
  QString::~QString(local_18);
  QString::~QString((QString *)&local_20);
  return param_2;
}


/* [VA: 0x1403921e0 | MOBILeditForensic.exe.c:571292] */
QListData * FUN_1403921e0(QListData *param_1,undefined8 param_2,int param_3)

{
  longlong lVar1;
  undefined2 *puVar2;
  undefined8 uVar3;
  QListData *local_res8;
  QTypedArrayData<> *local_res20;
  QString local_20 [8];
  
  local_res8 = param_1;
  lVar1 = FUN_14038db40();
  local_res20 = QString::fromAscii_helper("AND phoneId=%1",0xe);
  puVar2 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar3 = QString::arg((QString *)&local_res20,local_20,param_2,0,10,*puVar2);
  FUN_14038af80(lVar1,param_1,param_3,uVar3);
  QString::~QString(local_20);
  QString::~QString((QString *)&local_res20);
  return param_1;
}


/* [VA: 0x140392290 | MOBILeditForensic.exe.c:571315] */
longlong * FUN_140392290(longlong param_1,longlong *param_2,QString *param_3,QString *param_4)

{
  uint *puVar1;
  int iVar2;
  QArrayData *pQVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined2 *puVar6;
  QString *pQVar7;
  QTextStream *this;
  char *pcVar8;
  undefined8 uVar9;
  void *pvVar10;
  uint uVar11;
  undefined1 *puVar12;
  uint uVar13;
  uint uVar14;
  undefined8 *local_res8;
  longlong *local_res10;
  QString *local_res18;
  QString *local_res20;
  undefined8 local_88;
  QChar local_80 [4];
  undefined4 local_7c;
  QTypedArrayData<> *local_78;
  undefined1 local_70;
  undefined7 uStack_6f;
  undefined8 local_60;
  ulonglong uStack_58;
  QString local_50 [8];
  QString local_48 [8];
  undefined8 *local_40 [2];
  
  local_7c = 1;
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20 = param_4;
  pQVar3 = QArrayData::sharedNull();
  *param_2 = (longlong)pQVar3;
  local_7c = 1;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x3a3);
    QTextStream::operator<<((QTextStream *)*puVar5,"Database has to be opened to get model ids");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    goto LAB_1403924aa;
  }
  local_78 = QString::fromAscii_helper
                       ("SELECT DISTINCT phoneId FROM phones WHERE phones.manufacturer=\'%1\' AND phones.model=\'%2\' ORDER BY phoneId"
                        ,0x69);
  puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  pQVar7 = (QString *)QString::arg((QString *)&local_78,local_48,param_3,0,*puVar6);
  puVar6 = (undefined2 *)QChar::QChar(local_80,0x20);
  pQVar7 = (QString *)QString::arg(pQVar7,local_50,param_4,0,*puVar6);
  QString::toStdString(pQVar7);
  QString::~QString(local_50);
  QString::~QString(local_48);
  QString::~QString((QString *)&local_78);
  puVar12 = &local_70;
  if (0xf < uStack_58) {
    puVar12 = (undefined1 *)CONCAT71(uStack_6f,local_70);
  }
  iVar2 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),puVar12,0xffffffff,&local_88,0);
  if (iVar2 == 0) {
    iVar2 = sqlite3_step(local_88);
    while (iVar2 == 100) {
      uVar9 = sqlite3_column_int64(local_88,0);
      puVar1 = (uint *)*param_2;
      uVar13 = puVar1[2] & 0x7fffffff;
      uVar14 = puVar1[1] + 1;
      if ((1 < *puVar1) || (uVar13 < uVar14)) {
        if (uVar13 < uVar14) {
          uVar11 = *(int *)(*param_2 + 4) + 1;
        }
        else {
          uVar11 = *(uint *)(*param_2 + 8) & 0x7fffffff;
        }
        FUN_140161110(param_2,uVar11,-(uint)(uVar13 < uVar14) & 8);
      }
      lVar4 = *param_2;
      *(undefined8 *)(*(longlong *)(lVar4 + 0x10) + (longlong)*(int *)(lVar4 + 4) * 8 + lVar4) =
           uVar9;
      *(int *)(*param_2 + 4) = *(int *)(*param_2 + 4) + 1;
      iVar2 = sqlite3_step(local_88);
    }
    sqlite3_finalize(local_88);
    if (0xf < uStack_58) {
      pvVar10 = (void *)CONCAT71(uStack_6f,local_70);
      if (0xfff < uStack_58 + 1) {
        lVar4 = (longlong)pvVar10 - (longlong)*(void **)((longlong)pvVar10 + -8);
        pvVar10 = *(void **)((longlong)pvVar10 + -8);
        goto joined_r0x00014039259f;
      }
      goto LAB_140392494;
    }
  }
  else {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,local_40,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x3aa);
    this = QTextStream::operator<<
                     ((QTextStream *)*puVar5,"Cannot prepare statement to get model ids: ");
    pcVar8 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar8);
    if (local_40[0] != (undefined8 *)0x0) {
      (**(code **)*local_40[0])(local_40[0],1);
    }
    if (0xf < uStack_58) {
      pvVar10 = (void *)CONCAT71(uStack_6f,local_70);
      if (0xfff < uStack_58 + 1) {
        lVar4 = (longlong)pvVar10 - (longlong)*(void **)((longlong)pvVar10 + -8);
        pvVar10 = *(void **)((longlong)pvVar10 + -8);
joined_r0x00014039259f:
        if (0x1f < lVar4 - 8U) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
      }
LAB_140392494:
      thunk_FUN_140e3676c(pvVar10);
    }
  }
  local_60 = 0;
  uStack_58 = 0xf;
  local_70 = 0;
LAB_1403924aa:
  QString::~QString(param_3);
  QString::~QString(param_4);
  return param_2;
}


/* [VA: 0x1403925b0 | MOBILeditForensic.exe.c:571454] */
longlong * FUN_1403925b0(longlong *param_1,QString *param_2,QString *param_3)

{
  longlong lVar1;
  QString *pQVar2;
  QString *pQVar3;
  longlong *local_res8;
  QString *local_res10;
  QString *local_res18;
  QString local_res20 [8];
  
  local_res8 = param_1;
  local_res10 = param_2;
  local_res18 = param_3;
  lVar1 = FUN_14038db40();
  pQVar2 = (QString *)QString::QString((QString *)&local_res8,param_3);
  pQVar3 = (QString *)QString::QString(local_res20,param_2);
  FUN_140392290(lVar1,param_1,pQVar3,pQVar2);
  QString::~QString(param_2);
  QString::~QString(param_3);
  return param_1;
}


/* [VA: 0x140392630 | MOBILeditForensic.exe.c:571479] */
QHashData * FUN_140392630(longlong param_1,QHashData *param_2,undefined8 param_3)

{
  QHashData *local_res10;
  
  local_res10 = param_2;
  local_res10 = (QHashData *)QString::fromAscii_helper("phoneId",7);
  FUN_140393200(param_1,param_2,(QString *)&local_res10,param_3);
  return param_2;
}


/* [VA: 0x140392690 | MOBILeditForensic.exe.c:571492] */
QHashData * FUN_140392690(QHashData *param_1,undefined8 param_2)

{
  longlong lVar1;
  QHashData *local_res8;
  
  local_res8 = param_1;
  lVar1 = FUN_14038db40();
  local_res8 = (QHashData *)QString::fromAscii_helper("phoneId",7);
  FUN_140393200(lVar1,param_1,(QString *)&local_res8,param_2);
  return param_1;
}


/* [VA: 0x1403926f0 | MOBILeditForensic.exe.c:571507] */
longlong *
FUN_1403926f0(longlong param_1,longlong *param_2,undefined8 param_3,int param_4,QListData *param_5)

{
  undefined2 *puVar1;
  undefined8 uVar2;
  longlong *local_res10;
  undefined8 in_stack_ffffffffffffffc8;
  undefined4 uVar3;
  QTypedArrayData<> *local_20;
  QString local_18 [16];
  
  uVar3 = (undefined4)((ulonglong)in_stack_ffffffffffffffc8 >> 0x20);
  local_res10 = param_2;
  local_20 = QString::fromAscii_helper("AND phoneId=%1",0xe);
  puVar1 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  uVar2 = QString::arg((QString *)&local_20,local_18,param_3,0,CONCAT44(uVar3,10),*puVar1);
  FUN_14038ceb0(param_1,param_2,param_4,uVar2,param_5);
  QString::~QString(local_18);
  QString::~QString((QString *)&local_20);
  return param_2;
}


/* [VA: 0x1403927b0 | MOBILeditForensic.exe.c:571532] */
longlong * FUN_1403927b0(longlong *param_1,undefined8 param_2,int param_3,QListData *param_4)

{
  longlong lVar1;
  undefined2 *puVar2;
  undefined8 uVar3;
  longlong *local_res8;
  undefined8 in_stack_ffffffffffffffb8;
  undefined4 uVar4;
  QTypedArrayData<> *local_30;
  QString local_28 [16];
  
  uVar4 = (undefined4)((ulonglong)in_stack_ffffffffffffffb8 >> 0x20);
  local_res8 = param_1;
  lVar1 = FUN_14038db40();
  local_30 = QString::fromAscii_helper("AND phoneId=%1",0xe);
  puVar2 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar3 = QString::arg((QString *)&local_30,local_28,param_2,0,CONCAT44(uVar4,10),*puVar2);
  FUN_14038ceb0(lVar1,param_1,param_3,uVar3,param_4);
  QString::~QString(local_28);
  QString::~QString((QString *)&local_30);
  return param_1;
}


/* [VA: 0x140392870 | MOBILeditForensic.exe.c:571558] */
longlong * FUN_140392870(longlong param_1,longlong *param_2)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  QString *pQVar3;
  longlong *local_res10;
  QTypedArrayData<> *local_res18;
  QString local_res20 [8];
  QString local_20 [8];
  
  local_res10 = param_2;
  local_res18 = QString::fromAscii_helper
                          ("SELECT DISTINCT manufacturer, model, phones.phoneId, modelVariant FROM phones JOIN unlockings ON phones.phoneId = unlockings.phoneId WHERE unlockingMethod IN (%1) ORDER BY manufacturer COLLATE NOCASE, model COLLATE NOCASE"
                           ,0xdd);
  puVar2 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
  uVar1 = *puVar2;
  pQVar3 = FUN_1403893b0(local_20);
  pQVar3 = (QString *)QString::arg((QString *)&local_res18,local_res20,pQVar3,0,uVar1);
  FUN_140392eb0(param_1,param_2,pQVar3,'\x01');
  QString::~QString(local_res20);
  QString::~QString(local_20);
  QString::~QString((QString *)&local_res18);
  return param_2;
}


/* [VA: 0x140392910 | MOBILeditForensic.exe.c:571586] */
longlong * FUN_140392910(longlong *param_1)

{
  undefined2 uVar1;
  longlong lVar2;
  undefined2 *puVar3;
  QString *pQVar4;
  longlong *local_res8;
  QTypedArrayData<> *local_res10;
  QString local_res18 [8];
  QString local_res20 [8];
  
  local_res8 = param_1;
  lVar2 = FUN_14038db40();
  local_res10 = QString::fromAscii_helper
                          ("SELECT DISTINCT manufacturer, model, phones.phoneId, modelVariant FROM phones JOIN unlockings ON phones.phoneId = unlockings.phoneId WHERE unlockingMethod IN (%1) ORDER BY manufacturer COLLATE NOCASE, model COLLATE NOCASE"
                           ,0xdd);
  puVar3 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  uVar1 = *puVar3;
  pQVar4 = FUN_1403893b0(local_res20);
  pQVar4 = (QString *)QString::arg((QString *)&local_res10,local_res18,pQVar4,0,uVar1);
  FUN_140392eb0(lVar2,param_1,pQVar4,'\x01');
  QString::~QString(local_res18);
  QString::~QString(local_res20);
  QString::~QString((QString *)&local_res10);
  return param_1;
}


/* [VA: 0x1403929c0 | MOBILeditForensic.exe.c:571616] */
longlong * FUN_1403929c0(longlong param_1,longlong *param_2,undefined8 param_3)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  QArrayData *pQVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined2 *puVar7;
  QString *pQVar8;
  QTextStream *this;
  char *pcVar9;
  uint uVar10;
  uint uVar11;
  undefined8 ****ppppuVar12;
  uint uVar13;
  undefined8 *local_res8;
  longlong *local_res10;
  undefined8 in_stack_fffffffffffffec8;
  undefined4 uVar14;
  undefined8 local_128;
  longlong local_120;
  longlong local_118;
  undefined8 *local_110;
  QTypedArrayData<> *local_108;
  QString local_100 [8];
  QTypedArrayData<> *local_f8;
  QString local_f0 [8];
  QString local_e8 [8];
  QString local_e0 [8];
  undefined8 ***local_d8 [3];
  ulonglong local_c0;
  longlong local_b8;
  QChar *pQStack_b0;
  longlong local_a8;
  QChar *pQStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined1 *local_88;
  undefined1 *local_80;
  undefined8 local_78;
  undefined4 local_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined1 local_58 [8];
  longlong local_50;
  QChar *pQStack_48;
  undefined1 local_40 [8];
  longlong local_38;
  QChar *pQStack_30;
  
  uVar14 = (undefined4)((ulonglong)in_stack_fffffffffffffec8 >> 0x20);
  local_res10 = param_2;
  pQVar4 = QArrayData::sharedNull();
  *param_2 = (longlong)pQVar4;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x223);
    QTextStream::operator<<
              ((QTextStream *)*puVar6,"Database has to be opened to get model for unlocking");
    if (local_res8 == (undefined8 *)0x0) {
      return param_2;
    }
    (**(code **)*local_res8)(local_res8,1);
    return param_2;
  }
  local_108 = QString::fromAscii_helper
                        ("SELECT DISTINCT manufacturer, model, modelVariant FROM phones JOIN unlockings ON phones.phoneId=unlockings.phoneId WHERE unlockings.unlockingsDataId=%1 ORDER BY manufacturer COLLATE NOCASE, model COLLATE NOCASE, modelVariant COLLATE NOCASE"
                         ,0xef);
  puVar7 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  pQVar8 = (QString *)
           QString::arg((QString *)&local_108,local_e0,param_3,0,CONCAT44(uVar14,10),*puVar7);
  QString::toStdString(pQVar8);
  QString::~QString(local_e0);
  QString::~QString((QString *)&local_108);
  ppppuVar12 = local_d8;
  if (0xf < local_c0) {
    ppppuVar12 = (undefined8 ****)local_d8[0];
  }
  iVar3 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),ppppuVar12,0xffffffff,&local_128,0);
  if (iVar3 == 0) {
    iVar3 = sqlite3_step(local_128);
    while (iVar3 == 100) {
      iVar3 = sqlite3_column_text(local_128,0);
      QString::fromUtf8((char *)&local_110,iVar3);
      iVar3 = sqlite3_column_text(local_128,1);
      QString::fromUtf8((char *)&local_120,iVar3);
      iVar3 = sqlite3_column_text(local_128,2);
      QString::fromUtf8((char *)&local_118,iVar3);
      if (*(int *)(local_118 + 4) != 0) {
        local_f8 = QString::fromAscii_helper("%1 (%2)",7);
        iVar3 = *(int *)(local_f8 + 4);
        uStack_90 = QString::data((QString *)&local_f8);
        iVar1 = *(int *)(local_118 + 4);
        local_98 = (longlong)iVar3;
        pQStack_b0 = QString::data((QString *)&local_118);
        local_40[0] = 2;
        iVar3 = *(int *)(local_120 + 4);
        local_b8 = (longlong)iVar1;
        local_38 = (longlong)iVar1;
        pQStack_30 = pQStack_b0;
        pQStack_a0 = QString::data((QString *)&local_120);
        local_58[0] = 2;
        local_80 = local_40;
        local_78 = 0;
        local_68 = (undefined4)local_98;
        uStack_64 = local_98._4_4_;
        uStack_60 = (undefined4)uStack_90;
        uStack_5c = uStack_90._4_4_;
        local_a8 = (longlong)iVar3;
        local_88 = local_58;
        local_50 = (longlong)iVar3;
        pQStack_48 = pQStack_a0;
        QtPrivate::argToQString(local_100,&local_68,2,&local_88);
        QString::operator=((QString *)&local_120,local_100);
        QString::~QString(local_100);
        QString::~QString((QString *)&local_f8);
      }
      QString::QString(local_f0,(QString *)&local_110);
      QString::QString(local_e8,(QString *)&local_120);
      puVar2 = (uint *)*param_2;
      uVar10 = puVar2[2] & 0x7fffffff;
      uVar13 = puVar2[1] + 1;
      if ((1 < *puVar2) || (uVar10 < uVar13)) {
        if (uVar10 < uVar13) {
          uVar11 = *(int *)(*param_2 + 4) + 1;
        }
        else {
          uVar11 = *(uint *)(*param_2 + 8) & 0x7fffffff;
        }
        FUN_1401fae70(param_2,uVar11,-(uint)(uVar10 < uVar13) & 8);
      }
      lVar5 = *param_2;
      pQVar8 = (QString *)
               ((longlong)*(int *)(lVar5 + 4) * 0x10 + *(longlong *)(lVar5 + 0x10) + lVar5);
      QString::QString(pQVar8,local_f0);
      QString::QString(pQVar8 + 8,local_e8);
      *(int *)(*param_2 + 4) = *(int *)(*param_2 + 4) + 1;
      QString::~QString(local_e8);
      QString::~QString(local_f0);
      QString::~QString((QString *)&local_118);
      QString::~QString((QString *)&local_120);
      QString::~QString((QString *)&local_110);
      iVar3 = sqlite3_step(local_128);
    }
    sqlite3_finalize(local_128);
    if (local_c0 < 0x10) {
      return param_2;
    }
    if (local_c0 + 1 < 0x1000) goto LAB_140392b96;
    lVar5 = (longlong)local_d8[0] - (longlong)local_d8[0][-1];
    local_d8[0] = (undefined8 ***)local_d8[0][-1];
  }
  else {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_110,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x22d);
    this = QTextStream::operator<<
                     ((QTextStream *)*puVar6,"Cannot prepare statement to get model for unlocking: "
                     );
    pcVar9 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar9);
    if (local_110 != (undefined8 *)0x0) {
      (**(code **)*local_110)(local_110,1);
    }
    if (local_c0 < 0x10) {
      return param_2;
    }
    if (local_c0 + 1 < 0x1000) goto LAB_140392b96;
    lVar5 = (longlong)local_d8[0] - (longlong)local_d8[0][-1];
    local_d8[0] = (undefined8 ***)local_d8[0][-1];
  }
  if (0x1f < lVar5 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140392b96:
  thunk_FUN_140e3676c(local_d8[0]);
  return param_2;
}


/* [VA: 0x140392e70 | MOBILeditForensic.exe.c:571804] */
longlong * FUN_140392e70(longlong *param_1,undefined8 param_2)

{
  longlong lVar1;
  
  lVar1 = FUN_14038db40();
  FUN_1403929c0(lVar1,param_1,param_2);
  return param_1;
}


/* [VA: 0x140392eb0 | MOBILeditForensic.exe.c:571816] */
longlong * FUN_140392eb0(longlong param_1,longlong *param_2,QString *param_3,char param_4)

{
  uint *puVar1;
  int iVar2;
  QArrayData *pQVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *this;
  char *pcVar6;
  void *pvVar7;
  QString *pQVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  undefined8 local_68;
  QString local_60 [8];
  QString local_58 [8];
  undefined8 *local_50;
  QString local_48 [8];
  void *local_40;
  QString local_38 [8];
  QString local_30 [8];
  ulonglong local_28 [2];
  
  pQVar3 = QArrayData::sharedNull();
  *param_2 = (longlong)pQVar3;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_50,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x2f7);
    QTextStream::operator<<
              ((QTextStream *)*puVar5,"Database has to be opened to get models or chipsets");
  }
  else {
    puVar5 = (undefined8 *)QString::toStdString(param_3);
    if (0xf < (ulonglong)puVar5[3]) {
      puVar5 = (undefined8 *)*puVar5;
    }
    iVar2 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),puVar5,0xffffffff,&local_68,0);
    if (0xf < local_28[0]) {
      pvVar7 = local_40;
      if ((0xfff < local_28[0] + 1) &&
         (pvVar7 = *(void **)((longlong)local_40 + -8),
         0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    if (iVar2 == 0) {
      iVar2 = sqlite3_step(local_68);
      while (iVar2 == 100) {
        iVar2 = sqlite3_column_text(local_68,0);
        QString::fromUtf8((char *)&local_50,iVar2);
        iVar2 = sqlite3_column_text(local_68,1);
        QString::fromUtf8((char *)local_58,iVar2);
        pvVar7 = (void *)sqlite3_column_int64(local_68,2);
        QString::QString(local_60);
        if (param_4 != '\0') {
          iVar2 = sqlite3_column_text(local_68,3);
          pQVar8 = (QString *)QString::fromUtf8((char *)local_48,iVar2);
          QString::operator=(local_60,pQVar8);
          QString::~QString(local_48);
        }
        local_40 = pvVar7;
        QString::QString(local_38,local_60);
        QString::QString(local_30,local_58);
        QString::QString((QString *)local_28,(QString *)&local_50);
        puVar1 = (uint *)*param_2;
        uVar9 = puVar1[2] & 0x7fffffff;
        uVar11 = puVar1[1] + 1;
        if ((1 < *puVar1) || (uVar9 < uVar11)) {
          if (uVar9 < uVar11) {
            uVar10 = *(int *)(*param_2 + 4) + 1;
          }
          else {
            uVar10 = *(uint *)(*param_2 + 8) & 0x7fffffff;
          }
          FUN_1401f55b0(param_2,uVar10,-(uint)(uVar9 < uVar11) & 8);
        }
        lVar4 = *param_2;
        puVar5 = (undefined8 *)
                 ((longlong)*(int *)(lVar4 + 4) * 0x20 + *(longlong *)(lVar4 + 0x10) + lVar4);
        *puVar5 = local_40;
        QString::QString((QString *)(puVar5 + 1),local_38);
        QString::QString((QString *)(puVar5 + 2),local_30);
        QString::QString((QString *)(puVar5 + 3),(QString *)local_28);
        *(int *)(*param_2 + 4) = *(int *)(*param_2 + 4) + 1;
        QString::~QString((QString *)local_28);
        QString::~QString(local_30);
        QString::~QString(local_38);
        QString::~QString(local_60);
        QString::~QString(local_58);
        QString::~QString((QString *)&local_50);
        iVar2 = sqlite3_step(local_68);
      }
      sqlite3_finalize(local_68);
      return param_2;
    }
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_50,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x2fd);
    this = QTextStream::operator<<
                     ((QTextStream *)*puVar5,"Cannot prepare statement for models or chipsets: ");
    pcVar6 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar6);
  }
  if (local_50 != (undefined8 *)0x0) {
    (**(code **)*local_50)(local_50,1);
  }
  return param_2;
}


/* [VA: 0x140393200 | MOBILeditForensic.exe.c:571934] */
QHashData * FUN_140393200(longlong param_1,QHashData *param_2,QString *param_3,undefined8 param_4)

{
  undefined2 uVar1;
  bool bVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined2 *puVar6;
  QString *pQVar7;
  QString *pQVar8;
  QTextStream *this;
  char *pcVar9;
  void *pvVar10;
  undefined1 *puVar11;
  undefined8 *local_res8;
  QHashData *local_res10;
  QString *local_res18;
  undefined8 in_stack_ffffffffffffff58;
  undefined8 uVar12;
  undefined4 uVar13;
  undefined8 local_98;
  QChar local_90 [2];
  QChar local_8e [2];
  QChar local_8c [4];
  undefined4 local_88;
  uint local_84;
  QString local_80 [8];
  QTypedArrayData<> *local_78;
  undefined1 local_70;
  undefined7 uStack_6f;
  undefined8 local_60;
  ulonglong uStack_58;
  QString local_50 [8];
  QString local_48 [8];
  QString local_40 [8];
  QString local_38 [8];
  undefined8 local_30;
  
  *(code **)param_2 = shared_null_exref;
  local_88 = 1;
  local_res10 = param_2;
  local_res18 = param_3;
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x313);
    QTextStream::operator<<
              ((QTextStream *)*puVar5,"Database has to be opened to get model or chipset methods");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    goto LAB_14039346c;
  }
  local_78 = QString::fromAscii_helper
                       ("SELECT DISTINCT unlockingMethod FROM unlockings WHERE %1=%2 AND unlockingMethod IN (%3)"
                        ,0x57);
  puVar6 = (undefined2 *)QChar::QChar(local_90,0x20);
  uVar12 = CONCAT62((int6)((ulonglong)in_stack_ffffffffffffff58 >> 0x10),*puVar6);
  pQVar7 = (QString *)QString::arg((QString *)&local_78,local_38,param_3,0,uVar12);
  uVar13 = (undefined4)((ulonglong)uVar12 >> 0x20);
  puVar6 = (undefined2 *)QChar::QChar(local_8e,0x20);
  pQVar7 = (QString *)QString::arg(pQVar7,local_40,param_4,0,CONCAT44(uVar13,10),*puVar6);
  puVar6 = (undefined2 *)QChar::QChar(local_8c,0x20);
  uVar1 = *puVar6;
  pQVar8 = FUN_1403893b0(local_48);
  pQVar7 = (QString *)QString::arg(pQVar7,local_50,pQVar8,0,uVar1);
  QString::toStdString(pQVar7);
  QString::~QString(local_50);
  QString::~QString(local_48);
  QString::~QString(local_40);
  QString::~QString(local_38);
  QString::~QString((QString *)&local_78);
  puVar11 = &local_70;
  if (0xf < uStack_58) {
    puVar11 = (undefined1 *)CONCAT71(uStack_6f,local_70);
  }
  iVar3 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),puVar11,0xffffffff,&local_98,0);
  if (iVar3 == 0) {
    iVar3 = sqlite3_step(local_98);
    while (iVar3 == 100) {
      iVar3 = sqlite3_column_text(local_98,0);
      QString::fromUtf8((char *)local_80,iVar3);
      bVar2 = FUN_140391e50(local_80);
      if (bVar2) {
        local_84 = FUN_140391ce0(local_80);
        FUN_14038d820(param_2,&local_30,&local_84);
      }
      QString::~QString(local_80);
      iVar3 = sqlite3_step(local_98);
    }
    sqlite3_finalize(local_98);
    if (0xf < uStack_58) {
      pvVar10 = (void *)CONCAT71(uStack_6f,local_70);
      if (0xfff < uStack_58 + 1) {
        lVar4 = (longlong)pvVar10 - (longlong)*(void **)((longlong)pvVar10 + -8);
        pvVar10 = *(void **)((longlong)pvVar10 + -8);
        goto joined_r0x000140393547;
      }
      goto LAB_140393456;
    }
  }
  else {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x31a);
    this = QTextStream::operator<<
                     ((QTextStream *)*puVar5,
                      "Cannot prepare statement for model or chipset methods: ");
    pcVar9 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this,pcVar9);
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    if (0xf < uStack_58) {
      pvVar10 = (void *)CONCAT71(uStack_6f,local_70);
      if (0xfff < uStack_58 + 1) {
        lVar4 = (longlong)pvVar10 - (longlong)*(void **)((longlong)pvVar10 + -8);
        pvVar10 = *(void **)((longlong)pvVar10 + -8);
joined_r0x000140393547:
        if (0x1f < lVar4 - 8U) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
      }
LAB_140393456:
      thunk_FUN_140e3676c(pvVar10);
    }
  }
  local_60 = 0;
  uStack_58 = 0xf;
  local_70 = 0;
LAB_14039346c:
  QString::~QString(param_3);
  return param_2;
}


/* [VA: 0x140393560 | MOBILeditForensic.exe.c:572075] */
void FUN_140393560(longlong param_1)

{
  FUN_140395100(param_1);
  FUN_14038f4e0(param_1);
  return;
}


/* [VA: 0x140393580 | MOBILeditForensic.exe.c:572085] */
void FUN_140393580(longlong param_1,QString *param_2)

{
  bool bVar1;
  
  bVar1 = QString::operator==(param_2,"UNL");
  if (bVar1) {
    FUN_140395100(param_1);
    param_2 = (QString *)FUN_14038f4e0(param_1);
  }
                    // WARNING: Could not recover jumptable at 0x0001403935c7. Too many branches
                    // WARNING: Treating indirect jump as call
  QString::~QString(param_2);
  return;
}


/* [VA: 0x1403935d0 | MOBILeditForensic.exe.c:572103] */
undefined8
FUN_1403935d0(undefined8 param_1,QJsonObject *param_2,longlong *param_3,longlong *param_4)

{
  int iVar1;
  uint *puVar2;
  longlong lVar3;
  bool bVar4;
  QJsonValue *pQVar5;
  QArrayData *pQVar6;
  longlong lVar7;
  undefined8 uVar8;
  QString *pQVar9;
  QByteArray *pQVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  ulonglong uVar13;
  uint uVar14;
  uint uVar15;
  int *piVar16;
  undefined4 *puVar17;
  uint uVar18;
  QArrayData *pQVar19;
  QArrayData *pQVar20;
  QArrayData *local_218;
  QString local_210 [8];
  undefined8 *local_208;
  int local_200 [2];
  QByteArray local_1f8 [8];
  uint local_1f0;
  QString local_1e8 [8];
  longlong local_1e0;
  QJsonObject local_1d8 [16];
  longlong local_1c8;
  longlong lStack_1c0;
  uint local_1b8;
  QString local_1b0 [8];
  QJsonArray local_1a8 [16];
  QString local_198 [24];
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
  longlong local_130;
  longlong lStack_128;
  QJsonObject local_120 [16];
  undefined8 local_110;
  int local_108;
  undefined8 local_100;
  int local_f8;
  QJsonArray local_f0 [16];
  QByteArray local_e0 [8];
  QString local_d8 [8];
  QString local_d0 [8];
  QString local_c8 [8];
  QString local_c0 [8];
  QString local_b8 [8];
  QByteArray local_b0 [8];
  undefined8 local_a8;
  int local_a0;
  undefined8 local_98;
  int local_90;
  QString local_88 [8];
  QByteArray local_80 [16];
  int local_70;
  int local_60;
  QString local_58 [32];
  
  pQVar5 = (QJsonValue *)QJsonObject::value(param_2,local_58);
  QJsonValue::toArray(pQVar5);
  QJsonValue::~QJsonValue((QJsonValue *)local_58);
  QJsonArray::begin(local_1a8);
  QJsonArray::end(local_1a8);
  if (local_f8 != local_60) {
    do {
      local_a8 = local_100;
      local_a0 = local_f8 * 2;
      bVar4 = QJsonValueRef::isObject((QJsonValueRef *)&local_a8);
      if (!bVar4) {
        lVar7 = FUN_1400e1f80();
        puVar12 = FUN_140565240(lVar7,&local_208,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                                ,0x39);
        QTextStream::operator<<((QTextStream *)*puVar12,"Broken kirin data");
        if (local_208 != (undefined8 *)0x0) {
          (**(code **)*local_208)(local_208,1);
        }
        goto LAB_14039429d;
      }
      QJsonValueRef::toObject((QJsonValueRef *)&local_a8);
      local_180 = QString::fromAscii_helper("type",4);
      pQVar5 = (QJsonValue *)QJsonObject::value(local_1d8,(QString *)&local_1c8);
      QJsonValue::toString(pQVar5);
      QJsonValue::~QJsonValue((QJsonValue *)&local_1c8);
      QString::~QString((QString *)&local_180);
      bVar4 = QString::operator==(local_210,"image");
      if (bVar4) {
        pQVar6 = QArrayData::sharedNull();
        puVar2 = (uint *)*param_3;
        uVar14 = puVar2[2] & 0x7fffffff;
        uVar18 = puVar2[1] + 1;
        local_218 = pQVar6;
        if ((1 < *puVar2) || (uVar14 < uVar18)) {
          if (uVar14 < uVar18) {
            uVar15 = *(int *)(*param_3 + 4) + 1;
          }
          else {
            uVar15 = *(uint *)(*param_3 + 8) & 0x7fffffff;
          }
          FUN_140394bf0(param_3,uVar15,-(uint)(uVar14 < uVar18) & 8);
        }
        lVar7 = *param_3;
        *(QArrayData **)(*(longlong *)(lVar7 + 0x10) + (longlong)*(int *)(lVar7 + 4) * 8 + lVar7) =
             pQVar6;
        pQVar6 = QArrayData::sharedNull();
        *(int *)(*param_3 + 4) = *(int *)(*param_3 + 4) + 1;
        if (*(int *)pQVar6 == 0) {
LAB_14039379f:
          lVar7 = *(longlong *)(pQVar6 + 0x10);
          iVar1 = *(int *)(pQVar6 + 4);
          for (pQVar20 = pQVar6 + lVar7; pQVar20 != pQVar6 + (longlong)iVar1 * 0x20 + lVar7;
              pQVar20 = pQVar20 + 0x20) {
            QString::~QString((QString *)(pQVar20 + 0x18));
            QByteArray::~QByteArray((QByteArray *)(pQVar20 + 8));
          }
          QArrayData::deallocate(pQVar6,0x20,8);
        }
        else if (*(int *)pQVar6 != -1) {
          LOCK();
          *(int *)pQVar6 = *(int *)pQVar6 + -1;
          UNLOCK();
          if (*(int *)pQVar6 == 0) goto LAB_14039379f;
        }
        local_178 = QString::fromAscii_helper("path",4);
        pQVar5 = (QJsonValue *)QJsonObject::value(local_1d8,local_198);
        QJsonValue::toString(pQVar5);
        QJsonValue::~QJsonValue((QJsonValue *)local_198);
        QString::~QString((QString *)&local_178);
        if (*(int *)(local_1e0 + 4) != 0) {
          lVar7 = FUN_14038db40();
          if (param_4[1] != 0) {
            LOCK();
            piVar16 = (int *)(param_4[1] + 8);
            *piVar16 = *piVar16 + 1;
            UNLOCK();
          }
          local_130 = *param_4;
          lStack_128 = param_4[1];
          uVar8 = FUN_140389670(lVar7,(QString *)&local_1e0,&local_130);
          if ((char)uVar8 == '\0') {
            QString::~QString((QString *)&local_1e0);
            QString::~QString(local_210);
            QJsonObject::~QJsonObject(local_1d8);
LAB_14039429d:
            QJsonArray::~QJsonArray(local_1a8);
            plVar11 = (longlong *)param_4[1];
            uVar13 = extraout_RAX;
            if (plVar11 != (longlong *)0x0) {
              LOCK();
              puVar2 = (uint *)(plVar11 + 1);
              uVar14 = *puVar2;
              uVar13 = (ulonglong)uVar14;
              *puVar2 = *puVar2 - 1;
              UNLOCK();
              if (uVar14 == 1) {
                uVar13 = (**(code **)*plVar11)(plVar11);
                LOCK();
                piVar16 = (int *)((longlong)plVar11 + 0xc);
                iVar1 = *piVar16;
                *piVar16 = *piVar16 + -1;
                UNLOCK();
                if (iVar1 == 1) {
                  uVar13 = (**(code **)(*plVar11 + 8))(plVar11);
                }
              }
            }
            return uVar13 & 0xffffffffffffff00;
          }
        }
        QByteArray::QByteArray(local_1f8);
        QString::QString(local_1e8);
        local_200[0] = 1;
        local_170 = QString::fromAscii_helper("address",7);
        pQVar5 = (QJsonValue *)QJsonObject::value(local_1d8,local_198);
        pQVar9 = (QString *)QJsonValue::toString(pQVar5);
        local_1f0 = QString::toUInt(pQVar9,(bool *)0x0,0x10);
        QString::~QString(local_88);
        QJsonValue::~QJsonValue((QJsonValue *)local_198);
        QString::~QString((QString *)&local_170);
        if (*(int *)(local_1e0 + 4) != 0) {
          lVar7 = FUN_14038db40();
          pQVar10 = FUN_14038faa0(lVar7,local_e0,(QString *)&local_1e0);
          QByteArray::operator=(local_1f8,pQVar10);
          QByteArray::~QByteArray(local_e0);
        }
        local_168 = QString::fromAscii_helper("modifier",8);
        pQVar5 = (QJsonValue *)QJsonObject::value(local_1d8,local_198);
        pQVar9 = (QString *)QJsonValue::toString(pQVar5);
        QString::operator=(local_1e8,pQVar9);
        QString::~QString(local_d8);
        QJsonValue::~QJsonValue((QJsonValue *)local_198);
        QString::~QString((QString *)&local_168);
        plVar11 = (longlong *)FUN_14038f480(param_3);
        FUN_140394460(plVar11,local_200);
        QString::~QString(local_1e8);
        QByteArray::~QByteArray(local_1f8);
        QString::~QString((QString *)&local_1e0);
      }
      else {
        bVar4 = QString::operator==(local_210,"patch");
        if ((bVar4) || (bVar4 = QString::operator==(local_210,"invoke"), bVar4)) {
          local_218 = QArrayData::sharedNull();
          FUN_140394580(param_3,&local_218);
          pQVar6 = local_218;
          if (*(int *)local_218 == 0) {
LAB_140393c9a:
            pQVar19 = local_218 +
                      (longlong)*(int *)(local_218 + 4) * 0x20 + *(longlong *)(local_218 + 0x10);
            for (pQVar20 = local_218 + *(longlong *)(local_218 + 0x10); pQVar20 != pQVar19;
                pQVar20 = pQVar20 + 0x20) {
              QString::~QString((QString *)(pQVar20 + 0x18));
              QByteArray::~QByteArray((QByteArray *)(pQVar20 + 8));
            }
            QArrayData::deallocate(pQVar6,0x20,8);
          }
          else if (*(int *)local_218 != -1) {
            LOCK();
            *(int *)local_218 = *(int *)local_218 + -1;
            UNLOCK();
            if (*(int *)local_218 == 0) goto LAB_140393c9a;
          }
          local_150 = QString::fromAscii_helper("data",4);
          pQVar5 = (QJsonValue *)QJsonObject::value(local_1d8,local_198);
          QJsonValue::toArray(pQVar5);
          QJsonValue::~QJsonValue((QJsonValue *)local_198);
          QString::~QString((QString *)&local_150);
          QJsonArray::begin(local_f0);
          QJsonArray::end(local_f0);
          if (local_108 != local_70) {
            do {
              local_98 = local_110;
              local_90 = local_108 * 2;
              bVar4 = QJsonValueRef::isObject((QJsonValueRef *)&local_98);
              if (!bVar4) {
                lVar7 = FUN_1400e1f80();
                puVar12 = FUN_140565240(lVar7,&local_208,2,
                                        "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                                        ,0x4f);
                QTextStream::operator<<((QTextStream *)*puVar12,"Broken kirin data");
                if (local_208 != (undefined8 *)0x0) {
                  (**(code **)*local_208)(local_208,1);
                }
                QJsonArray::~QJsonArray(local_f0);
                QString::~QString(local_210);
                QJsonObject::~QJsonObject(local_1d8);
                goto LAB_14039429d;
              }
              QJsonValueRef::toObject((QJsonValueRef *)&local_98);
              QByteArray::QByteArray(local_1f8);
              QString::QString(local_1e8);
              bVar4 = QString::operator==(local_210,"patch");
              local_200[0] = (bVar4 ^ 1) + 1;
              local_148 = QString::fromAscii_helper("address",7);
              pQVar5 = (QJsonValue *)QJsonObject::value(local_120,(QString *)&local_1c8);
              pQVar9 = (QString *)QJsonValue::toString(pQVar5);
              local_1f0 = QString::toUInt(pQVar9,(bool *)0x0,0x10);
              QString::~QString(local_c0);
              QJsonValue::~QJsonValue((QJsonValue *)&local_1c8);
              QString::~QString((QString *)&local_148);
              local_140 = QString::fromAscii_helper("data",4);
              pQVar5 = (QJsonValue *)QJsonObject::value(local_120,(QString *)&local_1c8);
              pQVar9 = (QString *)QJsonValue::toString(pQVar5);
              QString::toUtf8(pQVar9);
              pQVar10 = (QByteArray *)QByteArray::fromHex(local_80);
              QByteArray::operator=(local_1f8,pQVar10);
              QByteArray::~QByteArray(local_80);
              QByteArray::~QByteArray(local_b0);
              QString::~QString(local_b8);
              QJsonValue::~QJsonValue((QJsonValue *)&local_1c8);
              QString::~QString((QString *)&local_140);
              local_138 = QString::fromAscii_helper("modifier",8);
              pQVar5 = (QJsonValue *)QJsonObject::value(local_120,(QString *)&local_1c8);
              pQVar9 = (QString *)QJsonValue::toString(pQVar5);
              QString::operator=(local_1e8,pQVar9);
              QString::~QString((QString *)&local_208);
              QJsonValue::~QJsonValue((QJsonValue *)&local_1c8);
              QString::~QString((QString *)&local_138);
              if (1 < *(uint *)*param_3) {
                uVar14 = *(uint *)(*param_3 + 8) & 0x7fffffff;
                if (uVar14 == 0) {
                  pQVar6 = QArrayData::allocate(8,8,0,2);
                  *param_3 = (longlong)pQVar6;
                }
                else {
                  FUN_140394bf0(param_3,uVar14,0);
                }
              }
              lVar7 = *param_3;
              lVar7 = *(longlong *)(lVar7 + 0x10) + (longlong)*(int *)(lVar7 + 4) * 8 + lVar7;
              puVar2 = *(uint **)(lVar7 + -8);
              uVar14 = puVar2[2] & 0x7fffffff;
              uVar18 = puVar2[1] + 1;
              if ((*puVar2 < 2) && (uVar18 <= uVar14)) {
                lVar3 = *(longlong *)(lVar7 + -8);
                piVar16 = (int *)((longlong)*(int *)(lVar3 + 4) * 0x20 + *(longlong *)(lVar3 + 0x10)
                                 + lVar3);
                *piVar16 = local_200[0];
                QByteArray::QByteArray((QByteArray *)(piVar16 + 2),local_1f8);
                piVar16[4] = local_1f0;
                QString::QString((QString *)(piVar16 + 6),local_1e8);
              }
              else {
                local_1c8 = CONCAT44(local_1c8._4_4_,local_200[0]);
                QByteArray::QByteArray((QByteArray *)&lStack_1c0,local_1f8);
                local_1b8 = local_1f0;
                QString::QString(local_1b0,local_1e8);
                if (uVar14 < uVar18) {
                  uVar15 = *(int *)(*(longlong *)(lVar7 + -8) + 4) + 1;
                }
                else {
                  uVar15 = *(uint *)(*(longlong *)(lVar7 + -8) + 8) & 0x7fffffff;
                }
                FUN_1403947d0((longlong *)(lVar7 + -8),uVar15,-(uint)(uVar14 < uVar18) & 8);
                lVar3 = *(longlong *)(lVar7 + -8);
                puVar17 = (undefined4 *)
                          ((longlong)*(int *)(lVar3 + 4) * 0x20 + *(longlong *)(lVar3 + 0x10) +
                          lVar3);
                *puVar17 = (undefined4)local_1c8;
                QByteArray::QByteArray((QByteArray *)(puVar17 + 2),(QByteArray *)&lStack_1c0);
                puVar17[4] = local_1b8;
                QString::QString((QString *)(puVar17 + 6),local_1b0);
                QString::~QString(local_1b0);
                QByteArray::~QByteArray((QByteArray *)&lStack_1c0);
              }
              piVar16 = (int *)(*(longlong *)(lVar7 + -8) + 4);
              *piVar16 = *piVar16 + 1;
              QString::~QString(local_1e8);
              QByteArray::~QByteArray(local_1f8);
              QJsonObject::~QJsonObject(local_120);
              local_108 = local_108 + 1;
            } while (local_108 != local_70);
          }
          QJsonArray::~QJsonArray(local_f0);
        }
        else {
          bVar4 = QString::operator==(local_210,"read");
          if (bVar4) {
            local_218 = QArrayData::sharedNull();
            FUN_140394580(param_3,&local_218);
            pQVar6 = local_218;
            if (*(int *)local_218 == 0) {
LAB_140393a8b:
              pQVar19 = local_218 +
                        (longlong)*(int *)(local_218 + 4) * 0x20 + *(longlong *)(local_218 + 0x10);
              for (pQVar20 = local_218 + *(longlong *)(local_218 + 0x10); pQVar20 != pQVar19;
                  pQVar20 = pQVar20 + 0x20) {
                QString::~QString((QString *)(pQVar20 + 0x18));
                QByteArray::~QByteArray((QByteArray *)(pQVar20 + 8));
              }
              QArrayData::deallocate(pQVar6,0x20,8);
            }
            else if (*(int *)local_218 != -1) {
              LOCK();
              *(int *)local_218 = *(int *)local_218 + -1;
              UNLOCK();
              if (*(int *)local_218 == 0) goto LAB_140393a8b;
            }
            QByteArray::QByteArray(local_1f8);
            QString::QString(local_1e8);
            local_200[0] = 0;
            local_160 = QString::fromAscii_helper("modifier",8);
            pQVar5 = (QJsonValue *)QJsonObject::value(local_1d8,local_198);
            pQVar9 = (QString *)QJsonValue::toString(pQVar5);
            QString::operator=(local_1e8,pQVar9);
            QString::~QString(local_d0);
            QJsonValue::~QJsonValue((QJsonValue *)local_198);
            QString::~QString((QString *)&local_160);
            plVar11 = (longlong *)FUN_14038f480(param_3);
            FUN_140394460(plVar11,local_200);
            QString::~QString(local_1e8);
            QByteArray::~QByteArray(local_1f8);
          }
          else {
            bVar4 = QString::operator==(local_210,"action");
            if (!bVar4) {
              lVar7 = FUN_1400e1f80();
              puVar12 = FUN_140565240(lVar7,&local_208,2,
                                      "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                                      ,100);
              QTextStream::operator<<((QTextStream *)*puVar12,"Broken kirin data");
              if (local_208 != (undefined8 *)0x0) {
                (**(code **)*local_208)(local_208,1);
              }
LAB_1403941ab:
              QString::~QString(local_210);
              QJsonObject::~QJsonObject(local_1d8);
              QJsonArray::~QJsonArray(local_1a8);
              uVar13 = FUN_140103bf0((longlong)param_4);
              return uVar13 & 0xffffffffffffff00;
            }
            local_218 = (QArrayData *)&local_1c8;
            if (param_4[1] != 0) {
              LOCK();
              piVar16 = (int *)(param_4[1] + 8);
              *piVar16 = *piVar16 + 1;
              UNLOCK();
            }
            local_1c8 = *param_4;
            lStack_1c0 = param_4[1];
            local_158 = QString::fromAscii_helper("name",4);
            pQVar5 = (QJsonValue *)QJsonObject::value(local_1d8,local_198);
            uVar8 = QJsonValue::toString(pQVar5);
            uVar8 = FUN_1403935d0(uVar8,param_2,param_3,&local_1c8);
            QString::~QString(local_c8);
            QJsonValue::~QJsonValue((QJsonValue *)local_198);
            QString::~QString((QString *)&local_158);
            if ((char)uVar8 == '\0') goto LAB_1403941ab;
          }
        }
      }
      QString::~QString(local_210);
      QJsonObject::~QJsonObject(local_1d8);
      local_f8 = local_f8 + 1;
    } while (local_f8 != local_60);
  }
  QJsonArray::~QJsonArray(local_1a8);
  plVar11 = (longlong *)param_4[1];
  uVar13 = extraout_RAX_00;
  if (plVar11 != (longlong *)0x0) {
    LOCK();
    puVar2 = (uint *)(plVar11 + 1);
    uVar14 = *puVar2;
    uVar13 = (ulonglong)uVar14;
    *puVar2 = *puVar2 - 1;
    UNLOCK();
    if (uVar14 == 1) {
      uVar13 = (**(code **)*plVar11)(plVar11);
      LOCK();
      piVar16 = (int *)((longlong)plVar11 + 0xc);
      iVar1 = *piVar16;
      *piVar16 = *piVar16 + -1;
      UNLOCK();
      if (iVar1 == 1) {
        uVar13 = (**(code **)(*plVar11 + 8))(plVar11);
      }
    }
  }
  return CONCAT71((int7)(uVar13 >> 8),1);
}


/* [VA: 0x140394340 | MOBILeditForensic.exe.c:572563] */
QString * FUN_140394340(undefined8 param_1,QString *param_2,QString *param_3)

{
  int iVar1;
  int iVar2;
  undefined2 *puVar3;
  QString *pQVar4;
  QString *pQVar5;
  QString *pQVar6;
  QString *local_res10 [2];
  QString local_res20 [8];
  QString local_30 [8];
  
  local_res10[0] = param_2;
  puVar3 = (undefined2 *)QChar::QChar((QChar *)local_res10,0x2f);
  iVar1 = QString::indexOf(param_3,*puVar3,0,1);
  puVar3 = (undefined2 *)QChar::QChar((QChar *)local_res10,0x2f);
  iVar2 = QString::indexOf(param_3,*puVar3,iVar1 + 1,1);
  pQVar4 = (QString *)QString::left(param_3,(int)local_30);
  pQVar5 = (QString *)QString::mid(param_3,(int)local_res20,iVar1 + 1);
  pQVar6 = (QString *)QString::mid(param_3,(int)local_res10,iVar2 + 1);
  QString::QString(param_2,pQVar6);
  QString::QString(param_2 + 8,pQVar5);
  QString::QString(param_2 + 0x10,pQVar4);
  QString::~QString((QString *)local_res10);
  QString::~QString(local_res20);
  QString::~QString(local_30);
  return param_2;
}


/* [VA: 0x140394460 | MOBILeditForensic.exe.c:572595] */
void FUN_140394460(longlong *param_1,undefined4 *param_2)

{
  undefined4 uVar1;
  uint *puVar2;
  longlong lVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  uint uVar7;
  QByteArray local_20 [8];
  undefined4 local_18;
  QString local_10 [8];
  
  puVar2 = (uint *)*param_1;
  uVar5 = puVar2[2] & 0x7fffffff;
  uVar7 = puVar2[1] + 1;
  if ((*puVar2 < 2) && (uVar7 <= uVar5)) {
    lVar3 = *param_1;
    FUN_1403886c0((undefined4 *)
                  ((longlong)*(int *)(lVar3 + 4) * 0x20 + *(longlong *)(lVar3 + 0x10) + lVar3),
                  param_2);
  }
  else {
    uVar1 = *param_2;
    QByteArray::QByteArray(local_20,(QByteArray *)(param_2 + 2));
    local_18 = param_2[4];
    QString::QString(local_10,(QString *)(param_2 + 6));
    if (uVar5 < uVar7) {
      uVar4 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar4 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1403947d0(param_1,uVar4,-(uint)(uVar5 < uVar7) & 8);
    lVar3 = *param_1;
    puVar6 = (undefined4 *)
             ((longlong)*(int *)(lVar3 + 4) * 0x20 + *(longlong *)(lVar3 + 0x10) + lVar3);
    *puVar6 = uVar1;
    QByteArray::QByteArray((QByteArray *)(puVar6 + 2),local_20);
    puVar6[4] = local_18;
    QString::QString((QString *)(puVar6 + 6),local_10);
    QString::~QString(local_10);
    QByteArray::~QByteArray(local_20);
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140394580 | MOBILeditForensic.exe.c:572646] */
void FUN_140394580(longlong *param_1,undefined8 *param_2)

{
  uint *puVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  puVar1 = (uint *)*param_1;
  uVar4 = puVar1[2] & 0x7fffffff;
  uVar6 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar4 < uVar6)) {
    if (uVar4 < uVar6) {
      uVar5 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_140394bf0(param_1,uVar5,-(uint)(uVar4 < uVar6) & 8);
  }
  lVar2 = *param_1;
  *(undefined8 *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2) =
       *param_2;
  pQVar3 = QArrayData::sharedNull();
  *param_2 = pQVar3;
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x140394610 | MOBILeditForensic.exe.c:572679] */
int FUN_140394610(void)

{
  int iVar1;
  QByteArray local_res8 [32];
  
  if (DAT_143665aa4 == 0) {
    QMetaObject::normalizedType((char *)local_res8);
    iVar1 = QMetaType::registerNormalizedType(local_res8,FUN_140388d50,FUN_140388cb0,0x18,0x103,0);
    QByteArray::~QByteArray(local_res8);
    DAT_143665aa4 = iVar1;
  }
  return DAT_143665aa4;
}


/* [VA: 0x140394680 | MOBILeditForensic.exe.c:572696] */
int FUN_140394680(void)

{
  int iVar1;
  QByteArray local_res8 [32];
  
  if (DAT_143665aa8 == 0) {
    QMetaObject::normalizedType((char *)local_res8);
    iVar1 = QMetaType::registerNormalizedType(local_res8,&LAB_140388d90,FUN_140388d20,8,0x107,0);
    QByteArray::~QByteArray(local_res8);
    DAT_143665aa8 = iVar1;
  }
  return DAT_143665aa8;
}


/* [VA: 0x1403946f0 | MOBILeditForensic.exe.c:572713] */
int FUN_1403946f0(void)

{
  int iVar1;
  QByteArray local_res8 [32];
  
  if (DAT_143665aa4 == 0) {
    QMetaObject::normalizedType((char *)local_res8);
    iVar1 = QMetaType::registerNormalizedType(local_res8,FUN_140388d50,FUN_140388cb0,0x18,0x103,0);
    QByteArray::~QByteArray(local_res8);
    DAT_143665aa4 = iVar1;
  }
  return DAT_143665aa4;
}


/* [VA: 0x140394760 | MOBILeditForensic.exe.c:572730] */
int FUN_140394760(void)

{
  int iVar1;
  QByteArray local_res8 [32];
  
  if (DAT_143665aa8 == 0) {
    QMetaObject::normalizedType((char *)local_res8);
    iVar1 = QMetaType::registerNormalizedType(local_res8,&LAB_140388d90,FUN_140388d20,8,0x107,0);
    QByteArray::~QByteArray(local_res8);
    DAT_143665aa8 = iVar1;
  }
  return DAT_143665aa8;
}


/* [VA: 0x1403947d0 | MOBILeditForensic.exe.c:572747] */
void FUN_1403947d0(longlong *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  int *piVar4;
  QArrayData *pQVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  QArrayData *pQVar9;
  
  uVar2 = *(uint *)*param_1;
  pQVar5 = QArrayData::allocate(0x20,8,(longlong)param_2,param_3);
  if (pQVar5 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar5 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar3 = *param_1;
  puVar7 = (undefined4 *)(*(longlong *)(lVar3 + 0x10) + lVar3);
  puVar8 = (undefined4 *)
           ((longlong)*(int *)(lVar3 + 4) * 0x20 + *(longlong *)(lVar3 + 0x10) + lVar3);
  if (puVar7 != puVar8) {
    pQVar9 = pQVar5 + *(longlong *)(pQVar5 + 0x10);
    if (uVar2 < 2) {
      do {
        puVar6 = puVar7 + 8;
        *(undefined4 *)pQVar9 = *puVar7;
        QByteArray::QByteArray((QByteArray *)(pQVar9 + 8),(QByteArray *)(puVar7 + 2));
        *(undefined4 *)(pQVar9 + 0x10) = puVar7[4];
        QString::QString((QString *)(pQVar9 + 0x18),(QString *)(puVar7 + 6));
        puVar7 = puVar6;
        pQVar9 = pQVar9 + 0x20;
      } while (puVar6 != puVar8);
    }
    else {
      do {
        puVar6 = puVar7 + 8;
        *(undefined4 *)pQVar9 = *puVar7;
        QByteArray::QByteArray((QByteArray *)(pQVar9 + 8),(QByteArray *)(puVar7 + 2));
        *(undefined4 *)(pQVar9 + 0x10) = puVar7[4];
        QString::QString((QString *)(pQVar9 + 0x18),(QString *)(puVar7 + 6));
        puVar7 = puVar6;
        pQVar9 = pQVar9 + 0x20;
      } while (puVar6 != puVar8);
    }
  }
  *(uint *)(pQVar5 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar5 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar4 = (int *)*param_1;
  if (*piVar4 != 0) {
    if (*piVar4 == -1) goto LAB_14039492e;
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_14039492e;
  }
  FUN_14038ad20(param_1,(QArrayData *)*param_1);
LAB_14039492e:
  *param_1 = (longlong)pQVar5;
  return;
}


/* [VA: 0x140394950 | MOBILeditForensic.exe.c:572814] */
void FUN_140394950(longlong *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  int *piVar4;
  QArrayData *pQVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  QArrayData *pQVar9;
  
  uVar2 = *(uint *)*param_1;
  pQVar5 = QArrayData::allocate(0x18,8,(longlong)param_2,param_3);
  if (pQVar5 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar5 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar3 = *param_1;
  puVar7 = (undefined4 *)(*(longlong *)(lVar3 + 0x10) + lVar3);
  puVar8 = (undefined4 *)
           (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 0x18 + lVar3);
  if (puVar7 != puVar8) {
    pQVar9 = pQVar5 + *(longlong *)(pQVar5 + 0x10);
    if (uVar2 < 2) {
      do {
        puVar6 = puVar7 + 6;
        *(undefined4 *)pQVar9 = *puVar7;
        QString::QString((QString *)(pQVar9 + 8),(QString *)(puVar7 + 2));
        *(undefined4 *)(pQVar9 + 0x10) = puVar7[4];
        puVar7 = puVar6;
        pQVar9 = pQVar9 + 0x18;
      } while (puVar6 != puVar8);
    }
    else {
      do {
        puVar6 = puVar7 + 6;
        *(undefined4 *)pQVar9 = *puVar7;
        QString::QString((QString *)(pQVar9 + 8),(QString *)(puVar7 + 2));
        *(undefined4 *)(pQVar9 + 0x10) = puVar7[4];
        puVar7 = puVar6;
        pQVar9 = pQVar9 + 0x18;
      } while (puVar6 != puVar8);
    }
  }
  *(uint *)(pQVar5 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar5 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar4 = (int *)*param_1;
  if (*piVar4 != 0) {
    if (*piVar4 == -1) goto LAB_140394a90;
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140394a90;
  }
  FUN_14038ada0(param_1,(QArrayData *)*param_1);
LAB_140394a90:
  *param_1 = (longlong)pQVar5;
  return;
}


/* [VA: 0x140394ab0 | MOBILeditForensic.exe.c:572879] */
void FUN_140394ab0(longlong *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  int *piVar4;
  QArrayData *pQVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  QArrayData *pQVar8;
  
  uVar2 = *(uint *)*param_1;
  pQVar5 = QArrayData::allocate(0x18,8,(longlong)param_2,param_3);
  if (pQVar5 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar5 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar3 = *param_1;
  puVar6 = (undefined4 *)(*(longlong *)(lVar3 + 0x10) + lVar3);
  puVar7 = (undefined4 *)
           (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 0x18 + lVar3);
  pQVar8 = pQVar5 + *(longlong *)(pQVar5 + 0x10);
  if (uVar2 < 2) {
    for (; puVar6 != puVar7; puVar6 = puVar6 + 6) {
      *(undefined4 *)pQVar8 = *puVar6;
      QJsonObject::QJsonObject((QJsonObject *)(pQVar8 + 8),(QJsonObject *)(puVar6 + 2));
      pQVar8 = pQVar8 + 0x18;
    }
  }
  else {
    for (; puVar6 != puVar7; puVar6 = puVar6 + 6) {
      *(undefined4 *)pQVar8 = *puVar6;
      QJsonObject::QJsonObject((QJsonObject *)(pQVar8 + 8),(QJsonObject *)(puVar6 + 2));
      pQVar8 = pQVar8 + 0x18;
    }
  }
  *(uint *)(pQVar5 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar5 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar4 = (int *)*param_1;
  if (*piVar4 != 0) {
    if (*piVar4 == -1) goto LAB_140394ba7;
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140394ba7;
  }
  FUN_14038ae10(param_1,(QArrayData *)*param_1);
LAB_140394ba7:
  *param_1 = (longlong)pQVar5;
  return;
}


/* [VA: 0x140394bf0 | MOBILeditForensic.exe.c:572935] */
void FUN_140394bf0(longlong *param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  longlong lVar4;
  int *piVar5;
  longlong lVar6;
  longlong lVar7;
  undefined4 *puVar8;
  QArrayData *pQVar9;
  QArrayData *pQVar10;
  QArrayData *pQVar11;
  QArrayData *pQVar12;
  undefined4 *puVar13;
  longlong *plVar14;
  longlong *plVar15;
  longlong *_Src;
  
  uVar1 = *(uint *)*param_1;
  pQVar9 = QArrayData::allocate(8,8,(longlong)param_2,param_3);
  if (pQVar9 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar9 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar4 = *param_1;
  _Src = (longlong *)(*(longlong *)(lVar4 + 0x10) + lVar4);
  plVar14 = (longlong *)(*(longlong *)(lVar4 + 0x10) + (longlong)*(int *)(lVar4 + 4) * 8 + lVar4);
  pQVar11 = pQVar9 + *(longlong *)(pQVar9 + 0x10);
  if (1 < uVar1) {
    while (plVar15 = _Src, pQVar10 = pQVar11, plVar15 != plVar14) {
      pQVar11 = pQVar10 + 8;
      _Src = plVar15 + 1;
      piVar5 = (int *)*plVar15;
      if (*piVar5 == 0) {
        uVar2 = *(uint *)(*plVar15 + 8);
        if ((int)uVar2 < 0) {
          pQVar12 = QArrayData::allocate(0x20,8,uVar2 & 0x7fffffff,0);
          *(QArrayData **)pQVar10 = pQVar12;
          if (pQVar12 == (QArrayData *)0x0) {
            qBadAlloc();
          }
          *(uint *)(*(longlong *)pQVar10 + 8) = *(uint *)(*(longlong *)pQVar10 + 8) | 0x80000000;
        }
        else {
          pQVar12 = QArrayData::allocate(0x20,8,(longlong)*(int *)(*plVar15 + 4),0);
          *(QArrayData **)pQVar10 = pQVar12;
          if (pQVar12 == (QArrayData *)0x0) {
            qBadAlloc();
          }
        }
        lVar4 = *(longlong *)pQVar10;
        if ((*(uint *)(lVar4 + 8) & 0x7fffffff) != 0) {
          lVar6 = *plVar15;
          lVar7 = *(longlong *)(lVar6 + 0x10);
          iVar3 = *(int *)(lVar6 + 4);
          puVar8 = (undefined4 *)(*(longlong *)(lVar4 + 0x10) + lVar4);
          for (puVar13 = (undefined4 *)(lVar7 + lVar6);
              puVar13 != (undefined4 *)((longlong)iVar3 * 0x20 + lVar7 + lVar6);
              puVar13 = puVar13 + 8) {
            *puVar8 = *puVar13;
            QByteArray::QByteArray((QByteArray *)(puVar8 + 2),(QByteArray *)(puVar13 + 2));
            puVar8[4] = puVar13[4];
            QString::QString((QString *)(puVar8 + 6),(QString *)(puVar13 + 6));
            puVar8 = puVar8 + 8;
          }
          *(undefined4 *)(*(longlong *)pQVar10 + 4) = *(undefined4 *)(*plVar15 + 4);
        }
      }
      else {
        if (*piVar5 != -1) {
          LOCK();
          *piVar5 = *piVar5 + 1;
          UNLOCK();
        }
        *(longlong *)pQVar10 = *plVar15;
      }
    }
  }
  else {
    memcpy(pQVar9 + *(longlong *)(pQVar9 + 0x10),_Src,
           (longlong)plVar14 - (longlong)_Src & 0xfffffffffffffff8);
  }
  *(uint *)(pQVar9 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar9 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar5 = (int *)*param_1;
  if (*piVar5 != 0) {
    if (*piVar5 == -1) goto LAB_140394e4c;
    LOCK();
    iVar3 = *piVar5;
    *piVar5 = *piVar5 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_140394e4c;
  }
  if ((param_2 == 0) || (1 < uVar1)) {
    FUN_14038ae80(param_1,(QArrayData *)*param_1);
  }
  else {
    QArrayData::deallocate((QArrayData *)*param_1,8,8);
  }
LAB_140394e4c:
  *param_1 = (longlong)pQVar9;
  return;
}


/* [VA: 0x140394e60 | MOBILeditForensic.exe.c:573043] */
void FUN_140394e60(longlong *param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  longlong lVar3;
  int *piVar4;
  QArrayData *pQVar5;
  QByteArray *_Src;
  QByteArray *this;
  QByteArray *pQVar6;
  
  uVar2 = *(uint *)*param_1;
  pQVar5 = QArrayData::allocate(8,8,(longlong)param_2,param_3);
  if (pQVar5 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar5 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar3 = *param_1;
  _Src = (QByteArray *)(*(longlong *)(lVar3 + 0x10) + lVar3);
  pQVar6 = (QByteArray *)(*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 8 + lVar3);
  this = (QByteArray *)(pQVar5 + *(longlong *)(pQVar5 + 0x10));
  if (1 < uVar2) {
    for (; _Src != pQVar6; _Src = _Src + 8) {
      QByteArray::QByteArray(this,_Src);
      this = this + 8;
    }
  }
  else {
    memcpy(this,_Src,(longlong)pQVar6 - (longlong)_Src & 0xfffffffffffffff8);
  }
  *(uint *)(pQVar5 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar5 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar4 = (int *)*param_1;
  if (*piVar4 != 0) {
    if (*piVar4 == -1) goto LAB_140394f83;
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140394f83;
  }
  if ((param_2 == 0) || (1 < uVar2)) {
    FUN_14038af10(param_1,(QArrayData *)*param_1);
  }
  else {
    QArrayData::deallocate((QArrayData *)*param_1,8,8);
  }
LAB_140394f83:
  *param_1 = (longlong)pQVar5;
  return;
}


/* [VA: 0x140394fa0 | MOBILeditForensic.exe.c:573098] */
QString * FUN_140394fa0(QString *param_1,int param_2)

{
  int iVar1;
  QArrayData *pQVar2;
  QArrayData *pQVar3;
  QString local_18 [8];
  int local_10;
  
  if (1 < *(uint *)DAT_143665ae0) {
    if ((*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff) == 0) {
      DAT_143665ae0 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394950((longlong *)&DAT_143665ae0,*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff,0);
    }
  }
  pQVar3 = DAT_143665ae0 +
           *(longlong *)(DAT_143665ae0 + 0x10) + (longlong)*(int *)(DAT_143665ae0 + 4) * 0x18;
  if (1 < *(uint *)DAT_143665ae0) {
    if ((*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff) == 0) {
      DAT_143665ae0 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_140394950((longlong *)&DAT_143665ae0,*(uint *)(DAT_143665ae0 + 8) & 0x7fffffff,0);
    }
  }
  for (pQVar2 = DAT_143665ae0 + *(longlong *)(DAT_143665ae0 + 0x10); pQVar2 != pQVar3;
      pQVar2 = pQVar2 + 0x18) {
    iVar1 = *(int *)pQVar2;
    QString::QString(local_18,(QString *)(pQVar2 + 8));
    local_10 = *(int *)(pQVar2 + 0x10);
    QString::~QString(local_18);
    if (iVar1 == param_2) break;
  }
  QString::QString(param_1,(QString *)(pQVar2 + 8));
  return param_1;
}


/* [VA: 0x140395100 | MOBILeditForensic.exe.c:573139] */
void FUN_140395100(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  longlong *plVar3;
  int iVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  void *pvVar8;
  undefined8 *local_res8;
  void *local_28 [3];
  ulonglong local_10;
  
  if (*(longlong *)(param_1 + 0x48) != 0) {
    iVar4 = sqlite3_close();
    if (iVar4 != 0) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                             ,0x1d6);
      QTextStream::operator<<((QTextStream *)*puVar6,"Cannot close db with unlocking");
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    lVar5 = FUN_14038dac0();
    puVar6 = (undefined8 *)(param_1 + 0x28);
    FUN_1405d7af0(lVar5,puVar6);
    lVar5 = FUN_14038dac0();
    puVar7 = FUN_1403878f0(local_28,puVar6,"-journal");
    FUN_1405d7af0(lVar5,puVar7);
    if (0xf < local_10) {
      pvVar8 = local_28[0];
      if ((0xfff < local_10 + 1) &&
         (pvVar8 = *(void **)((longlong)local_28[0] + -8),
         0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    lVar5 = FUN_14038dac0();
    puVar7 = FUN_1403878f0(local_28,puVar6,&DAT_141cdee94);
    FUN_1405d7af0(lVar5,puVar7);
    if (0xf < local_10) {
      pvVar8 = local_28[0];
      if ((0xfff < local_10 + 1) &&
         (pvVar8 = *(void **)((longlong)local_28[0] + -8),
         0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    lVar5 = FUN_14038dac0();
    puVar7 = FUN_1403878f0(local_28,puVar6,&DAT_141cdee9c);
    FUN_1405d7af0(lVar5,puVar7);
    if (0xf < local_10) {
      pvVar8 = local_28[0];
      if ((0xfff < local_10 + 1) &&
         (pvVar8 = *(void **)((longlong)local_28[0] + -8),
         0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    *(undefined8 *)(param_1 + 0x38) = 0;
    if (0xf < *(ulonglong *)(param_1 + 0x40)) {
      puVar6 = (undefined8 *)*puVar6;
    }
    *(undefined1 *)puVar6 = 0;
    *(undefined8 *)(param_1 + 0x48) = 0;
  }
  if (*(longlong *)(param_1 + 0x18) != 0) {
    *(undefined8 *)(param_1 + 0x18) = 0;
    plVar3 = *(longlong **)(param_1 + 0x20);
    *(undefined8 *)(param_1 + 0x20) = 0;
    if (plVar3 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar3 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar3)(plVar3);
        LOCK();
        piVar2 = (int *)((longlong)plVar3 + 0xc);
        iVar4 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plVar3 + 8))(plVar3);
        }
      }
    }
  }
  return;
}


/* [VA: 0x140395340 | MOBILeditForensic.exe.c:573243] */
QJsonObject * FUN_140395340(longlong param_1,QJsonObject *param_2,undefined8 param_3)

{
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined2 *puVar4;
  QString *this;
  QTextStream *this_00;
  char *pcVar5;
  QJsonDocument *this_01;
  QJsonObject *pQVar6;
  undefined8 ****ppppuVar7;
  undefined8 *local_res8;
  QJsonObject *local_res10;
  undefined8 in_stack_ffffffffffffff78;
  undefined4 uVar8;
  undefined8 local_78;
  QTypedArrayData<> *local_70;
  undefined8 *local_68;
  QString local_60 [8];
  QByteArray local_58 [8];
  QJsonObject local_50 [16];
  undefined8 ***local_40 [3];
  ulonglong local_28;
  
  uVar8 = (undefined4)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  local_res10 = param_2;
  QJsonObject::QJsonObject(param_2);
  if (*(longlong *)(param_1 + 0x48) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x242);
    QTextStream::operator<<
              ((QTextStream *)*puVar3,"Database has to be opened to get unlocking data");
    if (local_res8 == (undefined8 *)0x0) {
      return param_2;
    }
    (**(code **)*local_res8)(local_res8,1);
    return param_2;
  }
  local_70 = QString::fromAscii_helper
                       ("SELECT data FROM unlockingsData WHERE unlockingsDataId=%1",0x39);
  puVar4 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
  this = (QString *)QString::arg((QString *)&local_70,local_60,param_3,0,CONCAT44(uVar8,10),*puVar4)
  ;
  QString::toStdString(this);
  QString::~QString(local_60);
  QString::~QString((QString *)&local_70);
  ppppuVar7 = local_40;
  if (0xf < local_28) {
    ppppuVar7 = (undefined8 ****)local_40[0];
  }
  iVar1 = sqlite3_prepare_v2(*(undefined8 *)(param_1 + 0x48),ppppuVar7,0xffffffff,&local_78,0);
  if (iVar1 == 0) {
    iVar1 = sqlite3_step(local_78);
    if (iVar1 == 100) {
      pcVar5 = (char *)sqlite3_column_text(local_78,0);
      QByteArray::QByteArray((QByteArray *)&local_68,pcVar5,-1);
      this_01 = (QJsonDocument *)QJsonDocument::fromJson(local_58,(QJsonParseError *)&local_68);
      pQVar6 = (QJsonObject *)QJsonDocument::object(this_01);
      QJsonObject::operator=(param_2,pQVar6);
      QJsonObject::~QJsonObject(local_50);
      QJsonDocument::~QJsonDocument((QJsonDocument *)local_58);
      QByteArray::~QByteArray((QByteArray *)&local_68);
    }
    sqlite3_finalize(local_78);
    if (local_28 < 0x10) {
      return param_2;
    }
    if (local_28 + 1 < 0x1000) goto LAB_14039550b;
    lVar2 = (longlong)local_40[0] - (longlong)local_40[0][-1];
    local_40[0] = (undefined8 ***)local_40[0][-1];
  }
  else {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_68,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\UnlockingPackage.cpp"
                           ,0x249);
    this_00 = QTextStream::operator<<
                        ((QTextStream *)*puVar3,"Cannot prepare statement to get unlocking data: ");
    pcVar5 = (char *)sqlite3_errmsg(*(undefined8 *)(param_1 + 0x48));
    QTextStream::operator<<(this_00,pcVar5);
    if (local_68 != (undefined8 *)0x0) {
      (**(code **)*local_68)(local_68,1);
    }
    if (local_28 < 0x10) {
      return param_2;
    }
    if (local_28 + 1 < 0x1000) goto LAB_14039550b;
    lVar2 = (longlong)local_40[0] - (longlong)local_40[0][-1];
    local_40[0] = (undefined8 ***)local_40[0][-1];
  }
  if (0x1f < lVar2 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14039550b:
  thunk_FUN_140e3676c(local_40[0]);
  return param_2;
}


/* [VA: 0x1403955f0 | MOBILeditForensic.exe.c:573348] */
QJsonObject * FUN_1403955f0(QVariant *param_1,QJsonObject *param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  QJsonObject *pQVar4;
  QJsonObject local_20 [16];
  code *local_10;
  
  iVar2 = FUN_140394610();
  iVar3 = QVariant::userType(param_1);
  if (iVar2 == iVar3) {
    pQVar4 = QVariant::constData(param_1);
    FUN_140395b90(param_2,pQVar4);
    return param_2;
  }
  QJsonObject::QJsonObject(local_20);
  local_10 = shared_null_exref;
  bVar1 = QVariant::convert(param_1,iVar2,local_20);
  if (bVar1) {
    QJsonObject::QJsonObject(param_2,local_20);
    *(code **)(param_2 + 0x10) = local_10;
    local_10 = shared_null_exref;
  }
  else {
    *(undefined8 *)param_2 = 0;
    *(undefined8 *)(param_2 + 8) = 0;
    *(undefined8 *)(param_2 + 0x10) = 0;
    QJsonObject::QJsonObject(param_2);
    *(code **)(param_2 + 0x10) = shared_null_exref;
  }
  FUN_140388740(&local_10);
  QJsonObject::~QJsonObject(local_20);
  return param_2;
}


/* [VA: 0x1403956e0 | MOBILeditForensic.exe.c:573387] */
undefined8 * FUN_1403956e0(undefined8 *param_1,longlong *param_2)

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


/* [VA: 0x140395800 | MOBILeditForensic.exe.c:573465] */
undefined8 * FUN_140395800(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = 0;
  param_1[1] = 0;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *param_1 = *param_2;
  param_1[1] = param_2[1];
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


/* [VA: 0x140395890 | MOBILeditForensic.exe.c:573509] */
QObject * FUN_140395890(QObject *param_1)

{
  undefined8 *puVar1;
  QTypedArrayData<> *pQVar2;
  QString *pQVar3;
  void *pvVar4;
  undefined8 *puVar5;
  QJsonObject *local_res18;
  QString local_res20 [8];
  void *local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  ulonglong uStack_78;
  longlong local_70 [4];
  longlong local_50 [5];
  
  puVar5 = (undefined8 *)0x0;
  local_80 = 5;
  uStack_78 = 7;
  local_90 = (void *)0x6e006f00680070;
  uStack_88 = 0x65;
  FUN_1400ee6e0(local_70,&local_90);
  if (7 < uStack_78) {
    pvVar4 = local_90;
    if ((0xfff < uStack_78 * 2 + 2) &&
       (pvVar4 = *(void **)((longlong)local_90 + -8),
       0x1f < (ulonglong)((longlong)local_90 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  FUN_1400ee6e0(local_50,local_70);
  FUN_1400ec880(local_70);
  FUN_140bb6ff0(param_1,local_50);
  FUN_1400ec880(local_50);
  *(undefined ***)param_1 = qunlocking::CExynosSource::vftable;
  *(undefined8 *)(param_1 + 0x48) = 0;
  puVar1 = (undefined8 *)FUN_140e361a4(0x40);
  if (puVar1 != (undefined8 *)0x0) {
    pQVar2 = QString::fromAscii_helper("Odin",4);
    *puVar1 = pQVar2;
    local_res18 = (QJsonObject *)(puVar1 + 1);
    QJsonObject::QJsonObject(local_res18);
    puVar1[3] = shared_null_exref;
    QString::QString((QString *)(puVar1 + 4));
    QString::QString((QString *)(puVar1 + 5));
    QString::QString((QString *)(puVar1 + 6));
    *(undefined1 *)(puVar1 + 7) = 0;
    pQVar3 = FUN_14059cef0(local_res20);
    QString::fromUtf8((char *)&local_res18,0x41ce0438);
    QString::append((QString *)&local_res18,pQVar3);
    QString::operator=((QString *)(puVar1 + 4),(QString *)&local_res18);
    QString::~QString((QString *)&local_res18);
    QString::~QString(local_res20);
    puVar5 = puVar1;
  }
  pQVar3 = *(QString **)(param_1 + 0x48);
  *(undefined8 **)(param_1 + 0x48) = puVar5;
  if (pQVar3 != (QString *)0x0) {
    QString::~QString(pQVar3 + 0x30);
    QString::~QString(pQVar3 + 0x28);
    QString::~QString(pQVar3 + 0x20);
    FUN_140388740((undefined8 *)(pQVar3 + 0x18));
    QJsonObject::~QJsonObject((QJsonObject *)(pQVar3 + 8));
    QString::~QString(pQVar3);
    thunk_FUN_140e3676c(pQVar3);
  }
  return param_1;
}


/* [VA: 0x140395ab0 | MOBILeditForensic.exe.c:573583] */
undefined8 * FUN_140395ab0(undefined8 *param_1)

{
  QTypedArrayData<> *pQVar1;
  QString *pQVar2;
  QJsonObject *local_res18;
  QString local_res20 [8];
  
  pQVar1 = QString::fromAscii_helper("Odin",4);
  *param_1 = pQVar1;
  local_res18 = (QJsonObject *)(param_1 + 1);
  QJsonObject::QJsonObject(local_res18);
  param_1[3] = shared_null_exref;
  QString::QString((QString *)(param_1 + 4));
  QString::QString((QString *)(param_1 + 5));
  QString::QString((QString *)(param_1 + 6));
  *(undefined1 *)(param_1 + 7) = 0;
  pQVar2 = FUN_14059cef0(local_res20);
  QString::fromUtf8((char *)&local_res18,0x41ce0438);
  QString::append((QString *)&local_res18,pQVar2);
  QString::operator=((QString *)(param_1 + 4),(QString *)&local_res18);
  QString::~QString((QString *)&local_res18);
  QString::~QString(local_res20);
  return param_1;
}


/* [VA: 0x140395b90 | MOBILeditForensic.exe.c:573611] */
QJsonObject * FUN_140395b90(QJsonObject *param_1,QJsonObject *param_2)

{
  int *piVar1;
  QMapDataBase *pQVar2;
  QMapNodeBase *pQVar3;
  
  QJsonObject::QJsonObject(param_1,param_2);
  piVar1 = *(int **)(param_2 + 0x10);
  if (*piVar1 == 0) {
    pQVar2 = QMapDataBase::createData();
    *(QMapDataBase **)(param_1 + 0x10) = pQVar2;
    if (*(Color **)(*(longlong *)(param_2 + 0x10) + 0x10) != (Color *)0x0) {
      pQVar3 = FUN_14038a420(*(Color **)(*(longlong *)(param_2 + 0x10) + 0x10),pQVar2);
      *(QMapNodeBase **)(*(longlong *)(param_1 + 0x10) + 0x10) = pQVar3;
      QMapNodeBase::setParent
                (*(QMapNodeBase **)(*(longlong *)(param_1 + 0x10) + 0x10),
                 (QMapNodeBase *)(*(longlong *)(param_1 + 0x10) + 8));
      QMapDataBase::recalcMostLeftNode(*(QMapDataBase **)(param_1 + 0x10));
    }
  }
  else {
    if (*piVar1 != -1) {
      LOCK();
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(param_2 + 0x10);
  }
  return param_1;
}


/* [VA: 0x140395c20 | MOBILeditForensic.exe.c:573645] */
undefined8 * FUN_140395c20(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = std::bad_weak_ptr::vftable;
  return param_1;
}


/* [VA: 0x140395c60 | MOBILeditForensic.exe.c:573658] */
undefined8 * FUN_140395c60(undefined8 *param_1)

{
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = std::bad_weak_ptr::vftable;
  return param_1;
}


/* [VA: 0x140395c90 | MOBILeditForensic.exe.c:573669] */
void FUN_140395c90(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  undefined8 *puVar5;
  longlong lVar6;
  bool bVar7;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18 [2];
  
  if ((char)param_1[1] != '\0') {
    lVar6 = *param_1;
    lVar1 = *(longlong *)(lVar6 + 0x48);
    local_28 = 0;
    uStack_20 = 0;
    lVar2 = *(longlong *)(lVar6 + 0x18);
    if (lVar2 == 0) {
LAB_140395d03:
                    // WARNING: Subroutine does not return
      FUN_1403970f0();
    }
    iVar3 = *(int *)(lVar2 + 8);
    do {
      if (iVar3 == 0) goto LAB_140395d03;
      LOCK();
      iVar4 = *(int *)(lVar2 + 8);
      bVar7 = iVar3 == iVar4;
      if (bVar7) {
        *(int *)(lVar2 + 8) = iVar3 + 1;
        iVar4 = iVar3;
      }
      UNLOCK();
      iVar3 = iVar4;
    } while (!bVar7);
    local_28 = *(undefined8 *)(lVar6 + 0x10);
    uStack_20 = *(undefined8 *)(lVar6 + 0x18);
    puVar5 = FUN_140395800(local_18,&local_28);
    FUN_140397620(lVar1,puVar5,lVar6,param_4);
  }
  return;
}


/* [VA: 0x140395d10 | MOBILeditForensic.exe.c:573717] */
void FUN_140395d10(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  undefined8 *puVar5;
  longlong lVar6;
  bool bVar7;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18 [2];
  
  if ((char)param_1[1] != '\0') {
    lVar6 = *param_1;
    lVar1 = *(longlong *)(lVar6 + 0x48);
    local_28 = 0;
    uStack_20 = 0;
    lVar2 = *(longlong *)(lVar6 + 0x18);
    if (lVar2 == 0) {
LAB_140395d83:
                    // WARNING: Subroutine does not return
      FUN_1403970f0();
    }
    iVar3 = *(int *)(lVar2 + 8);
    do {
      if (iVar3 == 0) goto LAB_140395d83;
      LOCK();
      iVar4 = *(int *)(lVar2 + 8);
      bVar7 = iVar3 == iVar4;
      if (bVar7) {
        *(int *)(lVar2 + 8) = iVar3 + 1;
        iVar4 = iVar3;
      }
      UNLOCK();
      iVar3 = iVar4;
    } while (!bVar7);
    local_28 = *(undefined8 *)(lVar6 + 0x10);
    uStack_20 = *(undefined8 *)(lVar6 + 0x18);
    puVar5 = FUN_140395800(local_18,&local_28);
    FUN_140397620(lVar1,puVar5,lVar6,param_4);
  }
  return;
}


/* [VA: 0x140395db0 | MOBILeditForensic.exe.c:573765] */
void FUN_140395db0(undefined8 *param_1)

{
  QString *this;
  
  this = (QString *)*param_1;
  if (this != (QString *)0x0) {
    QString::~QString(this + 0x30);
    QString::~QString(this + 0x28);
    QString::~QString(this + 0x20);
    FUN_140388740((undefined8 *)(this + 0x18));
    QJsonObject::~QJsonObject((QJsonObject *)(this + 8));
    QString::~QString(this);
    thunk_FUN_140e3676c(this);
  }
  return;
}


/* [VA: 0x140395e20 | MOBILeditForensic.exe.c:573785] */
void FUN_140395e20(QObject *param_1)

{
  QObject *pQVar1;
  QString *pQVar2;
  QString local_res8 [8];
  
  *(undefined ***)param_1 = qunlocking::CExynosSource::vftable;
  pQVar1 = DAT_143665618;
  pQVar2 = (QString *)(*(longlong *)(param_1 + 0x48) + 0x28);
  if ((*(int *)(*(longlong *)pQVar2 + 4) != 0) &&
     (*(char *)(*(longlong *)(param_1 + 0x48) + 0x38) != '\0')) {
    pQVar2 = (QString *)QString::QString(local_res8,pQVar2);
    FUN_14034f3d0(pQVar1,pQVar2);
  }
  FUN_140395db0((undefined8 *)(param_1 + 0x48));
  FUN_140bb71b0(param_1);
  return;
}


/* [VA: 0x140395ec0 | MOBILeditForensic.exe.c:573807] */
void FUN_140395ec0(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  QObject *pQVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  QVariant *this;
  int *piVar8;
  QSlotObjectBase *local_res18;
  undefined4 local_res20;
  QVariant local_28 [16];
  
  lVar7 = FUN_140111d50(param_2,param_2,param_3,param_4);
  local_res20 = 0x32;
  this = (QVariant *)FUN_140bbcf00(lVar7,local_28);
  iVar5 = FUN_1401079c0();
  iVar6 = QVariant::userType(this);
  if (iVar5 == iVar6) {
    piVar8 = QVariant::constData(this);
    iVar5 = *piVar8;
  }
  else {
    local_res18 = (QSlotObjectBase *)((ulonglong)local_res18 & 0xffffffff00000000);
    bVar4 = QVariant::convert(this,iVar5,&local_res18);
    iVar5 = 0;
    if (bVar4) {
      iVar5 = (int)local_res18;
    }
  }
  QVariant::~QVariant(local_28);
  if (iVar5 == 0x13) {
    plVar1 = (longlong *)*param_1;
    if (param_2[1] != 0) {
      LOCK();
      piVar8 = (int *)(param_2[1] + 8);
      *piVar8 = *piVar8 + 1;
      UNLOCK();
    }
    lVar7 = param_2[1];
    *plVar1 = *param_2;
    plVar2 = (longlong *)plVar1[1];
    plVar1[1] = lVar7;
    if (plVar2 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar2 + 1;
      lVar7 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)*plVar2)(plVar2);
        LOCK();
        piVar8 = (int *)((longlong)plVar2 + 0xc);
        iVar5 = *piVar8;
        *piVar8 = *piVar8 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          (**(code **)(*plVar2 + 8))(plVar2);
        }
      }
    }
    pQVar3 = (QObject *)param_1[1];
    local_res18 = (QSlotObjectBase *)FUN_140e361a4(0x18);
    if (local_res18 != (QSlotObjectBase *)0x0) {
      *(undefined4 *)local_res18 = 1;
      *(undefined1 **)(local_res18 + 8) = &LAB_1401206d0;
      *(code **)(local_res18 + 0x10) = FUN_140595330;
    }
    QMetaObject::invokeMethodImpl(pQVar3,local_res18,0,(void *)0x0);
  }
  plVar1 = (longlong *)param_2[1];
  if (plVar1 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar1 + 1;
    lVar7 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar1)(plVar1);
      LOCK();
      piVar8 = (int *)((longlong)plVar1 + 0xc);
      iVar5 = *piVar8;
      *piVar8 = *piVar8 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar1 + 8))(plVar1);
      }
    }
  }
  return;
}


/* [VA: 0x140396030 | MOBILeditForensic.exe.c:573904] */
void FUN_140396030(longlong *param_1,void **param_2,TypeDescriptor *param_3,TypeDescriptor *param_4)

{
  int *piVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  char cVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  QObject *pQVar9;
  QObject *pQVar10;
  longlong *plVar11;
  code *pcVar12;
  QVariant *this;
  longlong *plVar13;
  longlong lVar14;
  code *pcVar15;
  QObject *pQVar16;
  QTypedArrayData<> *pQVar17;
  undefined2 *puVar18;
  QString *pQVar19;
  undefined8 *puVar20;
  undefined ***pppuVar21;
  QObject *pQVar22;
  undefined8 uVar23;
  bool bVar24;
  undefined8 local_res18;
  longlong *local_res20;
  undefined4 uVar25;
  uint in_stack_fffffffffffff91c;
  QObject *local_6c8 [2];
  code *local_6b8;
  undefined8 uStack_6b0;
  QTypedArrayData<> *local_6a8;
  QObject *local_6a0;
  code *local_698;
  longlong *local_690;
  code **local_688;
  QObject *local_680;
  code *local_678;
  Connection local_670 [8];
  QString local_668 [16];
  code *local_658;
  longlong *plStack_650;
  QObject local_648 [16];
  QEventLoop local_638 [24];
  QMutex local_620 [48];
  undefined **local_5f0 [7];
  undefined ***local_5b8;
  undefined8 local_5b0 [5];
  undefined8 local_588 [6];
  undefined4 local_558;
  undefined2 local_554;
  ulonglong local_550;
  undefined4 local_548;
  undefined2 local_544;
  undefined2 local_350;
  undefined2 local_1be;
  
  pQVar16 = (QObject *)0x0;
  local_res18._0_4_ = 0;
  uVar8 = FUN_140397b80(param_1,param_2,param_3,param_4);
  if ((char)uVar8 == '\0') {
    QString::QString((QString *)&local_res18,"Device in Odin already connected");
    FUN_140103940(local_5b0,(QString *)&local_res18,0xb7);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_5b0,(ThrowInfo *)&DAT_1434a1fe0);
  }
  FUN_140595280(local_648,0xffffffff);
  local_6a8 = (QTypedArrayData<> *)FUN_140595330;
  local_6c8[0] = (QObject *)FUN_1405667f0;
  local_6a0 = (QObject *)FUN_140e361a4(0x18);
  pQVar9 = pQVar16;
  if (local_6a0 != (QObject *)0x0) {
    *(undefined4 *)local_6a0 = 1;
    *(undefined1 **)(local_6a0 + 8) = &LAB_1401206d0;
    *(QTypedArrayData<> **)(local_6a0 + 0x10) = local_6a8;
    pQVar9 = local_6a0;
  }
  QObject::connectImpl
            ((QObject *)&local_res18,param_2,(QObject *)local_6c8,(void **)local_648,
             (QSlotObjectBase *)&local_6a8,(ConnectionType)pQVar9,
             (int *)((ulonglong)in_stack_fffffffffffff91c << 0x20),(QMetaObject *)0x0);
  if (CONCAT44(local_res18._4_4_,(undefined4)local_res18) != 0) {
    QMetaObject::Connection::isConnected_helper((Connection *)&local_res18);
  }
  QMetaObject::Connection::~Connection((Connection *)&local_res18);
  local_658 = (code *)0x0;
  plStack_650 = (longlong *)0x0;
  local_6b8 = FUN_140bf2050;
  uStack_6b0 = (longlong *)((ulonglong)uStack_6b0._4_4_ << 0x20);
  if (DAT_143664af0 == (QObject *)0x0) {
    local_698 = (code *)&DAT_143664bb8;
    local_690 = (longlong *)CONCAT71(local_690._1_7_,1);
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664bb8);
    if (DAT_143664af0 == (QObject *)0x0) {
      local_6c8[0] = (QObject *)FUN_140e361a4(0x50);
      pQVar9 = pQVar16;
      if (local_6c8[0] != (QObject *)0x0) {
        pQVar9 = FUN_140be4020(local_6c8[0]);
      }
      DAT_143664be0 = 1;
      DAT_143664af0 = pQVar9;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664bb8);
  }
  pQVar9 = DAT_143664af0;
  local_6c8[0] = (QObject *)FUN_140e361a4(0x20);
  pQVar10 = pQVar16;
  if (local_6c8[0] != (QObject *)0x0) {
    *(undefined4 *)local_6c8[0] = 1;
    *(code **)(local_6c8[0] + 8) = FUN_140397ac0;
    *(code ***)(local_6c8[0] + 0x10) = &local_658;
    *(QObject **)(local_6c8[0] + 0x18) = local_648;
    pQVar10 = local_6c8[0];
  }
  QObject::connectImpl
            ((QObject *)&local_res18,(void **)pQVar9,(QObject *)&local_6b8,(void **)pQVar9,
             (QSlotObjectBase *)0x0,(ConnectionType)pQVar10,
             (int *)CONCAT44(in_stack_fffffffffffff91c,1),(QMetaObject *)0x0);
  local_688 = &local_698;
  local_6a8 = (QTypedArrayData<> *)&local_678;
  local_698 = (code *)*param_1;
  QMetaObject::Connection::Connection((Connection *)&local_690,(Connection *)&local_res18);
  local_678 = local_698;
  QMetaObject::Connection::Connection(local_670,(Connection *)&local_690);
  local_6c8[0] = (QObject *)destroyed_exref;
  pQVar10 = (QObject *)FUN_140e361a4(0x20);
  pQVar9 = pQVar16;
  local_680 = pQVar10;
  if (pQVar10 != (QObject *)0x0) {
    local_6b8 = local_678;
    QMetaObject::Connection::Connection((Connection *)&uStack_6b0,local_670);
    *(undefined4 *)pQVar10 = 1;
    *(code **)(pQVar10 + 8) = FUN_140397b30;
    *(code **)(pQVar10 + 0x10) = local_6b8;
    QMetaObject::Connection::Connection((Connection *)(pQVar10 + 0x18),(Connection *)&uStack_6b0);
    QMetaObject::Connection::~Connection((Connection *)&uStack_6b0);
    pQVar9 = pQVar10;
  }
  uVar25 = 0;
  pQVar22 = local_648;
  pQVar10 = (QObject *)local_6c8;
  QObject::connectImpl
            ((QObject *)&local_6a0,(void **)local_648,pQVar10,(void **)pQVar22,
             (QSlotObjectBase *)0x0,(ConnectionType)pQVar9,
             (int *)CONCAT44(in_stack_fffffffffffff91c,1),(QMetaObject *)0x0);
  QMetaObject::Connection::~Connection(local_670);
  bVar24 = false;
  QMetaObject::Connection::~Connection((Connection *)&local_690);
  QMetaObject::Connection::~Connection((Connection *)&local_6a0);
  QMetaObject::Connection::~Connection((Connection *)&local_res18);
  local_5f0[0] = std::_Func_impl_no_alloc<>::vftable;
  local_5b8 = local_5f0;
  pppuVar21 = local_5f0;
  FUN_140595360(local_648,(longlong *)pppuVar21);
  if (*(char *)(param_2 + 2) == '\0') {
    pcVar12 = local_658;
    if (local_658 == (code *)0x0) {
      plVar11 = FUN_140bbc000(&local_6b8,pppuVar21,pQVar10,pQVar22);
      pcVar12 = (code *)FUN_140111d50(plVar11,pppuVar21,pQVar10,pQVar22);
      plVar11 = uStack_6b0;
      if (uStack_6b0 != (longlong *)0x0) {
        LOCK();
        plVar13 = uStack_6b0 + 1;
        lVar14 = *plVar13;
        *(int *)plVar13 = (int)*plVar13 + -1;
        UNLOCK();
        if ((int)lVar14 == 1) {
          (**(code **)*uStack_6b0)(uStack_6b0);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar6 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar6 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
          }
        }
      }
    }
    local_res18._0_4_ = 2;
    this = (QVariant *)FUN_140bbcf00((longlong)pcVar12,&local_698);
    QVariant::toString(this);
    QVariant::~QVariant((QVariant *)&local_698);
    local_6a8 = QString::fromAscii_helper("Odin",4);
    uVar23 = 1;
    uVar8 = 0;
    iVar6 = QString::indexOf(local_668,(QString *)&local_6a8,0,1);
    QString::~QString((QString *)&local_6a8);
    if (iVar6 == -1) {
      QString::operator=(*(QString **)(*param_1 + 0x48),local_668);
    }
    if (plStack_650 != (longlong *)0x0) {
      LOCK();
      *(int *)(plStack_650 + 1) = (int)plStack_650[1] + 1;
      UNLOCK();
    }
    local_6b8 = local_658;
    uStack_6b0 = plStack_650;
    FUN_140be9b00((longlong *)&local_res20,(longlong *)&local_6b8,uVar8,uVar23);
    plVar11 = local_res20;
    if (local_res20 == (longlong *)0x0) {
      cVar5 = '\0';
    }
    else {
      plVar13 = FUN_140344f90(&local_6a0);
      bVar24 = true;
      local_res18._0_4_ = 0x3f;
      lVar14 = *plVar13;
      if (lVar14 == 0) {
        plVar13 = FUN_140344f90(local_6c8);
        lVar14 = FUN_140111c70(plVar13);
        if (local_6c8[0] != (QObject *)0x0) {
          LOCK();
          pQVar9 = local_6c8[0] + 0x10;
          iVar6 = *(int *)pQVar9;
          *(int *)pQVar9 = *(int *)pQVar9 + -1;
          UNLOCK();
          if ((iVar6 == 1) && (local_6c8[0] != (QObject *)0x0)) {
            (**(code **)(*(longlong *)local_6c8[0] + 0x18))(local_6c8[0],1);
          }
        }
      }
      lVar14 = FUN_140341260((longlong)plVar11,lVar14);
      cVar5 = (char)lVar14;
    }
    if ((bVar24) && (local_6a0 != (QObject *)0x0)) {
      LOCK();
      pQVar9 = local_6a0 + 0x10;
      iVar6 = *(int *)pQVar9;
      *(int *)pQVar9 = *(int *)pQVar9 + -1;
      UNLOCK();
      if ((iVar6 == 1) && (local_6a0 != (QObject *)0x0)) {
        (**(code **)(*(longlong *)local_6a0 + 0x18))(local_6a0,1);
      }
    }
    if (cVar5 == '\0') {
      QString::QString((QString *)&local_res18,"Source is not device");
      FUN_14010a2a0(local_588,(QString *)&local_res18);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_588,(ThrowInfo *)&DAT_1434a1fe0);
    }
    plVar11 = local_res20;
    if (local_res20 == (longlong *)0x0) {
      plVar11 = FUN_140344f90(&local_res18);
      plVar11 = (longlong *)FUN_140111c70(plVar11);
      plVar13 = (longlong *)CONCAT44(local_res18._4_4_,(undefined4)local_res18);
      if (plVar13 != (longlong *)0x0) {
        LOCK();
        plVar2 = plVar13 + 2;
        lVar14 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if (((int)lVar14 == 1) && (plVar13 != (longlong *)0x0)) {
          (**(code **)(*plVar13 + 0x18))(plVar13,1);
        }
      }
    }
    if (plVar11[0xf] != 0) {
      LOCK();
      piVar1 = (int *)(plVar11[0xf] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    pcVar12 = (code *)plVar11[0xe];
    plVar11 = (longlong *)plVar11[0xf];
    pcVar15 = pcVar12;
    local_698 = pcVar12;
    local_690 = plVar11;
    if (pcVar12 == (code *)0x0) {
      pQVar17 = FUN_140356ab0((QTypedArrayData<> *)&local_6b8);
      pcVar15 = (code *)FUN_14017afb0((longlong *)pQVar17);
      plVar13 = uStack_6b0;
      if (uStack_6b0 != (longlong *)0x0) {
        LOCK();
        plVar2 = uStack_6b0 + 1;
        lVar14 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar14 == 1) {
          (**(code **)*uStack_6b0)(uStack_6b0);
          LOCK();
          piVar1 = (int *)((longlong)plVar13 + 0xc);
          iVar6 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar6 == 1) {
            (**(code **)(*plVar13 + 8))(plVar13);
          }
        }
      }
    }
    QString::QString((QString *)&local_res18,(QString *)(pcVar15 + 0x20));
    QString::operator=((QString *)(*(longlong *)(*param_1 + 0x48) + 0x28),(QString *)&local_res18);
    QString::~QString((QString *)&local_res18);
    local_558 = 5;
    local_554 = 0;
    local_550 = 0;
    local_548 = 0;
    local_544 = 0;
    local_350 = 0;
    local_1be = 0;
    if (DAT_143664ad8 == (QObject *)0x0) {
      local_6b8 = (code *)&DAT_143664b20;
      uStack_6b0 = (longlong *)CONCAT71(uStack_6b0._1_7_,1);
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664b20);
      if (DAT_143664ad8 == (QObject *)0x0) {
        local_680 = (QObject *)FUN_140e361a4(0x40);
        if (local_680 != (QObject *)0x0) {
          pQVar16 = FUN_140348920(local_680);
        }
        DAT_143664b48._0_1_ = 1;
        DAT_143664ad8 = pQVar16;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664b20);
    }
    pQVar16 = DAT_143664ad8;
    if (pcVar12 == (code *)0x0) {
      pQVar17 = FUN_140356ab0((QTypedArrayData<> *)&local_6b8);
      pcVar12 = (code *)FUN_14017afb0((longlong *)pQVar17);
      plVar13 = uStack_6b0;
      if (uStack_6b0 != (longlong *)0x0) {
        LOCK();
        plVar2 = uStack_6b0 + 1;
        lVar14 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar14 == 1) {
          (**(code **)*uStack_6b0)(uStack_6b0);
          LOCK();
          piVar1 = (int *)((longlong)plVar13 + 0xc);
          iVar6 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar6 == 1) {
            (**(code **)(*plVar13 + 8))(plVar13);
          }
        }
      }
    }
    QString::QString((QString *)&local_res18,(QString *)(pcVar12 + 0x10));
    FUN_140349640(pQVar16,(QString *)&local_res18,&local_558);
    local_6a8 = QString::fromAscii_helper("COM%1",5);
    puVar18 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
    uVar8 = 0;
    pQVar19 = (QString *)
              QString::arg((QString *)&local_6a8,local_6c8,local_550 & 0xffffffff,0,
                           CONCAT44(uVar25,10),*puVar18);
    QString::operator=((QString *)(*(longlong *)(*param_1 + 0x48) + 0x30),pQVar19);
    QString::~QString((QString *)local_6c8);
    QString::~QString((QString *)&local_6a8);
    lVar14 = *param_1;
    lVar3 = *(longlong *)(lVar14 + 0x48);
    local_6b8 = (code *)0x0;
    uStack_6b0 = (longlong *)0x0;
    lVar4 = *(longlong *)(lVar14 + 0x18);
    if (lVar4 == 0) {
LAB_140396a6e:
                    // WARNING: Subroutine does not return
      FUN_1403970f0();
    }
    iVar6 = *(int *)(lVar4 + 8);
    do {
      if (iVar6 == 0) goto LAB_140396a6e;
      LOCK();
      iVar7 = *(int *)(lVar4 + 8);
      bVar24 = iVar6 == iVar7;
      if (bVar24) {
        *(int *)(lVar4 + 8) = iVar6 + 1;
        iVar7 = iVar6;
      }
      UNLOCK();
      iVar6 = iVar7;
    } while (!bVar24);
    local_6b8 = *(code **)(lVar14 + 0x10);
    uStack_6b0 = *(longlong **)(lVar14 + 0x18);
    puVar20 = FUN_140395800(&local_678,&local_6b8);
    FUN_1403973e0(lVar3,puVar20,lVar14,uVar8);
    if (plVar11 != (longlong *)0x0) {
      LOCK();
      plVar13 = plVar11 + 1;
      lVar14 = *plVar13;
      *(int *)plVar13 = (int)*plVar13 + -1;
      UNLOCK();
      if ((int)lVar14 == 1) {
        (**(code **)*plVar11)(plVar11);
        LOCK();
        piVar1 = (int *)((longlong)plVar11 + 0xc);
        iVar6 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (**(code **)(*plVar11 + 8))(plVar11);
        }
      }
    }
    if (local_res20 != (longlong *)0x0) {
      LOCK();
      plVar11 = local_res20 + 2;
      lVar14 = *plVar11;
      *(int *)plVar11 = (int)*plVar11 + -1;
      UNLOCK();
      if (((int)lVar14 == 1) && (local_res20 != (longlong *)0x0)) {
        (**(code **)(*local_res20 + 0x18))(local_res20,1);
      }
    }
    QString::~QString(local_668);
  }
  plVar11 = plStack_650;
  if (plStack_650 != (longlong *)0x0) {
    LOCK();
    plVar13 = plStack_650 + 1;
    lVar14 = *plVar13;
    *(int *)plVar13 = (int)*plVar13 + -1;
    UNLOCK();
    if ((int)lVar14 == 1) {
      (**(code **)*plStack_650)(plStack_650);
      LOCK();
      piVar1 = (int *)((longlong)plVar11 + 0xc);
      iVar6 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar11 + 8))(plVar11);
      }
    }
  }
  QMutex::~QMutex(local_620);
  QEventLoop::~QEventLoop(local_638);
  QObject::~QObject(local_648);
  return;
}


/* [VA: 0x140396a80 | MOBILeditForensic.exe.c:574342] */
void FUN_140396a80(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined8 *puVar4;
  QObject *pQVar5;
  QJsonValueRef *this;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  bool bVar9;
  QTypedArrayData<> *local_res8 [4];
  undefined8 local_c8;
  undefined8 uStack_c0;
  longlong local_b0;
  undefined1 local_a8;
  QJsonValue local_80 [24];
  undefined8 local_68 [5];
  undefined8 local_40 [5];
  
  lVar7 = *param_1;
  lVar8 = *(longlong *)(lVar7 + 0x48);
  local_c8 = 0;
  uStack_c0 = 0;
  lVar6 = *(longlong *)(lVar7 + 0x18);
  if (lVar6 != 0) {
    iVar1 = *(int *)(lVar6 + 8);
    while (iVar1 != 0) {
      LOCK();
      iVar3 = *(int *)(lVar6 + 8);
      bVar9 = iVar1 == iVar3;
      if (bVar9) {
        *(int *)(lVar6 + 8) = iVar1 + 1;
        iVar3 = iVar1;
      }
      UNLOCK();
      iVar1 = iVar3;
      if (bVar9) {
        local_c8 = *(undefined8 *)(lVar7 + 0x10);
        uStack_c0 = *(undefined8 *)(lVar7 + 0x18);
        puVar4 = FUN_140395800(&local_b0,&local_c8);
        FUN_1403973e0(lVar8,puVar4,lVar7,param_4);
        local_b0 = *param_1;
        local_a8 = 1;
        pQVar5 = FUN_140397760();
        if (pQVar5 == (QObject *)0x0) {
          QString::QString((QString *)local_res8,"Cannot load Exynos plugin");
          FUN_14010a2a0(local_40,(QString *)local_res8);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_40,(ThrowInfo *)&DAT_1434a1fe0);
        }
        QJsonValue::QJsonValue(local_80,(int)param_1[1]);
        lVar7 = *(longlong *)(*param_1 + 0x48);
        local_res8[0] = QString::fromAscii_helper("variantIndex",0xc);
        this = (QJsonValueRef *)
               QJsonObject::operator[]((QJsonObject *)(lVar7 + 8),(QString *)&local_c8);
        QJsonValueRef::operator=(this,local_80);
        QString::~QString((QString *)local_res8);
        QJsonValue::~QJsonValue(local_80);
        lVar6 = *(longlong *)(*param_1 + 0x48);
        lVar7 = lVar6 + 0x18;
        lVar8 = lVar6 + 8;
        lVar6 = lVar6 + 0x30;
        cVar2 = (**(code **)(*(longlong *)pQVar5 + 8))(pQVar5);
        if (cVar2 == '\0') {
          QString::QString((QString *)local_res8,"Cannot reboot to custom ramdisk");
          FUN_14010a2a0(local_68,(QString *)local_res8);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_68,(ThrowInfo *)&DAT_1434a1fe0);
        }
        FUN_140395c90(&local_b0,lVar6,lVar8,lVar7);
        return;
      }
    }
  }
                    // WARNING: Subroutine does not return
  FUN_1403970f0();
}


/* [VA: 0x140396c50 | MOBILeditForensic.exe.c:574425] */
void FUN_140396c50(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined8 *puVar4;
  QObject *pQVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  bool bVar9;
  QString local_res8 [8];
  undefined8 local_a8;
  undefined8 uStack_a0;
  longlong local_90;
  undefined1 local_88;
  undefined8 local_60 [5];
  undefined8 local_38 [6];
  
  lVar7 = *param_1;
  lVar8 = *(longlong *)(lVar7 + 0x48);
  local_a8 = 0;
  uStack_a0 = 0;
  lVar6 = *(longlong *)(lVar7 + 0x18);
  if (lVar6 != 0) {
    iVar1 = *(int *)(lVar6 + 8);
    while (iVar1 != 0) {
      LOCK();
      iVar3 = *(int *)(lVar6 + 8);
      bVar9 = iVar1 == iVar3;
      if (bVar9) {
        *(int *)(lVar6 + 8) = iVar1 + 1;
        iVar3 = iVar1;
      }
      UNLOCK();
      iVar1 = iVar3;
      if (bVar9) {
        local_a8 = *(undefined8 *)(lVar7 + 0x10);
        uStack_a0 = *(undefined8 *)(lVar7 + 0x18);
        puVar4 = FUN_140395800(&local_90,&local_a8);
        FUN_1403973e0(lVar8,puVar4,lVar7,param_4);
        local_90 = *param_1;
        local_88 = 1;
        pQVar5 = FUN_140397760();
        if (pQVar5 == (QObject *)0x0) {
          QString::QString(local_res8,"Cannot load Exynos plugin");
          FUN_14010a2a0(local_38,local_res8);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a1fe0);
        }
        lVar6 = *(longlong *)(*param_1 + 0x48);
        lVar7 = lVar6 + 0x18;
        lVar8 = lVar6 + 8;
        lVar6 = lVar6 + 0x30;
        cVar2 = (**(code **)(*(longlong *)pQVar5 + 0x10))(pQVar5);
        if (cVar2 == '\0') {
          QString::QString(local_res8,"Cannot restore phone");
          FUN_14010a2a0(local_60,local_res8);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_60,(ThrowInfo *)&DAT_1434a1fe0);
        }
        FUN_140395d10(&local_90,lVar6,lVar8,lVar7);
        return;
      }
    }
  }
                    // WARNING: Subroutine does not return
  FUN_1403970f0();
}


/* [VA: 0x140396db0 | MOBILeditForensic.exe.c:574498] */
void * FUN_140396db0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140396de0 | MOBILeditForensic.exe.c:574509] */
QObject * FUN_140396de0(QObject *param_1,uint param_2)

{
  QObject *pQVar1;
  QString *pQVar2;
  QString local_res8 [8];
  
  *(undefined ***)param_1 = qunlocking::CExynosSource::vftable;
  pQVar1 = DAT_143665618;
  pQVar2 = (QString *)(*(longlong *)(param_1 + 0x48) + 0x28);
  if ((*(int *)(*(longlong *)pQVar2 + 4) != 0) &&
     (*(char *)(*(longlong *)(param_1 + 0x48) + 0x38) != '\0')) {
    pQVar2 = (QString *)QString::QString(local_res8,pQVar2);
    FUN_14034f3d0(pQVar1,pQVar2);
  }
  FUN_140395db0((undefined8 *)(param_1 + 0x48));
  FUN_140bb71b0(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140396e80 | MOBILeditForensic.exe.c:574534] */
undefined8 * FUN_140396e80(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::exception::vftable;
  __std_exception_destroy(param_1 + 1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140396ed0 | MOBILeditForensic.exe.c:574547] */
undefined8 * FUN_140396ed0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140396ef0 | MOBILeditForensic.exe.c:574557] */
undefined8 * FUN_140396ef0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}


/* [VA: 0x140396f10 | MOBILeditForensic.exe.c:574571] */
undefined8 * FUN_140396f10(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140396f30 | MOBILeditForensic.exe.c:574581] */
undefined8 * FUN_140396f30(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x140396f40 | MOBILeditForensic.exe.c:574590] */
void FUN_140396f40(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x140396f50 | MOBILeditForensic.exe.c:574602] */
void FUN_140396f50(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x140396f60 | MOBILeditForensic.exe.c:574614] */
void FUN_140396f60(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x140396f70 | MOBILeditForensic.exe.c:574626] */
void FUN_140396f70(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x140396f80 | MOBILeditForensic.exe.c:574638] */
void FUN_140396f80(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x000140396f8d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x140396fa0 | MOBILeditForensic.exe.c:574652] */
void FUN_140396fa0(longlong param_1)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  if (plVar1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x000140396fb1. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
    return;
  }
  return;
}


/* [VA: 0x140396fc0 | MOBILeditForensic.exe.c:574669] */
void FUN_140396fc0(longlong param_1,undefined8 *param_2,TypeDescriptor *param_3,
                  TypeDescriptor *param_4)

{
  FUN_140396030((longlong *)(param_1 + 8),(void **)*param_2,param_3,param_4);
  return;
}


/* [VA: 0x140396fd0 | MOBILeditForensic.exe.c:574679] */
void FUN_140396fd0(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  FUN_140396a80((longlong *)(param_1 + 8),*param_2,param_3,param_4);
  return;
}


/* [VA: 0x140396fe0 | MOBILeditForensic.exe.c:574688] */
void FUN_140396fe0(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  FUN_140396c50((longlong *)(param_1 + 8),*param_2,param_3,param_4);
  return;
}


/* [VA: 0x140396ff0 | MOBILeditForensic.exe.c:574697] */
void FUN_140396ff0(void)

{
  return;
}


/* [VA: 0x140397000 | MOBILeditForensic.exe.c:574705] */
longlong FUN_140397000(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x140397010 | MOBILeditForensic.exe.c:574713] */
longlong FUN_140397010(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x140397020 | MOBILeditForensic.exe.c:574721] */
longlong FUN_140397020(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x140397030 | MOBILeditForensic.exe.c:574729] */
longlong FUN_140397030(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x140397040 | MOBILeditForensic.exe.c:574737] */
undefined8 * FUN_140397040(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140397060 | MOBILeditForensic.exe.c:574747] */
undefined8 * FUN_140397060(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}


/* [VA: 0x140397080 | MOBILeditForensic.exe.c:574761] */
undefined8 * FUN_140397080(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403970a0 | MOBILeditForensic.exe.c:574771] */
undefined8 * FUN_1403970a0(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x1403970b0 | MOBILeditForensic.exe.c:574780] */
TypeDescriptor * FUN_1403970b0(void)

{
  return &`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CExynosSource::connectDevice(void)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403970c0 | MOBILeditForensic.exe.c:574789] */
TypeDescriptor * FUN_1403970c0(void)

{
  return &`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CExynosSource::rebootToCustomRamdisk(int)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403970d0 | MOBILeditForensic.exe.c:574798] */
TypeDescriptor * FUN_1403970d0(void)

{
  return &`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CExynosSource::restore(void)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403970e0 | MOBILeditForensic.exe.c:574807] */
TypeDescriptor * FUN_1403970e0(void)

{
  return &`public:___cdecl_`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CExynosSource::connectDevice(void)___ptr64'::`2'::<lambda_1>::operator()(qutils::CTask*___ptr64)const___ptr64'
          ::__l2::<lambda_3>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403970f0 | MOBILeditForensic.exe.c:574816] */
void FUN_1403970f0(void)

{
  undefined8 local_28 [5];
  
  FUN_140395c60(local_28);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_28,(ThrowInfo *)&DAT_1434a24b0);
}


/* [VA: 0x140397110 | MOBILeditForensic.exe.c:574828] */
undefined8 FUN_140397110(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int iVar2;
  bool bVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  longlong lVar7;
  QVariant *pQVar8;
  int *piVar9;
  longlong *plVar10;
  undefined8 *puVar11;
  Data **ppDVar12;
  int iVar13;
  QString *this;
  undefined8 uVar14;
  int *piVar15;
  int local_res10 [2];
  int local_res18 [2];
  QByteArray local_res20 [8];
  QTypedArrayData<> *local_88;
  longlong local_80;
  longlong lStack_78;
  Data *local_70;
  QString local_68 [8];
  longlong local_60 [5];
  
  lVar7 = FUN_140111d50(param_1,param_2,param_3,param_4);
  local_res18[0] = 0x32;
  piVar15 = local_res18;
  ppDVar12 = &local_70;
  pQVar8 = (QVariant *)FUN_140bbcf00(lVar7,ppDVar12);
  uVar4 = FUN_1401079c0();
  uVar5 = QVariant::userType(pQVar8);
  if (uVar4 == uVar5) {
    piVar9 = QVariant::constData(pQVar8);
    iVar6 = *piVar9;
  }
  else {
    local_res10[0] = 0;
    piVar15 = local_res10;
    ppDVar12 = (Data **)(ulonglong)uVar4;
    bVar3 = QVariant::convert(pQVar8,uVar4,piVar15);
    iVar6 = 0;
    if (bVar3) {
      iVar6 = local_res10[0];
    }
  }
  QVariant::~QVariant((QVariant *)&local_70);
  lVar7 = FUN_140111d50(param_1,ppDVar12,piVar15,param_4);
  local_res18[0] = 0x5a;
  piVar15 = local_res18;
  ppDVar12 = &local_70;
  pQVar8 = (QVariant *)FUN_140bbcf00(lVar7,ppDVar12);
  uVar4 = FUN_14012b660();
  uVar5 = QVariant::userType(pQVar8);
  if (uVar4 == uVar5) {
    piVar9 = QVariant::constData(pQVar8);
    iVar13 = *piVar9;
  }
  else {
    local_res10[0] = 0;
    piVar15 = local_res10;
    ppDVar12 = (Data **)(ulonglong)uVar4;
    bVar3 = QVariant::convert(pQVar8,uVar4,piVar15);
    iVar13 = 0;
    if (bVar3) {
      iVar13 = local_res10[0];
    }
  }
  QVariant::~QVariant((QVariant *)&local_70);
  plVar10 = (longlong *)FUN_140111d50(param_1,ppDVar12,piVar15,param_4);
  local_88 = QString::fromAscii_helper("getprop.txt",0xb);
  puVar11 = FUN_14059d250(&local_70,(QString *)&local_88);
  local_res10[0] = 0x20001;
  plVar10 = FUN_140bbc330(plVar10,local_60,local_res10,(longlong)puVar11);
  if (param_1[1] != 0) {
    LOCK();
    piVar15 = (int *)(param_1[1] + 8);
    *piVar15 = *piVar15 + 1;
    UNLOCK();
  }
  local_80 = *param_1;
  lStack_78 = param_1[1];
  FUN_140beb000(local_res20,&local_80,plVar10,puVar11);
  QString::~QString(local_68);
  if (*(int *)local_70 != 0) {
    if (*(int *)local_70 == -1) goto LAB_14039731e;
    LOCK();
    iVar2 = *(int *)local_70;
    *(int *)local_70 = *(int *)local_70 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_14039731e;
  }
  iVar2 = *(int *)(local_70 + 8);
  this = (QString *)(local_70 + (longlong)*(int *)(local_70 + 0xc) * 8 + 0x10);
  while (this != (QString *)(local_70 + (longlong)iVar2 * 8 + 0x10)) {
    this = this + -8;
    QString::~QString(this);
  }
  QListData::dispose(local_70);
LAB_14039731e:
  QString::~QString((QString *)&local_88);
  if ((((iVar6 == 7) && (iVar13 == 7)) &&
      (iVar6 = QByteArray::indexOf(local_res20,"[compelson.manufacturer]: [exynos]",0), iVar6 != -1)
      ) && (iVar6 = QByteArray::indexOf(local_res20,"[compelson.adbd]: [ready]",0), iVar6 != -1)) {
    uVar14 = 1;
  }
  else {
    uVar14 = 0;
  }
  QByteArray::~QByteArray(local_res20);
  plVar10 = (longlong *)param_1[1];
  if (plVar10 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar10 + 1;
    lVar7 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar10)(plVar10);
      LOCK();
      piVar15 = (int *)((longlong)plVar10 + 0xc);
      iVar6 = *piVar15;
      *piVar15 = *piVar15 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*plVar10 + 8))(plVar10);
      }
    }
  }
  return uVar14;
}


/* [VA: 0x1403973e0 | MOBILeditForensic.exe.c:574966] */
void FUN_1403973e0(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  QObject *pQVar5;
  longlong *plVar6;
  undefined8 uVar7;
  QString *pQVar8;
  QObject *local_res18;
  undefined *local_38;
  undefined8 uStack_30;
  undefined8 local_28;
  longlong *local_20;
  
  if (DAT_143664ae0 == (QObject *)0x0) {
    local_38 = &DAT_143664b50;
    uStack_30 = CONCAT71(uStack_30._1_7_,1);
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
    if (DAT_143664ae0 == (QObject *)0x0) {
      local_res18 = (QObject *)FUN_140e361a4(0x20);
      pQVar5 = (QObject *)0x0;
      if (local_res18 != (QObject *)0x0) {
        pQVar5 = FUN_140537740(local_res18);
      }
      DAT_143664b78 = 1;
      DAT_143664ae0 = pQVar5;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
  }
  plVar6 = FUN_14053c880((longlong)DAT_143664ae0,&local_28);
  uVar7 = FUN_140541250(plVar6,0x1c);
  if (local_20 != (longlong *)0x0) {
    LOCK();
    plVar6 = local_20 + 1;
    lVar4 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_20)(local_20);
      LOCK();
      piVar1 = (int *)((longlong)local_20 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_20 + 8))(local_20);
      }
    }
  }
  if (((char)uVar7 != '\0') && (*(char *)(param_1 + 0x38) == '\0')) {
    *(undefined1 *)(param_1 + 0x38) = 1;
    pQVar5 = DAT_143665618;
    pQVar8 = (QString *)QString::QString((QString *)&local_res18,(QString *)(param_1 + 0x28));
    FUN_14034f090(pQVar5,pQVar8);
    pQVar5 = (QObject *)FUN_14015ee60();
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_38 = (undefined *)*param_2;
    uStack_30 = param_2[1];
    FUN_140be5040(pQVar5,&local_38,(longlong *)pQVar5,param_4);
  }
  plVar6 = (longlong *)param_2[1];
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar6 + 1;
    lVar4 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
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
  return;
}


/* [VA: 0x140397570 | MOBILeditForensic.exe.c:575058] */
undefined8 * FUN_140397570(undefined8 param_1,undefined8 *param_2)

{
  undefined **local_50;
  undefined8 local_48;
  undefined ***local_18;
  
  local_50 = std::_Func_impl_no_alloc<>::vftable;
  local_18 = &local_50;
  local_48 = param_1;
  FUN_140107620(param_2,(longlong *)&local_50);
  if (local_18 != (undefined ***)0x0) {
    (*(code *)(*local_18)[4])
              (local_18,CONCAT71((int7)((ulonglong)&local_50 >> 8),local_18 != &local_50));
  }
  return param_2;
}


/* [VA: 0x1403975d0 | MOBILeditForensic.exe.c:575078] */
undefined8 * FUN_1403975d0(undefined8 *param_1)

{
  QObject *pQVar1;
  QObject *pQVar2;
  
  pQVar2 = (QObject *)0x0;
  pQVar1 = (QObject *)FUN_140e361a4(0x50);
  if (pQVar1 != (QObject *)0x0) {
    pQVar2 = FUN_140395890(pQVar1);
  }
  FUN_1403956e0(param_1,(longlong *)pQVar2);
  return param_1;
}


/* [VA: 0x140397620 | MOBILeditForensic.exe.c:575095] */
void FUN_140397620(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QString *pQVar6;
  QObject *pQVar7;
  QString local_res8 [8];
  undefined8 *local_res10;
  undefined8 local_18;
  undefined8 uStack_10;
  
  pQVar7 = DAT_143665618;
  local_res10 = param_2;
  if (*(char *)(param_1 + 0x38) != '\0') {
    pQVar6 = (QString *)QString::QString(local_res8,(QString *)(param_1 + 0x28));
    FUN_14034f3d0(pQVar7,pQVar6);
    *(undefined1 *)(param_1 + 0x38) = 0;
    pQVar7 = (QObject *)FUN_14015ee60();
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_18 = *param_2;
    uStack_10 = param_2[1];
    FUN_140be8940(pQVar7,&local_18,pQVar7,param_4);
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
  return;
}


/* [VA: 0x1403976f0 | MOBILeditForensic.exe.c:575151] */
void FUN_1403976f0(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  undefined8 *puVar5;
  bool bVar6;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18 [2];
  
  lVar1 = *(longlong *)(param_1 + 0x18);
  lVar2 = *(longlong *)(param_1 + 0x48);
  local_28 = 0;
  uStack_20 = 0;
  if (lVar1 != 0) {
    iVar3 = *(int *)(lVar1 + 8);
    while (iVar3 != 0) {
      LOCK();
      iVar4 = *(int *)(lVar1 + 8);
      bVar6 = iVar3 == iVar4;
      if (bVar6) {
        *(int *)(lVar1 + 8) = iVar3 + 1;
        iVar4 = iVar3;
      }
      UNLOCK();
      iVar3 = iVar4;
      if (bVar6) {
        local_28 = *(undefined8 *)(param_1 + 0x10);
        uStack_20 = *(undefined8 *)(param_1 + 0x18);
        puVar5 = FUN_140395800(local_18,&local_28);
        FUN_140397620(lVar2,puVar5,param_1,param_4);
        return;
      }
    }
  }
                    // WARNING: Subroutine does not return
  FUN_1403970f0();
}


/* [VA: 0x140397760 | MOBILeditForensic.exe.c:575195] */
QObject * FUN_140397760(void)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  QObject *pQVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QString *pQVar7;
  QPluginLoader *this;
  QTextStream *this_00;
  QPluginLoader *pQVar8;
  QObject *local_res8;
  undefined8 *local_res10;
  undefined *local_res18;
  QTypedArrayData<> *local_res20;
  QPluginLoader *local_58;
  undefined *local_50;
  undefined1 local_48;
  longlong local_40;
  longlong *local_38;
  
  pQVar8 = (QPluginLoader *)0x0;
  local_res8 = (QObject *)((ulonglong)local_res8 & 0xffffffff00000000);
  local_res18 = &DAT_143665af0;
  QMutex::lock((QMutex *)&DAT_143665af0);
  local_res18 = (undefined *)((ulonglong)local_res18 | 1);
  pQVar4 = DAT_143665b00;
  if (DAT_143665b00 != (QObject *)0x0) goto LAB_140397a7a;
  if (DAT_143664900 == (QObject *)0x0) {
    local_50 = &DAT_1436649d8;
    local_48 = 1;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
    if (DAT_143664900 == (QObject *)0x0) {
      local_res8 = (QObject *)FUN_140e361a4(0x50);
      pQVar4 = (QObject *)pQVar8;
      if (local_res8 != (QObject *)0x0) {
        pQVar4 = FUN_140531310(local_res8);
      }
      DAT_143664a00 = 1;
      DAT_143664900 = pQVar4;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
  }
  pQVar4 = DAT_143664900;
  local_res20 = QString::fromAscii_helper("EXN",3);
  FUN_140533060((longlong)pQVar4,&local_40,(QString *)&local_res20);
  QString::~QString((QString *)&local_res20);
  if (local_40 == 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\ExynosSource.cpp"
                           ,0x1e);
    QTextStream::operator<<((QTextStream *)*puVar6,"Cannot get Exynos package");
    if (local_res8 != (QObject *)0x0) {
      (*(code *)**(undefined8 **)local_res8)(local_res8,1);
    }
    pQVar4 = (QObject *)pQVar8;
    if (local_38 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_38 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*local_38)(local_38);
        LOCK();
        piVar2 = (int *)((longlong)local_38 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_38 + 8))(local_38);
          pQVar4 = (QObject *)0x0;
        }
      }
    }
    goto LAB_140397a7a;
  }
  pQVar7 = FUN_14052ebc0(local_40,(QString *)&local_50,'\x01');
  QString::QString((QString *)&local_res10,pQVar7);
  local_res8 = (QObject *)CONCAT44(local_res8._4_4_,1);
  pQVar7 = (QString *)QString::fromUtf8((char *)&local_58,0x41ce0320);
  QString::append((QString *)&local_res10,pQVar7);
  QString::~QString((QString *)&local_58);
  this = (QPluginLoader *)FUN_140e361a4(0x20);
  local_58 = this;
  if (this != (QPluginLoader *)0x0) {
    QPluginLoader::QPluginLoader(this,(QString *)&local_res10,(QObject *)0x0);
    *(undefined ***)this = QPluginLoader::vftable;
    pQVar8 = this;
  }
  pQVar4 = DAT_143665af8;
  if (DAT_143665af8 != (QObject *)0x0) {
    lVar5 = *(longlong *)DAT_143665af8;
    DAT_143665af8 = (QObject *)pQVar8;
    (**(code **)(lVar5 + 0x18))(pQVar4,1);
    pQVar8 = (QPluginLoader *)DAT_143665af8;
  }
  DAT_143665af8 = (QObject *)pQVar8;
  QString::~QString((QString *)&local_res10);
  QString::~QString((QString *)&local_50);
  pQVar4 = QPluginLoader::instance((QPluginLoader *)DAT_143665af8);
  if (pQVar4 == (QObject *)0x0) {
    DAT_143665b00 = (QObject *)0x0;
LAB_1403979cb:
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\ExynosSource.cpp"
                           ,0x25);
    this_00 = QTextStream::operator<<((QTextStream *)*puVar6,"Cannot load plugin: ");
    pQVar7 = (QString *)QPluginLoader::errorString((QPluginLoader *)DAT_143665af8);
    QTextStream::operator<<(this_00,pQVar7);
    QString::~QString((QString *)&local_res8);
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
  }
  else {
    DAT_143665b00 =
         (QObject *)
         (**(code **)(*(longlong *)pQVar4 + 8))(pQVar4,"cz.compelson.exynosInterface/1.0");
    if (DAT_143665b00 == (QObject *)0x0) goto LAB_1403979cb;
  }
  pQVar4 = DAT_143665b00;
  if (local_38 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_38 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    pQVar4 = DAT_143665b00;
    if ((int)lVar5 == 1) {
      (**(code **)*local_38)(local_38);
      LOCK();
      piVar2 = (int *)((longlong)local_38 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      pQVar4 = DAT_143665b00;
      if (iVar3 == 1) {
        (**(code **)(*local_38 + 8))(local_38);
        pQVar4 = DAT_143665b00;
      }
    }
  }
LAB_140397a7a:
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
  return pQVar4;
}


/* [VA: 0x140397a90 | MOBILeditForensic.exe.c:575349] */
QString * FUN_140397a90(longlong param_1,QString *param_2)

{
  QString::QString(param_2,(QString *)(*(longlong *)(param_1 + 0x48) + 0x20));
  return param_2;
}


/* [VA: 0x140397ac0 | MOBILeditForensic.exe.c:575358] */
void FUN_140397ac0(int param_1,void *param_2,undefined8 param_3,longlong param_4)

{
  int *piVar1;
  longlong *plVar2;
  longlong local_18;
  longlong lStack_10;
  
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else if (param_1 == 1) {
    plVar2 = *(longlong **)(param_4 + 8);
    if (plVar2[1] != 0) {
      LOCK();
      piVar1 = (int *)(plVar2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_18 = *plVar2;
    lStack_10 = plVar2[1];
    FUN_140395ec0((longlong *)((longlong)param_2 + 0x10),&local_18,param_2,param_4);
    return;
  }
  return;
}


/* [VA: 0x140397b30 | MOBILeditForensic.exe.c:575390] */
void FUN_140397b30(int param_1,void *param_2)

{
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      QMetaObject::Connection::~Connection((Connection *)((longlong)param_2 + 0x18));
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else if (param_1 == 1) {
                    // WARNING: Could not recover jumptable at 0x000140397b4b. Too many branches
                    // WARNING: Treating indirect jump as call
    QObject::disconnect((Connection *)((longlong)param_2 + 0x18));
    return;
  }
  return;
}


/* [VA: 0x140397b80 | MOBILeditForensic.exe.c:575411] */
undefined8
FUN_140397b80(undefined8 param_1,undefined8 param_2,TypeDescriptor *param_3,TypeDescriptor *param_4)

{
  uint *puVar1;
  code *pcVar2;
  bool bVar3;
  char cVar4;
  bool bVar5;
  uint uVar6;
  int iVar7;
  longlong lVar8;
  void **ppvVar9;
  void **ppvVar10;
  longlong *plVar11;
  longlong *plVar12;
  QListData *pQVar13;
  QVariant *this;
  int *piVar14;
  undefined8 uVar15;
  undefined8 *puVar16;
  ulonglong uVar17;
  uint uVar18;
  longlong *plVar19;
  undefined8 local_res8;
  undefined1 local_res10 [16];
  uint local_res20;
  QListData local_98 [8];
  longlong local_90;
  longlong *local_88;
  longlong local_80;
  longlong *local_78;
  undefined8 local_70;
  longlong *local_68;
  QVariant local_60 [32];
  
  local_res8 = (longlong *)((ulonglong)local_res8 & 0xffffffff00000000);
  lVar8 = FUN_14015ee60();
  pQVar13 = (QListData *)(lVar8 + 0x28);
  FUN_1401e7830(local_98,pQVar13);
  uVar18 = 8;
  bVar5 = false;
  ppvVar9 = QListData::begin(local_98);
  ppvVar10 = QListData::end(local_98);
  plVar19 = local_88;
  do {
    if (ppvVar9 == ppvVar10) {
      uVar15 = FUN_1401e8690((undefined8 *)local_98);
      return CONCAT71((int7)((ulonglong)uVar15 >> 8),1);
    }
    plVar12 = *ppvVar9;
    local_res8 = plVar12;
    plVar11 = FUN_140bbc000(&local_70,pQVar13,param_3,param_4);
    plVar12 = (longlong *)FUN_140111d50(plVar12,pQVar13,param_3,param_4);
    pcVar2 = *(code **)(*plVar12 + 0x248);
    pQVar13 = (QListData *)FUN_140111d50(plVar11,pQVar13,param_3,param_4);
    cVar4 = (*pcVar2)(plVar12);
    plVar12 = local_68;
    if (local_68 != (longlong *)0x0) {
      LOCK();
      puVar1 = (uint *)(local_68 + 1);
      uVar6 = *puVar1;
      pQVar13 = (QListData *)(ulonglong)uVar6;
      *puVar1 = *puVar1 - 1;
      UNLOCK();
      if (uVar6 == 1) {
        pQVar13 = (QListData *)*local_68;
        (**(code **)pQVar13)(local_68);
        LOCK();
        piVar14 = (int *)((longlong)plVar12 + 0xc);
        iVar7 = *piVar14;
        *piVar14 = *piVar14 + -1;
        UNLOCK();
        if (iVar7 == 1) {
          (**(code **)(*plVar12 + 8))(plVar12);
        }
      }
    }
    plVar11 = local_res8;
    plVar12 = local_78;
    if (cVar4 == '\0') {
LAB_140397d4d:
      bVar3 = false;
    }
    else {
      if (local_res8[1] != 0) {
        LOCK();
        piVar14 = (int *)(local_res8[1] + 8);
        *piVar14 = *piVar14 + 1;
        UNLOCK();
      }
      local_80 = *local_res8;
      plVar12 = (longlong *)local_res8[1];
      local_res8 = (longlong *)(CONCAT44(local_res8._4_4_,uVar18) | 1);
      local_78 = plVar12;
      lVar8 = FUN_140111d50(&local_80,pQVar13,param_3,param_4);
      local_res10._8_4_ = 0x32;
      param_3 = (TypeDescriptor *)(local_res10 + 8);
      this = (QVariant *)FUN_140bbcf00(lVar8,local_60);
      local_res8 = (longlong *)(CONCAT44(local_res8._4_4_,uVar18) | 3);
      local_res20 = FUN_1401079c0();
      uVar6 = QVariant::userType(this);
      pQVar13 = (QListData *)(ulonglong)local_res20;
      if (local_res20 == uVar6) {
        piVar14 = QVariant::constData(this);
        iVar7 = *piVar14;
LAB_140397ced:
        uVar6 = uVar18 | 3;
        if (iVar7 != 0x13) goto LAB_140397cf2;
      }
      else {
        local_res10._0_4_ = 0;
        param_3 = (TypeDescriptor *)local_res10;
        bVar5 = QVariant::convert(this,local_res20,param_3);
        iVar7 = local_res10._0_4_;
        if (bVar5) goto LAB_140397ced;
LAB_140397cf2:
        if (plVar11[1] != 0) {
          LOCK();
          piVar14 = (int *)(plVar11[1] + 8);
          *piVar14 = *piVar14 + 1;
          UNLOCK();
        }
        local_90 = *plVar11;
        plVar19 = (longlong *)plVar11[1];
        uVar6 = uVar18 | 7;
        bVar5 = true;
        local_res8 = (longlong *)(CONCAT44(local_res8._4_4_,uVar18) | 7);
        local_88 = plVar19;
        lVar8 = FUN_140111d50(&local_90,pQVar13,param_3,param_4);
        param_4 = &qunlocking::CExynosSource::RTTI_Type_Descriptor;
        param_3 = &qsources::CSource::RTTI_Type_Descriptor;
        pQVar13 = (QListData *)0x0;
        lVar8 = __RTDynamicCast(lVar8);
        uVar18 = uVar6;
        if (lVar8 == 0) goto LAB_140397d4d;
      }
      uVar18 = uVar6;
      bVar5 = true;
      bVar3 = true;
    }
    if (((uVar18 & 4) != 0) && (uVar18 = uVar18 & 0xfffffffb, plVar19 != (longlong *)0x0)) {
      LOCK();
      plVar11 = plVar19 + 1;
      lVar8 = *plVar11;
      *(int *)plVar11 = (int)*plVar11 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        (**(code **)*plVar19)(plVar19);
        LOCK();
        piVar14 = (int *)((longlong)plVar19 + 0xc);
        iVar7 = *piVar14;
        *piVar14 = *piVar14 + -1;
        UNLOCK();
        if (iVar7 == 1) {
          (**(code **)(*plVar19 + 8))(plVar19);
        }
      }
    }
    if ((uVar18 & 2) != 0) {
      uVar18 = uVar18 & 0xfffffffd;
      QVariant::~QVariant(local_60);
    }
    if (bVar5) {
      uVar18 = uVar18 & 0xfffffffe;
      bVar5 = false;
      if (plVar12 != (longlong *)0x0) {
        LOCK();
        plVar11 = plVar12 + 1;
        lVar8 = *plVar11;
        *(int *)plVar11 = (int)*plVar11 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*plVar12)(plVar12);
          LOCK();
          piVar14 = (int *)((longlong)plVar12 + 0xc);
          iVar7 = *piVar14;
          *piVar14 = *piVar14 + -1;
          UNLOCK();
          if (iVar7 == 1) {
            (**(code **)(*plVar12 + 8))(plVar12);
          }
        }
      }
    }
    if (bVar3) {
      lVar8 = FUN_1400e1f80();
      puVar16 = FUN_140565240(lVar8,&local_res8,3,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\ExynosSource.cpp"
                              ,0x8b);
      QTextStream::operator<<((QTextStream *)*puVar16,"Device in Odin already connected");
      if (local_res8 != (longlong *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      uVar17 = FUN_1401e8690((undefined8 *)local_98);
      return uVar17 & 0xffffffffffffff00;
    }
    ppvVar9 = ppvVar9 + 1;
  } while( true );
}


/* [VA: 0x1403b2ff0 | MOBILeditForensic.exe.c:595390] */
TypeDescriptor * FUN_1403b2ff0(TypeDescriptor *param_1)

{
  QCoreApplication *this;
  QObject *pQVar1;
  QObject *pQVar2;
  longlong lVar3;
  undefined8 uVar4;
  TypeDescriptor *pTVar5;
  TypeDescriptor *pTVar6;
  QTypedArrayData<> *local_res10;
  QObject *local_res18;
  uint in_stack_ffffffffffffff7c;
  code *local_48;
  longlong lStack_40;
  undefined *local_38;
  undefined1 local_30;
  TypeDescriptor local_28;
  
  pQVar2 = (QObject *)0x0;
  QObject::QObject((QObject *)param_1,(QObject *)0x0);
  param_1[1].pVFTable = qutils::CSingleton<>::vftable;
  QAbstractNativeEventFilter::QAbstractNativeEventFilter
            ((QAbstractNativeEventFilter *)&param_1[1].spare);
  param_1->pVFTable = qunlocking::mtk::CMtkManager::vftable;
  param_1[1].pVFTable = qunlocking::mtk::CMtkManager::vftable;
  param_1[1].spare = qunlocking::mtk::CMtkManager::vftable;
  QMutex::QMutex((QMutex *)&param_1[2].spare);
  param_1[3].pVFTable = (void *)0x0;
  param_1[3].spare = (void *)0x0;
  this = QCoreApplication::instance();
  QCoreApplication::installNativeEventFilter(this,(QAbstractNativeEventFilter *)&param_1[1].spare);
  if (DAT_143664900 == (QObject *)0x0) {
    local_38 = &DAT_1436649d8;
    local_30 = 1;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
    if (DAT_143664900 == (QObject *)0x0) {
      local_res18 = (QObject *)FUN_140e361a4(0x50);
      pQVar1 = pQVar2;
      if (local_res18 != (QObject *)0x0) {
        pQVar1 = FUN_140531310(local_res18);
      }
      DAT_143664a00 = 1;
      DAT_143664900 = pQVar1;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
  }
  pQVar1 = DAT_143664900;
  lStack_40 = (ulonglong)local_28.spare._4_4_ << 0x20;
  local_48 = FUN_1403b5980;
  local_28.spare = (void *)((ulonglong)local_28.spare._4_4_ << 0x20);
  local_28.pVFTable = FUN_1405360a0;
  local_res18 = (QObject *)FUN_140e361a4(0x20);
  if (local_res18 != (QObject *)0x0) {
    *(undefined4 *)local_res18 = 1;
    *(code **)(local_res18 + 8) = FUN_1403b5580;
    *(code **)(local_res18 + 0x10) = local_48;
    *(longlong *)(local_res18 + 0x18) = lStack_40;
    pQVar2 = local_res18;
  }
  pTVar5 = &local_28;
  pTVar6 = param_1;
  QObject::connectImpl
            ((QObject *)&local_res10,(void **)pQVar1,(QObject *)pTVar5,&param_1->pVFTable,
             (QSlotObjectBase *)&local_48,(ConnectionType)pQVar2,
             (int *)((ulonglong)in_stack_ffffffffffffff7c << 0x20),(QMetaObject *)0x0);
  if (local_res10 != (QTypedArrayData<> *)0x0) {
    QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
  }
  QMetaObject::Connection::~Connection((Connection *)&local_res10);
  lVar3 = FUN_140115500();
  local_res10 = QString::fromAscii_helper("MTK",3);
  uVar4 = FUN_140534e30(lVar3,(QString *)&local_res10);
  QString::~QString((QString *)&local_res10);
  if ((char)uVar4 != '\0') {
    local_res10 = QString::fromAscii_helper("MTK",3);
    FUN_1403b5980((longlong)param_1,(QString *)&local_res10,pTVar5,pTVar6);
  }
  return param_1;
}


/* [VA: 0x1403b3210 | MOBILeditForensic.exe.c:595473] */
QObject * FUN_1403b3210(QObject *param_1,QString *param_2,QString *param_3)

{
  longlong *plVar1;
  QObject *pQVar2;
  QObject *pQVar3;
  void *pvVar4;
  void *local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  ulonglong uStack_60;
  longlong local_58 [4];
  longlong local_38 [4];
  
  pQVar3 = (QObject *)0x0;
  local_68 = 5;
  uStack_60 = 7;
  local_78 = (void *)0x6e006f00680070;
  uStack_70 = 0x65;
  FUN_1400ee6e0(local_58,&local_78);
  if (7 < uStack_60) {
    pvVar4 = local_78;
    if ((0xfff < uStack_60 * 2 + 2) &&
       (pvVar4 = *(void **)((longlong)local_78 + -8),
       0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  FUN_1400ee6e0(local_38,local_58);
  FUN_1400ec880(local_58);
  FUN_140bb6ff0(param_1,local_38);
  FUN_1400ec880(local_38);
  *(undefined ***)param_1 = qunlocking::CMtkSource::vftable;
  *(undefined8 *)(param_1 + 0x48) = 0;
  pQVar2 = (QObject *)FUN_140e361a4(0x50);
  if (pQVar2 != (QObject *)0x0) {
    pQVar3 = FUN_1403b3360(pQVar2,param_1,param_2,param_3);
  }
  plVar1 = *(longlong **)(param_1 + 0x48);
  *(QObject **)(param_1 + 0x48) = pQVar3;
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
  }
  return param_1;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address


/* [VA: 0x1403b3360 | MOBILeditForensic.exe.c:595525] */
QObject * FUN_1403b3360(QObject *param_1,undefined8 param_2,QString *param_3,QString *param_4)

{
  longlong *plVar1;
  int iVar2;
  undefined8 *puVar3;
  longlong lVar4;
  TypeDescriptor *pTVar5;
  QString *pQVar6;
  longlong lVar7;
  TypeDescriptor *pTVar8;
  longlong *plVar9;
  undefined8 uVar10;
  TypeDescriptor *pTVar11;
  int *piVar12;
  TypeDescriptor *local_res10;
  uint in_stack_ffffffffffffff3c;
  code *local_a8;
  undefined1 local_a0;
  undefined7 uStack_9f;
  code *local_98;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  TypeDescriptor *local_88;
  undefined4 local_7c;
  code *local_78;
  undefined8 uStack_70;
  undefined8 local_58 [6];
  
  pTVar11 = (TypeDescriptor *)0x0;
  local_res10 = (TypeDescriptor *)((ulonglong)local_res10 & 0xffffffff00000000);
  QObject::QObject(param_1,(QObject *)0x0);
  *(undefined ***)param_1 = qunlocking::CMtkSource::CMtkSourcePrivate::vftable;
  *(undefined8 *)(param_1 + 0x10) = param_2;
  QString::QString((QString *)(param_1 + 0x18),param_3);
  QString::QString((QString *)(param_1 + 0x20),param_4);
  QString::QString((QString *)(param_1 + 0x28));
  *(undefined8 *)(param_1 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined4 *)(param_1 + 0x40) = 0;
  param_1[0x44] = (QObject)0x0;
  QString::QString((QString *)(param_1 + 0x48));
  pTVar5 = (TypeDescriptor *)FUN_140e361a4(8);
  pTVar8 = pTVar11;
  if (pTVar5 != (TypeDescriptor *)0x0) {
    pTVar5->pVFTable = qunlocking::mtk::CMtkDataProvider::vftable;
    pTVar8 = pTVar5;
  }
  puVar3 = *(undefined8 **)(param_1 + 0x38);
  *(TypeDescriptor **)(param_1 + 0x38) = pTVar8;
  if (puVar3 != (undefined8 *)0x0) {
    (**(code **)*puVar3)(puVar3,1);
  }
  pQVar6 = FUN_14059cef0((QString *)&local_98);
  QString::QString((QString *)&local_a8,param_3);
  local_res10._0_4_ = 0x280;
  QString::append((QString *)&local_a8,param_4);
  QString::QString((QString *)&local_78,(QString *)&local_a8);
  local_res10 = (TypeDescriptor *)CONCAT44(local_res10._4_4_,0x380);
  QString::append((QString *)&local_78,pQVar6);
  QString::operator=((QString *)(param_1 + 0x28),(QString *)&local_78);
  QString::~QString((QString *)&local_78);
  QString::~QString((QString *)&local_a8);
  QString::~QString((QString *)&local_98);
  lVar7 = FUN_1403b5860();
  if (DAT_143664ae0 == (TypeDescriptor *)0x0) {
    local_98 = (code *)&DAT_143664b50;
    uStack_90 = CONCAT31(uStack_90._1_3_,1);
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
    if (DAT_143664ae0 == (TypeDescriptor *)0x0) {
      local_88 = (TypeDescriptor *)FUN_140e361a4(0x20);
      pTVar8 = pTVar11;
      if (local_88 != (TypeDescriptor *)0x0) {
        pTVar8 = (TypeDescriptor *)FUN_140537740((QObject *)local_88);
      }
      DAT_143664b78 = 1;
      DAT_143664ae0 = pTVar8;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
  }
  plVar9 = FUN_14053c880((longlong)DAT_143664ae0,&local_a8);
  uVar10 = FUN_140541250(plVar9,0x1d);
  plVar9 = (longlong *)CONCAT71(uStack_9f,local_a0);
  if (plVar9 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar9 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*plVar9)(plVar9);
      LOCK();
      piVar12 = (int *)((longlong)plVar9 + 0xc);
      iVar2 = *piVar12;
      *piVar12 = *piVar12 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar9 + 8))(plVar9);
      }
    }
  }
  if ((char)uVar10 != '\0') {
    local_res10 = (TypeDescriptor *)(lVar7 + 0x28);
    if (local_res10 != (TypeDescriptor *)0x0) {
      QMutex::lock((QMutex *)local_res10);
      local_res10 = (TypeDescriptor *)((ulonglong)local_res10 | 1);
    }
    if (*(longlong **)(lVar7 + 0x38) != (longlong *)0x0) {
      lVar7 = (**(code **)(**(longlong **)(lVar7 + 0x38) + 8))();
      QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res10);
      *(longlong *)(param_1 + 0x30) = lVar7;
      if (lVar7 != 0) {
        pTVar5 = (TypeDescriptor *)FUN_140e361a4(0x10);
        pTVar8 = pTVar11;
        local_res10 = pTVar5;
        if (pTVar5 != (TypeDescriptor *)0x0) {
          QThread::QThread((QThread *)pTVar5,(QObject *)0x0);
          pTVar5->pVFTable = QThread::vftable;
          pTVar8 = pTVar5;
        }
        QObject::moveToThread(param_1,(QThread *)pTVar8);
        QThread::start((QThread *)pTVar8,7);
        local_a8 = deleteLater_exref;
        local_98 = destroyed_exref;
        local_88 = (TypeDescriptor *)FUN_140e361a4(0x18);
        pTVar5 = pTVar11;
        if (local_88 != (TypeDescriptor *)0x0) {
          *(undefined4 *)&local_88->pVFTable = 1;
          local_88->spare = &LAB_140287250;
          local_88[1].pVFTable = local_a8;
          pTVar5 = local_88;
        }
        QObject::connectImpl
                  ((QObject *)&local_res10,(void **)param_1,(QObject *)&local_98,&pTVar8->pVFTable,
                   (QSlotObjectBase *)&local_a8,(ConnectionType)pTVar5,
                   (int *)((ulonglong)in_stack_ffffffffffffff3c << 0x20),(QMetaObject *)0x0);
        if (local_res10 != (TypeDescriptor *)0x0) {
          QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
        }
        QMetaObject::Connection::~Connection((Connection *)&local_res10);
        local_98 = FUN_140406820;
        uStack_90 = 0;
        uStack_8c = local_7c;
        if (DAT_143665b90 == (TypeDescriptor *)0x0) {
          local_a8 = (code *)&DAT_143665b98;
          local_a0 = 1;
          EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665b98);
          if (DAT_143665b90 == (TypeDescriptor *)0x0) {
            local_88 = (TypeDescriptor *)FUN_140e361a4(0x40);
            pTVar8 = pTVar11;
            if (local_88 != (TypeDescriptor *)0x0) {
              pTVar8 = FUN_1403b2ff0(local_88);
            }
            DAT_143665bc0 = 1;
            DAT_143665b90 = pTVar8;
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665b98);
        }
        pTVar8 = DAT_143665b90;
        uStack_70 = CONCAT44(uStack_8c,uStack_90);
        local_78 = local_98;
        local_a8 = FUN_1403b67d0;
        local_88 = (TypeDescriptor *)FUN_140e361a4(0x18);
        pTVar5 = pTVar11;
        if (local_88 != (TypeDescriptor *)0x0) {
          *(undefined4 *)&local_88->pVFTable = 1;
          local_88->spare = &LAB_1403b56d0;
          local_88[1].pVFTable = local_a8;
          pTVar5 = local_88;
        }
        QObject::connectImpl
                  ((QObject *)&local_res10,&pTVar8->pVFTable,(QObject *)&local_78,(void **)param_1,
                   (QSlotObjectBase *)&local_a8,(ConnectionType)pTVar5,
                   (int *)CONCAT44(in_stack_ffffffffffffff3c,2),(QMetaObject *)&DAT_1434df000);
        if (local_res10 != (TypeDescriptor *)0x0) {
          QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
        }
        QMetaObject::Connection::~Connection((Connection *)&local_res10);
        local_98 = FUN_140406850;
        uStack_90 = 0;
        uStack_8c = local_7c;
        if (DAT_143665b90 == (TypeDescriptor *)0x0) {
          local_a8 = (code *)&DAT_143665b98;
          local_a0 = 1;
          EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665b98);
          if (DAT_143665b90 == (TypeDescriptor *)0x0) {
            local_88 = (TypeDescriptor *)FUN_140e361a4(0x40);
            pTVar8 = pTVar11;
            if (local_88 != (TypeDescriptor *)0x0) {
              pTVar8 = FUN_1403b2ff0(local_88);
            }
            DAT_143665bc0 = 1;
            DAT_143665b90 = pTVar8;
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665b98);
        }
        pTVar8 = DAT_143665b90;
        uStack_70 = CONCAT44(uStack_8c,uStack_90);
        local_78 = local_98;
        local_a8 = FUN_1403b68b0;
        local_88 = (TypeDescriptor *)FUN_140e361a4(0x18);
        pTVar5 = pTVar11;
        if (local_88 != (TypeDescriptor *)0x0) {
          *(undefined4 *)&local_88->pVFTable = 1;
          local_88->spare = &LAB_1403b56d0;
          local_88[1].pVFTable = local_a8;
          pTVar5 = local_88;
        }
        QObject::connectImpl
                  ((QObject *)&local_res10,&pTVar8->pVFTable,(QObject *)&local_78,(void **)param_1,
                   (QSlotObjectBase *)&local_a8,(ConnectionType)pTVar5,
                   (int *)CONCAT44(in_stack_ffffffffffffff3c,2),(QMetaObject *)&DAT_1434df000);
        if (local_res10 != (TypeDescriptor *)0x0) {
          QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
        }
        QMetaObject::Connection::~Connection((Connection *)&local_res10);
        local_a8 = FUN_1403b5f90;
        local_98 = FUN_140406690;
        piVar12 = (int *)(*(longlong *)
                           ((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) + 0x74)
        ;
        if ((*piVar12 < DAT_143665c10) && (FUN_140e3681c(&DAT_143665c10), DAT_143665c10 == -1)) {
          _DAT_143665c08 = FUN_1403b6c30();
          _DAT_143665c0c = 0;
          _Init_thread_footer(&DAT_143665c10);
        }
        local_88 = (TypeDescriptor *)FUN_140e361a4(0x18);
        pTVar8 = pTVar11;
        if (local_88 != (TypeDescriptor *)0x0) {
          *(undefined4 *)&local_88->pVFTable = 1;
          local_88->spare = FUN_1403b5760;
          local_88[1].pVFTable = local_a8;
          pTVar8 = local_88;
        }
        QObject::connectImpl
                  ((QObject *)&local_res10,(void **)param_1,(QObject *)&local_98,(void **)param_1,
                   (QSlotObjectBase *)&local_a8,(ConnectionType)pTVar8,
                   (int *)CONCAT44(in_stack_ffffffffffffff3c,3),(QMetaObject *)&DAT_143665c08);
        if (local_res10 != (TypeDescriptor *)0x0) {
          QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
        }
        QMetaObject::Connection::~Connection((Connection *)&local_res10);
        local_a8 = FUN_1403b4e30;
        local_98 = FUN_140406760;
        local_88 = (TypeDescriptor *)FUN_140e361a4(0x18);
        pTVar8 = pTVar11;
        if (local_88 != (TypeDescriptor *)0x0) {
          *(undefined4 *)&local_88->pVFTable = 1;
          local_88->spare = &LAB_1403b5720;
          local_88[1].pVFTable = local_a8;
          pTVar8 = local_88;
        }
        QObject::connectImpl
                  ((QObject *)&local_res10,(void **)param_1,(QObject *)&local_98,(void **)param_1,
                   (QSlotObjectBase *)&local_a8,(ConnectionType)pTVar8,
                   (int *)CONCAT44(in_stack_ffffffffffffff3c,3),(QMetaObject *)0x0);
        if (local_res10 != (TypeDescriptor *)0x0) {
          QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
        }
        QMetaObject::Connection::~Connection((Connection *)&local_res10);
        local_a8 = FUN_1403b6630;
        local_98 = FUN_140406780;
        if ((*piVar12 < DAT_143665c00) && (FUN_140e3681c(&DAT_143665c00), DAT_143665c00 == -1)) {
          _DAT_143665bf0 = FUN_1403b6c30();
          _DAT_143665bf4 = FUN_1403b6cf0();
          _DAT_143665bf8 = 2;
          _Init_thread_footer(&DAT_143665c00);
        }
        local_88 = (TypeDescriptor *)FUN_140e361a4(0x18);
        pTVar8 = pTVar11;
        if (local_88 != (TypeDescriptor *)0x0) {
          *(undefined4 *)&local_88->pVFTable = 1;
          local_88->spare = FUN_1403b57d0;
          local_88[1].pVFTable = local_a8;
          pTVar8 = local_88;
        }
        QObject::connectImpl
                  ((QObject *)&local_res10,(void **)param_1,(QObject *)&local_98,(void **)param_1,
                   (QSlotObjectBase *)&local_a8,(ConnectionType)pTVar8,
                   (int *)CONCAT44(in_stack_ffffffffffffff3c,3),(QMetaObject *)&DAT_143665bf0);
        if (local_res10 != (TypeDescriptor *)0x0) {
          QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
        }
        QMetaObject::Connection::~Connection((Connection *)&local_res10);
        local_a8 = FUN_1403b65a0;
        local_98 = FUN_1404066e0;
        if ((*piVar12 < DAT_143665bec) && (FUN_140e3681c(&DAT_143665bec), DAT_143665bec == -1)) {
          _DAT_143665be0 = 2;
          _DAT_143665be4 = FUN_1403b68f0();
          _DAT_143665be8 = 0;
          _Init_thread_footer(&DAT_143665bec);
        }
        local_88 = (TypeDescriptor *)FUN_140e361a4(0x18);
        if (local_88 != (TypeDescriptor *)0x0) {
          *(undefined4 *)&local_88->pVFTable = 1;
          local_88->spare = FUN_1403b5640;
          local_88[1].pVFTable = local_a8;
          pTVar11 = local_88;
        }
        QObject::connectImpl
                  ((QObject *)&local_res10,(void **)param_1,(QObject *)&local_98,(void **)param_1,
                   (QSlotObjectBase *)&local_a8,(ConnectionType)pTVar11,
                   (int *)CONCAT44(in_stack_ffffffffffffff3c,3),(QMetaObject *)&DAT_143665be0);
        if (local_res10 != (TypeDescriptor *)0x0) {
          QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
        }
        QMetaObject::Connection::~Connection((Connection *)&local_res10);
        return param_1;
      }
      goto LAB_1403b3ca8;
    }
    QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res10);
  }
  *(undefined8 *)(param_1 + 0x30) = 0;
LAB_1403b3ca8:
  QString::QString((QString *)&local_res10,"Cannot create MTK source");
  FUN_14010a2a0(local_58,(QString *)&local_res10);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403b3dd0 | MOBILeditForensic.exe.c:595848] */
void FUN_1403b3dd0(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_140359350();
  iVar2 = FUN_1403b6a90();
  QMetaType::unregisterConverterFunction(iVar2,iVar1);
  return;
}


/* [VA: 0x1403b3e00 | MOBILeditForensic.exe.c:595862] */
void FUN_1403b3e00(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403b3e50 | MOBILeditForensic.exe.c:595877] */
void FUN_1403b3e50(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403b3ee0 | MOBILeditForensic.exe.c:595892] */
void FUN_1403b3ee0(QObject *param_1,undefined8 param_2,TypeDescriptor *param_3,
                  TypeDescriptor *param_4)

{
  longlong *plVar1;
  
  *(undefined ***)param_1 = qunlocking::mtk::CMtkManager::vftable;
  *(undefined ***)(param_1 + 0x10) = qunlocking::mtk::CMtkManager::vftable;
  *(undefined ***)(param_1 + 0x18) = qunlocking::mtk::CMtkManager::vftable;
  FUN_1403b6f90((longlong)param_1,param_2,param_3,param_4);
  plVar1 = *(longlong **)(param_1 + 0x30);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
  }
  QMutex::~QMutex((QMutex *)(param_1 + 0x28));
  QAbstractNativeEventFilter::~QAbstractNativeEventFilter
            ((QAbstractNativeEventFilter *)(param_1 + 0x18));
  *(undefined ***)(param_1 + 0x10) = qutils::CSingleton<>::vftable;
                    // WARNING: Could not recover jumptable at 0x0001403b3f52. Too many branches
                    // WARNING: Treating indirect jump as call
  QObject::~QObject(param_1);
  return;
}


/* [VA: 0x1403b3f60 | MOBILeditForensic.exe.c:595918] */
void FUN_1403b3f60(QObject *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  
  *(undefined ***)param_1 = qunlocking::CMtkSource::CMtkSourcePrivate::vftable;
  FUN_1403b4e30((longlong)param_1,param_2,param_3,param_4);
  QString::~QString((QString *)(param_1 + 0x48));
  puVar1 = *(undefined8 **)(param_1 + 0x38);
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  QString::~QString((QString *)(param_1 + 0x28));
  QString::~QString((QString *)(param_1 + 0x20));
  QString::~QString((QString *)(param_1 + 0x18));
                    // WARNING: Could not recover jumptable at 0x0001403b3fbb. Too many branches
                    // WARNING: Treating indirect jump as call
  QObject::~QObject(param_1);
  return;
}


/* [VA: 0x1403b3fd0 | MOBILeditForensic.exe.c:595941] */
void FUN_1403b3fd0(longlong param_1)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x40);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != (longlong *)(param_1 + 8));
    *(undefined8 *)(param_1 + 0x40) = 0;
  }
  return;
}


/* [VA: 0x1403b4020 | MOBILeditForensic.exe.c:595956] */
void FUN_1403b4020(longlong *param_1,undefined8 param_2)

{
  char cVar1;
  QString local_res8 [32];
  undefined8 local_38 [7];
  
  cVar1 = FUN_140406690(*(QObject **)(*param_1 + 0x48),param_2);
  if (cVar1 != '\0') {
    return;
  }
  QString::QString(local_res8,"Cannot connect MTK device");
  FUN_14010a2a0(local_38,local_res8);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403b4080 | MOBILeditForensic.exe.c:595975] */
void FUN_1403b4080(longlong *param_1,undefined8 param_2)

{
  char cVar1;
  QString local_res8 [32];
  undefined8 local_38 [7];
  
  cVar1 = FUN_140406780(*(QObject **)(*param_1 + 0x48),param_2,param_1[1],0);
  if (cVar1 != '\0') {
    return;
  }
  QString::QString(local_res8,"Cannot get physical from MTK device");
  FUN_14010a2a0(local_38,local_res8);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403b40f0 | MOBILeditForensic.exe.c:595994] */
undefined1 FUN_1403b40f0(longlong param_1,QByteArray *param_2)

{
  longlong *plVar1;
  undefined1 uVar2;
  QByteArray *this;
  QByteArray local_res8 [8];
  QByteArray *local_res10;
  QByteArray *local_res18;
  
  local_res10 = param_2;
  this = (QByteArray *)QByteArray::QByteArray(local_res8,param_2);
  plVar1 = *(longlong **)(param_1 + 0x40);
  local_res18 = this;
  if (plVar1 != (longlong *)0x0) {
    uVar2 = (**(code **)(*plVar1 + 0x10))(plVar1,this);
    QByteArray::~QByteArray(this);
    QByteArray::~QByteArray(param_2);
    return uVar2;
  }
                    // WARNING: Subroutine does not return
  std::_Xbad_function_call();
}


/* [VA: 0x1403b4150 | MOBILeditForensic.exe.c:596020] */
void FUN_1403b4150(longlong param_1,ulonglong param_2,TypeDescriptor *param_3,
                  TypeDescriptor *param_4)

{
  FUN_1403b4200((QObject *)(param_1 + -0x10),param_2,param_3,param_4);
  return;
}


/* [VA: 0x1403b415c | MOBILeditForensic.exe.c:596030] */
void FUN_1403b415c(longlong param_1,ulonglong param_2,TypeDescriptor *param_3,
                  TypeDescriptor *param_4)

{
  FUN_1403b4200((QObject *)(param_1 + -0x18),param_2,param_3,param_4);
  return;
}


/* [VA: 0x1403b4170 | MOBILeditForensic.exe.c:596040] */
undefined8 * FUN_1403b4170(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = qutils::CSingleton<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b41a0 | MOBILeditForensic.exe.c:596052] */
void * FUN_1403b41a0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b41d0 | MOBILeditForensic.exe.c:596063] */
void * FUN_1403b41d0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b4200 | MOBILeditForensic.exe.c:596074] */
QObject * FUN_1403b4200(QObject *param_1,ulonglong param_2,TypeDescriptor *param_3,
                       TypeDescriptor *param_4)

{
  longlong *plVar1;
  
  *(undefined ***)param_1 = qunlocking::mtk::CMtkManager::vftable;
  *(undefined ***)(param_1 + 0x10) = qunlocking::mtk::CMtkManager::vftable;
  *(undefined ***)(param_1 + 0x18) = qunlocking::mtk::CMtkManager::vftable;
  FUN_1403b6f90((longlong)param_1,param_2,param_3,param_4);
  plVar1 = *(longlong **)(param_1 + 0x30);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
  }
  QMutex::~QMutex((QMutex *)(param_1 + 0x28));
  QAbstractNativeEventFilter::~QAbstractNativeEventFilter
            ((QAbstractNativeEventFilter *)(param_1 + 0x18));
  *(undefined ***)(param_1 + 0x10) = qutils::CSingleton<>::vftable;
  QObject::~QObject(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b42a0 | MOBILeditForensic.exe.c:596101] */
QObject * FUN_1403b42a0(QObject *param_1,uint param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x48);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
  }
  FUN_140bb71b0(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b42f0 | MOBILeditForensic.exe.c:596119] */
QObject * FUN_1403b42f0(QObject *param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  
  *(undefined ***)param_1 = qunlocking::CMtkSource::CMtkSourcePrivate::vftable;
  FUN_1403b4e30((longlong)param_1,param_2,param_3,param_4);
  QString::~QString((QString *)(param_1 + 0x48));
  puVar1 = *(undefined8 **)(param_1 + 0x38);
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  QString::~QString((QString *)(param_1 + 0x28));
  QString::~QString((QString *)(param_1 + 0x20));
  QString::~QString((QString *)(param_1 + 0x18));
  QObject::~QObject(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b4380 | MOBILeditForensic.exe.c:596143] */
void * FUN_1403b4380(void *param_1,ulonglong param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)((longlong)param_1 + 0x40);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != (longlong *)((longlong)param_1 + 8));
    *(undefined8 *)((longlong)param_1 + 0x40) = 0;
  }
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b43e0 | MOBILeditForensic.exe.c:596161] */
void * FUN_1403b43e0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b4410 | MOBILeditForensic.exe.c:596172] */
void * FUN_1403b4410(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b4460 | MOBILeditForensic.exe.c:596183] */
longlong * FUN_1403b4460(longlong *param_1,longlong *param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  QByteArray *this;
  QArrayData *pQVar7;
  QByteArray *pQVar8;
  
  if (param_2 == (longlong *)0x0) {
    pQVar7 = QArrayData::sharedNull();
    *param_1 = (longlong)pQVar7;
  }
  else {
    piVar3 = (int *)*param_2;
    if (*piVar3 != 0) {
      if (*piVar3 != -1) {
        LOCK();
        *piVar3 = *piVar3 + 1;
        UNLOCK();
      }
      *param_1 = *param_2;
      return param_1;
    }
    uVar1 = *(uint *)(*param_2 + 8);
    if ((int)uVar1 < 0) {
      pQVar7 = QArrayData::allocate(8,8,uVar1 & 0x7fffffff,0);
      *param_1 = (longlong)pQVar7;
      if (pQVar7 == (QArrayData *)0x0) {
        qBadAlloc();
      }
      *(uint *)(*param_1 + 8) = *(uint *)(*param_1 + 8) | 0x80000000;
    }
    else {
      pQVar7 = QArrayData::allocate(8,8,(longlong)*(int *)(*param_2 + 4),0);
      *param_1 = (longlong)pQVar7;
      if (pQVar7 == (QArrayData *)0x0) {
        qBadAlloc();
      }
    }
    lVar4 = *param_1;
    if ((*(uint *)(lVar4 + 8) & 0x7fffffff) != 0) {
      lVar5 = *param_2;
      iVar2 = *(int *)(lVar5 + 4);
      lVar6 = *(longlong *)(lVar5 + 0x10);
      this = (QByteArray *)(*(longlong *)(lVar4 + 0x10) + lVar4);
      for (pQVar8 = (QByteArray *)(lVar6 + lVar5);
          pQVar8 != (QByteArray *)(lVar6 + (longlong)iVar2 * 8 + lVar5); pQVar8 = pQVar8 + 8) {
        QByteArray::QByteArray(this,pQVar8);
        this = this + 8;
      }
      *(undefined4 *)(*param_1 + 4) = *(undefined4 *)(*param_2 + 4);
      return param_1;
    }
  }
  return param_1;
}


/* [VA: 0x1403b45f0 | MOBILeditForensic.exe.c:596247] */
undefined8 * FUN_1403b45f0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403b4610 | MOBILeditForensic.exe.c:596257] */
undefined8 * FUN_1403b4610(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}


/* [VA: 0x1403b4630 | MOBILeditForensic.exe.c:596271] */
undefined8 * FUN_1403b4630(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* [VA: 0x1403b4650 | MOBILeditForensic.exe.c:596286] */
undefined8 * FUN_1403b4650(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x1403b4660 | MOBILeditForensic.exe.c:596295] */
void FUN_1403b4660(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403b4670 | MOBILeditForensic.exe.c:596307] */
void FUN_1403b4670(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403b4680 | MOBILeditForensic.exe.c:596319] */
void FUN_1403b4680(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403b4690 | MOBILeditForensic.exe.c:596331] */
void FUN_1403b4690(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403b46a0 | MOBILeditForensic.exe.c:596343] */
void FUN_1403b46a0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403b46ad. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403b46c0 | MOBILeditForensic.exe.c:596357] */
void FUN_1403b46c0(longlong param_1)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  if (plVar1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403b46d1. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1403b46e0 | MOBILeditForensic.exe.c:596374] */
void FUN_1403b46e0(longlong param_1,undefined8 *param_2)

{
  FUN_1403b4020((longlong *)(param_1 + 8),*param_2);
  return;
}


/* [VA: 0x1403b46f0 | MOBILeditForensic.exe.c:596383] */
void FUN_1403b46f0(longlong param_1,undefined8 *param_2)

{
  FUN_1403b4080((longlong *)(param_1 + 8),*param_2);
  return;
}


/* [VA: 0x1403b4700 | MOBILeditForensic.exe.c:596392] */
ulonglong FUN_1403b4700(longlong param_1,QByteArray *param_2)

{
  char cVar1;
  int iVar2;
  QByteArray *this;
  __int64 _Var3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *this_00;
  QString *pQVar6;
  ulonglong extraout_RAX;
  QByteArray local_res8 [16];
  QString local_res18 [8];
  undefined8 *local_res20;
  
  this = (QByteArray *)QByteArray::QByteArray(local_res8,param_2);
  iVar2 = *(int *)(*(longlong *)this + 4);
  _Var3 = QIODevice::write(*(QIODevice **)(param_1 + 0x10),this);
  if (_Var3 != iVar2) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MTKSource.cpp"
                           ,0x17d);
    this_00 = QTextStream::operator<<((QTextStream *)*puVar5,"Cannot write physical data: ");
    pQVar6 = (QString *)QIODevice::errorString(*(QIODevice **)(param_1 + 0x10));
    QTextStream::operator<<(this_00,pQVar6);
    QString::~QString(local_res18);
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    QByteArray::~QByteArray(this);
    return extraout_RAX & 0xffffffffffffff00;
  }
  **(longlong **)(param_1 + 0x18) =
       **(longlong **)(param_1 + 0x18) + (longlong)*(int *)(*(longlong *)this + 4);
  (**(code **)(**(longlong **)(param_1 + 8) + 0x60))
            (*(longlong **)(param_1 + 8),**(undefined8 **)(param_1 + 0x18));
  cVar1 = *(char *)(*(longlong *)(param_1 + 8) + 0x10);
  QByteArray::~QByteArray(this);
  return (ulonglong)(cVar1 == '\0');
}


/* [VA: 0x1403b4810 | MOBILeditForensic.exe.c:596437] */
void FUN_1403b4810(void)

{
  return;
}


/* [VA: 0x1403b4820 | MOBILeditForensic.exe.c:596445] */
longlong FUN_1403b4820(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403b4830 | MOBILeditForensic.exe.c:596453] */
longlong FUN_1403b4830(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403b4840 | MOBILeditForensic.exe.c:596461] */
longlong FUN_1403b4840(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403b4850 | MOBILeditForensic.exe.c:596469] */
longlong FUN_1403b4850(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403b4860 | MOBILeditForensic.exe.c:596477] */
undefined8 * FUN_1403b4860(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403b4880 | MOBILeditForensic.exe.c:596487] */
undefined8 * FUN_1403b4880(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}


/* [VA: 0x1403b48a0 | MOBILeditForensic.exe.c:596501] */
undefined8 * FUN_1403b48a0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* [VA: 0x1403b48c0 | MOBILeditForensic.exe.c:596516] */
undefined8 * FUN_1403b48c0(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x1403b48d0 | MOBILeditForensic.exe.c:596525] */
TypeDescriptor * FUN_1403b48d0(void)

{
  return &`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CMtkSource::connectDevice(void)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403b48e0 | MOBILeditForensic.exe.c:596534] */
TypeDescriptor * FUN_1403b48e0(void)

{
  return &`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CMtkSource::getPhysical(QIODevice*___ptr64)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403b48f0 | MOBILeditForensic.exe.c:596543] */
TypeDescriptor * FUN_1403b48f0(void)

{
  return &`private:_bool___cdecl_qunlocking::CMtkSource::CMtkSourcePrivate::onGetPhysicalImpl(qutils::CTask*___ptr64,QIODevice*___ptr64,int)___ptr64'
          ::__l3::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403b4900 | MOBILeditForensic.exe.c:596552] */
TypeDescriptor * FUN_1403b4900(void)

{
  return &qutils::<lambda_5_>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403b4910 | MOBILeditForensic.exe.c:596560] */
void FUN_1403b4910(QObject *param_1)

{
  if (param_1[0x44] != (QObject)0x0) {
    param_1[0x44] = (QObject)0x0;
    FUN_140406e20(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403b4930 | MOBILeditForensic.exe.c:596573] */
void FUN_1403b4930(longlong *param_1,QByteArray *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  QByteArray local_res8 [8];
  
  puVar1 = (uint *)*param_1;
  uVar5 = puVar1[2] & 0x7fffffff;
  uVar4 = puVar1[1] + 1;
  if ((*puVar1 < 2) && (uVar4 <= uVar5)) {
    lVar2 = *param_1;
    QByteArray::QByteArray
              ((QByteArray *)
               (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2),param_2);
  }
  else {
    QByteArray::QByteArray(local_res8,param_2);
    if (uVar5 < uVar4) {
      uVar3 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_140394e60(param_1,uVar3,-(uint)(uVar5 < uVar4) & 8);
    lVar2 = *param_1;
    QByteArray::QByteArray
              ((QByteArray *)
               (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2),local_res8)
    ;
    QByteArray::~QByteArray(local_res8);
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x1403b49f0 | MOBILeditForensic.exe.c:596614] */
void FUN_1403b49f0(longlong *param_1,QByteArray *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  QByteArray local_res8 [8];
  
  puVar1 = (uint *)*param_1;
  uVar5 = puVar1[2] & 0x7fffffff;
  uVar4 = puVar1[1] + 1;
  if ((*puVar1 < 2) && (uVar4 <= uVar5)) {
    lVar2 = *param_1;
    QByteArray::QByteArray
              ((QByteArray *)
               (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2),param_2);
  }
  else {
    QByteArray::QByteArray(local_res8,param_2);
    if (uVar5 < uVar4) {
      uVar3 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar3 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_140394e60(param_1,uVar3,-(uint)(uVar5 < uVar4) & 8);
    lVar2 = *param_1;
    QByteArray::QByteArray
              ((QByteArray *)
               (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 8 + lVar2),local_res8)
    ;
    QByteArray::~QByteArray(local_res8);
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x1403b4ac0 | MOBILeditForensic.exe.c:596655] */
undefined8 * FUN_1403b4ac0(undefined8 param_1,undefined8 *param_2)

{
  undefined **local_50;
  undefined8 local_48;
  undefined ***local_18;
  
  local_50 = std::_Func_impl_no_alloc<>::vftable;
  local_18 = &local_50;
  local_48 = param_1;
  FUN_140107620(param_2,(longlong *)&local_50);
  if (local_18 != (undefined ***)0x0) {
    (*(code *)(*local_18)[4])
              (local_18,CONCAT71((int7)((ulonglong)&local_50 >> 8),local_18 != &local_50));
  }
  return param_2;
}


/* [VA: 0x1403b4b20 | MOBILeditForensic.exe.c:596675] */
undefined8 FUN_1403b4b20(undefined8 param_1,undefined8 param_2,undefined8 *param_3)

{
  undefined4 uStack_5c;
  
  *param_3 = param_2;
  param_3[1] = 0;
  param_3[2] = 0xc;
  param_3[3] = CONCAT44(uStack_5c,0x97);
  param_3[4] = &LAB_1403b2ec0;
  param_3[5] = &LAB_1403b2c40;
  param_3[6] = &LAB_1403b2c80;
  param_3[7] = FUN_1403b49f0;
  param_3[8] = &LAB_1403b4920;
  param_3[9] = &LAB_1403b2c60;
  param_3[10] = &DAT_1403b4e10;
  param_3[0xb] = &LAB_1403b5270;
  param_3[0xc] = &LAB_1403b4ab0;
  return 0x1403b4a01;
}


/* [VA: 0x1403b4c00 | MOBILeditForensic.exe.c:596698] */
void FUN_1403b4c00(undefined8 param_1,QByteArray *param_2,QByteArray *param_3,longlong param_4)

{
  QByteArray *pQVar1;
  QByteArray *pQVar2;
  
  if (param_2 != param_3) {
    pQVar1 = param_2;
    do {
      pQVar2 = pQVar1 + 8;
      QByteArray::QByteArray(pQVar1 + (param_4 - (longlong)param_2),pQVar1);
      pQVar1 = pQVar2;
    } while (pQVar2 != param_3);
  }
  return;
}


/* [VA: 0x1403b4c50 | MOBILeditForensic.exe.c:596717] */
QObject * FUN_1403b4c50(longlong param_1,undefined8 param_2)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  QObject *pQVar4;
  longlong *plVar5;
  undefined8 uVar6;
  QObject *pQVar7;
  QMutex *local_res18;
  QObject *local_res20;
  undefined8 local_38;
  longlong *local_30;
  
  pQVar7 = (QObject *)0x0;
  if (DAT_143664ae0 == (QObject *)0x0) {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
    if (DAT_143664ae0 == (QObject *)0x0) {
      local_res20 = (QObject *)FUN_140e361a4(0x20);
      pQVar4 = pQVar7;
      if (local_res20 != (QObject *)0x0) {
        pQVar4 = FUN_140537740(local_res20);
      }
      DAT_143664b78 = 1;
      DAT_143664ae0 = pQVar4;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
  }
  plVar5 = FUN_14053c880((longlong)DAT_143664ae0,&local_38);
  uVar6 = FUN_140541250(plVar5,0x1d);
  if (local_30 != (longlong *)0x0) {
    LOCK();
    plVar5 = local_30 + 1;
    lVar3 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*local_30)(local_30);
      LOCK();
      piVar1 = (int *)((longlong)local_30 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_30 + 8))(local_30);
      }
    }
  }
  if ((char)uVar6 != '\0') {
    local_res18 = (QMutex *)(param_1 + 0x28);
    if (local_res18 != (QMutex *)0x0) {
      QMutex::lock(local_res18);
      local_res18 = (QMutex *)((ulonglong)local_res18 | 1);
    }
    plVar5 = *(longlong **)(param_1 + 0x38);
    if (plVar5 != (longlong *)0x0) {
      pQVar7 = (QObject *)(**(code **)(*plVar5 + 8))(plVar5,param_2);
    }
    QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
    return pQVar7;
  }
  return (QObject *)0x0;
}


/* [VA: 0x1403b4da0 | MOBILeditForensic.exe.c:596784] */
undefined8 * FUN_1403b4da0(undefined8 *param_1,QString *param_2,QString *param_3)

{
  QObject *pQVar1;
  QObject *pQVar2;
  
  pQVar2 = (QObject *)0x0;
  pQVar1 = (QObject *)FUN_140e361a4(0x50);
  if (pQVar1 != (QObject *)0x0) {
    pQVar2 = FUN_1403b3210(pQVar1,param_2,param_3);
  }
  FUN_1403b2ed0(param_1,(longlong *)pQVar2);
  return param_1;
}


/* [VA: 0x1403b4e20 | MOBILeditForensic.exe.c:596801] */
void FUN_1403b4e20(longlong param_1)

{
  FUN_140406760(*(QObject **)(param_1 + 0x48));
  return;
}


/* [VA: 0x1403b4e30 | MOBILeditForensic.exe.c:596810] */
void FUN_1403b4e30(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  uint *puVar3;
  int iVar4;
  undefined8 uVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  longlong *plVar8;
  code *pcVar9;
  void *pvVar10;
  bool bVar11;
  undefined1 uVar12;
  longlong lVar13;
  void **ppvVar14;
  void **ppvVar15;
  longlong *plVar16;
  QListData *pQVar17;
  longlong *plVar18;
  QMutex *pQVar19;
  QObject *pQVar20;
  uint uVar21;
  Data *pDVar22;
  undefined8 local_res10;
  uint local_res18;
  Data *local_res20;
  QMutex *local_c8;
  longlong *plStack_c0;
  QMutex *local_b8;
  QMutex *local_b0;
  longlong *local_a8;
  undefined8 local_a0;
  longlong *local_98;
  undefined8 local_90;
  longlong *local_88;
  undefined8 local_80;
  longlong *local_78;
  QMutex *local_70;
  longlong *local_68;
  undefined8 local_60;
  longlong *local_58;
  
  local_res10 = (QMutex *)((ulonglong)local_res10 & 0xffffffff00000000);
  if (*(longlong *)(param_1 + 0x30) == 0) {
    return;
  }
  lVar13 = FUN_1403b5860();
  uVar5 = *(undefined8 *)(param_1 + 0x30);
  local_res10 = (QMutex *)(lVar13 + 0x28);
  if (local_res10 != (QMutex *)0x0) {
    QMutex::lock(local_res10);
    local_res10 = (QMutex *)((ulonglong)local_res10 | 1);
  }
  plVar18 = *(longlong **)(lVar13 + 0x38);
  if (plVar18 != (longlong *)0x0) {
    (**(code **)(*plVar18 + 0x10))(plVar18,uVar5);
  }
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res10);
  *(undefined8 *)(param_1 + 0x30) = 0;
  lVar13 = FUN_14015ee60();
  pQVar17 = (QListData *)(lVar13 + 0x28);
  FUN_1401e7830((QListData *)&local_res20,pQVar17);
  local_res18 = 2;
  ppvVar14 = QListData::begin((QListData *)&local_res20);
  ppvVar15 = QListData::end((QListData *)&local_res20);
  plVar18 = local_a8;
  do {
    if (ppvVar14 == ppvVar15) {
LAB_1403b51df:
      if (*(int *)local_res20 != 0) {
        if (*(int *)local_res20 == -1) {
          return;
        }
        LOCK();
        iVar4 = *(int *)local_res20;
        *(int *)local_res20 = *(int *)local_res20 + -1;
        UNLOCK();
        if (iVar4 != 1) {
          return;
        }
      }
      iVar4 = *(int *)(local_res20 + 8);
      pDVar22 = local_res20 + ((longlong)*(int *)(local_res20 + 0xc) + 2) * 8;
      while (pDVar22 != local_res20 + ((longlong)iVar4 + 2) * 8) {
        pDVar22 = pDVar22 + -8;
        pvVar10 = *(void **)pDVar22;
        if (pvVar10 != (void *)0x0) {
          FUN_1401e8870((longlong)pvVar10);
          thunk_FUN_140e3676c(pvVar10);
        }
      }
      QListData::dispose(local_res20);
      return;
    }
    puVar6 = *ppvVar14;
    if (puVar6[1] != 0) {
      LOCK();
      piVar1 = (int *)(puVar6[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    pQVar19 = (QMutex *)*puVar6;
    plVar7 = (longlong *)puVar6[1];
    if (puVar6[3] != 0) {
      LOCK();
      piVar1 = (int *)(puVar6[3] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_60 = puVar6[2];
    plVar8 = (longlong *)puVar6[3];
    local_b8 = pQVar19;
    local_70 = pQVar19;
    local_68 = plVar7;
    local_58 = plVar8;
    local_c8 = (QMutex *)FUN_140bbc000(&local_90,pQVar17,param_3,param_4);
    if (pQVar19 == (QMutex *)0x0) {
      plVar16 = FUN_140bbc000(&local_a0,pQVar17,param_3,param_4);
      local_res10 = (QMutex *)FUN_140111d50(plVar16,pQVar17,param_3,param_4);
      plVar16 = local_98;
      pQVar19 = local_res10;
      if (local_98 != (longlong *)0x0) {
        LOCK();
        plVar2 = local_98 + 1;
        lVar13 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*local_98)(local_98);
          LOCK();
          piVar1 = (int *)((longlong)plVar16 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          pQVar19 = local_res10;
          if (iVar4 == 1) {
            (**(code **)(*plVar16 + 8))(plVar16);
            pQVar19 = local_res10;
          }
        }
      }
    }
    local_res10 = pQVar19;
    pcVar9 = *(code **)(*(longlong *)local_res10 + 0x248);
    pQVar17 = (QListData *)FUN_140111d50((longlong *)local_c8,pQVar17,param_3,param_4);
    uVar12 = (*pcVar9)(local_res10);
    plVar16 = local_88;
    local_res10 = (QMutex *)CONCAT71(local_res10._1_7_,uVar12);
    if (local_88 != (longlong *)0x0) {
      LOCK();
      puVar3 = (uint *)(local_88 + 1);
      uVar21 = *puVar3;
      pQVar17 = (QListData *)(ulonglong)uVar21;
      *puVar3 = *puVar3 - 1;
      UNLOCK();
      if (uVar21 == 1) {
        pQVar17 = (QListData *)*local_88;
        (**(code **)pQVar17)(local_88);
        LOCK();
        piVar1 = (int *)((longlong)plVar16 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plVar16 + 8))(plVar16);
        }
      }
    }
    if (local_res10._0_1_ == (QMutexLocker)0x0) {
LAB_1403b5083:
      bVar11 = false;
    }
    else {
      if (plVar7 != (longlong *)0x0) {
        LOCK();
        *(int *)(plVar7 + 1) = (int)plVar7[1] + 1;
        UNLOCK();
      }
      local_b0 = local_b8;
      uVar21 = local_res18 | 1;
      local_res10 = (QMutex *)(CONCAT44(local_res10._4_4_,local_res18) | 1);
      pQVar19 = local_b8;
      local_res18 = uVar21;
      local_a8 = plVar7;
      if (local_b8 == (QMutex *)0x0) {
        plVar18 = FUN_140bbc000(&local_80,pQVar17,param_3,param_4);
        pQVar19 = (QMutex *)FUN_140111d50(plVar18,pQVar17,param_3,param_4);
        plVar18 = local_78;
        local_res10 = pQVar19;
        if (local_78 != (longlong *)0x0) {
          LOCK();
          puVar3 = (uint *)(local_78 + 1);
          uVar21 = *puVar3;
          pQVar17 = (QListData *)(ulonglong)uVar21;
          *puVar3 = *puVar3 - 1;
          UNLOCK();
          if (uVar21 == 1) {
            pQVar17 = (QListData *)*local_78;
            (**(code **)pQVar17)(local_78);
            LOCK();
            piVar1 = (int *)((longlong)plVar18 + 0xc);
            iVar4 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            pQVar19 = local_res10;
            if (iVar4 == 1) {
              (**(code **)(*plVar18 + 8))(plVar18);
              pQVar19 = local_res10;
            }
          }
        }
      }
      plVar18 = plVar7;
      if (pQVar19 != *(QMutex **)(param_1 + 0x10)) goto LAB_1403b5083;
      bVar11 = true;
    }
    if (((local_res18 & 1) != 0) &&
       (local_res18 = local_res18 & 0xfffffffe, plVar18 != (longlong *)0x0)) {
      LOCK();
      plVar16 = plVar18 + 1;
      lVar13 = *plVar16;
      *(int *)plVar16 = (int)*plVar16 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*plVar18)(plVar18);
        LOCK();
        piVar1 = (int *)((longlong)plVar18 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plVar18 + 8))(plVar18);
        }
      }
    }
    if (bVar11) {
      pQVar20 = (QObject *)FUN_14015ee60();
      if (plVar7 != (longlong *)0x0) {
        LOCK();
        *(int *)(plVar7 + 1) = (int)plVar7[1] + 1;
        UNLOCK();
      }
      local_c8 = local_b8;
      plStack_c0 = plVar7;
      FUN_140be8940(pQVar20,&local_c8,param_3,param_4);
      if (plVar8 != (longlong *)0x0) {
        LOCK();
        plVar18 = plVar8 + 1;
        lVar13 = *plVar18;
        *(int *)plVar18 = (int)*plVar18 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*plVar8)(plVar8);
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
      if (plVar7 != (longlong *)0x0) {
        LOCK();
        plVar18 = plVar7 + 1;
        lVar13 = *plVar18;
        *(int *)plVar18 = (int)*plVar18 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*plVar7)(plVar7);
          LOCK();
          piVar1 = (int *)((longlong)plVar7 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*plVar7 + 8))(plVar7);
          }
        }
      }
      goto LAB_1403b51df;
    }
    if (plVar8 != (longlong *)0x0) {
      LOCK();
      plVar16 = plVar8 + 1;
      lVar13 = *plVar16;
      *(int *)plVar16 = (int)*plVar16 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*plVar8)(plVar8);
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
    if (plVar7 != (longlong *)0x0) {
      LOCK();
      plVar8 = plVar7 + 1;
      lVar13 = *plVar8;
      *(int *)plVar8 = (int)*plVar8 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*plVar7)(plVar7);
        LOCK();
        piVar1 = (int *)((longlong)plVar7 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plVar7 + 8))(plVar7);
        }
      }
    }
    ppvVar14 = ppvVar14 + 1;
  } while( true );
}


/* [VA: 0x1403b5280 | MOBILeditForensic.exe.c:597137] */
void FUN_1403b5280(longlong param_1,undefined8 param_2)

{
  longlong *plVar1;
  QMutex *local_res8;
  
  local_res8 = (QMutex *)(param_1 + 0x28);
  if (local_res8 != (QMutex *)0x0) {
    QMutex::lock(local_res8);
    local_res8 = (QMutex *)((ulonglong)local_res8 | 1);
  }
  plVar1 = *(longlong **)(param_1 + 0x38);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x10))(plVar1,param_2);
  }
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res8);
  return;
}


/* [VA: 0x1403b52d0 | MOBILeditForensic.exe.c:597158] */
QByteArray * FUN_1403b52d0(undefined8 param_1,QByteArray *param_2,undefined2 param_3)

{
  longlong lVar1;
  
  lVar1 = FUN_14038db40();
  FUN_14038c510(lVar1,param_2,param_3);
  return param_2;
}


/* [VA: 0x1403b5310 | MOBILeditForensic.exe.c:597170] */
QByteArray *
FUN_1403b5310(undefined8 param_1,QByteArray *param_2,undefined2 param_3,undefined2 param_4,
             undefined2 param_5,undefined2 param_6)

{
  longlong lVar1;
  
  lVar1 = FUN_14038db40();
  FUN_14038c7c0(lVar1,param_2,param_3,param_4,param_5,param_6);
  return param_2;
}


/* [VA: 0x1403b5370 | MOBILeditForensic.exe.c:597184] */
QByteArray * FUN_1403b5370(undefined8 param_1,QByteArray *param_2,QString *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  bool bVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTypedArrayData<> *local_res20;
  undefined8 *local_20;
  longlong local_18;
  longlong *local_10;
  
  lVar5 = FUN_140115500();
  local_res20 = QString::fromAscii_helper("MTK",3);
  FUN_140533060(lVar5,&local_18,(QString *)&local_res20);
  QString::~QString((QString *)&local_res20);
  if (local_18 == 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MTKSource.cpp"
                           ,0xa6);
    QTextStream::operator<<((QTextStream *)*puVar6,"MTK package not available to get payload");
    if (local_20 != (undefined8 *)0x0) {
      (**(code **)*local_20)(local_20,1);
    }
    QByteArray::QByteArray(param_2);
  }
  else {
    bVar4 = FUN_14052da40(local_18,param_3);
    if (bVar4) {
      FUN_14052ea70(local_18,param_2,param_3);
    }
    else {
      lVar5 = FUN_14038db40();
      FUN_14038faa0(lVar5,param_2,param_3);
    }
  }
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_10 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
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
  return param_2;
}


/* [VA: 0x1403b54a0 | MOBILeditForensic.exe.c:597246] */
undefined8 * FUN_1403b54a0(undefined8 param_1,undefined8 *param_2,undefined8 param_3)

{
  undefined **local_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined ***local_18;
  
  local_50 = std::_Func_impl_no_alloc<>::vftable;
  local_18 = &local_50;
  local_48 = param_1;
  uStack_40 = param_3;
  FUN_140107620(param_2,(longlong *)&local_50);
  if (local_18 != (undefined ***)0x0) {
    (*(code *)(*local_18)[4])
              (local_18,CONCAT71((int7)((ulonglong)&local_50 >> 8),local_18 != &local_50));
  }
  return param_2;
}


/* [VA: 0x1403b5510 | MOBILeditForensic.exe.c:597268] */
QString * FUN_1403b5510(longlong param_1,QString *param_2)

{
  QString::QString(param_2,(QString *)(*(longlong *)(param_1 + 0x48) + 0x28));
  return param_2;
}


/* [VA: 0x1403b5580 | MOBILeditForensic.exe.c:597277] */
void FUN_1403b5580(int param_1,void *param_2,longlong param_3,longlong *param_4,undefined1 *param_5)

{
  undefined8 uVar1;
  QString local_28 [16];
  code *local_18;
  undefined8 uStack_10;
  
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else {
    if (param_1 == 1) {
      local_18 = *(code **)((longlong)param_2 + 0x10);
      uStack_10 = *(undefined8 *)((longlong)param_2 + 0x18);
      uVar1 = QString::QString(local_28,(QString *)param_4[1]);
      (*local_18)((int)uStack_10 + param_3,uVar1);
      return;
    }
    if (param_1 == 2) {
      if ((*param_4 == *(longlong *)((longlong)param_2 + 0x10)) &&
         ((*param_4 == 0 || ((int)param_4[1] == *(int *)((longlong)param_2 + 0x18))))) {
        *param_5 = 1;
        return;
      }
      *param_5 = 0;
      return;
    }
  }
  return;
}


/* [VA: 0x1403b5640 | MOBILeditForensic.exe.c:597314] */
void FUN_1403b5640(int param_1,void *param_2,undefined8 param_3,longlong *param_4,undefined8 param_5
                  )

{
  QByteArray *pQVar1;
  QByteArray local_18 [16];
  
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else {
    if (param_1 == 1) {
      pQVar1 = (QByteArray *)
               (**(code **)((longlong)param_2 + 0x10))
                         (param_3,local_18,*(undefined4 *)param_4[1],param_4[2]);
      if ((QByteArray *)*param_4 != (QByteArray *)0x0) {
        QByteArray::operator=((QByteArray *)*param_4,pQVar1);
      }
      QByteArray::~QByteArray(local_18);
      return;
    }
    if (param_1 == 2) {
      *(bool *)param_5 = *param_4 == *(longlong *)((longlong)param_2 + 0x10);
      return;
    }
  }
  return;
}


/* [VA: 0x1403b5760 | MOBILeditForensic.exe.c:597348] */
void FUN_1403b5760(int param_1,void *param_2,undefined8 param_3,longlong *param_4,undefined8 param_5
                  )

{
  undefined1 uVar1;
  
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else if (param_1 == 1) {
    uVar1 = (**(code **)((longlong)param_2 + 0x10))(param_3,*(undefined8 *)param_4[1]);
    if ((undefined1 *)*param_4 != (undefined1 *)0x0) {
      *(undefined1 *)*param_4 = uVar1;
      return;
    }
  }
  else if (param_1 == 2) {
    *(bool *)param_5 = *param_4 == *(longlong *)((longlong)param_2 + 0x10);
    return;
  }
  return;
}


/* [VA: 0x1403b57d0 | MOBILeditForensic.exe.c:597376] */
void FUN_1403b57d0(int param_1,void *param_2,undefined8 param_3,longlong *param_4,undefined8 param_5
                  )

{
  undefined1 uVar1;
  
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else if (param_1 == 1) {
    uVar1 = (**(code **)((longlong)param_2 + 0x10))
                      (param_3,*(undefined8 *)param_4[1],*(undefined8 *)param_4[2],
                       *(undefined4 *)param_4[3]);
    if ((undefined1 *)*param_4 != (undefined1 *)0x0) {
      *(undefined1 *)*param_4 = uVar1;
      return;
    }
  }
  else if (param_1 == 2) {
    *(bool *)param_5 = *param_4 == *(longlong *)((longlong)param_2 + 0x10);
    return;
  }
  return;
}



TypeDescriptor * thunk_FUN_1403b5860(void)

{
  TypeDescriptor *pTVar1;
  TypeDescriptor *pTVar2;
  
  if (DAT_143665b90 == (TypeDescriptor *)0x0) {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665b98);
    if (DAT_143665b90 == (TypeDescriptor *)0x0) {
      pTVar1 = (TypeDescriptor *)FUN_140e361a4(0x40);
      pTVar2 = (TypeDescriptor *)0x0;
      if (pTVar1 != (TypeDescriptor *)0x0) {
        pTVar2 = FUN_1403b2ff0(pTVar1);
      }
      DAT_143665bc0 = 1;
      DAT_143665b90 = pTVar2;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665b98);
  }
  return DAT_143665b90;
}


/* [VA: 0x1403b5860 | MOBILeditForensic.exe.c:597430] */
TypeDescriptor * FUN_1403b5860(void)

{
  TypeDescriptor *pTVar1;
  TypeDescriptor *pTVar2;
  
  if (DAT_143665b90 == (TypeDescriptor *)0x0) {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665b98);
    if (DAT_143665b90 == (TypeDescriptor *)0x0) {
      pTVar1 = (TypeDescriptor *)FUN_140e361a4(0x40);
      pTVar2 = (TypeDescriptor *)0x0;
      if (pTVar1 != (TypeDescriptor *)0x0) {
        pTVar2 = FUN_1403b2ff0(pTVar1);
      }
      DAT_143665bc0 = 1;
      DAT_143665b90 = pTVar2;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665b98);
  }
  return DAT_143665b90;
}


/* [VA: 0x1403b58e0 | MOBILeditForensic.exe.c:597454] */
undefined1 FUN_1403b58e0(longlong param_1,undefined2 param_2,undefined2 param_3)

{
  longlong *plVar1;
  undefined1 uVar2;
  QMutex *local_res8;
  
  local_res8 = (QMutex *)(param_1 + 0x28);
  if (local_res8 != (QMutex *)0x0) {
    QMutex::lock(local_res8);
    local_res8 = (QMutex *)((ulonglong)local_res8 | 1);
  }
  plVar1 = *(longlong **)(param_1 + 0x38);
  if (plVar1 == (longlong *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (**(code **)(*plVar1 + 0x18))(plVar1,param_2,param_3);
  }
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res8);
  return uVar2;
}


/* [VA: 0x1403b5950 | MOBILeditForensic.exe.c:597479] */
void FUN_1403b5950(undefined2 param_1,undefined2 param_2)

{
  longlong lVar1;
  
  lVar1 = FUN_1403b5860();
  FUN_1403b58e0(lVar1,param_1,param_2);
  return;
}


/* [VA: 0x1403b5980 | MOBILeditForensic.exe.c:597491] */
void FUN_1403b5980(longlong param_1,QString *param_2,TypeDescriptor *param_3,TypeDescriptor *param_4
                  )

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  bool bVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QString *pQVar7;
  QPluginLoader *pQVar8;
  uint *puVar9;
  QObject *pQVar10;
  QTextStream *this;
  undefined *puVar11;
  undefined8 local_res18;
  undefined8 *local_res20;
  QMutex *local_58;
  QTypedArrayData<> *local_50;
  QPluginLoader *local_48;
  QString local_40 [8];
  longlong local_38;
  longlong *local_30;
  
  local_res18._0_4_ = 0;
  puVar11 = &DAT_141913d28;
  bVar4 = QString::operator!=(param_2,"MTK");
  if (bVar4) goto LAB_1403b5c39;
  FUN_1403b6f90(param_1,puVar11,param_3,param_4);
  local_58 = (QMutex *)(param_1 + 0x28);
  if (local_58 != (QMutex *)0x0) {
    QMutex::lock(local_58);
    local_58 = (QMutex *)((ulonglong)local_58 | 1);
  }
  lVar5 = FUN_140115500();
  local_50 = QString::fromAscii_helper("MTK",3);
  FUN_140533060(lVar5,&local_38,(QString *)&local_50);
  QString::~QString((QString *)&local_50);
  if (local_38 == 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MTKSource.cpp"
                           ,0x79);
    QTextStream::operator<<((QTextStream *)*puVar6,"Cannot get MTK package");
    puVar6 = (undefined8 *)CONCAT44(local_res18._4_4_,(undefined4)local_res18);
    if (puVar6 != (undefined8 *)0x0) {
      (**(code **)*puVar6)(puVar6,1);
    }
  }
  else {
    pQVar7 = FUN_14052ebc0(local_38,local_40,'\x01');
    QString::QString((QString *)&local_res20,pQVar7);
    local_res18._0_4_ = 1;
    pQVar7 = (QString *)QString::fromUtf8((char *)&local_48,0x41ce1e60);
    QString::append((QString *)&local_res20,pQVar7);
    QString::~QString((QString *)&local_48);
    pQVar8 = (QPluginLoader *)FUN_140e361a4(0x20);
    local_48 = pQVar8;
    if (pQVar8 == (QPluginLoader *)0x0) {
      pQVar8 = (QPluginLoader *)0x0;
    }
    else {
      QPluginLoader::QPluginLoader(pQVar8,(QString *)&local_res20,(QObject *)0x0);
      *(undefined ***)pQVar8 = QPluginLoader::vftable;
    }
    plVar3 = *(longlong **)(param_1 + 0x30);
    *(QPluginLoader **)(param_1 + 0x30) = pQVar8;
    if (plVar3 != (longlong *)0x0) {
      (**(code **)(*plVar3 + 0x18))(plVar3,1);
    }
    QString::~QString((QString *)&local_res20);
    QString::~QString(local_40);
    pQVar8 = *(QPluginLoader **)(param_1 + 0x30);
    puVar9 = (uint *)QPluginLoader::loadHints(pQVar8);
    *puVar9 = *puVar9 & 0xfffffff7;
    QPluginLoader::setLoadHints(pQVar8);
    pQVar10 = QPluginLoader::instance(*(QPluginLoader **)(param_1 + 0x30));
    if (pQVar10 == (QObject *)0x0) {
      *(undefined8 *)(param_1 + 0x38) = 0;
    }
    else {
      lVar5 = (**(code **)(*(longlong *)pQVar10 + 8))
                        (pQVar10,"cz.compelson.mtkBromExploitInterface/1.0");
      *(longlong *)(param_1 + 0x38) = lVar5;
      if (lVar5 != 0) goto joined_r0x0001403b5c04;
    }
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MTKSource.cpp"
                           ,0x81);
    this = QTextStream::operator<<((QTextStream *)*puVar6,"Cannot load plugin: ");
    pQVar7 = (QString *)QPluginLoader::errorString(*(QPluginLoader **)(param_1 + 0x30));
    QTextStream::operator<<(this,pQVar7);
    QString::~QString((QString *)&local_res18);
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
  }
joined_r0x0001403b5c04:
  if (local_30 != (longlong *)0x0) {
    LOCK();
    plVar3 = local_30 + 1;
    lVar5 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_30)(local_30);
      LOCK();
      piVar1 = (int *)((longlong)local_30 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_30 + 8))(local_30);
      }
    }
  }
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_58);
LAB_1403b5c39:
  QString::~QString(param_2);
  return;
}


/* [VA: 0x1403b5c50 | MOBILeditForensic.exe.c:597617] */
ulonglong FUN_1403b5c50(longlong param_1,undefined8 param_2,longlong param_3)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ulonglong in_RAX;
  QMessageLogger *pQVar4;
  QDebug *pQVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *this;
  ulonglong extraout_RAX;
  QString local_res18 [16];
  QDebug local_38 [8];
  undefined8 *local_30;
  QMessageLogger local_28 [32];
  
  if (((*(int *)(param_3 + 8) == 0x219) &&
      (in_RAX = *(longlong *)(param_3 + 0x10) - 0x8000, (in_RAX & 0xfffffffffffffffb) == 0)) &&
     (*(int *)(*(longlong *)(param_3 + 0x18) + 4) == 3)) {
    QString::fromWCharArray((wchar_t *)local_res18,(int)*(longlong *)(param_3 + 0x18) + 0xc);
    if (*(longlong *)(param_3 + 0x10) == 0x8004) {
      pQVar4 = (QMessageLogger *)QMessageLogger::QMessageLogger(local_28,(char *)0x0,0,(char *)0x0);
      pQVar5 = (QDebug *)QMessageLogger::debug(pQVar4);
      pQVar5 = QDebug::operator<<(pQVar5,"Port disconnected: ");
      QDebug::operator<<(pQVar5,local_res18);
      QDebug::~QDebug(local_38);
      FUN_140406850((QObject *)(param_1 + -0x18),local_res18);
    }
    else if (*(longlong *)(param_3 + 0x10) == 0x8000) {
      QSerialPortInfo::QSerialPortInfo((QSerialPortInfo *)local_38,local_res18);
      uVar2 = QSerialPortInfo::productIdentifier((QSerialPortInfo *)local_38);
      uVar3 = QSerialPortInfo::vendorIdentifier((QSerialPortInfo *)local_38);
      cVar1 = FUN_1403b58e0(param_1 + -0x18,uVar3,uVar2);
      if (cVar1 != '\0') {
        pQVar4 = (QMessageLogger *)
                 QMessageLogger::QMessageLogger(local_28,(char *)0x0,0,(char *)0x0);
        pQVar5 = (QDebug *)QMessageLogger::debug(pQVar4);
        pQVar5 = QDebug::operator<<(pQVar5,"Port connected: ");
        QDebug::operator<<(pQVar5,local_res18);
        QDebug::~QDebug((QDebug *)&local_30);
        FUN_140406820((QObject *)(param_1 + -0x18),local_res18);
      }
      QSerialPortInfo::~QSerialPortInfo((QSerialPortInfo *)local_38);
    }
    else {
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_30,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\MTKSource.cpp"
                             ,0x34);
      this = QTextStream::operator<<((QTextStream *)*puVar7,"Unsupported notification: ");
      QTextStream::operator<<(this,*(__uint64 *)(param_3 + 0x10));
      if (local_30 != (undefined8 *)0x0) {
        (**(code **)*local_30)(local_30,1);
      }
    }
    QString::~QString(local_res18);
    in_RAX = extraout_RAX;
  }
  return in_RAX & 0xffffffffffffff00;
}


/* [VA: 0x1403b5e50 | MOBILeditForensic.exe.c:597682] */
undefined8 * FUN_1403b5e50(undefined8 *param_1)

{
  QObject *pQVar1;
  QString *pQVar2;
  QString *pQVar3;
  QObject *pQVar4;
  undefined8 *local_res8;
  QString local_res10 [8];
  QObject *local_res18;
  
  if ((*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
               0x74) < DAT_143665bd8) &&
     (local_res8 = param_1, FUN_140e3681c(&DAT_143665bd8), DAT_143665bd8 == -1)) {
    pQVar1 = (QObject *)FUN_140e361a4(0x50);
    pQVar4 = (QObject *)0x0;
    local_res18 = pQVar1;
    if (pQVar1 != (QObject *)0x0) {
      pQVar2 = (QString *)QString::QString(local_res10);
      pQVar3 = (QString *)QString::QString((QString *)&local_res8);
      pQVar4 = FUN_1403b3210(pQVar1,pQVar3,pQVar2);
    }
    FUN_1403b2ed0(&DAT_143665bc8,(longlong *)pQVar4);
    if (pQVar1 != (QObject *)0x0) {
      QString::~QString((QString *)&local_res8);
      QString::~QString(local_res10);
    }
    atexit(FUN_1418c2f30);
    _Init_thread_footer(&DAT_143665bd8);
  }
  *param_1 = 0;
  param_1[1] = 0;
  if (DAT_143665bd0 != 0) {
    LOCK();
    *(int *)(DAT_143665bd0 + 8) = *(int *)(DAT_143665bd0 + 8) + 1;
    UNLOCK();
  }
  *param_1 = DAT_143665bc8;
  param_1[1] = DAT_143665bd0;
  return param_1;
}


/* [VA: 0x1403b5f90 | MOBILeditForensic.exe.c:597726] */
ulonglong FUN_1403b5f90(void **param_1,QObject *param_2)

{
  uint uVar1;
  void *pvVar2;
  longlong lVar3;
  QObject *pQVar4;
  longlong *plVar5;
  void **ppvVar6;
  bool bVar7;
  int iVar8;
  int iVar9;
  QObject *pQVar10;
  QObject *pQVar11;
  QObject *pQVar12;
  ulonglong extraout_RAX;
  ulonglong uVar13;
  QString *pQVar14;
  undefined1 *puVar15;
  undefined2 *puVar16;
  undefined4 uVar17;
  QObject *pQVar18;
  QObject *pQVar19;
  QObject *pQVar20;
  bool bVar21;
  QObject local_res18 [8];
  code *local_res20;
  QSlotObjectBase *pQVar22;
  uint in_stack_fffffffffffffdcc;
  code *local_218;
  QObject *local_210;
  code *local_208;
  QObject *local_200;
  QChar local_1f8 [16];
  void **local_1e8;
  QObject *pQStack_1e0;
  void **local_1d8;
  QObject *pQStack_1d0;
  undefined *local_1c8;
  undefined1 local_1c0;
  QObject local_1b8 [16];
  QEventLoop local_1a8 [24];
  QMutex local_190 [64];
  undefined **local_150 [7];
  undefined ***local_118;
  undefined8 local_110 [5];
  undefined8 local_e8 [5];
  undefined8 local_c0 [5];
  undefined8 local_98 [5];
  undefined8 local_70 [7];
  
  pQVar20 = (QObject *)0x0;
  pvVar2 = param_1[2];
  lVar3 = *(longlong *)((longlong)pvVar2 + 0x18);
  if (lVar3 != 0) {
    iVar9 = *(int *)(lVar3 + 8);
    while (iVar9 != 0) {
      LOCK();
      iVar8 = *(int *)(lVar3 + 8);
      bVar21 = iVar9 == iVar8;
      if (bVar21) {
        *(int *)(lVar3 + 8) = iVar9 + 1;
        iVar8 = iVar9;
      }
      UNLOCK();
      iVar9 = iVar8;
      if (bVar21) {
        local_1d8 = *(void ***)((longlong)pvVar2 + 0x10);
        pQVar4 = *(QObject **)((longlong)pvVar2 + 0x18);
        pQStack_1d0 = pQVar4;
        if (pQVar4 != (QObject *)0x0) {
          LOCK();
          *(int *)(pQVar4 + 8) = *(int *)(pQVar4 + 8) + 1;
          UNLOCK();
          LOCK();
          pQVar10 = pQVar4 + 8;
          iVar9 = *(int *)pQVar10;
          *(int *)pQVar10 = *(int *)pQVar10 + -1;
          UNLOCK();
          if (iVar9 == 1) {
            (*(code *)**(undefined8 **)pQVar4)(pQVar4);
            LOCK();
            pQVar10 = pQVar4 + 0xc;
            iVar9 = *(int *)pQVar10;
            *(int *)pQVar10 = *(int *)pQVar10 + -1;
            UNLOCK();
            if (iVar9 == 1) {
              (**(code **)(*(longlong *)pQVar4 + 8))(pQVar4);
            }
          }
        }
        *(undefined4 *)(param_1 + 8) = 1;
        bVar21 = false;
        local_res18[0] = (QObject)0x0;
        pQStack_1e0 = local_res18;
        local_res20 = FUN_1405667f0;
        local_1e8 = param_1;
        local_210 = (QObject *)FUN_140e361a4(0x20);
        pQVar10 = pQVar20;
        if (local_210 != (QObject *)0x0) {
          *(undefined4 *)local_210 = 1;
          *(undefined1 **)(local_210 + 8) = &LAB_1403b5540;
          *(void ***)(local_210 + 0x10) = local_1e8;
          *(QObject **)(local_210 + 0x18) = pQStack_1e0;
          pQVar10 = local_210;
        }
        pQVar11 = (QObject *)&local_res20;
        pQVar18 = param_2;
        pQVar19 = param_2;
        QObject::connectImpl
                  ((QObject *)&local_218,(void **)param_2,pQVar11,(void **)param_2,
                   (QSlotObjectBase *)0x0,(ConnectionType)pQVar10,
                   (int *)CONCAT44(in_stack_fffffffffffffdcc,1),(QMetaObject *)0x0);
        QMetaObject::Connection::~Connection((Connection *)&local_218);
        pQVar10 = pQStack_1d0;
        ppvVar6 = local_1d8;
        while( true ) {
          pQVar12 = (QObject *)0x0;
          if (*(int *)(param_1 + 8) != 1) {
            if (pQVar4 != (QObject *)0x0) {
              LOCK();
              pQVar20 = pQVar4 + 8;
              iVar9 = *(int *)pQVar20;
              *(int *)pQVar20 = *(int *)pQVar20 + -1;
              UNLOCK();
              if (iVar9 == 1) {
                (*(code *)**(undefined8 **)pQVar4)(pQVar4);
                LOCK();
                pQVar20 = pQVar4 + 0xc;
                iVar9 = *(int *)pQVar20;
                *(int *)pQVar20 = *(int *)pQVar20 + -1;
                UNLOCK();
                if (iVar9 == 1) {
                  (**(code **)(*(longlong *)pQVar4 + 8))(pQVar4);
                }
              }
            }
            uVar13 = FUN_1403b4e30((longlong)param_1,pQVar18,pQVar11,pQVar19);
            return uVar13 & 0xffffffffffffff00;
          }
          uVar17 = 180000;
          if (bVar21) {
            uVar17 = 15000;
          }
          FUN_140595280(local_1b8,uVar17);
          local_218 = FUN_140595330;
          local_208 = FUN_140406e20;
          local_210 = (QObject *)FUN_140e361a4(0x18);
          pQVar11 = pQVar12;
          if (local_210 != (QObject *)0x0) {
            *(undefined4 *)local_210 = 1;
            *(undefined1 **)(local_210 + 8) = &LAB_1401206d0;
            *(code **)(local_210 + 0x10) = local_218;
            pQVar11 = local_210;
          }
          pQVar22 = (QSlotObjectBase *)&local_218;
          pQVar19 = local_1b8;
          pQVar18 = (QObject *)&local_208;
          QObject::connectImpl
                    ((QObject *)&local_res20,param_1,pQVar18,(void **)pQVar19,pQVar22,
                     (ConnectionType)pQVar11,(int *)((ulonglong)in_stack_fffffffffffffdcc << 0x20),
                     (QMetaObject *)0x0);
          uVar17 = (undefined4)((ulonglong)pQVar22 >> 0x20);
          if (local_res20 != (code *)0x0) {
            QMetaObject::Connection::isConnected_helper((Connection *)&local_res20);
          }
          QMetaObject::Connection::~Connection((Connection *)&local_res20);
          local_150[0] = std::_Func_impl_no_alloc<>::vftable;
          local_118 = local_150;
          bVar7 = FUN_140595360(local_1b8,(longlong *)local_150);
          if (!bVar7) {
            *(undefined4 *)(param_1 + 8) = 0;
            QString::QString((QString *)&local_res20,"Failed to connect MTK source - timeout");
            FUN_14010a2a0(local_110,(QString *)&local_res20);
                    // WARNING: Subroutine does not return
            _CxxThrowException(local_110,(ThrowInfo *)&DAT_1434a1fe0);
          }
          if (local_res18[0] != (QObject)0x0) {
            QString::QString((QString *)&local_res20,"Canceled");
            FUN_14010a2a0(local_e8,(QString *)&local_res20);
                    // WARNING: Subroutine does not return
            _CxxThrowException(local_e8,(ThrowInfo *)&DAT_1434a1fe0);
          }
          if (!bVar21) {
            if (DAT_143664af0 == (QObject *)0x0) {
              local_1c8 = &DAT_143664bb8;
              local_1c0 = 1;
              EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664bb8);
              if (DAT_143664af0 == (QObject *)0x0) {
                local_200 = (QObject *)FUN_140e361a4(0x50);
                if (local_200 != (QObject *)0x0) {
                  pQVar12 = FUN_140be4020(local_200);
                }
                DAT_143664be0 = 1;
                DAT_143664af0 = pQVar12;
              }
              LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664bb8);
            }
            pQVar11 = DAT_143664af0;
            if (pQVar4 != (QObject *)0x0) {
              LOCK();
              *(int *)(pQVar4 + 8) = *(int *)(pQVar4 + 8) + 1;
              UNLOCK();
            }
            local_1e8 = ppvVar6;
            pQStack_1e0 = pQVar10;
            FUN_140be5040(pQVar11,&local_1e8,(longlong *)pQVar18,pQVar19);
            bVar21 = true;
          }
          plVar5 = param_1[6];
          if (plVar5 == (longlong *)0x0) break;
          pQVar11 = local_res18;
          iVar9 = (**(code **)(*plVar5 + 8))(plVar5,param_1 + 9);
          if (iVar9 == 0) {
            *(undefined4 *)(param_1 + 8) = 2;
            QMutex::~QMutex(local_190);
            QEventLoop::~QEventLoop(local_1a8);
            QObject::~QObject(local_1b8);
            uVar13 = extraout_RAX;
            if (pQVar4 != (QObject *)0x0) {
              LOCK();
              pQVar20 = pQVar4 + 8;
              uVar1 = *(uint *)pQVar20;
              uVar13 = (ulonglong)uVar1;
              *(uint *)pQVar20 = *(uint *)pQVar20 - 1;
              UNLOCK();
              if (uVar1 == 1) {
                uVar13 = (*(code *)**(undefined8 **)pQVar4)(pQVar4);
                LOCK();
                pQVar20 = pQVar4 + 0xc;
                iVar9 = *(int *)pQVar20;
                *(int *)pQVar20 = *(int *)pQVar20 + -1;
                UNLOCK();
                if (iVar9 == 1) {
                  uVar13 = (**(code **)(*(longlong *)pQVar4 + 8))(pQVar4);
                }
              }
            }
            return CONCAT71((int7)(uVar13 >> 8),1);
          }
          if (iVar9 != 1) {
            if (iVar9 != 2) {
              pQVar14 = (QString *)
                        QString::QString((QString *)&local_210,"Unknown status option: %1");
              puVar15 = FUN_140150b10((undefined1 *)&local_res20,0x20);
              puVar16 = (undefined2 *)QChar::QChar(local_1f8,*puVar15);
              pQVar14 = (QString *)
                        QString::arg(pQVar14,&local_200,iVar9,0,CONCAT44(uVar17,10),*puVar16);
              FUN_14010a2a0(local_98,pQVar14);
                    // WARNING: Subroutine does not return
              _CxxThrowException(local_98,(ThrowInfo *)&DAT_1434a1fe0);
            }
            QString::QString((QString *)&local_res20,"Failed to connect MTK source");
            FUN_14010a2a0(local_70,(QString *)&local_res20);
                    // WARNING: Subroutine does not return
            _CxxThrowException(local_70,(ThrowInfo *)&DAT_1434a1fe0);
          }
          pQVar20 = pQVar20 + 1;
          pQVar18 = pQVar20;
          FUN_140566960(param_2,pQVar20);
          QMutex::~QMutex(local_190);
          QEventLoop::~QEventLoop(local_1a8);
          QObject::~QObject(local_1b8);
        }
        QString::QString((QString *)&local_res20,"Device is not available");
        FUN_14010a2a0(local_c0,(QString *)&local_res20);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_c0,(ThrowInfo *)&DAT_1434a1fe0);
      }
    }
  }
                    // WARNING: Subroutine does not return
  FUN_1403970f0();
}


/* [VA: 0x1403b65a0 | MOBILeditForensic.exe.c:598003] */
QByteArray *
FUN_1403b65a0(longlong param_1,QByteArray *param_2,undefined4 param_3,undefined8 param_4)

{
  int iVar1;
  QByteArray local_res8 [8];
  
  if (*(longlong *)(param_1 + 0x30) == 0) {
    QByteArray::QByteArray(param_2);
  }
  else {
    QByteArray::QByteArray(local_res8);
    iVar1 = (**(code **)(**(longlong **)(param_1 + 0x30) + 0x20))
                      (*(longlong **)(param_1 + 0x30),param_3,param_4,local_res8);
    if (iVar1 == 0) {
      QByteArray::QByteArray(param_2,local_res8);
    }
    else {
      QByteArray::QByteArray(param_2);
    }
    QByteArray::~QByteArray(local_res8);
  }
  return param_2;
}


/* [VA: 0x1403b6630 | MOBILeditForensic.exe.c:598030] */
ulonglong FUN_1403b6630(longlong param_1,longlong *param_2,undefined8 param_3,undefined4 param_4)

{
  longlong *plVar1;
  int iVar2;
  ulonglong in_RAX;
  ulonglong uVar3;
  undefined8 local_res8;
  undefined8 local_d8;
  undefined ***local_d0;
  longlong *local_c8;
  undefined8 uStack_c0;
  undefined8 *local_b8;
  undefined **local_b0;
  longlong *local_a8;
  undefined8 uStack_a0;
  undefined8 *local_98;
  undefined ***local_78;
  longlong *local_70;
  undefined **local_68;
  longlong local_60 [7];
  longlong *local_28;
  
  plVar1 = *(longlong **)(param_1 + 0x30);
  if (plVar1 == (longlong *)0x0) {
    uVar3 = in_RAX & 0xffffffffffffff00;
  }
  else {
    local_res8 = 0;
    uVar3 = (**(code **)(*plVar1 + 0x18))(plVar1,param_4,&local_res8);
    if ((int)uVar3 == 0) {
      (**(code **)(*param_2 + 0x58))(param_2,0,local_res8);
      local_d8 = 0;
      local_b8 = &local_d8;
      local_b0 = std::_Func_impl_no_alloc<>::vftable;
      local_78 = &local_b0;
      local_d0 = &local_b0;
      local_68 = qunlocking::mtk::CReadCallback::vftable;
      local_70 = local_60;
      local_28 = (longlong *)0x0;
      local_c8 = param_2;
      uStack_c0 = param_3;
      local_a8 = param_2;
      uStack_a0 = param_3;
      local_98 = local_b8;
      local_28 = FUN_1403b4630((longlong)&local_b0,local_60);
      if (local_78 != (undefined ***)0x0) {
        (*(code *)(*local_78)[4])
                  (local_78,CONCAT71((int7)((ulonglong)&local_b0 >> 8),local_78 != &local_b0));
        local_78 = (undefined ***)0x0;
      }
      iVar2 = (**(code **)(**(longlong **)(param_1 + 0x30) + 0x10))
                        (*(longlong **)(param_1 + 0x30),param_4,0,local_res8,&local_68);
      if (local_28 != (longlong *)0x0) {
        (**(code **)(*local_28 + 0x20))
                  (local_28,CONCAT71((int7)((ulonglong)*local_28 >> 8),local_28 != local_60));
      }
      uVar3 = (ulonglong)(iVar2 == 0);
    }
    else {
      uVar3 = uVar3 & 0xffffffffffffff00;
    }
  }
  return uVar3;
}


/* [VA: 0x1403b67d0 | MOBILeditForensic.exe.c:598098] */
void FUN_1403b67d0(QObject *param_1,QString *param_2)

{
  TimerType TVar1;
  QSlotObjectBase *pQVar2;
  
  if (*(int *)(param_1 + 0x40) == 1) {
    if (param_1[0x44] != (QObject)0x0) {
      pQVar2 = (QSlotObjectBase *)FUN_140e361a4(0x18);
      if (pQVar2 != (QSlotObjectBase *)0x0) {
        *(undefined4 *)pQVar2 = 1;
        *(undefined1 **)(pQVar2 + 8) = &LAB_1403b5720;
        *(code **)(pQVar2 + 0x10) = FUN_1403b4910;
      }
                    // WARNING: Could not recover jumptable at 0x0001403b682d. Too many branches
                    // WARNING: Treating indirect jump as call
      QMetaObject::invokeMethodImpl(param_1,pQVar2,2,(void *)0x0);
      return;
    }
    param_1[0x44] = (QObject)0x1;
    QString::operator=((QString *)(param_1 + 0x48),param_2);
    TVar1 = QTimer::defaultTypeFor(400);
    pQVar2 = (QSlotObjectBase *)FUN_140e361a4(0x18);
    if (pQVar2 != (QSlotObjectBase *)0x0) {
      *(undefined4 *)pQVar2 = 1;
      *(undefined1 **)(pQVar2 + 8) = &LAB_1403b5720;
      *(code **)(pQVar2 + 0x10) = FUN_1403b4910;
    }
    QTimer::singleShotImpl(400,TVar1,param_1,pQVar2);
  }
  return;
}


/* [VA: 0x1403b68b0 | MOBILeditForensic.exe.c:598133] */
void FUN_1403b68b0(longlong param_1,QString *param_2,undefined8 param_3,undefined8 param_4)

{
  bool bVar1;
  
  if (*(int *)(param_1 + 0x40) - 2U < 2) {
    bVar1 = operator==((QString *)(param_1 + 0x48),param_2);
    if (bVar1) {
      FUN_1403b4e30(param_1,param_2,param_3,param_4);
      return;
    }
  }
  return;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address


/* [VA: 0x1403b68f0 | MOBILeditForensic.exe.c:598152] */
int FUN_1403b68f0(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  QByteArray *pQVar5;
  longlong lVar6;
  QByteArray local_res8 [8];
  
  iVar2 = DAT_143665c14;
  if (DAT_143665c14 == 0) {
    pcVar4 = QMetaType::typeName(0xc);
    if (pcVar4 == (char *)0x0) {
      lVar6 = 0;
    }
    else {
      lVar6 = -1;
      do {
        lVar6 = lVar6 + 1;
      } while (pcVar4[lVar6] != '\0');
    }
    QByteArray::QByteArray(local_res8);
    QByteArray::reserve(local_res8,(int)lVar6 + 0xb);
    pQVar5 = QByteArray::append(local_res8,"QVector",7);
    pQVar5 = QByteArray::append(pQVar5,'<');
    QByteArray::append(pQVar5,pcVar4,(int)lVar6);
    bVar1 = QByteArray::endsWith(local_res8,'>');
    if (bVar1) {
      QByteArray::append(local_res8,' ');
    }
    QByteArray::append(local_res8,'>');
    iVar2 = QMetaType::registerNormalizedType(local_res8,&LAB_1403b45c0,FUN_1403b4460,8,0x107,0);
    if (0 < iVar2) {
      iVar3 = FUN_140359350();
      bVar1 = QMetaType::hasRegisteredConverterFunction(iVar2,iVar3);
      if (!bVar1) {
        if ((*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8)
                     + 0x74) < DAT_143665c30) &&
           (FUN_140e3681c(&DAT_143665c30), DAT_143665c30 == -1)) {
          _DAT_143665c20 = FUN_1403b4b20;
          atexit(FUN_1418c2f00);
          _Init_thread_footer(&DAT_143665c30);
        }
        QMetaType::registerConverterFunction
                  ((AbstractConverterFunction *)&DAT_143665c20,iVar2,iVar3);
      }
    }
    DAT_143665c14 = iVar2;
    QByteArray::~QByteArray(local_res8);
  }
  return iVar2;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address


/* [VA: 0x1403b6a90 | MOBILeditForensic.exe.c:598211] */
int FUN_1403b6a90(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  QByteArray *pQVar5;
  longlong lVar6;
  QByteArray local_res8 [8];
  
  iVar2 = DAT_143665c14;
  if (DAT_143665c14 == 0) {
    pcVar4 = QMetaType::typeName(0xc);
    if (pcVar4 == (char *)0x0) {
      lVar6 = 0;
    }
    else {
      lVar6 = -1;
      do {
        lVar6 = lVar6 + 1;
      } while (pcVar4[lVar6] != '\0');
    }
    QByteArray::QByteArray(local_res8);
    QByteArray::reserve(local_res8,(int)lVar6 + 0xb);
    pQVar5 = QByteArray::append(local_res8,"QVector",7);
    pQVar5 = QByteArray::append(pQVar5,'<');
    QByteArray::append(pQVar5,pcVar4,(int)lVar6);
    bVar1 = QByteArray::endsWith(local_res8,'>');
    if (bVar1) {
      QByteArray::append(local_res8,' ');
    }
    QByteArray::append(local_res8,'>');
    iVar2 = QMetaType::registerNormalizedType(local_res8,&LAB_1403b45c0,FUN_1403b4460,8,0x107,0);
    if (0 < iVar2) {
      iVar3 = FUN_140359350();
      bVar1 = QMetaType::hasRegisteredConverterFunction(iVar2,iVar3);
      if (!bVar1) {
        if ((*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8)
                     + 0x74) < DAT_143665c30) &&
           (FUN_140e3681c(&DAT_143665c30), DAT_143665c30 == -1)) {
          _DAT_143665c20 = FUN_1403b4b20;
          atexit(FUN_1418c2f00);
          _Init_thread_footer(&DAT_143665c30);
        }
        QMetaType::registerConverterFunction
                  ((AbstractConverterFunction *)&DAT_143665c20,iVar2,iVar3);
      }
    }
    DAT_143665c14 = iVar2;
    QByteArray::~QByteArray(local_res8);
  }
  return iVar2;
}


/* [VA: 0x1403b6c30 | MOBILeditForensic.exe.c:598268] */
int FUN_1403b6c30(void)

{
  int iVar1;
  char *pcVar2;
  QByteArray *this;
  longlong lVar3;
  QByteArray local_res8 [8];
  
  iVar1 = DAT_143665c18;
  if (DAT_143665c18 == 0) {
    pcVar2 = QMetaObject::className((QMetaObject *)&DAT_1434ee6b8);
    QByteArray::QByteArray(local_res8);
    lVar3 = -1;
    do {
      lVar3 = lVar3 + 1;
    } while (pcVar2[lVar3] != '\0');
    QByteArray::reserve(local_res8,(int)lVar3 + 1);
    this = QByteArray::append(local_res8,pcVar2);
    QByteArray::append(this,'*');
    iVar1 = QMetaType::registerNormalizedType
                      (local_res8,&DAT_1403b45a0,&LAB_1403b4440,8,0x10c,&DAT_1434ee6b8);
    DAT_143665c18 = iVar1;
    QByteArray::~QByteArray(local_res8);
  }
  return iVar1;
}


/* [VA: 0x1403b6cf0 | MOBILeditForensic.exe.c:598298] */
int FUN_1403b6cf0(void)

{
  int iVar1;
  char *pcVar2;
  QByteArray *this;
  longlong lVar3;
  QByteArray local_res8 [32];
  
  iVar1 = DAT_143665c1c;
  if (DAT_143665c1c == 0) {
    pcVar2 = QMetaObject::className((QMetaObject *)staticMetaObject_exref);
    QByteArray::QByteArray(local_res8);
    lVar3 = -1;
    do {
      lVar3 = lVar3 + 1;
    } while (pcVar2[lVar3] != '\0');
    QByteArray::reserve(local_res8,(int)lVar3 + 1);
    this = QByteArray::append(local_res8,pcVar2);
    QByteArray::append(this,'*');
    iVar1 = QMetaType::registerNormalizedType
                      (local_res8,&DAT_1403b45b0,&LAB_1403b4450,8,0x10c,staticMetaObject_exref);
    DAT_143665c1c = iVar1;
    QByteArray::~QByteArray(local_res8);
  }
  return iVar1;
}


/* [VA: 0x1403b6db0 | MOBILeditForensic.exe.c:598328] */
int FUN_1403b6db0(void)

{
  int iVar1;
  char *pcVar2;
  QByteArray *this;
  longlong lVar3;
  QByteArray local_res8 [8];
  
  iVar1 = DAT_143665c18;
  if (DAT_143665c18 == 0) {
    pcVar2 = QMetaObject::className((QMetaObject *)&DAT_1434ee6b8);
    QByteArray::QByteArray(local_res8);
    lVar3 = -1;
    do {
      lVar3 = lVar3 + 1;
    } while (pcVar2[lVar3] != '\0');
    QByteArray::reserve(local_res8,(int)lVar3 + 1);
    this = QByteArray::append(local_res8,pcVar2);
    QByteArray::append(this,'*');
    iVar1 = QMetaType::registerNormalizedType
                      (local_res8,&DAT_1403b45a0,&LAB_1403b4440,8,0x10c,&DAT_1434ee6b8);
    DAT_143665c18 = iVar1;
    QByteArray::~QByteArray(local_res8);
  }
  return iVar1;
}


/* [VA: 0x1403b6e70 | MOBILeditForensic.exe.c:598358] */
int FUN_1403b6e70(void)

{
  int iVar1;
  char *pcVar2;
  QByteArray *this;
  longlong lVar3;
  QByteArray local_res8 [32];
  
  iVar1 = DAT_143665c1c;
  if (DAT_143665c1c == 0) {
    pcVar2 = QMetaObject::className((QMetaObject *)staticMetaObject_exref);
    QByteArray::QByteArray(local_res8);
    lVar3 = -1;
    do {
      lVar3 = lVar3 + 1;
    } while (pcVar2[lVar3] != '\0');
    QByteArray::reserve(local_res8,(int)lVar3 + 1);
    this = QByteArray::append(local_res8,pcVar2);
    QByteArray::append(this,'*');
    iVar1 = QMetaType::registerNormalizedType
                      (local_res8,&DAT_1403b45b0,&LAB_1403b4450,8,0x10c,staticMetaObject_exref);
    DAT_143665c1c = iVar1;
    QByteArray::~QByteArray(local_res8);
  }
  return iVar1;
}


/* [VA: 0x1403b6f30 | MOBILeditForensic.exe.c:598388] */
QVariant * FUN_1403b6f30(longlong param_1,QVariant *param_2,int *param_3)

{
  if (*param_3 == 1) {
    QVariant::QVariant(param_2,(QString *)(*(longlong *)(param_1 + 0x48) + 0x18));
    return param_2;
  }
  if (*param_3 != 2) {
    QVariant::QVariant(param_2);
    return param_2;
  }
  QVariant::QVariant(param_2,(QString *)(*(longlong *)(param_1 + 0x48) + 0x20));
  return param_2;
}


/* [VA: 0x1403b6f90 | MOBILeditForensic.exe.c:598405] */
void FUN_1403b6f90(longlong param_1,undefined8 param_2,TypeDescriptor *param_3,
                  TypeDescriptor *param_4)

{
  int *piVar1;
  longlong *plVar2;
  uint *puVar3;
  uint uVar4;
  int iVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  code *pcVar9;
  void *pvVar10;
  Data *pDVar11;
  longlong lVar12;
  longlong *plVar13;
  char cVar14;
  longlong lVar15;
  void **ppvVar16;
  void **ppvVar17;
  longlong *plVar18;
  QListData *pQVar19;
  Data *pDVar20;
  Data *local_res10;
  QMutex *local_res18;
  longlong *local_res20;
  longlong *local_98;
  longlong *local_90;
  undefined8 local_88;
  longlong *local_80;
  undefined8 local_78;
  longlong *local_70;
  longlong *local_68;
  longlong *local_60;
  longlong local_58;
  longlong *local_50;
  
  local_res18 = (QMutex *)(param_1 + 0x28);
  if (local_res18 != (QMutex *)0x0) {
    QMutex::lock(local_res18);
    local_res18 = (QMutex *)((ulonglong)local_res18 | 1);
  }
  if (*(longlong *)(param_1 + 0x38) == 0) goto LAB_1403b72b8;
  lVar15 = FUN_14015ee60();
  pQVar19 = (QListData *)(lVar15 + 0x28);
  FUN_1401e7830((QListData *)&local_res10,pQVar19);
  ppvVar16 = QListData::begin((QListData *)&local_res10);
  ppvVar17 = QListData::end((QListData *)&local_res10);
  pDVar11 = local_res10;
  for (; ppvVar16 != ppvVar17; ppvVar16 = ppvVar16 + 1) {
    plVar6 = *ppvVar16;
    if (plVar6[1] != 0) {
      LOCK();
      piVar1 = (int *)(plVar6[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    plVar7 = (longlong *)*plVar6;
    plVar8 = (longlong *)plVar6[1];
    if (plVar6[3] != 0) {
      LOCK();
      piVar1 = (int *)(plVar6[3] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_58 = plVar6[2];
    plVar6 = (longlong *)plVar6[3];
    local_res10 = pDVar11;
    local_68 = plVar7;
    local_60 = plVar8;
    local_50 = plVar6;
    local_res20 = FUN_140bbc000(&local_78,pQVar19,param_3,param_4);
    plVar18 = plVar7;
    if (plVar7 == (longlong *)0x0) {
      plVar18 = FUN_140bbc000(&local_88,pQVar19,param_3,param_4);
      plVar18 = (longlong *)FUN_140111d50(plVar18,pQVar19,param_3,param_4);
      plVar13 = local_80;
      if (local_80 != (longlong *)0x0) {
        LOCK();
        plVar2 = local_80 + 1;
        lVar15 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar15 == 1) {
          (**(code **)*local_80)(local_80);
          LOCK();
          piVar1 = (int *)((longlong)plVar13 + 0xc);
          iVar5 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar5 == 1) {
            (**(code **)(*plVar13 + 8))(plVar13);
          }
        }
      }
    }
    pcVar9 = *(code **)(*plVar18 + 0x248);
    pQVar19 = (QListData *)FUN_140111d50(local_res20,pQVar19,param_3,param_4);
    cVar14 = (*pcVar9)(plVar18);
    plVar18 = local_70;
    if (local_70 != (longlong *)0x0) {
      LOCK();
      puVar3 = (uint *)(local_70 + 1);
      uVar4 = *puVar3;
      pQVar19 = (QListData *)(ulonglong)uVar4;
      *puVar3 = *puVar3 - 1;
      UNLOCK();
      if (uVar4 == 1) {
        pQVar19 = (QListData *)*local_70;
        (**(code **)pQVar19)(local_70);
        LOCK();
        piVar1 = (int *)((longlong)plVar18 + 0xc);
        iVar5 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          (**(code **)(*plVar18 + 8))(plVar18);
        }
      }
    }
    if (cVar14 != '\0') {
      if (plVar8 != (longlong *)0x0) {
        LOCK();
        *(int *)(plVar8 + 1) = (int)plVar8[1] + 1;
        UNLOCK();
      }
      local_98 = plVar7;
      local_90 = plVar8;
      lVar15 = FUN_140111d50((longlong *)&local_98,pQVar19,param_3,param_4);
      param_4 = &qunlocking::CMtkSource::RTTI_Type_Descriptor;
      param_3 = &qsources::CSource::RTTI_Type_Descriptor;
      pQVar19 = (QListData *)0x0;
      lVar15 = __RTDynamicCast(lVar15);
      if (plVar8 != (longlong *)0x0) {
        LOCK();
        plVar7 = plVar8 + 1;
        lVar12 = *plVar7;
        *(int *)plVar7 = (int)*plVar7 + -1;
        UNLOCK();
        if ((int)lVar12 == 1) {
          pQVar19 = (QListData *)*plVar8;
          (**(code **)pQVar19)(plVar8);
          LOCK();
          piVar1 = (int *)((longlong)plVar8 + 0xc);
          iVar5 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar5 == 1) {
            (**(code **)(*plVar8 + 8))(plVar8);
          }
        }
      }
      if (lVar15 != 0) {
        FUN_140406760(*(QObject **)(lVar15 + 0x48));
      }
    }
    if (plVar6 != (longlong *)0x0) {
      LOCK();
      plVar7 = plVar6 + 1;
      lVar15 = *plVar7;
      *(int *)plVar7 = (int)*plVar7 + -1;
      UNLOCK();
      if ((int)lVar15 == 1) {
        (**(code **)*plVar6)(plVar6);
        LOCK();
        piVar1 = (int *)((longlong)plVar6 + 0xc);
        iVar5 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          (**(code **)(*plVar6 + 8))(plVar6);
        }
      }
    }
    if (plVar8 != (longlong *)0x0) {
      LOCK();
      plVar6 = plVar8 + 1;
      lVar15 = *plVar6;
      *(int *)plVar6 = (int)*plVar6 + -1;
      UNLOCK();
      if ((int)lVar15 == 1) {
        (**(code **)*plVar8)(plVar8);
        LOCK();
        piVar1 = (int *)((longlong)plVar8 + 0xc);
        iVar5 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          (**(code **)(*plVar8 + 8))(plVar8);
        }
      }
    }
    pDVar11 = local_res10;
  }
  if (*(int *)pDVar11 == 0) {
LAB_1403b7239:
    iVar5 = *(int *)(pDVar11 + 8);
    pDVar20 = pDVar11 + (longlong)*(int *)(pDVar11 + 0xc) * 8 + 0x10;
    while (pDVar20 != pDVar11 + (longlong)iVar5 * 8 + 0x10) {
      pDVar20 = pDVar20 + -8;
      pvVar10 = *(void **)pDVar20;
      if (pvVar10 != (void *)0x0) {
        FUN_1401e8870((longlong)pvVar10);
        thunk_FUN_140e3676c(pvVar10);
      }
    }
    QListData::dispose(pDVar11);
  }
  else if (*(int *)pDVar11 != -1) {
    LOCK();
    iVar5 = *(int *)pDVar11;
    *(int *)pDVar11 = *(int *)pDVar11 + -1;
    UNLOCK();
    if (iVar5 == 1) goto LAB_1403b7239;
  }
  *(undefined8 *)(param_1 + 0x38) = 0;
  QPluginLoader::unload(*(QPluginLoader **)(param_1 + 0x30));
  plVar6 = *(longlong **)(param_1 + 0x30);
  *(undefined8 *)(param_1 + 0x30) = 0;
  if (plVar6 != (longlong *)0x0) {
    (**(code **)(*plVar6 + 0x18))(plVar6,1);
  }
LAB_1403b72b8:
  QMutexLocker::~QMutexLocker((QMutexLocker *)&local_res18);
  return;
}


/* [VA: 0x1403b72e0 | MOBILeditForensic.exe.c:598635] */
longlong * FUN_1403b72e0(longlong *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong lVar2;
  
  lVar2 = __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                          &qunlocking::CSpreadtrumSource::RTTI_Type_Descriptor,0);
  *param_1 = 0;
  param_1[1] = 0;
  if (lVar2 != 0) {
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    *param_1 = lVar2;
    param_1[1] = param_2[1];
  }
  return param_1;
}


/* [VA: 0x1403b7350 | MOBILeditForensic.exe.c:598660] */
undefined8 * FUN_1403b7350(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong *plVar6;
  longlong lVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  
  puVar9 = (undefined8 *)0x0;
  puVar8 = (undefined8 *)FUN_140e361a4(0x10);
  if (puVar8 != (undefined8 *)0x0) {
    uVar4 = *param_2;
    uVar5 = param_2[1];
    *param_2 = 0;
    param_2[1] = 0;
    *puVar8 = uVar4;
    puVar8[1] = uVar5;
    puVar9 = puVar8;
  }
  *param_1 = puVar9;
  plVar6 = (longlong *)param_2[1];
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar6 + 1;
    lVar7 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar6)(plVar6);
      LOCK();
      piVar2 = (int *)((longlong)plVar6 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar6 + 8))(plVar6);
      }
    }
  }
  return param_1;
}


/* [VA: 0x1403b7430 | MOBILeditForensic.exe.c:598709] */
void FUN_1403b7430(longlong param_1)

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


/* [VA: 0x1403b7480 | MOBILeditForensic.exe.c:598742] */
void FUN_1403b7480(longlong param_1)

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


/* [VA: 0x1403b74d0 | MOBILeditForensic.exe.c:598775] */
void FUN_1403b74d0(longlong param_1)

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


/* [VA: 0x1403b7520 | MOBILeditForensic.exe.c:598808] */
void FUN_1403b7520(longlong param_1)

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


/* [VA: 0x1403b7570 | MOBILeditForensic.exe.c:598841] */
void FUN_1403b7570(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  void *pvVar4;
  longlong *plVar5;
  longlong lVar6;
  
  pvVar4 = (void *)*param_1;
  if (pvVar4 != (void *)0x0) {
    plVar5 = *(longlong **)((longlong)pvVar4 + 8);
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
    thunk_FUN_140e3676c(pvVar4);
  }
  return;
}



void thunk_FUN_1403b7570(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  void *pvVar4;
  longlong *plVar5;
  longlong lVar6;
  
  pvVar4 = (void *)*param_1;
  if (pvVar4 != (void *)0x0) {
    plVar5 = *(longlong **)((longlong)pvVar4 + 8);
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
    thunk_FUN_140e3676c(pvVar4);
  }
  return;
}


/* [VA: 0x1403b75f0 | MOBILeditForensic.exe.c:598917] */
undefined8 * FUN_1403b75f0(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b7620 | MOBILeditForensic.exe.c:598929] */
undefined8 * FUN_1403b7620(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b7650 | MOBILeditForensic.exe.c:598941] */
undefined8 * FUN_1403b7650(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b7680 | MOBILeditForensic.exe.c:598953] */
undefined8 * FUN_1403b7680(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b76b0 | MOBILeditForensic.exe.c:598965] */
void FUN_1403b76b0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403b76bd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403b76d0 | MOBILeditForensic.exe.c:598979] */
void FUN_1403b76d0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403b76dd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403b76f0 | MOBILeditForensic.exe.c:598993] */
void FUN_1403b76f0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403b76fd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403b7710 | MOBILeditForensic.exe.c:599007] */
void FUN_1403b7710(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403b771d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403b7730 | MOBILeditForensic.exe.c:599021] */
void FUN_1403b7730(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  QByteArray::~QByteArray((QByteArray *)(param_1 + 0x40));
  plVar4 = *(longlong **)(param_1 + 0x38);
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
                    // WARNING: Could not recover jumptable at 0x0001403b7794. Too many branches
                    // WARNING: Treating indirect jump as call
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 0x18));
  return;
}


/* [VA: 0x1403b77a0 | MOBILeditForensic.exe.c:599058] */
void FUN_1403b77a0(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 0x38);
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
                    // WARNING: Could not recover jumptable at 0x0001403b77fa. Too many branches
                    // WARNING: Treating indirect jump as call
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 0x18));
  return;
}


/* [VA: 0x1403b7810 | MOBILeditForensic.exe.c:599094] */
void FUN_1403b7810(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403b7814. Too many branches
                    // WARNING: Treating indirect jump as call
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 0x18));
  return;
}


/* [VA: 0x1403b7820 | MOBILeditForensic.exe.c:599105] */
void FUN_1403b7820(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 0x38);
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
                    // WARNING: Could not recover jumptable at 0x0001403b787a. Too many branches
                    // WARNING: Treating indirect jump as call
  QJsonObject::~QJsonObject((QJsonObject *)(param_1 + 0x18));
  return;
}


/* [VA: 0x1403b7890 | MOBILeditForensic.exe.c:599141] */
ulonglong FUN_1403b7890(undefined8 *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  ulonglong uVar6;
  longlong local_18;
  longlong lStack_10;
  
  plVar4 = (longlong *)*param_1;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *param_2;
  lStack_10 = param_2[1];
  uVar6 = FUN_1403b7930(plVar4,&local_18,param_3,param_4);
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
      uVar6 = uVar6 & 0xff;
    }
  }
  return uVar6;
}


/* [VA: 0x1403c33b0 | MOBILeditForensic.exe.c:608432] */
QObject * FUN_1403c33b0(QObject *param_1)

{
  QCoreApplication *this;
  QThread *pQVar1;
  QObject *pQVar2;
  QObject *pQVar3;
  longlong lVar4;
  undefined8 uVar5;
  QTypedArrayData<> *local_res10;
  QObject *local_res18;
  uint in_stack_ffffffffffffff7c;
  code *local_48;
  longlong lStack_40;
  undefined *local_38;
  undefined1 local_30;
  code *local_28;
  undefined8 uStack_20;
  
  pQVar3 = (QObject *)0x0;
  QObject::QObject(param_1,(QObject *)0x0);
  *(undefined ***)param_1 = qunlocking::_anon_BB401FB7::CSpreadtrumPluginManager::vftable;
  *(undefined ***)(param_1 + 0x10) = qunlocking::_anon_BB401FB7::CSpreadtrumPluginManager::vftable;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0;
  this = QCoreApplication::instance();
  pQVar1 = QObject::thread((QObject *)this);
  QObject::moveToThread(param_1,pQVar1);
  if (DAT_143664900 == (QObject *)0x0) {
    local_38 = &DAT_1436649d8;
    local_30 = 1;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
    if (DAT_143664900 == (QObject *)0x0) {
      local_res18 = (QObject *)FUN_140e361a4(0x50);
      pQVar2 = pQVar3;
      if (local_res18 != (QObject *)0x0) {
        pQVar2 = FUN_140531310(local_res18);
      }
      DAT_143664a00 = 1;
      DAT_143664900 = pQVar2;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
  }
  pQVar2 = DAT_143664900;
  lStack_40 = (ulonglong)uStack_20._4_4_ << 0x20;
  local_48 = FUN_1403c6780;
  uStack_20 = (ulonglong)uStack_20._4_4_ << 0x20;
  local_28 = FUN_1405360a0;
  local_res18 = (QObject *)FUN_140e361a4(0x20);
  if (local_res18 != (QObject *)0x0) {
    *(undefined4 *)local_res18 = 1;
    *(code **)(local_res18 + 8) = FUN_1403c6540;
    *(code **)(local_res18 + 0x10) = local_48;
    *(longlong *)(local_res18 + 0x18) = lStack_40;
    pQVar3 = local_res18;
  }
  QObject::connectImpl
            ((QObject *)&local_res10,(void **)pQVar2,(QObject *)&local_28,(void **)param_1,
             (QSlotObjectBase *)&local_48,(ConnectionType)pQVar3,
             (int *)((ulonglong)in_stack_ffffffffffffff7c << 0x20),(QMetaObject *)0x0);
  if (local_res10 != (QTypedArrayData<> *)0x0) {
    QMetaObject::Connection::isConnected_helper((Connection *)&local_res10);
  }
  QMetaObject::Connection::~Connection((Connection *)&local_res10);
  lVar4 = FUN_140115500();
  local_res10 = QString::fromAscii_helper("SPD",3);
  uVar5 = FUN_140534e30(lVar4,(QString *)&local_res10);
  QString::~QString((QString *)&local_res10);
  if ((char)uVar5 != '\0') {
    local_res10 = QString::fromAscii_helper("SPD",3);
    FUN_1403c6780((longlong)param_1,(QString *)&local_res10);
  }
  return param_1;
}


/* [VA: 0x1403c35b0 | MOBILeditForensic.exe.c:608509] */
QObject * FUN_1403c35b0(QObject *param_1,QString *param_2,QString *param_3,QListData *param_4)

{
  int *piVar1;
  QVariant *this;
  int *piVar2;
  longlong lVar3;
  undefined8 *puVar4;
  bool bVar5;
  int iVar6;
  int iVar7;
  QArrayData *pQVar8;
  void **ppvVar9;
  void **ppvVar10;
  QJsonObject *pQVar11;
  QMapNodeBase *this_00;
  longlong *plVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  longlong *plVar16;
  QArrayData *this_01;
  QArrayData *local_78;
  undefined8 local_70;
  undefined8 uStack_68;
  QMapDataBase *local_60;
  QJsonObject local_58 [16];
  QMapDataBase *local_48 [2];
  
  plVar16 = (longlong *)0x0;
  FUN_140c8fb30(param_1,param_2,param_3);
  *(undefined ***)param_1 = qunlocking::CSpreadtrumSource::vftable;
  *(undefined ***)(param_1 + 0x48) = qunlocking::CSpreadtrumSource::vftable;
  *(undefined8 *)(param_1 + 0xa0) = 0;
  pQVar8 = QArrayData::sharedNull();
  local_78 = pQVar8;
  ppvVar9 = QListData::begin(param_4);
  ppvVar10 = QListData::end(param_4);
  for (; ppvVar9 != ppvVar10; ppvVar9 = ppvVar9 + 1) {
    this = *ppvVar9;
    iVar6 = FUN_140394610();
    iVar7 = QVariant::userType(this);
    if (iVar6 == iVar7) {
      pQVar11 = QVariant::constData(this);
      QJsonObject::QJsonObject((QJsonObject *)&local_70,pQVar11);
      piVar2 = *(int **)(pQVar11 + 0x10);
      if (*piVar2 == 0) {
        local_60 = QMapDataBase::createData();
        if (*(Color **)(*(longlong *)(pQVar11 + 0x10) + 0x10) != (Color *)0x0) {
          this_00 = FUN_14038a420(*(Color **)(*(longlong *)(pQVar11 + 0x10) + 0x10),local_60);
          *(QMapNodeBase **)(local_60 + 0x10) = this_00;
          QMapNodeBase::setParent(this_00,(QMapNodeBase *)(local_60 + 8));
          QMapDataBase::recalcMostLeftNode(local_60);
        }
      }
      else {
        if (*piVar2 != -1) {
          LOCK();
          *piVar2 = *piVar2 + 1;
          UNLOCK();
        }
        local_60 = *(QMapDataBase **)(pQVar11 + 0x10);
      }
    }
    else {
      QJsonObject::QJsonObject(local_58);
      local_48[0] = (QMapDataBase *)shared_null_exref;
      bVar5 = QVariant::convert(this,iVar6,local_58);
      if (bVar5) {
        QJsonObject::QJsonObject((QJsonObject *)&local_70,local_58);
        local_60 = local_48[0];
        local_48[0] = (QMapDataBase *)shared_null_exref;
      }
      else {
        local_70 = 0;
        uStack_68 = 0;
        local_60 = (QMapDataBase *)0x0;
        QJsonObject::QJsonObject((QJsonObject *)&local_70);
        local_60 = (QMapDataBase *)shared_null_exref;
      }
      FUN_140388740(local_48);
      QJsonObject::~QJsonObject(local_58);
    }
    uVar13 = *(uint *)(pQVar8 + 8) & 0x7fffffff;
    uVar14 = *(int *)(pQVar8 + 4) + 1;
    if ((1 < *(uint *)pQVar8) || (uVar13 < uVar14)) {
      if (uVar13 < uVar14) {
        uVar15 = *(int *)(pQVar8 + 4) + 1;
      }
      else {
        uVar15 = *(uint *)(pQVar8 + 8) & 0x7fffffff;
      }
      FUN_1403c7310((longlong *)&local_78,uVar15,-(uint)(uVar13 < uVar14) & 8);
      pQVar8 = local_78;
    }
    iVar6 = *(int *)(pQVar8 + 4);
    lVar3 = *(longlong *)(pQVar8 + 0x10);
    QJsonObject::QJsonObject
              ((QJsonObject *)(pQVar8 + lVar3 + (longlong)iVar6 * 0x18),(QJsonObject *)&local_70);
    *(QMapDataBase **)((QJsonObject *)(pQVar8 + lVar3 + (longlong)iVar6 * 0x18) + 0x10) = local_60;
    local_60 = (QMapDataBase *)shared_null_exref;
    *(int *)(pQVar8 + 4) = *(int *)(pQVar8 + 4) + 1;
    FUN_140388740(&local_60);
    QJsonObject::~QJsonObject((QJsonObject *)&local_70);
  }
  plVar12 = (longlong *)FUN_140e361a4(0x30);
  if (plVar12 != (longlong *)0x0) {
    FUN_1403c3230(plVar12,(longlong *)&local_78);
    *(undefined4 *)(plVar12 + 1) = 0xffffffff;
    plVar12[2] = 0;
    plVar12[3] = 0;
    plVar12[4] = 0;
    plVar12[5] = 0;
    plVar16 = plVar12;
  }
  puVar4 = *(undefined8 **)(param_1 + 0xa0);
  *(longlong **)(param_1 + 0xa0) = plVar16;
  if (puVar4 == (undefined8 *)0x0) goto LAB_1403c3886;
  piVar2 = (int *)puVar4[3];
  if (piVar2 != (int *)0x0) {
    LOCK();
    piVar1 = piVar2 + 1;
    iVar6 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar6 == 1) {
      (**(code **)(piVar2 + 2))(piVar2);
    }
    LOCK();
    iVar6 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar6 == 1) {
      FUN_140e3676c(piVar2);
    }
  }
  piVar2 = (int *)*puVar4;
  if (*piVar2 == 0) {
LAB_1403c386d:
    FUN_1403c4c30(puVar4,(QArrayData *)*puVar4);
  }
  else if (*piVar2 != -1) {
    LOCK();
    iVar6 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar6 == 1) goto LAB_1403c386d;
  }
  thunk_FUN_140e3676c(puVar4);
LAB_1403c3886:
  if (*(int *)pQVar8 != 0) {
    if (*(int *)pQVar8 == -1) {
      return param_1;
    }
    LOCK();
    iVar6 = *(int *)pQVar8;
    *(int *)pQVar8 = *(int *)pQVar8 + -1;
    UNLOCK();
    if (iVar6 != 1) {
      return param_1;
    }
  }
  lVar3 = *(longlong *)(pQVar8 + 0x10);
  iVar6 = *(int *)(pQVar8 + 4);
  for (this_01 = pQVar8 + lVar3; this_01 != pQVar8 + lVar3 + (longlong)iVar6 * 0x18;
      this_01 = this_01 + 0x18) {
    FUN_140388740((undefined8 *)(this_01 + 0x10));
    QJsonObject::~QJsonObject((QJsonObject *)this_01);
  }
  QArrayData::deallocate(pQVar8,0x18,8);
  return param_1;
}


/* [VA: 0x1403c3910 | MOBILeditForensic.exe.c:608684] */
QObject * FUN_1403c3910(QObject *param_1,QString *param_2,QString *param_3,undefined8 param_4)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  QArrayData *pQVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  QJsonObject *this;
  QArrayData *local_90;
  longlong *local_88;
  int *local_80;
  undefined8 local_58 [6];
  
  plVar8 = (longlong *)0x0;
  FUN_140c8fb30(param_1,param_2,param_3);
  *(undefined ***)param_1 = qunlocking::CSpreadtrumSource::vftable;
  *(undefined ***)(param_1 + 0x48) = qunlocking::CSpreadtrumSource::vftable;
  *(undefined8 *)(param_1 + 0xa0) = 0;
  pQVar4 = QArrayData::sharedNull();
  local_90 = pQVar4;
  plVar5 = (longlong *)FUN_140e361a4(0x30);
  local_88 = plVar5;
  if (plVar5 != (longlong *)0x0) {
    FUN_1403c3230(plVar5,(longlong *)&local_90);
    *(undefined4 *)(plVar5 + 1) = 0xffffffff;
    plVar5[2] = 0;
    plVar5[3] = 0;
    plVar5[4] = 0;
    plVar5[5] = 0;
    plVar8 = plVar5;
  }
  puVar7 = *(undefined8 **)(param_1 + 0xa0);
  *(longlong **)(param_1 + 0xa0) = plVar8;
  if (puVar7 != (undefined8 *)0x0) {
    piVar3 = (int *)puVar7[3];
    if (piVar3 != (int *)0x0) {
      LOCK();
      piVar1 = piVar3 + 1;
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(piVar3 + 2))(piVar3);
      }
      LOCK();
      iVar2 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        FUN_140e3676c(piVar3);
      }
    }
    piVar3 = (int *)*puVar7;
    if (*piVar3 == 0) {
LAB_1403c3a11:
      FUN_1403c4c30(puVar7,(QArrayData *)*puVar7);
    }
    else if (*piVar3 != -1) {
      LOCK();
      iVar2 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar2 == 1) goto LAB_1403c3a11;
    }
    thunk_FUN_140e3676c(puVar7);
  }
  if (*(int *)pQVar4 != 0) {
    if (*(int *)pQVar4 == -1) goto LAB_1403c3a92;
    LOCK();
    iVar2 = *(int *)pQVar4;
    *(int *)pQVar4 = *(int *)pQVar4 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403c3a92;
  }
  lVar6 = *(longlong *)(pQVar4 + 0x10);
  iVar2 = *(int *)(pQVar4 + 4);
  for (this = (QJsonObject *)(pQVar4 + lVar6);
      this != (QJsonObject *)(pQVar4 + lVar6 + (longlong)iVar2 * 0x18); this = this + 0x18) {
    FUN_140388740((undefined8 *)(this + 0x10));
    QJsonObject::~QJsonObject(this);
  }
  QArrayData::deallocate(pQVar4,0x18,8);
LAB_1403c3a92:
  lVar6 = FUN_1403c6700();
  plVar8 = *(longlong **)(lVar6 + 0x20);
  if (plVar8 != (longlong *)0x0) {
    puVar7 = (undefined8 *)(**(code **)(*plVar8 + 0x10))(plVar8,&local_88,param_4);
    FUN_1403c3d70((undefined8 *)(*(longlong *)(param_1 + 0xa0) + 0x10),puVar7);
    if (local_80 != (int *)0x0) {
      LOCK();
      piVar3 = local_80 + 1;
      iVar2 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(local_80 + 2))(local_80);
      }
      LOCK();
      iVar2 = *local_80;
      *local_80 = *local_80 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        FUN_140e3676c(local_80);
      }
    }
  }
  if (*(longlong *)(*(longlong *)(param_1 + 0xa0) + 0x10) != 0) {
    return param_1;
  }
  QString::QString((QString *)&local_90,"Cannot init spreadtrum source");
  FUN_14010a2a0(local_58,(QString *)&local_90);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403c3b80 | MOBILeditForensic.exe.c:608805] */
void FUN_1403c3b80(longlong *param_1)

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
  QHashData::free_helper((QHashData *)*param_1,(_func_void_Node_ptr *)&DAT_1401a0870);
  return;
}


/* [VA: 0x1403c3bc0 | MOBILeditForensic.exe.c:608831] */
void FUN_1403c3bc0(undefined8 *param_1)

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
  FUN_1403c4860((QMapDataBase *)*param_1);
  return;
}


/* [VA: 0x1403c3bf0 | MOBILeditForensic.exe.c:608856] */
void FUN_1403c3bf0(longlong *param_1)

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
  QHashData::free_helper((QHashData *)*param_1,(_func_void_Node_ptr *)&DAT_1401a0870);
  return;
}


/* [VA: 0x1403c3cb0 | MOBILeditForensic.exe.c:608882] */
void FUN_1403c3cb0(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403c3cf0 | MOBILeditForensic.exe.c:608897] */
void FUN_1403c3cf0(QIODevice *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)(param_1 + 0x28);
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
  QFile::~QFile((QFile *)(param_1 + 0x10));
                    // WARNING: Could not recover jumptable at 0x0001403c3d53. Too many branches
                    // WARNING: Treating indirect jump as call
  QIODevice::~QIODevice(param_1);
  return;
}


/* [VA: 0x1403c3d70 | MOBILeditForensic.exe.c:608934] */
undefined8 * FUN_1403c3d70(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  int *piVar5;
  
  uVar3 = *param_2;
  uVar4 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  piVar5 = (int *)param_1[1];
  param_1[1] = uVar4;
  *param_1 = uVar3;
  if (piVar5 != (int *)0x0) {
    LOCK();
    piVar1 = piVar5 + 1;
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      (**(code **)(piVar5 + 2))(piVar5);
    }
    LOCK();
    iVar2 = *piVar5;
    *piVar5 = *piVar5 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      FUN_140e3676c(piVar5);
    }
  }
  return param_1;
}


/* [VA: 0x1403c3df0 | MOBILeditForensic.exe.c:608972] */
longlong FUN_1403c3df0(longlong *param_1,int param_2)

{
  QArrayData *pQVar1;
  uint uVar2;
  
  if (1 < *(uint *)*param_1) {
    uVar2 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    if (uVar2 == 0) {
      pQVar1 = QArrayData::allocate(0x18,8,0,2);
      *param_1 = (longlong)pQVar1;
    }
    else {
      FUN_1403c7310(param_1,uVar2,0);
    }
  }
  return *(longlong *)(*param_1 + 0x10) + (longlong)param_2 * 0x18 + *param_1;
}


/* [VA: 0x1403c3e60 | MOBILeditForensic.exe.c:608993] */
void FUN_1403c3e60(undefined8 param_1,undefined8 *param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  
  if (param_2 == (undefined8 *)0x0) {
    return;
  }
  piVar3 = (int *)param_2[3];
  if (piVar3 != (int *)0x0) {
    LOCK();
    piVar1 = piVar3 + 1;
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      (**(code **)(piVar3 + 2))(piVar3);
    }
    LOCK();
    iVar2 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      FUN_140e3676c(piVar3);
    }
  }
  piVar3 = (int *)*param_2;
  if (*piVar3 != 0) {
    if (*piVar3 == -1) goto LAB_1403c3ed4;
    LOCK();
    iVar2 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403c3ed4;
  }
  FUN_1403c4c30(param_2,(QArrayData *)*param_2);
LAB_1403c3ed4:
  thunk_FUN_140e3676c(param_2);
  return;
}


/* [VA: 0x1403c3ef4 | MOBILeditForensic.exe.c:609038] */
void FUN_1403c3ef4(longlong param_1,uint param_2)

{
  FUN_1403c4010((QObject *)(param_1 + -0x48),param_2);
  return;
}


/* [VA: 0x1403c3f00 | MOBILeditForensic.exe.c:609047] */
undefined8 * FUN_1403c3f00(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = qutils::CSingleton<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c3f30 | MOBILeditForensic.exe.c:609059] */
void * FUN_1403c3f30(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c3f60 | MOBILeditForensic.exe.c:609070] */
QIODevice * FUN_1403c3f60(QIODevice *param_1,uint param_2)

{
  FUN_1403c3cf0(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c3fa0 | MOBILeditForensic.exe.c:609082] */
QObject * FUN_1403c3fa0(QObject *param_1,uint param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x18);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
  }
  *(undefined ***)(param_1 + 0x10) = qutils::CSingleton<>::vftable;
  QObject::~QObject(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c3ff8 | MOBILeditForensic.exe.c:609101] */
void FUN_1403c3ff8(longlong param_1,uint param_2)

{
  FUN_1403c3fa0((QObject *)(param_1 + -0x10),param_2);
  return;
}


/* [VA: 0x1403c4010 | MOBILeditForensic.exe.c:609110] */
QObject * FUN_1403c4010(QObject *param_1,uint param_2)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0xa0);
  if (puVar1 != (undefined8 *)0x0) {
    FUN_1403c3e60(param_1 + 0xa0,puVar1);
  }
  FUN_1403b9060(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c4060 | MOBILeditForensic.exe.c:609128] */
undefined8 * FUN_1403c4060(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  QString::QString((QString *)(param_2 + 2),(QString *)(param_1 + 0x10));
  return param_2;
}


/* [VA: 0x1403c40a0 | MOBILeditForensic.exe.c:609139] */
undefined8 * FUN_1403c40a0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* [VA: 0x1403c40c0 | MOBILeditForensic.exe.c:609154] */
void FUN_1403c40c0(void *param_1,char param_2)

{
  QString::~QString((QString *)((longlong)param_1 + 0x10));
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
  }
  return;
}


/* [VA: 0x1403c4100 | MOBILeditForensic.exe.c:609166] */
void FUN_1403c4100(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403c4110 | MOBILeditForensic.exe.c:609178] */
void FUN_1403c4110(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c411d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c4130 | MOBILeditForensic.exe.c:609192] */
void FUN_1403c4130(longlong param_1)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  if (plVar1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c4141. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c4150 | MOBILeditForensic.exe.c:609209] */
void FUN_1403c4150(longlong param_1,undefined8 *param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(*(longlong *)(*(longlong *)(param_1 + 8) + 0xa0) + 0x10);
                    // WARNING: Could not recover jumptable at 0x0001403c416c. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(*plVar1 + 0x20))(plVar1,param_1 + 0x10,*param_2);
  return;
}


/* [VA: 0x1403c4170 | MOBILeditForensic.exe.c:609223] */
void FUN_1403c4170(longlong param_1,undefined8 *param_2)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(*(longlong *)(*(longlong *)(param_1 + 8) + 0xa0) + 0x10);
                    // WARNING: Could not recover jumptable at 0x0001403c4190. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(*plVar1 + 0x28))
            (plVar1,*(undefined8 *)(param_1 + 0x10),*(undefined8 *)(param_1 + 0x18),*param_2);
  return;
}


/* [VA: 0x1403c41a0 | MOBILeditForensic.exe.c:609238] */
longlong FUN_1403c41a0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403c41b0 | MOBILeditForensic.exe.c:609246] */
longlong FUN_1403c41b0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403c41c0 | MOBILeditForensic.exe.c:609254] */
undefined8 * FUN_1403c41c0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  QString::QString((QString *)(param_2 + 2),(QString *)(param_1 + 0x10));
  return param_2;
}


/* [VA: 0x1403c4200 | MOBILeditForensic.exe.c:609265] */
undefined8 * FUN_1403c4200(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* [VA: 0x1403c4220 | MOBILeditForensic.exe.c:609280] */
TypeDescriptor * FUN_1403c4220(void)

{
  return &`protected:_virtual_bool___cdecl_qunlocking::CSpreadtrumSource::getPhysicalImpl(QString,qutils::CSharedPtrWithDeleteLater<>)___ptr64'
          ::__l29::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403c4230 | MOBILeditForensic.exe.c:609289] */
TypeDescriptor * FUN_1403c4230(void)

{
  return &`protected:_virtual_bool___cdecl_qunlocking::CSpreadtrumSource::getPhysicalImpl(QString,qutils::CSharedPtrWithDeleteLater<>)___ptr64'
          ::__l43::<lambda_2>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403c4240 | MOBILeditForensic.exe.c:609298] */
void FUN_1403c4240(longlong *param_1,undefined8 *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  undefined8 *puVar4;
  uint uVar5;
  uint uVar6;
  
  puVar1 = (uint *)*param_1;
  uVar6 = puVar1[2] & 0x7fffffff;
  uVar3 = puVar1[1] + 1;
  if ((1 < *puVar1) || (uVar6 < uVar3)) {
    if (uVar6 < uVar3) {
      uVar5 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar5 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_1401f0df0(param_1,uVar5,-(uint)(uVar6 < uVar3) & 8);
  }
  lVar2 = *param_1;
  puVar4 = (undefined8 *)
           (*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 0x18 + lVar2);
  *puVar4 = *param_2;
  puVar4[1] = param_2[1];
  QString::QString((QString *)(puVar4 + 2),(QString *)(param_2 + 2));
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x1403c42e0 | MOBILeditForensic.exe.c:609332] */
void FUN_1403c42e0(longlong *param_1,QJsonObject *param_2)

{
  uint *puVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar4;
  QJsonObject *this;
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
    FUN_1403c7310(param_1,uVar4,-(uint)(uVar5 < uVar3) & 8);
  }
  lVar2 = *param_1;
  this = (QJsonObject *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 0x18 + lVar2)
  ;
  QJsonObject::QJsonObject(this,param_2);
  *(undefined8 *)(this + 0x10) = *(undefined8 *)(param_2 + 0x10);
  *(code **)(param_2 + 0x10) = shared_null_exref;
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x1403c4390 | MOBILeditForensic.exe.c:609366] */
longlong FUN_1403c4390(longlong param_1)

{
  return *(longlong *)(param_1 + 0x10) + param_1;
}


/* [VA: 0x1403c43a0 | MOBILeditForensic.exe.c:609374] */
longlong FUN_1403c43a0(longlong param_1)

{
  return *(longlong *)(param_1 + 0x10) + param_1;
}


/* [VA: 0x1403c43b0 | MOBILeditForensic.exe.c:609382] */
void FUN_1403c43b0(longlong param_1)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(*(longlong *)(param_1 + 0xa0) + 0x10);
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 8))();
  }
  FUN_140c92170(param_1);
  return;
}


/* [VA: 0x1403c43e0 | MOBILeditForensic.exe.c:609397] */
void FUN_1403c43e0(undefined8 *param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = (int *)param_1[1];
  param_1[1] = 0;
  *param_1 = 0;
  if (piVar3 != (int *)0x0) {
    LOCK();
    piVar1 = piVar3 + 1;
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      (**(code **)(piVar3 + 2))(piVar3);
    }
    LOCK();
    iVar2 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar2 == 1) {
      FUN_140e3676c(piVar3);
    }
  }
  return;
}


/* [VA: 0x1403c4440 | MOBILeditForensic.exe.c:609429] */
QMapNodeBase * FUN_1403c4440(Color *param_1,QMapDataBase *param_2)

{
  QMapNodeBase *this;
  QMapNodeBase *pQVar1;
  
  this = FUN_1403c45d0(param_2,(QString *)(param_1 + 6),(undefined8 *)(param_1 + 8),
                       (QMapNodeBase *)0x0,false);
  QMapNodeBase::setColor(this,*param_1 & 1);
  if (*(Color **)(param_1 + 2) == (Color *)0x0) {
    *(undefined8 *)(this + 8) = 0;
  }
  else {
    pQVar1 = FUN_1403c4440(*(Color **)(param_1 + 2),param_2);
    *(QMapNodeBase **)(this + 8) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
  }
  if (*(Color **)(param_1 + 4) != (Color *)0x0) {
    pQVar1 = FUN_1403c4440(*(Color **)(param_1 + 4),param_2);
    *(QMapNodeBase **)(this + 0x10) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
    return this;
  }
  *(undefined8 *)(this + 0x10) = 0;
  return this;
}


/* [VA: 0x1403c4500 | MOBILeditForensic.exe.c:609458] */
void FUN_1403c4500(undefined8 param_1,QJsonObject *param_2,QJsonObject *param_3,longlong param_4)

{
  QJsonObject *this;
  int *piVar1;
  QMapDataBase *pQVar2;
  QMapNodeBase *pQVar3;
  QJsonObject *pQVar4;
  QJsonObject *pQVar5;
  
  if (param_2 != param_3) {
    pQVar4 = param_2;
    do {
      this = pQVar4 + (param_4 - (longlong)param_2);
      pQVar5 = pQVar4 + 0x18;
      QJsonObject::QJsonObject(this,pQVar4);
      piVar1 = *(int **)(pQVar4 + 0x10);
      if (*piVar1 == 0) {
        pQVar2 = QMapDataBase::createData();
        *(QMapDataBase **)(this + 0x10) = pQVar2;
        if (*(Color **)(*(longlong *)(pQVar4 + 0x10) + 0x10) != (Color *)0x0) {
          pQVar3 = FUN_14038a420(*(Color **)(*(longlong *)(pQVar4 + 0x10) + 0x10),pQVar2);
          *(QMapNodeBase **)(*(longlong *)(this + 0x10) + 0x10) = pQVar3;
          QMapNodeBase::setParent
                    (*(QMapNodeBase **)(*(longlong *)(this + 0x10) + 0x10),
                     (QMapNodeBase *)(*(longlong *)(this + 0x10) + 8));
          QMapDataBase::recalcMostLeftNode(*(QMapDataBase **)(this + 0x10));
        }
      }
      else {
        if (*piVar1 != -1) {
          LOCK();
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        *(undefined8 *)(this + 0x10) = *(undefined8 *)(pQVar4 + 0x10);
      }
      pQVar4 = pQVar5;
    } while (pQVar5 != param_3);
  }
  return;
}


/* [VA: 0x1403c45d0 | MOBILeditForensic.exe.c:609503] */
QMapNodeBase *
FUN_1403c45d0(QMapDataBase *param_1,QString *param_2,undefined8 *param_3,QMapNodeBase *param_4,
             bool param_5)

{
  QMapNodeBase *pQVar1;
  
  pQVar1 = QMapDataBase::createNode(param_1,0x28,8,param_4,param_5);
  QString::QString((QString *)(pQVar1 + 0x18),param_2);
  *(undefined8 *)(pQVar1 + 0x20) = *param_3;
  return pQVar1;
}


/* [VA: 0x1403c4640 | MOBILeditForensic.exe.c:609518] */
undefined8 * FUN_1403c4640(undefined8 *param_1,QString *param_2,QString *param_3,QListData *param_4)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 uVar5;
  QObject *pQVar6;
  QObject *local_40;
  longlong *local_38;
  
  pQVar6 = (QObject *)0x0;
  lVar3 = FUN_140128a30();
  plVar4 = FUN_14053c880(lVar3,&local_40);
  uVar5 = FUN_140541250(plVar4,0x1d);
  if (local_38 != (longlong *)0x0) {
    LOCK();
    plVar4 = local_38 + 1;
    lVar3 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*local_38)(local_38);
      LOCK();
      piVar1 = (int *)((longlong)local_38 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_38 + 8))(local_38);
      }
    }
  }
  if ((char)uVar5 == '\0') {
    FUN_1403c6a60(param_1);
  }
  else {
    local_40 = (QObject *)FUN_140e361a4(0xa8);
    if (local_40 != (QObject *)0x0) {
      pQVar6 = FUN_1403c35b0(local_40,param_2,param_3,param_4);
    }
    FUN_1403c3110(param_1,(longlong *)pQVar6);
  }
  return param_1;
}


/* [VA: 0x1403c4730 | MOBILeditForensic.exe.c:609567] */
undefined8 * FUN_1403c4730(undefined8 *param_1,QString *param_2,QString *param_3,undefined8 param_4)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  longlong *plVar4;
  undefined8 uVar5;
  QObject *pQVar6;
  QObject *local_40;
  longlong *local_38;
  
  pQVar6 = (QObject *)0x0;
  lVar3 = FUN_140128a30();
  plVar4 = FUN_14053c880(lVar3,&local_40);
  uVar5 = FUN_140541250(plVar4,0x1d);
  if (local_38 != (longlong *)0x0) {
    LOCK();
    plVar4 = local_38 + 1;
    lVar3 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*local_38)(local_38);
      LOCK();
      piVar1 = (int *)((longlong)local_38 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_38 + 8))(local_38);
      }
    }
  }
  if ((char)uVar5 == '\0') {
    FUN_1403c6a60(param_1);
  }
  else {
    local_40 = (QObject *)FUN_140e361a4(0xa8);
    if (local_40 != (QObject *)0x0) {
      pQVar6 = FUN_1403c3910(local_40,param_2,param_3,param_4);
    }
    FUN_1403c3110(param_1,(longlong *)pQVar6);
  }
  return param_1;
}


/* [VA: 0x1403c4820 | MOBILeditForensic.exe.c:609616] */
void FUN_1403c4820(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403c482b. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,0x18,8);
  return;
}


/* [VA: 0x1403c4840 | MOBILeditForensic.exe.c:609627] */
void FUN_1403c4840(QArrayData *param_1)

{
                    // WARNING: Could not recover jumptable at 0x0001403c484b. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_1,0x18,8);
  return;
}


/* [VA: 0x1403c4860 | MOBILeditForensic.exe.c:609638] */
void FUN_1403c4860(QMapDataBase *param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 != 0) {
    QString::~QString((QString *)(lVar1 + 0x18));
    if (*(longlong *)(lVar1 + 8) != 0) {
      FUN_1403c48d0(*(longlong *)(lVar1 + 8));
    }
    if (*(longlong *)(lVar1 + 0x10) != 0) {
      FUN_1403c48d0(*(longlong *)(lVar1 + 0x10));
    }
    QMapDataBase::freeTree(param_1,*(QMapNodeBase **)(param_1 + 0x10),8);
  }
                    // WARNING: Could not recover jumptable at 0x0001403c48bc. Too many branches
                    // WARNING: Treating indirect jump as call
  QMapDataBase::freeData(param_1);
  return;
}


/* [VA: 0x1403c48d0 | MOBILeditForensic.exe.c:609662] */
void FUN_1403c48d0(longlong param_1)

{
  do {
    QString::~QString((QString *)(param_1 + 0x18));
    if (*(longlong *)(param_1 + 8) != 0) {
      FUN_1403c48d0(*(longlong *)(param_1 + 8));
    }
    param_1 = *(longlong *)(param_1 + 0x10);
  } while (param_1 != 0);
  return;
}


/* [VA: 0x1403c4910 | MOBILeditForensic.exe.c:609677] */
void FUN_1403c4910(undefined8 param_1,longlong param_2,longlong param_3)

{
  for (; param_2 != param_3; param_2 = param_2 + 0x18) {
    QString::~QString((QString *)(param_2 + 0x10));
  }
  return;
}


/* [VA: 0x1403c4950 | MOBILeditForensic.exe.c:609688] */
void FUN_1403c4950(undefined8 param_1,QJsonObject *param_2,QJsonObject *param_3)

{
  for (; param_2 != param_3; param_2 = param_2 + 0x18) {
    FUN_140388740((undefined8 *)(param_2 + 0x10));
    QJsonObject::~QJsonObject(param_2);
  }
  return;
}


/* [VA: 0x1403c49a0 | MOBILeditForensic.exe.c:609700] */
void FUN_1403c49a0(longlong *param_1)

{
  int *piVar1;
  int iVar2;
  QHashData *pQVar3;
  
  if (*(uint *)(*param_1 + 0x10) < 2) {
    return;
  }
  pQVar3 = QHashData::detach_helper
                     ((QHashData *)*param_1,(_func_void_Node_ptr_void_ptr *)&LAB_1403c4ab0,
                      (_func_void_Node_ptr *)&DAT_1401a0870,0x10,8);
  iVar2 = *(int *)(*param_1 + 0x10);
  if (iVar2 != 0) {
    if (iVar2 == -1) goto LAB_1403c4a11;
    LOCK();
    piVar1 = (int *)(*param_1 + 0x10);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403c4a11;
  }
  QHashData::free_helper((QHashData *)*param_1,(_func_void_Node_ptr *)&DAT_1401a0870);
LAB_1403c4a11:
  *param_1 = (longlong)pQVar3;
  return;
}


/* [VA: 0x1403c4a20 | MOBILeditForensic.exe.c:609731] */
void FUN_1403c4a20(longlong param_1)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  longlong lVar4;
  int *piVar5;
  
  plVar3 = *(longlong **)(*(longlong *)(param_1 + 0xa0) + 0x10);
  if (plVar3 != (longlong *)0x0) {
    (**(code **)(*plVar3 + 0x18))();
    lVar4 = *(longlong *)(param_1 + 0xa0);
    piVar5 = *(int **)(lVar4 + 0x18);
    *(undefined8 *)(lVar4 + 0x18) = 0;
    *(undefined8 *)(lVar4 + 0x10) = 0;
    if (piVar5 != (int *)0x0) {
      LOCK();
      piVar1 = piVar5 + 1;
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(piVar5 + 2))(piVar5);
      }
      LOCK();
      iVar2 = *piVar5;
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        FUN_140e3676c(piVar5);
      }
    }
  }
  FUN_140c92320(param_1);
  return;
}


/* [VA: 0x1403c4ad0 | MOBILeditForensic.exe.c:609771] */
longlong * FUN_1403c4ad0(longlong *param_1,int *param_2,uint param_3)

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


/* [VA: 0x1403c4b30 | MOBILeditForensic.exe.c:609798] */
longlong FUN_1403c4b30(longlong param_1,QString *param_2)

{
  bool bVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  
  if (*(longlong *)(param_1 + 0x10) != 0) {
    lVar4 = 0;
    lVar2 = *(longlong *)(param_1 + 0x10);
    do {
      bVar1 = operator<((QString *)(lVar2 + 0x18),param_2);
      if (bVar1) {
        lVar3 = *(longlong *)(lVar2 + 0x10);
      }
      else {
        lVar3 = *(longlong *)(lVar2 + 8);
        lVar4 = lVar2;
      }
      lVar2 = lVar3;
    } while (lVar3 != 0);
    if (lVar4 != 0) {
      bVar1 = operator<(param_2,(QString *)(lVar4 + 0x18));
      if (bVar1) {
        return 0;
      }
      return lVar4;
    }
  }
  return 0;
}


/* [VA: 0x1403c4bc0 | MOBILeditForensic.exe.c:609833] */
void FUN_1403c4bc0(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  longlong lVar2;
  QArrayData *pQVar3;
  
  lVar2 = *(longlong *)(param_2 + 0x10);
  iVar1 = *(int *)(param_2 + 4);
  for (pQVar3 = param_2 + lVar2; pQVar3 != param_2 + lVar2 + (longlong)iVar1 * 0x18;
      pQVar3 = pQVar3 + 0x18) {
    QString::~QString((QString *)(pQVar3 + 0x10));
  }
                    // WARNING: Could not recover jumptable at 0x0001403c4c23. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,0x18,8);
  return;
}


/* [VA: 0x1403c4c30 | MOBILeditForensic.exe.c:609854] */
void FUN_1403c4c30(undefined8 param_1,QArrayData *param_2)

{
  int iVar1;
  longlong lVar2;
  QJsonObject *this;
  
  lVar2 = *(longlong *)(param_2 + 0x10);
  iVar1 = *(int *)(param_2 + 4);
  for (this = (QJsonObject *)(param_2 + lVar2);
      this != (QJsonObject *)(param_2 + lVar2 + (longlong)iVar1 * 0x18); this = this + 0x18) {
    FUN_140388740((undefined8 *)(this + 0x10));
    QJsonObject::~QJsonObject(this);
  }
                    // WARNING: Could not recover jumptable at 0x0001403c4cb0. Too many branches
                    // WARNING: Treating indirect jump as call
  QArrayData::deallocate(param_2,0x18,8);
  return;
}


/* [VA: 0x1403c4cc0 | MOBILeditForensic.exe.c:609876] */
undefined8 FUN_1403c4cc0(longlong param_1)

{
  return *(undefined8 *)(*(longlong *)(param_1 + 0xa0) + 0x10);
}


/* [VA: 0x1403c4cd0 | MOBILeditForensic.exe.c:609884] */
undefined8 * FUN_1403c4cd0(longlong param_1,undefined8 *param_2)

{
  longlong *plVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  longlong lVar4;
  int iVar5;
  QArrayData *pQVar6;
  uint uVar7;
  QArrayData *pQVar8;
  uint uVar9;
  uint uVar10;
  QArrayData *pQVar11;
  QArrayData *pQVar12;
  QArrayData *local_res8;
  QArrayData *local_res18;
  QString local_30 [8];
  
  plVar1 = *(longlong **)(*(longlong *)(param_1 + 0xa0) + 0x10);
  if ((plVar1 == (longlong *)0x0) || (iVar5 = (**(code **)(*plVar1 + 0x40))(), iVar5 != 1)) {
    pQVar6 = QArrayData::sharedNull();
    *param_2 = pQVar6;
    return param_2;
  }
  pQVar6 = QArrayData::sharedNull();
  plVar1 = *(longlong **)(*(longlong *)(param_1 + 0xa0) + 0x10);
  local_res8 = pQVar6;
  (**(code **)(*plVar1 + 0x48))(plVar1,&local_res18);
  if (1 < *(uint *)local_res18) {
    if ((*(uint *)(local_res18 + 8) & 0x7fffffff) == 0) {
      local_res18 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_1403c71b0((longlong *)&local_res18,*(uint *)(local_res18 + 8) & 0x7fffffff,0);
    }
  }
  pQVar12 = local_res18 + *(longlong *)(local_res18 + 0x10);
  if (1 < *(uint *)local_res18) {
    if ((*(uint *)(local_res18 + 8) & 0x7fffffff) == 0) {
      local_res18 = QArrayData::allocate(0x18,8,0,2);
    }
    else {
      FUN_1403c71b0((longlong *)&local_res18,*(uint *)(local_res18 + 8) & 0x7fffffff,0);
    }
  }
  pQVar11 = local_res18 +
            *(longlong *)(local_res18 + 0x10) + (longlong)(int)*(uint *)(local_res18 + 4) * 0x18;
  pQVar8 = local_res18;
  for (; local_res18 = pQVar8, pQVar12 != pQVar11; pQVar12 = pQVar12 + 0x18) {
    uVar2 = *(undefined8 *)pQVar12;
    uVar3 = *(undefined8 *)(pQVar12 + 8);
    QString::QString(local_30,(QString *)(pQVar12 + 0x10));
    uVar7 = *(uint *)(pQVar6 + 8) & 0x7fffffff;
    uVar9 = *(uint *)(pQVar6 + 4) + 1;
    if ((1 < *(uint *)pQVar6) || (uVar7 < uVar9)) {
      if (uVar7 < uVar9) {
        uVar10 = *(uint *)(pQVar6 + 4) + 1;
      }
      else {
        uVar10 = *(uint *)(pQVar6 + 8) & 0x7fffffff;
      }
      FUN_1401f0df0((longlong *)&local_res8,uVar10,-(uint)(uVar7 < uVar9) & 8);
      pQVar6 = local_res8;
    }
    pQVar8 = pQVar6 + *(longlong *)(pQVar6 + 0x10) + (longlong)(int)*(uint *)(pQVar6 + 4) * 0x18;
    *(undefined8 *)pQVar8 = uVar2;
    *(undefined8 *)(pQVar8 + 8) = uVar3;
    QString::QString((QString *)(pQVar8 + 0x10),local_30);
    *(uint *)(pQVar6 + 4) = *(uint *)(pQVar6 + 4) + 1;
    QString::~QString(local_30);
    pQVar8 = local_res18;
  }
  if (*(int *)pQVar8 != 0) {
    if (*(int *)pQVar8 == -1) goto LAB_1403c4eff;
    LOCK();
    iVar5 = *(int *)pQVar8;
    *(int *)pQVar8 = *(int *)pQVar8 + -1;
    UNLOCK();
    if (iVar5 != 1) goto LAB_1403c4eff;
  }
  lVar4 = *(longlong *)(pQVar8 + 0x10);
  iVar5 = *(int *)(pQVar8 + 4);
  for (pQVar12 = pQVar8 + lVar4; pQVar12 != pQVar8 + lVar4 + (longlong)iVar5 * 0x18;
      pQVar12 = pQVar12 + 0x18) {
    QString::~QString((QString *)(pQVar12 + 0x10));
  }
  QArrayData::deallocate(pQVar8,0x18,8);
LAB_1403c4eff:
  *param_2 = pQVar6;
  pQVar6 = QArrayData::sharedNull();
  if (*(int *)pQVar6 != 0) {
    if (*(int *)pQVar6 == -1) {
      return param_2;
    }
    LOCK();
    iVar5 = *(int *)pQVar6;
    *(int *)pQVar6 = *(int *)pQVar6 + -1;
    UNLOCK();
    if (iVar5 != 1) {
      return param_2;
    }
  }
  lVar4 = *(longlong *)(pQVar6 + 0x10);
  iVar5 = *(int *)(pQVar6 + 4);
  for (pQVar12 = pQVar6 + lVar4; pQVar12 != pQVar6 + lVar4 + (longlong)iVar5 * 0x18;
      pQVar12 = pQVar12 + 0x18) {
    QString::~QString((QString *)(pQVar12 + 0x10));
  }
  QArrayData::deallocate(pQVar6,0x18,8);
  return param_2;
}


/* [VA: 0x1403c4fa0 | MOBILeditForensic.exe.c:609999] */
ulonglong FUN_1403c4fa0(undefined8 param_1,longlong *param_2,QString *param_3,longlong param_4,
                       longlong *param_5,longlong *param_6)

{
  int *piVar1;
  uint *puVar2;
  longlong *plVar3;
  int iVar4;
  uint uVar5;
  undefined8 uVar6;
  bool bVar7;
  char cVar8;
  longlong lVar9;
  longlong *plVar10;
  undefined8 uVar11;
  QString *pQVar12;
  undefined2 *puVar13;
  QObject *this;
  undefined8 *puVar14;
  ulonglong uVar15;
  QObject *pQVar16;
  QObject *pQVar17;
  QObject *local_148 [2];
  QObject *local_138;
  QObject *pQStack_130;
  QChar local_128 [8];
  QString local_120 [8];
  QString local_118 [16];
  undefined4 local_108;
  QObject *local_100;
  QObject *pQStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined **local_d8 [2];
  longlong local_c8 [2];
  QObject *local_b8;
  longlong *plStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 local_78 [8];
  
  pQVar17 = (QObject *)0x0;
  local_108 = 0;
  lVar9 = FUN_140128a30();
  plVar10 = FUN_14053c880(lVar9,&local_138);
  uVar11 = FUN_140541250(plVar10,0x1b);
  if (pQStack_130 != (QObject *)0x0) {
    LOCK();
    plVar10 = (longlong *)((longlong)pQStack_130 + 8);
    lVar9 = *plVar10;
    *(int *)plVar10 = (int)*plVar10 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (*(code *)**(undefined8 **)pQStack_130)(pQStack_130);
      LOCK();
      piVar1 = (int *)((longlong)pQStack_130 + 0xc);
      iVar4 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*(longlong *)pQStack_130 + 8))(pQStack_130);
      }
    }
  }
  if ((char)uVar11 == '\0') {
    plVar10 = (longlong *)param_2[7];
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x20))(plVar10,plVar10 != param_2);
      param_2[7] = 0;
    }
    plVar10 = (longlong *)param_6[1];
    if (plVar10 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar10 + 1);
      uVar5 = *puVar2;
      param_6 = (longlong *)(ulonglong)uVar5;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar5 == 1) {
        param_6 = (longlong *)(**(code **)*plVar10)(plVar10);
        LOCK();
        piVar1 = (int *)((longlong)plVar10 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          param_6 = (longlong *)(**(code **)(*plVar10 + 8))(plVar10);
        }
      }
    }
    uVar15 = (ulonglong)param_6 & 0xffffffffffffff00;
  }
  else {
    QUuid::QUuid((QUuid *)&local_f0);
    if (*param_6 != 0) {
      QString::QString(local_120);
      if (*(int *)(*param_5 + 4) == 0) {
        pQVar12 = (QString *)QObject::tr((char *)local_118,"Creating physical...",0x41906ef0);
        QString::operator=(local_120,pQVar12);
        pQVar12 = local_118;
      }
      else {
        pQVar12 = (QString *)QObject::tr((char *)local_148,"Extracting %1...",0);
        puVar13 = (undefined2 *)QChar::QChar(local_128,0x20);
        pQVar12 = (QString *)QString::arg(pQVar12,&local_100,param_5,0,*puVar13);
        QString::fromUtf8((char *)local_118,0x41906a58);
        local_108 = 1;
        QString::append(local_118,pQVar12);
        QString::operator=(local_120,local_118);
        QString::~QString(local_118);
        QString::~QString((QString *)&local_100);
        pQVar12 = (QString *)local_148;
      }
      QString::~QString(pQVar12);
      this = (QObject *)FUN_140e361a4(0xa8);
      pQVar16 = pQVar17;
      if (this != (QObject *)0x0) {
        local_148[0] = this;
        puVar14 = (undefined8 *)QUuid::QUuid((QUuid *)local_118);
        QObject::QObject(this,(QObject *)0x0);
        *(undefined ***)this = qutils::CServantTask::vftable;
        QUuid::createUuid();
        uVar11 = puVar14[1];
        *(undefined8 *)(this + 0x20) = *puVar14;
        *(undefined8 *)(this + 0x28) = uVar11;
        *(undefined4 *)(this + 0x30) = 1;
        *(undefined4 *)(this + 0x34) = 0x32;
        *(undefined8 *)(this + 0x38) = 2;
        *(undefined8 *)(this + 0x40) = 0;
        *(undefined4 *)(this + 0x48) = 0x1000000;
        *(undefined2 *)(this + 0x4c) = 0;
        QColor::QColor((QColor *)(this + 0x50),2);
        *(undefined8 *)(this + 0x60) = 0;
        *(undefined8 *)(this + 0x68) = 0;
        *(undefined8 *)(this + 0x70) = 0xbff0000000000000;
        *(undefined8 *)(this + 0x78) = 0xbff0000000000000;
        QString::QString((QString *)(this + 0x80));
        QString::QString((QString *)(this + 0x88),local_120);
        QString::QString((QString *)(this + 0x90),local_120);
        QString::QString((QString *)(this + 0x98));
        QMutex::QMutex((QMutex *)(this + 0xa0));
        LOCK();
        this[0x48] = (QObject)0x1;
        UNLOCK();
        pQVar16 = this;
      }
      local_100 = (QObject *)0x0;
      pQStack_f8 = (QObject *)0x0;
      local_148[0] = pQVar16;
      local_148[0] = (QObject *)FUN_140e361a4(0x18);
      if (local_148[0] != (QObject *)0x0) {
        *(longlong *)local_148[0] = 0;
        *(longlong *)(local_148[0] + 8) = 0;
        *(undefined4 *)(local_148[0] + 8) = 1;
        *(undefined4 *)(local_148[0] + 0xc) = 1;
        *(undefined ***)local_148[0] = std::_Ref_count<>::vftable;
        *(QObject **)(local_148[0] + 0x10) = pQVar16;
        pQVar17 = local_148[0];
      }
      lVar9 = *param_6;
      if (pQVar17 != (QObject *)0x0) {
        LOCK();
        *(int *)(pQVar17 + 8) = *(int *)(pQVar17 + 8) + 1;
        UNLOCK();
      }
      local_138 = pQVar16;
      pQStack_130 = pQVar17;
      local_100 = pQVar16;
      pQStack_f8 = pQVar17;
      puVar14 = (undefined8 *)
                FUN_1405936c0(lVar9,(undefined4 *)local_148,(longlong *)&local_138,'\x01');
      local_f0 = *puVar14;
      uStack_e8 = puVar14[1];
      local_138 = (QObject *)*puVar14;
      pQStack_130 = (QObject *)puVar14[1];
      FUN_1405944f0(*param_6,(QUuid *)&local_138,0,param_4);
      if (pQVar17 != (QObject *)0x0) {
        LOCK();
        pQVar16 = pQVar17 + 8;
        iVar4 = *(int *)pQVar16;
        *(int *)pQVar16 = *(int *)pQVar16 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (*(code *)**(undefined8 **)pQVar17)(pQVar17);
          LOCK();
          pQVar16 = pQVar17 + 0xc;
          iVar4 = *(int *)pQVar16;
          *(int *)pQVar16 = *(int *)pQVar16 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*(longlong *)pQVar17 + 8))(pQVar17);
          }
        }
      }
      QString::~QString(local_120);
    }
    uVar6 = uStack_e8;
    uVar11 = local_f0;
    if (param_6[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_6[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_138 = (QObject *)*param_6;
    pQStack_130 = (QObject *)param_6[1];
    local_148[0] = (QObject *)&local_138;
    QIODevice::QIODevice((QIODevice *)local_d8);
    local_d8[0] = qunlocking::_anon_BB401FB7::CFileWithProgress::vftable;
    QFile::QFile((QFile *)local_c8,param_3);
    pQVar17 = pQStack_130;
    if (pQStack_130 != (QObject *)0x0) {
      LOCK();
      *(int *)((longlong)pQStack_130 + 8) = (int)*(longlong *)((longlong)pQStack_130 + 8) + 1;
      UNLOCK();
    }
    local_b8 = local_138;
    plStack_b0 = (longlong *)pQStack_130;
    local_a8 = uVar11;
    uStack_a0 = uVar6;
    local_98 = 0;
    if (pQStack_130 != (QObject *)0x0) {
      LOCK();
      plVar10 = (longlong *)((longlong)pQStack_130 + 8);
      lVar9 = *plVar10;
      *(int *)plVar10 = (int)*plVar10 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (*(code *)**(undefined8 **)pQStack_130)(pQStack_130);
        LOCK();
        piVar1 = (int *)((longlong)pQVar17 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*(longlong *)pQVar17 + 8))(pQVar17);
        }
      }
    }
    bVar7 = QIODevice::open((QIODevice *)local_d8,2);
    if (bVar7) {
      (**(code **)(local_c8[0] + 0x60))(local_c8,2);
    }
    local_148[0] = (QObject *)local_d8;
    plVar10 = (longlong *)param_2[7];
    if (plVar10 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    cVar8 = (**(code **)(*plVar10 + 0x10))(plVar10,local_148);
    if (cVar8 == '\0') {
      QString::QString((QString *)local_148,"Failed to get physical");
      FUN_14010a2a0(local_78,(QString *)local_148);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_78,(ThrowInfo *)&DAT_1434a1fe0);
    }
    if (*param_6 != 0) {
      FUN_140595260(*param_6,(QUuid *)&local_f0);
    }
    plVar10 = plStack_b0;
    if (plStack_b0 != (longlong *)0x0) {
      LOCK();
      plVar3 = plStack_b0 + 1;
      lVar9 = *plVar3;
      *(int *)plVar3 = (int)*plVar3 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*plStack_b0)(plStack_b0);
        LOCK();
        piVar1 = (int *)((longlong)plVar10 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plVar10 + 8))(plVar10);
        }
      }
    }
    QFile::~QFile((QFile *)local_c8);
    QIODevice::~QIODevice((QIODevice *)local_d8);
    plVar10 = (longlong *)param_2[7];
    if (plVar10 != (longlong *)0x0) {
      (**(code **)(*plVar10 + 0x20))(plVar10,plVar10 != param_2);
      param_2[7] = 0;
    }
    uVar11 = FUN_140103bf0((longlong)param_6);
    uVar15 = CONCAT71((int7)((ulonglong)uVar11 >> 8),1);
  }
  return uVar15;
}


/* [VA: 0x1403c55f0 | MOBILeditForensic.exe.c:610293] */
ulonglong FUN_1403c55f0(QTypedArrayData<> *param_1,QString *param_2,longlong *param_3)

{
  int *piVar1;
  uint *puVar2;
  int iVar3;
  QChar *pQVar4;
  Data *pDVar5;
  bool bVar6;
  bool bVar7;
  int iVar8;
  QString *pQVar9;
  QDir *pQVar10;
  QObject *pQVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  QMapDataBase *pQVar14;
  QString *pQVar15;
  undefined8 uVar16;
  QMapNodeBase *pQVar17;
  QMapNodeBase *pQVar18;
  QString *pQVar19;
  ulonglong extraout_RAX;
  longlong lVar20;
  longlong *plVar21;
  undefined2 *puVar22;
  longlong lVar23;
  QTextStream *this;
  ulonglong extraout_RAX_00;
  ulonglong uVar24;
  Data *this_00;
  QArrayData *pQVar25;
  QMapNodeBase *pQVar26;
  QArrayData *pQVar27;
  uint uVar28;
  uint uVar29;
  longlong lVar30;
  QTypedArrayData<> *pQVar31;
  QTypedArrayData<> *local_res8;
  QString *local_res10;
  longlong *local_res18;
  undefined8 local_res20;
  Data *local_1e8;
  QMapDataBase *local_1e0;
  QDir local_1d8 [8];
  QFileInfo local_1d0 [8];
  QString local_1c8 [8];
  int local_1c0;
  longlong local_1b8;
  QObject *local_1b0;
  QTypedArrayData<> *local_1a8;
  longlong *plStack_1a0;
  uint local_198;
  longlong *local_190;
  QString *local_188;
  QString local_180 [8];
  QString *local_178;
  QTypedArrayData<> *local_170;
  QTypedArrayData<> *local_168;
  undefined8 uStack_160;
  longlong local_158;
  undefined8 local_148 [2];
  QTypedArrayData<> *local_138;
  longlong *plStack_130;
  longlong local_128;
  QChar *pQStack_120;
  QTypedArrayData<> *local_118;
  undefined4 uStack_110;
  undefined4 uStack_10c;
  longlong local_108;
  longlong lStack_100;
  undefined **local_f8;
  QTypedArrayData<> *local_f0;
  longlong lStack_e8;
  longlong local_e0;
  undefined ***local_c0;
  longlong local_b8;
  QChar *pQStack_b0;
  undefined1 *local_a8;
  undefined1 *local_a0;
  undefined8 local_98;
  undefined1 local_90 [8];
  longlong local_88;
  QChar *pQStack_80;
  undefined1 local_78 [8];
  longlong local_70;
  QChar *pQStack_68;
  
  uVar29 = 0;
  uVar28 = 0;
  local_res20 = (QTypedArrayData<> *)((ulonglong)local_res20 & 0xffffffff00000000);
  plVar21 = *(longlong **)(param_1 + 0xa0);
  local_res8 = param_1;
  local_res10 = param_2;
  local_res18 = param_3;
  local_190 = param_3;
  local_178 = param_2;
  if (((int)plVar21[1] < *(int *)(*plVar21 + 4)) && (plVar21[2] != 0)) {
    QFileInfo::QFileInfo(local_1d0,param_2);
    pQVar9 = (QString *)QFileInfo::absolutePath(local_1d0);
    QDir::QDir(local_1d8,pQVar9);
    QString::~QString((QString *)&local_170);
    pQVar9 = (QString *)QFileInfo::baseName(local_1d0);
    bVar6 = QDir::mkdir(local_1d8,pQVar9);
    QString::~QString(local_1c8);
    if (!bVar6) {
      lVar23 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar23,&local_res8,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumSource.cpp"
                              ,0x10b);
      this = QTextStream::operator<<((QTextStream *)*puVar12,"Cannot create path for: ");
      QTextStream::operator<<(this,param_2);
      if (local_res8 != (QTypedArrayData<> *)0x0) {
        (*(code *)**(undefined8 **)local_res8)(local_res8,1);
      }
      lVar23 = *param_3;
      if (lVar23 != 0) {
        plVar21 = (longlong *)QUuid::QUuid((QUuid *)&local_128);
        pQVar31 = (QTypedArrayData<> *)*plVar21;
        pQVar4 = (QChar *)plVar21[1];
        QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce8390,(char *)&local_res20,"Failed",0x419069d0);
        QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce8390,(char *)&local_res8,"Creating physical..."
                        ,0x41906ef0);
        pQVar9 = FUN_140104000((QString *)&local_190,(QString *)&local_res8,(QString *)&local_res20)
        ;
        pQVar11 = *(QObject **)(lVar23 + 0x30);
        local_188 = pQVar9;
        pQVar15 = (QString *)QString::QString((QString *)&local_1b0,pQVar9);
        local_168 = pQVar31;
        uStack_160 = pQVar4;
        FUN_1405903e0(pQVar11,pQVar15,2,&local_168);
        QString::~QString(pQVar9);
        QString::~QString((QString *)&local_res8);
        QString::~QString((QString *)&local_res20);
      }
      QDir::~QDir(local_1d8);
      QFileInfo::~QFileInfo(local_1d0);
      QString::~QString(param_2);
      uVar24 = FUN_140103bf0((longlong)param_3);
      goto LAB_1403c6514;
    }
    QFileInfo::baseName(local_1d0);
    pQVar9 = (QString *)QDir::filePath(local_1d8,local_1c8);
    QString::operator=(param_2,pQVar9);
    QString::~QString(local_1c8);
    QString::~QString((QString *)&local_1e8);
    pQVar10 = (QDir *)QDir::QDir((QDir *)local_1c8,param_2);
    QDir::operator=(local_1d8,pQVar10);
    QDir::~QDir((QDir *)local_1c8);
    QFileInfo::completeSuffix(local_1d0);
    iVar8 = (**(code **)(**(longlong **)(*(longlong *)(param_1 + 0xa0) + 0x10) + 0x40))();
    lVar23 = **(longlong **)(*(longlong *)(param_1 + 0xa0) + 0x10);
    if (iVar8 != 2) {
      iVar8 = (**(code **)(lVar23 + 0x40))();
      lVar23 = *(longlong *)(param_1 + 0xa0);
      if (iVar8 != 1) {
        lVar30 = 0;
        lVar20 = (**(code **)(**(longlong **)(lVar23 + 0x10) + 0x58))();
LAB_1403c6203:
        uVar16 = *(undefined8 *)(param_1 + 0xa0);
        local_188 = (QString *)&local_1a8;
        if (param_3[1] != 0) {
          LOCK();
          piVar1 = (int *)(param_3[1] + 8);
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        local_1a8 = (QTypedArrayData<> *)*param_3;
        plStack_1a0 = (longlong *)param_3[1];
        plVar21 = (longlong *)QString::QString((QString *)local_148);
        local_res20 = QString::fromAscii_helper("data.%1",7);
        puVar22 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
        QString::arg((QString *)&local_res20,&local_1b0,&local_1b8,0,*puVar22);
        pQVar9 = (QString *)QDir::filePath(local_1d8,(QString *)&local_190);
        local_f8 = std::_Func_impl_no_alloc<>::vftable;
        local_c0 = &local_f8;
        local_168 = param_1;
        uStack_160 = (QChar *)lVar30;
        local_158 = lVar20;
        local_f0 = param_1;
        lStack_e8 = lVar30;
        local_e0 = lVar20;
        uVar24 = FUN_1403c4fa0(uVar16,(longlong *)&local_f8,pQVar9,lVar20,plVar21,
                               (longlong *)&local_1a8);
        QString::~QString((QString *)&local_190);
        QString::~QString((QString *)&local_1b0);
        QString::~QString((QString *)&local_res20);
        QString::~QString((QString *)local_148);
        QString::~QString((QString *)&local_1b8);
        QDir::~QDir(local_1d8);
        QFileInfo::~QFileInfo(local_1d0);
        QString::~QString(local_178);
        FUN_140103bf0((longlong)param_3);
        return uVar24 & 0xff;
      }
      lVar30 = *(longlong *)(lVar23 + 0x20);
      lVar20 = *(longlong *)(lVar23 + 0x28);
      if ((lVar30 != 0) || (lVar20 != 0)) goto LAB_1403c6203;
      (**(code **)(**(longlong **)(lVar23 + 0x10) + 0x48))(*(longlong **)(lVar23 + 0x10),&local_1e8)
      ;
      if (*(int *)(local_1e8 + 4) != 0) {
        if (1 < *(uint *)local_1e8) {
          if ((*(uint *)(local_1e8 + 8) & 0x7fffffff) == 0) {
            local_1e8 = (Data *)QArrayData::allocate(0x18,8,0,2);
          }
          else {
            FUN_1403c71b0((longlong *)&local_1e8,*(uint *)(local_1e8 + 8) & 0x7fffffff,0);
          }
        }
        lVar30 = *(longlong *)(local_1e8 + *(longlong *)(local_1e8 + 0x10));
        if (1 < *(uint *)local_1e8) {
          if ((*(uint *)(local_1e8 + 8) & 0x7fffffff) == 0) {
            local_1e8 = (Data *)QArrayData::allocate(0x18,8,0,2);
          }
          else {
            FUN_1403c71b0((longlong *)&local_1e8,*(uint *)(local_1e8 + 8) & 0x7fffffff,0);
          }
        }
        pDVar5 = local_1e8;
        lVar20 = *(longlong *)(local_1e8 + *(longlong *)(local_1e8 + 0x10) + 8);
        if (*(int *)local_1e8 != 0) {
          if (*(int *)local_1e8 == -1) goto LAB_1403c6203;
          LOCK();
          *(int *)local_1e8 = *(int *)local_1e8 + -1;
          UNLOCK();
          if (*(int *)local_1e8 != 0) goto LAB_1403c6203;
        }
        pQVar27 = (QArrayData *)
                  (local_1e8 +
                  *(longlong *)(local_1e8 + 0x10) + (longlong)*(int *)(local_1e8 + 4) * 0x18);
        for (pQVar25 = (QArrayData *)(local_1e8 + *(longlong *)(local_1e8 + 0x10));
            pQVar25 != pQVar27; pQVar25 = pQVar25 + 0x18) {
          QString::~QString((QString *)(pQVar25 + 0x10));
        }
        QArrayData::deallocate((QArrayData *)pDVar5,0x18,8);
        param_1 = local_res8;
        goto LAB_1403c6203;
      }
      if (*(int *)local_1e8 == 0) {
LAB_1403c6054:
        lVar23 = *(longlong *)(local_1e8 + 0x10);
        iVar8 = *(int *)(local_1e8 + 4);
        for (pQVar25 = (QArrayData *)(local_1e8 + lVar23);
            pQVar25 != (QArrayData *)(local_1e8 + lVar23 + (longlong)iVar8 * 0x18);
            pQVar25 = pQVar25 + 0x18) {
          QString::~QString((QString *)(pQVar25 + 0x10));
        }
        QArrayData::deallocate((QArrayData *)local_1e8,0x18,8);
      }
      else if (*(int *)local_1e8 != -1) {
        LOCK();
        *(int *)local_1e8 = *(int *)local_1e8 + -1;
        UNLOCK();
        if (*(int *)local_1e8 == 0) goto LAB_1403c6054;
      }
      QString::~QString((QString *)&local_1b8);
      QDir::~QDir(local_1d8);
      QFileInfo::~QFileInfo(local_1d0);
      QString::~QString(local_178);
      uVar24 = FUN_140103bf0((longlong)param_3);
      goto LAB_1403c6514;
    }
    (**(code **)(lVar23 + 0x50))(*(longlong **)(*(longlong *)(param_1 + 0xa0) + 0x10),&local_1e0);
    QUuid::QUuid((QUuid *)&local_108);
    if (*param_3 != 0) {
      pQVar11 = (QObject *)FUN_140e361a4(0xa8);
      local_1b0 = pQVar11;
      if (pQVar11 == (QObject *)0x0) {
        pQVar11 = (QObject *)0x0;
      }
      else {
        QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce8390,(char *)local_180,"Creating physical...",
                        0x41906ef0);
        local_res20._0_4_ = 0x201;
        QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce8390,(char *)&local_1e8,"Creating physical...",
                        0x41906ef0);
        uVar29 = 0x603;
        local_res20 = (QTypedArrayData<> *)CONCAT44(local_res20._4_4_,0x603);
        puVar12 = (undefined8 *)QUuid::QUuid((QUuid *)&local_128);
        QObject::QObject(pQVar11,(QObject *)0x0);
        *(undefined ***)pQVar11 = qutils::CServantTask::vftable;
        QUuid::createUuid();
        uVar16 = puVar12[1];
        *(undefined8 *)(pQVar11 + 0x20) = *puVar12;
        *(undefined8 *)(pQVar11 + 0x28) = uVar16;
        *(undefined4 *)(pQVar11 + 0x30) = 1;
        *(undefined4 *)(pQVar11 + 0x34) = 0x31;
        *(undefined8 *)(pQVar11 + 0x38) = 2;
        *(undefined8 *)(pQVar11 + 0x40) = 0;
        *(undefined4 *)(pQVar11 + 0x48) = 0x1000000;
        *(undefined2 *)(pQVar11 + 0x4c) = 0;
        QColor::QColor((QColor *)(pQVar11 + 0x50),2);
        *(undefined8 *)(pQVar11 + 0x60) = 0;
        *(undefined8 *)(pQVar11 + 0x68) = 0;
        *(undefined8 *)(pQVar11 + 0x70) = 0xbff0000000000000;
        *(undefined8 *)(pQVar11 + 0x78) = 0xbff0000000000000;
        QString::QString((QString *)(pQVar11 + 0x80));
        QString::QString((QString *)(pQVar11 + 0x88),(QString *)&local_1e8);
        QString::QString((QString *)(pQVar11 + 0x90),local_180);
        QString::QString((QString *)(pQVar11 + 0x98));
        QMutex::QMutex((QMutex *)(pQVar11 + 0xa0));
        LOCK();
        pQVar11[0x48] = (QObject)0x1;
        UNLOCK();
      }
      FUN_14014ff10(&local_138,pQVar11);
      uVar28 = uVar29;
      if ((uVar29 & 2) != 0) {
        uVar28 = uVar29 & 0xfffffffd;
        QString::~QString((QString *)&local_1e8);
      }
      if ((uVar28 & 1) != 0) {
        uVar28 = uVar28 & 0xfffffffe;
        QString::~QString(local_180);
      }
      plVar21 = plStack_130;
      lVar23 = *param_3;
      if (plStack_130 != (longlong *)0x0) {
        LOCK();
        *(int *)(plStack_130 + 1) = (int)plStack_130[1] + 1;
        UNLOCK();
      }
      local_1a8 = local_138;
      plStack_1a0 = plStack_130;
      plVar13 = (longlong *)
                FUN_1405936c0(lVar23,(undefined4 *)&local_168,(longlong *)&local_1a8,'\x01');
      local_108 = *plVar13;
      lStack_100 = plVar13[1];
      local_168 = (QTypedArrayData<> *)*plVar13;
      uStack_160 = (QChar *)plVar13[1];
      FUN_1405944f0(*param_3,(QUuid *)&local_168,0,(longlong)(int)*(uint *)(local_1e0 + 4));
      if (plVar21 != (longlong *)0x0) {
        LOCK();
        plVar13 = plVar21 + 1;
        lVar23 = *plVar13;
        *(int *)plVar13 = (int)*plVar13 + -1;
        UNLOCK();
        if ((int)lVar23 == 1) {
          (**(code **)*plVar21)(plVar21);
          LOCK();
          piVar1 = (int *)((longlong)plVar21 + 0xc);
          iVar8 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar8 == 1) {
            (**(code **)(*plVar21 + 8))(plVar21);
          }
        }
      }
    }
    local_1c0 = 0;
    local_1e8 = (Data *)shared_null_exref;
    uVar29 = uVar28 | 0x100;
    local_res20 = (QTypedArrayData<> *)(CONCAT44(local_res20._4_4_,uVar28) | 0x100);
    uVar28 = *(uint *)(local_1e0 + 4);
    local_198 = uVar29;
    if (*(int *)(shared_null_exref + 4) < (int)uVar28) {
      if (*(uint *)shared_null_exref < 2) {
        QListData::realloc((QListData *)&local_1e8,uVar28);
      }
      else {
        FUN_1401108f0((QListData *)&local_1e8,uVar28);
      }
    }
    if ((*(longlong *)(local_1e0 + 0x10) != 0) &&
       (pQVar14 = *(QMapDataBase **)(local_1e0 + 0x20), pQVar14 != local_1e0 + 8)) {
      do {
        FUN_14010cec0((QListData *)&local_1e8,(QString *)(pQVar14 + 0x18));
        pQVar14 = (QMapDataBase *)QMapNodeBase::nextNode((QMapNodeBase *)pQVar14);
      } while (pQVar14 != (QMapDataBase *)(local_1e0 + 8));
    }
    if (1 < *(uint *)local_1e8) {
      FUN_1401108f0((QListData *)&local_1e8,*(uint *)(local_1e8 + 4));
    }
    pQVar9 = (QString *)QListData::begin((QListData *)&local_1e8);
    if (1 < *(uint *)local_1e8) {
      FUN_1401108f0((QListData *)&local_1e8,*(uint *)(local_1e8 + 4));
    }
    pQVar15 = (QString *)QListData::end((QListData *)&local_1e8);
    pQVar31 = local_res8;
    pDVar5 = local_1e8;
    while ((local_1e8 = pDVar5, pQVar9 != pQVar15 &&
           (pQVar31 = local_res8, param_1[0x58] == (QTypedArrayData<>)0x0))) {
      local_148[0] = *(undefined8 *)(param_1 + 0xa0);
      local_188 = (QString *)&local_138;
      if (param_3[1] != 0) {
        LOCK();
        piVar1 = (int *)(param_3[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_138 = (QTypedArrayData<> *)*param_3;
      plStack_130 = (longlong *)param_3[1];
      if (1 < *(uint *)local_1e0) {
        pQVar14 = QMapDataBase::createData();
        if (*(Color **)(local_1e0 + 0x10) != (Color *)0x0) {
          pQVar17 = FUN_1403c4440(*(Color **)(local_1e0 + 0x10),pQVar14);
          *(QMapNodeBase **)(pQVar14 + 0x10) = pQVar17;
          QMapNodeBase::setParent(pQVar17,(QMapNodeBase *)(pQVar14 + 8));
        }
        if (*(int *)local_1e0 == 0) {
LAB_1403c5c30:
          FUN_1403c4860(local_1e0);
        }
        else if (*(int *)local_1e0 != -1) {
          LOCK();
          *(int *)local_1e0 = *(int *)local_1e0 + -1;
          UNLOCK();
          if (*(int *)local_1e0 == 0) goto LAB_1403c5c30;
        }
        local_1e0 = pQVar14;
        QMapDataBase::recalcMostLeftNode(pQVar14);
      }
      if (*(QMapNodeBase **)(local_1e0 + 0x10) == (QMapNodeBase *)0x0) {
LAB_1403c5ca2:
        local_118 = (QTypedArrayData<> *)0x0;
        if (1 < *(uint *)local_1e0) {
          pQVar14 = QMapDataBase::createData();
          if (*(Color **)(local_1e0 + 0x10) != (Color *)0x0) {
            pQVar17 = FUN_1403c4440(*(Color **)(local_1e0 + 0x10),pQVar14);
            *(QMapNodeBase **)(pQVar14 + 0x10) = pQVar17;
            QMapNodeBase::setParent(pQVar17,(QMapNodeBase *)(pQVar14 + 8));
          }
          if (*(int *)local_1e0 == 0) {
LAB_1403c5cfc:
            FUN_1403c4860(local_1e0);
          }
          else if (*(int *)local_1e0 != -1) {
            LOCK();
            *(int *)local_1e0 = *(int *)local_1e0 + -1;
            UNLOCK();
            if (*(int *)local_1e0 == 0) goto LAB_1403c5cfc;
          }
          local_1e0 = pQVar14;
          QMapDataBase::recalcMostLeftNode(pQVar14);
        }
        pQVar14 = local_1e0 + 8;
        pQVar18 = (QMapNodeBase *)0x0;
        bVar6 = true;
        pQVar17 = *(QMapNodeBase **)(local_1e0 + 0x10);
        if (*(QMapNodeBase **)(local_1e0 + 0x10) != (QMapNodeBase *)0x0) {
          do {
            pQVar14 = (QMapDataBase *)pQVar17;
            bVar6 = operator<((QString *)(pQVar14 + 0x18),pQVar9);
            if (bVar6) {
              pQVar17 = *(QMapNodeBase **)(pQVar14 + 0x10);
            }
            else {
              pQVar17 = *(QMapNodeBase **)(pQVar14 + 8);
              pQVar18 = (QMapNodeBase *)pQVar14;
            }
            bVar6 = !bVar6;
          } while (pQVar17 != (QMapNodeBase *)0x0);
          if ((pQVar18 != (QMapNodeBase *)0x0) &&
             (bVar7 = operator<(pQVar9,(QString *)(pQVar18 + 0x18)), !bVar7)) {
            *(undefined8 *)(pQVar18 + 0x20) = 0;
            uVar28 = local_198;
            goto LAB_1403c5d9a;
          }
        }
        pQVar18 = FUN_1403c45d0(local_1e0,pQVar9,&local_118,(QMapNodeBase *)pQVar14,bVar6);
        uVar28 = local_198;
      }
      else {
        pQVar18 = (QMapNodeBase *)0x0;
        pQVar17 = *(QMapNodeBase **)(local_1e0 + 0x10);
        do {
          bVar6 = operator<((QString *)(pQVar17 + 0x18),pQVar9);
          if (bVar6) {
            pQVar26 = *(QMapNodeBase **)(pQVar17 + 0x10);
          }
          else {
            pQVar26 = *(QMapNodeBase **)(pQVar17 + 8);
            pQVar18 = pQVar17;
          }
          pQVar17 = pQVar26;
        } while (pQVar26 != (QMapNodeBase *)0x0);
        if ((pQVar18 == (QMapNodeBase *)0x0) ||
           (bVar6 = operator<(pQVar9,(QString *)(pQVar18 + 0x18)), uVar28 = uVar29, bVar6))
        goto LAB_1403c5ca2;
      }
LAB_1403c5d9a:
      lVar23 = *(longlong *)(pQVar18 + 0x20);
      local_170 = QString::fromAscii_helper("%1.%2",5);
      iVar8 = *(int *)(local_170 + 4);
      uStack_160 = QString::data((QString *)&local_170);
      iVar3 = *(int *)(local_1b8 + 4);
      local_168 = (QTypedArrayData<> *)(longlong)iVar8;
      pQStack_b0 = QString::data((QString *)&local_1b8);
      local_78[0] = 2;
      iVar8 = *(int *)(*(longlong *)pQVar9 + 4);
      local_b8 = (longlong)iVar3;
      local_70 = (longlong)iVar3;
      pQStack_68 = pQStack_b0;
      pQStack_120 = QString::data(pQVar9);
      local_90[0] = 2;
      local_a8 = local_90;
      local_a0 = local_78;
      local_98 = 0;
      local_118 = local_168;
      uStack_110 = (undefined4)uStack_160;
      uStack_10c = uStack_160._4_4_;
      local_128 = (longlong)iVar8;
      local_88 = (longlong)iVar8;
      pQStack_80 = pQStack_120;
      QtPrivate::argToQString(local_1c8,&local_118,2,&local_a8);
      uVar29 = uVar28 | 0x1c;
      local_res20 = (QTypedArrayData<> *)(CONCAT44(local_res20._4_4_,uVar28) | 0x1c);
      local_198 = uVar29;
      pQVar19 = (QString *)QDir::filePath(local_1d8,(QString *)&local_1b0);
      pQVar31 = local_res8;
      local_1a8 = local_res8;
      QString::QString((QString *)&plStack_1a0,pQVar9);
      local_c0 = (undefined ***)0x0;
      local_f8 = std::_Func_impl_no_alloc<>::vftable;
      local_f0 = local_1a8;
      QString::QString((QString *)&lStack_e8,(QString *)&plStack_1a0);
      local_c0 = &local_f8;
      uVar16 = FUN_1403c4fa0(local_148[0],(longlong *)&local_f8,pQVar19,lVar23,(longlong *)pQVar9,
                             (longlong *)&local_138);
      QString::~QString((QString *)&plStack_1a0);
      QString::~QString((QString *)&local_1b0);
      QString::~QString(local_1c8);
      QString::~QString((QString *)&local_170);
      if ((char)uVar16 != '\0') {
        local_1c0 = local_1c0 + 1;
      }
      pQVar9 = pQVar9 + 8;
      param_1 = local_res8;
      param_3 = local_190;
      pDVar5 = local_1e8;
    }
    if (*(int *)pDVar5 == 0) {
LAB_1403c5abb:
      iVar8 = *(int *)(pDVar5 + 8);
      this_00 = pDVar5 + ((longlong)*(int *)(pDVar5 + 0xc) + 2) * 8;
      while (this_00 != pDVar5 + ((longlong)iVar8 + 2) * 8) {
        this_00 = this_00 + -8;
        QString::~QString((QString *)this_00);
      }
      QListData::dispose(pDVar5);
    }
    else if (*(int *)pDVar5 != -1) {
      LOCK();
      *(int *)pDVar5 = *(int *)pDVar5 + -1;
      UNLOCK();
      if (*(int *)pDVar5 == 0) goto LAB_1403c5abb;
    }
    if ((0 < local_1c0) && (pQVar31[0x58] == (QTypedArrayData<>)0x0)) {
      if (*param_3 != 0) {
        FUN_140595260(*param_3,(QUuid *)&local_108);
      }
      if (*(int *)local_1e0 != 0) {
        if (*(int *)local_1e0 == -1) goto LAB_1403c5b4a;
        LOCK();
        *(int *)local_1e0 = *(int *)local_1e0 + -1;
        UNLOCK();
        if (*(int *)local_1e0 != 0) goto LAB_1403c5b4a;
      }
      FUN_1403c4860(local_1e0);
LAB_1403c5b4a:
      QString::~QString((QString *)&local_1b8);
      QDir::~QDir(local_1d8);
      QFileInfo::~QFileInfo(local_1d0);
      QString::~QString(local_178);
      uVar16 = FUN_140103bf0((longlong)param_3);
      return CONCAT71((int7)((ulonglong)uVar16 >> 8),1);
    }
    lVar23 = *param_3;
    if (lVar23 != 0) {
      local_res8 = QString::fromAscii_helper((char *)&PTR_143021428,0);
      FUN_140595050(lVar23,(QUuid *)&local_108,(QString *)&local_res8);
      QString::~QString((QString *)&local_res8);
    }
    if (*(int *)local_1e0 == 0) {
LAB_1403c5fa6:
      FUN_1403c4860(local_1e0);
    }
    else if (*(int *)local_1e0 != -1) {
      LOCK();
      *(int *)local_1e0 = *(int *)local_1e0 + -1;
      UNLOCK();
      if (*(int *)local_1e0 == 0) goto LAB_1403c5fa6;
    }
    QString::~QString((QString *)&local_1b8);
    QDir::~QDir(local_1d8);
    QFileInfo::~QFileInfo(local_1d0);
    QString::~QString(local_178);
    plVar21 = (longlong *)param_3[1];
    uVar24 = extraout_RAX;
  }
  else {
    QString::~QString(param_2);
    plVar21 = (longlong *)param_3[1];
    uVar24 = extraout_RAX_00;
  }
  if (plVar21 != (longlong *)0x0) {
    LOCK();
    puVar2 = (uint *)(plVar21 + 1);
    uVar28 = *puVar2;
    uVar24 = (ulonglong)uVar28;
    *puVar2 = *puVar2 - 1;
    UNLOCK();
    if (uVar28 == 1) {
      uVar24 = (**(code **)*plVar21)(plVar21);
      LOCK();
      piVar1 = (int *)((longlong)plVar21 + 0xc);
      iVar8 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar8 == 1) {
        uVar24 = (**(code **)(*plVar21 + 8))(plVar21);
      }
    }
  }
LAB_1403c6514:
  return uVar24 & 0xffffffffffffff00;
}


/* [VA: 0x1403c6540 | MOBILeditForensic.exe.c:610914] */
void FUN_1403c6540(int param_1,void *param_2,longlong param_3,longlong *param_4,undefined1 *param_5)

{
  undefined8 uVar1;
  QString local_28 [16];
  code *local_18;
  undefined8 uStack_10;
  
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else {
    if (param_1 == 1) {
      local_18 = *(code **)((longlong)param_2 + 0x10);
      uStack_10 = *(undefined8 *)((longlong)param_2 + 0x18);
      uVar1 = QString::QString(local_28,(QString *)param_4[1]);
      (*local_18)((int)uStack_10 + param_3,uVar1);
      return;
    }
    if (param_1 == 2) {
      if ((*param_4 == *(longlong *)((longlong)param_2 + 0x10)) &&
         ((*param_4 == 0 || ((int)param_4[1] == *(int *)((longlong)param_2 + 0x18))))) {
        *param_5 = 1;
        return;
      }
      *param_5 = 0;
      return;
    }
  }
  return;
}


/* [VA: 0x1403c6600 | MOBILeditForensic.exe.c:610951] */
undefined8 * FUN_1403c6600(QHashData *param_1,undefined8 *param_2,uint *param_3)

{
  uint uVar1;
  QHashData *this;
  QHashData *pQVar2;
  QHashData *pQVar3;
  uint uVar4;
  
  FUN_1403c49a0((longlong *)param_1);
  this = *(QHashData **)param_1;
  uVar4 = *param_3 ^ *(uint *)(this + 0x24);
  uVar1 = *(uint *)(this + 0x20);
  pQVar2 = param_1;
  if (uVar1 != 0) {
    pQVar2 = (QHashData *)(*(longlong *)(this + 8) + ((ulonglong)uVar4 % (ulonglong)uVar1) * 8);
    for (pQVar3 = *(QHashData **)
                   (*(longlong *)(this + 8) + ((ulonglong)uVar4 % (ulonglong)uVar1) * 8);
        (pQVar3 != this &&
        ((uVar4 != *(uint *)(pQVar3 + 8) || (*param_3 != *(uint *)(pQVar3 + 0xc)))));
        pQVar3 = *(QHashData **)pQVar3) {
      pQVar2 = pQVar3;
    }
    pQVar3 = *(QHashData **)pQVar2;
    if (pQVar3 != this) goto LAB_1403c66d3;
  }
  if ((int)uVar1 <= *(int *)(this + 0x14)) {
    QHashData::rehash(this,*(short *)(this + 0x1e) + 1);
    pQVar2 = (QHashData *)FUN_1403c4ad0((longlong *)param_1,(int *)param_3,uVar4);
  }
  pQVar3 = QHashData::allocateNode(*(QHashData **)param_1,8);
  *(undefined8 *)pQVar3 = *(undefined8 *)pQVar2;
  *(uint *)(pQVar3 + 8) = uVar4;
  *(uint *)(pQVar3 + 0xc) = *param_3;
  *(QHashData **)pQVar2 = pQVar3;
  *(int *)(*(longlong *)param_1 + 0x14) = *(int *)(*(longlong *)param_1 + 0x14) + 1;
LAB_1403c66d3:
  *param_2 = pQVar3;
  return param_2;
}


/* [VA: 0x1403c6700 | MOBILeditForensic.exe.c:610994] */
QObject * FUN_1403c6700(void)

{
  QObject *pQVar1;
  QObject *pQVar2;
  
  if (DAT_143665c58 == (QObject *)0x0) {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143665c60);
    if (DAT_143665c58 == (QObject *)0x0) {
      pQVar1 = (QObject *)FUN_140e361a4(0x28);
      pQVar2 = (QObject *)0x0;
      if (pQVar1 != (QObject *)0x0) {
        pQVar2 = FUN_1403c33b0(pQVar1);
      }
      DAT_143665c88 = 1;
      DAT_143665c58 = pQVar2;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143665c60);
  }
  return DAT_143665c58;
}


/* [VA: 0x1403c6780 | MOBILeditForensic.exe.c:611018] */
void FUN_1403c6780(longlong param_1,QString *param_2)

{
  int *piVar1;
  int iVar2;
  longlong *plVar3;
  bool bVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QString *pQVar7;
  QPluginLoader *pQVar8;
  uint *puVar9;
  QObject *pQVar10;
  QTextStream *this;
  undefined8 local_res18;
  undefined8 *local_res20;
  QTypedArrayData<> *local_58;
  QPluginLoader *local_50;
  QString local_48 [8];
  longlong local_40;
  longlong *local_38;
  
  local_res18._0_4_ = 0;
  bVar4 = QString::operator!=(param_2,"SPD");
  if (bVar4) goto LAB_1403c6a0e;
  lVar5 = FUN_140115500();
  local_58 = QString::fromAscii_helper("SPD",3);
  FUN_140533060(lVar5,&local_40,(QString *)&local_58);
  QString::~QString((QString *)&local_58);
  if (local_40 == 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumSource.cpp"
                           ,0x26);
    QTextStream::operator<<((QTextStream *)*puVar6,"Cannot get Spreadtrum package");
    puVar6 = (undefined8 *)CONCAT44(local_res18._4_4_,(undefined4)local_res18);
    if (puVar6 != (undefined8 *)0x0) {
      (**(code **)*puVar6)(puVar6,1);
    }
  }
  else {
    pQVar7 = FUN_14052ebc0(local_40,local_48,'\x01');
    QString::QString((QString *)&local_res20,pQVar7);
    local_res18._0_4_ = 1;
    pQVar7 = (QString *)QString::fromUtf8((char *)&local_50,0x41ce3b70);
    QString::append((QString *)&local_res20,pQVar7);
    QString::~QString((QString *)&local_50);
    pQVar8 = (QPluginLoader *)FUN_140e361a4(0x20);
    local_50 = pQVar8;
    if (pQVar8 == (QPluginLoader *)0x0) {
      pQVar8 = (QPluginLoader *)0x0;
    }
    else {
      QPluginLoader::QPluginLoader(pQVar8,(QString *)&local_res20,(QObject *)0x0);
      *(undefined ***)pQVar8 = QPluginLoader::vftable;
    }
    plVar3 = *(longlong **)(param_1 + 0x18);
    *(QPluginLoader **)(param_1 + 0x18) = pQVar8;
    if (plVar3 != (longlong *)0x0) {
      (**(code **)(*plVar3 + 0x18))(plVar3,1);
    }
    QString::~QString((QString *)&local_res20);
    QString::~QString(local_48);
    pQVar8 = *(QPluginLoader **)(param_1 + 0x18);
    puVar9 = (uint *)QPluginLoader::loadHints(pQVar8);
    *puVar9 = *puVar9 & 0xfffffff7;
    QPluginLoader::setLoadHints(pQVar8);
    pQVar10 = QPluginLoader::instance(*(QPluginLoader **)(param_1 + 0x18));
    if (pQVar10 == (QObject *)0x0) {
      *(undefined8 *)(param_1 + 0x20) = 0;
    }
    else {
      lVar5 = (**(code **)(*(longlong *)pQVar10 + 8))
                        (pQVar10,"cz.compelson.spreadtrumInterface/1.0");
      *(longlong *)(param_1 + 0x20) = lVar5;
      if (lVar5 != 0) goto joined_r0x0001403c69e4;
    }
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumSource.cpp"
                           ,0x2e);
    this = QTextStream::operator<<((QTextStream *)*puVar6,"Cannot load plugin: ");
    pQVar7 = (QString *)QPluginLoader::errorString(*(QPluginLoader **)(param_1 + 0x18));
    QTextStream::operator<<(this,pQVar7);
    QString::~QString((QString *)&local_res18);
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
  }
joined_r0x0001403c69e4:
  if (local_38 != (longlong *)0x0) {
    LOCK();
    plVar3 = local_38 + 1;
    lVar5 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_38)(local_38);
      LOCK();
      piVar1 = (int *)((longlong)local_38 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_38 + 8))(local_38);
      }
    }
  }
LAB_1403c6a0e:
  QString::~QString(param_2);
  return;
}


/* [VA: 0x1403c6a30 | MOBILeditForensic.exe.c:611133] */
undefined8 * FUN_1403c6a30(undefined8 param_1,undefined8 *param_2)

{
  QTypedArrayData<> *pQVar1;
  
  pQVar1 = QString::fromAscii_helper("SPD bootloader mode",0x13);
  *param_2 = pQVar1;
  return param_2;
}


/* [VA: 0x1403c6a60 | MOBILeditForensic.exe.c:611145] */
undefined8 * FUN_1403c6a60(undefined8 *param_1)

{
  Data *pDVar1;
  int iVar2;
  QVariant *this;
  Data *pDVar3;
  QObject *pQVar4;
  QString *pQVar5;
  QString *pQVar6;
  QObject *pQVar7;
  Data *pDVar8;
  Data *local_res10;
  QString local_res18 [8];
  QString local_res20 [8];
  
  if ((DAT_143665ca0 <=
       *(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
               0x74)) || (FUN_140e3681c(&DAT_143665ca0), DAT_143665ca0 != -1)) goto LAB_1403c6a9b;
  pQVar4 = (QObject *)FUN_140e361a4(0xa8);
  pQVar7 = (QObject *)0x0;
  if (pQVar4 != (QObject *)0x0) {
    local_res10 = (Data *)shared_null_exref;
    pQVar5 = (QString *)QString::QString(local_res20);
    pQVar6 = (QString *)QString::QString(local_res18);
    pQVar7 = FUN_1403c35b0(pQVar4,pQVar6,pQVar5,(QListData *)&local_res10);
  }
  FUN_1403c3110(&DAT_143665c90,(longlong *)pQVar7);
  if (pQVar4 != (QObject *)0x0) {
    QString::~QString(local_res18);
    QString::~QString(local_res20);
    pDVar3 = local_res10;
    if (*(int *)local_res10 == 0) {
LAB_1403c6bc9:
      pDVar1 = local_res10 + ((longlong)*(int *)(local_res10 + 8) + 2) * 8;
      pDVar8 = local_res10 + ((longlong)*(int *)(local_res10 + 0xc) + 2) * 8;
      while (pDVar8 != pDVar1) {
        pDVar8 = pDVar8 + -8;
        this = *(QVariant **)pDVar8;
        if (this != (QVariant *)0x0) {
          QVariant::~QVariant(this);
          thunk_FUN_140e3676c(this);
        }
      }
      QListData::dispose(pDVar3);
    }
    else if (*(int *)local_res10 != -1) {
      LOCK();
      iVar2 = *(int *)local_res10;
      *(int *)local_res10 = *(int *)local_res10 + -1;
      UNLOCK();
      if (iVar2 == 1) goto LAB_1403c6bc9;
    }
  }
  atexit(FUN_1418c3450);
  _Init_thread_footer(&DAT_143665ca0);
LAB_1403c6a9b:
  *param_1 = 0;
  param_1[1] = 0;
  if (DAT_143665c98 != 0) {
    LOCK();
    *(int *)(DAT_143665c98 + 8) = *(int *)(DAT_143665c98 + 8) + 1;
    UNLOCK();
  }
  *param_1 = DAT_143665c90;
  param_1[1] = DAT_143665c98;
  return param_1;
}


/* [VA: 0x1403c6c30 | MOBILeditForensic.exe.c:611216] */
longlong FUN_1403c6c30(longlong param_1,undefined4 param_2)

{
  bool bVar1;
  uint7 extraout_var;
  undefined8 uVar2;
  
  bVar1 = QIODevice::open();
  if (bVar1) {
                    // WARNING: Could not recover jumptable at 0x0001403c6c5d. Too many branches
                    // WARNING: Treating indirect jump as call
    uVar2 = (**(code **)(*(longlong *)(param_1 + 0x10) + 0x60))(param_1 + 0x10,param_2);
    return uVar2;
  }
  return (ulonglong)extraout_var << 8;
}


/* [VA: 0x1403c6c70 | MOBILeditForensic.exe.c:611235] */
QHashData * FUN_1403c6c70(longlong param_1,QHashData *param_2)

{
  QHashData *this;
  longlong *plVar1;
  QHashData *pQVar2;
  char cVar3;
  QHashData *pQVar4;
  undefined8 *puVar5;
  uint uVar6;
  uint *puVar7;
  uint local_res8 [2];
  QHashData *local_res10;
  undefined8 local_res18 [2];
  uint local_38 [4];
  
  local_38[1] = 0;
  local_38[0] = 0;
  puVar7 = local_38;
  *(code **)param_2 = shared_null_exref;
  local_res10 = param_2;
  FUN_1403c49a0((longlong *)param_2);
  QHashData::rehash(*(QHashData **)param_2,-1);
  do {
    FUN_1403c49a0((longlong *)param_2);
    this = *(QHashData **)param_2;
    uVar6 = *puVar7 ^ *(uint *)(this + 0x24);
    pQVar4 = param_2;
    if (*(uint *)(this + 0x20) != 0) {
      pQVar4 = (QHashData *)
               (*(longlong *)(this + 8) + ((ulonglong)uVar6 % (ulonglong)*(uint *)(this + 0x20)) * 8
               );
      for (pQVar2 = *(QHashData **)pQVar4;
          (pQVar2 != this &&
          ((uVar6 != *(uint *)(pQVar2 + 8) || (*puVar7 != *(uint *)(pQVar2 + 0xc)))));
          pQVar2 = *(QHashData **)pQVar2) {
        pQVar4 = pQVar2;
      }
    }
    if (*(QHashData **)pQVar4 == this) {
      if (*(int *)(this + 0x20) <= *(int *)(this + 0x14)) {
        QHashData::rehash(this,*(short *)(this + 0x1e) + 1);
        pQVar4 = (QHashData *)FUN_1403c4ad0((longlong *)param_2,(int *)puVar7,uVar6);
      }
      puVar5 = QHashData::allocateNode(*(QHashData **)param_2,8);
      *puVar5 = *(undefined8 *)pQVar4;
      *(uint *)(puVar5 + 1) = uVar6;
      *(uint *)((longlong)puVar5 + 0xc) = *puVar7;
      *(undefined8 **)pQVar4 = puVar5;
      *(int *)(*(longlong *)param_2 + 0x14) = *(int *)(*(longlong *)param_2 + 0x14) + 1;
    }
    puVar7 = puVar7 + 1;
  } while (puVar7 != local_38 + 1);
  local_38[1] = 1;
  plVar1 = *(longlong **)(*(longlong *)(param_1 + 0xa0) + 0x10);
  if ((plVar1 != (longlong *)0x0) && (cVar3 = (**(code **)(*plVar1 + 0x30))(), cVar3 != '\0')) {
    local_res8[0] = 2;
    FUN_1403c6600(param_2,local_res18,local_res8);
  }
  return param_2;
}


/* [VA: 0x1403c6dd0 | MOBILeditForensic.exe.c:611299] */
ulonglong FUN_1403c6dd0(longlong param_1,longlong *param_2,int param_3)

{
  QTypedArrayData<> *pQVar1;
  uint *puVar2;
  int *piVar3;
  longlong *plVar4;
  int iVar5;
  uint uVar6;
  longlong *plVar7;
  code *pcVar8;
  char cVar9;
  QObject *pQVar10;
  undefined8 *puVar11;
  QObject *pQVar12;
  undefined4 *puVar13;
  longlong lVar14;
  ulonglong uVar15;
  longlong lVar16;
  undefined2 *puVar17;
  undefined8 uVar18;
  ulonglong extraout_RAX;
  QTypedArrayData<> *pQVar19;
  QTypedArrayData<> *local_res8;
  longlong *local_res10;
  QObject *local_res20;
  QString local_98 [8];
  QObject *local_90;
  QTypedArrayData<> *pQStack_88;
  undefined4 local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  QObject *local_70;
  QTypedArrayData<> *local_68;
  QUuid local_60 [16];
  undefined4 local_50 [6];
  
  local_res8 = (QTypedArrayData<> *)((ulonglong)local_res8 & 0xffffffff00000000);
  local_res10 = param_2;
  QUuid::QUuid((QUuid *)&local_80);
  if (*param_2 != 0) {
    pQVar10 = (QObject *)FUN_140e361a4(0xa8);
    local_90 = pQVar10;
    if (pQVar10 == (QObject *)0x0) {
      pQVar12 = (QObject *)0x0;
    }
    else {
      local_res20 = (QObject *)CONCAT44(local_res20._4_4_,2);
      QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce8390,(char *)local_98,"Connecting...",0);
      local_res8 = (QTypedArrayData<> *)CONCAT44(local_res8._4_4_,3);
      puVar11 = (undefined8 *)QUuid::QUuid(local_60);
      pQVar12 = FUN_1401508b0(pQVar10,puVar11,(QObject)0x1,local_98,(QObject)0x0,(QObject)0x0,
                              (undefined4 *)&local_res20,(QObject)0x0);
    }
    local_res20 = pQVar12;
    local_res8 = (QTypedArrayData<> *)FUN_140e361a4(0x18);
    if (local_res8 == (QTypedArrayData<> *)0x0) {
      pQVar19 = (QTypedArrayData<> *)0x0;
    }
    else {
      *(longlong *)local_res8 = 0;
      *(longlong *)(local_res8 + 8) = 0;
      *(int *)(local_res8 + 8) = 1;
      *(int *)(local_res8 + 0xc) = 1;
      *(undefined ***)local_res8 = std::_Ref_count<>::vftable;
      *(QObject **)(local_res8 + 0x10) = pQVar12;
      pQVar19 = local_res8;
    }
    local_70 = pQVar12;
    local_68 = pQVar19;
    if (pQVar10 != (QObject *)0x0) {
      QString::~QString(local_98);
    }
    lVar14 = *param_2;
    if (pQVar19 != (QTypedArrayData<> *)0x0) {
      LOCK();
      *(int *)(pQVar19 + 8) = *(int *)(pQVar19 + 8) + 1;
      UNLOCK();
    }
    local_90 = pQVar12;
    pQStack_88 = pQVar19;
    puVar13 = FUN_1405936c0(lVar14,local_50,(longlong *)&local_90,'\x01');
    local_80 = *puVar13;
    uStack_7c = puVar13[1];
    uStack_78 = puVar13[2];
    uStack_74 = puVar13[3];
    if (pQVar19 != (QTypedArrayData<> *)0x0) {
      LOCK();
      pQVar1 = pQVar19 + 8;
      iVar5 = *(int *)pQVar1;
      *(int *)pQVar1 = *(int *)pQVar1 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (*(code *)**(undefined8 **)pQVar19)(pQVar19);
        LOCK();
        pQVar1 = pQVar19 + 0xc;
        iVar5 = *(int *)pQVar1;
        *(int *)pQVar1 = *(int *)pQVar1 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          (**(code **)(*(longlong *)pQVar19 + 8))(pQVar19);
        }
      }
    }
  }
  plVar4 = (longlong *)(param_1 + 0xa0);
  if (*(longlong *)(*plVar4 + 0x10) == 0) {
    lVar14 = FUN_1403c6700();
    plVar7 = *(longlong **)(lVar14 + 0x20);
    if (plVar7 != (longlong *)0x0) {
      if (*(int *)(*(longlong *)*plVar4 + 4) <= param_3) {
        uVar15 = FUN_140103bf0((longlong)param_2);
        return uVar15 & 0xffffffffffffff00;
      }
      local_res8 = *(QTypedArrayData<> **)(*plVar7 + 8);
      lVar14 = FUN_1403c3df0((longlong *)*plVar4,param_3);
      lVar16 = FUN_1403c3df0((longlong *)*plVar4,param_3);
      puVar11 = (undefined8 *)(*(code *)local_res8)(plVar7,&local_70,lVar16,lVar14 + 0x10);
      FUN_1403c3d70((undefined8 *)(*plVar4 + 0x10),puVar11);
      pQVar19 = local_68;
      if (local_68 != (QTypedArrayData<> *)0x0) {
        LOCK();
        pQVar1 = local_68 + 4;
        iVar5 = *(int *)pQVar1;
        *(int *)pQVar1 = *(int *)pQVar1 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          (**(code **)(local_68 + 8))(local_68);
        }
        LOCK();
        iVar5 = *(int *)pQVar19;
        *(int *)pQVar19 = *(int *)pQVar19 + -1;
        UNLOCK();
        if (iVar5 == 1) {
          FUN_140e3676c(pQVar19);
        }
      }
    }
  }
  uVar15 = *(ulonglong *)(param_1 + 0xa0);
  plVar4 = *(longlong **)(uVar15 + 0x10);
  if (plVar4 != (longlong *)0x0) {
    pcVar8 = *(code **)(*plVar4 + 0x10);
    local_res20 = (QObject *)QString::fromAscii_helper("COM%1",5);
    puVar17 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
    QString::arg((QString *)&local_res20,local_98,*(undefined4 *)(param_1 + 0x5c),0,10,*puVar17);
    cVar9 = (*pcVar8)(plVar4);
    QString::~QString(local_98);
    QString::~QString((QString *)&local_res20);
    if (cVar9 != '\0') {
      if (*param_2 != 0) {
        FUN_140595260(*param_2,(QUuid *)&local_80);
      }
      uVar18 = FUN_140103bf0((longlong)param_2);
      return CONCAT71((int7)((ulonglong)uVar18 >> 8),1);
    }
    uVar15 = FUN_1403c43e0((undefined8 *)(*(ulonglong *)(param_1 + 0xa0) + 0x10));
  }
  lVar14 = *param_2;
  if (lVar14 != 0) {
    local_res8 = QString::fromAscii_helper((char *)&PTR_143021428,0);
    FUN_140595050(lVar14,(QUuid *)&local_80,(QString *)&local_res8);
    QString::~QString((QString *)&local_res8);
    uVar15 = extraout_RAX;
  }
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    puVar2 = (uint *)(plVar4 + 1);
    uVar6 = *puVar2;
    uVar15 = (ulonglong)uVar6;
    *puVar2 = *puVar2 - 1;
    UNLOCK();
    if (uVar6 == 1) {
      uVar15 = (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar3 = (int *)((longlong)plVar4 + 0xc);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        uVar15 = (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return uVar15 & 0xffffffffffffff00;
}


/* [VA: 0x1403c71a0 | MOBILeditForensic.exe.c:611490] */
void FUN_1403c71a0(longlong param_1,char *param_2,__int64 param_3)

{
                    // WARNING: Could not recover jumptable at 0x0001403c71a4. Too many branches
                    // WARNING: Treating indirect jump as call
  QIODevice::read((QIODevice *)(param_1 + 0x10),param_2,param_3);
  return;
}


/* [VA: 0x1403c71b0 | MOBILeditForensic.exe.c:611501] */
void FUN_1403c71b0(longlong *param_1,int param_2,undefined4 param_3)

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
  pQVar5 = QArrayData::allocate(0x18,8,(longlong)param_2,param_3);
  if (pQVar5 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar5 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar3 = *param_1;
  puVar6 = (undefined8 *)(*(longlong *)(lVar3 + 0x10) + lVar3);
  puVar9 = (undefined8 *)
           (*(longlong *)(lVar3 + 0x10) + (longlong)*(int *)(lVar3 + 4) * 0x18 + lVar3);
  pQVar8 = pQVar5 + *(longlong *)(pQVar5 + 0x10);
  if (puVar6 != puVar9) {
    if (uVar2 < 2) {
      do {
        puVar7 = puVar6 + 3;
        *(undefined8 *)pQVar8 = *puVar6;
        *(undefined8 *)(pQVar8 + 8) = puVar6[1];
        QString::QString((QString *)(pQVar8 + 0x10),(QString *)(puVar6 + 2));
        puVar6 = puVar7;
        pQVar8 = pQVar8 + 0x18;
      } while (puVar7 != puVar9);
    }
    else {
      do {
        puVar7 = puVar6 + 3;
        *(undefined8 *)pQVar8 = *puVar6;
        *(undefined8 *)(pQVar8 + 8) = puVar6[1];
        QString::QString((QString *)(pQVar8 + 0x10),(QString *)(puVar6 + 2));
        puVar6 = puVar7;
        pQVar8 = pQVar8 + 0x18;
      } while (puVar7 != puVar9);
    }
  }
  *(uint *)(pQVar5 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar5 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar4 = (int *)*param_1;
  if (*piVar4 != 0) {
    if (*piVar4 == -1) goto LAB_1403c72f1;
    LOCK();
    iVar1 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1403c72f1;
  }
  FUN_1403c4bc0(param_1,(QArrayData *)*param_1);
LAB_1403c72f1:
  *param_1 = (longlong)pQVar5;
  return;
}


/* [VA: 0x1403c7310 | MOBILeditForensic.exe.c:611566] */
void FUN_1403c7310(longlong *param_1,int param_2,undefined4 param_3)

{
  QJsonObject *pQVar1;
  int iVar2;
  uint uVar3;
  longlong lVar4;
  int *piVar5;
  QArrayData *pQVar6;
  QMapDataBase *pQVar7;
  QMapNodeBase *pQVar8;
  QJsonObject *pQVar9;
  QJsonObject *pQVar10;
  QJsonObject *this;
  QJsonObject *this_00;
  QJsonObject *pQVar11;
  
  uVar3 = *(uint *)*param_1;
  pQVar6 = QArrayData::allocate(0x18,8,(longlong)param_2,param_3);
  if (pQVar6 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  *(undefined4 *)(pQVar6 + 4) = *(undefined4 *)(*param_1 + 4);
  lVar4 = *param_1;
  pQVar9 = (QJsonObject *)(*(longlong *)(lVar4 + 0x10) + lVar4);
  pQVar11 = (QJsonObject *)
            (*(longlong *)(lVar4 + 0x10) + (longlong)*(int *)(lVar4 + 4) * 0x18 + lVar4);
  this = (QJsonObject *)(pQVar6 + *(longlong *)(pQVar6 + 0x10));
  if (uVar3 < 2) {
    for (; pQVar9 != pQVar11; pQVar9 = pQVar9 + 0x18) {
      QJsonObject::QJsonObject(this,pQVar9);
      *(undefined8 *)(this + 0x10) = *(undefined8 *)(pQVar9 + 0x10);
      *(code **)(pQVar9 + 0x10) = shared_null_exref;
      this = this + 0x18;
    }
  }
  else {
    while (this_00 = this, pQVar9 != pQVar11) {
      this = this_00 + 0x18;
      pQVar10 = pQVar9 + 0x18;
      QJsonObject::QJsonObject(this_00,pQVar9);
      piVar5 = *(int **)(pQVar9 + 0x10);
      if (*piVar5 == 0) {
        pQVar7 = QMapDataBase::createData();
        *(QMapDataBase **)(this_00 + 0x10) = pQVar7;
        pQVar1 = pQVar9 + 0x10;
        pQVar9 = pQVar10;
        if (*(Color **)(*(longlong *)pQVar1 + 0x10) != (Color *)0x0) {
          pQVar8 = FUN_14038a420(*(Color **)(*(longlong *)pQVar1 + 0x10),pQVar7);
          *(QMapNodeBase **)(*(longlong *)(this_00 + 0x10) + 0x10) = pQVar8;
          QMapNodeBase::setParent
                    (*(QMapNodeBase **)(*(longlong *)(this_00 + 0x10) + 0x10),
                     (QMapNodeBase *)(*(longlong *)(this_00 + 0x10) + 8));
          QMapDataBase::recalcMostLeftNode(*(QMapDataBase **)(this_00 + 0x10));
        }
      }
      else {
        if (*piVar5 != -1) {
          LOCK();
          *piVar5 = *piVar5 + 1;
          UNLOCK();
        }
        *(undefined8 *)(this_00 + 0x10) = *(undefined8 *)(pQVar9 + 0x10);
        pQVar9 = pQVar10;
      }
    }
  }
  *(uint *)(pQVar6 + 8) =
       (*(uint *)(*param_1 + 8) ^ *(uint *)(pQVar6 + 8)) & 0x7fffffff ^ *(uint *)(*param_1 + 8);
  piVar5 = (int *)*param_1;
  if (*piVar5 != 0) {
    if (*piVar5 == -1) goto LAB_1403c741a;
    LOCK();
    iVar2 = *piVar5;
    *piVar5 = *piVar5 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403c741a;
  }
  FUN_1403c4c30(param_1,(QArrayData *)*param_1);
LAB_1403c741a:
  *param_1 = (longlong)pQVar6;
  return;
}


/* [VA: 0x1403c74d0 | MOBILeditForensic.exe.c:611652] */
void FUN_1403c74d0(longlong param_1,undefined8 param_2,undefined8 param_3)

{
  *(undefined8 *)(*(longlong *)(param_1 + 0xa0) + 0x20) = param_2;
  *(undefined8 *)(*(longlong *)(param_1 + 0xa0) + 0x28) = param_3;
  return;
}


/* [VA: 0x1403c74f0 | MOBILeditForensic.exe.c:611662] */
bool FUN_1403c74f0(undefined8 param_1,longlong *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  bool bVar5;
  longlong lVar6;
  QTypedArrayData<> *local_res18;
  QString local_res20 [8];
  
  lVar6 = FUN_14017afb0(param_2);
  QString::QString(local_res20,(QString *)(lVar6 + 0x20));
  local_res18 = QString::fromAscii_helper("SPRD U2S Diag",0xd);
  bVar5 = QString::startsWith(local_res20,(QString *)&local_res18,1);
  QString::~QString((QString *)&local_res18);
  QString::~QString(local_res20);
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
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
  return bVar5;
}


/* [VA: 0x1403c75a0 | MOBILeditForensic.exe.c:611704] */
int FUN_1403c75a0(longlong param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(**(longlong **)(param_1 + 0xa0) + 4);
  if (iVar1 == 0) {
    iVar1 = 1;
  }
  return iVar1;
}


/* [VA: 0x1403c75c0 | MOBILeditForensic.exe.c:611718] */
void FUN_1403c75c0(longlong param_1,char *param_2,longlong param_3)

{
  longlong lVar1;
  undefined8 local_18;
  undefined8 uStack_10;
  
  lVar1 = *(longlong *)(param_1 + 0x40) + param_3;
  *(longlong *)(param_1 + 0x40) = lVar1;
  if (*(longlong *)(param_1 + 0x20) != 0) {
    local_18 = *(undefined8 *)(param_1 + 0x30);
    uStack_10 = *(undefined8 *)(param_1 + 0x38);
    FUN_1405942f0(*(longlong *)(param_1 + 0x20),(QUuid *)&local_18,lVar1);
  }
                    // WARNING: Could not recover jumptable at 0x0001403c7618. Too many branches
                    // WARNING: Treating indirect jump as call
  QIODevice::write((QIODevice *)(param_1 + 0x10),param_2,param_3);
  return;
}


/* [VA: 0x1403c7620 | MOBILeditForensic.exe.c:611740] */
undefined8 * FUN_1403c7620(undefined8 *param_1,longlong *param_2)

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


/* [VA: 0x1403c7740 | MOBILeditForensic.exe.c:611818] */
QObject * FUN_1403c7740(QObject *param_1,QString *param_2,QString *param_3,QListData *param_4,
                       undefined8 *param_5)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  void *pvVar4;
  void *pvVar5;
  longlong *plVar6;
  longlong lVar7;
  QArrayData *pQVar8;
  void **ppvVar9;
  void **ppvVar10;
  QByteArray *pQVar11;
  undefined8 *puVar12;
  uint uVar13;
  void *pvVar14;
  uint uVar15;
  uint uVar16;
  QArrayData *this;
  QArrayData *local_res20;
  undefined8 *local_48;
  undefined8 local_40;
  undefined8 uStack_38;
  
  puVar12 = (undefined8 *)0x0;
  FUN_140c8fb30(param_1,param_2,param_3);
  *(undefined ***)param_1 = qunlocking::CEdlSource::vftable;
  *(undefined ***)(param_1 + 0x48) = qunlocking::CEdlSource::vftable;
  *(undefined8 *)(param_1 + 0xa0) = 0;
  pQVar8 = QArrayData::sharedNull();
  local_res20 = pQVar8;
  ppvVar9 = QListData::begin(param_4);
  ppvVar10 = QListData::end(param_4);
  for (; ppvVar9 != ppvVar10; ppvVar9 = ppvVar9 + 1) {
    pQVar11 = (QByteArray *)QVariant::toByteArray(*ppvVar9);
    uVar15 = *(uint *)(pQVar8 + 8) & 0x7fffffff;
    uVar13 = *(int *)(pQVar8 + 4) + 1;
    if ((1 < *(uint *)pQVar8) || (uVar15 < uVar13)) {
      if (uVar15 < uVar13) {
        uVar16 = *(int *)(pQVar8 + 4) + 1;
      }
      else {
        uVar16 = *(uint *)(pQVar8 + 8) & 0x7fffffff;
      }
      FUN_140394e60((longlong *)&local_res20,uVar16,-(uint)(uVar15 < uVar13) & 8);
      pQVar8 = local_res20;
    }
    QByteArray::QByteArray
              ((QByteArray *)
               (pQVar8 + *(longlong *)(pQVar8 + 0x10) + (longlong)*(int *)(pQVar8 + 4) * 8),pQVar11)
    ;
    *(int *)(pQVar8 + 4) = *(int *)(pQVar8 + 4) + 1;
    QByteArray::~QByteArray((QByteArray *)&local_48);
  }
  local_48 = (undefined8 *)FUN_140e361a4(0x70);
  if (local_48 != (undefined8 *)0x0) {
    if (param_5[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_5[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_40 = *param_5;
    uStack_38 = param_5[1];
    puVar12 = FUN_1403c7a50(local_48,param_1,(longlong *)&local_res20,&local_40);
  }
  pvVar4 = *(void **)(param_1 + 0xa0);
  *(undefined8 **)(param_1 + 0xa0) = puVar12;
  if (pvVar4 != (void *)0x0) {
    if (7 < *(ulonglong *)((longlong)pvVar4 + 0x68)) {
      pvVar5 = *(void **)((longlong)pvVar4 + 0x50);
      pvVar14 = pvVar5;
      if ((0xfff < *(ulonglong *)((longlong)pvVar4 + 0x68) * 2 + 2) &&
         (pvVar14 = *(void **)((longlong)pvVar5 + -8),
         0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    *(undefined8 *)((longlong)pvVar4 + 0x60) = 0;
    *(undefined8 *)((longlong)pvVar4 + 0x68) = 7;
    *(undefined2 *)((longlong)pvVar4 + 0x50) = 0;
    puVar12 = (undefined8 *)((longlong)pvVar4 + 0x40);
    piVar1 = (int *)*puVar12;
    if (*piVar1 == 0) {
LAB_1403c7934:
      FUN_14038af10(puVar12,(QArrayData *)*puVar12);
    }
    else if (*piVar1 != -1) {
      LOCK();
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) goto LAB_1403c7934;
    }
    QString::~QString((QString *)((longlong)pvVar4 + 0x38));
    QString::~QString((QString *)((longlong)pvVar4 + 0x20));
    QString::~QString((QString *)((longlong)pvVar4 + 0x18));
    plVar6 = *(longlong **)((longlong)pvVar4 + 0x10);
    if (plVar6 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar6 + 1;
      lVar7 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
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
    thunk_FUN_140e3676c(pvVar4);
  }
  if (*(int *)pQVar8 != 0) {
    if (*(int *)pQVar8 == -1) goto LAB_1403c79f4;
    LOCK();
    iVar3 = *(int *)pQVar8;
    *(int *)pQVar8 = *(int *)pQVar8 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403c79f4;
  }
  lVar7 = *(longlong *)(pQVar8 + 0x10);
  iVar3 = *(int *)(pQVar8 + 4);
  for (this = pQVar8 + lVar7; this != pQVar8 + lVar7 + (longlong)iVar3 * 8; this = this + 8) {
    QByteArray::~QByteArray((QByteArray *)this);
  }
  QArrayData::deallocate(pQVar8,8,8);
LAB_1403c79f4:
  plVar6 = (longlong *)param_5[1];
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar6 + 1;
    lVar7 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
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
  return param_1;
}


/* [VA: 0x1403c7a50 | MOBILeditForensic.exe.c:611979] */
undefined8 *
FUN_1403c7a50(undefined8 *param_1,undefined8 param_2,longlong *param_3,undefined8 *param_4)

{
  int *piVar1;
  longlong *plVar2;
  uint uVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  longlong *plVar8;
  QByteArray *this;
  QArrayData *pQVar9;
  QByteArray *pQVar10;
  
  *param_1 = param_2;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_4[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_4[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  param_1[1] = *param_4;
  param_1[2] = param_4[1];
  QString::QString((QString *)(param_1 + 3));
  QString::QString((QString *)(param_1 + 4));
  QString::QString((QString *)(param_1 + 7));
  piVar1 = (int *)*param_3;
  if (*piVar1 == 0) {
    uVar3 = *(uint *)(*param_3 + 8);
    if ((int)uVar3 < 0) {
      pQVar9 = QArrayData::allocate(8,8,uVar3 & 0x7fffffff,0);
      param_1[8] = pQVar9;
      if (pQVar9 == (QArrayData *)0x0) {
        qBadAlloc();
      }
      *(uint *)(param_1[8] + 8) = *(uint *)(param_1[8] + 8) | 0x80000000;
    }
    else {
      pQVar9 = QArrayData::allocate(8,8,(longlong)*(int *)(*param_3 + 4),0);
      param_1[8] = pQVar9;
      if (pQVar9 == (QArrayData *)0x0) {
        qBadAlloc();
      }
    }
    lVar5 = param_1[8];
    if ((*(uint *)(lVar5 + 8) & 0x7fffffff) != 0) {
      lVar6 = *param_3;
      lVar7 = *(longlong *)(lVar6 + 0x10);
      iVar4 = *(int *)(lVar6 + 4);
      this = (QByteArray *)(*(longlong *)(lVar5 + 0x10) + lVar5);
      for (pQVar10 = (QByteArray *)(lVar7 + lVar6);
          pQVar10 != (QByteArray *)(lVar7 + (longlong)iVar4 * 8 + lVar6); pQVar10 = pQVar10 + 8) {
        QByteArray::QByteArray(this,pQVar10);
        this = this + 8;
      }
      *(undefined4 *)(param_1[8] + 4) = *(undefined4 *)(*param_3 + 4);
    }
  }
  else {
    if (*piVar1 != -1) {
      LOCK();
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    param_1[8] = *param_3;
  }
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 7;
  *(undefined2 *)(param_1 + 10) = 0;
  plVar8 = (longlong *)param_4[1];
  if (plVar8 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar8 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar8)(plVar8);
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
  return param_1;
}


/* [VA: 0x1403c7c10 | MOBILeditForensic.exe.c:612079] */
void FUN_1403c7c10(longlong param_1)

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



// WARNING: Type propagation algorithm not settling


/* [VA: 0x1403c7ca0 | MOBILeditForensic.exe.c:612114] */
void FUN_1403c7ca0(wchar_t *******param_1,undefined8 param_2,undefined8 param_3,char *param_4)

{
  longlong *plVar1;
  uint *puVar2;
  Data *pDVar3;
  int iVar4;
  wchar_t ******ppppppwVar5;
  longlong *plVar6;
  longlong *plVar7;
  longlong *plVar8;
  code *pcVar9;
  void *pvVar10;
  bool bVar11;
  bool bVar12;
  Data *pDVar13;
  char cVar14;
  long lVar15;
  longlong lVar16;
  undefined8 *puVar17;
  wchar_t ******ppppppwVar18;
  undefined8 uVar19;
  wchar_t **********ppppppppppwVar20;
  QObject *pQVar21;
  void **ppvVar22;
  void **ppvVar23;
  longlong *plVar24;
  wchar_t ***********pppppppppppwVar25;
  ulonglong uVar26;
  QTextStream *pQVar27;
  QString *pQVar28;
  int *piVar29;
  ulonglong uVar30;
  undefined2 *puVar31;
  QByteArray *pQVar32;
  size_t sVar33;
  wchar_t ************ppppppppppppwVar34;
  char *pcVar35;
  QListData *pQVar36;
  Data *pDVar37;
  uint uVar38;
  wchar_t ***********_Dst;
  TypeDescriptor *pTVar39;
  TypeDescriptor *pTVar40;
  wchar_t ***********_Src;
  ushort uVar41;
  longlong *plVar42;
  wchar_t ************local_res8;
  TypeDescriptor local_res18;
  uint local_1d8;
  undefined8 *local_1d0;
  ushort local_1c8 [4];
  wchar_t ***********local_1c0;
  ulonglong local_1b8;
  QString local_1b0 [8];
  wchar_t ***********local_1a8;
  undefined8 uStack_1a0;
  QListData *local_198;
  ulonglong local_190;
  undefined8 local_188;
  Data *local_180;
  QListData *local_178;
  char *local_170;
  undefined8 uStack_168;
  longlong local_160;
  QListData *local_158;
  longlong *local_150;
  longlong *local_148;
  longlong *local_140;
  longlong *local_138;
  wchar_t ***********local_130;
  undefined8 uStack_128;
  undefined8 local_120;
  ulonglong uStack_118;
  QObject *local_110;
  undefined8 *local_108;
  undefined *local_100;
  undefined1 local_f8;
  undefined8 local_f0;
  longlong *local_e8;
  undefined8 local_e0;
  longlong *local_d8;
  longlong *local_d0;
  longlong *local_c8;
  longlong local_c0;
  longlong *local_b8;
  undefined1 local_a8 [112];
  
  local_1d8 = 0;
  bVar12 = false;
  local_188 = (longlong *)((ulonglong)local_188 & 0xffffffff00000000);
  local_res8 = (wchar_t ************)param_1;
  cVar14 = FUN_1401512a0((longlong *)(param_1 + 1),param_2,param_3,param_4);
  if (cVar14 != '\0') {
    lVar16 = FUN_140111d50((longlong *)(param_1 + 1),param_2,param_3,param_4);
    local_res18.pVFTable = QString::fromAscii_helper("edl",3);
    param_4 = (char *)&local_res18;
    puVar17 = FUN_140bba4b0(lVar16,&local_150,0x19,(QString *)param_4);
    FUN_1401191c0((longlong *)*puVar17);
    plVar6 = local_148;
    if (local_148 != (longlong *)0x0) {
      LOCK();
      plVar7 = local_148 + 1;
      lVar16 = *plVar7;
      *(int *)plVar7 = (int)*plVar7 + -1;
      UNLOCK();
      if ((int)lVar16 == 1) {
        (**(code **)*local_148)(local_148);
        LOCK();
        piVar29 = (int *)((longlong)plVar6 + 0xc);
        iVar4 = *piVar29;
        *piVar29 = *piVar29 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plVar6 + 8))(plVar6);
        }
      }
    }
  }
  ppppppwVar5 = *param_1;
  ppppppwVar18 = ppppppwVar5 + 10;
  ppppppwVar5[0xc] = (wchar_t *****)0x0;
  if (&DAT_00000007 < ppppppwVar5[0xd]) {
    ppppppwVar18 = (wchar_t ******)*ppppppwVar18;
  }
  *(undefined2 *)ppppppwVar18 = 0;
  if (*(char *)(**param_1 + 0xb) == '\0') {
    ppppppppppwVar20 = (wchar_t **********)(*param_1)[0xc];
    while (ppppppppppwVar20 == (wchar_t **********)0x0) {
      uVar41 = 0;
      local_1c8[0] = 0;
      uVar19 = FUN_1400dfd90(local_1c8);
      if ((((short)uVar19 == 0) || (local_1c8[0] != 0)) &&
         (local_res18.spare = (void *)((ulonglong)local_res18.spare & 0xffffffffffff0000),
         local_1c8[0] != 0)) {
        do {
          pppppppppppwVar25 = (wchar_t ***********)0x0;
          local_158 = (QListData *)0x32;
          uVar19 = FUN_1400dfe20(uVar41,local_a8,(ulonglong *)&local_158);
          pQVar36 = local_158;
          if ((short)uVar19 == 0) {
            local_178 = local_158;
            local_1a8 = (wchar_t ***********)0x0;
            uStack_1a0 = 0;
            local_198 = (QListData *)0x0;
            local_190 = 0;
            if ((QListData *)0x7ffffffffffffffe < local_158) {
                    // WARNING: Subroutine does not return
              FUN_1400e7ad0();
            }
            if ((QListData *)&DAT_00000007 < local_158) {
              uVar26 = (ulonglong)local_158 | 7;
              if (uVar26 < 0x7fffffffffffffff) {
                if (uVar26 < 10) {
                  uVar26 = 10;
                }
                local_1b8 = uVar26;
                if (0x7fffffffffffffff < uVar26 + 1) goto LAB_1403c8ce1;
                sVar33 = (uVar26 + 1) * 2;
                if (sVar33 != 0) goto LAB_1403c7ec3;
              }
              else {
                local_1b8 = 0x7ffffffffffffffe;
                sVar33 = 0xfffffffffffffffe;
LAB_1403c7ec3:
                uVar26 = local_1b8;
                if (sVar33 < 0x1000) {
                  pppppppppppwVar25 = (wchar_t ***********)FUN_140e361a4(sVar33);
                }
                else {
                  if (sVar33 + 0x27 <= sVar33) {
LAB_1403c8ce1:
                    // WARNING: Subroutine does not return
                    FUN_1400eab20();
                  }
                  ppppppppppwVar20 = (wchar_t **********)FUN_140e361a4(sVar33 + 0x27);
                  if (ppppppppppwVar20 == (wchar_t **********)0x0) goto LAB_1403c8cda;
                  pppppppppppwVar25 =
                       (wchar_t ***********)
                       ((longlong)ppppppppppwVar20 + 0x27U & 0xffffffffffffffe0);
                  pppppppppppwVar25[-1] = ppppppppppwVar20;
                }
              }
              local_198 = pQVar36;
              pTVar40 = (TypeDescriptor *)((longlong)pQVar36 * 2);
              pTVar39 = pTVar40;
              local_1c0 = pppppppppppwVar25;
              local_1a8 = pppppppppppwVar25;
              local_190 = uVar26;
              memcpy(pppppppppppwVar25,local_a8,(size_t)pTVar40);
              *(undefined2 *)((longlong)&pTVar40->pVFTable + (longlong)pppppppppppwVar25) = 0;
              pTVar40 = (TypeDescriptor *)param_4;
            }
            else {
              local_198 = local_158;
              local_190 = 7;
              pTVar40 = (TypeDescriptor *)((longlong)local_158 * 2);
              pTVar39 = pTVar40;
              memcpy(&local_1a8,local_a8,(size_t)pTVar40);
              *(undefined2 *)((longlong)&local_1a8 + (longlong)pTVar40) = 0;
              local_1b8 = local_190;
              local_178 = local_198;
              local_1c0 = local_1a8;
              pTVar40 = (TypeDescriptor *)param_4;
            }
            pQVar21 = (QObject *)0x0;
            cVar14 = '\0';
            local_res18.pVFTable = (void *)((ulonglong)local_res18.pVFTable & 0xffffffffffffff00);
            if (DAT_143664af0 == (QObject *)0x0) {
              local_100 = &DAT_143664bb8;
              local_f8 = 1;
              EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664bb8);
              if (DAT_143664af0 == (QObject *)0x0) {
                local_110 = (QObject *)FUN_140e361a4(0x50);
                if (local_110 != (QObject *)0x0) {
                  pQVar21 = FUN_140be4020(local_110);
                }
                DAT_143664be0 = 1;
                DAT_143664af0 = pQVar21;
              }
              LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664bb8);
            }
            pQVar36 = (QListData *)(DAT_143664af0 + 0x28);
            FUN_1401e7830((QListData *)&local_180,pQVar36);
            local_1d8 = local_1d8 | 8;
            ppvVar22 = QListData::begin((QListData *)&local_180);
            ppvVar23 = QListData::end((QListData *)&local_180);
            if (ppvVar22 != ppvVar23) {
              do {
                plVar6 = *ppvVar22;
                if (plVar6[1] != 0) {
                  LOCK();
                  piVar29 = (int *)(plVar6[1] + 8);
                  *piVar29 = *piVar29 + 1;
                  UNLOCK();
                }
                plVar7 = (longlong *)*plVar6;
                plVar8 = (longlong *)plVar6[1];
                if (plVar6[3] != 0) {
                  LOCK();
                  piVar29 = (int *)(plVar6[3] + 8);
                  *piVar29 = *piVar29 + 1;
                  UNLOCK();
                }
                local_c0 = plVar6[2];
                plVar6 = (longlong *)plVar6[3];
                local_d0 = plVar7;
                local_c8 = plVar8;
                local_b8 = plVar6;
                local_188 = FUN_140bbc000(&local_e0,pQVar36,pTVar39,pTVar40);
                plVar24 = plVar7;
                if (plVar7 == (longlong *)0x0) {
                  plVar24 = FUN_140bbc000(&local_f0,pQVar36,pTVar39,pTVar40);
                  plVar24 = (longlong *)FUN_140111d50(plVar24,pQVar36,pTVar39,pTVar40);
                  plVar42 = local_e8;
                  if (local_e8 != (longlong *)0x0) {
                    LOCK();
                    plVar1 = local_e8 + 1;
                    lVar16 = *plVar1;
                    *(int *)plVar1 = (int)*plVar1 + -1;
                    UNLOCK();
                    if ((int)lVar16 == 1) {
                      (**(code **)*local_e8)(local_e8);
                      LOCK();
                      piVar29 = (int *)((longlong)plVar42 + 0xc);
                      iVar4 = *piVar29;
                      *piVar29 = *piVar29 + -1;
                      UNLOCK();
                      if (iVar4 == 1) {
                        (**(code **)(*plVar42 + 8))(plVar42);
                      }
                    }
                  }
                }
                pcVar9 = *(code **)(*plVar24 + 0x248);
                pQVar36 = (QListData *)FUN_140111d50(local_188,pQVar36,pTVar39,pTVar40);
                cVar14 = (*pcVar9)(plVar24);
                plVar24 = local_d8;
                if (local_d8 != (longlong *)0x0) {
                  LOCK();
                  puVar2 = (uint *)(local_d8 + 1);
                  uVar38 = *puVar2;
                  pQVar36 = (QListData *)(ulonglong)uVar38;
                  *puVar2 = *puVar2 - 1;
                  UNLOCK();
                  if (uVar38 == 1) {
                    pQVar36 = (QListData *)*local_d8;
                    (*(code *)*(wchar_t *****)pQVar36)(local_d8);
                    LOCK();
                    piVar29 = (int *)((longlong)plVar24 + 0xc);
                    iVar4 = *piVar29;
                    *piVar29 = *piVar29 + -1;
                    UNLOCK();
                    if (iVar4 == 1) {
                      (**(code **)(*plVar24 + 8))(plVar24);
                    }
                  }
                }
                plVar24 = local_148;
                plVar42 = local_138;
                uVar38 = local_1d8;
                if (cVar14 == '\0') {
LAB_1403c81d7:
                  local_1d8 = uVar38;
                  bVar11 = false;
                }
                else {
                  if (plVar8 != (longlong *)0x0) {
                    LOCK();
                    *(int *)(plVar8 + 1) = (int)plVar8[1] + 1;
                    UNLOCK();
                  }
                  bVar12 = true;
                  local_188 = (longlong *)(CONCAT44(local_188._4_4_,local_1d8) | 1);
                  local_150 = plVar7;
                  local_148 = plVar8;
                  lVar16 = FUN_140111d50((longlong *)&local_150,pQVar36,pTVar39,pTVar40);
                  pTVar40 = &qunlocking::CEdlSource::RTTI_Type_Descriptor;
                  pTVar39 = &qsources::CSource::RTTI_Type_Descriptor;
                  pQVar36 = (QListData *)0x0;
                  lVar16 = __RTDynamicCast(lVar16,0,&qsources::CSource::RTTI_Type_Descriptor,
                                           &qunlocking::CEdlSource::RTTI_Type_Descriptor,0);
                  plVar24 = plVar8;
                  plVar42 = local_138;
                  uVar38 = local_1d8 | 1;
                  if (lVar16 == 0) goto LAB_1403c81d7;
                  if (plVar8 != (longlong *)0x0) {
                    LOCK();
                    *(int *)(plVar8 + 1) = (int)plVar8[1] + 1;
                    UNLOCK();
                  }
                  uVar38 = local_1d8 | 3;
                  bVar12 = true;
                  local_188 = (longlong *)(CONCAT44(local_188._4_4_,local_1d8) | 3);
                  local_140 = plVar7;
                  local_138 = plVar8;
                  lVar16 = FUN_140111d50((longlong *)&local_140,pQVar36,pTVar39,pTVar40);
                  pTVar40 = &qunlocking::CEdlSource::RTTI_Type_Descriptor;
                  lVar16 = __RTDynamicCast(lVar16,0,&qsources::CSource::RTTI_Type_Descriptor,
                                           &qunlocking::CEdlSource::RTTI_Type_Descriptor,0);
                  lVar16 = *(longlong *)(lVar16 + 0xa0);
                  pTVar39 = (TypeDescriptor *)(lVar16 + 0x50);
                  pppppppppppwVar25 = (wchar_t ***********)&local_1a8;
                  if (7 < local_1b8) {
                    pppppppppppwVar25 = local_1c0;
                  }
                  pQVar36 = *(QListData **)(lVar16 + 0x60);
                  if (7 < *(ulonglong *)(lVar16 + 0x68)) {
                    pTVar39 = pTVar39->pVFTable;
                  }
                  plVar42 = plVar8;
                  if (pQVar36 != local_178) goto LAB_1403c81d7;
                  if (pQVar36 != (QListData *)0x0) {
                    pTVar39 = (TypeDescriptor *)((longlong)pTVar39 - (longlong)pppppppppppwVar25);
                    do {
                      if (*(short *)((longlong)pppppppppppwVar25 + (longlong)pTVar39) !=
                          *(short *)pppppppppppwVar25) goto LAB_1403c81d7;
                      pppppppppppwVar25 = (wchar_t ***********)((longlong)pppppppppppwVar25 + 2);
                      pQVar36 = pQVar36 + -1;
                    } while (pQVar36 != (QListData *)0x0);
                  }
                  bVar11 = true;
                  local_1d8 = uVar38;
                }
                if (((local_1d8 & 2) != 0) &&
                   (local_1d8 = local_1d8 & 0xfffffffd, plVar42 != (longlong *)0x0)) {
                  LOCK();
                  plVar7 = plVar42 + 1;
                  lVar16 = *plVar7;
                  *(int *)plVar7 = (int)*plVar7 + -1;
                  UNLOCK();
                  if ((int)lVar16 == 1) {
                    (**(code **)*plVar42)(plVar42);
                    LOCK();
                    piVar29 = (int *)((longlong)plVar42 + 0xc);
                    iVar4 = *piVar29;
                    *piVar29 = *piVar29 + -1;
                    UNLOCK();
                    if (iVar4 == 1) {
                      (**(code **)(*plVar42 + 8))(plVar42);
                    }
                  }
                }
                if (bVar12) {
                  local_1d8 = local_1d8 & 0xfffffffe;
                  bVar12 = false;
                  if (plVar24 != (longlong *)0x0) {
                    LOCK();
                    plVar7 = plVar24 + 1;
                    lVar16 = *plVar7;
                    *(int *)plVar7 = (int)*plVar7 + -1;
                    UNLOCK();
                    if ((int)lVar16 == 1) {
                      (**(code **)*plVar24)(plVar24);
                      LOCK();
                      piVar29 = (int *)((longlong)plVar24 + 0xc);
                      iVar4 = *piVar29;
                      *piVar29 = *piVar29 + -1;
                      UNLOCK();
                      if (iVar4 == 1) {
                        (**(code **)(*plVar24 + 8))(plVar24);
                      }
                    }
                  }
                }
                if (bVar11) {
                  cVar14 = '\x01';
                  if (plVar6 != (longlong *)0x0) {
                    LOCK();
                    plVar7 = plVar6 + 1;
                    lVar16 = *plVar7;
                    *(int *)plVar7 = (int)*plVar7 + -1;
                    UNLOCK();
                    if ((int)lVar16 == 1) {
                      (**(code **)*plVar6)(plVar6);
                      LOCK();
                      piVar29 = (int *)((longlong)plVar6 + 0xc);
                      iVar4 = *piVar29;
                      *piVar29 = *piVar29 + -1;
                      UNLOCK();
                      if (iVar4 == 1) {
                        (**(code **)(*plVar6 + 8))(plVar6);
                      }
                    }
                  }
                  if (plVar8 != (longlong *)0x0) {
                    LOCK();
                    plVar6 = plVar8 + 1;
                    lVar16 = *plVar6;
                    *(int *)plVar6 = (int)*plVar6 + -1;
                    UNLOCK();
                    if ((int)lVar16 == 1) {
                      (**(code **)*plVar8)(plVar8);
                      LOCK();
                      piVar29 = (int *)((longlong)plVar8 + 0xc);
                      iVar4 = *piVar29;
                      *piVar29 = *piVar29 + -1;
                      UNLOCK();
                      if (iVar4 == 1) {
                        (**(code **)(*plVar8 + 8))(plVar8);
                      }
                    }
                  }
                  goto LAB_1403c8367;
                }
                if (plVar6 != (longlong *)0x0) {
                  LOCK();
                  plVar7 = plVar6 + 1;
                  lVar16 = *plVar7;
                  *(int *)plVar7 = (int)*plVar7 + -1;
                  UNLOCK();
                  if ((int)lVar16 == 1) {
                    (**(code **)*plVar6)(plVar6);
                    LOCK();
                    piVar29 = (int *)((longlong)plVar6 + 0xc);
                    iVar4 = *piVar29;
                    *piVar29 = *piVar29 + -1;
                    UNLOCK();
                    if (iVar4 == 1) {
                      (**(code **)(*plVar6 + 8))(plVar6);
                    }
                  }
                }
                if (plVar8 != (longlong *)0x0) {
                  LOCK();
                  plVar6 = plVar8 + 1;
                  lVar16 = *plVar6;
                  *(int *)plVar6 = (int)*plVar6 + -1;
                  UNLOCK();
                  if ((int)lVar16 == 1) {
                    (**(code **)*plVar8)(plVar8);
                    LOCK();
                    piVar29 = (int *)((longlong)plVar8 + 0xc);
                    iVar4 = *piVar29;
                    *piVar29 = *piVar29 + -1;
                    UNLOCK();
                    if (iVar4 == 1) {
                      (**(code **)(*plVar8 + 8))(plVar8);
                    }
                  }
                }
                ppvVar22 = ppvVar22 + 1;
              } while (ppvVar22 != ppvVar23);
              cVar14 = (char)local_res18.pVFTable;
LAB_1403c8367:
              uVar41 = (ushort)local_res18.spare;
            }
            pDVar13 = local_180;
            param_4 = (char *)pTVar40;
            if (*(int *)local_180 == 0) {
LAB_1403c838e:
              pDVar3 = local_180 + ((longlong)*(int *)(local_180 + 8) + 2) * 8;
              pDVar37 = local_180 + ((longlong)*(int *)(local_180 + 0xc) + 2) * 8;
              while (pDVar37 != pDVar3) {
                pDVar37 = pDVar37 + -8;
                pvVar10 = *(void **)pDVar37;
                if (pvVar10 != (void *)0x0) {
                  FUN_1401e8870((longlong)pvVar10);
                  thunk_FUN_140e3676c(pvVar10);
                }
              }
              QListData::dispose(pDVar13);
            }
            else if (*(int *)local_180 != -1) {
              LOCK();
              *(int *)local_180 = *(int *)local_180 + -1;
              UNLOCK();
              if (*(int *)local_180 == 0) goto LAB_1403c838e;
            }
            param_1 = (wchar_t *******)local_res8;
            if (cVar14 == '\0') {
              uVar26 = FUN_1400e0830(uVar41,(undefined8 *)0x0,*local_res8 + 9);
              uVar38 = (uint)uVar26 & 0xffff;
              if (uVar38 == 6) {
                local_130 = (wchar_t ***********)0x0;
                uStack_128 = 0;
                local_120 = 0;
                uStack_118 = 0;
                if (local_178 < (QListData *)&DAT_00000003) {
                    // WARNING: Subroutine does not return
                  FUN_140159b00();
                }
                pQVar36 = (QListData *)&DAT_ffffffffffffffff;
                if (local_178 + -3 != (QListData *)&DAT_ffffffffffffffff) {
                  pQVar36 = local_178 + -3;
                }
                pppppppppppwVar25 = (wchar_t ***********)&local_1a8;
                if (7 < local_1b8) {
                  pppppppppppwVar25 = local_1c0;
                }
                FUN_1400e7d70(&local_130,(short *)((longlong)pppppppppppwVar25 + 6),
                              (ulonglong)pQVar36);
                piVar29 = _errno();
                ppppppppppppwVar34 = &local_130;
                if (7 < uStack_118) {
                  ppppppppppppwVar34 = (wchar_t ************)local_130;
                }
                *piVar29 = 0;
                lVar15 = wcstol((wchar_t *)ppppppppppppwVar34,(wchar_t **)&local_res8,10);
                if (ppppppppppppwVar34 == local_res8) {
                    // WARNING: Subroutine does not return
                  std::_Xinvalid_argument("invalid stoi argument");
                }
                if (*piVar29 == 0x22) {
                    // WARNING: Subroutine does not return
                  std::_Xout_of_range("stoi argument out of range");
                }
                *(long *)((longlong)**param_1 + 0x5c) = lVar15;
                if (7 < uStack_118) {
                  ppppppppppppwVar34 = (wchar_t ************)local_130;
                  if ((0xfff < uStack_118 * 2 + 2) &&
                     (ppppppppppppwVar34 = (wchar_t ************)local_130[-1],
                     0x1f < (ulonglong)((longlong)local_130 + (-8 - (longlong)ppppppppppppwVar34))))
                  {
                    // WARNING: Subroutine does not return
                    _invalid_parameter_noinfo_noreturn();
                  }
                  thunk_FUN_140e3676c(ppppppppppppwVar34);
                }
                uVar26 = local_190;
                pppppppppppwVar25 = (wchar_t ***********)*param_1;
                _Dst = pppppppppppwVar25 + 10;
                if (_Dst != (wchar_t ***********)&local_1a8) {
                  _Src = (wchar_t ***********)&local_1a8;
                  if (7 < local_190) {
                    _Src = local_1a8;
                  }
                  if ((QListData *)pppppppppppwVar25[0xd] < local_198) {
                    FUN_140269220((longlong *)_Dst,(ulonglong)local_198,(ulonglong)local_res8 & 0xff
                                  ,_Src);
                    uVar26 = local_190;
                  }
                  else {
                    if ((QListData *)&DAT_00000007 < (QListData *)pppppppppppwVar25[0xd]) {
                      _Dst = (wchar_t ***********)*_Dst;
                    }
                    pppppppppppwVar25[0xc] = (wchar_t **********)local_198;
                    sVar33 = (longlong)local_198 * 2;
                    memmove(_Dst,_Src,sVar33);
                    *(undefined2 *)(sVar33 + (longlong)_Dst) = 0;
                  }
                }
                local_res18.spare = (void *)0xffffffffffffffff;
                uVar30 = FUN_1400e0d10((longlong)(*param_1)[9],&local_res18.spare);
                if ((short)uVar30 == 0) {
                  pQVar28 = (QString *)QString::number((__uint64)local_1b0,(int)local_res18.spare);
                  puVar31 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x30);
                  pQVar28 = (QString *)
                            QString::rightJustified
                                      (pQVar28,&local_1d0,0x10,*puVar31,(char)(uVar30 & 0xffff));
                  QString::operator=((QString *)(*param_1 + 3),pQVar28);
                  QString::~QString((QString *)&local_1d0);
                  QString::~QString(local_1b0);
                }
                else {
                  lVar16 = FUN_1400e1f80();
                  puVar17 = FUN_140565240(lVar16,&local_1d0,3,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                          ,0x7c);
                  pQVar27 = QTextStream::operator<<((QTextStream *)*puVar17,"failed to get HWID: ");
                  pQVar28 = (QString *)QString::number((int)&local_res8,(int)(uVar30 & 0xffff));
                  QTextStream::operator<<(pQVar27,pQVar28);
                  QString::~QString((QString *)&local_res8);
                  if (local_1d0 != (undefined8 *)0x0) {
                    (**(code **)*local_1d0)(local_1d0,1);
                  }
                }
                local_res18.pVFTable = (void *)CONCAT44(local_res18.pVFTable._4_4_,0xffffffff);
                uVar19 = FUN_1400e0ca0((longlong)(*param_1)[9],(undefined4 *)&local_res18);
                if ((short)uVar19 == 0) {
                  pQVar28 = (QString *)QString::number((uint)&local_res8,(int)local_res18.pVFTable);
                  QString::operator=((QString *)(*param_1 + 7),pQVar28);
                  QString::~QString((QString *)&local_res8);
                }
                else {
                  lVar16 = FUN_1400e1f80();
                  puVar17 = FUN_140565240(lVar16,&local_1d0,3,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                          ,0x84);
                  pQVar27 = QTextStream::operator<<
                                      ((QTextStream *)*puVar17,"failed to get serial: ");
                  pQVar28 = (QString *)QString::number((int)&local_res8,(uint)uVar19 & 0xffff);
                  QTextStream::operator<<(pQVar27,pQVar28);
                  QString::~QString((QString *)&local_res8);
                  if (local_1d0 != (undefined8 *)0x0) {
                    (**(code **)*local_1d0)(local_1d0,1);
                  }
                }
                local_170 = (char *)0x0;
                uStack_168 = 0;
                local_160 = 0;
                uVar19 = FUN_1400e0e10((longlong)(*param_1)[9],(ulonglong *)&local_170);
                if ((short)uVar19 == 0) {
                  pQVar32 = (QByteArray *)
                            QByteArray::QByteArray
                                      ((QByteArray *)local_1b0,local_170,
                                       (int)uStack_168 - (int)local_170);
                  pQVar32 = (QByteArray *)QByteArray::toHex(pQVar32);
                  pQVar32 = (QByteArray *)QByteArray::toUpper(pQVar32);
                  QString::operator=((QString *)(*param_1 + 4),pQVar32);
                  QByteArray::~QByteArray((QByteArray *)&local_res8);
                  QByteArray::~QByteArray((QByteArray *)&local_1d0);
                  QByteArray::~QByteArray((QByteArray *)local_1b0);
                }
                else {
                  lVar16 = FUN_1400e1f80();
                  puVar17 = FUN_140565240(lVar16,&local_1d0,3,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                          ,0x8c);
                  pQVar27 = QTextStream::operator<<
                                      ((QTextStream *)*puVar17,"failed to get OEM_PK_HASH: ");
                  pQVar28 = (QString *)QString::number((int)&local_res8,(uint)uVar19 & 0xffff);
                  QTextStream::operator<<(pQVar27,pQVar28);
                  QString::~QString((QString *)&local_res8);
                  if (local_1d0 != (undefined8 *)0x0) {
                    (**(code **)*local_1d0)(local_1d0,1);
                  }
                }
                uVar41 = FUN_1400e0d80((longlong)(*param_1)[9],(undefined4 *)(*param_1 + 5));
                if (uVar41 != 0) {
                  lVar16 = FUN_1400e1f80();
                  puVar17 = FUN_140565240(lVar16,&local_1d0,3,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                          ,0x91);
                  pQVar27 = QTextStream::operator<<
                                      ((QTextStream *)*puVar17,"failed to get MSM_ID: ");
                  pQVar28 = (QString *)QString::number((int)&local_res8,(uint)uVar41);
                  QTextStream::operator<<(pQVar27,pQVar28);
                  QString::~QString((QString *)&local_res8);
                  if (local_1d0 != (undefined8 *)0x0) {
                    (**(code **)*local_1d0)(local_1d0,1);
                  }
                }
                uVar41 = FUN_1400e0db0((longlong)(*param_1)[9],
                                       (undefined2 *)((longlong)*param_1 + 0x2c));
                if (uVar41 != 0) {
                  lVar16 = FUN_1400e1f80();
                  puVar17 = FUN_140565240(lVar16,&local_1d0,3,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                          ,0x96);
                  pQVar27 = QTextStream::operator<<
                                      ((QTextStream *)*puVar17,"failed to get OEM_ID: ");
                  pQVar28 = (QString *)QString::number((int)&local_res8,(uint)uVar41);
                  QTextStream::operator<<(pQVar27,pQVar28);
                  QString::~QString((QString *)&local_res8);
                  if (local_1d0 != (undefined8 *)0x0) {
                    (**(code **)*local_1d0)(local_1d0,1);
                  }
                }
                uVar41 = FUN_1400e0de0((longlong)(*param_1)[9],
                                       (undefined2 *)((longlong)*param_1 + 0x2e));
                if (uVar41 != 0) {
                  lVar16 = FUN_1400e1f80();
                  puVar17 = FUN_140565240(lVar16,&local_1d0,3,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                          ,0x9b);
                  pQVar27 = QTextStream::operator<<
                                      ((QTextStream *)*puVar17,"failed to get MODEL_ID: ");
                  pQVar28 = (QString *)QString::number((int)&local_res8,(uint)uVar41);
                  QTextStream::operator<<(pQVar27,pQVar28);
                  QString::~QString((QString *)&local_res8);
                  if (local_1d0 != (undefined8 *)0x0) {
                    (**(code **)*local_1d0)(local_1d0,1);
                  }
                }
                uVar19 = FUN_1400e0e80((longlong)(*param_1)[9],(undefined4 *)(*param_1 + 6));
                if ((short)uVar19 != 0) {
                  lVar16 = FUN_1400e1f80();
                  puVar17 = FUN_140565240(lVar16,&local_1d0,3,
                                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                          ,0xa0);
                  pQVar27 = QTextStream::operator<<
                                      ((QTextStream *)*puVar17,"failed to get SBL version: ");
                  pQVar28 = (QString *)QString::number((int)&local_res8,(uint)uVar19 & 0xffff);
                  QTextStream::operator<<(pQVar27,pQVar28);
                  QString::~QString((QString *)&local_res8);
                  if (local_1d0 != (undefined8 *)0x0) {
                    (**(code **)*local_1d0)(local_1d0,1);
                  }
                }
                if (local_170 != (char *)0x0) {
                  pcVar35 = local_170;
                  if ((0xfff < (ulonglong)(local_160 - (longlong)local_170)) &&
                     (pcVar35 = *(char **)(local_170 + -8),
                     (char *)0x1f < local_170 + (-8 - (longlong)pcVar35))) {
                    // WARNING: Subroutine does not return
                    _invalid_parameter_noinfo_noreturn();
                  }
                  thunk_FUN_140e3676c(pcVar35);
                  local_170 = (char *)0x0;
                  uStack_168 = 0;
                  local_160 = 0;
                }
                if (uVar26 < 8) {
                  return;
                }
                pppppppppppwVar25 = local_1a8;
                if ((0xfff < uVar26 * 2 + 2) &&
                   (pppppppppppwVar25 = (wchar_t ***********)local_1a8[-1],
                   0x1f < (ulonglong)((longlong)local_1a8 + (-8 - (longlong)pppppppppppwVar25)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(pppppppppppwVar25);
                return;
              }
              if (DAT_143676a10 == (undefined8 *)0x0) {
                local_170 = (char *)&DAT_143676a68;
                uStack_168 = CONCAT71(uStack_168._1_7_,1);
                EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
                if (DAT_143676a10 == (undefined8 *)0x0) {
                  local_108 = (undefined8 *)FUN_140e361a4(0x58);
                  puVar17 = (undefined8 *)0x0;
                  if (local_108 != (undefined8 *)0x0) {
                    puVar17 = FUN_1405643d0(local_108);
                  }
                  DAT_143676a90 = 1;
                  DAT_143676a10 = puVar17;
                }
                LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
              }
              param_4 = 
              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp";
              puVar17 = FUN_140565240((longlong)DAT_143676a10,&local_1d0,3,
                                      "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                      ,0xa4);
              pQVar27 = QTextStream::operator<<((QTextStream *)*puVar17,"first connection failed: ")
              ;
              pQVar28 = (QString *)QString::number((int)local_1b0,uVar38);
              QTextStream::operator<<(pQVar27,pQVar28);
              QString::~QString(local_1b0);
              if (local_1d0 != (undefined8 *)0x0) {
                (**(code **)*local_1d0)(local_1d0,1);
              }
            }
            if (7 < local_1b8) {
              pppppppppppwVar25 = local_1c0;
              if ((0xfff < local_1b8 * 2 + 2) &&
                 (pppppppppppwVar25 = (wchar_t ***********)local_1c0[-1],
                 0x1f < (ulonglong)((longlong)local_1c0 + (-8 - (longlong)pppppppppppwVar25)))) {
LAB_1403c8cda:
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pppppppppppwVar25);
            }
          }
          uVar41 = uVar41 + 1;
          local_res18.spare = (void *)CONCAT62(local_res18.spare._2_6_,uVar41);
        } while (uVar41 < local_1c8[0]);
      }
      Sleep(500);
      if (*(char *)(**param_1 + 0xb) != '\0') {
        return;
      }
      ppppppppppwVar20 = (wchar_t **********)(*param_1)[0xc];
    }
  }
  return;
}


/* [VA: 0x1403c8d10 | MOBILeditForensic.exe.c:612917] */
void FUN_1403c8d10(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  uint uVar1;
  char *pcVar2;
  ulonglong uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  QString *pQVar7;
  QByteArray *pQVar8;
  QString local_res8 [8];
  undefined8 *local_res18;
  QByteArray local_res20 [8];
  undefined8 *local_28 [2];
  
  *(undefined1 *)param_1[1] = 0;
  uVar1 = *(uint *)(param_1[2] + 4);
  pcVar2 = QByteArray::data((QByteArray *)(param_1 + 2));
  uVar3 = FUN_1400e0b40(*(longlong **)(*param_1 + 0x48),pcVar2,uVar1,param_4);
  lVar4 = FUN_1400e1f80();
  if ((short)uVar3 == 0) {
    puVar5 = FUN_140565240(lVar4,local_28,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                           ,0xb8);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Loaded programmer: ");
    pQVar8 = (QByteArray *)QCryptographicHash::hash(local_res20,(int)param_1 + 0x10);
    pQVar8 = (QByteArray *)QByteArray::toHex(pQVar8);
    pQVar8 = (QByteArray *)QByteArray::toUpper(pQVar8);
    QTextStream::operator<<(pQVar6,pQVar8);
    QByteArray::~QByteArray((QByteArray *)local_res8);
    QByteArray::~QByteArray((QByteArray *)&local_res18);
    QByteArray::~QByteArray(local_res20);
    if (local_28[0] != (undefined8 *)0x0) {
      (**(code **)*local_28[0])(local_28[0],1);
    }
    *(undefined1 *)param_1[1] = 1;
  }
  else {
    puVar5 = FUN_140565240(lVar4,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                           ,0xb5);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"could not connect to edl device: ");
    pQVar7 = (QString *)QString::number((int)local_res8,(uint)uVar3 & 0xffff);
    QTextStream::operator<<(pQVar6,pQVar7);
    QString::~QString(local_res8);
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
      return;
    }
  }
  return;
}


/* [VA: 0x1403c8ea0 | MOBILeditForensic.exe.c:612973] */
void FUN_1403c8ea0(undefined8 param_1,void *param_2)

{
  longlong *plVar1;
  int iVar2;
  int *piVar3;
  longlong *plVar4;
  longlong lVar5;
  
  if (param_2 == (void *)0x0) {
    return;
  }
  FUN_1400ec880((longlong *)((longlong)param_2 + 0x50));
  piVar3 = *(int **)((longlong)param_2 + 0x40);
  if (*piVar3 != 0) {
    if (*piVar3 == -1) goto LAB_1403c8eee;
    LOCK();
    iVar2 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403c8eee;
  }
  FUN_14038af10((undefined8 *)((longlong)param_2 + 0x40),*(QArrayData **)((longlong)param_2 + 0x40))
  ;
LAB_1403c8eee:
  QString::~QString((QString *)((longlong)param_2 + 0x38));
  QString::~QString((QString *)((longlong)param_2 + 0x20));
  QString::~QString((QString *)((longlong)param_2 + 0x18));
  plVar4 = *(longlong **)((longlong)param_2 + 0x10);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar3 = (int *)((longlong)plVar4 + 0xc);
      iVar2 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  thunk_FUN_140e3676c(param_2);
  return;
}


/* [VA: 0x1403c8f5c | MOBILeditForensic.exe.c:613026] */
void FUN_1403c8f5c(longlong param_1,uint param_2)

{
  FUN_1403c8fa0((QObject *)(param_1 + -0x48),param_2);
  return;
}


/* [VA: 0x1403c8f70 | MOBILeditForensic.exe.c:613035] */
void * FUN_1403c8f70(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c8fa0 | MOBILeditForensic.exe.c:613046] */
QObject * FUN_1403c8fa0(QObject *param_1,uint param_2)

{
  void *pvVar1;
  
  pvVar1 = *(void **)(param_1 + 0xa0);
  if (pvVar1 != (void *)0x0) {
    FUN_1403c8ea0(param_1 + 0xa0,pvVar1);
  }
  FUN_1403b9060(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c8ff0 | MOBILeditForensic.exe.c:613064] */
undefined8 * FUN_1403c8ff0(longlong param_1,undefined8 *param_2)

{
  int *piVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = 0;
  param_2[3] = 0;
  if (*(longlong *)(param_1 + 0x18) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x18) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  param_2[2] = *(undefined8 *)(param_1 + 0x10);
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* [VA: 0x1403c9030 | MOBILeditForensic.exe.c:613086] */
undefined8 * FUN_1403c9030(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}


/* [VA: 0x1403c9050 | MOBILeditForensic.exe.c:613100] */
undefined8 * FUN_1403c9050(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = *(undefined8 *)(param_1 + 0x10);
  QByteArray::QByteArray((QByteArray *)(param_2 + 3),(QByteArray *)(param_1 + 0x18));
  return param_2;
}


/* [VA: 0x1403c9090 | MOBILeditForensic.exe.c:613112] */
void FUN_1403c9090(void *param_1,char param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)((longlong)param_1 + 0x18);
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
  if (param_2 == '\0') {
    return;
  }
  thunk_FUN_140e3676c(param_1);
  return;
}


/* [VA: 0x1403c9110 | MOBILeditForensic.exe.c:613149] */
void FUN_1403c9110(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403c9120 | MOBILeditForensic.exe.c:613161] */
void FUN_1403c9120(void *param_1,char param_2)

{
  QByteArray::~QByteArray((QByteArray *)((longlong)param_1 + 0x18));
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
  }
  return;
}


/* [VA: 0x1403c9160 | MOBILeditForensic.exe.c:613173] */
void FUN_1403c9160(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c916d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c9180 | MOBILeditForensic.exe.c:613187] */
void FUN_1403c9180(longlong param_1)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  if (plVar1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c9191. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c91a0 | MOBILeditForensic.exe.c:613204] */
void FUN_1403c91a0(longlong param_1,undefined8 *param_2,undefined8 param_3,char *param_4)

{
  FUN_1403c7ca0((wchar_t *******)(param_1 + 8),*param_2,param_3,param_4);
  return;
}


/* [VA: 0x1403c91b0 | MOBILeditForensic.exe.c:613213] */
void FUN_1403c91b0(longlong param_1,undefined8 param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *this;
  QString *pQVar4;
  undefined8 *local_res8;
  undefined8 local_res10;
  
  local_res10 = param_2;
  uVar1 = FUN_1400e1940(*(void **)(param_1 + 0x10));
  if ((short)uVar1 != 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                           ,0x159);
    this = QTextStream::operator<<((QTextStream *)*puVar3,"could not release token: ");
    pQVar4 = (QString *)QString::number((int)&local_res10,(uint)uVar1 & 0xffff);
    QTextStream::operator<<(this,pQVar4);
    QString::~QString((QString *)&local_res10);
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
  }
  return;
}


/* [VA: 0x1403c9260 | MOBILeditForensic.exe.c:613244] */
void FUN_1403c9260(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  FUN_1403c8d10((longlong *)(param_1 + 8),*param_2,param_3,param_4);
  return;
}


/* [VA: 0x1403c9270 | MOBILeditForensic.exe.c:613253] */
longlong FUN_1403c9270(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403c9280 | MOBILeditForensic.exe.c:613261] */
longlong FUN_1403c9280(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403c9290 | MOBILeditForensic.exe.c:613269] */
longlong FUN_1403c9290(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403c92a0 | MOBILeditForensic.exe.c:613277] */
undefined8 * FUN_1403c92a0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = 0;
  param_2[3] = 0;
  param_2[2] = *(undefined8 *)(param_1 + 0x10);
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  return param_2;
}


/* [VA: 0x1403c92e0 | MOBILeditForensic.exe.c:613293] */
undefined8 * FUN_1403c92e0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}


/* [VA: 0x1403c9300 | MOBILeditForensic.exe.c:613307] */
undefined8 * FUN_1403c9300(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = *(undefined8 *)(param_1 + 0x10);
  QByteArray::QByteArray((QByteArray *)(param_2 + 3),(QByteArray *)(param_1 + 0x18));
  return param_2;
}


/* [VA: 0x1403c9340 | MOBILeditForensic.exe.c:613319] */
TypeDescriptor * FUN_1403c9340(void)

{
  return &`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CEdlSource::CEdlSourcePrivate::findEdlPhone(qutils::CNonNullPtr<>)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403c9350 | MOBILeditForensic.exe.c:613328] */
TypeDescriptor * FUN_1403c9350(void)

{
  return &`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CEdlSource::CEdlSourcePrivate::finishDownload(void*___ptr64)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403c9360 | MOBILeditForensic.exe.c:613337] */
TypeDescriptor * FUN_1403c9360(void)

{
  return &`public:_class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::CEdlSource::CEdlSourcePrivate::loadProgrammer(bool&___ptr64,QByteArray_const&___ptr64)___ptr64'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403c9370 | MOBILeditForensic.exe.c:613346] */
undefined8 *
FUN_1403c9370(undefined8 *param_1,QString *param_2,QString *param_3,QListData *param_4,
             undefined8 *param_5)

{
  uint *puVar1;
  int *piVar2;
  longlong *plVar3;
  uint uVar4;
  int iVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 uVar8;
  QObject *pQVar9;
  QObject *pQVar10;
  undefined8 *puVar11;
  QString *pQVar12;
  QListData *pQVar13;
  undefined8 local_38;
  longlong *plStack_30;
  
  pQVar10 = (QObject *)0x0;
  pQVar12 = param_3;
  pQVar13 = param_4;
  lVar6 = FUN_140128a30();
  plVar7 = FUN_14053c880(lVar6,&local_38);
  puVar11 = (undefined8 *)&DAT_0000001b;
  uVar8 = FUN_140541250(plVar7,0x1b);
  plVar7 = plStack_30;
  if (plStack_30 != (longlong *)0x0) {
    LOCK();
    puVar1 = (uint *)(plStack_30 + 1);
    uVar4 = *puVar1;
    puVar11 = (undefined8 *)(ulonglong)uVar4;
    *puVar1 = *puVar1 - 1;
    UNLOCK();
    if (uVar4 == 1) {
      puVar11 = (undefined8 *)*plStack_30;
      (*(code *)*puVar11)(plStack_30);
      LOCK();
      piVar2 = (int *)((longlong)plVar7 + 0xc);
      iVar5 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar7 + 8))(plVar7);
      }
    }
  }
  if ((char)uVar8 == '\0') {
    FUN_1403ca4b0(param_1,puVar11,pQVar12,pQVar13);
    plVar7 = (longlong *)param_5[1];
  }
  else {
    pQVar9 = (QObject *)FUN_140e361a4(0xa8);
    if (pQVar9 != (QObject *)0x0) {
      if (param_5[1] != 0) {
        LOCK();
        piVar2 = (int *)(param_5[1] + 8);
        *piVar2 = *piVar2 + 1;
        UNLOCK();
      }
      local_38 = *param_5;
      plStack_30 = (longlong *)param_5[1];
      pQVar10 = FUN_1403c7740(pQVar9,param_2,param_3,param_4,&local_38);
    }
    FUN_1403c7620(param_1,(longlong *)pQVar10);
    plVar7 = (longlong *)param_5[1];
  }
  if (plVar7 != (longlong *)0x0) {
    LOCK();
    plVar3 = plVar7 + 1;
    lVar6 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar7)(plVar7);
      LOCK();
      piVar2 = (int *)((longlong)plVar7 + 0xc);
      iVar5 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar7 + 8))(plVar7);
      }
    }
  }
  return param_1;
}


/* [VA: 0x1403c94d0 | MOBILeditForensic.exe.c:613438] */
void FUN_1403c94d0(longlong param_1)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  QString *pQVar5;
  QString local_res8 [8];
  undefined8 *local_res10;
  
  uVar1 = FUN_1400e0c50(*(longlong *)(*(longlong *)(param_1 + 0xa0) + 0x48));
  if ((short)uVar1 != 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                           ,0xf7);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"could not reset the edl device: ");
    pQVar5 = (QString *)QString::number((int)local_res8,(uint)uVar1 & 0xffff);
    QTextStream::operator<<(pQVar4,pQVar5);
    QString::~QString(local_res8);
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
  }
  uVar1 = FUN_1400e0bd0(*(undefined8 **)(*(longlong *)(param_1 + 0xa0) + 0x48));
  if ((short)uVar1 != 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                           ,0xfc);
    pQVar4 = QTextStream::operator<<
                       ((QTextStream *)*puVar3,"could not connection to the edl device: ");
    pQVar5 = (QString *)QString::number((int)local_res8,(uint)uVar1 & 0xffff);
    QTextStream::operator<<(pQVar4,pQVar5);
    QString::~QString(local_res8);
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
  }
  return;
}


/* [VA: 0x1403c9620 | MOBILeditForensic.exe.c:613483] */
undefined8 * FUN_1403c9620(undefined8 param_1,undefined8 *param_2,undefined8 *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined **local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined8 local_30;
  undefined ***local_10;
  
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_38 = *param_3;
  local_30 = param_3[1];
  local_48 = std::_Func_impl_no_alloc<>::vftable;
  local_10 = &local_48;
  local_40 = param_1;
  FUN_140107620(param_2,(longlong *)&local_48);
  if (local_10 != (undefined ***)0x0) {
    (*(code *)(*local_10)[4])
              (local_10,CONCAT71((int7)((ulonglong)&local_48 >> 8),local_10 != &local_48));
    local_10 = (undefined ***)0x0;
  }
  plVar4 = (longlong *)param_3[1];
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
  return param_2;
}


/* [VA: 0x1403c9710 | MOBILeditForensic.exe.c:613538] */
undefined8 * FUN_1403c9710(undefined8 param_1,undefined8 *param_2,undefined8 param_3)

{
  undefined **local_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined ***local_18;
  
  local_50 = std::_Func_impl_no_alloc<>::vftable;
  local_18 = &local_50;
  local_48 = param_1;
  uStack_40 = param_3;
  FUN_140107620(param_2,(longlong *)&local_50);
  if (local_18 != (undefined ***)0x0) {
    (*(code *)(*local_18)[4])
              (local_18,CONCAT71((int7)((ulonglong)&local_50 >> 8),local_18 != &local_50));
  }
  return param_2;
}


/* [VA: 0x1403c9780 | MOBILeditForensic.exe.c:613560] */
ulonglong FUN_1403c9780(longlong param_1,QString *param_2,longlong *param_3)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  char cVar5;
  void *pvVar6;
  longlong lVar7;
  longlong *plVar8;
  undefined8 uVar9;
  ulonglong extraout_RAX;
  ulonglong uVar10;
  QObject *pQVar11;
  undefined8 *puVar12;
  QTextStream *pQVar13;
  QString *pQVar14;
  void *pvVar15;
  undefined2 *puVar16;
  QObject *pQVar17;
  bool bVar18;
  ushort local_res20 [4];
  QObject *local_158;
  QTypedArrayData<> *local_150;
  QObject *local_148;
  QObject *pQStack_140;
  QObject *local_138;
  QObject *local_130;
  QObject *local_128;
  QObject *local_118;
  QObject *pQStack_110;
  undefined2 local_108;
  undefined6 uStack_106;
  undefined8 local_f8;
  ulonglong uStack_f0;
  longlong local_e8;
  undefined **local_e0;
  QObject *local_d8;
  QObject *pQStack_d0;
  undefined ***local_a8;
  undefined **local_a0;
  QObject *local_98;
  QObject *pQStack_90;
  undefined ***local_68;
  QUuid local_60 [16];
  undefined4 local_50 [6];
  
  local_130 = (QObject *)((ulonglong)local_130 & 0xffffffff00000000);
  lVar7 = FUN_140128a30();
  plVar8 = FUN_14053c880(lVar7,&local_148);
  uVar9 = FUN_140541250(plVar8,0x1b);
  pQVar11 = pQStack_140;
  if (pQStack_140 != (QObject *)0x0) {
    LOCK();
    pQVar17 = pQStack_140 + 8;
    iVar3 = *(int *)pQVar17;
    *(int *)pQVar17 = *(int *)pQVar17 + -1;
    UNLOCK();
    if (iVar3 == 1) {
      (*(code *)**(undefined8 **)pQStack_140)(pQStack_140);
      LOCK();
      pQVar17 = pQVar11 + 0xc;
      iVar3 = *(int *)pQVar17;
      *(int *)pQVar17 = *(int *)pQVar17 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*(longlong *)pQVar11 + 8))(pQVar11);
      }
    }
  }
  if ((char)uVar9 == '\0') {
    QString::~QString(param_2);
    plVar8 = (longlong *)param_3[1];
    uVar10 = extraout_RAX;
    if (plVar8 != (longlong *)0x0) {
      LOCK();
      puVar1 = (uint *)(plVar8 + 1);
      uVar4 = *puVar1;
      uVar10 = (ulonglong)uVar4;
      *puVar1 = *puVar1 - 1;
      UNLOCK();
      if (uVar4 == 1) {
        uVar10 = (**(code **)*plVar8)(plVar8);
        LOCK();
        piVar2 = (int *)((longlong)plVar8 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          uVar10 = (**(code **)(*plVar8 + 8))(plVar8);
        }
      }
    }
    goto LAB_1403c9df5;
  }
  QUuid::QUuid((QUuid *)&local_118);
  if (*param_3 != 0) {
    pQVar11 = (QObject *)FUN_140e361a4(0xa8);
    bVar18 = pQVar11 == (QObject *)0x0;
    if (bVar18) {
      pQVar11 = (QObject *)0x0;
    }
    else {
      local_148 = pQVar11;
      QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce8400,(char *)&local_150,"Creating physical...",
                      0x41906ef0);
      local_130._0_4_ = 5;
      QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce8400,(char *)&local_158,"Creating physical...",
                      0x41906ef0);
      local_130 = (QObject *)CONCAT44(local_130._4_4_,0xf);
      puVar12 = (undefined8 *)QUuid::QUuid(local_60);
      QObject::QObject(pQVar11,(QObject *)0x0);
      *(undefined ***)pQVar11 = qutils::CServantTask::vftable;
      QUuid::createUuid();
      uVar9 = puVar12[1];
      *(undefined8 *)(pQVar11 + 0x20) = *puVar12;
      *(undefined8 *)(pQVar11 + 0x28) = uVar9;
      *(undefined4 *)(pQVar11 + 0x30) = 1;
      *(undefined4 *)(pQVar11 + 0x34) = 0x32;
      *(undefined8 *)(pQVar11 + 0x38) = 2;
      *(undefined8 *)(pQVar11 + 0x40) = 0;
      *(undefined4 *)(pQVar11 + 0x48) = 0x1000000;
      *(undefined2 *)(pQVar11 + 0x4c) = 0;
      QColor::QColor((QColor *)(pQVar11 + 0x50),2);
      *(undefined8 *)(pQVar11 + 0x60) = 0;
      *(undefined8 *)(pQVar11 + 0x68) = 0;
      *(undefined8 *)(pQVar11 + 0x70) = 0xbff0000000000000;
      *(undefined8 *)(pQVar11 + 0x78) = 0xbff0000000000000;
      QString::QString((QString *)(pQVar11 + 0x80));
      QString::QString((QString *)(pQVar11 + 0x88),(QString *)&local_158);
      QString::QString((QString *)(pQVar11 + 0x90),(QString *)&local_150);
      QString::QString((QString *)(pQVar11 + 0x98));
      QMutex::QMutex((QMutex *)(pQVar11 + 0xa0));
      LOCK();
      pQVar11[0x48] = (QObject)0x1;
      UNLOCK();
    }
    local_148 = pQVar11;
    local_148 = (QObject *)FUN_140e361a4(0x18);
    if (local_148 == (QObject *)0x0) {
      pQVar17 = (QObject *)0x0;
    }
    else {
      *(longlong *)local_148 = 0;
      *(longlong *)(local_148 + 8) = 0;
      *(undefined4 *)(local_148 + 8) = 1;
      *(undefined4 *)(local_148 + 0xc) = 1;
      *(undefined ***)local_148 = std::_Ref_count<>::vftable;
      *(QObject **)(local_148 + 0x10) = pQVar11;
      pQVar17 = local_148;
    }
    local_130 = pQVar11;
    local_128 = pQVar17;
    if (!bVar18) {
      QString::~QString((QString *)&local_158);
      QString::~QString((QString *)&local_150);
    }
    lVar7 = *param_3;
    if (pQVar17 != (QObject *)0x0) {
      LOCK();
      *(int *)(pQVar17 + 8) = *(int *)(pQVar17 + 8) + 1;
      UNLOCK();
    }
    local_148 = pQVar11;
    pQStack_140 = pQVar17;
    plVar8 = (longlong *)FUN_1405936c0(lVar7,local_50,(longlong *)&local_148,'\x01');
    local_118 = (QObject *)*plVar8;
    pQStack_110 = (QObject *)plVar8[1];
    if (pQVar17 != (QObject *)0x0) {
      LOCK();
      pQVar11 = pQVar17 + 8;
      iVar3 = *(int *)pQVar11;
      *(int *)pQVar11 = *(int *)pQVar11 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (*(code *)**(undefined8 **)pQVar17)(pQVar17);
        LOCK();
        pQVar11 = pQVar17 + 0xc;
        iVar3 = *(int *)pQVar11;
        *(int *)pQVar11 = *(int *)pQVar11 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*(longlong *)pQVar17 + 8))(pQVar17);
        }
      }
    }
  }
  uVar9 = FUN_1400e11e0(*(longlong *)(*(longlong *)(param_1 + 0xa0) + 0x48));
  if ((short)uVar9 == 0) {
    local_e8 = 0;
    uVar9 = FUN_1400e1230(*(longlong *)(*(longlong *)(param_1 + 0xa0) + 0x48),&local_e8);
    if ((short)uVar9 == 0) {
      if (*param_3 != 0) {
        local_148 = local_118;
        pQStack_140 = pQStack_110;
        FUN_1405944f0(*param_3,(QUuid *)&local_148,0,local_e8);
      }
      QString::toStdWString(param_2);
      puVar16 = &local_108;
      if (7 < uStack_f0) {
        puVar16 = (undefined2 *)CONCAT62(uStack_106,local_108);
      }
      uVar9 = FUN_1400e1590(*(longlong *)(*(longlong *)(param_1 + 0xa0) + 0x48),puVar16,
                            (longlong *)&local_138);
      if ((short)uVar9 == 0) {
        local_res20[0] = 0;
        cVar5 = *(char *)(param_1 + 0x58);
        while (cVar5 == '\0') {
          local_150 = (QTypedArrayData<> *)0x0;
          uVar9 = FUN_1400e18b0((longlong *)local_138,&local_150);
          if ((short)uVar9 != 0) {
            lVar7 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar7,&local_130,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                    ,0x13d);
            pQVar13 = QTextStream::operator<<((QTextStream *)*puVar12,"could not get progress: ");
            pQVar14 = (QString *)QString::number((int)&local_158,(uint)uVar9 & 0xffff);
            QTextStream::operator<<(pQVar13,pQVar14);
            QString::~QString((QString *)&local_158);
            local_158 = local_130;
LAB_1403ca1ea:
            if (local_158 != (QObject *)0x0) {
              (*(code *)**(undefined8 **)local_158)(local_158,1);
            }
            local_148 = *(QObject **)(param_1 + 0xa0);
            pQStack_140 = local_138;
            local_e0 = std::_Func_impl_no_alloc<>::vftable;
            pQStack_d0 = local_138;
            local_a8 = &local_e0;
            local_d8 = local_148;
            FUN_140107620(&local_148,(longlong *)&local_e0);
            if (local_a8 != (undefined ***)0x0) {
              (*(code *)(*local_a8)[4])
                        (local_a8,CONCAT71((int7)((ulonglong)&local_e0 >> 8),local_a8 != &local_e0))
              ;
            }
            FUN_1401191c0((longlong *)local_148);
            pQVar11 = pQStack_140;
            if (pQStack_140 != (QObject *)0x0) {
              LOCK();
              pQVar17 = pQStack_140 + 8;
              iVar3 = *(int *)pQVar17;
              *(int *)pQVar17 = *(int *)pQVar17 + -1;
              UNLOCK();
              if (iVar3 == 1) {
                (*(code *)**(undefined8 **)pQStack_140)(pQStack_140);
                LOCK();
                pQVar17 = pQVar11 + 0xc;
                iVar3 = *(int *)pQVar17;
                *(int *)pQVar17 = *(int *)pQVar17 + -1;
                UNLOCK();
                if (iVar3 == 1) {
                  (**(code **)(*(longlong *)pQVar11 + 8))(pQVar11);
                }
              }
            }
            bVar18 = local_res20[0] == 2;
            if (7 < uStack_f0) {
              pvVar6 = (void *)CONCAT62(uStack_106,local_108);
              pvVar15 = pvVar6;
              if ((0xfff < uStack_f0 * 2 + 2) &&
                 (pvVar15 = *(void **)((longlong)pvVar6 + -8),
                 0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar15))))
              goto LAB_1403ca2d2;
              thunk_FUN_140e3676c(pvVar15);
            }
            local_f8 = 0;
            uStack_f0 = 7;
            local_108 = 0;
            QString::~QString(param_2);
            FUN_140103bf0((longlong)param_3);
            return (ulonglong)bVar18;
          }
          if (*param_3 != 0) {
            local_148 = local_118;
            pQStack_140 = pQStack_110;
            FUN_1405942f0(*param_3,(QUuid *)&local_148,local_150);
          }
          uVar9 = FUN_1400e17f0((longlong)local_138,local_res20);
          if ((short)uVar9 == 0) {
            if (local_res20[0] != 0) {
              lVar7 = FUN_1400e1f80();
              puVar12 = FUN_140565240(lVar7,&local_158,4,
                                      "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                      ,0x14a);
              pQVar13 = QTextStream::operator<<
                                  ((QTextStream *)*puVar12,"edl finished with status: ");
              QTextStream::operator<<(pQVar13,local_res20[0]);
              goto LAB_1403ca1ea;
            }
            Sleep(500);
          }
          else {
            lVar7 = FUN_1400e1f80();
            puVar12 = FUN_140565240(lVar7,&local_130,2,
                                    "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                    ,0x146);
            pQVar13 = QTextStream::operator<<
                                ((QTextStream *)*puVar12,"could not get download status: ");
            pQVar14 = (QString *)QString::number((int)&local_158,(uint)uVar9 & 0xffff);
            QTextStream::operator<<(pQVar13,pQVar14);
            QString::~QString((QString *)&local_158);
            if (local_130 != (QObject *)0x0) {
              (*(code *)**(undefined8 **)local_130)(local_130,1);
            }
          }
          cVar5 = *(char *)(param_1 + 0x58);
        }
        uVar9 = FUN_1400e18e0((undefined8 *)local_138);
        if ((short)uVar9 != 0) {
          lVar7 = FUN_1400e1f80();
          puVar12 = FUN_140565240(lVar7,&local_130,2,
                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                  ,0x131);
          pQVar13 = QTextStream::operator<<((QTextStream *)*puVar12,"download abort failed: ");
          pQVar14 = (QString *)QString::number((int)&local_158,(uint)uVar9 & 0xffff);
          QTextStream::operator<<(pQVar13,pQVar14);
          QString::~QString((QString *)&local_158);
          if (local_130 != (QObject *)0x0) {
            (*(code *)**(undefined8 **)local_130)(local_130,1);
          }
        }
        local_148 = *(QObject **)(param_1 + 0xa0);
        pQStack_140 = local_138;
        local_a0 = std::_Func_impl_no_alloc<>::vftable;
        pQStack_90 = local_138;
        local_68 = &local_a0;
        local_98 = local_148;
        FUN_140107620(&local_148,(longlong *)&local_a0);
        if (local_68 != (undefined ***)0x0) {
          (*(code *)(*local_68)[4])
                    (local_68,CONCAT71((int7)((ulonglong)&local_a0 >> 8),local_68 != &local_a0));
        }
        FUN_1401191c0((longlong *)local_148);
        pQVar11 = pQStack_140;
        if (pQStack_140 != (QObject *)0x0) {
          LOCK();
          pQVar17 = pQStack_140 + 8;
          iVar3 = *(int *)pQVar17;
          *(int *)pQVar17 = *(int *)pQVar17 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (*(code *)**(undefined8 **)pQStack_140)(pQStack_140);
            LOCK();
            pQVar17 = pQVar11 + 0xc;
            iVar3 = *(int *)pQVar17;
            *(int *)pQVar17 = *(int *)pQVar17 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*(longlong *)pQVar11 + 8))(pQVar11);
            }
          }
        }
        lVar7 = FUN_1400e1f80();
        puVar12 = FUN_140565240(lVar7,&local_158,4,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                ,0x135);
        QTextStream::operator<<((QTextStream *)*puVar12,"edl was canceled");
        if (local_158 != (QObject *)0x0) {
          (*(code *)**(undefined8 **)local_158)();
        }
        lVar7 = *param_3;
        if (lVar7 != 0) {
          local_158 = (QObject *)QString::fromAscii_helper((char *)&PTR_143021428,0);
          FUN_140595050(lVar7,(QUuid *)&local_118,(QString *)&local_158);
          QString::~QString((QString *)&local_158);
        }
        if (7 < uStack_f0) {
          pvVar6 = (void *)CONCAT62(uStack_106,local_108);
          pvVar15 = pvVar6;
          if ((0xfff < uStack_f0 * 2 + 2) &&
             (pvVar15 = *(void **)((longlong)pvVar6 + -8),
             0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          goto LAB_1403c9dcc;
        }
      }
      else {
        lVar7 = FUN_1400e1f80();
        puVar12 = FUN_140565240(lVar7,&local_158,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                                ,0x127);
        pQVar13 = QTextStream::operator<<
                            ((QTextStream *)*puVar12,"could not start download of edl: ");
        pQVar14 = (QString *)QString::number((int)&local_150,(uint)uVar9 & 0xffff);
        QTextStream::operator<<(pQVar13,pQVar14);
        QString::~QString((QString *)&local_150);
        if (local_158 != (QObject *)0x0) {
          (*(code *)**(undefined8 **)local_158)();
        }
        lVar7 = *param_3;
        if (lVar7 != 0) {
          local_150 = QString::fromAscii_helper((char *)&PTR_143021428,0);
          FUN_140595050(lVar7,(QUuid *)&local_118,(QString *)&local_150);
          QString::~QString((QString *)&local_150);
        }
        if (7 < uStack_f0) {
          pvVar6 = (void *)CONCAT62(uStack_106,local_108);
          pvVar15 = pvVar6;
          if ((0xfff < uStack_f0 * 2 + 2) &&
             (pvVar15 = *(void **)((longlong)pvVar6 + -8),
             0x1f < (ulonglong)
                    ((longlong)pvVar6 + (-8 - (longlong)*(void **)((longlong)pvVar6 + -8))))) {
LAB_1403ca2d2:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
LAB_1403c9dcc:
          thunk_FUN_140e3676c(pvVar15);
        }
      }
      local_108 = 0;
      local_f8 = 0;
      uStack_f0 = 7;
    }
    else {
      lVar7 = FUN_1400e1f80();
      puVar12 = FUN_140565240(lVar7,&local_158,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                              ,0x11b);
      pQVar13 = QTextStream::operator<<
                          ((QTextStream *)*puVar12,"could not get dump size from edl: ");
      pQVar14 = (QString *)QString::number((int)&local_150,(uint)uVar9 & 0xffff);
      QTextStream::operator<<(pQVar13,pQVar14);
      QString::~QString((QString *)&local_150);
      if (local_158 != (QObject *)0x0) {
        (*(code *)**(undefined8 **)local_158)();
      }
      lVar7 = *param_3;
      if (lVar7 != 0) {
        local_150 = QString::fromAscii_helper((char *)&PTR_143021428,0);
        FUN_140595050(lVar7,(QUuid *)&local_118,(QString *)&local_150);
        QString::~QString((QString *)&local_150);
      }
    }
  }
  else {
    lVar7 = FUN_1400e1f80();
    puVar12 = FUN_140565240(lVar7,&local_158,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\EdlSource.cpp"
                            ,0x113);
    pQVar13 = QTextStream::operator<<((QTextStream *)*puVar12,"could not get dump info from edl: ");
    pQVar14 = (QString *)QString::number((int)&local_150,(uint)uVar9 & 0xffff);
    QTextStream::operator<<(pQVar13,pQVar14);
    QString::~QString((QString *)&local_150);
    if (local_158 != (QObject *)0x0) {
      (*(code *)**(undefined8 **)local_158)();
    }
    lVar7 = *param_3;
    if (lVar7 != 0) {
      local_150 = QString::fromAscii_helper((char *)&PTR_143021428,0);
      FUN_140595050(lVar7,(QUuid *)&local_118,(QString *)&local_150);
      QString::~QString((QString *)&local_150);
    }
  }
  QString::~QString(param_2);
  uVar10 = FUN_140103bf0((longlong)param_3);
LAB_1403c9df5:
  return uVar10 & 0xffffffffffffff00;
}


/* [VA: 0x140406690 | MOBILeditForensic.exe.c:658682] */
undefined1 FUN_140406690(QObject *param_1,undefined8 param_2)

{
  undefined8 local_res10;
  undefined1 local_res18 [16];
  undefined1 *local_18;
  undefined8 *local_10;
  
  local_18 = local_res18;
  local_res18[0] = 0;
  local_10 = &local_res10;
  local_res10 = param_2;
  QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8730,1,&local_18);
  return local_res18[0];
}


/* [VA: 0x1404066e0 | MOBILeditForensic.exe.c:658700] */
QByteArray *
FUN_1404066e0(QObject *param_1,QByteArray *param_2,undefined4 param_3,undefined8 param_4)

{
  undefined4 local_res18 [2];
  QByteArray *local_20;
  undefined4 *local_18;
  undefined8 local_10;
  
  local_res18[0] = param_3;
  QByteArray::QByteArray(param_2);
  local_18 = local_res18;
  local_20 = param_2;
  local_10 = param_4;
  QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8730,4,&local_20);
  return param_2;
}


/* [VA: 0x140406760 | MOBILeditForensic.exe.c:658720] */
void FUN_140406760(QObject *param_1)

{
                    // WARNING: Could not recover jumptable at 0x000140406770. Too many branches
                    // WARNING: Treating indirect jump as call
  QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8730,2,(void **)0x0);
  return;
}


/* [VA: 0x140406780 | MOBILeditForensic.exe.c:658731] */
undefined1 FUN_140406780(QObject *param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4)

{
  undefined8 local_res10;
  undefined8 local_res18;
  undefined4 local_res20 [2];
  undefined1 local_38 [8];
  undefined1 *local_30;
  undefined8 *local_28;
  undefined8 *local_20;
  undefined4 *local_18;
  
  local_30 = local_38;
  local_38[0] = 0;
  local_28 = &local_res10;
  local_20 = &local_res18;
  local_18 = local_res20;
  local_res10 = param_2;
  local_res18 = param_3;
  local_res20[0] = param_4;
  QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8730,3,&local_30);
  return local_38[0];
}


/* [VA: 0x1404067e0 | MOBILeditForensic.exe.c:658757] */
QMetaObject * FUN_1404067e0(longlong param_1)

{
  QMetaObject *pQVar1;
  
  if (*(longlong *)(*(QObjectData **)(param_1 + 8) + 0x28) != 0) {
                    // WARNING: Could not recover jumptable at 0x0001404067eb. Too many branches
                    // WARNING: Treating indirect jump as call
    pQVar1 = QObjectData::dynamicMetaObject(*(QObjectData **)(param_1 + 8));
    return pQVar1;
  }
  return (QMetaObject *)&DAT_1434e8700;
}


/* [VA: 0x140406800 | MOBILeditForensic.exe.c:658773] */
QMetaObject * FUN_140406800(longlong param_1)

{
  QMetaObject *pQVar1;
  
  if (*(longlong *)(*(QObjectData **)(param_1 + 8) + 0x28) != 0) {
                    // WARNING: Could not recover jumptable at 0x00014040680b. Too many branches
                    // WARNING: Treating indirect jump as call
    pQVar1 = QObjectData::dynamicMetaObject(*(QObjectData **)(param_1 + 8));
    return pQVar1;
  }
  return (QMetaObject *)&DAT_1434e8730;
}


/* [VA: 0x140406820 | MOBILeditForensic.exe.c:658789] */
void FUN_140406820(QObject *param_1,undefined8 param_2)

{
  void *local_18;
  undefined8 local_10;
  
  local_18 = (void *)0x0;
  local_10 = param_2;
  QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8700,0,&local_18);
  return;
}


/* [VA: 0x140406850 | MOBILeditForensic.exe.c:658803] */
void FUN_140406850(QObject *param_1,undefined8 param_2)

{
  void *local_18;
  undefined8 local_10;
  
  local_18 = (void *)0x0;
  local_10 = param_2;
  QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8700,1,&local_18);
  return;
}


/* [VA: 0x140406880 | MOBILeditForensic.exe.c:658817] */
int FUN_140406880(QObject *param_1,Call param_2,int param_3,TypeDescriptor *param_4)

{
  int iVar1;
  
  iVar1 = QObject::qt_metacall(param_1,param_2,param_3,&param_4->pVFTable);
  if (-1 < iVar1) {
    if (param_2 == 0) {
      if (iVar1 < 3) {
        FUN_140406a80(param_1,0,iVar1,param_4);
      }
    }
    else {
      if (param_2 != 0xc) {
        return iVar1;
      }
      if (iVar1 < 3) {
        *(undefined4 *)param_4->pVFTable = 0xffffffff;
      }
    }
    iVar1 = iVar1 + -3;
  }
  return iVar1;
}


/* [VA: 0x1404068f0 | MOBILeditForensic.exe.c:658844] */
uint FUN_1404068f0(QObject *param_1,Call param_2,int param_3,void **param_4)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = QObject::qt_metacall(param_1,param_2,param_3,param_4);
  if ((int)uVar1 < 0) {
    return uVar1;
  }
  if (param_2 == 0) {
    if (0xb < (int)uVar1) goto LAB_14040693e;
    iVar2 = 0;
  }
  else {
    if (param_2 != 0xc) {
      return uVar1;
    }
    if (0xb < (int)uVar1) goto LAB_14040693e;
    iVar2 = 0xc;
  }
  FUN_140406b80(param_1,iVar2,uVar1,(longlong *)param_4);
LAB_14040693e:
  return uVar1 - 0xc;
}


/* [VA: 0x140406960 | MOBILeditForensic.exe.c:658872] */
QObject * FUN_140406960(QObject *param_1,char *param_2)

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
    cVar2 = pcVar4[(longlong)s_qunlocking__mtk__CMtkManager_1434e8328 - (longlong)param_2];
    if (cVar1 != cVar2) break;
    pcVar4 = pcVar4 + 1;
  } while (cVar2 != '\0');
  if (cVar1 == cVar2) {
    return param_1;
  }
  iVar3 = strcmp(param_2,"qutils::CSingleton<CMtkManager>");
  if (iVar3 == 0) {
    pQVar5 = param_1 + 0x10;
    if (param_1 == (QObject *)0x0) {
      pQVar5 = (QObject *)0x0;
    }
    return pQVar5;
  }
  iVar3 = strcmp(param_2,"QAbstractNativeEventFilter");
  if (iVar3 == 0) {
    pQVar5 = param_1 + 0x18;
    if (param_1 == (QObject *)0x0) {
      pQVar5 = (QObject *)0x0;
    }
    return pQVar5;
  }
                    // WARNING: Could not recover jumptable at 0x000140406a1b. Too many branches
                    // WARNING: Treating indirect jump as call
  pQVar5 = QObject::qt_metacast(param_1,param_2);
  return pQVar5;
}


/* [VA: 0x140406a30 | MOBILeditForensic.exe.c:658918] */
QObject * FUN_140406a30(QObject *param_1,char *param_2)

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
    cVar2 = pcVar3[(longlong)s_qunlocking__CMtkSource__CMtkSour_1434e85a8 - (longlong)param_2];
    if (cVar1 != cVar2) break;
    pcVar3 = pcVar3 + 1;
  } while (cVar2 != '\0');
  if (cVar1 == cVar2) {
    return param_1;
  }
                    // WARNING: Could not recover jumptable at 0x000140406a71. Too many branches
                    // WARNING: Treating indirect jump as call
  pQVar4 = QObject::qt_metacast(param_1,param_2);
  return pQVar4;
}


/* [VA: 0x140406a80 | MOBILeditForensic.exe.c:658947] */
void FUN_140406a80(QObject *param_1,int param_2,int param_3,TypeDescriptor *param_4)

{
  longlong *plVar1;
  QString *pQVar2;
  uint uVar3;
  void *local_18;
  void *local_10;
  TypeDescriptor *pTVar4;
  
  if (param_2 == 0) {
    if (param_3 == 0) {
      local_10 = param_4->spare;
      local_18 = (void *)0x0;
      QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8700,0,&local_18);
      return;
    }
    uVar3 = param_3 - 1;
    pTVar4 = (TypeDescriptor *)(ulonglong)uVar3;
    if (uVar3 == 0) {
      local_10 = param_4->spare;
      local_18 = (void *)0x0;
      QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8700,1,&local_18);
      return;
    }
    if (uVar3 == 1) {
      pQVar2 = (QString *)QString::QString((QString *)&local_18,param_4->spare);
      FUN_1403b5980((longlong)param_1,pQVar2,pTVar4,param_4);
      return;
    }
  }
  else if (param_2 == 10) {
    plVar1 = param_4->spare;
    if (((code *)*plVar1 == FUN_140406820) && ((int)plVar1[1] == 0)) {
      *(undefined4 *)param_4->pVFTable = 0;
      return;
    }
    if (((code *)*plVar1 == FUN_140406850) && ((int)plVar1[1] == 0)) {
      *(undefined4 *)param_4->pVFTable = 1;
    }
  }
  return;
}


/* [VA: 0x140406b80 | MOBILeditForensic.exe.c:658993] */
void FUN_140406b80(QObject *param_1,int param_2,uint param_3,longlong *param_4)

{
  undefined4 *puVar1;
  code *pcVar2;
  undefined1 uVar3;
  int iVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  QByteArray local_18 [16];
  
  if (param_2 == 0) {
    if (param_3 < 0xc) {
      switch(param_3) {
      case 0:
                    // WARNING: Could not recover jumptable at 0x000140406bc4. Too many branches
                    // WARNING: Treating indirect jump as call
        QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8730,0,(void **)0x0);
        return;
      case 1:
        uVar3 = FUN_140406690(param_1,*(undefined8 *)param_4[1]);
        if ((undefined1 *)*param_4 != (undefined1 *)0x0) {
          *(undefined1 *)*param_4 = uVar3;
          return;
        }
        break;
      case 2:
                    // WARNING: Could not recover jumptable at 0x000140406c00. Too many branches
                    // WARNING: Treating indirect jump as call
        QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8730,2,(void **)0x0);
        return;
      case 3:
        uVar3 = FUN_140406780(param_1,*(undefined8 *)param_4[1],*(undefined8 *)param_4[2],
                              *(undefined4 *)param_4[3]);
        if ((undefined1 *)*param_4 != (undefined1 *)0x0) {
          *(undefined1 *)*param_4 = uVar3;
          return;
        }
        break;
      case 4:
        FUN_1404066e0(param_1,local_18,*(undefined4 *)param_4[1],param_4[2]);
        if ((QByteArray *)*param_4 != (QByteArray *)0x0) {
          QByteArray::operator=((QByteArray *)*param_4,local_18);
        }
        QByteArray::~QByteArray(local_18);
        return;
      case 5:
        FUN_1403b67d0(param_1,(QString *)param_4[1]);
        return;
      case 6:
        FUN_1403b4910(param_1);
        return;
      case 7:
        FUN_1403b68b0((longlong)param_1,(QString *)param_4[1],&switchD_1412cd9d7::caseD_b,param_4);
        return;
      case 8:
        uVar5 = FUN_1403b5f90((void **)param_1,*(QObject **)param_4[1]);
        if ((undefined1 *)*param_4 != (undefined1 *)0x0) {
          *(undefined1 *)*param_4 = (char)uVar5;
          return;
        }
        break;
      case 9:
        FUN_1403b4e30((longlong)param_1,
                      switchD_1412cd9d7::caseD_b.e_magic +
                      (&switchD_140406bb0::switchdataD_140406de8)[(int)param_3],
                      &switchD_1412cd9d7::caseD_b,param_4);
        return;
      case 10:
        uVar6 = FUN_1403b6630((longlong)param_1,*(longlong **)param_4[1],*(undefined8 *)param_4[2],
                              *(undefined4 *)param_4[3]);
        if ((undefined1 *)*param_4 != (undefined1 *)0x0) {
          *(undefined1 *)*param_4 = (char)uVar6;
          return;
        }
        break;
      case 0xb:
        FUN_1403b65a0((longlong)param_1,local_18,*(undefined4 *)param_4[1],param_4[2]);
        if ((QByteArray *)*param_4 != (QByteArray *)0x0) {
          QByteArray::operator=((QByteArray *)*param_4,local_18);
        }
        QByteArray::~QByteArray(local_18);
        return;
      }
    }
  }
  else {
    if (param_2 == 0xc) {
      if (((param_3 == 4) || (param_3 == 0xb)) && (*(int *)param_4[1] == 1)) {
        iVar4 = FUN_1403b68f0();
        *(int *)*param_4 = iVar4;
        return;
      }
      *(undefined4 *)*param_4 = 0xffffffff;
      return;
    }
    if (param_2 == 10) {
      puVar1 = (undefined4 *)*param_4;
      pcVar2 = *(code **)param_4[1];
      if (pcVar2 == FUN_140406e20) {
        *puVar1 = 0;
        return;
      }
      if (pcVar2 == FUN_140406690) {
        *puVar1 = 1;
        return;
      }
      if (pcVar2 == FUN_140406760) {
        *puVar1 = 2;
        return;
      }
      if (pcVar2 == FUN_140406780) {
        *puVar1 = 3;
        return;
      }
      if (pcVar2 == FUN_1404066e0) {
        *puVar1 = 4;
      }
    }
  }
  return;
}


/* [VA: 0x140406e20 | MOBILeditForensic.exe.c:659118] */
void FUN_140406e20(QObject *param_1)

{
                    // WARNING: Could not recover jumptable at 0x000140406e2d. Too many branches
                    // WARNING: Treating indirect jump as call
  QMetaObject::activate(param_1,(QMetaObject *)&DAT_1434e8730,0,(void **)0x0);
  return;
}


/* [VA: 0x140406e40 | MOBILeditForensic.exe.c:659129] */
undefined8 * FUN_140406e40(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  FUN_1403e7a30(param_1);
  *param_1 = qunlocking::CMtkCryptoEngine::vftable;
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
  *(undefined4 *)(param_1 + 6) = 2;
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
  return param_1;
}


/* [VA: 0x140406ee0 | MOBILeditForensic.exe.c:659175] */
QByteArray *
FUN_140406ee0(longlong param_1,QByteArray *param_2,undefined4 param_3,undefined8 param_4)

{
  longlong lVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  switch(param_3) {
  case 0:
    uVar2 = 2;
    break;
  case 2:
    uVar2 = 1;
    break;
  case 3:
    uVar2 = 3;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
    uVar2 = 5;
  }
  lVar1 = FUN_1401783f0((longlong *)(param_1 + 0x20));
  FUN_1404066e0(*(QObject **)(lVar1 + 0x48),param_2,uVar2,param_4);
  return param_2;
}


/* [VA: 0x140406f80 | MOBILeditForensic.exe.c:659206] */
void FUN_140406f80(longlong param_1,undefined8 param_2)

{
  char cVar1;
  longlong lVar2;
  QByteArray *pQVar3;
  QString *pQVar4;
  QTypedArrayData<> *local_res8;
  QString local_res18 [8];
  QByteArray local_res20 [8];
  QBuffer local_48 [16];
  QString local_38 [16];
  QJsonValue local_28 [32];
  
  QBuffer::QBuffer(local_48,(QObject *)0x0);
  QBuffer::open(local_48,2);
  lVar2 = FUN_1401783f0((longlong *)(param_1 + 0x20));
  cVar1 = FUN_140406780(*(QObject **)(lVar2 + 0x48),param_2,local_48,1);
  if (cVar1 != '\0') {
    pQVar3 = QBuffer::buffer(local_48);
    pQVar3 = (QByteArray *)QByteArray::toHex(pQVar3);
    pQVar4 = (QString *)QString::QString(local_res18,pQVar3);
    QJsonValue::QJsonValue(local_28,pQVar4);
    local_res8 = QString::fromAscii_helper("rpmb",4);
    QJsonObject::insert((QJsonObject *)(param_1 + 8),local_38,(QJsonValue *)&local_res8);
    QString::~QString((QString *)&local_res8);
    QJsonValue::~QJsonValue(local_28);
    QString::~QString(local_res18);
    QByteArray::~QByteArray(local_res20);
  }
  QBuffer::~QBuffer(local_48);
  return;
}


/* [VA: 0x1404070a0 | MOBILeditForensic.exe.c:659242] */
void FUN_1404070a0(longlong param_1,undefined4 param_2)

{
  QTypedArrayData<> *local_res8 [4];
  
  *(undefined4 *)(param_1 + 0x30) = param_2;
  local_res8[0] = QString::fromAscii_helper("type",4);
  QJsonObject::remove((QJsonObject *)(param_1 + 8),(QString *)local_res8);
  QString::~QString((QString *)local_res8);
  return;
}


/* [VA: 0x1404070f0 | MOBILeditForensic.exe.c:659256] */
undefined4 FUN_1404070f0(longlong param_1)

{
  return *(undefined4 *)(param_1 + 0x30);
}


/* [VA: 0x140407100 | MOBILeditForensic.exe.c:659264] */
undefined8 * FUN_140407100(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  FUN_1403e7a30(param_1);
  *param_1 = qunlocking::CSpreadtrumCryptoEngine::vftable;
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
  }
  return param_1;
}


/* [VA: 0x1404071a0 | MOBILeditForensic.exe.c:659309] */
QByteArray * FUN_1404071a0(longlong param_1,QByteArray *param_2,int param_3,undefined8 param_4)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  longlong *plVar3;
  undefined8 *local_10;
  
  if (param_3 == 6) {
    lVar1 = FUN_1401ec3f0((longlong *)(param_1 + 0x20));
    lVar1 = FUN_1403c4cc0(lVar1);
    if (lVar1 != 0) {
      lVar1 = FUN_1401ec3f0((longlong *)(param_1 + 0x20));
      plVar3 = (longlong *)FUN_1403c4cc0(lVar1);
      (**(code **)(*plVar3 + 0x38))(plVar3,param_2,0,param_4);
      return param_2;
    }
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumCryptoEngine.cpp"
                           ,0x1f);
    QTextStream::operator<<((QTextStream *)*puVar2,"No device for key derivation");
  }
  else {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumCryptoEngine.cpp"
                           ,0x19);
    this = QTextStream::operator<<((QTextStream *)*puVar2,"Unsupported key type: ");
    QTextStream::operator<<(this,param_3);
  }
  if (local_10 != (undefined8 *)0x0) {
    (**(code **)*local_10)(local_10,1);
  }
  QByteArray::QByteArray(param_2);
  return param_2;
}


/* [VA: 0x1404072c0 | MOBILeditForensic.exe.c:659350] */
undefined8 FUN_1404072c0(void)

{
  return 8;
}


/* [VA: 0x1404072e0 | MOBILeditForensic.exe.c:659358] */
undefined ** FUN_1404072e0(longlong param_1)

{
  QMetaObject *pQVar1;
  
  if (*(longlong *)(*(QObjectData **)(param_1 + 8) + 0x28) != 0) {
                    // WARNING: Could not recover jumptable at 0x0001404072eb. Too many branches
                    // WARNING: Treating indirect jump as call
    pQVar1 = QObjectData::dynamicMetaObject(*(QObjectData **)(param_1 + 8));
    return (undefined **)pQVar1;
  }
  return &PTR_PTR_141ce7cc0;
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


/* [VA: 0x140407310 | MOBILeditForensic.exe.c:659415] */
QObject * FUN_140407310(QObject *param_1,char *param_2)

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
    cVar2 = pcVar3[(longlong)s_qunlocking__CKirinSource_1434e8778 - (longlong)param_2];
    if (cVar1 != cVar2) break;
    pcVar3 = pcVar3 + 1;
  } while (cVar2 != '\0');
  if (cVar1 == cVar2) {
    return param_1;
  }
  pQVar4 = FUN_140c92f10(param_1,param_2);
  return pQVar4;
}


/* [VA: 0x140477200 | MOBILeditForensic.exe.c:744068] */
bool FUN_140477200(undefined8 *param_1,longlong param_2,longlong param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  bool bVar6;
  QString *this;
  undefined8 uVar7;
  QChar *local_res8;
  QString local_res10 [8];
  undefined ***local_108;
  longlong *plStack_100;
  QTemporaryFile local_f8 [16];
  undefined **local_e8 [23];
  undefined8 *local_30;
  longlong *local_28;
  
  QTemporaryFile::QTemporaryFile(local_f8);
  QTemporaryFile::open(local_f8);
  for (; param_2 != param_3; param_2 = param_2 + 0x20) {
    QIODevice::write((QIODevice *)local_f8,(char *)(*(longlong *)(param_2 + 8) + 8),0x200);
  }
  QFileDevice::close((QFileDevice *)local_f8);
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_108 = (undefined ***)*param_1;
  plStack_100 = (longlong *)param_1[1];
  local_res8 = (QChar *)&local_108;
  FUN_1404eb4b0(local_e8);
  local_e8[0] = qunlocking::spreadtrum::CTskFilesystemWalker::vftable;
  local_30 = local_108;
  local_28 = plStack_100;
  local_108 = (undefined ***)0x0;
  plStack_100 = (longlong *)0x0;
  this = (QString *)QTemporaryFile::fileName(local_f8);
  local_res8 = QString::constData(this);
  uVar7 = 1;
  bVar6 = FUN_1404ecec0((longlong *)local_e8,1,(longlong *)&local_res8,1,0);
  QString::~QString(local_res10);
  if (bVar6) {
    bVar6 = false;
  }
  else {
    local_108 = local_e8;
    plStack_100 = (longlong *)CONCAT71(plStack_100._1_7_,1);
    uVar7 = FUN_1404ec060((longlong *)local_e8,(char *)0x0,2,uVar7);
    bVar6 = (char)uVar7 == '\0';
    FUN_140475f50(&local_108);
  }
  plVar5 = local_28;
  if (local_28 != (longlong *)0x0) {
    LOCK();
    plVar2 = local_28 + 1;
    lVar4 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_28)(local_28);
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
  FUN_1404eb760(local_e8);
  QTemporaryFile::~QTemporaryFile(local_f8);
  return bVar6;
}


/* [VA: 0x1404773c0 | MOBILeditForensic.exe.c:744150] */
longlong * FUN_1404773c0(longlong param_1,longlong *param_2,undefined1 (*param_3) [32])

{
  undefined1 (*pauVar1) [32];
  longlong lVar2;
  undefined1 (*pauVar3) [32];
  longlong lVar4;
  uint uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  
  pauVar1 = *(undefined1 (**) [32])(param_1 + 0x28);
  while ((param_3 < pauVar1 &&
         (pauVar3 = thunk_FUN_140e20550(param_3,pauVar1,0x1812), pauVar3 != pauVar1))) {
    lVar2 = *(longlong *)(param_1 + 0x20);
    lVar4 = (longlong)pauVar3 - lVar2 >> 1;
    uVar5 = (uint)((longlong)pauVar3 - lVar2 >> 0x3f) & 7;
    if ((ulonglong)((int)lVar4 + uVar5 & 7) - (ulonglong)uVar5 == 7) {
      uVar6 = *(longlong *)(param_1 + 0x28) - lVar2 >> 1;
      uVar7 = (longlong)(((lVar4 + 1U) % uVar6) * 2) >> 1;
      if (*(short *)(lVar2 + ((uVar7 + 0x3fff) % uVar6) * 2) == 0x55aa) {
        *(undefined1 *)(param_2 + 2) = 1;
        *param_2 = lVar2 + (uVar7 % uVar6) * 2;
        param_2[1] = lVar2 + ((uVar7 + 0x4000) % uVar6) * 2;
        return param_2;
      }
    }
    param_3 = (undefined1 (*) [32])(*pauVar3 + 2);
  }
  *(undefined1 *)(param_2 + 2) = 0;
  return param_2;
}


/* [VA: 0x1404774c0 | MOBILeditForensic.exe.c:744185] */
QDateTime * FUN_1404774c0(QDateTime *param_1,longlong param_2)

{
  QDateTime *pQVar1;
  QDateTime *local_res8;
  QDateTime local_res10 [8];
  
  local_res8 = param_1;
  if (param_2 != 0) {
    pQVar1 = (QDateTime *)QDateTime::fromSecsSinceEpoch((__int64)&local_res8,(TimeSpec)param_2,0);
  }
  else {
    pQVar1 = (QDateTime *)QDateTime::QDateTime(local_res10);
  }
  QDateTime::QDateTime(param_1,pQVar1);
  if (param_2 != 0) {
    QDateTime::~QDateTime((QDateTime *)&local_res8);
  }
  else {
    QDateTime::~QDateTime(local_res10);
  }
  return param_1;
}


/* [VA: 0x140477580 | MOBILeditForensic.exe.c:744211] */
undefined8 * FUN_140477580(undefined8 *param_1,QString *param_2)

{
  char *pcVar1;
  bool bVar2;
  longlong lVar3;
  undefined8 *puVar4;
  __int64 _Var5;
  char *_Dst;
  undefined8 *local_res18 [2];
  QFile local_40 [16];
  char *local_30;
  char *pcStack_28;
  char *local_20;
  
  QFile::QFile(local_40,param_2);
  bVar2 = QFile::exists(local_40);
  if (bVar2) {
    QFile::open(local_40);
    bVar2 = QIODevice::isOpen((QIODevice *)local_40);
    if (bVar2) {
      _Var5 = QFile::size(local_40);
      if (_Var5 == 0x400000) {
        local_30 = (char *)0x0;
        pcStack_28 = (char *)0x0;
        local_20 = (char *)0x0;
        lVar3 = FUN_140e361a4(0x400027);
        if (lVar3 == 0) {
LAB_1404777c4:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        _Dst = (char *)(lVar3 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)(_Dst + -8) = lVar3;
        pcVar1 = _Dst + 0x400000;
        local_30 = _Dst;
        local_20 = pcVar1;
        memset(_Dst,0,0x400000);
        pcStack_28 = pcVar1;
        _Var5 = QIODevice::read((QIODevice *)local_40,_Dst,0x400000);
        if (_Var5 == 0x400000) {
          *param_1 = _Dst;
          param_1[1] = pcVar1;
          param_1[2] = pcVar1;
        }
        else {
          lVar3 = FUN_1400e1f80();
          puVar4 = FUN_140565240(lVar3,local_res18,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                                 ,0x33);
          QTextStream::operator<<((QTextStream *)*puVar4,"Failed to read backup file");
          if (local_res18[0] != (undefined8 *)0x0) {
            (**(code **)*local_res18[0])(local_res18[0],1);
          }
          *param_1 = 0;
          param_1[1] = 0;
          param_1[2] = 0;
          if ((char *)0x1f < _Dst + (-8 - (longlong)*(void **)(_Dst + -8))) goto LAB_1404777c4;
          thunk_FUN_140e3676c(*(void **)(_Dst + -8));
        }
        goto LAB_14047760a;
      }
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                             ,0x2c);
      QTextStream::operator<<((QTextStream *)*puVar4,"Incorrect backup file size");
    }
    else {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                             ,0x24);
      QTextStream::operator<<((QTextStream *)*puVar4,"Cannot open backup file");
    }
  }
  else {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                           ,0x1e);
    QTextStream::operator<<((QTextStream *)*puVar4,"Backup file does not exist");
  }
  if (local_res18[0] != (undefined8 *)0x0) {
    (**(code **)*local_res18[0])(local_res18[0],1);
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
LAB_14047760a:
  QFile::~QFile(local_40);
  return param_1;
}


/* [VA: 0x1404777d0 | MOBILeditForensic.exe.c:744307] */
undefined8 FUN_1404777d0(undefined1 param_1)

{
  undefined1 local_res8 [32];
  
  switch(param_1) {
  case 0:
    return 0xffffffff;
  case 1:
    return 0;
  case 2:
    return 1;
  case 3:
    return 2;
  case 4:
  case 5:
    return 3;
  default:
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
}


/* [VA: 0x140477850 | MOBILeditForensic.exe.c:744332] */
longlong * FUN_140477850(longlong param_1,longlong *param_2,longlong param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  lVar1 = *(longlong *)(param_1 + 0x20);
  uVar3 = *(longlong *)(param_3 + 8) - lVar1 >> 1;
  uVar2 = *(longlong *)(param_1 + 0x28) - lVar1 >> 1;
  if (*(short *)(lVar1 + ((uVar3 + 0x3fff) % uVar2) * 2) == 0x55aa) {
    *(undefined1 *)(param_2 + 2) = 1;
    *param_2 = lVar1 + (uVar3 % uVar2) * 2;
    param_2[1] = lVar1 + ((uVar3 + 0x4000) % uVar2) * 2;
    return param_2;
  }
  *(undefined1 *)(param_2 + 2) = 0;
  return param_2;
}


/* [VA: 0x1404778e0 | MOBILeditForensic.exe.c:744354] */
undefined8 * FUN_1404778e0(undefined8 *param_1,longlong *param_2)

{
  void *pvVar1;
  undefined1 (*pauVar2) [32];
  undefined8 *puVar3;
  longlong lVar4;
  ulonglong uVar5;
  void *pvVar6;
  uint uVar7;
  undefined1 (*pauVar8) [32];
  longlong lVar9;
  ulonglong uVar10;
  bool bVar11;
  undefined8 *local_res18 [2];
  undefined1 (*local_b8) [32];
  void *pvStack_b0;
  undefined4 uStack_a7;
  undefined2 uStack_a3;
  undefined1 uStack_a1;
  short local_a0;
  undefined1 local_9e;
  longlong local_98;
  longlong alStack_90 [2];
  undefined1 (*local_80) [32];
  undefined1 (*pauStack_78) [32];
  longlong local_70;
  undefined1 (*local_60) [32];
  void *pvStack_58;
  undefined8 local_50;
  undefined1 (*local_48) [32];
  void *pvStack_40;
  
  local_9e = 0;
  local_98 = 0;
  alStack_90[0] = 0;
  alStack_90[1] = 0;
  local_70 = param_2[2];
  param_2[2] = 0;
  pauStack_78 = (undefined1 (*) [32])param_2[1];
  param_2[1] = 0;
  pauVar2 = (undefined1 (*) [32])*param_2;
  *param_2 = 0;
  pauVar8 = pauStack_78;
  local_80 = pauVar2;
LAB_140477942:
  do {
    if ((pauVar8 <= pauVar2) ||
       (pauVar2 = thunk_FUN_140e20550(pauVar2,pauVar8,0x1812), pauVar2 == pauVar8)) {
      lVar4 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar4,local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                             ,0x82);
      QTextStream::operator<<((QTextStream *)*puVar3,"No parsable segments found");
      if (local_res18[0] != (undefined8 *)0x0) {
        (**(code **)*local_res18[0])(local_res18[0],1);
      }
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      if (local_80 != (undefined1 (*) [32])0x0) {
        pauVar2 = local_80;
        if ((0xfff < (ulonglong)((local_70 - (longlong)local_80 >> 1) * 2)) &&
           (pauVar2 = *(undefined1 (**) [32])(local_80[-1] + 0x18),
           0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)pauVar2)))) {
LAB_140477ca0:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
LAB_140477b4c:
        thunk_FUN_140e3676c(pauVar2);
        local_80 = (undefined1 (*) [32])0x0;
        pauStack_78 = (undefined1 (*) [32])0x0;
        local_70 = 0;
      }
LAB_140477b5d:
      FUN_140476cb0(&local_98);
      pvVar1 = (void *)*param_2;
      if (pvVar1 != (void *)0x0) {
        pvVar6 = pvVar1;
        if ((0xfff < (ulonglong)((param_2[2] - (longlong)pvVar1 >> 1) * 2)) &&
           (pvVar6 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar6);
        *param_2 = 0;
        param_2[1] = 0;
        param_2[2] = 0;
      }
      return param_1;
    }
    lVar4 = (longlong)pauVar2 - (longlong)local_80 >> 1;
    uVar7 = (uint)((longlong)pauVar2 - (longlong)local_80 >> 0x3f) & 7;
    if ((ulonglong)((int)lVar4 + uVar7 & 7) - (ulonglong)uVar7 == 7) {
      uVar10 = (longlong)pauStack_78 - (longlong)local_80 >> 1;
      uVar5 = (longlong)(((lVar4 + 1U) % uVar10) * 2) >> 1;
      if (*(short *)((longlong)*local_80 + ((uVar5 + 0x3fff) % uVar10) * 2) == 0x55aa) {
        pvStack_58 = (void *)((longlong)*local_80 + ((uVar5 + 0x4000) % uVar10) * 2);
        pauVar2 = (undefined1 (*) [32])((longlong)*local_80 + (uVar5 % uVar10) * 2);
        local_50 = CONCAT71(local_50._1_7_,1);
        local_60 = pauVar2;
        local_48 = pauVar2;
        pvStack_40 = pvStack_58;
        while (pvVar1 = pvStack_58, uVar5 = FUN_14047a5a0(&local_a0,(ulonglong *)&local_60),
              lVar4 = alStack_90[0], (char)uVar5 != '\0') {
          uVar5 = (longlong)pauStack_78 - (longlong)local_80 >> 1;
          uVar10 = (longlong)pvVar1 - (longlong)local_80 >> 1;
          bVar11 = *(short *)((longlong)*local_80 + ((uVar10 + 0x3fff) % uVar5) * 2) == 0x55aa;
          if (bVar11) {
            pvStack_b0 = (void *)((longlong)*local_80 + ((uVar10 + 0x4000) % uVar5) * 2);
            local_b8 = (undefined1 (*) [32])((longlong)*local_80 + (uVar10 % uVar5) * 2);
          }
          local_50 = CONCAT17(uStack_a1,CONCAT25(uStack_a3,CONCAT41(uStack_a7,bVar11)));
          local_60 = local_b8;
          pvStack_58 = pvStack_b0;
          if (!bVar11) {
            if (local_98 == alStack_90[0]) {
              lVar4 = FUN_1400e1f80();
              puVar3 = FUN_140565240(lVar4,local_res18,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                                     ,0x96);
              QTextStream::operator<<((QTextStream *)*puVar3,"No blocks found");
              if (local_res18[0] != (undefined8 *)0x0) {
                (**(code **)*local_res18[0])(local_res18[0],1);
              }
            }
            *param_1 = 0;
            param_1[1] = 0;
            param_1[2] = 0;
            FUN_1404735f0(param_1,alStack_90[0] - local_98 >> 5,&local_98,alStack_90);
            if (local_80 == (undefined1 (*) [32])0x0) goto LAB_140477b5d;
            pauVar2 = local_80;
            if (((ulonglong)((local_70 - (longlong)local_80 >> 1) * 2) < 0x1000) ||
               (pauVar2 = *(undefined1 (**) [32])(local_80[-1] + 0x18),
               (ulonglong)
               ((longlong)local_80 + (-8 - (longlong)*(undefined1 (**) [32])(local_80[-1] + 0x18)))
               < 0x20)) goto LAB_140477b4c;
            goto LAB_140477ca0;
          }
        }
        lVar9 = local_98;
        if (local_98 != alStack_90[0]) {
          do {
            FUN_140476320(lVar9);
            lVar9 = lVar9 + 0x20;
          } while (lVar9 != lVar4);
          alStack_90[0] = local_98;
        }
        local_9e = 0;
        pauVar8 = pauStack_78;
        goto LAB_140477942;
      }
    }
    pauVar2 = (undefined1 (*) [32])(*pauVar2 + 2);
  } while( true );
}


/* [VA: 0x140477cb0 | MOBILeditForensic.exe.c:744515] */
undefined8 * FUN_140477cb0(undefined8 *param_1,longlong param_2)

{
  ushort uVar1;
  code *local_res10 [3];
  
  uVar1 = *(ushort *)(*(longlong *)(param_2 + 8) + 6);
  if ((0x6d < uVar1) && ((uint)uVar1 == (uVar1 / 10) * 10)) {
    local_res10[0] = FUN_1404784b0;
    FUN_140475db0(param_1,local_res10,param_2);
    return param_1;
  }
  *(undefined1 *)(param_1 + 3) = 0;
  return param_1;
}


/* [VA: 0x140477d10 | MOBILeditForensic.exe.c:744533] */
undefined8 * FUN_140477d10(undefined8 *param_1,longlong param_2)

{
  code *local_res10 [3];
  
  if (*(ushort *)(*(longlong *)(param_2 + 8) + 6) < 0x32) {
    *(undefined1 *)(param_1 + 2) = 0;
    return param_1;
  }
  local_res10[0] = FUN_140478cf0;
  FUN_140475bd0(param_1,local_res10,param_2);
  return param_1;
}


/* [VA: 0x140477d60 | MOBILeditForensic.exe.c:744549] */
undefined8 * FUN_140477d60(undefined8 *param_1,longlong param_2)

{
  code *local_res10 [3];
  
  if ((*(short *)(*(longlong *)(param_2 + 8) + 4) == 5) &&
     (*(short *)(*(longlong *)(param_2 + 8) + 6) == 8)) {
    local_res10[0] = FUN_140479590;
    FUN_140475b20(param_1,local_res10,param_2);
    return param_1;
  }
  *(undefined1 *)(param_1 + 4) = 0;
  return param_1;
}


/* [VA: 0x140477db0 | MOBILeditForensic.exe.c:744566] */
undefined8 * FUN_140477db0(undefined8 *param_1,longlong param_2)

{
  code *local_res10 [3];
  
  if ((*(short *)(*(longlong *)(param_2 + 8) + 4) == 0x179) &&
     (*(short *)(*(longlong *)(param_2 + 8) + 6) == 8)) {
    local_res10[0] = FUN_140479590;
    FUN_140475b20(param_1,local_res10,param_2);
    return param_1;
  }
  *(undefined1 *)(param_1 + 4) = 0;
  return param_1;
}


/* [VA: 0x140477e10 | MOBILeditForensic.exe.c:744583] */
undefined8 * FUN_140477e10(undefined8 *param_1,longlong param_2)

{
  code *local_res10 [3];
  
  if (*(short *)(*(longlong *)(param_2 + 8) + 6) != 0xe8) {
    *(undefined1 *)(param_1 + 2) = 0;
    return param_1;
  }
  local_res10[0] = FUN_140479720;
  FUN_140475c70(param_1,local_res10,param_2);
  return param_1;
}


/* [VA: 0x140477e60 | MOBILeditForensic.exe.c:744599] */
undefined8 * FUN_140477e60(undefined8 *param_1,longlong param_2)

{
  code *local_res10 [3];
  
  if (*(short *)(*(longlong *)(param_2 + 8) + 6) != 0x60) {
    *(undefined1 *)(param_1 + 2) = 0;
    return param_1;
  }
  local_res10[0] = FUN_14047a040;
  FUN_140475d10(param_1,local_res10,param_2);
  return param_1;
}


/* [VA: 0x140477eb0 | MOBILeditForensic.exe.c:744615] */
undefined8 * FUN_140477eb0(undefined8 *param_1,longlong param_2)

{
  code *local_res10 [3];
  
  if (((*(short **)(param_2 + 8))[3] == 10) && (**(short **)(param_2 + 8) != 0)) {
    local_res10[0] = FUN_14047a390;
    FUN_140475b20(param_1,local_res10,param_2);
    return param_1;
  }
  *(undefined1 *)(param_1 + 4) = 0;
  return param_1;
}


/* [VA: 0x140477f00 | MOBILeditForensic.exe.c:744631] */
undefined8 * FUN_140477f00(undefined8 *param_1,longlong param_2)

{
  code *local_res10 [3];
  
  if (((*(short **)(param_2 + 8))[3] == 0xcc) && (**(short **)(param_2 + 8) != 0)) {
    local_res10[0] = FUN_14047a9c0;
    FUN_1404759b0(param_1,local_res10,param_2);
    return param_1;
  }
  *(undefined1 *)(param_1 + 8) = 0;
  return param_1;
}



// WARNING: Type propagation algorithm not settling


/* [VA: 0x140477f50 | MOBILeditForensic.exe.c:744649] */
undefined8 * FUN_140477f50(undefined8 *param_1,longlong *param_2)

{
  ulonglong uVar1;
  byte bVar2;
  byte *pbVar3;
  longlong lVar4;
  byte bVar5;
  bool bVar6;
  bool bVar7;
  ulonglong uVar8;
  byte *******pppppppbVar9;
  byte ******ppppppbVar10;
  char *pcVar11;
  size_t sVar12;
  char *pcVar13;
  byte *******pppppppbVar14;
  ulonglong uVar15;
  ushort uVar16;
  short sVar17;
  ulonglong uVar18;
  char cVar19;
  byte *******pppppppbVar20;
  byte *******local_res10;
  byte *******local_a0;
  longlong lStack_98;
  ulonglong local_90;
  ulonglong uStack_88;
  byte *******local_80;
  undefined8 uStack_78;
  ulonglong local_70;
  ulonglong local_68;
  undefined2 local_60;
  undefined6 uStack_5e;
  undefined8 local_50;
  ulonglong uStack_48;
  
  pppppppbVar20 = local_res10;
  pbVar3 = (byte *)*param_2;
  if (param_2[1] == 0) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_a0 = (byte *******)(pbVar3 + 1);
  lStack_98 = param_2[1] + -1;
  *param_2 = (longlong)local_a0;
  param_2[1] = lStack_98;
  bVar2 = *pbVar3;
  if (1 < bVar2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pcVar13 = (char *)*param_2;
  lVar4 = param_2[1];
  if (bVar2 == 0) {
    pcVar11 = pcVar13 + lVar4;
    while( true ) {
      if (pcVar13 == pcVar11) {
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 7;
        *(undefined2 *)param_1 = 0;
        return (undefined8 *)pcVar11;
      }
      if (*pcVar13 != '\0') break;
      pcVar13 = pcVar13 + 1;
    }
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (lVar4 == 0) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_a0 = (byte *******)(pcVar13 + 1);
  lStack_98 = lVar4 + -1;
  *param_2 = (longlong)local_a0;
  param_2[1] = lStack_98;
  cVar19 = *pcVar13;
  uStack_78 = 0;
  local_70 = 0;
  local_68 = 7;
  local_80 = (byte *******)0x0;
  uVar1 = local_70;
  while (local_70 = uVar1, cVar19 != '\0') {
    cVar19 = cVar19 + -1;
    pbVar3 = (byte *)*param_2;
    if (param_2[1] == 0) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    local_a0 = (byte *******)(pbVar3 + 1);
    lStack_98 = param_2[1] + -1;
    *param_2 = (longlong)local_a0;
    param_2[1] = lStack_98;
    bVar2 = *pbVar3;
    bVar5 = bVar2 >> 4;
    uVar16 = bVar2 & 0xf;
    if (9 < uVar16) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    sVar17 = uVar16 + 0x30;
    if (uVar1 < local_68) {
      local_70 = uVar1 + 1;
      pppppppbVar9 = (byte *******)&local_80;
      if (7 < local_68) {
        pppppppbVar9 = local_80;
      }
      *(short *)((longlong)pppppppbVar9 + uVar1 * 2) = sVar17;
      pcVar13 = (char *)((longlong)pppppppbVar9 + uVar1 * 2 + 2);
      pcVar13[0] = '\0';
      pcVar13[1] = '\0';
    }
    else {
      FUN_140308510(&local_80,1,(ulonglong)pppppppbVar20 & 0xff,sVar17);
    }
    uVar1 = local_70;
    if (9 < bVar5) {
      if ((bVar5 != 0xf) || (cVar19 != '\0')) {
                    // WARNING: Subroutine does not return
        _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
      break;
    }
    if (local_70 < local_68) {
      pppppppbVar9 = (byte *******)&local_80;
      if (7 < local_68) {
        pppppppbVar9 = local_80;
      }
      lVar4 = local_70 * 2;
      local_70 = local_70 + 1;
      *(ushort *)((longlong)pppppppbVar9 + lVar4) = bVar5 + 0x30;
      pcVar13 = (char *)((longlong)pppppppbVar9 + uVar1 * 2 + 2);
      pcVar13[0] = '\0';
      pcVar13[1] = '\0';
      uVar1 = local_70;
    }
    else {
      FUN_140308510(&local_80,1,(ulonglong)pppppppbVar20 & 0xff,bVar5 + 0x30);
      uVar1 = local_70;
    }
  }
  uVar18 = local_68;
  uVar8 = local_70;
  uVar1 = param_2[1] - 1;
  if ((ulonglong)param_2[1] < uVar1) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pcVar11 = (char *)*param_2;
  local_a0 = (byte *******)(pcVar11 + uVar1);
  lStack_98 = 1;
  *param_2 = (longlong)local_a0;
  param_2[1] = 1;
  pcVar13 = pcVar11 + uVar1;
  for (; pcVar11 != pcVar13; pcVar11 = pcVar11 + 1) {
    if (*pcVar11 != '\0') {
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
  }
  cVar19 = FUN_1404758c0(param_2);
  pppppppbVar20 = local_80;
  if (cVar19 == '\x01') {
    if (uVar8 == 0x7ffffffffffffffe) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    local_res10 = (byte *******)&local_80;
    if (7 < uVar18) {
      local_res10 = local_80;
    }
    local_a0 = (byte *******)0x0;
    lStack_98 = 0;
    local_90 = 0;
    uStack_88 = 0;
    uVar1 = uVar8 + 1;
    uVar15 = 7;
    pppppppbVar14 = (byte *******)&local_a0;
    bVar7 = true;
    bVar6 = false;
    if (7 < uVar1) {
      uVar15 = uVar1 | 7;
      if (uVar15 < 0x7fffffffffffffff) {
        if (uVar15 < 10) {
          uVar15 = 10;
        }
        if (0x7fffffffffffffff < uVar15 + 1) goto LAB_140478402;
        sVar12 = (uVar15 + 1) * 2;
        if (sVar12 == 0) {
          pppppppbVar14 = (byte *******)0x0;
          local_a0 = pppppppbVar14;
          goto LAB_14047828a;
        }
      }
      else {
        uVar15 = 0x7ffffffffffffffe;
        sVar12 = 0xfffffffffffffffe;
      }
      if (sVar12 < 0x1000) {
        pppppppbVar14 = (byte *******)FUN_140e361a4(sVar12);
        local_a0 = pppppppbVar14;
      }
      else {
        if (sVar12 + 0x27 <= sVar12) {
LAB_140478402:
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        ppppppbVar10 = (byte ******)FUN_140e361a4(sVar12 + 0x27);
        if (ppppppbVar10 == (byte ******)0x0) goto LAB_140478399;
        pppppppbVar14 = (byte *******)((longlong)ppppppbVar10 + 0x27U & 0xffffffffffffffe0);
        pppppppbVar14[-1] = ppppppbVar10;
        local_a0 = pppppppbVar14;
      }
    }
LAB_14047828a:
    local_90 = uVar1;
    uStack_88 = uVar15;
    *(undefined2 *)pppppppbVar14 = 0x2b;
    pppppppbVar9 = (byte *******)((longlong)pppppppbVar14 + 2);
    memcpy(pppppppbVar9,local_res10,uVar8 * 2);
    pcVar13 = (char *)((longlong)pppppppbVar14 + uVar1 * 2);
    pcVar13[0] = '\0';
    pcVar13[1] = '\0';
    pppppppbVar14 = (byte *******)&local_a0;
  }
  else {
    pppppppbVar9 = (byte *******)&local_60;
    pppppppbVar14 = (byte *******)FUN_1400ee6e0(pppppppbVar9,&local_80);
    bVar7 = false;
    bVar6 = true;
    uVar18 = local_68;
    pppppppbVar20 = local_80;
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  ppppppbVar10 = pppppppbVar14[1];
  *param_1 = *pppppppbVar14;
  param_1[1] = ppppppbVar10;
  ppppppbVar10 = pppppppbVar14[3];
  param_1[2] = pppppppbVar14[2];
  param_1[3] = ppppppbVar10;
  pppppppbVar14[2] = (byte ******)0x0;
  pppppppbVar14[3] = (byte ******)0x7;
  *(undefined2 *)pppppppbVar14 = 0;
  if (bVar6) {
    if (7 < uStack_48) {
      pppppppbVar14 = (byte *******)CONCAT62(uStack_5e,local_60);
      pppppppbVar9 = pppppppbVar14;
      if ((0xfff < uStack_48 * 2 + 2) &&
         (pppppppbVar9 = (byte *******)pppppppbVar14[-1],
         (char *)0x1f < (char *)((longlong)pppppppbVar14 + (-8 - (longlong)pppppppbVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppbVar9);
    }
    local_50 = 0;
    uStack_48 = 7;
    local_60 = 0;
  }
  if ((bVar7) && (7 < uStack_88)) {
    pppppppbVar9 = local_a0;
    if ((0xfff < uStack_88 * 2 + 2) &&
       (pppppppbVar9 = (byte *******)local_a0[-1],
       (char *)0x1f < (char *)((longlong)local_a0 + (-8 - (longlong)pppppppbVar9)))) {
LAB_140478399:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppbVar9);
  }
  if (7 < uVar18) {
    pppppppbVar9 = pppppppbVar20;
    if ((0xfff < uVar18 * 2 + 2) &&
       (pppppppbVar9 = (byte *******)pppppppbVar20[-1],
       (char *)0x1f < (char *)((longlong)pppppppbVar20 + (-8 - (longlong)pppppppbVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppbVar9);
  }
  return pppppppbVar9;
}


/* [VA: 0x1404784b0 | MOBILeditForensic.exe.c:744941] */
longlong * FUN_1404784b0(longlong *param_1,longlong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  char *pcVar4;
  char *pcVar5;
  ulonglong uVar6;
  undefined1 local_res10 [8];
  char *local_18;
  ulonglong uStack_10;
  
  uVar2 = 0;
  lVar1 = *(longlong *)(param_2 + 8);
  uVar6 = (ulonglong)*(ushort *)(lVar1 + 6);
  uVar3 = uVar6 / 10;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  pcVar4 = (char *)(lVar1 + 8);
  do {
    if (uVar6 < uVar3) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    uVar6 = uVar6 - uVar3;
    for (pcVar5 = pcVar4; pcVar5 != pcVar4 + uVar3; pcVar5 = pcVar5 + 1) {
      if (*pcVar5 != '\0') {
        local_18 = pcVar4;
        uStack_10 = uVar3;
        FUN_1404785d0((ulonglong *)&local_18,param_1);
        break;
      }
    }
    uVar2 = uVar2 + 1;
    pcVar4 = pcVar4 + uVar3;
    if (9 < uVar2) {
      if (*param_1 != param_1[1]) {
        return param_1;
      }
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
  } while( true );
}


/* [VA: 0x1404785d0 | MOBILeditForensic.exe.c:744990] */
void FUN_1404785d0(ulonglong *param_1,longlong *param_2)

{
  ushort uVar1;
  short sVar2;
  ushort *puVar3;
  short *psVar4;
  undefined8 *puVar5;
  code *pcVar6;
  FILETIME FVar7;
  FILETIME FVar8;
  FILETIME FVar9;
  ulonglong *puVar10;
  uint *puVar11;
  FILETIME *pFVar12;
  FILETIME *pFVar13;
  char *pcVar14;
  void *pvVar15;
  char *pcVar16;
  uint uVar17;
  ulonglong uVar18;
  ulonglong *puVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  longlong *plVar22;
  undefined4 local_res8 [2];
  longlong *local_res10;
  ulonglong *local_res18;
  uint *local_res20;
  uint *local_118;
  ulonglong uStack_110;
  ulonglong *local_108;
  longlong *plStack_100;
  longlong *local_f8;
  uint *local_f0;
  uint *local_e8;
  undefined8 uStack_e0;
  void *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  ulonglong local_c0;
  FILETIME local_b8;
  FILETIME FStack_b0;
  DWORD local_a8;
  DWORD DStack_a4;
  DWORD DStack_a0;
  DWORD DStack_9c;
  DWORD DStack_98;
  DWORD DStack_94;
  void *local_90 [3];
  ulonglong local_78;
  FILETIME local_70 [2];
  FILETIME local_5c [3];
  
  uVar21 = 0;
  local_res8[0] = 0;
  local_res10 = param_2;
  if (param_1[1] < 5) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_118 = (uint *)(*param_1 + 5);
  uStack_110 = param_1[1] - 5;
  *param_1 = (ulonglong)local_118;
  param_1[1] = uStack_110;
  if (param_1[1] < 0x18) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_118 = (uint *)*param_1;
  uStack_e0 = 0x18;
  *param_1 = (ulonglong)(local_118 + 6);
  param_1[1] = param_1[1] - 0x18;
  uStack_110 = 0x18;
  local_e8 = local_118;
  FUN_140477f50(local_90,(longlong *)&local_118);
  if (param_1[1] < 7) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_118 = (uint *)(*param_1 + 7);
  uStack_110 = param_1[1] - 7;
  *param_1 = (ulonglong)local_118;
  param_1[1] = uStack_110;
  local_108 = (ulonglong *)0x0;
  plStack_100 = (longlong *)0x0;
  local_f8 = (longlong *)0x0;
  local_res18 = (ulonglong *)0x8;
  FUN_140475180((longlong *)&local_108,(ulonglong *)&local_res18);
  uVar18 = uVar21;
  plVar22 = local_f8;
  while( true ) {
    puVar11 = (uint *)*param_1;
    if (param_1[1] < 4) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
    }
    local_118 = puVar11 + 1;
    uStack_110 = param_1[1] - 4;
    *param_1 = (ulonglong)local_118;
    param_1[1] = uStack_110;
    uVar20 = (ulonglong)*puVar11;
    if (uVar20 == 0) break;
    local_res18 = (ulonglong *)(uVar20 + 0x12cea600);
    if (plStack_100 == plVar22) {
      FUN_1404738b0((longlong *)&local_108,plStack_100,&local_res18,&local_res18);
      plVar22 = local_f8;
    }
    else {
      *plStack_100 = (longlong)local_res18;
      plStack_100[1] = (longlong)local_res18;
      plStack_100 = plStack_100 + 2;
    }
    uVar18 = uVar18 + 1;
    if (7 < uVar18) goto LAB_14047875d;
  }
  uVar20 = (7 - uVar18) * 4;
  if (param_1[1] < uVar20) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  pcVar16 = (char *)*param_1;
  local_118 = (uint *)(pcVar16 + uVar20);
  uStack_110 = param_1[1] + (7 - uVar18) * -4;
  *param_1 = (ulonglong)local_118;
  param_1[1] = uStack_110;
  pcVar14 = pcVar16 + uVar20;
  for (; pcVar16 != pcVar14; pcVar16 = pcVar16 + 1) {
    if (*pcVar16 != '\0') {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
    }
  }
LAB_14047875d:
  local_res18 = (ulonglong *)((longlong)plStack_100 - (longlong)local_108 >> 4);
  if ((ulonglong *)((longlong)plVar22 - (longlong)local_108 >> 4) < local_res18) {
    if ((ulonglong *)0xfffffffffffffff < local_res18) {
      FUN_140476d60();
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
    FUN_140475180((longlong *)&local_108,(ulonglong *)&local_res18);
    plVar22 = local_f8;
  }
  puVar10 = local_108;
  puVar19 = local_108 + 1;
  uVar18 = uVar21;
  do {
    puVar11 = (uint *)*param_1;
    if (param_1[1] < 4) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
    }
    local_118 = puVar11 + 1;
    uStack_110 = param_1[1] - 4;
    *param_1 = (ulonglong)local_118;
    param_1[1] = uStack_110;
    uVar20 = (ulonglong)*puVar11;
    if (uVar18 < (ulonglong)((longlong)plStack_100 - (longlong)local_108 >> 4)) {
      *puVar19 = *puVar19 + uVar20;
    }
    else if (uVar20 != 0) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
    }
    uVar18 = uVar18 + 1;
    puVar19 = puVar19 + 2;
  } while (uVar18 < 8);
  uVar18 = param_1[1];
  if (uVar18 < 10) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (uVar18 < uVar18 - 10) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_118 = (uint *)((uVar18 - 10) + *param_1);
  uStack_110 = 10;
  *param_1 = (ulonglong)local_118;
  param_1[1] = 10;
  puVar3 = (ushort *)*param_1;
  if (param_1[1] < 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_118 = (uint *)(puVar3 + 1);
  uStack_110 = param_1[1] - 2;
  *param_1 = (ulonglong)local_118;
  param_1[1] = uStack_110;
  uVar1 = *puVar3;
  if ((uint *)(ulonglong)uVar1 != (uint *)((longlong)plStack_100 - (longlong)local_108 >> 4)) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  psVar4 = (short *)*param_1;
  if (param_1[1] < 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_118 = (uint *)(psVar4 + 1);
  uStack_110 = param_1[1] - 2;
  *param_1 = (ulonglong)local_118;
  param_1[1] = uStack_110;
  sVar2 = *psVar4;
  if (sVar2 == 1) {
    uVar17 = 2;
  }
  else if (sVar2 == 2) {
    uVar17 = 1;
  }
  else if (sVar2 == 3) {
    uVar17 = 3;
  }
  else if (sVar2 == 4) {
    uVar17 = 4;
  }
  else {
    if (sVar2 != 5) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
    }
    uVar17 = 5;
  }
  pcVar14 = (char *)*param_1;
  pcVar16 = pcVar14 + param_1[1];
  for (; pcVar14 != pcVar16; pcVar14 = pcVar14 + 1) {
    if (*pcVar14 != '\0') {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
    }
  }
  local_res20 = (uint *)0x0;
  if (uVar1 != 0) {
    local_res18 = local_108;
    local_e8 = (uint *)(ulonglong)uVar1;
    do {
      puVar19 = local_res18;
      puVar11 = (uint *)FUN_140e361a4(0x60);
      local_118 = puVar11;
      if (puVar11 != (uint *)0x0) {
        pFVar12 = FUN_140308a90(local_70,puVar19[1]);
        pFVar13 = FUN_140308a90(local_5c,*puVar19);
        uStack_d0 = 0;
        local_c8 = 0;
        local_c0 = 7;
        local_d8 = (void *)0x0;
        uVar21 = 1;
        local_res8[0] = 1;
        puVar11[0] = 0;
        puVar11[1] = 0;
        puVar11[2] = 0;
        puVar11[3] = 0;
        puVar11[4] = 0;
        puVar11[5] = 0;
        FUN_1400ee6e0((undefined8 *)(puVar11 + 6),local_90);
        FUN_1400ee6e0((undefined8 *)(puVar11 + 0xe),&local_d8);
        puVar11[0x16] = uVar17;
        *(undefined1 *)(puVar11 + 0x17) = 0;
        local_b8 = *pFVar13;
        FStack_b0 = pFVar13[1];
        local_a8 = pFVar13[2].dwLowDateTime;
        DStack_a4 = (*pFVar12).dwLowDateTime;
        DStack_a0 = (*pFVar12).dwHighDateTime;
        DStack_9c = pFVar12[1].dwLowDateTime;
        DStack_98 = pFVar12[1].dwHighDateTime;
        DStack_94 = pFVar12[2].dwLowDateTime;
        pFVar12 = *(FILETIME **)(puVar11 + 2);
        if (pFVar12 == *(FILETIME **)(puVar11 + 4)) {
          FUN_140473d60((longlong *)puVar11,pFVar12,&local_b8);
          param_2 = local_res10;
        }
        else {
          *pFVar12 = local_b8;
          pFVar12[1] = FStack_b0;
          FVar7.dwHighDateTime = DStack_a4;
          FVar7.dwLowDateTime = local_a8;
          FVar8.dwHighDateTime = DStack_9c;
          FVar8.dwLowDateTime = DStack_a0;
          pFVar12[2] = FVar7;
          pFVar12[3] = FVar8;
          FVar9.dwHighDateTime = DStack_94;
          FVar9.dwLowDateTime = DStack_98;
          pFVar12[4] = FVar9;
          *(longlong *)(puVar11 + 2) = *(longlong *)(puVar11 + 2) + 0x28;
          param_2 = local_res10;
        }
      }
      puVar5 = (undefined8 *)param_2[1];
      local_f0 = puVar11;
      if (puVar5 == (undefined8 *)param_2[2]) {
        FUN_140473f80(param_2,(longlong)puVar5,&local_f0);
      }
      else {
        *puVar5 = 0;
        puVar5[1] = 0;
        local_f0 = (uint *)FUN_140e361a4(0x18);
        if (local_f0 != (uint *)0x0) {
          local_f0[0] = 0;
          local_f0[1] = 0;
          local_f0[2] = 0;
          local_f0[3] = 0;
          local_f0[2] = 1;
          local_f0[3] = 1;
          *(undefined ***)local_f0 = std::_Ref_count<>::vftable;
          *(uint **)(local_f0 + 4) = puVar11;
        }
        *puVar5 = puVar11;
        puVar5[1] = local_f0;
        param_2[1] = param_2[1] + 0x10;
      }
      if (uVar21 != 0) {
        uVar21 = 0;
        local_res8[0] = 0;
        if (7 < local_c0) {
          pvVar15 = local_d8;
          if ((0xfff < local_c0 * 2 + 2) &&
             (pvVar15 = *(void **)((longlong)local_d8 + -8),
             0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar15);
        }
      }
      local_res20 = (uint *)((longlong)local_res20 + 1);
      local_res18 = local_res18 + 2;
    } while (local_res20 < local_e8);
  }
  if (puVar10 != (ulonglong *)0x0) {
    puVar19 = puVar10;
    if ((0xfff < ((longlong)plVar22 - (longlong)puVar10 & 0xfffffffffffffff0U)) &&
       (puVar19 = (ulonglong *)puVar10[-1],
       0x1f < (ulonglong)((longlong)puVar10 + (-8 - (longlong)puVar19)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar19);
  }
  if (7 < local_78) {
    pvVar15 = local_90[0];
    if ((0xfff < local_78 * 2 + 2) &&
       (pvVar15 = *(void **)((longlong)local_90[0] + -8),
       0x1f < (ulonglong)((longlong)local_90[0] + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar15);
  }
  return;
}


/* [VA: 0x140478cf0 | MOBILeditForensic.exe.c:745345] */
longlong * FUN_140478cf0(longlong *param_1,longlong param_2)

{
  char cVar1;
  ulonglong uVar2;
  code *pcVar3;
  ushort *puVar4;
  longlong *plVar5;
  code *pcVar6;
  longlong lVar7;
  code *pcVar8;
  uint uVar9;
  code *local_res10;
  undefined2 local_res18 [4];
  undefined4 local_res20;
  longlong local_a8;
  longlong lStack_a0;
  longlong local_98;
  longlong lStack_90;
  longlong local_88 [2];
  longlong local_78;
  ushort local_68 [8];
  longlong local_58;
  char local_48;
  
  local_res20 = 1;
  uVar2 = (ulonglong)*(ushort *)(*(longlong *)(param_2 + 8) + 6);
  if (uVar2 < 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (uVar2 - 2 < 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (uVar2 == 4) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (uVar2 - 5 < 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_a8 = *(longlong *)(param_2 + 8) + 0xf;
  lStack_a0 = uVar2 - 7;
  pcVar8 = (code *)0x0;
  local_res10 = FUN_140479380;
  pcVar6 = pcVar8;
  do {
    lVar7 = lStack_a0;
    FUN_140475a60(local_88,&local_res10,(undefined4 *)&local_a8);
    if (local_48 != '\0') {
      pcVar3 = (code *)FUN_140e361a4(0x78);
      pcVar6 = pcVar8;
      local_res10 = pcVar3;
      if (pcVar3 != (code *)0x0) {
        *(undefined8 *)pcVar3 = 0;
        *(undefined8 *)(pcVar3 + 8) = 0;
        *(undefined4 *)(pcVar3 + 8) = 1;
        *(undefined4 *)(pcVar3 + 0xc) = 1;
        *(undefined ***)pcVar3 = std::_Ref_count_obj2<>::vftable;
        FUN_1403177f0((undefined2 *)(pcVar3 + 0x10));
        pcVar6 = pcVar3;
      }
      pcVar3 = pcVar6 + 0x10;
      *param_1 = (longlong)pcVar3;
      param_1[1] = (longlong)pcVar6;
      local_res20 = 3;
      if (local_78 != 0) {
        puVar4 = FUN_14030c090(local_res18,0x103);
        plVar5 = FUN_140318580((longlong)pcVar3,*puVar4);
        pcVar6 = pcVar8;
        if (plVar5 != (longlong *)0x0) {
          pcVar6 = (code *)__RTDynamicCast(*plVar5,0,&newapi::CEntryPart::RTTI_Type_Descriptor,
                                           &newapi::CNumberEntryPart::RTTI_Type_Descriptor,0);
        }
        lVar7 = FUN_140473300(&local_res10,(longlong)pcVar6);
        FUN_140476850(lVar7,local_88);
        pcVar3 = (code *)*param_1;
      }
      if (local_58 != 0) {
        puVar4 = FUN_14030c090(local_res18,0x217);
        plVar5 = FUN_140318580((longlong)pcVar3,*puVar4);
        if (plVar5 != (longlong *)0x0) {
          pcVar8 = (code *)__RTDynamicCast(*plVar5,0,&newapi::CEntryPart::RTTI_Type_Descriptor,
                                           &newapi::CTextEntryPart::RTTI_Type_Descriptor,0);
        }
        lVar7 = FUN_140473360(&local_res10,(longlong)pcVar8);
        FUN_14031c890(lVar7,local_68);
      }
      cVar1 = FUN_14031ba50(*param_1);
      if (cVar1 == '\0') {
        *(bool *)(*param_1 + 1) = **(short **)(param_2 + 8) == 0;
        if (local_48 != '\0') {
          FUN_1400ec810((longlong *)local_68);
          FUN_1400ec810(local_88);
        }
        return param_1;
      }
      FUN_1401b5a90((longlong)param_1);
      FUN_140476030(local_88);
      break;
    }
    uVar9 = (int)pcVar6 + 1;
    pcVar6 = (code *)(ulonglong)uVar9;
    if (lVar7 == 0) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    local_a8 = local_a8 + 1;
    lStack_a0 = lStack_a0 + -1;
    local_98 = local_a8;
    lStack_90 = lStack_a0;
  } while ((int)uVar9 < 7);
                    // WARNING: Subroutine does not return
  _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
}


/* [VA: 0x140478fa0 | MOBILeditForensic.exe.c:745465] */
ushort * FUN_140478fa0(ushort *param_1,longlong *param_2)

{
  byte *pbVar1;
  char cVar2;
  byte bVar3;
  byte *pbVar4;
  void *pvVar5;
  ulonglong uVar6;
  undefined1 local_res10 [24];
  
  if (param_2[1] == 0) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  cVar2 = *(char *)*param_2;
  *param_2 = (longlong)((char *)*param_2 + 1);
  param_2[1] = param_2[1] + -1;
  if (param_2[1] == 0) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  bVar3 = *(byte *)*param_2;
  uVar6 = (ulonglong)bVar3;
  *param_2 = (longlong)((byte *)*param_2 + 1);
  param_2[1] = param_2[1] + -1;
  if ((ulonglong)param_2[1] < uVar6) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pbVar4 = (byte *)*param_2;
  *param_2 = (longlong)(pbVar4 + uVar6);
  param_2[1] = param_2[1] - uVar6;
  if (cVar2 != '\0') {
    if (cVar2 != '\x01') {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    if ((bVar3 & 1) == 0) {
      if (uVar6 <= (ulonglong)param_2[1]) {
        pvVar5 = (void *)*param_2;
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
        FUN_1400e7d70((undefined8 *)param_1,pvVar5,(ulonglong)(bVar3 >> 1));
        return param_1;
      }
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pbVar1 = pbVar4 + uVar6;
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
  if (pbVar4 == pbVar1) {
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 7;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    *param_1 = 0;
    return param_1;
  }
  FUN_1404734a0(param_1,pbVar4,pbVar1,(longlong)pbVar1 - (longlong)pbVar4);
  return param_1;
}


/* [VA: 0x140479130 | MOBILeditForensic.exe.c:745566] */
ulonglong * FUN_140479130(ulonglong *param_1,longlong *param_2)

{
  ulonglong uVar1;
  byte bVar2;
  byte *pbVar3;
  ulonglong _Size;
  undefined8 uVar4;
  char *pcVar5;
  char *pcVar6;
  undefined1 local_res10 [8];
  uint local_res18 [4];
  byte *local_138;
  ulonglong uStack_130;
  ulonglong local_128;
  ulonglong uStack_120;
  byte local_114 [28];
  undefined1 local_f8 [40];
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  undefined8 local_b8;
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
  
  pbVar3 = (byte *)*param_2;
  if (param_2[1] == 0) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_138 = pbVar3 + 1;
  uStack_130 = param_2[1] + -1;
  *param_2 = (longlong)local_138;
  param_2[1] = uStack_130;
  bVar2 = *pbVar3;
  if (1 < bVar2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pcVar6 = (char *)*param_2;
  _Size = param_2[1];
  if (bVar2 == 0) {
    pcVar5 = pcVar6 + _Size;
    for (; pcVar6 != pcVar5; pcVar6 = pcVar6 + 1) {
      if (*pcVar6 != '\0') {
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
    }
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 7;
    *(undefined2 *)param_1 = 0;
  }
  else {
    memmove(local_114,pcVar6,_Size);
    uVar1 = (ulonglong)local_114[0] + 2;
    if (_Size < uVar1) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    local_138 = (byte *)(pcVar6 + uVar1);
    uStack_130 = _Size - uVar1;
    *param_2 = (longlong)local_138;
    param_2[1] = uStack_130;
    pcVar6 = (char *)*param_2;
    pcVar5 = pcVar6 + param_2[1];
    for (; pcVar6 != pcVar5; pcVar6 = pcVar6 + 1) {
      if (*pcVar6 != '\0') {
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
    }
    local_114[0] = local_114[0] + 1;
    uStack_c8 = 0;
    local_c0 = 0;
    local_b8 = 7;
    local_d0 = 0;
    uStack_a0 = 0;
    local_98 = 0;
    uStack_90 = 7;
    local_a8 = 0;
    uStack_80 = 0;
    local_78 = 0;
    uStack_70 = 7;
    local_88 = 0;
    uStack_60 = 0;
    local_58 = 0;
    uStack_50 = 0xf;
    local_68 = 0;
    local_res18[0] = 0;
    uStack_130 = 0;
    local_128 = 0;
    uStack_120 = 7;
    local_138 = (byte *)0x0;
    uVar4 = FUN_1411e9b60(local_f8,local_114,1,local_res18,(longlong *)&local_138);
    if ((int)uVar4 != 0) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    *param_1 = (ulonglong)local_138;
    param_1[1] = uStack_130;
    param_1[2] = local_128;
    param_1[3] = uStack_120;
    local_128 = 0;
    uStack_120 = 7;
    local_138 = (byte *)((ulonglong)local_138 & 0xffffffffffff0000);
    FUN_1404763f0((longlong)local_f8);
  }
  return param_1;
}


/* [VA: 0x140479380 | MOBILeditForensic.exe.c:745691] */
ulonglong * FUN_140479380(ulonglong *param_1,longlong *param_2)

{
  ulonglong uVar1;
  void *pvVar2;
  ulonglong *puVar3;
  ulonglong *puVar4;
  void *pvVar5;
  undefined1 local_res10 [8];
  longlong local_78;
  longlong lStack_70;
  longlong local_68 [2];
  undefined2 local_58;
  undefined6 uStack_56;
  undefined8 local_48;
  ulonglong uStack_40;
  ushort local_38;
  undefined6 uStack_36;
  undefined8 local_28;
  ulonglong uStack_20;
  
  if ((ulonglong)param_2[1] < 0x17) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_68[0] = *param_2;
  local_68[1] = 0x17;
  local_78 = local_68[0] + 0x17;
  lStack_70 = param_2[1] - 0x17;
  *param_2 = local_78;
  param_2[1] = lStack_70;
  if ((ulonglong)param_2[1] < 0x14) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  puVar3 = (ulonglong *)FUN_140478fa0(&local_38,&local_78);
  puVar4 = FUN_140479130((ulonglong *)&local_58,local_68);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar1 = puVar4[1];
  *param_1 = *puVar4;
  param_1[1] = uVar1;
  uVar1 = puVar4[3];
  param_1[2] = puVar4[2];
  param_1[3] = uVar1;
  puVar4[3] = 7;
  puVar4[2] = 0;
  *(undefined2 *)puVar4 = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  uVar1 = puVar3[1];
  param_1[4] = *puVar3;
  param_1[5] = uVar1;
  uVar1 = puVar3[3];
  param_1[6] = puVar3[2];
  param_1[7] = uVar1;
  puVar3[2] = 0;
  puVar3[3] = 7;
  *(ushort *)puVar3 = 0;
  if (7 < uStack_40) {
    pvVar2 = (void *)CONCAT62(uStack_56,local_58);
    pvVar5 = pvVar2;
    if ((0xfff < uStack_40 * 2 + 2) &&
       (pvVar5 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  local_48 = 0;
  uStack_40 = 7;
  local_58 = 0;
  if (7 < uStack_20) {
    pvVar2 = (void *)CONCAT62(uStack_36,local_38);
    pvVar5 = pvVar2;
    if ((0xfff < uStack_20 * 2 + 2) &&
       (pvVar5 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  local_28 = 0;
  uStack_20 = 7;
  local_38 = 0;
  if ((param_1[2] == 0) && (param_1[6] == 0)) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  return param_1;
}


/* [VA: 0x140479590 | MOBILeditForensic.exe.c:745791] */
longlong * FUN_140479590(longlong *param_1,longlong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  byte bVar3;
  longlong *plVar4;
  byte bVar5;
  ulonglong uVar6;
  byte *pbVar7;
  char cVar8;
  int iVar9;
  undefined1 local_res10 [8];
  
  iVar9 = 0;
  lVar1 = *(longlong *)(param_2 + 8);
  uVar6 = (ulonglong)*(ushort *)(lVar1 + 6);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  pbVar7 = (byte *)(lVar1 + 8);
  do {
    if (uVar6 == 0) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    uVar6 = uVar6 - 1;
    bVar3 = *pbVar7 >> 4;
    bVar5 = *pbVar7 & 0xf;
    if (bVar5 < 10) {
      uVar2 = param_1[2];
      if (uVar2 < (ulonglong)param_1[3]) {
        param_1[2] = uVar2 + 1;
        plVar4 = param_1;
        if (0xf < (ulonglong)param_1[3]) {
          plVar4 = (longlong *)*param_1;
        }
        *(byte *)((longlong)plVar4 + uVar2) = bVar5 + 0x30;
        *(undefined1 *)((longlong)plVar4 + uVar2 + 1) = 0;
      }
      else {
        FUN_140305c00(param_1,1,(ulonglong)param_1 & 0xff,bVar5 + 0x30);
      }
    }
    else if ((bVar5 != 10) || (iVar9 != 0)) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    if (9 < bVar3) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    cVar8 = bVar3 + 0x30;
    uVar2 = param_1[2];
    if (uVar2 < (ulonglong)param_1[3]) {
      param_1[2] = uVar2 + 1;
      plVar4 = param_1;
      if (0xf < (ulonglong)param_1[3]) {
        plVar4 = (longlong *)*param_1;
      }
      *(char *)((longlong)plVar4 + uVar2) = cVar8;
      *(undefined1 *)((longlong)plVar4 + uVar2 + 1) = 0;
    }
    else {
      FUN_140305c00(param_1,1,(ulonglong)param_1 & 0xff,cVar8);
    }
    iVar9 = iVar9 + 1;
    pbVar7 = pbVar7 + 1;
  } while (iVar9 < 8);
  return param_1;
}


/* [VA: 0x140479720 | MOBILeditForensic.exe.c:745867] */
longlong * FUN_140479720(longlong *param_1,longlong param_2)

{
  undefined2 uVar1;
  uint uVar2;
  void *pvVar3;
  int iVar4;
  bool bVar5;
  uint *puVar6;
  QTime *pQVar7;
  QDate *pQVar8;
  __int64 _Var9;
  undefined8 *puVar10;
  longlong lVar11;
  void *pvVar12;
  undefined8 *******pppppppuVar13;
  ulonglong uVar14;
  undefined8 *puVar15;
  ulonglong uVar16;
  uint uVar17;
  undefined4 uVar18;
  undefined8 *local_res10;
  uint local_res18;
  undefined2 local_res1c;
  QDateTime local_res20 [8];
  uint *local_128;
  ulonglong uStack_120;
  uint *local_118;
  ulonglong uStack_110;
  undefined2 local_108 [10];
  undefined4 local_f4;
  undefined4 local_ec;
  undefined8 ******local_e0 [2];
  longlong local_d0;
  ulonglong local_c8;
  undefined8 ******local_b8 [3];
  ulonglong local_a0;
  undefined8 ******local_98 [2];
  longlong local_88;
  ulonglong local_80;
  undefined1 local_78;
  undefined7 uStack_77;
  undefined8 local_68;
  ulonglong uStack_60;
  
  puVar15 = (undefined8 *)0x0;
  uVar18 = 0;
  lVar11 = *(longlong *)(param_2 + 8);
  uVar14 = (ulonglong)*(ushort *)(lVar11 + 6);
  if (uVar14 < 4) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (uVar14 == 4) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  switch(*(undefined1 *)(lVar11 + 0xc)) {
  case 0:
    uVar18 = 0xffffffff;
    break;
  case 1:
    break;
  case 2:
    uVar18 = 1;
    break;
  case 3:
    uVar18 = 2;
    break;
  case 4:
  case 5:
    uVar18 = 3;
    break;
  default:
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_res10 = (undefined8 *)CONCAT44(local_res10._4_4_,uVar18);
  if (uVar14 == 5) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_128 = (uint *)(lVar11 + 0xe);
  if (uVar14 - 6 < 0xd9) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  puVar6 = (uint *)(lVar11 + 0xe7);
  uVar14 = uVar14 - 0xdf;
  uStack_120 = 0xd9;
  local_118 = puVar6;
  uStack_110 = uVar14;
  FUN_140479c20(local_108,(longlong *)&local_128,(int *)&local_res10);
  iVar4 = (int)local_res10;
  if ((int)local_res10 - 2U < 2) {
    while ((uVar14 != 0 && ((char)*puVar6 == '\0'))) {
      if (uVar14 == 0) {
                    // WARNING: Subroutine does not return
        _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
      uVar14 = uStack_110 - 1;
      puVar6 = (uint *)((longlong)puVar6 + 1);
      local_128 = puVar6;
      uStack_120 = uVar14;
      local_118 = puVar6;
      uStack_110 = uVar14;
    }
    if (uVar14 < 7) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    uVar2 = *puVar6;
    uVar1 = (undefined2)puVar6[1];
    local_res1c._1_1_ = (byte)((ushort)uVar1 >> 8);
    uVar17 = (uint)local_res1c._1_1_;
    local_res18 = uVar2;
    local_res1c = uVar1;
    pQVar7 = (QTime *)QTime::QTime((QTime *)&local_res10,uVar2 >> 0x18,(uint)(byte)uVar1,uVar17,0);
    pQVar8 = (QDate *)QDate::QDate((QDate *)&local_118,(uVar2 & 0xff) + 0x7bc,
                                   local_res18 >> 8 & 0xff,local_res18 >> 0x10 & 0xff);
    QDateTime::QDateTime(local_res20,pQVar8,pQVar7,0);
    bVar5 = QDateTime::isValid(local_res20);
    if (bVar5) {
      _Var9 = QDateTime::toSecsSinceEpoch(local_res20);
      local_ec = (undefined4)_Var9;
    }
    QDateTime::~QDateTime(local_res20);
  }
  if ((local_88 == 0) && (local_d0 == 0)) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  puVar10 = (undefined8 *)FUN_140e361a4(0x1d0);
  local_res10 = puVar10;
  if (puVar10 != (undefined8 *)0x0) {
    *puVar10 = 0;
    puVar10[1] = 0;
    *(undefined4 *)(puVar10 + 1) = 1;
    *(undefined4 *)((longlong)puVar10 + 0xc) = 1;
    *puVar10 = std::_Ref_count_obj2<>::vftable;
    FUN_141223390(puVar10 + 2,0);
    puVar10[2] = newapi::CMessage::vftable;
    puVar15 = puVar10;
  }
  *param_1 = (longlong)(puVar15 + 2);
  param_1[1] = (longlong)puVar15;
  pppppppuVar13 = local_98;
  if (7 < local_80) {
    pppppppuVar13 = (undefined8 *******)local_98[0];
  }
  uVar14 = 0xffffffffffffffff;
  uVar16 = 0xffffffffffffffff;
  do {
    uVar16 = uVar16 + 1;
  } while (*(short *)((longlong)pppppppuVar13 + uVar16 * 2) != 0);
  FUN_14026b180(puVar15 + 0x20,pppppppuVar13,uVar16);
  *(uint *)((longlong)puVar15 + 0x1c) = *(uint *)((longlong)puVar15 + 0x1c) | 0x10;
  lVar11 = *param_1;
  pppppppuVar13 = local_b8;
  if (7 < local_a0) {
    pppppppuVar13 = (undefined8 *******)local_b8[0];
  }
  uVar16 = 0xffffffffffffffff;
  do {
    uVar16 = uVar16 + 1;
  } while (*(short *)((longlong)pppppppuVar13 + uVar16 * 2) != 0);
  FUN_14026b180((longlong *)(lVar11 + 0xd0),pppppppuVar13,uVar16);
  puVar6 = (uint *)(lVar11 + 0xc);
  *puVar6 = *puVar6 | 0x10;
  if (iVar4 == 0) {
    lVar11 = *param_1;
    pppppppuVar13 = local_e0;
    if (7 < local_c8) {
      pppppppuVar13 = (undefined8 *******)local_e0[0];
    }
    do {
      uVar14 = uVar14 + 1;
    } while (*(short *)((longlong)pppppppuVar13 + uVar14 * 2) != 0);
LAB_140479aca:
    FUN_14026b180((longlong *)(lVar11 + 0x30),pppppppuVar13,uVar14);
    *(uint *)(lVar11 + 0xc) = *(uint *)(lVar11 + 0xc) | 0x10;
    *(undefined4 *)(*param_1 + 400) = local_f4;
    lVar11 = *param_1;
    *(undefined4 *)(lVar11 + 0x28) = 1;
  }
  else {
    if (iVar4 == 1) {
      lVar11 = *param_1;
      pppppppuVar13 = local_e0;
      if (7 < local_c8) {
        pppppppuVar13 = (undefined8 *******)local_e0[0];
      }
      do {
        uVar14 = uVar14 + 1;
      } while (*(short *)((longlong)pppppppuVar13 + uVar14 * 2) != 0);
      goto LAB_140479aca;
    }
    if (iVar4 == 2) {
      pppppppuVar13 = local_e0;
      if (7 < local_c8) {
        pppppppuVar13 = (undefined8 *******)local_e0[0];
      }
      FUN_1404768d0(*param_1,pppppppuVar13);
      *(undefined4 *)(*param_1 + 0x194) = local_ec;
      lVar11 = *param_1;
      *(undefined4 *)(lVar11 + 0x28) = 3;
    }
    else {
      if (iVar4 != 3) goto LAB_140479af5;
      pppppppuVar13 = local_e0;
      if (7 < local_c8) {
        pppppppuVar13 = (undefined8 *******)local_e0[0];
      }
      FUN_1404768d0(*param_1,pppppppuVar13);
      *(undefined4 *)(*param_1 + 0x194) = local_ec;
      lVar11 = *param_1;
      *(undefined4 *)(lVar11 + 0x28) = 2;
    }
  }
  *(uint *)(lVar11 + 0xc) = *(uint *)(lVar11 + 0xc) | 0x10;
LAB_140479af5:
  if (0xf < uStack_60) {
    pvVar3 = (void *)CONCAT71(uStack_77,local_78);
    pvVar12 = pvVar3;
    if ((0xfff < uStack_60 + 1) &&
       (pvVar12 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  local_68 = 0;
  uStack_60 = 0xf;
  local_78 = 0;
  FUN_1400ec810((longlong *)local_98);
  FUN_1400ec810((longlong *)local_b8);
  FUN_1400ec810((longlong *)local_e0);
  return param_1;
}


/* [VA: 0x140479c20 | MOBILeditForensic.exe.c:746110] */
undefined2 * FUN_140479c20(undefined2 *param_1,longlong *param_2,int *param_3)

{
  ulonglong uVar1;
  byte ******ppppppbVar2;
  ulonglong uVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  longlong local_res10;
  byte *****local_50;
  longlong lStack_48;
  ulonglong local_40;
  ulonglong local_38;
  
  if ((ulonglong)param_2[1] < 0xc) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pbVar6 = (byte *)*param_2;
  local_50 = (byte *****)(pbVar6 + 0xc);
  lStack_48 = param_2[1] - 0xc;
  *param_2 = (longlong)local_50;
  param_2[1] = lStack_48;
  if ((ulonglong)*pbVar6 == 0) {
    pbVar5 = pbVar6 + 0xc;
    for (; pbVar6 != pbVar5; pbVar6 = pbVar6 + 1) {
      if (*pbVar6 != 0) {
                    // WARNING: Subroutine does not return
        _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
    }
  }
  else {
    uVar3 = (ulonglong)*pbVar6 + 1;
    if (0xc < uVar3) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    pbVar5 = pbVar6 + uVar3;
    pbVar7 = pbVar5 + (0xc - uVar3);
    for (; pbVar5 != pbVar7; pbVar5 = pbVar5 + 1) {
      if (*pbVar5 != 0) {
                    // WARNING: Subroutine does not return
        _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
    }
    pbVar5 = pbVar6 + uVar3;
    local_50 = (byte *****)0x0;
    lStack_48 = 0;
    local_40 = 0;
    local_38 = 0;
    if (pbVar6 != pbVar5) {
      FUN_14041fba0((ulonglong *)&local_50,pbVar6,pbVar5,(longlong)pbVar5 - (longlong)pbVar6);
      goto LAB_140479d26;
    }
  }
  lStack_48 = 0;
  local_40 = 0;
  local_38 = 0xf;
  local_50 = (byte *****)0x0;
LAB_140479d26:
  uVar3 = local_40;
  pbVar6 = (byte *)*param_2;
  ppppppbVar2 = &local_50;
  if (0xf < local_38) {
    ppppppbVar2 = (byte ******)local_50;
  }
  FUN_1404756f0(&local_50,&local_res10,(longlong)((longlong)ppppppbVar2 + local_40),pbVar6,
                pbVar6 + param_2[1]);
  do {
    if (local_40 == 0) {
LAB_140479eea:
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    ppppppbVar2 = &local_50;
    if (0xf < local_38) {
      ppppppbVar2 = (byte ******)local_50;
    }
    uVar1 = local_40 - 1;
    if (*(byte *)((longlong)ppppppbVar2 + uVar1) != 0) {
      if (local_40 != 0) {
        if (*param_3 == -1) {
          iVar4 = 1;
          if ((*pbVar6 & 3) == 1) {
            iVar4 = 3;
          }
          *param_3 = iVar4;
        }
        *(undefined8 *)(param_1 + 0x14) = 0;
        *(undefined8 *)(param_1 + 0x18) = 0;
        *(undefined8 *)(param_1 + 0x1c) = 0;
        *(undefined8 *)(param_1 + 0x20) = 7;
        param_1[0x14] = 0;
        *(undefined8 *)(param_1 + 0x28) = 0;
        *(undefined8 *)(param_1 + 0x2c) = 0;
        *(undefined8 *)(param_1 + 0x30) = 0;
        *(undefined8 *)(param_1 + 0x34) = 7;
        param_1[0x28] = 0;
        *(undefined8 *)(param_1 + 0x38) = 0;
        *(undefined8 *)(param_1 + 0x3c) = 0;
        *(undefined8 *)(param_1 + 0x40) = 0;
        *(undefined8 *)(param_1 + 0x44) = 7;
        param_1[0x38] = 0;
        *(undefined8 *)(param_1 + 0x48) = 0;
        *(undefined8 *)(param_1 + 0x4c) = 0;
        *(undefined8 *)(param_1 + 0x50) = 0;
        *(undefined8 *)(param_1 + 0x54) = 0xf;
        *(undefined1 *)(param_1 + 0x48) = 0;
        if (uVar3 == 0) {
          ppppppbVar2 = &local_50;
          if (0xf < local_38) {
            ppppppbVar2 = (byte ******)local_50;
          }
          uVar3 = FUN_1411e9690(param_1,(byte *)ppppppbVar2,*param_3);
          iVar4 = (int)uVar3;
        }
        else {
          ppppppbVar2 = &local_50;
          if (0xf < local_38) {
            ppppppbVar2 = (byte ******)local_50;
          }
          uVar3 = FUN_1411e9590(param_1,(byte *)ppppppbVar2,local_40,local_40 - uVar3,*param_3);
          iVar4 = (int)uVar3;
        }
        if (iVar4 == 0) {
          if (0xf < local_38) {
            ppppppbVar2 = (byte ******)local_50;
            if ((0xfff < local_38 + 1) &&
               (ppppppbVar2 = (byte ******)local_50[-1],
               (byte *)0x1f < (byte *)((longlong)local_50 + (-8 - (longlong)ppppppbVar2)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(ppppppbVar2);
          }
          return param_1;
        }
                    // WARNING: Subroutine does not return
        _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
      goto LAB_140479eea;
    }
    local_40 = uVar1;
    ppppppbVar2 = &local_50;
    if (0xf < local_38) {
      ppppppbVar2 = (byte ******)local_50;
    }
    *(byte *)((longlong)ppppppbVar2 + uVar1) = 0;
  } while( true );
}


/* [VA: 0x140479f40 | MOBILeditForensic.exe.c:746266] */
ulonglong * FUN_140479f40(ulonglong *param_1,longlong *param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  byte *pbVar3;
  char *pcVar4;
  byte *pbVar5;
  char *pcVar6;
  undefined1 local_res10 [24];
  
  pbVar5 = (byte *)*param_2;
  uVar2 = param_2[1];
  if ((ulonglong)*pbVar5 == 0) {
    pbVar3 = pbVar5 + uVar2;
    for (; pbVar5 != pbVar3; pbVar5 = pbVar5 + 1) {
      if (*pbVar5 != 0) {
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
    }
    *param_1 = 0;
    param_1[1] = 0;
  }
  else {
    uVar1 = (ulonglong)*pbVar5 + 1;
    if (uVar2 < uVar1) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    *param_2 = (longlong)(pbVar5 + uVar1);
    param_2[1] = uVar2 - uVar1;
    pcVar4 = (char *)*param_2;
    pcVar6 = pcVar4 + param_2[1];
    for (; pcVar4 != pcVar6; pcVar4 = pcVar4 + 1) {
      if (*pcVar4 != '\0') {
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
    }
    pbVar3 = pbVar5 + uVar1;
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    if (pbVar5 != pbVar3) {
      FUN_14041fba0(param_1,pbVar5,pbVar3,(longlong)pbVar3 - (longlong)pbVar5);
      return param_1;
    }
  }
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  return param_1;
}


/* [VA: 0x14047a040 | MOBILeditForensic.exe.c:746324] */
longlong * FUN_14047a040(longlong *param_1,longlong param_2)

{
  char *pcVar1;
  longlong lVar2;
  char *pcVar3;
  undefined8 *puVar4;
  longlong lVar5;
  short ****ppppsVar6;
  short ****ppppsVar7;
  char *pcVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  longlong lVar11;
  longlong lVar12;
  undefined8 *local_res10;
  short ***local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  ulonglong uStack_38;
  
  lVar2 = *(longlong *)(param_2 + 8);
  uVar10 = (ulonglong)*(ushort *)(lVar2 + 6);
  if (uVar10 < 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  uVar9 = (ulonglong)*(ushort *)(lVar2 + 8);
  if (uVar9 == 0) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (uVar10 - 2 < 0x50) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pcVar3 = (char *)(lVar2 + 0x5a);
  if (0x50 < uVar9 * 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pcVar8 = (char *)(lVar2 + 10 + uVar9 * 2);
  local_50 = (short ***)0x0;
  uStack_48 = 0;
  local_40 = 0;
  uStack_38 = 0;
  FUN_1400e7d70(&local_50,(void *)(lVar2 + 10),uVar9);
  pcVar1 = pcVar8 + uVar9 * -2 + 0x50;
  for (; pcVar8 != pcVar1; pcVar8 = pcVar8 + 1) {
    if (*pcVar8 != '\0') {
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
  }
  if (uVar10 - 0x52 < 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  for (; pcVar3 != (char *)(lVar2 + 0x5c); pcVar3 = pcVar3 + 1) {
    if (*pcVar3 != '\0') {
                    // WARNING: Subroutine does not return
      _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
  }
  if (uVar10 - 0x54 < 8) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (uVar10 == 0x5c) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (*(char *)(lVar2 + 100) == '\0') {
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  puVar4 = (undefined8 *)FUN_140e361a4(0x228);
  local_res10 = puVar4;
  if (puVar4 == (undefined8 *)0x0) {
    puVar4 = (undefined8 *)0x0;
  }
  else {
    *puVar4 = 0;
    puVar4[1] = 0;
    *(undefined4 *)(puVar4 + 1) = 1;
    *(undefined4 *)((longlong)puVar4 + 0xc) = 1;
    *puVar4 = std::_Ref_count_obj2<>::vftable;
    FUN_141225000(puVar4 + 2,0);
    puVar4[2] = newapi::COrganizerItem::vftable;
  }
  param_1[1] = 0;
  *param_1 = (longlong)(puVar4 + 2);
  param_1[1] = (longlong)puVar4;
  if (*(int *)(puVar4 + 0x41) != 1) {
    *(uint *)((longlong)puVar4 + 0x1c) = *(uint *)((longlong)puVar4 + 0x1c) | 0x10;
    *(undefined4 *)(puVar4 + 0x41) = 1;
  }
  lVar2 = *param_1;
  ppppsVar7 = &local_50;
  if (7 < uStack_38) {
    ppppsVar7 = (short ****)local_50;
  }
  uVar10 = 0xffffffffffffffff;
  lVar5 = -1;
  do {
    lVar5 = lVar5 + 1;
  } while (*(short *)((longlong)ppppsVar7 + lVar5 * 2) != 0);
  lVar11 = *(longlong *)(lVar2 + 0x68);
  lVar12 = lVar2 + 0x58;
  if (7 < *(ulonglong *)(lVar2 + 0x70)) {
    lVar12 = *(longlong *)(lVar2 + 0x58);
  }
  if (lVar11 == lVar5) {
    if (lVar11 != 0) {
      ppppsVar6 = ppppsVar7;
      do {
        if (*(short *)((lVar12 - (longlong)ppppsVar7) + (longlong)ppppsVar6) != *(short *)ppppsVar6)
        goto LAB_14047a236;
        ppppsVar6 = (short ****)((longlong)ppppsVar6 + 2);
        lVar11 = lVar11 + -1;
      } while (lVar11 != 0);
    }
  }
  else {
LAB_14047a236:
    *(uint *)(lVar2 + 0xc) = *(uint *)(lVar2 + 0xc) | 0x10;
    do {
      uVar10 = uVar10 + 1;
    } while (*(short *)((longlong)ppppsVar7 + uVar10 * 2) != 0);
    FUN_14026b180((longlong *)(lVar2 + 0x58),ppppsVar7,uVar10);
  }
  if (7 < uStack_38) {
    ppppsVar7 = (short ****)local_50;
    if ((0xfff < uStack_38 * 2 + 2) &&
       (ppppsVar7 = (short ****)local_50[-1],
       0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)ppppsVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppsVar7);
  }
  return param_1;
}


/* [VA: 0x14047a390 | MOBILeditForensic.exe.c:746470] */
longlong * FUN_14047a390(longlong *param_1,longlong param_2)

{
  byte bVar1;
  char cVar2;
  longlong lVar3;
  longlong *plVar4;
  ulonglong uVar5;
  char *pcVar6;
  char *pcVar7;
  byte bVar8;
  longlong lVar9;
  byte local_res10 [8];
  
  lVar3 = *(longlong *)(param_2 + 8);
  uVar5 = (ulonglong)*(ushort *)(lVar3 + 6);
  if (uVar5 == 0) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pcVar7 = (char *)(lVar3 + 9);
  if (1 < *(byte *)(lVar3 + 8)) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  if (uVar5 - 1 < 8) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  lVar9 = 8;
  if (uVar5 != 9) {
    bVar1 = *(byte *)(lVar3 + 0x11);
    if (bVar1 == 0) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    bVar8 = 0;
    pcVar6 = pcVar7;
    if (bVar1 != 0) {
      do {
        if (lVar9 == 0) {
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
        }
        pcVar6 = pcVar7 + 1;
        lVar9 = lVar9 + -1;
        cVar2 = *pcVar7;
        if (9 < (byte)(cVar2 - 0x30U)) {
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
        }
        uVar5 = param_1[2];
        if (uVar5 < (ulonglong)param_1[3]) {
          param_1[2] = uVar5 + 1;
          plVar4 = param_1;
          if (0xf < (ulonglong)param_1[3]) {
            plVar4 = (longlong *)*param_1;
          }
          *(char *)((longlong)plVar4 + uVar5) = cVar2;
          *(undefined1 *)((longlong)plVar4 + uVar5 + 1) = 0;
        }
        else {
          FUN_140305c00(param_1,1,(ulonglong)local_res10[0],cVar2);
        }
        bVar8 = bVar8 + 1;
        pcVar7 = pcVar6;
      } while (bVar8 < bVar1);
    }
    pcVar7 = pcVar6 + lVar9;
    while( true ) {
      if (pcVar6 == pcVar7) {
        return param_1;
      }
      if (*pcVar6 != '\0') break;
      pcVar6 = pcVar6 + 1;
    }
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
}


/* [VA: 0x14047a5a0 | MOBILeditForensic.exe.c:746560] */
ulonglong FUN_14047a5a0(short *param_1,ulonglong *param_2)

{
  short *psVar1;
  undefined8 *puVar2;
  longlong lVar3;
  short *psVar4;
  short *psVar5;
  ulonglong uVar6;
  short *psVar7;
  longlong local_res10;
  short *local_18;
  longlong *local_10;
  
  psVar5 = (short *)*param_2;
  do {
    psVar7 = (short *)*param_2;
    psVar1 = (short *)param_2[1];
    if (psVar7 < psVar1) {
      if ((psVar7 != psVar5) && (psVar5 <= psVar7)) {
LAB_14047a70b:
        return CONCAT71((int7)((ulonglong)psVar5 >> 8),1);
      }
LAB_14047a5ee:
      if (psVar1 <= psVar5) goto LAB_14047a70b;
    }
    else if ((psVar7 != psVar5) && (psVar5 <= psVar7)) {
      if (psVar5 != psVar1) goto LAB_14047a5ee;
      goto LAB_14047a70b;
    }
    if (*psVar5 == -1) goto LAB_14047a70b;
    local_10 = (longlong *)(param_1 + 0x10);
    local_res10 = ((longlong)psVar5 - *local_10 >> 1) * 2;
    local_18 = psVar5;
    uVar6 = FUN_14047b200((longlong)param_1,(longlong *)&local_18,param_2);
    if ((char)uVar6 == '\0') {
LAB_14047a707:
      return uVar6 & 0xffffffffffffff00;
    }
    puVar2 = *(undefined8 **)(param_1 + 8);
    if (puVar2 == *(undefined8 **)(param_1 + 0xc)) {
      psVar7 = (short *)FUN_140473a20((longlong *)(param_1 + 4),puVar2,&local_res10,
                                      (longlong *)&local_18);
    }
    else {
      FUN_140475600(param_1 + 4,puVar2,&local_res10,(longlong *)&local_18);
      psVar7 = *(short **)(param_1 + 8);
      *(short **)(param_1 + 8) = psVar7 + 0x10;
    }
    uVar6 = FUN_14047b660(param_1,psVar7);
    if ((char)uVar6 == '\0') goto LAB_14047a707;
    lVar3 = *local_10;
    psVar1 = (short *)param_2[1];
    psVar5 = (short *)(lVar3 + ((ulonglong)
                                (((longlong)local_18 - lVar3 >> 1) + 5 +
                                (*(longlong *)(psVar7 + 8) - *(longlong *)(psVar7 + 4) >> 1)) %
                               (ulonglong)(local_10[1] - lVar3 >> 1)) * 2);
    psVar4 = (short *)*param_2;
    if (psVar4 < psVar1) {
      if ((psVar4 != psVar5) && (psVar5 <= psVar4)) goto LAB_14047a70b;
LAB_14047a6d9:
      if (psVar1 <= psVar5) goto LAB_14047a70b;
    }
    else if ((psVar4 != psVar5) && (psVar5 <= psVar4)) {
      if (psVar5 != psVar1) goto LAB_14047a6d9;
      goto LAB_14047a70b;
    }
    psVar5 = (short *)(lVar3 + ((ulonglong)
                                ((*(longlong *)(psVar7 + 8) - *(longlong *)(psVar7 + 4) >> 1) +
                                ((longlong)local_18 - lVar3 >> 1)) %
                               (ulonglong)(local_10[1] - lVar3 >> 1)) * 2);
  } while( true );
}


/* [VA: 0x14047a730 | MOBILeditForensic.exe.c:746636] */
longlong * FUN_14047a730(longlong *param_1,longlong *param_2)

{
  char cVar1;
  ushort uVar2;
  ushort *puVar3;
  ulonglong uVar4;
  longlong *plVar5;
  char *pcVar6;
  longlong lVar7;
  char *pcVar8;
  int iVar9;
  char *pcVar10;
  byte local_res10 [8];
  
  iVar9 = 0;
  puVar3 = (ushort *)*param_2;
  if ((ulonglong)param_2[1] < 2) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  *param_2 = (longlong)(puVar3 + 1);
  param_2[1] = param_2[1] - 2;
  uVar2 = *puVar3;
  if ((ulonglong)param_2[1] < 8) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  pcVar10 = (char *)*param_2;
  lVar7 = 8;
  *param_2 = (longlong)(pcVar10 + 8);
  param_2[1] = param_2[1] - 8;
  pcVar6 = (char *)*param_2;
  pcVar8 = pcVar6 + param_2[1];
  for (; pcVar6 != pcVar8; pcVar6 = pcVar6 + 1) {
    if (*pcVar6 != '\0') {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
  }
  if ((2 < (ushort)(uVar2 - 1)) && (uVar2 < 9)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    if (uVar2 != 0) {
      do {
        if (lVar7 == 0) {
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
        }
        pcVar6 = pcVar10 + 1;
        lVar7 = lVar7 + -1;
        cVar1 = *pcVar10;
        if (9 < (byte)(cVar1 - 0x30U)) {
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
        }
        uVar4 = param_1[2];
        if (uVar4 < (ulonglong)param_1[3]) {
          param_1[2] = uVar4 + 1;
          plVar5 = param_1;
          if (0xf < (ulonglong)param_1[3]) {
            plVar5 = (longlong *)*param_1;
          }
          *(char *)((longlong)plVar5 + uVar4) = cVar1;
          *(undefined1 *)((longlong)plVar5 + uVar4 + 1) = 0;
        }
        else {
          FUN_140305c00(param_1,1,(ulonglong)local_res10[0],cVar1);
        }
        iVar9 = iVar9 + 1;
        pcVar10 = pcVar6;
      } while (iVar9 < (int)(uint)uVar2);
    }
    while( true ) {
      if (lVar7 == 0) {
        return param_1;
      }
      if (lVar7 == 0) break;
      pcVar6 = pcVar10 + 1;
      lVar7 = lVar7 + -1;
      cVar1 = *pcVar10;
      pcVar10 = pcVar6;
      if ((cVar1 != '\0') && (9 < (byte)(cVar1 - 0x30U))) {
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
      }
    }
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
}


/* [VA: 0x14047a9c0 | MOBILeditForensic.exe.c:746735] */
longlong * FUN_14047a9c0(longlong *param_1,longlong param_2)

{
  longlong lVar1;
  undefined1 local_res10 [24];
  longlong local_68 [3];
  undefined8 uStack_50;
  longlong local_48;
  longlong lStack_40;
  longlong local_38;
  longlong lStack_30;
  longlong local_28;
  longlong lStack_20;
  longlong local_18;
  longlong lStack_10;
  
  lVar1 = *(longlong *)(param_2 + 8);
  local_68[0] = lVar1 + 8;
  if ((ulonglong)*(ushort *)(lVar1 + 6) < 0x66) {
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
  }
  local_68[1] = 0x66;
  local_68[2] = lVar1 + 0x6e;
  if (0x65 < (ulonglong)*(ushort *)(lVar1 + 6) - 0x66) {
    uStack_50 = 0x66;
    local_68[1] = 0x66;
    FUN_14047a730(&local_48,local_68);
    FUN_14047a730(&local_28,local_68 + 2);
    if ((local_38 == 0) && (local_18 == 0)) {
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
    }
    *param_1 = local_48;
    param_1[1] = lStack_40;
    param_1[2] = local_38;
    param_1[3] = lStack_30;
    param_1[4] = local_28;
    param_1[5] = lStack_20;
    param_1[6] = local_18;
    param_1[7] = lStack_10;
    return param_1;
  }
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_res10,(ThrowInfo *)&DAT_1434a25e0);
}


/* [VA: 0x14047aae0 | MOBILeditForensic.exe.c:746784] */
undefined8 * FUN_14047aae0(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  void *pvVar2;
  
  uVar1 = param_2[1];
  pvVar2 = (void *)*param_2;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  FUN_1400e7d70(param_1,pvVar2,uVar1 >> 1);
  return param_1;
}


/* [VA: 0x14047ab20 | MOBILeditForensic.exe.c:746802] */
void * FUN_14047ab20(longlong param_1,longlong param_2,char *param_3)

{
  int *piVar1;
  QString *pQVar2;
  int iVar3;
  Data *pDVar4;
  char *pcVar5;
  code *pcVar6;
  undefined8 uVar7;
  Data *pDVar8;
  QListData *pQVar9;
  ulonglong uVar10;
  QDateTime *pQVar11;
  QDateTime *pQVar12;
  longlong *plVar13;
  QDateTime *pQVar14;
  QByteArray *pQVar15;
  void *pvVar16;
  size_t sVar17;
  undefined8 *puVar18;
  longlong lVar19;
  longlong lVar20;
  QString *this;
  void *pvVar21;
  QHashData *pQVar22;
  size_t sVar23;
  size_t sVar24;
  bool bVar25;
  QDateTime *local_res18;
  Data *local_res20;
  QTypedArrayData<> *local_168;
  QHashData *local_160;
  QTypedArrayData<> *local_158;
  longlong local_150;
  code *local_148;
  longlong *local_140;
  longlong *local_138;
  longlong *local_130;
  QDateTime local_128 [8];
  QListData local_120 [8];
  QString local_118 [8];
  QDateTime local_110 [8];
  QDateTime local_108 [16];
  undefined **local_f8 [12];
  void *local_98;
  size_t local_90;
  QString local_88 [80];
  
  pvVar21 = (void *)0x0;
  if ((((param_3 == (char *)0x0) || (param_2 == 0)) ||
      (pQVar22 = *(QHashData **)(param_2 + 0x10), pQVar22 == (QHashData *)0x0)) ||
     (lVar19 = *(longlong *)(param_2 + 8), lVar19 == 0)) {
    return (void *)0x1;
  }
  local_160 = pQVar22;
  local_150 = lVar19;
  FUN_1405963f0(&local_res20);
  if (*param_3 != '\0') {
    lVar19 = -1;
    do {
      lVar19 = lVar19 + 1;
    } while (param_3[lVar19] != '\0');
    local_168 = QString::fromAscii_helper(param_3,(int)lVar19);
    pQVar9 = FUN_140596ab0((QListData *)&local_158,(QString *)&local_168);
    pDVar8 = local_res20;
    pDVar4 = *(Data **)pQVar9;
    *(code **)pQVar9 = shared_null_exref;
    if (*(int *)local_res20 == 0) {
LAB_14047abfb:
      pQVar2 = (QString *)(local_res20 + ((longlong)*(int *)(local_res20 + 8) + 2) * 8);
      this = (QString *)(local_res20 + ((longlong)*(int *)(local_res20 + 0xc) + 2) * 8);
      local_res20 = pDVar4;
      while (this != pQVar2) {
        this = this + -8;
        QString::~QString(this);
      }
      QListData::dispose(pDVar8);
      pQVar22 = local_160;
      pDVar4 = local_res20;
    }
    else if (*(int *)local_res20 != -1) {
      LOCK();
      iVar3 = *(int *)local_res20;
      *(int *)local_res20 = *(int *)local_res20 + -1;
      UNLOCK();
      if (iVar3 == 1) goto LAB_14047abfb;
    }
    local_res20 = pDVar4;
    FUN_14010aaa0(&local_158);
    QString::~QString((QString *)&local_168);
    lVar19 = local_150;
  }
  uVar10 = FUN_1404ecd50(param_1,param_2);
  if (((char)uVar10 == '\0') || (uVar10 = FUN_1404ecd90(param_1,param_2), (char)uVar10 != '\0')) {
    uVar10 = FUN_1404ece30(param_1,param_2);
    if ((char)uVar10 == '\0') goto LAB_14047b0ac;
    plVar13 = *(longlong **)(param_1 + 0xb8);
    pcVar5 = *(char **)(lVar19 + 8);
    if (pcVar5 == (char *)0x0) {
      lVar20 = 0xffffffff;
    }
    else {
      lVar20 = -1;
      do {
        lVar20 = lVar20 + 1;
      } while (pcVar5[lVar20] != '\0');
    }
    local_158 = QString::fromAscii_helper(pcVar5,(int)lVar20);
    FUN_14059d180((longlong *)local_120,(QListData *)&local_res20,(QString *)&local_158);
    FUN_140c975e0(plVar13,&local_138,local_120);
    QString::~QString(local_118);
    FUN_14010aaa0((undefined8 *)local_120);
    QString::~QString((QString *)&local_158);
    if ((((byte)pQVar22[4] & 2) != 0) ||
       (local_res18 = (QDateTime *)((ulonglong)local_res18 & 0xffffffffffffff00),
       (*(byte *)(lVar19 + 0x54) & 2) != 0)) {
      local_res18 = (QDateTime *)CONCAT71(local_res18._1_7_,1);
    }
    local_140 = local_138;
    local_148 = *(code **)(*local_138 + 0x10);
    pcVar5 = *(char **)(lVar19 + 8);
    if (pcVar5 == (char *)0x0) {
      lVar19 = 0xffffffff;
    }
    else {
      lVar19 = -1;
      do {
        lVar19 = lVar19 + 1;
      } while (pcVar5[lVar19] != '\0');
    }
    local_168 = QString::fromAscii_helper(pcVar5,(int)lVar19);
    uVar7 = *(undefined8 *)(pQVar22 + 0x20);
    pQVar11 = FUN_1404774c0(local_128,*(longlong *)(pQVar22 + 0x60));
    pQVar22 = local_160;
    pQVar12 = FUN_1404774c0(local_108,*(longlong *)(local_160 + 0x40));
    pQVar14 = FUN_1404774c0(local_110,*(longlong *)(pQVar22 + 0x50));
    pQVar15 = (QByteArray *)QByteArray::QByteArray((QByteArray *)&local_150);
    FUN_140c93eb0(local_88,(QString *)&local_168,uVar7,pQVar11,pQVar12,pQVar14,pQVar15,
                  local_res18._0_1_);
    (*local_148)(local_140);
    QByteArray::~QByteArray((QByteArray *)&local_150);
    QDateTime::~QDateTime(local_110);
    QDateTime::~QDateTime(local_108);
    QDateTime::~QDateTime(local_128);
    QString::~QString((QString *)&local_168);
    pQVar22 = local_160;
    sVar23 = *(size_t *)(local_160 + 0x20);
    if (sVar23 != 0) {
      FUN_1411de480(local_f8);
      local_f8[0] = qunlocking::spreadtrum::CDataBufferNoCopy::vftable;
      pvVar16 = (void *)thunk_FUN_140e361a4(sVar23);
      if (pvVar16 != (void *)0x0) {
        memset(pvVar16,0,sVar23);
        pvVar21 = pvVar16;
      }
      pvVar16 = local_98;
      bVar25 = local_98 != (void *)0x0;
      local_98 = pvVar21;
      if (bVar25) {
        thunk_FUN_140e3676c(pvVar16);
      }
      sVar24 = *(size_t *)(pQVar22 + 0x20);
      puVar18 = (undefined8 *)0x0;
      local_90 = sVar23;
      sVar17 = FUN_1404d8c00(param_2,0,local_98,sVar24,0);
      sVar23 = *(size_t *)(pQVar22 + 0x20);
      bVar25 = sVar17 == sVar23;
      if (bVar25) {
        pcVar6 = *(code **)(*local_138 + 0x20);
        puVar18 = FUN_1411de900((undefined8 *)local_120,local_98,sVar23);
        (*pcVar6)(local_138);
      }
      pvVar21 = (void *)(ulonglong)!bVar25;
      FUN_1411de550(local_f8,puVar18,sVar23,sVar24);
    }
  }
  else {
    plVar13 = *(longlong **)(param_1 + 0xb8);
    pcVar5 = *(char **)(lVar19 + 8);
    if (pcVar5 == (char *)0x0) {
      lVar20 = 0xffffffff;
    }
    else {
      lVar20 = -1;
      do {
        lVar20 = lVar20 + 1;
      } while (pcVar5[lVar20] != '\0');
    }
    local_res18 = (QDateTime *)QString::fromAscii_helper(pcVar5,(int)lVar20);
    pQVar9 = FUN_1405965e0((QListData *)&local_150,(QListData *)&local_res20,(QString *)&local_res18
                          );
    FUN_140c979e0(plVar13,(longlong *)&local_138,pQVar9);
    FUN_14010aaa0(&local_150);
    QString::~QString((QString *)&local_res18);
    pcVar6 = *(code **)(*local_138 + 0x38);
    local_160 = (QHashData *)shared_null_exref;
    QByteArray::QByteArray((QByteArray *)&local_158);
    pQVar11 = FUN_1404774c0((QDateTime *)&local_140,*(longlong *)(pQVar22 + 0x30));
    local_res18 = FUN_1404774c0((QDateTime *)&local_148,*(longlong *)(pQVar22 + 0x40));
    pQVar12 = FUN_1404774c0((QDateTime *)&local_150,*(longlong *)(pQVar22 + 0x60));
    pcVar5 = *(char **)(lVar19 + 8);
    if (pcVar5 == (char *)0x0) {
      lVar19 = 0xffffffff;
    }
    else {
      lVar19 = -1;
      do {
        lVar19 = lVar19 + 1;
      } while (pcVar5[lVar19] != '\0');
    }
    local_168 = QString::fromAscii_helper(pcVar5,(int)lVar19);
    plVar13 = FUN_141231820((longlong *)local_88,(QString *)&local_168,pQVar12,local_res18,pQVar11,
                            (QByteArray *)&local_158,(longlong *)&local_160,0);
    (*pcVar6)(local_138,plVar13);
    QString::~QString((QString *)&local_168);
    QDateTime::~QDateTime((QDateTime *)&local_150);
    QDateTime::~QDateTime((QDateTime *)&local_148);
    QDateTime::~QDateTime((QDateTime *)&local_140);
    QByteArray::~QByteArray((QByteArray *)&local_158);
    if (*(int *)(local_160 + 0x10) == 0) {
LAB_14047ae13:
      QHashData::free_helper(local_160,(_func_void_Node_ptr *)&DAT_140127f10);
    }
    else if (*(int *)(local_160 + 0x10) != -1) {
      LOCK();
      pQVar22 = local_160 + 0x10;
      iVar3 = *(int *)pQVar22;
      *(int *)pQVar22 = *(int *)pQVar22 + -1;
      UNLOCK();
      if (iVar3 == 1) goto LAB_14047ae13;
    }
  }
  if (local_130 != (longlong *)0x0) {
    LOCK();
    plVar13 = local_130 + 1;
    lVar19 = *plVar13;
    *(int *)plVar13 = (int)*plVar13 + -1;
    UNLOCK();
    if ((int)lVar19 == 1) {
      (**(code **)*local_130)(local_130);
      LOCK();
      piVar1 = (int *)((longlong)local_130 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_130 + 8))(local_130);
      }
    }
  }
LAB_14047b0ac:
  FUN_14010aaa0(&local_res20);
  return pvVar21;
}


/* [VA: 0x14047b0e0 | MOBILeditForensic.exe.c:747060] */
longlong * FUN_14047b0e0(longlong *param_1,longlong *param_2,ulonglong param_3)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined1 local_res8 [32];
  
  uVar1 = param_1[1];
  if (param_3 <= uVar1) {
    lVar2 = *param_1;
    *param_2 = lVar2;
    param_2[1] = param_3;
    *param_1 = lVar2 + param_3;
    param_1[1] = uVar1 - param_3;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
}


/* [VA: 0x14047b140 | MOBILeditForensic.exe.c:747082] */
void FUN_14047b140(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  
  lVar2 = *(longlong *)(param_1 + 8);
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar2 != lVar1) {
    do {
      FUN_140476320(lVar2);
      lVar2 = lVar2 + 0x20;
    } while (lVar2 != lVar1);
    *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(param_1 + 8);
    *(undefined1 *)(param_1 + 2) = 0;
    return;
  }
  *(undefined1 *)(param_1 + 2) = 0;
  return;
}


/* [VA: 0x14047b1b0 | MOBILeditForensic.exe.c:747105] */
longlong * FUN_14047b1b0(longlong *param_1,ulonglong param_2)

{
  undefined1 local_res8 [32];
  
  if (param_2 <= (ulonglong)param_1[1]) {
    *param_1 = *param_1 + param_2;
    param_1[1] = param_1[1] - param_2;
    return param_1;
  }
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_res8,(ThrowInfo *)&DAT_1434a25e0);
}


/* [VA: 0x14047b200 | MOBILeditForensic.exe.c:747121] */
ulonglong FUN_14047b200(longlong param_1,longlong *param_2,ulonglong *param_3)

{
  short sVar1;
  short sVar2;
  ulonglong uVar3;
  uint uVar4;
  undefined2 *puVar5;
  QString *pQVar6;
  longlong lVar7;
  undefined8 *puVar8;
  ulonglong extraout_RAX;
  ulonglong extraout_RAX_00;
  ulonglong extraout_RAX_01;
  ulonglong uVar9;
  ulonglong uVar10;
  undefined8 *local_res10 [2];
  QTypedArrayData<> *local_res20;
  QChar local_58 [8];
  QTypedArrayData<> *local_50;
  QString local_48 [8];
  QString local_40 [8];
  QString local_38 [16];
  
  lVar7 = *(longlong *)param_2[1];
  uVar10 = ((longlong *)param_2[1])[1] - lVar7 >> 1;
  uVar9 = *param_2 - lVar7 >> 1;
  sVar1 = *(short *)(lVar7 + (uVar9 % uVar10) * 2);
  sVar2 = *(short *)(lVar7 + ((uVar9 + 2) % uVar10) * 2);
  if ((sVar1 != 0) && (sVar1 != sVar2)) {
    local_50 = QString::fromAscii_helper("Block ID mismatch - offset: %1, deleted: %2, id: %3",0x33)
    ;
    puVar5 = (undefined2 *)QChar::QChar((QChar *)local_res10,0x20);
    lVar7 = *(longlong *)param_2[1];
    pQVar6 = (QString *)
             QString::arg((QString *)&local_50,local_38,
                          ((longlong)
                           ((((ulonglong)(*param_2 - lVar7 >> 1) %
                             (ulonglong)(((longlong *)param_2[1])[1] - lVar7 >> 1)) * 2 -
                            *(longlong *)(param_1 + 0x20)) + lVar7) >> 1) * 2,0,10,*puVar5);
    puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
    pQVar6 = (QString *)QString::arg(pQVar6,local_40,sVar1,0,10,*puVar5);
    puVar5 = (undefined2 *)QChar::QChar(local_58,0x20);
    pQVar6 = (QString *)QString::arg(pQVar6,local_48,sVar2,0,10,*puVar5);
    QString::operator=((QString *)&local_50,pQVar6);
    QString::~QString(local_48);
    QString::~QString(local_40);
    QString::~QString(local_38);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                           ,0xe3);
    QTextStream::operator<<((QTextStream *)*puVar8,(QString *)&local_50);
    if (local_res10[0] != (undefined8 *)0x0) {
      (**(code **)*local_res10[0])(local_res10[0],1);
    }
    QString::~QString((QString *)&local_50);
    return extraout_RAX & 0xffffffffffffff00;
  }
  uVar4 = (uint)*(ushort *)(lVar7 + ((uVar9 + 3) % uVar10) * 2);
  if ((short)((uVar4 & 1) + uVar4 >> 1) == 0) {
    local_res20 = QString::fromAscii_helper("Block length is zero - offset: %1",0x21);
    puVar5 = (undefined2 *)QChar::QChar((QChar *)local_res10,0x20);
    lVar7 = *(longlong *)param_2[1];
    pQVar6 = (QString *)
             QString::arg((QString *)&local_res20,local_38,
                          ((longlong)
                           ((((ulonglong)(*param_2 - lVar7 >> 1) %
                             (ulonglong)(((longlong *)param_2[1])[1] - lVar7 >> 1)) * 2 -
                            *(longlong *)(param_1 + 0x20)) + lVar7) >> 1) * 2,0,10,*puVar5);
    QString::operator=((QString *)&local_res20,pQVar6);
    QString::~QString(local_38);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                           ,0xeb);
    QTextStream::operator<<((QTextStream *)*puVar8,(QString *)&local_res20);
    if (local_res10[0] != (undefined8 *)0x0) {
      (**(code **)*local_res10[0])(local_res10[0],1);
    }
    QString::~QString((QString *)&local_res20);
    return extraout_RAX_00 & 0xffffffffffffff00;
  }
  uVar9 = lVar7 + ((uVar9 + 5) % uVar10) * 2;
  uVar10 = *param_3;
  uVar3 = param_3[1];
  if (uVar10 < uVar3) {
    if ((uVar10 != uVar9) && (uVar9 <= uVar10)) goto LAB_14047b50e;
  }
  else {
    if ((uVar10 == uVar9) || (uVar10 < uVar9)) goto LAB_14047b4ea;
    if (uVar9 == uVar3) goto LAB_14047b50e;
  }
  if (uVar9 < uVar3) {
LAB_14047b4ea:
    return CONCAT71((int7)(uVar3 >> 8),1);
  }
LAB_14047b50e:
  local_50 = QString::fromAscii_helper("Block out of segment- offset: %1, segment: %2 - %3",0x32);
  puVar5 = (undefined2 *)QChar::QChar((QChar *)local_res10,0x20);
  pQVar6 = (QString *)
           QString::arg((QString *)&local_50,local_48,
                        ((longlong)(uVar9 - *(longlong *)(param_1 + 0x20)) >> 1) * 2,0,10,*puVar5);
  puVar5 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
  pQVar6 = (QString *)
           QString::arg(pQVar6,local_40,
                        ((longlong)(*param_3 - *(longlong *)(param_1 + 0x20)) >> 1) * 2,0,10,*puVar5
                       );
  puVar5 = (undefined2 *)QChar::QChar(local_58,0x20);
  pQVar6 = (QString *)
           QString::arg(pQVar6,local_38,
                        ((longlong)(param_3[1] - *(longlong *)(param_1 + 0x20)) >> 1) * 2,0,10,
                        *puVar5);
  QString::operator=((QString *)&local_50,pQVar6);
  QString::~QString(local_38);
  QString::~QString(local_40);
  QString::~QString(local_48);
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,local_res10,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                         ,0xf3);
  QTextStream::operator<<((QTextStream *)*puVar8,(QString *)&local_50);
  if (local_res10[0] != (undefined8 *)0x0) {
    (**(code **)*local_res10[0])(local_res10[0],1);
  }
  QString::~QString((QString *)&local_50);
  return extraout_RAX_01 & 0xffffffffffffff00;
}


/* [VA: 0x14047b660 | MOBILeditForensic.exe.c:747252] */
ulonglong FUN_14047b660(short *param_1,short *param_2)

{
  short *psVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined2 *puVar4;
  QString *pQVar5;
  undefined8 *puVar6;
  ulonglong extraout_RAX;
  short sVar7;
  short local_res8;
  undefined1 uStackX_a;
  undefined1 uStackX_b;
  undefined4 uStackX_c;
  QChar local_res10 [8];
  QChar local_res18 [8];
  QTypedArrayData<> *local_res20;
  QString local_38 [8];
  QString local_30 [8];
  QString local_28 [16];
  
  uVar2 = FUN_140476e40((longlong)param_2);
  if ((char)param_1[1] == '\0') {
    sVar7 = (*(short *)(*(longlong *)(param_2 + 4) + 2) - *param_2) - (short)uVar2;
  }
  else {
    sVar7 = *param_1;
  }
  uStackX_a = 1;
  *(uint *)param_1 = CONCAT13(uStackX_b,CONCAT12(1,sVar7));
  local_res8 = sVar7;
  uVar2 = FUN_140476e40((longlong)param_2);
  sVar7 = (short)uVar2 + *param_2 + sVar7;
  lVar3 = *(longlong *)(param_2 + 4);
  psVar1 = (short *)(lVar3 + 2);
  if ((*psVar1 != sVar7) && (lVar3 = 0xffff, *psVar1 != -1)) {
    local_res20 = QString::fromAscii_helper
                            ("Bad block magic - offset: %1, expected: %2, actual %3",0x35);
    puVar4 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
    pQVar5 = (QString *)
             QString::arg((QString *)&local_res20,local_28,*(undefined8 *)param_2,0,10,*puVar4);
    puVar4 = (undefined2 *)QChar::QChar(local_res10,0x20);
    pQVar5 = (QString *)QString::arg(pQVar5,local_30,sVar7,0,10,*puVar4);
    puVar4 = (undefined2 *)QChar::QChar(local_res18,0x20);
    pQVar5 = (QString *)
             QString::arg(pQVar5,local_38,*(undefined2 *)(*(longlong *)(param_2 + 4) + 2),0,10,
                          *puVar4);
    QString::operator=((QString *)&local_res20,pQVar5);
    QString::~QString(local_38);
    QString::~QString(local_30);
    QString::~QString(local_28);
    lVar3 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar3,(undefined8 *)&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\SpreadtrumImporterParser.cpp"
                           ,0x101);
    QTextStream::operator<<((QTextStream *)*puVar6,(QString *)&local_res20);
    puVar6 = (undefined8 *)CONCAT44(uStackX_c,CONCAT13(uStackX_b,CONCAT12(uStackX_a,local_res8)));
    if (puVar6 != (undefined8 *)0x0) {
      (**(code **)*puVar6)(puVar6,1);
    }
    QString::~QString((QString *)&local_res20);
    return extraout_RAX & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)lVar3 >> 8),1);
}


