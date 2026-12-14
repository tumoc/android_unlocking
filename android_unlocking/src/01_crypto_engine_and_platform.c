/*
 * File: 01_crypto_engine_and_platform.c
 * Subsystem: CPhysicalCryptoEngine JSON Hardware Oracle & 3-Platform SoC Bridge (Kirin / MediaTek / Unisoc)
 * Original Units: CryptoEngine.cpp, AndroidDecryptPlatform.cpp, CKirinCryptoEngine ctor
 * VA Ranges: 0x1403de2d0..0x1403de2d0, 0x1403e7d20..0x1403e8840, 0x1404154c0..0x140416c20
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x1403de2d0 | MOBILeditForensic.exe.c:628041] */
undefined8 * FUN_1403de2d0(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  FUN_1403e7a30(param_1);
  *param_1 = qunlocking::CKirinCryptoEngine::vftable;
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
  QByteArray::QByteArray((QByteArray *)(param_1 + 6));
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

/* [VA: 0x1403e7d20 | MOBILeditForensic.exe.c:634630] */
QByteArray *
FUN_1403e7d20(longlong param_1,QByteArray *param_2,undefined4 param_3,longlong *param_4)

{
  QJsonValue *pQVar1;
  QJsonObject *this;
  QString *this_00;
  QByteArray local_res8 [8];
  QByteArray *local_res10;
  QString local_70 [8];
  QString local_68 [8];
  QJsonObject local_60 [16];
  QString local_50 [24];
  QString local_38 [32];
  
  local_res10 = param_2;
  local_res10 = (QByteArray *)QString::fromAscii_helper("crypto_engine",0xd);
  pQVar1 = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 8),local_38);
  this = (QJsonObject *)QJsonValue::toObject(pQVar1);
  FUN_1403e8590(param_1,local_68,param_3,param_4);
  pQVar1 = (QJsonValue *)QJsonObject::value(this,local_50);
  this_00 = (QString *)QJsonValue::toString(pQVar1);
  QString::toUtf8(this_00);
  QByteArray::fromHex(param_2);
  QByteArray::~QByteArray(local_res8);
  QString::~QString(local_70);
  QJsonValue::~QJsonValue((QJsonValue *)local_50);
  QString::~QString(local_68);
  QJsonObject::~QJsonObject(local_60);
  QJsonValue::~QJsonValue((QJsonValue *)local_38);
  QString::~QString((QString *)&local_res10);
  return param_2;
}

/* [VA: 0x1403e7e60 | MOBILeditForensic.exe.c:634666] */
QVariant * FUN_1403e7e60(longlong *param_1,QVariant *param_2,int param_3)

{
  void *pvVar1;
  longlong lVar2;
  bool bVar3;
  int iVar4;
  QJsonValue *pQVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  QString *pQVar9;
  QByteArray *pQVar10;
  void *pvVar11;
  undefined8 ****ppppuVar12;
  QTypedArrayData<> *local_res8;
  QTypedArrayData<> *local_res20;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined1 local_e8;
  undefined1 local_e0;
  undefined7 uStack_df;
  longlong local_d0;
  ulonglong local_c8;
  undefined8 ***local_c0;
  longlong local_b8;
  undefined1 *local_b0;
  longlong local_a8;
  undefined8 ***local_a0 [2];
  longlong local_90;
  ulonglong local_88;
  undefined8 *local_80;
  longlong local_78;
  QByteArray local_60 [8];
  QByteArray local_58 [8];
  QString local_50 [16];
  QString local_40 [24];
  
  local_res8 = QString::fromAscii_helper("type",4);
  bVar3 = QJsonObject::contains((QJsonObject *)(param_1 + 1),(QString *)&local_res8);
  QString::~QString((QString *)&local_res8);
  if (!bVar3) {
    iVar4 = (**(code **)(*param_1 + 0x10))(param_1);
    QJsonValue::QJsonValue((QJsonValue *)&local_f8,iVar4);
    local_res8 = QString::fromAscii_helper("type",4);
    QJsonObject::insert((QJsonObject *)(param_1 + 1),local_50,(QJsonValue *)&local_res8);
    QString::~QString((QString *)&local_res8);
    QJsonValue::~QJsonValue((QJsonValue *)&local_f8);
  }
  local_res8 = QString::fromAscii_helper("type",4);
  pQVar5 = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 1),(QString *)&local_f8);
  iVar4 = QJsonValue::toInt(pQVar5,0);
  QJsonValue::~QJsonValue((QJsonValue *)&local_f8);
  QString::~QString((QString *)&local_res8);
  if (iVar4 == 1) {
    if (param_3 == 0) {
      local_res8 = QString::fromAscii_helper("ufs_keys",8);
      pQVar5 = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 1),(QString *)&local_f8);
      pQVar9 = (QString *)QJsonValue::toString(pQVar5);
      QString::toUtf8(pQVar9);
      pQVar10 = (QByteArray *)QByteArray::fromHex((QByteArray *)&local_b0);
      QByteArray::toStdString(pQVar10);
      QByteArray::~QByteArray((QByteArray *)&local_b0);
      QByteArray::~QByteArray((QByteArray *)&local_c0);
      QString::~QString((QString *)&local_80);
      QJsonValue::~QJsonValue((QJsonValue *)&local_f8);
      QString::~QString((QString *)&local_res8);
      local_res20 = QString::fromAscii_helper("ufs_master_key",0xe);
      pQVar5 = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 1),local_40);
      pQVar9 = (QString *)QJsonValue::toString(pQVar5);
      QString::toUtf8(pQVar9);
      pQVar10 = (QByteArray *)QByteArray::fromHex(local_60);
      QByteArray::toStdString(pQVar10);
      QByteArray::~QByteArray(local_60);
      QByteArray::~QByteArray(local_58);
      QString::~QString(local_50);
      QJsonValue::~QJsonValue((QJsonValue *)local_40);
      QString::~QString((QString *)&local_res20);
      if ((local_90 != 0) && (local_d0 != 0)) {
        local_res8 = QString::fromAscii_helper("ufs_keys_algorithm",0x12);
        pQVar5 = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 1),(QString *)&local_80)
        ;
        iVar4 = QJsonValue::toInt(pQVar5,0);
        QJsonValue::~QJsonValue((QJsonValue *)&local_80);
        QString::~QString((QString *)&local_res8);
        local_f8 = 0xf0debc9a78563412;
        uStack_f0 = 0xcda9876543210201;
        local_e8 = 0;
        local_80 = &local_f8;
        lVar6 = -1;
        do {
          local_78 = lVar6 + 1;
          lVar2 = lVar6 + 1;
          lVar6 = local_78;
        } while (*(char *)((longlong)&local_f8 + lVar2) != '\0');
        local_b0 = &local_e0;
        if (0xf < local_c8) {
          local_b0 = (undefined1 *)CONCAT71(uStack_df,local_e0);
        }
        local_a8 = local_d0;
        local_c0 = local_a0;
        if (0xf < local_88) {
          local_c0 = local_a0[0];
        }
        local_b8 = local_90;
        FUN_1403e7960((QByteArray *)&local_res8,(uint)(iVar4 == 1),&local_c0,&local_b0,&local_80,0);
        if (*(int *)(local_res8 + 4) != 0) {
          QVariant::QVariant(param_2,(QByteArray *)&local_res8);
          QByteArray::~QByteArray((QByteArray *)&local_res8);
          if (0xf < local_c8) {
            pvVar1 = (void *)CONCAT71(uStack_df,local_e0);
            pvVar11 = pvVar1;
            if ((0xfff < local_c8 + 1) &&
               (pvVar11 = *(void **)((longlong)pvVar1 + -8),
               0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar11);
          }
          local_d0 = 0;
          local_c8 = 0xf;
          local_e0 = 0;
          if (local_88 < 0x10) {
            return param_2;
          }
          ppppuVar12 = (undefined8 ****)local_a0[0];
          if ((0xfff < local_88 + 1) &&
             (ppppuVar12 = (undefined8 ****)local_a0[0][-1],
             0x1f < (ulonglong)((longlong)local_a0[0] + (-8 - (longlong)ppppuVar12)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppuVar12);
          return param_2;
        }
        QByteArray::~QByteArray((QByteArray *)&local_res8);
      }
      if (0xf < local_c8) {
        pvVar1 = (void *)CONCAT71(uStack_df,local_e0);
        pvVar11 = pvVar1;
        if ((0xfff < local_c8 + 1) &&
           (pvVar11 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar11);
      }
      local_d0 = 0;
      local_c8 = 0xf;
      local_e0 = 0;
      if (0xf < local_88) {
        ppppuVar12 = (undefined8 ****)local_a0[0];
        if ((0xfff < local_88 + 1) &&
           (ppppuVar12 = (undefined8 ****)local_a0[0][-1],
           0x1f < (ulonglong)((longlong)local_a0[0] + (-8 - (longlong)ppppuVar12)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar12);
      }
      goto LAB_1403e84b9;
    }
    if (param_3 == 1) {
      local_res8 = QString::fromAscii_helper("fbe2_ca_mk",10);
      pQVar5 = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 1),(QString *)&local_f8);
      bVar3 = QJsonValue::toBool(pQVar5,false);
      QVariant::QVariant(param_2,bVar3);
      QJsonValue::~QJsonValue((QJsonValue *)&local_f8);
      QString::~QString((QString *)&local_res8);
      return param_2;
    }
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptoEngine.cpp"
                           ,0x6a);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Unsupported extra data: ");
    QTextStream::operator<<(pQVar8,param_3);
  }
  else {
    if ((((iVar4 != 2) && (iVar4 != 3)) && (iVar4 != 4)) && (iVar4 != 7)) goto LAB_1403e84b9;
    if (param_3 == 0) {
      local_res8 = QString::fromAscii_helper("rpmb",4);
      pQVar5 = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 1),(QString *)&local_f8);
      pQVar9 = (QString *)QJsonValue::toString(pQVar5);
      QString::toUtf8(pQVar9);
      pQVar10 = (QByteArray *)QByteArray::fromHex((QByteArray *)&local_res20);
      QVariant::QVariant(param_2,pQVar10);
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_c0);
      QString::~QString((QString *)&local_b0);
      QJsonValue::~QJsonValue((QJsonValue *)&local_f8);
      QString::~QString((QString *)&local_res8);
      return param_2;
    }
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\CryptoEngine.cpp"
                           ,0x79);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Unsupported extra data: ");
    QTextStream::operator<<(pQVar8,param_3);
  }
  if (local_res8 != (QTypedArrayData<> *)0x0) {
    (*(code *)**(undefined8 **)local_res8)(local_res8,1);
  }
LAB_1403e84b9:
  QVariant::QVariant(param_2);
  return param_2;
}

/* [VA: 0x1403e84e0 | MOBILeditForensic.exe.c:634879] */
QTypedArrayData<> * FUN_1403e84e0(longlong param_1,QTypedArrayData<> *param_2)

{
  QJsonValue *this;
  QTypedArrayData<> *local_res10 [3];
  QString local_20 [24];
  
  local_res10[0] = param_2;
  local_res10[0] = QString::fromAscii_helper("keys",4);
  this = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 8),local_20);
  QJsonValue::toArray(this);
  QJsonValue::~QJsonValue((QJsonValue *)local_20);
  QString::~QString((QString *)local_res10);
  return param_2;
}

/* [VA: 0x1403e8560 | MOBILeditForensic.exe.c:634897] */
bool FUN_1403e8560(longlong param_1)

{
  bool bVar1;
  
  bVar1 = QJsonObject::isEmpty((QJsonObject *)(param_1 + 8));
  return !bVar1;
}

/* [VA: 0x1403e8580 | MOBILeditForensic.exe.c:634908] */
undefined1 FUN_1403e8580(void)

{
  return 0;
}

/* [VA: 0x1403e8590 | MOBILeditForensic.exe.c:634916] */
QString * FUN_1403e8590(longlong param_1,QString *param_2,undefined4 param_3,longlong *param_4)

{
  longlong lVar1;
  longlong lVar2;
  int iVar3;
  QJsonValue *this;
  QByteArray *pQVar4;
  QByteArray *pQVar5;
  QTypedArrayData<> *local_res8;
  QString *local_res10;
  undefined4 local_res18 [2];
  QByteArray local_res20 [8];
  QString local_30 [24];
  
  local_res10 = param_2;
  local_res18[0] = param_3;
  QString::QString(param_2);
  local_res8 = QString::fromAscii_helper("version",7);
  this = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 8),local_30);
  iVar3 = QJsonValue::toInt(this,0);
  QJsonValue::~QJsonValue((QJsonValue *)local_30);
  QString::~QString((QString *)&local_res8);
  if (0 < iVar3) {
    pQVar4 = (QByteArray *)QByteArray::QByteArray(local_res20,(char *)local_res18,4);
    pQVar4 = (QByteArray *)QByteArray::toHex(pQVar4);
    QString::append(param_2,pQVar4);
    QByteArray::~QByteArray((QByteArray *)&local_res8);
    QByteArray::~QByteArray(local_res20);
  }
  lVar1 = *param_4;
  lVar2 = *(longlong *)(lVar1 + 0x10);
  iVar3 = *(int *)(lVar1 + 4);
  for (pQVar4 = (QByteArray *)(lVar2 + lVar1);
      pQVar4 != (QByteArray *)(lVar2 + (longlong)iVar3 * 8 + lVar1); pQVar4 = pQVar4 + 8) {
    pQVar5 = (QByteArray *)QByteArray::toHex(pQVar4);
    QString::append(param_2,pQVar5);
    QByteArray::~QByteArray((QByteArray *)&local_res8);
  }
  return param_2;
}

/* [VA: 0x1403e86c0 | MOBILeditForensic.exe.c:634960] */
undefined1 FUN_1403e86c0(longlong param_1)

{
  return *(undefined1 *)(param_1 + 0x18);
}

/* [VA: 0x1403e86d0 | MOBILeditForensic.exe.c:634968] */
void FUN_1403e86d0(longlong param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x18) = param_2;
  return;
}

/* [VA: 0x1403e86e0 | MOBILeditForensic.exe.c:634977] */
undefined8 FUN_1403e86e0(longlong param_1,undefined8 param_2)

{
  QJsonDocument *this;
  undefined8 local_res10 [3];
  
  local_res10[0] = param_2;
  this = (QJsonDocument *)
         QJsonDocument::QJsonDocument((QJsonDocument *)local_res10,(QJsonObject *)(param_1 + 8));
  QJsonDocument::toJson(this);
  QJsonDocument::~QJsonDocument((QJsonDocument *)local_res10);
  return param_2;
}

/* [VA: 0x1403e8720 | MOBILeditForensic.exe.c:634993] */
int FUN_1403e8720(longlong *param_1)

{
  bool bVar1;
  int iVar2;
  QJsonValue *this;
  QTypedArrayData<> *local_res8;
  QString local_38 [16];
  QJsonValue local_28 [32];
  
  local_res8 = QString::fromAscii_helper("type",4);
  bVar1 = QJsonObject::contains((QJsonObject *)(param_1 + 1),(QString *)&local_res8);
  QString::~QString((QString *)&local_res8);
  if (!bVar1) {
    iVar2 = (**(code **)(*param_1 + 0x10))(param_1);
    QJsonValue::QJsonValue(local_28,iVar2);
    local_res8 = QString::fromAscii_helper("type",4);
    QJsonObject::insert((QJsonObject *)(param_1 + 1),local_38,(QJsonValue *)&local_res8);
    QString::~QString((QString *)&local_res8);
    QJsonValue::~QJsonValue(local_28);
  }
  local_res8 = QString::fromAscii_helper("type",4);
  this = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 1),(QString *)local_28);
  iVar2 = QJsonValue::toInt(this,0);
  QJsonValue::~QJsonValue(local_28);
  QString::~QString((QString *)&local_res8);
  return iVar2;
}

/* [VA: 0x1403e8830 | MOBILeditForensic.exe.c:635024] */
undefined8 FUN_1403e8830(void)

{
  return 0;
}

/* [VA: 0x1403e8840 | MOBILeditForensic.exe.c:635032] */
void FUN_1403e8840(longlong *param_1)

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

/* [VA: 0x1404154c0 | MOBILeditForensic.exe.c:669760] */
undefined8 * FUN_1404154c0(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = 0;
  param_1[1] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *param_2 = 0;
  param_2[1] = 0;
  return param_1;
}

/* [VA: 0x1404154f0 | MOBILeditForensic.exe.c:669774] */
void FUN_1404154f0(undefined8 *param_1)

{
  if (*(char *)(param_1 + 1) != '\0') {
    free(*(void **)*param_1);
  }
  return;
}

/* [VA: 0x140415510 | MOBILeditForensic.exe.c:669785] */
QByteArray * FUN_140415510(undefined8 *param_1,QByteArray *param_2,undefined8 param_3)

{
  int iVar1;
  undefined8 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined8 *local_res20;
  
  uVar2 = FUN_140416ba0(param_1);
  iVar1 = (int)uVar2;
  if ((iVar1 == 1) || (iVar1 == 2)) {
    uVar2 = 0;
  }
  else {
    if (iVar1 != 3) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res20,3,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                             ,0xb2);
      QTextStream::operator<<((QTextStream *)*puVar4,"Invalid platform for key derivation");
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
      QByteArray::QByteArray(param_2);
      return param_2;
    }
    uVar2 = 6;
  }
  (*(code *)**(undefined8 **)*param_1)((undefined8 *)*param_1,param_2,uVar2,param_3);
  return param_2;
}

/* [VA: 0x1404155e0 | MOBILeditForensic.exe.c:669820] */
QVariant * FUN_1404155e0(undefined8 *param_1,QVariant *param_2,int param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  QVariant *this;
  QByteArray *pQVar3;
  undefined8 *local_res20;
  QVariant local_20 [24];
  
  if (param_3 == 7) {
    FUN_1403e7e60((longlong *)*param_1,param_2,1);
    return param_2;
  }
  if (param_3 != 8) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                           ,0xea);
    QTextStream::operator<<((QTextStream *)*puVar2,"Unhandled Kirin platform data request");
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    QVariant::QVariant(param_2);
    return param_2;
  }
  this = FUN_1403e7e60((longlong *)*param_1,local_20,0);
  pQVar3 = (QByteArray *)QVariant::toByteArray(this);
  QVariant::QVariant(param_2,pQVar3);
  QByteArray::~QByteArray((QByteArray *)&local_res20);
  QVariant::~QVariant(local_20);
  return param_2;
}

/* [VA: 0x1404156c0 | MOBILeditForensic.exe.c:669856] */
QVariant * FUN_1404156c0(undefined8 *param_1,QVariant *param_2,undefined4 param_3)

{
  int *piVar1;
  code *pcVar2;
  QByteArray *pQVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QArrayData *local_res20;
  undefined8 local_20;
  undefined8 uStack_18;
  
  switch(param_3) {
  case 0:
    puVar5 = (undefined8 *)*param_1;
    pcVar2 = *(code **)*puVar5;
    local_res20 = QArrayData::sharedNull();
    pQVar3 = (QByteArray *)(*pcVar2)(puVar5,&local_20,2,&local_res20);
    QVariant::QVariant(param_2,pQVar3);
    QByteArray::~QByteArray((QByteArray *)&local_20);
    FUN_140388800(&local_res20);
    break;
  case 1:
    puVar5 = (undefined8 *)*param_1;
    pcVar2 = *(code **)*puVar5;
    local_res20 = QArrayData::sharedNull();
    pQVar3 = (QByteArray *)(*pcVar2)(puVar5,&local_20,1,&local_res20);
    QVariant::QVariant(param_2,pQVar3);
    QByteArray::~QByteArray((QByteArray *)&local_20);
    FUN_140388800(&local_res20);
    break;
  case 2:
    puVar5 = (undefined8 *)*param_1;
    pcVar2 = *(code **)*puVar5;
    local_res20 = QArrayData::sharedNull();
    pQVar3 = (QByteArray *)(*pcVar2)(puVar5,&local_20,1,&local_res20);
    QVariant::QVariant(param_2,pQVar3);
    QByteArray::~QByteArray((QByteArray *)&local_20);
    FUN_140388800(&local_res20);
    break;
  case 3:
    puVar5 = (undefined8 *)*param_1;
    pcVar2 = *(code **)*puVar5;
    local_res20 = QArrayData::sharedNull();
    pQVar3 = (QByteArray *)(*pcVar2)(puVar5,&local_20,1,&local_res20);
    QVariant::QVariant(param_2,pQVar3);
    QByteArray::~QByteArray((QByteArray *)&local_20);
    FUN_140388800(&local_res20);
    break;
  case 4:
    if (param_1[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_1[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_20 = *param_1;
    uStack_18 = param_1[1];
    pQVar3 = FUN_1404160a0((QByteArray *)&local_res20,&local_20,2);
    QVariant::QVariant(param_2,pQVar3);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
    break;
  case 5:
    puVar5 = (undefined8 *)*param_1;
    pcVar2 = *(code **)*puVar5;
    local_res20 = QArrayData::sharedNull();
    pQVar3 = (QByteArray *)(*pcVar2)(puVar5,&local_20,3,&local_res20);
    QVariant::QVariant(param_2,pQVar3);
    QByteArray::~QByteArray((QByteArray *)&local_20);
    FUN_140388800(&local_res20);
    break;
  case 6:
    FUN_1403e7e60((longlong *)*param_1,param_2,0);
    break;
  case 7:
    QVariant::QVariant(param_2,false);
    break;
  default:
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res20,3,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                           ,0x107);
    QTextStream::operator<<((QTextStream *)*puVar5,"Unhandled Mediatek platform data request");
    if (local_res20 != (QArrayData *)0x0) {
      (*(code *)**(undefined8 **)local_res20)(local_res20,1);
    }
    QVariant::QVariant(param_2);
    break;
  case 9:
    if (param_1[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_1[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_20 = *param_1;
    uStack_18 = param_1[1];
    pQVar3 = FUN_1404165a0((QByteArray *)&local_res20,&local_20);
    QVariant::QVariant(param_2,pQVar3);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
    break;
  case 10:
    if (param_1[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_1[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_20 = *param_1;
    uStack_18 = param_1[1];
    pQVar3 = FUN_1404160a0((QByteArray *)&local_res20,&local_20,1);
    QVariant::QVariant(param_2,pQVar3);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
  }
  return param_2;
}

/* [VA: 0x140415a30 | MOBILeditForensic.exe.c:669975] */
QVariant * FUN_140415a30(undefined8 *param_1,QVariant *param_2,int param_3)

{
  int iVar1;
  undefined8 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QVariant *this;
  QByteArray *pQVar5;
  undefined8 *local_res20;
  QVariant local_20 [24];
  
  uVar2 = FUN_140416ba0(param_1);
  iVar1 = (int)uVar2;
  if (iVar1 != 0) {
    if (iVar1 == 1) {
      if (param_3 == 7) {
        FUN_1403e7e60((longlong *)*param_1,param_2,1);
        return param_2;
      }
      if (param_3 == 8) {
        this = FUN_1403e7e60((longlong *)*param_1,local_20,0);
        pQVar5 = (QByteArray *)QVariant::toByteArray(this);
        QVariant::QVariant(param_2,pQVar5);
        QByteArray::~QByteArray((QByteArray *)&local_res20);
        QVariant::~QVariant(local_20);
        return param_2;
      }
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                             ,0xea);
      QTextStream::operator<<((QTextStream *)*puVar4,"Unhandled Kirin platform data request");
    }
    else {
      if (iVar1 == 2) {
        FUN_1404156c0(param_1,param_2,param_3);
        return param_2;
      }
      if (iVar1 != 3) goto LAB_140415ab1;
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res20,3,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                             ,0x10e);
      QTextStream::operator<<((QTextStream *)*puVar4,"Unhandled Unisoc platform data request");
    }
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
  }
LAB_140415ab1:
  QVariant::QVariant(param_2);
  return param_2;
}

/* [VA: 0x140415bc0 | MOBILeditForensic.exe.c:670032] */
QByteArray * FUN_140415bc0(QByteArray *param_1,int param_2,void **param_3)

{
  undefined1 *puVar1;
  int iVar2;
  longlong lVar3;
  undefined8 *puVar4;
  void **ppvVar5;
  undefined1 *puVar6;
  QByteArray *pQVar7;
  char *pcVar8;
  undefined1 (*pauVar9) [32];
  undefined1 (*pauVar10) [32];
  void *pvVar11;
  undefined1 *puVar12;
  undefined1 *_Size;
  void *pvVar13;
  undefined8 *local_res20;
  uint **local_70;
  undefined1 local_68;
  uint *local_60;
  QByteArray local_58 [8];
  void *local_50;
  void *pvStack_48;
  undefined1 *local_40;
  undefined1 *puStack_38;
  
  if (param_2 == 2) {
    pQVar7 = FUN_140416a80(local_58,(char *)param_3);
    iVar2 = *(int *)(*(longlong *)pQVar7 + 4);
    if (iVar2 == 0) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_70,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                             ,0x23);
      QTextStream::operator<<
                ((QTextStream *)*puVar4,"Failed getting MTK ROT bitstring, oem pubkey is empty");
LAB_140415f58:
      if (local_70 != (uint **)0x0) {
        (**(code **)*local_70)(local_70,1);
      }
      QByteArray::QByteArray(param_1);
    }
    else {
      pcVar8 = QByteArray::data(pQVar7);
      local_60 = FUN_14047cce0((undefined8 *)pcVar8,(longlong)iVar2);
      if (local_60 == (uint *)0x0) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_70,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                               ,0x28);
        QTextStream::operator<<((QTextStream *)*puVar4,"Failed parsing oem pubkey data");
        goto LAB_140415f58;
      }
      local_70 = &local_60;
      local_68 = 1;
      QByteArray::QByteArray((QByteArray *)&local_res20,*(char **)(local_60 + 2),*local_60 << 2);
      pauVar9 = (undefined1 (*) [32])QByteArray::end((QByteArray *)&local_res20);
      pauVar10 = (undefined1 (*) [32])QByteArray::begin((QByteArray *)&local_res20);
      FUN_140e33af0(pauVar10,pauVar9);
      QCryptographicHash::hash(param_1,(Algorithm)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      FUN_1404154f0(&local_70);
    }
    pQVar7 = local_58;
  }
  else {
    if (param_2 != 3) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res20,3,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                             ,0xa0);
      QTextStream::operator<<((QTextStream *)*puVar4,"Invalid platform for getting ROT");
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
      QByteArray::QByteArray(param_1);
      goto LAB_140415fee;
    }
    if ((void *)0x200 < param_3[2]) {
      ppvVar5 = param_3;
      if (&DAT_0000000f < param_3[3]) {
        ppvVar5 = *param_3;
      }
      if (*(int *)ppvVar5 == 0x42544844) {
        local_50 = (void *)0x0;
        pvStack_48 = (void *)0x0;
        puVar12 = (undefined1 *)((longlong)param_3[2] - 0x200);
        _Size = &DAT_ffffffffffffffff;
        if (puVar12 != &DAT_ffffffffffffffff) {
          _Size = puVar12;
        }
        ppvVar5 = param_3;
        if (&DAT_0000000f < param_3[3]) {
          ppvVar5 = *param_3;
        }
        if ((undefined1 *)0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
          FUN_1400e7ad0();
        }
        if (&DAT_0000000f < _Size) {
          puVar12 = (undefined1 *)((ulonglong)_Size | 0xf);
          if (puVar12 < (undefined1 *)0x8000000000000000) {
            if (puVar12 < &DAT_00000016) {
              puVar12 = &DAT_00000016;
            }
            puVar1 = puVar12 + 1;
            if (puVar1 == (undefined1 *)0x0) {
              pvVar13 = (void *)0x0;
            }
            else {
              if ((undefined1 *)0xfff < puVar1) {
                puVar6 = puVar12 + 0x28;
                if (puVar6 <= puVar1) {
                    // WARNING: Subroutine does not return
                  FUN_1400eab20();
                }
                goto LAB_140415d06;
              }
              pvVar13 = (void *)FUN_140e361a4((size_t)puVar1);
            }
          }
          else {
            puVar6 = &DAT_8000000000000027;
            puVar12 = (undefined1 *)0x7fffffffffffffff;
LAB_140415d06:
            lVar3 = FUN_140e361a4((size_t)puVar6);
            if (lVar3 == 0) goto LAB_140415e1a;
            pvVar13 = (void *)(lVar3 + 0x27U & 0xffffffffffffffe0);
            *(longlong *)((longlong)pvVar13 - 8) = lVar3;
          }
          local_50 = pvVar13;
          local_40 = _Size;
          puStack_38 = puVar12;
          memcpy(pvVar13,ppvVar5 + 0x40,(size_t)_Size);
          *(undefined1 *)((longlong)pvVar13 + (longlong)_Size) = 0;
        }
        else {
          puStack_38 = &DAT_0000000f;
          local_40 = _Size;
          memcpy(&local_50,ppvVar5 + 0x40,(size_t)_Size);
          *(undefined1 *)((longlong)&local_50 + (longlong)_Size) = 0;
          puVar12 = puStack_38;
        }
        if (param_3 != &local_50) {
          if (&DAT_0000000f < param_3[3]) {
            pvVar13 = *param_3;
            pvVar11 = pvVar13;
            if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_3[3] + 1)) &&
               (pvVar11 = *(void **)((longlong)pvVar13 + -8),
               0x1f < (ulonglong)((longlong)pvVar13 + (-8 - (longlong)pvVar11))))
            goto LAB_140415e1a;
            thunk_FUN_140e3676c(pvVar11);
          }
          param_3[2] = (void *)0x0;
          param_3[3] = &DAT_0000000f;
          *(undefined1 *)param_3 = 0;
          *param_3 = local_50;
          param_3[1] = pvStack_48;
          param_3[2] = local_40;
          param_3[3] = puStack_38;
          puVar12 = &DAT_0000000f;
          local_50 = (void *)((ulonglong)local_50 & 0xffffffffffffff00);
        }
        if (&DAT_0000000f < puVar12) {
          pvVar13 = local_50;
          if (((undefined1 *)0xfff < puVar12 + 1) &&
             (pvVar13 = *(void **)((longlong)local_50 + -8),
             0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)pvVar13)))) {
LAB_140415e1a:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar13);
        }
      }
    }
    pQVar7 = FUN_140416a80((QByteArray *)&local_70,(char *)param_3);
    if (*(int *)(*(longlong *)pQVar7 + 4) == 0) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                             ,0x39);
      QTextStream::operator<<
                ((QTextStream *)*puVar4,"Failed getting Unisoc ROT bitstring, oem pubkey is empty");
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
      QByteArray::QByteArray(param_1);
    }
    else {
      QCryptographicHash::hash(param_1,(Algorithm)pQVar7);
    }
    pQVar7 = (QByteArray *)&local_70;
  }
  QByteArray::~QByteArray(pQVar7);
LAB_140415fee:
  FUN_1400f48a0((longlong *)param_3);
  return param_1;
}

/* [VA: 0x140416030 | MOBILeditForensic.exe.c:670235] */
QVariant * FUN_140416030(undefined8 param_1,QVariant *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QVariant *local_res10 [3];
  
  local_res10[0] = param_2;
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res10,3,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                         ,0x10e);
  QTextStream::operator<<((QTextStream *)*puVar2,"Unhandled Unisoc platform data request");
  if (local_res10[0] != (QVariant *)0x0) {
    (*(code *)**(undefined8 **)local_res10[0])(local_res10[0],1);
  }
  QVariant::QVariant(param_2);
  return param_2;
}

/* [VA: 0x1404160a0 | MOBILeditForensic.exe.c:670257] */
QByteArray * FUN_1404160a0(QByteArray *param_1,undefined8 *param_2,uint param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  byte bVar14;
  char cVar21;
  char cVar25;
  longlong lVar26;
  char *pcVar27;
  char *pcVar28;
  QByteArray *pQVar29;
  ulonglong uVar30;
  ulonglong uVar31;
  ulonglong uVar32;
  QByteArray *pQVar33;
  QArrayData *pQVar34;
  byte bVar35;
  ushort uVar36;
  ushort uVar37;
  byte local_res18 [8];
  byte local_res20;
  QArrayData *local_e0;
  QByteArray local_d8 [8];
  QByteArray local_d0 [8];
  QByteArray local_c8 [8];
  QByteArray local_c0 [8];
  QByteArray local_b8 [8];
  QByteArray local_b0 [8];
  QByteArray local_a8 [16];
  undefined4 local_98;
  char cStack_94;
  char cStack_93;
  char cStack_92;
  char cStack_91;
  char cStack_90;
  char cStack_8f;
  char cStack_8e;
  char cStack_8d;
  char cStack_8c;
  char cStack_8b;
  char cStack_8a;
  char cStack_89;
  QByteArray local_88 [8];
  QByteArray local_80 [8];
  QByteArray local_78 [8];
  QByteArray local_70 [8];
  code *local_68;
  byte bVar15;
  byte bVar16;
  byte bVar17;
  byte bVar18;
  byte bVar19;
  byte bVar20;
  char cVar22;
  char cVar23;
  char cVar24;
  
  cVar25 = (char)param_3;
  uVar32 = 0;
  QByteArray::QByteArray(param_1);
  QByteArray::QByteArray(local_c8,"RPMB KEY",-1);
  pcVar27 = QByteArray::begin(local_c8);
  pcVar28 = QByteArray::end(local_c8);
  uVar30 = (longlong)pcVar28 - (longlong)pcVar27;
  if (pcVar28 < pcVar27) {
    uVar30 = uVar32;
  }
  uVar13 = (ushort)param_3;
  if ((uVar30 != 0) && (0xf < uVar30)) {
    uVar7 = uVar13 & 0xff;
    uVar8 = uVar13 & 0xff;
    uVar9 = uVar13 & 0xff;
    uVar11 = uVar13 & 0xff;
    bVar35 = ((param_3 & 0xff) != 0) * (uVar7 < 0x100) * cVar25 - (0xff < uVar7);
    uVar36 = (ushort)bVar35;
    bVar14 = ((param_3 & 0xff) != 0) * (uVar8 < 0x100) * cVar25 - (0xff < uVar8);
    bVar15 = ((param_3 & 0xff) != 0) * (uVar9 < 0x100) * cVar25 - (0xff < uVar9);
    bVar16 = ((param_3 & 0xff) != 0) * (uVar11 < 0x100) * cVar25 - (0xff < uVar11);
    bVar17 = ((param_3 & 0xff) != 0) * (uVar7 < 0x100) * cVar25 - (0xff < uVar7);
    bVar18 = ((param_3 & 0xff) != 0) * (uVar8 < 0x100) * cVar25 - (0xff < uVar8);
    bVar19 = ((param_3 & 0xff) != 0) * (uVar9 < 0x100) * cVar25 - (0xff < uVar9);
    bVar20 = ((param_3 & 0xff) != 0) * (uVar11 < 0x100) * cVar25 - (0xff < uVar11);
    cVar21 = (bVar35 != 0) * (uVar36 < 0x100) * bVar35 - (0xff < uVar36);
    uVar7 = (ushort)bVar14;
    cVar22 = (bVar14 != 0) * (uVar7 < 0x100) * bVar14 - (0xff < uVar7);
    uVar8 = (ushort)bVar15;
    cVar23 = (bVar15 != 0) * (uVar8 < 0x100) * bVar15 - (0xff < uVar8);
    uVar9 = (ushort)bVar16;
    cVar24 = (bVar16 != 0) * (uVar9 < 0x100) * bVar16 - (0xff < uVar9);
    uVar11 = (ushort)bVar17;
    cStack_94 = (bVar17 != 0) * (uVar11 < 0x100) * bVar17 - (0xff < uVar11);
    uVar10 = (ushort)bVar18;
    cStack_93 = (bVar18 != 0) * (uVar10 < 0x100) * bVar18 - (0xff < uVar10);
    uVar12 = (ushort)bVar19;
    cStack_92 = (bVar19 != 0) * (uVar12 < 0x100) * bVar19 - (0xff < uVar12);
    uVar37 = (ushort)bVar20;
    cStack_91 = (bVar20 != 0) * (uVar37 < 0x100) * bVar20 - (0xff < uVar37);
    cStack_90 = (bVar35 != 0) * (uVar36 < 0x100) * bVar35 - (0xff < uVar36);
    cStack_8f = (bVar14 != 0) * (uVar7 < 0x100) * bVar14 - (0xff < uVar7);
    cStack_8e = (bVar15 != 0) * (uVar8 < 0x100) * bVar15 - (0xff < uVar8);
    cStack_8d = (bVar16 != 0) * (uVar9 < 0x100) * bVar16 - (0xff < uVar9);
    cStack_8c = (bVar17 != 0) * (uVar11 < 0x100) * bVar17 - (0xff < uVar11);
    cStack_8b = (bVar18 != 0) * (uVar10 < 0x100) * bVar18 - (0xff < uVar10);
    cStack_8a = (bVar19 != 0) * (uVar12 < 0x100) * bVar19 - (0xff < uVar12);
    cStack_89 = (bVar20 != 0) * (uVar37 < 0x100) * bVar20 - (0xff < uVar37);
    local_98._0_2_ = CONCAT11(cVar22,cVar21);
    local_98._0_3_ = CONCAT12(cVar23,(undefined2)local_98);
    local_98 = CONCAT13(cVar24,(undefined3)local_98);
    uVar31 = uVar32;
    do {
      uVar4 = *(undefined4 *)pcVar27;
      *(uint *)pcVar27 =
           CONCAT13((char)((uint)uVar4 >> 0x18) + cVar24,
                    CONCAT12((char)((uint)uVar4 >> 0x10) + cVar23,
                             CONCAT11((char)((uint)uVar4 >> 8) + cVar22,(char)uVar4 + cVar21)));
      uVar4 = *(undefined4 *)(pcVar27 + 4);
      *(uint *)(pcVar27 + 4) =
           CONCAT13((char)((uint)uVar4 >> 0x18) + cVar24,
                    CONCAT12((char)((uint)uVar4 >> 0x10) + cVar23,
                             CONCAT11((char)((uint)uVar4 >> 8) + cVar22,(char)uVar4 + cVar21)));
      uVar4 = *(undefined4 *)(pcVar27 + 8);
      *(uint *)(pcVar27 + 8) =
           CONCAT13((char)((uint)uVar4 >> 0x18) + cVar24,
                    CONCAT12((char)((uint)uVar4 >> 0x10) + cVar23,
                             CONCAT11((char)((uint)uVar4 >> 8) + cVar22,(char)uVar4 + cVar21)));
      uVar4 = *(undefined4 *)(pcVar27 + 0xc);
      *(uint *)(pcVar27 + 0xc) =
           CONCAT13((char)((uint)uVar4 >> 0x18) + cVar24,
                    CONCAT12((char)((uint)uVar4 >> 0x10) + cVar23,
                             CONCAT11((char)((uint)uVar4 >> 8) + cVar22,(char)uVar4 + cVar21)));
      pcVar27 = pcVar27 + 0x10;
      uVar31 = uVar31 + 0x10;
    } while (uVar31 != (uVar30 & 0xfffffffffffffff0));
  }
  for (; pcVar27 != pcVar28; pcVar27 = pcVar27 + 1) {
    *pcVar27 = *pcVar27 + cVar25;
  }
  QByteArray::QByteArray(local_d0,"SASI",-1);
  pcVar27 = QByteArray::begin(local_d0);
  pcVar28 = QByteArray::end(local_d0);
  uVar30 = (longlong)pcVar28 - (longlong)pcVar27;
  if (pcVar28 < pcVar27) {
    uVar30 = uVar32;
  }
  if ((uVar30 != 0) && (0xf < uVar30)) {
    uVar7 = uVar13 & 0xff;
    uVar8 = uVar13 & 0xff;
    uVar9 = uVar13 & 0xff;
    uVar13 = uVar13 & 0xff;
    bVar35 = ((param_3 & 0xff) != 0) * (uVar7 < 0x100) * cVar25 - (0xff < uVar7);
    uVar37 = (ushort)bVar35;
    bVar14 = ((param_3 & 0xff) != 0) * (uVar8 < 0x100) * cVar25 - (0xff < uVar8);
    bVar15 = ((param_3 & 0xff) != 0) * (uVar9 < 0x100) * cVar25 - (0xff < uVar9);
    bVar16 = ((param_3 & 0xff) != 0) * (uVar13 < 0x100) * cVar25 - (0xff < uVar13);
    bVar17 = ((param_3 & 0xff) != 0) * (uVar7 < 0x100) * cVar25 - (0xff < uVar7);
    bVar18 = ((param_3 & 0xff) != 0) * (uVar8 < 0x100) * cVar25 - (0xff < uVar8);
    bVar19 = ((param_3 & 0xff) != 0) * (uVar9 < 0x100) * cVar25 - (0xff < uVar9);
    bVar20 = ((param_3 & 0xff) != 0) * (uVar13 < 0x100) * cVar25 - (0xff < uVar13);
    cVar21 = (bVar35 != 0) * (uVar37 < 0x100) * bVar35 - (0xff < uVar37);
    uVar13 = (ushort)bVar14;
    cVar22 = (bVar14 != 0) * (uVar13 < 0x100) * bVar14 - (0xff < uVar13);
    uVar7 = (ushort)bVar15;
    cVar23 = (bVar15 != 0) * (uVar7 < 0x100) * bVar15 - (0xff < uVar7);
    uVar8 = (ushort)bVar16;
    cVar24 = (bVar16 != 0) * (uVar8 < 0x100) * bVar16 - (0xff < uVar8);
    uVar9 = (ushort)bVar17;
    cStack_94 = (bVar17 != 0) * (uVar9 < 0x100) * bVar17 - (0xff < uVar9);
    uVar11 = (ushort)bVar18;
    cStack_93 = (bVar18 != 0) * (uVar11 < 0x100) * bVar18 - (0xff < uVar11);
    uVar10 = (ushort)bVar19;
    cStack_92 = (bVar19 != 0) * (uVar10 < 0x100) * bVar19 - (0xff < uVar10);
    uVar12 = (ushort)bVar20;
    cStack_91 = (bVar20 != 0) * (uVar12 < 0x100) * bVar20 - (0xff < uVar12);
    cStack_90 = (bVar35 != 0) * (uVar37 < 0x100) * bVar35 - (0xff < uVar37);
    cStack_8f = (bVar14 != 0) * (uVar13 < 0x100) * bVar14 - (0xff < uVar13);
    cStack_8e = (bVar15 != 0) * (uVar7 < 0x100) * bVar15 - (0xff < uVar7);
    cStack_8d = (bVar16 != 0) * (uVar8 < 0x100) * bVar16 - (0xff < uVar8);
    cStack_8c = (bVar17 != 0) * (uVar9 < 0x100) * bVar17 - (0xff < uVar9);
    cStack_8b = (bVar18 != 0) * (uVar11 < 0x100) * bVar18 - (0xff < uVar11);
    cStack_8a = (bVar19 != 0) * (uVar10 < 0x100) * bVar19 - (0xff < uVar10);
    cStack_89 = (bVar20 != 0) * (uVar12 < 0x100) * bVar20 - (0xff < uVar12);
    local_98._0_2_ = CONCAT11(cVar22,cVar21);
    local_98._0_3_ = CONCAT12(cVar23,(undefined2)local_98);
    local_98 = CONCAT13(cVar24,(undefined3)local_98);
    do {
      uVar4 = *(undefined4 *)pcVar27;
      *(uint *)pcVar27 =
           CONCAT13(cVar24 + (char)((uint)uVar4 >> 0x18),
                    CONCAT12(cVar23 + (char)((uint)uVar4 >> 0x10),
                             CONCAT11(cVar22 + (char)((uint)uVar4 >> 8),cVar21 + (char)uVar4)));
      uVar4 = *(undefined4 *)(pcVar27 + 4);
      *(uint *)(pcVar27 + 4) =
           CONCAT13(cVar24 + (char)((uint)uVar4 >> 0x18),
                    CONCAT12(cVar23 + (char)((uint)uVar4 >> 0x10),
                             CONCAT11(cVar22 + (char)((uint)uVar4 >> 8),cVar21 + (char)uVar4)));
      uVar4 = *(undefined4 *)(pcVar27 + 8);
      *(uint *)(pcVar27 + 8) =
           CONCAT13(cVar24 + (char)((uint)uVar4 >> 0x18),
                    CONCAT12(cVar23 + (char)((uint)uVar4 >> 0x10),
                             CONCAT11(cVar22 + (char)((uint)uVar4 >> 8),cVar21 + (char)uVar4)));
      uVar4 = *(undefined4 *)(pcVar27 + 0xc);
      *(uint *)(pcVar27 + 0xc) =
           CONCAT13(cVar24 + (char)((uint)uVar4 >> 0x18),
                    CONCAT12(cVar23 + (char)((uint)uVar4 >> 0x10),
                             CONCAT11(cVar22 + (char)((uint)uVar4 >> 8),cVar21 + (char)uVar4)));
      pcVar27 = pcVar27 + 0x10;
      uVar32 = uVar32 + 0x10;
    } while (uVar32 != (uVar30 & 0xfffffffffffffff0));
  }
  for (; pcVar27 != pcVar28; pcVar27 = pcVar27 + 1) {
    *pcVar27 = *pcVar27 + cVar25;
  }
  local_res20 = -(param_3 != 0) & 0x80;
  bVar35 = 1;
  do {
    bVar14 = local_res20;
    local_res18[0] = bVar35;
    pQVar29 = (QByteArray *)QByteArray::QByteArray(local_88,(char *)local_res18,1);
    pQVar29 = QByteArray::append(pQVar29,local_c8);
    QByteArray::QByteArray(local_b0,pQVar29);
    QByteArray::~QByteArray(local_88);
    pQVar29 = (QByteArray *)QByteArray::QByteArray(local_80,local_b0);
    pQVar29 = QByteArray::append(pQVar29,'\0');
    QByteArray::QByteArray(local_b8,pQVar29);
    QByteArray::~QByteArray(local_80);
    pQVar29 = (QByteArray *)QByteArray::QByteArray(local_78,local_b8);
    pQVar29 = QByteArray::append(pQVar29,local_d0);
    QByteArray::QByteArray(local_c0,pQVar29);
    QByteArray::~QByteArray(local_78);
    pQVar29 = (QByteArray *)QByteArray::QByteArray(local_70,local_c0);
    pQVar29 = QByteArray::append(pQVar29,bVar14);
    QByteArray::QByteArray(local_a8,pQVar29);
    QByteArray::~QByteArray(local_70);
    QByteArray::~QByteArray(local_c0);
    QByteArray::~QByteArray(local_b8);
    QByteArray::~QByteArray(local_b0);
    puVar5 = (undefined8 *)*param_2;
    local_68 = *(code **)*puVar5;
    QByteArray::QByteArray(local_d8,local_a8);
    local_e0 = QArrayData::allocate(8,8,1,0);
    if (local_e0 == (QArrayData *)0x0) {
      qBadAlloc();
    }
    pQVar29 = local_d8;
    pQVar34 = local_e0 + *(longlong *)(local_e0 + 0x10);
    do {
      pQVar33 = pQVar29 + 8;
      QByteArray::QByteArray((QByteArray *)pQVar34,pQVar29);
      pQVar29 = pQVar33;
      pQVar34 = (QArrayData *)(pQVar34 + 8);
    } while (pQVar33 != local_d0);
    *(undefined4 *)(local_e0 + 4) = 1;
    pQVar29 = (QByteArray *)(*local_68)(puVar5,&local_98,0,&local_e0);
    QByteArray::append(param_1,pQVar29);
    QByteArray::~QByteArray((QByteArray *)&local_98);
    pQVar34 = local_e0;
    if (*(int *)local_e0 == 0) {
LAB_1404164b0:
      pQVar33 = (QByteArray *)
                (local_e0 + *(longlong *)(local_e0 + 0x10) + (longlong)*(int *)(local_e0 + 4) * 8);
      for (pQVar29 = (QByteArray *)(local_e0 + *(longlong *)(local_e0 + 0x10)); pQVar29 != pQVar33;
          pQVar29 = pQVar29 + 8) {
        QByteArray::~QByteArray(pQVar29);
      }
      QArrayData::deallocate(pQVar34,8,8);
    }
    else if (*(int *)local_e0 != -1) {
      LOCK();
      iVar3 = *(int *)local_e0;
      *(int *)local_e0 = *(int *)local_e0 + -1;
      UNLOCK();
      if (iVar3 == 1) goto LAB_1404164b0;
    }
    _eh_vector_destructor_iterator_(local_d8,8,1,~QByteArray_exref);
    QByteArray::~QByteArray(local_a8);
    bVar35 = bVar35 + 1;
    if (3 - (param_3 != 0) <= (uint)bVar35) {
      QByteArray::~QByteArray(local_d0);
      QByteArray::~QByteArray(local_c8);
      plVar6 = (longlong *)param_2[1];
      if (plVar6 != (longlong *)0x0) {
        LOCK();
        plVar1 = plVar6 + 1;
        lVar26 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar26 == 1) {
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
  } while( true );
}

/* [VA: 0x1404165a0 | MOBILeditForensic.exe.c:670574] */
QByteArray * FUN_1404165a0(QByteArray *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int iVar2;
  undefined8 *puVar3;
  code *pcVar4;
  undefined8 uVar5;
  longlong *plVar6;
  longlong lVar7;
  QArrayData *pQVar8;
  ulong uVar9;
  char *pcVar10;
  int *piVar11;
  QByteArray *pQVar12;
  QByteArray *pQVar13;
  bool local_res18 [8];
  QByteArray local_res20 [8];
  longlong local_60;
  longlong local_58;
  QArrayData *local_50;
  QByteArray local_48 [16];
  
  puVar3 = (undefined8 *)*param_2;
  pcVar4 = *(code **)*puVar3;
  local_50 = QArrayData::sharedNull();
  (*pcVar4)(puVar3,&local_58,4,&local_50);
  pQVar8 = local_50;
  if (*(int *)local_50 == 0) {
LAB_140416601:
    pQVar13 = (QByteArray *)
              (local_50 + *(longlong *)(local_50 + 0x10) + (longlong)*(int *)(local_50 + 4) * 8);
    for (pQVar12 = (QByteArray *)(local_50 + *(longlong *)(local_50 + 0x10)); pQVar12 != pQVar13;
        pQVar12 = pQVar12 + 8) {
      QByteArray::~QByteArray(pQVar12);
    }
    QArrayData::deallocate(pQVar8,8,8);
  }
  else if (*(int *)local_50 != -1) {
    LOCK();
    iVar2 = *(int *)local_50;
    *(int *)local_50 = *(int *)local_50 + -1;
    UNLOCK();
    if (iVar2 == 1) goto LAB_140416601;
  }
  puVar3 = (undefined8 *)*param_2;
  pcVar4 = *(code **)*puVar3;
  local_50 = QArrayData::sharedNull();
  (*pcVar4)(puVar3,&local_60,5,&local_50);
  pQVar8 = local_50;
  if (*(int *)local_50 != 0) {
    if (*(int *)local_50 == -1) goto LAB_1404166c4;
    LOCK();
    iVar2 = *(int *)local_50;
    *(int *)local_50 = *(int *)local_50 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1404166c4;
  }
  pQVar13 = (QByteArray *)
            (local_50 + *(longlong *)(local_50 + 0x10) + (longlong)*(int *)(local_50 + 4) * 8);
  for (pQVar12 = (QByteArray *)(local_50 + *(longlong *)(local_50 + 0x10)); pQVar12 != pQVar13;
      pQVar12 = pQVar12 + 8) {
    QByteArray::~QByteArray(pQVar12);
  }
  QArrayData::deallocate(pQVar8,8,8);
LAB_1404166c4:
  if ((*(uint *)(local_58 + 4) < 0x148) || (*(int *)(local_60 + 4) != 4)) {
    QByteArray::QByteArray(param_1);
    QByteArray::~QByteArray((QByteArray *)&local_60);
    QByteArray::~QByteArray((QByteArray *)&local_58);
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
        piVar11 = (int *)((longlong)plVar6 + 0xc);
        iVar2 = *piVar11;
        *piVar11 = *piVar11 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar6 + 8))(plVar6);
        }
      }
    }
  }
  else {
    pcVar10 = QByteArray::data((QByteArray *)&local_58);
    uVar5 = *(undefined8 *)(pcVar10 + 0x140);
    piVar11 = (int *)QByteArray::data((QByteArray *)&local_60);
    local_res18[0] = false;
    pQVar12 = (QByteArray *)QByteArray::number((uint)local_res20,*piVar11);
    uVar9 = QByteArray::toULong(pQVar12,local_res18,10);
    QByteArray::~QByteArray(local_res20);
    if (local_res18[0] == false) {
      pQVar12 = (QByteArray *)QByteArray::QByteArray(local_48);
      QByteArray::QByteArray(param_1,pQVar12);
      pQVar12 = local_48;
    }
    else {
      pQVar12 = FUN_140416800(local_res20,uVar5,uVar9);
      QByteArray::QByteArray(param_1,pQVar12);
      pQVar12 = local_res20;
    }
    QByteArray::~QByteArray(pQVar12);
    QByteArray::~QByteArray((QByteArray *)&local_60);
    QByteArray::~QByteArray((QByteArray *)&local_58);
    FUN_1403a0000((longlong)param_2);
  }
  return param_1;
}

/* [VA: 0x140416800 | MOBILeditForensic.exe.c:670692] */
QByteArray * FUN_140416800(QByteArray *param_1,undefined8 param_2,uint param_3)

{
  char cVar1;
  char cVar2;
  QByteRef *pQVar3;
  uint uVar4;
  ushort uVar5;
  ushort uVar6;
  byte bVar7;
  longlong lVar8;
  uint uVar9;
  ushort *puVar10;
  ushort local_res10 [4];
  undefined1 local_70 [16];
  undefined1 local_60 [16];
  undefined1 local_50 [16];
  undefined1 local_40 [24];
  
  uVar9 = 0;
  uVar5 = (ushort)((ulonglong)param_2 >> 0x10);
  uVar6 = (ushort)((ulonglong)param_2 >> 0x20);
  cVar2 = (char)(param_3 / 10);
  bVar7 = (char)param_3 + cVar2 * -10;
  local_res10[0] = (ushort)param_2 << (0x10 - bVar7 & 0x1f) | (ushort)param_2 >> (bVar7 & 0x1f);
  uVar4 = (param_3 / 10) / 10;
  cVar1 = (char)uVar4;
  bVar7 = cVar2 + cVar1 * -10;
  local_res10[1] = uVar5 << (0x10 - bVar7 & 0x1f) | uVar5 >> (bVar7 & 0x1f);
  uVar4 = uVar4 / 10;
  cVar2 = (char)uVar4;
  bVar7 = cVar1 + cVar2 * -10;
  local_res10[2] = uVar6 << (0x10 - bVar7 & 0x1f) | uVar6 >> (bVar7 & 0x1f);
  bVar7 = cVar2 + (char)(uVar4 / 10) * -10;
  uVar5 = (ushort)((ulonglong)param_2 >> 0x30);
  local_res10[3] = uVar5 << (0x10 - bVar7 & 0x1f) | uVar5 >> (bVar7 & 0x1f);
  QByteArray::QByteArray(param_1,0x26,'\0');
  uVar4 = 0;
  puVar10 = local_res10;
  lVar8 = 4;
  do {
    uVar5 = *puVar10;
    pQVar3 = (QByteRef *)QByteArray::operator[](param_1,(uint)local_70);
    QByteRef::operator=(pQVar3,(byte)uVar5 & 0x1f);
    uVar5 = *puVar10;
    pQVar3 = (QByteRef *)QByteArray::operator[](param_1,(uint)local_60);
    QByteRef::operator=(pQVar3,(byte)uVar5 >> 3);
    bVar7 = (byte)(uVar5 >> 8);
    pQVar3 = (QByteRef *)QByteArray::operator[](param_1,(uint)local_50);
    QByteRef::operator=(pQVar3,bVar7 & 0x1f);
    uVar4 = uVar4 + 4;
    pQVar3 = (QByteRef *)QByteArray::operator[](param_1,(uint)local_40);
    QByteRef::operator=(pQVar3,bVar7 >> 3);
    puVar10 = puVar10 + 1;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  if (uVar4 != 0) {
    do {
      pQVar3 = (QByteRef *)QByteArray::operator[](param_1,(uint)local_40);
      cVar2 = QByteRef::operator_char(pQVar3);
      cVar2 = "ABCDEFGHIJKLMNOPQRSTUVWSYZ456789"[cVar2];
      pQVar3 = (QByteRef *)QByteArray::operator[](param_1,(uint)local_50);
      QByteRef::operator=(pQVar3,cVar2);
      uVar9 = uVar9 + 1;
    } while (uVar9 < uVar4);
  }
  QByteArray::resize(param_1,uVar4);
  return param_1;
}

/* [VA: 0x140416a80 | MOBILeditForensic.exe.c:670764] */
QByteArray * FUN_140416a80(QByteArray *param_1,char *param_2)

{
  char *pcVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  char *local_res10;
  longlong local_res18;
  undefined8 *local_res20;
  
  pcVar1 = param_2 + 0x10;
  if (*(char **)pcVar1 == (char *)0x0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                           ,0x10);
    QTextStream::operator<<((QTextStream *)*puVar3,"Failed reading oem pubkey - vbmeta is empty");
  }
  else {
    local_res10 = (char *)0x0;
    local_res18 = 0;
    if (0xf < *(ulonglong *)(param_2 + 0x18)) {
      param_2 = *(char **)param_2;
    }
    uVar4 = FUN_14047c3e0(param_2,*(char **)pcVar1,&local_res10,&local_res18);
    if ((((int)uVar4 == 0) && (local_res10 != (char *)0x0)) && (local_res18 != 0)) {
      QByteArray::QByteArray(param_1,local_res10,(int)local_res18);
      return param_1;
    }
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptPlatform.cpp"
                           ,0x19);
    QTextStream::operator<<((QTextStream *)*puVar3,"Failed reading oem pubkey from vbmeta");
  }
  if (local_res20 != (undefined8 *)0x0) {
    (**(code **)*local_res20)(local_res20,1);
  }
  QByteArray::QByteArray(param_1);
  return param_1;
}

/* [VA: 0x140416b90 | MOBILeditForensic.exe.c:670809] */
void FUN_140416b90(longlong *param_1)

{
  FUN_1403e86d0(*param_1,1);
  return;
}

/* [VA: 0x140416ba0 | MOBILeditForensic.exe.c:670818] */
undefined8 FUN_140416ba0(undefined8 *param_1)

{
  int iVar1;
  
  iVar1 = FUN_1403e8720((longlong *)*param_1);
  switch(iVar1) {
  default:
    return 0;
  case 1:
    return 1;
  case 2:
  case 3:
  case 4:
  case 5:
  case 7:
  case 9:
    return 2;
  case 8:
    return 3;
  }
}

/* [VA: 0x140416c20 | MOBILeditForensic.exe.c:670843] */
void FUN_140416c20(ulonglong *param_1,ulonglong *param_2)

{
  ulonglong *puVar1;
  void *pvVar2;
  void *pvVar3;
  ulonglong *puVar4;
  
  if (param_1 != param_2) {
    puVar4 = param_1 + 7;
    do {
      if (0xf < *puVar4) {
        pvVar2 = (void *)puVar4[-3];
        pvVar3 = pvVar2;
        if ((0xfff < *puVar4 + 1) &&
           (pvVar3 = *(void **)((longlong)pvVar2 - 8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) goto LAB_140416cfd;
        thunk_FUN_140e3676c(pvVar3);
      }
      puVar4[-1] = 0;
      *puVar4 = 0xf;
      *(undefined1 *)(puVar4 + -3) = 0;
      if (0xf < puVar4[-4]) {
        pvVar2 = (void *)puVar4[-7];
        pvVar3 = pvVar2;
        if ((0xfff < puVar4[-4] + 1) &&
           (pvVar3 = *(void **)((longlong)pvVar2 - 8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
LAB_140416cfd:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar3);
      }
      puVar4[-5] = 0;
      puVar4[-4] = 0xf;
      *(undefined1 *)(puVar4 + -7) = 0;
      puVar1 = puVar4 + 1;
      puVar4 = puVar4 + 8;
    } while (puVar1 != param_2);
  }
  return;
}
