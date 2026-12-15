/*
 * File: 13_soc_hardware_key_manager_and_kirin.c
 * Subsystem: SoC Hardware Key Extraction Orchestrator (keys.json) & Complete Huawei HiSilicon Kirin Bootloader/CryptoCell Exploit Stack
 * Original Units: HardwareKeyManager.cpp, KirinSource.cpp, KirinCryptoEngine.cpp, KirinHack.cpp, KirinHack.h, KirinFastbootHack.cpp, KirinXmodem.cpp, CDeviceCryptoEngine, qutils/AES.cpp (UFS unwrap)
 * VA Ranges: 0x1403b7930..0x1403bb3f0, 0x1403de380..0x1403e7c00, 0x1405dab20..0x1405db300, 0x14156e900..0x14156f370, 0x14157bff0..0x14157df00, 0x141584650..0x141585b80, 0x14158b130..0x14158bc70
 * Module: F:\mobile_edit\android_unlocking (Complete End-to-End Android Unlocking Pipeline, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x1403b7930 | MOBILeditForensic.exe.c:599188] */
ulonglong FUN_1403b7930(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong **pplVar5;
  longlong lVar6;
  longlong ***ppplVar7;
  ulonglong uVar8;
  undefined8 *puVar9;
  undefined8 uVar10;
  longlong ***ppplVar11;
  longlong ***ppplVar12;
  longlong ***ppplVar13;
  TypeDescriptor *pTVar14;
  TypeDescriptor *pTVar15;
  longlong ***local_res20;
  longlong **local_78;
  longlong **pplStack_70;
  longlong **local_68;
  longlong **pplStack_60;
  longlong **local_58;
  longlong **pplStack_50;
  
  ppplVar11 = (longlong ***)0x0;
  lVar6 = FUN_140111d50(param_2,param_2,param_3,param_4);
  pTVar15 = &qunlocking::CMtkSource::RTTI_Type_Descriptor;
  pTVar14 = &qsources::CSource::RTTI_Type_Descriptor;
  uVar10 = 0;
  lVar6 = __RTDynamicCast(lVar6);
  if (lVar6 == 0) {
    lVar6 = FUN_140111d50(param_2,uVar10,pTVar14,pTVar15);
    pTVar15 = &qunlocking::CSpreadtrumSource::RTTI_Type_Descriptor;
    pTVar14 = &qsources::CSource::RTTI_Type_Descriptor;
    uVar10 = 0;
    lVar6 = __RTDynamicCast(lVar6);
    if (lVar6 == 0) {
      lVar6 = FUN_140111d50(param_2,uVar10,pTVar14,pTVar15);
      lVar6 = __RTDynamicCast(lVar6,0,&qsources::CSource::RTTI_Type_Descriptor,
                              &qsources::CDeviceSource::RTTI_Type_Descriptor,0);
      if (lVar6 == 0) {
        lVar6 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar6,&local_res20,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\HardwareKeyManager.cpp"
                               ,0x22);
        QTextStream::operator<<((QTextStream *)*puVar9,"Keys extraction is not supported");
        if (local_res20 != (longlong ***)0x0) {
          (*(code *)**local_res20)(local_res20,1);
        }
        uVar8 = FUN_140103ba0((longlong)param_2);
        uVar8 = uVar8 & 0xffffffffffffff00;
      }
      else {
        pTVar14 = &qsources::CDeviceSource::RTTI_Type_Descriptor;
        ppplVar7 = (longlong ***)
                   __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                                   &qsources::CDeviceSource::RTTI_Type_Descriptor,0);
        ppplVar12 = ppplVar11;
        ppplVar13 = ppplVar11;
        if (ppplVar7 != (longlong ***)0x0) {
          if (param_2[1] != 0) {
            LOCK();
            piVar1 = (int *)(param_2[1] + 8);
            *piVar1 = *piVar1 + 1;
            UNLOCK();
          }
          ppplVar12 = (longlong ***)param_2[1];
          ppplVar13 = ppplVar7;
        }
        local_68 = (longlong **)ppplVar13;
        pplStack_60 = (longlong **)ppplVar12;
        if (ppplVar12 != (longlong ***)0x0) {
          LOCK();
          *(int *)(ppplVar12 + 1) = *(int *)(ppplVar12 + 1) + 1;
          UNLOCK();
          LOCK();
          ppplVar7 = ppplVar12 + 1;
          iVar3 = *(int *)ppplVar7;
          *(int *)ppplVar7 = *(int *)ppplVar7 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (*(code *)**ppplVar12)(ppplVar12);
            LOCK();
            piVar1 = (int *)((longlong)ppplVar12 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (*(code *)(*ppplVar12)[1])(ppplVar12);
            }
          }
        }
        ppplVar7 = (longlong ***)FUN_140e361a4(0x48);
        local_res20 = ppplVar7;
        if (ppplVar7 != (longlong ***)0x0) {
          *ppplVar7 = (longlong **)0x0;
          ppplVar7[1] = (longlong **)0x0;
          *(undefined4 *)(ppplVar7 + 1) = 1;
          *(undefined4 *)((longlong)ppplVar7 + 0xc) = 1;
          *ppplVar7 = (longlong **)std::_Ref_count_obj2<>::vftable;
          local_68 = (longlong **)0x0;
          pplStack_60 = (longlong **)0x0;
          local_58 = (longlong **)ppplVar13;
          pplStack_50 = (longlong **)ppplVar12;
          FUN_1403de2d0(ppplVar7 + 2,&local_58);
          ppplVar12 = ppplVar11;
          ppplVar11 = ppplVar7;
        }
        local_78 = (longlong **)(ppplVar11 + 2);
        pplStack_70 = (longlong **)ppplVar11;
        uVar8 = FUN_1403b7f80(param_1,(longlong *)&local_78,param_3,pTVar14);
        if (ppplVar12 != (longlong ***)0x0) {
          LOCK();
          ppplVar11 = ppplVar12 + 1;
          iVar3 = *(int *)ppplVar11;
          *(int *)ppplVar11 = *(int *)ppplVar11 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (*(code *)**ppplVar12)(ppplVar12);
            LOCK();
            piVar1 = (int *)((longlong)ppplVar12 + 0xc);
            iVar3 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (*(code *)(*ppplVar12)[1])(ppplVar12);
            }
          }
        }
        FUN_140103ba0((longlong)param_2);
        uVar8 = uVar8 & 0xff;
      }
    }
    else {
      pTVar15 = &qunlocking::CSpreadtrumSource::RTTI_Type_Descriptor;
      pTVar14 = &qsources::CSource::RTTI_Type_Descriptor;
      ppplVar7 = (longlong ***)
                 __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                                 &qunlocking::CSpreadtrumSource::RTTI_Type_Descriptor,0);
      ppplVar12 = ppplVar11;
      ppplVar13 = ppplVar11;
      if (ppplVar7 != (longlong ***)0x0) {
        if (param_2[1] != 0) {
          LOCK();
          piVar1 = (int *)(param_2[1] + 8);
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        ppplVar12 = ppplVar7;
        ppplVar13 = (longlong ***)param_2[1];
      }
      local_68 = (longlong **)ppplVar12;
      pplStack_60 = (longlong **)ppplVar13;
      if (ppplVar13 != (longlong ***)0x0) {
        LOCK();
        *(int *)(ppplVar13 + 1) = *(int *)(ppplVar13 + 1) + 1;
        UNLOCK();
        LOCK();
        ppplVar7 = ppplVar13 + 1;
        iVar3 = *(int *)ppplVar7;
        *(int *)ppplVar7 = *(int *)ppplVar7 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (*(code *)**ppplVar13)(ppplVar13);
          LOCK();
          piVar1 = (int *)((longlong)ppplVar13 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (*(code *)(*ppplVar13)[1])(ppplVar13);
          }
        }
      }
      ppplVar7 = (longlong ***)FUN_140e361a4(0x40);
      if (ppplVar7 != (longlong ***)0x0) {
        *ppplVar7 = (longlong **)0x0;
        ppplVar7[1] = (longlong **)0x0;
        *(undefined4 *)(ppplVar7 + 1) = 1;
        *(undefined4 *)((longlong)ppplVar7 + 0xc) = 1;
        *ppplVar7 = (longlong **)std::_Ref_count_obj2<>::vftable;
        local_68 = (longlong **)0x0;
        pplStack_60 = (longlong **)0x0;
        local_res20 = ppplVar7;
        local_58 = (longlong **)ppplVar12;
        pplStack_50 = (longlong **)ppplVar13;
        FUN_140407100(ppplVar7 + 2,&local_58);
        ppplVar13 = (longlong ***)0x0;
        ppplVar11 = ppplVar7;
      }
      local_78 = (longlong **)(ppplVar11 + 2);
      local_res20 = &local_78;
      if (ppplVar11 != (longlong ***)0x0) {
        LOCK();
        *(int *)(ppplVar11 + 1) = *(int *)(ppplVar11 + 1) + 1;
        UNLOCK();
      }
      pplStack_70 = (longlong **)ppplVar11;
      local_58 = local_78;
      pplStack_50 = (longlong **)ppplVar11;
      uVar8 = FUN_1403b7ea0(param_1,&local_58,pTVar14,pTVar15);
      pplVar5 = pplStack_70;
      if ((longlong ***)pplStack_70 != (longlong ***)0x0) {
        LOCK();
        ppplVar11 = (longlong ***)(pplStack_70 + 1);
        iVar3 = *(int *)ppplVar11;
        *(int *)ppplVar11 = *(int *)ppplVar11 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (*(code *)**pplStack_70)(pplStack_70);
          LOCK();
          piVar1 = (int *)((longlong)pplVar5 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (*(code *)(*pplVar5)[1])(pplVar5);
          }
        }
      }
      if (ppplVar13 != (longlong ***)0x0) {
        LOCK();
        ppplVar11 = ppplVar13 + 1;
        iVar3 = *(int *)ppplVar11;
        *(int *)ppplVar11 = *(int *)ppplVar11 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (*(code *)**ppplVar13)(ppplVar13);
          LOCK();
          piVar1 = (int *)((longlong)ppplVar13 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (*(code *)(*ppplVar13)[1])(ppplVar13);
          }
        }
      }
      FUN_140103ba0((longlong)param_2);
      uVar8 = uVar8 & 0xff;
    }
  }
  else {
    pTVar14 = &qunlocking::CMtkSource::RTTI_Type_Descriptor;
    ppplVar7 = (longlong ***)
               __RTDynamicCast(*param_2,0,&qsources::CSource::RTTI_Type_Descriptor,
                               &qunlocking::CMtkSource::RTTI_Type_Descriptor,0);
    ppplVar12 = ppplVar11;
    ppplVar13 = ppplVar11;
    if (ppplVar7 != (longlong ***)0x0) {
      if (param_2[1] != 0) {
        LOCK();
        piVar1 = (int *)(param_2[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      ppplVar12 = (longlong ***)param_2[1];
      ppplVar13 = ppplVar7;
    }
    local_78 = (longlong **)ppplVar13;
    pplStack_70 = (longlong **)ppplVar12;
    if (ppplVar12 != (longlong ***)0x0) {
      LOCK();
      *(int *)(ppplVar12 + 1) = *(int *)(ppplVar12 + 1) + 1;
      UNLOCK();
      LOCK();
      ppplVar7 = ppplVar12 + 1;
      iVar3 = *(int *)ppplVar7;
      *(int *)ppplVar7 = *(int *)ppplVar7 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (*(code *)**ppplVar12)(ppplVar12);
        LOCK();
        piVar1 = (int *)((longlong)ppplVar12 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (*(code *)(*ppplVar12)[1])(ppplVar12);
        }
      }
    }
    ppplVar7 = (longlong ***)FUN_140e361a4(0x48);
    local_res20 = ppplVar7;
    if (ppplVar7 != (longlong ***)0x0) {
      *ppplVar7 = (longlong **)0x0;
      ppplVar7[1] = (longlong **)0x0;
      *(undefined4 *)(ppplVar7 + 1) = 1;
      *(undefined4 *)((longlong)ppplVar7 + 0xc) = 1;
      *ppplVar7 = (longlong **)std::_Ref_count_obj2<>::vftable;
      local_78 = (longlong **)0x0;
      pplStack_70 = (longlong **)0x0;
      local_68 = (longlong **)ppplVar13;
      pplStack_60 = (longlong **)ppplVar12;
      FUN_140406e40(ppplVar7 + 2,&local_68);
      ppplVar12 = ppplVar11;
      ppplVar11 = ppplVar7;
    }
    local_58 = (longlong **)(ppplVar11 + 2);
    pplStack_50 = (longlong **)ppplVar11;
    uVar8 = FUN_1403b8190(param_1,(longlong *)&local_58,param_3,pTVar14);
    if (ppplVar12 != (longlong ***)0x0) {
      LOCK();
      ppplVar11 = ppplVar12 + 1;
      iVar3 = *(int *)ppplVar11;
      *(int *)ppplVar11 = *(int *)ppplVar11 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (*(code *)**ppplVar12)(ppplVar12);
        LOCK();
        piVar1 = (int *)((longlong)ppplVar12 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (*(code *)(*ppplVar12)[1])(ppplVar12);
        }
      }
    }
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
    uVar8 = uVar8 & 0xff;
  }
  return uVar8;
}


/* [VA: 0x1403b7ea0 | MOBILeditForensic.exe.c:599535] */
undefined8
FUN_1403b7ea0(longlong *param_1,undefined8 *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  ulonglong uVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  undefined8 local_18;
  undefined8 uStack_10;
  
  lVar4 = FUN_14019fd10(param_1);
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_18 = *param_2;
  uStack_10 = param_2[1];
  puVar7 = &local_18;
  FUN_1403b1500(lVar4,puVar7);
  lVar4 = FUN_14019fd10(param_1);
  lVar4 = FUN_1403a5c80(lVar4);
  if (lVar4 != 0) {
    lVar4 = FUN_14019fd10(param_1);
    plVar5 = (longlong *)FUN_1403a5c80(lVar4);
    uVar6 = FUN_1403efbf0(plVar5,puVar7,param_3,param_4);
    if ((char)uVar6 != '\0') {
      uVar8 = 1;
      goto LAB_1403b7f2c;
    }
  }
  uVar8 = 0;
LAB_1403b7f2c:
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
  return uVar8;
}


/* [VA: 0x1403b7f80 | MOBILeditForensic.exe.c:599598] */
ulonglong FUN_1403b7f80(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  uint *puVar2;
  longlong *plVar3;
  bool bVar4;
  uint uVar5;
  longlong lVar6;
  longlong lVar7;
  longlong *plVar8;
  ulonglong uVar9;
  longlong *plVar10;
  int iVar11;
  longlong local_38;
  longlong *plStack_30;
  
  iVar11 = 0;
LAB_1403b7fb0:
  do {
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    lVar7 = *param_2;
    plVar3 = (longlong *)param_2[1];
    lVar6 = FUN_14019fd10(param_1);
    if (plVar3 != (longlong *)0x0) {
      LOCK();
      *(int *)(plVar3 + 1) = (int)plVar3[1] + 1;
      UNLOCK();
    }
    plVar10 = &local_38;
    local_38 = lVar7;
    plStack_30 = plVar3;
    FUN_1403b1500(lVar6,plVar10);
    lVar7 = FUN_14019fd10(param_1);
    lVar7 = FUN_1403a5c80(lVar7);
    uVar9 = 0;
    if (lVar7 == 0) {
LAB_1403b8044:
      bVar4 = false;
    }
    else {
      lVar7 = FUN_14019fd10(param_1);
      plVar8 = (longlong *)FUN_1403a5c80(lVar7);
      uVar9 = FUN_1403efbf0(plVar8,plVar10,param_3,param_4);
      if ((char)uVar9 == '\0') goto LAB_1403b8044;
      bVar4 = true;
    }
    if (plVar3 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar3 + 1);
      uVar5 = *puVar2;
      uVar9 = (ulonglong)uVar5;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar5 == 1) {
        (**(code **)*plVar3)(plVar3);
        LOCK();
        puVar2 = (uint *)((longlong)plVar3 + 0xc);
        uVar5 = *puVar2;
        uVar9 = (ulonglong)uVar5;
        *puVar2 = *puVar2 - 1;
        UNLOCK();
        if (uVar5 == 1) {
          uVar9 = (**(code **)(*plVar3 + 8))(plVar3);
        }
      }
    }
    if (bVar4) {
      plVar3 = (longlong *)param_2[1];
      if (plVar3 != (longlong *)0x0) {
        LOCK();
        puVar2 = (uint *)(plVar3 + 1);
        uVar5 = *puVar2;
        uVar9 = (ulonglong)uVar5;
        *puVar2 = *puVar2 - 1;
        UNLOCK();
        if (uVar5 == 1) {
          uVar9 = (**(code **)*plVar3)(plVar3);
          LOCK();
          piVar1 = (int *)((longlong)plVar3 + 0xc);
          iVar11 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar11 == 1) {
            uVar9 = (**(code **)(*plVar3 + 8))(plVar3);
          }
        }
      }
      return CONCAT71((int7)(uVar9 >> 8),1);
    }
    if (iVar11 == 0) {
      FUN_1403debf0(*param_2,true);
      iVar11 = 1;
      goto LAB_1403b7fb0;
    }
    if (iVar11 == 1) {
      FUN_1403debf0(*param_2,false);
      FUN_1403dec60(*param_2,0);
      FUN_1403de820(*param_2,0);
      iVar11 = 2;
      goto LAB_1403b7fb0;
    }
    if (iVar11 == 2) {
LAB_1403b80a1:
      uVar9 = FUN_1403dec60(*param_2,1);
    }
    else {
      uVar5 = iVar11 - 3;
      uVar9 = (ulonglong)uVar5;
      if (uVar5 == 0) {
        FUN_1403dec60(*param_2,0);
        FUN_1403de820(*param_2,1);
        iVar11 = iVar11 + 1;
        goto LAB_1403b7fb0;
      }
      if (uVar5 == 1) goto LAB_1403b80a1;
    }
    iVar11 = iVar11 + 1;
    if (5 < iVar11) {
      plVar3 = (longlong *)param_2[1];
      if (plVar3 != (longlong *)0x0) {
        LOCK();
        puVar2 = (uint *)(plVar3 + 1);
        uVar5 = *puVar2;
        uVar9 = (ulonglong)uVar5;
        *puVar2 = *puVar2 - 1;
        UNLOCK();
        if (uVar5 == 1) {
          uVar9 = (**(code **)*plVar3)(plVar3);
          LOCK();
          piVar1 = (int *)((longlong)plVar3 + 0xc);
          iVar11 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar11 == 1) {
            uVar9 = (**(code **)(*plVar3 + 8))(plVar3);
          }
        }
      }
      return uVar9 & 0xffffffffffffff00;
    }
  } while( true );
}


/* [VA: 0x1403b8190 | MOBILeditForensic.exe.c:599749] */
ulonglong FUN_1403b8190(longlong *param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  bool bVar6;
  longlong lVar7;
  longlong lVar8;
  longlong *plVar9;
  ulonglong uVar10;
  undefined8 *puVar11;
  longlong *plVar12;
  undefined8 *puVar13;
  longlong local_58;
  longlong *plStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  FUN_140406f80(*param_2,param_3);
  local_48 = 0x200000006;
  uStack_40 = 0x400000003;
  local_38 = 5;
  local_34 = 7;
  local_30 = 9;
  puVar13 = &local_48;
  do {
    FUN_1404070a0(*param_2,*(undefined4 *)puVar13);
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    lVar8 = *param_2;
    plVar5 = (longlong *)param_2[1];
    lVar7 = FUN_14019fd10(param_1);
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      *(int *)(plVar5 + 1) = (int)plVar5[1] + 1;
      UNLOCK();
    }
    plVar12 = &local_58;
    local_58 = lVar8;
    plStack_50 = plVar5;
    FUN_1403b1500(lVar7,plVar12);
    lVar8 = FUN_14019fd10(param_1);
    lVar8 = FUN_1403a5c80(lVar8);
    uVar10 = 0;
    if (lVar8 == 0) {
LAB_1403b8292:
      bVar6 = false;
    }
    else {
      lVar8 = FUN_14019fd10(param_1);
      plVar9 = (longlong *)FUN_1403a5c80(lVar8);
      uVar10 = FUN_1403efbf0(plVar9,plVar12,param_3,param_4);
      if ((char)uVar10 == '\0') goto LAB_1403b8292;
      bVar6 = true;
    }
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar5 + 1);
      uVar3 = *puVar2;
      uVar10 = (ulonglong)uVar3;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar3 == 1) {
        (**(code **)*plVar5)(plVar5);
        LOCK();
        puVar2 = (uint *)((longlong)plVar5 + 0xc);
        uVar3 = *puVar2;
        uVar10 = (ulonglong)uVar3;
        *puVar2 = *puVar2 - 1;
        UNLOCK();
        if (uVar3 == 1) {
          uVar10 = (**(code **)(*plVar5 + 8))(plVar5);
        }
      }
    }
    if (bVar6) {
      plVar5 = (longlong *)param_2[1];
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        puVar2 = (uint *)(plVar5 + 1);
        uVar3 = *puVar2;
        uVar10 = (ulonglong)uVar3;
        *puVar2 = *puVar2 - 1;
        UNLOCK();
        if (uVar3 == 1) {
          uVar10 = (**(code **)*plVar5)(plVar5);
          LOCK();
          piVar1 = (int *)((longlong)plVar5 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            uVar10 = (**(code **)(*plVar5 + 8))(plVar5);
          }
        }
      }
      return CONCAT71((int7)(uVar10 >> 8),1);
    }
    puVar13 = (undefined8 *)((longlong)puVar13 + 4);
    puVar11 = (undefined8 *)&stack0xffffffffffffffd4;
    if (puVar13 == puVar11) {
      plVar5 = (longlong *)param_2[1];
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        puVar2 = (uint *)(plVar5 + 1);
        uVar3 = *puVar2;
        puVar11 = (undefined8 *)(ulonglong)uVar3;
        *puVar2 = *puVar2 - 1;
        UNLOCK();
        if (uVar3 == 1) {
          puVar11 = (undefined8 *)(**(code **)*plVar5)(plVar5);
          LOCK();
          piVar1 = (int *)((longlong)plVar5 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            puVar11 = (undefined8 *)(**(code **)(*plVar5 + 8))(plVar5);
          }
        }
      }
      return (ulonglong)puVar11 & 0xffffffffffffff00;
    }
  } while( true );
}


/* [VA: 0x1403b8360 | MOBILeditForensic.exe.c:599887] */
QString * FUN_1403b8360(longlong *param_1,QString *param_2)

{
  int iVar1;
  Data *pDVar2;
  bool bVar3;
  longlong lVar4;
  QListData *pQVar5;
  QFileInfo *pQVar6;
  QString *pQVar7;
  QFileInfo *this;
  QString local_res8 [8];
  QString *local_res10;
  Data *local_res18;
  QString local_res20 [8];
  QString local_78 [24];
  undefined8 local_60 [5];
  
  local_res10 = param_2;
  lVar4 = FUN_14019fd10(param_1);
  pQVar5 = FUN_1403ab810(lVar4,(QListData *)&local_res18);
  bVar3 = QListData::isEmpty(pQVar5);
  pDVar2 = local_res18;
  if (*(int *)local_res18 != 0) {
    if (*(int *)local_res18 == -1) goto LAB_1403b840c;
    LOCK();
    iVar1 = *(int *)local_res18;
    *(int *)local_res18 = *(int *)local_res18 + -1;
    UNLOCK();
    if (iVar1 != 1) goto LAB_1403b840c;
  }
  pQVar6 = (QFileInfo *)(local_res18 + ((longlong)*(int *)(local_res18 + 8) + 2) * 8);
  this = (QFileInfo *)(local_res18 + ((longlong)*(int *)(local_res18 + 0xc) + 2) * 8);
  while (this != pQVar6) {
    this = this + -8;
    QFileInfo::~QFileInfo(this);
  }
  QListData::dispose(pDVar2);
LAB_1403b840c:
  if (bVar3) {
    QString::QString(local_res8,"Cannot get path to keys.json");
    FUN_14010a2a0(local_60,local_res8);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_60,(ThrowInfo *)&DAT_1434a1fe0);
  }
  lVar4 = FUN_14019fd10(param_1);
  pQVar5 = FUN_1403ab810(lVar4,(QListData *)&local_res18);
  if (1 < **(uint **)pQVar5) {
    FUN_140122980(pQVar5,*(int *)(*(longlong *)pQVar5 + 4));
  }
  pQVar6 = (QFileInfo *)QListData::begin(pQVar5);
  pQVar7 = (QString *)QFileInfo::absolutePath(pQVar6);
  pQVar7 = FUN_140139d50(local_res20,pQVar7);
  QString::QString(param_2,pQVar7);
  pQVar7 = (QString *)QString::fromUtf8((char *)local_res8,0x41ce2108);
  QString::append(param_2,pQVar7);
  QString::~QString(local_res8);
  QString::~QString(local_res20);
  QString::~QString(local_78);
  if (*(int *)local_res18 != 0) {
    if (*(int *)local_res18 == -1) {
      return param_2;
    }
    LOCK();
    iVar1 = *(int *)local_res18;
    *(int *)local_res18 = *(int *)local_res18 + -1;
    UNLOCK();
    if (iVar1 != 1) {
      return param_2;
    }
  }
  iVar1 = *(int *)(local_res18 + 8);
  pQVar6 = (QFileInfo *)(local_res18 + ((longlong)*(int *)(local_res18 + 0xc) + 2) * 8);
  while (pQVar6 != (QFileInfo *)(local_res18 + ((longlong)iVar1 + 2) * 8)) {
    pQVar6 = pQVar6 + -8;
    QFileInfo::~QFileInfo(pQVar6);
  }
  QListData::dispose(local_res18);
  return param_2;
}


/* [VA: 0x1403b8590 | MOBILeditForensic.exe.c:599970] */
undefined8 FUN_1403b8590(undefined8 *param_1)

{
  int *piVar1;
  bool bVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  bool bVar6;
  undefined8 uVar7;
  undefined8 local_18;
  longlong *local_10;
  
  bVar6 = false;
  plVar5 = (longlong *)*param_1;
  lVar4 = FUN_14019fd10(plVar5);
  iVar3 = FUN_1403ab800(lVar4);
  if (iVar3 != 1) {
    lVar4 = FUN_14019fd10(plVar5);
    plVar5 = FUN_1403a7890(lVar4,&local_18);
    bVar6 = true;
    bVar2 = FUN_1403e8560(*plVar5);
    if (!bVar2) {
      uVar7 = 0;
      goto LAB_1403b85f0;
    }
  }
  uVar7 = 1;
LAB_1403b85f0:
  if ((bVar6) && (local_10 != (longlong *)0x0)) {
    LOCK();
    plVar5 = local_10 + 1;
    lVar4 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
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
  return uVar7;
}


/* [VA: 0x1403b8640 | MOBILeditForensic.exe.c:600022] */
undefined1 FUN_1403b8640(undefined8 *param_1)

{
  int *piVar1;
  int iVar2;
  undefined1 uVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 local_18;
  longlong *local_10;
  
  lVar4 = FUN_14019fd10((longlong *)*param_1);
  plVar5 = FUN_1403a7890(lVar4,&local_18);
  uVar3 = FUN_1403e86c0(*plVar5);
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar5 = local_10 + 1;
    lVar4 = *plVar5;
    *(int *)plVar5 = (int)*plVar5 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_10)(local_10);
      LOCK();
      piVar1 = (int *)((longlong)local_10 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  return uVar3;
}


/* [VA: 0x1403b86c0 | MOBILeditForensic.exe.c:600059] */
void FUN_1403b86c0(undefined8 *param_1)

{
  FUN_1403b86d0((longlong *)*param_1);
  return;
}


/* [VA: 0x1403b86d0 | MOBILeditForensic.exe.c:600068] */
void FUN_1403b86d0(longlong *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  char cVar6;
  bool bVar7;
  longlong lVar8;
  undefined8 *puVar9;
  QString *pQVar10;
  longlong *plVar11;
  QByteArray *pQVar12;
  __int64 _Var13;
  undefined4 local_res8;
  undefined4 uStackX_c;
  QString local_res10 [8];
  QByteArray local_res18 [16];
  QFile local_48 [16];
  undefined8 local_38;
  longlong *local_30;
  
  bVar5 = false;
  bVar4 = false;
  local_res8 = 0;
  lVar8 = FUN_14019fd10(param_1);
  puVar9 = FUN_1403a7890(lVar8,&local_38);
  cVar6 = (**(code **)(*(longlong *)*puVar9 + 8))();
  plVar11 = local_30;
  if (local_30 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_30 + 1;
    lVar8 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar8 == 1) {
      (**(code **)*local_30)(local_30);
      LOCK();
      piVar2 = (int *)((longlong)plVar11 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar11 + 8))(plVar11);
      }
    }
  }
  if (cVar6 == '\0') {
    lVar8 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar8,(undefined8 *)&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\HardwareKeyManager.cpp"
                           ,0x2a);
    QTextStream::operator<<((QTextStream *)*puVar9,"Incompatible crypto engine");
    puVar9 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
    if (puVar9 == (undefined8 *)0x0) {
      return;
    }
    (**(code **)*puVar9)(puVar9,1);
    return;
  }
  pQVar10 = FUN_1403b8360(param_1,local_res10);
  QFile::QFile(local_48,pQVar10);
  QString::~QString(local_res10);
  bVar7 = QFile::open(local_48,2);
  if (bVar7) {
    lVar8 = FUN_14019fd10(param_1);
    plVar11 = FUN_1403a7890(lVar8,&local_38);
    local_res8 = 1;
    pQVar12 = (QByteArray *)FUN_1403e86e0(*plVar11,local_res18);
    bVar5 = true;
    bVar4 = true;
    local_res8 = 3;
    _Var13 = QIODevice::write((QIODevice *)local_48,pQVar12);
    if (_Var13 != -1) {
      bVar7 = false;
      goto LAB_1403b8841;
    }
  }
  bVar7 = true;
LAB_1403b8841:
  if (bVar4) {
    QByteArray::~QByteArray(local_res18);
  }
  if ((bVar5) && (local_30 != (longlong *)0x0)) {
    LOCK();
    plVar11 = local_30 + 1;
    lVar8 = *plVar11;
    *(int *)plVar11 = (int)*plVar11 + -1;
    UNLOCK();
    if ((int)lVar8 == 1) {
      (**(code **)*local_30)(local_30);
      LOCK();
      piVar2 = (int *)((longlong)local_30 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_30 + 8))(local_30);
      }
    }
  }
  if (bVar7) {
    lVar8 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar8,(undefined8 *)&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\HardwareKeyManager.cpp"
                           ,0x31);
    QTextStream::operator<<((QTextStream *)*puVar9,"Cannot save crypto engine keys");
    puVar9 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
    if (puVar9 != (undefined8 *)0x0) {
      (**(code **)*puVar9)(puVar9,1);
    }
  }
  QFile::~QFile(local_48);
  return;
}


/* [VA: 0x1403b8900 | MOBILeditForensic.exe.c:600188] */
void FUN_1403b8900(undefined8 *param_1)

{
  longlong *plVar1;
  bool bVar2;
  QString *pQVar3;
  QByteArray *pQVar4;
  longlong lVar5;
  QByteArray local_res8 [8];
  undefined8 *local_res10;
  undefined8 *local_38;
  undefined8 *local_30;
  QFile local_28 [16];
  undefined8 local_18;
  undefined8 uStack_10;
  
  plVar1 = (longlong *)*param_1;
  pQVar3 = FUN_1403b8360(plVar1,(QString *)&local_res10);
  QFile::QFile(local_28,pQVar3);
  QString::~QString((QString *)&local_res10);
  QByteArray::QByteArray(local_res8);
  bVar2 = QFile::open(local_28,1);
  if (bVar2) {
    pQVar4 = (QByteArray *)QIODevice::readAll((QIODevice *)local_28);
    QByteArray::operator=(local_res8,pQVar4);
    QByteArray::~QByteArray((QByteArray *)&local_res10);
  }
  lVar5 = FUN_14019fd10(plVar1);
  local_30 = (undefined8 *)FUN_140e361a4(0x30);
  local_res10 = local_30;
  if (local_30 == (undefined8 *)0x0) {
    local_30 = (undefined8 *)0x0;
  }
  else {
    *local_30 = 0;
    local_30[1] = 0;
    *(undefined4 *)(local_30 + 1) = 1;
    *(undefined4 *)((longlong)local_30 + 0xc) = 1;
    *local_30 = std::_Ref_count_obj2<>::vftable;
    FUN_1403e7ad0(local_30 + 2,(QJsonParseError *)local_res8);
  }
  local_38 = local_30 + 2;
  local_18 = 0;
  uStack_10 = 0;
  FUN_1403b1500(lVar5,&local_38);
  QByteArray::~QByteArray(local_res8);
  QFile::~QFile(local_28);
  return;
}


/* [VA: 0x1403b8ab0 | MOBILeditForensic.exe.c:600240] */
void FUN_1403b8ab0(longlong *param_1,char *param_2)

{
  QByteArray QVar1;
  int iVar2;
  DWORD DVar3;
  longlong *plVar4;
  QByteArray *pQVar5;
  undefined8 ****ppppuVar6;
  ulonglong uVar7;
  void *pvVar8;
  ulonglong uVar9;
  ushort local_res18 [4];
  undefined4 local_res20;
  basic_string<> local_78 [8];
  undefined8 local_70;
  ulonglong uStack_68;
  undefined8 ***local_60;
  undefined8 uStack_58;
  ulonglong local_50;
  ulonglong local_48;
  
  local_res20 = 0;
  plVar4 = (longlong *)QByteArray::QByteArray((QByteArray *)local_res18);
  iVar2 = FUN_1403b9100(param_2,plVar4);
  QByteArray::~QByteArray((QByteArray *)local_res18);
  if (0 < iVar2) {
    QVar1 = local_res18[0]._0_1_;
    do {
      local_res18[0] = local_res18[0] & 0xff;
      local_70 = 0;
      uStack_68 = 0;
      QByteArray::QByteArray((QByteArray *)&local_70);
      uStack_68 = uStack_68 & 0xffffffffffffff00;
      pQVar5 = FUN_140407c60((QByteArray *)&local_70);
      FUN_1404081d0(param_1,pQVar5,local_res18[0]);
      QByteArray::~QByteArray((QByteArray *)&local_70);
      plVar4 = (longlong *)*param_1;
      uStack_58 = 0;
      local_50 = 0;
      local_48 = 0xf;
      local_60 = (undefined8 ****)0x0;
      local_res20 = 1;
      if (*plVar4 != 0) {
        DVar3 = FUN_1403baf10(plVar4,0x14);
        if (DVar3 != 0) {
          uVar7 = (ulonglong)DVar3;
          if (local_50 < uVar7) {
            uVar9 = uVar7 - local_50;
            if (local_48 - local_50 < uVar9) {
              FUN_14030e3d0(&local_60,uVar9,(ulonglong)(byte)QVar1,uVar9,'\0');
            }
            else {
              ppppuVar6 = &local_60;
              if (0xf < local_48) {
                ppppuVar6 = (undefined8 ****)local_60;
              }
              pvVar8 = (void *)((longlong)ppppuVar6 + local_50);
              local_50 = uVar7;
              memset(pvVar8,0,uVar9);
              *(undefined1 *)((longlong)pvVar8 + uVar9) = 0;
            }
          }
          else {
            ppppuVar6 = &local_60;
            if (0xf < local_48) {
              ppppuVar6 = (undefined8 ****)local_60;
            }
            local_50 = uVar7;
            *(undefined1 *)((longlong)ppppuVar6 + uVar7) = 0;
          }
          ppppuVar6 = &local_60;
          if (0xf < local_48) {
            ppppuVar6 = (undefined8 ****)local_60;
          }
          DVar3 = FUN_1403bab40(plVar4,ppppuVar6,(DWORD)local_50);
          uVar7 = (ulonglong)DVar3;
          if (local_50 < uVar7) {
            uVar9 = uVar7 - local_50;
            if (local_48 - local_50 < uVar9) {
              FUN_14030e3d0(&local_60,uVar9,(ulonglong)(byte)QVar1,uVar9,'\0');
            }
            else {
              ppppuVar6 = &local_60;
              if (0xf < local_48) {
                ppppuVar6 = (undefined8 ****)local_60;
              }
              pvVar8 = (void *)((longlong)ppppuVar6 + local_50);
              local_50 = uVar7;
              memset(pvVar8,0,uVar9);
              *(undefined1 *)((longlong)pvVar8 + uVar9) = 0;
            }
          }
          else {
            ppppuVar6 = &local_60;
            if (0xf < local_48) {
              ppppuVar6 = (undefined8 ****)local_60;
            }
            local_50 = uVar7;
            *(undefined1 *)((longlong)ppppuVar6 + uVar7) = 0;
          }
        }
      }
      plVar4 = (longlong *)QByteArray::fromStdString(local_78);
      iVar2 = FUN_1403b9100(param_2,plVar4);
      QByteArray::~QByteArray((QByteArray *)local_78);
      if (0xf < local_48) {
        ppppuVar6 = (undefined8 ****)local_60;
        if ((0xfff < local_48 + 1) &&
           (ppppuVar6 = (undefined8 ****)local_60[-1],
           0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)ppppuVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppuVar6);
      }
    } while (0 < iVar2);
  }
  return;
}


/* [VA: 0x1403b8d30 | MOBILeditForensic.exe.c:600363] */
undefined8 * FUN_1403b8d30(undefined8 *param_1,longlong *param_2)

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


/* [VA: 0x1403b8e50 | MOBILeditForensic.exe.c:600441] */
QObject * FUN_1403b8e50(QObject *param_1,QString *param_2,QString *param_3)

{
  undefined8 *puVar1;
  
  FUN_140c8fb30(param_1,param_2,param_3);
  *(undefined ***)param_1 = qunlocking::CKirinSource::vftable;
  *(undefined ***)(param_1 + 0x48) = qunlocking::CKirinSource::vftable;
  puVar1 = (undefined8 *)FUN_140e361a4(8);
  if (puVar1 != (undefined8 *)0x0) {
    *puVar1 = 0;
  }
  *(undefined8 **)(param_1 + 0xa0) = puVar1;
  return param_1;
}


/* [VA: 0x1403b8eb0 | MOBILeditForensic.exe.c:600459] */
void FUN_1403b8eb0(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403b8ee0 | MOBILeditForensic.exe.c:600474] */
void FUN_1403b8ee0(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403b8f10 | MOBILeditForensic.exe.c:600489] */
void FUN_1403b8f10(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403b8f60 | MOBILeditForensic.exe.c:600504] */
void FUN_1403b8f60(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403b8f90 | MOBILeditForensic.exe.c:600519] */
void FUN_1403b8f90(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403b8fc0 | MOBILeditForensic.exe.c:600534] */
void FUN_1403b8fc0(longlong *param_1)

{
  longlong *plVar1;
  
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


/* [VA: 0x1403b8ff0 | MOBILeditForensic.exe.c:600549] */
void FUN_1403b8ff0(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)*param_1;
  if (puVar1 != (undefined8 *)0x0) {
    if ((longlong)*puVar1 - 1U < 0xfffffffffffffffe) {
      CloseHandle((HANDLE)*puVar1);
    }
    if ((HANDLE)puVar1[1] != (HANDLE)0x0) {
      CloseHandle((HANDLE)puVar1[1]);
    }
    if ((HANDLE)puVar1[2] != (HANDLE)0x0) {
      CloseHandle((HANDLE)puVar1[2]);
    }
    if ((HANDLE)puVar1[3] != (HANDLE)0x0) {
      CloseHandle((HANDLE)puVar1[3]);
    }
    thunk_FUN_140e3676c(puVar1);
    return;
  }
  return;
}


/* [VA: 0x1403b9060 | MOBILeditForensic.exe.c:600576] */
void FUN_1403b9060(QObject *param_1)

{
  *(undefined ***)param_1 = qsources::CSerialSource::vftable;
  *(undefined ***)(param_1 + 0x48) = qsources::CSerialSource::vftable;
  QString::~QString((QString *)(param_1 + 0x98));
  QString::~QString((QString *)(param_1 + 0x90));
  QString::~QString((QString *)(param_1 + 0x88));
  QWaitCondition::~QWaitCondition((QWaitCondition *)(param_1 + 0x80));
  QMutex::~QMutex((QMutex *)(param_1 + 0x78));
  QString::~QString((QString *)(param_1 + 0x70));
  QMutex::~QMutex((QMutex *)(param_1 + 0x60));
  QAbstractNativeEventFilter::~QAbstractNativeEventFilter
            ((QAbstractNativeEventFilter *)(param_1 + 0x48));
  FUN_140bb71b0(param_1);
  return;
}


/* [VA: 0x1403b9100 | MOBILeditForensic.exe.c:600596] */
undefined4 FUN_1403b9100(char *param_1,longlong *param_2)

{
  longlong *plVar1;
  char cVar2;
  QString *pQVar3;
  undefined1 *puVar4;
  undefined2 *puVar5;
  undefined1 local_res8 [8];
  QChar local_res18 [8];
  QString local_res20 [8];
  undefined1 local_48 [16];
  undefined8 local_38 [6];
  
  plVar1 = *(longlong **)(*(longlong *)(param_1 + 8) + 0x38);
  if (plVar1 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
    std::_Xbad_function_call();
  }
  cVar2 = (**(code **)(*plVar1 + 0x10))(plVar1,param_2,*(undefined8 *)(param_1 + 0x10));
  if (cVar2 == '\0') {
    pQVar3 = (QString *)QString::QString(local_res20,"Listener failure: %1");
    puVar4 = FUN_140150b10(local_res8,0x20);
    puVar5 = (undefined2 *)QChar::QChar(local_res18,*puVar4);
    pQVar3 = (QString *)QString::arg(pQVar3,local_48,*(longlong *)(param_1 + 0x18) + 0x18,0,*puVar5)
    ;
    FUN_14010a2a0(local_38,pQVar3);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a1fe0);
  }
  if (*param_1 != '\0') {
    if (**(int **)(param_1 + 0x10) == 4) {
      return 4;
    }
    (**(code **)(*(longlong *)**(undefined8 **)(param_1 + 0x20) + 0x58))
              ((longlong *)**(undefined8 **)(param_1 + 0x20),0,(longlong)**(int **)(param_1 + 0x10))
    ;
    *param_1 = '\0';
    if (*(int *)(*param_2 + 4) == 4) goto LAB_1403b9199;
  }
  **(int **)(param_1 + 0x28) = **(int **)(param_1 + 0x28) + *(int *)(*param_2 + 4);
  (**(code **)(*(longlong *)**(undefined8 **)(param_1 + 0x20) + 0x60))
            ((longlong *)**(undefined8 **)(param_1 + 0x20),(longlong)**(int **)(param_1 + 0x28));
LAB_1403b9199:
  return **(undefined4 **)(param_1 + 0x10);
}


/* [VA: 0x1403b9230 | MOBILeditForensic.exe.c:600645] */
void FUN_1403b9230(undefined8 *param_1,longlong *param_2)

{
  int iVar1;
  int *piVar2;
  QString *pQVar3;
  undefined1 *puVar4;
  undefined2 *puVar5;
  undefined1 local_res8 [8];
  QChar local_res18 [8];
  QString local_res20 [8];
  undefined1 local_48 [16];
  undefined8 local_38 [6];
  
  piVar2 = (int *)*param_1;
  iVar1 = *piVar2;
  if (iVar1 == 0) {
    FUN_1403ba1f0(param_2,(longlong *)param_1[1],(longlong)piVar2,param_1[2]);
    return;
  }
  if (iVar1 != 1) {
    if (iVar1 == 2) {
      FUN_1403ba070(param_2,param_1[1],(longlong)piVar2,param_1[2]);
      return;
    }
    pQVar3 = (QString *)QString::QString(local_res20,"Unknown action: %1");
    puVar4 = FUN_140150b10(local_res8,0x20);
    puVar5 = (undefined2 *)QChar::QChar(local_res18,*puVar4);
    pQVar3 = (QString *)QString::arg(pQVar3,local_48,*(undefined4 *)*param_1,0,10,*puVar5);
    FUN_14010a2a0(local_38,pQVar3);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a1fe0);
  }
  FUN_1403ba310(param_2,(longlong *)param_1[1],(longlong)piVar2,param_1[2]);
  return;
}


/* [VA: 0x1403b9338 | MOBILeditForensic.exe.c:600684] */
void FUN_1403b9338(longlong param_1,uint param_2)

{
  FUN_1403b9380((QObject *)(param_1 + -0x48),param_2);
  return;
}


/* [VA: 0x1403b9344 | MOBILeditForensic.exe.c:600693] */
void FUN_1403b9344(longlong param_1,uint param_2)

{
  FUN_1403b93f0((QObject *)(param_1 + -0x48),param_2);
  return;
}


/* [VA: 0x1403b9350 | MOBILeditForensic.exe.c:600702] */
void * FUN_1403b9350(void *param_1,ulonglong param_2)

{
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b9380 | MOBILeditForensic.exe.c:600713] */
QObject * FUN_1403b9380(QObject *param_1,uint param_2)

{
  undefined8 *puVar1;
  
  puVar1 = *(undefined8 **)(param_1 + 0xa0);
  if (puVar1 != (undefined8 *)0x0) {
    FUN_1403b8ff0(puVar1);
    thunk_FUN_140e3676c(puVar1);
  }
  FUN_1403b9060(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b93f0 | MOBILeditForensic.exe.c:600732] */
QObject * FUN_1403b93f0(QObject *param_1,uint param_2)

{
  FUN_1403b9060(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1403b9430 | MOBILeditForensic.exe.c:600744] */
undefined8 * FUN_1403b9430(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* [VA: 0x1403b9450 | MOBILeditForensic.exe.c:600759] */
void FUN_1403b9450(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403b9460 | MOBILeditForensic.exe.c:600771] */
void FUN_1403b9460(longlong *param_1)

{
  if (param_1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403b946d. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*param_1 + 0x10))(param_1,1);
    return;
  }
  return;
}


/* [VA: 0x1403b9480 | MOBILeditForensic.exe.c:600785] */
void FUN_1403b9480(longlong param_1)

{
  longlong *plVar1;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  if (plVar1 != (longlong *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001403b9491. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)(*plVar1 + 0x18))(plVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1403b94a0 | MOBILeditForensic.exe.c:600802] */
void FUN_1403b94a0(longlong param_1,undefined8 *param_2)

{
  FUN_1403b9230((undefined8 *)(param_1 + 8),(longlong *)*param_2);
  return;
}


/* [VA: 0x1403b94b0 | MOBILeditForensic.exe.c:600811] */
longlong FUN_1403b94b0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403b94c0 | MOBILeditForensic.exe.c:600819] */
undefined8 * FUN_1403b94c0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return param_2;
}


/* [VA: 0x1403b94e0 | MOBILeditForensic.exe.c:600834] */
TypeDescriptor * FUN_1403b94e0(void)

{
  return &`class_qutils::CSharedPtrWithDeleteLater<>___cdecl_qunlocking::_anon_BE0A45AD::makeKirinTask(qunlocking::kirin::CCommunicator&___ptr64,qunlocking::CKirinFastbootHack::SFlashableImage&___ptr64,qunlocking::kirin::CHackContext&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403b94f0 | MOBILeditForensic.exe.c:600843] */
undefined8 * FUN_1403b94f0(undefined8 *param_1,QString *param_2,QString *param_3)

{
  QObject *pQVar1;
  QObject *pQVar2;
  
  pQVar2 = (QObject *)0x0;
  pQVar1 = (QObject *)FUN_140e361a4(0xa8);
  if (pQVar1 != (QObject *)0x0) {
    pQVar2 = FUN_1403b8e50(pQVar1,param_2,param_3);
  }
  FUN_1403b8d30(param_1,(longlong *)pQVar2);
  return param_1;
}


/* [VA: 0x1403b9560 | MOBILeditForensic.exe.c:600860] */
void FUN_1403b9560(longlong param_1)

{
  FUN_140407a00(*(undefined8 **)(param_1 + 0xa0));
  FUN_140c92320(param_1);
  return;
}


/* [VA: 0x1403b9590 | MOBILeditForensic.exe.c:600870] */
ulonglong FUN_1403b9590(undefined8 param_1,longlong *param_2,char param_3,longlong *param_4,
                       longlong param_5,QString *param_6)

{
  int *piVar1;
  uint *puVar2;
  longlong lVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  QObject *pQVar6;
  undefined2 *puVar7;
  QString *pQVar8;
  undefined8 *puVar9;
  undefined4 *puVar10;
  QArrayData *pQVar11;
  QObject *pQVar12;
  int iVar13;
  longlong lVar14;
  longlong *plVar15;
  uint uVar16;
  int iVar17;
  QObject local_218 [8];
  uint local_210;
  QObject *local_208;
  int local_200;
  QObject *local_1f8;
  QObject *pQStack_1f0;
  undefined1 local_1e8;
  QChar local_1d8 [2];
  QChar local_1d6 [6];
  QString local_1d0 [8];
  undefined4 local_1c8;
  undefined4 uStack_1c4;
  undefined4 uStack_1c0;
  undefined4 uStack_1bc;
  QObject *local_1b8;
  QObject *pQStack_1b0;
  float *local_1a8;
  QString local_198 [8];
  undefined **local_190;
  longlong local_188;
  undefined8 uStack_180;
  float *local_178;
  undefined ***local_158;
  QObject *local_150;
  QObject *local_140;
  QObject *local_138;
  QUuid local_130 [16];
  undefined4 local_120 [6];
  float local_108 [52];
  
  local_210 = 0;
  FUN_1403e0470(local_108);
  uVar4 = FUN_1403e6040(local_108,param_3);
  if ((char)uVar4 != '\0') {
    uVar16 = 0;
    for (iVar13 = 0; local_200 = iVar13, iVar13 < *(int *)(*param_2 + 4); iVar13 = iVar13 + 1) {
      if ((param_5 != 0) && (*(char *)(param_5 + 0x10) != '\0')) {
        FUN_1403e0c90((longlong)local_108);
        goto LAB_1403b9633;
      }
      QUuid::QUuid((QUuid *)&local_1c8);
      if (*param_4 != 0) {
        pQVar6 = (QObject *)FUN_140e361a4(0xa8);
        local_150 = pQVar6;
        if (pQVar6 == (QObject *)0x0) {
          pQVar6 = (QObject *)0x0;
        }
        else {
          local_208 = (QObject *)((ulonglong)local_208 & 0xffffffff00000000);
          puVar7 = (undefined2 *)QChar::QChar(local_1d8,0x20);
          pQVar8 = (QString *)QString::arg(param_6,local_1d0,iVar13 + 1,0,10,*puVar7);
          local_210 = uVar16 | 1;
          puVar7 = (undefined2 *)QChar::QChar(local_1d6,0x20);
          pQVar8 = (QString *)
                   QString::arg(pQVar8,local_198,*(undefined4 *)(*param_2 + 4),0,10,*puVar7);
          uVar16 = uVar16 | 3;
          local_210 = uVar16;
          puVar9 = (undefined8 *)QUuid::QUuid(local_130);
          pQVar6 = FUN_1401508b0(pQVar6,puVar9,(QObject)0x1,pQVar8,(QObject)0x0,(QObject)0x0,
                                 (undefined4 *)&local_208,(QObject)0x1);
        }
        local_208 = pQVar6;
        local_208 = (QObject *)FUN_140e361a4(0x18);
        if (local_208 == (QObject *)0x0) {
          pQVar12 = (QObject *)0x0;
        }
        else {
          *(longlong *)local_208 = 0;
          *(longlong *)(local_208 + 8) = 0;
          *(undefined4 *)(local_208 + 8) = 1;
          *(undefined4 *)(local_208 + 0xc) = 1;
          *(undefined ***)local_208 = std::_Ref_count<>::vftable;
          *(QObject **)(local_208 + 0x10) = pQVar6;
          pQVar12 = local_208;
        }
        local_140 = pQVar6;
        local_138 = pQVar12;
        if ((uVar16 & 2) != 0) {
          uVar16 = uVar16 & 0xfffffffd;
          local_210 = uVar16;
          QString::~QString(local_198);
        }
        if ((uVar16 & 1) != 0) {
          local_210 = uVar16 & 0xfffffffe;
          QString::~QString(local_1d0);
        }
        lVar14 = *param_4;
        if (pQVar12 != (QObject *)0x0) {
          LOCK();
          *(int *)(pQVar12 + 8) = *(int *)(pQVar12 + 8) + 1;
          UNLOCK();
        }
        local_1f8 = pQVar6;
        pQStack_1f0 = pQVar12;
        puVar10 = FUN_1405936c0(lVar14,local_120,(longlong *)&local_1f8,'\x01');
        local_1c8 = *puVar10;
        uStack_1c4 = puVar10[1];
        uStack_1c0 = puVar10[2];
        uStack_1bc = puVar10[3];
        iVar13 = local_200;
        if (pQVar12 != (QObject *)0x0) {
          LOCK();
          pQVar6 = pQVar12 + 8;
          iVar17 = *(int *)pQVar6;
          *(int *)pQVar6 = *(int *)pQVar6 + -1;
          UNLOCK();
          if (iVar17 == 1) {
            (*(code *)**(undefined8 **)pQVar12)(pQVar12);
            LOCK();
            pQVar6 = pQVar12 + 0xc;
            iVar17 = *(int *)pQVar6;
            *(int *)pQVar6 = *(int *)pQVar6 + -1;
            UNLOCK();
            iVar13 = local_200;
            if (iVar17 == 1) {
              (**(code **)(*(longlong *)pQVar12 + 8))(pQVar12);
              iVar13 = local_200;
            }
          }
        }
      }
      if (*param_4 != 0) {
        if (1 < *(uint *)*param_2) {
          uVar16 = *(uint *)(*param_2 + 8) & 0x7fffffff;
          if (uVar16 == 0) {
            pQVar11 = QArrayData::allocate(8);
            *param_2 = (longlong)pQVar11;
          }
          else {
            FUN_140394bf0(param_2,uVar16,0);
          }
        }
        puVar2 = (uint *)*param_2;
        if (1 < *(int *)(*(longlong *)
                          (*(longlong *)(puVar2 + 4) + (longlong)iVar13 * 8 + (longlong)puVar2) + 4)
           ) {
          lVar14 = *param_4;
          if (1 < *puVar2) {
            uVar16 = *(uint *)(*param_2 + 8) & 0x7fffffff;
            if (uVar16 == 0) {
              pQVar11 = QArrayData::allocate(8,8,0,2);
              *param_2 = (longlong)pQVar11;
            }
            else {
              FUN_140394bf0(param_2,uVar16,0);
            }
          }
          local_1b8 = (QObject *)CONCAT44(uStack_1c4,local_1c8);
          pQStack_1b0 = (QObject *)CONCAT44(uStack_1bc,uStack_1c0);
          FUN_1405944f0(lVar14,(QUuid *)&local_1b8,0,
                        (longlong)
                        *(int *)(*(longlong *)
                                  (*(longlong *)(*param_2 + 0x10) + *param_2 + (longlong)iVar13 * 8)
                                + 4));
        }
      }
      iVar17 = 0;
      while( true ) {
        local_208 = (QObject *)CONCAT44(local_208._4_4_,iVar17);
        if (1 < *(uint *)*param_2) {
          uVar16 = *(uint *)(*param_2 + 8) & 0x7fffffff;
          if (uVar16 == 0) {
            pQVar11 = QArrayData::allocate(8);
            *param_2 = (longlong)pQVar11;
          }
          else {
            FUN_140394bf0(param_2,uVar16,0);
          }
        }
        iVar13 = local_200;
        puVar2 = (uint *)*param_2;
        lVar14 = (longlong)local_200;
        if (*(int *)(*(longlong *)((longlong)puVar2 + *(longlong *)(puVar2 + 4) + lVar14 * 8) + 4)
            <= iVar17) break;
        if ((param_5 != 0) && (*(char *)(param_5 + 0x10) != '\0')) {
          FUN_1403e0c90((longlong)local_108);
          puVar2 = (uint *)*param_2;
          uVar16 = *puVar2;
          uVar5 = (ulonglong)uVar16;
          if (uVar16 != 0) {
            if (uVar16 == 0xffffffff) goto LAB_1403b9a18;
            LOCK();
            uVar16 = *puVar2;
            uVar5 = (ulonglong)uVar16;
            *puVar2 = *puVar2 - 1;
            UNLOCK();
            if (uVar16 != 1) goto LAB_1403b9a18;
          }
          uVar5 = FUN_14038ae80(param_2,(QArrayData *)*param_2);
LAB_1403b9a18:
          plVar15 = (longlong *)param_4[1];
          if (plVar15 != (longlong *)0x0) {
            LOCK();
            puVar2 = (uint *)(plVar15 + 1);
            uVar16 = *puVar2;
            uVar5 = (ulonglong)uVar16;
            *puVar2 = *puVar2 - 1;
            UNLOCK();
            if (uVar16 == 1) {
              uVar5 = (**(code **)*plVar15)(plVar15);
              LOCK();
              piVar1 = (int *)((longlong)plVar15 + 0xc);
              iVar13 = *piVar1;
              *piVar1 = *piVar1 + -1;
              UNLOCK();
              if (iVar13 == 1) {
                uVar5 = (**(code **)(*plVar15 + 8))(plVar15);
              }
            }
          }
          return uVar5 & 0xffffffffffffff00;
        }
        if (1 < *puVar2) {
          uVar16 = *(uint *)(*param_2 + 8) & 0x7fffffff;
          if (uVar16 == 0) {
            pQVar11 = QArrayData::allocate(8);
            *param_2 = (longlong)pQVar11;
          }
          else {
            FUN_140394bf0(param_2,uVar16,0);
          }
        }
        plVar15 = (longlong *)(*(longlong *)(*param_2 + 0x10) + lVar14 * 8 + *param_2);
        if (1 < *(uint *)*plVar15) {
          uVar16 = *(uint *)(*plVar15 + 8) & 0x7fffffff;
          if (uVar16 == 0) {
            pQVar11 = QArrayData::allocate(0x20,8);
            *plVar15 = (longlong)pQVar11;
          }
          else {
            FUN_1403947d0(plVar15,uVar16,0);
          }
        }
        local_1b8 = (QObject *)(*(longlong *)(*plVar15 + 0x10) + (longlong)iVar17 * 0x20 + *plVar15)
        ;
        local_1a8 = local_108;
        local_190 = std::_Func_impl_no_alloc<>::vftable;
        local_158 = &local_190;
        pQStack_1b0 = (QObject *)param_1;
        local_188 = (longlong)local_1b8;
        uStack_180 = param_1;
        local_178 = local_1a8;
        pQVar6 = (QObject *)FUN_140e361a4(0x80);
        if (pQVar6 != (QObject *)0x0) {
          local_1f8 = pQVar6;
          FUN_140567040(pQVar6);
          *(undefined ***)pQVar6 = qutils::CFunctionTask::vftable;
          *(undefined8 *)(pQVar6 + 0x78) = 0;
          if (local_158 != (undefined ***)0x0) {
            if (local_158 == &local_190) {
              uVar4 = (*(code *)(*local_158)[1])(local_158,pQVar6 + 0x40);
              *(undefined8 *)(pQVar6 + 0x78) = uVar4;
              if (local_158 != (undefined ***)0x0) {
                (*(code *)(*local_158)[4])
                          (local_158,
                           CONCAT71((int7)((ulonglong)&local_190 >> 8),local_158 != &local_190));
                local_158 = (undefined ***)0x0;
              }
            }
            else {
              *(undefined ****)(pQVar6 + 0x78) = local_158;
              local_158 = (undefined ***)0x0;
            }
          }
        }
        local_1b8 = (QObject *)0x0;
        pQStack_1b0 = (QObject *)0x0;
        local_218[0] = (QObject)0x1;
        pQStack_1f0 = local_218;
        local_1e8 = 1;
        local_1f8 = pQVar6;
        pQVar12 = (QObject *)FUN_140e361a4(0x20);
        if (pQVar12 != (QObject *)0x0) {
          *(undefined4 *)(pQVar12 + 8) = 1;
          *(undefined4 *)(pQVar12 + 0xc) = 1;
          *(undefined ***)pQVar12 = std::_Ref_count_resource<>::vftable;
          pQVar12[0x10] = local_218[0];
          *(QObject **)(pQVar12 + 0x18) = pQVar6;
        }
        local_210 = local_210 | 0xc;
        local_1b8 = pQVar6;
        pQStack_1b0 = pQVar12;
        if (local_158 != (undefined ***)0x0) {
          (*(code *)(*local_158)[4])
                    (local_158,CONCAT71((int7)((ulonglong)&local_190 >> 8),local_158 != &local_190))
          ;
        }
        if (*param_4 != 0) {
          if (1 < *(uint *)*param_2) {
            uVar16 = *(uint *)(*param_2 + 8) & 0x7fffffff;
            if (uVar16 == 0) {
              pQVar11 = QArrayData::allocate(8,8,0);
              *param_2 = (longlong)pQVar11;
            }
            else {
              FUN_140394bf0(param_2,uVar16,0);
            }
          }
          lVar3 = *param_4;
          if (*(int *)(*(longlong *)(*(longlong *)(*param_2 + 0x10) + lVar14 * 8 + *param_2) + 4) ==
              1) {
            if (pQVar12 != (QObject *)0x0) {
              LOCK();
              *(int *)(pQVar12 + 8) = *(int *)(pQVar12 + 8) + 1;
              UNLOCK();
            }
            local_1f8 = pQVar6;
            pQStack_1f0 = pQVar12;
            FUN_140594d00(lVar3,(QUuid *)&local_1c8,&local_1f8,'\x01');
          }
          else {
            local_1f8 = (QObject *)CONCAT44(uStack_1c4,local_1c8);
            pQStack_1f0 = (QObject *)CONCAT44(uStack_1bc,uStack_1c0);
            FUN_1405942f0(lVar3,(QUuid *)&local_1f8,(longlong)iVar17);
          }
        }
        (**(code **)(*(longlong *)pQVar6 + 0xa8))(pQVar6);
        if (pQVar12 != (QObject *)0x0) {
          LOCK();
          pQVar6 = pQVar12 + 8;
          iVar13 = *(int *)pQVar6;
          *(int *)pQVar6 = *(int *)pQVar6 + -1;
          UNLOCK();
          if (iVar13 == 1) {
            (*(code *)**(undefined8 **)pQVar12)(pQVar12);
            LOCK();
            pQVar6 = pQVar12 + 0xc;
            iVar13 = *(int *)pQVar6;
            *(int *)pQVar6 = *(int *)pQVar6 + -1;
            UNLOCK();
            if (iVar13 == 1) {
              (**(code **)(*(longlong *)pQVar12 + 8))(pQVar12);
            }
          }
        }
        iVar17 = (int)local_208 + 1;
      }
      if (*param_4 != 0) {
        FUN_140595260(*param_4,(QUuid *)&local_1c8);
      }
      uVar16 = local_210;
    }
    FUN_1403e0c90((longlong)local_108);
    puVar2 = (uint *)*param_2;
    uVar16 = *puVar2;
    uVar5 = (ulonglong)uVar16;
    if (uVar16 != 0) {
      if (uVar16 == 0xffffffff) goto LAB_1403b9e1c;
      LOCK();
      uVar16 = *puVar2;
      uVar5 = (ulonglong)uVar16;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar16 != 1) goto LAB_1403b9e1c;
    }
    uVar5 = FUN_14038ae80(param_2,(QArrayData *)*param_2);
LAB_1403b9e1c:
    plVar15 = (longlong *)param_4[1];
    if (plVar15 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar15 + 1);
      uVar16 = *puVar2;
      uVar5 = (ulonglong)uVar16;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar16 == 1) {
        uVar5 = (**(code **)*plVar15)(plVar15);
        LOCK();
        piVar1 = (int *)((longlong)plVar15 + 0xc);
        iVar13 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar13 == 1) {
          uVar5 = (**(code **)(*plVar15 + 8))(plVar15);
        }
      }
    }
    return CONCAT71((int7)(uVar5 >> 8),1);
  }
  FUN_1403e0c90((longlong)local_108);
LAB_1403b9633:
  puVar2 = (uint *)*param_2;
  uVar16 = *puVar2;
  uVar5 = (ulonglong)uVar16;
  if (uVar16 != 0) {
    if (uVar16 == 0xffffffff) goto LAB_1403b9658;
    LOCK();
    uVar16 = *puVar2;
    uVar5 = (ulonglong)uVar16;
    *puVar2 = *puVar2 - 1;
    UNLOCK();
    if (uVar16 != 1) goto LAB_1403b9658;
  }
  uVar5 = FUN_14038ae80(param_2,(QArrayData *)*param_2);
LAB_1403b9658:
  plVar15 = (longlong *)param_4[1];
  if (plVar15 != (longlong *)0x0) {
    LOCK();
    puVar2 = (uint *)(plVar15 + 1);
    uVar16 = *puVar2;
    uVar5 = (ulonglong)uVar16;
    *puVar2 = *puVar2 - 1;
    UNLOCK();
    if (uVar16 == 1) {
      uVar5 = (**(code **)*plVar15)(plVar15);
      LOCK();
      piVar1 = (int *)((longlong)plVar15 + 0xc);
      iVar13 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar13 == 1) {
        uVar5 = (**(code **)(*plVar15 + 8))(plVar15);
      }
    }
  }
  return uVar5 & 0xffffffffffffff00;
}


/* [VA: 0x1403b9e70 | MOBILeditForensic.exe.c:601311] */
DWORD FUN_1403b9e70(undefined8 *param_1)

{
  BOOL BVar1;
  DWORD local_res8 [8];
  _COMSTAT local_18 [2];
  
  local_res8[0] = 0;
  local_18[0]._0_4_ = 0;
  local_18[0].cbInQue = 0;
  local_18[0].cbOutQue = 0;
  BVar1 = ClearCommError((HANDLE)*param_1,local_res8,local_18);
  if ((BVar1 != 0) && (local_res8[0] == 0)) {
    return local_18[0].cbInQue;
  }
  return 0;
}


/* [VA: 0x1403b9ec0 | MOBILeditForensic.exe.c:601331] */
longlong FUN_1403b9ec0(longlong param_1,QString *param_2)

{
  longlong lVar1;
  bool bVar2;
  uint uVar3;
  longlong lVar4;
  ulonglong uVar5;
  
  uVar3 = qHash(param_2,0x784ff0a);
  uVar5 = *(ulonglong *)(param_1 + 0xb0) & (ulonglong)uVar3;
  lVar4 = *(longlong *)(*(longlong *)(param_1 + 0x98) + 8 + uVar5 * 0x10);
  if (lVar4 != *(longlong *)(param_1 + 0x88)) {
    lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x98) + uVar5 * 0x10);
    while( true ) {
      bVar2 = operator==(param_2,(QString *)(lVar4 + 0x10));
      if (bVar2) break;
      if (lVar4 == lVar1) goto LAB_1403b9f42;
      lVar4 = *(longlong *)(lVar4 + 8);
    }
    if (lVar4 != 0) {
      return lVar4 + 0x18;
    }
  }
LAB_1403b9f42:
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid unordered_map<K, T> key");
}


/* [VA: 0x1403b9f50 | MOBILeditForensic.exe.c:601362] */
longlong FUN_1403b9f50(longlong param_1,QString *param_2)

{
  longlong lVar1;
  bool bVar2;
  uint uVar3;
  longlong lVar4;
  ulonglong uVar5;
  
  uVar3 = qHash(param_2,0x784ff0a);
  uVar5 = *(ulonglong *)(param_1 + 0x70) & (ulonglong)uVar3;
  lVar4 = *(longlong *)(*(longlong *)(param_1 + 0x58) + 8 + uVar5 * 0x10);
  if (lVar4 != *(longlong *)(param_1 + 0x48)) {
    lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x58) + uVar5 * 0x10);
    while( true ) {
      bVar2 = operator==(param_2,(QString *)(lVar4 + 0x10));
      if (bVar2) break;
      if (lVar4 == lVar1) goto LAB_1403b9fc4;
      lVar4 = *(longlong *)(lVar4 + 8);
    }
    if (lVar4 != 0) {
      return lVar4 + 0x18;
    }
  }
LAB_1403b9fc4:
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid unordered_map<K, T> key");
}


/* [VA: 0x1403b9fe0 | MOBILeditForensic.exe.c:601393] */
longlong FUN_1403b9fe0(longlong param_1,QString *param_2)

{
  longlong lVar1;
  bool bVar2;
  uint uVar3;
  longlong lVar4;
  ulonglong uVar5;
  
  uVar3 = qHash(param_2,0x784ff0a);
  uVar5 = *(ulonglong *)(param_1 + 0x30) & (ulonglong)uVar3;
  lVar4 = *(longlong *)(*(longlong *)(param_1 + 0x18) + 8 + uVar5 * 0x10);
  if (lVar4 != *(longlong *)(param_1 + 8)) {
    lVar1 = *(longlong *)(*(longlong *)(param_1 + 0x18) + uVar5 * 0x10);
    while( true ) {
      bVar2 = operator==(param_2,(QString *)(lVar4 + 0x10));
      if (bVar2) break;
      if (lVar4 == lVar1) goto LAB_1403ba054;
      lVar4 = *(longlong *)(lVar4 + 8);
    }
    if (lVar4 != 0) {
      return lVar4 + 0x18;
    }
  }
LAB_1403ba054:
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid unordered_map<K, T> key");
}


/* [VA: 0x1403ba070 | MOBILeditForensic.exe.c:601424] */
void FUN_1403ba070(longlong *param_1,undefined8 param_2,longlong param_3,longlong param_4)

{
  undefined8 *puVar1;
  char cVar2;
  longlong lVar3;
  QByteArray *this;
  QString *pQVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  undefined4 local_res18 [4];
  QChar local_c8 [8];
  QByteArray local_c0 [8];
  QByteArray *local_b8;
  undefined1 local_b0 [40];
  longlong local_88 [7];
  longlong *local_50;
  undefined8 local_48 [6];
  
  if (*(int *)(*(longlong *)(param_3 + 0x18) + 4) != 0) {
    lVar3 = FUN_1403b9ec0(param_4,(QString *)(param_3 + 0x18));
    local_50 = (longlong *)0x0;
    puVar1 = *(undefined8 **)(lVar3 + 0x38);
    if (puVar1 != (undefined8 *)0x0) {
      local_50 = (longlong *)(**(code **)*puVar1)(puVar1,local_88);
    }
    this = (QByteArray *)QByteArray::QByteArray(local_c0,(QByteArray *)(param_3 + 8));
    local_res18[0] = *(undefined4 *)(param_3 + 0x10);
    local_b8 = this;
    if (local_50 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    cVar2 = (**(code **)(*local_50 + 0x10))(local_50,local_res18,this);
    QByteArray::~QByteArray(this);
    if (cVar2 == '\0') {
      pQVar4 = (QString *)QString::QString((QString *)&local_b8,"Invoker failure: %1");
      puVar5 = FUN_140150b10((undefined1 *)local_res18,0x20);
      puVar6 = (undefined2 *)QChar::QChar(local_c8,*puVar5);
      pQVar4 = (QString *)QString::arg(pQVar4,local_b0,param_3 + 0x18,0,*puVar6);
      FUN_14010a2a0(local_48,pQVar4);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a1fe0);
    }
    if (local_50 != (longlong *)0x0) {
      (**(code **)(*local_50 + 0x20))
                (local_50,CONCAT71((int7)((ulonglong)local_88 >> 8),local_50 != local_88));
    }
  }
                    // WARNING: Could not recover jumptable at 0x0001403ba162. Too many branches
                    // WARNING: Treating indirect jump as call
  (**(code **)(*param_1 + 0x58))(param_1,0,(longlong)*(int *)(*(longlong *)(param_3 + 8) + 4));
  return;
}


/* [VA: 0x1403ba1f0 | MOBILeditForensic.exe.c:601481] */
void FUN_1403ba1f0(undefined8 param_1,longlong *param_2,longlong param_3,longlong param_4)

{
  undefined8 *puVar1;
  longlong lVar2;
  QString *pQVar3;
  undefined8 local_res8;
  QString local_res18 [8];
  undefined4 local_e8;
  undefined4 local_e4 [9];
  char local_c0 [8];
  longlong *local_b8;
  undefined4 *local_b0;
  longlong local_a8;
  undefined8 *local_a0;
  undefined4 *local_98;
  longlong local_78 [7];
  longlong *local_40;
  undefined8 local_38 [6];
  
  local_res8 = param_1;
  if (*(int *)(*(longlong *)(param_3 + 0x18) + 4) != 0) {
    local_e4[0] = 0;
    local_e8 = 0;
    lVar2 = FUN_1403b9f50(param_4,(QString *)(param_3 + 0x18));
    local_40 = (longlong *)0x0;
    puVar1 = *(undefined8 **)(lVar2 + 0x38);
    if (puVar1 != (undefined8 *)0x0) {
      local_40 = (longlong *)(**(code **)*puVar1)(puVar1,local_78);
    }
    local_c0[0] = '\x01';
    local_b8 = local_78;
    local_b0 = &local_e8;
    local_a0 = &local_res8;
    local_98 = local_e4;
    local_a8 = param_3;
    FUN_1403b8ab0(param_2,local_c0);
    if (local_40 != (longlong *)0x0) {
      (**(code **)(*local_40 + 0x20))
                (local_40,CONCAT71((int7)((ulonglong)local_78 >> 8),local_40 != local_78));
    }
    return;
  }
  pQVar3 = (QString *)QString::QString(local_res18,"Modifier in read action cannot be empty");
  FUN_14010a2a0(local_38,pQVar3);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403ba310 | MOBILeditForensic.exe.c:601532] */
void FUN_1403ba310(longlong *param_1,longlong *param_2,longlong param_3,longlong param_4)

{
  undefined4 uVar1;
  undefined8 *puVar2;
  char cVar3;
  longlong lVar4;
  QByteArray *pQVar5;
  char *pcVar6;
  QByteArray *pQVar7;
  QString *pQVar8;
  undefined1 *puVar9;
  undefined2 *puVar10;
  QString *pQVar11;
  uint uVar12;
  uint uVar13;
  undefined1 local_res18 [16];
  QByteArray local_d8 [8];
  undefined1 local_d0;
  QChar local_c8 [8];
  undefined1 local_c0 [40];
  longlong local_98 [7];
  longlong *local_60;
  undefined8 local_58 [6];
  
  pQVar11 = (QString *)(param_3 + 0x18);
  if (*(int *)(*(longlong *)pQVar11 + 4) != 0) {
    lVar4 = FUN_1403b9fe0(param_4,pQVar11);
    local_60 = (longlong *)0x0;
    puVar2 = *(undefined8 **)(lVar4 + 0x38);
    if (puVar2 != (undefined8 *)0x0) {
      local_60 = (longlong *)(**(code **)*puVar2)(puVar2,local_98);
    }
    if (local_60 == (longlong *)0x0) {
                    // WARNING: Subroutine does not return
      std::_Xbad_function_call();
    }
    cVar3 = (**(code **)(*local_60 + 0x10))(local_60,param_3 + 0x10,param_3 + 8);
    if (cVar3 == '\0') {
      pQVar8 = (QString *)QString::QString((QString *)local_d8,"Modifier failure: %1");
      puVar9 = FUN_140150b10(local_res18,0x20);
      puVar10 = (undefined2 *)QChar::QChar(local_c8,*puVar9);
      pQVar11 = (QString *)QString::arg(pQVar8,local_c0,pQVar11,0,*puVar10);
      FUN_14010a2a0(local_58,pQVar11);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a1fe0);
    }
    if (local_60 != (longlong *)0x0) {
      (**(code **)(*local_60 + 0x20))
                (local_60,CONCAT71((int7)((ulonglong)local_98 >> 8),local_60 != local_98));
    }
  }
  pQVar7 = (QByteArray *)(param_3 + 8);
  (**(code **)(*param_1 + 0x58))(param_1,0,(longlong)*(int *)(*(longlong *)pQVar7 + 4));
  uVar1 = *(undefined4 *)(param_3 + 0x10);
  QByteArray::QByteArray(local_d8);
  local_d0 = 0;
  pQVar5 = FUN_140407b90(local_d8,'\x01',*(undefined4 *)(*(longlong *)pQVar7 + 4),uVar1);
  FUN_1404081d0(param_2,pQVar5,0x1aa);
  pcVar6 = QByteArray::data(pQVar7);
  uVar13 = *(uint *)(*(longlong *)pQVar7 + 4);
  while (0 < (int)uVar13) {
    uVar12 = uVar13;
    if (0x400 < uVar13) {
      uVar12 = 0x400;
    }
    pQVar5 = FUN_1404079b0(local_d8,pcVar6,uVar12);
    FUN_1404081d0(param_2,pQVar5,0x1aa);
    pcVar6 = pcVar6 + uVar12;
    uVar13 = uVar13 - uVar12;
    (**(code **)(*param_1 + 0x60))
              (param_1,(longlong)(int)(*(int *)(*(longlong *)pQVar7 + 4) - uVar13));
  }
  (**(code **)(*param_1 + 0x60))(param_1,(longlong)*(int *)(*(longlong *)pQVar7 + 4));
  pQVar7 = FUN_140408630(local_d8);
  FUN_1404081d0(param_2,pQVar7,0x1aa);
  QByteArray::~QByteArray(local_d8);
  return;
}


/* [VA: 0x1403ba560 | MOBILeditForensic.exe.c:601614] */
longlong * FUN_1403ba560(longlong *param_1,QVariant *param_2)

{
  longlong lVar1;
  int *piVar2;
  QArrayData *pQVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  longlong *plVar7;
  QArrayData *pQVar8;
  QArrayData *pQVar9;
  QArrayData *pQVar10;
  QArrayData *local_res20;
  
  iVar5 = FUN_140394680();
  iVar6 = QVariant::userType(param_2);
  if (iVar5 == iVar6) {
    plVar7 = QVariant::constData(param_2);
    FUN_140387ee0(param_1,plVar7);
    return param_1;
  }
  local_res20 = QArrayData::sharedNull();
  bVar4 = QVariant::convert(param_2,iVar5,&local_res20);
  if (!bVar4) {
    pQVar9 = QArrayData::sharedNull();
    pQVar8 = local_res20;
    *param_1 = (longlong)pQVar9;
    if (*(int *)local_res20 != 0) {
      if (*(int *)local_res20 == -1) {
        return param_1;
      }
      LOCK();
      iVar5 = *(int *)local_res20;
      *(int *)local_res20 = *(int *)local_res20 + -1;
      UNLOCK();
      if (iVar5 != 1) {
        return param_1;
      }
    }
    pQVar10 = local_res20 +
              *(longlong *)(local_res20 + 0x10) + (longlong)*(int *)(local_res20 + 4) * 8;
    pQVar9 = local_res20 + *(longlong *)(local_res20 + 0x10);
joined_r0x0001403ba6a4:
    pQVar3 = pQVar9;
    if (pQVar3 != pQVar10) {
      pQVar9 = pQVar3 + 8;
      piVar2 = *(int **)pQVar3;
      if (*piVar2 != 0) goto code_r0x0001403ba6c0;
      goto LAB_1403ba6d3;
    }
    goto LAB_1403ba6e0;
  }
  *param_1 = (longlong)local_res20;
  pQVar8 = QArrayData::sharedNull();
  if (*(int *)pQVar8 != 0) {
    if (*(int *)pQVar8 == -1) {
      return param_1;
    }
    LOCK();
    iVar5 = *(int *)pQVar8;
    *(int *)pQVar8 = *(int *)pQVar8 + -1;
    UNLOCK();
    if (iVar5 != 1) {
      return param_1;
    }
  }
  lVar1 = *(longlong *)(pQVar8 + 0x10);
  iVar5 = *(int *)(pQVar8 + 4);
  pQVar9 = pQVar8 + lVar1;
  local_res20 = pQVar8;
joined_r0x0001403ba61e:
  pQVar10 = pQVar9;
  if (pQVar10 == pQVar8 + lVar1 + (longlong)iVar5 * 8) {
LAB_1403ba6e0:
    QArrayData::deallocate(pQVar8,8,8);
    return param_1;
  }
  pQVar9 = pQVar10 + 8;
  piVar2 = *(int **)pQVar10;
  if (*piVar2 != 0) goto code_r0x0001403ba640;
  goto LAB_1403ba653;
code_r0x0001403ba6c0:
  if (*piVar2 != -1) {
    LOCK();
    iVar5 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar5 == 1) {
LAB_1403ba6d3:
      FUN_14038ad20(pQVar3,*(QArrayData **)pQVar3);
    }
  }
  goto joined_r0x0001403ba6a4;
code_r0x0001403ba640:
  if (*piVar2 != -1) {
    LOCK();
    iVar6 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar6 == 1) {
LAB_1403ba653:
      FUN_14038ad20(pQVar10,*(QArrayData **)pQVar10);
    }
  }
  goto joined_r0x0001403ba61e;
}


/* [VA: 0x1403ba710 | MOBILeditForensic.exe.c:601724] */
undefined8 * FUN_1403ba710(undefined8 param_1,undefined8 *param_2)

{
  QTypedArrayData<> *pQVar1;
  
  pQVar1 = QString::fromAscii_helper("COM 1.0 mode",0xc);
  *param_2 = pQVar1;
  return param_2;
}


/* [VA: 0x1403ba740 | MOBILeditForensic.exe.c:601736] */
undefined8 * FUN_1403ba740(undefined8 *param_1)

{
  QObject *pQVar1;
  QString *pQVar2;
  QString *pQVar3;
  QObject *pQVar4;
  undefined8 *local_res8;
  QString local_res10 [8];
  QObject *local_res18;
  
  if ((*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) +
               0x74) < DAT_143665c48) &&
     (local_res8 = param_1, FUN_140e3681c(&DAT_143665c48), DAT_143665c48 == -1)) {
    pQVar1 = (QObject *)FUN_140e361a4(0xa8);
    pQVar4 = (QObject *)0x0;
    local_res18 = pQVar1;
    if (pQVar1 != (QObject *)0x0) {
      pQVar2 = (QString *)QString::QString(local_res10);
      pQVar3 = (QString *)QString::QString((QString *)&local_res8);
      pQVar4 = FUN_1403b8e50(pQVar1,pQVar3,pQVar2);
    }
    FUN_1403b8d30(&DAT_143665c38,(longlong *)pQVar4);
    if (pQVar1 != (QObject *)0x0) {
      QString::~QString((QString *)&local_res8);
      QString::~QString(local_res10);
    }
    atexit(FUN_1418c30a0);
    _Init_thread_footer(&DAT_143665c48);
  }
  *param_1 = 0;
  param_1[1] = 0;
  if (DAT_143665c40 != 0) {
    LOCK();
    *(int *)(DAT_143665c40 + 8) = *(int *)(DAT_143665c40 + 8) + 1;
    UNLOCK();
  }
  *param_1 = DAT_143665c38;
  param_1[1] = DAT_143665c40;
  return param_1;
}


/* [VA: 0x1403ba880 | MOBILeditForensic.exe.c:601780] */
ulonglong FUN_1403ba880(longlong param_1,longlong *param_2)

{
  QTypedArrayData<> *pQVar1;
  uint *puVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  longlong *plVar6;
  QObject *pQVar7;
  undefined8 *puVar8;
  QObject *pQVar9;
  undefined4 *puVar10;
  ulonglong uVar11;
  longlong lVar12;
  QTextStream *pQVar13;
  QTypedArrayData<> *pQVar14;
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
    pQVar7 = (QObject *)FUN_140e361a4(0xa8);
    local_90 = pQVar7;
    if (pQVar7 == (QObject *)0x0) {
      pQVar9 = (QObject *)0x0;
    }
    else {
      local_res20 = (QObject *)CONCAT44(local_res20._4_4_,2);
      QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce7cc0,(char *)local_98,"Connecting...",0);
      local_res8 = (QTypedArrayData<> *)CONCAT44(local_res8._4_4_,3);
      puVar8 = (undefined8 *)QUuid::QUuid(local_60);
      pQVar9 = FUN_1401508b0(pQVar7,puVar8,(QObject)0x1,local_98,(QObject)0x0,(QObject)0x0,
                             (undefined4 *)&local_res20,(QObject)0x0);
    }
    local_res20 = pQVar9;
    local_res8 = (QTypedArrayData<> *)FUN_140e361a4(0x18);
    if (local_res8 == (QTypedArrayData<> *)0x0) {
      pQVar14 = (QTypedArrayData<> *)0x0;
    }
    else {
      *(longlong *)local_res8 = 0;
      *(longlong *)(local_res8 + 8) = 0;
      *(undefined4 *)(local_res8 + 8) = 1;
      *(undefined4 *)(local_res8 + 0xc) = 1;
      *(undefined ***)local_res8 = std::_Ref_count<>::vftable;
      *(QObject **)(local_res8 + 0x10) = pQVar9;
      pQVar14 = local_res8;
    }
    local_70 = pQVar9;
    local_68 = pQVar14;
    if (pQVar7 != (QObject *)0x0) {
      QString::~QString(local_98);
    }
    lVar12 = *param_2;
    if (pQVar14 != (QTypedArrayData<> *)0x0) {
      LOCK();
      *(int *)(pQVar14 + 8) = *(int *)(pQVar14 + 8) + 1;
      UNLOCK();
    }
    local_90 = pQVar9;
    pQStack_88 = pQVar14;
    puVar10 = FUN_1405936c0(lVar12,local_50,(longlong *)&local_90,'\x01');
    local_80 = *puVar10;
    uStack_7c = puVar10[1];
    uStack_78 = puVar10[2];
    uStack_74 = puVar10[3];
    if (pQVar14 != (QTypedArrayData<> *)0x0) {
      LOCK();
      pQVar1 = pQVar14 + 8;
      iVar4 = *(int *)pQVar1;
      *(int *)pQVar1 = *(int *)pQVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (*(code *)**(undefined8 **)pQVar14)(pQVar14);
        LOCK();
        pQVar1 = pQVar14 + 0xc;
        iVar4 = *(int *)pQVar1;
        *(int *)pQVar1 = *(int *)pQVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*(longlong *)pQVar14 + 8))(pQVar14);
        }
      }
    }
  }
  if ((*(int *)(param_1 + 0x5c) != -1) &&
     (uVar11 = FUN_1404074c0(*(undefined8 **)(param_1 + 0xa0),*(int *)(param_1 + 0x5c)),
     (char)uVar11 != '\0')) {
    if (*param_2 != 0) {
      uVar11 = FUN_140595260(*param_2,(QUuid *)&local_80);
    }
    plVar6 = (longlong *)param_2[1];
    if (plVar6 != (longlong *)0x0) {
      LOCK();
      puVar2 = (uint *)(plVar6 + 1);
      uVar5 = *puVar2;
      uVar11 = (ulonglong)uVar5;
      *puVar2 = *puVar2 - 1;
      UNLOCK();
      if (uVar5 == 1) {
        uVar11 = (**(code **)*plVar6)(plVar6);
        LOCK();
        piVar3 = (int *)((longlong)plVar6 + 0xc);
        iVar4 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          uVar11 = (**(code **)(*plVar6 + 8))(plVar6);
        }
      }
    }
    return CONCAT71((int7)(uVar11 >> 8),1);
  }
  lVar12 = *param_2;
  if (lVar12 != 0) {
    local_res8 = QString::fromAscii_helper((char *)&PTR_143021428,0);
    FUN_140595050(lVar12,(QUuid *)&local_80,(QString *)&local_res8);
    QString::~QString((QString *)&local_res8);
  }
  lVar12 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar12,&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0xbf);
  pQVar13 = QTextStream::operator<<((QTextStream *)*puVar8,"Cannot connect to port ");
  pQVar13 = QTextStream::operator<<(pQVar13,*(int *)(param_1 + 0x5c));
  if (local_res8 != (QTypedArrayData<> *)0x0) {
    pQVar13 = (QTextStream *)(*(code *)**(undefined8 **)local_res8)(local_res8,1);
  }
  plVar6 = (longlong *)param_2[1];
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    puVar2 = (uint *)(plVar6 + 1);
    uVar5 = *puVar2;
    pQVar13 = (QTextStream *)(ulonglong)uVar5;
    *puVar2 = *puVar2 - 1;
    UNLOCK();
    if (uVar5 == 1) {
      pQVar13 = (QTextStream *)(**(code **)*plVar6)(plVar6);
      LOCK();
      piVar3 = (int *)((longlong)plVar6 + 0xc);
      iVar4 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        pQVar13 = (QTextStream *)(**(code **)(*plVar6 + 8))(plVar6);
      }
    }
  }
  return (ulonglong)pQVar13 & 0xffffffffffffff00;
}


/* [VA: 0x1403bab40 | MOBILeditForensic.exe.c:601948] */
DWORD FUN_1403bab40(undefined8 *param_1,LPVOID param_2,DWORD param_3)

{
  BOOL BVar1;
  DWORD DVar2;
  HANDLE hFile;
  DWORD local_res8 [2];
  _OVERLAPPED local_28;
  
  local_28.Internal = 0;
  local_28.InternalHigh = 0;
  local_28.u.Pointer = (PVOID)0x0;
  ResetEvent((HANDLE)param_1[2]);
  local_28.hEvent = (HANDLE)param_1[2];
  local_res8[0] = 0;
  BVar1 = ReadFile((HANDLE)*param_1,param_2,param_3,local_res8,&local_28);
  if (BVar1 == 0) {
    DVar2 = GetLastError();
    hFile = (HANDLE)*param_1;
    if (DVar2 == 0x3e5) {
      BVar1 = GetOverlappedResult(hFile,&local_28,local_res8,0);
      if (BVar1 != 0) {
        return local_res8[0];
      }
      hFile = (HANDLE)*param_1;
    }
    CancelIo(hFile);
  }
  return local_res8[0];
}


/* [VA: 0x1403babf0 | MOBILeditForensic.exe.c:601981] */
bool FUN_1403babf0(undefined8 param_1,longlong *param_2)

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
  local_res18 = QString::fromAscii_helper("HUAWEI USB COM",0xe);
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


/* [VA: 0x1403baca0 | MOBILeditForensic.exe.c:602023] */
void FUN_1403baca0(longlong param_1,QVariant *param_2,char param_3,longlong *param_4,
                  longlong param_5)

{
  int *piVar1;
  int iVar2;
  bool bVar3;
  bool bVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 uVar7;
  QString local_d8 [8];
  longlong *local_d0;
  longlong *local_c8;
  undefined4 local_c0 [2];
  longlong local_b8;
  longlong lStack_b0;
  undefined8 local_a8;
  longlong *local_a0;
  undefined8 local_78 [5];
  undefined8 local_50 [5];
  
  local_c0[0] = 0;
  lVar5 = FUN_140128a30();
  plVar6 = FUN_14053c880(lVar5,&local_a8);
  bVar3 = false;
  local_c0[0] = 1;
  uVar7 = FUN_140541250(plVar6,0x1c);
  if ((char)uVar7 == '\0') {
    lVar5 = FUN_140128a30();
    plVar6 = FUN_14053c880(lVar5,&local_d0);
    bVar3 = true;
    local_c0[0] = 3;
    uVar7 = FUN_140541250(plVar6,0x1d);
    if ((char)uVar7 == '\0') {
      bVar4 = true;
      goto LAB_1403bad36;
    }
  }
  bVar4 = false;
LAB_1403bad36:
  if ((bVar3) && (local_c8 != (longlong *)0x0)) {
    LOCK();
    plVar6 = local_c8 + 1;
    lVar5 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_c8)(local_c8);
      LOCK();
      piVar1 = (int *)((longlong)local_c8 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_c8 + 8))(local_c8);
      }
    }
  }
  if (local_a0 != (longlong *)0x0) {
    LOCK();
    plVar6 = local_a0 + 1;
    lVar5 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_a0)(local_a0);
      LOCK();
      piVar1 = (int *)((longlong)local_a0 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_a0 + 8))(local_a0);
      }
    }
  }
  if (bVar4) {
    QString::QString(local_d8,"Invalid license");
    FUN_14010a2a0(local_78,local_d8);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_78,(ThrowInfo *)&DAT_1434a1fe0);
  }
  QMetaObject::tr((QMetaObject *)&PTR_PTR_141ce7cc0,(char *)local_d8,"Step %1/%2...",0);
  local_d0 = &local_b8;
  if (param_4[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_4[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_b8 = *param_4;
  lStack_b0 = param_4[1];
  FUN_1403ba560((longlong *)local_c0,param_2);
  uVar7 = FUN_1403b9590(*(undefined8 *)(param_1 + 0xa0),(longlong *)local_c0,param_3,&local_b8,
                        param_5,local_d8);
  QString::~QString(local_d8);
  if ((char)uVar7 == '\0') {
    QString::QString((QString *)&local_d0,"Cannot switch to fastboot");
    FUN_14010a2a0(local_50,(QString *)&local_d0);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_50,(ThrowInfo *)&DAT_1434a1fe0);
  }
  FUN_140103bf0((longlong)param_4);
  return;
}


/* [VA: 0x1403baf10 | MOBILeditForensic.exe.c:602132] */
DWORD FUN_1403baf10(undefined8 *param_1,DWORD param_2)

{
  BOOL BVar1;
  DWORD DVar2;
  QMessageLogger *pQVar3;
  QDebug *pQVar4;
  int iVar5;
  DWORD local_res8 [2];
  DWORD local_res18 [4];
  _COMSTAT local_88;
  _COMSTAT local_78;
  _OVERLAPPED local_68;
  QMessageLogger local_48 [32];
  
  iVar5 = 0;
  local_res8[0] = 0;
  local_88._0_4_ = 0;
  local_88.cbInQue = 0;
  local_88.cbOutQue = 0;
  BVar1 = ClearCommError((HANDLE)*param_1,local_res8,&local_88);
  if (((BVar1 == 0) || (local_res8[0] != 0)) || (local_88.cbInQue == 0)) {
    do {
      local_68.Internal = 0;
      local_68.InternalHigh = 0;
      local_68.u.Pointer = (PVOID)0x0;
      ResetEvent((HANDLE)param_1[1]);
      local_68.hEvent = (HANDLE)param_1[1];
      local_res18[0] = 0;
      BVar1 = WaitCommEvent((HANDLE)*param_1,local_res18,&local_68);
      if (BVar1 == 0) {
        DVar2 = GetLastError();
        if (DVar2 == 0x3e5) {
          DVar2 = WaitForSingleObject(local_68.hEvent,param_2);
          if (DVar2 == 0) {
            local_res8[0] = 0;
            local_78._0_4_ = 0;
            local_78.cbInQue = 0;
            local_78.cbOutQue = 0;
            BVar1 = ClearCommError((HANDLE)*param_1,local_res8,&local_78);
            if ((BVar1 != 0) && (local_res8[0] == 0)) {
              DVar2 = local_78.cbInQue;
              goto LAB_1403bb023;
            }
            goto LAB_1403bb02b;
          }
          if (DVar2 == 0x102) {
            CancelIo((HANDLE)*param_1);
            DVar2 = FUN_1403b9e70(param_1);
            return DVar2;
          }
          pQVar3 = (QMessageLogger *)
                   QMessageLogger::QMessageLogger(local_48,(char *)0x0,0,(char *)0x0);
          pQVar4 = (QDebug *)QMessageLogger::critical(pQVar3);
          pQVar4 = QDebug::operator<<(pQVar4,"Cannot wait on data");
          pQVar4 = QDebug::operator<<(pQVar4," (");
          DVar2 = GetLastError();
          pQVar4 = QDebug::operator<<(pQVar4,DVar2);
          QDebug::operator<<(pQVar4,")");
        }
        else {
          pQVar3 = (QMessageLogger *)
                   QMessageLogger::QMessageLogger(local_48,(char *)0x0,0,(char *)0x0);
          pQVar4 = (QDebug *)QMessageLogger::critical(pQVar3);
          pQVar4 = QDebug::operator<<(pQVar4,"Waiting on data failed: ");
          QDebug::operator<<(pQVar4,DVar2);
        }
        QDebug::~QDebug((QDebug *)local_res8);
        CancelIo((HANDLE)*param_1);
        break;
      }
      local_res8[0] = 0;
      local_88._0_4_ = 0;
      local_88.cbInQue = 0;
      local_88.cbOutQue = 0;
      BVar1 = ClearCommError((HANDLE)*param_1,local_res8,&local_88);
      if ((BVar1 != 0) && (local_res8[0] == 0)) {
        DVar2 = local_88.cbInQue;
LAB_1403bb023:
        if (DVar2 != 0) {
          return DVar2;
        }
      }
LAB_1403bb02b:
      iVar5 = iVar5 + 1;
    } while (iVar5 < 2);
    local_88.cbInQue = 0;
  }
  return local_88.cbInQue;
}


/* [VA: 0x1403bb130 | MOBILeditForensic.exe.c:602225] */
undefined8 *
FUN_1403bb130(undefined8 *param_1,undefined8 *param_2,longlong param_3,QString *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  undefined8 local_88;
  longlong *plStack_80;
  longlong *local_70;
  undefined8 *local_68;
  undefined8 *local_60;
  longlong local_58 [7];
  longlong *local_20;
  
  puVar7 = (undefined8 *)FUN_140e361a4(0x60);
  if (puVar7 == (undefined8 *)0x0) {
    puVar7 = (undefined8 *)0x0;
  }
  else {
    local_70 = local_58;
    local_20 = (longlong *)0x0;
    puVar4 = *(undefined8 **)(param_3 + 0x38);
    if (puVar4 != (undefined8 *)0x0) {
      local_20 = (longlong *)(**(code **)*puVar4)(puVar4,local_58);
    }
    local_70 = local_58;
    if (param_2[1] != 0) {
      LOCK();
      piVar1 = (int *)(param_2[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_88 = *param_2;
    plStack_80 = (longlong *)param_2[1];
    local_68 = &local_88;
    *puVar7 = 0;
    puVar7[1] = 0;
    if (plStack_80 != (longlong *)0x0) {
      LOCK();
      *(int *)(plStack_80 + 1) = (int)plStack_80[1] + 1;
      UNLOCK();
    }
    *puVar7 = local_88;
    puVar7[1] = plStack_80;
    local_60 = puVar7 + 2;
    puVar7[9] = 0;
    if (local_20 != (longlong *)0x0) {
      uVar8 = (**(code **)*local_20)(local_20,local_60);
      puVar7[9] = uVar8;
    }
    QString::QString((QString *)(puVar7 + 10),param_4);
    plVar6 = plStack_80;
    puVar7[0xb] = 0;
    if (plStack_80 != (longlong *)0x0) {
      LOCK();
      plVar2 = plStack_80 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plStack_80)(plStack_80);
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
    if (local_20 != (longlong *)0x0) {
      (**(code **)(*local_20 + 0x20))
                (local_20,CONCAT71((int7)((ulonglong)local_58 >> 8),local_20 != local_58));
    }
  }
  *param_1 = puVar7;
  return param_1;
}


/* [VA: 0x1403bb2c0 | MOBILeditForensic.exe.c:602313] */
undefined8 *
FUN_1403bb2c0(undefined8 *param_1,undefined8 *param_2,longlong *param_3,QString *param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  void *pvVar5;
  longlong *plVar6;
  longlong lVar7;
  undefined8 *puVar8;
  void *local_48 [2];
  
  *param_1 = 0;
  puVar8 = FUN_1403bb130(local_48,param_2,(longlong)param_3,param_4);
  uVar4 = *puVar8;
  *puVar8 = 0;
  pvVar5 = (void *)*param_1;
  *param_1 = uVar4;
  if (pvVar5 != (void *)0x0) {
    puVar8 = *(undefined8 **)((longlong)pvVar5 + 0x58);
    if (puVar8 != (undefined8 *)0x0) {
      (**(code **)*puVar8)(puVar8,1);
    }
    QString::~QString((QString *)((longlong)pvVar5 + 0x50));
    plVar6 = *(longlong **)((longlong)pvVar5 + 0x48);
    if (plVar6 != (longlong *)0x0) {
      (**(code **)(*plVar6 + 0x20))(plVar6,plVar6 != (longlong *)((longlong)pvVar5 + 0x10));
      *(undefined8 *)((longlong)pvVar5 + 0x48) = 0;
    }
    plVar6 = *(longlong **)((longlong)pvVar5 + 8);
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
    thunk_FUN_140e3676c(pvVar5);
  }
  if (local_48[0] != (void *)0x0) {
    FUN_1403bbca0(local_48,local_48[0]);
  }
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
  plVar6 = (longlong *)param_3[7];
  if (plVar6 != (longlong *)0x0) {
    (**(code **)(*plVar6 + 0x20))(plVar6,plVar6 != param_3);
    param_3[7] = 0;
  }
  return param_1;
}


/* [VA: 0x1403de380 | MOBILeditForensic.exe.c:628087] */
QByteArray * FUN_1403de380(longlong param_1,QByteArray *param_2)

{
  int *piVar1;
  int iVar2;
  __uint64 *p_Var3;
  longlong lVar4;
  QString *pQVar5;
  undefined2 *puVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  QTextStream *this;
  undefined8 *local_res8;
  QChar local_res18 [8];
  QByteArray local_res20 [8];
  undefined8 in_stack_ffffffffffffff68;
  undefined8 uVar9;
  undefined4 uVar10;
  QTypedArrayData<> *local_80;
  undefined1 local_78 [8];
  QString local_70 [16];
  undefined8 local_60;
  longlong *local_58;
  undefined **local_50 [3];
  QByteArray local_38 [16];
  
  if (*(uint *)(*(longlong *)(param_1 + 0x30) + 4) < 0x28) {
    QByteArray::QByteArray(param_2);
  }
  else {
    p_Var3 = (__uint64 *)QByteArray::data((QByteArray *)(param_1 + 0x30));
    lVar4 = FUN_140399190((longlong *)(param_1 + 0x20));
    pQVar5 = (QString *)QString::QString((QString *)&local_res8);
    FUN_140bd8610(lVar4,pQVar5,(QByteArray *)(param_1 + 0x30));
    QString::~QString((QString *)&local_res8);
    FUN_140301020(local_50);
    local_50[0] = qdrvman::CByteArrayOutputStream::vftable;
    QByteArray::QByteArray(local_38);
    lVar4 = FUN_140399190((longlong *)(param_1 + 0x20));
    local_80 = QString::fromAscii_helper("getvar:rescue_version%1%2",0x19);
    puVar6 = (undefined2 *)QChar::QChar((QChar *)&local_res8,0x20);
    uVar9 = CONCAT62((int6)((ulonglong)in_stack_ffffffffffffff68 >> 0x10),*puVar6);
    pQVar5 = (QString *)QString::arg((QString *)&local_80,local_70,0,0,uVar9);
    uVar10 = (undefined4)((ulonglong)uVar9 >> 0x20);
    puVar6 = (undefined2 *)QChar::QChar(local_res18,0x20);
    pQVar5 = (QString *)QString::arg(pQVar5,local_78,p_Var3[1],0,CONCAT44(uVar10,10),*puVar6);
    puVar7 = FUN_140bba5a0(lVar4,&local_60,0x22,pQVar5,local_50);
    (**(code **)(*(longlong *)*puVar7 + 0xa8))();
    if (local_58 != (longlong *)0x0) {
      LOCK();
      plVar8 = local_58 + 1;
      lVar4 = *plVar8;
      *(int *)plVar8 = (int)*plVar8 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)*local_58)(local_58);
        LOCK();
        piVar1 = (int *)((longlong)local_58 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*local_58 + 8))(local_58);
        }
      }
    }
    QString::~QString(local_70);
    QString::~QString((QString *)&local_80);
    QByteArray::QByteArray(local_res20,local_38);
    plVar8 = (longlong *)QByteArray::data(local_res20);
    if ((*plVar8 == -1) || (plVar8[1] == 0)) {
      lVar4 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar4,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinCryptoEngine.cpp"
                             ,0x6a);
      this = QTextStream::operator<<((QTextStream *)*puVar7,"Command failed: ");
      QTextStream::operator<<(this,*p_Var3);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      QByteArray::QByteArray(param_2);
    }
    else {
      QByteArray::QByteArray((QByteArray *)&local_res8,local_38);
      QByteArray::mid((QByteArray *)&local_res8,(int)param_2,0x10);
      QByteArray::~QByteArray((QByteArray *)&local_res8);
    }
    QByteArray::~QByteArray(local_res20);
    QByteArray::~QByteArray(local_38);
    FUN_140301040(local_50);
  }
  return param_2;
}


/* [VA: 0x1403de600 | MOBILeditForensic.exe.c:628183] */
QByteArray *
FUN_1403de600(longlong param_1,QByteArray *param_2,undefined8 param_3,longlong *param_4)

{
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QByteArray *pQVar4;
  QByteArray *pQVar5;
  QByteArray local_res20 [8];
  undefined8 *local_98;
  QByteArray local_90 [8];
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  longlong lStack_70;
  longlong local_68;
  QByteArray local_58 [16];
  undefined8 local_48;
  undefined8 uStack_40;
  undefined8 local_38;
  longlong lStack_30;
  longlong local_28;
  
  QByteArray::QByteArray(local_res20);
  lVar2 = *param_4;
  if (*(int *)(lVar2 + 4) == 1) {
    pQVar4 = (QByteArray *)(*(longlong *)(lVar2 + 0x10) + lVar2);
    local_88 = 0x1003;
    uStack_80 = 0x10;
    local_78 = 1;
    lStack_70 = 0;
    local_68 = (longlong)*(int *)(*(longlong *)pQVar4 + 4);
    QByteArray::operator=(local_res20,pQVar4);
  }
  else {
    if (*(int *)(lVar2 + 4) != 2) {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_98,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinCryptoEngine.cpp"
                             ,0x86);
      QTextStream::operator<<((QTextStream *)*puVar3,"Missing seed to derive key");
      if (local_98 != (undefined8 *)0x0) {
        (**(code **)*local_98)(local_98,1);
      }
      QByteArray::QByteArray(param_2);
      goto LAB_1403de7fb;
    }
    pQVar5 = (QByteArray *)(*(longlong *)(lVar2 + 0x10) + lVar2);
    iVar1 = *(int *)(*(longlong *)(pQVar5 + 8) + 4);
    lStack_70 = (longlong)iVar1;
    local_88 = 0x1003;
    uStack_80 = 0x10;
    local_78 = 0;
    local_68 = (longlong)(*(int *)(*(longlong *)pQVar5 + 4) + iVar1);
    pQVar4 = (QByteArray *)QByteArray::QByteArray(local_90,pQVar5 + 8);
    pQVar4 = QByteArray::append(pQVar4,pQVar5);
    QByteArray::QByteArray((QByteArray *)&local_98,pQVar4);
    QByteArray::~QByteArray(local_90);
    QByteArray::operator=(local_res20,(QByteArray *)&local_98);
    QByteArray::~QByteArray((QByteArray *)&local_98);
  }
  local_48 = local_88;
  local_38 = local_78;
  lStack_30 = lStack_70;
  local_28 = local_68;
  uStack_40 = 0x20;
  pQVar4 = (QByteArray *)QByteArray::QByteArray(local_58,(char *)&local_48,0x28);
  pQVar4 = (QByteArray *)QByteArray::QByteArray(local_90,pQVar4);
  pQVar4 = QByteArray::append(pQVar4,local_res20);
  QByteArray::QByteArray((QByteArray *)&local_98,pQVar4);
  QByteArray::~QByteArray(local_90);
  QByteArray::~QByteArray(local_58);
  QByteArray::operator=((QByteArray *)(param_1 + 0x30),(QByteArray *)&local_98);
  QByteArray::~QByteArray((QByteArray *)&local_98);
  FUN_1403de380(param_1,param_2);
LAB_1403de7fb:
  QByteArray::~QByteArray(local_res20);
  return param_2;
}


/* [VA: 0x1403de820 | MOBILeditForensic.exe.c:628266] */
void FUN_1403de820(longlong param_1,undefined8 param_2)

{
  QByteArray *pQVar1;
  QString *pQVar2;
  QTypedArrayData<> *local_res8;
  QByteArray local_res10 [8];
  QByteArray local_res18 [8];
  QByteArray local_res20 [8];
  QString local_a8 [16];
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  char local_68 [16];
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  
  local_98 = 0x1001;
  local_88 = 0;
  uStack_80 = 0;
  uStack_90 = 0x30;
  local_78 = 0;
  QByteArray::QByteArray((QByteArray *)&local_res8,(char *)&local_98,0x28);
  QByteArray::operator=((QByteArray *)(param_1 + 0x30),(QByteArray *)&local_res8);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  pQVar1 = FUN_1403de380(param_1,local_res20);
  QByteArray::toHex(pQVar1);
  pQVar2 = (QString *)QString::fromUtf8(local_res10);
  QJsonValue::QJsonValue((QJsonValue *)&local_98,pQVar2);
  local_res8 = QString::fromAscii_helper("ufs_master_key",0xe);
  QJsonObject::insert((QJsonObject *)(param_1 + 8),local_a8,(QJsonValue *)&local_res8);
  QString::~QString((QString *)&local_res8);
  QJsonValue::~QJsonValue((QJsonValue *)&local_98);
  QString::~QString((QString *)local_res10);
  QByteArray::~QByteArray(local_res18);
  QByteArray::~QByteArray(local_res20);
  local_98 = 0x1002;
  uStack_90 = 0x780;
  uStack_80 = 0;
  local_78 = 0;
  local_68[0] = '\x02';
  local_68[1] = '\x10';
  local_68[2] = '\0';
  local_68[3] = '\0';
  local_68[4] = '\0';
  local_68[5] = '\0';
  local_68[6] = '\0';
  local_68[7] = '\0';
  uStack_50 = 0;
  local_68[8] = -0x70;
  local_68[9] = '\a';
  local_68[10] = '\0';
  local_68[0xb] = '\0';
  local_68[0xc] = '\0';
  local_68[0xd] = '\0';
  local_68[0xe] = '\0';
  local_68[0xf] = '\0';
  local_48 = 0;
  local_88 = param_2;
  local_58 = param_2;
  QByteArray::QByteArray((QByteArray *)&local_res8,local_68,0x28);
  QByteArray::operator=((QByteArray *)(param_1 + 0x30),(QByteArray *)&local_res8);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  pQVar1 = FUN_1403de380(param_1,local_res20);
  QByteArray::toHex(pQVar1);
  pQVar2 = (QString *)QString::fromUtf8(local_res10);
  QJsonValue::QJsonValue((QJsonValue *)&local_98,pQVar2);
  local_res8 = QString::fromAscii_helper("ufs_keys",8);
  QJsonObject::insert((QJsonObject *)(param_1 + 8),local_a8,(QJsonValue *)&local_res8);
  QString::~QString((QString *)&local_res8);
  QJsonValue::~QJsonValue((QJsonValue *)&local_98);
  QString::~QString((QString *)local_res10);
  QByteArray::~QByteArray(local_res18);
  QByteArray::~QByteArray(local_res20);
  return;
}


/* [VA: 0x1403dea40 | MOBILeditForensic.exe.c:628348] */
undefined1 FUN_1403dea40(void)

{
  return 1;
}


/* [VA: 0x1403dea50 | MOBILeditForensic.exe.c:628356] */
void FUN_1403dea50(longlong param_1,QString *param_2)

{
  QByteArray *pQVar1;
  QByteArray local_res8 [8];
  QByteArray local_res10 [8];
  QByteArray local_res18 [8];
  QByteArray local_res20 [8];
  QByteArray local_58 [16];
  char local_48 [32];
  longlong local_28;
  
  pQVar1 = (QByteArray *)QString::toUtf8(param_2);
  pQVar1 = (QByteArray *)QByteArray::QByteArray(local_res18,pQVar1);
  pQVar1 = QByteArray::append(pQVar1,'\0');
  QByteArray::QByteArray(local_res10,pQVar1);
  QByteArray::~QByteArray(local_res18);
  local_48[0] = '\0';
  local_48[1] = '\x10';
  local_48[2] = '\0';
  local_48[3] = '\0';
  local_48[4] = '\0';
  local_48[5] = '\0';
  local_48[6] = '\0';
  local_48[7] = '\0';
  local_48[0x10] = '\0';
  local_48[0x11] = '\0';
  local_48[0x12] = '\0';
  local_48[0x13] = '\0';
  local_48[0x14] = '\0';
  local_48[0x15] = '\0';
  local_48[0x16] = '\0';
  local_48[0x17] = '\0';
  local_48[0x18] = '\0';
  local_48[0x19] = '\0';
  local_48[0x1a] = '\0';
  local_48[0x1b] = '\0';
  local_48[0x1c] = '\0';
  local_48[0x1d] = '\0';
  local_48[0x1e] = '\0';
  local_48[0x1f] = '\0';
  local_28 = (longlong)*(int *)(*(longlong *)param_2 + 4) + 1;
  local_48[8] = '\x10';
  local_48[9] = '\0';
  local_48[10] = '\0';
  local_48[0xb] = '\0';
  local_48[0xc] = '\0';
  local_48[0xd] = '\0';
  local_48[0xe] = '\0';
  local_48[0xf] = '\0';
  pQVar1 = (QByteArray *)QByteArray::QByteArray(local_res20,local_48,0x28);
  pQVar1 = (QByteArray *)QByteArray::QByteArray(local_res18,pQVar1);
  pQVar1 = QByteArray::append(pQVar1,local_res10);
  QByteArray::QByteArray(local_res8,pQVar1);
  QByteArray::~QByteArray(local_res18);
  QByteArray::~QByteArray(local_res20);
  QByteArray::operator=((QByteArray *)(param_1 + 0x30),local_res8);
  QByteArray::~QByteArray(local_res8);
  QByteArray::~QByteArray(local_res10);
  QByteArray::~QByteArray(local_58);
  return;
}


/* [VA: 0x1403deb90 | MOBILeditForensic.exe.c:628421] */
QByteArray * FUN_1403deb90(longlong param_1,QByteArray *param_2,undefined8 param_3,longlong param_4)

{
  char *pcVar1;
  
  pcVar1 = QByteArray::data((QByteArray *)(param_1 + 0x30));
  *(longlong *)(pcVar1 + 8) = param_4 + 0x10;
  *(undefined8 *)(pcVar1 + 0x10) = param_3;
  *(longlong *)(pcVar1 + 0x18) = param_4;
  FUN_1403de380(param_1,param_2);
  return param_2;
}


/* [VA: 0x1403debf0 | MOBILeditForensic.exe.c:628436] */
void FUN_1403debf0(longlong param_1,bool param_2)

{
  QTypedArrayData<> *local_res8 [4];
  QString local_38 [16];
  QJsonValue local_28 [32];
  
  QJsonValue::QJsonValue(local_28,param_2);
  local_res8[0] = QString::fromAscii_helper("fbe2_ca_mk",10);
  QJsonObject::insert((QJsonObject *)(param_1 + 8),local_38,(QJsonValue *)local_res8);
  QString::~QString((QString *)local_res8);
  QJsonValue::~QJsonValue(local_28);
  return;
}


/* [VA: 0x1403dec60 | MOBILeditForensic.exe.c:628453] */
void FUN_1403dec60(longlong param_1,int param_2)

{
  QTypedArrayData<> *local_res8 [4];
  QString local_38 [16];
  QJsonValue local_28 [32];
  
  QJsonValue::QJsonValue(local_28,param_2);
  local_res8[0] = QString::fromAscii_helper("ufs_keys_algorithm",0x12);
  QJsonObject::insert((QJsonObject *)(param_1 + 8),local_38,(QJsonValue *)local_res8);
  QString::~QString((QString *)local_res8);
  QJsonValue::~QJsonValue(local_28);
  return;
}


/* [VA: 0x1403decd0 | MOBILeditForensic.exe.c:628470] */
undefined8 FUN_1403decd0(void)

{
  return 1;
}


/* [VA: 0x1403dece0 | MOBILeditForensic.exe.c:628478] */
undefined8 * FUN_1403dece0(undefined8 *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  QByteArray *this;
  
  uVar1 = *param_2;
  *param_2 = 0;
  this = (QByteArray *)*param_1;
  *param_1 = uVar1;
  if (this != (QByteArray *)0x0) {
    FUN_1403e0d10((longlong)(this + 0x58));
    FUN_1403e0d10((longlong)(this + 0x18));
    QByteArray::~QByteArray(this + 0x10);
    QByteArray::~QByteArray(this + 8);
    QByteArray::~QByteArray(this);
    thunk_FUN_140e3676c(this);
  }
  return param_1;
}


/* [VA: 0x1403ded50 | MOBILeditForensic.exe.c:628501] */
void FUN_1403ded50(undefined8 *param_1,ulonglong param_2,undefined8 *param_3,longlong *param_4)

{
  longlong *plVar1;
  undefined8 *puVar2;
  code *pcVar3;
  ulonglong uVar4;
  undefined8 *puVar5;
  ulonglong *puVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  
  if (param_2 != 0) {
    if (0xaaaaaaaaaaaaaaa < param_2) {
      FUN_1403e55f0();
      pcVar3 = (code *)swi(3);
      (*pcVar3)();
      return;
    }
    uVar4 = param_2 * 0x18;
    puVar6 = (ulonglong *)0x0;
    if (uVar4 != 0) {
      if (uVar4 < 0x1000) {
        puVar6 = (ulonglong *)FUN_140e361a4(uVar4);
      }
      else {
        if (uVar4 + 0x27 <= uVar4) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        uVar4 = FUN_140e361a4(uVar4 + 0x27);
        if (uVar4 == 0) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        puVar6 = (ulonglong *)(uVar4 + 0x27 & 0xffffffffffffffe0);
        puVar6[-1] = uVar4;
      }
    }
    *param_1 = puVar6;
    param_1[1] = puVar6;
    param_1[2] = puVar6 + param_2 * 3;
    plVar1 = (longlong *)*param_4;
    for (plVar8 = (longlong *)*param_3; plVar8 != plVar1; plVar8 = plVar8 + 3) {
      *puVar6 = 0;
      puVar6[1] = 0;
      puVar6[2] = 0;
      uVar4 = plVar8[1] - *plVar8 >> 5;
      if (uVar4 != 0) {
        FUN_1403e4200(puVar6,uVar4);
        puVar7 = (undefined8 *)*puVar6;
        puVar2 = (undefined8 *)plVar8[1];
        for (puVar5 = (undefined8 *)*plVar8; puVar5 != puVar2; puVar5 = puVar5 + 4) {
          FUN_140293c50(puVar7,puVar5);
          puVar7 = puVar7 + 4;
        }
        puVar6[1] = (ulonglong)puVar7;
      }
      puVar6 = puVar6 + 3;
    }
    param_1[1] = puVar6;
  }
  return;
}


/* [VA: 0x1403deed0 | MOBILeditForensic.exe.c:628568] */
longlong FUN_1403deed0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x1403def00 | MOBILeditForensic.exe.c:628577] */
undefined8 * FUN_1403def00(longlong *param_1,void *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  longlong lVar3;
  void *pvVar4;
  code *pcVar5;
  longlong lVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined8 *_Dst;
  void *pvVar9;
  undefined8 *puVar10;
  size_t _Size;
  
  lVar3 = *param_1;
  lVar6 = param_1[1] - lVar3 >> 3;
  if (lVar6 == 0x1fffffffffffffff) {
    FUN_1403e55d0();
    pcVar5 = (code *)swi(3);
    puVar10 = (undefined8 *)(*pcVar5)();
    return puVar10;
  }
  uVar1 = lVar6 + 1;
  uVar7 = param_1[2] - lVar3 >> 3;
  if (0x1fffffffffffffff - (uVar7 >> 1) < uVar7) {
LAB_1403df084:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar7 = (uVar7 >> 1) + uVar7;
  uVar8 = uVar1;
  if (uVar1 <= uVar7) {
    uVar8 = uVar7;
  }
  if (0x1fffffffffffffff < uVar8) goto LAB_1403df084;
  uVar7 = uVar8 * 8;
  if (uVar7 == 0) {
    puVar10 = (undefined8 *)0x0;
  }
  else if (uVar7 < 0x1000) {
    puVar10 = (undefined8 *)FUN_140e361a4(uVar7);
  }
  else {
    if (uVar7 + 0x27 <= uVar7) goto LAB_1403df084;
    lVar6 = FUN_140e361a4(uVar7 + 0x27);
    if (lVar6 == 0) goto LAB_1403df07d;
    puVar10 = (undefined8 *)(lVar6 + 0x27U & 0xffffffffffffffe0);
    puVar10[-1] = lVar6;
  }
  puVar2 = puVar10 + ((longlong)param_2 - lVar3 >> 3);
  *puVar2 = *param_3;
  pvVar4 = (void *)*param_1;
  if (param_2 == (void *)param_1[1]) {
    _Size = param_1[1] - (longlong)pvVar4;
    _Dst = puVar10;
    param_2 = pvVar4;
  }
  else {
    memmove(puVar10,pvVar4,(longlong)param_2 - (longlong)pvVar4);
    _Dst = puVar2 + 1;
    _Size = param_1[1] - (longlong)param_2;
  }
  memmove(_Dst,param_2,_Size);
  pvVar4 = (void *)*param_1;
  if (pvVar4 != (void *)0x0) {
    pvVar9 = pvVar4;
    if ((0xfff < (param_1[2] - (longlong)pvVar4 & 0xfffffffffffffff8U)) &&
       (pvVar9 = *(void **)((longlong)pvVar4 + -8),
       0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar9)))) {
LAB_1403df07d:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar9);
  }
  *param_1 = (longlong)puVar10;
  param_1[1] = (longlong)(puVar10 + uVar1);
  param_1[2] = (longlong)(puVar10 + uVar8);
  return puVar2;
}


/* [VA: 0x1403df090 | MOBILeditForensic.exe.c:628662] */
void FUN_1403df090(undefined8 param_1,undefined8 *param_2)

{
  longlong *plVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  *(undefined8 *)param_2[1] = 0;
  puVar3 = (undefined8 *)*param_2;
  while (puVar3 != (undefined8 *)0x0) {
    plVar1 = (longlong *)puVar3[10];
    puVar2 = (undefined8 *)*puVar3;
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != puVar3 + 3);
      puVar3[10] = 0;
    }
    QString::~QString((QString *)(puVar3 + 2));
    thunk_FUN_140e3676c(puVar3);
    puVar3 = puVar2;
  }
  return;
}


/* [VA: 0x1403df120 | MOBILeditForensic.exe.c:628687] */
void FUN_1403df120(undefined8 param_1,undefined8 *param_2)

{
  longlong *plVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  *(undefined8 *)param_2[1] = 0;
  puVar3 = (undefined8 *)*param_2;
  while (puVar3 != (undefined8 *)0x0) {
    plVar1 = (longlong *)puVar3[10];
    puVar2 = (undefined8 *)*puVar3;
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != puVar3 + 3);
      puVar3[10] = 0;
    }
    QString::~QString((QString *)(puVar3 + 2));
    thunk_FUN_140e3676c(puVar3);
    puVar3 = puVar2;
  }
  return;
}


/* [VA: 0x1403df1b0 | MOBILeditForensic.exe.c:628712] */
void FUN_1403df1b0(undefined8 param_1,undefined8 *param_2)

{
  longlong *plVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  *(undefined8 *)param_2[1] = 0;
  puVar3 = (undefined8 *)*param_2;
  while (puVar3 != (undefined8 *)0x0) {
    plVar1 = (longlong *)puVar3[10];
    puVar2 = (undefined8 *)*puVar3;
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != puVar3 + 3);
      puVar3[10] = 0;
    }
    QString::~QString((QString *)(puVar3 + 2));
    thunk_FUN_140e3676c(puVar3);
    puVar3 = puVar2;
  }
  return;
}


/* [VA: 0x1403df240 | MOBILeditForensic.exe.c:628737] */
undefined8 * FUN_1403df240(float *param_1,undefined8 *param_2,QString *param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  bool bVar4;
  uint uVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  longlong lVar8;
  ulonglong uVar9;
  undefined8 *puVar10;
  ulonglong uVar11;
  float fVar12;
  
  uVar5 = qHash(param_3,0x784ff0a);
  uVar7 = (ulonglong)uVar5;
  puVar6 = *(undefined8 **)
            (*(longlong *)(param_1 + 6) + 8 + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
  puVar10 = *(undefined8 **)(param_1 + 2);
  if (puVar6 != puVar10) {
    puVar2 = *(undefined8 **)
              (*(longlong *)(param_1 + 6) + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
    bVar4 = operator==(param_3,(QString *)(puVar6 + 2));
    puVar10 = puVar6;
    while( true ) {
      if (bVar4) {
        *param_2 = puVar10;
        *(undefined1 *)(param_2 + 1) = 0;
        return param_2;
      }
      if (puVar10 == puVar2) break;
      puVar10 = (undefined8 *)puVar10[1];
      bVar4 = operator==(param_3,(QString *)(puVar10 + 2));
    }
  }
  if (*(longlong *)(param_1 + 4) == 0x2e8ba2e8ba2e8ba) {
                    // WARNING: Subroutine does not return
    std::_Xlength_error("unordered_map/set too long");
  }
  puVar6 = (undefined8 *)FUN_140e361a4(0x58);
  QString::QString((QString *)(puVar6 + 2),param_3);
  puVar6[10] = 0;
  uVar1 = *(ulonglong *)(param_1 + 0xe);
  if (*param_1 < (float)(*(longlong *)(param_1 + 4) + 1) / (float)uVar1) {
    fVar12 = ceilf((float)(*(longlong *)(param_1 + 4) + 1) / *param_1);
    lVar8 = 0;
    if ((9.223372e+18 <= fVar12) && (fVar12 = fVar12 - 9.223372e+18, fVar12 < 9.223372e+18)) {
      lVar8 = -0x8000000000000000;
    }
    uVar9 = 8;
    if (8 < (ulonglong)((longlong)fVar12 + lVar8)) {
      uVar9 = (longlong)fVar12 + lVar8;
    }
    uVar11 = uVar1;
    if ((uVar1 < uVar9) && ((0x1ff < uVar1 || (uVar11 = uVar1 * 8, uVar1 * 8 < uVar9)))) {
      uVar11 = uVar9;
    }
    FUN_1403e4610((longlong)param_1,uVar11);
    puVar2 = *(undefined8 **)
              (*(longlong *)(param_1 + 6) + 8 + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
    puVar10 = *(undefined8 **)(param_1 + 2);
    if (puVar2 != puVar10) {
      puVar3 = *(undefined8 **)
                (*(longlong *)(param_1 + 6) + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
      bVar4 = operator==((QString *)(puVar6 + 2),(QString *)(puVar2 + 2));
      puVar10 = puVar2;
      while (!bVar4) {
        if (puVar10 == puVar3) goto LAB_1403df486;
        puVar10 = (undefined8 *)puVar10[1];
        bVar4 = operator==((QString *)(puVar6 + 2),(QString *)(puVar10 + 2));
      }
      puVar10 = (undefined8 *)*puVar10;
    }
  }
LAB_1403df486:
  puVar2 = (undefined8 *)puVar10[1];
  *(longlong *)(param_1 + 4) = *(longlong *)(param_1 + 4) + 1;
  *puVar6 = puVar10;
  puVar6[1] = puVar2;
  *puVar2 = puVar6;
  puVar10[1] = puVar6;
  lVar8 = *(longlong *)(param_1 + 6);
  uVar7 = *(ulonglong *)(param_1 + 0xc) & uVar7;
  puVar3 = *(undefined8 **)(lVar8 + uVar7 * 0x10);
  if (puVar3 == *(undefined8 **)(param_1 + 2)) {
    *(undefined8 **)(lVar8 + uVar7 * 0x10) = puVar6;
  }
  else {
    if (puVar3 == puVar10) {
      *(undefined8 **)(lVar8 + uVar7 * 0x10) = puVar6;
      goto LAB_1403df4e6;
    }
    if (*(undefined8 **)(lVar8 + 8 + uVar7 * 0x10) != puVar2) goto LAB_1403df4e6;
  }
  *(undefined8 **)(lVar8 + 8 + uVar7 * 0x10) = puVar6;
LAB_1403df4e6:
  *param_2 = puVar6;
  *(undefined1 *)(param_2 + 1) = 1;
  return param_2;
}


/* [VA: 0x1403df500 | MOBILeditForensic.exe.c:628842] */
undefined8 * FUN_1403df500(float *param_1,undefined8 *param_2,QString *param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  bool bVar4;
  uint uVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  longlong lVar8;
  ulonglong uVar9;
  undefined8 *puVar10;
  ulonglong uVar11;
  float fVar12;
  
  uVar5 = qHash(param_3,0x784ff0a);
  uVar7 = (ulonglong)uVar5;
  puVar6 = *(undefined8 **)
            (*(longlong *)(param_1 + 6) + 8 + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
  puVar10 = *(undefined8 **)(param_1 + 2);
  if (puVar6 != puVar10) {
    puVar2 = *(undefined8 **)
              (*(longlong *)(param_1 + 6) + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
    bVar4 = operator==(param_3,(QString *)(puVar6 + 2));
    puVar10 = puVar6;
    while( true ) {
      if (bVar4) {
        *param_2 = puVar10;
        *(undefined1 *)(param_2 + 1) = 0;
        return param_2;
      }
      if (puVar10 == puVar2) break;
      puVar10 = (undefined8 *)puVar10[1];
      bVar4 = operator==(param_3,(QString *)(puVar10 + 2));
    }
  }
  if (*(longlong *)(param_1 + 4) == 0x2e8ba2e8ba2e8ba) {
                    // WARNING: Subroutine does not return
    std::_Xlength_error("unordered_map/set too long");
  }
  puVar6 = (undefined8 *)FUN_140e361a4(0x58);
  QString::QString((QString *)(puVar6 + 2),param_3);
  puVar6[10] = 0;
  uVar1 = *(ulonglong *)(param_1 + 0xe);
  if (*param_1 < (float)(*(longlong *)(param_1 + 4) + 1) / (float)uVar1) {
    fVar12 = ceilf((float)(*(longlong *)(param_1 + 4) + 1) / *param_1);
    lVar8 = 0;
    if ((9.223372e+18 <= fVar12) && (fVar12 = fVar12 - 9.223372e+18, fVar12 < 9.223372e+18)) {
      lVar8 = -0x8000000000000000;
    }
    uVar9 = 8;
    if (8 < (ulonglong)((longlong)fVar12 + lVar8)) {
      uVar9 = (longlong)fVar12 + lVar8;
    }
    uVar11 = uVar1;
    if ((uVar1 < uVar9) && ((0x1ff < uVar1 || (uVar11 = uVar1 * 8, uVar1 * 8 < uVar9)))) {
      uVar11 = uVar9;
    }
    FUN_1403e47d0((longlong)param_1,uVar11);
    puVar2 = *(undefined8 **)
              (*(longlong *)(param_1 + 6) + 8 + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
    puVar10 = *(undefined8 **)(param_1 + 2);
    if (puVar2 != puVar10) {
      puVar3 = *(undefined8 **)
                (*(longlong *)(param_1 + 6) + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
      bVar4 = operator==((QString *)(puVar6 + 2),(QString *)(puVar2 + 2));
      puVar10 = puVar2;
      while (!bVar4) {
        if (puVar10 == puVar3) goto LAB_1403df746;
        puVar10 = (undefined8 *)puVar10[1];
        bVar4 = operator==((QString *)(puVar6 + 2),(QString *)(puVar10 + 2));
      }
      puVar10 = (undefined8 *)*puVar10;
    }
  }
LAB_1403df746:
  puVar2 = (undefined8 *)puVar10[1];
  *(longlong *)(param_1 + 4) = *(longlong *)(param_1 + 4) + 1;
  *puVar6 = puVar10;
  puVar6[1] = puVar2;
  *puVar2 = puVar6;
  puVar10[1] = puVar6;
  lVar8 = *(longlong *)(param_1 + 6);
  uVar7 = *(ulonglong *)(param_1 + 0xc) & uVar7;
  puVar3 = *(undefined8 **)(lVar8 + uVar7 * 0x10);
  if (puVar3 == *(undefined8 **)(param_1 + 2)) {
    *(undefined8 **)(lVar8 + uVar7 * 0x10) = puVar6;
  }
  else {
    if (puVar3 == puVar10) {
      *(undefined8 **)(lVar8 + uVar7 * 0x10) = puVar6;
      goto LAB_1403df7a6;
    }
    if (*(undefined8 **)(lVar8 + 8 + uVar7 * 0x10) != puVar2) goto LAB_1403df7a6;
  }
  *(undefined8 **)(lVar8 + 8 + uVar7 * 0x10) = puVar6;
LAB_1403df7a6:
  *param_2 = puVar6;
  *(undefined1 *)(param_2 + 1) = 1;
  return param_2;
}


/* [VA: 0x1403df7c0 | MOBILeditForensic.exe.c:628947] */
undefined8 * FUN_1403df7c0(float *param_1,undefined8 *param_2,QString *param_3)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  bool bVar4;
  uint uVar5;
  undefined8 *puVar6;
  ulonglong uVar7;
  longlong lVar8;
  ulonglong uVar9;
  undefined8 *puVar10;
  ulonglong uVar11;
  float fVar12;
  
  uVar5 = qHash(param_3,0x784ff0a);
  uVar7 = (ulonglong)uVar5;
  puVar6 = *(undefined8 **)
            (*(longlong *)(param_1 + 6) + 8 + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
  puVar10 = *(undefined8 **)(param_1 + 2);
  if (puVar6 != puVar10) {
    puVar2 = *(undefined8 **)
              (*(longlong *)(param_1 + 6) + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
    bVar4 = operator==(param_3,(QString *)(puVar6 + 2));
    puVar10 = puVar6;
    while( true ) {
      if (bVar4) {
        *param_2 = puVar10;
        *(undefined1 *)(param_2 + 1) = 0;
        return param_2;
      }
      if (puVar10 == puVar2) break;
      puVar10 = (undefined8 *)puVar10[1];
      bVar4 = operator==(param_3,(QString *)(puVar10 + 2));
    }
  }
  if (*(longlong *)(param_1 + 4) == 0x2e8ba2e8ba2e8ba) {
                    // WARNING: Subroutine does not return
    std::_Xlength_error("unordered_map/set too long");
  }
  puVar6 = (undefined8 *)FUN_140e361a4(0x58);
  QString::QString((QString *)(puVar6 + 2),param_3);
  puVar6[10] = 0;
  uVar1 = *(ulonglong *)(param_1 + 0xe);
  if (*param_1 < (float)(*(longlong *)(param_1 + 4) + 1) / (float)uVar1) {
    fVar12 = ceilf((float)(*(longlong *)(param_1 + 4) + 1) / *param_1);
    lVar8 = 0;
    if ((9.223372e+18 <= fVar12) && (fVar12 = fVar12 - 9.223372e+18, fVar12 < 9.223372e+18)) {
      lVar8 = -0x8000000000000000;
    }
    uVar9 = 8;
    if (8 < (ulonglong)((longlong)fVar12 + lVar8)) {
      uVar9 = (longlong)fVar12 + lVar8;
    }
    uVar11 = uVar1;
    if ((uVar1 < uVar9) && ((0x1ff < uVar1 || (uVar11 = uVar1 * 8, uVar1 * 8 < uVar9)))) {
      uVar11 = uVar9;
    }
    FUN_1403e4990((longlong)param_1,uVar11);
    puVar2 = *(undefined8 **)
              (*(longlong *)(param_1 + 6) + 8 + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
    puVar10 = *(undefined8 **)(param_1 + 2);
    if (puVar2 != puVar10) {
      puVar3 = *(undefined8 **)
                (*(longlong *)(param_1 + 6) + (*(ulonglong *)(param_1 + 0xc) & uVar7) * 0x10);
      bVar4 = operator==((QString *)(puVar6 + 2),(QString *)(puVar2 + 2));
      puVar10 = puVar2;
      while (!bVar4) {
        if (puVar10 == puVar3) goto LAB_1403dfa06;
        puVar10 = (undefined8 *)puVar10[1];
        bVar4 = operator==((QString *)(puVar6 + 2),(QString *)(puVar10 + 2));
      }
      puVar10 = (undefined8 *)*puVar10;
    }
  }
LAB_1403dfa06:
  puVar2 = (undefined8 *)puVar10[1];
  *(longlong *)(param_1 + 4) = *(longlong *)(param_1 + 4) + 1;
  *puVar6 = puVar10;
  puVar6[1] = puVar2;
  *puVar2 = puVar6;
  puVar10[1] = puVar6;
  lVar8 = *(longlong *)(param_1 + 6);
  uVar7 = *(ulonglong *)(param_1 + 0xc) & uVar7;
  puVar3 = *(undefined8 **)(lVar8 + uVar7 * 0x10);
  if (puVar3 == *(undefined8 **)(param_1 + 2)) {
    *(undefined8 **)(lVar8 + uVar7 * 0x10) = puVar6;
  }
  else {
    if (puVar3 == puVar10) {
      *(undefined8 **)(lVar8 + uVar7 * 0x10) = puVar6;
      goto LAB_1403dfa66;
    }
    if (*(undefined8 **)(lVar8 + 8 + uVar7 * 0x10) != puVar2) goto LAB_1403dfa66;
  }
  *(undefined8 **)(lVar8 + 8 + uVar7 * 0x10) = puVar6;
LAB_1403dfa66:
  *param_2 = puVar6;
  *(undefined1 *)(param_2 + 1) = 1;
  return param_2;
}


/* [VA: 0x1403dfa80 | MOBILeditForensic.exe.c:629052] */
undefined4 FUN_1403dfa80(undefined4 *param_1)

{
  QString local_res8 [32];
  undefined8 local_30 [6];
  
  if (param_1 != (undefined4 *)0x0) {
    return *param_1;
  }
  QString::QString(local_res8,"Cannot bitConstruct from null");
  FUN_14010a2a0(local_30,local_res8);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_30,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403dfad0 | MOBILeditForensic.exe.c:629069] */
void FUN_1403dfad0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  
  uVar3 = (ulonglong)((longlong)param_2 + (7 - (longlong)param_1)) >> 3;
  if (param_2 < param_1) {
    uVar3 = 0;
  }
  if ((uVar3 != 0) && (1 < uVar3)) {
    uVar1 = *param_3;
    if ((param_3 < param_1) || (param_1 + (uVar3 - 1) < param_3)) {
      puVar4 = param_1;
      for (uVar2 = uVar3 & 0x1ffffffffffffffe; uVar2 != 0; uVar2 = uVar2 - 1) {
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      }
      param_1 = param_1 + (uVar3 & 0xfffffffffffffffe);
    }
  }
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    *param_1 = *param_3;
  }
  return;
}


/* [VA: 0x1403dfb60 | MOBILeditForensic.exe.c:629100] */
void FUN_1403dfb60(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  
  uVar3 = (ulonglong)((longlong)param_2 + (7 - (longlong)param_1)) >> 3;
  if (param_2 < param_1) {
    uVar3 = 0;
  }
  if ((uVar3 != 0) && (1 < uVar3)) {
    uVar1 = *param_3;
    if ((param_3 < param_1) || (param_1 + (uVar3 - 1) < param_3)) {
      puVar4 = param_1;
      for (uVar2 = uVar3 & 0x1ffffffffffffffe; uVar2 != 0; uVar2 = uVar2 - 1) {
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      }
      param_1 = param_1 + (uVar3 & 0xfffffffffffffffe);
    }
  }
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    *param_1 = *param_3;
  }
  return;
}


/* [VA: 0x1403dfbf0 | MOBILeditForensic.exe.c:629131] */
void FUN_1403dfbf0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  
  uVar3 = (ulonglong)((longlong)param_2 + (7 - (longlong)param_1)) >> 3;
  if (param_2 < param_1) {
    uVar3 = 0;
  }
  if ((uVar3 != 0) && (1 < uVar3)) {
    uVar1 = *param_3;
    if ((param_3 < param_1) || (param_1 + (uVar3 - 1) < param_3)) {
      puVar4 = param_1;
      for (uVar2 = uVar3 & 0x1ffffffffffffffe; uVar2 != 0; uVar2 = uVar2 - 1) {
        *puVar4 = uVar1;
        puVar4 = puVar4 + 1;
      }
      param_1 = param_1 + (uVar3 & 0xfffffffffffffffe);
    }
  }
  for (; param_1 != param_2; param_1 = param_1 + 1) {
    *param_1 = *param_3;
  }
  return;
}


/* [VA: 0x1403dfc80 | MOBILeditForensic.exe.c:629162] */
undefined8 *
FUN_1403dfc80(undefined8 *param_1,undefined *param_2,longlong *param_3,undefined8 param_4,
             undefined8 *param_5)

{
  undefined8 *puVar1;
  longlong lVar2;
  char cVar3;
  longlong lVar4;
  undefined8 *puVar5;
  longlong lVar6;
  
  puVar1 = (undefined8 *)param_5[1];
  puVar5 = (undefined8 *)*param_5;
  while( true ) {
    if (puVar5 == puVar1) {
      *(undefined1 *)(param_1 + 1) = 0;
      return param_1;
    }
    lVar4 = *param_3;
    lVar6 = 0;
    lVar2 = param_3[1];
    while ((lVar4 != lVar2 && (cVar3 = (*(code *)param_2)(lVar4,param_4,*puVar5), cVar3 != '\0'))) {
      lVar6 = lVar6 + 1;
      lVar4 = lVar4 + 0x20;
    }
    if (lVar6 == param_3[1] - *param_3 >> 5) break;
    puVar5 = puVar5 + 1;
  }
  *param_1 = *puVar5;
  *(undefined1 *)(param_1 + 1) = 1;
  return param_1;
}


/* [VA: 0x1403dfd40 | MOBILeditForensic.exe.c:629198] */
longlong * FUN_1403dfd40(longlong *param_1,undefined *param_2,QByteArray *param_3,uint param_4)

{
  ulonglong *puVar1;
  void *pvVar2;
  int iVar3;
  ulonglong uVar4;
  ulonglong local_res18;
  undefined4 local_res20;
  void *local_38 [3];
  ulonglong local_20;
  
  uVar4 = (ulonglong)param_4;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  local_res20 = 1;
  QByteArray::toStdString(param_3);
  if ((int)param_4 < *(int *)(*(longlong *)param_3 + 4)) {
    do {
      local_res18 = (*(code *)param_2)(local_38,uVar4);
      uVar4 = local_res18 >> 0x20;
      if ((((int)local_res18 == -1) || (iVar3 = (int)(local_res18 >> 0x20), iVar3 == -1)) ||
         (iVar3 <= (int)local_res18)) {
        if (local_20 < 0x10) {
          return param_1;
        }
        pvVar2 = local_38[0];
        if ((local_20 + 1 < 0x1000) ||
           (pvVar2 = *(void **)((longlong)local_38[0] + -8),
           (ulonglong)((longlong)local_38[0] + (-8 - (longlong)pvVar2)) < 0x20)) goto LAB_1403dfe4c;
        goto LAB_1403dfe11;
      }
      puVar1 = (ulonglong *)param_1[1];
      if (puVar1 == (ulonglong *)param_1[2]) {
        FUN_1403def00(param_1,puVar1,&local_res18);
      }
      else {
        *puVar1 = local_res18;
        param_1[1] = param_1[1] + 8;
      }
    } while (iVar3 < *(int *)(*(longlong *)param_3 + 4));
  }
  if (0xf < local_20) {
    pvVar2 = local_38[0];
    if ((0xfff < local_20 + 1) &&
       (pvVar2 = *(void **)((longlong)local_38[0] + -8),
       0x1f < (ulonglong)
              ((longlong)local_38[0] + (-8 - (longlong)*(void **)((longlong)local_38[0] + -8))))) {
LAB_1403dfe11:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
LAB_1403dfe4c:
    thunk_FUN_140e3676c(pvVar2);
  }
  return param_1;
}


/* [VA: 0x1403dfe70 | MOBILeditForensic.exe.c:629259] */
undefined8 * FUN_1403dfe70(undefined8 *param_1,longlong param_2,undefined8 param_3)

{
  undefined8 uVar1;
  undefined8 *puVar2;
  void *pvVar3;
  void *local_30;
  ulonglong local_18;
  
  puVar2 = (undefined8 *)QByteArray::toStdString((QByteArray *)(param_2 + 8));
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar1 = puVar2[1];
  *param_1 = *puVar2;
  param_1[1] = uVar1;
  uVar1 = puVar2[3];
  param_1[2] = puVar2[2];
  param_1[3] = uVar1;
  puVar2[2] = 0;
  puVar2[3] = 0xf;
  *(undefined1 *)puVar2 = 0;
  param_1[4] = param_3;
  param_1[5] = param_2;
  if (0xf < local_18) {
    pvVar3 = local_30;
    if ((0xfff < local_18 + 1) &&
       (pvVar3 = *(void **)((longlong)local_30 + -8),
       0x1f < (ulonglong)((longlong)local_30 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
  }
  return param_1;
}


/* [VA: 0x1403dff30 | MOBILeditForensic.exe.c:629299] */
void FUN_1403dff30(QByteArray *param_1)

{
  undefined2 uVar1;
  int iVar2;
  char *pcVar3;
  QString *pQVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  undefined1 local_res8 [8];
  undefined1 local_res10 [8];
  QChar local_res18 [8];
  QChar local_res20 [8];
  QString local_68 [8];
  undefined1 local_60 [8];
  undefined1 local_58 [24];
  undefined8 local_40 [5];
  
  if (*(int *)(*(longlong *)param_1 + 4) == 4) {
    pcVar3 = QByteArray::data(param_1);
    FUN_1403dfa80((undefined4 *)pcVar3);
    return;
  }
  pQVar4 = (QString *)
           QString::QString(local_68,"Cannot convert QByteArray to integer: size %1, expected %2");
  puVar5 = FUN_140150b10(local_res8,0x20);
  puVar6 = (undefined2 *)QChar::QChar(local_res18,*puVar5);
  uVar1 = *puVar6;
  iVar2 = QByteArray::size(param_1);
  pQVar4 = (QString *)QString::arg(pQVar4,local_60,iVar2,0,10,uVar1);
  puVar5 = FUN_140150b10(local_res10,0x20);
  puVar6 = (undefined2 *)QChar::QChar(local_res20,*puVar5);
  pQVar4 = (QString *)QString::arg(pQVar4,local_58,4,0,10,*puVar6);
  FUN_14010a2a0(local_40,pQVar4);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_40,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403e0090 | MOBILeditForensic.exe.c:629339] */
longlong * FUN_1403e0090(longlong *param_1,longlong param_2,uint param_3,int param_4)

{
  uint uVar1;
  QString local_res8 [32];
  undefined8 local_30 [5];
  
  *param_1 = param_2;
  if (*(ulonglong *)(param_2 + 0x10) < 0x80000000) {
    uVar1 = param_3;
    if ((int)param_3 < 0) {
      uVar1 = 0;
    }
    *(uint *)((longlong)param_1 + 0xc) = uVar1;
    if (param_4 < 0) {
      param_4 = *(int *)(param_2 + 0x10);
    }
    *(int *)(param_1 + 2) = param_4;
    FUN_1403e7630((longlong)param_1,param_3);
    return param_1;
  }
  QString::QString(local_res8,"Unexpectedly large code");
  FUN_14010a2a0(local_30,local_res8);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_30,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403e0120 | MOBILeditForensic.exe.c:629368] */
ulonglong * FUN_1403e0120(ulonglong *param_1,longlong *param_2)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  puVar1 = (undefined8 *)param_2[1];
  puVar3 = (undefined8 *)*param_2;
  uVar2 = (longlong)puVar1 - (longlong)puVar3 >> 5;
  if (uVar2 != 0) {
    FUN_1403e4200(param_1,uVar2);
    puVar4 = (undefined8 *)*param_1;
    for (; puVar3 != puVar1; puVar3 = puVar3 + 4) {
      FUN_140293c50(puVar4,puVar3);
      puVar4 = puVar4 + 4;
    }
    param_1[1] = (ulonglong)puVar4;
  }
  return param_1;
}


/* [VA: 0x1403e01c0 | MOBILeditForensic.exe.c:629396] */
undefined4 * FUN_1403e01c0(undefined4 *param_1,undefined4 *param_2)

{
  ulonglong *puVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  longlong lVar4;
  
  *param_1 = *param_2;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined8 *)(param_1 + 4) = 0;
  lVar4 = FUN_140e361a4(0x58);
  *(longlong *)lVar4 = lVar4;
  *(longlong *)(lVar4 + 8) = lVar4;
  *(longlong *)(param_1 + 2) = lVar4;
  *(undefined8 *)(param_1 + 6) = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 10) = 0;
  FUN_1403e3e40((ulonglong *)(param_1 + 6),0x10,*(undefined8 *)(param_1 + 2));
  uVar2 = *(undefined8 *)(param_1 + 2);
  *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
  *(undefined8 *)(param_2 + 2) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 4);
  *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
  *(undefined8 *)(param_2 + 4) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 6);
  *(undefined8 *)(param_1 + 6) = *(undefined8 *)(param_2 + 6);
  *(undefined8 *)(param_2 + 6) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_2 + 8);
  *(undefined8 *)(param_2 + 8) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 10);
  *(undefined8 *)(param_1 + 10) = *(undefined8 *)(param_2 + 10);
  *(undefined8 *)(param_2 + 10) = uVar2;
  uVar2 = *(undefined8 *)(param_2 + 0xc);
  *(undefined8 *)(param_2 + 0xc) = 7;
  *(undefined8 *)(param_1 + 0xc) = uVar2;
  uVar2 = *(undefined8 *)(param_2 + 0xe);
  *(undefined8 *)(param_2 + 0xe) = 8;
  *(undefined8 *)(param_1 + 0xe) = uVar2;
  param_1[0x10] = param_2[0x10];
  *(undefined8 *)(param_1 + 0x12) = 0;
  *(undefined8 *)(param_1 + 0x14) = 0;
  lVar4 = FUN_140e361a4(0x58);
  *(longlong *)lVar4 = lVar4;
  *(longlong *)(lVar4 + 8) = lVar4;
  *(longlong *)(param_1 + 0x12) = lVar4;
  *(undefined8 *)(param_1 + 0x16) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x1a) = 0;
  FUN_1403e3f80((ulonglong *)(param_1 + 0x16),0x10,*(undefined8 *)(param_1 + 0x12));
  uVar2 = *(undefined8 *)(param_1 + 0x12);
  *(undefined8 *)(param_1 + 0x12) = *(undefined8 *)(param_2 + 0x12);
  *(undefined8 *)(param_2 + 0x12) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 0x14);
  *(undefined8 *)(param_1 + 0x14) = *(undefined8 *)(param_2 + 0x14);
  *(undefined8 *)(param_2 + 0x14) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 0x16);
  *(undefined8 *)(param_1 + 0x16) = *(undefined8 *)(param_2 + 0x16);
  *(undefined8 *)(param_2 + 0x16) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(param_1 + 0x18) = *(undefined8 *)(param_2 + 0x18);
  *(undefined8 *)(param_2 + 0x18) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 0x1a);
  *(undefined8 *)(param_1 + 0x1a) = *(undefined8 *)(param_2 + 0x1a);
  *(undefined8 *)(param_2 + 0x1a) = uVar2;
  uVar2 = *(undefined8 *)(param_2 + 0x1c);
  *(undefined8 *)(param_2 + 0x1c) = 7;
  *(undefined8 *)(param_1 + 0x1c) = uVar2;
  uVar2 = *(undefined8 *)(param_2 + 0x1e);
  *(undefined8 *)(param_2 + 0x1e) = 8;
  *(undefined8 *)(param_1 + 0x1e) = uVar2;
  param_1[0x20] = param_2[0x20];
  *(undefined8 *)(param_1 + 0x22) = 0;
  *(undefined8 *)(param_1 + 0x24) = 0;
  lVar4 = FUN_140e361a4(0x58);
  *(longlong *)lVar4 = lVar4;
  *(longlong *)(lVar4 + 8) = lVar4;
  *(longlong *)(param_1 + 0x22) = lVar4;
  puVar1 = (ulonglong *)(param_1 + 0x26);
  *puVar1 = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x2a) = 0;
  FUN_1403e40c0(puVar1,0x10,*(undefined8 *)(param_1 + 0x22));
  uVar2 = *(undefined8 *)(param_1 + 0x22);
  *(undefined8 *)(param_1 + 0x22) = *(undefined8 *)(param_2 + 0x22);
  *(undefined8 *)(param_2 + 0x22) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 0x24);
  *(undefined8 *)(param_1 + 0x24) = *(undefined8 *)(param_2 + 0x24);
  *(undefined8 *)(param_2 + 0x24) = uVar2;
  uVar3 = *puVar1;
  *puVar1 = *(ulonglong *)(param_2 + 0x26);
  *(ulonglong *)(param_2 + 0x26) = uVar3;
  uVar2 = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(param_2 + 0x28);
  *(undefined8 *)(param_2 + 0x28) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 0x2a);
  *(undefined8 *)(param_1 + 0x2a) = *(undefined8 *)(param_2 + 0x2a);
  *(undefined8 *)(param_2 + 0x2a) = uVar2;
  uVar2 = *(undefined8 *)(param_2 + 0x2c);
  *(undefined8 *)(param_2 + 0x2c) = 7;
  *(undefined8 *)(param_1 + 0x2c) = uVar2;
  uVar2 = *(undefined8 *)(param_2 + 0x2e);
  *(undefined8 *)(param_2 + 0x2e) = 8;
  *(undefined8 *)(param_1 + 0x2e) = uVar2;
  uVar2 = *(undefined8 *)(param_2 + 0x30);
  *(undefined8 *)(param_2 + 0x30) = 0;
  *(undefined8 *)(param_1 + 0x30) = uVar2;
  return param_1;
}


/* [VA: 0x1403e0470 | MOBILeditForensic.exe.c:629509] */
undefined4 * FUN_1403e0470(undefined4 *param_1)

{
  longlong lVar1;
  
  *param_1 = 0;
  *(undefined8 *)(param_1 + 2) = 0;
  *(undefined8 *)(param_1 + 4) = 0;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(param_1 + 2) = lVar1;
  *(ulonglong *)(param_1 + 6) = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 10) = 0;
  *(undefined8 *)(param_1 + 0xc) = 7;
  *(undefined8 *)(param_1 + 0xe) = 8;
  *param_1 = 0x3f800000;
  FUN_1403e3e40((ulonglong *)(param_1 + 6),0x10,*(undefined8 *)(param_1 + 2));
  param_1[0x10] = 0;
  *(undefined8 *)(param_1 + 0x12) = 0;
  *(undefined8 *)(param_1 + 0x14) = 0;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(param_1 + 0x12) = lVar1;
  *(ulonglong *)(param_1 + 0x16) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined8 *)(param_1 + 0x1a) = 0;
  *(undefined8 *)(param_1 + 0x1c) = 7;
  *(undefined8 *)(param_1 + 0x1e) = 8;
  param_1[0x10] = 0x3f800000;
  FUN_1403e3f80((ulonglong *)(param_1 + 0x16),0x10,*(undefined8 *)(param_1 + 0x12));
  param_1[0x20] = 0;
  *(undefined8 *)(param_1 + 0x22) = 0;
  *(undefined8 *)(param_1 + 0x24) = 0;
  lVar1 = FUN_140e361a4(0x58);
  *(longlong *)lVar1 = lVar1;
  *(longlong *)(lVar1 + 8) = lVar1;
  *(longlong *)(param_1 + 0x22) = lVar1;
  *(ulonglong *)(param_1 + 0x26) = 0;
  *(undefined8 *)(param_1 + 0x28) = 0;
  *(undefined8 *)(param_1 + 0x2a) = 0;
  *(undefined8 *)(param_1 + 0x2c) = 7;
  *(undefined8 *)(param_1 + 0x2e) = 8;
  param_1[0x20] = 0x3f800000;
  FUN_1403e40c0((ulonglong *)(param_1 + 0x26),0x10,*(undefined8 *)(param_1 + 0x22));
  *(undefined8 *)(param_1 + 0x30) = 0;
  return param_1;
}


/* [VA: 0x1403e05c0 | MOBILeditForensic.exe.c:629562] */
void FUN_1403e05c0(longlong *param_1)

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


/* [VA: 0x1403e0680 | MOBILeditForensic.exe.c:629587] */
void FUN_1403e0680(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = *(void **)(param_1 + 0x18);
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (*(longlong *)(param_1 + 0x28) - (longlong)pvVar1 & 0xfffffffffffffff8U)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
  }
  FUN_1403df090(param_1 + 8,*(undefined8 **)(param_1 + 8));
  thunk_FUN_140e3676c(*(void **)(param_1 + 8));
  return;
}


/* [VA: 0x1403e0700 | MOBILeditForensic.exe.c:629614] */
void FUN_1403e0700(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = *(void **)(param_1 + 0x18);
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (*(longlong *)(param_1 + 0x28) - (longlong)pvVar1 & 0xfffffffffffffff8U)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
  }
  FUN_1403df120(param_1 + 8,*(undefined8 **)(param_1 + 8));
  thunk_FUN_140e3676c(*(void **)(param_1 + 8));
  return;
}


/* [VA: 0x1403e0780 | MOBILeditForensic.exe.c:629641] */
void FUN_1403e0780(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = *(void **)(param_1 + 0x18);
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (*(longlong *)(param_1 + 0x28) - (longlong)pvVar1 & 0xfffffffffffffff8U)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
  }
  FUN_1403df1b0(param_1 + 8,*(undefined8 **)(param_1 + 8));
  thunk_FUN_140e3676c(*(void **)(param_1 + 8));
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


/* [VA: 0x1403e0920 | MOBILeditForensic.exe.c:629791] */
void FUN_1403e0920(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  
  lVar1 = *(longlong *)(param_1 + 8);
  if (lVar1 != 0) {
    plVar2 = *(longlong **)(lVar1 + 0x50);
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != (longlong *)(lVar1 + 0x18));
      *(undefined8 *)(lVar1 + 0x50) = 0;
    }
    QString::~QString((QString *)(lVar1 + 0x10));
  }
  if (*(void **)(param_1 + 8) != (void *)0x0) {
    thunk_FUN_140e3676c(*(void **)(param_1 + 8));
    return;
  }
  return;
}


/* [VA: 0x1403e09a0 | MOBILeditForensic.exe.c:629815] */
void FUN_1403e09a0(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  
  lVar1 = *(longlong *)(param_1 + 8);
  if (lVar1 != 0) {
    plVar2 = *(longlong **)(lVar1 + 0x50);
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != (longlong *)(lVar1 + 0x18));
      *(undefined8 *)(lVar1 + 0x50) = 0;
    }
    QString::~QString((QString *)(lVar1 + 0x10));
  }
  if (*(void **)(param_1 + 8) != (void *)0x0) {
    thunk_FUN_140e3676c(*(void **)(param_1 + 8));
    return;
  }
  return;
}


/* [VA: 0x1403e0a20 | MOBILeditForensic.exe.c:629839] */
void FUN_1403e0a20(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  
  lVar1 = *(longlong *)(param_1 + 8);
  if (lVar1 != 0) {
    plVar2 = *(longlong **)(lVar1 + 0x50);
    if (plVar2 != (longlong *)0x0) {
      (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != (longlong *)(lVar1 + 0x18));
      *(undefined8 *)(lVar1 + 0x50) = 0;
    }
    QString::~QString((QString *)(lVar1 + 0x10));
  }
  if (*(void **)(param_1 + 8) != (void *)0x0) {
    thunk_FUN_140e3676c(*(void **)(param_1 + 8));
    return;
  }
  return;
}


/* [VA: 0x1403e0ad0 | MOBILeditForensic.exe.c:629863] */
void FUN_1403e0ad0(undefined8 *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  
  plVar1 = (longlong *)param_1[1];
  for (plVar2 = (longlong *)*param_1; plVar2 != plVar1; plVar2 = plVar2 + 3) {
    FUN_1403e4e40(plVar2);
  }
  return;
}


/* [VA: 0x1403e0b10 | MOBILeditForensic.exe.c:629878] */
void FUN_1403e0b10(void *param_1)

{
  _eh_vector_destructor_iterator_(param_1,8,3,~QString_exref);
  return;
}


/* [VA: 0x1403e0b40 | MOBILeditForensic.exe.c:629887] */
void FUN_1403e0b40(undefined8 *param_1)

{
  FUN_1403df090(param_1,(undefined8 *)*param_1);
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}


/* [VA: 0x1403e0b70 | MOBILeditForensic.exe.c:629897] */
void FUN_1403e0b70(undefined8 *param_1)

{
  FUN_1403df120(param_1,(undefined8 *)*param_1);
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}


/* [VA: 0x1403e0ba0 | MOBILeditForensic.exe.c:629907] */
void FUN_1403e0ba0(undefined8 *param_1)

{
  FUN_1403df1b0(param_1,(undefined8 *)*param_1);
  thunk_FUN_140e3676c((void *)*param_1);
  return;
}


/* [VA: 0x1403e0bd0 | MOBILeditForensic.exe.c:629917] */
void FUN_1403e0bd0(QByteArray *param_1)

{
  QByteArray::~QByteArray(param_1 + 0x10);
  QByteArray::~QByteArray(param_1 + 8);
                    // WARNING: Could not recover jumptable at 0x0001403e0bf5. Too many branches
                    // WARNING: Treating indirect jump as call
  QByteArray::~QByteArray(param_1);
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


/* [VA: 0x1403e0c90 | MOBILeditForensic.exe.c:629971] */
void FUN_1403e0c90(longlong param_1)

{
  QByteArray *this;
  
  this = *(QByteArray **)(param_1 + 0xc0);
  if (this != (QByteArray *)0x0) {
    FUN_1403e0d10((longlong)(this + 0x58));
    FUN_1403e0d10((longlong)(this + 0x18));
    QByteArray::~QByteArray(this + 0x10);
    QByteArray::~QByteArray(this + 8);
    QByteArray::~QByteArray(this);
    thunk_FUN_140e3676c(this);
  }
  FUN_1403e0780(param_1 + 0x80);
  FUN_1403e0700(param_1 + 0x40);
  FUN_1403e0680(param_1);
  return;
}


/* [VA: 0x1403e0d10 | MOBILeditForensic.exe.c:629993] */
void FUN_1403e0d10(longlong param_1)

{
  int *piVar1;
  int iVar2;
  void *pvVar3;
  void *pvVar4;
  
  iVar2 = *(int *)(*(longlong *)(param_1 + 0x38) + 0x10);
  if (iVar2 == 0) {
LAB_1403e0d3d:
    QHashData::free_helper(*(QHashData **)(param_1 + 0x38),(_func_void_Node_ptr *)&LAB_1403e5930);
  }
  else if (iVar2 != -1) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x38) + 0x10);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) goto LAB_1403e0d3d;
  }
  iVar2 = *(int *)(*(longlong *)(param_1 + 0x30) + 0x10);
  if (iVar2 != 0) {
    if (iVar2 == -1) goto LAB_1403e0d7b;
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x30) + 0x10);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 != 1) goto LAB_1403e0d7b;
  }
  QHashData::free_helper(*(QHashData **)(param_1 + 0x30),(_func_void_Node_ptr *)&LAB_1403e5940);
LAB_1403e0d7b:
  pvVar3 = *(void **)(param_1 + 0x18);
  if (pvVar3 != (void *)0x0) {
    pvVar4 = pvVar3;
    if ((0xfff < (*(longlong *)(param_1 + 0x28) - (longlong)pvVar3 & 0xfffffffffffffff8U)) &&
       (pvVar4 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
  }
                    // WARNING: Could not recover jumptable at 0x0001403e0dd1. Too many branches
                    // WARNING: Treating indirect jump as call
  QByteArray::~QByteArray((QByteArray *)(param_1 + 8));
  return;
}


/* [VA: 0x1403e0de0 | MOBILeditForensic.exe.c:630048] */
longlong * FUN_1403e0de0(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  
  if (param_1 != param_2) {
    plVar1 = (longlong *)param_1[7];
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
      param_1[7] = 0;
    }
    plVar1 = (longlong *)param_2[7];
    if (plVar1 != (longlong *)0x0) {
      if (plVar1 == param_2) {
        lVar2 = (**(code **)(*plVar1 + 8))(plVar1,param_1);
        param_1[7] = lVar2;
        plVar1 = (longlong *)param_2[7];
        if (plVar1 == (longlong *)0x0) {
          return param_1;
        }
        (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_2);
      }
      else {
        param_1[7] = (longlong)plVar1;
      }
      param_2[7] = 0;
    }
  }
  return param_1;
}


/* [VA: 0x1403e0e60 | MOBILeditForensic.exe.c:630082] */
longlong * FUN_1403e0e60(longlong *param_1,longlong *param_2)

{
  longlong *plVar1;
  longlong lVar2;
  
  if (param_1 != param_2) {
    plVar1 = (longlong *)param_1[7];
    if (plVar1 != (longlong *)0x0) {
      (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
      param_1[7] = 0;
    }
    plVar1 = (longlong *)param_2[7];
    if (plVar1 != (longlong *)0x0) {
      if (plVar1 == param_2) {
        lVar2 = (**(code **)(*plVar1 + 8))(plVar1,param_1);
        param_1[7] = lVar2;
        plVar1 = (longlong *)param_2[7];
        if (plVar1 == (longlong *)0x0) {
          return param_1;
        }
        (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_2);
      }
      else {
        param_1[7] = (longlong)plVar1;
      }
      param_2[7] = 0;
    }
  }
  return param_1;
}


/* [VA: 0x1403e0ee0 | MOBILeditForensic.exe.c:630116] */
longlong * FUN_1403e0ee0(longlong *param_1,longlong *param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  if (param_1 != param_2) {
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
    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
  }
  return param_1;
}


/* [VA: 0x1403e0f80 | MOBILeditForensic.exe.c:630149] */
undefined4 * FUN_1403e0f80(undefined4 *param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  undefined8 uVar2;
  
  if (param_1 != param_2) {
    FUN_1403e5610((longlong)param_1);
    *param_1 = *param_2;
    uVar2 = *(undefined8 *)(param_1 + 2);
    *(undefined8 *)(param_1 + 2) = *(undefined8 *)(param_2 + 2);
    *(undefined8 *)(param_2 + 2) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 4);
    *(undefined8 *)(param_1 + 4) = *(undefined8 *)(param_2 + 4);
    *(undefined8 *)(param_2 + 4) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 6);
    *(undefined8 *)(param_1 + 6) = *(undefined8 *)(param_2 + 6);
    *(undefined8 *)(param_2 + 6) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 8);
    *(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_2 + 8);
    *(undefined8 *)(param_2 + 8) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 10);
    *(undefined8 *)(param_1 + 10) = *(undefined8 *)(param_2 + 10);
    *(undefined8 *)(param_2 + 10) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0xc);
    *(undefined8 *)(param_1 + 0xc) = *(undefined8 *)(param_2 + 0xc);
    *(undefined8 *)(param_2 + 0xc) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0xe);
    *(undefined8 *)(param_1 + 0xe) = *(undefined8 *)(param_2 + 0xe);
    *(undefined8 *)(param_2 + 0xe) = uVar2;
  }
  puVar1 = param_1 + 0x10;
  if (puVar1 != param_2 + 0x10) {
    FUN_1403e56a0((longlong)puVar1);
    *puVar1 = param_2[0x10];
    uVar2 = *(undefined8 *)(param_1 + 0x12);
    *(undefined8 *)(param_1 + 0x12) = *(undefined8 *)(param_2 + 0x12);
    *(undefined8 *)(param_2 + 0x12) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x14);
    *(undefined8 *)(param_1 + 0x14) = *(undefined8 *)(param_2 + 0x14);
    *(undefined8 *)(param_2 + 0x14) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x16);
    *(undefined8 *)(param_1 + 0x16) = *(undefined8 *)(param_2 + 0x16);
    *(undefined8 *)(param_2 + 0x16) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x18);
    *(undefined8 *)(param_1 + 0x18) = *(undefined8 *)(param_2 + 0x18);
    *(undefined8 *)(param_2 + 0x18) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x1a);
    *(undefined8 *)(param_1 + 0x1a) = *(undefined8 *)(param_2 + 0x1a);
    *(undefined8 *)(param_2 + 0x1a) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x1c);
    *(undefined8 *)(param_1 + 0x1c) = *(undefined8 *)(param_2 + 0x1c);
    *(undefined8 *)(param_2 + 0x1c) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x1e);
    *(undefined8 *)(param_1 + 0x1e) = *(undefined8 *)(param_2 + 0x1e);
    *(undefined8 *)(param_2 + 0x1e) = uVar2;
  }
  puVar1 = param_1 + 0x20;
  if (puVar1 != param_2 + 0x20) {
    FUN_1403e5730((longlong)puVar1);
    *puVar1 = param_2[0x20];
    uVar2 = *(undefined8 *)(param_1 + 0x22);
    *(undefined8 *)(param_1 + 0x22) = *(undefined8 *)(param_2 + 0x22);
    *(undefined8 *)(param_2 + 0x22) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x24);
    *(undefined8 *)(param_1 + 0x24) = *(undefined8 *)(param_2 + 0x24);
    *(undefined8 *)(param_2 + 0x24) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x26);
    *(undefined8 *)(param_1 + 0x26) = *(undefined8 *)(param_2 + 0x26);
    *(undefined8 *)(param_2 + 0x26) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x28);
    *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(param_2 + 0x28);
    *(undefined8 *)(param_2 + 0x28) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x2a);
    *(undefined8 *)(param_1 + 0x2a) = *(undefined8 *)(param_2 + 0x2a);
    *(undefined8 *)(param_2 + 0x2a) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x2c);
    *(undefined8 *)(param_1 + 0x2c) = *(undefined8 *)(param_2 + 0x2c);
    *(undefined8 *)(param_2 + 0x2c) = uVar2;
    uVar2 = *(undefined8 *)(param_1 + 0x2e);
    *(undefined8 *)(param_1 + 0x2e) = *(undefined8 *)(param_2 + 0x2e);
    *(undefined8 *)(param_2 + 0x2e) = uVar2;
  }
  FUN_1403dece0((undefined8 *)(param_1 + 0x30),(undefined8 *)(param_2 + 0x30));
  return param_1;
}


/* [VA: 0x1403e1160 | MOBILeditForensic.exe.c:630238] */
QHashData * FUN_1403e1160(longlong *param_1,QString *param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  QHashData *pQVar4;
  longlong *plVar5;
  longlong *plVar6;
  
  if (*(uint *)(*param_1 + 0x10) < 2) goto LAB_1403e11e0;
  pQVar4 = QHashData::detach_helper
                     ((QHashData *)*param_1,FUN_1403e5990,(_func_void_Node_ptr *)&LAB_1403e5940,0x20
                      ,8);
  iVar2 = *(int *)(*param_1 + 0x10);
  if (iVar2 == 0) {
LAB_1403e11cd:
    QHashData::free_helper((QHashData *)*param_1,(_func_void_Node_ptr *)&LAB_1403e5940);
  }
  else if (iVar2 != -1) {
    LOCK();
    piVar1 = (int *)(*param_1 + 0x10);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 == 1) goto LAB_1403e11cd;
  }
  *param_1 = (longlong)pQVar4;
LAB_1403e11e0:
  uVar3 = qHash(param_2,*(uint *)(*param_1 + 0x24));
  plVar5 = FUN_1403e5fb0(param_1,param_2,uVar3);
  pQVar4 = (QHashData *)*param_1;
  if ((QHashData *)*plVar5 == pQVar4) {
    if (*(int *)(pQVar4 + 0x20) <= *(int *)(pQVar4 + 0x14)) {
      QHashData::rehash(pQVar4,*(short *)(pQVar4 + 0x1e) + 1);
      plVar5 = FUN_1403e5fb0(param_1,param_2,uVar3);
    }
    plVar6 = QHashData::allocateNode((QHashData *)*param_1,8);
    *plVar6 = *plVar5;
    *(uint *)(plVar6 + 1) = uVar3;
    QString::QString((QString *)(plVar6 + 2),param_2);
    pQVar4 = (QHashData *)(plVar6 + 3);
    *(longlong *)pQVar4 = -1;
    *plVar5 = (longlong)plVar6;
    *(int *)(*param_1 + 0x14) = *(int *)(*param_1 + 0x14) + 1;
  }
  else {
    pQVar4 = (QHashData *)*plVar5 + 0x18;
  }
  return pQVar4;
}


/* [VA: 0x1403e1290 | MOBILeditForensic.exe.c:630292] */
ulonglong FUN_1403e1290(longlong param_1,QString *param_2,longlong *param_3)

{
  code *pcVar1;
  undefined8 *puVar2;
  longlong lVar3;
  char cVar4;
  int iVar5;
  undefined8 *puVar6;
  QTextStream *pQVar7;
  QHashData *pQVar8;
  QString *pQVar9;
  undefined8 extraout_RAX;
  undefined8 uVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  longlong *plVar14;
  longlong *local_res18;
  undefined8 *local_res20;
  
  plVar14 = (longlong *)*param_3;
  local_res18 = (longlong *)param_3[1];
  if (plVar14 != local_res18) {
    do {
      pcVar1 = *(code **)(param_1 + 0x20);
      puVar2 = *(undefined8 **)(*(longlong *)(param_1 + 0x28) + 0x20);
      for (puVar6 = *(undefined8 **)(*(longlong *)(param_1 + 0x28) + 0x18); puVar6 != puVar2;
          puVar6 = puVar6 + 1) {
        lVar13 = 0;
        lVar12 = *plVar14;
        lVar3 = plVar14[1];
        while ((lVar12 != lVar3 && (cVar4 = (*pcVar1)(lVar12,param_1,*puVar6), cVar4 != '\0'))) {
          lVar13 = lVar13 + 1;
          lVar12 = lVar12 + 0x20;
        }
        if (lVar13 == plVar14[1] - *plVar14 >> 5) {
          uVar10 = *puVar6;
          iVar11 = (int)uVar10;
          if (((iVar11 != -1) && (iVar5 = (int)((ulonglong)uVar10 >> 0x20), iVar5 != -1)) &&
             (iVar11 < iVar5)) {
            pQVar8 = FUN_1403e1160((longlong *)(*(longlong *)(param_1 + 0x28) + 0x30),param_2);
            *(undefined8 *)pQVar8 = uVar10;
            lVar12 = FUN_1400e1f80();
            puVar6 = FUN_140565240(lVar12,&local_res20,5,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                                   ,0xe1);
            pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Found function ");
            pQVar7 = QTextStream::operator<<(pQVar7,param_2);
            pQVar7 = QTextStream::operator<<(pQVar7," at ");
            pQVar9 = (QString *)QString::number((int)&local_res18,iVar11);
            QTextStream::operator<<(pQVar7,pQVar9);
            QString::~QString((QString *)&local_res18);
            uVar10 = extraout_RAX;
            if (local_res20 != (undefined8 *)0x0) {
              uVar10 = (**(code **)*local_res20)(local_res20,1);
            }
            return CONCAT71((int7)((ulonglong)uVar10 >> 8),1);
          }
          break;
        }
      }
      plVar14 = plVar14 + 3;
    } while (plVar14 != local_res18);
  }
  lVar12 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar12,&local_res18,3,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0xe6);
  pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Function ");
  pQVar7 = QTextStream::operator<<(pQVar7,param_2);
  pQVar7 = QTextStream::operator<<(pQVar7," not found");
  if (local_res18 != (longlong *)0x0) {
    pQVar7 = (QTextStream *)(**(code **)*local_res18)(local_res18,1);
  }
  return (ulonglong)pQVar7 & 0xffffffffffffff00;
}


/* [VA: 0x1403e14b0 | MOBILeditForensic.exe.c:630372] */
ulonglong FUN_1403e14b0(undefined8 *param_1,QString *param_2,ushort param_3)

{
  ulonglong *puVar1;
  longlong lVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  longlong *plVar6;
  longlong lVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  QString *pQVar10;
  ulonglong extraout_RAX;
  undefined8 extraout_RAX_00;
  int iVar11;
  ulonglong uVar12;
  undefined8 *local_res8;
  QString *local_res10;
  QString local_res20 [8];
  undefined8 *local_38 [2];
  
  local_res10 = param_2;
  pcVar5 = QByteArray::data((QByteArray *)*param_1);
  puVar1 = (ulonglong *)(pcVar5 + (ulonglong)param_3 * 8);
  lVar7 = param_1[1];
  lVar2 = *(longlong *)(lVar7 + 0x30);
  if (*(int *)(lVar2 + 0x14) != 0) {
    uVar3 = 0;
    if (*(int *)(lVar2 + 0x20) != 0) {
      uVar3 = qHash(param_2,*(uint *)(lVar2 + 0x24));
    }
    plVar6 = FUN_1403e5fb0((longlong *)(lVar7 + 0x30),param_2,uVar3);
    if (*plVar6 != *(longlong *)(lVar7 + 0x30)) {
      puVar8 = *(undefined8 **)(*plVar6 + 0x18);
      iVar11 = (int)((ulonglong)puVar8 >> 0x20);
      iVar4 = (int)puVar8;
      local_res8 = puVar8;
      goto LAB_1403e1535;
    }
  }
  iVar4 = -1;
  iVar11 = -1;
  puVar8 = (undefined8 *)&DAT_ffffffff;
LAB_1403e1535:
  uVar12 = (ulonglong)param_3 | 0x4e534c504d430000;
  if (*puVar1 != uVar12) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                           ,0x224);
    QTextStream::operator<<
              ((QTextStream *)*puVar8,"Cannot inject fastboot command handler - relocation failed");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,local_38,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                           ,0x225);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Expected placeholder ");
    pQVar10 = (QString *)QString::number((__uint64)local_res20,(int)uVar12);
    pQVar9 = QTextStream::operator<<(pQVar9,pQVar10);
    pQVar9 = QTextStream::operator<<(pQVar9,", got ");
    pQVar10 = (QString *)QString::number((__uint64)&local_res8,(int)*puVar1);
    QTextStream::operator<<(pQVar9,pQVar10);
    QString::~QString((QString *)&local_res8);
    QString::~QString(local_res20);
    if (local_38[0] != (undefined8 *)0x0) {
      (**(code **)*local_38[0])(local_38[0],1);
    }
    QString::~QString(param_2);
    return extraout_RAX & 0xffffffffffffff00;
  }
  if ((((int)puVar8 == -1) || (iVar11 == -1)) || (iVar11 <= iVar4)) {
    *puVar1 = 0;
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res8,3,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                           ,0x22e);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Cannot relocate function ");
    QTextStream::operator<<(pQVar9,param_2);
  }
  else {
    *puVar1 = (ulonglong)(uint)(*(int *)(param_1[1] + 0x14) + iVar4);
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res8,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                           ,0x22b);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Function ");
    pQVar9 = QTextStream::operator<<(pQVar9,param_2);
    QTextStream::operator<<(pQVar9," successfully relocated");
  }
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  QString::~QString(param_2);
  return CONCAT71((int7)((ulonglong)extraout_RAX_00 >> 8),1);
}


/* [VA: 0x1403e1760 | MOBILeditForensic.exe.c:630474] */
ulonglong FUN_1403e1760(longlong *param_1,int *param_2)

{
  undefined8 uVar1;
  bool bVar2;
  uint uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  QString *pQVar7;
  longlong lVar8;
  void *pvVar9;
  int iVar10;
  int iVar11;
  longlong *plVar12;
  ulonglong uVar13;
  longlong lVar14;
  QTypedArrayData<> *local_res8;
  QString local_res20 [8];
  undefined8 *local_68;
  undefined8 *local_60;
  int local_58;
  int local_54;
  int local_50;
  void *local_48 [3];
  ulonglong local_30;
  
  lVar4 = *param_1;
  local_res8 = QString::fromAscii_helper("hisi_get_lock_state",0x13);
  lVar14 = *(longlong *)(lVar4 + 0x30);
  if (*(int *)(lVar14 + 0x14) != 0) {
    uVar3 = 0;
    if (*(int *)(lVar14 + 0x20) != 0) {
      uVar3 = qHash((QString *)&local_res8,*(uint *)(lVar14 + 0x24));
    }
    lVar14 = *(longlong *)(lVar4 + 0x30);
    if (*(uint *)(lVar14 + 0x20) != 0) {
      plVar12 = (longlong *)
                (*(longlong *)(lVar14 + 8) +
                ((ulonglong)uVar3 % (ulonglong)*(uint *)(lVar14 + 0x20)) * 8);
      lVar8 = *plVar12;
      if (lVar8 != lVar14) {
        do {
          if ((uVar3 == *(uint *)(lVar8 + 8)) &&
             (bVar2 = operator==((QString *)&local_res8,(QString *)(lVar8 + 0x10)), bVar2)) break;
          plVar12 = (longlong *)*plVar12;
          lVar8 = *plVar12;
        } while (lVar8 != *(longlong *)(lVar4 + 0x30));
      }
      lVar14 = *plVar12;
    }
    if (lVar14 != *(longlong *)(lVar4 + 0x30)) {
      uVar1 = *(undefined8 *)(lVar14 + 0x18);
      QString::~QString((QString *)&local_res8);
      uVar3 = (uint)uVar1;
      if (((uVar3 != 0xffffffff) && (iVar10 = (int)((ulonglong)uVar1 >> 0x20), iVar10 != -1)) &&
         ((int)uVar3 < iVar10)) {
        QByteArray::toStdString((QByteArray *)(*param_1 + 8));
        FUN_1403e0090((longlong *)&local_60,(longlong)local_48,uVar3,iVar10);
        do {
          iVar10 = local_58;
          if ((ulonglong)(longlong)local_50 <= (longlong)iVar10 + 4U) {
            lVar4 = FUN_1400e1f80();
            puVar5 = FUN_140565240(lVar4,&local_res8,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                                   ,0x1ee);
            QTextStream::operator<<
                      ((QTextStream *)*puVar5,
                       "Cannot disable verified boot - instruction blr not found");
            if (local_res8 != (QTypedArrayData<> *)0x0) {
              (*(code *)**(undefined8 **)local_res8)(local_res8,1);
            }
            uVar13 = 0;
            goto LAB_1403e1987;
          }
          puVar5 = local_60;
          if (0xf < (ulonglong)local_60[3]) {
            puVar5 = (undefined8 *)*local_60;
          }
          iVar11 = iVar10 + 4;
          local_res8 = (QTypedArrayData<> *)CONCAT44(local_res8._4_4_,0xffffffff);
          lVar4 = FUN_1405e3fc0(*(uint *)((longlong)iVar10 + (longlong)puVar5),(uint *)&local_res8);
          local_58 = iVar11;
        } while (((char)lVar4 == '\0') || (7 < (uint)local_res8));
        if ((0 < iVar11) && (local_54 < iVar11)) {
          iVar11 = iVar10;
        }
        *param_2 = *param_2 + iVar11;
        lVar4 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar4,&local_68,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                               ,0x1e8);
        pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Disabling verified boot at ");
        pQVar7 = (QString *)QString::number((uint)local_res20,*param_2);
        QTextStream::operator<<(pQVar6,pQVar7);
        QString::~QString(local_res20);
        if (local_68 != (undefined8 *)0x0) {
          (**(code **)*local_68)(local_68,1);
        }
        uVar13 = 1;
LAB_1403e1987:
        if (local_30 < 0x10) {
          return uVar13;
        }
        pvVar9 = local_48[0];
        if ((0xfff < local_30 + 1) &&
           (pvVar9 = *(void **)((longlong)local_48[0] + -8),
           0x1f < (ulonglong)((longlong)local_48[0] + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar9);
        return uVar13;
      }
      goto LAB_1403e19d4;
    }
  }
  QString::~QString((QString *)&local_res8);
LAB_1403e19d4:
  lVar4 = FUN_1400e1f80();
  puVar5 = FUN_140565240(lVar4,&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x1d8);
  pQVar6 = QTextStream::operator<<
                     ((QTextStream *)*puVar5,
                      "Cannot disable verified boot - function hisi_get_lock_state is invalid");
  if (local_res8 != (QTypedArrayData<> *)0x0) {
    pQVar6 = (QTextStream *)(*(code *)**(undefined8 **)local_res8)(local_res8,1);
  }
  return (ulonglong)pQVar6 & 0xffffffffffffff00;
}


/* [VA: 0x1403e1a40 | MOBILeditForensic.exe.c:630608] */
undefined8 FUN_1403e1a40(longlong *param_1,int *param_2,QByteArray *param_3)

{
  bool bVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QString *pQVar4;
  undefined8 uVar5;
  QTextStream *this;
  longlong lVar6;
  uint uVar7;
  int iVar8;
  longlong *plVar10;
  ulonglong uVar11;
  int iVar12;
  longlong lVar13;
  longlong local_res20;
  QTypedArrayData<> *local_68;
  undefined8 *local_60;
  longlong *local_58;
  longlong local_50;
  QTypedArrayData<> *local_48;
  QTypedArrayData<> *local_40;
  QTypedArrayData<> *local_38;
  QString local_30 [8];
  QString local_28 [8];
  QString local_20 [8];
  ulonglong uVar9;
  
  QByteArray::right(param_3,(int)&local_res20);
  if (*(int *)(local_res20 + 4) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_68,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                           ,0x217);
    QTextStream::operator<<
              ((QTextStream *)*puVar3,"Cannot inject fastboot command handler - payload too small");
    if (local_68 != (QTypedArrayData<> *)0x0) {
      (*(code *)**(undefined8 **)local_68)(local_68,1);
    }
    uVar5 = 0;
    goto LAB_1403e1d72;
  }
  local_50 = *param_1;
  local_58 = &local_res20;
  local_48 = QString::fromAscii_helper("__storage_read",0xe);
  local_40 = QString::fromAscii_helper("usbcmd_upload_memory_func",0x19);
  local_38 = QString::fromAscii_helper("DX_UTIL_CmacDeriveKey",0x15);
  QString::QString(local_30,(QString *)&local_48);
  QString::QString(local_28,(QString *)&local_40);
  QString::QString(local_20,(QString *)&local_38);
  _eh_vector_destructor_iterator_(&local_48,8,3,~QString_exref);
  uVar11 = 0;
  uVar9 = uVar11;
  do {
    pQVar4 = (QString *)QString::QString((QString *)&local_68,local_30 + uVar9 * 8);
    uVar5 = FUN_1403e14b0(&local_58,pQVar4,(ushort)uVar9);
    if ((char)uVar5 == '\0') goto LAB_1403e1d54;
    uVar7 = (int)uVar9 + 1;
    uVar9 = (ulonglong)uVar7;
  } while (uVar7 < 3);
  QByteArray::replace(param_3,*(int *)(*(longlong *)param_3 + 4) + -0x18,*(int *)(local_res20 + 4),
                      (QByteArray *)&local_res20);
  lVar2 = *param_1;
  local_68 = QString::fromAscii_helper("oem_check_root_info",0x13);
  lVar13 = *(longlong *)(lVar2 + 0x30);
  if (*(int *)(lVar13 + 0x14) == 0) {
LAB_1403e1cff:
    QString::~QString((QString *)&local_68);
LAB_1403e1d09:
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_60,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                           ,0x23e);
    QTextStream::operator<<
              ((QTextStream *)*puVar3,
               "Cannot inject fastboot command handler - function oem_check_root_info is invalid");
    if (local_60 != (undefined8 *)0x0) {
      (**(code **)*local_60)(local_60,1);
    }
LAB_1403e1d54:
    uVar5 = 0;
  }
  else {
    if (*(int *)(lVar13 + 0x20) != 0) {
      uVar7 = qHash((QString *)&local_68,*(uint *)(lVar13 + 0x24));
      uVar11 = (ulonglong)uVar7;
    }
    lVar13 = *(longlong *)(lVar2 + 0x30);
    if (*(uint *)(lVar13 + 0x20) != 0) {
      plVar10 = (longlong *)
                (*(longlong *)(lVar13 + 8) + (uVar11 % (ulonglong)*(uint *)(lVar13 + 0x20)) * 8);
      lVar6 = *plVar10;
      if (lVar6 != lVar13) {
        do {
          if ((int)uVar11 == *(int *)(lVar6 + 8)) {
            bVar1 = operator==((QString *)&local_68,(QString *)(lVar6 + 0x10));
            if (bVar1) break;
          }
          plVar10 = (longlong *)*plVar10;
          lVar6 = *plVar10;
        } while (lVar6 != *(longlong *)(lVar2 + 0x30));
      }
      lVar13 = *plVar10;
    }
    if (lVar13 == *(longlong *)(lVar2 + 0x30)) goto LAB_1403e1cff;
    uVar5 = *(undefined8 *)(lVar13 + 0x18);
    QString::~QString((QString *)&local_68);
    iVar12 = (int)uVar5;
    if (((iVar12 == -1) || (iVar8 = (int)((ulonglong)uVar5 >> 0x20), iVar8 == -1)) ||
       (iVar8 <= iVar12)) goto LAB_1403e1d09;
    *param_2 = *param_2 + iVar12;
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_60,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                           ,0x243);
    this = QTextStream::operator<<((QTextStream *)*puVar3,"Fastboot command handler injected at ");
    pQVar4 = (QString *)QString::number((uint)&local_68,*param_2);
    QTextStream::operator<<(this,pQVar4);
    QString::~QString((QString *)&local_68);
    if (local_60 != (undefined8 *)0x0) {
      (**(code **)*local_60)(local_60,1);
    }
    uVar5 = 1;
  }
  _eh_vector_destructor_iterator_(local_30,8,3,~QString_exref);
LAB_1403e1d72:
  QByteArray::~QByteArray((QByteArray *)&local_res20);
  return uVar5;
}


/* [VA: 0x1403e1da0 | MOBILeditForensic.exe.c:630741] */
undefined8 FUN_1403e1da0(longlong *param_1,int *param_2)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *pQVar7;
  QString *pQVar8;
  undefined8 extraout_RAX;
  undefined8 uVar9;
  int iVar10;
  undefined8 *local_res8;
  undefined8 *local_res20;
  
  lVar5 = *param_1;
  pQVar8 = (QString *)(param_1 + 1);
  lVar1 = *(longlong *)(lVar5 + 0x30);
  if (*(int *)(lVar1 + 0x14) != 0) {
    uVar2 = 0;
    if (*(int *)(lVar1 + 0x20) != 0) {
      uVar2 = qHash(pQVar8,*(uint *)(lVar1 + 0x24));
    }
    plVar4 = FUN_1403e5fb0((longlong *)(lVar5 + 0x30),pQVar8,uVar2);
    if (*plVar4 != *(longlong *)(lVar5 + 0x30)) {
      uVar9 = *(undefined8 *)(*plVar4 + 0x18);
      iVar10 = (int)uVar9;
      if (((iVar10 != -1) && (iVar3 = (int)((ulonglong)uVar9 >> 0x20), iVar3 != -1)) &&
         (iVar10 < iVar3)) {
        *param_2 = *param_2 + iVar10;
        lVar5 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar5,&local_res20,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                               ,0x179);
        pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Got address of function ");
        pQVar7 = QTextStream::operator<<(pQVar7,pQVar8);
        pQVar7 = QTextStream::operator<<(pQVar7," at ");
        pQVar8 = (QString *)QString::number((uint)&local_res8,*param_2);
        QTextStream::operator<<(pQVar7,pQVar8);
        QString::~QString((QString *)&local_res8);
        uVar9 = extraout_RAX;
        if (local_res20 != (undefined8 *)0x0) {
          uVar9 = (**(code **)*local_res20)(local_res20,1);
        }
        return CONCAT71((int7)((ulonglong)uVar9 >> 8),1);
      }
    }
  }
  lVar5 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar5,&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x174);
  pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Function ");
  pQVar7 = QTextStream::operator<<(pQVar7,pQVar8);
  pQVar7 = QTextStream::operator<<(pQVar7," not found");
  if (local_res8 != (undefined8 *)0x0) {
    pQVar7 = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
  }
  return (ulonglong)pQVar7 & 0xffffffffffffff00;
}


/* [VA: 0x1403e1f50 | MOBILeditForensic.exe.c:630806] */
ulonglong FUN_1403e1f50(QString *param_1,int *param_2,QByteArray *param_3)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  longlong *plVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  QString *pQVar9;
  undefined8 extraout_RAX;
  undefined8 uVar10;
  longlong lVar11;
  int iVar12;
  longlong lVar13;
  int iVar14;
  QTypedArrayData<> *local_res8;
  undefined8 *local_res20;
  
  uVar3 = 0;
  local_res8 = (QTypedArrayData<> *)((ulonglong)local_res8 & 0xffffffff00000000);
  lVar6 = *(longlong *)(param_1 + 8);
  iVar14 = -1;
  QString::fromUtf8((char *)&local_res20,0x41ce56f0);
  local_res8 = (QTypedArrayData<> *)CONCAT44(local_res8._4_4_,1);
  QString::append((QString *)&local_res20,param_1);
  lVar13 = *(longlong *)(lVar6 + 0x38);
  if (*(int *)(lVar13 + 0x14) != 0) {
    uVar2 = 0;
    if (*(int *)(lVar13 + 0x20) != 0) {
      uVar2 = qHash((QString *)&local_res20,*(uint *)(lVar13 + 0x24));
    }
    plVar5 = FUN_1403e5f20((longlong *)(lVar6 + 0x38),(QString *)&local_res20,uVar2);
    if (*plVar5 != *(longlong *)(lVar6 + 0x38)) {
      iVar14 = *(int *)(*plVar5 + 0x18);
    }
  }
  QString::~QString((QString *)&local_res20);
  if (iVar14 == -1) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                           ,0x1fa);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Cannot hook fastboot operator ");
    pQVar8 = QTextStream::operator<<(pQVar8,param_1);
    pQVar8 = QTextStream::operator<<(pQVar8," - offset is invalid");
    goto LAB_1403e224a;
  }
  lVar6 = *(longlong *)(param_1 + 8);
  local_res8 = QString::fromAscii_helper("oem_check_root_info",0x13);
  lVar13 = *(longlong *)(lVar6 + 0x30);
  if (*(int *)(lVar13 + 0x14) == 0) {
LAB_1403e21ec:
    QString::~QString((QString *)&local_res8);
  }
  else {
    if (*(int *)(lVar13 + 0x20) != 0) {
      uVar3 = qHash((QString *)&local_res8,*(uint *)(lVar13 + 0x24));
    }
    lVar13 = *(longlong *)(lVar6 + 0x30);
    if (*(uint *)(lVar13 + 0x20) != 0) {
      plVar5 = (longlong *)
               (*(longlong *)(lVar13 + 8) +
               ((ulonglong)uVar3 % (ulonglong)*(uint *)(lVar13 + 0x20)) * 8);
      lVar11 = *plVar5;
      if (lVar11 != lVar13) {
        do {
          if ((uVar3 == *(uint *)(lVar11 + 8)) &&
             (bVar1 = operator==((QString *)&local_res8,(QString *)(lVar11 + 0x10)), bVar1)) break;
          plVar5 = (longlong *)*plVar5;
          lVar11 = *plVar5;
        } while (lVar11 != *(longlong *)(lVar6 + 0x30));
      }
      lVar13 = *plVar5;
    }
    if (lVar13 == *(longlong *)(lVar6 + 0x30)) goto LAB_1403e21ec;
    uVar10 = *(undefined8 *)(lVar13 + 0x18);
    QString::~QString((QString *)&local_res8);
    iVar12 = (int)uVar10;
    if (((iVar12 != -1) && (iVar4 = (int)((ulonglong)uVar10 >> 0x20), iVar4 != -1)) &&
       (iVar12 < iVar4)) {
      iVar4 = FUN_1403dff30(param_3);
      local_res8 = (QTypedArrayData<> *)
                   CONCAT44(local_res8._4_4_,
                            iVar4 + *(int *)(*(longlong *)(param_1 + 8) + 0x14) + iVar12);
      QByteArray::QByteArray((QByteArray *)&local_res20,(char *)&local_res8,4);
      QByteArray::operator=(param_3,(QByteArray *)&local_res20);
      QByteArray::~QByteArray((QByteArray *)&local_res20);
      *param_2 = *param_2 + iVar14;
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res20,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                             ,0x209);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Operator ");
      pQVar8 = QTextStream::operator<<(pQVar8,param_1);
      pQVar8 = QTextStream::operator<<(pQVar8," hook at ");
      pQVar9 = (QString *)QString::number((uint)&local_res8,*param_2);
      QTextStream::operator<<(pQVar8,pQVar9);
      QString::~QString((QString *)&local_res8);
      uVar10 = extraout_RAX;
      if (local_res20 != (undefined8 *)0x0) {
        uVar10 = (**(code **)*local_res20)(local_res20,1);
      }
      return CONCAT71((int7)((ulonglong)uVar10 >> 8),1);
    }
  }
  lVar6 = FUN_1400e1f80();
  puVar7 = FUN_140565240(lVar6,&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x202);
  pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Cannot hook fastboot operator ");
  pQVar8 = QTextStream::operator<<(pQVar8,param_1);
  pQVar8 = QTextStream::operator<<
                     (pQVar8," - invalid address of payload function oem_check_root_info");
LAB_1403e224a:
  if (local_res8 != (QTypedArrayData<> *)0x0) {
    pQVar8 = (QTextStream *)(*(code *)**(undefined8 **)local_res8)(local_res8,1);
  }
  return (ulonglong)pQVar8 & 0xffffffffffffff00;
}


/* [VA: 0x1403e2280 | MOBILeditForensic.exe.c:630931] */
undefined8 FUN_1403e2280(longlong *param_1,undefined4 param_2,QByteArray *param_3)

{
  char *pcVar1;
  longlong *plVar2;
  undefined4 uVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *pQVar7;
  QString *pQVar8;
  undefined8 uVar9;
  QHashData *pQVar10;
  char **ppcVar11;
  QTypedArrayData<> *local_res8 [2];
  undefined8 **local_res20;
  undefined8 **local_228;
  char **ppcStack_220;
  longlong *local_218;
  longlong *plStack_210;
  longlong local_208;
  undefined8 *local_1f8;
  undefined8 *puStack_1f0;
  undefined8 *local_1e8;
  undefined8 *puStack_1e0;
  undefined8 *local_1d8;
  undefined8 *puStack_1d0;
  ulonglong local_1c8;
  undefined8 uStack_1c0;
  undefined1 local_1b8 [8];
  undefined8 *local_1b0;
  undefined8 *local_1a8;
  undefined8 *puStack_1a0;
  undefined8 **local_198;
  undefined8 *puStack_190;
  undefined8 local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined8 *local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  ulonglong uStack_150;
  char *local_148;
  undefined8 uStack_140;
  undefined8 *local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  char *local_108;
  char *local_100;
  char *local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  char *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  char *local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  char *local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  char *local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  char *local_58 [6];
  
  *(undefined4 *)(*param_1 + 0x10) = param_2;
  uVar3 = FUN_1403dff30(param_3);
  *(undefined4 *)(*param_1 + 0x14) = uVar3;
  plVar4 = FUN_1403dfd40((longlong *)&local_1a8,&LAB_1403e5f10,(QByteArray *)(*param_1 + 8),0);
  FUN_1403e0ee0((longlong *)(*param_1 + 0x18),plVar4);
  FID_conflict__vector<>((longlong *)&local_1a8);
  lVar5 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar5,&local_res20,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x1a6);
  pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Fastboot download address: ");
  pQVar8 = (QString *)QString::number((uint)local_res8,*(int *)(*param_1 + 0x10));
  QTextStream::operator<<(pQVar7,pQVar8);
  QString::~QString((QString *)local_res8);
  if (local_res20 != (undefined8 **)0x0) {
    (*(code *)**local_res20)(local_res20,1);
  }
  lVar5 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar5,&local_res20,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x1a7);
  pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Fastboot runtime address: ");
  pQVar8 = (QString *)QString::number((uint)local_res8,*(int *)(*param_1 + 0x14));
  QTextStream::operator<<(pQVar7,pQVar8);
  QString::~QString((QString *)local_res8);
  if (local_res20 != (undefined8 **)0x0) {
    (*(code *)**local_res20)(local_res20,1);
  }
  lVar5 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar5,local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x1a8);
  pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Found ");
  pQVar7 = QTextStream::operator<<
                     (pQVar7,*(longlong *)(*param_1 + 0x20) - *(longlong *)(*param_1 + 0x18) >> 3);
  QTextStream::operator<<(pQVar7," fastboot functions");
  if (local_res8[0] != (QTypedArrayData<> *)0x0) {
    (*(code *)**(undefined8 **)local_res8[0])(local_res8[0],1);
  }
  local_108 = "storage";
  local_100 = "rescue";
  ppcVar11 = &local_108;
  do {
    pcVar1 = *ppcVar11;
    if (pcVar1 == (char *)0x0) {
      lVar5 = 0xffffffff;
    }
    else {
      lVar5 = -1;
      do {
        lVar5 = lVar5 + 1;
      } while (pcVar1[lVar5] != '\0');
    }
    local_res8[0] = QString::fromAscii_helper(pcVar1,(int)lVar5);
    FUN_1403e5b50(*param_1,(QString *)local_res8);
    QString::~QString((QString *)local_res8);
    ppcVar11 = ppcVar11 + 1;
  } while (ppcVar11 != &local_f8);
  FUN_1403dfe70(local_58,*param_1,&LAB_1403e7950);
  local_1a8 = (undefined8 *)0x0;
  puStack_1a0 = (undefined8 *)0x0;
  local_198 = (undefined8 **)0x0;
  puStack_190 = (undefined8 *)0x0;
  FUN_1400ff800(&local_1a8,"hisi_get_lock_state",0x13);
  local_228 = &local_1a8;
  ppcStack_220 = (char **)&local_188;
  FUN_1403e0120((ulonglong *)&local_168,(longlong *)&local_228);
  local_1f8 = (undefined8 *)0x0;
  puStack_1f0 = (undefined8 *)0x0;
  local_1e8 = (undefined8 *)0x0;
  puStack_1e0 = (undefined8 *)0x0;
  FUN_1400ff800(&local_1f8,"no_module: can not get fastboot_ctrl_ops!\n",0x2a);
  local_1d8 = (undefined8 *)0x0;
  puStack_1d0 = (undefined8 *)0x0;
  local_1c8 = 0;
  uStack_1c0 = 0;
  FUN_1400ff800(&local_1d8,"[%d ms]no_module: can not get fastboot_ctrl_ops!\n",0x31);
  local_228 = &local_1f8;
  ppcStack_220 = (char **)local_1b8;
  FUN_1403e0120(&uStack_150,(longlong *)&local_228);
  local_218 = (longlong *)0x0;
  plStack_210 = (longlong *)0x0;
  local_208 = 0;
  local_res20 = &local_138;
  local_228 = &local_168;
  FUN_1403ded50(&local_218,2,&local_228,(longlong *)&local_res20);
  local_res8[0] = QString::fromAscii_helper("hisi_get_lock_state",0x13);
  FUN_1403e1290((longlong)local_58,(QString *)local_res8,(longlong *)&local_218);
  QString::~QString((QString *)local_res8);
  plVar2 = plStack_210;
  plVar4 = local_218;
  if (local_218 != (longlong *)0x0) {
    for (; plVar4 != plVar2; plVar4 = plVar4 + 3) {
      FUN_1403e4e40(plVar4);
    }
    plVar4 = local_218;
    if ((0xfff < (ulonglong)(((local_208 - (longlong)local_218) / 0x18) * 0x18)) &&
       (plVar4 = (longlong *)local_218[-1],
       0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)plVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar4);
    local_218 = (longlong *)0x0;
    plStack_210 = (longlong *)0x0;
    local_208 = 0;
  }
  _eh_vector_destructor_iterator_(&local_168,0x18,2,FUN_14030e8b0);
  _eh_vector_destructor_iterator_(&local_1f8,0x20,2,FUN_1400f48a0);
  _eh_vector_destructor_iterator_(&local_1a8,0x20,1,FUN_1400f48a0);
  local_168 = (undefined8 *)0x0;
  uStack_160 = 0;
  local_158 = 0;
  uStack_150 = 0;
  FUN_1400ff800(&local_168,"FAIL memupload failed",0x15);
  local_228 = &local_168;
  ppcStack_220 = &local_148;
  FUN_1403e0120((ulonglong *)&local_1a8,(longlong *)&local_228);
  local_228 = &local_1a8;
  local_res20 = &puStack_190;
  local_218 = (longlong *)0x0;
  plStack_210 = (longlong *)0x0;
  local_208 = 0;
  FUN_1403ded50(&local_218,1,&local_228,(longlong *)&local_res20);
  local_res8[0] = QString::fromAscii_helper("usbcmd_upload_memory_func",0x19);
  FUN_1403e1290((longlong)local_58,(QString *)local_res8,(longlong *)&local_218);
  QString::~QString((QString *)local_res8);
  plVar2 = plStack_210;
  plVar4 = local_218;
  if (local_218 != (longlong *)0x0) {
    for (; plVar4 != plVar2; plVar4 = plVar4 + 3) {
      FUN_1403e4e40(plVar4);
    }
    plVar4 = local_218;
    if ((0xfff < (ulonglong)(((local_208 - (longlong)local_218) / 0x18) * 0x18)) &&
       (plVar4 = (longlong *)local_218[-1],
       0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)plVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar4);
    local_218 = (longlong *)0x0;
    plStack_210 = (longlong *)0x0;
    local_208 = 0;
  }
  _eh_vector_destructor_iterator_(&local_1a8,0x18,1,FUN_14030e8b0);
  _eh_vector_destructor_iterator_(&local_168,0x20,1,FUN_1400f48a0);
  local_198 = (undefined8 **)0xe;
  puStack_190 = (undefined8 *)0xf;
  local_1a8 = (undefined8 *)0x6761726f74735f5f;
  puStack_1a0 = (undefined8 *)0x646165725f65;
  local_178 = 9;
  uStack_170 = 0xf;
  local_188 = 0x6f69746974726170;
  uStack_180 = 0x6e;
  local_228 = &local_1a8;
  ppcStack_220 = (char **)&local_168;
  FUN_1403e0120((ulonglong *)&local_168,(longlong *)&local_228);
  local_1e8 = (undefined8 *)0xc;
  puStack_1e0 = (undefined8 *)0xf;
  local_1f8 = (undefined8 *)0x5f656761726f7473;
  puStack_1f0 = (undefined8 *)0x64616572;
  local_1c8 = 9;
  uStack_1c0 = 0xf;
  local_1d8 = (undefined8 *)0x6f69746974726170;
  puStack_1d0 = (undefined8 *)0x6e;
  local_228 = &local_1f8;
  ppcStack_220 = (char **)local_1b8;
  FUN_1403e0120(&uStack_150,(longlong *)&local_228);
  local_228 = &local_168;
  local_res20 = &local_138;
  local_218 = (longlong *)0x0;
  plStack_210 = (longlong *)0x0;
  local_208 = 0;
  FUN_1403ded50(&local_218,2,&local_228,(longlong *)&local_res20);
  QString::QString((QString *)local_res8,"__storage_read");
  FUN_1403e1290((longlong)local_58,(QString *)local_res8,(longlong *)&local_218);
  QString::~QString((QString *)local_res8);
  plVar2 = plStack_210;
  plVar4 = local_218;
  if (local_218 != (longlong *)0x0) {
    for (; plVar4 != plVar2; plVar4 = plVar4 + 3) {
      FUN_1403e4e40(plVar4);
    }
    plVar4 = local_218;
    if ((0xfff < (ulonglong)(((local_208 - (longlong)local_218) / 0x18) * 0x18)) &&
       (plVar4 = (longlong *)local_218[-1],
       0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)plVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar4);
    local_218 = (longlong *)0x0;
    plStack_210 = (longlong *)0x0;
    local_208 = 0;
  }
  _eh_vector_destructor_iterator_(&local_168,0x18,2,FUN_14030e8b0);
  _eh_vector_destructor_iterator_(&local_1f8,0x20,2,FUN_1400f48a0);
  _eh_vector_destructor_iterator_(&local_1a8,0x20,2,FUN_1400f48a0);
  local_1f8 = (undefined8 *)0x0;
  puStack_1f0 = (undefined8 *)0x0;
  local_1e8 = (undefined8 *)0x0;
  puStack_1e0 = (undefined8 *)0x0;
  FUN_1400ff800(&local_1f8,"rescue mode enter..",0x13);
  puStack_1d0 = (undefined8 *)0x0;
  local_1c8 = 4;
  uStack_1c0 = 0xf;
  local_1d8 = (undefined8 *)0x59414b4f;
  local_228 = &local_1f8;
  ppcStack_220 = (char **)local_1b8;
  FUN_1403e0120((ulonglong *)&local_1a8,(longlong *)&local_228);
  local_228 = &local_1a8;
  local_res20 = &puStack_190;
  local_218 = (longlong *)0x0;
  plStack_210 = (longlong *)0x0;
  local_208 = 0;
  FUN_1403ded50(&local_218,1,&local_228,(longlong *)&local_res20);
  QString::QString((QString *)local_res8,"get_rescue_version");
  FUN_1403e1290((longlong)local_58,(QString *)local_res8,(longlong *)&local_218);
  QString::~QString((QString *)local_res8);
  plVar2 = plStack_210;
  plVar4 = local_218;
  if (local_218 != (longlong *)0x0) {
    for (; plVar4 != plVar2; plVar4 = plVar4 + 3) {
      FUN_1403e4e40(plVar4);
    }
    plVar4 = local_218;
    if ((0xfff < (ulonglong)(((local_208 - (longlong)local_218) / 0x18) * 0x18)) &&
       (plVar4 = (longlong *)local_218[-1],
       0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)plVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar4);
    local_218 = (longlong *)0x0;
    plStack_210 = (longlong *)0x0;
    local_208 = 0;
  }
  _eh_vector_destructor_iterator_(&local_1a8,0x18,1,FUN_14030e8b0);
  _eh_vector_destructor_iterator_(&local_1f8,0x20,2,FUN_1400f48a0);
  local_f8 = (char *)0x0;
  uStack_f0 = 0;
  local_e8 = 0;
  uStack_e0 = 0;
  local_f8 = (char *)FUN_140e361a4(0x40);
  local_e8 = 0x32;
  uStack_e0 = 0x3f;
  builtin_strncpy(local_f8,"huawei_sec_cmd: cannot get oeminfo root type info\n",0x33);
  local_d8 = (char *)0x0;
  uStack_d0 = 0;
  local_c8 = 0;
  uStack_c0 = 0;
  local_d8 = (char *)FUN_140e361a4(0x20);
  local_c8 = 0x13;
  uStack_c0 = 0x1f;
  builtin_strncpy(local_d8,"oem_check_root_info",0x14);
  local_1f8 = (undefined8 *)0x0;
  puStack_1f0 = (undefined8 *)0x0;
  local_1e8 = (undefined8 *)0x0;
  puVar6 = (undefined8 *)FUN_140e361a4(0x40);
  local_1e8 = puVar6 + 8;
  local_res20 = &local_1f8;
  ppcVar11 = &local_f8;
  local_198 = &local_1f8;
  local_1f8 = puVar6;
  puStack_1f0 = puVar6;
  local_1a8 = puVar6;
  do {
    puStack_1a0 = puVar6;
    FUN_140293c50(puVar6,ppcVar11);
    puVar6 = puVar6 + 4;
    ppcVar11 = ppcVar11 + 4;
  } while (ppcVar11 != &local_b8);
  local_b8 = (char *)0x0;
  uStack_b0 = 0;
  local_a8 = 0;
  uStack_a0 = 0;
  puStack_1f0 = puVar6;
  puStack_1a0 = puVar6;
  local_b8 = (char *)FUN_140e361a4(0x30);
  local_a8 = 0x29;
  uStack_a0 = 0x2f;
  builtin_strncpy(local_b8,"[%d ms]usbloader: cannot get oeminfo_ops\n",0x2a);
  local_98 = (char *)0x0;
  uStack_90 = 0;
  local_88 = 0;
  uStack_80 = 0;
  local_98 = (char *)FUN_140e361a4(0x20);
  local_88 = 0x1c;
  uStack_80 = 0x1f;
  builtin_strncpy(local_98,"FAILread persist data failed",0x1d);
  local_78 = (char *)0x0;
  uStack_70 = 0;
  local_68 = 0;
  uStack_60 = 0;
  local_78 = (char *)FUN_140e361a4(0x20);
  local_68 = 0x16;
  uStack_60 = 0x1f;
  builtin_strncpy(local_78,"INFOcurrent status: %s",0x17);
  puStack_1e0 = (undefined8 *)0x0;
  local_1d8 = (undefined8 *)0x0;
  puStack_1d0 = (undefined8 *)0x0;
  puVar6 = (undefined8 *)FUN_140e361a4(0x60);
  puStack_1d0 = puVar6 + 0xc;
  local_res20 = &puStack_1e0;
  ppcVar11 = &local_b8;
  local_198 = &puStack_1e0;
  puStack_1e0 = puVar6;
  local_1d8 = puVar6;
  local_1a8 = puVar6;
  do {
    puStack_1a0 = puVar6;
    FUN_140293c50(puVar6,ppcVar11);
    puVar6 = puVar6 + 4;
    ppcVar11 = ppcVar11 + 4;
  } while (ppcVar11 != local_58);
  local_168 = (undefined8 *)0x0;
  uStack_160 = 0;
  local_158 = 0;
  uStack_150 = 0;
  local_1d8 = puVar6;
  puStack_1a0 = puVar6;
  FUN_1400ff800(&local_168,"common_oem_check_root_info",0x1a);
  local_148 = (char *)0x0;
  uStack_140 = 0;
  local_138 = (undefined8 *)0x0;
  uStack_130 = 0;
  local_148 = (char *)FUN_140e361a4(0x20);
  local_138 = (undefined8 *)0x1c;
  uStack_130 = 0x1f;
  builtin_strncpy(local_148,"FAILread persist data failed",0x1d);
  local_128 = 0;
  uStack_120 = 0;
  local_118 = 0;
  uStack_110 = 0;
  FUN_1400ff800(&local_128,"INFOcurrent status: %s",0x16);
  local_228 = &local_168;
  ppcStack_220 = &local_108;
  FUN_1403e0120(&local_1c8,(longlong *)&local_228);
  local_228 = &local_1f8;
  local_res20 = &local_1b0;
  local_218 = (longlong *)0x0;
  plStack_210 = (longlong *)0x0;
  local_208 = 0;
  FUN_1403ded50(&local_218,3,&local_228,(longlong *)&local_res20);
  local_res8[0] = QString::fromAscii_helper("oem_check_root_info",0x13);
  FUN_1403e1290((longlong)local_58,(QString *)local_res8,(longlong *)&local_218);
  QString::~QString((QString *)local_res8);
  plVar2 = plStack_210;
  plVar4 = local_218;
  if (local_218 != (longlong *)0x0) {
    for (; plVar4 != plVar2; plVar4 = plVar4 + 3) {
      FUN_1403e4e40(plVar4);
    }
    plVar4 = local_218;
    if ((0xfff < (ulonglong)(((local_208 - (longlong)local_218) / 0x18) * 0x18)) &&
       (plVar4 = (longlong *)local_218[-1],
       0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)plVar4)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar4);
    local_218 = (longlong *)0x0;
    plStack_210 = (longlong *)0x0;
    local_208 = 0;
  }
  _eh_vector_destructor_iterator_(&local_1f8,0x18,3,FUN_14030e8b0);
  _eh_vector_destructor_iterator_(&local_168,0x20,3,FUN_1400f48a0);
  _eh_vector_destructor_iterator_(&local_b8,0x20,3,FUN_1400f48a0);
  _eh_vector_destructor_iterator_(&local_f8,0x20,2,FUN_1400f48a0);
  uVar9 = FUN_1403e59d0(*param_1);
  lVar5 = *param_1;
  local_res8[0] = QString::fromAscii_helper("DX_UTIL_CmacDeriveKey",0x15);
  pQVar10 = FUN_1403e1160((longlong *)(lVar5 + 0x30),(QString *)local_res8);
  *(undefined8 *)pQVar10 = uVar9;
  QString::~QString((QString *)local_res8);
  *(undefined1 *)*param_1 = 1;
  uVar9 = FUN_1400f48a0((longlong *)local_58);
  return CONCAT71((int7)((ulonglong)uVar9 >> 8),1);
}


/* [VA: 0x1403e32c0 | MOBILeditForensic.exe.c:631389] */
undefined8 FUN_1403e32c0(longlong *param_1,undefined4 param_2,QByteArray *param_3)

{
  undefined8 *puVar1;
  code *pcVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  longlong *plVar6;
  longlong lVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  QString *pQVar10;
  QHashData *pQVar11;
  undefined1 *puVar12;
  QTypedArrayData<> *pQVar13;
  void *pvVar14;
  int iVar15;
  char **ppcVar16;
  QTypedArrayData<> *pQVar17;
  QTypedArrayData<> *pQVar18;
  QTypedArrayData<> *local_res20;
  QTypedArrayData<> *local_218 [2];
  QTypedArrayData<> *local_208;
  longlong *plStack_200;
  QTypedArrayData<> *local_1f8;
  QTypedArrayData<> *pQStack_1f0;
  longlong local_1e8;
  undefined8 *local_1e0;
  undefined8 *puStack_1d8;
  undefined8 *local_1d0;
  undefined8 *local_1c8;
  undefined8 *puStack_1c0;
  undefined8 *local_1b8;
  undefined8 *local_1b0;
  undefined8 *local_1a8;
  undefined8 **local_1a0;
  ulonglong local_198;
  void *local_190;
  undefined8 uStack_188;
  undefined8 local_180;
  ulonglong uStack_178;
  code *local_170;
  longlong local_168;
  char *local_160;
  undefined8 uStack_158;
  undefined8 local_150;
  undefined8 uStack_148;
  char *local_140;
  char *local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  char *local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  char *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  QTypedArrayData<> *pQStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  longlong local_98;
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
  
  *(undefined4 *)(*param_1 + 0x10) = param_2;
  uVar4 = FUN_1403dff30(param_3);
  *(undefined4 *)(*param_1 + 0x14) = uVar4;
  plVar6 = FUN_1403dfd40((longlong *)&local_1b0,&LAB_1403e5f00,(QByteArray *)(*param_1 + 8),0);
  FUN_1403e0ee0((longlong *)(*param_1 + 0x18),plVar6);
  if (local_1b0 != (undefined8 *)0x0) {
    puVar8 = local_1b0;
    if ((0xfff < (ulonglong)(((longlong)local_1a0 - (longlong)local_1b0 >> 3) * 8)) &&
       (puVar8 = (undefined8 *)local_1b0[-1],
       0x1f < (ulonglong)((longlong)local_1b0 + (-8 - (longlong)puVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar8);
  }
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,local_218,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x187);
  pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Xloader download address: ");
  pQVar10 = (QString *)QString::number((uint)&local_res20,*(int *)(*param_1 + 0x10));
  QTextStream::operator<<(pQVar9,pQVar10);
  QString::~QString((QString *)&local_res20);
  if (local_218[0] != (QTypedArrayData<> *)0x0) {
    (*(code *)**(undefined8 **)local_218[0])(local_218[0],1);
  }
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,local_218,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x188);
  pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Xloader runtime address: ");
  pQVar10 = (QString *)QString::number((uint)&local_res20,*(int *)(*param_1 + 0x14));
  QTextStream::operator<<(pQVar9,pQVar10);
  QString::~QString((QString *)&local_res20);
  if (local_218[0] != (QTypedArrayData<> *)0x0) {
    (*(code *)**(undefined8 **)local_218[0])(local_218[0],1);
  }
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,&local_res20,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x189);
  pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Found ");
  pQVar9 = QTextStream::operator<<
                     (pQVar9,*(longlong *)(*param_1 + 0x20) - *(longlong *)(*param_1 + 0x18) >> 3);
  QTextStream::operator<<(pQVar9," xloader functions");
  if (local_res20 != (QTypedArrayData<> *)0x0) {
    (*(code *)**(undefined8 **)local_res20)(local_res20,1);
  }
  lVar7 = *param_1;
  puVar8 = (undefined8 *)QByteArray::toStdString((QByteArray *)(lVar7 + 8));
  local_190 = (void *)*puVar8;
  uStack_188 = puVar8[1];
  local_180 = puVar8[2];
  uStack_178 = puVar8[3];
  puVar8[2] = 0;
  puVar8[3] = 0xf;
  *(undefined1 *)puVar8 = 0;
  local_170 = FUN_1403e7940;
  local_168 = lVar7;
  if (0xf < local_198) {
    puVar8 = local_1b0;
    if ((0xfff < local_198 + 1) &&
       (puVar8 = (undefined8 *)local_1b0[-1],
       0x1f < (ulonglong)((longlong)local_1b0 + (-8 - (longlong)puVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar8);
  }
  local_160 = (char *)0x0;
  uStack_158 = 0;
  local_150 = 0;
  uStack_148 = 0;
  local_160 = (char *)FUN_140e361a4(0x30);
  local_150 = 0x20;
  uStack_148 = 0x2f;
  builtin_strncpy(local_160,"Flash boot mode to read fastboot",0x21);
  local_1e0 = (undefined8 *)0x0;
  puStack_1d8 = (undefined8 *)0x0;
  local_1d0 = (undefined8 *)0x0;
  puVar8 = (undefined8 *)FUN_140e361a4(0x20);
  local_1d0 = puVar8 + 4;
  local_208 = (QTypedArrayData<> *)&local_1e0;
  ppcVar16 = &local_160;
  local_1a0 = &local_1e0;
  local_1e0 = puVar8;
  puStack_1d8 = puVar8;
  local_1b0 = puVar8;
  do {
    local_1a8 = puVar8;
    FUN_140293c50(puVar8,ppcVar16);
    puVar8 = puVar8 + 4;
    ppcVar16 = ppcVar16 + 4;
  } while (ppcVar16 != &local_140);
  local_138 = (char *)0x0;
  uStack_130 = 0;
  local_128 = 0;
  uStack_120 = 0;
  puStack_1d8 = puVar8;
  local_1a8 = puVar8;
  local_138 = (char *)FUN_140e361a4(0x20);
  local_128 = 0x11;
  uStack_120 = 0x1f;
  builtin_strncpy(local_138,"SecErr:0x%x 0x%x\n",0x12);
  local_108 = 0xd;
  uStack_100 = 0xf;
  local_118 = 0x66206b43644c7346;
  uStack_110 = 0xa216c6961;
  local_1c8 = (undefined8 *)0x0;
  puStack_1c0 = (undefined8 *)0x0;
  local_1b8 = (undefined8 *)0x0;
  puVar8 = (undefined8 *)FUN_140e361a4(0x40);
  local_1b8 = puVar8 + 8;
  local_208 = (QTypedArrayData<> *)&local_1c8;
  ppcVar16 = &local_138;
  local_1a0 = &local_1c8;
  local_1c8 = puVar8;
  puStack_1c0 = puVar8;
  local_1b0 = puVar8;
  do {
    local_1a8 = puVar8;
    FUN_140293c50(puVar8,ppcVar16);
    puVar8 = puVar8 + 4;
    ppcVar16 = ppcVar16 + 4;
  } while (ppcVar16 != &local_f8);
  local_208 = (QTypedArrayData<> *)&local_1e0;
  local_218[0] = (QTypedArrayData<> *)&local_1b0;
  local_1f8 = (QTypedArrayData<> *)0x0;
  pQStack_1f0 = (QTypedArrayData<> *)0x0;
  local_1e8 = 0;
  puStack_1c0 = puVar8;
  local_1a8 = puVar8;
  FUN_1403ded50(&local_1f8,2,&local_208,(longlong *)local_218);
  local_res20 = QString::fromAscii_helper("load_fastboot",0xd);
  local_218[0] = pQStack_1f0;
  pQVar13 = local_1f8;
  if (local_1f8 != pQStack_1f0) {
    do {
      pcVar2 = local_170;
      pQVar18 = *(QTypedArrayData<> **)(local_168 + 0x18);
      pQVar17 = *(QTypedArrayData<> **)(local_168 + 0x20);
      local_208 = pQVar17;
      if (pQVar18 != pQVar17) {
        do {
          lVar7 = 0;
          puVar1 = *(undefined8 **)(pQVar13 + 8);
          for (puVar8 = *(undefined8 **)pQVar13; puVar8 != puVar1; puVar8 = puVar8 + 4) {
            if (pcVar2 == FUN_1403e7940) {
              cVar3 = FUN_1405e4640(puVar8,&local_190,*(undefined8 **)pQVar18,0);
            }
            else {
              cVar3 = (*pcVar2)();
            }
            pQVar17 = local_208;
            if (cVar3 == '\0') break;
            lVar7 = lVar7 + 1;
          }
          if (lVar7 == (longlong)*(undefined8 **)(pQVar13 + 8) - (longlong)*(undefined8 **)pQVar13
                       >> 5) {
            puVar8 = *(undefined8 **)pQVar18;
            iVar15 = (int)puVar8;
            if (((iVar15 != -1) && (iVar5 = (int)((ulonglong)puVar8 >> 0x20), iVar5 != -1)) &&
               (iVar15 < iVar5)) {
              pQVar11 = FUN_1403e1160((longlong *)(local_168 + 0x30),(QString *)&local_res20);
              *(undefined8 **)pQVar11 = puVar8;
              lVar7 = FUN_1400e1f80();
              puVar8 = FUN_140565240(lVar7,local_218,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                                     ,0xe1);
              pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Found function ");
              pQVar9 = QTextStream::operator<<(pQVar9,(QString *)&local_res20);
              pQVar9 = QTextStream::operator<<(pQVar9," at ");
              pQVar10 = (QString *)QString::number((int)&local_208,iVar15);
              QTextStream::operator<<(pQVar9,pQVar10);
              QString::~QString((QString *)&local_208);
              pQVar13 = local_218[0];
              goto LAB_1403e38b6;
            }
            break;
          }
          pQVar18 = pQVar18 + 8;
        } while (pQVar18 != pQVar17);
      }
      pQVar13 = pQVar13 + 0x18;
    } while (pQVar13 != local_218[0]);
  }
  lVar7 = FUN_1400e1f80();
  puVar8 = FUN_140565240(lVar7,&local_208,3,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0xe6);
  pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Function ");
  pQVar9 = QTextStream::operator<<(pQVar9,(QString *)&local_res20);
  QTextStream::operator<<(pQVar9," not found");
  pQVar13 = local_208;
LAB_1403e38b6:
  if (pQVar13 != (QTypedArrayData<> *)0x0) {
    (*(code *)**(undefined8 **)pQVar13)(pQVar13,1);
  }
  QString::~QString((QString *)&local_res20);
  pQVar18 = pQStack_1f0;
  pQVar13 = local_1f8;
  if (local_1f8 != (QTypedArrayData<> *)0x0) {
    for (; pQVar13 != pQVar18; pQVar13 = pQVar13 + 0x18) {
      FUN_1403e4e40((longlong *)pQVar13);
    }
    pQVar13 = local_1f8;
    if ((0xfff < (ulonglong)(((local_1e8 - (longlong)local_1f8) / 0x18) * 0x18)) &&
       (pQVar13 = *(QTypedArrayData<> **)(local_1f8 + -8),
       (QTypedArrayData<> *)0x1f < local_1f8 + (-8 - (longlong)pQVar13))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pQVar13);
    local_1f8 = (QTypedArrayData<> *)0x0;
    pQStack_1f0 = (QTypedArrayData<> *)0x0;
    local_1e8 = 0;
  }
  _eh_vector_destructor_iterator_(&local_1e0,0x18,2,FUN_14030e8b0);
  _eh_vector_destructor_iterator_(&local_138,0x20,2,FUN_1400f48a0);
  _eh_vector_destructor_iterator_(&local_160,0x20,1,FUN_1400f48a0);
  local_f8 = (char *)0x0;
  uStack_f0 = 0;
  local_e8 = 0;
  uStack_e0 = 0;
  local_f8 = (char *)FUN_140e361a4(0x20);
  local_e8 = 0x17;
  uStack_e0 = 0x1f;
  builtin_strncpy(local_f8,"%s %s sec verify begin\n",0x18);
  local_d8 = (char *)0x0;
  uStack_d0 = 0;
  local_c8 = 0;
  pQStack_c0 = (QTypedArrayData<> *)0x0;
  local_res20 = (QTypedArrayData<> *)0x2f;
  local_d8 = (char *)FUN_1400ff730(&local_d8,(ulonglong *)&local_res20);
  local_c8 = 0x22;
  pQStack_c0 = local_res20;
  builtin_strncpy(local_d8,"%s %s sec verify end, lasted %dms\n",0x23);
  local_b8 = 0;
  uStack_b0 = 0;
  local_a8 = 0;
  uStack_a0 = 0;
  FUN_1400ff800(&local_b8,"%s %s error lcs!\n",0x11);
  local_208 = (QTypedArrayData<> *)&local_f8;
  plStack_200 = &local_98;
  FUN_1403e0120((ulonglong *)&local_1e0,(longlong *)&local_208);
  local_98 = 0;
  uStack_90 = 0;
  local_88 = 0;
  uStack_80 = 0;
  FUN_1400ff800(&local_98,"%s %s sec verify err(0x%x)!\n",0x1c);
  local_78 = 0;
  uStack_70 = 0;
  local_68 = 0;
  uStack_60 = 0;
  FUN_1400ff800(&local_78,"%s %s sec verify end, lasted %dms\n",0x22);
  local_58 = 0;
  uStack_50 = 0;
  local_48 = 0;
  uStack_40 = 0;
  FUN_1400ff800(&local_58,"%s %s error lcs!\n",0x11);
  local_208 = (QTypedArrayData<> *)&local_98;
  plStack_200 = (longlong *)&stack0xffffffffffffffc8;
  FUN_1403e0120((ulonglong *)&local_1c8,(longlong *)&local_208);
  local_208 = (QTypedArrayData<> *)&local_1e0;
  local_res20 = (QTypedArrayData<> *)&local_1b0;
  local_1f8 = (QTypedArrayData<> *)0x0;
  pQStack_1f0 = (QTypedArrayData<> *)0x0;
  local_1e8 = 0;
  FUN_1403ded50(&local_1f8,2,&local_208,(longlong *)&local_res20);
  local_218[0] = QString::fromAscii_helper("verify_fastboot",0xf);
  FUN_1403e1290((longlong)&local_190,(QString *)local_218,(longlong *)&local_1f8);
  QString::~QString((QString *)local_218);
  pQVar18 = pQStack_1f0;
  pQVar13 = local_1f8;
  if (local_1f8 != (QTypedArrayData<> *)0x0) {
    for (; pQVar13 != pQVar18; pQVar13 = pQVar13 + 0x18) {
      FUN_1403e4e40((longlong *)pQVar13);
    }
    pQVar13 = local_1f8;
    if ((0xfff < (ulonglong)(((local_1e8 - (longlong)local_1f8) / 0x18) * 0x18)) &&
       (pQVar13 = *(QTypedArrayData<> **)(local_1f8 + -8),
       (QTypedArrayData<> *)0x1f < local_1f8 + (-8 - (longlong)pQVar13))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pQVar13);
    local_1f8 = (QTypedArrayData<> *)0x0;
    pQStack_1f0 = (QTypedArrayData<> *)0x0;
    local_1e8 = 0;
  }
  _eh_vector_destructor_iterator_(&local_1e0,0x18,2,FUN_14030e8b0);
  _eh_vector_destructor_iterator_(&local_98,0x20,3,FUN_1400f48a0);
  _eh_vector_destructor_iterator_(&local_f8,0x20,3,FUN_1400f48a0);
  puVar12 = (undefined1 *)*param_1;
  *puVar12 = 1;
  if (0xf < uStack_178) {
    pvVar14 = local_190;
    if ((0xfff < uStack_178 + 1) &&
       (pvVar14 = *(void **)((longlong)local_190 + -8),
       0x1f < (ulonglong)((longlong)local_190 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    puVar12 = (undefined1 *)thunk_FUN_140e3676c(pvVar14);
  }
  return CONCAT71((int7)((ulonglong)puVar12 >> 8),1);
}


/* [VA: 0x1403e3e40 | MOBILeditForensic.exe.c:631781] */
void FUN_1403e3e40(ulonglong *param_1,ulonglong param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  void *pvVar3;
  longlong lVar4;
  void *pvVar5;
  undefined8 *puVar6;
  undefined8 local_res18;
  
  local_res18 = param_3;
  if (param_2 <= (ulonglong)((longlong)param_1[1] - (longlong)*param_1 >> 3)) {
    FUN_1403dfad0((undefined8 *)*param_1,(undefined8 *)param_1[1],&local_res18);
    return;
  }
  if (0x1fffffffffffffff < param_2) {
LAB_1403e3f75:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar2 = param_2 * 8;
  if (uVar2 == 0) {
    puVar6 = (undefined8 *)0x0;
  }
  else if (uVar2 < 0x1000) {
    puVar6 = (undefined8 *)FUN_140e361a4(uVar2);
  }
  else {
    if (uVar2 + 0x27 <= uVar2) goto LAB_1403e3f75;
    lVar4 = FUN_140e361a4(uVar2 + 0x27);
    if (lVar4 == 0) goto LAB_1403e3f52;
    puVar6 = (undefined8 *)(lVar4 + 0x27U & 0xffffffffffffffe0);
    puVar6[-1] = lVar4;
  }
  pvVar3 = (void *)*param_1;
  lVar4 = (longlong)(param_1[2] - (longlong)pvVar3) >> 3;
  if (lVar4 != 0) {
    pvVar5 = pvVar3;
    if ((0xfff < (ulonglong)(lVar4 * 8)) &&
       (pvVar5 = *(void **)((longlong)pvVar3 - 8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar5)))) {
LAB_1403e3f52:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  puVar1 = puVar6 + param_2;
  *param_1 = (ulonglong)puVar6;
  param_1[1] = (ulonglong)puVar1;
  param_1[2] = (ulonglong)puVar1;
  for (; puVar6 != puVar1; puVar6 = puVar6 + 1) {
    *puVar6 = param_3;
  }
  return;
}


/* [VA: 0x1403e3f80 | MOBILeditForensic.exe.c:631841] */
void FUN_1403e3f80(ulonglong *param_1,ulonglong param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  void *pvVar3;
  longlong lVar4;
  void *pvVar5;
  undefined8 *puVar6;
  undefined8 local_res18;
  
  local_res18 = param_3;
  if (param_2 <= (ulonglong)((longlong)param_1[1] - (longlong)*param_1 >> 3)) {
    FUN_1403dfb60((undefined8 *)*param_1,(undefined8 *)param_1[1],&local_res18);
    return;
  }
  if (0x1fffffffffffffff < param_2) {
LAB_1403e40b5:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar2 = param_2 * 8;
  if (uVar2 == 0) {
    puVar6 = (undefined8 *)0x0;
  }
  else if (uVar2 < 0x1000) {
    puVar6 = (undefined8 *)FUN_140e361a4(uVar2);
  }
  else {
    if (uVar2 + 0x27 <= uVar2) goto LAB_1403e40b5;
    lVar4 = FUN_140e361a4(uVar2 + 0x27);
    if (lVar4 == 0) goto LAB_1403e4092;
    puVar6 = (undefined8 *)(lVar4 + 0x27U & 0xffffffffffffffe0);
    puVar6[-1] = lVar4;
  }
  pvVar3 = (void *)*param_1;
  lVar4 = (longlong)(param_1[2] - (longlong)pvVar3) >> 3;
  if (lVar4 != 0) {
    pvVar5 = pvVar3;
    if ((0xfff < (ulonglong)(lVar4 * 8)) &&
       (pvVar5 = *(void **)((longlong)pvVar3 - 8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar5)))) {
LAB_1403e4092:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  puVar1 = puVar6 + param_2;
  *param_1 = (ulonglong)puVar6;
  param_1[1] = (ulonglong)puVar1;
  param_1[2] = (ulonglong)puVar1;
  for (; puVar6 != puVar1; puVar6 = puVar6 + 1) {
    *puVar6 = param_3;
  }
  return;
}


/* [VA: 0x1403e40c0 | MOBILeditForensic.exe.c:631901] */
void FUN_1403e40c0(ulonglong *param_1,ulonglong param_2,undefined8 param_3)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  void *pvVar3;
  longlong lVar4;
  void *pvVar5;
  undefined8 *puVar6;
  undefined8 local_res18;
  
  local_res18 = param_3;
  if (param_2 <= (ulonglong)((longlong)param_1[1] - (longlong)*param_1 >> 3)) {
    FUN_1403dfbf0((undefined8 *)*param_1,(undefined8 *)param_1[1],&local_res18);
    return;
  }
  if (0x1fffffffffffffff < param_2) {
LAB_1403e41f5:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar2 = param_2 * 8;
  if (uVar2 == 0) {
    puVar6 = (undefined8 *)0x0;
  }
  else if (uVar2 < 0x1000) {
    puVar6 = (undefined8 *)FUN_140e361a4(uVar2);
  }
  else {
    if (uVar2 + 0x27 <= uVar2) goto LAB_1403e41f5;
    lVar4 = FUN_140e361a4(uVar2 + 0x27);
    if (lVar4 == 0) goto LAB_1403e41d2;
    puVar6 = (undefined8 *)(lVar4 + 0x27U & 0xffffffffffffffe0);
    puVar6[-1] = lVar4;
  }
  pvVar3 = (void *)*param_1;
  lVar4 = (longlong)(param_1[2] - (longlong)pvVar3) >> 3;
  if (lVar4 != 0) {
    pvVar5 = pvVar3;
    if ((0xfff < (ulonglong)(lVar4 * 8)) &&
       (pvVar5 = *(void **)((longlong)pvVar3 - 8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar5)))) {
LAB_1403e41d2:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  puVar1 = puVar6 + param_2;
  *param_1 = (ulonglong)puVar6;
  param_1[1] = (ulonglong)puVar1;
  param_1[2] = (ulonglong)puVar1;
  for (; puVar6 != puVar1; puVar6 = puVar6 + 1) {
    *puVar6 = param_3;
  }
  return;
}


/* [VA: 0x1403e4200 | MOBILeditForensic.exe.c:631961] */
void FUN_1403e4200(ulonglong *param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  if (0x7ffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
    FUN_140313770();
  }
  uVar3 = param_2 * 0x20;
  if (uVar3 == 0) {
    uVar2 = 0;
  }
  else if (uVar3 < 0x1000) {
    uVar2 = FUN_140e361a4(uVar3);
  }
  else {
    if (uVar3 + 0x27 <= uVar3) {
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    lVar1 = FUN_140e361a4(uVar3 + 0x27);
    if (lVar1 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    uVar2 = lVar1 + 0x27U & 0xffffffffffffffe0;
    *(longlong *)(uVar2 - 8) = lVar1;
  }
  *param_1 = uVar2;
  param_1[1] = uVar2;
  param_1[2] = uVar2 + uVar3;
  return;
}


/* [VA: 0x1403e4290 | MOBILeditForensic.exe.c:632000] */
undefined8 * FUN_1403e4290(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}


/* [VA: 0x1403e42b0 | MOBILeditForensic.exe.c:632014] */
undefined8 * FUN_1403e42b0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e42d0 | MOBILeditForensic.exe.c:632024] */
undefined8 * FUN_1403e42d0(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x1403e42e0 | MOBILeditForensic.exe.c:632033] */
undefined8 * FUN_1403e42e0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e4300 | MOBILeditForensic.exe.c:632043] */
undefined8 * FUN_1403e4300(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  QString::QString((QString *)(param_2 + 2),(QString *)(param_1 + 0x10));
  return param_2;
}


/* [VA: 0x1403e4340 | MOBILeditForensic.exe.c:632054] */
undefined8 * FUN_1403e4340(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  QString::QString((QString *)(param_2 + 1),(QString *)(param_1 + 8));
  param_2[2] = *(undefined8 *)(param_1 + 0x10);
  return param_2;
}


/* [VA: 0x1403e4390 | MOBILeditForensic.exe.c:632065] */
undefined8 * FUN_1403e4390(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e43b0 | MOBILeditForensic.exe.c:632075] */
undefined8 * FUN_1403e43b0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e43d0 | MOBILeditForensic.exe.c:632085] */
undefined8 * FUN_1403e43d0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e43f0 | MOBILeditForensic.exe.c:632095] */
void FUN_1403e43f0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403e4400 | MOBILeditForensic.exe.c:632107] */
void FUN_1403e4400(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403e4410 | MOBILeditForensic.exe.c:632119] */
void FUN_1403e4410(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403e4420 | MOBILeditForensic.exe.c:632131] */
void FUN_1403e4420(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403e4430 | MOBILeditForensic.exe.c:632143] */
void FUN_1403e4430(void *param_1,char param_2)

{
  QString::~QString((QString *)((longlong)param_1 + 0x10));
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
  }
  return;
}


/* [VA: 0x1403e4470 | MOBILeditForensic.exe.c:632155] */
void FUN_1403e4470(void *param_1,char param_2)

{
  QString::~QString((QString *)((longlong)param_1 + 8));
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
  }
  return;
}


/* [VA: 0x1403e44b0 | MOBILeditForensic.exe.c:632167] */
void FUN_1403e44b0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403e44c0 | MOBILeditForensic.exe.c:632179] */
void FUN_1403e44c0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403e44d0 | MOBILeditForensic.exe.c:632191] */
void FUN_1403e44d0(void *param_1,char param_2)

{
  if (param_2 != '\0') {
    thunk_FUN_140e3676c(param_1);
    return;
  }
  return;
}


/* [VA: 0x1403e44e0 | MOBILeditForensic.exe.c:632203] */
undefined8 FUN_1403e44e0(longlong param_1,QByteArray *param_2,int *param_3)

{
  int iVar1;
  uint7 uVar3;
  int *piVar2;
  
  if (*(int *)(param_1 + 8) != 0) {
    QByteArray::append(*(QByteArray **)(param_1 + 0x10),param_2);
    iVar1 = *(int *)(param_1 + 8) - *(int *)(**(longlong **)(param_1 + 0x10) + 4);
    *param_3 = iVar1;
    return CONCAT71((uint7)(uint3)((uint)iVar1 >> 8),1);
  }
  iVar1 = *(int *)(*(longlong *)param_2 + 4);
  uVar3 = (uint7)((ulonglong)*(longlong *)param_2 >> 8);
  if (iVar1 == 0) {
    *param_3 = 4;
    return CONCAT71(uVar3,1);
  }
  if (iVar1 == 4) {
    piVar2 = (int *)QByteArray::data(param_2);
    iVar1 = *piVar2;
    *(int *)(param_1 + 8) = iVar1;
    *param_3 = iVar1;
    return CONCAT71((int7)((ulonglong)piVar2 >> 8),1);
  }
  return (ulonglong)uVar3 << 8;
}


/* [VA: 0x1403e4570 | MOBILeditForensic.exe.c:632234] */
void FUN_1403e4570(longlong param_1,int *param_2)

{
  FUN_1403e1760((longlong *)(param_1 + 8),param_2);
  return;
}


/* [VA: 0x1403e4580 | MOBILeditForensic.exe.c:632243] */
undefined1 FUN_1403e4580(undefined8 param_1,undefined8 param_2,QByteArray *param_3)

{
  QByteArray::clear(param_3);
  return 1;
}


/* [VA: 0x1403e45a0 | MOBILeditForensic.exe.c:632252] */
void FUN_1403e45a0(longlong param_1,int *param_2,QByteArray *param_3)

{
  FUN_1403e1a40((longlong *)(param_1 + 8),param_2,param_3);
  return;
}


/* [VA: 0x1403e45b0 | MOBILeditForensic.exe.c:632261] */
void FUN_1403e45b0(longlong param_1,int *param_2)

{
  FUN_1403e1da0((longlong *)(param_1 + 8),param_2);
  return;
}


/* [VA: 0x1403e45c0 | MOBILeditForensic.exe.c:632270] */
void FUN_1403e45c0(longlong param_1,int *param_2,QByteArray *param_3)

{
  FUN_1403e1f50((QString *)(param_1 + 8),param_2,param_3);
  return;
}


/* [VA: 0x1403e45d0 | MOBILeditForensic.exe.c:632279] */
void FUN_1403e45d0(longlong param_1,undefined4 *param_2,QByteArray *param_3)

{
  FUN_1403e2280((longlong *)(param_1 + 8),*param_2,param_3);
  return;
}


/* [VA: 0x1403e45e0 | MOBILeditForensic.exe.c:632288] */
void FUN_1403e45e0(longlong param_1,undefined4 *param_2,QByteArray *param_3)

{
  FUN_1403e32c0((longlong *)(param_1 + 8),*param_2,param_3);
  return;
}


/* [VA: 0x1403e45f0 | MOBILeditForensic.exe.c:632297] */
undefined8 FUN_1403e45f0(longlong param_1,undefined8 param_2,QByteArray *param_3)

{
  QByteArray *pQVar1;
  
  pQVar1 = QByteArray::operator=(param_3,*(QByteArray **)(param_1 + 8));
  return CONCAT71((int7)((ulonglong)pQVar1 >> 8),1);
}


/* [VA: 0x1403e4610 | MOBILeditForensic.exe.c:632308] */
void FUN_1403e4610(longlong param_1,ulonglong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  bool bVar7;
  uint uVar8;
  ulonglong uVar9;
  longlong lVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  
  for (lVar10 = 0x3f; 0xfffffffffffffffU >> lVar10 == 0; lVar10 = lVar10 + -1) {
  }
  if ((ulonglong)(1L << ((byte)lVar10 & 0x3f)) < param_2) {
                    // WARNING: Subroutine does not return
    std::_Xlength_error("invalid hash bucket count");
  }
  plVar1 = *(longlong **)(param_1 + 8);
  uVar9 = param_2 - 1 | 1;
  lVar10 = 0x3f;
  if (uVar9 != 0) {
    for (; uVar9 >> lVar10 == 0; lVar10 = lVar10 + -1) {
    }
  }
  lVar10 = 1L << ((char)lVar10 + 1U & 0x3f);
  FUN_1403e3e40((ulonglong *)(param_1 + 0x18),lVar10 * 2,plVar1);
  *(longlong *)(param_1 + 0x38) = lVar10;
  *(longlong *)(param_1 + 0x30) = lVar10 + -1;
  plVar6 = (longlong *)**(undefined8 **)(param_1 + 8);
joined_r0x0001403e4688:
  do {
    while( true ) {
      while( true ) {
        if (plVar6 == plVar1) {
          return;
        }
        plVar2 = (longlong *)*plVar6;
        uVar8 = qHash((QString *)(plVar6 + 2),0x784ff0a);
        puVar12 = (undefined8 *)
                  ((*(ulonglong *)(param_1 + 0x30) & (ulonglong)uVar8) * 0x10 +
                  *(longlong *)(param_1 + 0x18));
        if ((longlong *)*puVar12 != plVar1) break;
        *puVar12 = plVar6;
        puVar12[1] = plVar6;
        plVar6 = plVar2;
      }
      plVar11 = (longlong *)puVar12[1];
      bVar7 = operator==((QString *)(plVar6 + 2),(QString *)(plVar11 + 2));
      if (!bVar7) break;
      plVar11 = (longlong *)*plVar11;
      if (plVar11 != plVar6) {
        plVar3 = (longlong *)plVar6[1];
        *plVar3 = (longlong)plVar2;
        puVar4 = (undefined8 *)plVar2[1];
        *puVar4 = plVar11;
        puVar5 = (undefined8 *)plVar11[1];
        *puVar5 = plVar6;
        plVar11[1] = (longlong)puVar4;
        plVar2[1] = (longlong)plVar3;
        plVar6[1] = (longlong)puVar5;
      }
      puVar12[1] = plVar6;
      plVar6 = plVar2;
    }
    if ((longlong *)*puVar12 != plVar11) {
      do {
        plVar11 = (longlong *)plVar11[1];
        bVar7 = operator==((QString *)(plVar6 + 2),(QString *)(plVar11 + 2));
        if (bVar7) {
          lVar10 = *plVar11;
          plVar11 = (longlong *)plVar6[1];
          *plVar11 = (longlong)plVar2;
          plVar3 = (longlong *)plVar2[1];
          *plVar3 = lVar10;
          puVar12 = *(undefined8 **)(lVar10 + 8);
          *puVar12 = plVar6;
          *(longlong **)(lVar10 + 8) = plVar3;
          plVar2[1] = (longlong)plVar11;
          plVar6[1] = (longlong)puVar12;
          plVar6 = plVar2;
          goto joined_r0x0001403e4688;
        }
      } while ((longlong *)*puVar12 != plVar11);
    }
    plVar3 = (longlong *)plVar6[1];
    *plVar3 = (longlong)plVar2;
    puVar4 = (undefined8 *)plVar2[1];
    *puVar4 = plVar11;
    puVar5 = (undefined8 *)plVar11[1];
    *puVar5 = plVar6;
    plVar11[1] = (longlong)puVar4;
    plVar2[1] = (longlong)plVar3;
    plVar6[1] = (longlong)puVar5;
    *puVar12 = plVar6;
    plVar6 = plVar2;
  } while( true );
}


/* [VA: 0x1403e47d0 | MOBILeditForensic.exe.c:632413] */
void FUN_1403e47d0(longlong param_1,ulonglong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  bool bVar7;
  uint uVar8;
  ulonglong uVar9;
  longlong lVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  
  for (lVar10 = 0x3f; 0xfffffffffffffffU >> lVar10 == 0; lVar10 = lVar10 + -1) {
  }
  if ((ulonglong)(1L << ((byte)lVar10 & 0x3f)) < param_2) {
                    // WARNING: Subroutine does not return
    std::_Xlength_error("invalid hash bucket count");
  }
  plVar1 = *(longlong **)(param_1 + 8);
  uVar9 = param_2 - 1 | 1;
  lVar10 = 0x3f;
  if (uVar9 != 0) {
    for (; uVar9 >> lVar10 == 0; lVar10 = lVar10 + -1) {
    }
  }
  lVar10 = 1L << ((char)lVar10 + 1U & 0x3f);
  FUN_1403e3f80((ulonglong *)(param_1 + 0x18),lVar10 * 2,plVar1);
  *(longlong *)(param_1 + 0x38) = lVar10;
  *(longlong *)(param_1 + 0x30) = lVar10 + -1;
  plVar6 = (longlong *)**(undefined8 **)(param_1 + 8);
joined_r0x0001403e4848:
  do {
    while( true ) {
      while( true ) {
        if (plVar6 == plVar1) {
          return;
        }
        plVar2 = (longlong *)*plVar6;
        uVar8 = qHash((QString *)(plVar6 + 2),0x784ff0a);
        puVar12 = (undefined8 *)
                  ((*(ulonglong *)(param_1 + 0x30) & (ulonglong)uVar8) * 0x10 +
                  *(longlong *)(param_1 + 0x18));
        if ((longlong *)*puVar12 != plVar1) break;
        *puVar12 = plVar6;
        puVar12[1] = plVar6;
        plVar6 = plVar2;
      }
      plVar11 = (longlong *)puVar12[1];
      bVar7 = operator==((QString *)(plVar6 + 2),(QString *)(plVar11 + 2));
      if (!bVar7) break;
      plVar11 = (longlong *)*plVar11;
      if (plVar11 != plVar6) {
        plVar3 = (longlong *)plVar6[1];
        *plVar3 = (longlong)plVar2;
        puVar4 = (undefined8 *)plVar2[1];
        *puVar4 = plVar11;
        puVar5 = (undefined8 *)plVar11[1];
        *puVar5 = plVar6;
        plVar11[1] = (longlong)puVar4;
        plVar2[1] = (longlong)plVar3;
        plVar6[1] = (longlong)puVar5;
      }
      puVar12[1] = plVar6;
      plVar6 = plVar2;
    }
    if ((longlong *)*puVar12 != plVar11) {
      do {
        plVar11 = (longlong *)plVar11[1];
        bVar7 = operator==((QString *)(plVar6 + 2),(QString *)(plVar11 + 2));
        if (bVar7) {
          lVar10 = *plVar11;
          plVar11 = (longlong *)plVar6[1];
          *plVar11 = (longlong)plVar2;
          plVar3 = (longlong *)plVar2[1];
          *plVar3 = lVar10;
          puVar12 = *(undefined8 **)(lVar10 + 8);
          *puVar12 = plVar6;
          *(longlong **)(lVar10 + 8) = plVar3;
          plVar2[1] = (longlong)plVar11;
          plVar6[1] = (longlong)puVar12;
          plVar6 = plVar2;
          goto joined_r0x0001403e4848;
        }
      } while ((longlong *)*puVar12 != plVar11);
    }
    plVar3 = (longlong *)plVar6[1];
    *plVar3 = (longlong)plVar2;
    puVar4 = (undefined8 *)plVar2[1];
    *puVar4 = plVar11;
    puVar5 = (undefined8 *)plVar11[1];
    *puVar5 = plVar6;
    plVar11[1] = (longlong)puVar4;
    plVar2[1] = (longlong)plVar3;
    plVar6[1] = (longlong)puVar5;
    *puVar12 = plVar6;
    plVar6 = plVar2;
  } while( true );
}


/* [VA: 0x1403e4990 | MOBILeditForensic.exe.c:632518] */
void FUN_1403e4990(longlong param_1,ulonglong param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  longlong *plVar6;
  bool bVar7;
  uint uVar8;
  ulonglong uVar9;
  longlong lVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  
  for (lVar10 = 0x3f; 0xfffffffffffffffU >> lVar10 == 0; lVar10 = lVar10 + -1) {
  }
  if ((ulonglong)(1L << ((byte)lVar10 & 0x3f)) < param_2) {
                    // WARNING: Subroutine does not return
    std::_Xlength_error("invalid hash bucket count");
  }
  plVar1 = *(longlong **)(param_1 + 8);
  uVar9 = param_2 - 1 | 1;
  lVar10 = 0x3f;
  if (uVar9 != 0) {
    for (; uVar9 >> lVar10 == 0; lVar10 = lVar10 + -1) {
    }
  }
  lVar10 = 1L << ((char)lVar10 + 1U & 0x3f);
  FUN_1403e40c0((ulonglong *)(param_1 + 0x18),lVar10 * 2,plVar1);
  *(longlong *)(param_1 + 0x38) = lVar10;
  *(longlong *)(param_1 + 0x30) = lVar10 + -1;
  plVar6 = (longlong *)**(undefined8 **)(param_1 + 8);
joined_r0x0001403e4a08:
  do {
    while( true ) {
      while( true ) {
        if (plVar6 == plVar1) {
          return;
        }
        plVar2 = (longlong *)*plVar6;
        uVar8 = qHash((QString *)(plVar6 + 2),0x784ff0a);
        puVar12 = (undefined8 *)
                  ((*(ulonglong *)(param_1 + 0x30) & (ulonglong)uVar8) * 0x10 +
                  *(longlong *)(param_1 + 0x18));
        if ((longlong *)*puVar12 != plVar1) break;
        *puVar12 = plVar6;
        puVar12[1] = plVar6;
        plVar6 = plVar2;
      }
      plVar11 = (longlong *)puVar12[1];
      bVar7 = operator==((QString *)(plVar6 + 2),(QString *)(plVar11 + 2));
      if (!bVar7) break;
      plVar11 = (longlong *)*plVar11;
      if (plVar11 != plVar6) {
        plVar3 = (longlong *)plVar6[1];
        *plVar3 = (longlong)plVar2;
        puVar4 = (undefined8 *)plVar2[1];
        *puVar4 = plVar11;
        puVar5 = (undefined8 *)plVar11[1];
        *puVar5 = plVar6;
        plVar11[1] = (longlong)puVar4;
        plVar2[1] = (longlong)plVar3;
        plVar6[1] = (longlong)puVar5;
      }
      puVar12[1] = plVar6;
      plVar6 = plVar2;
    }
    if ((longlong *)*puVar12 != plVar11) {
      do {
        plVar11 = (longlong *)plVar11[1];
        bVar7 = operator==((QString *)(plVar6 + 2),(QString *)(plVar11 + 2));
        if (bVar7) {
          lVar10 = *plVar11;
          plVar11 = (longlong *)plVar6[1];
          *plVar11 = (longlong)plVar2;
          plVar3 = (longlong *)plVar2[1];
          *plVar3 = lVar10;
          puVar12 = *(undefined8 **)(lVar10 + 8);
          *puVar12 = plVar6;
          *(longlong **)(lVar10 + 8) = plVar3;
          plVar2[1] = (longlong)plVar11;
          plVar6[1] = (longlong)puVar12;
          plVar6 = plVar2;
          goto joined_r0x0001403e4a08;
        }
      } while ((longlong *)*puVar12 != plVar11);
    }
    plVar3 = (longlong *)plVar6[1];
    *plVar3 = (longlong)plVar2;
    puVar4 = (undefined8 *)plVar2[1];
    *puVar4 = plVar11;
    puVar5 = (undefined8 *)plVar11[1];
    *puVar5 = plVar6;
    plVar11[1] = (longlong)puVar4;
    plVar2[1] = (longlong)plVar3;
    plVar6[1] = (longlong)puVar5;
    *puVar12 = plVar6;
    plVar6 = plVar2;
  } while( true );
}


/* [VA: 0x1403e4b50 | MOBILeditForensic.exe.c:632623] */
longlong FUN_1403e4b50(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4b60 | MOBILeditForensic.exe.c:632631] */
longlong FUN_1403e4b60(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4b70 | MOBILeditForensic.exe.c:632639] */
longlong FUN_1403e4b70(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4b80 | MOBILeditForensic.exe.c:632647] */
longlong FUN_1403e4b80(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4b90 | MOBILeditForensic.exe.c:632655] */
longlong FUN_1403e4b90(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4ba0 | MOBILeditForensic.exe.c:632663] */
longlong FUN_1403e4ba0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4bb0 | MOBILeditForensic.exe.c:632671] */
longlong FUN_1403e4bb0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4bc0 | MOBILeditForensic.exe.c:632679] */
longlong FUN_1403e4bc0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4bd0 | MOBILeditForensic.exe.c:632687] */
longlong FUN_1403e4bd0(longlong param_1)

{
  return param_1 + 8;
}


/* [VA: 0x1403e4be0 | MOBILeditForensic.exe.c:632695] */
undefined8 * FUN_1403e4be0(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  uVar1 = *(undefined8 *)(param_1 + 0x10);
  param_2[1] = *(undefined8 *)(param_1 + 8);
  param_2[2] = uVar1;
  return param_2;
}


/* [VA: 0x1403e4c00 | MOBILeditForensic.exe.c:632709] */
undefined8 * FUN_1403e4c00(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e4c20 | MOBILeditForensic.exe.c:632719] */
undefined8 * FUN_1403e4c20(undefined8 param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  return param_2;
}


/* [VA: 0x1403e4c30 | MOBILeditForensic.exe.c:632728] */
undefined8 * FUN_1403e4c30(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e4c50 | MOBILeditForensic.exe.c:632738] */
undefined8 * FUN_1403e4c50(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  QString::QString((QString *)(param_2 + 2),(QString *)(param_1 + 0x10));
  return param_2;
}


/* [VA: 0x1403e4c90 | MOBILeditForensic.exe.c:632749] */
undefined8 * FUN_1403e4c90(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  QString::QString((QString *)(param_2 + 1),(QString *)(param_1 + 8));
  param_2[2] = *(undefined8 *)(param_1 + 0x10);
  return param_2;
}


/* [VA: 0x1403e4ce0 | MOBILeditForensic.exe.c:632760] */
undefined8 * FUN_1403e4ce0(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e4d00 | MOBILeditForensic.exe.c:632770] */
undefined8 * FUN_1403e4d00(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e4d20 | MOBILeditForensic.exe.c:632780] */
undefined8 * FUN_1403e4d20(longlong param_1,undefined8 *param_2)

{
  *param_2 = std::_Func_impl_no_alloc<>::vftable;
  param_2[1] = *(undefined8 *)(param_1 + 8);
  return param_2;
}


/* [VA: 0x1403e4d40 | MOBILeditForensic.exe.c:632790] */
void FUN_1403e4d40(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  undefined8 uVar2;
  
  plVar1 = (longlong *)param_2[7];
  if (plVar1 != (longlong *)0x0) {
    if (plVar1 == param_2) {
      uVar2 = (**(code **)(*plVar1 + 8))(plVar1,param_1);
      *(undefined8 *)(param_1 + 0x38) = uVar2;
      plVar1 = (longlong *)param_2[7];
      if (plVar1 != (longlong *)0x0) {
        (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_2);
        param_2[7] = 0;
        return;
      }
    }
    else {
      *(longlong **)(param_1 + 0x38) = plVar1;
      param_2[7] = 0;
    }
  }
  return;
}


/* [VA: 0x1403e4db0 | MOBILeditForensic.exe.c:632818] */
TypeDescriptor * FUN_1403e4db0(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::deviceImageListener(QByteArray&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4dc0 | MOBILeditForensic.exe.c:632827] */
TypeDescriptor * FUN_1403e4dc0(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::disableVerifiedBootModifier(qunlocking::kirin::_anon_30C381AE::SImageContext_const&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4dd0 | MOBILeditForensic.exe.c:632836] */
TypeDescriptor * FUN_1403e4dd0(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::enableIfModifier(bool,std::function<>)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4de0 | MOBILeditForensic.exe.c:632845] */
TypeDescriptor * FUN_1403e4de0(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::fastbootCommandHandlerModifier(qunlocking::kirin::_anon_30C381AE::SImageContext_const&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4df0 | MOBILeditForensic.exe.c:632854] */
TypeDescriptor * FUN_1403e4df0(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::functionStartAddressModifier(qunlocking::kirin::_anon_30C381AE::SImageContext_const&___ptr64,QString_const&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4e00 | MOBILeditForensic.exe.c:632863] */
TypeDescriptor * FUN_1403e4e00(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::hookFastbootOperatorModifier(QString_const&___ptr64,qunlocking::kirin::_anon_30C381AE::SImageContext_const&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4e10 | MOBILeditForensic.exe.c:632872] */
TypeDescriptor * FUN_1403e4e10(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::initializeFastbootContextInvoker(qunlocking::kirin::_anon_30C381AE::SImageContext&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4e20 | MOBILeditForensic.exe.c:632881] */
TypeDescriptor * FUN_1403e4e20(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::initializeXloaderContextInvoker(qunlocking::kirin::_anon_30C381AE::SImageContext&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4e30 | MOBILeditForensic.exe.c:632890] */
TypeDescriptor * FUN_1403e4e30(void)

{
  return &`class_std::function<>___cdecl_qunlocking::kirin::_anon_30C381AE::loadSecureImageModifier(QByteArray_const&___ptr64)'
          ::__l2::<lambda_1>::RTTI_Type_Descriptor;
}


/* [VA: 0x1403e4e40 | MOBILeditForensic.exe.c:632899] */
void FUN_1403e4e40(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_14030de00((longlong *)*param_1,(longlong *)param_1[1]);
    pvVar1 = (void *)*param_1;
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffffe0U)) &&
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


/* [VA: 0x1403e4eb0 | MOBILeditForensic.exe.c:632925] */
void FUN_1403e4eb0(longlong *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  longlong *plVar3;
  void *pvVar4;
  
  plVar3 = (longlong *)*param_1;
  if (plVar3 != (longlong *)0x0) {
    plVar1 = (longlong *)param_1[1];
    for (; plVar3 != plVar1; plVar3 = plVar3 + 3) {
      FUN_1403e4e40(plVar3);
    }
    pvVar2 = (void *)*param_1;
    pvVar4 = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0x18) * 0x18)) &&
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


/* [VA: 0x1403e4f70 | MOBILeditForensic.exe.c:632957] */
longlong * FUN_1403e4f70(longlong param_1,longlong *param_2,longlong *param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  longlong *plVar5;
  uint uVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  
  if (param_2 == param_3) {
    return param_3;
  }
  lVar1 = *(longlong *)(param_1 + 0x18);
  puVar2 = *(undefined8 **)(param_1 + 8);
  puVar3 = (undefined8 *)param_2[1];
  uVar6 = qHash((QString *)(param_2 + 2),0x784ff0a);
  plVar7 = (longlong *)(((ulonglong)uVar6 & *(ulonglong *)(param_1 + 0x30)) * 0x10 + lVar1);
  plVar4 = (longlong *)*plVar7;
  plVar10 = (longlong *)plVar7[1];
  plVar9 = param_2;
  while( true ) {
    plVar5 = (longlong *)plVar9[10];
    plVar11 = (longlong *)*plVar9;
    if (plVar5 != (longlong *)0x0) {
      (**(code **)(*plVar5 + 0x20))(plVar5,plVar5 != plVar9 + 3);
      plVar9[10] = 0;
    }
    QString::~QString((QString *)(plVar9 + 2));
    thunk_FUN_140e3676c(plVar9);
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
    if (plVar9 == plVar10) break;
    plVar9 = plVar11;
    if (plVar11 == param_3) {
      if (plVar4 == param_2) {
        *plVar7 = (longlong)plVar11;
      }
LAB_1403e512a:
      *puVar3 = plVar11;
      plVar11[1] = (longlong)puVar3;
      return param_3;
    }
  }
  puVar8 = puVar3;
  if (plVar4 == param_2) {
    *plVar7 = (longlong)puVar2;
    puVar8 = puVar2;
  }
  plVar7[1] = (longlong)puVar8;
  while (plVar11 != param_3) {
    uVar6 = qHash((QString *)(plVar11 + 2),0x784ff0a);
    plVar9 = (longlong *)(((ulonglong)uVar6 & *(ulonglong *)(param_1 + 0x30)) * 0x10 + lVar1);
    plVar4 = (longlong *)plVar9[1];
    plVar10 = plVar11;
    while( true ) {
      plVar7 = (longlong *)plVar10[10];
      plVar11 = (longlong *)*plVar10;
      if (plVar7 != (longlong *)0x0) {
        (**(code **)(*plVar7 + 0x20))(plVar7,plVar7 != plVar10 + 3);
        plVar10[10] = 0;
      }
      QString::~QString((QString *)(plVar10 + 2));
      thunk_FUN_140e3676c(plVar10);
      *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
      if (plVar10 == plVar4) break;
      plVar10 = plVar11;
      if (plVar11 == param_3) {
        *plVar9 = (longlong)plVar11;
        goto LAB_1403e512a;
      }
    }
    *plVar9 = (longlong)puVar2;
    plVar9[1] = (longlong)puVar2;
  }
  goto LAB_1403e512a;
}


/* [VA: 0x1403e5190 | MOBILeditForensic.exe.c:633041] */
longlong * FUN_1403e5190(longlong param_1,longlong *param_2,longlong *param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  longlong *plVar5;
  uint uVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  
  if (param_2 == param_3) {
    return param_3;
  }
  lVar1 = *(longlong *)(param_1 + 0x18);
  puVar2 = *(undefined8 **)(param_1 + 8);
  puVar3 = (undefined8 *)param_2[1];
  uVar6 = qHash((QString *)(param_2 + 2),0x784ff0a);
  plVar7 = (longlong *)(((ulonglong)uVar6 & *(ulonglong *)(param_1 + 0x30)) * 0x10 + lVar1);
  plVar4 = (longlong *)*plVar7;
  plVar10 = (longlong *)plVar7[1];
  plVar9 = param_2;
  while( true ) {
    plVar5 = (longlong *)plVar9[10];
    plVar11 = (longlong *)*plVar9;
    if (plVar5 != (longlong *)0x0) {
      (**(code **)(*plVar5 + 0x20))(plVar5,plVar5 != plVar9 + 3);
      plVar9[10] = 0;
    }
    QString::~QString((QString *)(plVar9 + 2));
    thunk_FUN_140e3676c(plVar9);
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
    if (plVar9 == plVar10) break;
    plVar9 = plVar11;
    if (plVar11 == param_3) {
      if (plVar4 == param_2) {
        *plVar7 = (longlong)plVar11;
      }
LAB_1403e534a:
      *puVar3 = plVar11;
      plVar11[1] = (longlong)puVar3;
      return param_3;
    }
  }
  puVar8 = puVar3;
  if (plVar4 == param_2) {
    *plVar7 = (longlong)puVar2;
    puVar8 = puVar2;
  }
  plVar7[1] = (longlong)puVar8;
  while (plVar11 != param_3) {
    uVar6 = qHash((QString *)(plVar11 + 2),0x784ff0a);
    plVar9 = (longlong *)(((ulonglong)uVar6 & *(ulonglong *)(param_1 + 0x30)) * 0x10 + lVar1);
    plVar4 = (longlong *)plVar9[1];
    plVar10 = plVar11;
    while( true ) {
      plVar7 = (longlong *)plVar10[10];
      plVar11 = (longlong *)*plVar10;
      if (plVar7 != (longlong *)0x0) {
        (**(code **)(*plVar7 + 0x20))(plVar7,plVar7 != plVar10 + 3);
        plVar10[10] = 0;
      }
      QString::~QString((QString *)(plVar10 + 2));
      thunk_FUN_140e3676c(plVar10);
      *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
      if (plVar10 == plVar4) break;
      plVar10 = plVar11;
      if (plVar11 == param_3) {
        *plVar9 = (longlong)plVar11;
        goto LAB_1403e534a;
      }
    }
    *plVar9 = (longlong)puVar2;
    plVar9[1] = (longlong)puVar2;
  }
  goto LAB_1403e534a;
}


/* [VA: 0x1403e53b0 | MOBILeditForensic.exe.c:633125] */
longlong * FUN_1403e53b0(longlong param_1,longlong *param_2,longlong *param_3)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  longlong *plVar4;
  longlong *plVar5;
  uint uVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  
  if (param_2 == param_3) {
    return param_3;
  }
  lVar1 = *(longlong *)(param_1 + 0x18);
  puVar2 = *(undefined8 **)(param_1 + 8);
  puVar3 = (undefined8 *)param_2[1];
  uVar6 = qHash((QString *)(param_2 + 2),0x784ff0a);
  plVar7 = (longlong *)(((ulonglong)uVar6 & *(ulonglong *)(param_1 + 0x30)) * 0x10 + lVar1);
  plVar4 = (longlong *)*plVar7;
  plVar10 = (longlong *)plVar7[1];
  plVar9 = param_2;
  while( true ) {
    plVar5 = (longlong *)plVar9[10];
    plVar11 = (longlong *)*plVar9;
    if (plVar5 != (longlong *)0x0) {
      (**(code **)(*plVar5 + 0x20))(plVar5,plVar5 != plVar9 + 3);
      plVar9[10] = 0;
    }
    QString::~QString((QString *)(plVar9 + 2));
    thunk_FUN_140e3676c(plVar9);
    *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
    if (plVar9 == plVar10) break;
    plVar9 = plVar11;
    if (plVar11 == param_3) {
      if (plVar4 == param_2) {
        *plVar7 = (longlong)plVar11;
      }
LAB_1403e556a:
      *puVar3 = plVar11;
      plVar11[1] = (longlong)puVar3;
      return param_3;
    }
  }
  puVar8 = puVar3;
  if (plVar4 == param_2) {
    *plVar7 = (longlong)puVar2;
    puVar8 = puVar2;
  }
  plVar7[1] = (longlong)puVar8;
  while (plVar11 != param_3) {
    uVar6 = qHash((QString *)(plVar11 + 2),0x784ff0a);
    plVar9 = (longlong *)(((ulonglong)uVar6 & *(ulonglong *)(param_1 + 0x30)) * 0x10 + lVar1);
    plVar4 = (longlong *)plVar9[1];
    plVar10 = plVar11;
    while( true ) {
      plVar7 = (longlong *)plVar10[10];
      plVar11 = (longlong *)*plVar10;
      if (plVar7 != (longlong *)0x0) {
        (**(code **)(*plVar7 + 0x20))(plVar7,plVar7 != plVar10 + 3);
        plVar10[10] = 0;
      }
      QString::~QString((QString *)(plVar10 + 2));
      thunk_FUN_140e3676c(plVar10);
      *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + -1;
      if (plVar10 == plVar4) break;
      plVar10 = plVar11;
      if (plVar11 == param_3) {
        *plVar9 = (longlong)plVar11;
        goto LAB_1403e556a;
      }
    }
    *plVar9 = (longlong)puVar2;
    plVar9[1] = (longlong)puVar2;
  }
  goto LAB_1403e556a;
}


/* [VA: 0x1403e55d0 | MOBILeditForensic.exe.c:633209] */
void FUN_1403e55d0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1403e55f0 | MOBILeditForensic.exe.c:633218] */
void FUN_1403e55f0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1403e5610 | MOBILeditForensic.exe.c:633227] */
void FUN_1403e5610(longlong param_1)

{
  longlong *plVar1;
  undefined8 local_res8;
  
  if (*(ulonglong *)(param_1 + 0x10) != 0) {
    plVar1 = *(longlong **)(param_1 + 8);
    if (*(ulonglong *)(param_1 + 0x10) < *(ulonglong *)(param_1 + 0x38) >> 3) {
      FUN_1403e4f70(param_1,(longlong *)*plVar1,plVar1);
      return;
    }
    FUN_1403df090(param_1 + 8,plVar1);
    *(undefined8 *)*(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + 8);
    *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
    *(undefined8 *)(param_1 + 0x10) = 0;
    local_res8 = *(undefined8 *)(param_1 + 8);
    FUN_1403dfad0(*(undefined8 **)(param_1 + 0x18),*(undefined8 **)(param_1 + 0x20),&local_res8);
  }
  return;
}


/* [VA: 0x1403e56a0 | MOBILeditForensic.exe.c:633251] */
void FUN_1403e56a0(longlong param_1)

{
  longlong *plVar1;
  undefined8 local_res8;
  
  if (*(ulonglong *)(param_1 + 0x10) != 0) {
    plVar1 = *(longlong **)(param_1 + 8);
    if (*(ulonglong *)(param_1 + 0x10) < *(ulonglong *)(param_1 + 0x38) >> 3) {
      FUN_1403e5190(param_1,(longlong *)*plVar1,plVar1);
      return;
    }
    FUN_1403df120(param_1 + 8,plVar1);
    *(undefined8 *)*(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + 8);
    *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
    *(undefined8 *)(param_1 + 0x10) = 0;
    local_res8 = *(undefined8 *)(param_1 + 8);
    FUN_1403dfb60(*(undefined8 **)(param_1 + 0x18),*(undefined8 **)(param_1 + 0x20),&local_res8);
  }
  return;
}


/* [VA: 0x1403e5730 | MOBILeditForensic.exe.c:633275] */
void FUN_1403e5730(longlong param_1)

{
  longlong *plVar1;
  undefined8 local_res8;
  
  if (*(ulonglong *)(param_1 + 0x10) != 0) {
    plVar1 = *(longlong **)(param_1 + 8);
    if (*(ulonglong *)(param_1 + 0x10) < *(ulonglong *)(param_1 + 0x38) >> 3) {
      FUN_1403e53b0(param_1,(longlong *)*plVar1,plVar1);
      return;
    }
    FUN_1403df1b0(param_1 + 8,plVar1);
    *(undefined8 *)*(undefined8 *)(param_1 + 8) = *(undefined8 *)(param_1 + 8);
    *(longlong *)(*(longlong *)(param_1 + 8) + 8) = *(longlong *)(param_1 + 8);
    *(undefined8 *)(param_1 + 0x10) = 0;
    local_res8 = *(undefined8 *)(param_1 + 8);
    FUN_1403dfbf0(*(undefined8 **)(param_1 + 0x18),*(undefined8 **)(param_1 + 0x20),&local_res8);
  }
  return;
}


/* [VA: 0x1403e57c0 | MOBILeditForensic.exe.c:633299] */
QByteArray *
FUN_1403e57c0(QByteArray *param_1,QByteArray *param_2,longlong param_3,QByteArray *param_4)

{
  QByteArray *pQVar1;
  ulonglong uVar2;
  int iVar3;
  QByteArray local_res20 [8];
  QByteArray local_30 [8];
  QByteArray local_28 [8];
  QByteArray local_20 [8];
  
  iVar3 = 0;
  QByteArray::QByteArray(local_res20);
  if (-1 < *(int *)(*(longlong *)param_4 + 4) + -0x1000) {
    do {
      pQVar1 = (QByteArray *)QByteArray::mid(param_4,(int)local_20,iVar3);
      pQVar1 = (QByteArray *)QByteArray::QByteArray(local_28,pQVar1);
      pQVar1 = QByteArray::append(pQVar1,param_2);
      QByteArray::QByteArray(local_30,pQVar1);
      QByteArray::~QByteArray(local_28);
      QByteArray::operator=(local_res20,local_30);
      QByteArray::~QByteArray(local_30);
      QByteArray::~QByteArray(local_20);
      uVar2 = FUN_1403e76d0(local_res20,param_3,'\x01');
      if ((char)uVar2 != '\0') {
        QByteArray::QByteArray(param_1,local_res20);
        goto LAB_1403e58ac;
      }
      iVar3 = iVar3 + 0x1000;
    } while (iVar3 <= *(int *)(*(longlong *)param_4 + 4) + -0x1000);
  }
  QByteArray::QByteArray(param_1);
LAB_1403e58ac:
  QByteArray::~QByteArray(local_res20);
  return param_1;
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


/* [VA: 0x1403e5950 | MOBILeditForensic.exe.c:633382] */
void FUN_1403e5950(longlong param_1,undefined8 *param_2)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_1 + 8);
  *param_2 = 0;
  *(undefined4 *)(param_2 + 1) = uVar1;
  QString::QString((QString *)(param_2 + 2),(QString *)(param_1 + 0x10));
  *(undefined4 *)(param_2 + 3) = *(undefined4 *)(param_1 + 0x18);
  return;
}


/* [VA: 0x1403e5990 | MOBILeditForensic.exe.c:633397] */
void FUN_1403e5990(longlong param_1,undefined8 *param_2)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_1 + 8);
  *param_2 = 0;
  *(undefined4 *)(param_2 + 1) = uVar1;
  QString::QString((QString *)(param_2 + 2),(QString *)(param_1 + 0x10));
  param_2[3] = *(undefined8 *)(param_1 + 0x18);
  return;
}


/* [VA: 0x1403e59d0 | MOBILeditForensic.exe.c:633412] */
undefined8 FUN_1403e59d0(longlong param_1)

{
  uint *puVar1;
  undefined8 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *this;
  QString *pQVar5;
  void *pvVar6;
  uint *puVar7;
  undefined8 *local_res8;
  undefined8 *local_res10;
  void *local_28 [3];
  ulonglong local_10;
  
  QByteArray::toStdString((QByteArray *)(param_1 + 8));
  puVar7 = *(uint **)(param_1 + 0x18);
  puVar1 = *(uint **)(param_1 + 0x20);
  do {
    if (puVar7 == puVar1) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res8,3,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                             ,0x156);
      QTextStream::operator<<((QTextStream *)*puVar4,"Function DX_UTIL_CmacDeriveKey not found");
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      uVar2 = 0xffffffffffffffff;
LAB_1403e5a72:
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
      return uVar2;
    }
    uVar2 = FUN_1403e7050((longlong)local_28,puVar7);
    if ((char)uVar2 != '\0') {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res10,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                             ,0x151);
      this = QTextStream::operator<<((QTextStream *)*puVar4,"Found DX_UTIL_CmacDeriveKey at ");
      pQVar5 = (QString *)QString::number((int)&local_res8,*puVar7);
      QTextStream::operator<<(this,pQVar5);
      QString::~QString((QString *)&local_res8);
      if (local_res10 != (undefined8 *)0x0) {
        (**(code **)*local_res10)(local_res10,1);
      }
      uVar2 = *(undefined8 *)puVar7;
      goto LAB_1403e5a72;
    }
    puVar7 = puVar7 + 2;
  } while( true );
}


/* [VA: 0x1403e5b50 | MOBILeditForensic.exe.c:633477] */
undefined8 FUN_1403e5b50(longlong param_1,QString *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  QByteArray *pQVar6;
  QByteArray *this;
  char *pcVar7;
  longlong lVar8;
  undefined8 *puVar9;
  QTextStream *pQVar10;
  QString *pQVar11;
  QHashData *pQVar12;
  longlong *plVar13;
  longlong *plVar14;
  undefined8 uVar15;
  int iVar16;
  uint local_res8;
  undefined4 uStackX_c;
  int local_res18 [2];
  QByteArray local_res20 [8];
  QByteArray local_48 [8];
  QByteArray local_40 [8];
  QByteArray local_38 [8];
  undefined8 *local_30;
  
  local_res8 = 0;
  pQVar6 = (QByteArray *)QString::toUtf8(param_2);
  local_res8 = local_res8 & 0xffffff00;
  this = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_res18,(char *)&local_res8,1);
  pQVar6 = QByteArray::append(this,pQVar6);
  QByteArray::QByteArray(local_res20,pQVar6);
  QByteArray::~QByteArray((QByteArray *)local_res18);
  pQVar6 = (QByteArray *)QByteArray::QByteArray((QByteArray *)local_res18,local_res20);
  pQVar6 = QByteArray::append(pQVar6,'\0');
  QByteArray::QByteArray(local_40,pQVar6);
  local_res8 = 3;
  QByteArray::~QByteArray((QByteArray *)local_res18);
  QByteArray::~QByteArray(local_res20);
  QByteArray::~QByteArray(local_48);
  iVar3 = QByteArray::indexOf((QByteArray *)(param_1 + 8),local_40,0);
  if (iVar3 != -1) {
    local_res18[0] = iVar3 + *(int *)(param_1 + 0x14) + 1;
    pQVar6 = (QByteArray *)QByteArray::fromRawData((char *)local_38,(int)local_res18);
    iVar3 = QByteArray::indexOf((QByteArray *)(param_1 + 8),pQVar6,0);
    QByteArray::~QByteArray(local_38);
    if ((-1 < iVar3) && (iVar16 = iVar3 + 0x20, iVar16 <= *(int *)(*(longlong *)(param_1 + 8) + 4)))
    {
      pcVar7 = QByteArray::data((QByteArray *)(param_1 + 8));
      iVar4 = FUN_1403dfa80((undefined4 *)(pcVar7 + (longlong)iVar3 + 0x18));
      if (iVar4 == *(int *)(param_1 + 0x14) + 0x20 + iVar3) {
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_30,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                               ,0xcf);
        pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Operator ");
        pQVar10 = QTextStream::operator<<(pQVar10,param_2);
        pQVar10 = QTextStream::operator<<(pQVar10," functions found at ");
        pQVar11 = (QString *)QString::number((int)local_38,iVar16);
        QTextStream::operator<<(pQVar10,pQVar11);
        QString::~QString((QString *)local_38);
        if (local_30 != (undefined8 *)0x0) {
          (**(code **)*local_30)(local_30,1);
        }
        plVar1 = (longlong *)(param_1 + 0x38);
        QString::fromUtf8((char *)local_48,0x41ce56f0);
        local_res8 = 7;
        QString::append((QString *)local_48,param_2);
        if (1 < *(uint *)(*plVar1 + 0x10)) {
          pQVar12 = QHashData::detach_helper
                              ((QHashData *)*plVar1,FUN_1403e5950,
                               (_func_void_Node_ptr *)&LAB_1403e5930,0x20,8);
          iVar3 = *(int *)(*plVar1 + 0x10);
          if (iVar3 == 0) {
LAB_1403e5db6:
            QHashData::free_helper((QHashData *)*plVar1,(_func_void_Node_ptr *)&LAB_1403e5930);
          }
          else if (iVar3 != -1) {
            LOCK();
            piVar2 = (int *)(*plVar1 + 0x10);
            iVar3 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar3 == 1) goto LAB_1403e5db6;
          }
          *plVar1 = (longlong)pQVar12;
        }
        uVar5 = qHash((QString *)local_48,*(uint *)(*plVar1 + 0x24));
        plVar13 = FUN_1403e5f20(plVar1,(QString *)local_48,uVar5);
        pQVar12 = (QHashData *)*plVar1;
        if ((QHashData *)*plVar13 == pQVar12) {
          if (*(int *)(pQVar12 + 0x20) <= *(int *)(pQVar12 + 0x14)) {
            QHashData::rehash(pQVar12,*(short *)(pQVar12 + 0x1e) + 1);
            plVar13 = FUN_1403e5f20(plVar1,(QString *)local_48,uVar5);
          }
          plVar14 = QHashData::allocateNode((QHashData *)*plVar1,8);
          *plVar14 = *plVar13;
          *(uint *)(plVar14 + 1) = uVar5;
          QString::QString((QString *)(plVar14 + 2),(QString *)local_48);
          pQVar12 = (QHashData *)(plVar14 + 3);
          *(undefined4 *)pQVar12 = 0;
          *plVar13 = (longlong)plVar14;
          *(int *)(*plVar1 + 0x14) = *(int *)(*plVar1 + 0x14) + 1;
        }
        else {
          pQVar12 = (QHashData *)*plVar13 + 0x18;
        }
        *(int *)pQVar12 = iVar16;
        QString::~QString((QString *)local_48);
        uVar15 = 1;
        goto LAB_1403e5edb;
      }
    }
  }
  lVar8 = FUN_1400e1f80();
  puVar9 = FUN_140565240(lVar8,(undefined8 *)&local_res8,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0xd5);
  pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Cannot find operator ");
  pQVar10 = QTextStream::operator<<(pQVar10,param_2);
  QTextStream::operator<<(pQVar10," functions");
  puVar9 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
  if (puVar9 != (undefined8 *)0x0) {
    (**(code **)*puVar9)(puVar9,1);
  }
  uVar15 = 0;
LAB_1403e5edb:
  QByteArray::~QByteArray(local_40);
  return uVar15;
}


/* [VA: 0x1403e5f20 | MOBILeditForensic.exe.c:633613] */
longlong * FUN_1403e5f20(longlong *param_1,QString *param_2,uint param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  bool bVar3;
  longlong lVar4;
  longlong *plVar5;
  
  lVar1 = *param_1;
  if (*(uint *)(lVar1 + 0x20) == 0) {
    return param_1;
  }
  uVar2 = (ulonglong)param_3 % (ulonglong)*(uint *)(lVar1 + 0x20);
  plVar5 = (longlong *)(*(longlong *)(lVar1 + 8) + uVar2 * 8);
  lVar4 = *(longlong *)(*(longlong *)(lVar1 + 8) + uVar2 * 8);
  if (lVar4 != lVar1) {
    do {
      if ((param_3 == *(uint *)(lVar4 + 8)) &&
         (bVar3 = operator==(param_2,(QString *)(lVar4 + 0x10)), bVar3)) {
        return plVar5;
      }
      plVar5 = (longlong *)*plVar5;
      lVar4 = *plVar5;
    } while (lVar4 != *param_1);
  }
  return plVar5;
}


/* [VA: 0x1403e5fb0 | MOBILeditForensic.exe.c:633644] */
longlong * FUN_1403e5fb0(longlong *param_1,QString *param_2,uint param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  bool bVar3;
  longlong lVar4;
  longlong *plVar5;
  
  lVar1 = *param_1;
  if (*(uint *)(lVar1 + 0x20) == 0) {
    return param_1;
  }
  uVar2 = (ulonglong)param_3 % (ulonglong)*(uint *)(lVar1 + 0x20);
  plVar5 = (longlong *)(*(longlong *)(lVar1 + 8) + uVar2 * 8);
  lVar4 = *(longlong *)(*(longlong *)(lVar1 + 8) + uVar2 * 8);
  if (lVar4 != lVar1) {
    do {
      if ((param_3 == *(uint *)(lVar4 + 8)) &&
         (bVar3 = operator==(param_2,(QString *)(lVar4 + 0x10)), bVar3)) {
        return plVar5;
      }
      plVar5 = (longlong *)*plVar5;
      lVar4 = *plVar5;
    } while (lVar4 != *param_1);
  }
  return plVar5;
}


/* [VA: 0x1403e6040 | MOBILeditForensic.exe.c:633675] */
undefined8 FUN_1403e6040(float *param_1,char param_2)

{
  float *pfVar1;
  longlong lVar2;
  undefined ***pppuVar3;
  QByteArray *this;
  longlong *plVar4;
  undefined8 extraout_RAX;
  undefined8 uVar5;
  QByteArray *pQVar6;
  undefined ***pppuVar7;
  QByteArray *local_res18;
  QTypedArrayData<> *local_res20;
  undefined8 local_488;
  longlong lStack_480;
  undefined **local_478;
  longlong local_470;
  QString local_468 [40];
  undefined ***local_440;
  undefined **local_438;
  longlong local_430;
  QString local_428 [40];
  undefined ***local_400;
  undefined **local_3f8 [7];
  undefined ***local_3c0;
  undefined **local_3b8 [7];
  undefined ***local_380;
  undefined **local_378;
  longlong local_370;
  QString local_368 [40];
  undefined ***local_340;
  undefined **local_338;
  QString local_330 [8];
  longlong local_328;
  undefined ***local_300;
  undefined **local_2f8;
  QString local_2f0 [8];
  longlong local_2e8;
  undefined ***local_2c0;
  undefined **local_2b0;
  longlong local_2a8;
  undefined ***local_278;
  undefined **local_270;
  longlong local_268;
  undefined ***local_238;
  undefined **local_230;
  longlong local_228;
  undefined ***local_1f8;
  undefined **local_1f0;
  longlong local_1e8;
  undefined ***local_1b8;
  undefined **local_1b0;
  longlong local_1a8;
  undefined ***local_178;
  undefined **local_170;
  ulonglong local_168;
  longlong lStack_160;
  undefined ***local_138;
  undefined **local_130;
  ulonglong local_128;
  longlong lStack_120;
  undefined ***local_f8;
  undefined **local_f0;
  ulonglong local_e8;
  longlong lStack_e0;
  undefined ***local_b8;
  undefined **local_b0;
  longlong local_a8;
  undefined ***local_78;
  undefined **local_70;
  longlong local_68;
  undefined ***local_38;
  
  pQVar6 = (QByteArray *)0x0;
  this = (QByteArray *)FUN_140e361a4(0x98);
  if (this != (QByteArray *)0x0) {
    *(undefined8 *)this = 0;
    *(undefined8 *)(this + 8) = 0;
    *(undefined8 *)(this + 0x10) = 0;
    *(undefined8 *)(this + 0x18) = 0;
    *(undefined8 *)(this + 0x20) = 0;
    *(undefined8 *)(this + 0x28) = 0;
    *(undefined8 *)(this + 0x30) = 0;
    *(undefined8 *)(this + 0x38) = 0;
    *(undefined8 *)(this + 0x40) = 0;
    *(undefined8 *)(this + 0x48) = 0;
    *(undefined8 *)(this + 0x50) = 0;
    *(undefined8 *)(this + 0x58) = 0;
    *(undefined8 *)(this + 0x60) = 0;
    *(undefined8 *)(this + 0x68) = 0;
    *(undefined8 *)(this + 0x70) = 0;
    *(undefined8 *)(this + 0x78) = 0;
    *(undefined8 *)(this + 0x80) = 0;
    *(undefined8 *)(this + 0x88) = 0;
    *(undefined8 *)(this + 0x90) = 0;
    QByteArray::QByteArray(this);
    QByteArray::QByteArray(this + 8);
    QByteArray::QByteArray(this + 0x10);
    this[0x18] = (QByteArray)0x0;
    QByteArray::QByteArray(this + 0x20);
    *(undefined8 *)(this + 0x28) = 0;
    *(undefined8 *)(this + 0x30) = 0;
    *(undefined8 *)(this + 0x38) = 0;
    *(undefined8 *)(this + 0x40) = 0;
    *(code **)(this + 0x48) = shared_null_exref;
    *(code **)(this + 0x50) = shared_null_exref;
    this[0x58] = (QByteArray)0x0;
    QByteArray::QByteArray(this + 0x60);
    *(undefined8 *)(this + 0x68) = 0;
    *(undefined8 *)(this + 0x70) = 0;
    *(undefined8 *)(this + 0x78) = 0;
    *(undefined8 *)(this + 0x80) = 0;
    *(code **)(this + 0x88) = shared_null_exref;
    *(code **)(this + 0x90) = shared_null_exref;
    pQVar6 = this;
  }
  pfVar1 = param_1 + 0x30;
  local_res18 = pQVar6;
  FUN_1403dece0((undefined8 *)pfVar1,&local_res18);
  pQVar6 = local_res18;
  if (local_res18 != (QByteArray *)0x0) {
    FUN_1403e0d10((longlong)(local_res18 + 0x58));
    FUN_1403e0d10((longlong)(pQVar6 + 0x18));
    QByteArray::~QByteArray(pQVar6 + 0x10);
    QByteArray::~QByteArray(pQVar6 + 8);
    QByteArray::~QByteArray(pQVar6);
    thunk_FUN_140e3676c(pQVar6);
  }
  local_2a8 = *(longlong *)pfVar1;
  local_2b0 = std::_Func_impl_no_alloc<>::vftable;
  local_278 = &local_2b0;
  local_res18 = (QByteArray *)QString::fromAscii_helper("load-xloader",0xc);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != &local_2b0) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)&local_2b0);
  }
  QString::~QString((QString *)&local_res18);
  if (local_278 != (undefined ***)0x0) {
    (*(code *)(*local_278)[4])
              (local_278,CONCAT71((int7)((ulonglong)&local_2b0 >> 8),local_278 != &local_2b0));
  }
  local_268 = *(longlong *)pfVar1 + 8;
  local_270 = std::_Func_impl_no_alloc<>::vftable;
  local_238 = &local_270;
  local_res18 = (QByteArray *)QString::fromAscii_helper("load-uce",8);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != &local_270) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)&local_270);
  }
  QString::~QString((QString *)&local_res18);
  if (local_238 != (undefined ***)0x0) {
    (*(code *)(*local_238)[4])
              (local_238,CONCAT71((int7)((ulonglong)&local_270 >> 8),local_238 != &local_270));
  }
  local_228 = *(longlong *)pfVar1 + 0x10;
  local_230 = std::_Func_impl_no_alloc<>::vftable;
  local_1f8 = &local_230;
  local_res18 = (QByteArray *)QString::fromAscii_helper("load-fastboot",0xd);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != &local_230) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)&local_230);
  }
  QString::~QString((QString *)&local_res18);
  if (local_1f8 != (undefined ***)0x0) {
    (*(code *)(*local_1f8)[4])
              (local_1f8,CONCAT71((int7)((ulonglong)&local_230 >> 8),local_1f8 != &local_230));
  }
  lStack_480 = *(longlong *)pfVar1 + 0x20;
  local_488 = (ulonglong)local_488._4_4_ << 0x20;
  local_170 = std::_Func_impl_no_alloc<>::vftable;
  local_168 = local_488;
  local_138 = &local_170;
  lStack_160 = lStack_480;
  local_res18 = (QByteArray *)QString::fromAscii_helper("device-fastboot",0xf);
  plVar4 = FUN_1403df500(param_1 + 0x10,&local_488,(QString *)&local_res18);
  FUN_1403e0de0((longlong *)(*plVar4 + 0x18),(longlong *)&local_170);
  QString::~QString((QString *)&local_res18);
  if (local_138 != (undefined ***)0x0) {
    (*(code *)(*local_138)[4])
              (local_138,CONCAT71((int7)((ulonglong)&local_170 >> 8),local_138 != &local_170));
  }
  lStack_480 = *(longlong *)pfVar1 + 0x60;
  local_488 = local_488 & 0xffffffff00000000;
  local_130 = std::_Func_impl_no_alloc<>::vftable;
  local_128 = local_488;
  local_f8 = &local_130;
  lStack_120 = lStack_480;
  local_res18 = (QByteArray *)QString::fromAscii_helper("device-xloader",0xe);
  plVar4 = FUN_1403df500(param_1 + 0x10,&local_488,(QString *)&local_res18);
  FUN_1403e0de0((longlong *)(*plVar4 + 0x18),(longlong *)&local_130);
  QString::~QString((QString *)&local_res18);
  if (local_f8 != (undefined ***)0x0) {
    (*(code *)(*local_f8)[4])
              (local_f8,CONCAT71((int7)((ulonglong)&local_130 >> 8),local_f8 != &local_130));
  }
  lStack_480 = *(longlong *)pfVar1 + 8;
  local_488 = local_488 & 0xffffffff00000000;
  local_f0 = std::_Func_impl_no_alloc<>::vftable;
  local_e8 = local_488;
  local_b8 = &local_f0;
  lStack_e0 = lStack_480;
  local_res18 = (QByteArray *)QString::fromAscii_helper("device-uce",10);
  plVar4 = FUN_1403df500(param_1 + 0x10,&local_488,(QString *)&local_res18);
  FUN_1403e0de0((longlong *)(*plVar4 + 0x18),(longlong *)&local_f0);
  QString::~QString((QString *)&local_res18);
  if (local_b8 != (undefined ***)0x0) {
    (*(code *)(*local_b8)[4])
              (local_b8,CONCAT71((int7)((ulonglong)&local_f0 >> 8),local_b8 != &local_f0));
  }
  local_a8 = *(longlong *)pfVar1 + 0x58;
  local_b0 = std::_Func_impl_no_alloc<>::vftable;
  local_78 = &local_b0;
  local_res18 = (QByteArray *)QString::fromAscii_helper("initialize-xloader-context",0x1a);
  plVar4 = FUN_1403df7c0(param_1 + 0x20,&local_488,(QString *)&local_res18);
  FUN_1403e0e60((longlong *)(*plVar4 + 0x18),(longlong *)&local_b0);
  QString::~QString((QString *)&local_res18);
  if (local_78 != (undefined ***)0x0) {
    (*(code *)(*local_78)[4])
              (local_78,CONCAT71((int7)((ulonglong)&local_b0 >> 8),local_78 != &local_b0));
  }
  local_68 = *(longlong *)pfVar1 + 0x18;
  local_70 = std::_Func_impl_no_alloc<>::vftable;
  local_38 = &local_70;
  local_res18 = (QByteArray *)QString::fromAscii_helper("initialize-fastboot-context",0x1b);
  plVar4 = FUN_1403df7c0(param_1 + 0x20,&local_488,(QString *)&local_res18);
  FUN_1403e0e60((longlong *)(*plVar4 + 0x18),(longlong *)&local_70);
  QString::~QString((QString *)&local_res18);
  if (local_38 != (undefined ***)0x0) {
    (*(code *)(*local_38)[4])
              (local_38,CONCAT71((int7)((ulonglong)&local_70 >> 8),local_38 != &local_70));
  }
  local_res20 = QString::fromAscii_helper("load_fastboot",0xd);
  local_488 = *(longlong *)pfVar1 + 0x58;
  QString::QString((QString *)&lStack_480,(QString *)&local_res20);
  local_440 = (undefined ***)0x0;
  local_478 = std::_Func_impl_no_alloc<>::vftable;
  local_470 = local_488;
  QString::QString(local_468,(QString *)&lStack_480);
  local_440 = &local_478;
  QString::~QString((QString *)&lStack_480);
  if (param_2 == '\0') {
    local_3f8[0] = std::_Func_impl_no_alloc<>::vftable;
    local_3c0 = local_3f8;
    if (local_440 != (undefined ***)0x0) {
      (*(code *)(*local_440)[4])
                (local_440,CONCAT71((int7)((ulonglong)&local_478 >> 8),local_440 != &local_478));
      goto LAB_1403e686d;
    }
  }
  else {
    local_3c0 = (undefined ***)0x0;
    if (local_440 != (undefined ***)0x0) {
      if (local_440 == &local_478) {
        local_3c0 = (undefined ***)(*(code *)(*local_440)[1])(local_440,local_3f8);
        if (local_440 == (undefined ***)0x0) goto LAB_1403e6872;
        (*(code *)(*local_440)[4])
                  (local_440,CONCAT71((int7)((ulonglong)&local_478 >> 8),local_440 != &local_478));
      }
      else {
        local_3c0 = local_440;
      }
LAB_1403e686d:
      local_440 = (undefined ***)0x0;
    }
  }
LAB_1403e6872:
  local_res18 = (QByteArray *)QString::fromAscii_helper("normalboot-fastboot",0x13);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != local_3f8) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)local_3f8);
  }
  QString::~QString((QString *)&local_res18);
  if (local_3c0 != (undefined ***)0x0) {
    (*(code *)(*local_3c0)[4])
              (local_3c0,CONCAT71((int7)((ulonglong)local_3f8 >> 8),local_3c0 != local_3f8));
    local_3c0 = (undefined ***)0x0;
  }
  QString::~QString((QString *)&local_res20);
  local_res20 = QString::fromAscii_helper("load_fastboot",0xd);
  local_488 = *(longlong *)pfVar1 + 0x58;
  QString::QString((QString *)&lStack_480,(QString *)&local_res20);
  local_400 = (undefined ***)0x0;
  local_438 = std::_Func_impl_no_alloc<>::vftable;
  local_430 = local_488;
  QString::QString(local_428,(QString *)&lStack_480);
  local_400 = &local_438;
  QString::~QString((QString *)&lStack_480);
  if (param_2 == '\0') {
    local_380 = (undefined ***)0x0;
    if (local_400 == (undefined ***)0x0) goto LAB_1403e6a2b;
    if (local_400 == &local_438) {
      local_380 = (undefined ***)(*(code *)(*local_400)[1])(local_400,local_3b8);
      goto LAB_1403e6a02;
    }
    local_380 = local_400;
  }
  else {
    local_3b8[0] = std::_Func_impl_no_alloc<>::vftable;
    local_380 = local_3b8;
LAB_1403e6a02:
    if (local_400 == (undefined ***)0x0) goto LAB_1403e6a2b;
    (*(code *)(*local_400)[4])
              (local_400,CONCAT71((int7)((ulonglong)&local_438 >> 8),local_400 != &local_438));
  }
  local_400 = (undefined ***)0x0;
LAB_1403e6a2b:
  local_res18 = (QByteArray *)QString::fromAscii_helper("downloadboot-fastboot",0x15);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != local_3b8) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)local_3b8);
  }
  QString::~QString((QString *)&local_res18);
  if (local_380 != (undefined ***)0x0) {
    (*(code *)(*local_380)[4])(local_380,local_380 != local_3b8);
    local_380 = (undefined ***)0x0;
  }
  QString::~QString((QString *)&local_res20);
  local_res20 = QString::fromAscii_helper("verify_fastboot",0xf);
  local_488 = *(longlong *)pfVar1 + 0x58;
  QString::QString((QString *)&lStack_480,(QString *)&local_res20);
  local_340 = (undefined ***)0x0;
  local_378 = std::_Func_impl_no_alloc<>::vftable;
  local_370 = local_488;
  QString::QString(local_368,(QString *)&lStack_480);
  local_340 = &local_378;
  QString::~QString((QString *)&lStack_480);
  local_res18 = (QByteArray *)QString::fromAscii_helper("disable-fastboot-verification",0x1d);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != &local_378) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)&local_378);
  }
  QString::~QString((QString *)&local_res18);
  if (local_340 != (undefined ***)0x0) {
    (*(code *)(*local_340)[4])
              (local_340,CONCAT71((int7)((ulonglong)&local_378 >> 8),local_340 != &local_378));
    local_340 = (undefined ***)0x0;
  }
  QString::~QString((QString *)&local_res20);
  local_1e8 = *(longlong *)pfVar1 + 0x18;
  local_1f0 = std::_Func_impl_no_alloc<>::vftable;
  local_1b8 = &local_1f0;
  local_res18 = (QByteArray *)QString::fromAscii_helper("disable-verified-boot",0x15);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != &local_1f0) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)&local_1f0);
  }
  QString::~QString((QString *)&local_res18);
  if (local_1b8 != (undefined ***)0x0) {
    (*(code *)(*local_1b8)[4])
              (local_1b8,CONCAT71((int7)((ulonglong)&local_1f0 >> 8),local_1b8 != &local_1f0));
  }
  lVar2 = *(longlong *)pfVar1;
  local_res20 = QString::fromAscii_helper("storage",7);
  QString::QString((QString *)&local_488,(QString *)&local_res20);
  local_300 = (undefined ***)0x0;
  local_338 = std::_Func_impl_no_alloc<>::vftable;
  lStack_480 = lVar2 + 0x18;
  QString::QString(local_330,(QString *)&local_488);
  local_328 = lStack_480;
  local_300 = &local_338;
  QString::~QString((QString *)&local_488);
  local_res18 = (QByteArray *)QString::fromAscii_helper("hook-read-partition",0x13);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != &local_338) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)&local_338);
  }
  QString::~QString((QString *)&local_res18);
  if (local_300 != (undefined ***)0x0) {
    (*(code *)(*local_300)[4])
              (local_300,CONCAT71((int7)((ulonglong)&local_338 >> 8),local_300 != &local_338));
    local_300 = (undefined ***)0x0;
  }
  QString::~QString((QString *)&local_res20);
  lVar2 = *(longlong *)pfVar1;
  local_res20 = QString::fromAscii_helper("rescue",6);
  QString::QString((QString *)&local_488,(QString *)&local_res20);
  local_2c0 = (undefined ***)0x0;
  local_2f8 = std::_Func_impl_no_alloc<>::vftable;
  lStack_480 = lVar2 + 0x18;
  QString::QString(local_2f0,(QString *)&local_488);
  local_2e8 = lStack_480;
  local_2c0 = &local_2f8;
  QString::~QString((QString *)&local_488);
  local_res18 = (QByteArray *)QString::fromAscii_helper("hook-get-rescue-version",0x17);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != &local_2f8) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)&local_2f8);
  }
  QString::~QString((QString *)&local_res18);
  if (local_2c0 != (undefined ***)0x0) {
    (*(code *)(*local_2c0)[4])
              (local_2c0,CONCAT71((int7)((ulonglong)&local_2f8 >> 8),local_2c0 != &local_2f8));
    local_2c0 = (undefined ***)0x0;
  }
  QString::~QString((QString *)&local_res20);
  local_1a8 = *(longlong *)pfVar1 + 0x18;
  local_1b0 = std::_Func_impl_no_alloc<>::vftable;
  local_178 = &local_1b0;
  local_res18 = (QByteArray *)QString::fromAscii_helper("fastboot-command-handler",0x18);
  plVar4 = FUN_1403df240(param_1,&local_488,(QString *)&local_res18);
  lVar2 = *plVar4;
  pppuVar7 = (undefined ***)(lVar2 + 0x18);
  if (pppuVar7 != &local_1b0) {
    pppuVar3 = *(undefined ****)(lVar2 + 0x50);
    if (pppuVar3 != (undefined ***)0x0) {
      (*(code *)(*pppuVar3)[4])(pppuVar3,pppuVar3 != pppuVar7);
      *(undefined8 *)(lVar2 + 0x50) = 0;
    }
    FUN_1403e4d40((longlong)pppuVar7,(longlong *)&local_1b0);
  }
  QString::~QString((QString *)&local_res18);
  uVar5 = extraout_RAX;
  if (local_178 != (undefined ***)0x0) {
    uVar5 = (*(code *)(*local_178)[4])
                      (local_178,
                       CONCAT71((int7)((ulonglong)&local_1b0 >> 8),local_178 != &local_1b0));
  }
  return CONCAT71((int7)((ulonglong)uVar5 >> 8),1);
}


/* [VA: 0x1403e7050 | MOBILeditForensic.exe.c:634161] */
ulonglong FUN_1403e7050(longlong param_1,uint *param_2)

{
  uint uVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  longlong lVar6;
  undefined8 *puVar7;
  int iVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint local_res10 [2];
  uint local_res18 [2];
  uint local_res20 [2];
  uint local_78;
  uint local_74;
  undefined8 *local_70;
  uint local_68;
  uint local_60;
  undefined8 *local_58;
  uint local_50;
  int local_48;
  
  FUN_1403e0090((longlong *)&local_58,param_1,*param_2,param_2[1]);
  iVar8 = local_48;
  uVar11 = local_50;
  puVar7 = local_58;
  uVar10 = (ulonglong)local_48;
  uVar3 = (longlong)(int)local_50 + 4;
  if (uVar3 < uVar10) {
    uVar9 = local_58[3];
    puVar5 = local_58;
    if (0xf < uVar9) {
      puVar5 = (undefined8 *)*local_58;
    }
    uVar3 = (longlong)(int)(local_50 + 4) + 4;
    if (uVar3 < uVar10) {
      puVar2 = local_58;
      if (0xf < uVar9) {
        puVar2 = (undefined8 *)*local_58;
      }
      uVar12 = *(uint *)((longlong)(int)(local_50 + 4) + (longlong)puVar2);
      uVar3 = (longlong)(int)(local_50 + 8) + 4;
      if (uVar3 < uVar10) {
        puVar2 = local_58;
        if (0xf < uVar9) {
          puVar2 = (undefined8 *)*local_58;
        }
        uVar13 = *(uint *)((longlong)(int)(local_50 + 8) + (longlong)puVar2);
        uVar1 = local_50 + 0xc;
        local_res20[0] = 0xffffffff;
        local_78 = 0xffffffff;
        local_74 = 0xffffffff;
        local_res10[0] = 0xffffffff;
        local_res18[0] = 0xffffffff;
        uVar3 = FUN_1405e44b0(*(uint *)((longlong)(int)local_50 + (longlong)puVar5),local_res20,
                              &local_78,&local_74,local_res10,local_res18);
        if (((((char)uVar3 != '\0') &&
             (uVar3 = (ulonglong)local_res10[0], local_res10[0] == local_res18[0])) &&
            (local_res10[0] == 0x1f)) &&
           (((local_res20[0] == 1 && (local_78 == 0)) &&
            (uVar3 = (ulonglong)(local_74 - 0x210), (local_74 - 0x210 & 0xffffffbf) == 0)))) {
          local_res10[0] = 0xffffffff;
          local_res20[0] = 0xffffffff;
          local_74 = 0xffffffff;
          local_78 = 0xffffffff;
          local_res18[0] = 0xffffffff;
          uVar3 = FUN_1405e4420(uVar12,local_res10,(uint *)0x0,local_res20,&local_74,&local_78,
                                local_res18,(uint *)0x0);
          if ((((char)uVar3 != '\0') && (local_res10[0] == 2)) &&
             ((local_res18[0] == 1 &&
              (((local_res20[0] == 0x1e && (local_74 == 0x1f)) && (local_78 == 0x1d)))))) {
            local_res10[0] = 0xffffffff;
            local_res18[0] = 0xffffffff;
            local_res20[0] = 0xffffffff;
            uVar3 = FUN_1405e4160(uVar13,local_res10,local_res18,local_res20);
            if ((((char)uVar3 != '\0') && (local_res10[0] == 1)) &&
               ((local_res18[0] == 0x1f && (local_res20[0] == 0x1d)))) {
              if ((int)(uVar11 + 0x84) < iVar8) {
                iVar8 = uVar11 + 0x84;
              }
              FUN_1403e0090((longlong *)&local_70,(longlong)puVar7,uVar1,iVar8);
              uVar9 = (ulonglong)(int)local_60;
              uVar10 = uVar9;
              while( true ) {
                uVar11 = local_68;
                uVar3 = (longlong)(int)uVar11 + 4;
                if (uVar9 <= uVar3) break;
                puVar7 = local_70;
                if (0xf < (ulonglong)local_70[3]) {
                  puVar7 = (undefined8 *)*local_70;
                }
                local_res10[0] = 0xffffffff;
                local_res18[0] = 0xffffffff;
                uVar12 = uVar11 + 4;
                local_res20[0] = 0xffffffff;
                local_74 = 0xffffffff;
                local_78 = 0xffffffff;
                uVar4 = FUN_1405e3dd0(*(uint *)((longlong)(int)uVar11 + (longlong)puVar7),
                                      local_res10,local_res18,local_res20,&local_74,&local_78);
                local_68 = uVar12;
                if ((((char)uVar4 != '\0') && (local_res10[0] == 1)) &&
                   ((local_res18[0] == 0 &&
                    (((local_res20[0] == 0x40 && (local_74 == 0x1d)) && (local_78 == 0)))))) {
                  iVar8 = (int)uVar10;
                  if ((int)(uVar11 + 0x2c) < (int)uVar10) {
                    iVar8 = uVar11 + 0x2c;
                  }
                  FUN_1403e0090((longlong *)&local_58,(longlong)local_70,uVar12,iVar8);
                  puVar7 = local_58;
                  uVar3 = (ulonglong)(int)local_50;
                  uVar10 = (ulonglong)local_48;
                  if (uVar3 + 4 < uVar10) {
                    puVar5 = local_58;
                    if (0xf < (ulonglong)local_58[3]) {
                      puVar5 = (undefined8 *)*local_58;
                    }
                    uVar13 = *(uint *)(uVar3 + (longlong)puVar5);
                    local_50 = local_50 + 4;
                    uVar3 = (ulonglong)local_50;
                  }
                  local_res10[0] = 0xffffffff;
                  local_res18[0] = 0xffffffff;
                  local_res20[0] = 0xffffffff;
                  local_74 = 0xffffffff;
                  uVar4 = FUN_1405e4290(uVar13,local_res10,local_res18,local_res20,&local_74);
                  if ((((char)uVar4 != '\0') && (local_res10[0] == 1)) &&
                     ((local_res18[0] == 0 && ((local_res20[0] == 0x20c && (local_74 == 1)))))) {
                    iVar8 = (int)uVar3;
                    if ((longlong)iVar8 + 4U < uVar10) {
                      puVar5 = puVar7;
                      if (0xf < (ulonglong)puVar7[3]) {
                        puVar5 = (undefined8 *)*puVar7;
                      }
                      uVar13 = *(uint *)((longlong)iVar8 + (longlong)puVar5);
                      local_50 = iVar8 + 4;
                      uVar3 = (ulonglong)local_50;
                    }
                    local_res10[0] = 0xffffffff;
                    local_res18[0] = 0xffffffff;
                    local_res20[0] = 0xffffffff;
                    local_74 = 0xffffffff;
                    uVar4 = FUN_1405e4290(uVar13,local_res10,local_res18,local_res20,&local_74);
                    if (((((char)uVar4 != '\0') && (local_res10[0] == 1)) && (local_res18[0] == 0))
                       && ((local_res20[0] == 0x100 && (local_74 == 2)))) {
                      while( true ) {
                        iVar8 = (int)uVar3;
                        if (uVar10 <= (longlong)iVar8 + 4U) break;
                        puVar5 = puVar7;
                        if (0xf < (ulonglong)puVar7[3]) {
                          puVar5 = (undefined8 *)*puVar7;
                        }
                        local_50 = iVar8 + 4;
                        uVar3 = (ulonglong)local_50;
                        lVar6 = FUN_1405e3f00(*(uint *)((longlong)iVar8 + (longlong)puVar5),
                                              (uint *)0x0);
                        if ((char)lVar6 != '\0') {
                          return CONCAT71((int7)((ulonglong)lVar6 >> 8),1);
                        }
                      }
                    }
                  }
                  uVar10 = (ulonglong)local_60;
                }
              }
            }
          }
        }
      }
    }
  }
  return uVar3 & 0xffffffffffffff00;
}


/* [VA: 0x1403e74e0 | MOBILeditForensic.exe.c:634342] */
QByteArray * FUN_1403e74e0(QByteArray *param_1,QByteArray *param_2,longlong param_3)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  ushort uVar4;
  longlong lVar5;
  QByteArray local_res10 [8];
  QByteArray local_res20 [8];
  
  if (0x8f < *(int *)(*(longlong *)param_2 + 4)) {
    pcVar3 = QByteArray::data(param_2);
    if (*(int *)(pcVar3 + 0x80) == -0x1d6e0ca8) {
      if (param_3 != 0) {
        pcVar3 = QByteArray::data(param_2);
        pcVar3 = pcVar3 + 0x1c;
        lVar5 = param_3 - (longlong)pcVar3;
        do {
          cVar2 = *pcVar3;
          cVar1 = pcVar3[lVar5];
          if (cVar2 != cVar1) break;
          pcVar3 = pcVar3 + 1;
        } while (cVar1 != '\0');
        if (cVar2 != cVar1) {
          cVar2 = QByteArray::at(param_2,0x1c);
          if (cVar2 != '\0') goto LAB_1403e760a;
        }
      }
      pcVar3 = QByteArray::data(param_2);
      uVar4 = (*(short *)(pcVar3 + 0x88) + 0x40) * 4;
      if ((int)(uint)uVar4 <= *(int *)(*(longlong *)param_2 + 4)) {
        QByteArray::mid(param_2,(int)local_res20,(uint)uVar4);
        QByteArray::QByteArray(local_res10,param_2);
        QByteArray::resize(local_res10,(uint)uVar4);
        QByteArray::operator=(param_2,local_res20);
        QByteArray::QByteArray(param_1,local_res10);
        QByteArray::~QByteArray(local_res10);
        QByteArray::~QByteArray(local_res20);
        return param_1;
      }
    }
  }
LAB_1403e760a:
  QByteArray::QByteArray(param_1);
  return param_1;
}


/* [VA: 0x1403e7630 | MOBILeditForensic.exe.c:634392] */
void FUN_1403e7630(longlong param_1,uint param_2)

{
  QString local_res18 [16];
  undefined8 local_58 [5];
  undefined8 local_30 [6];
  
  if ((int)param_2 < 0) {
    QString::QString(local_res18,"Machine code position cannot be negative");
    FUN_14010a2a0(local_58,local_res18);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a1fe0);
  }
  if ((param_2 & 3) == 0) {
    if (*(int *)(param_1 + 0x10) < (int)param_2) {
      param_2 = *(uint *)(param_1 + 0x10);
    }
    *(uint *)(param_1 + 8) = param_2;
    return;
  }
  QString::QString(local_res18,"Machine code position has to be aligned");
  FUN_14010a2a0(local_30,local_res18);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_30,(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x1403e76d0 | MOBILeditForensic.exe.c:634420] */
ulonglong FUN_1403e76d0(QByteArray *param_1,longlong param_2,char param_3)

{
  int iVar1;
  QByteArray *pQVar2;
  char *pcVar3;
  ulonglong uVar4;
  longlong local_res8;
  longlong local_res20;
  longlong local_68;
  QByteArray local_60 [8];
  longlong local_58;
  QByteArray local_50 [8];
  QByteArray local_48 [8];
  QByteArray local_40 [8];
  QByteArray local_38 [8];
  QByteArray local_30 [8];
  char local_28;
  
  if (*(uint *)(*(ulonglong *)param_1 + 4) < 0x1000) {
    return *(ulonglong *)param_1 & 0xffffffffffffff00;
  }
  QByteArray::left(param_1,(int)&local_68);
  QByteArray::QByteArray((QByteArray *)&local_res20);
  QByteArray::QByteArray((QByteArray *)&local_res8);
  QByteArray::QByteArray(local_60);
  pQVar2 = FUN_1403e74e0(local_48,(QByteArray *)&local_68,param_2);
  QByteArray::operator=((QByteArray *)&local_res20,pQVar2);
  QByteArray::~QByteArray(local_48);
  if (*(int *)(local_res20 + 4) != 0) {
    pQVar2 = FUN_1403e74e0(local_48,(QByteArray *)&local_68,param_2);
    QByteArray::operator=((QByteArray *)&local_res8,pQVar2);
    QByteArray::~QByteArray(local_48);
    if (*(int *)(local_res8 + 4) != 0) {
      pQVar2 = FUN_1403e74e0(local_48,(QByteArray *)&local_68,param_2);
      QByteArray::operator=(local_60,pQVar2);
      QByteArray::~QByteArray(local_48);
      QByteArray::QByteArray(local_40,local_60);
      QByteArray::QByteArray(local_38,(QByteArray *)&local_res8);
      QByteArray::QByteArray(local_30,(QByteArray *)&local_res20);
      local_28 = '\x01';
      goto LAB_1403e7824;
    }
  }
  QByteArray::QByteArray(local_40,local_60);
  QByteArray::QByteArray(local_38,(QByteArray *)&local_res8);
  QByteArray::QByteArray(local_30,(QByteArray *)&local_res20);
  local_28 = '\0';
LAB_1403e7824:
  QByteArray::~QByteArray(local_60);
  QByteArray::~QByteArray((QByteArray *)&local_res8);
  QByteArray::~QByteArray((QByteArray *)&local_res20);
  if ((local_28 == '\0') || (*(uint *)(local_68 + 4) < 0xc)) {
    uVar4 = 0;
  }
  else {
    pcVar3 = QByteArray::data((QByteArray *)&local_68);
    iVar1 = *(int *)(pcVar3 + 8);
    QByteArray::mid(param_1,(int)&local_58,0x1000);
    if (*(int *)(local_58 + 4) == iVar1 << 2) {
      QCryptographicHash::hash(local_50,(Algorithm)&local_58);
      iVar1 = QByteArray::indexOf(local_40,local_50,0);
      if ((iVar1 == -1) && (param_3 != '\0')) {
        uVar4 = 0;
      }
      else {
        QByteArray::resize(param_1,*(int *)(local_58 + 4) + 0x1000);
        uVar4 = 1;
      }
      QByteArray::~QByteArray(local_50);
    }
    else {
      uVar4 = 0;
    }
    QByteArray::~QByteArray((QByteArray *)&local_58);
  }
  QByteArray::~QByteArray(local_30);
  QByteArray::~QByteArray(local_38);
  QByteArray::~QByteArray(local_40);
  QByteArray::~QByteArray((QByteArray *)&local_68);
  return uVar4;
}


/* [VA: 0x1403e7940 | MOBILeditForensic.exe.c:634505] */
void FUN_1403e7940(undefined8 *param_1,undefined8 *param_2,undefined8 param_3)

{
  FUN_1405e4640(param_1,param_2,param_3,0);
  return;
}


/* [VA: 0x1403e7960 | MOBILeditForensic.exe.c:634514] */
QByteArray *
FUN_1403e7960(QByteArray *param_1,int param_2,undefined8 *param_3,undefined8 *param_4,
             undefined8 *param_5,byte param_6)

{
  undefined8 uVar1;
  int iVar2;
  char *pcVar3;
  
  QByteArray::QByteArray(param_1);
  QByteArray::resize(param_1,(uint)param_6 * 0x10 + *(int *)(param_3 + 1));
  uVar1 = *param_5;
  iVar2 = *(int *)(*(longlong *)param_1 + 4);
  pcVar3 = QByteArray::data(param_1);
  iVar2 = FUN_1405db000(param_2,(void *)*param_3,param_3[1],*param_4,param_4[1],(undefined8 *)pcVar3
                        ,(undefined8 *)(longlong)iVar2,uVar1,param_6);
  QByteArray::resize(param_1,iVar2);
  return param_1;
}


/* [VA: 0x1403e7a30 | MOBILeditForensic.exe.c:634536] */
undefined8 * FUN_1403e7a30(undefined8 *param_1)

{
  QTypedArrayData<> *local_res10;
  QString local_38 [16];
  QJsonValue local_28 [32];
  
  *param_1 = qunlocking::CCryptoEngine::vftable;
  QJsonObject::QJsonObject((QJsonObject *)(param_1 + 1));
  *(undefined1 *)(param_1 + 3) = 0;
  *param_1 = qunlocking::CDeviceCryptoEngine::vftable;
  QJsonValue::QJsonValue(local_28,1);
  local_res10 = QString::fromAscii_helper("version",7);
  QJsonObject::insert((QJsonObject *)(param_1 + 1),local_38,(QJsonValue *)&local_res10);
  QString::~QString((QString *)&local_res10);
  QJsonValue::~QJsonValue(local_28);
  return param_1;
}


/* [VA: 0x1403e7ad0 | MOBILeditForensic.exe.c:634557] */
undefined8 * FUN_1403e7ad0(undefined8 *param_1,QJsonParseError *param_2)

{
  QJsonDocument *this;
  QJsonObject *pQVar1;
  QByteArray local_res18 [8];
  QJsonObject local_18 [16];
  
  *param_1 = qunlocking::CCryptoEngine::vftable;
  QJsonObject::QJsonObject((QJsonObject *)(param_1 + 1));
  *(undefined1 *)(param_1 + 3) = 0;
  *param_1 = qunlocking::CPhysicalCryptoEngine::vftable;
  this = (QJsonDocument *)QJsonDocument::fromJson(local_res18,param_2);
  pQVar1 = (QJsonObject *)QJsonDocument::object(this);
  QJsonObject::operator=((QJsonObject *)(param_1 + 1),pQVar1);
  QJsonObject::~QJsonObject(local_18);
  QJsonDocument::~QJsonDocument((QJsonDocument *)local_res18);
  return param_1;
}


/* [VA: 0x1403e7b80 | MOBILeditForensic.exe.c:634579] */
QByteArray *
FUN_1403e7b80(longlong *param_1,QByteArray *param_2,undefined4 param_3,longlong *param_4)

{
  QJsonValue *this;
  QByteArray *pQVar1;
  QString *pQVar2;
  QJsonValueRef *this_00;
  QTypedArrayData<> *local_res8;
  QByteArray *local_res10;
  QTypedArrayData<> *local_98;
  undefined4 local_90;
  QString local_88 [8];
  QByteArray local_80 [8];
  QJsonObject local_78 [16];
  QJsonValue local_68 [24];
  QString local_50 [16];
  QString local_40 [24];
  
  local_90 = 0;
  local_res10 = param_2;
  (**(code **)(*param_1 + 0x18))();
  local_90 = 1;
  if (*(int *)(*(longlong *)param_2 + 4) != 0) {
    local_res8 = QString::fromAscii_helper("crypto_engine",0xd);
    this = (QJsonValue *)QJsonObject::value((QJsonObject *)(param_1 + 1),local_40);
    QJsonValue::toObject(this);
    QJsonValue::~QJsonValue((QJsonValue *)local_40);
    QString::~QString((QString *)&local_res8);
    pQVar1 = (QByteArray *)QByteArray::toHex(param_2);
    pQVar2 = (QString *)QString::QString(local_88,pQVar1);
    QJsonValue::QJsonValue(local_68,pQVar2);
    pQVar2 = FUN_1403e8590((longlong)param_1,(QString *)&local_98,param_3,param_4);
    QJsonObject::insert(local_78,local_50,(QJsonValue *)pQVar2);
    QString::~QString((QString *)&local_98);
    QJsonValue::~QJsonValue(local_68);
    QString::~QString(local_88);
    QByteArray::~QByteArray(local_80);
    QJsonValue::QJsonValue(local_68,local_78);
    local_98 = QString::fromAscii_helper("crypto_engine",0xd);
    this_00 = (QJsonValueRef *)QJsonObject::operator[]((QJsonObject *)(param_1 + 1),local_50);
    QJsonValueRef::operator=(this_00,local_68);
    QString::~QString((QString *)&local_98);
    QJsonValue::~QJsonValue(local_68);
    QJsonObject::~QJsonObject(local_78);
  }
  return param_2;
}


/* [VA: 0x1405dab20 | MOBILeditForensic.exe.c:984684] */
undefined8 *
FUN_1405dab20(int param_1,void *param_2,ulonglong param_3,undefined8 param_4,longlong param_5,
             undefined8 *param_6,undefined8 *param_7,undefined8 param_8,byte param_9,byte param_10)

{
  undefined8 *puVar1;
  int iVar2;
  undefined8 *puVar3;
  longlong lVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 *_Dst;
  undefined8 *puVar7;
  int local_res8 [2];
  void *local_res10;
  undefined8 in_stack_ffffffffffffff90;
  undefined4 uVar9;
  undefined8 uVar8;
  undefined8 *local_58;
  undefined8 *local_50;
  code *local_48;
  longlong local_40;
  
  uVar9 = (undefined4)((ulonglong)in_stack_ffffffffffffff90 >> 0x20);
  puVar3 = (undefined8 *)0x0;
  local_res10 = param_2;
  if (param_1 == 5) {
    if (param_10 != 0) {
      return (undefined8 *)0x0;
    }
    puVar3 = (undefined8 *)
             FUN_1405db630(param_2,param_3,param_4,param_5,param_6,(ulonglong)param_7,param_8);
    return puVar3;
  }
  lVar4 = param_5 * 8;
  if (param_1 == 0) {
    if (lVar4 == 0x80) {
      lVar4 = EVP_aes_128_ecb();
    }
    else if (lVar4 == 0xc0) {
      lVar4 = EVP_aes_192_ecb();
    }
    else {
      if (lVar4 != 0x100) goto LAB_1405daca5;
      lVar4 = EVP_aes_256_ecb();
    }
  }
  else if (param_1 == 1) {
    if (lVar4 == 0x80) {
      lVar4 = EVP_aes_128_cbc();
    }
    else if (lVar4 == 0xc0) {
      lVar4 = EVP_aes_192_cbc();
    }
    else {
      if (lVar4 != 0x100) goto LAB_1405daca5;
      lVar4 = EVP_aes_256_cbc();
    }
  }
  else if (param_1 == 2) {
    if (lVar4 == 0x100) {
      lVar4 = EVP_aes_128_xts();
    }
    else {
      if (lVar4 != 0x200) goto LAB_1405daca5;
      lVar4 = EVP_aes_256_xts();
    }
  }
  else if (param_1 == 3) {
    if (lVar4 == 0x80) {
      lVar4 = EVP_aes_128_ofb();
    }
    else if (lVar4 == 0xc0) {
      lVar4 = EVP_aes_192_ofb();
    }
    else {
      if (lVar4 != 0x100) goto LAB_1405daca5;
      lVar4 = EVP_aes_256_ofb();
    }
  }
  else {
    if (param_1 != 4) goto LAB_1405daca5;
    if (lVar4 == 0x80) {
      lVar4 = EVP_aes_128_ctr();
    }
    else if (lVar4 == 0xc0) {
      lVar4 = EVP_aes_192_ctr();
    }
    else {
      if (lVar4 != 0x100) goto LAB_1405daca5;
      lVar4 = EVP_aes_256_ctr();
    }
  }
  if (lVar4 == 0) {
LAB_1405daca5:
    lVar4 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar4,&local_58,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp",
                           0xa3);
    QTextStream::operator<<((QTextStream *)*puVar3,"AES crypt failed - unexpected mode or key size")
    ;
    if (local_58 != (undefined8 *)0x0) {
      (**(code **)*local_58)(local_58,1);
    }
    return (undefined8 *)0x0;
  }
  lVar5 = EVP_CIPHER_CTX_new();
  local_48 = EVP_CIPHER_CTX_free;
  local_40 = lVar5;
  if (lVar5 == 0) {
    lVar4 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar4,&local_58,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp",
                           0xaa);
    QTextStream::operator<<((QTextStream *)*puVar6,"AES crypt failed - EVP_CIPHER_CTX_new");
  }
  else {
    uVar8 = CONCAT44(uVar9,(uint)param_10);
    iVar2 = EVP_CipherInit_ex(lVar5,lVar4,0,0,0,uVar8);
    uVar9 = (undefined4)((ulonglong)uVar8 >> 0x20);
    if (iVar2 == 1) {
      if ((param_9 == 0) && (iVar2 = EVP_CIPHER_CTX_set_padding(lVar5), iVar2 != 1)) {
        lVar4 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar4,&local_58,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                               ,0xb7);
        QTextStream::operator<<
                  ((QTextStream *)*puVar6,"AES crypt failed - EVP_CIPHER_CTX_set_padding");
      }
      else {
        iVar2 = EVP_CipherInit_ex(lVar5,0,0,param_4,param_8,CONCAT44(uVar9,(uint)param_10));
        if (iVar2 == 1) {
          if (param_10 == 0) {
            param_3 = param_3 & 0xfffffffffffffff0;
            puVar6 = (undefined8 *)(ulonglong)(-(uint)(param_9 + param_3 != 0) & 0x10);
          }
          else {
            puVar6 = (undefined8 *)(param_3 + 0xf);
          }
          local_58 = (undefined8 *)0x0;
          if (((param_6 == (undefined8 *)0x0) ||
              (puVar7 = param_6, puVar1 = local_58, param_7 < puVar6)) &&
             (_Dst = (undefined8 *)thunk_FUN_140e361a4((size_t)puVar6), puVar7 = puVar3,
             puVar1 = puVar3, _Dst != (undefined8 *)0x0)) {
            memset(_Dst,0,(size_t)puVar6);
            puVar7 = _Dst;
            puVar1 = _Dst;
          }
          local_58 = puVar1;
          puVar6 = local_58;
          local_res8[0] = 0;
          iVar2 = EVP_CipherUpdate(lVar5,puVar7,local_res8,local_res10,param_3 & 0xffffffff);
          if (iVar2 == 1) {
            lVar4 = (longlong)local_res8[0];
            iVar2 = EVP_CipherFinal_ex(lVar5,lVar4 + (longlong)puVar7,local_res8);
            if (iVar2 != 1) {
              lVar4 = FUN_1400e1f80();
              puVar7 = FUN_140565240(lVar4,&local_50,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                                     ,0xe1);
              QTextStream::operator<<((QTextStream *)*puVar7,"AES crypt failed - EVP_CipherFinal");
              goto LAB_1405daf87;
            }
            puVar3 = (undefined8 *)(local_res8[0] + lVar4);
            if (param_7 < puVar3) {
              puVar3 = param_7;
            }
            if ((puVar7 != param_6) && (param_6 != (undefined8 *)0x0)) {
              memcpy(param_6,puVar7,(size_t)puVar3);
            }
          }
          else {
            lVar4 = FUN_1400e1f80();
            puVar7 = FUN_140565240(lVar4,&local_50,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                                   ,0xda);
            QTextStream::operator<<((QTextStream *)*puVar7,"AES crypt failed - EVP_CipherUpdate");
LAB_1405daf87:
            if (local_50 != (undefined8 *)0x0) {
              (**(code **)*local_50)(local_50,1);
            }
          }
          if (puVar6 != (undefined8 *)0x0) {
            thunk_FUN_140e3676c(puVar6);
          }
          goto LAB_1405dafd3;
        }
        lVar4 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar4,&local_58,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                               ,0xbe);
        QTextStream::operator<<((QTextStream *)*puVar6,"AES crypt failed - EVP_CipherInit");
      }
    }
    else {
      lVar4 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar4,&local_58,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp",
                             0xb1);
      QTextStream::operator<<((QTextStream *)*puVar6,"AES crypt failed - EVP_CipherInit");
    }
  }
  if (local_58 != (undefined8 *)0x0) {
    (**(code **)*local_58)(local_58,1);
  }
LAB_1405dafd3:
  if (lVar5 != 0) {
    EVP_CIPHER_CTX_free(lVar5);
    return puVar3;
  }
  return puVar3;
}


/* [VA: 0x1405db000 | MOBILeditForensic.exe.c:984899] */
void FUN_1405db000(int param_1,void *param_2,ulonglong param_3,undefined8 param_4,longlong param_5,
                  undefined8 *param_6,undefined8 *param_7,undefined8 param_8,byte param_9)

{
  FUN_1405dab20(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9,0);
  return;
}


/* [VA: 0x1405db060 | MOBILeditForensic.exe.c:984909] */
void FUN_1405db060(int param_1,void *param_2,ulonglong param_3,undefined8 param_4,longlong param_5,
                  undefined8 *param_6,undefined8 *param_7,undefined8 param_8,byte param_9)

{
  FUN_1405dab20(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9,0);
  return;
}



void FUN_1405db0c0(int param_1,undefined8 param_2,undefined8 *param_3,undefined8 param_4,
                  undefined8 *param_5,undefined8 *param_6,undefined8 *param_7,longlong param_8,
                  ulonglong param_9,longlong param_10,longlong param_11,longlong param_12,
                  ulonglong param_13)

{
  FUN_1405db140(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9,param_10,
                param_11,param_12,param_13);
  return;
}



undefined8 *
FUN_1405db140(int param_1,undefined8 param_2,undefined8 *param_3,undefined8 param_4,
             undefined8 *param_5,undefined8 *param_6,undefined8 *param_7,longlong param_8,
             ulonglong param_9,longlong param_10,longlong param_11,longlong param_12,
             ulonglong param_13)

{
  ulonglong uVar1;
  undefined8 *puVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 *_Dst;
  undefined8 *_Src;
  int local_res8 [2];
  undefined8 local_res10;
  undefined8 *local_48;
  code *local_40;
  longlong local_38;
  
  puVar5 = (undefined8 *)0x0;
  lVar4 = (longlong)param_5 * 8;
  local_res10 = param_2;
  if (param_1 == 0) {
    if (lVar4 == 0x80) {
      lVar4 = EVP_aes_128_gcm();
    }
    else if (lVar4 == 0xc0) {
      lVar4 = EVP_aes_192_gcm();
    }
    else {
      if (lVar4 != 0x100) goto LAB_1405db1d5;
      lVar4 = EVP_aes_256_gcm();
    }
  }
  else {
    if (param_1 != 1) goto LAB_1405db1d5;
    if (lVar4 == 0x80) {
      lVar4 = EVP_aes_128_ocb();
    }
    else if (lVar4 == 0xc0) {
      lVar4 = EVP_aes_192_ocb();
    }
    else {
      if (lVar4 != 0x100) goto LAB_1405db1d5;
      lVar4 = EVP_aes_256_ocb();
    }
  }
  if (lVar4 == 0) {
LAB_1405db1d5:
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&param_5,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp",
                           0x102);
    QTextStream::operator<<
              ((QTextStream *)*puVar5,"AES decrypt verify failed - unexpected mode or key size");
    if (param_5 != (undefined8 *)0x0) {
      (**(code **)*param_5)(param_5,1);
    }
    return (undefined8 *)0x0;
  }
  lVar6 = EVP_CIPHER_CTX_new();
  local_40 = EVP_CIPHER_CTX_free;
  local_38 = lVar6;
  if (lVar6 == 0) {
    lVar4 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar4,&param_5,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp",
                           0x109);
    QTextStream::operator<<((QTextStream *)*puVar7,"AES decrypt verify failed - EVP_CIPHER_CTX_new")
    ;
  }
  else {
    iVar3 = EVP_DecryptInit_ex(lVar6,lVar4,0,0,0);
    uVar1 = param_9;
    lVar4 = param_8;
    if (iVar3 == 1) {
      if ((((param_8 == 0) || (param_9 == 0)) ||
          (iVar3 = EVP_CIPHER_CTX_iv_length(lVar6), uVar1 == (longlong)iVar3)) ||
         (iVar3 = EVP_CIPHER_CTX_ctrl(lVar6,9,uVar1 & 0xffffffff,0), iVar3 == 1)) {
        iVar3 = EVP_DecryptInit_ex(lVar6,0,0,param_4,lVar4);
        puVar7 = param_6;
        if (iVar3 == 1) {
          param_5 = (undefined8 *)0x0;
          _Src = param_6;
          puVar2 = param_5;
          if ((param_7 < param_3) &&
             (_Dst = (undefined8 *)thunk_FUN_140e361a4((size_t)param_3), _Src = puVar5,
             puVar2 = puVar5, _Dst != (undefined8 *)0x0)) {
            memset(_Dst,0,(size_t)param_3);
            _Src = _Dst;
            puVar2 = _Dst;
          }
          param_5 = puVar2;
          puVar2 = param_5;
          local_res8[0] = 0;
          if (((param_12 == 0) || (param_13 == 0)) ||
             (iVar3 = EVP_DecryptUpdate(lVar6,0,local_res8,param_12,param_13 & 0xffffffff),
             iVar3 == 1)) {
            iVar3 = EVP_DecryptUpdate(lVar6,_Src,local_res8,local_res10,
                                      (ulonglong)param_3 & 0xffffffff);
            if (iVar3 != 1) {
              lVar4 = FUN_1400e1f80();
              puVar7 = FUN_140565240(lVar4,&local_48,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                                     ,0x137);
              QTextStream::operator<<
                        ((QTextStream *)*puVar7,"AES decrypt verify failed - EVP_DecryptUpdate");
              goto LAB_1405db5e4;
            }
            lVar4 = (longlong)local_res8[0];
            if ((param_10 == 0) || (param_11 == 0)) {
              lVar4 = FUN_1400e1f80();
              puVar7 = FUN_140565240(lVar4,&local_48,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                                     ,0x143);
              QTextStream::operator<<
                        ((QTextStream *)*puVar7,"AES decrypt verify failed - missing tag");
              goto LAB_1405db5e4;
            }
            iVar3 = EVP_CIPHER_CTX_ctrl(lVar6,0x11);
            if (iVar3 != 1) {
              lVar4 = FUN_1400e1f80();
              puVar7 = FUN_140565240(lVar4,&local_48,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                                     ,0x13f);
              QTextStream::operator<<
                        ((QTextStream *)*puVar7,"AES decrypt failed - EVP_CTRL_AEAD_SET_TAG");
              goto LAB_1405db5e4;
            }
            iVar3 = EVP_DecryptFinal_ex(lVar6,(longlong)local_res8[0] + (longlong)_Src,local_res8);
            if (iVar3 != 1) {
              lVar4 = FUN_1400e1f80();
              puVar7 = FUN_140565240(lVar4,&local_48,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                                     ,0x149);
              QTextStream::operator<<
                        ((QTextStream *)*puVar7,"AES decrypt verify failed - EVP_DecryptFinal_ex");
              goto LAB_1405db5e4;
            }
            puVar5 = (undefined8 *)(local_res8[0] + lVar4);
            if (param_7 < (undefined8 *)(local_res8[0] + lVar4)) {
              puVar5 = param_7;
            }
            if ((_Src != puVar7) && (puVar7 != (undefined8 *)0x0)) {
              memcpy(puVar7,_Src,(size_t)puVar5);
            }
          }
          else {
            lVar4 = FUN_1400e1f80();
            puVar7 = FUN_140565240(lVar4,&local_48,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                                   ,0x130);
            QTextStream::operator<<
                      ((QTextStream *)*puVar7,"AES decrypt verify failed - EVP_DecryptUpdate aad");
LAB_1405db5e4:
            if (local_48 != (undefined8 *)0x0) {
              (**(code **)*local_48)(local_48,1);
            }
          }
          if (puVar2 != (undefined8 *)0x0) {
            thunk_FUN_140e3676c(puVar2);
          }
          goto LAB_1405db606;
        }
        lVar4 = FUN_1400e1f80();
        puVar7 = FUN_140565240(lVar4,&param_5,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                               ,0x11d);
        QTextStream::operator<<
                  ((QTextStream *)*puVar7,"AES decrypt verify failed - EVP_DecryptInit_ex 2");
      }
      else {
        lVar4 = FUN_1400e1f80();
        puVar7 = FUN_140565240(lVar4,&param_5,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp"
                               ,0x116);
        QTextStream::operator<<
                  ((QTextStream *)*puVar7,"AES decrypt verify failed - EVP_CTRL_AEAD_SET_IVLEN");
      }
    }
    else {
      lVar4 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar4,&param_5,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qutils\\AES.cpp",
                             0x10f);
      QTextStream::operator<<
                ((QTextStream *)*puVar7,"AES decrypt verify failed - EVP_DecryptInit_ex 1");
    }
  }
  if (param_5 != (undefined8 *)0x0) {
    (**(code **)*param_5)(param_5,1);
  }
LAB_1405db606:
  if (lVar6 == 0) {
    return puVar5;
  }
  EVP_CIPHER_CTX_free(lVar6);
  return puVar5;
}


/* [VA: 0x14156e900 | MOBILeditForensic.exe.c:3755071] */
void FUN_14156e900(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinFastbootHack.cpp"
                         ,0xf0);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x88),(QString *)(param_2 + 0x48));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x60)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0xf0),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x88));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x58,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x58));
  QString::~QString((QString *)(param_2 + 0x60));
  QString::~QString((QString *)(param_2 + 0x48));
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14156ea10 | MOBILeditForensic.exe.c:3755106] */
void FUN_14156ea10(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0xf0),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinFastbootHack.cpp"
                         ,0xf0);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x90) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0xf0));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14156eaa0 | MOBILeditForensic.exe.c:3755129] */
void FUN_14156eaa0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0xf0),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinFastbootHack.cpp"
                         ,0xf0);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  QTextStream::operator<<(pQVar3,"Unknown exception");
  FUN_1400e1f60((longlong *)(param_2 + 0xf0));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14156eb60 | MOBILeditForensic.exe.c:3755150] */
void FUN_14156eb60(undefined8 param_1,longlong param_2)

{
  thunk_FUN_140e3676c(*(void **)(param_2 + 0x60));
  return;
}


/* [VA: 0x14156eb80 | MOBILeditForensic.exe.c:3755159] */
void FUN_14156eb80(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x40) & 1) != 0) {
    *(uint *)(param_2 + 0x40) = *(uint *)(param_2 + 0x40) & 0xfffffffe;
    QString::~QString((QString *)(param_2 + 0x48));
  }
  return;
}


/* [VA: 0x14156ec50 | MOBILeditForensic.exe.c:3755171] */
void FUN_14156ec50(undefined8 param_1,longlong param_2)

{
  bool bVar1;
  longlong lVar2;
  
  lVar2 = *(longlong *)(param_2 + 0xe0);
  bVar1 = FUN_140151340((longlong *)(lVar2 + 0x10));
  if (bVar1) {
    lVar2 = FUN_14014ff80((undefined8 *)(lVar2 + 0x10));
    QString::QString((QString *)(param_2 + 0x108),(char *)&PTR_143021428);
    FUN_140595050(lVar2,*(QUuid **)(param_2 + 0x100),(QString *)(param_2 + 0x108));
    QString::~QString((QString *)(param_2 + 0x108));
  }
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14156ed40 | MOBILeditForensic.exe.c:3755191] */
bool FUN_14156ed40(undefined8 param_1,longlong param_2)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  
  if (*(int *)(*(longlong *)(param_2 + 0x30) + 0x20) == 0xd) {
    QByteArray::QByteArray((QByteArray *)(param_2 + 0x98),(QByteArray *)(param_2 + 0x60));
    uVar3 = 1;
    iVar2 = qstrcmp((QByteArray *)(param_2 + 0x98),"Command not allowed");
    if (iVar2 == 0) {
      bVar1 = true;
      goto LAB_14156ed95;
    }
  }
  else {
    uVar3 = *(uint *)(param_2 + 0x98);
  }
  bVar1 = false;
LAB_14156ed95:
  if ((uVar3 & 1) != 0) {
    QByteArray::~QByteArray((QByteArray *)(param_2 + 0x98));
  }
  return !bVar1;
}


/* [VA: 0x14156edd0 | MOBILeditForensic.exe.c:3755220] */
undefined8 FUN_14156edd0(void)

{
  return 0;
}


/* [VA: 0x14156edf0 | MOBILeditForensic.exe.c:3755228] */
undefined8 FUN_14156edf0(void)

{
  return 0;
}


/* [VA: 0x14156ef40 | MOBILeditForensic.exe.c:3755236] */
undefined8 FUN_14156ef40(void)

{
  return 0;
}


/* [VA: 0x14156ef60 | MOBILeditForensic.exe.c:3755244] */
undefined8 FUN_14156ef60(void)

{
  return 0;
}


/* [VA: 0x14156f060 | MOBILeditForensic.exe.c:3755252] */
void FUN_14156f060(undefined8 param_1,longlong param_2)

{
  thunk_FUN_140e3676c(*(void **)(param_2 + 0x50));
  return;
}


/* [VA: 0x14156f080 | MOBILeditForensic.exe.c:3755261] */
void FUN_14156f080(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x60) & 1) != 0) {
    *(uint *)(param_2 + 0x60) = *(uint *)(param_2 + 0x60) & 0xfffffffe;
    QString::~QString((QString *)(param_2 + 0x40));
  }
  return;
}


/* [VA: 0x14156f0b0 | MOBILeditForensic.exe.c:3755273] */
void FUN_14156f0b0(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x60) & 2) != 0) {
    *(uint *)(param_2 + 0x60) = *(uint *)(param_2 + 0x60) & 0xfffffffd;
    QString::~QString((QString *)(param_2 + 0x68));
  }
  return;
}


/* [VA: 0x14156f1c0 | MOBILeditForensic.exe.c:3755285] */
void FUN_14156f1c0(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x60),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinFastbootHack.cpp"
                         ,0x3f);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  lVar3 = *(longlong *)(param_2 + 0xd8);
  pQVar6 = FUN_140105ee0(lVar3,(QString *)(param_2 + 0x90));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x40)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x170),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(lVar3);
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x68,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x68));
  QString::~QString((QString *)(param_2 + 0x40));
  QString::~QString((QString *)(param_2 + 0x90));
  FUN_1400e1f60((longlong *)(param_2 + 0x60));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14156f2d0 | MOBILeditForensic.exe.c:3755321] */
void FUN_14156f2d0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x170),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinFastbootHack.cpp"
                         ,0x3f);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0xe0) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x170));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14156f360 | MOBILeditForensic.exe.c:3755344] */
void FUN_14156f360(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x170),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinFastbootHack.cpp"
                         ,0x3f);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  QTextStream::operator<<(pQVar3,"Unknown exception");
  FUN_1400e1f60((longlong *)(param_2 + 0x170));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157bff0 | MOBILeditForensic.exe.c:3761329] */
void FUN_14157bff0(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x40),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x29);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x30),(QString *)(param_2 + 0x38));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0xa8)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x90),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x30));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0xa0,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0xa0));
  QString::~QString((QString *)(param_2 + 0xa8));
  QString::~QString((QString *)(param_2 + 0x38));
  FUN_1400e1f60((longlong *)(param_2 + 0x40));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157c100 | MOBILeditForensic.exe.c:3761364] */
void FUN_14157c100(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x90),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x29);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x48) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x90));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157c280 | MOBILeditForensic.exe.c:3761387] */
void FUN_14157c280(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x40),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x55);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x30),(QString *)(param_2 + 0x38));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0xa8)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x90),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x30));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0xa0,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0xa0));
  QString::~QString((QString *)(param_2 + 0xa8));
  QString::~QString((QString *)(param_2 + 0x38));
  FUN_1400e1f60((longlong *)(param_2 + 0x40));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157c390 | MOBILeditForensic.exe.c:3761422] */
void FUN_14157c390(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x90),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x55);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x48) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x90));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157c490 | MOBILeditForensic.exe.c:3761445] */
void FUN_14157c490(undefined8 param_1,longlong param_2)

{
  thunk_FUN_140e3676c(*(void **)(param_2 + 0x40));
  return;
}


/* [VA: 0x14157c4e0 | MOBILeditForensic.exe.c:3761454] */
void FUN_14157c4e0(undefined8 param_1,longlong param_2)

{
  thunk_FUN_140e3676c(*(void **)(param_2 + 0x108));
  return;
}


/* [VA: 0x14157c500 | MOBILeditForensic.exe.c:3761463] */
void FUN_14157c500(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x48) & 1) != 0) {
    *(uint *)(param_2 + 0x48) = *(uint *)(param_2 + 0x48) & 0xfffffffe;
    QString::~QString((QString *)(param_2 + 0x88));
  }
  return;
}


/* [VA: 0x14157c530 | MOBILeditForensic.exe.c:3761475] */
void FUN_14157c530(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x48) & 2) != 0) {
    *(uint *)(param_2 + 0x48) = *(uint *)(param_2 + 0x48) & 0xfffffffd;
    QString::~QString((QString *)(param_2 + 0xc0));
  }
  return;
}


/* [VA: 0x14157c5b0 | MOBILeditForensic.exe.c:3761487] */
void FUN_14157c5b0(undefined8 param_1,longlong param_2)

{
  thunk_FUN_140e3676c(*(void **)(param_2 + 0x60));
  return;
}


/* [VA: 0x14157c5f0 | MOBILeditForensic.exe.c:3761496] */
undefined8 FUN_14157c5f0(undefined8 param_1,longlong param_2)

{
  QTextStream *this;
  QTypedArrayData<> *pQVar1;
  longlong lVar2;
  undefined8 *puVar3;
  char *pcVar4;
  
  if (**(longlong **)(param_2 + 0x278) != 0) {
    lVar2 = **(longlong **)(param_2 + 0x278);
    pQVar1 = QString::fromAscii_helper((char *)&PTR_143021428,0);
    *(QTypedArrayData<> **)(param_2 + 0x50) = pQVar1;
    FUN_140595050(lVar2,(QUuid *)(param_2 + 0x90),(QString *)(param_2 + 0x50));
    QString::~QString((QString *)(param_2 + 0x50));
  }
  lVar2 = FUN_1400e1f80();
  puVar3 = FUN_140565240(lVar2,(undefined8 *)(param_2 + 0x88),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x88);
  this = (QTextStream *)*puVar3;
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x110) + 8))();
  QTextStream::operator<<(this,pcVar4);
  puVar3 = *(undefined8 **)(param_2 + 0x88);
  if (puVar3 != (undefined8 *)0x0) {
    (**(code **)*puVar3)(puVar3,1);
  }
  return 0;
}


/* [VA: 0x14157c730 | MOBILeditForensic.exe.c:3761528] */
void FUN_14157c730(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.h"
                         ,0x36);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x40),(QString *)(param_2 + 0x30));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0xb8)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0xa0),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x40));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0xb0,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0xb0));
  QString::~QString((QString *)(param_2 + 0xb8));
  QString::~QString((QString *)(param_2 + 0x30));
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157c850 | MOBILeditForensic.exe.c:3761563] */
void FUN_14157c850(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0xa0),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.h"
                         ,0x36);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x48) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0xa0));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157c950 | MOBILeditForensic.exe.c:3761586] */
void FUN_14157c950(undefined8 param_1,longlong param_2)

{
  QString *pQVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  
  pQVar1 = (QString *)QString::QString((QString *)(param_2 + 0xb8),"Invalid invoker %1");
  puVar2 = FUN_140150b10((undefined1 *)(param_2 + 0xa0),0x20);
  puVar3 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0xb0),*puVar2);
  pQVar1 = (QString *)QString::arg(pQVar1,param_2 + 0x38,*(undefined8 *)(param_2 + 0xa8),0,*puVar3);
  FUN_14010a2a0((undefined8 *)(param_2 + 0x50),pQVar1);
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)(param_2 + 0x50),(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x14157ca60 | MOBILeditForensic.exe.c:3761604] */
void FUN_14157ca60(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.h"
                         ,0x2d);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x40),(QString *)(param_2 + 0x30));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0xb8)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0xa0),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x40));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0xb0,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0xb0));
  QString::~QString((QString *)(param_2 + 0xb8));
  QString::~QString((QString *)(param_2 + 0x30));
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157cb80 | MOBILeditForensic.exe.c:3761639] */
void FUN_14157cb80(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0xa0),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.h"
                         ,0x2d);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x48) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0xa0));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157cc80 | MOBILeditForensic.exe.c:3761662] */
void FUN_14157cc80(undefined8 param_1,longlong param_2)

{
  QString *pQVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  
  pQVar1 = (QString *)QString::QString((QString *)(param_2 + 0xb8),"Invalid listener %1");
  puVar2 = FUN_140150b10((undefined1 *)(param_2 + 0xa0),0x20);
  puVar3 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0xb0),*puVar2);
  pQVar1 = (QString *)QString::arg(pQVar1,param_2 + 0x38,*(undefined8 *)(param_2 + 0xa8),0,*puVar3);
  FUN_14010a2a0((undefined8 *)(param_2 + 0x50),pQVar1);
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)(param_2 + 0x50),(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x14157cd90 | MOBILeditForensic.exe.c:3761680] */
void FUN_14157cd90(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.h"
                         ,0x24);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x40),(QString *)(param_2 + 0x30));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0xb8)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0xa0),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x40));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0xb0,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0xb0));
  QString::~QString((QString *)(param_2 + 0xb8));
  QString::~QString((QString *)(param_2 + 0x30));
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157ceb0 | MOBILeditForensic.exe.c:3761715] */
void FUN_14157ceb0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0xa0),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.h"
                         ,0x24);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x48) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0xa0));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157cfb0 | MOBILeditForensic.exe.c:3761738] */
void FUN_14157cfb0(undefined8 param_1,longlong param_2)

{
  QString *pQVar1;
  undefined1 *puVar2;
  undefined2 *puVar3;
  
  pQVar1 = (QString *)QString::QString((QString *)(param_2 + 0xb8),"Invalid modifier %1");
  puVar2 = FUN_140150b10((undefined1 *)(param_2 + 0xa0),0x20);
  puVar3 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0xb0),*puVar2);
  pQVar1 = (QString *)QString::arg(pQVar1,param_2 + 0x38,*(undefined8 *)(param_2 + 0xa8),0,*puVar3);
  FUN_14010a2a0((undefined8 *)(param_2 + 0x50),pQVar1);
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)(param_2 + 0x50),(ThrowInfo *)&DAT_1434a1fe0);
}


/* [VA: 0x14157d0f0 | MOBILeditForensic.exe.c:3761756] */
void FUN_14157d0f0(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x40),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x40);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x58),(QString *)(param_2 + 0x48));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x50)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x110),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x58));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x38,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x38));
  QString::~QString((QString *)(param_2 + 0x50));
  QString::~QString((QString *)(param_2 + 0x48));
  FUN_1400e1f60((longlong *)(param_2 + 0x40));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157d200 | MOBILeditForensic.exe.c:3761791] */
void FUN_14157d200(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x110),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x40);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x60) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x110));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157d390 | MOBILeditForensic.exe.c:3761814] */
void FUN_14157d390(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x50),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x22);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x88),(QString *)(param_2 + 0x48));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x40)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x130),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x88));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x38,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x38));
  QString::~QString((QString *)(param_2 + 0x40));
  QString::~QString((QString *)(param_2 + 0x48));
  FUN_1400e1f60((longlong *)(param_2 + 0x50));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157d4a0 | MOBILeditForensic.exe.c:3761849] */
void FUN_14157d4a0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x130),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x22);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x90) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x130));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157d530 | MOBILeditForensic.exe.c:3761872] */
void FUN_14157d530(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x130),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x22);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  QTextStream::operator<<(pQVar3,"Unknown exception");
  FUN_1400e1f60((longlong *)(param_2 + 0x130));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157d660 | MOBILeditForensic.exe.c:3761893] */
void FUN_14157d660(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x30),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x15);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x60),(QString *)(param_2 + 0x48));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x58)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x120),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x60));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x50,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x50));
  QString::~QString((QString *)(param_2 + 0x58));
  QString::~QString((QString *)(param_2 + 0x48));
  FUN_1400e1f60((longlong *)(param_2 + 0x30));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157d770 | MOBILeditForensic.exe.c:3761928] */
void FUN_14157d770(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x120),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0x15);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x68) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x120));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157d890 | MOBILeditForensic.exe.c:3761951] */
void FUN_14157d890(undefined8 param_1,longlong param_2)

{
  thunk_FUN_140e3676c(*(void **)(param_2 + 0x60));
  return;
}


/* [VA: 0x14157d8b0 | MOBILeditForensic.exe.c:3761960] */
void FUN_14157d8b0(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x20) & 1) != 0) {
    *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) & 0xfffffffe;
    QString::~QString((QString *)(param_2 + 0x58));
  }
  return;
}


/* [VA: 0x14157d8e0 | MOBILeditForensic.exe.c:3761972] */
void FUN_14157d8e0(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x20) & 2) != 0) {
    *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) & 0xfffffffd;
    QString::~QString((QString *)(param_2 + 0x50));
  }
  return;
}


/* [VA: 0x14157d920 | MOBILeditForensic.exe.c:3761984] */
void FUN_14157d920(undefined8 param_1,longlong param_2)

{
  thunk_FUN_140e3676c(*(void **)(param_2 + 0x48));
  return;
}


/* [VA: 0x14157d940 | MOBILeditForensic.exe.c:3761993] */
void FUN_14157d940(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0xe0) & 1) != 0) {
    *(uint *)(param_2 + 0xe0) = *(uint *)(param_2 + 0xe0) & 0xfffffffe;
    QString::~QString((QString *)(param_2 + 0x40));
  }
  return;
}


/* [VA: 0x14157d9f0 | MOBILeditForensic.exe.c:3762005] */
void FUN_14157d9f0(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x48) & 1) != 0) {
    *(uint *)(param_2 + 0x48) = *(uint *)(param_2 + 0x48) & 0xfffffffe;
    FUN_1401252f0(param_2 + 0x60);
  }
  return;
}


/* [VA: 0x14157da20 | MOBILeditForensic.exe.c:3762017] */
void FUN_14157da20(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x48) & 2) != 0) {
    *(uint *)(param_2 + 0x48) = *(uint *)(param_2 + 0x48) & 0xfffffffd;
    FUN_1401252f0(param_2 + 0x38);
  }
  return;
}


/* [VA: 0x14157db50 | MOBILeditForensic.exe.c:3762029] */
void FUN_14157db50(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0xcd);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x70),(QString *)(param_2 + 0x60));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x50)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x48),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x70));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x30,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x30));
  QString::~QString((QString *)(param_2 + 0x50));
  QString::~QString((QString *)(param_2 + 0x60));
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157dc60 | MOBILeditForensic.exe.c:3762064] */
void FUN_14157dc60(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0xcd);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x78) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157dce0 | MOBILeditForensic.exe.c:3762087] */
void FUN_14157dce0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0xcd);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  QTextStream::operator<<(pQVar3,"Unknown exception");
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157dd50 | MOBILeditForensic.exe.c:3762108] */
void FUN_14157dd50(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x30),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0xd1);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x80),(QString *)(param_2 + 0x50));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x60)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x48),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x80));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x38,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x38));
  QString::~QString((QString *)(param_2 + 0x60));
  QString::~QString((QString *)(param_2 + 0x50));
  FUN_1400e1f60((longlong *)(param_2 + 0x30));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157de60 | MOBILeditForensic.exe.c:3762143] */
void FUN_14157de60(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0xd1);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x88) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14157dee0 | MOBILeditForensic.exe.c:3762166] */
void FUN_14157dee0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinSource.cpp"
                         ,0xd1);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  QTextStream::operator<<(pQVar3,"Unknown exception");
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x141584650 | MOBILeditForensic.exe.c:3764346] */
void FUN_141584650(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x17);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x30),(QString *)(param_2 + 0x98));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x90)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x80),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x30));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x88,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x88));
  QString::~QString((QString *)(param_2 + 0x90));
  QString::~QString((QString *)(param_2 + 0x98));
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x141584770 | MOBILeditForensic.exe.c:3764381] */
void FUN_141584770(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x80),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x17);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x40) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x80));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x141584870 | MOBILeditForensic.exe.c:3764404] */
void FUN_141584870(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x78) & 1) != 0) {
    *(uint *)(param_2 + 0x78) = *(uint *)(param_2 + 0x78) & 0xfffffffe;
    FID_conflict__vector<>(*(longlong **)(param_2 + 0x60));
  }
  return;
}


/* [VA: 0x141584940 | MOBILeditForensic.exe.c:3764416] */
void FUN_141584940(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x30),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x2b);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x48),(QString *)(param_2 + 0xb8));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0xb0)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0xa0),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x48));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0xa8,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0xa8));
  QString::~QString((QString *)(param_2 + 0xb0));
  QString::~QString((QString *)(param_2 + 0xb8));
  FUN_1400e1f60((longlong *)(param_2 + 0x30));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x141584a60 | MOBILeditForensic.exe.c:3764451] */
void FUN_141584a60(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0xa0),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x2b);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x50) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0xa0));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x141584bd0 | MOBILeditForensic.exe.c:3764474] */
void FUN_141584bd0(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x48),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\include\\qutils\\ARMParser.h"
                         ,0xc5);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x30),(QString *)(param_2 + 0x40));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x38)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x90),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x30));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x98,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x98));
  QString::~QString((QString *)(param_2 + 0x38));
  QString::~QString((QString *)(param_2 + 0x40));
  FUN_1400e1f60((longlong *)(param_2 + 0x48));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x141584ce0 | MOBILeditForensic.exe.c:3764509] */
void FUN_141584ce0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x90),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\include\\qutils\\ARMParser.h"
                         ,0xc5);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x50) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x90));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x141585060 | MOBILeditForensic.exe.c:3764532] */
void FUN_141585060(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x70) & 1) != 0) {
    *(uint *)(param_2 + 0x70) = *(uint *)(param_2 + 0x70) & 0xfffffffe;
    QString::~QString((QString *)(param_2 + 0x88));
  }
  return;
}


/* [VA: 0x141585100 | MOBILeditForensic.exe.c:3764544] */
void FUN_141585100(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xb0),0x20,1,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585150 | MOBILeditForensic.exe.c:3764553] */
void FUN_141585150(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x60),0x20,2,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585180 | MOBILeditForensic.exe.c:3764562] */
void FUN_141585180(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xf0),0x18,2,FUN_14030e8b0);
  return;
}


/* [VA: 0x1415851d0 | MOBILeditForensic.exe.c:3764571] */
void FUN_1415851d0(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xf0),0x20,1,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585200 | MOBILeditForensic.exe.c:3764580] */
void FUN_141585200(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xb0),0x18,1,FUN_14030e8b0);
  return;
}


/* [VA: 0x141585260 | MOBILeditForensic.exe.c:3764589] */
void FUN_141585260(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xb0),0x20,2,FUN_1400f48a0);
  return;
}


/* [VA: 0x1415852b0 | MOBILeditForensic.exe.c:3764598] */
void FUN_1415852b0(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x60),0x20,2,FUN_1400f48a0);
  return;
}


/* [VA: 0x1415852e0 | MOBILeditForensic.exe.c:3764607] */
void FUN_1415852e0(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xf0),0x18,2,FUN_14030e8b0);
  return;
}


/* [VA: 0x141585340 | MOBILeditForensic.exe.c:3764616] */
void FUN_141585340(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x60),0x20,2,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585370 | MOBILeditForensic.exe.c:3764625] */
void FUN_141585370(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xb0),0x18,1,FUN_14030e8b0);
  return;
}


/* [VA: 0x1415853d0 | MOBILeditForensic.exe.c:3764634] */
void FUN_1415853d0(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x160),0x20,2,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585430 | MOBILeditForensic.exe.c:3764643] */
void FUN_141585430(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x1a0),0x20,3,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585490 | MOBILeditForensic.exe.c:3764652] */
void FUN_141585490(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xf0),0x20,3,FUN_1400f48a0);
  return;
}


/* [VA: 0x1415854c0 | MOBILeditForensic.exe.c:3764661] */
void FUN_1415854c0(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x60),0x18,3,FUN_14030e8b0);
  return;
}


/* [VA: 0x1415855c0 | MOBILeditForensic.exe.c:3764670] */
void FUN_1415855c0(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0xe8),0x20,1,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585610 | MOBILeditForensic.exe.c:3764679] */
void FUN_141585610(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x110),0x20,2,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585640 | MOBILeditForensic.exe.c:3764688] */
void FUN_141585640(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x68),0x18,2,FUN_14030e8b0);
  return;
}


/* [VA: 0x1415856b0 | MOBILeditForensic.exe.c:3764697] */
void FUN_1415856b0(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x150),0x20,3,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585710 | MOBILeditForensic.exe.c:3764706] */
void FUN_141585710(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x1b0),0x20,3,FUN_1400f48a0);
  return;
}


/* [VA: 0x141585740 | MOBILeditForensic.exe.c:3764715] */
void FUN_141585740(undefined8 param_1,longlong param_2)

{
  _eh_vector_destructor_iterator_((void *)(param_2 + 0x68),0x18,2,FUN_14030e8b0);
  return;
}


/* [VA: 0x141585900 | MOBILeditForensic.exe.c:3764724] */
void FUN_141585900(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x80) & 4) != 0) {
    *(uint *)(param_2 + 0x80) = *(uint *)(param_2 + 0x80) & 0xfffffffb;
    QString::~QString((QString *)(param_2 + 0x30));
  }
  return;
}


/* [VA: 0x141585b70 | MOBILeditForensic.exe.c:3764736] */
undefined8 FUN_141585b70(undefined8 param_1,longlong param_2)

{
  QTextStream *this;
  longlong lVar1;
  undefined8 *puVar2;
  char *pcVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x4d0),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinHack.cpp"
                         ,0x293);
  this = (QTextStream *)*puVar2;
  pcVar3 = (char *)(**(code **)(**(longlong **)(param_2 + 0x200) + 8))();
  QTextStream::operator<<(this,pcVar3);
  puVar2 = *(undefined8 **)(param_2 + 0x4d0);
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  return 0;
}


/* [VA: 0x14158b130 | MOBILeditForensic.exe.c:3766588] */
void FUN_14158b130(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x38),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0x90);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x30),(QString *)(param_2 + 0x98));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x90)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x80),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x30));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x88,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x88));
  QString::~QString((QString *)(param_2 + 0x90));
  QString::~QString((QString *)(param_2 + 0x98));
  FUN_1400e1f60((longlong *)(param_2 + 0x38));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158b250 | MOBILeditForensic.exe.c:3766623] */
void FUN_14158b250(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x80),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0x90);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x40) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x80));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158b3b0 | MOBILeditForensic.exe.c:3766646] */
undefined8 FUN_14158b3b0(undefined8 param_1,longlong param_2)

{
  QTextStream *this;
  longlong lVar1;
  undefined8 *puVar2;
  char *pcVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0xb0),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0x80);
  this = (QTextStream *)*puVar2;
  pcVar3 = (char *)(**(code **)(**(longlong **)(param_2 + 0x48) + 8))();
  QTextStream::operator<<(this,pcVar3);
  puVar2 = *(undefined8 **)(param_2 + 0xb0);
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  return 0;
}


/* [VA: 0x14158b630 | MOBILeditForensic.exe.c:3766670] */
void FUN_14158b630(undefined8 param_1,longlong param_2)

{
  if ((*(uint *)(param_2 + 0x68) & 1) != 0) {
    *(uint *)(param_2 + 0x68) = *(uint *)(param_2 + 0x68) & 0xfffffffe;
    FUN_1400f48a0((longlong *)(param_2 + 0x30));
  }
  return;
}


/* [VA: 0x14158b660 | MOBILeditForensic.exe.c:3766682] */
void FUN_14158b660(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x50),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0x99);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x70),(QString *)(param_2 + 0x68));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x168)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x150),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x70));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x158,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x158));
  QString::~QString((QString *)(param_2 + 0x168));
  QString::~QString((QString *)(param_2 + 0x68));
  FUN_1400e1f60((longlong *)(param_2 + 0x50));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158b780 | MOBILeditForensic.exe.c:3766717] */
void FUN_14158b780(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x150),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0x99);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x78) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x150));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158b880 | MOBILeditForensic.exe.c:3766740] */
void FUN_14158b880(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x58),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0xa7);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x88),(QString *)(param_2 + 0x50));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x168)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x150),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x88));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x158,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x158));
  QString::~QString((QString *)(param_2 + 0x168));
  QString::~QString((QString *)(param_2 + 0x50));
  FUN_1400e1f60((longlong *)(param_2 + 0x58));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158b9a0 | MOBILeditForensic.exe.c:3766775] */
void FUN_14158b9a0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x150),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0xa7);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0x90) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x150));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158ba30 | MOBILeditForensic.exe.c:3766798] */
void FUN_14158ba30(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x150),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0xa7);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  QTextStream::operator<<(pQVar3,"Unknown exception");
  FUN_1400e1f60((longlong *)(param_2 + 0x150));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158bab0 | MOBILeditForensic.exe.c:3766819] */
void FUN_14158bab0(undefined8 param_1,longlong param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  QString *pQVar6;
  undefined2 *puVar7;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,(undefined8 *)(param_2 + 0x50),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0xa2);
  pQVar5 = (QTextStream *)FUN_1400e1f50(puVar4);
  pQVar5 = QTextStream::operator<<(pQVar5,"[EXC] ");
  pQVar6 = FUN_140105ee0(*(longlong *)(param_2 + 0x98),(QString *)(param_2 + 0x58));
  pQVar5 = QTextStream::operator<<(pQVar5,pQVar6);
  pQVar6 = (QString *)QString::QString((QString *)(param_2 + 0x168)," (0x%1)");
  puVar7 = (undefined2 *)QChar::QChar((QChar *)(param_2 + 0x150),'0');
  uVar1 = *puVar7;
  uVar2 = FUN_140105dc0(*(longlong *)(param_2 + 0x98));
  pQVar6 = (QString *)QString::arg(pQVar6,param_2 + 0x158,uVar2,8,0x10,uVar1);
  QTextStream::operator<<(pQVar5,pQVar6);
  QString::~QString((QString *)(param_2 + 0x158));
  QString::~QString((QString *)(param_2 + 0x168));
  QString::~QString((QString *)(param_2 + 0x58));
  FUN_1400e1f60((longlong *)(param_2 + 0x50));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158bbd0 | MOBILeditForensic.exe.c:3766854] */
void FUN_14158bbd0(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  char *pcVar4;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x150),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0xa2);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  pcVar4 = (char *)(**(code **)(**(longlong **)(param_2 + 0xa0) + 8))();
  QTextStream::operator<<(pQVar3,pcVar4);
  FUN_1400e1f60((longlong *)(param_2 + 0x150));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


/* [VA: 0x14158bc60 | MOBILeditForensic.exe.c:3766877] */
void FUN_14158bc60(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,(undefined8 *)(param_2 + 0x150),2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\qunlocking\\KirinXmodem.cpp"
                         ,0xa2);
  pQVar3 = (QTextStream *)FUN_1400e1f50(puVar2);
  pQVar3 = QTextStream::operator<<(pQVar3,"[EXC] ");
  QTextStream::operator<<(pQVar3,"Unknown exception");
  FUN_1400e1f60((longlong *)(param_2 + 0x150));
                    // WARNING: Subroutine does not return
  _CxxThrowException((void *)0x0,(ThrowInfo *)0x0);
}


