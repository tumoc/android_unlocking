/*
 * File: 03_tee_huawei_kirin_trustedcore.c
 * Subsystem: Huawei HiSilicon Kirin TrustedCore v1/v2 TEE & HIKM (0x48494B4D) Keymaster Unwrapper
 * Original Units: AndroidDecryptTrustedCoreTee.cpp
 * VA Ranges: 0x140464930..0x140466af0
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x140464930 | MOBILeditForensic.exe.c:729399] */
QByteArray *
FUN_140464930(longlong param_1,QByteArray *param_2,ulonglong param_3,QByteArray *param_4,
             QByteArray *param_5)

{
  int iVar1;
  QByteArray *pQVar2;
  QByteRef *this;
  longlong lVar3;
  undefined8 *puVar4;
  uint uVar5;
  uint uVar6;
  QByteArray *pQVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  uint uVar10;
  QArrayData *pQVar11;
  QArrayData *local_res18;
  QByteArray *local_res20;
  QByteArray local_50 [8];
  QByteArray local_48 [16];
  
  local_res20 = param_4;
  QByteArray::QByteArray(param_2);
  QByteArray::QByteArray(local_50,param_4);
  local_res18 = QArrayData::allocate(8,8,1,0);
  if (local_res18 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  pQVar2 = local_50;
  pQVar11 = local_res18 + *(longlong *)(local_res18 + 0x10);
  do {
    pQVar7 = pQVar2 + 8;
    QByteArray::QByteArray((QByteArray *)pQVar11,pQVar2);
    pQVar2 = pQVar7;
    pQVar11 = (QArrayData *)(pQVar11 + 8);
  } while (pQVar7 != local_48);
  *(uint *)(local_res18 + 4) = 1;
  _eh_vector_destructor_iterator_(local_50,8,1,~QByteArray_exref);
  if (param_5 != (QByteArray *)0x0) {
    uVar6 = *(uint *)(local_res18 + 8) & 0x7fffffff;
    uVar10 = *(uint *)(local_res18 + 4) + 1;
    if ((*(uint *)local_res18 < 2) && (uVar10 <= uVar6)) {
      QByteArray::QByteArray
                ((QByteArray *)
                 (local_res18 +
                 *(longlong *)(local_res18 + 0x10) + (longlong)(int)*(uint *)(local_res18 + 4) * 8),
                 param_5);
    }
    else {
      QByteArray::QByteArray((QByteArray *)&param_5,param_5);
      if (uVar6 < uVar10) {
        uVar5 = *(uint *)(local_res18 + 4) + 1;
      }
      else {
        uVar5 = *(uint *)(local_res18 + 8) & 0x7fffffff;
      }
      FUN_140394e60((longlong *)&local_res18,uVar5,-(uint)(uVar6 < uVar10) & 8);
      QByteArray::QByteArray
                ((QByteArray *)
                 (local_res18 +
                 *(longlong *)(local_res18 + 0x10) + (longlong)(int)*(uint *)(local_res18 + 4) * 8),
                 (QByteArray *)&param_5);
      QByteArray::~QByteArray((QByteArray *)&param_5);
    }
    *(uint *)(local_res18 + 4) = *(uint *)(local_res18 + 4) + 1;
  }
  uVar9 = param_3 >> 4;
  if (uVar9 == 1) {
    pQVar2 = FUN_140415510(*(undefined8 **)(param_1 + 0x18),(QByteArray *)&param_5,&local_res18);
    QByteArray::operator=(param_2,pQVar2);
LAB_140464bdc:
    QByteArray::~QByteArray((QByteArray *)&param_5);
  }
  else {
    if (1 < *(uint *)local_res18) {
      if ((*(uint *)(local_res18 + 8) & 0x7fffffff) == 0) {
        local_res18 = QArrayData::allocate(8,8,0,2);
      }
      else {
        FUN_140394e60((longlong *)&local_res18,*(uint *)(local_res18 + 8) & 0x7fffffff,0);
      }
    }
    QByteArray::append((QByteArray *)(local_res18 + *(longlong *)(local_res18 + 0x10)),'\0');
    uVar8 = 0;
    if (uVar9 != 0) {
      do {
        if (1 < *(uint *)local_res18) {
          if ((*(uint *)(local_res18 + 8) & 0x7fffffff) == 0) {
            local_res18 = QArrayData::allocate(8,8,0,2);
          }
          else {
            FUN_140394e60((longlong *)&local_res18,*(uint *)(local_res18 + 8) & 0x7fffffff,0);
          }
        }
        this = (QByteRef *)
               QByteArray::back((QByteArray *)(local_res18 + *(longlong *)(local_res18 + 0x10)));
        QByteRef::operator=(this,(char)uVar8);
        FUN_140415510(*(undefined8 **)(param_1 + 0x18),(QByteArray *)&param_5,&local_res18);
        if (*(int *)(param_5 + 4) == 0) {
          QByteArray::clear(param_2);
          goto LAB_140464bdc;
        }
        QByteArray::append(param_2,(QByteArray *)&param_5);
        QByteArray::~QByteArray((QByteArray *)&param_5);
        uVar8 = uVar8 + 1;
      } while (uVar8 < uVar9);
    }
  }
  if (*(int *)(*(longlong *)param_2 + 4) == 0) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&param_5,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0x13e);
    QTextStream::operator<<((QTextStream *)*puVar4,"Failed deriving key");
    if (param_5 != (QByteArray *)0x0) {
      (*(code *)**(undefined8 **)param_5)(param_5,1);
    }
  }
  pQVar11 = local_res18;
  if (*(int *)local_res18 != 0) {
    if (*(int *)local_res18 == -1) goto LAB_140464ca4;
    LOCK();
    iVar1 = *(int *)local_res18;
    *(int *)local_res18 = *(int *)local_res18 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_140464ca4;
  }
  pQVar7 = (QByteArray *)
           (local_res18 +
           *(longlong *)(local_res18 + 0x10) + (longlong)*(int *)(local_res18 + 4) * 8);
  for (pQVar2 = (QByteArray *)(local_res18 + *(longlong *)(local_res18 + 0x10)); pQVar2 != pQVar7;
      pQVar2 = pQVar2 + 8) {
    QByteArray::~QByteArray(pQVar2);
  }
  QArrayData::deallocate(pQVar11,8,8);
LAB_140464ca4:
  QByteArray::~QByteArray(param_4);
  return param_2;
}

/* [VA: 0x140464cc0 | MOBILeditForensic.exe.c:729542] */
QByteArray * FUN_140464cc0(longlong param_1,QByteArray *param_2,QByteArray *param_3,int param_4)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  QString *pQVar3;
  QByteArray *pQVar4;
  QByteArray *pQVar5;
  QByteArray local_40 [8];
  QString local_38 [8];
  undefined8 *local_30;
  QByteArray local_28 [8];
  QByteArray local_20 [8];
  
  QByteArray::QByteArray(local_40,"TrustedCorekeymaster",-1);
  if ((param_4 == 0x6e) || (param_4 == 0xd2)) {
    pQVar4 = (QByteArray *)QByteArray::QByteArray(local_20,local_40);
    FUN_140464930(param_1,param_2,0x20,pQVar4,(QByteArray *)0x0);
  }
  else if ((param_4 == 0xdc) || (param_4 == 0xe6)) {
    pQVar4 = (QByteArray *)QByteArray::QByteArray(local_28,0x10,'\a');
    pQVar5 = (QByteArray *)QByteArray::QByteArray(local_20,local_40);
    pQVar4 = QByteArray::append(pQVar5,pQVar4);
    QByteArray::QByteArray((QByteArray *)local_38,pQVar4);
    QByteArray::~QByteArray(local_20);
    FUN_140464930(param_1,param_2,0x20,(QByteArray *)local_38,(QByteArray *)0x0);
    QByteArray::~QByteArray(local_28);
  }
  else if (param_4 == 300) {
    pQVar4 = (QByteArray *)QByteArray::QByteArray(local_20,0x10,'\a');
    pQVar5 = (QByteArray *)QByteArray::QByteArray((QByteArray *)&local_30,local_40);
    pQVar4 = QByteArray::append(pQVar5,pQVar4);
    QByteArray::QByteArray((QByteArray *)local_38,pQVar4);
    QByteArray::~QByteArray((QByteArray *)&local_30);
    pQVar4 = FUN_140464800(local_28,(QByteArray *)local_38,param_3);
    FUN_140464930(param_1,param_2,0x20,pQVar4,(QByteArray *)0x0);
    QByteArray::~QByteArray((QByteArray *)local_38);
    QByteArray::~QByteArray(local_20);
  }
  else {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_30,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0x164);
    this = QTextStream::operator<<((QTextStream *)*puVar2,"Unsupported keymaster key version:");
    pQVar3 = (QString *)QString::number((uint)local_38,param_4);
    QTextStream::operator<<(this,pQVar3);
    QString::~QString(local_38);
    if (local_30 != (undefined8 *)0x0) {
      (**(code **)*local_30)(local_30,1);
    }
    QByteArray::QByteArray(param_2);
  }
  QByteArray::~QByteArray(local_40);
  return param_2;
}

/* [VA: 0x140464f10 | MOBILeditForensic.exe.c:729602] */
QByteArray * FUN_140464f10(longlong param_1,QByteArray *param_2,QByteArray *param_3)

{
  QByteArray *pQVar1;
  longlong lVar2;
  undefined8 *puVar3;
  longlong local_res20;
  QByteArray local_30 [8];
  QByteArray local_28 [8];
  QByteArray local_20 [8];
  undefined8 *local_18 [2];
  
  QByteArray::fromRawData((char *)local_28,0x41cf3888);
  QByteArray::fromRawData((char *)local_30,0x41cf3878);
  pQVar1 = (QByteArray *)QByteArray::QByteArray(local_20,local_28);
  FUN_140464930(param_1,(QByteArray *)&local_res20,0x10,pQVar1,(QByteArray *)0x0);
  if (*(int *)(local_res20 + 4) == 0x10) {
    QByteArray::append(param_3,local_30);
    pQVar1 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_18,param_3);
    FUN_140464930(param_1,param_2,0x40,pQVar1,(QByteArray *)&local_res20);
  }
  else {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0x14e);
    QTextStream::operator<<((QTextStream *)*puVar3,"Failed deriving user key");
    if (local_18[0] != (undefined8 *)0x0) {
      (**(code **)*local_18[0])(local_18[0],1);
    }
    QByteArray::QByteArray(param_2);
  }
  QByteArray::~QByteArray((QByteArray *)&local_res20);
  QByteArray::~QByteArray(local_30);
  QByteArray::~QByteArray(local_28);
  QByteArray::~QByteArray(param_3);
  return param_2;
}

/* [VA: 0x140465080 | MOBILeditForensic.exe.c:729643] */
ulonglong FUN_140465080(longlong param_1,undefined8 *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  QString *pQVar3;
  ulonglong extraout_RAX;
  ulonglong uVar4;
  QByteArray *pQVar5;
  longlong *plVar6;
  void *pvVar7;
  longlong local_res10;
  longlong local_res18;
  undefined8 *local_res20;
  undefined8 *local_48;
  void *local_40;
  ulonglong local_28;
  
  if (param_2[1] != 0x40) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_48,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0x109);
    this = QTextStream::operator<<((QTextStream *)*puVar2,"Invalid fscrypt key size: ");
    pQVar3 = (QString *)QString::number((__uint64)&local_res20,(int)param_2[1]);
    QTextStream::operator<<(this,pQVar3);
    QString::~QString((QString *)&local_res20);
    uVar4 = extraout_RAX;
    if (local_48 != (undefined8 *)0x0) {
      uVar4 = (**(code **)*local_48)(local_48,1);
    }
    return uVar4 & 0xffffffffffffff00;
  }
  pQVar5 = (QByteArray *)QByteArray::fromRawData((char *)&local_res20,(int)*param_2);
  FUN_140464f10(param_1,(QByteArray *)&local_res10,pQVar5);
  if (*(int *)(local_res10 + 4) == 0x40) {
    pQVar5 = (QByteArray *)
             QByteArray::QByteArray((QByteArray *)&local_48,(QByteArray *)&local_res10);
    FUN_140464f10(param_1,(QByteArray *)&local_res18,pQVar5);
    if (*(int *)(local_res18 + 4) == 0x40) {
      plVar6 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res10);
      FUN_14030e920(param_2 + 6,plVar6);
      if (0xf < local_28) {
        pvVar7 = local_40;
        if ((0xfff < local_28 + 1) &&
           (pvVar7 = *(void **)((longlong)local_40 + -8),
           0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar7);
      }
      plVar6 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res18);
      FUN_14030e920(param_2 + 2,plVar6);
      if (0xf < local_28) {
        pvVar7 = local_40;
        if ((0xfff < local_28 + 1) &&
           (pvVar7 = *(void **)((longlong)local_40 + -8),
           0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar7);
      }
      uVar4 = 1;
    }
    else {
      lVar1 = FUN_1400e1f80();
      puVar2 = FUN_140565240(lVar1,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                             ,0x115);
      QTextStream::operator<<((QTextStream *)*puVar2,"Cannot derive fbe2 kernel key");
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
      uVar4 = 0;
    }
    QByteArray::~QByteArray((QByteArray *)&local_res18);
  }
  else {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_48,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0x10f);
    QTextStream::operator<<((QTextStream *)*puVar2,"Cannot derive fbe2 ufs key");
    if (local_48 != (undefined8 *)0x0) {
      (**(code **)*local_48)(local_48,1);
    }
    uVar4 = 0;
  }
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  return uVar4;
}

/* [VA: 0x1404652f0 | MOBILeditForensic.exe.c:729740] */
ulonglong FUN_1404652f0(longlong param_1,longlong *param_2)

{
  byte *pbVar1;
  undefined8 uVar2;
  void *pvVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  QByteArray *pQVar7;
  QByteArray *pQVar8;
  longlong *plVar9;
  ulonglong uVar10;
  void *pvVar11;
  size_t sVar12;
  undefined8 *local_res10;
  QByteArray local_res18 [8];
  undefined8 local_res20;
  QByteArray local_58 [8];
  QByteArray local_50 [8];
  QByteArray local_48 [8];
  undefined1 local_40;
  undefined7 uStack_3f;
  undefined8 local_30;
  ulonglong uStack_28;
  
  pbVar1 = (byte *)*param_2;
  if ((param_2[1] == 0x3a) && (&DAT_00000008 <= pbVar1 + (0x3a - (longlong)(pbVar1 + 0x11)))) {
    uVar2 = *(undefined8 *)(pbVar1 + 0x11);
    if (*pbVar1 < 6) {
      FUN_140295800(param_2 + 6,pbVar1,0x11);
      local_res20 = uVar2;
      pQVar7 = (QByteArray *)QByteArray::QByteArray(local_48,0x10,'\v');
      pQVar8 = (QByteArray *)QByteArray::fromRawData((char *)local_50,(int)&local_res20);
      pQVar8 = (QByteArray *)QByteArray::QByteArray(local_58,pQVar8);
      pQVar7 = QByteArray::append(pQVar8,pQVar7);
      QByteArray::QByteArray((QByteArray *)&local_res10,pQVar7);
      QByteArray::~QByteArray(local_58);
      FUN_140464930(param_1,local_res18,0x20,(QByteArray *)&local_res10,(QByteArray *)0x0);
      QByteArray::~QByteArray(local_50);
      QByteArray::~QByteArray(local_48);
      plVar9 = (longlong *)QByteArray::toStdString(local_res18);
      FUN_14030e920(param_2 + 2,plVar9);
      if (0xf < uStack_28) {
        pvVar3 = (void *)CONCAT71(uStack_3f,local_40);
        pvVar11 = pvVar3;
        if ((0xfff < uStack_28 + 1) &&
           (pvVar11 = *(void **)((longlong)pvVar3 + -8),
           0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar11);
      }
      local_30 = 0;
      uStack_28 = 0xf;
      local_40 = 0;
      QByteArray::~QByteArray(local_res18);
      if (0x18 < (ulonglong)param_2[1]) {
        uVar10 = param_2[1] - 0x19;
        sVar12 = 0x20;
        if (uVar10 < 0x20) {
          sVar12 = uVar10;
        }
        plVar9 = FUN_140295800(param_2 + 0xe,(void *)(*param_2 + 0x19),sVar12);
        *(undefined4 *)(param_2 + 0x12) = 0;
        return CONCAT71((int7)((ulonglong)plVar9 >> 8),1);
      }
                    // WARNING: Subroutine does not return
      FUN_1404571c0();
    }
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res10,3,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0xf5);
    pQVar6 = QTextStream::operator<<
                       ((QTextStream *)*puVar5,
                        "Offline bruteforce not possible for TrustedCore password_handle_t.version > 5"
                       );
  }
  else {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0xf0);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Invalid password_handle_t size: ");
    pQVar6 = QTextStream::operator<<(pQVar6,param_2[1]);
  }
  if (local_res10 != (undefined8 *)0x0) {
    pQVar6 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
  }
  return (ulonglong)pQVar6 & 0xffffffffffffff00;
}

/* [VA: 0x140465580 | MOBILeditForensic.exe.c:729836] */
ulonglong FUN_140465580(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 ******ppppppuVar4;
  undefined8 *******pppppppuVar5;
  ulonglong unaff_RBX;
  void *pvVar6;
  int iVar7;
  ulonglong _Size;
  undefined8 *******pppppppuVar8;
  undefined8 *******pppppppuVar9;
  undefined4 local_res10;
  undefined4 uStackX_14;
  longlong local_res18;
  basic_string<> local_res20 [8];
  undefined8 ******local_118;
  undefined8 uStack_110;
  undefined8 *local_108;
  ulonglong uStack_100;
  void *local_f8;
  ulonglong local_e0;
  longlong local_d8 [8];
  int local_94;
  undefined8 ******local_88 [3];
  ulonglong local_70;
  undefined8 ******local_68 [2];
  undefined8 *local_58;
  ulonglong local_50;
  char local_48;
  
  local_res10 = 0;
  if (param_2[1] == 0) {
    return unaff_RBX;
  }
  FUN_140465b60(local_d8,param_2);
  if (local_48 == '\0') {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0xcd);
    QTextStream::operator<<((QTextStream *)*puVar2,"Failed parsing TrustedCore keymaster_key_blob");
    puVar2 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
    if (puVar2 != (undefined8 *)0x0) {
      (**(code **)*puVar2)(puVar2,1);
    }
    goto LAB_1404659a7;
  }
  FUN_14047ed10((longlong *)param_2[0xc],&local_118,0x90000259,&PTR_143021428);
  QByteArray::fromStdString(local_res20);
  if (0xf < uStack_100) {
    ppppppuVar4 = local_118;
    if ((0xfff < uStack_100 + 1) &&
       (ppppppuVar4 = (undefined8 ******)local_118[-1],
       0x1f < (ulonglong)((longlong)local_118 + (-8 - (longlong)ppppppuVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppppuVar4);
  }
  local_108 = (undefined8 *)0x0;
  uStack_100 = 0xf;
  local_118 = (undefined8 ******)((ulonglong)local_118 & 0xffffffffffffff00);
  FUN_140464cc0(param_1,(QByteArray *)&local_res18,(QByteArray *)local_res20,local_94);
  if (*(int *)(local_res18 + 4) == 0x20) {
    if ((local_94 == 0xe6) || (iVar7 = 1, local_94 == 0x136)) {
      iVar7 = 4;
    }
    pppppppuVar5 = local_88;
    if (0xf < local_70) {
      pppppppuVar5 = (undefined8 *******)local_88[0];
    }
    puVar3 = (undefined8 *)QByteArray::toStdString((QByteArray *)&local_res18);
    puVar2 = puVar3;
    if (0xf < (ulonglong)puVar3[3]) {
      puVar2 = (undefined8 *)*puVar3;
    }
    lVar1 = puVar3[2];
    pppppppuVar9 = local_68;
    if (0xf < local_50) {
      pppppppuVar9 = (undefined8 *******)local_68[0];
    }
    uStack_110 = 0;
    local_108 = (undefined8 *)0x0;
    uStack_100 = 0xf;
    local_118 = (undefined8 *******)0x0;
    local_res10 = 1;
    if (local_58 == (undefined8 *)0x0) {
      local_108 = local_58;
                    // WARNING: Ignoring partial resolution of indirect
      local_118._0_1_ = 0;
    }
    else if (&DAT_0000000f < local_58) {
      FUN_14030e3d0(&local_118,(ulonglong)local_58,1,(size_t)local_58,'\0');
    }
    else {
      local_108 = local_58;
      memset(&local_118,0,(size_t)local_58);
      *(undefined1 *)((longlong)&local_118 + (longlong)local_58) = 0;
    }
    pppppppuVar8 = &local_118;
    if (0xf < uStack_100) {
      pppppppuVar8 = (undefined8 *******)local_118;
    }
    puVar2 = (undefined8 *)
             FUN_1405db000(iVar7,pppppppuVar9,(ulonglong)local_58,puVar2,lVar1,pppppppuVar8,
                           local_108,pppppppuVar5,0);
    if (local_108 < puVar2) {
      _Size = (longlong)puVar2 - (longlong)local_108;
      if (uStack_100 - (longlong)local_108 < _Size) {
        FUN_14030e3d0(&local_118,_Size,(ulonglong)(byte)local_res10,_Size,'\0');
      }
      else {
        pppppppuVar5 = &local_118;
        if (0xf < uStack_100) {
          pppppppuVar5 = (undefined8 *******)local_118;
        }
        pvVar6 = (void *)((longlong)pppppppuVar5 + (longlong)local_108);
        local_108 = puVar2;
        memset(pvVar6,0,_Size);
        *(undefined1 *)((longlong)pvVar6 + _Size) = 0;
      }
    }
    else {
      pppppppuVar5 = &local_118;
      if (0xf < uStack_100) {
        pppppppuVar5 = (undefined8 *******)local_118;
      }
      local_108 = puVar2;
      *(undefined1 *)((longlong)pppppppuVar5 + (longlong)puVar2) = 0;
    }
    FUN_14030e920(param_2 + 0xd,(longlong *)&local_118);
    if (0xf < uStack_100) {
      pppppppuVar5 = (undefined8 *******)local_118;
      if ((0xfff < uStack_100 + 1) &&
         (pppppppuVar5 = (undefined8 *******)local_118[-1],
         0x1f < (ulonglong)((longlong)local_118 + (-8 - (longlong)pppppppuVar5)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar5);
    }
    local_108 = (undefined8 *)0x0;
    uStack_100 = 0xf;
    local_118 = (undefined8 ******)((ulonglong)local_118 & 0xffffffffffffff00);
    if (0xf < local_e0) {
      pvVar6 = local_f8;
      if ((0xfff < local_e0 + 1) &&
         (pvVar6 = *(void **)((longlong)local_f8 + -8),
         0x1f < (ulonglong)((longlong)local_f8 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar6);
    }
    if (param_2[0xf] == 0) {
      lVar1 = FUN_1400e1f80();
      puVar2 = FUN_140565240(lVar1,(undefined8 *)&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                             ,0xdd);
      QTextStream::operator<<
                ((QTextStream *)*puVar2,"Failed decrypting TrustedCore keymaster_key_blob key");
      goto LAB_140465972;
    }
  }
  else {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0xd5);
    QTextStream::operator<<((QTextStream *)*puVar2,"Failed deriving keymaster key");
LAB_140465972:
    puVar2 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
    if (puVar2 != (undefined8 *)0x0) {
      (**(code **)*puVar2)(puVar2,1);
    }
  }
  QByteArray::~QByteArray((QByteArray *)&local_res18);
  QByteArray::~QByteArray((QByteArray *)local_res20);
LAB_1404659a7:
  if (local_48 != '\0') {
    FUN_140464690(local_d8);
  }
  return unaff_RBX;
}

/* [VA: 0x1404659e0 | MOBILeditForensic.exe.c:730026] */
ulonglong FUN_1404659e0(undefined8 param_1,longlong *param_2)

{
  ulonglong in_RAX;
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  QString *pQVar3;
  ulonglong uVar4;
  undefined8 *local_res10;
  undefined8 *local_res18 [2];
  longlong local_a8 [8];
  int local_64;
  char local_18;
  
  *(undefined4 *)(param_2 + 2) = 0;
  if (param_2[1] == 0) {
    return in_RAX & 0xffffffffffffff00;
  }
  FUN_140465b60(local_a8,param_2);
  if (local_18 == '\0') {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0xae);
    QTextStream::operator<<((QTextStream *)*puVar2,"Failed parsing TrustedCore keymaster_key_blob");
LAB_140465b0f:
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
    uVar4 = 0;
  }
  else {
    if ((((local_64 != 0x6e) && (local_64 != 0xd2)) && (local_64 != 0xdc)) && (local_64 != 0xe6)) {
      if (local_64 != 300) {
        lVar1 = FUN_1400e1f80();
        puVar2 = FUN_140565240(lVar1,local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                               ,0xbc);
        this = QTextStream::operator<<((QTextStream *)*puVar2,"Unsupported keymaster key version:");
        pQVar3 = (QString *)QString::number((uint)&local_res10,local_64);
        QTextStream::operator<<(this,pQVar3);
        QString::~QString((QString *)&local_res10);
        local_res10 = local_res18[0];
        goto LAB_140465b0f;
      }
      *(uint *)(param_2 + 2) = *(uint *)(param_2 + 2) | 2;
    }
    uVar4 = 1;
  }
  if (local_18 != '\0') {
    FUN_140464690(local_a8);
  }
  return uVar4;
}

/* [VA: 0x140465b50 | MOBILeditForensic.exe.c:730084] */
undefined1 FUN_140465b50(void)

{
  return 1;
}

/* ==========================================================================
 * [REA RECONSTRUCTED SYMBOL] CAndroidDecryptTrustedCoreTee::parseHikmBlob (VA: 0x140465b60)
 * Original Unit : AndroidDecryptTrustedCoreTee.cpp
 * Source Line   : MOBILeditForensic.exe.c:730092
 * REA Evidence  : ev_b25d931f7a568d6fa0f663a3c33bf4d06c9801baad81362c91d83520bd7baf8b
 * Role          : Huawei HiSilicon Kirin TrustedCore HIKM (0x48494B4D) outer/inner Keymaster blob parser
 * ========================================================================== */
// WARNING: Removing unreachable block (ram,0x000140465ce5)
// WARNING: Removing unreachable block (ram,0x000140465c3f)
// WARNING: Removing unreachable block (ram,0x000140465c53)
// WARNING: Removing unreachable block (ram,0x000140465c6c)
// WARNING: Removing unreachable block (ram,0x000140465cf8)
// WARNING: Removing unreachable block (ram,0x000140465d0d)
// WARNING: Removing unreachable block (ram,0x000140465d14)

undefined8 * FUN_140465b60(undefined8 *param_1,longlong *param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  ulonglong uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  QString *pQVar9;
  int *piVar10;
  undefined8 uVar11;
  void *pvVar12;
  uint *local_res10;
  uint *local_res18;
  uint *local_res20;
  void *local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  ulonglong uStack_e0;
  void *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  ulonglong uStack_c0;
  int local_b8;
  undefined4 uStack_b4;
  undefined8 local_b0;
  ulonglong local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  ulonglong local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  
  uStack_f0 = 0;
  local_e8 = 0;
  uStack_e0 = 0xf;
  local_f8 = (void *)0x0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0xf;
  local_d8 = (void *)0x0;
  local_b8 = 0;
  uStack_b4 = 0;
  local_b0 = 0;
  uStack_a0 = 0;
  local_98 = 0;
  uStack_90 = 0xf;
  local_a8 = 0;
  uStack_80 = 0;
  local_78 = 0;
  uStack_70 = 0xf;
  local_88 = 0;
  pvVar12 = (void *)*param_2;
  uVar5 = param_2[1];
  lVar6 = uVar5 + (longlong)pvVar12;
  if (((longlong)uVar5 < 0) || (uVar5 < 0x20)) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                           ,0x41);
    QTextStream::operator<<((QTextStream *)*puVar7,"Cannot read keymaster blob hmac signature");
    if (local_res10 != (uint *)0x0) {
      (*(code *)**(undefined8 **)local_res10)(local_res10,1);
    }
    *(undefined1 *)(param_1 + 0x12) = 0;
    FUN_140464750((longlong)&local_b0);
    if (0xf < uStack_c0) {
      pvVar12 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pvVar12 = *(void **)((longlong)local_d8 + -8),
         0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar12)))) goto LAB_1404665a0;
      thunk_FUN_140e3676c(pvVar12);
    }
    if (uStack_e0 < 0x10) {
      return param_1;
    }
    pvVar12 = local_f8;
    if (uStack_e0 + 1 < 0x1000) goto LAB_140465e4d;
    pvVar12 = *(void **)((longlong)local_f8 + -8);
    lVar6 = (longlong)local_f8 - (longlong)pvVar12;
  }
  else {
    piVar10 = (int *)((longlong)pvVar12 + 0x20);
    local_68 = (void *)0x0;
    uStack_60 = 0;
    local_58 = 0;
    uStack_50 = 0;
    if (pvVar12 == (void *)((longlong)pvVar12 + 0x20)) {
      uStack_50 = 0xf;
      local_68 = (void *)0x0;
    }
    else {
      FUN_1400ff800(&local_68,pvVar12,0x20);
    }
    local_f8 = local_68;
    uStack_f0 = uStack_60;
    local_e8 = local_58;
    uStack_e0 = uStack_50;
    if ((lVar6 - (longlong)piVar10 < 0) || ((ulonglong)(lVar6 - (longlong)piVar10) < 0x10)) {
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                             ,0x46);
      QTextStream::operator<<((QTextStream *)*puVar7,"Cannot read keymaster blob iv");
    }
    else {
      piVar1 = (int *)((longlong)pvVar12 + 0x30);
      local_68 = (void *)0x0;
      uStack_60 = 0;
      local_58 = 0;
      uStack_50 = 0;
      if (piVar10 == piVar1) {
        uStack_50 = 0xf;
        local_68 = (void *)0x0;
      }
      else {
        FUN_1400ff800(&local_68,piVar10,0x10);
      }
      local_d8 = local_68;
      uStack_d0 = uStack_60;
      local_c8 = local_58;
      uStack_c0 = uStack_50;
      if ((ulonglong)(lVar6 - (longlong)piVar1) < 4) {
        lVar6 = FUN_1400e1f80();
        puVar7 = FUN_140565240(lVar6,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                               ,0x4b);
        QTextStream::operator<<((QTextStream *)*puVar7,"Cannot read keymaster blob magic");
      }
      else {
        iVar2 = *piVar1;
        local_b8 = iVar2;
        if (iVar2 == 0x48494b4d) {
          if ((ulonglong)(lVar6 - ((longlong)pvVar12 + 0x34)) < 4) {
            lVar6 = FUN_1400e1f80();
            puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                   ,0x55);
            QTextStream::operator<<((QTextStream *)*puVar7,"Cannot read keymaster blob version");
          }
          else {
            uStack_b4 = *(undefined4 *)((longlong)pvVar12 + 0x34);
            if ((ulonglong)(lVar6 - ((longlong)pvVar12 + 0x38)) < 4) {
              lVar6 = FUN_1400e1f80();
              puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                     ,0x5b);
              QTextStream::operator<<
                        ((QTextStream *)*puVar7,"Cannot read keymaster blob keydata offset");
            }
            else {
              uVar3 = *(uint *)((longlong)pvVar12 + 0x38);
              if ((ulonglong)uVar3 < (ulonglong)param_2[1]) {
                if ((ulonglong)(lVar6 - ((longlong)pvVar12 + 0x3c)) < 4) {
                  lVar6 = FUN_1400e1f80();
                  puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                         ,0x67);
                  QTextStream::operator<<
                            ((QTextStream *)*puVar7,"Cannot read keymaster blob unknowndata offset")
                  ;
                  local_res20 = local_res10;
                }
                else if ((ulonglong)(lVar6 - ((longlong)pvVar12 + 0x40)) < 4) {
                  lVar6 = FUN_1400e1f80();
                  puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                         ,0x6d);
                  QTextStream::operator<<
                            ((QTextStream *)*puVar7,"Cannot read keymaster blob keyparams offset");
                  local_res20 = local_res10;
                }
                else {
                  uVar4 = *(uint *)((longlong)pvVar12 + 0x40);
                  if (((ulonglong)uVar4 < (ulonglong)param_2[1]) && (uVar3 < uVar4)) {
                    piVar10 = (int *)(*param_2 + (ulonglong)uVar3);
                    if ((ulonglong)(lVar6 - (longlong)piVar10) < 4) {
                      lVar6 = FUN_1400e1f80();
                      puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                             ,0x79);
                      QTextStream::operator<<
                                ((QTextStream *)*puVar7,"Cannot read keymaster blob keydata magic");
                      local_res20 = local_res10;
                    }
                    else {
                      iVar2 = *piVar10;
                      local_b0 = CONCAT44(local_b0._4_4_,iVar2);
                      local_res10 = (uint *)(piVar10 + 1);
                      if (iVar2 == 0x48494b4d) {
                        uVar11 = FUN_1404645a0((longlong *)&local_res10,lVar6,(longlong *)&local_a8,
                                               0x10);
                        if ((char)uVar11 == '\0') {
                          lVar6 = FUN_1400e1f80();
                          puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                                 ,0x83);
                          QTextStream::operator<<
                                    ((QTextStream *)*puVar7,"Cannot read keymaster blob iv");
                          local_res20 = local_res10;
                        }
                        else if ((ulonglong)(lVar6 - (longlong)local_res10) < 4) {
                          lVar6 = FUN_1400e1f80();
                          puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                                 ,0x89);
                          QTextStream::operator<<
                                    ((QTextStream *)*puVar7,
                                     "Cannot read keymaster blob keydata data size");
                          local_res20 = local_res10;
                        }
                        else {
                          uVar3 = *local_res10;
                          local_res10 = local_res10 + 1;
                          if (((ulonglong)uVar3 - *param_2) + (longlong)local_res10 ==
                              (ulonglong)uVar4) {
                            uVar11 = FUN_1404645a0((longlong *)&local_res10,lVar6,
                                                   (longlong *)&local_88,(ulonglong)uVar3);
                            if ((char)uVar11 != '\0') {
                              *param_1 = local_f8;
                              param_1[1] = uStack_f0;
                              param_1[2] = local_e8;
                              param_1[3] = uStack_e0;
                              local_e8 = 0;
                              uStack_e0 = 0xf;
                              local_f8 = (void *)((ulonglong)local_f8 & 0xffffffffffffff00);
                              param_1[4] = local_d8;
                              param_1[5] = uStack_d0;
                              param_1[6] = local_c8;
                              param_1[7] = uStack_c0;
                              local_c8 = 0;
                              uStack_c0 = 0xf;
                              local_d8 = (void *)((ulonglong)local_d8 & 0xffffffffffffff00);
                              *(int *)(param_1 + 8) = local_b8;
                              *(undefined4 *)((longlong)param_1 + 0x44) = uStack_b4;
                              *(undefined4 *)(param_1 + 9) = (undefined4)local_b0;
                              param_1[10] = local_a8;
                              param_1[0xb] = uStack_a0;
                              param_1[0xc] = local_98;
                              param_1[0xd] = uStack_90;
                              local_98 = 0;
                              uStack_90 = 0xf;
                              local_a8 = local_a8 & 0xffffffffffffff00;
                              param_1[0xe] = local_88;
                              param_1[0xf] = uStack_80;
                              param_1[0x10] = local_78;
                              param_1[0x11] = uStack_70;
                              local_78 = 0;
                              uStack_70 = 0xf;
                              local_88 = local_88 & 0xffffffffffffff00;
                              *(undefined1 *)(param_1 + 0x12) = 1;
                              FUN_140464690((longlong *)&local_f8);
                              return param_1;
                            }
                            lVar6 = FUN_1400e1f80();
                            puVar7 = FUN_140565240(lVar6,&local_res10,2,
                                                                                                      
                                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                                  ,0x93);
                            QTextStream::operator<<
                                      ((QTextStream *)*puVar7,
                                       "Cannot read keymaster blob keydata data");
                            local_res20 = local_res10;
                          }
                          else {
                            lVar6 = FUN_1400e1f80();
                            puVar7 = FUN_140565240(lVar6,&local_res20,2,
                                                                                                      
                                                  "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                                  ,0x8e);
                            pQVar8 = (QTextStream *)*puVar7;
                            pQVar9 = (QString *)QString::number((uint)&local_res18,uVar3);
                            QString::fromUtf8((char *)&local_res10,0x41cf36b8);
                            QString::operator+=((QString *)&local_res10,pQVar9);
                            QTextStream::operator<<(pQVar8,(QString *)&local_res10);
                            QString::~QString((QString *)&local_res10);
                            QString::~QString((QString *)&local_res18);
                          }
                        }
                      }
                      else {
                        lVar6 = FUN_1400e1f80();
                        puVar7 = FUN_140565240(lVar6,&local_res20,2,
                                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                               ,0x7e);
                        pQVar8 = (QTextStream *)*puVar7;
                        pQVar9 = (QString *)QString::number((uint)&local_res18,iVar2);
                        QString::fromUtf8((char *)&local_res10,0x41cf3548);
                        QString::append((QString *)&local_res10,pQVar9);
                        QTextStream::operator<<(pQVar8,(QString *)&local_res10);
                        QString::~QString((QString *)&local_res10);
                        QString::~QString((QString *)&local_res18);
                      }
                    }
                  }
                  else {
                    lVar6 = FUN_1400e1f80();
                    puVar7 = FUN_140565240(lVar6,&local_res20,2,
                                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                           ,0x72);
                    pQVar8 = (QTextStream *)*puVar7;
                    pQVar9 = (QString *)QString::number((uint)&local_res18,uVar3);
                    QString::fromUtf8((char *)&local_res10,0x41cf3638);
                    QString::append((QString *)&local_res10,pQVar9);
                    QTextStream::operator<<(pQVar8,(QString *)&local_res10);
                    QString::~QString((QString *)&local_res10);
                    QString::~QString((QString *)&local_res18);
                  }
                }
                if (local_res20 != (uint *)0x0) {
                  (*(code *)**(undefined8 **)local_res20)(local_res20,1);
                }
                *(undefined1 *)(param_1 + 0x12) = 0;
                FUN_140464690((longlong *)&local_f8);
                return param_1;
              }
              lVar6 = FUN_1400e1f80();
              puVar7 = FUN_140565240(lVar6,&local_res18,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                     ,0x60);
              pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Invalid keydata offset: ");
              pQVar9 = (QString *)QString::number((uint)&local_res10,uVar3);
              QTextStream::operator<<(pQVar8,pQVar9);
              QString::~QString((QString *)&local_res10);
              local_res10 = local_res18;
            }
          }
        }
        else {
          lVar6 = FUN_1400e1f80();
          puVar7 = FUN_140565240(lVar6,&local_res18,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptTrustedCoreTee.cpp"
                                 ,0x50);
          pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Invalid HIKM magic: ");
          pQVar9 = (QString *)QString::number((uint)&local_res10,iVar2);
          QTextStream::operator<<(pQVar8,pQVar9);
          QString::~QString((QString *)&local_res10);
          local_res10 = local_res18;
        }
      }
    }
    if (local_res10 != (uint *)0x0) {
      (*(code *)**(undefined8 **)local_res10)(local_res10,1);
    }
    *(undefined1 *)(param_1 + 0x12) = 0;
    FUN_140464750((longlong)&local_b0);
    if (0xf < uStack_c0) {
      pvVar12 = local_d8;
      if ((0xfff < uStack_c0 + 1) &&
         (pvVar12 = *(void **)((longlong)local_d8 + -8),
         0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar12)))) goto LAB_1404665a0;
      thunk_FUN_140e3676c(pvVar12);
    }
    if (uStack_e0 < 0x10) {
      return param_1;
    }
    pvVar12 = local_f8;
    if (uStack_e0 + 1 < 0x1000) goto LAB_140465e4d;
    pvVar12 = *(void **)((longlong)local_f8 + -8);
    lVar6 = (longlong)local_f8 - (longlong)pvVar12;
  }
  if (0x1f < lVar6 - 8U) {
LAB_1404665a0:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140465e4d:
  thunk_FUN_140e3676c(pvVar12);
  return param_1;
}

/* [VA: 0x1404665b0 | MOBILeditForensic.exe.c:730482] */
longlong FUN_1404665b0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}

/* [VA: 0x1404665e0 | MOBILeditForensic.exe.c:730491] */
void FUN_1404665e0(longlong *param_1,longlong *param_2)

{
  for (; param_1 != param_2; param_1 = param_1 + 0xc) {
    FUN_1404587e0(param_1);
  }
  return;
}

/* [VA: 0x140466620 | MOBILeditForensic.exe.c:730502] */
undefined8 * FUN_140466620(longlong *param_1,undefined8 *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  longlong *plVar3;
  void *pvVar4;
  longlong lVar5;
  undefined8 uVar6;
  longlong lVar7;
  size_t sVar8;
  undefined8 *puVar9;
  longlong lVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  undefined8 *puVar14;
  void *pvVar15;
  undefined8 *puVar16;
  ulonglong uVar17;
  
  lVar7 = *param_1;
  lVar10 = ((longlong)param_2 - lVar7) / 6 + ((longlong)param_2 - lVar7 >> 0x3f);
  lVar5 = (param_1[1] - lVar7) / 0x60;
  if (lVar5 == 0x2aaaaaaaaaaaaaa) {
                    // WARNING: Subroutine does not return
    FUN_140459070();
  }
  uVar1 = lVar5 + 1;
  uVar2 = (param_1[2] - lVar7) / 0x60;
  if (0x2aaaaaaaaaaaaaa - (uVar2 >> 1) < uVar2) {
    uVar17 = 0xffffffffffffffc0;
    sVar8 = 0xffffffffffffffe7;
LAB_140466721:
    lVar7 = FUN_140e361a4(sVar8);
    if (lVar7 == 0) goto LAB_1404668ab;
    puVar14 = (undefined8 *)(lVar7 + 0x27U & 0xffffffffffffffe0);
    puVar14[-1] = lVar7;
  }
  else {
    uVar2 = (uVar2 >> 1) + uVar2;
    uVar17 = uVar1;
    if (uVar1 <= uVar2) {
      uVar17 = uVar2;
    }
    if (0x2aaaaaaaaaaaaaa < uVar17) {
LAB_1404668b2:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    uVar17 = uVar17 * 0x60;
    if (uVar17 == 0) {
      puVar14 = (undefined8 *)0x0;
    }
    else {
      if (0xfff < uVar17) {
        sVar8 = uVar17 + 0x27;
        if (sVar8 <= uVar17) goto LAB_1404668b2;
        goto LAB_140466721;
      }
      puVar14 = (undefined8 *)FUN_140e361a4(uVar17);
    }
  }
  puVar16 = puVar14 + ((lVar10 >> 4) - (lVar10 >> 0x3f)) * 0xc;
  *puVar16 = 0;
  puVar16[1] = 0;
  puVar16[2] = 0;
  puVar16[3] = 0;
  uVar6 = param_3[1];
  *puVar16 = *param_3;
  puVar16[1] = uVar6;
  uVar6 = param_3[3];
  puVar16[2] = param_3[2];
  puVar16[3] = uVar6;
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  puVar16[4] = 0;
  puVar16[5] = 0;
  puVar16[6] = 0;
  puVar16[7] = 0;
  puVar16[8] = 0;
  puVar16[9] = 0;
  puVar16[10] = 0;
  puVar16[0xb] = 0;
  FUN_140466f50(puVar16 + 4,param_3 + 4);
  puVar11 = (undefined8 *)param_1[1];
  puVar9 = (undefined8 *)*param_1;
  puVar12 = puVar14;
  if (param_2 != puVar11) {
    FUN_1404668c0(puVar9,param_2,puVar14);
    puVar11 = (undefined8 *)param_1[1];
    puVar9 = param_2;
    puVar12 = puVar16 + 0xc;
  }
  FUN_1404668c0(puVar9,puVar11,puVar12);
  plVar13 = (longlong *)*param_1;
  if (plVar13 != (longlong *)0x0) {
    plVar3 = (longlong *)param_1[1];
    for (; plVar13 != plVar3; plVar13 = plVar13 + 0xc) {
      FUN_1404587e0(plVar13);
    }
    pvVar4 = (void *)*param_1;
    pvVar15 = pvVar4;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar4) / 0x60) * 0x60)) &&
       (pvVar15 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar15)))) {
LAB_1404668ab:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar15);
  }
  *param_1 = (longlong)puVar14;
  param_1[1] = (longlong)(puVar14 + uVar1 * 0xc);
  param_1[2] = uVar17 + (longlong)puVar14;
  return puVar16;
}

/* [VA: 0x1404668c0 | MOBILeditForensic.exe.c:730623] */
undefined8 * FUN_1404668c0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong lVar4;
  
  if (param_1 != param_2) {
    lVar4 = (longlong)param_3 - (longlong)param_1;
    puVar3 = param_1 + 2;
    do {
      *param_3 = 0;
      param_3[1] = 0;
      *(undefined8 *)((longlong)puVar3 + lVar4) = 0;
      *(undefined8 *)((longlong)puVar3 + lVar4 + 8) = 0;
      puVar2 = (undefined8 *)(lVar4 + 0x10 + (longlong)puVar3);
      uVar1 = puVar3[-1];
      *param_3 = puVar3[-2];
      param_3[1] = uVar1;
      uVar1 = puVar3[1];
      param_3[2] = *puVar3;
      param_3[3] = uVar1;
      *puVar3 = 0;
      puVar3[1] = 0xf;
      *(undefined1 *)(puVar3 + -2) = 0;
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2[2] = 0;
      puVar2[3] = 0;
      puVar2[4] = 0;
      puVar2[5] = 0;
      puVar2[6] = 0;
      puVar2[7] = 0;
      FUN_140466f50(puVar2,puVar3 + 2);
      param_3 = param_3 + 0xc;
      puVar2 = puVar3 + 10;
      puVar3 = puVar3 + 0xc;
    } while (puVar2 != param_2);
  }
  return param_3;
}

/* [VA: 0x140466980 | MOBILeditForensic.exe.c:730668] */
undefined8 FUN_140466980(undefined8 *param_1)

{
  int iVar1;
  
  if (param_1 == (undefined8 *)0x0) goto LAB_1404669bc;
  if ((param_1[7] & 0xfffffffffffffffc) == 0) {
LAB_1404669ac:
    param_1 = (undefined8 *)0x0;
  }
  else {
    iVar1 = __std_type_info_compare((param_1[7] & 0xfffffffffffffffc) + 8,0x14357ec18);
    if (iVar1 != 0) goto LAB_1404669ac;
  }
  if (param_1 != (undefined8 *)0x0) {
    return *param_1;
  }
LAB_1404669bc:
                    // WARNING: Subroutine does not return
  FUN_140417db0();
}

/* [VA: 0x1404669d0 | MOBILeditForensic.exe.c:730692] */
longlong FUN_1404669d0(longlong param_1)

{
  int iVar1;
  ulonglong uVar2;
  
  if (param_1 == 0) {
    return 0;
  }
  uVar2 = *(ulonglong *)(param_1 + 0x38) & 0xfffffffffffffffc;
  if ((uVar2 != 0) && (iVar1 = __std_type_info_compare(uVar2 + 8,0x14357ec18), iVar1 == 0)) {
    return param_1;
  }
  return 0;
}

/* [VA: 0x140466a10 | MOBILeditForensic.exe.c:730710] */
undefined8 * FUN_140466a10(undefined8 *param_1,undefined8 *param_2)

{
  void *_Src;
  code *pcVar1;
  longlong lVar2;
  undefined8 *puVar3;
  void *_Dst;
  size_t _Size;
  ulonglong uVar4;
  
  _Src = (void *)*param_2;
  _Dst = (void *)0x0;
  _Size = param_2[1] - (longlong)_Src;
  *param_1 = 0;
  param_1[1] = 0;
  uVar4 = (longlong)_Size >> 3;
  param_1[2] = 0;
  if (uVar4 != 0) {
    if (0x1fffffffffffffff < uVar4) {
      FUN_140466fc0();
      pcVar1 = (code *)swi(3);
      puVar3 = (undefined8 *)(*pcVar1)();
      return puVar3;
    }
    uVar4 = uVar4 * 8;
    if (uVar4 != 0) {
      if (uVar4 < 0x1000) {
        _Dst = (void *)FUN_140e361a4(uVar4);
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
        _Dst = (void *)(lVar2 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)_Dst - 8) = lVar2;
      }
    }
    *param_1 = _Dst;
    param_1[1] = _Dst;
    param_1[2] = (void *)(uVar4 + (longlong)_Dst);
    memmove(_Dst,_Src,_Size);
    param_1[1] = (void *)(uVar4 + (longlong)_Dst);
  }
  return param_1;
}
