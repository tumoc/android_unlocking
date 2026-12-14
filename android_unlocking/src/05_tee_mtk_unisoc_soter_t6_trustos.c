/*
 * File: 05_tee_mtk_unisoc_soter_t6_trustos.c
 * Subsystem: MediaTek & Unisoc TEE Emulators: Soter (mtkInc), TrustKernel T6 (FSS) & Unisoc TrustOS (teecfg)
 * Original Units: AndroidDecryptSoterTee.cpp, AndroidDecryptT6Tee.cpp, AndroidDecryptUnisocTrustOsTee.cpp
 * VA Ranges: 0x14045dc90..0x140463840, 0x140466b00..0x140468de0
 * Module: F:\mobile_edit\android_unlocking (Complete Case 1 + Case 2, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x14045dc90 | MOBILeditForensic.exe.c:724345] */
// WARNING: Removing unreachable block (ram,0x00014045de63)
// WARNING: Removing unreachable block (ram,0x00014045de78)

undefined8 * FUN_14045dc90(longlong param_1,undefined8 *param_2,longlong *param_3)

{
  int *piVar1;
  undefined8 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  ulonglong uVar6;
  longlong *plVar7;
  ulonglong uVar8;
  undefined8 *local_res20;
  
  uVar2 = FUN_140457770(param_3);
  if ((char)uVar2 == '\0') {
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  else if ((ulonglong)param_3[1] < 0x5d) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                           ,0xa2);
    QTextStream::operator<<((QTextStream *)*puVar4,"Soter keymaster_key_blob too small");
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
  }
  else {
    piVar1 = (int *)*param_3;
    if (*piVar1 == 1) {
      uVar6 = param_3[1] - 0x15;
      uVar8 = 0xffffffffffffffff;
      if (uVar6 != 0xffffffffffffffff) {
        uVar8 = uVar6;
      }
      plVar7 = (longlong *)(param_1 + 0x30);
      if (0xf < *(ulonglong *)(param_1 + 0x48)) {
        plVar7 = (longlong *)*plVar7;
      }
      lVar3 = *(longlong *)(param_1 + 0x40);
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
      FUN_1403d2fd0(param_2,uVar8,'\0');
      puVar4 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        puVar4 = (undefined8 *)*param_2;
      }
      uVar6 = FUN_1405db000(3,(void *)((longlong)piVar1 + 0x15),uVar8,plVar7,lVar3,puVar4,
                            (undefined8 *)param_2[2],(longlong)piVar1 + 5,0);
      FUN_1403d2fd0(param_2,uVar6,'\0');
    }
    else {
      puVar4 = (undefined8 *)FUN_140e361a4(0x20);
      *puVar4 = 0;
      puVar4[1] = 0;
      *(undefined1 *)(puVar4 + 2) = 0;
      plVar7 = (longlong *)(param_1 + 0x30);
      if (0xf < *(ulonglong *)(param_1 + 0x48)) {
        plVar7 = (longlong *)*plVar7;
      }
      lVar3 = *(longlong *)(param_1 + 0x40);
      *param_2 = 0;
      param_2[1] = 0;
      param_2[2] = 0;
      param_2[3] = 0xf;
      *(undefined1 *)param_2 = 0;
      FUN_1403d2fd0(param_2,param_3[1] + 0x10,'\0');
      puVar5 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        puVar5 = (undefined8 *)*param_2;
      }
      uVar6 = FUN_1405db950(4,(void *)*param_3,param_3[1],plVar7,lVar3,puVar5,
                            (undefined8 *)param_2[2],puVar4,0);
      FUN_1403d2fd0(param_2,uVar6,'\0');
      thunk_FUN_140e3676c(puVar4);
    }
  }
  return param_2;
}

/* [VA: 0x14045df50 | MOBILeditForensic.exe.c:724442] */
ulonglong FUN_14045df50(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  ulonglong uVar4;
  longlong *plVar5;
  size_t sVar6;
  undefined8 *local_res10;
  
  if (param_2[1] != 0x3a) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                           ,0x90);
    pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Invalid password_handle_t size: ");
    pQVar3 = QTextStream::operator<<(pQVar3,param_2[1]);
    if (local_res10 != (undefined8 *)0x0) {
      pQVar3 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
    }
    return (ulonglong)pQVar3 & 0xffffffffffffff00;
  }
  FUN_140295800(param_2 + 6,(void *)*param_2,0x19);
  plVar5 = (longlong *)(param_1 + 0x30);
  if (param_2 + 2 != plVar5) {
    if (0xf < *(ulonglong *)(param_1 + 0x48)) {
      plVar5 = (longlong *)*plVar5;
    }
    FUN_140295800(param_2 + 2,plVar5,*(size_t *)(param_1 + 0x40));
  }
  if (0x18 < (ulonglong)param_2[1]) {
    uVar4 = param_2[1] - 0x19;
    sVar6 = 0x20;
    if (uVar4 < 0x20) {
      sVar6 = uVar4;
    }
    plVar5 = FUN_140295800(param_2 + 0xe,(void *)(*param_2 + 0x19),sVar6);
    *(undefined4 *)(param_2 + 0x12) = 0;
    return CONCAT71((int7)((ulonglong)plVar5 >> 8),1);
  }
                    // WARNING: Subroutine does not return
  FUN_1404571c0();
}

/* [VA: 0x14045e060 | MOBILeditForensic.exe.c:724489] */
ulonglong FUN_14045e060(longlong param_1,longlong *param_2)

{
  char cVar1;
  undefined8 *in_RAX;
  undefined8 *puVar2;
  longlong lVar3;
  undefined8 *puVar4;
  ulonglong uVar5;
  void *pvVar6;
  int iVar7;
  ulonglong uVar8;
  int *piVar9;
  ulonglong uVar10;
  undefined8 *local_res10;
  int local_98 [4];
  longlong local_88;
  longlong lStack_80;
  void *local_78 [2];
  ulonglong local_68;
  ulonglong local_60;
  void **local_58;
  longlong *local_50;
  longlong *local_48;
  void *local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  ulonglong uStack_28;
  
  if ((param_2[1] != 0) && (param_2[0xb] != 0)) {
    in_RAX = (undefined8 *)(*(undefined8 **)param_2[0xc])[1];
    cVar1 = *(char *)((longlong)in_RAX + 0x19);
    puVar4 = *(undefined8 **)param_2[0xc];
    while (cVar1 == '\0') {
      if (*(uint *)(in_RAX + 4) < 0x900003e9) {
        puVar2 = (undefined8 *)in_RAX[2];
        in_RAX = puVar4;
      }
      else {
        puVar2 = (undefined8 *)*in_RAX;
      }
      puVar4 = in_RAX;
      in_RAX = puVar2;
      cVar1 = *(char *)((longlong)puVar2 + 0x19);
    }
    if ((*(char *)((longlong)puVar4 + 0x19) == '\0') && (*(uint *)(puVar4 + 4) < 0x900003ea)) {
      local_88 = *param_2;
      lStack_80 = param_2[1];
      FUN_14045dc90(param_1,local_78,&local_88);
      if (local_68 == 0) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                               ,0x31);
        QTextStream::operator<<((QTextStream *)*puVar4,"Failed decrypting Soter keymaster_key_blob")
        ;
        if (local_res10 != (undefined8 *)0x0) {
          (**(code **)*local_res10)(local_res10,1);
        }
        uVar5 = 0;
      }
      else {
        local_58 = local_78;
        local_50 = param_2;
        local_48 = param_2 + 0xd;
        uStack_38 = 0;
        local_30 = 0;
        uStack_28 = 0xf;
        local_40 = (void *)0x0;
        iVar7 = 0x20;
        if ((*(ulonglong *)(param_1 + 0x28) == 0xffffffffffffffff) ||
           ((cVar1 = FUN_14045db10((longlong *)&local_58,*(ulonglong *)(param_1 + 0x28),0x20),
            cVar1 == '\0' &&
            (cVar1 = FUN_14045db10((longlong *)&local_58,*(ulonglong *)(param_1 + 0x28),0x10),
            cVar1 == '\0')))) {
          local_98[0] = 0x20;
          local_98[1] = 0x10;
          piVar9 = local_98;
          uVar5 = local_68;
          while( true ) {
            uVar10 = (ulonglong)iVar7;
            uVar8 = 0;
            if (uVar5 != uVar10) {
              do {
                cVar1 = FUN_14045db10((longlong *)&local_58,uVar8,uVar10);
                if (cVar1 != '\0') {
                  *(ulonglong *)(param_1 + 0x28) = uVar8;
                  goto LAB_14045e20a;
                }
                uVar8 = uVar8 + 1;
                uVar5 = local_68;
              } while (uVar8 < local_68 - uVar10);
            }
            piVar9 = piVar9 + 1;
            if (piVar9 == local_98 + 2) break;
            iVar7 = *piVar9;
          }
          lVar3 = FUN_1400e1f80();
          puVar4 = FUN_140565240(lVar3,&local_res10,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                                 ,0x4b);
          QTextStream::operator<<
                    ((QTextStream *)*puVar4,"Failed finding aes key in Soter keymaster_key_blob");
          if (local_res10 != (undefined8 *)0x0) {
            (**(code **)*local_res10)(local_res10,1);
          }
          uVar5 = 0;
        }
        else {
LAB_14045e20a:
          uVar5 = 1;
        }
        if (0xf < uStack_28) {
          pvVar6 = local_40;
          if ((0xfff < uStack_28 + 1) &&
             (pvVar6 = *(void **)((longlong)local_40 + -8),
             0x1f < (ulonglong)((longlong)local_40 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar6);
        }
        local_30 = 0;
        uStack_28 = 0xf;
        local_40 = (void *)((ulonglong)local_40 & 0xffffffffffffff00);
      }
      if (local_60 < 0x10) {
        return uVar5;
      }
      pvVar6 = local_78[0];
      if ((0xfff < local_60 + 1) &&
         (pvVar6 = *(void **)((longlong)local_78[0] + -8),
         0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar6);
      return uVar5;
    }
  }
  return (ulonglong)in_RAX & 0xffffffffffffff00;
}

/* [VA: 0x14045e310 | MOBILeditForensic.exe.c:724634] */
ulonglong FUN_14045e310(longlong param_1,undefined8 *param_2)

{
  char cVar1;
  longlong *plVar2;
  int iVar3;
  uint uVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *this;
  longlong lVar7;
  longlong lVar8;
  undefined8 *puVar9;
  longlong lVar10;
  undefined1 *puVar11;
  QString *this_00;
  QByteArray *this_01;
  longlong *plVar12;
  undefined8 *puVar13;
  undefined8 *******pppppppuVar14;
  void *pvVar15;
  ulonglong unaff_RBX;
  ulonglong uVar16;
  ulonglong uVar17;
  ulonglong uVar18;
  int local_res10;
  undefined4 uStackX_14;
  longlong local_res18;
  longlong *local_res20;
  code *local_a8;
  longlong lStack_a0;
  code *local_98;
  longlong local_90;
  code *local_88;
  longlong local_80;
  undefined8 ******local_78 [2];
  ulonglong local_68;
  ulonglong local_60;
  void *local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  ulonglong uStack_40;
  
  uVar16 = 0;
  local_res20 = param_2 + 3;
  if (param_2[1] == 0) {
    return unaff_RBX;
  }
  local_a8 = (code *)*param_2;
  lStack_a0 = param_2[1];
  FUN_14045dc90(param_1,local_78,(longlong *)&local_a8);
  uVar18 = local_68;
  if (local_68 == 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                           ,0x5b);
    QTextStream::operator<<((QTextStream *)*puVar6,"Failed decrypting Soter keymaster_key_blob");
  }
  else {
    puVar6 = *(undefined8 **)param_2[2];
    puVar13 = (undefined8 *)puVar6[1];
    cVar1 = *(char *)((longlong)puVar13 + 0x19);
    while (cVar1 == '\0') {
      if (*(uint *)(puVar13 + 4) < 0x30000003) {
        puVar9 = (undefined8 *)puVar13[2];
        puVar13 = puVar6;
      }
      else {
        puVar9 = (undefined8 *)*puVar13;
      }
      puVar6 = puVar13;
      puVar13 = puVar9;
      cVar1 = *(char *)((longlong)puVar9 + 0x19);
    }
    if ((*(char *)((longlong)puVar6 + 0x19) == '\0') && (*(uint *)(puVar6 + 4) < 0x30000004)) {
      iVar3 = FUN_14045d7c0((longlong *)param_2[2],0x30000003);
    }
    else {
      iVar3 = 0x800;
    }
    uVar4 = (int)(iVar3 + (iVar3 >> 0x1f & 3U)) >> 2;
    if (uVar4 <= uVar18) {
      lVar7 = BN_new();
      local_a8 = BN_free;
      lStack_a0 = lVar7;
      lVar5 = BN_new();
      local_98 = BN_free;
      local_res18 = lVar5;
      local_90 = lVar5;
      lVar8 = BN_new();
      local_88 = BN_free;
      local_80 = lVar8;
      if (((lVar7 == 0) || (lVar5 == 0)) || (lVar8 == 0)) {
        lVar10 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar10,(undefined8 *)&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                               ,0x6b);
        QTextStream::operator<<((QTextStream *)*puVar6,"Failed allocating rsa key components");
LAB_14045e558:
        puVar6 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
        if (puVar6 != (undefined8 *)0x0) {
          (**(code **)*puVar6)(puVar6,1);
        }
      }
      else {
        puVar6 = *(undefined8 **)param_2[2];
        puVar13 = (undefined8 *)puVar6[1];
        cVar1 = *(char *)((longlong)puVar13 + 0x19);
        while (cVar1 == '\0') {
          if (*(uint *)(puVar13 + 4) < 0x500000c8) {
            puVar9 = (undefined8 *)puVar13[2];
            puVar13 = puVar6;
          }
          else {
            puVar9 = (undefined8 *)*puVar13;
          }
          puVar6 = puVar13;
          puVar13 = puVar9;
          cVar1 = *(char *)((longlong)puVar9 + 0x19);
        }
        if ((*(char *)((longlong)puVar6 + 0x19) == '\0') && (*(uint *)(puVar6 + 4) < 0x500000c9)) {
          local_res10 = FUN_14045d930((longlong *)param_2[2],0x500000c8);
        }
        else {
          local_res10 = 0x10001;
        }
        iVar3 = BN_set_word(lVar5,local_res10);
        if (iVar3 == 0) {
          lVar10 = FUN_1400e1f80();
          puVar6 = FUN_140565240(lVar10,(undefined8 *)&local_res10,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                                 ,0x71);
          QTextStream::operator<<((QTextStream *)*puVar6,"Failed creating RSA key exponent");
          goto LAB_14045e558;
        }
        if (local_68 != uVar4) {
          uVar18 = (ulonglong)(uVar4 >> 1);
          do {
            pppppppuVar14 = local_78;
            if (0xf < local_60) {
              pppppppuVar14 = (undefined8 *******)local_78[0];
            }
            lVar5 = BN_bin2bn((longlong)pppppppuVar14 + uVar16,uVar4 >> 1,lVar7);
            if ((lVar7 != lVar5) ||
               (lVar10 = BN_bin2bn(uVar18 + (longlong)pppppppuVar14 + uVar16,uVar4 >> 1,lVar8),
               lVar5 = local_res18, lVar8 != lVar10)) {
              lVar5 = FUN_1400e1f80();
              puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                                     ,0x7a);
              QTextStream::operator<<
                        ((QTextStream *)*puVar6,"Failed creating RSA key modulus / private exponent"
                        );
              puVar6 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
              lVar5 = local_res18;
              if (puVar6 != (undefined8 *)0x0) {
                (**(code **)*puVar6)(puVar6,1);
                lVar5 = local_res18;
              }
              break;
            }
            puVar11 = FUN_1405e0fd0(lVar7,local_res18,lVar8);
            if ((char)puVar11 != '\0') {
              local_58 = (void *)0x0;
              uStack_50 = 0;
              local_48 = 0;
              uStack_40 = 0;
              if (uVar16 <= local_68) {
                uVar17 = uVar18;
                if (local_68 - uVar16 < uVar18) {
                  uVar17 = local_68 - uVar16;
                }
                pppppppuVar14 = local_78;
                if (0xf < local_60) {
                  pppppppuVar14 = (undefined8 *******)local_78[0];
                }
                FUN_1400ff800(&local_58,(void *)((longlong)pppppppuVar14 + uVar16),uVar17);
                plVar2 = local_res20;
                FUN_14030e920(local_res20,(longlong *)&local_58);
                if (0xf < uStack_40) {
                  pvVar15 = local_58;
                  if ((0xfff < uStack_40 + 1) &&
                     (pvVar15 = *(void **)((longlong)local_58 + -8),
                     0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar15))))
                  goto LAB_14045e7c2;
                  thunk_FUN_140e3676c(pvVar15);
                }
                this_00 = (QString *)QString::number((uint)&local_res20,local_res10);
                QString::toUtf8(this_00);
                this_01 = (QByteArray *)QByteArray::fromHex((QByteArray *)&local_res10);
                plVar12 = (longlong *)QByteArray::toStdString(this_01);
                FUN_14030e920(plVar2 + 4,plVar12);
                if (0xf < uStack_40) {
                  pvVar15 = local_58;
                  if ((0xfff < uStack_40 + 1) &&
                     (pvVar15 = *(void **)((longlong)local_58 + -8),
                     0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
                    _invalid_parameter_noinfo_noreturn();
                  }
                  thunk_FUN_140e3676c(pvVar15);
                }
                local_48 = 0;
                uStack_40 = 0xf;
                local_58 = (void *)((ulonglong)local_58 & 0xffffffffffffff00);
                QByteArray::~QByteArray((QByteArray *)&local_res10);
                QByteArray::~QByteArray((QByteArray *)&local_res18);
                QString::~QString((QString *)&local_res20);
                uVar16 = uVar18 + uVar16;
                local_58 = (void *)0x0;
                uStack_50 = 0;
                local_48 = 0;
                uStack_40 = 0;
                if (uVar16 <= local_68) {
                  if (local_68 - uVar16 < uVar18) {
                    uVar18 = local_68 - uVar16;
                  }
                  pppppppuVar14 = local_78;
                  if (0xf < local_60) {
                    pppppppuVar14 = (undefined8 *******)local_78[0];
                  }
                  FUN_1400ff800(&local_58,(void *)((longlong)pppppppuVar14 + uVar16),uVar18);
                  FUN_14030e920(plVar2 + 8,(longlong *)&local_58);
                  if (0xf < uStack_40) {
                    pvVar15 = local_58;
                    if ((0xfff < uStack_40 + 1) &&
                       (pvVar15 = *(void **)((longlong)local_58 + -8),
                       0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar15)))) {
LAB_14045e7c2:
                    // WARNING: Subroutine does not return
                      _invalid_parameter_noinfo_noreturn();
                    }
                    thunk_FUN_140e3676c(pvVar15);
                  }
                  break;
                }
              }
              uStack_40 = 0;
              local_48 = 0;
              uStack_50 = 0;
              local_58 = (void *)0x0;
                    // WARNING: Subroutine does not return
              FUN_140313790();
            }
            uVar16 = uVar16 + 1;
          } while (uVar16 < local_68 - uVar4);
        }
      }
      if (lVar8 != 0) {
        BN_free(lVar8);
      }
      if (lVar5 != 0) {
        BN_free(lVar5);
      }
      if (lVar7 != 0) {
        BN_free(lVar7);
      }
      goto LAB_14045e84d;
    }
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                           ,0x62);
    this = QTextStream::operator<<((QTextStream *)*puVar6,"Soter keymaster_key_blob is too small: ")
    ;
    QTextStream::operator<<(this,local_68);
  }
  puVar6 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
  if (puVar6 != (undefined8 *)0x0) {
    (**(code **)*puVar6)(puVar6,1);
  }
LAB_14045e84d:
  if (0xf < local_60) {
    pppppppuVar14 = (undefined8 *******)local_78[0];
    if ((0xfff < local_60 + 1) &&
       (pppppppuVar14 = (undefined8 *******)local_78[0][-1],
       0x1f < (ulonglong)((longlong)local_78[0] + (-8 - (longlong)pppppppuVar14)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar14);
  }
  return unaff_RBX;
}

/* [VA: 0x14045e8f0 | MOBILeditForensic.exe.c:724922] */
undefined8 FUN_14045e8f0(longlong param_1)

{
  void *pvVar1;
  QVariant *this;
  longlong lVar2;
  undefined8 *puVar3;
  QByteArray *pQVar4;
  QByteArray *this_00;
  longlong *plVar5;
  void *pvVar6;
  undefined8 uVar7;
  longlong local_res8;
  undefined8 *local_res10;
  QByteArray local_res18 [8];
  QByteArray local_res20 [8];
  QByteArray local_68 [8];
  QByteArray local_60 [8];
  QByteArray local_58 [8];
  QVariant local_50 [16];
  QByteArray local_40 [8];
  undefined1 local_38;
  undefined7 uStack_37;
  undefined8 local_28;
  ulonglong uStack_20;
  
  this = FUN_140415a30(*(undefined8 **)(param_1 + 0x18),local_50,1);
  QVariant::toByteArray(this);
  QVariant::~QVariant(local_50);
  if (*(int *)(local_res8 + 4) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptSoterTee.cpp"
                           ,0x1d);
    QTextStream::operator<<((QTextStream *)*puVar3,"Cannot derive HUK - empty master key");
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
    uVar7 = 0;
  }
  else {
    QByteArray::QByteArray(local_60,"tee_06",-1);
    QByteArray::QByteArray(local_68,"mtkInc",-1);
    pQVar4 = (QByteArray *)QByteArray::fromRawData((char *)local_50,0x41cf2c10);
    this_00 = (QByteArray *)QByteArray::QByteArray(local_58,(QByteArray *)&local_res8);
    pQVar4 = QByteArray::append(this_00,pQVar4);
    QByteArray::QByteArray(local_res18,pQVar4);
    QByteArray::~QByteArray(local_58);
    pQVar4 = (QByteArray *)QByteArray::QByteArray(local_58,local_res18);
    pQVar4 = QByteArray::append(pQVar4,local_68);
    QByteArray::QByteArray((QByteArray *)&local_res10,pQVar4);
    QByteArray::~QByteArray(local_58);
    QCryptographicHash::hash(local_res20,(Algorithm)&local_res10);
    QByteArray::~QByteArray((QByteArray *)&local_res10);
    QByteArray::~QByteArray(local_res18);
    QByteArray::~QByteArray((QByteArray *)local_50);
    pQVar4 = FUN_14045eb40(local_40,local_res20,local_60);
    plVar5 = (longlong *)QByteArray::toStdString(pQVar4);
    FUN_14030e920((longlong *)(param_1 + 0x30),plVar5);
    if (0xf < uStack_20) {
      pvVar1 = (void *)CONCAT71(uStack_37,local_38);
      pvVar6 = pvVar1;
      if ((0xfff < uStack_20 + 1) &&
         (pvVar6 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar6);
    }
    local_28 = 0;
    uStack_20 = 0xf;
    local_38 = 0;
    QByteArray::~QByteArray(local_40);
    QByteArray::~QByteArray(local_res20);
    QByteArray::~QByteArray(local_68);
    QByteArray::~QByteArray(local_60);
    uVar7 = 1;
  }
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  return uVar7;
}

/* [VA: 0x14045eb40 | MOBILeditForensic.exe.c:725007] */
QByteArray * FUN_14045eb40(QByteArray *param_1,QByteArray *param_2,QByteArray *param_3)

{
  QByteArray *pQVar1;
  QByteArray *this;
  QByteArray *local_res8;
  QByteArray local_res20 [8];
  QByteArray local_30 [8];
  QByteArray local_28 [16];
  
  local_res8 = param_1;
  pQVar1 = (QByteArray *)QByteArray::fromRawData((char *)local_28,0x41cf2c10);
  this = (QByteArray *)QByteArray::QByteArray(local_30,param_2);
  pQVar1 = QByteArray::append(this,pQVar1);
  QByteArray::QByteArray(local_res20,pQVar1);
  QByteArray::~QByteArray(local_30);
  pQVar1 = (QByteArray *)QByteArray::QByteArray(local_30,local_res20);
  pQVar1 = QByteArray::append(pQVar1,param_3);
  QByteArray::QByteArray((QByteArray *)&local_res8,pQVar1);
  QByteArray::~QByteArray(local_30);
  QCryptographicHash::hash(param_1,(Algorithm)&local_res8);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  QByteArray::~QByteArray(local_res20);
  QByteArray::~QByteArray(local_28);
  return param_1;
}

/* [VA: 0x14045ec30 | MOBILeditForensic.exe.c:725036] */
longlong * FUN_14045ec30(longlong *param_1)

{
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  lVar1 = FUN_140e361a4(0x60);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(lVar1 + 0x10) = lVar1;
  *(undefined2 *)(lVar1 + 0x18) = 0x101;
  *param_1 = lVar1;
  return param_1;
}

/* [VA: 0x14045ec70 | MOBILeditForensic.exe.c:725054] */
ulonglong FUN_14045ec70(longlong param_1,longlong *param_2,undefined8 *******param_3)

{
  undefined4 uVar1;
  char *pcVar2;
  byte bVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  ulonglong uVar7;
  size_t sVar8;
  undefined8 uVar9;
  undefined8 ******ppppppuVar10;
  undefined8 ******ppppppuVar11;
  undefined8 ************ppppppppppppuVar12;
  undefined8 *******pppppppuVar13;
  undefined8 *puVar14;
  void *_Dst;
  size_t sVar15;
  ulonglong uVar16;
  uint local_res10;
  undefined4 uStackX_14;
  uint local_res20 [2];
  undefined8 ***********local_168;
  undefined8 ******ppppppuStack_160;
  undefined8 ******local_158;
  undefined8 ******ppppppuStack_150;
  undefined8 ******local_148;
  undefined8 uStack_140;
  undefined8 *local_138;
  ulonglong local_130;
  uint local_128;
  undefined8 ******local_120;
  undefined8 uStack_118;
  undefined8 ******local_110;
  ulonglong local_108;
  undefined8 ******local_100;
  undefined8 uStack_f8;
  longlong local_f0;
  ulonglong local_e8;
  undefined8 ******local_e0;
  undefined8 uStack_d8;
  ulonglong local_d0;
  ulonglong local_c8;
  char *local_c0;
  longlong local_b8;
  ulonglong local_b0;
  undefined8 ******local_a8;
  undefined8 ******local_a0;
  undefined8 ******local_98;
  undefined8 *local_90;
  ulonglong local_88;
  undefined8 local_78 [8];
  
  local_res10 = 0;
  local_128 = 0;
  uVar7 = param_2[1];
  if (uVar7 < 0x5d) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                           ,0x108);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"keymaster_key_blob too small");
  }
  else {
    pcVar2 = (char *)*param_2;
    if (*pcVar2 < '\x02') {
      uVar16 = 0x40;
      if (uVar7 - 1 < 0x40) {
        uVar16 = uVar7 - 1;
      }
      local_c0 = pcVar2 + 1;
      sVar15 = 0xc;
      if (uVar7 - 0x41 < 0xc) {
        sVar15 = uVar7 - 0x41;
      }
      local_e0 = (undefined8 *******)0x0;
      uStack_d8 = 0;
      local_d0 = 0;
      local_c8 = 0;
      local_88 = uVar16;
      FUN_1400ff800(&local_e0,pcVar2 + 0x41,sVar15);
      if ((ulonglong)param_2[1] < 0x4d) {
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      uVar7 = param_2[1] - 0x4d;
      sVar15 = 0x10;
      if (uVar7 < 0x10) {
        sVar15 = uVar7;
      }
      local_100 = (undefined8 *******)0x0;
      uStack_f8 = 0;
      local_f0 = 0;
      local_e8 = 0;
      FUN_1400ff800(&local_100,(void *)(*param_2 + 0x4d),sVar15);
      if ((ulonglong)param_2[1] < 0x5d) {
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      sVar8 = param_2[1] - 0x5d;
      sVar15 = 0xffffffffffffffff;
      if (sVar8 != 0xffffffffffffffff) {
        sVar15 = sVar8;
      }
      local_120 = (undefined8 *******)0x0;
      uStack_118 = 0;
      local_110 = (undefined8 ******)0x0;
      local_108 = 0;
      FUN_1400ff800(&local_120,(void *)(*param_2 + 0x5d),sVar15);
      puVar5 = *(undefined8 **)(param_1 + 0x48);
      local_90 = *(undefined8 **)(param_1 + 0x50);
      if (puVar5 != local_90) {
        bVar3 = (byte)local_res10;
        do {
          local_78[0] = 0;
          local_78[1] = 0;
          local_78[2] = 0;
          local_78[3] = 0;
          local_78[4] = 0;
          local_78[5] = 0;
          local_78[6] = 0;
          local_78[7] = 0;
          local_res20[0] = 0x40;
          uVar1 = *(undefined4 *)(puVar5 + 2);
          puVar14 = puVar5;
          if (0xf < (ulonglong)puVar5[3]) {
            puVar14 = (undefined8 *)*puVar5;
          }
          uVar9 = EVP_sha256();
          HMAC(uVar9,puVar14,uVar1,local_c0,uVar16,local_78,local_res20);
          puVar14 = (undefined8 *)(ulonglong)local_res20[0];
          local_148 = (undefined8 *******)0x0;
          uStack_140 = 0;
          if (local_78 == (undefined8 *)((longlong)local_78 + (longlong)puVar14)) {
            local_138 = (undefined8 *)0x0;
            local_130 = 0xf;
            local_148 = (undefined8 *******)0x0;
          }
          else {
            local_138 = (undefined8 *)0x0;
            local_130 = 0xf;
            if (&DAT_00000010 <= puVar14) {
              uVar7 = (ulonglong)puVar14 | 0xf;
              if (uVar7 < 0x16) {
                uVar7 = 0x16;
              }
              uVar16 = uVar7 + 1;
              if (uVar16 < 0x1000) {
                local_148 = (undefined8 ******)FUN_140e361a4(uVar16);
                local_130 = uVar7;
              }
              else {
                if (uVar7 + 0x28 <= uVar16) {
                    // WARNING: Subroutine does not return
                  FUN_1400eab20();
                }
                ppppppuVar10 = (undefined8 ******)FUN_140e361a4(uVar7 + 0x28);
                if (ppppppuVar10 == (undefined8 ******)0x0) goto LAB_14045f27e;
                local_148 = (undefined8 ******)((longlong)ppppppuVar10 + 0x27U & 0xffffffffffffffe0)
                ;
                local_148[-1] = ppppppuVar10;
                local_130 = uVar7;
              }
            }
            pppppppuVar13 = &local_148;
            if (0xf < local_130) {
              pppppppuVar13 = (undefined8 *******)local_148;
            }
            memmove(pppppppuVar13,local_78,(size_t)puVar14);
            local_138 = puVar14;
            *(undefined1 *)((longlong)pppppppuVar13 + (longlong)puVar14) = 0;
          }
          ppppppuVar10 = local_110;
          puVar14 = local_138;
          pppppppuVar13 = &local_100;
          if (0xf < local_e8) {
            pppppppuVar13 = (undefined8 *******)local_100;
          }
          local_b8 = local_f0;
          local_a8 = &local_e0;
          if (0xf < local_c8) {
            local_a8 = local_e0;
          }
          local_b0 = local_d0;
          local_a0 = &local_148;
          if (0xf < local_130) {
            local_a0 = local_148;
          }
          local_98 = &local_120;
          if (0xf < local_108) {
            local_98 = local_120;
          }
          ppppppuStack_160 = (undefined8 ******)0x0;
          local_158 = (undefined8 ******)0x0;
          ppppppuStack_150 = (undefined8 ******)&DAT_0000000f;
          local_168 = (undefined8 ************)0x0;
          local_res10 = local_res10 | 1;
          local_128 = local_res10;
          if (local_110 == (undefined8 ******)0x0) {
            local_158 = local_110;
                    // WARNING: Ignoring partial resolution of indirect
            local_168._0_1_ = 0;
          }
          else if (&DAT_0000000f < local_110) {
            FUN_14030e3d0(&local_168,(ulonglong)local_110,(ulonglong)bVar3,(size_t)local_110,'\0');
          }
          else {
            local_158 = local_110;
            memset(&local_168,0,(size_t)local_110);
            *(undefined1 *)((longlong)&local_168 + (longlong)ppppppuVar10) = 0;
          }
          ppppppppppppuVar12 = &local_168;
          if (&DAT_0000000f < ppppppuStack_150) {
            ppppppppppppuVar12 = (undefined8 ************)local_168;
          }
          ppppppuVar10 = (undefined8 ******)
                         FUN_1405db0c0(0,local_98,ppppppuVar10,local_a0,puVar14,ppppppppppppuVar12,
                                       local_158,(longlong)local_a8,local_b0,(longlong)pppppppuVar13
                                       ,local_b8,0,0);
          if (local_158 < ppppppuVar10) {
            uVar7 = (longlong)ppppppuVar10 - (longlong)local_158;
            if ((ulonglong)((longlong)ppppppuStack_150 - (longlong)local_158) < uVar7) {
              FUN_14030e3d0(&local_168,uVar7,(ulonglong)bVar3,uVar7,'\0');
            }
            else {
              ppppppppppppuVar12 = &local_168;
              if (&DAT_0000000f < ppppppuStack_150) {
                ppppppppppppuVar12 = (undefined8 ************)local_168;
              }
              _Dst = (void *)((longlong)ppppppppppppuVar12 + (longlong)local_158);
              local_158 = ppppppuVar10;
              memset(_Dst,0,uVar7);
              *(undefined1 *)((longlong)_Dst + uVar7) = 0;
            }
          }
          else {
            ppppppppppppuVar12 = &local_168;
            if (&DAT_0000000f < ppppppuStack_150) {
              ppppppppppppuVar12 = (undefined8 ************)local_168;
            }
            local_158 = ppppppuVar10;
            *(undefined1 *)((longlong)ppppppppppppuVar12 + (longlong)ppppppuVar10) = 0;
          }
          if ((undefined8 ************)param_3 != &local_168) {
            if (&DAT_0000000f < param_3[3]) {
              ppppppuVar10 = *param_3;
              ppppppuVar11 = ppppppuVar10;
              if (((undefined1 *)0xfff < (undefined1 *)((longlong)param_3[3] + 1)) &&
                 (ppppppuVar11 = (undefined8 ******)ppppppuVar10[-1],
                 0x1f < (ulonglong)((longlong)ppppppuVar10 + (-8 - (longlong)ppppppuVar11)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(ppppppuVar11);
            }
            *param_3 = local_168;
            param_3[1] = ppppppuStack_160;
            param_3[2] = local_158;
            param_3[3] = ppppppuStack_150;
            local_158 = (undefined8 ******)0x0;
            ppppppuStack_150 = (undefined8 ******)&DAT_0000000f;
            local_168 = (undefined8 ***********)((ulonglong)local_168 & 0xffffffffffffff00);
          }
          local_res10 = local_res10 & 0xfffffffe;
          if (&DAT_0000000f < ppppppuStack_150) {
            ppppppppppppuVar12 = (undefined8 ************)local_168;
            if (((undefined1 *)0xfff < (undefined1 *)((longlong)ppppppuStack_150 + 1)) &&
               (ppppppppppppuVar12 = (undefined8 ************)local_168[-1],
               0x1f < (ulonglong)((longlong)local_168 + (-8 - (longlong)ppppppppppppuVar12)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(ppppppppppppuVar12);
          }
          if (param_3[2] != (undefined8 ******)0x0) {
            if (0xf < local_130) {
              pppppppuVar13 = (undefined8 *******)local_148;
              if ((0xfff < local_130 + 1) &&
                 (pppppppuVar13 = (undefined8 *******)local_148[-1],
                 0x1f < (ulonglong)((longlong)local_148 + (-8 - (longlong)pppppppuVar13))))
              goto LAB_14045f27e;
              thunk_FUN_140e3676c(pppppppuVar13);
            }
            uVar7 = 1;
            goto LAB_14045f290;
          }
          if (0xf < local_130) {
            pppppppuVar13 = (undefined8 *******)local_148;
            if ((0xfff < local_130 + 1) &&
               (pppppppuVar13 = (undefined8 *******)local_148[-1],
               0x1f < (ulonglong)((longlong)local_148 + (-8 - (longlong)pppppppuVar13)))) {
LAB_14045f27e:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pppppppuVar13);
          }
          puVar5 = puVar5 + 4;
          uVar16 = local_88;
        } while (puVar5 != local_90);
      }
      uVar7 = 0;
LAB_14045f290:
      if (0xf < local_108) {
        pppppppuVar13 = (undefined8 *******)local_120;
        if ((0xfff < local_108 + 1) &&
           (pppppppuVar13 = (undefined8 *******)local_120[-1],
           0x1f < (ulonglong)((longlong)local_120 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppppuVar13);
      }
      local_110 = (undefined8 ******)0x0;
      local_108 = 0xf;
      local_120 = (undefined8 ******)((ulonglong)local_120 & 0xffffffffffffff00);
      if (0xf < local_e8) {
        pppppppuVar13 = (undefined8 *******)local_100;
        if ((0xfff < local_e8 + 1) &&
           (pppppppuVar13 = (undefined8 *******)local_100[-1],
           0x1f < (ulonglong)((longlong)local_100 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppppuVar13);
      }
      local_f0 = 0;
      local_e8 = 0xf;
      local_100 = (undefined8 ******)((ulonglong)local_100 & 0xffffffffffffff00);
      if (local_c8 < 0x10) {
        return uVar7;
      }
      pppppppuVar13 = (undefined8 *******)local_e0;
      if ((0xfff < local_c8 + 1) &&
         (pppppppuVar13 = (undefined8 *******)local_e0[-1],
         0x1f < (ulonglong)((longlong)local_e0 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar13);
      return uVar7;
    }
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                           ,0x10d);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Unknown keymaster_key_blob protection")
    ;
  }
  puVar5 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
  if (puVar5 != (undefined8 *)0x0) {
    pQVar6 = (QTextStream *)(**(code **)*puVar5)(puVar5,1);
  }
  return (ulonglong)pQVar6 & 0xffffffffffffff00;
}

/* [VA: 0x14045f3a0 | MOBILeditForensic.exe.c:725413] */
QByteArray * FUN_14045f3a0(undefined8 param_1,QByteArray *param_2,QByteArray *param_3)

{
  undefined4 uVar1;
  byte bVar2;
  byte bVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QByteRef *pQVar6;
  QByteArray *pQVar7;
  QByteArray *this;
  char *pcVar8;
  char *pcVar9;
  undefined8 uVar10;
  int iVar11;
  int local_res18 [2];
  longlong local_res20;
  longlong local_98;
  undefined8 *local_90 [3];
  QByteArray local_78 [16];
  char local_68 [64];
  
  iVar11 = 0;
  if (*(int *)(*(longlong *)param_3 + 4) == 0x20) {
    QByteArray::mid(param_3,(int)&local_res20,0);
    do {
      pQVar6 = (QByteRef *)QByteArray::operator[]((QByteArray *)&local_res20,(int)local_78);
      bVar2 = QByteRef::operator_char(pQVar6);
      bVar3 = QByteArray::operator[](param_3,iVar11 + 0x10);
      pQVar6 = (QByteRef *)QByteArray::operator[]((QByteArray *)&local_res20,(int)local_90);
      QByteRef::operator=(pQVar6,bVar2 ^ bVar3);
      iVar11 = iVar11 + 1;
    } while (iVar11 < 0x10);
    pQVar7 = (QByteArray *)QByteArray::fromRawData((char *)local_78,0x41cf3000);
    this = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_90,param_3);
    pQVar7 = QByteArray::append(this,pQVar7);
    QByteArray::QByteArray((QByteArray *)&local_98,pQVar7);
    QByteArray::~QByteArray((QByteArray *)local_90);
    QByteArray::~QByteArray(local_78);
    local_68[0] = '\0';
    local_68[1] = '\0';
    local_68[2] = '\0';
    local_68[3] = '\0';
    local_68[4] = '\0';
    local_68[5] = '\0';
    local_68[6] = '\0';
    local_68[7] = '\0';
    local_68[8] = '\0';
    local_68[9] = '\0';
    local_68[10] = '\0';
    local_68[0xb] = '\0';
    local_68[0xc] = '\0';
    local_68[0xd] = '\0';
    local_68[0xe] = '\0';
    local_68[0xf] = '\0';
    local_68[0x10] = '\0';
    local_68[0x11] = '\0';
    local_68[0x12] = '\0';
    local_68[0x13] = '\0';
    local_68[0x14] = '\0';
    local_68[0x15] = '\0';
    local_68[0x16] = '\0';
    local_68[0x17] = '\0';
    local_68[0x18] = '\0';
    local_68[0x19] = '\0';
    local_68[0x1a] = '\0';
    local_68[0x1b] = '\0';
    local_68[0x1c] = '\0';
    local_68[0x1d] = '\0';
    local_68[0x1e] = '\0';
    local_68[0x1f] = '\0';
    local_68[0x20] = '\0';
    local_68[0x21] = '\0';
    local_68[0x22] = '\0';
    local_68[0x23] = '\0';
    local_68[0x24] = '\0';
    local_68[0x25] = '\0';
    local_68[0x26] = '\0';
    local_68[0x27] = '\0';
    local_68[0x28] = '\0';
    local_68[0x29] = '\0';
    local_68[0x2a] = '\0';
    local_68[0x2b] = '\0';
    local_68[0x2c] = '\0';
    local_68[0x2d] = '\0';
    local_68[0x2e] = '\0';
    local_68[0x2f] = '\0';
    local_68[0x30] = '\0';
    local_68[0x31] = '\0';
    local_68[0x32] = '\0';
    local_68[0x33] = '\0';
    local_68[0x34] = '\0';
    local_68[0x35] = '\0';
    local_68[0x36] = '\0';
    local_68[0x37] = '\0';
    local_68[0x38] = '\0';
    local_68[0x39] = '\0';
    local_68[0x3a] = '\0';
    local_68[0x3b] = '\0';
    local_68[0x3c] = '\0';
    local_68[0x3d] = '\0';
    local_68[0x3e] = '\0';
    local_68[0x3f] = '\0';
    local_res18[0] = 0x40;
    iVar11 = *(int *)(local_98 + 4);
    pcVar8 = QByteArray::data((QByteArray *)&local_98);
    uVar1 = *(undefined4 *)(local_res20 + 4);
    pcVar9 = QByteArray::data((QByteArray *)&local_res20);
    uVar10 = EVP_sha256();
    HMAC(uVar10,pcVar9,uVar1,pcVar8,(longlong)iVar11,local_68,local_res18);
    QByteArray::QByteArray(param_2,local_68,local_res18[0]);
    QByteArray::~QByteArray((QByteArray *)&local_98);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
  }
  else {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,local_90,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                           ,0x129);
    QTextStream::operator<<((QTextStream *)*puVar5,"Bad socId size");
    if (local_90[0] != (undefined8 *)0x0) {
      (**(code **)*local_90[0])(local_90[0],1);
    }
    QByteArray::QByteArray(param_2);
  }
  return param_2;
}

/* [VA: 0x14045f5a0 | MOBILeditForensic.exe.c:725543] */
ulonglong FUN_14045f5a0(QByteArray *param_1)

{
  int iVar1;
  int *piVar2;
  char *pcVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  QString *pQVar7;
  QTextStream *extraout_RAX;
  QByteArray *pQVar8;
  undefined8 extraout_RAX_00;
  undefined8 *local_res8;
  undefined8 *local_res10;
  
  if (3 < *(uint *)(*(longlong *)param_1 + 4)) {
    piVar2 = (int *)QByteArray::data(param_1);
    iVar1 = *piVar2;
    if (7 < *(uint *)(*(longlong *)param_1 + 4)) {
      pcVar3 = QByteArray::data(param_1);
      if (*(uint *)(pcVar3 + 4) <= *(uint *)(*(longlong *)param_1 + 4)) {
        if (iVar1 == 0x53534600) {
          pQVar8 = (QByteArray *)QByteArray::mid(param_1,(int)&local_res8,*(uint *)(pcVar3 + 4));
          QByteArray::operator=(param_1,pQVar8);
          QByteArray::~QByteArray((QByteArray *)&local_res8);
          return CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
        }
        lVar4 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar4,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                               ,0x6a);
        pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"FSS file mad magic ");
        pQVar7 = (QString *)QString::number((uint)&local_res8,iVar1);
        QTextStream::operator<<(pQVar6,pQVar7);
        QString::~QString((QString *)&local_res8);
        pQVar6 = extraout_RAX;
        goto LAB_14045f6d6;
      }
    }
  }
  lVar4 = FUN_1400e1f80();
  puVar5 = FUN_140565240(lVar4,&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                         ,0x65);
  pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"FSS file too small");
  local_res10 = local_res8;
LAB_14045f6d6:
  if (local_res10 != (undefined8 *)0x0) {
    pQVar6 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
  }
  return (ulonglong)pQVar6 & 0xffffffffffffff00;
}

/* [VA: 0x14045f700 | MOBILeditForensic.exe.c:725599] */
QByteArray * FUN_14045f700(QByteArray *param_1,QByteArray *param_2)

{
  char cVar1;
  Algorithm AVar2;
  QByteArray *pQVar3;
  QByteRef *this;
  char *pcVar4;
  uint uVar5;
  longlong local_res18;
  QByteArray local_res20 [8];
  undefined1 local_40 [16];
  undefined2 local_30;
  undefined8 local_2e;
  undefined8 uStack_26;
  
  uVar5 = 0;
  if (*(int *)(*(longlong *)param_2 + 4) == 0) {
    pQVar3 = (QByteArray *)QByteArray::fromRawData((char *)local_res20,0x41cf2f20);
    QByteArray::operator=(param_2,pQVar3);
    QByteArray::~QByteArray(local_res20);
  }
  local_30 = 0x4b54;
  local_2e = 0x45524f43;
  uStack_26 = 0;
  pcVar4 = (char *)((longlong)&local_2e + 4);
  do {
    this = (QByteRef *)QByteArray::operator[](param_2,(int)local_40);
    cVar1 = QByteRef::operator_char(this);
    *pcVar4 = cVar1;
    uVar5 = uVar5 + 1;
    pcVar4 = pcVar4 + 1;
  } while (uVar5 < 0xc);
  AVar2 = QByteArray::fromRawData((char *)local_res20,(int)&local_30);
  QCryptographicHash::hash((QByteArray *)&local_res18,AVar2);
  QByteArray::~QByteArray(local_res20);
  if (*(int *)(local_res18 + 4) == 0x20) {
    QByteArray::resize((QByteArray *)&local_res18,0x10);
    pcVar4 = QByteArray::data((QByteArray *)&local_res18);
    *(ushort *)(pcVar4 + 6) = *(ushort *)(pcVar4 + 6) & 0xfff | 0x5000;
    pcVar4[8] = pcVar4[8] & 0x3fU | 0x80;
    QByteArray::insert((QByteArray *)&local_res18,*(int *)(local_res18 + 4),0x10,-0x55);
    QByteArray::QByteArray(param_1,(QByteArray *)&local_res18);
  }
  else {
    QByteArray::QByteArray(param_1);
  }
  QByteArray::~QByteArray((QByteArray *)&local_res18);
  QByteArray::~QByteArray(param_2);
  return param_1;
}

/* [VA: 0x14045f8a0 | MOBILeditForensic.exe.c:725653] */
ulonglong FUN_14045f8a0(longlong param_1,longlong *param_2)

{
  QTextStream *in_RAX;
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  ulonglong uVar3;
  longlong *plVar4;
  void *pvVar5;
  size_t sVar6;
  byte local_res8;
  undefined7 uStackX_9;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  void *local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  ulonglong uStack_30;
  void *local_28 [3];
  ulonglong local_10;
  
  if (*(longlong *)(param_1 + 0x38) != 0) {
    if (param_2[1] == 0x3a) {
      local_48 = (void *)0x0;
      uStack_40 = 0;
      local_38 = 0;
      uStack_30 = 0;
      FUN_1400ff800(&local_48,(void *)*param_2,0x11);
      if ((ulonglong)param_2[1] < 0x11) {
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      uVar3 = param_2[1] - 0x11;
      sVar6 = 8;
      if (uVar3 < 8) {
        sVar6 = uVar3;
      }
      local_68 = (void *)0x0;
      uStack_60 = 0;
      local_58 = 0;
      uStack_50 = 0;
      FUN_1400ff800(&local_68,(void *)(*param_2 + 0x11),sVar6);
      FUN_140388140(local_28,(ulonglong)local_res8,&local_68,&local_48);
      FUN_14030e920(param_2 + 6,(longlong *)local_28);
      if (0xf < local_10) {
        pvVar5 = local_28[0];
        if ((0xfff < local_10 + 1) &&
           (pvVar5 = *(void **)((longlong)local_28[0] + -8),
           0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar5);
      }
      if (0xf < uStack_50) {
        pvVar5 = local_68;
        if ((0xfff < uStack_50 + 1) &&
           (pvVar5 = *(void **)((longlong)local_68 + -8),
           0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar5);
      }
      if (0xf < uStack_30) {
        pvVar5 = local_48;
        if ((0xfff < uStack_30 + 1) &&
           (pvVar5 = *(void **)((longlong)local_48 + -8),
           0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar5)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar5);
      }
      plVar4 = (longlong *)(param_1 + 0x28);
      if (param_2 + 2 != plVar4) {
        if (0xf < *(ulonglong *)(param_1 + 0x40)) {
          plVar4 = (longlong *)*plVar4;
        }
        FUN_140295800(param_2 + 2,plVar4,*(size_t *)(param_1 + 0x38));
      }
      if (0x18 < (ulonglong)param_2[1]) {
        uVar3 = param_2[1] - 0x19;
        sVar6 = 0x20;
        if (uVar3 < 0x20) {
          sVar6 = uVar3;
        }
        plVar4 = FUN_140295800(param_2 + 0xe,(void *)(*param_2 + 0x19),sVar6);
        *(undefined4 *)(param_2 + 0x12) = 0;
        return CONCAT71((int7)((ulonglong)plVar4 >> 8),1);
      }
                    // WARNING: Subroutine does not return
      FUN_1404571c0();
    }
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,(undefined8 *)&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                           ,0xfa);
    this = QTextStream::operator<<((QTextStream *)*puVar2,"Invalid password_handle_t size: ");
    in_RAX = QTextStream::operator<<(this,param_2[1]);
    puVar2 = (undefined8 *)CONCAT71(uStackX_9,local_res8);
    if (puVar2 != (undefined8 *)0x0) {
      in_RAX = (QTextStream *)(**(code **)*puVar2)(puVar2,1);
    }
  }
  return (ulonglong)in_RAX & 0xffffffffffffff00;
}

/* [VA: 0x14045fb00 | MOBILeditForensic.exe.c:725766] */
ulonglong FUN_14045fb00(longlong param_1,longlong *param_2)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  ulonglong uVar4;
  longlong lVar5;
  undefined8 *puVar6;
  char *pcVar7;
  void *pvVar8;
  undefined8 ************ppppppppppppuVar9;
  undefined8 *******pppppppuVar10;
  ulonglong unaff_RBX;
  uint *_Src;
  undefined8 ************ppppppppppppuVar11;
  char *_Buf2;
  undefined8 ******_Dst;
  undefined8 ***********pppppppppppuVar12;
  size_t sVar13;
  uint uVar14;
  uint local_res10;
  undefined4 uStackX_14;
  undefined8 ******local_b8;
  undefined8 uStack_b0;
  ulonglong local_a8;
  ulonglong local_a0;
  undefined8 ******local_98;
  undefined8 uStack_90;
  ulonglong local_88;
  ulonglong local_80;
  undefined8 ***********local_78;
  undefined8 uStack_70;
  longlong local_68;
  ulonglong local_60;
  void *local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  ulonglong uStack_40;
  undefined8 ******local_38;
  undefined8 ******local_30;
  
  local_res10 = 0;
  if (param_2[1] == 0) {
    return unaff_RBX;
  }
  uStack_70 = 0;
  local_68 = 0;
  local_60 = 0xf;
  local_78 = (undefined8 ************)0x0;
  uVar4 = FUN_14045ec70(param_1,param_2,&local_78);
  lVar5 = local_68;
  pppppppppppuVar12 = local_78;
  if ((char)uVar4 == '\0') {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                           ,0xcc);
    QTextStream::operator<<((QTextStream *)*puVar6,"Failed decrypting OP-TEE keymaster_key_blob");
    puVar6 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
    if (puVar6 != (undefined8 *)0x0) {
      (**(code **)*puVar6)(puVar6,1);
    }
    goto LAB_14045ff91;
  }
  ppppppppppppuVar9 = &local_78;
  if (0xf < local_60) {
    ppppppppppppuVar9 = (undefined8 ************)local_78;
  }
  uStack_b0 = 0;
  local_a8 = 0;
  local_a0 = 0xf;
  local_b8 = (undefined8 *******)0x0;
  uStack_90 = 0;
  local_88 = 0;
  local_80 = 0xf;
  local_98 = (undefined8 *******)0x0;
  local_38 = &local_b8;
  local_30 = &local_98;
  pppppppuVar10 = &local_38;
  ppppppppppppuVar11 = ppppppppppppuVar9;
  do {
    _Dst = *pppppppuVar10;
    if ((ulonglong)((longlong)ppppppppppppuVar9 + (lVar5 - (longlong)ppppppppppppuVar11)) < 4) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                             ,0xd7);
      QTextStream::operator<<((QTextStream *)*puVar6,"Decrypted keymaster_key_blob too small");
      goto LAB_14045feda;
    }
    uVar4 = (ulonglong)*(uint *)ppppppppppppuVar11;
    _Src = (uint *)((longlong)ppppppppppppuVar11 + 4);
    if ((longlong)ppppppppppppuVar9 + (lVar5 - (longlong)_Src) < (longlong)uVar4) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                             ,0xde);
      QTextStream::operator<<((QTextStream *)*puVar6,"Decrypted keymaster_key_blob too small");
      goto LAB_14045feda;
    }
    FUN_1403d2fd0(_Dst,uVar4,'\0');
    if ((undefined8 *****)0xf < _Dst[3]) {
      _Dst = (undefined8 ******)*_Dst;
    }
    memcpy(_Dst,_Src,uVar4);
    ppppppppppppuVar11 = (undefined8 ************)((longlong)_Src + uVar4);
    pppppppuVar10 = pppppppuVar10 + 1;
  } while (pppppppuVar10 != (undefined8 *******)&stack0xffffffffffffffd8);
  uVar14 = 0;
  if ((local_a8 < 0x10) || (uVar14 = 0, local_88 < 4)) {
LAB_14045fd33:
    bVar2 = true;
  }
  else {
    pcVar7 = (char *)FUN_14047ed10((longlong *)param_2[0xc],&local_58,0x90000259,&PTR_143021428);
    local_res10 = 1;
    _Buf2 = pcVar7;
    if (0xf < *(ulonglong *)(pcVar7 + 0x18)) {
      _Buf2 = *(char **)pcVar7;
    }
    sVar13 = *(size_t *)(pcVar7 + 0x10);
    pppppppuVar10 = &local_98;
    if (0xf < local_80) {
      pppppppuVar10 = (undefined8 *******)local_98;
    }
    uVar14 = 1;
    if (local_88 < sVar13) goto LAB_14045fd33;
    if (sVar13 != 0) {
      lVar5 = local_88 - sVar13;
      cVar1 = *_Buf2;
      for (pvVar8 = memchr(pppppppuVar10,(int)cVar1,lVar5 + 1); uVar14 = local_res10,
          pvVar8 != (void *)0x0;
          pvVar8 = memchr((void *)((longlong)pvVar8 + 1),(int)cVar1,
                          (longlong)pppppppuVar10 + ((lVar5 + 1) - ((longlong)pvVar8 + 1)))) {
        iVar3 = memcmp(pvVar8,_Buf2,sVar13);
        if (iVar3 == 0) {
          uVar14 = local_res10;
          if ((longlong)pvVar8 - (longlong)pppppppuVar10 != -1) goto LAB_14045fd81;
          break;
        }
      }
      goto LAB_14045fd33;
    }
LAB_14045fd81:
    bVar2 = false;
    uVar14 = local_res10;
  }
  if (((uVar14 & 1) != 0) && (0xf < uStack_40)) {
    pvVar8 = local_58;
    if ((0xfff < uStack_40 + 1) &&
       (pvVar8 = *(void **)((longlong)local_58 + -8),
       0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  if (bVar2) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                           ,0xe7);
    QTextStream::operator<<((QTextStream *)*puVar6,"Decrypted keymaster_key_blob invalid content");
LAB_14045feda:
    puVar6 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
    if (puVar6 != (undefined8 *)0x0) {
      (**(code **)*puVar6)(puVar6,1);
    }
  }
  else {
    local_58 = (void *)0x0;
    uStack_50 = 0;
    local_48 = 0;
    uStack_40 = 0;
    if (local_a8 < 4) {
                    // WARNING: Subroutine does not return
      FUN_140313790();
    }
    sVar13 = 0xffffffffffffffff;
    if (local_a8 - 4 != 0xffffffffffffffff) {
      sVar13 = local_a8 - 4;
    }
    pppppppuVar10 = &local_b8;
    if (0xf < local_a0) {
      pppppppuVar10 = (undefined8 *******)local_b8;
    }
    FUN_1400ff800(&local_58,(void *)((longlong)pppppppuVar10 + 4),sVar13);
    FUN_14030e920(param_2 + 0xd,(longlong *)&local_58);
    if (0xf < uStack_40) {
      pvVar8 = local_58;
      if ((0xfff < uStack_40 + 1) &&
         (pvVar8 = *(void **)((longlong)local_58 + -8),
         0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
  }
  if (0xf < local_80) {
    pppppppuVar10 = (undefined8 *******)local_98;
    if ((0xfff < local_80 + 1) &&
       (pppppppuVar10 = (undefined8 *******)local_98[-1],
       0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pppppppuVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar10);
  }
  local_88 = 0;
  local_80 = 0xf;
  local_98 = (undefined8 ******)((ulonglong)local_98 & 0xffffffffffffff00);
  if (0xf < local_a0) {
    pppppppuVar10 = (undefined8 *******)local_b8;
    if ((0xfff < local_a0 + 1) &&
       (pppppppuVar10 = (undefined8 *******)local_b8[-1],
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pppppppuVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar10);
  }
  local_a8 = 0;
  local_a0 = 0xf;
  local_b8 = (undefined8 ******)((ulonglong)local_b8 & 0xffffffffffffff00);
  pppppppppppuVar12 = local_78;
LAB_14045ff91:
  if (0xf < local_60) {
    ppppppppppppuVar9 = (undefined8 ************)pppppppppppuVar12;
    if ((0xfff < local_60 + 1) &&
       (ppppppppppppuVar9 = (undefined8 ************)pppppppppppuVar12[-1],
       0x1f < (ulonglong)((longlong)pppppppppppuVar12 + (-8 - (longlong)ppppppppppppuVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppppppppppuVar9);
  }
  return unaff_RBX;
}

/* [VA: 0x140460000 | MOBILeditForensic.exe.c:726009] */
bool FUN_140460000(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong lVar1;
  longlong lVar2;
  QVariant *pQVar3;
  QByteArray *extraout_RAX;
  longlong *plVar4;
  QByteArray *pQVar5;
  longlong *plVar6;
  void *pvVar7;
  longlong local_res8;
  longlong local_res10;
  longlong local_res18;
  longlong local_res20;
  longlong local_68;
  QVariant local_60 [16];
  void *local_50 [3];
  ulonglong local_38;
  
  pQVar3 = FUN_140415a30(*(undefined8 **)(param_1 + 0x18),(QVariant *)local_50,0);
  QVariant::toByteArray(pQVar3);
  QVariant::~QVariant((QVariant *)local_50);
  pQVar3 = FUN_140415a30(*(undefined8 **)(param_1 + 0x18),local_60,6);
  QVariant::toByteArray(pQVar3);
  QVariant::~QVariant(local_60);
  FUN_14045f3a0(param_1,(QByteArray *)&local_res18,(QByteArray *)&local_res20);
  QByteArray::QByteArray((QByteArray *)&local_res8);
  QByteArray::QByteArray((QByteArray *)&local_res10);
  if (*(int *)(local_res18 + 4) != 0) {
    FUN_1404603d0(param_1,(QByteArray *)local_60,(QByteArray *)&local_res18,param_4);
    QByteArray::operator=((QByteArray *)&local_res10,extraout_RAX);
    QByteArray::~QByteArray((QByteArray *)local_60);
    if (*(int *)(local_res10 + 4) != 0) {
      plVar4 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res10);
      FUN_14030e920((longlong *)(param_1 + 0x28),plVar4);
      if (0xf < local_38) {
        pvVar7 = local_50[0];
        if ((0xfff < local_38 + 1) &&
           (pvVar7 = *(void **)((longlong)local_50[0] + -8),
           0x1f < (ulonglong)((longlong)local_50[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar7);
      }
    }
    if (*(int *)(local_68 + 4) != 0) {
      pQVar5 = FUN_140462440(param_1,(QByteArray *)local_60,(QByteArray *)&local_res18,
                             (QByteArray *)&local_68);
      QByteArray::operator=((QByteArray *)&local_res8,pQVar5);
      QByteArray::~QByteArray((QByteArray *)local_60);
      if (*(int *)(local_res8 + 4) != 0) {
        plVar4 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res8);
        FUN_140462b70((longlong *)(param_1 + 0x48),plVar4);
        if (0xf < local_38) {
          pvVar7 = local_50[0];
          if ((0xfff < local_38 + 1) &&
             (pvVar7 = *(void **)((longlong)local_50[0] + -8),
             0x1f < (ulonglong)((longlong)local_50[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar7);
        }
      }
    }
  }
  pQVar5 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_60);
  pQVar5 = FUN_14045f700((QByteArray *)local_50,pQVar5);
  QByteArray::operator=((QByteArray *)&local_res8,pQVar5);
  QByteArray::~QByteArray((QByteArray *)local_50);
  if (*(int *)(local_res8 + 4) == 0x20) {
    plVar6 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res8);
    plVar4 = *(longlong **)(param_1 + 0x50);
    if (plVar4 == *(longlong **)(param_1 + 0x58)) {
      FUN_1403cb970((longlong *)(param_1 + 0x48),plVar4,plVar6);
    }
    else {
      *plVar4 = 0;
      plVar4[1] = 0;
      plVar4[2] = 0;
      plVar4[3] = 0;
      lVar1 = plVar6[1];
      *plVar4 = *plVar6;
      plVar4[1] = lVar1;
      lVar1 = plVar6[3];
      plVar4[2] = plVar6[2];
      plVar4[3] = lVar1;
      plVar6[2] = 0;
      plVar6[3] = 0xf;
      *(undefined1 *)plVar6 = 0;
      *(longlong *)(param_1 + 0x50) = *(longlong *)(param_1 + 0x50) + 0x20;
    }
    if (0xf < local_38) {
      pvVar7 = local_50[0];
      if ((0xfff < local_38 + 1) &&
         (pvVar7 = *(void **)((longlong)local_50[0] + -8),
         0x1f < (ulonglong)((longlong)local_50[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
  }
  if (*(int *)(local_res20 + 4) != 0) {
    pQVar5 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_50,(QByteArray *)&local_res20)
    ;
    pQVar5 = FUN_14045f700((QByteArray *)local_60,pQVar5);
    QByteArray::operator=((QByteArray *)&local_res8,pQVar5);
    QByteArray::~QByteArray((QByteArray *)local_60);
    if (*(int *)(local_res8 + 4) == 0x20) {
      plVar6 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res8);
      plVar4 = *(longlong **)(param_1 + 0x50);
      if (plVar4 == *(longlong **)(param_1 + 0x58)) {
        FUN_1403cb970((longlong *)(param_1 + 0x48),plVar4,plVar6);
      }
      else {
        *plVar4 = 0;
        plVar4[1] = 0;
        plVar4[2] = 0;
        plVar4[3] = 0;
        lVar1 = plVar6[1];
        *plVar4 = *plVar6;
        plVar4[1] = lVar1;
        lVar1 = plVar6[3];
        plVar4[2] = plVar6[2];
        plVar4[3] = lVar1;
        plVar6[2] = 0;
        plVar6[3] = 0xf;
        *(undefined1 *)plVar6 = 0;
        *(longlong *)(param_1 + 0x50) = *(longlong *)(param_1 + 0x50) + 0x20;
      }
      if (0xf < local_38) {
        pvVar7 = local_50[0];
        if ((0xfff < local_38 + 1) &&
           (pvVar7 = *(void **)((longlong)local_50[0] + -8),
           0x1f < (ulonglong)((longlong)local_50[0] + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar7);
      }
    }
  }
  lVar1 = *(longlong *)(param_1 + 0x50);
  lVar2 = *(longlong *)(param_1 + 0x48);
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  QByteArray::~QByteArray((QByteArray *)&local_res18);
  QByteArray::~QByteArray((QByteArray *)&local_68);
  QByteArray::~QByteArray((QByteArray *)&local_res20);
  return lVar2 != lVar1;
}

/* [VA: 0x1404603d0 | MOBILeditForensic.exe.c:726166] */
// WARNING: Type propagation algorithm not settling

QByteArray *
FUN_1404603d0(longlong param_1,QByteArray *param_2,QByteArray *param_3,undefined8 param_4)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 **ppuVar3;
  undefined8 *******pppppppuVar4;
  char cVar5;
  bool bVar6;
  int iVar7;
  uint uVar8;
  longlong lVar9;
  undefined8 *puVar10;
  undefined1 *puVar11;
  undefined8 ******ppppppuVar12;
  longlong *plVar13;
  longlong *******ppppppplVar14;
  undefined1 *puVar15;
  QTextStream *this;
  undefined8 uVar16;
  uint *puVar17;
  char *******pppppppcVar18;
  undefined1 **ppuVar19;
  void *pvVar20;
  QByteArray *pQVar21;
  longlong *plVar22;
  void **ppvVar23;
  ulonglong uVar24;
  ulonglong uVar25;
  undefined8 *******pppppppuVar26;
  undefined8 *******pppppppuVar27;
  size_t sVar28;
  undefined1 **ppuVar29;
  undefined8 *******pppppppuVar30;
  undefined1 **local_res20;
  undefined1 **local_1a8;
  longlong local_1a0;
  undefined8 *******local_198;
  undefined8 uStack_190;
  longlong *local_188;
  ulonglong local_180;
  undefined8 *******local_178;
  undefined8 uStack_170;
  size_t local_168;
  ulonglong local_160;
  undefined8 *******local_158;
  undefined8 uStack_150;
  undefined1 *local_148;
  ulonglong local_140;
  longlong *******local_138;
  undefined8 uStack_130;
  ulonglong local_128;
  ulonglong local_120;
  void *local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  ulonglong uStack_100;
  undefined1 **local_f8;
  void *local_f0;
  undefined8 uStack_e8;
  longlong local_e0;
  ulonglong local_d8;
  undefined1 ***local_d0;
  longlong *local_c8;
  char *******local_c0 [3];
  ulonglong local_a8;
  undefined8 *local_98 [2];
  undefined8 ******local_88;
  undefined8 uStack_80;
  undefined1 *local_78;
  undefined1 *local_70;
  undefined1 *local_68;
  undefined1 *local_60;
  undefined1 *local_58 [4];
  
  FUN_140461490(param_1,(longlong *)&local_1a8,param_3,param_4);
  if (local_1a0 == 0) {
    lVar9 = FUN_1400e1f80();
    puVar10 = FUN_140565240(lVar9,&local_res20,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                            ,0x13e);
    QTextStream::operator<<((QTextStream *)*puVar10,"Empty gatekeeper key files");
    if (local_res20 != (undefined1 **)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    QByteArray::QByteArray(param_2);
    FUN_1403386c0(&local_1a8,&local_1a8,(longlong *)local_1a8[1]);
    pQVar21 = (QByteArray *)0x60;
    thunk_FUN_140e3676c(local_1a8);
    return pQVar21;
  }
  uStack_e8 = 0;
  local_e0 = 0;
  local_d8 = 0xf;
  local_f0 = (void *)0x0;
  local_78 = &DAT_1418febb0;
  local_70 = &DAT_141902860;
  local_res20 = &local_78;
  local_178 = (undefined8 *******)0x0;
  uStack_170 = 0;
  local_168 = 0;
  local_160 = 0;
  FUN_1400ff800(&local_178,&DAT_1418febb0,1);
  do {
    sVar28 = local_168;
    pppppppuVar30 = local_178;
    if (0x7fffffffffffffff - local_168 < 5) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    pppppppuVar27 = &local_178;
    if (0xf < local_160) {
      pppppppuVar27 = local_178;
    }
    local_158 = (undefined8 *******)0x0;
    uStack_150 = 0;
    local_148 = (undefined1 *)0x0;
    local_140 = 0;
    puVar1 = (undefined1 *)(local_168 + 5);
    uVar24 = 0xf;
    pppppppuVar26 = &local_158;
    pppppppuVar4 = local_158;
    if ((undefined1 *)0xf < puVar1) {
      uVar24 = (ulonglong)puVar1 | 0xf;
      if (uVar24 < 0x8000000000000000) {
        if (uVar24 < 0x16) {
          uVar24 = 0x16;
        }
        puVar2 = (undefined1 *)(uVar24 + 1);
        pppppppuVar26 = (undefined8 *******)0x0;
        pppppppuVar4 = (undefined8 *******)0x0;
        if (puVar2 != (undefined1 *)0x0) {
          if ((undefined1 *)0xfff < puVar2) {
            puVar11 = (undefined1 *)(uVar24 + 0x28);
            if (puVar11 <= puVar2) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_14046059f;
          }
          pppppppuVar26 = (undefined8 *******)FUN_140e361a4((size_t)puVar2);
          pppppppuVar4 = pppppppuVar26;
        }
      }
      else {
        uVar24 = 0x7fffffffffffffff;
        puVar11 = &DAT_8000000000000027;
LAB_14046059f:
        ppppppuVar12 = (undefined8 ******)FUN_140e361a4((size_t)puVar11);
        if (ppppppuVar12 == (undefined8 ******)0x0) goto LAB_1404608cb;
        pppppppuVar26 = (undefined8 *******)((longlong)ppppppuVar12 + 0x27U & 0xffffffffffffffe0);
        pppppppuVar26[-1] = ppppppuVar12;
        pppppppuVar4 = pppppppuVar26;
      }
    }
    local_158 = pppppppuVar4;
    local_148 = puVar1;
    local_140 = uVar24;
    *(undefined4 *)pppppppuVar26 = 0x6174656d;
    *(undefined1 *)((longlong)pppppppuVar26 + 4) = 0x2e;
    memcpy((void *)((longlong)pppppppuVar26 + 5),pppppppuVar27,sVar28);
    *(undefined1 *)((longlong)pppppppuVar26 + (longlong)puVar1) = 0;
    uVar24 = local_140;
    puVar1 = local_148;
    pppppppuVar27 = local_158;
    cVar5 = *(char *)((longlong)local_1a8[1] + 0x19);
    ppuVar19 = (undefined1 **)local_1a8[1];
    local_f8 = local_1a8;
    ppuVar3 = local_1a8;
    while (ppuVar29 = ppuVar19, cVar5 == '\0') {
      ppuVar19 = ppuVar29 + 4;
      pppppppuVar26 = &local_158;
      if (0xf < uVar24) {
        pppppppuVar26 = pppppppuVar27;
      }
      puVar2 = ppuVar29[6];
      if ((undefined1 *)0xf < ppuVar29[7]) {
        ppuVar19 = (undefined1 **)*ppuVar19;
      }
      puVar11 = puVar2;
      if (puVar1 < puVar2) {
        puVar11 = puVar1;
      }
      iVar7 = memcmp(ppuVar19,pppppppuVar26,(size_t)puVar11);
      if (iVar7 == 0) {
        if (puVar2 < puVar1) {
          cVar5 = -1;
          goto LAB_140460664;
        }
        if (puVar1 < puVar2) goto LAB_140460662;
LAB_14046066e:
        ppuVar19 = (undefined1 **)*ppuVar29;
      }
      else {
        if (iVar7 < 0) {
          cVar5 = -1;
        }
        else {
LAB_140460662:
          cVar5 = '\x01';
        }
LAB_140460664:
        if (-1 < cVar5) goto LAB_14046066e;
        ppuVar19 = (undefined1 **)ppuVar29[2];
        ppuVar29 = ppuVar3;
      }
      cVar5 = *(char *)((longlong)ppuVar19 + 0x19);
      ppuVar3 = ppuVar29;
    }
    if (*(char *)((longlong)ppuVar3 + 0x19) == '\0') {
      ppuVar19 = ppuVar3 + 4;
      puVar2 = ppuVar3[6];
      if ((undefined1 *)0xf < ppuVar3[7]) {
        ppuVar19 = (undefined1 **)*ppuVar19;
      }
      pppppppuVar26 = &local_158;
      if (0xf < uVar24) {
        pppppppuVar26 = pppppppuVar27;
      }
      puVar11 = puVar1;
      if (puVar2 < puVar1) {
        puVar11 = puVar2;
      }
      iVar7 = memcmp(pppppppuVar26,ppuVar19,(size_t)puVar11);
      if (iVar7 == 0) {
        if (puVar1 < puVar2) {
          cVar5 = -1;
          goto LAB_1404606c9;
        }
        if (puVar2 < puVar1) goto LAB_1404606c7;
      }
      else {
        if (iVar7 < 0) {
          cVar5 = -1;
        }
        else {
LAB_1404606c7:
          cVar5 = '\x01';
        }
LAB_1404606c9:
        if (cVar5 < '\0') goto LAB_140460807;
      }
      FUN_140458020((longlong *)&local_1a8,(longlong *)&local_198,&local_158);
      plVar13 = local_188;
      if (*(char *)((longlong)local_188 + 0x19) == '\0') {
        plVar22 = local_188 + 4;
        puVar2 = (undefined1 *)local_188[6];
        if (0xf < (ulonglong)local_188[7]) {
          plVar22 = (longlong *)*plVar22;
        }
        pppppppuVar26 = &local_158;
        if (0xf < uVar24) {
          pppppppuVar26 = pppppppuVar27;
        }
        puVar11 = puVar1;
        if (puVar2 < puVar1) {
          puVar11 = puVar2;
        }
        iVar7 = memcmp(pppppppuVar26,plVar22,(size_t)puVar11);
        if (iVar7 == 0) {
          if (puVar1 < puVar2) {
            cVar5 = -1;
            goto LAB_140460737;
          }
          if (puVar2 < puVar1) goto LAB_140460735;
        }
        else {
          if (iVar7 < 0) {
            cVar5 = -1;
          }
          else {
LAB_140460735:
            cVar5 = '\x01';
          }
LAB_140460737:
          if (cVar5 < '\0') goto LAB_14046073f;
        }
      }
      else {
LAB_14046073f:
        if (local_1a0 == 0x2aaaaaaaaaaaaaa) {
                    // WARNING: Subroutine does not return
          FUN_14010ca90();
        }
        local_d0 = &local_1a8;
        local_c8 = (longlong *)0x0;
        plVar13 = (longlong *)FUN_1404590d0(&local_1a8,1);
        local_c8 = plVar13;
        FUN_140293c50(plVar13 + 4,&local_158);
        plVar13[8] = 0;
        plVar13[9] = 0;
        plVar13[10] = 0;
        plVar13[0xb] = 0xf;
        *(undefined1 *)(plVar13 + 8) = 0;
        *plVar13 = (longlong)local_f8;
        plVar13[1] = (longlong)local_f8;
        plVar13[2] = (longlong)local_f8;
        *(undefined2 *)(plVar13 + 3) = 0;
        local_c8 = (longlong *)0x0;
        local_88 = local_198;
        uStack_80 = uStack_190;
        plVar13 = FUN_140458c90((longlong *)&local_1a8,(longlong *)&local_88,plVar13);
        uVar24 = local_140;
        pppppppuVar27 = local_158;
      }
      ppvVar23 = (void **)(plVar13 + 8);
      if (&local_f0 != ppvVar23) {
        if (0xf < (ulonglong)plVar13[0xb]) {
          ppvVar23 = *ppvVar23;
        }
        FUN_140295800((longlong *)&local_f0,ppvVar23,plVar13[10]);
        uVar24 = local_140;
        pppppppuVar27 = local_158;
      }
    }
LAB_140460807:
    if (0xf < uVar24) {
      pppppppuVar26 = pppppppuVar27;
      if ((0xfff < uVar24 + 1) &&
         (pppppppuVar26 = (undefined8 *******)pppppppuVar27[-1],
         0x1f < (ulonglong)((longlong)pppppppuVar27 + (-8 - (longlong)pppppppuVar26)))) {
LAB_1404608cb:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar26);
    }
    if (0xf < local_160) {
      pppppppuVar27 = pppppppuVar30;
      if ((0xfff < local_160 + 1) &&
         (pppppppuVar27 = (undefined8 *******)pppppppuVar30[-1],
         0x1f < (ulonglong)((longlong)pppppppuVar30 + (-8 - (longlong)pppppppuVar27)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar27);
    }
    local_res20 = local_res20 + 1;
    if (local_res20 == &local_68) {
      if (local_e0 == 0) {
        lVar9 = FUN_1400e1f80();
        puVar10 = FUN_140565240(lVar9,&local_res20,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                                ,0x14b);
        QTextStream::operator<<((QTextStream *)*puVar10,"Gatekeeper key meta file not found");
        if (local_res20 != (undefined1 **)0x0) {
          (**(code **)*local_res20)(local_res20,1);
        }
        QByteArray::QByteArray(param_2);
        if (0xf < local_d8) {
          pvVar20 = local_f0;
          if ((0xfff < local_d8 + 1) &&
             (pvVar20 = *(void **)((longlong)local_f0 + -8),
             0x1f < (ulonglong)((longlong)local_f0 + (-8 - (longlong)pvVar20)))) goto LAB_140461341;
          thunk_FUN_140e3676c(pvVar20);
        }
        cVar5 = *(char *)((longlong)local_1a8[1] + 0x19);
        plVar13 = (longlong *)local_1a8[1];
        while (cVar5 == '\0') {
          FUN_1403386c0(&local_1a8,&local_1a8,(longlong *)plVar13[2]);
          plVar22 = (longlong *)*plVar13;
          FUN_140339490(plVar13 + 4);
          thunk_FUN_140e3676c(plVar13);
          plVar13 = plVar22;
          cVar5 = *(char *)((longlong)plVar22 + 0x19);
        }
        goto LAB_1404609d0;
      }
      uStack_110 = 0;
      local_108 = 0;
      uStack_100 = 0xf;
      local_118 = (void *)0x0;
      uStack_130 = 0;
      local_128 = 0;
      local_120 = 0xf;
      local_138 = (longlong *******)0x0;
      puVar10 = (undefined8 *)QByteArray::toStdString(param_3);
      bVar6 = FUN_140462bc0(0,&local_f0,puVar10,(longlong *)&local_118,(longlong *)&local_138);
      if (0xf < local_a8) {
        pppppppcVar18 = local_c0[0];
        if ((0xfff < local_a8 + 1) &&
           (pppppppcVar18 = (char *******)local_c0[0][-1],
           (char *)0x1f < (char *)((longlong)local_c0[0] + (-8 - (longlong)pppppppcVar18)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pppppppcVar18);
      }
      if (bVar6) {
        ppppppplVar14 = (longlong *******)&local_138;
        if (0xf < local_120) {
          ppppppplVar14 = local_138;
        }
        if ((7 < local_128) && (*ppppppplVar14 == (longlong ******)0x4154454d534f4b54)) {
          local_68 = &DAT_1418febb0;
          local_60 = &DAT_141902860;
          local_f8 = &local_68;
          local_158 = (undefined8 *******)0x0;
          uStack_150 = 0;
          local_148 = (undefined1 *)0x0;
          local_140 = 0;
          FUN_1400ff800(&local_158,&DAT_1418febb0,1);
          puVar1 = local_148;
          uVar24 = local_140;
          break;
        }
        lVar9 = FUN_1400e1f80();
        puVar10 = FUN_140565240(lVar9,&local_res20,2,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                                ,0x158);
        QTextStream::operator<<((QTextStream *)*puVar10,"Unknown meta file magic");
        if (local_res20 != (undefined1 **)0x0) {
          (**(code **)*local_res20)(local_res20,1);
        }
        QByteArray::QByteArray(param_2);
        goto LAB_1404613fd;
      }
      lVar9 = FUN_1400e1f80();
      puVar10 = FUN_140565240(lVar9,&local_res20,2,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                              ,0x153);
      QTextStream::operator<<((QTextStream *)*puVar10,"Failed decrypting meta file");
      if (local_res20 != (undefined1 **)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
      QByteArray::QByteArray(param_2);
      if (0xf < local_120) {
        ppppppplVar14 = local_138;
        if ((0xfff < local_120 + 1) &&
           (ppppppplVar14 = (longlong *******)local_138[-1],
           0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)ppppppplVar14))))
        goto LAB_1404612a4;
        thunk_FUN_140e3676c(ppppppplVar14);
      }
      local_128 = 0;
      local_120 = 0xf;
      local_138 = (longlong *******)((ulonglong)local_138 & 0xffffffffffffff00);
      if (0xf < uStack_100) {
        pvVar20 = local_118;
        if ((0xfff < uStack_100 + 1) &&
           (pvVar20 = *(void **)((longlong)local_118 + -8),
           0x1f < (ulonglong)((longlong)local_118 + (-8 - (longlong)pvVar20)))) goto LAB_1404612f2;
        thunk_FUN_140e3676c(pvVar20);
      }
      local_108 = 0;
      uStack_100 = 0xf;
      local_118 = (void *)((ulonglong)local_118 & 0xffffffffffffff00);
      uVar16 = local_108;
      uVar24 = uStack_100;
      if (local_d8 < 0x10) goto LAB_140460bcc;
      pvVar20 = local_f0;
      if ((0xfff < local_d8 + 1) &&
         (pvVar20 = *(void **)((longlong)local_f0 + -8),
         0x1f < (ulonglong)((longlong)local_f0 + (-8 - (longlong)pvVar20)))) goto LAB_140461341;
      thunk_FUN_140e3676c(pvVar20);
      uVar16 = local_108;
      uVar24 = uStack_100;
      goto LAB_140460bcc;
    }
    local_178 = (undefined8 *******)0x0;
    uStack_170 = 0;
    local_168 = 0;
    local_160 = 0;
    sVar28 = 0xffffffffffffffff;
    do {
      sVar28 = sVar28 + 1;
    } while ((*local_res20)[sVar28] != '\0');
    FUN_1400ff800(&local_178,*local_res20,sVar28);
  } while( true );
joined_r0x000140460c79:
  local_148 = puVar1;
  local_140 = uVar24;
  if (0x7fffffffffffffffU - (longlong)puVar1 < 7) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  pppppppuVar30 = &local_158;
  if (0xf < uVar24) {
    pppppppuVar30 = local_158;
  }
  local_198 = (undefined8 *******)0x0;
  uStack_190 = 0;
  local_188 = (longlong *)0x0;
  local_180 = 0;
  puVar2 = (undefined1 *)((longlong)puVar1 + 7);
  uVar25 = 0xf;
  pppppppuVar27 = &local_198;
  if ((undefined1 *)0xf < puVar2) {
    uVar25 = (ulonglong)puVar2 | 0xf;
    if (uVar25 < 0x8000000000000000) {
      if (uVar25 < 0x16) {
        uVar25 = 0x16;
      }
      puVar11 = (undefined1 *)(uVar25 + 1);
      if (puVar11 == (undefined1 *)0x0) {
        pppppppuVar27 = (undefined8 *******)0x0;
        local_198 = pppppppuVar27;
      }
      else {
        if ((undefined1 *)0xfff < puVar11) {
          puVar15 = (undefined1 *)(uVar25 + 0x28);
          if (puVar15 <= puVar11) {
                    // WARNING: Subroutine does not return
            FUN_1400eab20();
          }
          goto LAB_140460d09;
        }
        pppppppuVar27 = (undefined8 *******)FUN_140e361a4((size_t)puVar11);
        local_198 = pppppppuVar27;
      }
    }
    else {
      uVar25 = 0x7fffffffffffffff;
      puVar15 = &DAT_8000000000000027;
LAB_140460d09:
      ppppppuVar12 = (undefined8 ******)FUN_140e361a4((size_t)puVar15);
      if (ppppppuVar12 == (undefined8 ******)0x0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      pppppppuVar27 = (undefined8 *******)((longlong)ppppppuVar12 + 0x27U & 0xffffffffffffffe0);
      pppppppuVar27[-1] = ppppppuVar12;
      local_198 = pppppppuVar27;
    }
  }
  local_188 = (longlong *)puVar2;
  local_180 = uVar25;
  *(undefined4 *)pppppppuVar27 = 0x636f6c62;
  *(undefined2 *)((longlong)pppppppuVar27 + 4) = 0x306b;
  *(undefined1 *)((longlong)pppppppuVar27 + 6) = 0x2e;
  memcpy((void *)((longlong)pppppppuVar27 + 7),pppppppuVar30,(size_t)puVar1);
  *(undefined1 *)((longlong)pppppppuVar27 + (longlong)puVar2) = 0;
  uVar25 = local_180;
  plVar13 = local_188;
  pppppppuVar30 = local_198;
  cVar5 = *(char *)((longlong)local_1a8[1] + 0x19);
  ppuVar19 = (undefined1 **)local_1a8[1];
  ppuVar3 = local_1a8;
  while (ppuVar29 = ppuVar19, cVar5 == '\0') {
    ppuVar19 = ppuVar29 + 4;
    pppppppuVar27 = &local_198;
    if (0xf < uVar25) {
      pppppppuVar27 = pppppppuVar30;
    }
    puVar1 = ppuVar29[6];
    if ((undefined1 *)0xf < ppuVar29[7]) {
      ppuVar19 = (undefined1 **)*ppuVar19;
    }
    plVar22 = (longlong *)puVar1;
    if (plVar13 < puVar1) {
      plVar22 = plVar13;
    }
    iVar7 = memcmp(ppuVar19,pppppppuVar27,(size_t)plVar22);
    if (iVar7 == 0) {
      if (puVar1 < plVar13) {
        cVar5 = -1;
        goto LAB_140460dd5;
      }
      if (plVar13 < puVar1) goto LAB_140460dd3;
LAB_140460ddf:
      ppuVar19 = (undefined1 **)*ppuVar29;
    }
    else {
      if (iVar7 < 0) {
        cVar5 = -1;
      }
      else {
LAB_140460dd3:
        cVar5 = '\x01';
      }
LAB_140460dd5:
      if (-1 < cVar5) goto LAB_140460ddf;
      ppuVar19 = (undefined1 **)ppuVar29[2];
      ppuVar29 = ppuVar3;
    }
    cVar5 = *(char *)((longlong)ppuVar19 + 0x19);
    ppuVar3 = ppuVar29;
  }
  if (*(char *)((longlong)ppuVar3 + 0x19) == '\0') {
    ppuVar19 = ppuVar3 + 4;
    puVar1 = ppuVar3[6];
    if ((undefined1 *)0xf < ppuVar3[7]) {
      ppuVar19 = (undefined1 **)*ppuVar19;
    }
    pppppppuVar27 = &local_198;
    if (0xf < uVar25) {
      pppppppuVar27 = pppppppuVar30;
    }
    plVar22 = plVar13;
    if (puVar1 < plVar13) {
      plVar22 = (longlong *)puVar1;
    }
    iVar7 = memcmp(pppppppuVar27,ppuVar19,(size_t)plVar22);
    if (iVar7 == 0) {
      if (plVar13 < puVar1) {
        cVar5 = -1;
        goto LAB_140460e3b;
      }
      if (puVar1 < plVar13) goto LAB_140460e39;
    }
    else {
      if (iVar7 < 0) {
        cVar5 = -1;
      }
      else {
LAB_140460e39:
        cVar5 = '\x01';
      }
LAB_140460e3b:
      if (cVar5 < '\0') goto LAB_1404610a7;
    }
    plVar13 = FUN_1404588b0((longlong *)&local_1a8,&local_198);
    FUN_140293c50(local_c0,plVar13);
    uStack_170 = 0;
    local_168 = 0;
    local_160 = 0xf;
    local_178 = (undefined8 *******)0x0;
    puVar10 = (undefined8 *)QByteArray::toStdString(param_3);
    bVar6 = FUN_140462bc0(1,local_c0,puVar10,(longlong *)&local_118,(longlong *)&local_178);
    FUN_1400f4840((longlong *)local_58);
    if (bVar6) {
      QByteArray::fromStdString((basic_string<> *)&local_res20);
      uVar16 = FUN_14045f5a0((QByteArray *)&local_res20);
      if ((char)uVar16 == '\0') {
        lVar9 = FUN_1400e1f80();
        puVar10 = FUN_140565240(lVar9,&local_88,3,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                                ,0x16c);
        QTextStream::operator<<
                  ((QTextStream *)*puVar10,"Gatekeeper GSK failed getting FSS file content");
        if (local_88 != (undefined8 ******)0x0) {
          (*(code *)**local_88)(local_88,1);
        }
        QByteArray::~QByteArray((QByteArray *)&local_res20);
      }
      else {
        uVar8 = QByteArray::size((QByteArray *)&local_res20);
        if (3 < uVar8) {
          puVar17 = (uint *)QByteArray::data((QByteArray *)&local_res20);
          uVar8 = *puVar17;
          iVar7 = QByteArray::size((QByteArray *)&local_res20);
          if (((ulonglong)uVar8 <= (longlong)iVar7 - 4U) && ((uVar8 & 0xf) == 0)) {
            QByteArray::mid((QByteArray *)&local_res20,(int)param_2,4);
            QByteArray::~QByteArray((QByteArray *)&local_res20);
            if (0xf < local_160) {
              FUN_1400f47c0(&local_178,local_178,local_160);
            }
            local_168 = 0;
            local_160 = 0xf;
            local_178 = (undefined8 *******)((ulonglong)local_178 & 0xffffffffffffff00);
            FUN_1400f48a0((longlong *)local_c0);
            if (0xf < local_180) {
              FUN_1400f47c0(&local_198,local_198,local_180);
            }
            local_188 = (longlong *)0x0;
            local_180 = 0xf;
            local_198 = (undefined8 *******)((ulonglong)local_198 & 0xffffffffffffff00);
            if (0xf < uVar24) {
              FUN_1400f47c0(&local_158,local_158,uVar24);
            }
LAB_1404613fd:
            if (0xf < local_120) {
              FUN_1400f47c0(&local_138,local_138,local_120);
            }
            local_138 = (longlong *******)((ulonglong)local_138 & 0xffffffffffffff00);
            local_120 = 0xf;
            local_128 = 0;
            if (0xf < uStack_100) {
              FUN_1400f47c0(&local_118,local_118,uStack_100);
            }
            local_108 = 0;
            uStack_100 = 0xf;
            local_118 = (void *)((ulonglong)local_118 & 0xffffffffffffff00);
            uVar16 = 0;
            uVar24 = 0xf;
            if (0xf < local_d8) {
              FUN_1400f47c0(&local_f0,local_f0,local_d8);
              uVar16 = local_108;
              uVar24 = uStack_100;
            }
LAB_140460bcc:
            uStack_100 = uVar24;
            local_108 = uVar16;
            FUN_1403386c0(&local_1a8,&local_1a8,(longlong *)local_1a8[1]);
            goto LAB_1404609d0;
          }
        }
        lVar9 = FUN_1400e1f80();
        puVar10 = FUN_140565240(lVar9,&local_d0,5,
                                "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                                ,0x172);
        QTextStream::operator<<((QTextStream *)*puVar10,"Gatekeeper GSK invalid key size");
        if (local_d0 != (undefined1 ***)0x0) {
          (*(code *)**local_d0)(local_d0,1);
        }
        QByteArray::~QByteArray((QByteArray *)&local_res20);
      }
    }
    else {
      lVar9 = FUN_1400e1f80();
      puVar10 = FUN_140565240(lVar9,local_98,3,
                              "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                              ,0x166);
      this = QTextStream::operator<<((QTextStream *)*puVar10,"Failed decrypting block file ");
      pppppppcVar18 = (char *******)local_c0;
      if (0xf < local_a8) {
        pppppppcVar18 = local_c0[0];
      }
      QTextStream::operator<<(this,(char *)pppppppcVar18);
      if (local_98[0] != (undefined8 *)0x0) {
        (**(code **)*local_98[0])(local_98[0],1);
      }
    }
    if (0xf < local_160) {
      FUN_1400f47c0(&local_178,local_178,local_160);
    }
    local_168 = 0;
    local_160 = 0xf;
    local_178 = (undefined8 *******)((ulonglong)local_178 & 0xffffffffffffff00);
    FUN_1400f4840((longlong *)local_c0);
    if (0xf < local_180) {
      FUN_1400f47c0(&local_198,local_198,local_180);
    }
  }
  else {
LAB_1404610a7:
    if (0xf < uVar25) {
      FUN_1400f47c0(&local_198,pppppppuVar30,uVar25);
    }
  }
  local_198 = (undefined8 *******)((ulonglong)local_198 & 0xffffffffffffff00);
  local_180 = 0xf;
  local_188 = (longlong *)0x0;
  if (0xf < uVar24) {
    FUN_1400f47c0(&local_158,local_158,uVar24);
  }
  local_f8 = local_f8 + 1;
  if (local_f8 == local_58) {
    lVar9 = FUN_1400e1f80();
    puVar10 = FUN_140565240(lVar9,&local_res20,2,
                            "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                            ,0x179);
    QTextStream::operator<<((QTextStream *)*puVar10,"Failed loading gatekeeper GSK");
    if (local_res20 != (undefined1 **)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    QByteArray::QByteArray(param_2);
    if (0xf < local_120) {
      ppppppplVar14 = local_138;
      if ((0xfff < local_120 + 1) &&
         (ppppppplVar14 = (longlong *******)local_138[-1],
         0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)ppppppplVar14)))) {
LAB_1404612a4:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppppplVar14);
    }
    local_128 = 0;
    local_120 = 0xf;
    local_138 = (longlong *******)((ulonglong)local_138 & 0xffffffffffffff00);
    if (0xf < uStack_100) {
      pvVar20 = local_118;
      if ((0xfff < uStack_100 + 1) &&
         (pvVar20 = *(void **)((longlong)local_118 + -8),
         0x1f < (ulonglong)((longlong)local_118 + (-8 - (longlong)pvVar20)))) {
LAB_1404612f2:
        local_120 = 0xf;
        local_128 = 0;
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar20);
    }
    local_108 = 0;
    uStack_100 = 0xf;
    local_118 = (void *)((ulonglong)local_118 & 0xffffffffffffff00);
    if (0xf < local_d8) {
      pvVar20 = local_f0;
      if ((0xfff < local_d8 + 1) &&
         (pvVar20 = *(void **)((longlong)local_f0 + -8),
         0x1f < (ulonglong)((longlong)local_f0 + (-8 - (longlong)pvVar20)))) {
LAB_140461341:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar20);
    }
    cVar5 = *(char *)((longlong)local_1a8[1] + 0x19);
    plVar13 = (longlong *)local_1a8[1];
    while (cVar5 == '\0') {
      FUN_1403386c0(&local_1a8,&local_1a8,(longlong *)plVar13[2]);
      plVar22 = (longlong *)*plVar13;
      FUN_140339490(plVar13 + 4);
      thunk_FUN_140e3676c(plVar13);
      plVar13 = plVar22;
      cVar5 = *(char *)((longlong)plVar22 + 0x19);
    }
LAB_1404609d0:
    pQVar21 = (QByteArray *)0x60;
    thunk_FUN_140e3676c(local_1a8);
    return pQVar21;
  }
  local_158 = (undefined8 *******)0x0;
  uStack_150 = 0;
  local_148 = (undefined1 *)0x0;
  local_140 = 0;
  sVar28 = 0xffffffffffffffff;
  do {
    sVar28 = sVar28 + 1;
  } while ((*local_f8)[sVar28] != '\0');
  FUN_1400ff800(&local_158,*local_f8,sVar28);
  puVar1 = local_148;
  uVar24 = local_140;
  goto joined_r0x000140460c79;
}

/* [VA: 0x140461490 | MOBILeditForensic.exe.c:726988] */
// WARNING: Type propagation algorithm not settling

longlong * FUN_140461490(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  longlong ***ppplVar3;
  ulonglong **ppuVar4;
  ulonglong **ppuVar5;
  undefined8 ******ppppppuVar6;
  undefined8 *******pppppppuVar7;
  char cVar8;
  uint uVar9;
  ulonglong ****ppppuVar10;
  longlong *******ppppppplVar11;
  ulonglong uVar12;
  undefined8 *******pppppppuVar13;
  undefined1 *puVar14;
  undefined8 ******ppppppuVar15;
  longlong ****pppplVar16;
  longlong *plVar17;
  longlong ****pppplVar18;
  ulonglong ***pppuVar19;
  longlong lVar20;
  undefined8 *puVar21;
  int iVar22;
  longlong ****pppplVar23;
  longlong ***ppplVar24;
  ulonglong ***pppuVar25;
  ulonglong ****ppppuVar26;
  longlong *plVar27;
  ulonglong uVar28;
  longlong ****pppplVar29;
  undefined8 *******_Dst;
  longlong ***_Size;
  undefined8 uVar30;
  ulonglong ****local_res18;
  ulonglong ****local_res20;
  longlong ****local_1d0;
  longlong local_1c8;
  longlong *local_1c0;
  longlong *local_1b8;
  undefined8 *******local_1b0;
  undefined8 uStack_1a8;
  ulonglong local_1a0;
  ulonglong uStack_198;
  undefined8 *******local_190;
  undefined8 ******ppppppuStack_188;
  undefined8 ******local_180;
  undefined8 ******ppppppuStack_178;
  longlong *local_170;
  longlong *local_168;
  longlong local_160;
  longlong ****local_158;
  undefined8 uStack_150;
  undefined8 *******local_138;
  longlong ******pppppplStack_130;
  longlong ******local_128;
  longlong ******pppppplStack_120;
  longlong *******local_118;
  undefined8 ******ppppppuStack_110;
  undefined8 ******local_108;
  undefined8 ******ppppppuStack_100;
  undefined8 *******local_f8;
  undefined8 ******ppppppuStack_f0;
  undefined8 ******local_e8;
  undefined8 ******ppppppuStack_e0;
  undefined8 *******local_d8;
  undefined8 ******ppppppuStack_d0;
  undefined8 ******local_c8;
  undefined8 ******ppppppuStack_c0;
  ulonglong ****local_b8;
  ulonglong ****ppppuStack_b0;
  longlong local_a8;
  undefined8 *******local_a0;
  undefined8 ******ppppppuStack_98;
  undefined8 ******local_90;
  undefined8 ******ppppppuStack_88;
  ulonglong local_80;
  undefined1 **local_78;
  ulonglong ****local_70;
  longlong *local_68;
  undefined1 *local_60;
  undefined *local_58;
  undefined1 *local_50 [2];
  
  local_1d0 = (longlong ****)0x0;
  local_1c8 = 0;
  local_1d0 = (longlong ****)FUN_140e361a4(0x60);
  *local_1d0 = (longlong ***)local_1d0;
  local_1d0[1] = (longlong ***)local_1d0;
  local_1d0[2] = (longlong ***)local_1d0;
  *(undefined2 *)(local_1d0 + 3) = 0x101;
  FUN_14041a850(*(longlong **)(param_1 + 8),(longlong *)&local_b8,param_3,param_4);
  ppppuVar26 = local_b8;
  local_70 = ppppuStack_b0;
  ppppuVar10 = ppppuStack_b0;
  if (local_b8 != ppppuStack_b0) {
    local_res20 = local_b8 + 4;
    local_res18 = local_b8;
    do {
      pppuVar19 = local_res20[-1];
      ppppuVar10 = local_res18;
      if ((ulonglong ***)0xf < pppuVar19) {
        ppppuVar10 = (ulonglong ****)*local_res18;
      }
      pppuVar25 = local_res20[-2];
      if ((pppuVar25 < (ulonglong ***)0x8) || (*ppppuVar10 != (ulonglong ***)0x31746365746f7270)) {
        ppppuVar10 = local_res18;
        if ((ulonglong ***)0xf < pppuVar19) {
          ppppuVar10 = (ulonglong ****)*local_res18;
        }
        if (((ulonglong ***)0x7 < pppuVar25) && (*ppppuVar10 == (ulonglong ***)0x32746365746f7270))
        goto LAB_14046161a;
        ppppuVar10 = local_res18;
        if ((ulonglong ***)0xf < pppuVar19) {
          ppppuVar10 = (ulonglong ****)*local_res18;
        }
        if ((ulonglong ***)0x6 < pppuVar25) {
          iVar22 = *(int *)ppppuVar10 + -0x73726570;
          if ((iVar22 == 0) &&
             (iVar22 = *(ushort *)((longlong)ppppuVar10 + 4) - 0x7369, iVar22 == 0)) {
            iVar22 = *(byte *)((longlong)ppppuVar10 + 6) - 0x74;
          }
          if (iVar22 == 0) goto LAB_14046161a;
        }
      }
      else {
LAB_14046161a:
        local_60 = &DAT_141cf324c;
        local_58 = &DAT_141cf3250;
        local_78 = &local_60;
        do {
          local_1b8 = (longlong *)PTR_DAT_1434e8828;
          local_158 = (longlong ****)PTR_DAT_1434e8820;
          local_1c0 = (longlong *)*local_78;
          if (local_res20[2] == (ulonglong ***)0x7fffffffffffffff) {
                    // WARNING: Subroutine does not return
            FUN_1400e7ad0();
          }
          ppppuVar10 = local_res20;
          if ((ulonglong ***)0xf < local_res20[3]) {
            ppppuVar10 = (ulonglong ****)*local_res20;
          }
          FUN_140434dc0(&local_1b0,(ulonglong)ppppuVar26 & 0xff,local_res20,ppppuVar10,
                        (size_t)local_res20[2],&DAT_1419069d8,1);
          plVar27 = local_1c0;
          local_80 = 0xffffffffffffffff;
          do {
            local_80 = local_80 + 1;
          } while (*(char *)((longlong)local_1c0 + local_80) != '\0');
          if (uStack_198 - local_1a0 < local_80) {
            pppppppuVar13 =
                 (undefined8 *******)
                 FUN_140305a70(&local_1b0,local_80,(ulonglong)ppppuVar26 & 0xff,local_1c0,local_80);
          }
          else {
            pppppppuVar13 = &local_1b0;
            if (0xf < uStack_198) {
              pppppppuVar13 = local_1b0;
            }
            local_1c0 = (longlong *)((longlong)pppppppuVar13 + local_1a0);
            local_1a0 = local_80 + local_1a0;
            memmove(local_1c0,plVar27,local_80);
            *(undefined1 *)((longlong)local_1c0 + local_80) = 0;
            pppppppuVar13 = &local_1b0;
          }
          local_f8 = (undefined8 *******)0x0;
          ppppppuStack_f0 = (undefined8 ******)0x0;
          local_e8 = (undefined8 ******)0x0;
          ppppppuStack_e0 = (undefined8 ******)0x0;
          local_f8 = (undefined8 *******)*pppppppuVar13;
          ppppppuStack_f0 = pppppppuVar13[1];
          local_e8 = pppppppuVar13[2];
          ppppppuStack_e0 = pppppppuVar13[3];
          pppppppuVar13[2] = (undefined8 ******)0x0;
          pppppppuVar13[3] = (undefined8 ******)0xf;
          *(undefined1 *)pppppppuVar13 = 0;
          ppppppuVar6 = local_e8;
          if (ppppppuStack_e0 == local_e8) {
            pppppppuVar13 =
                 (undefined8 *******)
                 FUN_140305a70(&local_f8,1,(ulonglong)ppppuVar26 & 0xff,&DAT_1419069d8,1);
          }
          else {
            local_e8 = (undefined8 ******)((longlong)local_e8 + 1);
            pppppppuVar13 = &local_f8;
            if ((undefined8 ******)0xf < ppppppuStack_e0) {
              pppppppuVar13 = local_f8;
            }
            *(undefined2 *)((longlong)pppppppuVar13 + (longlong)ppppppuVar6) = 0x2f;
            pppppppuVar13 = &local_f8;
          }
          pppplVar18 = local_158;
          local_190 = (undefined8 *******)0x0;
          ppppppuStack_188 = (undefined8 ******)0x0;
          local_180 = (undefined8 ******)0x0;
          ppppppuStack_178 = (undefined8 ******)0x0;
          local_190 = (undefined8 *******)*pppppppuVar13;
          ppppppuStack_188 = pppppppuVar13[1];
          local_180 = pppppppuVar13[2];
          ppppppuStack_178 = pppppppuVar13[3];
          pppppppuVar13[2] = (undefined8 ******)0x0;
          pppppppuVar13[3] = (undefined8 ******)0xf;
          *(undefined1 *)pppppppuVar13 = 0;
          local_80 = 0xffffffffffffffff;
          do {
            local_80 = local_80 + 1;
          } while (*(char *)((longlong)local_158 + local_80) != '\0');
          if ((ulonglong)((longlong)ppppppuStack_178 - (longlong)local_180) < local_80) {
            pppppppuVar13 =
                 (undefined8 *******)
                 FUN_140305a70(&local_190,local_80,(ulonglong)ppppuVar26 & 0xff,local_158,local_80);
          }
          else {
            pppppppuVar13 = &local_190;
            if ((undefined8 ******)0xf < ppppppuStack_178) {
              pppppppuVar13 = local_190;
            }
            local_158 = (longlong ****)((longlong)pppppppuVar13 + (longlong)local_180);
            local_180 = (undefined8 ******)((longlong)local_180 + local_80);
            memmove(local_158,pppplVar18,local_80);
            *(undefined1 *)((longlong)local_158 + local_80) = 0;
            pppppppuVar13 = &local_190;
          }
          local_118 = (longlong *******)0x0;
          ppppppuStack_110 = (undefined8 ******)0x0;
          local_108 = (undefined8 ******)0x0;
          ppppppuStack_100 = (undefined8 ******)0x0;
          local_118 = (longlong *******)*pppppppuVar13;
          ppppppuStack_110 = pppppppuVar13[1];
          local_108 = pppppppuVar13[2];
          ppppppuStack_100 = pppppppuVar13[3];
          pppppppuVar13[2] = (undefined8 ******)0x0;
          pppppppuVar13[3] = (undefined8 ******)0xf;
          *(undefined1 *)pppppppuVar13 = 0;
          ppppppuVar6 = local_108;
          if (ppppppuStack_100 == local_108) {
            ppppppplVar11 =
                 (longlong *******)
                 FUN_140305a70(&local_118,1,(ulonglong)ppppuVar26 & 0xff,&DAT_1419069d8,1);
          }
          else {
            local_108 = (undefined8 ******)((longlong)local_108 + 1);
            ppppppplVar11 = (longlong *******)&local_118;
            if ((undefined8 ******)0xf < ppppppuStack_100) {
              ppppppplVar11 = local_118;
            }
            *(undefined2 *)((longlong)ppppppplVar11 + (longlong)ppppppuVar6) = 0x2f;
            ppppppplVar11 = (longlong *******)&local_118;
          }
          plVar27 = local_1b8;
          local_138 = (undefined8 *******)0x0;
          pppppplStack_130 = (longlong ******)0x0;
          local_128 = (longlong ******)0x0;
          pppppplStack_120 = (longlong ******)0x0;
          local_138 = (undefined8 *******)*ppppppplVar11;
          pppppplStack_130 = ppppppplVar11[1];
          local_128 = ppppppplVar11[2];
          pppppplStack_120 = ppppppplVar11[3];
          ppppppplVar11[2] = (longlong ******)0x0;
          ppppppplVar11[3] = (longlong ******)0xf;
          *(undefined1 *)ppppppplVar11 = 0;
          uVar12 = 0xffffffffffffffff;
          do {
            uVar12 = uVar12 + 1;
          } while (*(char *)((longlong)local_1b8 + uVar12) != '\0');
          local_1b8 = (longlong *)uVar12;
          if ((ulonglong)((longlong)pppppplStack_120 - (longlong)local_128) < uVar12) {
            pppppppuVar13 =
                 (undefined8 *******)
                 FUN_140305a70(&local_138,uVar12,(ulonglong)ppppuVar26 & 0xff,plVar27,uVar12);
          }
          else {
            pppppppuVar13 = &local_138;
            if ((longlong ******)0xf < pppppplStack_120) {
              pppppppuVar13 = local_138;
            }
            local_158 = (longlong ****)((longlong)pppppppuVar13 + (longlong)local_128);
            local_128 = (longlong ******)((longlong)local_128 + uVar12);
            memmove(local_158,plVar27,uVar12);
            *(undefined1 *)((longlong)local_158 + (longlong)local_1b8) = 0;
            pppppppuVar13 = &local_138;
          }
          local_a0 = (undefined8 *******)0x0;
          ppppppuStack_98 = (undefined8 ******)0x0;
          local_90 = (undefined8 ******)0x0;
          ppppppuStack_88 = (undefined8 ******)0x0;
          local_a0 = (undefined8 *******)*pppppppuVar13;
          ppppppuStack_98 = pppppppuVar13[1];
          local_90 = pppppppuVar13[2];
          ppppppuStack_88 = pppppppuVar13[3];
          pppppppuVar13[2] = (undefined8 ******)0x0;
          pppppppuVar13[3] = (undefined8 ******)0xf;
          *(undefined1 *)pppppppuVar13 = 0;
          ppppppuVar6 = local_90;
          if (ppppppuStack_88 == local_90) {
            pppppppuVar13 =
                 (undefined8 *******)
                 FUN_140305a70(&local_a0,1,(ulonglong)ppppuVar26 & 0xff,&DAT_1419069d8,1);
          }
          else {
            local_90 = (undefined8 ******)((longlong)local_90 + 1);
            pppppppuVar13 = &local_a0;
            if ((undefined8 ******)0xf < ppppppuStack_88) {
              pppppppuVar13 = local_a0;
            }
            *(undefined2 *)((longlong)pppppppuVar13 + (longlong)ppppppuVar6) = 0x2f;
            pppppppuVar13 = &local_a0;
          }
          local_d8 = (undefined8 *******)0x0;
          ppppppuStack_d0 = (undefined8 ******)0x0;
          local_c8 = (undefined8 ******)0x0;
          ppppppuStack_c0 = (undefined8 ******)0x0;
          local_d8 = (undefined8 *******)*pppppppuVar13;
          ppppppuStack_d0 = pppppppuVar13[1];
          local_c8 = pppppppuVar13[2];
          ppppppuStack_c0 = pppppppuVar13[3];
          pppppppuVar13[2] = (undefined8 ******)0x0;
          pppppppuVar13[3] = (undefined8 ******)0xf;
          *(undefined1 *)pppppppuVar13 = 0;
          if ((undefined8 ******)0xf < ppppppuStack_88) {
            pppppppuVar13 = local_a0;
            if ((0xfff < (longlong)ppppppuStack_88 + 1U) &&
               (pppppppuVar13 = (undefined8 *******)local_a0[-1],
               0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pppppppuVar13);
          }
          local_90 = (undefined8 ******)0x0;
          ppppppuStack_88 = (undefined8 ******)0xf;
          local_a0 = (undefined8 *******)((ulonglong)local_a0 & 0xffffffffffffff00);
          if ((longlong ******)0xf < pppppplStack_120) {
            FUN_1400f47c0(&local_138,local_138,(longlong)pppppplStack_120);
          }
          local_128 = (longlong ******)0x0;
          pppppplStack_120 = (longlong ******)0xf;
          local_138 = (undefined8 *******)((ulonglong)local_138 & 0xffffffffffffff00);
          if ((undefined8 ******)0xf < ppppppuStack_100) {
            FUN_1400f47c0(&local_118,local_118,(longlong)ppppppuStack_100);
          }
          local_108 = (undefined8 ******)0x0;
          ppppppuStack_100 = (undefined8 ******)0xf;
          local_118 = (longlong *******)((ulonglong)local_118 & 0xffffffffffffff00);
          if ((undefined8 ******)0xf < ppppppuStack_178) {
            pppppppuVar13 = local_190;
            if ((0xfff < (longlong)ppppppuStack_178 + 1U) &&
               (pppppppuVar13 = (undefined8 *******)local_190[-1],
               0x1f < (ulonglong)((longlong)local_190 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pppppppuVar13);
          }
          local_180 = (undefined8 ******)0x0;
          ppppppuStack_178 = (undefined8 ******)0xf;
          local_190 = (undefined8 *******)((ulonglong)local_190 & 0xffffffffffffff00);
          if ((undefined8 ******)0xf < ppppppuStack_e0) {
            FUN_1400f47c0(&local_f8,local_f8,(longlong)ppppppuStack_e0);
          }
          local_e8 = (undefined8 ******)0x0;
          ppppppuStack_e0 = (undefined8 ******)0xf;
          local_f8 = (undefined8 *******)((ulonglong)local_f8 & 0xffffffffffffff00);
          if (0xf < uStack_198) {
            FUN_1400f47c0(&local_1b0,local_1b0,uStack_198);
          }
          local_1a0 = 0;
          uStack_198 = 0xf;
          local_1b0 = (undefined8 *******)((ulonglong)local_1b0 & 0xffffffffffffff00);
          FUN_14041a3c0(*(longlong **)(param_1 + 8),(longlong *)&local_170);
          local_1c0 = local_170;
          local_1b8 = local_168;
          if (local_170 != local_168) goto LAB_140461d59;
          if (local_170 != (longlong *)0x0) {
            FUN_140313b00(&local_170,local_170,local_160 - (longlong)local_170 >> 5);
            local_170 = (longlong *)0x0;
            local_168 = (longlong *)0x0;
            local_160 = 0;
          }
          if ((undefined8 ******)0xf < ppppppuStack_c0) {
            FUN_1400f47c0(&local_d8,local_d8,(longlong)ppppppuStack_c0);
          }
          local_78 = local_78 + 1;
        } while (local_78 != local_50);
      }
      local_res18 = local_res18 + 8;
      local_res20 = local_res20 + 8;
      ppppuVar10 = ppppuStack_b0;
    } while (local_res18 != local_70);
  }
  local_res18 = local_b8;
  if (local_b8 != (ulonglong ****)0x0) {
    for (; local_res18 != ppppuVar10; local_res18 = local_res18 + 8) {
      FUN_1400f48a0((longlong *)(local_res18 + 4));
      FUN_1400f48a0((longlong *)local_res18);
    }
    ppppuVar26 = local_b8;
    if ((0xfff < (local_a8 - (longlong)local_b8 & 0xffffffffffffffc0U)) &&
       (ppppuVar26 = (ulonglong ****)local_b8[-1],
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)ppppuVar26)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar26);
  }
  lVar20 = FUN_1400e1f80();
  puVar21 = FUN_140565240(lVar20,&local_res18,2,
                          "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                          ,0x1b6);
  QTextStream::operator<<((QTextStream *)*puVar21,"Failed loading gatekeeper key files");
  if (local_res18 != (ulonglong ****)0x0) {
    (*(code *)**local_res18)(local_res18,1);
  }
  FUN_14045ec30(param_2);
  FUN_1403386c0(&local_1d0,&local_1d0,(longlong *)local_1d0[1]);
  plVar27 = (longlong *)0x60;
  thunk_FUN_140e3676c(local_1d0);
  return plVar27;
  while (local_1c0 = local_1c0 + 4, local_1c0 != local_1b8) {
LAB_140461d59:
    ppppppuVar6 = local_c8;
    local_res18 = *(ulonglong *****)(param_1 + 8);
    uVar12 = local_1c0[2];
    uVar30 = 0x7fffffffffffffff;
    if (0x7fffffffffffffffU - (longlong)local_c8 < uVar12) {
                    // WARNING: Subroutine does not return
      FUN_1400e7ad0();
    }
    pppppppuVar13 = &local_d8;
    if ((undefined8 ******)0xf < ppppppuStack_c0) {
      pppppppuVar13 = local_d8;
    }
    plVar27 = local_1c0;
    if (0xf < (ulonglong)local_1c0[3]) {
      plVar27 = (longlong *)*local_1c0;
    }
    local_1b0 = (undefined8 *******)0x0;
    uStack_1a8 = 0;
    local_1a0 = 0;
    uStack_198 = 0;
    uVar2 = uVar12 + (longlong)local_c8;
    uVar28 = 0xf;
    _Dst = &local_1b0;
    pppppppuVar7 = local_1b0;
    if (0xf < uVar2) {
      uVar28 = uVar2 | 0xf;
      if (uVar28 < 0x8000000000000000) {
        if (uVar28 < 0x16) {
          uVar28 = 0x16;
        }
        puVar1 = (undefined1 *)(uVar28 + 1);
        _Dst = (undefined8 *******)0x0;
        pppppppuVar7 = (undefined8 *******)0x0;
        if (puVar1 != (undefined1 *)0x0) {
          if ((undefined1 *)0xfff < puVar1) {
            puVar14 = (undefined1 *)(uVar28 + 0x28);
            if (puVar14 <= puVar1) {
                    // WARNING: Subroutine does not return
              FUN_1400eab20();
            }
            goto LAB_140461e19;
          }
          _Dst = (undefined8 *******)FUN_140e361a4((size_t)puVar1);
          pppppppuVar7 = _Dst;
        }
      }
      else {
        uVar28 = 0x7fffffffffffffff;
        puVar14 = &DAT_8000000000000027;
LAB_140461e19:
        ppppppuVar15 = (undefined8 ******)FUN_140e361a4((size_t)puVar14);
        if (ppppppuVar15 == (undefined8 ******)0x0) goto LAB_1404621a3;
        _Dst = (undefined8 *******)((longlong)ppppppuVar15 + 0x27U & 0xffffffffffffffe0);
        _Dst[-1] = ppppppuVar15;
        pppppppuVar7 = _Dst;
      }
    }
    local_1b0 = pppppppuVar7;
    local_1a0 = uVar2;
    uStack_198 = uVar28;
    memcpy(_Dst,pppppppuVar13,(size_t)ppppppuVar6);
    memcpy((void *)((longlong)_Dst + (longlong)ppppppuVar6),plVar27,uVar12);
    *(undefined1 *)((longlong)_Dst + uVar2) = 0;
    pppplVar16 = (longlong ****)FUN_14041bb10((longlong *)local_res18,&local_190,&local_1b0,uVar30);
    plVar27 = local_1c0;
    local_res18 = (ulonglong ****)local_1d0;
    local_158 = (longlong ****)local_1d0[1];
    uStack_150 = uStack_150 & 0xffffffff00000000;
    pppplVar18 = local_1d0;
    if (*(char *)((longlong)local_158 + 0x19) == '\0') {
      ppplVar3 = (longlong ***)local_1c0[2];
      uVar12 = local_1c0[3];
      pppplVar29 = local_158;
      do {
        pppplVar23 = pppplVar29 + 4;
        plVar17 = plVar27;
        if (0xf < uVar12) {
          plVar17 = (longlong *)*plVar27;
        }
        ppplVar24 = pppplVar29[6];
        if ((longlong ***)0xf < pppplVar29[7]) {
          pppplVar23 = (longlong ****)*pppplVar23;
        }
        _Size = ppplVar24;
        if (ppplVar3 < ppplVar24) {
          _Size = ppplVar3;
        }
        local_158 = pppplVar29;
        iVar22 = memcmp(pppplVar23,plVar17,(size_t)_Size);
        if (iVar22 == 0) {
          if (ppplVar24 < ppplVar3) {
            cVar8 = -1;
            goto LAB_140461f08;
          }
          if (ppplVar3 < ppplVar24) goto LAB_140461f06;
LAB_140461f19:
          uStack_150 = CONCAT44(uStack_150._4_4_,1);
          pppplVar23 = (longlong ****)*pppplVar29;
          pppplVar18 = pppplVar29;
        }
        else {
          if (iVar22 < 0) {
            cVar8 = -1;
          }
          else {
LAB_140461f06:
            cVar8 = '\x01';
          }
LAB_140461f08:
          if (-1 < cVar8) goto LAB_140461f19;
          uStack_150 = (ulonglong)uStack_150._4_4_ << 0x20;
          pppplVar23 = (longlong ****)pppplVar29[2];
        }
        pppplVar29 = pppplVar23;
      } while (*(char *)((longlong)pppplVar23 + 0x19) == '\0');
    }
    ppppuVar26 = local_res18;
    if ((*(char *)((longlong)pppplVar18 + 0x19) != '\0') ||
       (uVar9 = FUN_140439ee0(&local_1d0,plVar27,pppplVar18 + 4), (char)uVar9 != '\0')) {
      if (local_1c8 == 0x2aaaaaaaaaaaaaa) {
                    // WARNING: Subroutine does not return
        FUN_14010ca90();
      }
      local_70 = (ulonglong ****)&local_1d0;
      local_68 = (longlong *)0x0;
      plVar17 = (longlong *)FUN_140e361a4(0x60);
      local_68 = plVar17;
      FUN_140293c50(plVar17 + 4,plVar27);
      plVar17[8] = 0;
      plVar17[9] = 0;
      plVar17[10] = 0;
      plVar17[0xb] = 0xf;
      *(undefined1 *)(plVar17 + 8) = 0;
      *plVar17 = (longlong)ppppuVar26;
      plVar17[1] = (longlong)ppppuVar26;
      plVar17[2] = (longlong)ppppuVar26;
      *(undefined2 *)(plVar17 + 3) = 0;
      local_68 = (longlong *)0x0;
      pppplVar18 = (longlong ****)
                   FUN_140458c90((longlong *)&local_1d0,(longlong *)&local_158,plVar17);
    }
    pppplVar29 = pppplVar18 + 8;
    if (pppplVar29 != pppplVar16) {
      if ((longlong ***)0xf < pppplVar18[0xb]) {
        ppplVar3 = *pppplVar29;
        ppplVar24 = ppplVar3;
        if ((0xfff < (longlong)pppplVar18[0xb] + 1U) &&
           (ppplVar24 = (longlong ***)ppplVar3[-1],
           0x1f < (ulonglong)((longlong)ppplVar3 + (-8 - (longlong)ppplVar24)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppplVar24);
      }
      pppplVar18[10] = (longlong ***)0x0;
      pppplVar18[0xb] = (longlong ***)0xf;
      *(undefined1 *)pppplVar29 = 0;
      ppplVar3 = pppplVar16[1];
      *pppplVar29 = *pppplVar16;
      pppplVar18[9] = ppplVar3;
      ppplVar3 = pppplVar16[3];
      pppplVar18[10] = pppplVar16[2];
      pppplVar18[0xb] = ppplVar3;
      pppplVar16[2] = (longlong ***)0x0;
      pppplVar16[3] = (longlong ***)0xf;
      *(undefined1 *)pppplVar16 = 0;
    }
    if (0xf < ppppppuStack_178) {
      pppppppuVar13 = local_190;
      if ((0xfff < (longlong)ppppppuStack_178 + 1U) &&
         (pppppppuVar13 = (undefined8 *******)local_190[-1],
         0x1f < (ulonglong)((longlong)local_190 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar13);
    }
    local_180 = (undefined8 ******)0x0;
    ppppppuStack_178 = (undefined8 ******)0xf;
    local_190 = (undefined8 *******)((ulonglong)local_190 & 0xffffffffffffff00);
    if (0xf < uStack_198) {
      pppppppuVar13 = local_1b0;
      if ((0xfff < uStack_198 + 1) &&
         (pppppppuVar13 = (undefined8 *******)local_1b0[-1],
         0x1f < (ulonglong)((longlong)local_1b0 + (-8 - (longlong)pppppppuVar13)))) {
LAB_1404621a3:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pppppppuVar13);
    }
  }
  *param_2 = 0;
  param_2[1] = 0;
  pppuVar19 = (ulonglong ***)FUN_140e361a4(0x60);
  *pppuVar19 = (ulonglong **)pppuVar19;
  pppuVar19[1] = (ulonglong **)pppuVar19;
  pppuVar19[2] = (ulonglong **)pppuVar19;
  *(undefined2 *)(pppuVar19 + 3) = 0x101;
  *param_2 = (longlong)local_1d0;
  lVar20 = param_2[1];
  param_2[1] = local_1c8;
  local_1d0 = (longlong ****)pppuVar19;
  local_1c8 = lVar20;
  if (local_170 != (longlong *)0x0) {
    FUN_14030de00(local_170,local_168);
    plVar27 = local_170;
    if ((0xfff < (local_160 - (longlong)local_170 & 0xffffffffffffffe0U)) &&
       (plVar27 = (longlong *)local_170[-1],
       0x1f < (ulonglong)((longlong)local_170 + (-8 - (longlong)plVar27)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar27);
    local_170 = (longlong *)0x0;
    local_168 = (longlong *)0x0;
    local_160 = 0;
  }
  if ((undefined8 ******)0xf < ppppppuStack_c0) {
    pppppppuVar13 = local_d8;
    if ((0xfff < (longlong)ppppppuStack_c0 + 1U) &&
       (pppppppuVar13 = (undefined8 *******)local_d8[-1],
       0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pppppppuVar13)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppuVar13);
  }
  local_c8 = (undefined8 ******)0x0;
  ppppppuStack_c0 = (undefined8 ******)0xf;
  local_d8 = (undefined8 *******)((ulonglong)local_d8 & 0xffffffffffffff00);
  if (local_b8 != (ulonglong ****)0x0) {
    if (local_b8 != ppppuStack_b0) {
      ppppuVar26 = local_b8 + 7;
      do {
        if ((ulonglong ***)0xf < *ppppuVar26) {
          pppuVar19 = ppppuVar26[-3];
          pppuVar25 = pppuVar19;
          if ((0xfff < (longlong)*ppppuVar26 + 1U) &&
             (pppuVar25 = (ulonglong ***)pppuVar19[-1],
             0x1f < (ulonglong)((longlong)pppuVar19 + (-8 - (longlong)pppuVar25))))
          goto LAB_1404622f8;
          thunk_FUN_140e3676c(pppuVar25);
        }
        ppppuVar26[-1] = (ulonglong ***)0x0;
        *ppppuVar26 = (ulonglong ***)0xf;
        *(undefined1 *)(ppppuVar26 + -3) = 0;
        if ((ulonglong ***)0xf < ppppuVar26[-4]) {
          pppuVar19 = ppppuVar26[-7];
          pppuVar25 = pppuVar19;
          if ((0xfff < (longlong)ppppuVar26[-4] + 1U) &&
             (pppuVar25 = (ulonglong ***)pppuVar19[-1],
             0x1f < (ulonglong)((longlong)pppuVar19 + (-8 - (longlong)pppuVar25))))
          goto LAB_1404622f8;
          thunk_FUN_140e3676c(pppuVar25);
        }
        ppppuVar26[-5] = (ulonglong ***)0x0;
        ppppuVar26[-4] = (ulonglong ***)0xf;
        *(undefined1 *)(ppppuVar26 + -7) = 0;
        ppppuVar10 = ppppuVar26 + 1;
        ppppuVar26 = ppppuVar26 + 8;
      } while (ppppuVar10 != ppppuStack_b0);
    }
    ppppuVar26 = local_b8;
    if ((0xfff < (local_a8 - (longlong)local_b8 & 0xffffffffffffffc0U)) &&
       (ppppuVar26 = (ulonglong ****)local_b8[-1],
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)ppppuVar26)))) {
LAB_1404622f8:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar26);
    local_b8 = (ulonglong ****)0x0;
    ppppuStack_b0 = (ulonglong ****)0x0;
    local_a8 = 0;
  }
  cVar8 = *(char *)((longlong)local_1d0[1] + 0x19);
  ppuVar5 = (ulonglong **)local_1d0[1];
  while (cVar8 == '\0') {
    FUN_1403386c0(&local_1d0,&local_1d0,(longlong *)ppuVar5[2]);
    ppuVar4 = (ulonglong **)*ppuVar5;
    FUN_140339490((longlong *)(ppuVar5 + 4));
    thunk_FUN_140e3676c(ppuVar5);
    ppuVar5 = ppuVar4;
    cVar8 = *(char *)((longlong)ppuVar4 + 0x19);
  }
  plVar27 = (longlong *)0x60;
  thunk_FUN_140e3676c(local_1d0);
  return plVar27;
}

/* [VA: 0x140462440 | MOBILeditForensic.exe.c:727704] */
QByteArray *
FUN_140462440(undefined8 param_1,QByteArray *param_2,QByteArray *param_3,QByteArray *param_4)

{
  ulonglong uVar1;
  void *pvVar2;
  undefined *puVar3;
  longlong *plVar4;
  longlong *plVar5;
  int *piVar6;
  longlong lVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  void *pvVar10;
  QByteArray *pQVar11;
  void *local_e8;
  void *local_e0;
  longlong lStack_d8;
  longlong local_d0;
  byte local_c8;
  undefined8 *local_c0;
  void *local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  ulonglong uStack_a0;
  void *local_98 [3];
  ulonglong local_80;
  undefined1 local_78;
  undefined7 uStack_77;
  undefined8 local_68;
  ulonglong uStack_60;
  void *local_58;
  longlong lStack_50;
  longlong local_48;
  ulonglong uStack_40;
  
  puVar3 = PTR_s_4B65796D6173746572204B534B00_1434e8818;
  uStack_b0 = 0;
  local_a8 = 0;
  uStack_a0 = 0xf;
  local_b8 = (void *)0x0;
  plVar4 = FUN_14041d340((longlong *)&local_78,(longlong *)&local_b8,
                         PTR_s_8177F79ED57B394E965F20F6F211F46B_1434e8810);
  uVar1 = plVar4[2];
  if (plVar4[3] == uVar1) {
    plVar4 = FUN_140305a70(plVar4,1,(ulonglong)local_c8,&DAT_1419069d8,1);
  }
  else {
    plVar4[2] = uVar1 + 1;
    plVar5 = plVar4;
    if (0xf < (ulonglong)plVar4[3]) {
      plVar5 = (longlong *)*plVar4;
    }
    *(undefined2 *)((longlong)plVar5 + uVar1) = 0x2f;
  }
  local_58 = (void *)*plVar4;
  lStack_50 = plVar4[1];
  local_48 = plVar4[2];
  uStack_40 = plVar4[3];
  plVar4[2] = 0;
  plVar4[3] = 0xf;
  *(undefined1 *)plVar4 = 0;
  FUN_14041d340((longlong *)local_98,(longlong *)&local_58,puVar3);
  if (0xf < uStack_40) {
    pvVar10 = local_58;
    if ((0xfff < uStack_40 + 1) &&
       (pvVar10 = *(void **)((longlong)local_58 + -8),
       0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  local_48 = 0;
  uStack_40 = 0xf;
  local_58 = (void *)((ulonglong)local_58 & 0xffffffffffffff00);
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
  if (0xf < uStack_a0) {
    pvVar10 = local_b8;
    if ((0xfff < uStack_a0 + 1) &&
       (pvVar10 = *(void **)((longlong)local_b8 + -8),
       0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  local_a8 = 0;
  uStack_a0 = 0xf;
  local_b8 = (void *)((ulonglong)local_b8 & 0xffffffffffffff00);
  FUN_14048aa00((longlong *)&local_e8,param_4);
  piVar6 = (int *)FUN_14048b7b0((longlong *)&local_e8,local_98);
  if (piVar6 == (int *)0x0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_c0,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                           ,0x186);
    QTextStream::operator<<((QTextStream *)*puVar8,"Failed finding Keymaster KSK file");
    if (local_c0 != (undefined8 *)0x0) {
      (**(code **)*local_c0)(local_c0,1);
    }
    QByteArray::QByteArray(param_2);
    if (local_e8 != (void *)0x0) {
      if (local_e8 != local_e0) {
        pQVar11 = (QByteArray *)((longlong)local_e8 + 0x100);
        pvVar10 = local_e8;
        do {
          QByteArray::~QByteArray(pQVar11);
          pvVar10 = (void *)((longlong)pvVar10 + 0x108);
          pQVar11 = pQVar11 + 0x108;
        } while (pvVar10 != local_e0);
      }
LAB_1404626c7:
      pvVar10 = local_e8;
      if ((0xfff < (ulonglong)(((lStack_d8 - (longlong)local_e8) / 0x108) * 0x108)) &&
         (pvVar10 = *(void **)((longlong)local_e8 + -8),
         0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar10)))) {
LAB_140462b0b:
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
      local_e8 = (void *)0x0;
      local_e0 = (void *)0x0;
      lStack_d8 = 0;
    }
LAB_14046272b:
    if (local_80 < 0x10) {
      return param_2;
    }
    if (local_80 + 1 < 0x1000) goto LAB_140462761;
    lVar7 = (longlong)local_98[0] - (longlong)*(void **)((longlong)local_98[0] + -8);
    local_98[0] = *(void **)((longlong)local_98[0] + -8);
  }
  else {
    puVar8 = (undefined8 *)QByteArray::toStdString(param_3);
    FUN_14048ab20(piVar6,(undefined8 *)&local_78,puVar8);
    QByteArray::fromStdString((basic_string<> *)&local_d0);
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
    if (0xf < uStack_a0) {
      pvVar10 = local_b8;
      if ((0xfff < uStack_a0 + 1) &&
         (pvVar10 = *(void **)((longlong)local_b8 + -8),
         0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8 = (void *)((ulonglong)local_b8 & 0xffffffffffffff00);
    if (*(int *)(local_d0 + 4) == 0) {
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_c0,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                             ,0x18c);
      QTextStream::operator<<((QTextStream *)*puVar8,"Keymaster KSK file is empty");
      if (local_c0 != (undefined8 *)0x0) {
        (**(code **)*local_c0)(local_c0,1);
      }
      QByteArray::QByteArray(param_2);
      QByteArray::~QByteArray((QByteArray *)&local_d0);
      if (local_e8 != (void *)0x0) {
        if (local_e8 != local_e0) {
          pQVar11 = (QByteArray *)((longlong)local_e8 + 0x100);
          pvVar10 = local_e8;
          do {
            QByteArray::~QByteArray(pQVar11);
            pvVar10 = (void *)((longlong)pvVar10 + 0x108);
            pQVar11 = pQVar11 + 0x108;
          } while (pvVar10 != local_e0);
        }
        goto LAB_1404626c7;
      }
      goto LAB_14046272b;
    }
    uVar9 = FUN_14045f5a0((QByteArray *)&local_d0);
    if ((char)uVar9 == '\0') {
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_c0,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                             ,0x191);
      QTextStream::operator<<
                ((QTextStream *)*puVar8,"Keymaster KSK failed getting FSS file content");
      if (local_c0 != (undefined8 *)0x0) {
        (**(code **)*local_c0)(local_c0,1);
      }
      QByteArray::QByteArray(param_2);
      QByteArray::~QByteArray((QByteArray *)&local_d0);
      if (local_e8 != (void *)0x0) {
        if (local_e8 != local_e0) {
          pQVar11 = (QByteArray *)((longlong)local_e8 + 0x100);
          pvVar10 = local_e8;
          do {
            QByteArray::~QByteArray(pQVar11);
            pvVar10 = (void *)((longlong)pvVar10 + 0x108);
            pQVar11 = pQVar11 + 0x108;
          } while (pvVar10 != local_e0);
        }
        goto LAB_1404626c7;
      }
      goto LAB_14046272b;
    }
    if (*(int *)(local_d0 + 4) != 0x20) {
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_c0,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                             ,0x196);
      QTextStream::operator<<((QTextStream *)*puVar8,"Invalid KSK length");
      if (local_c0 != (undefined8 *)0x0) {
        (**(code **)*local_c0)(local_c0,1);
      }
      QByteArray::QByteArray(param_2);
      QByteArray::~QByteArray((QByteArray *)&local_d0);
      if (local_e8 != (void *)0x0) {
        if (local_e8 != local_e0) {
          pQVar11 = (QByteArray *)((longlong)local_e8 + 0x100);
          pvVar10 = local_e8;
          do {
            QByteArray::~QByteArray(pQVar11);
            pvVar10 = (void *)((longlong)pvVar10 + 0x108);
            pQVar11 = pQVar11 + 0x108;
          } while (pvVar10 != local_e0);
        }
        goto LAB_1404626c7;
      }
      goto LAB_14046272b;
    }
    QByteArray::QByteArray(param_2,(QByteArray *)&local_d0);
    QByteArray::~QByteArray((QByteArray *)&local_d0);
    if (local_e8 != (void *)0x0) {
      if (local_e8 != local_e0) {
        pQVar11 = (QByteArray *)((longlong)local_e8 + 0x100);
        pvVar10 = local_e8;
        do {
          QByteArray::~QByteArray(pQVar11);
          pvVar10 = (void *)((longlong)pvVar10 + 0x108);
          pQVar11 = pQVar11 + 0x108;
        } while (pvVar10 != local_e0);
      }
      pvVar10 = local_e8;
      if ((0xfff < (ulonglong)(((lStack_d8 - (longlong)local_e8) / 0x108) * 0x108)) &&
         (pvVar10 = *(void **)((longlong)local_e8 + -8),
         0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)pvVar10)))) goto LAB_140462b0b;
      thunk_FUN_140e3676c(pvVar10);
      local_e8 = (void *)0x0;
      local_e0 = (void *)0x0;
      lStack_d8 = 0;
    }
    if (local_80 < 0x10) {
      return param_2;
    }
    if (local_80 + 1 < 0x1000) goto LAB_140462761;
    lVar7 = (longlong)local_98[0] - (longlong)*(void **)((longlong)local_98[0] + -8);
    local_98[0] = *(void **)((longlong)local_98[0] + -8);
  }
  if (0x1f < lVar7 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_140462761:
  thunk_FUN_140e3676c(local_98[0]);
  return param_2;
}

/* [VA: 0x140462b70 | MOBILeditForensic.exe.c:727998] */
void FUN_140462b70(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  
  plVar1 = (longlong *)param_1[1];
  if (plVar1 != (longlong *)param_1[2]) {
    *plVar1 = 0;
    plVar1[1] = 0;
    plVar1[2] = 0;
    plVar1[3] = 0;
    lVar2 = param_2[1];
    *plVar1 = *param_2;
    plVar1[1] = lVar2;
    lVar2 = param_2[3];
    plVar1[2] = param_2[2];
    plVar1[3] = lVar2;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    param_1[1] = param_1[1] + 0x20;
    return;
  }
  FUN_1403cb970(param_1,plVar1,param_2);
  return;
}

/* [VA: 0x140462bc0 | MOBILeditForensic.exe.c:728028] */
bool FUN_140462bc0(int param_1,undefined8 *param_2,undefined8 *param_3,longlong *param_4,
                  longlong *param_5)

{
  void *pvVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  ulonglong uVar5;
  size_t sVar6;
  undefined8 ****ppppuVar7;
  undefined8 ****ppppuVar8;
  void *pvVar9;
  size_t sVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  undefined8 ****ppppuVar13;
  undefined8 ****ppppuVar14;
  undefined8 ****ppppuVar15;
  bool bVar16;
  byte local_res8;
  undefined8 *local_108;
  undefined8 ***local_100;
  undefined8 uStack_f8;
  undefined8 *local_f0;
  ulonglong uStack_e8;
  undefined8 ***local_e0;
  undefined8 uStack_d8;
  undefined8 *local_d0;
  ulonglong local_c8;
  undefined8 ***local_c0;
  undefined8 uStack_b8;
  undefined8 *local_b0;
  ulonglong uStack_a8;
  undefined8 ***local_a0;
  undefined8 uStack_98;
  undefined8 *local_90;
  ulonglong uStack_88;
  undefined8 ***local_80;
  undefined8 uStack_78;
  undefined8 *local_70;
  ulonglong uStack_68;
  undefined8 local_60 [2];
  undefined8 *local_50;
  ulonglong local_48;
  undefined8 *local_40;
  undefined8 *local_38;
  undefined8 *local_30;
  
  uStack_b8 = 0;
  local_b0 = (undefined8 *)0x0;
  uStack_a8 = 0xf;
  local_c0 = (undefined8 ****)0x0;
  uStack_78 = 0;
  local_70 = (undefined8 *)0x0;
  uStack_68 = 0xf;
  local_80 = (undefined8 ****)0x0;
  uStack_98 = 0;
  local_90 = (undefined8 *)0x0;
  uStack_88 = 0xf;
  local_a0 = (undefined8 ****)0x0;
  if (param_1 == 0) {
    if (0x2b < (ulonglong)param_2[2]) {
      local_100 = (undefined8 ****)0x0;
      uStack_f8 = 0;
      local_f0 = (undefined8 *)0x0;
      uStack_e8 = 0;
      puVar3 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        puVar3 = (undefined8 *)*param_2;
      }
      FUN_1400ff800(&local_100,puVar3,0x10);
      FUN_14030e920(param_4,(longlong *)&local_100);
      if (0xf < uStack_e8) {
        ppppuVar7 = (undefined8 ****)local_100;
        if ((0xfff < uStack_e8 + 1) &&
           (ppppuVar7 = (undefined8 ****)local_100[-1],
           0x1f < (ulonglong)((longlong)local_100 + (-8 - (longlong)ppppuVar7))))
        goto LAB_1404634b8;
        thunk_FUN_140e3676c(ppppuVar7);
      }
      local_100 = (undefined8 ****)0x0;
      uStack_f8 = 0;
      local_f0 = (undefined8 *)0x0;
      uStack_e8 = 0;
      if ((ulonglong)param_2[2] < 0x10) {
LAB_1404635d8:
        uStack_e8 = 0;
        local_f0 = (undefined8 *)0x0;
        uStack_f8 = 0;
        local_100 = (undefined8 ***)0x0;
                    // WARNING: Subroutine does not return
        FUN_140313790();
      }
      uVar5 = param_2[2] - 0x10;
      sVar10 = 0xc;
      if (uVar5 < 0xc) {
        sVar10 = uVar5;
      }
      puVar3 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        puVar3 = (undefined8 *)*param_2;
      }
      FUN_1400ff800(&local_100,puVar3 + 2,sVar10);
      if (0xf < uStack_a8) {
        ppppuVar7 = (undefined8 ****)local_c0;
        if ((0xfff < uStack_a8 + 1) &&
           (ppppuVar7 = (undefined8 ****)local_c0[-1],
           0x1f < (ulonglong)((longlong)local_c0 + (-8 - (longlong)ppppuVar7)))) goto LAB_1404634b8;
        thunk_FUN_140e3676c(ppppuVar7);
      }
      local_c0 = local_100;
      uStack_b8 = uStack_f8;
      local_b0 = local_f0;
      uStack_a8 = uStack_e8;
      local_100 = (undefined8 ****)0x0;
      uStack_f8 = 0;
      local_f0 = (undefined8 *)0x0;
      uStack_e8 = 0;
      if ((ulonglong)param_2[2] < 0x1c) goto LAB_1404635d8;
      uVar5 = param_2[2] - 0x1c;
      sVar10 = 0x10;
      if (uVar5 < 0x10) {
        sVar10 = uVar5;
      }
      puVar3 = param_2;
      if (0xf < (ulonglong)param_2[3]) {
        puVar3 = (undefined8 *)*param_2;
      }
      FUN_1400ff800(&local_100,(void *)((longlong)puVar3 + 0x1c),sVar10);
      if (0xf < uStack_68) {
        ppppuVar7 = (undefined8 ****)local_80;
        if ((0xfff < uStack_68 + 1) &&
           (ppppuVar7 = (undefined8 ****)local_80[-1],
           0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)ppppuVar7)))) goto LAB_1404634b8;
        thunk_FUN_140e3676c(ppppuVar7);
      }
      local_80 = local_100;
      uStack_78 = uStack_f8;
      local_70 = local_f0;
      uStack_68 = uStack_e8;
      local_100 = (undefined8 ****)0x0;
      uStack_f8 = 0;
      local_f0 = (undefined8 *)0x0;
      uStack_e8 = 0;
      if ((ulonglong)param_2[2] < 0x2c) goto LAB_1404635d8;
      sVar6 = param_2[2] - 0x2c;
      sVar10 = 0xffffffffffffffff;
      if (sVar6 != 0xffffffffffffffff) {
        sVar10 = sVar6;
      }
      if (0xf < (ulonglong)param_2[3]) {
        param_2 = (undefined8 *)*param_2;
      }
      FUN_1400ff800(&local_100,(void *)((longlong)param_2 + 0x2c),sVar10);
      local_res8 = 0xf;
LAB_140463118:
      if (0xf < uStack_88) {
        ppppuVar7 = (undefined8 ****)local_a0;
        if ((0xfff < uStack_88 + 1) &&
           (ppppuVar7 = (undefined8 ****)local_a0[-1],
           0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)ppppuVar7)))) goto LAB_1404634b8;
        thunk_FUN_140e3676c(ppppuVar7);
      }
      local_90 = local_f0;
      uStack_88 = uStack_e8;
      local_a0 = local_100;
      uStack_98 = uStack_f8;
      FUN_14048b470(local_60,param_4,param_3);
      if (local_50 == (undefined8 *)0x0) {
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_108,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                               ,0x58);
        QTextStream::operator<<((QTextStream *)*puVar3,"Failed decrypting file fek");
        if (local_108 != (undefined8 *)0x0) {
          (**(code **)*local_108)(local_108,1);
        }
        bVar16 = false;
      }
      else {
        if ((undefined8 *)(0x7fffffffffffffff - param_4[2]) < local_b0) {
                    // WARNING: Subroutine does not return
          FUN_1400e7ad0();
        }
        plVar11 = param_4;
        if (0xf < (ulonglong)param_4[3]) {
          plVar11 = (longlong *)*param_4;
        }
        ppppuVar7 = &local_c0;
        if (0xf < uStack_a8) {
          ppppuVar7 = (undefined8 ****)local_c0;
        }
        FUN_140434dc0(&local_100,0,param_4,plVar11,param_4[2],ppppuVar7,(size_t)local_b0);
        puVar3 = local_90;
        ppppuVar7 = &local_100;
        if (0xf < uStack_e8) {
          ppppuVar7 = (undefined8 ****)local_100;
        }
        local_108 = local_f0;
        ppppuVar14 = &local_80;
        if (0xf < uStack_68) {
          ppppuVar14 = (undefined8 ****)local_80;
        }
        local_40 = local_70;
        ppppuVar15 = &local_c0;
        if (0xf < uStack_a8) {
          ppppuVar15 = (undefined8 ****)local_c0;
        }
        local_38 = local_b0;
        puVar12 = local_60;
        if (0xf < local_48) {
          puVar12 = (undefined8 *)CONCAT71(local_60[0]._1_7_,(undefined1)local_60[0]);
        }
        local_30 = local_50;
        ppppuVar13 = &local_a0;
        if (0xf < uStack_88) {
          ppppuVar13 = (undefined8 ****)local_a0;
        }
        uStack_d8 = 0;
        local_d0 = (undefined8 *)0x0;
        local_c8 = 0xf;
        local_e0 = (undefined8 ****)0x0;
        local_res8 = local_res8 | 0x30;
        if (local_90 == (undefined8 *)0x0) {
          local_d0 = local_90;
                    // WARNING: Ignoring partial resolution of indirect
          local_e0._0_1_ = 0;
        }
        else if (&DAT_0000000f < local_90) {
          FUN_14030e3d0(&local_e0,(ulonglong)local_90,(ulonglong)local_res8,(size_t)local_90,'\0');
        }
        else {
          local_d0 = local_90;
          memset(&local_e0,0,(size_t)local_90);
          *(undefined1 *)((longlong)&local_e0 + (longlong)puVar3) = 0;
        }
        ppppuVar8 = &local_e0;
        if (0xf < local_c8) {
          ppppuVar8 = (undefined8 ****)local_e0;
        }
        puVar3 = (undefined8 *)
                 FUN_1405db0c0(0,ppppuVar13,puVar3,puVar12,local_30,ppppuVar8,local_d0,
                               (longlong)ppppuVar15,(ulonglong)local_38,(longlong)ppppuVar14,
                               (longlong)local_40,(longlong)ppppuVar7,(ulonglong)local_108);
        if (local_d0 < puVar3) {
          uVar5 = (longlong)puVar3 - (longlong)local_d0;
          if (local_c8 - (longlong)local_d0 < uVar5) {
            FUN_14030e3d0(&local_e0,uVar5,(ulonglong)local_res8,uVar5,'\0');
          }
          else {
            ppppuVar7 = &local_e0;
            if (0xf < local_c8) {
              ppppuVar7 = (undefined8 ****)local_e0;
            }
            pvVar9 = (void *)((longlong)ppppuVar7 + (longlong)local_d0);
            local_d0 = puVar3;
            memset(pvVar9,0,uVar5);
            *(undefined1 *)((longlong)pvVar9 + uVar5) = 0;
          }
        }
        else {
          ppppuVar7 = &local_e0;
          if (0xf < local_c8) {
            ppppuVar7 = (undefined8 ****)local_e0;
          }
          local_d0 = puVar3;
          *(undefined1 *)((longlong)ppppuVar7 + (longlong)puVar3) = 0;
        }
        FUN_14030e920(param_5,(longlong *)&local_e0);
        if (0xf < local_c8) {
          ppppuVar7 = (undefined8 ****)local_e0;
          if ((0xfff < local_c8 + 1) &&
             (ppppuVar7 = (undefined8 ****)local_e0[-1],
             0x1f < (ulonglong)((longlong)local_e0 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppuVar7);
        }
        local_d0 = (undefined8 *)0x0;
        local_c8 = 0xf;
        local_e0 = (undefined8 ***)((ulonglong)local_e0 & 0xffffffffffffff00);
        if (0xf < uStack_e8) {
          ppppuVar7 = (undefined8 ****)local_100;
          if ((0xfff < uStack_e8 + 1) &&
             (ppppuVar7 = (undefined8 ****)local_100[-1],
             0x1f < (ulonglong)((longlong)local_100 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppuVar7);
        }
        bVar16 = param_5[2] != 0;
      }
      if (0xf < local_48) {
        pvVar1 = (void *)CONCAT71(local_60[0]._1_7_,(undefined1)local_60[0]);
        pvVar9 = pvVar1;
        if ((0xfff < local_48 + 1) &&
           (pvVar9 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar9)))) {
LAB_1404634b8:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar9);
      }
      local_50 = (undefined8 *)0x0;
      local_48 = 0xf;
      local_60[0]._0_1_ = 0;
      goto LAB_1404634d4;
    }
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_108,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                           ,0x29);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"Invalid meta file size ");
    QTextStream::operator<<(pQVar4,param_2[2]);
    if (local_108 != (undefined8 *)0x0) {
      (**(code **)*local_108)(local_108,1);
    }
  }
  else {
    if (param_1 == 1) {
      if (param_4[2] == 0x10) {
        if (0x1b < (ulonglong)param_2[2]) {
          local_100 = (undefined8 ****)0x0;
          uStack_f8 = 0;
          local_f0 = (undefined8 *)0x0;
          uStack_e8 = 0;
          puVar3 = param_2;
          if (0xf < (ulonglong)param_2[3]) {
            puVar3 = (undefined8 *)*param_2;
          }
          FUN_1400ff800(&local_100,puVar3,0xc);
          if (0xf < uStack_a8) {
            ppppuVar7 = (undefined8 ****)local_c0;
            if ((0xfff < uStack_a8 + 1) &&
               (ppppuVar7 = (undefined8 ****)local_c0[-1],
               0x1f < (ulonglong)((longlong)local_c0 + (-8 - (longlong)ppppuVar7))))
            goto LAB_1404634b8;
            thunk_FUN_140e3676c(ppppuVar7);
          }
          local_c0 = local_100;
          uStack_b8 = uStack_f8;
          local_b0 = local_f0;
          uStack_a8 = uStack_e8;
          local_100 = (undefined8 ****)0x0;
          uStack_f8 = 0;
          local_f0 = (undefined8 *)0x0;
          uStack_e8 = 0;
          if ((ulonglong)param_2[2] < 0xc) goto LAB_1404635d8;
          uVar5 = param_2[2] - 0xc;
          sVar10 = 0x10;
          if (uVar5 < 0x10) {
            sVar10 = uVar5;
          }
          puVar3 = param_2;
          if (0xf < (ulonglong)param_2[3]) {
            puVar3 = (undefined8 *)*param_2;
          }
          FUN_1400ff800(&local_100,(void *)((longlong)puVar3 + 0xc),sVar10);
          if (0xf < uStack_68) {
            ppppuVar7 = (undefined8 ****)local_80;
            if ((0xfff < uStack_68 + 1) &&
               (ppppuVar7 = (undefined8 ****)local_80[-1],
               0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)ppppuVar7))))
            goto LAB_1404634b8;
            thunk_FUN_140e3676c(ppppuVar7);
          }
          local_80 = local_100;
          uStack_78 = uStack_f8;
          local_70 = local_f0;
          uStack_68 = uStack_e8;
          local_100 = (undefined8 ****)0x0;
          uStack_f8 = 0;
          local_f0 = (undefined8 *)0x0;
          uStack_e8 = 0;
          if ((ulonglong)param_2[2] < 0x1c) goto LAB_1404635d8;
          sVar6 = param_2[2] - 0x1c;
          sVar10 = 0xffffffffffffffff;
          if (sVar6 != 0xffffffffffffffff) {
            sVar10 = sVar6;
          }
          if (0xf < (ulonglong)param_2[3]) {
            param_2 = (undefined8 *)*param_2;
          }
          FUN_1400ff800(&local_100,(void *)((longlong)param_2 + 0x1c),sVar10);
          local_res8 = 0xc0;
          goto LAB_140463118;
        }
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_108,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                               ,0x42);
        pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"Invalid block file size ");
        QTextStream::operator<<(pQVar4,param_2[2]);
      }
      else {
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_108,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                               ,0x3d);
        pQVar4 = QTextStream::operator<<
                           ((QTextStream *)*puVar3,"Invalid efek size while decrypting block ");
        QTextStream::operator<<(pQVar4,param_4[2]);
      }
    }
    else {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_108,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptT6Tee.cpp"
                             ,0x52);
      QTextStream::operator<<((QTextStream *)*puVar3,"Unknown tee_fs file type");
    }
    if (local_108 != (undefined8 *)0x0) {
      (**(code **)*local_108)(local_108,1);
      bVar16 = false;
      goto LAB_1404634d4;
    }
  }
  bVar16 = false;
LAB_1404634d4:
  if (0xf < uStack_88) {
    ppppuVar7 = (undefined8 ****)local_a0;
    if ((0xfff < uStack_88 + 1) &&
       (ppppuVar7 = (undefined8 ****)local_a0[-1],
       0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar7);
  }
  local_90 = (undefined8 *)0x0;
  uStack_88 = 0xf;
  local_a0 = (undefined8 ***)((ulonglong)local_a0 & 0xffffffffffffff00);
  if (0xf < uStack_68) {
    ppppuVar7 = (undefined8 ****)local_80;
    if ((0xfff < uStack_68 + 1) &&
       (ppppuVar7 = (undefined8 ****)local_80[-1],
       0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar7);
  }
  local_70 = (undefined8 *)0x0;
  uStack_68 = 0xf;
  local_80 = (undefined8 ***)((ulonglong)local_80 & 0xffffffffffffff00);
  if (0xf < uStack_a8) {
    ppppuVar7 = (undefined8 ****)local_c0;
    if ((0xfff < uStack_a8 + 1) &&
       (ppppuVar7 = (undefined8 ****)local_c0[-1],
       0x1f < (ulonglong)((longlong)local_c0 + (-8 - (longlong)ppppuVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(ppppuVar7);
  }
  return bVar16;
}

/* [VA: 0x140463600 | MOBILeditForensic.exe.c:728492] */
void * FUN_140463600(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140463630 | MOBILeditForensic.exe.c:728503] */
void * FUN_140463630(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140463660 | MOBILeditForensic.exe.c:728514] */
undefined8 * FUN_140463660(undefined8 param_1,undefined8 *param_2,undefined8 *param_3,void *param_4)

{
  undefined8 uVar1;
  ulonglong _Size;
  
  uVar1 = param_3[1];
  *param_2 = *param_3;
  param_2[1] = uVar1;
  param_2[2] = 0;
  param_2[3] = 0;
  if (param_4 != (void *)0x0) {
    _Size = 0xffffffffffffffff;
    do {
      _Size = _Size + 1;
    } while (*(char *)((longlong)param_4 + _Size) != '\0');
    if (0x10 < _Size) {
      _Size = 0x10;
    }
    memcpy(param_2 + 2,param_4,_Size);
  }
  return param_2;
}

/* [VA: 0x1404636b0 | MOBILeditForensic.exe.c:728540] */
QByteArray *
FUN_1404636b0(undefined8 param_1,QByteArray *param_2,QUuid *param_3,undefined8 *param_4,
             undefined8 *param_5,int param_6)

{
  int iVar1;
  int iVar2;
  Status SVar3;
  char *pcVar4;
  QByteArray *pQVar5;
  QByteArray *local_res10;
  QByteArray local_res18 [8];
  QByteArray local_res20 [8];
  QDataStream local_40 [40];
  
  local_res10 = param_2;
  QByteArray::QByteArray(local_res18);
  QDataStream::QDataStream(local_40,local_res18,2);
  QDataStream::setByteOrder(local_40,1);
  iVar1 = param_6 * 8;
  QUuid::toRfc4122(param_3);
  QDataStream::operator<<(local_40,0);
  QDataStream::writeRawData(local_40,(char *)*param_4,*(int *)(param_4 + 1));
  QDataStream::operator<<(local_40,'\0');
  iVar2 = *(int *)(local_res10 + 4);
  pcVar4 = QByteArray::data((QByteArray *)&local_res10);
  QDataStream::writeRawData(local_40,pcVar4,iVar2);
  QDataStream::writeRawData(local_40,(char *)(param_3 + 0x10),0x10);
  QDataStream::writeRawData(local_40,(char *)*param_5,*(int *)(param_5 + 1));
  QDataStream::operator<<(local_40,iVar1);
  SVar3 = QDataStream::status(local_40);
  if (SVar3 == 0) {
    pQVar5 = (QByteArray *)QByteArray::QByteArray((QByteArray *)&param_5,local_res18);
    QByteArray::QByteArray(param_2,pQVar5);
    pQVar5 = (QByteArray *)&param_5;
  }
  else {
    pQVar5 = (QByteArray *)QByteArray::QByteArray(local_res20);
    QByteArray::QByteArray(param_2,pQVar5);
    pQVar5 = local_res20;
  }
  QByteArray::~QByteArray(pQVar5);
  QByteArray::~QByteArray((QByteArray *)&local_res10);
  QDataStream::~QDataStream(local_40);
  QByteArray::~QByteArray(local_res18);
  return param_2;
}

/* [VA: 0x140466b00 | MOBILeditForensic.exe.c:730765] */
undefined8 * FUN_140466b00(undefined8 *param_1,undefined8 *param_2,longlong *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  void *pvVar6;
  void *pvVar7;
  undefined4 local_f8 [2];
  longlong local_f0;
  longlong lStack_e8;
  longlong local_e0;
  longlong lStack_d8;
  undefined1 local_d0;
  undefined4 local_c8;
  void *local_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined1 local_a0;
  undefined4 local_98;
  undefined8 *local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined1 local_70;
  undefined4 local_68;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  undefined8 uStack_48;
  undefined1 local_40;
  
  *(undefined1 *)(param_1 + 1) = 1;
  *param_1 = qunlocking::_anon_FE28CFA2::CUnisocTrustOsKeymaster::vftable;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[2] = *param_2;
  param_1[3] = param_2[1];
  *param_2 = 0;
  param_2[1] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  local_f0 = *param_3;
  lStack_e8 = param_3[1];
  local_e0 = param_3[2];
  lStack_d8 = param_3[3];
  param_3[3] = 0xf;
  param_3[2] = 0;
  *(undefined1 *)param_3 = 0;
  local_f8[0] = 0;
  local_d0 = 1;
  pvVar6 = (void *)FUN_140e361a4(0x110);
  memset(pvVar6,-1,0x108);
  *(undefined1 *)((longlong)pvVar6 + 0x108) = 0;
  local_c8 = 0;
  uStack_b8 = 0;
  local_b0 = 0x108;
  uStack_a8 = 0x10f;
  local_a0 = 1;
  local_c0 = pvVar6;
  local_90 = (undefined8 *)FUN_140e361a4(0x80);
  *local_90 = 0xffffffffffffffff;
  local_90[1] = 0xffffffffffffffff;
  local_90[2] = 0xffffffffffffffff;
  local_90[3] = 0xffffffffffffffff;
  local_90[4] = 0xffffffffffffffff;
  local_90[5] = 0xffffffffffffffff;
  local_90[6] = 0xffffffffffffffff;
  local_90[7] = 0xffffffffffffffff;
  local_90[8] = 0xffffffffffffffff;
  local_90[9] = 0xffffffffffffffff;
  local_90[10] = 0xffffffffffffffff;
  local_90[0xb] = 0xffffffffffffffff;
  local_90[0xc] = 0xffffffffffffffff;
  local_90[0xd] = 0xffffffffffffffff;
  *(undefined1 *)(local_90 + 0xe) = 0;
  local_98 = 0;
  uStack_88 = 0;
  local_80 = 0x70;
  uStack_78 = 0x7f;
  local_70 = 1;
  local_68 = 2;
  local_60 = 0;
  uStack_58 = 0;
  local_50 = 0;
  uStack_48 = 0xf;
  local_40 = 0;
  FUN_140457ad0(param_1 + 4,local_f8,4);
  _eh_vector_destructor_iterator_(local_f8,0x30,4,FUN_1403ea740);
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
  if (0xf < (ulonglong)param_3[3]) {
    pvVar6 = (void *)*param_3;
    pvVar7 = pvVar6;
    if ((0xfff < param_3[3] + 1U) &&
       (pvVar7 = *(void **)((longlong)pvVar6 + -8),
       0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  param_3[2] = 0;
  param_3[3] = 0xf;
  *(undefined1 *)param_3 = 0;
  return param_1;
}

/* [VA: 0x140466d70 | MOBILeditForensic.exe.c:730896] */
void FUN_140466d70(longlong param_1)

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

/* [FID Helper | MOBILeditForensic.exe.c:730929] */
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

/* [VA: 0x140466e20 | MOBILeditForensic.exe.c:730970] */
undefined8 * FUN_140466e20(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::_Ref_count_obj2<>::vftable;
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140466e50 | MOBILeditForensic.exe.c:730982] */
void * FUN_140466e50(void *param_1,uint param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  FUN_140458fb0((longlong *)((longlong)param_1 + 0x20));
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
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}

/* [VA: 0x140466ee0 | MOBILeditForensic.exe.c:731019] */
void FUN_140466ee0(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x000140466eed. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}

/* [VA: 0x140466f00 | MOBILeditForensic.exe.c:731033] */
void FUN_140466f00(longlong param_1)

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
  return;
}

/* [VA: 0x140466f50 | MOBILeditForensic.exe.c:731066] */
void FUN_140466f50(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined8 uVar3;
  uint uVar4;
  
  uVar1 = param_2[7];
  param_1[7] = uVar1;
  uVar4 = (uint)uVar1 & 3;
  if ((uVar1 & 3) != 0) {
    if (uVar4 == 1) {
      param_1[6] = param_2[6];
      param_1[5] = param_2[5];
      param_2[7] = 0;
      return;
    }
    if (uVar4 == 2) {
      lVar2 = param_2[6];
      param_1[6] = lVar2;
      (**(code **)(lVar2 + 0x10))();
      return;
    }
  }
  uVar3 = param_2[1];
  *param_1 = *param_2;
  param_1[1] = uVar3;
  uVar3 = param_2[3];
  param_1[2] = param_2[2];
  param_1[3] = uVar3;
  uVar3 = param_2[5];
  param_1[4] = param_2[4];
  param_1[5] = uVar3;
  param_1[6] = param_2[6];
  return;
}

/* [VA: 0x140466fc0 | MOBILeditForensic.exe.c:731106] */
void FUN_140466fc0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}

/* [VA: 0x140466fe0 | MOBILeditForensic.exe.c:731115] */
void FUN_140466fe0(longlong param_1,longlong param_2)

{
  int *piVar1;
  undefined8 uVar2;
  int iVar3;
  ulonglong uVar4;
  undefined8 *puVar5;
  
  piVar1 = *(int **)(param_1 + 0x10);
  puVar5 = (undefined8 *)(param_2 + 0x20);
  if (puVar5 == (undefined8 *)0x0) goto LAB_14046703e;
  uVar4 = *(ulonglong *)(param_2 + 0x58) & 0xfffffffffffffffc;
  if (uVar4 == 0) {
LAB_140467015:
    puVar5 = (undefined8 *)0x0;
  }
  else {
    iVar3 = __std_type_info_compare(uVar4 + 8,0x14357ec18);
    if (iVar3 != 0) goto LAB_140467015;
  }
  if (puVar5 != (undefined8 *)0x0) {
    uVar2 = *puVar5;
    if (*piVar1 == 0) {
      *piVar1 = (int)uVar2;
    }
    if (piVar1[1] == 0) {
      piVar1[1] = (int)((ulonglong)uVar2 >> 0x20);
    }
    return;
  }
LAB_14046703e:
                    // WARNING: Subroutine does not return
  FUN_140417db0();
}

/* [FID Helper | MOBILeditForensic.exe.c:731153] */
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

/* [VA: 0x1404670a0 | MOBILeditForensic.exe.c:731181] */
undefined8 *
FUN_1404670a0(undefined8 *param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  void *pvVar1;
  undefined8 ******ppppppuVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  longlong lVar6;
  int iVar7;
  longlong lVar8;
  undefined8 *puVar9;
  QByteArray *pQVar10;
  void *pvVar11;
  ulonglong uVar12;
  void **ppvVar13;
  undefined8 *******pppppppuVar14;
  void *pvVar15;
  undefined8 ******ppppppuVar16;
  char *pcVar17;
  longlong lVar18;
  undefined8 *local_res8;
  QByteArray local_res18 [8];
  undefined8 *****local_res20;
  undefined8 ******local_e8;
  char *pcStack_e0;
  char local_d8;
  undefined7 uStack_d7;
  ulonglong local_c8;
  ulonglong local_c0;
  undefined8 ******local_b8 [2];
  ulonglong local_a8;
  ulonglong local_a0;
  void *local_98;
  undefined8 uStack_90;
  longlong local_88;
  ulonglong uStack_80;
  undefined8 ******local_78;
  char *pcStack_70;
  void *local_68;
  undefined4 local_58;
  void *local_50 [2];
  longlong local_40;
  
  local_58 = 0;
  uStack_90 = 0;
  local_88 = 6;
  uStack_80 = 0xf;
  local_98 = (void *)0x676663656574;
  local_res8 = param_1;
  FUN_14041b2b0((longlong *)param_1[1],local_b8,&local_98,param_4);
  if (0xf < uStack_80) {
    pvVar11 = local_98;
    if ((0xfff < uStack_80 + 1) &&
       (pvVar11 = *(void **)((longlong)local_98 + -8),
       0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar11);
  }
  local_88 = 0;
  uStack_80 = 0xf;
  local_98 = (void *)((ulonglong)local_98 & 0xffffffffffffff00);
  if (local_a8 == 0) {
    lVar8 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar8,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
                           ,0x76);
    QTextStream::operator<<((QTextStream *)*puVar9,"Failed reading teecfg partition");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (local_a0 < 0x10) {
      return param_2;
    }
    pppppppuVar14 = (undefined8 *******)local_b8[0];
    if (local_a0 + 1 < 0x1000) goto LAB_1404671f9;
    pppppppuVar14 = (undefined8 *******)local_b8[0][-1];
    lVar8 = (longlong)local_b8[0] - (longlong)pppppppuVar14;
  }
  else {
    lVar8 = -1;
    QByteArray::QByteArray(local_res18,"hwkey_derive_versioned_v2",-1);
    pQVar10 = (QByteArray *)QCryptographicHash::hash((QByteArray *)&local_e8,(Algorithm)local_res18)
    ;
    pQVar10 = (QByteArray *)QByteArray::toHex(pQVar10);
    QByteArray::toStdString(pQVar10);
    QByteArray::~QByteArray((QByteArray *)&local_res20);
    QByteArray::~QByteArray((QByteArray *)&local_e8);
    QByteArray::~QByteArray(local_res18);
    pppppppuVar14 = local_b8;
    if (0xf < local_a0) {
      pppppppuVar14 = (undefined8 *******)local_b8[0];
    }
    if (0x12 < local_a8) {
      for (pvVar11 = memchr(pppppppuVar14,100,local_a8 - 0x12); pvVar11 != (void *)0x0;
          pvVar11 = memchr((void *)((longlong)pvVar11 + 1),100,
                           (longlong)pppppppuVar14 + ((local_a8 - 0x12) - ((longlong)pvVar11 + 1))))
      {
        iVar7 = memcmp(pvVar11,"derive_versioned_v2",0x13);
        if (iVar7 == 0) {
          if ((longlong)pvVar11 - (longlong)pppppppuVar14 != -1) {
            pcVar17 = &local_d8;
            if (0xf < local_c0) {
              pcVar17 = (char *)CONCAT71(uStack_d7,local_d8);
            }
            pppppppuVar14 = local_b8;
            if (0xf < local_a0) {
              pppppppuVar14 = (undefined8 *******)local_b8[0];
            }
            uVar12 = FUN_1400f8e60((longlong)pppppppuVar14,local_a8,0,pcVar17,local_c8);
            if (uVar12 != 0xffffffffffffffff) {
              bVar5 = true;
              ppvVar13 = (void **)FUN_140468b00((int *)param_1[5],&local_98);
              bVar4 = true;
              bVar3 = false;
              goto LAB_1404673e8;
            }
          }
          break;
        }
      }
    }
    bVar5 = false;
    if (*(int *)param_1[5] == 0) {
      local_e8 = (undefined8 ******)&DAT_00000010;
      pcStack_e0 = &DAT_00000020;
      local_78 = &local_e8;
      pcStack_70 = &local_d8;
    }
    else {
      local_res20 = *(undefined8 ******)param_1[5];
      local_78 = &local_res20;
      pcStack_70 = &stack0x00000028;
      local_e8 = local_78;
      pcStack_e0 = pcStack_70;
    }
    FUN_140466a10(local_50,&local_78);
    ppvVar13 = local_50;
    bVar4 = false;
    bVar3 = true;
LAB_1404673e8:
    pvVar11 = ppvVar13[2];
    ppvVar13[2] = (void *)0x0;
    pvVar1 = ppvVar13[1];
    ppvVar13[1] = (void *)0x0;
    ppppppuVar2 = *ppvVar13;
    *ppvVar13 = (void *)0x0;
    local_78 = ppppppuVar2;
    pcStack_70 = pvVar1;
    local_68 = pvVar11;
    if ((bVar3) && (local_50[0] != (void *)0x0)) {
      pvVar15 = local_50[0];
      if ((0xfff < (ulonglong)((local_40 - (longlong)local_50[0] >> 3) * 8)) &&
         (pvVar15 = *(void **)((longlong)local_50[0] + -8),
         0x1f < (ulonglong)((longlong)local_50[0] + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar15);
    }
    if ((bVar4) && (local_98 != (void *)0x0)) {
      pvVar15 = local_98;
      if ((0xfff < (ulonglong)((local_88 - (longlong)local_98 >> 3) * 8)) &&
         (pvVar15 = *(void **)((longlong)local_98 + -8),
         0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar15);
      local_98 = (void *)0x0;
      uStack_90 = 0;
      local_88 = 0;
    }
    if (((longlong)pvVar1 - (longlong)ppppppuVar2 & 0xfffffffffffffff8U) == 8) {
      if (bVar5) {
        do {
          lVar18 = lVar8 + 1;
          lVar6 = lVar8 + 1;
          lVar8 = lVar18;
        } while ("com.android.trusty.gadekeeper hmac key"[lVar6] != '\0');
        pQVar10 = FUN_140468080(local_res8[5],(QByteArray *)&local_res8,
                                "com.android.trusty.gadekeeper hmac key",(int)lVar18,&DAT_141cf39c8,
                                0,0,0x20,(longlong)ppppppuVar2);
        QByteArray::toStdString(pQVar10);
        QByteArray::~QByteArray((QByteArray *)&local_res8);
        if (ppppppuVar2 != (undefined8 ******)0x0) {
          ppppppuVar16 = ppppppuVar2;
          if ((0xfff < (ulonglong)(((longlong)pvVar11 - (longlong)ppppppuVar2 >> 3) * 8)) &&
             (ppppppuVar16 = (undefined8 ******)ppppppuVar2[-1],
             0x1f < (ulonglong)((longlong)ppppppuVar2 + (-8 - (longlong)ppppppuVar16)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppppuVar16);
        }
        if (0xf < local_c0) {
          pvVar1 = (void *)CONCAT71(uStack_d7,local_d8);
          pvVar11 = pvVar1;
          if ((0xfff < local_c0 + 1) &&
             (pvVar11 = *(void **)((longlong)pvVar1 + -8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar11);
        }
        local_c8 = 0;
        local_c0 = 0xf;
        local_d8 = '\0';
        if (local_a0 < 0x10) {
          return param_2;
        }
        pppppppuVar14 = (undefined8 *******)local_b8[0];
        if ((0xfff < local_a0 + 1) &&
           (pppppppuVar14 = (undefined8 *******)local_b8[0][-1],
           0x1f < (ulonglong)((longlong)local_b8[0] + (-8 - (longlong)pppppppuVar14)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
      }
      else {
        pQVar10 = FUN_140467860(local_res8[5],(QByteArray *)&local_res8,0x141cf38d0,0x20,
                                (int)ppppppuVar2);
        QByteArray::toStdString(pQVar10);
        QByteArray::~QByteArray((QByteArray *)&local_res8);
        if (ppppppuVar2 != (undefined8 ******)0x0) {
          ppppppuVar16 = ppppppuVar2;
          if ((0xfff < (ulonglong)(((longlong)pvVar11 - (longlong)ppppppuVar2 >> 3) * 8)) &&
             (ppppppuVar16 = (undefined8 ******)ppppppuVar2[-1],
             0x1f < (ulonglong)((longlong)ppppppuVar2 + (-8 - (longlong)ppppppuVar16)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppppuVar16);
        }
        if (0xf < local_c0) {
          pvVar1 = (void *)CONCAT71(uStack_d7,local_d8);
          pvVar11 = pvVar1;
          if ((0xfff < local_c0 + 1) &&
             (pvVar11 = *(void **)((longlong)pvVar1 + -8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar11);
        }
        local_c8 = 0;
        local_c0 = 0xf;
        local_d8 = '\0';
        if (local_a0 < 0x10) {
          return param_2;
        }
        pppppppuVar14 = (undefined8 *******)local_b8[0];
        if ((0xfff < local_a0 + 1) &&
           (pppppppuVar14 = (undefined8 *******)local_b8[0][-1],
           0x1f < (ulonglong)((longlong)local_b8[0] + (-8 - (longlong)local_b8[0][-1])))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
      }
      goto LAB_1404671f9;
    }
    lVar8 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar8,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
                           ,0x80);
    QTextStream::operator<<((QTextStream *)*puVar9,"Gatekeeper master key is ambiguous");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    param_2[3] = 0xf;
    *(undefined1 *)param_2 = 0;
    if (ppppppuVar2 != (undefined8 ******)0x0) {
      ppppppuVar16 = ppppppuVar2;
      if ((0xfff < (ulonglong)(((longlong)pvVar11 - (longlong)ppppppuVar2 >> 3) * 8)) &&
         (ppppppuVar16 = (undefined8 ******)ppppppuVar2[-1],
         0x1f < (ulonglong)((longlong)ppppppuVar2 + (-8 - (longlong)ppppppuVar16)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(ppppppuVar16);
    }
    if (0xf < local_c0) {
      pvVar1 = (void *)CONCAT71(uStack_d7,local_d8);
      pvVar11 = pvVar1;
      if ((0xfff < local_c0 + 1) &&
         (pvVar11 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar11);
    }
    local_c8 = 0;
    local_c0 = 0xf;
    local_d8 = '\0';
    if (local_a0 < 0x10) {
      return param_2;
    }
    pppppppuVar14 = (undefined8 *******)local_b8[0];
    if (local_a0 + 1 < 0x1000) goto LAB_1404671f9;
    pppppppuVar14 = (undefined8 *******)local_b8[0][-1];
    lVar8 = (longlong)local_b8[0] - (longlong)pppppppuVar14;
  }
  if (0x1f < lVar8 - 8U) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
LAB_1404671f9:
  thunk_FUN_140e3676c(pppppppuVar14);
  return param_2;
}

/* [VA: 0x140467860 | MOBILeditForensic.exe.c:731507] */
QByteArray *
FUN_140467860(longlong param_1,QByteArray *param_2,longlong param_3,longlong param_4,int param_5)

{
  int iVar1;
  undefined8 *puVar2;
  QByteArray *pQVar3;
  QByteArray *pQVar4;
  QArrayData *pQVar5;
  undefined4 uVar6;
  QArrayData *local_40;
  QByteArray local_38 [8];
  QByteArray local_30 [8];
  QByteArray local_28 [8];
  QByteArray local_20 [8];
  
  uVar6 = 0;
  if ((param_3 == 0) || (param_4 == 0)) {
    QByteArray::QByteArray(param_2);
    return param_2;
  }
  QByteArray::fromRawData((char *)local_30,(int)param_3);
  QByteArray::fromRawData((char *)local_38,param_5);
  puVar2 = *(undefined8 **)(param_1 + 8);
  QByteArray::QByteArray(local_28,local_30);
  QByteArray::QByteArray(local_20,local_38);
  local_40 = QArrayData::allocate(8,8,2,0,uVar6);
  if (local_40 == (QArrayData *)0x0) {
    qBadAlloc();
  }
  pQVar4 = local_28;
  pQVar5 = local_40 + *(longlong *)(local_40 + 0x10);
  do {
    pQVar3 = pQVar4 + 8;
    QByteArray::QByteArray((QByteArray *)pQVar5,pQVar4);
    pQVar4 = pQVar3;
    pQVar5 = (QArrayData *)(pQVar5 + 8);
  } while (pQVar3 != (QByteArray *)&stack0xffffffffffffffe8);
  *(undefined4 *)(local_40 + 4) = 2;
  FUN_140415510(puVar2,param_2,&local_40);
  pQVar5 = local_40;
  if (*(int *)local_40 != 0) {
    if (*(int *)local_40 == -1) goto LAB_1404679c4;
    LOCK();
    iVar1 = *(int *)local_40;
    *(int *)local_40 = *(int *)local_40 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1404679c4;
  }
  pQVar3 = (QByteArray *)
           (local_40 + *(longlong *)(local_40 + 0x10) + (longlong)*(int *)(local_40 + 4) * 8);
  for (pQVar4 = (QByteArray *)(local_40 + *(longlong *)(local_40 + 0x10)); pQVar4 != pQVar3;
      pQVar4 = pQVar4 + 8) {
    QByteArray::~QByteArray(pQVar4);
  }
  QArrayData::deallocate(pQVar5,8,8);
LAB_1404679c4:
  _eh_vector_destructor_iterator_(local_28,8,2,~QByteArray_exref);
  QByteArray::~QByteArray(local_38);
  QByteArray::~QByteArray(local_30);
  return param_2;
}

/* [VA: 0x140467a30 | MOBILeditForensic.exe.c:731572] */
longlong * FUN_140467a30(longlong param_1,longlong *param_2,char *param_3)

{
  int iVar1;
  int *piVar2;
  void *pvVar3;
  undefined8 *puVar4;
  bool bVar5;
  uint uVar6;
  QByteArray *pQVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  void *pvVar10;
  undefined8 *puVar11;
  QByteArray local_res8 [8];
  longlong *local_res10;
  undefined8 local_res20;
  undefined8 *local_e8;
  undefined4 *puStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  ulonglong uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 *puStack_70;
  undefined8 *local_68;
  TypeDescriptor *pTStack_60;
  undefined8 *local_58;
  undefined8 *local_50;
  longlong local_48;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  if (**(int **)(param_1 + 0x10) == 0) {
    local_d8 = (undefined8 *)&DAT_00000010;
    uStack_d0 = (undefined8 *)&DAT_00000020;
    local_e8 = &local_d8;
    puStack_e0 = &local_c8;
  }
  else {
    local_res20 = *(undefined8 *)*(int **)(param_1 + 0x10);
    local_d8 = &local_res20;
    uStack_d0 = (undefined8 *)&stack0x00000028;
    local_e8 = local_d8;
    puStack_e0 = (undefined4 *)uStack_d0;
  }
  local_res10 = param_2;
  FUN_140466a10(&local_58,&local_e8);
  puVar4 = local_50;
  puVar9 = local_58;
  for (puVar11 = local_58; puVar11 != puVar4; puVar11 = puVar11 + 1) {
    pQVar7 = FUN_140467860(*(longlong *)(param_1 + 0x10),local_res8,0x141cf3918,0x10,(int)puVar11);
    QByteArray::toStdString(pQVar7);
    uStack_90 = 0;
    local_88 = 0;
    uStack_80 = 0;
    local_78 = 0;
    puStack_70 = (undefined8 *)0x0;
    local_68 = (undefined8 *)0x0;
    local_98 = *puVar11;
    pTStack_60 = &qunlocking::CAndroidDecryptUnisocTrustOsHwkey::SDerivationParams::
                  RTTI_Type_Descriptor;
    puVar8 = (undefined8 *)param_2[1];
    if (puVar8 == (undefined8 *)param_2[2]) {
      FUN_140466620(param_2,puVar8,&local_b8);
    }
    else {
      *puVar8 = 0;
      puVar8[1] = 0;
      puVar8[2] = 0;
      puVar8[3] = 0;
      *puVar8 = CONCAT71(local_b8._1_7_,(undefined1)local_b8);
      puVar8[1] = uStack_b0;
      puVar8[2] = local_a8;
      puVar8[3] = uStack_a0;
      local_a8 = 0;
      uStack_a0 = 0xf;
      local_b8._0_1_ = 0;
      puVar8[4] = 0;
      puVar8[5] = 0;
      puVar8[6] = 0;
      puVar8[7] = 0;
      puVar8[8] = 0;
      puVar8[9] = 0;
      puVar8[10] = 0;
      puVar8[0xb] = 0;
      FUN_140466f50(puVar8 + 4,&local_98);
      param_2[1] = param_2[1] + 0x60;
    }
    uVar6 = (uint)pTStack_60 & 3;
    puVar8 = puStack_70;
    if (uVar6 == 1) {
LAB_140467bd6:
      (*(code *)*local_68)(puVar8);
    }
    else if (uVar6 == 2) {
      puVar8 = &local_98;
      goto LAB_140467bd6;
    }
    pTStack_60 = (TypeDescriptor *)0x0;
    if (0xf < uStack_a0) {
      pvVar3 = (void *)CONCAT71(local_b8._1_7_,(undefined1)local_b8);
      pvVar10 = pvVar3;
      if ((0xfff < uStack_a0 + 1) &&
         (pvVar10 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8._0_1_ = 0;
    QByteArray::~QByteArray(local_res8);
    pQVar7 = FUN_140467860(*(longlong *)(param_1 + 0x10),(QByteArray *)&local_res20,0x141cf3918,0x20
                           ,(int)puVar11);
    QByteArray::toStdString(pQVar7);
    uStack_90 = 0;
    local_88 = 0;
    uStack_80 = 0;
    local_78 = 0;
    puStack_70 = (undefined8 *)0x0;
    local_68 = (undefined8 *)0x0;
    local_98 = *puVar11;
    pTStack_60 = &qunlocking::CAndroidDecryptUnisocTrustOsHwkey::SDerivationParams::
                  RTTI_Type_Descriptor;
    puVar8 = (undefined8 *)param_2[1];
    if (puVar8 == (undefined8 *)param_2[2]) {
      FUN_140466620(param_2,puVar8,&local_b8);
    }
    else {
      *puVar8 = 0;
      puVar8[1] = 0;
      puVar8[2] = 0;
      puVar8[3] = 0;
      *puVar8 = CONCAT71(local_b8._1_7_,(undefined1)local_b8);
      puVar8[1] = uStack_b0;
      puVar8[2] = local_a8;
      puVar8[3] = uStack_a0;
      local_a8 = 0;
      uStack_a0 = 0xf;
      local_b8._0_1_ = 0;
      puVar8[4] = 0;
      puVar8[5] = 0;
      puVar8[6] = 0;
      puVar8[7] = 0;
      puVar8[8] = 0;
      puVar8[9] = 0;
      puVar8[10] = 0;
      puVar8[0xb] = 0;
      FUN_140466f50(puVar8 + 4,&local_98);
      param_2[1] = param_2[1] + 0x60;
    }
    uVar6 = (uint)pTStack_60 & 3;
    puVar8 = puStack_70;
    if (uVar6 == 1) {
LAB_140467d0e:
      (*(code *)*local_68)(puVar8);
    }
    else if (uVar6 == 2) {
      puVar8 = &local_98;
      goto LAB_140467d0e;
    }
    pTStack_60 = (TypeDescriptor *)0x0;
    if (0xf < uStack_a0) {
      pvVar3 = (void *)CONCAT71(local_b8._1_7_,(undefined1)local_b8);
      pvVar10 = pvVar3;
      if ((0xfff < uStack_a0 + 1) &&
         (pvVar10 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8._0_1_ = 0;
    QByteArray::~QByteArray((QByteArray *)&local_res20);
  }
  if (puVar9 != (undefined8 *)0x0) {
    puVar11 = puVar9;
    if ((0xfff < (ulonglong)((local_48 - (longlong)puVar9 >> 3) * 8)) &&
       (puVar11 = (undefined8 *)puVar9[-1],
       0x1f < (ulonglong)((longlong)puVar9 + (-8 - (longlong)puVar11)))) goto LAB_140468045;
    thunk_FUN_140e3676c(puVar11);
  }
  bVar5 = FUN_14048a240(param_1,*param_3);
  if (!bVar5) {
    return param_2;
  }
  piVar2 = *(int **)(param_1 + 0x10);
  iVar1 = *piVar2;
  if (iVar1 == 0) {
    iVar1 = 0x10;
    local_c8 = 0x20;
    local_c4 = 1;
    local_c0 = 0x20;
    local_bc = 2;
    puStack_e0 = (undefined4 *)&local_b8;
LAB_140467e66:
    local_e8 = &local_d8;
    uStack_d0 = (undefined8 *)CONCAT44(2,iVar1);
    local_d8 = (undefined8 *)CONCAT44(1,iVar1);
  }
  else {
    if (piVar2[1] == 0) {
      puStack_e0 = &local_c8;
      goto LAB_140467e66;
    }
    local_res20 = *(undefined8 *)piVar2;
    local_e8 = &local_res20;
    puStack_e0 = (undefined4 *)&stack0x00000028;
  }
  FUN_140466a10(&local_58,&local_e8);
  for (puVar11 = local_58; puVar11 != local_50; puVar11 = puVar11 + 1) {
    pQVar7 = FUN_140468080(*(longlong *)(param_1 + 0x10),local_res8,"KeymasterMaster",0x20,
                           &DAT_141cf39b8,*(int *)(param_3 + 0x6c),0,0x20,(longlong)puVar11);
    QByteArray::toStdString(pQVar7);
    uStack_90 = 0;
    local_88 = 0;
    uStack_80 = 0;
    local_78 = 0;
    puStack_70 = (undefined8 *)0x0;
    local_68 = (undefined8 *)0x0;
    local_98 = *puVar11;
    pTStack_60 = &qunlocking::CAndroidDecryptUnisocTrustOsHwkey::SDerivationParams::
                  RTTI_Type_Descriptor;
    puVar9 = (undefined8 *)param_2[1];
    if (puVar9 == (undefined8 *)param_2[2]) {
      FUN_140466620(param_2,puVar9,&local_b8);
    }
    else {
      *puVar9 = 0;
      puVar9[1] = 0;
      puVar9[2] = 0;
      puVar9[3] = 0;
      *puVar9 = CONCAT71(local_b8._1_7_,(undefined1)local_b8);
      puVar9[1] = uStack_b0;
      puVar9[2] = local_a8;
      puVar9[3] = uStack_a0;
      local_a8 = 0;
      uStack_a0 = 0xf;
      local_b8._0_1_ = 0;
      puVar9[4] = 0;
      puVar9[5] = 0;
      puVar9[6] = 0;
      puVar9[7] = 0;
      puVar9[8] = 0;
      puVar9[9] = 0;
      puVar9[10] = 0;
      puVar9[0xb] = 0;
      FUN_140466f50(puVar9 + 4,&local_98);
      param_2[1] = param_2[1] + 0x60;
    }
    uVar6 = (uint)pTStack_60 & 3;
    puVar9 = puStack_70;
    if (uVar6 == 1) {
LAB_140467fa3:
      (*(code *)*local_68)(puVar9);
    }
    else if (uVar6 == 2) {
      puVar9 = &local_98;
      goto LAB_140467fa3;
    }
    pTStack_60 = (TypeDescriptor *)0x0;
    if (0xf < uStack_a0) {
      pvVar3 = (void *)CONCAT71(local_b8._1_7_,(undefined1)local_b8);
      pvVar10 = pvVar3;
      if ((0xfff < uStack_a0 + 1) &&
         (pvVar10 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    local_a8 = 0;
    uStack_a0 = 0xf;
    local_b8._0_1_ = 0;
    QByteArray::~QByteArray(local_res8);
  }
  if (local_58 != (undefined8 *)0x0) {
    puVar11 = local_58;
    if ((0xfff < (local_48 - (longlong)local_58 & 0xfffffffffffffff8U)) &&
       (puVar11 = (undefined8 *)local_58[-1],
       0x1f < (ulonglong)((longlong)local_58 + (-8 - (longlong)puVar11)))) {
LAB_140468045:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar11);
  }
  return param_2;
}

/* [VA: 0x140468080 | MOBILeditForensic.exe.c:731882] */
QByteArray *
FUN_140468080(longlong param_1,QByteArray *param_2,char *param_3,int param_4,char *param_5,
             int param_6,int param_7,int param_8,longlong param_9)

{
  char *pcVar1;
  QByteArray *pQVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  int iVar6;
  longlong local_40;
  longlong local_38;
  longlong local_30;
  undefined8 *local_28 [2];
  
  lVar4 = param_9;
  if (*(int *)(param_9 + 4) == 1) {
    iVar6 = 0x41cf3938;
LAB_1404680d7:
    QByteArray::fromRawData((char *)&param_9,iVar6);
  }
  else {
    if (*(int *)(param_9 + 4) == 2) {
      iVar6 = 0x41cf3958;
      goto LAB_1404680d7;
    }
    QByteArray::QByteArray((QByteArray *)&param_9);
  }
  FUN_140468bc0(param_1,(QByteArray *)&local_30,param_3,param_4,param_5,param_6,param_7,lVar4);
  if (*(int *)(lVar4 + 4) == 1) {
    iVar6 = 0x41cf3978;
  }
  else {
    if (*(int *)(lVar4 + 4) != 2) {
      QByteArray::QByteArray((QByteArray *)&local_40);
      goto LAB_14046814d;
    }
    iVar6 = 0x41cf3998;
  }
  QByteArray::fromRawData((char *)&local_40,iVar6);
LAB_14046814d:
  iVar6 = *(int *)(param_9 + 4);
  pcVar1 = QByteArray::data((QByteArray *)&param_9);
  FUN_140467860(param_1,(QByteArray *)&local_38,(longlong)pcVar1,(longlong)iVar6,(int)lVar4);
  if ((((*(int *)(param_9 + 4) == 0) || (*(int *)(local_30 + 4) == 0)) ||
      (*(int *)(local_40 + 4) == 0)) || (*(int *)(local_38 + 4) == 0)) {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,local_28,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
                           ,0xbd);
    QTextStream::operator<<((QTextStream *)*puVar5,"Versioned key derivation failed");
    if (local_28[0] != (undefined8 *)0x0) {
      (**(code **)*local_28[0])(local_28[0],1);
    }
    QByteArray::QByteArray(param_2);
  }
  else {
    pQVar2 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_28,(QByteArray *)&local_40);
    uVar3 = EVP_sha256();
    FUN_1405e09b0(param_2,uVar3,(QByteArray *)&local_38,pQVar2,(QByteArray *)&local_30,param_8);
  }
  QByteArray::~QByteArray((QByteArray *)&local_38);
  QByteArray::~QByteArray((QByteArray *)&local_40);
  QByteArray::~QByteArray((QByteArray *)&local_30);
  QByteArray::~QByteArray((QByteArray *)&param_9);
  return param_2;
}

/* [VA: 0x1404682a0 | MOBILeditForensic.exe.c:731953] */
ulonglong FUN_1404682a0(undefined8 *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  ulonglong uVar5;
  void *pvVar6;
  void *pvVar7;
  size_t sVar8;
  byte local_res10;
  undefined7 uStackX_11;
  undefined1 local_88;
  undefined7 uStack_87;
  longlong lStack_80;
  longlong local_78;
  ulonglong uStack_70;
  void *local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  ulonglong uStack_50;
  void *local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  ulonglong uStack_30;
  void *local_28 [3];
  ulonglong local_10;
  
  plVar1 = param_2 + 2;
  if (param_2[1] == 0x3a) {
    FUN_1404670a0(param_1,(undefined8 *)&local_88,param_3,param_4);
    if (local_78 == 0) {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,(undefined8 *)&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
                             ,0x98);
      QTextStream::operator<<((QTextStream *)*puVar3,"Failed deriving gatekeeper master key");
      puVar3 = (undefined8 *)CONCAT71(uStackX_11,local_res10);
      if (puVar3 != (undefined8 *)0x0) {
        (**(code **)*puVar3)(puVar3,1);
      }
      uVar5 = 0;
    }
    else {
      sVar8 = 0x11;
      if ((ulonglong)param_2[1] < 0x11) {
        sVar8 = param_2[1];
      }
      local_48 = (void *)0x0;
      uStack_40 = 0;
      local_38 = 0;
      uStack_30 = 0;
      FUN_1400ff800(&local_48,(void *)*param_2,sVar8);
      if ((ulonglong)param_2[1] < 0x11) {
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      uVar5 = param_2[1] - 0x11;
      sVar8 = 8;
      if (uVar5 < 8) {
        sVar8 = uVar5;
      }
      local_68 = (void *)0x0;
      uStack_60 = 0;
      local_58 = 0;
      uStack_50 = 0;
      FUN_1400ff800(&local_68,(void *)(*param_2 + 0x11),sVar8);
      FUN_140388140(local_28,(ulonglong)local_res10,&local_68,&local_48);
      FUN_14030e920(param_2 + 6,(longlong *)local_28);
      if (0xf < local_10) {
        pvVar6 = local_28[0];
        if ((0xfff < local_10 + 1) &&
           (pvVar6 = *(void **)((longlong)local_28[0] + -8),
           0x1f < (ulonglong)((longlong)local_28[0] + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar6);
      }
      if (0xf < uStack_50) {
        pvVar6 = local_68;
        if ((0xfff < uStack_50 + 1) &&
           (pvVar6 = *(void **)((longlong)local_68 + -8),
           0x1f < (ulonglong)((longlong)local_68 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar6);
      }
      if (0xf < uStack_30) {
        pvVar6 = local_48;
        if ((0xfff < uStack_30 + 1) &&
           (pvVar6 = *(void **)((longlong)local_48 + -8),
           0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)pvVar6)))) goto LAB_1404685ad;
        thunk_FUN_140e3676c(pvVar6);
      }
      if (plVar1 != (longlong *)&local_88) {
        if (0xf < (ulonglong)param_2[5]) {
          pvVar6 = (void *)*plVar1;
          pvVar7 = pvVar6;
          if ((0xfff < param_2[5] + 1U) &&
             (pvVar7 = *(void **)((longlong)pvVar6 + -8),
             0x1f < (ulonglong)((longlong)pvVar6 + (-8 - (longlong)pvVar7)))) {
LAB_1404685ad:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar7);
        }
        param_2[5] = 0xf;
        *plVar1 = CONCAT71(uStack_87,local_88);
        param_2[3] = lStack_80;
        param_2[4] = local_78;
        param_2[5] = uStack_70;
        local_78 = 0;
        uStack_70 = 0xf;
        local_88 = 0;
      }
      if ((ulonglong)param_2[1] < 0x19) {
                    // WARNING: Subroutine does not return
        FUN_1404571c0();
      }
      uVar5 = param_2[1] - 0x19;
      sVar8 = 0x20;
      if (uVar5 < 0x20) {
        sVar8 = uVar5;
      }
      FUN_140295800(param_2 + 0xe,(void *)(*param_2 + 0x19),sVar8);
      *(undefined4 *)(param_2 + 0x12) = 0;
      uVar5 = 1;
    }
    if (0xf < uStack_70) {
      pvVar7 = (void *)CONCAT71(uStack_87,local_88);
      pvVar6 = pvVar7;
      if ((0xfff < uStack_70 + 1) &&
         (pvVar6 = *(void **)((longlong)pvVar7 + -8),
         0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar6);
    }
  }
  else {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
                           ,0x92);
    pQVar4 = QTextStream::operator<<
                       ((QTextStream *)*puVar3,"Invalid Unisoc TrustOs password_handle_t size: ");
    pQVar4 = QTextStream::operator<<(pQVar4,param_2[1]);
    puVar3 = (undefined8 *)CONCAT71(uStackX_11,local_res10);
    if (puVar3 != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*puVar3)(puVar3,1);
    }
    uVar5 = (ulonglong)pQVar4 & 0xffffffffffffff00;
  }
  return uVar5;
}

/* [VA: 0x1404685f0 | MOBILeditForensic.exe.c:732116] */
ulonglong FUN_1404685f0(longlong param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  undefined8 *local_res8 [4];
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_18 = *param_2;
  uStack_14 = param_2[1];
  uStack_10 = param_2[2];
  uStack_c = param_2[3];
  uVar1 = (**(code **)(**(longlong **)(param_1 + 0x38) + 0x10))
                    (*(longlong **)(param_1 + 0x38),&local_18,*(undefined8 *)(param_2 + 0x18),
                     param_2 + 0x1a);
  if ((char)uVar1 == '\0') {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
                           ,0x5e);
    pQVar4 = QTextStream::operator<<
                       ((QTextStream *)*puVar3,"Failed getting Unisoc TrustOs AES key material");
    if (local_res8[0] != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*local_res8[0])(local_res8[0],1);
    }
    return (ulonglong)pQVar4 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}

/* [VA: 0x140468680 | MOBILeditForensic.exe.c:732153] */
ulonglong FUN_140468680(longlong param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  undefined8 *local_res8 [4];
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  local_18 = *param_2;
  uStack_14 = param_2[1];
  uStack_10 = param_2[2];
  uStack_c = param_2[3];
  uVar1 = (**(code **)(**(longlong **)(param_1 + 0x38) + 0x18))
                    (*(longlong **)(param_1 + 0x38),&local_18,param_2 + 6);
  if ((char)uVar1 == '\0') {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
                           ,0x6b);
    pQVar4 = QTextStream::operator<<
                       ((QTextStream *)*puVar3,"Failed getting Unisoc TrustOs RSA key material");
    if (local_res8[0] != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*local_res8[0])(local_res8[0],1);
    }
    return (ulonglong)pQVar4 & 0xffffffffffffff00;
  }
  return CONCAT71((int7)((ulonglong)uVar1 >> 8),1);
}

/* [VA: 0x140468700 | MOBILeditForensic.exe.c:732189] */
undefined8 FUN_140468700(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  void *pvVar4;
  void **ppvVar5;
  undefined8 uVar6;
  longlong lVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  void **ppvVar10;
  undefined8 extraout_RAX;
  void *pvVar11;
  longlong local_res8;
  void **local_res10 [3];
  void *local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  ulonglong uStack_70;
  longlong local_68;
  longlong lStack_60;
  longlong local_58;
  longlong lStack_50;
  void *local_48 [3];
  ulonglong local_30;
  
  ppvVar10 = (void **)0x0;
  local_res10[0] = (void **)FUN_140e361a4(0x28);
  ppvVar5 = ppvVar10;
  if (local_res10[0] != (void **)0x0) {
    *local_res10[0] = (void *)0x0;
    local_res10[0][1] = (void *)0x0;
    *(undefined4 *)(local_res10[0] + 1) = 1;
    *(undefined4 *)((longlong)local_res10[0] + 0xc) = 1;
    *local_res10[0] = std::_Ref_count_obj2<>::vftable;
    if (*(longlong *)(param_1 + 0x20) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(param_1 + 0x20) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    pvVar11 = *(void **)(param_1 + 0x18);
    pvVar4 = *(void **)(param_1 + 0x20);
    local_res10[0][2] = (void *)0x0;
    local_res10[0][3] = pvVar11;
    local_res10[0][4] = pvVar4;
    ppvVar5 = local_res10[0];
  }
  *(void ***)(param_1 + 0x28) = ppvVar5 + 2;
  plVar9 = *(longlong **)(param_1 + 0x30);
  *(void ***)(param_1 + 0x30) = ppvVar5;
  if (plVar9 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar9 + 1;
    lVar7 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar9)(plVar9);
      LOCK();
      piVar1 = (int *)((longlong)plVar9 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar9 + 8))(plVar9);
      }
    }
  }
  local_res10[0] = local_48;
  uStack_80 = 0;
  local_78 = 6;
  uStack_70 = 0xf;
  local_88 = (void *)0x6174656d6276;
  ppvVar5 = (void **)FUN_14041b2b0(*(longlong **)(param_1 + 8),local_48,&local_88,param_4);
  uVar6 = FUN_140416ba0(*(undefined8 **)(param_1 + 0x18));
  FUN_140415bc0((QByteArray *)&local_res8,(int)uVar6,ppvVar5);
  if (0xf < uStack_70) {
    pvVar11 = local_88;
    if ((0xfff < uStack_70 + 1) &&
       (pvVar11 = *(void **)((longlong)local_88 + -8),
       0x1f < (ulonglong)((longlong)local_88 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar11);
  }
  if (*(int *)(local_res8 + 4) == 0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,local_res10,3,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\AndroidDecryptUnisocTrustOsTee.cpp"
                           ,0x51);
    QTextStream::operator<<((QTextStream *)*puVar8,"Unisoc TrustOs root_of_trust is empty");
    if (local_res10[0] != (void **)0x0) {
      (**(code **)*local_res10[0])(local_res10[0],1);
    }
  }
  plVar9 = (longlong *)QByteArray::toStdString((QByteArray *)&local_res8);
  local_res10[0] = (void **)FUN_140e361a4(0x38);
  if (local_res10[0] != (void **)0x0) {
    local_68 = *plVar9;
    lStack_60 = plVar9[1];
    local_58 = plVar9[2];
    lStack_50 = plVar9[3];
    plVar9[2] = 0;
    plVar9[3] = 0xf;
    *(undefined1 *)plVar9 = 0;
    if (*(longlong *)(param_1 + 0x30) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_88 = *(void **)(param_1 + 0x28);
    uStack_80 = *(undefined8 *)(param_1 + 0x30);
    ppvVar10 = (void **)FUN_140466b00(local_res10[0],&local_88,&local_68);
  }
  puVar8 = *(undefined8 **)(param_1 + 0x38);
  *(void ***)(param_1 + 0x38) = ppvVar10;
  if (puVar8 != (undefined8 *)0x0) {
    (**(code **)*puVar8)(puVar8,1);
  }
  if (0xf < local_30) {
    pvVar11 = local_48[0];
    if ((0xfff < local_30 + 1) &&
       (pvVar11 = *(void **)((longlong)local_48[0] + -8),
       0x1f < (ulonglong)((longlong)local_48[0] + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar11);
  }
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  return CONCAT71((int7)((ulonglong)extraout_RAX >> 8),1);
}

/* [VA: 0x1404689a0 | MOBILeditForensic.exe.c:732329] */
ulonglong * FUN_1404689a0(longlong param_1,ulonglong *param_2)

{
  undefined4 *puVar1;
  ulonglong uVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  *param_2 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  uVar2 = (*(longlong *)(param_1 + 0x28) - *(longlong *)(param_1 + 0x20)) / 0x30;
  if (uVar2 != 0) {
    if (0x555555555555555 < uVar2) {
                    // WARNING: Subroutine does not return
      FUN_1404590b0();
    }
    FUN_140458c00(param_2,uVar2);
    puVar4 = (undefined4 *)*param_2;
    puVar1 = *(undefined4 **)(param_1 + 0x28);
    for (puVar3 = *(undefined4 **)(param_1 + 0x20); puVar3 != puVar1; puVar3 = puVar3 + 0xc) {
      *puVar4 = *puVar3;
      FUN_140293c50((undefined8 *)(puVar4 + 2),(undefined8 *)(puVar3 + 2));
      *(undefined1 *)(puVar4 + 10) = *(undefined1 *)(puVar3 + 10);
      puVar4 = puVar4 + 0xc;
    }
    param_2[1] = (ulonglong)puVar4;
  }
  return param_2;
}

/* [VA: 0x140468a80 | MOBILeditForensic.exe.c:732362] */
undefined8 * FUN_140468a80(int *param_1,undefined8 *param_2)

{
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined8 **local_28;
  undefined8 **ppuStack_20;
  undefined8 **local_18;
  undefined8 **ppuStack_10;
  
  if (*param_1 == 0) {
    local_18 = &local_28;
    local_28 = (undefined8 **)&DAT_00000010;
    ppuStack_10 = &local_18;
    ppuStack_20 = (undefined8 **)&DAT_00000020;
  }
  else {
    local_res18 = *(undefined8 **)param_1;
    local_28 = &local_res18;
    ppuStack_20 = &local_res20;
    local_18 = local_28;
    ppuStack_10 = ppuStack_20;
  }
  FUN_140466a10(param_2,&local_18);
  return param_2;
}

/* [VA: 0x140468b00 | MOBILeditForensic.exe.c:732391] */
undefined8 * FUN_140468b00(int *param_1,undefined8 *param_2)

{
  int iVar1;
  undefined8 local_res18;
  undefined8 *local_res20;
  undefined8 local_38;
  undefined8 uStack_30;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined8 *local_18;
  undefined8 **ppuStack_10;
  
  iVar1 = *param_1;
  if (iVar1 == 0) {
    ppuStack_10 = &local_18;
    iVar1 = 0x10;
    local_28 = 0x20;
    local_24 = 1;
    local_20 = 0x20;
    local_1c = 2;
  }
  else {
    if (param_1[1] != 0) {
      local_res18 = *(undefined8 *)param_1;
      local_38 = &local_res18;
      uStack_30 = &local_res20;
      local_18 = local_38;
      ppuStack_10 = uStack_30;
      goto LAB_140468ba1;
    }
    ppuStack_10 = (undefined8 **)&local_28;
  }
  local_18 = &local_38;
  uStack_30 = (undefined8 **)CONCAT44(2,iVar1);
  local_38 = (undefined8 *)CONCAT44(1,iVar1);
LAB_140468ba1:
  FUN_140466a10(param_2,&local_18);
  return param_2;
}

/* [VA: 0x140468bc0 | MOBILeditForensic.exe.c:732436] */
QByteArray *
FUN_140468bc0(undefined8 param_1,QByteArray *param_2,char *param_3,int param_4,char *param_5,
             int param_6,int param_7,longlong param_8)

{
  longlong lVar1;
  QDataStream *this;
  longlong lVar2;
  char local_50 [32];
  QDataStream local_30 [40];
  longlong lVar3;
  
  QByteArray::QByteArray(param_2);
  QDataStream::QDataStream(local_30,param_2,2);
  QDataStream::setByteOrder(local_30,1);
  local_50[0] = '\0';
  local_50[1] = '\0';
  local_50[2] = '\0';
  local_50[3] = '\0';
  local_50[4] = '\0';
  local_50[5] = '\0';
  local_50[6] = '\0';
  local_50[7] = '\0';
  local_50[8] = '\0';
  local_50[9] = '\0';
  local_50[10] = '\0';
  local_50[0xb] = '\0';
  local_50[0xc] = '\0';
  local_50[0xd] = '\0';
  local_50[0xe] = '\0';
  local_50[0xf] = '\0';
  local_50[0x10] = '\0';
  local_50[0x11] = '\0';
  local_50[0x12] = '\0';
  local_50[0x13] = '\0';
  local_50[0x14] = '\0';
  local_50[0x15] = '\0';
  local_50[0x16] = '\0';
  local_50[0x17] = '\0';
  local_50[0x18] = '\0';
  local_50[0x19] = '\0';
  local_50[0x1a] = '\0';
  local_50[0x1b] = '\0';
  QDataStream::writeRawData(local_30,"UNISOC TRUST OS",0x10);
  this = QDataStream::operator<<(local_30,param_7);
  QDataStream::operator<<(this,param_6);
  lVar3 = -1;
  do {
    lVar2 = lVar3 + 1;
    lVar1 = lVar3 + 1;
    lVar3 = lVar2;
  } while ("DERIVE VERSIONED"[lVar1] != '\0');
  QDataStream::writeRawData(local_30,"DERIVE VERSIONED",(int)lVar2);
  if (*(int *)(param_8 + 4) == 1) {
    QDataStream::operator<<(local_30,'\0');
  }
  QDataStream::writeRawData(local_30,param_5,0x10);
  QDataStream::writeRawData(local_30,local_50,0x1c);
  QDataStream::writeRawData(local_30,param_3,param_4);
  QDataStream::~QDataStream(local_30);
  return param_2;
}

/* [VA: 0x140468d10 | MOBILeditForensic.exe.c:732501] */
QByteArray * FUN_140468d10(undefined8 param_1,QByteArray *param_2,longlong param_3)

{
  int iVar1;
  
  if (*(int *)(param_3 + 4) == 1) {
    iVar1 = 0x41cf3978;
  }
  else {
    if (*(int *)(param_3 + 4) != 2) {
      QByteArray::QByteArray(param_2);
      return param_2;
    }
    iVar1 = 0x41cf3998;
  }
  QByteArray::fromRawData((char *)param_2,iVar1);
  return param_2;
}

/* [VA: 0x140468d70 | MOBILeditForensic.exe.c:732522] */
QByteArray * FUN_140468d70(undefined8 param_1,QByteArray *param_2,longlong param_3)

{
  int iVar1;
  
  if (*(int *)(param_3 + 4) == 1) {
    iVar1 = 0x41cf3938;
  }
  else {
    if (*(int *)(param_3 + 4) != 2) {
      QByteArray::QByteArray(param_2);
      return param_2;
    }
    iVar1 = 0x41cf3958;
  }
  QByteArray::fromRawData((char *)param_2,iVar1);
  return param_2;
}
