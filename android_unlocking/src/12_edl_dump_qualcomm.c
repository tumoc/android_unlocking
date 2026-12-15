/*
 * File: 12_edl_dump_qualcomm.c
 * Subsystem: Qualcomm EDL (9008) Partition Dump Stack (Sahara, Firehose XML, Streaming DLOAD & HDLC)
 * Original Units: edl.cpp, Protocol.cpp, DeviceAutodetect.cpp, SerialPortImpl.cpp, SaharaProtocol.cpp, FirehoseProtocol.cpp, StreamingDloadProtocol.cpp, HdlcSerialProtocol.cpp, HdlcEncoder.cpp
 * VA Ranges: 0x1400dfc70..0x1400e2df0, 0x1400ecd60..0x140101c00
 * Module: F:\mobile_edit\android_unlocking (Complete End-to-End Android Unlocking Pipeline, Clean REA Edition)
 */

#include "../include/android_unlocking_structs.h"

/* [VA: 0x1400dfc70 | MOBILeditForensic.exe.c:67487] */
undefined8 * FUN_1400dfc70(void)

{
  if (*(int *)(*(longlong *)ThreadLocalStoragePointer + 0x74) < DAT_143676a48) {
    FUN_140e3681c(&DAT_143676a48);
    if (DAT_143676a48 == -1) {
      DAT_143676a60 = 0;
      DAT_143676a50 = 0;
      DAT_143676a58 = 0;
      atexit(FUN_1418b8a60);
      _Init_thread_footer(&DAT_143676a48);
      return &DAT_143676a50;
    }
  }
  return &DAT_143676a50;
}


/* [VA: 0x1400dfd10 | MOBILeditForensic.exe.c:67506] */
undefined8 * FUN_1400dfd10(undefined8 *param_1)

{
  if ((longlong *)*param_1 != (longlong *)param_1[1]) {
    FUN_1400e30f0((longlong *)*param_1,(longlong *)param_1[1]);
    param_1[1] = *param_1;
  }
  return param_1;
}


/* [VA: 0x1400dfd40 | MOBILeditForensic.exe.c:67518] */
undefined8 * FUN_1400dfd40(longlong *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  
  if (param_3 < (ulonglong)(param_1[1] - *param_1 >> 5)) {
    puVar2 = (undefined8 *)(param_3 * 0x20 + *param_1);
    puVar1 = puVar2;
    if (7 < (ulonglong)puVar2[3]) {
      puVar1 = (undefined8 *)*puVar2;
    }
    *param_2 = puVar1;
    param_2[1] = puVar2[2];
    return param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_1400e24f0();
}


/* [VA: 0x1400dfd90 | MOBILeditForensic.exe.c:67540] */
undefined8 FUN_1400dfd90(undefined2 *param_1)

{
  longlong *plVar1;
  ulonglong uVar2;
  
  if (param_1 != (undefined2 *)0x0) {
    *param_1 = 0;
  }
  plVar1 = FUN_1400dfc70();
  if ((longlong *)*plVar1 != (longlong *)plVar1[1]) {
    FUN_1400e30f0((longlong *)*plVar1,(longlong *)plVar1[1]);
    plVar1[1] = *plVar1;
  }
  uVar2 = FUN_1400ecd60(plVar1);
  if ((char)uVar2 == '\0') {
    return 1;
  }
  if (param_1 != (undefined2 *)0x0) {
    *param_1 = (short)((longlong)(ulonglong)(uint)((int)plVar1[1] - (int)*plVar1) >> 5);
  }
  return 0;
}


/* [VA: 0x1400dfe20 | MOBILeditForensic.exe.c:67566] */
undefined8 FUN_1400dfe20(ushort param_1,void *param_2,ulonglong *param_3)

{
  ulonglong uVar1;
  ulonglong _Size;
  ulonglong _Size_00;
  longlong *plVar2;
  int *piVar3;
  undefined8 *puVar4;
  undefined8 *_Src;
  
  plVar2 = FUN_1400dfc70();
  if ((ulonglong)(plVar2[1] - *plVar2 >> 5) <= (ulonglong)param_1) {
    return 2;
  }
  puVar4 = (undefined8 *)((ulonglong)param_1 * 0x20 + *plVar2);
  _Src = puVar4;
  if (7 < (ulonglong)puVar4[3]) {
    _Src = (undefined8 *)*puVar4;
  }
  uVar1 = puVar4[2];
  if (param_3 != (ulonglong *)0x0) {
    if ((param_2 != (void *)0x0) && (uVar1 <= *param_3)) {
      _Size_00 = uVar1 * 2;
      _Size = *param_3 * 2;
      if (_Size_00 != 0) {
        if ((_Src == (undefined8 *)0x0) || (_Size < _Size_00)) {
          memset(param_2,0,_Size);
          if (_Src == (undefined8 *)0x0) {
            piVar3 = _errno();
            *piVar3 = 0x16;
          }
          else {
            if (_Size_00 <= _Size) goto LAB_1400dfeee;
            piVar3 = _errno();
            *piVar3 = 0x22;
          }
          _invalid_parameter_noinfo();
        }
        else {
          memcpy(param_2,_Src,_Size_00);
        }
      }
LAB_1400dfeee:
      *param_3 = uVar1;
      return 0;
    }
    *param_3 = uVar1;
  }
  return 3;
}


/* [VA: 0x1400dff20 | MOBILeditForensic.exe.c:67620] */
undefined8 FUN_1400dff20(longlong *param_1,undefined8 *param_2)

{
  void *_Dst;
  char cVar1;
  longlong *plVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined8 uVar5;
  longlong *local_res8;
  longlong *local_res18 [2];
  
  if ((int)param_1[2] == 0) {
    plVar2 = (longlong *)FUN_140e361a4(0x268);
    plVar2[1] = (longlong)param_1;
    *(undefined2 *)(plVar2 + 2) = 0;
    plVar2[0x43] = 0;
    plVar2[0x44] = 0;
    plVar2[0x45] = 0;
    plVar2[0x46] = 0;
    *plVar2 = (longlong)sahara::CSahara::vftable;
    plVar2[0x4c] = 0;
    plVar2[0x47] = 0;
    plVar2[0x48] = 0;
    plVar2[0x49] = 0;
    plVar2[0x4a] = 0;
    plVar2[0x4b] = 0;
    local_res18[0] = plVar2;
    cVar1 = (**(code **)(*plVar2 + 8))(plVar2);
    if (cVar1 == '\0') {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res8,4,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\edl.cpp"
                             ,0x6f);
      QTextStream::operator<<
                ((QTextStream *)*puVar4,"Device not in sahara mode. Trying specific protocols...");
      if (local_res8 != (longlong *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    else {
      if (((longlong *)*param_2 == (longlong *)0x0) ||
         (lVar3 = FUN_14036b2f0((longlong *)*param_2), lVar3 == 0)) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_res8,4,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\edl.cpp"
                               ,0x61);
        QTextStream::operator<<((QTextStream *)*puVar4,"No valid programmer provided.");
        if (local_res8 != (longlong *)0x0) {
          (**(code **)*local_res8)(local_res8,1);
        }
        *(undefined4 *)(param_1 + 2) = 1;
        puVar4 = (undefined8 *)param_1[1];
        param_1[1] = (longlong)plVar2;
        if (puVar4 != (undefined8 *)0x0) {
          (**(code **)*puVar4)(puVar4,1);
        }
        return 6;
      }
      cVar1 = (**(code **)(*plVar2 + 0x18))(plVar2,param_2);
      if (cVar1 == '\0') {
        (**(code **)(*plVar2 + 0x20))(plVar2);
        (**(code **)*plVar2)(plVar2,1);
        return 7;
      }
      local_res8 = (longlong *)0x2;
      FUN_1400e2860((longlong *)&local_res8);
    }
    (**(code **)*plVar2)(plVar2,1);
  }
  else if ((int)param_1[2] == 1) {
    cVar1 = (**(code **)(*(longlong *)param_1[1] + 0x18))();
    if (cVar1 == '\0') {
      (**(code **)(*(longlong *)param_1[1] + 0x20))();
      return 7;
    }
    local_res8 = (longlong *)0x2;
    FUN_1400e2860((longlong *)&local_res8);
  }
  local_res18[0] = param_1;
  FUN_1400e29c0(&local_res8,local_res18);
  cVar1 = (**(code **)(*local_res8 + 8))();
  if (cVar1 == '\0') {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,local_res18,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\edl.cpp",
                           0x8d);
    QTextStream::operator<<((QTextStream *)*puVar4,"Device not in firehose mode.");
    if (local_res18[0] != (longlong *)0x0) {
      (**(code **)*local_res18[0])();
    }
    if (local_res8 != (longlong *)0x0) {
      (**(code **)*local_res8)();
    }
    plVar2 = (longlong *)FUN_140e361a4(0x368);
    plVar2[1] = (longlong)param_1;
    *(undefined2 *)(plVar2 + 2) = 0;
    plVar2[0x43] = 0;
    plVar2[0x44] = 0;
    plVar2[0x45] = 0;
    plVar2[0x46] = 0;
    *plVar2 = (longlong)streaming_dload::CStreamingDload::vftable;
    plVar2[0x47] = 0x736166204d4f4351;
    plVar2[0x48] = 0x6f6c6e776f642074;
    plVar2[0x49] = 0x6f746f7270206461;
    plVar2[0x4a] = 0x74736f68206c6f63;
    *(undefined1 *)(plVar2 + 0x4b) = 0;
    local_res8 = plVar2;
    memset((void *)((longlong)plVar2 + 0x259),0,0xdf);
    *(undefined2 *)(plVar2 + 0x67) = 0x205;
    *(undefined2 *)((longlong)plVar2 + 0x33c) = 0;
    *(undefined1 *)((longlong)plVar2 + 0x33e) = 0;
    *(undefined4 *)(plVar2 + 0x68) = 0x400;
    *(undefined4 *)((longlong)plVar2 + 0x344) = 0x636d6d65;
    *(undefined1 *)(plVar2 + 0x69) = 0;
    *(undefined4 *)((longlong)plVar2 + 0x349) = 0;
    plVar2[0x6a] = 0;
    plVar2[0x6b] = 0;
    plVar2[0x6c] = 0;
    lVar3 = FUN_140e361a4(0x808);
    plVar2[0x6a] = lVar3;
    plVar2[0x6c] = lVar3 + 0x808;
    _Dst = (void *)plVar2[0x6a];
    memset(_Dst,0,0x808);
    plVar2[0x6b] = (longlong)_Dst + 0x808;
    local_res18[0] = plVar2;
    cVar1 = (**(code **)(*plVar2 + 8))(plVar2);
    if (cVar1 == '\0') {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res8,4,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\edl.cpp"
                             ,0xa1);
      QTextStream::operator<<((QTextStream *)*puVar4,"Device not in streaming dload mode.");
      if (local_res8 != (longlong *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      (**(code **)*plVar2)(plVar2,1);
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\edl.cpp"
                             ,0xa4);
      QTextStream::operator<<((QTextStream *)*puVar4,"No available protocol matched!");
      if (local_res8 != (longlong *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      uVar5 = 9;
    }
    else {
      cVar1 = (**(code **)(*plVar2 + 0x10))(plVar2);
      if (cVar1 == '\0') {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_res8,4,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\edl.cpp"
                               ,0x9c);
        QTextStream::operator<<
                  ((QTextStream *)*puVar4,"Failed to connect to streaming dload protocol.");
        if (local_res8 != (longlong *)0x0) {
          (**(code **)*local_res8)(local_res8,1);
        }
        (**(code **)(*plVar2 + 0x20))(plVar2);
        (**(code **)*plVar2)(plVar2,1);
        uVar5 = 8;
      }
      else {
        *(undefined4 *)(param_1 + 2) = 2;
        puVar4 = (undefined8 *)param_1[1];
        param_1[1] = (longlong)plVar2;
        if (puVar4 != (undefined8 *)0x0) {
          (**(code **)*puVar4)(puVar4,1);
        }
        uVar5 = 0;
      }
    }
  }
  else {
    cVar1 = (**(code **)(*local_res8 + 0x10))();
    plVar2 = local_res8;
    if (cVar1 == '\0') {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,local_res18,4,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\edl.cpp"
                             ,0x88);
      QTextStream::operator<<((QTextStream *)*puVar4,"Failed to connect to firehose programmer.");
      if (local_res18[0] != (longlong *)0x0) {
        (**(code **)*local_res18[0])(local_res18[0],1);
      }
      (**(code **)(*local_res8 + 0x20))();
      if (local_res8 != (longlong *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      uVar5 = 8;
    }
    else {
      *(undefined4 *)(param_1 + 2) = 2;
      local_res8 = (longlong *)0x0;
      puVar4 = (undefined8 *)param_1[1];
      param_1[1] = (longlong)plVar2;
      if (puVar4 != (undefined8 *)0x0) {
        (**(code **)*puVar4)(puVar4,1);
      }
      if (local_res8 != (longlong *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      uVar5 = 0;
    }
  }
  return uVar5;
}


/* [VA: 0x1400e0520 | MOBILeditForensic.exe.c:67831] */
ulonglong FUN_1400e0520(ushort param_1,undefined8 *param_2,undefined8 *param_3)

{
  longlong *plVar1;
  ulonglong uVar2;
  longlong *plVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  undefined8 ****ppppuVar7;
  undefined8 *puVar8;
  longlong *local_res20;
  longlong *local_58;
  undefined8 ***pppuStack_50;
  undefined8 ***local_48;
  undefined8 uStack_40;
  longlong *local_38;
  ulonglong local_30;
  
  plVar1 = FUN_1400dfc70();
  if ((ulonglong)param_1 < (ulonglong)(plVar1[1] - *plVar1 >> 5)) {
    puVar8 = (undefined8 *)((ulonglong)param_1 * 0x20 + *plVar1);
    puVar5 = puVar8;
    if (7 < (ulonglong)puVar8[3]) {
      puVar5 = (undefined8 *)*puVar8;
    }
    local_48 = (undefined8 ****)0x0;
    uStack_40 = 0;
    local_38 = (longlong *)0x0;
    local_30 = 0;
    FUN_1400e7d70(&local_48,puVar5,puVar8[2]);
    if (param_3 == (undefined8 *)0x0) {
      if (7 < local_30) {
        ppppuVar7 = (undefined8 ****)local_48;
        if ((0xfff < local_30 * 2 + 2) &&
           (ppppuVar7 = (undefined8 ****)local_48[-1],
           0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)ppppuVar7)))) goto LAB_1400e07c9;
        thunk_FUN_140e3676c(ppppuVar7);
      }
      uVar2 = 4;
    }
    else {
      plVar1 = (longlong *)FUN_140e361a4(0x18);
      ppppuVar7 = &local_48;
      if (7 < local_30) {
        ppppuVar7 = (undefined8 ****)local_48;
      }
      local_res20 = plVar1;
      local_58 = plVar1;
      plVar3 = (longlong *)FUN_140e361a4(0x90);
      *plVar3 = 0;
      *(undefined4 *)((longlong)plVar3 + 0xc) = 8;
      *(undefined2 *)(plVar3 + 2) = 0;
      *(undefined4 *)((longlong)plVar3 + 0x14) = 1000;
      plVar3[3] = 1000;
      plVar3[4] = 0;
      *(undefined2 *)(plVar3 + 5) = 0x101;
      plVar3[6] = 0;
      plVar3[7] = 0;
      *(undefined4 *)(plVar3 + 8) = 0;
      plVar3[9] = 0;
      plVar3[10] = 0;
      plVar3[0xb] = 0;
      plVar3[0xc] = 0;
      plVar3[0xd] = 0;
      plVar3[0xe] = 0;
      plVar3[0xf] = 0;
      plVar3[0x10] = 0;
      *(undefined1 *)(plVar3 + 0x11) = 0;
      *(undefined4 *)(plVar3 + 1) = 0x1c200;
      *(undefined4 *)((longlong)plVar3 + 0x14) = 1000;
      local_58 = plVar3;
      FUN_140100200(plVar3,ppppuVar7);
      *plVar1 = (longlong)plVar3;
      plVar1[1] = 0;
      *(undefined4 *)(plVar1 + 2) = 0;
      *param_3 = plVar1;
      if (*(char *)(*plVar1 + 0x88) == '\0') {
        lVar4 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar4,&local_res20,4,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\edl.cpp"
                               ,0xc0);
        pQVar6 = QTextStream::operator<<
                           ((QTextStream *)*puVar5,"Failed to connect to device on port: ");
        pppuStack_50 = &local_48;
        if (7 < local_30) {
          pppuStack_50 = local_48;
        }
        local_58 = local_38;
        QTextStream::operator<<(pQVar6,&local_58);
        if (local_res20 != (longlong *)0x0) {
          (**(code **)*local_res20)(local_res20,1);
        }
        if (7 < local_30) {
          ppppuVar7 = (undefined8 ****)local_48;
          if ((0xfff < local_30 * 2 + 2) &&
             (ppppuVar7 = (undefined8 ****)local_48[-1],
             0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)ppppuVar7))))
          goto LAB_1400e07c9;
          thunk_FUN_140e3676c(ppppuVar7);
        }
        uVar2 = 5;
      }
      else {
        uVar2 = FUN_1400dff20(plVar1,param_2);
        if (7 < local_30) {
          ppppuVar7 = (undefined8 ****)local_48;
          if ((0xfff < local_30 * 2 + 2) &&
             (ppppuVar7 = (undefined8 ****)local_48[-1],
             0x1f < (ulonglong)((longlong)local_48 + (-8 - (longlong)ppppuVar7)))) {
LAB_1400e07c9:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(ppppuVar7);
        }
        uVar2 = uVar2 & 0xffff;
      }
    }
  }
  else {
    uVar2 = 2;
  }
  return uVar2;
}


/* [VA: 0x1400e0800 | MOBILeditForensic.exe.c:67959] */
void FUN_1400e0800(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)param_1[1];
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  FUN_1400ef0d0(param_1);
  return;
}


/* [VA: 0x1400e0830 | MOBILeditForensic.exe.c:67974] */
ulonglong FUN_1400e0830(ushort param_1,undefined8 *param_2,undefined8 *param_3)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  undefined8 *puVar4;
  ulonglong uVar5;
  undefined1 *puVar6;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined1 auStack_58 [32];
  undefined8 *local_38;
  undefined8 *local_28;
  longlong lStack_20;
  
  if (param_2 == (undefined8 *)0x0) {
    local_28 = (undefined8 *)0x0;
    local_res20 = (undefined8 *)0x0;
    bVar3 = false;
    bVar2 = true;
    bVar1 = true;
    local_res18 = (undefined8 *)0x0;
    puVar6 = (undefined1 *)register0x00000020;
  }
  else {
    puVar4 = (undefined8 *)FUN_140e361a4(0x50);
    lStack_20 = -1;
    do {
      lStack_20 = lStack_20 + 1;
    } while (*(short *)((longlong)param_2 + lStack_20 * 2) != 0);
    local_28 = param_2;
    local_res18 = FUN_140360aa0(puVar4,&local_28);
    bVar3 = true;
    bVar2 = false;
    bVar1 = false;
    puVar6 = auStack_58;
    local_38 = local_res18;
  }
  puVar4 = local_28;
  *(undefined8 *)(puVar6 + 0x20) = 0;
  uVar5 = FUN_1400e0520(param_1,&local_res18,param_3);
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  if (bVar1) {
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
  }
  if ((bVar2) && (puVar4 != (undefined8 *)0x0)) {
    (**(code **)*puVar4)(puVar4,1);
  }
  if ((bVar3) && (local_38 != (undefined8 *)0x0)) {
    (**(code **)*local_38)(local_38,1);
  }
  return uVar5 & 0xffff;
}


/* [VA: 0x1400e0970 | MOBILeditForensic.exe.c:68035] */
ulonglong FUN_1400e0970(longlong *param_1,undefined8 *param_2)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  undefined8 *puVar4;
  ulonglong uVar5;
  undefined1 *puVar6;
  undefined8 *local_res18;
  undefined8 *local_res20;
  undefined1 auStack_58 [32];
  undefined8 *local_38;
  undefined8 *local_28;
  longlong lStack_20;
  
  if (param_2 == (undefined8 *)0x0) {
    local_28 = (undefined8 *)0x0;
    local_res20 = (undefined8 *)0x0;
    bVar3 = false;
    bVar2 = true;
    bVar1 = true;
    local_res18 = (undefined8 *)0x0;
    puVar6 = (undefined1 *)register0x00000020;
  }
  else {
    puVar4 = (undefined8 *)FUN_140e361a4(0x50);
    lStack_20 = -1;
    do {
      lStack_20 = lStack_20 + 1;
    } while (*(short *)((longlong)param_2 + lStack_20 * 2) != 0);
    local_28 = param_2;
    local_res18 = FUN_140360aa0(puVar4,&local_28);
    bVar3 = true;
    bVar2 = false;
    bVar1 = false;
    puVar6 = auStack_58;
    local_38 = local_res18;
  }
  puVar4 = local_28;
  *(undefined8 *)(puVar6 + 0x20) = 0;
  uVar5 = FUN_1400dff20(param_1,&local_res18);
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  if (bVar1) {
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
  }
  if ((bVar2) && (puVar4 != (undefined8 *)0x0)) {
    (**(code **)*puVar4)(puVar4,1);
  }
  if ((bVar3) && (local_38 != (undefined8 *)0x0)) {
    (**(code **)*local_38)(local_38,1);
  }
  return uVar5 & 0xffff;
}


/* [VA: 0x1400e0aa0 | MOBILeditForensic.exe.c:68096] */
ulonglong FUN_1400e0aa0(ushort param_1,undefined8 param_2,uint param_3,undefined8 *param_4)

{
  ulonglong uVar1;
  undefined8 *local_18;
  undefined8 *local_10;
  
  local_10 = (undefined8 *)FUN_140e361a4(0x38);
  local_18 = FUN_14124ef70(local_10,param_2,(ulonglong)param_3);
  local_10 = (undefined8 *)0x0;
  uVar1 = FUN_1400e0520(param_1,&local_18,param_4);
  if (local_18 != (undefined8 *)0x0) {
    (**(code **)*local_18)(local_18,1);
  }
  return uVar1 & 0xffff;
}


/* [VA: 0x1400e0b40 | MOBILeditForensic.exe.c:68115] */
ulonglong FUN_1400e0b40(longlong *param_1,undefined8 param_2,uint param_3,undefined8 param_4)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  undefined8 *local_res20;
  
  puVar1 = (undefined8 *)FUN_140e361a4(0x38);
  local_res20 = FUN_14124ef70(puVar1,param_2,(ulonglong)param_3);
  uVar2 = FUN_1400dff20(param_1,&local_res20);
  if (local_res20 != (undefined8 *)0x0) {
    (**(code **)*local_res20)(local_res20,1);
  }
  return uVar2 & 0xffff;
}


/* [VA: 0x1400e0bd0 | MOBILeditForensic.exe.c:68133] */
undefined8 FUN_1400e0bd0(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  if (param_1 != (undefined8 *)0x0) {
    puVar1 = (undefined8 *)param_1[1];
    if (puVar1 != (undefined8 *)0x0) {
      (**(code **)*puVar1)(puVar1,1);
    }
    FUN_1400ef0d0(param_1);
    thunk_FUN_140e3676c(param_1);
  }
  return 0;
}


/* [VA: 0x1400e0c10 | MOBILeditForensic.exe.c:68151] */
undefined8 * FUN_1400e0c10(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)param_1[1];
  if (puVar1 != (undefined8 *)0x0) {
    (**(code **)*puVar1)(puVar1,1);
  }
  FUN_1400ef0d0(param_1);
  thunk_FUN_140e3676c(param_1);
  return param_1;
}


/* [VA: 0x1400e0c50 | MOBILeditForensic.exe.c:68167] */
undefined8 FUN_1400e0c50(longlong param_1)

{
  char cVar1;
  undefined8 uVar2;
  
  if (param_1 == 0) {
    uVar2 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 2) {
    cVar1 = (**(code **)(**(longlong **)(param_1 + 8) + 0x20))();
    if (cVar1 != '\0') {
      return 0;
    }
    uVar2 = 1;
  }
  else {
    uVar2 = 4;
  }
  return uVar2;
}


/* [VA: 0x1400e0ca0 | MOBILeditForensic.exe.c:68191] */
undefined8 FUN_1400e0ca0(longlong param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  
  if (param_1 == 0) {
    uVar1 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 1) {
    lVar2 = __RTDynamicCast(*(undefined8 *)(param_1 + 8),0,
                            &protocol::CProtocol::RTTI_Type_Descriptor,
                            &sahara::CSahara::RTTI_Type_Descriptor,0);
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = *(undefined4 *)(lVar2 + 0x238);
    }
    uVar1 = 0;
  }
  else {
    uVar1 = 4;
  }
  return uVar1;
}


/* [VA: 0x1400e0d10 | MOBILeditForensic.exe.c:68217] */
undefined8 FUN_1400e0d10(longlong param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  
  if (param_1 == 0) {
    uVar1 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 1) {
    lVar2 = __RTDynamicCast(*(undefined8 *)(param_1 + 8),0,
                            &protocol::CProtocol::RTTI_Type_Descriptor,
                            &sahara::CSahara::RTTI_Type_Descriptor,0);
    if (param_2 != (undefined8 *)0x0) {
      *param_2 = *(undefined8 *)(lVar2 + 0x240);
    }
    uVar1 = 0;
  }
  else {
    uVar1 = 4;
  }
  return uVar1;
}


/* [VA: 0x1400e0d80 | MOBILeditForensic.exe.c:68243] */
void FUN_1400e0d80(longlong param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  undefined8 local_res18;
  
  uVar1 = FUN_1400e0d10(param_1,&local_res18);
  if ((short)uVar1 == 0) {
    *param_2 = local_res18._4_4_;
  }
  return;
}


/* [VA: 0x1400e0db0 | MOBILeditForensic.exe.c:68258] */
void FUN_1400e0db0(longlong param_1,undefined2 *param_2)

{
  undefined8 uVar1;
  undefined8 local_res18;
  
  uVar1 = FUN_1400e0d10(param_1,&local_res18);
  if ((short)uVar1 == 0) {
    *param_2 = local_res18._2_2_;
  }
  return;
}


/* [VA: 0x1400e0de0 | MOBILeditForensic.exe.c:68273] */
void FUN_1400e0de0(longlong param_1,undefined2 *param_2)

{
  undefined8 uVar1;
  undefined2 local_res18 [8];
  
  uVar1 = FUN_1400e0d10(param_1,(undefined8 *)local_res18);
  if ((short)uVar1 == 0) {
    *param_2 = local_res18[0];
  }
  return;
}


/* [VA: 0x1400e0e10 | MOBILeditForensic.exe.c:68288] */
undefined8 FUN_1400e0e10(longlong param_1,ulonglong *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  
  if (param_1 == 0) {
    uVar1 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 1) {
    lVar2 = __RTDynamicCast(*(undefined8 *)(param_1 + 8),0,
                            &protocol::CProtocol::RTTI_Type_Descriptor,
                            &sahara::CSahara::RTTI_Type_Descriptor,0);
    FUN_1400e1e10(param_2,(ulonglong *)(lVar2 + 0x248));
    uVar1 = 0;
  }
  else {
    uVar1 = 4;
  }
  return uVar1;
}


/* [VA: 0x1400e0e80 | MOBILeditForensic.exe.c:68312] */
undefined8 FUN_1400e0e80(longlong param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  
  if (param_1 == 0) {
    uVar1 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 1) {
    lVar2 = __RTDynamicCast(*(undefined8 *)(param_1 + 8),0,
                            &protocol::CProtocol::RTTI_Type_Descriptor,
                            &sahara::CSahara::RTTI_Type_Descriptor,0);
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = *(undefined4 *)(lVar2 + 0x260);
    }
    uVar1 = 0;
  }
  else {
    uVar1 = 4;
  }
  return uVar1;
}


/* [VA: 0x1400e0ef0 | MOBILeditForensic.exe.c:68338] */
undefined8 FUN_1400e0ef0(longlong param_1)

{
  longlong *plVar1;
  undefined8 uVar2;
  
  if (param_1 == 0) {
    uVar2 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 2) {
    plVar1 = *(longlong **)(param_1 + 8);
    if (((char)plVar1[2] != '\0') && (*(char *)((longlong)plVar1 + 0x11) != '\0')) {
      return 0;
    }
    uVar2 = FUN_1400f4ad0(plVar1);
    if (((char)uVar2 != '\0') && (uVar2 = FUN_1400f4d90(plVar1), (char)uVar2 != '\0')) {
      return 0;
    }
    uVar2 = 1;
  }
  else {
    uVar2 = 4;
  }
  return uVar2;
}


/* [VA: 0x1400e0fd0 | MOBILeditForensic.exe.c:68366] */
undefined8 FUN_1400e0fd0(longlong param_1,ushort param_2,void *param_3,ulonglong *param_4)

{
  longlong lVar1;
  ulonglong _Size;
  undefined8 uVar2;
  ulonglong uVar3;
  int *piVar4;
  void *_Src;
  
  if (param_1 == 0) {
    uVar2 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 2) {
    lVar1 = *(longlong *)(*(longlong *)(param_1 + 8) + 0x218);
    if ((ulonglong)(*(longlong *)(*(longlong *)(param_1 + 8) + 0x220) - lVar1 >> 7) <=
        (ulonglong)param_2) {
                    // WARNING: Subroutine does not return
      FUN_1400f53e0();
    }
    _Src = (void *)((ulonglong)param_2 * 0x80 + 0x38 + lVar1);
    uVar3 = 0xffffffffffffffff;
    do {
      uVar3 = uVar3 + 1;
    } while (*(short *)((longlong)_Src + uVar3 * 2) != 0);
    if (((param_3 != (void *)0x0) && (param_4 != (ulonglong *)0x0)) && (uVar3 <= *param_4)) {
      uVar3 = uVar3 * 2;
      _Size = *param_4 * 2;
      if (uVar3 != 0) {
        if ((_Src == (void *)0x0) || (_Size < uVar3)) {
          memset(param_3,0,_Size);
          if (_Src == (void *)0x0) {
            piVar4 = _errno();
            *piVar4 = 0x16;
          }
          else {
            if (uVar3 <= _Size) {
              return 0;
            }
            piVar4 = _errno();
            *piVar4 = 0x22;
          }
          _invalid_parameter_noinfo();
        }
        else {
          memcpy(param_3,_Src,uVar3);
        }
      }
      return 0;
    }
    uVar2 = 3;
  }
  else {
    uVar2 = 4;
  }
  return uVar2;
}


/* [VA: 0x1400e1110 | MOBILeditForensic.exe.c:68426] */
undefined8 FUN_1400e1110(longlong param_1,ushort param_2,longlong *param_3)

{
  longlong *plVar1;
  uint uVar2;
  longlong lVar3;
  
  if (param_3 != (longlong *)0x0) {
    *param_3 = 0;
  }
  if ((param_1 != 0) && (*(int *)(param_1 + 0x10) == 2)) {
    plVar1 = *(longlong **)(param_1 + 8);
    if ((ulonglong)(plVar1[0x44] - plVar1[0x43] >> 7) <= (ulonglong)param_2) {
                    // WARNING: Subroutine does not return
      FUN_1400f53e0();
    }
    lVar3 = (ulonglong)param_2 * 0x80 + plVar1[0x43];
    if (param_3 != (longlong *)0x0) {
      uVar2 = (**(code **)(*plVar1 + 0x28))();
      *param_3 = ((*(longlong *)(lVar3 + 0x28) - *(longlong *)(lVar3 + 0x20)) + 1) *
                 (ulonglong)uVar2;
    }
    return 0;
  }
  return 4;
}


/* [VA: 0x1400e11e0 | MOBILeditForensic.exe.c:68455] */
undefined8 FUN_1400e11e0(longlong param_1)

{
  undefined8 uVar1;
  
  if ((param_1 == 0) || (*(int *)(param_1 + 0x10) != 2)) {
    return 4;
  }
  if (((char)(*(longlong **)(param_1 + 8))[2] == '\0') &&
     (uVar1 = FUN_1400f4ad0(*(longlong **)(param_1 + 8)), (char)uVar1 == '\0')) {
    return 1;
  }
  return 0;
}


/* [VA: 0x1400e1230 | MOBILeditForensic.exe.c:68472] */
undefined8 FUN_1400e1230(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  uint uVar2;
  longlong lVar3;
  
  lVar3 = 0;
  if (param_2 != (longlong *)0x0) {
    *param_2 = 0;
  }
  if ((param_1 != 0) && (*(int *)(param_1 + 0x10) == 2)) {
    if (param_2 != (longlong *)0x0) {
      plVar1 = *(longlong **)(param_1 + 8);
      if ((char)plVar1[2] != '\0') {
        uVar2 = (**(code **)(*plVar1 + 0x28))(plVar1);
        lVar3 = (ulonglong)uVar2 * plVar1[7];
      }
      *param_2 = lVar3;
    }
    return 0;
  }
  return 4;
}


/* [VA: 0x1400e12b0 | MOBILeditForensic.exe.c:68499] */
undefined8 FUN_1400e12b0(longlong param_1,undefined2 param_2,undefined8 param_3,longlong *param_4)

{
  undefined8 uVar1;
  undefined1 *puVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  undefined6 uStack_ce;
  longlong local_a8;
  undefined1 *puStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88 [12];
  
  if (param_1 == 0) {
    uVar1 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 2) {
    *(undefined8 *)(*(longlong *)(param_1 + 8) + 0x230) = 0;
    puVar2 = (undefined1 *)FUN_140e361a4(1);
    *puVar2 = 0;
    plVar3 = (longlong *)FUN_140e361a4(0x28);
    *plVar3 = param_1;
    *(undefined2 *)(plVar3 + 1) = 0;
    plVar3[2] = (longlong)puVar2;
    puVar4 = FUN_1400ec5a0(local_88);
    local_98 = CONCAT62(uStack_ce,param_2);
    local_a8 = param_1;
    puStack_a0 = puVar2;
    uStack_90 = param_3;
    FUN_1400e2fa0((undefined1 (*) [16])(plVar3 + 3),&local_a8,puVar4);
    *param_4 = (longlong)plVar3;
    uVar1 = 0;
  }
  else {
    uVar1 = 4;
  }
  return uVar1;
}


/* [VA: 0x1400e13d0 | MOBILeditForensic.exe.c:68541] */
ulonglong FUN_1400e13d0(longlong *param_1)

{
  ushort uVar1;
  longlong lVar2;
  ulonglong uVar3;
  longlong local_48;
  longlong lStack_40;
  undefined8 local_38 [6];
  
  uVar1 = *(ushort *)(param_1 + 2);
  lVar2 = *(longlong *)(*(longlong *)(*param_1 + 8) + 0x218);
  if ((ulonglong)uVar1 <
      (ulonglong)(*(longlong *)(*(longlong *)(*param_1 + 8) + 0x220) - lVar2 >> 7)) {
    local_48 = param_1[3];
    lStack_40 = -1;
    do {
      lStack_40 = lStack_40 + 1;
    } while (*(short *)(local_48 + lStack_40 * 2) != 0);
    FUN_14124e790(local_38,&local_48);
    uVar3 = FUN_1400f4fb0(*(longlong **)(*param_1 + 8),param_1[1],(ulonglong)uVar1 * 0x80 + lVar2,
                          local_38);
    FUN_14124eaa0(local_38);
    return uVar3 & 0xff;
  }
                    // WARNING: Subroutine does not return
  FUN_1400f53e0();
}


/* [VA: 0x1400e14c0 | MOBILeditForensic.exe.c:68572] */
void FUN_1400e14c0(longlong param_1)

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


/* [VA: 0x1400e1510 | MOBILeditForensic.exe.c:68605] */
void FUN_1400e1510(longlong param_1)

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
  if (*(void **)(param_1 + 0x10) == (void *)0x0) {
    return;
  }
  thunk_FUN_140e3676c(*(void **)(param_1 + 0x10));
  return;
}


/* [VA: 0x1400e1590 | MOBILeditForensic.exe.c:68642] */
undefined8 FUN_1400e1590(longlong param_1,undefined8 param_2,longlong *param_3)

{
  undefined8 uVar1;
  undefined1 *puVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  longlong local_a8;
  undefined1 *puStack_a0;
  undefined8 local_98;
  undefined8 local_88 [12];
  
  if (param_1 == 0) {
    uVar1 = 4;
  }
  else if (*(int *)(param_1 + 0x10) == 2) {
    *(undefined8 *)(*(longlong *)(param_1 + 8) + 0x230) = 0;
    puVar2 = (undefined1 *)FUN_140e361a4(1);
    *puVar2 = 0;
    plVar3 = (longlong *)FUN_140e361a4(0x28);
    *plVar3 = param_1;
    *(undefined2 *)(plVar3 + 1) = 0;
    plVar3[2] = (longlong)puVar2;
    puVar4 = FUN_1400ec5a0(local_88);
    local_a8 = param_1;
    puStack_a0 = puVar2;
    local_98 = param_2;
    FUN_1400e3040((undefined1 (*) [16])(plVar3 + 3),&local_a8,puVar4);
    *param_3 = (longlong)plVar3;
    uVar1 = 0;
  }
  else {
    uVar1 = 4;
  }
  return uVar1;
}


/* [VA: 0x1400e16a0 | MOBILeditForensic.exe.c:68681] */
undefined8 FUN_1400e16a0(longlong *param_1)

{
  longlong *plVar1;
  longlong lVar2;
  uint uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 uVar6;
  undefined8 *local_res8;
  longlong local_48;
  longlong lStack_40;
  undefined8 local_38 [6];
  
  local_48 = param_1[2];
  lStack_40 = -1;
  do {
    lStack_40 = lStack_40 + 1;
  } while (*(short *)(local_48 + lStack_40 * 2) != 0);
  FUN_14124e790(local_38,&local_48);
  plVar1 = *(longlong **)(*param_1 + 8);
  lVar4 = param_1[1];
  plVar1[0x46] = 0;
  if ((char)plVar1[2] == '\0') {
    uVar6 = 0;
  }
  else {
    lVar2 = plVar1[7];
    lVar4 = (**(code **)(*plVar1 + 0x30))(plVar1,lVar4,local_38,0,lVar2,0);
    uVar3 = (**(code **)(*plVar1 + 0x28))(plVar1);
    if (lVar4 == (ulonglong)uVar3 * lVar2) {
      uVar6 = 1;
    }
    else {
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\Protocol.cpp"
                             ,0x81);
      QTextStream::operator<<((QTextStream *)*puVar5,"Failed to read whole dump.");
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
      uVar6 = 0;
    }
  }
  FUN_14124eaa0(local_38);
  return uVar6;
}


/* [VA: 0x1400e17f0 | MOBILeditForensic.exe.c:68732] */
undefined8 FUN_1400e17f0(longlong param_1,undefined2 *param_2)

{
  short *psVar1;
  longlong lVar2;
  ulonglong uVar3;
  undefined8 local_28 [4];
  
  if (param_1 == 0) {
    return 4;
  }
  lVar2 = *(longlong *)(param_1 + 0x18);
  if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
    FUN_1400eb9d0();
  }
  if ((*(int *)(lVar2 + 8) == 3) || (*(int *)(lVar2 + 8) == 4)) {
    if (*(longlong *)(param_1 + 0x18) == 0) {
                    // WARNING: Subroutine does not return
      FUN_1400eb9d0();
    }
    uVar3 = FUN_1400eb750(*(longlong *)(param_1 + 0x18));
    if ((int)uVar3 == 2) {
      FUN_1400ea330(local_28);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_28,(ThrowInfo *)&DAT_1434a4f48);
    }
    psVar1 = (short *)(param_1 + 8);
    if (*(char *)(*(longlong *)(param_1 + 0x18) + 0x170) == '\0') {
      if (*psVar1 == 0) {
        *psVar1 = 1;
      }
    }
    else {
      *psVar1 = 2;
    }
  }
  if (param_2 != (undefined2 *)0x0) {
    *param_2 = *(undefined2 *)(param_1 + 8);
  }
  return 0;
}


/* [VA: 0x1400e18b0 | MOBILeditForensic.exe.c:68777] */
undefined8 FUN_1400e18b0(longlong *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  
  if (param_1 == (longlong *)0x0) {
    uVar1 = 4;
  }
  else {
    if (param_2 != (undefined8 *)0x0) {
      *param_2 = *(undefined8 *)(*(longlong *)(*param_1 + 8) + 0x230);
    }
    uVar1 = 0;
  }
  return uVar1;
}


/* [VA: 0x1400e18e0 | MOBILeditForensic.exe.c:68796] */
undefined8 FUN_1400e18e0(undefined8 *param_1)

{
  if (param_1 == (undefined8 *)0x0) {
    return 4;
  }
  *(undefined1 *)param_1[2] = 1;
  *(undefined2 *)(param_1 + 1) = 3;
  if (param_1[3] != 0) {
    FUN_1400eb750(param_1[3]);
    FUN_1400eefa0((undefined8 *)*param_1);
    return 0;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eb9d0();
}


/* [VA: 0x1400e1940 | MOBILeditForensic.exe.c:68815] */
undefined8 FUN_1400e1940(void *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  if (param_1 != (void *)0x0) {
    plVar4 = *(longlong **)((longlong)param_1 + 0x20);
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
    if (*(void **)((longlong)param_1 + 0x10) != (void *)0x0) {
      thunk_FUN_140e3676c(*(void **)((longlong)param_1 + 0x10));
    }
    thunk_FUN_140e3676c(param_1);
  }
  return 0;
}


/* [VA: 0x1400e19d0 | MOBILeditForensic.exe.c:68854] */
void * FUN_1400e19d0(void *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
  plVar4 = *(longlong **)((longlong)param_1 + 0x20);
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
  if (*(void **)((longlong)param_1 + 0x10) != (void *)0x0) {
    thunk_FUN_140e3676c(*(void **)((longlong)param_1 + 0x10));
  }
  thunk_FUN_140e3676c(param_1);
  return param_1;
}


/* [VA: 0x1400e1a50 | MOBILeditForensic.exe.c:68891] */
void FUN_1400e1a50(longlong param_1)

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


/* [VA: 0x1400e1aa0 | MOBILeditForensic.exe.c:68924] */
longlong FUN_1400e1aa0(longlong *param_1)

{
  int iVar1;
  longlong lVar2;
  
  lVar2 = *param_1;
  if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
    FUN_1400eb9d0();
  }
  iVar1 = *(int *)(lVar2 + 8);
  if ((iVar1 != 3) && (iVar1 = *(int *)(lVar2 + 8), iVar1 != 4)) {
    return (ulonglong)(uint3)((uint)iVar1 >> 8) << 8;
  }
  return CONCAT71((uint7)(uint3)((uint)iVar1 >> 8),1);
}


/* [VA: 0x1400e1ad0 | MOBILeditForensic.exe.c:68944] */
undefined1 FUN_1400e1ad0(longlong *param_1)

{
  ulonglong uVar1;
  undefined8 local_28 [4];
  
  if (*param_1 == 0) {
                    // WARNING: Subroutine does not return
    FUN_1400eb9d0();
  }
  uVar1 = FUN_1400eb750(*param_1);
  if ((int)uVar1 != 2) {
    return *(undefined1 *)(*param_1 + 0x170);
  }
  FUN_1400ea330(local_28);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_28,(ThrowInfo *)&DAT_1434a4f48);
}


/* [VA: 0x1400e1b20 | MOBILeditForensic.exe.c:68965] */
void FUN_1400e1b20(longlong *param_1)

{
  if (*param_1 != 0) {
    FUN_1400eb750(*param_1);
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eb9d0();
}


/* [VA: 0x1400e1b60 | MOBILeditForensic.exe.c:68978] */
void FUN_1400e1b60(undefined8 *param_1)

{
  if ((void *)*param_1 != (void *)0x0) {
    thunk_FUN_140e3676c((void *)*param_1);
    return;
  }
  return;
}


/* [VA: 0x1400e1bd0 | MOBILeditForensic.exe.c:68990] */
void FUN_1400e1bd0(longlong *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)*param_1;
  if (puVar1 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001400e1be0. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar1)(puVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1400e1c70 | MOBILeditForensic.exe.c:69007] */
void FUN_1400e1c70(longlong *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)*param_1;
  if (puVar1 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001400e1c80. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar1)(puVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1400e1d10 | MOBILeditForensic.exe.c:69024] */
longlong FUN_1400e1d10(longlong *param_1,ulonglong param_2)

{
  if (param_2 < (ulonglong)(param_1[1] - *param_1 >> 5)) {
    return *param_1 + param_2 * 0x20;
  }
                    // WARNING: Subroutine does not return
  FUN_1400e24f0();
}


/* [VA: 0x1400e1d50 | MOBILeditForensic.exe.c:69036] */
void FUN_1400e1d50(undefined8 *param_1)

{
  if ((longlong *)*param_1 != (longlong *)param_1[1]) {
    FUN_1400e30f0((longlong *)*param_1,(longlong *)param_1[1]);
    param_1[1] = *param_1;
  }
  return;
}


/* [VA: 0x1400e1d80 | MOBILeditForensic.exe.c:69048] */
void FUN_1400e1d80(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_1400e30f0((longlong *)*param_1,(longlong *)param_1[1]);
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


/* [VA: 0x1400e1e10 | MOBILeditForensic.exe.c:69074] */
ulonglong * FUN_1400e1e10(ulonglong *param_1,ulonglong *param_2)

{
  void *_Src;
  ulonglong uVar1;
  void *pvVar2;
  void *pvVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  
  if (param_1 == param_2) {
    return param_1;
  }
  pvVar3 = (void *)*param_1;
  _Src = (void *)*param_2;
  uVar5 = param_2[1] - (longlong)_Src;
  uVar1 = param_1[2] - (longlong)pvVar3;
  if (uVar1 < uVar5) {
    if (0x7fffffffffffffff < uVar5) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    uVar4 = 0x7fffffffffffffff;
    if ((uVar1 <= 0x7fffffffffffffff - (uVar1 >> 1)) &&
       (uVar4 = (uVar1 >> 1) + uVar1, uVar4 < uVar5)) {
      uVar4 = uVar5;
    }
    if (pvVar3 != (void *)0x0) {
      pvVar2 = pvVar3;
      if ((0xfff < uVar1) &&
         (pvVar2 = *(void **)((longlong)pvVar3 + -8),
         0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar2);
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
    }
    FUN_1400e35d0(param_1,uVar4);
    pvVar3 = (void *)*param_1;
  }
  else {
    uVar1 = param_1[1] - (longlong)pvVar3;
    if (uVar1 < uVar5) {
      memmove(pvVar3,_Src,uVar1);
      pvVar3 = (void *)param_1[1];
      memmove(pvVar3,(void *)((longlong)_Src + uVar1),uVar5 - uVar1);
      uVar5 = (uVar5 - uVar1) + (longlong)pvVar3;
      goto LAB_1400e1edd;
    }
  }
  memmove(pvVar3,_Src,uVar5);
  uVar5 = (longlong)pvVar3 + uVar5;
LAB_1400e1edd:
  param_1[1] = uVar5;
  return param_1;
}


/* [VA: 0x1400e1f50 | MOBILeditForensic.exe.c:69136] */
undefined8 FUN_1400e1f50(undefined8 *param_1)

{
  return *param_1;
}


/* [VA: 0x1400e1f60 | MOBILeditForensic.exe.c:69144] */
void FUN_1400e1f60(longlong *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)*param_1;
  if (puVar1 != (undefined8 *)0x0) {
                    // WARNING: Could not recover jumptable at 0x0001400e1f70. Too many branches
                    // WARNING: Treating indirect jump as call
    (**(code **)*puVar1)(puVar1,1);
    return;
  }
  return;
}


/* [VA: 0x1400e1f80 | MOBILeditForensic.exe.c:69161] */
undefined8 * FUN_1400e1f80(void)

{
  undefined8 *puVar1;
  
  if (DAT_143676a10 == (undefined8 *)0x0) {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    if (DAT_143676a10 == (undefined8 *)0x0) {
      puVar1 = (undefined8 *)FUN_140e361a4(0x58);
      DAT_143676a10 = FUN_1405643d0(puVar1);
      DAT_143676a90 = 1;
    }
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
  }
  return DAT_143676a10;
}


/* [VA: 0x1400e2020 | MOBILeditForensic.exe.c:69180] */
longlong * FUN_1400e2020(longlong *param_1,longlong param_2)

{
  longlong lVar1;
  
  *param_1 = param_2;
  lVar1 = -1;
  do {
    lVar1 = lVar1 + 1;
  } while (*(short *)(param_2 + lVar1 * 2) != 0);
  param_1[1] = lVar1;
  return param_1;
}


/* [VA: 0x1400e2090 | MOBILeditForensic.exe.c:69196] */
ulonglong FUN_1400e2090(longlong param_1,char param_2,char param_3,undefined8 param_4,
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
    if ((*(int *)(param_1 + 8) == 3) || (*(int *)(param_1 + 8) == 4)) goto LAB_1400e2184;
    if (*(int *)(param_1 + 8) != 2) goto LAB_1400e2157;
    if (param_2 == '\0') goto LAB_1400e2184;
  }
  else {
    if (*(int *)(param_1 + 8) == 4) {
LAB_1400e2184:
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
LAB_1400e2157:
    if (param_2 == '\0') {
      iVar6 = *(int *)(param_1 + 8);
      iVar9 = 2;
      *(undefined4 *)(param_1 + 8) = 2;
      Concurrency::details::_TaskEventLogger::_LogCancelTask((_TaskEventLogger *)(param_1 + 0x160));
      if (iVar6 != 1) {
        iVar9 = 0;
      }
      goto LAB_1400e21c4;
    }
  }
  *(undefined4 *)(param_1 + 8) = 4;
  iVar9 = 1;
LAB_1400e21c4:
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


/* [VA: 0x1400e2270 | MOBILeditForensic.exe.c:69302] */
void FUN_1400e2270(undefined8 *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  
  *param_1 = Concurrency::details::_Task_impl<bool>::vftable;
  if ((longlong *)param_1[0x10] != (longlong *)0x0) {
    FUN_1400e81c0(param_1[0xf],(longlong *)param_1[0x10]);
    plVar1 = (longlong *)param_1[0x10];
    LOCK();
    plVar2 = plVar1 + 1;
    lVar3 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)(*plVar1 + 8))();
    }
    param_1[0x10] = 0;
  }
  plVar2 = (longlong *)param_1[0x36];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_1 + 0x2f);
    param_1[0x36] = 0;
  }
  FUN_1400e8430(param_1);
  return;
}


/* [VA: 0x1400e2310 | MOBILeditForensic.exe.c:69334] */
void FUN_1400e2310(longlong param_1)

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


/* [VA: 0x1400e24f0 | MOBILeditForensic.exe.c:69367] */
void FUN_1400e24f0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid vector subscript");
}


/* [VA: 0x1400e2510 | MOBILeditForensic.exe.c:69376] */
void FUN_1400e2510(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_1400e30f0((longlong *)*param_1,(longlong *)param_1[1]);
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


/* [VA: 0x1400e2590 | MOBILeditForensic.exe.c:69402] */
undefined8 FUN_1400e2590(undefined8 param_1)

{
  return param_1;
}


/* [VA: 0x1400e25d0 | MOBILeditForensic.exe.c:69410] */
undefined8 * FUN_1400e25d0(undefined8 *param_1,uint param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  
  *param_1 = Concurrency::details::_Task_impl<bool>::vftable;
  if ((longlong *)param_1[0x10] != (longlong *)0x0) {
    FUN_1400e81c0(param_1[0xf],(longlong *)param_1[0x10]);
    plVar1 = (longlong *)param_1[0x10];
    LOCK();
    plVar2 = plVar1 + 1;
    lVar3 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)(*plVar1 + 8))();
    }
    param_1[0x10] = 0;
  }
  plVar2 = (longlong *)param_1[0x36];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_1 + 0x2f);
    param_1[0x36] = 0;
  }
  FUN_1400e8430(param_1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1400e26b0 | MOBILeditForensic.exe.c:69445] */
void FUN_1400e26b0(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 << 5)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}


/* [VA: 0x1400e2720 | MOBILeditForensic.exe.c:69463] */
void FUN_1400e2720(undefined8 param_1,void *param_2,ulonglong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < param_3) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}


/* [VA: 0x1400e2760 | MOBILeditForensic.exe.c:69481] */
undefined8 * FUN_1400e2760(undefined8 *param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_140e361a4(0x268);
  puVar1[1] = *param_2;
  *(undefined2 *)(puVar1 + 2) = 0;
  puVar1[0x43] = 0;
  puVar1[0x44] = 0;
  puVar1[0x45] = 0;
  *puVar1 = sahara::CSahara::vftable;
  puVar1[0x46] = 0;
  puVar1[0x4c] = 0;
  puVar1[0x47] = 0;
  puVar1[0x48] = 0;
  puVar1[0x49] = 0;
  puVar1[0x4a] = 0;
  puVar1[0x4b] = 0;
  *param_1 = puVar1;
  return param_1;
}


/* [VA: 0x1400e2810 | MOBILeditForensic.exe.c:69506] */
longlong * FUN_1400e2810(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  
  lVar1 = *param_2;
  *param_2 = 0;
  puVar2 = (undefined8 *)*param_1;
  *param_1 = lVar1;
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  return param_1;
}


/* [VA: 0x1400e2860 | MOBILeditForensic.exe.c:69524] */
void FUN_1400e2860(longlong *param_1)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  longlong local_res8 [4];
  
  FUN_1400e7f70(local_res8);
  lVar1 = *param_1;
  if ((lVar1 != 0) && (-1 < lVar1)) {
    lVar2 = lVar1 * -1000000000 + 0x7fffffffffffffff;
    if (local_res8[0] != lVar2) {
      cVar3 = -1;
      if (lVar2 <= local_res8[0]) {
        cVar3 = '\x01';
      }
      if (cVar3 < '\0') {
        local_res8[0] = lVar1 * 1000000000 + local_res8[0];
        FUN_1400e3820(local_res8);
        return;
      }
    }
    local_res8[0] = 0x7fffffffffffffff;
  }
  FUN_1400e3820(local_res8);
  return;
}


/* [VA: 0x1400e28f0 | MOBILeditForensic.exe.c:69555] */
longlong * FUN_1400e28f0(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  longlong local_res8;
  
  FUN_1400e7f70(&local_res8);
  *param_1 = local_res8;
  lVar1 = *param_2;
  if ((lVar1 != 0) && (-1 < lVar1)) {
    lVar2 = lVar1 * -1000000000 + 0x7fffffffffffffff;
    if (local_res8 != lVar2) {
      cVar3 = -1;
      if (lVar2 <= local_res8) {
        cVar3 = '\x01';
      }
      if (cVar3 < '\0') {
        *param_1 = lVar1 * 1000000000 + local_res8;
        return param_1;
      }
    }
    *param_1 = 0x7fffffffffffffff;
  }
  return param_1;
}


/* [VA: 0x1400e29c0 | MOBILeditForensic.exe.c:69585] */
undefined8 * FUN_1400e29c0(undefined8 *param_1,undefined8 *param_2)

{
  void *pvVar1;
  undefined8 *puVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  puVar2 = (undefined8 *)FUN_140e361a4(0x390);
  puVar2[1] = *param_2;
  *(undefined2 *)(puVar2 + 2) = 0;
  puVar2[0x43] = 0;
  puVar2[0x44] = 0;
  puVar2[0x45] = 0;
  puVar2[0x46] = 0;
  *puVar2 = firehose::CFirehose::vftable;
  *(undefined4 *)(puVar2 + 0x47) = 0x636d6d65;
  *(undefined1 *)((longlong)puVar2 + 0x23c) = 0;
  *(undefined4 *)((longlong)puVar2 + 0x23d) = 0;
  *(undefined2 *)((longlong)puVar2 + 0x241) = 0x100;
  *(undefined4 *)((longlong)puVar2 + 0x244) = 0x100000;
  *(undefined4 *)(puVar2 + 0x49) = 4;
  *(undefined1 *)((longlong)puVar2 + 0x24c) = 0;
  memset((void *)((longlong)puVar2 + 0x24d),0,0xff);
  *(undefined4 *)((longlong)puVar2 + 0x34c) = 0x100000;
  puVar2[0x6a] = 0;
  puVar2[0x6b] = 0;
  puVar2[0x6c] = 0;
  lVar3 = FUN_140e361a4(0x100027);
  if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  uVar4 = lVar3 + 0x27U & 0xffffffffffffffe0;
  *(longlong *)(uVar4 - 8) = lVar3;
  puVar2[0x6a] = uVar4;
  puVar2[0x6c] = uVar4 + 0x100000;
  pvVar1 = (void *)puVar2[0x6a];
  memset(pvVar1,0,0x100000);
  puVar2[0x6b] = (longlong)pvVar1 + 0x100000;
  puVar2[0x6d] = 0;
  puVar2[0x6e] = 0;
  puVar2[0x6f] = 0;
  lVar3 = FUN_140e361a4(0x100027);
  if (lVar3 != 0) {
    uVar4 = lVar3 + 0x27U & 0xffffffffffffffe0;
    *(longlong *)(uVar4 - 8) = lVar3;
    puVar2[0x6d] = uVar4;
    puVar2[0x6f] = uVar4 + 0x100000;
    pvVar1 = (void *)puVar2[0x6d];
    memset(pvVar1,0,0x100000);
    puVar2[0x6e] = (longlong)pvVar1 + 0x100000;
    puVar2[0x70] = puVar2[0x6d];
    puVar2[0x71] = 0;
    *param_1 = puVar2;
    return param_1;
  }
                    // WARNING: Subroutine does not return
  _invalid_parameter_noinfo_noreturn();
}


/* [VA: 0x1400e2bb0 | MOBILeditForensic.exe.c:69648] */
longlong * FUN_1400e2bb0(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  
  lVar1 = *param_2;
  *param_2 = 0;
  puVar2 = (undefined8 *)*param_1;
  *param_1 = lVar1;
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  return param_1;
}


/* [VA: 0x1400e2bf0 | MOBILeditForensic.exe.c:69666] */
undefined8 * FUN_1400e2bf0(undefined8 *param_1,undefined8 *param_2)

{
  void *_Dst;
  undefined8 *puVar1;
  longlong lVar2;
  
  puVar1 = (undefined8 *)FUN_140e361a4(0x368);
  puVar1[1] = *param_2;
  *(undefined2 *)(puVar1 + 2) = 0;
  puVar1[0x43] = 0;
  puVar1[0x44] = 0;
  puVar1[0x45] = 0;
  puVar1[0x46] = 0;
  *puVar1 = streaming_dload::CStreamingDload::vftable;
  builtin_strncpy((char *)(puVar1 + 0x47),"QCOM fas",8);
  builtin_strncpy((char *)(puVar1 + 0x48),"t downlo",8);
  builtin_strncpy((char *)(puVar1 + 0x49),"ad proto",8);
  builtin_strncpy((char *)(puVar1 + 0x4a),"col host",8);
  *(undefined1 *)(puVar1 + 0x4b) = 0;
  memset((void *)((longlong)puVar1 + 0x259),0,0xdf);
  *(undefined2 *)(puVar1 + 0x67) = 0x205;
  *(undefined2 *)((longlong)puVar1 + 0x33c) = 0;
  *(undefined1 *)((longlong)puVar1 + 0x33e) = 0;
  *(undefined4 *)(puVar1 + 0x68) = 0x400;
  *(undefined4 *)((longlong)puVar1 + 0x344) = 0x636d6d65;
  *(undefined1 *)(puVar1 + 0x69) = 0;
  *(undefined4 *)((longlong)puVar1 + 0x349) = 0;
  puVar1[0x6a] = 0;
  puVar1[0x6b] = 0;
  puVar1[0x6c] = 0;
  lVar2 = FUN_140e361a4(0x808);
  puVar1[0x6a] = lVar2;
  puVar1[0x6c] = lVar2 + 0x808;
  _Dst = (void *)puVar1[0x6a];
  memset(_Dst,0,0x808);
  puVar1[0x6b] = (longlong)_Dst + 0x808;
  *param_1 = puVar1;
  return param_1;
}


/* [VA: 0x1400e2d50 | MOBILeditForensic.exe.c:69709] */
longlong * FUN_1400e2d50(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  undefined8 *puVar2;
  
  lVar1 = *param_2;
  *param_2 = 0;
  puVar2 = (undefined8 *)*param_1;
  *param_1 = lVar1;
  if (puVar2 != (undefined8 *)0x0) {
    (**(code **)*puVar2)(puVar2,1);
  }
  return param_1;
}


/* [VA: 0x1400e2d90 | MOBILeditForensic.exe.c:69727] */
undefined8 * FUN_1400e2d90(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  FUN_1400e7d70(param_1,(void *)*param_2,param_2[1]);
  return param_1;
}


/* [VA: 0x1400e2df0 | MOBILeditForensic.exe.c:69740] */
undefined8 * FUN_1400e2df0(undefined8 *param_1,longlong *param_2)

{
  undefined8 *puVar1;
  longlong local_18;
  longlong lStack_10;
  
  puVar1 = (undefined8 *)FUN_140e361a4(0x50);
  local_18 = *param_2;
  lStack_10 = -1;
  do {
    lStack_10 = lStack_10 + 1;
  } while (*(short *)(local_18 + lStack_10 * 2) != 0);
  puVar1 = FUN_140360aa0(puVar1,&local_18);
  *param_1 = puVar1;
  return param_1;
}


/* [VA: 0x1400ecd60 | MOBILeditForensic.exe.c:77040] */
ulonglong FUN_1400ecd60(longlong *param_1)

{
  ushort ******ppppppuVar1;
  longlong *plVar2;
  DWORD DVar3;
  LSTATUS LVar4;
  uint uVar5;
  int iVar6;
  longlong lVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  LPWSTR *****ppppppWVar10;
  ushort *****pppppuVar11;
  ushort ******ppppppuVar12;
  wchar_t *pwVar13;
  longlong *plVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  size_t sVar18;
  void *pvVar19;
  ulonglong uVar20;
  byte bVar21;
  undefined2 *puVar22;
  LPBYTE lpData;
  LPBYTE pBVar23;
  undefined8 *local_res10;
  DWORD local_res18 [2];
  uint local_res20 [2];
  LPWSTR ****local_e8;
  undefined8 uStack_e0;
  ulonglong local_d8;
  ulonglong local_d0;
  uint local_c8;
  DWORD local_c4;
  LPBYTE local_c0;
  DWORD local_b8;
  DWORD local_b4;
  LPBYTE local_b0;
  LPBYTE local_a8;
  undefined8 *local_a0;
  ushort *****local_98;
  LPWSTR ***ppppWStack_90;
  ulonglong local_88;
  ulonglong local_80;
  DWORD local_78 [2];
  HKEY local_70;
  void *local_68 [3];
  ulonglong local_50;
  
  LVar4 = RegOpenKeyExW((HKEY)&DAT_ffffffff80000002,L"HARDWARE\\DEVICEMAP\\SERIALCOMM",0,0x20219,
                        &local_70);
  if (LVar4 == 0) {
    lpData = (LPBYTE)0x0;
    local_b4 = 0;
    local_c4 = 0;
    local_res18[0] = 0;
    LVar4 = RegQueryInfoKeyW(local_70,(LPWSTR)0x0,(LPDWORD)0x0,(LPDWORD)0x0,(LPDWORD)0x0,
                             (LPDWORD)0x0,(LPDWORD)0x0,&local_b4,&local_c4,local_res18,(LPDWORD)0x0,
                             (PFILETIME)0x0);
    if (LVar4 == 0) {
      local_c4 = local_c4 + 1;
      local_res18[0] = local_res18[0] + 1;
      uStack_e0 = 0;
      local_d8 = 0;
      local_d0 = 7;
      local_e8 = (LPWSTR ****)0x0;
      local_b0 = (LPBYTE)0x0;
      local_a8 = (LPBYTE)0x0;
      local_res10 = (undefined8 *)0x0;
      local_a0 = (undefined8 *)0x0;
      local_78[0] = 0;
      local_b8 = 0;
      if (local_b4 != 0) {
        local_res10._0_1_ = 0;
        pBVar23 = lpData;
        bVar21 = (byte)local_res10;
        do {
          local_res20[0] = local_c4;
          uVar17 = local_d8;
          uVar15 = (ulonglong)local_c4;
          if (local_d8 < uVar15) {
            uVar20 = uVar15 - local_d8;
            if (local_d0 - local_d8 < uVar20) {
              FUN_1400ee970(&local_e8,uVar20,(ulonglong)bVar21,uVar20,0);
            }
            else {
              ppppppWVar10 = &local_e8;
              if (7 < local_d0) {
                ppppppWVar10 = (LPWSTR *****)local_e8;
              }
              puVar22 = (undefined2 *)((longlong)ppppppWVar10 + local_d8 * 2);
              uVar16 = uVar20;
              local_d8 = uVar15;
              if (uVar20 != 0) {
                for (; uVar16 != 0; uVar16 = uVar16 - 1) {
                  *puVar22 = 0;
                  puVar22 = puVar22 + 1;
                }
              }
              *(undefined2 *)((longlong)ppppppWVar10 + (uVar20 + uVar17) * 2) = 0;
            }
          }
          else {
            ppppppWVar10 = &local_e8;
            if (7 < local_d0) {
              ppppppWVar10 = (LPWSTR *****)local_e8;
            }
            local_d8 = uVar15;
            *(undefined2 *)((longlong)ppppppWVar10 + uVar15 * 2) = 0;
          }
          uVar17 = (ulonglong)local_res18[0];
          local_c8 = local_res18[0];
          uVar20 = (ulonglong)local_res18[0];
          uVar15 = (longlong)pBVar23 - (longlong)lpData;
          DVar3 = local_b8;
          if (uVar17 < uVar15) {
            pBVar23 = lpData + uVar17;
            puVar8 = local_res10;
            local_a8 = pBVar23;
          }
          else {
            puVar8 = local_res10;
            if (uVar15 < uVar17) {
              if ((ulonglong)((longlong)local_res10 - (longlong)lpData) < uVar20) {
                FUN_1400edd60((longlong *)&local_b0,uVar20);
                local_res10 = local_a0;
                puVar8 = local_a0;
                lpData = local_b0;
                pBVar23 = local_a8;
                DVar3 = local_b8;
              }
              else {
                memset(pBVar23,0,uVar20 - uVar15);
                pBVar23 = pBVar23 + (uVar20 - uVar15);
                puVar8 = local_res10;
                local_a8 = pBVar23;
                DVar3 = local_b8;
              }
            }
          }
          while( true ) {
            ppppppWVar10 = &local_e8;
            if (7 < local_d0) {
              ppppppWVar10 = (LPWSTR *****)local_e8;
            }
            LVar4 = RegEnumValueW(local_70,DVar3,(LPWSTR)ppppppWVar10,local_res20,(LPDWORD)0x0,
                                  local_78,lpData,&local_c8);
            uVar17 = local_d8;
            if (LVar4 != 0xea) break;
            local_res20[0] = local_res20[0] * 2;
            uVar15 = (ulonglong)local_res20[0];
            if (local_d8 < uVar15) {
              uVar20 = uVar15 - local_d8;
              if (local_d0 - local_d8 < uVar20) {
                FUN_1400ee970(&local_e8,uVar20,0,uVar20,0);
              }
              else {
                ppppppWVar10 = &local_e8;
                if (7 < local_d0) {
                  ppppppWVar10 = (LPWSTR *****)local_e8;
                }
                puVar22 = (undefined2 *)((longlong)ppppppWVar10 + local_d8 * 2);
                uVar16 = uVar20;
                local_d8 = uVar15;
                if (uVar20 != 0) {
                  for (; uVar16 != 0; uVar16 = uVar16 - 1) {
                    *puVar22 = 0;
                    puVar22 = puVar22 + 1;
                  }
                }
                *(undefined2 *)((longlong)ppppppWVar10 + (uVar17 + uVar20) * 2) = 0;
              }
            }
            else {
              ppppppWVar10 = &local_e8;
              if (7 < local_d0) {
                ppppppWVar10 = (LPWSTR *****)local_e8;
              }
              local_d8 = uVar15;
              *(undefined2 *)((longlong)ppppppWVar10 + uVar15 * 2) = 0;
            }
            local_c8 = local_c8 * 2;
            uVar15 = (ulonglong)local_c8;
            uVar17 = (longlong)pBVar23 - (longlong)lpData;
            if (uVar15 < uVar17) {
              pBVar23 = lpData + local_c8;
              local_a8 = lpData + local_c8;
            }
            else if (uVar17 < uVar15) {
              if ((ulonglong)((longlong)puVar8 - (longlong)lpData) < uVar15) {
                FUN_1400edd60((longlong *)&local_b0,uVar15);
                puVar8 = local_a0;
                lpData = local_b0;
                pBVar23 = local_a8;
              }
              else {
                memset(pBVar23,0,uVar15 - uVar17);
                pBVar23 = pBVar23 + (uVar15 - uVar17);
                local_a8 = pBVar23;
              }
            }
          }
          local_c0 = lpData;
          uVar15 = (ulonglong)local_res20[0];
          local_res10._0_1_ = (byte)puVar8;
          bVar21 = (byte)local_res10;
          local_res10 = puVar8;
          if (local_d8 < uVar15) {
            uVar20 = uVar15 - local_d8;
            if (local_d0 - local_d8 < uVar20) {
              FUN_1400ee970(&local_e8,uVar20,(ulonglong)puVar8 & 0xff,uVar20,0);
            }
            else {
              local_d8 = uVar15;
              ppppppWVar10 = &local_e8;
              if (7 < local_d0) {
                ppppppWVar10 = (LPWSTR *****)local_e8;
              }
              puVar22 = (undefined2 *)((longlong)ppppppWVar10 + uVar17 * 2);
              uVar15 = uVar20;
              if (uVar20 != 0) {
                for (; uVar15 != 0; uVar15 = uVar15 - 1) {
                  *puVar22 = 0;
                  puVar22 = puVar22 + 1;
                }
              }
              *(undefined2 *)((longlong)ppppppWVar10 + (uVar20 + uVar17) * 2) = 0;
            }
          }
          else {
            local_d8 = uVar15;
            ppppppWVar10 = &local_e8;
            if (7 < local_d0) {
              ppppppWVar10 = (LPWSTR *****)local_e8;
            }
            *(undefined2 *)((longlong)ppppppWVar10 + uVar15 * 2) = 0;
          }
          uVar5 = local_c8;
          if (1 < local_c8) {
            uVar5 = local_c8 - 2;
          }
          uVar17 = (ulonglong)uVar5;
          uVar15 = (longlong)pBVar23 - (longlong)lpData;
          if (uVar17 < uVar15) {
            local_a8 = lpData + uVar17;
LAB_1400ed25c:
            pBVar23 = local_a8;
          }
          else if (uVar15 < uVar17) {
            if (uVar17 <= (ulonglong)((longlong)local_res10 - (longlong)lpData)) {
              memset(pBVar23,0,uVar17 - uVar15);
              local_a8 = pBVar23 + (uVar17 - uVar15);
              goto LAB_1400ed25c;
            }
            FUN_1400edd60((longlong *)&local_b0,uVar17);
            local_res10 = local_a0;
            local_c0 = local_b0;
            lpData = local_b0;
            pBVar23 = local_a8;
          }
          uVar17 = local_d8;
          if (LVar4 != 0) {
            lVar7 = FUN_1400e1f80();
            puVar8 = FUN_140565240(lVar7,&local_c0,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\DeviceAutodetect.cpp"
                                   ,0x36);
            pQVar9 = QTextStream::operator<<
                               ((QTextStream *)*puVar8,"Failed to get win reg key data: ");
            QTextStream::operator<<(pQVar9,LVar4);
            if (local_c0 != (LPBYTE)0x0) {
              (*(code *)**(undefined8 **)local_c0)(local_c0,1);
            }
            bVar21 = 0;
            goto LAB_1400ed584;
          }
          local_98 = (ushort *****)0x0;
          ppppWStack_90 = (LPWSTR ***)0x0;
          ppppppuVar12 = (ushort ******)0x0;
          local_88 = 0;
          local_80 = 0;
          ppppppWVar10 = &local_e8;
          if (7 < local_d0) {
            ppppppWVar10 = (LPWSTR *****)local_e8;
          }
          if (0x7ffffffffffffffe < local_d8) {
                    // WARNING: Subroutine does not return
            FUN_1400e7ad0();
          }
          if (local_d8 < 8) {
            local_88 = local_d8;
            local_80 = 7;
            local_98 = (ushort *****)*ppppppWVar10;
            ppppWStack_90 = (LPWSTR ***)ppppppWVar10[1];
          }
          else {
            uVar15 = local_d8 | 7;
            if (uVar15 < 0x7fffffffffffffff) {
              if (uVar15 < 10) {
                uVar15 = 10;
              }
              if (0x7fffffffffffffff < uVar15 + 1) goto LAB_1400ed626;
              sVar18 = (uVar15 + 1) * 2;
              if (sVar18 != 0) goto LAB_1400ed30d;
            }
            else {
              uVar15 = 0x7ffffffffffffffe;
              sVar18 = 0xfffffffffffffffe;
LAB_1400ed30d:
              if (sVar18 < 0x1000) {
                ppppppuVar12 = (ushort ******)FUN_140e361a4(sVar18);
              }
              else {
                if (sVar18 + 0x27 <= sVar18) {
LAB_1400ed626:
                    // WARNING: Subroutine does not return
                  FUN_1400eab20();
                }
                pppppuVar11 = (ushort *****)FUN_140e361a4(sVar18 + 0x27);
                if (pppppuVar11 == (ushort *****)0x0) goto LAB_1400ed520;
                ppppppuVar12 = (ushort ******)((longlong)pppppuVar11 + 0x27U & 0xffffffffffffffe0);
                ppppppuVar12[-1] = pppppuVar11;
              }
            }
            local_88 = uVar17;
            local_98 = (ushort *****)ppppppuVar12;
            local_80 = uVar15;
            memcpy(ppppppuVar12,ppppppWVar10,uVar17 * 2 + 2);
          }
          ppppppuVar12 = &local_98;
          if (7 < local_80) {
            ppppppuVar12 = (ushort ******)local_98;
          }
          ppppppuVar1 = (ushort ******)((longlong)ppppppuVar12 + local_88 * 2);
          lpData = local_c0;
          for (; local_c0 = lpData, ppppppuVar12 != ppppppuVar1;
              ppppppuVar12 = (ushort ******)((longlong)ppppppuVar12 + 2)) {
            iVar6 = toupper((uint)*(ushort *)ppppppuVar12);
            *(ushort *)ppppppuVar12 = (ushort)iVar6;
            lpData = local_c0;
          }
          ppppppuVar12 = &local_98;
          if (7 < local_80) {
            ppppppuVar12 = (ushort ******)local_98;
          }
          if (0xd < local_88) {
            pwVar13 = L"\\DEVICE\\QCUSB_";
            lVar7 = 0xe;
            do {
              if (*(wchar_t *)((longlong)(ppppppuVar12 + -0x28603ef2) + (longlong)pwVar13) !=
                  *pwVar13) {
                iVar6 = 1;
                if ((ushort)*(wchar_t *)((longlong)(ppppppuVar12 + -0x28603ef2) + (longlong)pwVar13)
                    < (ushort)*pwVar13) {
                  iVar6 = -1;
                }
                goto LAB_1400ed409;
              }
              pwVar13 = pwVar13 + 1;
              lVar7 = lVar7 + -1;
            } while (lVar7 != 0);
            iVar6 = 0;
LAB_1400ed409:
            if (iVar6 == 0) {
              plVar14 = FUN_14036e1a0(local_68,5,(LPCSTR)lpData,(longlong)pBVar23 - (longlong)lpData
                                     );
              plVar2 = (longlong *)param_1[1];
              if (plVar2 == (longlong *)param_1[2]) {
                FUN_1400edb90(param_1,plVar2,plVar14);
              }
              else {
                *plVar2 = 0;
                plVar2[1] = 0;
                plVar2[2] = 0;
                plVar2[3] = 0;
                lVar7 = plVar14[1];
                *plVar2 = *plVar14;
                plVar2[1] = lVar7;
                lVar7 = plVar14[3];
                plVar2[2] = plVar14[2];
                plVar2[3] = lVar7;
                plVar14[2] = 0;
                plVar14[3] = 7;
                *(undefined2 *)plVar14 = 0;
                param_1[1] = param_1[1] + 0x20;
              }
              if (7 < local_50) {
                pvVar19 = local_68[0];
                if ((0xfff < local_50 * 2 + 2) &&
                   (pvVar19 = *(void **)((longlong)local_68[0] + -8),
                   0x1f < (ulonglong)((longlong)local_68[0] + (-8 - (longlong)pvVar19)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(pvVar19);
              }
            }
          }
          if (7 < local_80) {
            ppppppuVar12 = (ushort ******)local_98;
            if ((0xfff < local_80 * 2 + 2) &&
               (ppppppuVar12 = (ushort ******)local_98[-1],
               0x1f < (ulonglong)((longlong)local_98 + (-8 - (longlong)ppppppuVar12)))) {
LAB_1400ed520:
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(ppppppuVar12);
          }
          local_b8 = local_b8 + 1;
        } while (local_b8 < local_b4);
      }
      bVar21 = 1;
LAB_1400ed584:
      if (lpData != (LPBYTE)0x0) {
        pBVar23 = lpData;
        if ((0xfff < (ulonglong)((longlong)local_res10 - (longlong)lpData)) &&
           (pBVar23 = *(LPBYTE *)(lpData + -8), (LPBYTE)0x1f < lpData + (-8 - (longlong)pBVar23))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pBVar23);
      }
      if (7 < local_d0) {
        ppppppWVar10 = (LPWSTR *****)local_e8;
        if ((0xfff < local_d0 * 2 + 2) &&
           (ppppppWVar10 = (LPWSTR *****)local_e8[-1],
           0x1f < (ulonglong)((longlong)local_e8 + (-8 - (longlong)ppppppWVar10)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(ppppppWVar10);
      }
      return (ulonglong)bVar21;
    }
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\DeviceAutodetect.cpp"
                           ,0x16);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Failed to get win reg subkey count: ");
    pQVar9 = QTextStream::operator<<(pQVar9,LVar4);
  }
  else {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\DeviceAutodetect.cpp"
                           ,0xe);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Failed to get win reg key: ");
    pQVar9 = QTextStream::operator<<(pQVar9,LVar4);
  }
  if (local_res10 != (undefined8 *)0x0) {
    pQVar9 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
  }
  return (ulonglong)pQVar9 & 0xffffffffffffff00;
}


/* [VA: 0x1400ed6c0 | MOBILeditForensic.exe.c:77499] */
void FUN_1400ed6c0(longlong *param_1,ulonglong param_2)

{
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1;
  if (param_2 < uVar2) {
    lVar1 = lVar1 + param_2;
  }
  else {
    if (param_2 <= uVar2) {
      return;
    }
    if ((ulonglong)(param_1[2] - lVar1) < param_2) {
      FUN_1400edd60(param_1,param_2);
      return;
    }
    memset(_Dst,0,param_2 - uVar2);
    lVar1 = (param_2 - uVar2) + (longlong)_Dst;
  }
  param_1[1] = lVar1;
  return;
}


/* [VA: 0x1400ed750 | MOBILeditForensic.exe.c:77529] */
void FUN_1400ed750(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[2] - (longlong)pvVar1)) &&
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


/* [VA: 0x1400ed880 | MOBILeditForensic.exe.c:77554] */
void FUN_1400ed880(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[2] - (longlong)pvVar1)) &&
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


/* [VA: 0x1400eda60 | MOBILeditForensic.exe.c:77579] */
void FUN_1400eda60(longlong *param_1,ulonglong param_2)

{
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1;
  if (param_2 < uVar2) {
    lVar1 = lVar1 + param_2;
  }
  else {
    if (param_2 <= uVar2) {
      return;
    }
    if ((ulonglong)(param_1[2] - lVar1) < param_2) {
      FUN_1400edd60(param_1,param_2);
      return;
    }
    memset(_Dst,0,param_2 - uVar2);
    lVar1 = (param_2 - uVar2) + (longlong)_Dst;
  }
  param_1[1] = lVar1;
  return;
}


/* [VA: 0x1400edb90 | MOBILeditForensic.exe.c:77609] */
undefined8 * FUN_1400edb90(longlong *param_1,longlong *param_2,undefined8 *param_3)

{
  longlong lVar1;
  void *pvVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  longlong *plVar5;
  void *pvVar6;
  longlong *plVar7;
  longlong lVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  longlong *plVar11;
  longlong *plVar12;
  undefined8 *puVar13;
  
  lVar1 = *param_1;
  lVar8 = param_1[1] - lVar1 >> 5;
  if (lVar8 == 0x7ffffffffffffff) {
                    // WARNING: Subroutine does not return
    FUN_1400edef0();
  }
  uVar9 = lVar8 + 1;
  uVar4 = param_1[2] - lVar1 >> 5;
  if (0x7ffffffffffffff - (uVar4 >> 1) < uVar4) {
LAB_1400edd58:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar4 = (uVar4 >> 1) + uVar4;
  uVar10 = uVar9;
  if (uVar9 <= uVar4) {
    uVar10 = uVar4;
  }
  if (0x7ffffffffffffff < uVar10) goto LAB_1400edd58;
  uVar4 = uVar10 * 0x20;
  plVar11 = (longlong *)0x0;
  if (uVar4 != 0) {
    if (uVar4 < 0x1000) {
      plVar11 = (longlong *)FUN_140e361a4(uVar4);
    }
    else {
      if (uVar4 + 0x27 <= uVar4) goto LAB_1400edd58;
      lVar8 = FUN_140e361a4(uVar4 + 0x27);
      if (lVar8 == 0) goto LAB_1400edd4b;
      plVar11 = (longlong *)(lVar8 + 0x27U & 0xffffffffffffffe0);
      plVar11[-1] = lVar8;
    }
  }
  puVar13 = (undefined8 *)(((longlong)param_2 - lVar1 & 0xffffffffffffffe0U) + (longlong)plVar11);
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
  param_3[3] = 7;
  *(undefined2 *)param_3 = 0;
  plVar7 = (longlong *)param_1[1];
  plVar5 = (longlong *)*param_1;
  plVar12 = plVar11;
  if (param_2 != plVar7) {
    FUN_1400ee1c0((longlong *)*param_1,param_2,plVar11);
    plVar7 = (longlong *)param_1[1];
    plVar12 = puVar13 + 4;
    plVar5 = param_2;
  }
  FUN_1400ee1c0(plVar5,plVar7,plVar12);
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_1400e30f0((longlong *)*param_1,(longlong *)param_1[1]);
    pvVar2 = (void *)*param_1;
    pvVar6 = pvVar2;
    if ((0xfff < (param_1[2] - (longlong)pvVar2 & 0xffffffffffffffe0U)) &&
       (pvVar6 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar6)))) {
LAB_1400edd4b:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar6);
  }
  *param_1 = (longlong)plVar11;
  param_1[1] = (longlong)(plVar11 + uVar9 * 4);
  param_1[2] = (longlong)(plVar11 + uVar10 * 4);
  return puVar13;
}


/* [VA: 0x1400edd60 | MOBILeditForensic.exe.c:77704] */
void FUN_1400edd60(longlong *param_1,ulonglong param_2)

{
  longlong lVar1;
  longlong lVar2;
  void *pvVar3;
  longlong lVar4;
  ulonglong uVar5;
  void *pvVar6;
  ulonglong uVar7;
  void *_Dst;
  
  uVar7 = 0x7fffffffffffffff;
  if (0x7fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
    FUN_1400e35b0();
  }
  lVar1 = param_1[1];
  lVar2 = *param_1;
  uVar5 = param_1[2] - *param_1;
  if (0x7fffffffffffffff - (uVar5 >> 1) < uVar5) {
    uVar5 = 0x8000000000000026;
LAB_1400eddba:
    lVar4 = FUN_140e361a4(uVar5);
    if (lVar4 == 0) goto LAB_1400ede90;
    _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar4;
  }
  else {
    uVar7 = (uVar5 >> 1) + uVar5;
    if (uVar7 < param_2) {
      uVar7 = param_2;
    }
    if (uVar7 == 0) {
      _Dst = (void *)0x0;
    }
    else {
      if (0xfff < uVar7) {
        uVar5 = uVar7 + 0x27;
        if (uVar5 <= uVar7) {
                    // WARNING: Subroutine does not return
          FUN_1400eab20();
        }
        goto LAB_1400eddba;
      }
      _Dst = (void *)FUN_140e361a4(uVar7);
    }
  }
  memset((void *)((longlong)_Dst + (lVar1 - lVar2)),0,param_2 - (lVar1 - lVar2));
  memmove(_Dst,(void *)*param_1,param_1[1] - *param_1);
  pvVar3 = (void *)*param_1;
  if (pvVar3 != (void *)0x0) {
    pvVar6 = pvVar3;
    if ((0xfff < (ulonglong)(param_1[2] - (longlong)pvVar3)) &&
       (pvVar6 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar6)))) {
LAB_1400ede90:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar6);
  }
  *param_1 = (longlong)_Dst;
  param_1[1] = (longlong)_Dst + param_2;
  param_1[2] = (longlong)_Dst + uVar7;
  return;
}


/* [VA: 0x1400edeb0 | MOBILeditForensic.exe.c:77774] */
longlong FUN_1400edeb0(void *param_1,size_t param_2)

{
  memset(param_1,0,param_2);
  return (longlong)param_1 + param_2;
}


/* [VA: 0x1400edef0 | MOBILeditForensic.exe.c:77783] */
void FUN_1400edef0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1400edf10 | MOBILeditForensic.exe.c:77792] */
void FUN_1400edf10(longlong *param_1,longlong param_2,longlong param_3,longlong param_4)

{
  void *pvVar1;
  void *pvVar2;
  
  if ((longlong *)*param_1 != (longlong *)0x0) {
    FUN_1400e30f0((longlong *)*param_1,(longlong *)param_1[1]);
    pvVar1 = (void *)*param_1;
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffffe0U)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *param_1 = param_2;
  param_1[1] = param_3 * 0x20 + param_2;
  param_1[2] = param_4 * 0x20 + param_2;
  return;
}


/* [VA: 0x1400ee000 | MOBILeditForensic.exe.c:77818] */
void FUN_1400ee000(longlong *param_1,longlong param_2,longlong param_3,longlong param_4)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[2] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *param_1 = param_2;
  param_1[1] = param_2 + param_3;
  param_1[2] = param_2 + param_4;
  return;
}


/* [VA: 0x1400ee100 | MOBILeditForensic.exe.c:77843] */
ulonglong FUN_1400ee100(undefined8 param_1,ulonglong *param_2)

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


/* [VA: 0x1400ee1c0 | MOBILeditForensic.exe.c:77876] */
longlong * FUN_1400ee1c0(longlong *param_1,longlong *param_2,longlong *param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong *plVar4;
  longlong *plVar5;
  
  plVar4 = param_3;
  if (param_1 != param_2) {
    plVar5 = param_1 + 2;
    do {
      plVar1 = plVar5 + 4;
      *plVar4 = 0;
      plVar4[1] = 0;
      *(undefined8 *)((longlong)param_3 + (-0x20 - (longlong)param_1) + (longlong)plVar1) = 0;
      plVar2 = plVar5 + 2;
      *(undefined8 *)((longlong)param_3 + (-0x18 - (longlong)param_1) + (longlong)plVar1) = 0;
      lVar3 = plVar5[-1];
      *plVar4 = plVar5[-2];
      plVar4[1] = lVar3;
      lVar3 = plVar5[1];
      plVar4[2] = *plVar5;
      plVar4[3] = lVar3;
      *plVar5 = 0;
      plVar4 = plVar4 + 4;
      plVar5[1] = 7;
      *(undefined2 *)(plVar5 + -2) = 0;
      plVar5 = plVar1;
    } while (plVar2 != param_2);
  }
  FUN_1400e30f0(plVar4,plVar4);
  return plVar4;
}


/* [VA: 0x1400ee250 | MOBILeditForensic.exe.c:77914] */
longlong FUN_1400ee250(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x1400ee280 | MOBILeditForensic.exe.c:77923] */
longlong FUN_1400ee280(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 - (longlong)param_1);
  return param_2;
}


/* [VA: 0x1400ee2e0 | MOBILeditForensic.exe.c:77932] */
ulonglong FUN_1400ee2e0(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (param_2 < 0x800000000000000) {
    uVar2 = param_2 * 0x20;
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


/* [VA: 0x1400ee440 | MOBILeditForensic.exe.c:77964] */
longlong FUN_1400ee440(ulonglong param_1)

{
  if (param_1 < 0x800000000000000) {
    return param_1 << 5;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x1400ee5d0 | MOBILeditForensic.exe.c:77976] */
void FUN_1400ee5d0(undefined8 *param_1,undefined8 *param_2,ulonglong param_3)

{
  undefined8 uVar1;
  ulonglong uVar2;
  longlong lVar3;
  void *_Dst;
  size_t sVar4;
  
  if (0x7ffffffffffffffe < param_3) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (param_3 < 8) {
    param_1[2] = param_3;
    param_1[3] = 7;
    uVar1 = param_2[1];
    *param_1 = *param_2;
    param_1[1] = uVar1;
    return;
  }
  uVar2 = param_3 | 7;
  if (uVar2 < 0x7fffffffffffffff) {
    if (uVar2 < 10) {
      uVar2 = 10;
    }
    if (0x7fffffffffffffff < uVar2 + 1) goto LAB_1400ee6d7;
    sVar4 = (uVar2 + 1) * 2;
    if (sVar4 == 0) {
      _Dst = (void *)0x0;
      goto LAB_1400ee6ae;
    }
  }
  else {
    sVar4 = 0xfffffffffffffffe;
    uVar2 = 0x7ffffffffffffffe;
  }
  if (sVar4 < 0x1000) {
    _Dst = (void *)FUN_140e361a4(sVar4);
  }
  else {
    if (sVar4 + 0x27 <= sVar4) {
LAB_1400ee6d7:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    lVar3 = FUN_140e361a4(sVar4 + 0x27);
    if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    _Dst = (void *)(lVar3 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar3;
  }
LAB_1400ee6ae:
  *param_1 = _Dst;
  param_1[2] = param_3;
  param_1[3] = uVar2;
  memcpy(_Dst,param_2,param_3 * 2 + 2);
  return;
}


/* [VA: 0x1400ee6e0 | MOBILeditForensic.exe.c:78040] */
undefined8 * FUN_1400ee6e0(undefined8 *param_1,undefined8 *param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  longlong lVar3;
  void *_Dst;
  ulonglong uVar4;
  size_t sVar5;
  
  _Dst = (void *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar1 = param_2[2];
  if (7 < (ulonglong)param_2[3]) {
    param_2 = (undefined8 *)*param_2;
  }
  if (0x7ffffffffffffffe < uVar1) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (uVar1 < 8) {
    param_1[2] = uVar1;
    param_1[3] = 7;
    uVar2 = param_2[1];
    *param_1 = *param_2;
    param_1[1] = uVar2;
    return param_1;
  }
  uVar4 = uVar1 | 7;
  if (uVar4 < 0x7fffffffffffffff) {
    if (uVar4 < 10) {
      uVar4 = 10;
    }
    if (0x7fffffffffffffff < uVar4 + 1) goto LAB_1400ee80a;
    sVar5 = (uVar4 + 1) * 2;
    if (sVar5 == 0) goto LAB_1400ee7ce;
  }
  else {
    sVar5 = 0xfffffffffffffffe;
    uVar4 = 0x7ffffffffffffffe;
  }
  if (sVar5 < 0x1000) {
    _Dst = (void *)FUN_140e361a4(sVar5);
  }
  else {
    if (sVar5 + 0x27 <= sVar5) {
LAB_1400ee80a:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    lVar3 = FUN_140e361a4(sVar5 + 0x27);
    if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    _Dst = (void *)(lVar3 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar3;
  }
LAB_1400ee7ce:
  *param_1 = _Dst;
  param_1[2] = uVar1;
  param_1[3] = uVar4;
  memcpy(_Dst,param_2,uVar1 * 2 + 2);
  return param_1;
}


/* [VA: 0x1400ee880 | MOBILeditForensic.exe.c:78111] */
undefined2 * FUN_1400ee880(undefined2 *param_1,longlong param_2,undefined2 param_3)

{
  undefined2 *puVar1;
  
  puVar1 = param_1;
  if (param_2 != 0) {
    for (; param_2 != 0; param_2 = param_2 + -1) {
      *puVar1 = param_3;
      puVar1 = puVar1 + 1;
    }
  }
  return param_1;
}


/* [VA: 0x1400ee8b0 | MOBILeditForensic.exe.c:78128] */
undefined2 * FUN_1400ee8b0(undefined2 *param_1,undefined2 param_2,longlong param_3)

{
  undefined2 *puVar1;
  
  puVar1 = param_1;
  if (param_3 != 0) {
    for (; param_3 != 0; param_3 = param_3 + -1) {
      *puVar1 = param_2;
      puVar1 = puVar1 + 1;
    }
  }
  return param_1;
}


/* [VA: 0x1400ee8e0 | MOBILeditForensic.exe.c:78145] */
undefined2 * FUN_1400ee8e0(undefined2 *param_1,longlong param_2,undefined2 param_3)

{
  undefined2 *puVar1;
  
  puVar1 = param_1;
  if (param_2 != 0) {
    for (; param_2 != 0; param_2 = param_2 + -1) {
      *puVar1 = param_3;
      puVar1 = puVar1 + 1;
    }
  }
  return param_1;
}


/* [VA: 0x1400ee910 | MOBILeditForensic.exe.c:78162] */
void FUN_1400ee910(undefined8 param_1,void *param_2,void *param_3,longlong param_4,longlong param_5,
                  undefined2 param_6)

{
  longlong lVar1;
  undefined2 *puVar2;
  
  memcpy(param_2,param_3,param_4 * 2);
  puVar2 = (undefined2 *)(param_4 * 2 + (longlong)param_2);
  lVar1 = param_5;
  if (param_5 != 0) {
    for (; lVar1 != 0; lVar1 = lVar1 + -1) {
      *puVar2 = param_6;
      puVar2 = puVar2 + 1;
    }
  }
  *(undefined2 *)((longlong)param_2 + (param_4 + param_5) * 2) = 0;
  return;
}


/* [VA: 0x1400ee970 | MOBILeditForensic.exe.c:78184] */
undefined8 *
FUN_1400ee970(undefined8 *param_1,ulonglong param_2,undefined8 param_3,longlong param_4,
             undefined2 param_5)

{
  ulonglong uVar1;
  longlong lVar2;
  ulonglong uVar3;
  void *_Src;
  longlong lVar4;
  size_t sVar5;
  ulonglong uVar6;
  void *_Dst;
  void *pvVar7;
  ulonglong uVar8;
  undefined2 *puVar9;
  
  lVar2 = param_1[2];
  uVar8 = 0x7ffffffffffffffe;
  if (0x7ffffffffffffffeU - lVar2 < param_2) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  uVar3 = param_1[3];
  uVar6 = lVar2 + param_2 | 7;
  _Dst = (void *)0x0;
  if ((uVar6 < 0x7fffffffffffffff) && (uVar3 <= 0x7ffffffffffffffe - (uVar3 >> 1))) {
    uVar1 = (uVar3 >> 1) + uVar3;
    uVar8 = uVar6;
    if (uVar6 < uVar1) {
      uVar8 = uVar1;
    }
    if (0x7fffffffffffffff < uVar8 + 1) goto LAB_1400eeb1c;
    sVar5 = (uVar8 + 1) * 2;
    if (sVar5 != 0) goto LAB_1400eea17;
  }
  else {
    sVar5 = 0xfffffffffffffffe;
LAB_1400eea17:
    if (sVar5 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(sVar5);
    }
    else {
      if (sVar5 + 0x27 <= sVar5) {
LAB_1400eeb1c:
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar4 = FUN_140e361a4(sVar5 + 0x27);
      if (lVar4 == 0) goto LAB_1400eeac6;
      _Dst = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar4;
    }
  }
  param_1[3] = uVar8;
  sVar5 = lVar2 * 2;
  param_1[2] = lVar2 + param_2;
  if (uVar3 < 8) {
    memcpy(_Dst,param_1,sVar5);
    puVar9 = (undefined2 *)(sVar5 + (longlong)_Dst);
    lVar4 = param_4;
    if (param_4 != 0) {
      for (; lVar4 != 0; lVar4 = lVar4 + -1) {
        *puVar9 = param_5;
        puVar9 = puVar9 + 1;
      }
    }
    *(undefined2 *)((longlong)_Dst + (lVar2 + param_4) * 2) = 0;
  }
  else {
    _Src = (void *)*param_1;
    memcpy(_Dst,_Src,sVar5);
    puVar9 = (undefined2 *)(sVar5 + (longlong)_Dst);
    lVar4 = param_4;
    if (param_4 != 0) {
      for (; lVar4 != 0; lVar4 = lVar4 + -1) {
        *puVar9 = param_5;
        puVar9 = puVar9 + 1;
      }
    }
    *(undefined2 *)((longlong)_Dst + (lVar2 + param_4) * 2) = 0;
    pvVar7 = _Src;
    if ((0xfff < uVar3 * 2 + 2) &&
       (pvVar7 = *(void **)((longlong)_Src + -8),
       0x1f < (ulonglong)((longlong)_Src + (-8 - (longlong)pvVar7)))) {
LAB_1400eeac6:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar7);
  }
  *param_1 = _Dst;
  return param_1;
}


/* [VA: 0x1400eeb30 | MOBILeditForensic.exe.c:78281] */
undefined8 * FUN_1400eeb30(undefined8 *param_1,ulonglong param_2,undefined2 param_3)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined2 *puVar4;
  byte local_res8;
  
  lVar2 = param_1[2];
  if ((ulonglong)(param_1[3] - lVar2) < param_2) {
    puVar3 = FUN_1400ee970(param_1,param_2,(ulonglong)local_res8,param_2,param_3);
    return puVar3;
  }
  lVar1 = lVar2 + param_2;
  param_1[2] = lVar1;
  puVar3 = param_1;
  if (7 < (ulonglong)param_1[3]) {
    puVar3 = (undefined8 *)*param_1;
  }
  puVar4 = (undefined2 *)((longlong)puVar3 + lVar2 * 2);
  if (param_2 != 0) {
    for (; param_2 != 0; param_2 = param_2 - 1) {
      *puVar4 = param_3;
      puVar4 = puVar4 + 1;
    }
  }
  *(undefined2 *)((longlong)puVar3 + lVar1 * 2) = 0;
  return param_1;
}


/* [VA: 0x1400eebb0 | MOBILeditForensic.exe.c:78314] */
void FUN_1400eebb0(undefined8 *param_1,ulonglong param_2,undefined2 param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  undefined2 *puVar3;
  byte local_res8;
  
  uVar1 = param_1[2];
  if (param_2 <= uVar1) {
    param_1[2] = param_2;
    if (7 < (ulonglong)param_1[3]) {
      param_1 = (undefined8 *)*param_1;
    }
    *(undefined2 *)((longlong)param_1 + param_2 * 2) = 0;
    return;
  }
  uVar2 = param_2 - uVar1;
  if (param_1[3] - uVar1 < uVar2) {
    FUN_1400ee970(param_1,uVar2,(ulonglong)local_res8,uVar2,param_3);
    return;
  }
  param_1[2] = param_2;
  if (7 < (ulonglong)param_1[3]) {
    param_1 = (undefined8 *)*param_1;
  }
  puVar3 = (undefined2 *)((longlong)param_1 + uVar1 * 2);
  if (uVar2 != 0) {
    for (; uVar2 != 0; uVar2 = uVar2 - 1) {
      *puVar3 = param_3;
      puVar3 = puVar3 + 1;
    }
  }
  *(undefined2 *)((longlong)param_1 + param_2 * 2) = 0;
  return;
}


/* [VA: 0x1400eecb0 | MOBILeditForensic.exe.c:78353] */
undefined8 * FUN_1400eecb0(undefined8 *param_1,void *param_2)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_140e361a4(0x90);
  *puVar1 = 0;
  *(undefined4 *)(puVar1 + 1) = 0x1c200;
  *(undefined4 *)((longlong)puVar1 + 0xc) = 8;
  *(undefined2 *)(puVar1 + 2) = 0;
  *(undefined4 *)((longlong)puVar1 + 0x14) = 1000;
  puVar1[3] = 1000;
  puVar1[4] = 0;
  *(undefined2 *)(puVar1 + 5) = 0x101;
  puVar1[6] = 0;
  puVar1[7] = 0;
  *(undefined4 *)(puVar1 + 8) = 0;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1[0x10] = 0;
  *(undefined1 *)(puVar1 + 0x11) = 0;
  *(undefined4 *)(puVar1 + 1) = 0x1c200;
  *(undefined4 *)((longlong)puVar1 + 0x14) = 1000;
  FUN_140100200(puVar1,param_2);
  *param_1 = puVar1;
  return param_1;
}


/* [VA: 0x1400eed70 | MOBILeditForensic.exe.c:78388] */
undefined8 * FUN_1400eed70(undefined8 *param_1,void *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_140e361a4(0x90);
  *puVar1 = 0;
  *(undefined4 *)(puVar1 + 1) = 0x1c200;
  *(undefined4 *)((longlong)puVar1 + 0xc) = 8;
  *(undefined2 *)(puVar1 + 2) = 0;
  *(undefined4 *)((longlong)puVar1 + 0x14) = 1000;
  puVar1[3] = 1000;
  puVar1[4] = 0;
  *(undefined2 *)(puVar1 + 5) = 0x101;
  puVar1[6] = 0;
  puVar1[7] = 0;
  *(undefined4 *)(puVar1 + 8) = 0;
  puVar1[9] = 0;
  puVar1[10] = 0;
  puVar1[0xb] = 0;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0;
  puVar1[0x10] = 0;
  *(undefined1 *)(puVar1 + 0x11) = 0;
  *(undefined4 *)(puVar1 + 1) = param_3;
  *(undefined4 *)((longlong)puVar1 + 0x14) = param_4;
  FUN_140100200(puVar1,param_2);
  *param_1 = puVar1;
  return param_1;
}


/* [VA: 0x1400eee70 | MOBILeditForensic.exe.c:78423] */
void FUN_1400eee70(undefined8 *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)*param_1;
  *(undefined4 *)((longlong)puVar1 + 0x14) = 500;
  if (*(char *)(puVar1 + 0x11) != '\0') {
    FUN_1400fff30(puVar1);
  }
  puVar1 = (undefined8 *)*param_1;
  *(undefined4 *)(puVar1 + 3) = 500;
  if (*(char *)(puVar1 + 0x11) != '\0') {
    FUN_1400fff30(puVar1);
    return;
  }
  return;
}


/* [VA: 0x1400eef10 | MOBILeditForensic.exe.c:78444] */
ulonglong FUN_1400eef10(undefined8 *param_1,LPCVOID param_2,ulonglong param_3,int param_4)

{
  undefined4 uVar1;
  undefined8 *puVar2;
  ulonglong uVar3;
  
  puVar2 = (undefined8 *)*param_1;
  if (param_4 == 0) {
    uVar3 = FUN_140100c90(puVar2,param_2,param_3);
    return uVar3;
  }
  uVar1 = *(undefined4 *)(puVar2 + 3);
  *(int *)(puVar2 + 3) = param_4;
  if (*(char *)(puVar2 + 0x11) != '\0') {
    FUN_1400fff30(puVar2);
  }
  uVar3 = FUN_140100c90(puVar2,param_2,param_3);
  *(undefined4 *)(puVar2 + 3) = uVar1;
  if (*(char *)(puVar2 + 0x11) != '\0') {
    FUN_1400fff30(puVar2);
  }
  return uVar3;
}


/* [VA: 0x1400eefa0 | MOBILeditForensic.exe.c:78471] */
void FUN_1400eefa0(undefined8 *param_1)

{
  undefined4 uVar1;
  undefined8 *puVar2;
  BOOL BVar3;
  DWORD DVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *this;
  undefined8 *local_res8;
  undefined1 local_408 [1024];
  
  puVar2 = (undefined8 *)*param_1;
  if (*(char *)(puVar2 + 0x11) != '\0') {
    uVar1 = *(undefined4 *)((longlong)puVar2 + 0x14);
    *(undefined4 *)((longlong)puVar2 + 0x14) = 1;
    FUN_1400fff30(puVar2);
    FUN_140100aa0(puVar2,local_408,0x400);
    *(undefined4 *)((longlong)puVar2 + 0x14) = uVar1;
    if (*(char *)(puVar2 + 0x11) != '\0') {
      FUN_1400fff30(puVar2);
    }
    BVar3 = PurgeComm((HANDLE)*puVar2,0xf);
    if (BVar3 == 0) {
      DVar4 = GetLastError();
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x54);
      this = QTextStream::operator<<((QTextStream *)*puVar6,"\'PurgeComm\' failed: ");
      QTextStream::operator<<(this,DVar4);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    FUN_140100ef0(puVar2,(LPOVERLAPPED)(puVar2 + 0xd));
    FUN_140100ef0(puVar2,(LPOVERLAPPED)(puVar2 + 9));
  }
  return;
}


/* [VA: 0x1400ef0d0 | MOBILeditForensic.exe.c:78515] */
void FUN_1400ef0d0(undefined8 *param_1)

{
  undefined8 *puVar1;
  BOOL BVar2;
  DWORD DVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *this;
  undefined8 *local_res8;
  
  puVar1 = (undefined8 *)*param_1;
  if (puVar1 != (undefined8 *)0x0) {
    if ((HANDLE)*puVar1 != (HANDLE)0x0) {
      BVar2 = SetCommTimeouts((HANDLE)*puVar1,(LPCOMMTIMEOUTS)(puVar1 + 6));
      if (BVar2 == 0) {
        DVar3 = GetLastError();
        lVar4 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar4,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                               ,0x11d);
        this = QTextStream::operator<<((QTextStream *)*puVar5,"\'SetCommTimeouts\' failed: ");
        QTextStream::operator<<(this,DVar3);
        if (local_res8 != (undefined8 *)0x0) {
          (**(code **)*local_res8)(local_res8,1);
        }
      }
      if (puVar1[0xc] != 0) {
        FUN_140100ef0(puVar1,(LPOVERLAPPED)(puVar1 + 9));
        CloseHandle((HANDLE)puVar1[0xc]);
        puVar1[0xc] = 0;
      }
      if (puVar1[0x10] != 0) {
        FUN_140100ef0(puVar1,(LPOVERLAPPED)(puVar1 + 0xd));
        CloseHandle((HANDLE)puVar1[0x10]);
        puVar1[0x10] = 0;
      }
      CloseHandle((HANDLE)*puVar1);
      *puVar1 = 0;
    }
    *(undefined1 *)(puVar1 + 0x11) = 0;
    thunk_FUN_140e3676c(puVar1);
  }
  return;
}


/* [VA: 0x1400ef1f0 | MOBILeditForensic.exe.c:78563] */
void FUN_1400ef1f0(undefined8 *param_1,undefined8 *param_2)

{
  BOOL BVar1;
  DWORD DVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *this;
  undefined8 *local_res8;
  
  if (param_2 != (undefined8 *)0x0) {
    local_res8 = param_1;
    if ((HANDLE)*param_2 != (HANDLE)0x0) {
      BVar1 = SetCommTimeouts((HANDLE)*param_2,(LPCOMMTIMEOUTS)(param_2 + 6));
      if (BVar1 == 0) {
        DVar2 = GetLastError();
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                               ,0x11d);
        this = QTextStream::operator<<((QTextStream *)*puVar4,"\'SetCommTimeouts\' failed: ");
        QTextStream::operator<<(this,DVar2);
        if (local_res8 != (undefined8 *)0x0) {
          (**(code **)*local_res8)(local_res8,1);
        }
      }
      if (param_2[0xc] != 0) {
        FUN_140100ef0(param_2,(LPOVERLAPPED)(param_2 + 9));
        CloseHandle((HANDLE)param_2[0xc]);
        param_2[0xc] = 0;
      }
      if (param_2[0x10] != 0) {
        FUN_140100ef0(param_2,(LPOVERLAPPED)(param_2 + 0xd));
        CloseHandle((HANDLE)param_2[0x10]);
        param_2[0x10] = 0;
      }
      CloseHandle((HANDLE)*param_2);
      *param_2 = 0;
    }
    *(undefined1 *)(param_2 + 0x11) = 0;
    thunk_FUN_140e3676c(param_2);
  }
  return;
}


/* [VA: 0x1400ef300 | MOBILeditForensic.exe.c:78610] */
undefined8 * FUN_1400ef300(undefined8 *param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *this;
  undefined8 *local_res8;
  
  if ((HANDLE)*param_1 != (HANDLE)0x0) {
    BVar1 = SetCommTimeouts((HANDLE)*param_1,(LPCOMMTIMEOUTS)(param_1 + 6));
    if (BVar1 == 0) {
      DVar2 = GetLastError();
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x11d);
      this = QTextStream::operator<<((QTextStream *)*puVar4,"\'SetCommTimeouts\' failed: ");
      QTextStream::operator<<(this,DVar2);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    if (param_1[0xc] != 0) {
      FUN_140100ef0(param_1,(LPOVERLAPPED)(param_1 + 9));
      CloseHandle((HANDLE)param_1[0xc]);
      param_1[0xc] = 0;
    }
    if (param_1[0x10] != 0) {
      FUN_140100ef0(param_1,(LPOVERLAPPED)(param_1 + 0xd));
      CloseHandle((HANDLE)param_1[0x10]);
      param_1[0x10] = 0;
    }
    CloseHandle((HANDLE)*param_1);
    *param_1 = 0;
  }
  *(undefined1 *)(param_1 + 0x11) = 0;
  thunk_FUN_140e3676c(param_1);
  return param_1;
}


/* [VA: 0x1400ef400 | MOBILeditForensic.exe.c:78654] */
undefined8 * FUN_1400ef400(undefined8 *param_1,undefined8 *param_2)

{
  void *pvVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_140e361a4(0x90);
  pvVar1 = (void *)*param_2;
  *puVar2 = 0;
  *(undefined4 *)(puVar2 + 1) = 0x1c200;
  *(undefined4 *)((longlong)puVar2 + 0xc) = 8;
  *(undefined2 *)(puVar2 + 2) = 0;
  *(undefined4 *)((longlong)puVar2 + 0x14) = 1000;
  puVar2[3] = 1000;
  puVar2[4] = 0;
  *(undefined2 *)(puVar2 + 5) = 0x101;
  puVar2[6] = 0;
  puVar2[7] = 0;
  *(undefined4 *)(puVar2 + 8) = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  puVar2[0x10] = 0;
  *(undefined1 *)(puVar2 + 0x11) = 0;
  *(undefined4 *)(puVar2 + 1) = 0x1c200;
  *(undefined4 *)((longlong)puVar2 + 0x14) = 1000;
  FUN_140100200(puVar2,pvVar1);
  *param_1 = puVar2;
  return param_1;
}


/* [VA: 0x1400ef4c0 | MOBILeditForensic.exe.c:78691] */
undefined8 *
FUN_1400ef4c0(undefined8 *param_1,undefined8 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  void *pvVar3;
  undefined8 *puVar4;
  
  puVar4 = (undefined8 *)FUN_140e361a4(0x90);
  uVar1 = *param_4;
  uVar2 = *param_3;
  pvVar3 = (void *)*param_2;
  *puVar4 = 0;
  *(undefined4 *)(puVar4 + 1) = 0x1c200;
  *(undefined4 *)((longlong)puVar4 + 0xc) = 8;
  *(undefined2 *)(puVar4 + 2) = 0;
  *(undefined4 *)((longlong)puVar4 + 0x14) = 1000;
  puVar4[3] = 1000;
  puVar4[4] = 0;
  *(undefined2 *)(puVar4 + 5) = 0x101;
  puVar4[6] = 0;
  puVar4[7] = 0;
  *(undefined4 *)(puVar4 + 8) = 0;
  puVar4[9] = 0;
  puVar4[10] = 0;
  puVar4[0xb] = 0;
  puVar4[0xc] = 0;
  puVar4[0xd] = 0;
  puVar4[0xe] = 0;
  puVar4[0xf] = 0;
  puVar4[0x10] = 0;
  *(undefined1 *)(puVar4 + 0x11) = 0;
  *(undefined4 *)(puVar4 + 1) = uVar2;
  *(undefined4 *)((longlong)puVar4 + 0x14) = uVar1;
  FUN_140100200(puVar4,pvVar3);
  *param_1 = puVar4;
  return param_1;
}


/* [VA: 0x1400ef620 | MOBILeditForensic.exe.c:78733] */
undefined8 * FUN_1400ef620(undefined8 *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  *param_1 = sahara::CSahara::vftable;
  pvVar1 = (void *)param_1[0x49];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0x4b] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    param_1[0x49] = 0;
    param_1[0x4a] = 0;
    param_1[0x4b] = 0;
  }
  param_1[1] = 0;
  *param_1 = protocol::CProtocol::vftable;
  FUN_1400f49f0((longlong)(param_1 + 2));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1400ef6e0 | MOBILeditForensic.exe.c:78765] */
void FUN_1400ef6e0(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = *(void **)(param_1 + 0x10);
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(*(longlong *)(param_1 + 0x20) - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
  }
  return;
}


/* [VA: 0x1400ef740 | MOBILeditForensic.exe.c:78790] */
void FUN_1400ef740(undefined8 *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  *param_1 = sahara::CSahara::vftable;
  pvVar1 = (void *)param_1[0x49];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0x4b] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    param_1[0x49] = 0;
    param_1[0x4a] = 0;
    param_1[0x4b] = 0;
  }
  param_1[1] = 0;
  *param_1 = protocol::CProtocol::vftable;
  FUN_1400f49f0((longlong)(param_1 + 2));
  return;
}


/* [VA: 0x1400ef7e0 | MOBILeditForensic.exe.c:78819] */
ulonglong FUN_1400ef7e0(longlong param_1)

{
  void *pvVar1;
  undefined4 uVar2;
  int iVar3;
  QTextStream *pQVar4;
  undefined4 extraout_var;
  longlong lVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  undefined4 *_Dst;
  ulonglong uVar8;
  undefined8 *_Dst_00;
  undefined8 *puVar9;
  undefined4 *puVar10;
  ulonglong uVar11;
  undefined4 *puVar12;
  void *pvVar13;
  int *piVar14;
  undefined4 *puVar15;
  undefined8 *local_res10;
  undefined8 *local_res18;
  undefined4 *local_res20;
  void *local_f8;
  void *pvStack_f0;
  void *local_e8;
  undefined4 *local_e0;
  undefined4 *local_d8;
  undefined4 *local_d0;
  ulonglong uStack_c8;
  int local_c0 [8];
  undefined4 *local_a0;
  undefined4 *local_98;
  undefined4 *local_90;
  undefined8 *local_88;
  undefined8 *local_80;
  undefined8 *local_78;
  undefined1 local_70;
  undefined7 uStack_6f;
  undefined8 local_60;
  ulonglong uStack_58;
  
  pQVar4 = (QTextStream *)FUN_1400f06d0(param_1,'\x01',3);
  if ((char)pQVar4 == '\0') goto LAB_1400efa00;
  local_c0[0] = 0;
  local_c0[1] = 0;
  local_c0[2] = 0;
  local_c0[3] = 0;
  uVar2 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),local_c0,0x10);
  uVar8 = CONCAT44(extraout_var,uVar2);
  lVar5 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar5,&local_res10,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x18);
  pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"Packet read:\n");
  plVar7 = FUN_14036e150((longlong *)&local_e0,(longlong)local_c0,uVar8);
  if (0xf < (ulonglong)plVar7[3]) {
    plVar7 = (longlong *)*plVar7;
  }
  QTextStream::operator<<(pQVar4,(char *)plVar7);
  if (0xf < uStack_c8) {
    puVar12 = local_e0;
    if ((0xfff < uStack_c8 + 1) &&
       (puVar12 = *(undefined4 **)(local_e0 + -2),
       0x1f < (ulonglong)((longlong)local_e0 + (-8 - (longlong)puVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(puVar12);
  }
  local_d0 = (undefined4 *)0x0;
  uStack_c8 = 0xf;
  local_e0 = (undefined4 *)((ulonglong)local_e0 & 0xffffffffffffff00);
  if (local_res10 != (undefined8 *)0x0) {
    (**(code **)*local_res10)();
  }
  if (uVar8 == 0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res10,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x18c);
    QTextStream::operator<<((QTextStream *)*puVar6,"No data to validate");
LAB_1400ef947:
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
  }
  else if (local_c0[0] == 4) {
    if ((uVar8 == 0x10) && (local_c0[3] != 0)) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x195);
      pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"Error response: ");
      QTextStream::operator<<(pQVar4,local_c0[3]);
      goto LAB_1400ef947;
    }
  }
  else if (local_c0[0] == 0xb) {
    _Dst = (undefined4 *)FUN_140e361a4(0x100);
    puVar12 = _Dst + 0x40;
    local_res20 = puVar12;
    local_a0 = _Dst;
    local_90 = puVar12;
    memset(_Dst,0,0x100);
    local_98 = puVar12;
    uVar8 = FUN_1400f11f0(param_1,1,_Dst,0x40);
    uVar8 = uVar8 >> 2;
    if (uVar8 < 0x40) {
      local_98 = _Dst + uVar8;
      puVar12 = local_98;
    }
    else if (0x40 < uVar8) {
      FUN_1400f35e0((longlong *)&local_a0,uVar8);
      local_res20 = local_90;
      puVar12 = local_98;
      _Dst = local_a0;
    }
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res10,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x21);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"Serial: ");
    plVar7 = FUN_14036e150((longlong *)&local_e0,(longlong)_Dst,
                           (longlong)puVar12 - (longlong)_Dst & 0xfffffffffffffffc);
    if (0xf < (ulonglong)plVar7[3]) {
      plVar7 = (longlong *)*plVar7;
    }
    QTextStream::operator<<(pQVar4,(char *)plVar7);
    if (0xf < uStack_c8) {
      puVar10 = local_e0;
      if ((0xfff < uStack_c8 + 1) &&
         (puVar10 = *(undefined4 **)(local_e0 + -2),
         0x1f < (ulonglong)((longlong)local_e0 + (-8 - (longlong)puVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(puVar10);
    }
    local_d0 = (undefined4 *)0x0;
    uStack_c8 = 0xf;
    local_e0 = (undefined4 *)((ulonglong)local_e0 & 0xffffffffffffff00);
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)();
    }
    if (_Dst != puVar12) {
      *(undefined4 *)(param_1 + 0x238) = *_Dst;
    }
    _Dst_00 = (undefined8 *)FUN_140e361a4(0x100);
    puVar6 = _Dst_00 + 0x20;
    local_res18 = puVar6;
    local_88 = _Dst_00;
    local_78 = puVar6;
    memset(_Dst_00,0,0x100);
    local_80 = puVar6;
    uVar8 = FUN_1400f11f0(param_1,2,_Dst_00,0x20);
    uVar8 = uVar8 >> 3;
    if (uVar8 < 0x20) {
      local_80 = _Dst_00 + uVar8;
      puVar6 = local_80;
    }
    else if (0x20 < uVar8) {
      FUN_1400f3430((longlong *)&local_88,uVar8);
      local_res18 = local_78;
      puVar6 = local_80;
      _Dst_00 = local_88;
    }
    lVar5 = FUN_1400e1f80();
    puVar9 = FUN_140565240(lVar5,&local_res10,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x29);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar9,"MSM: ");
    uVar8 = (longlong)puVar6 - (longlong)_Dst_00 >> 3;
    plVar7 = FUN_14036e150((longlong *)&local_e0,(longlong)_Dst_00,uVar8 * 8);
    if (0xf < (ulonglong)plVar7[3]) {
      plVar7 = (longlong *)*plVar7;
    }
    QTextStream::operator<<(pQVar4,(char *)plVar7);
    if (0xf < uStack_c8) {
      puVar12 = local_e0;
      if ((0xfff < uStack_c8 + 1) &&
         (puVar12 = *(undefined4 **)(local_e0 + -2),
         0x1f < (ulonglong)((longlong)local_e0 + (-8 - (longlong)puVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(puVar12);
    }
    local_d0 = (undefined4 *)0x0;
    uStack_c8 = 0xf;
    local_e0 = (undefined4 *)((ulonglong)local_e0 & 0xffffffffffffff00);
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)();
    }
    if (1 < uVar8) {
      *(undefined8 *)(param_1 + 0x240) = *_Dst_00;
    }
    local_f8 = (void *)0x0;
    pvStack_f0 = (void *)0x0;
    local_e8 = (void *)0x0;
    local_f8 = (void *)FUN_140e361a4(0x100);
    pvVar13 = (void *)((longlong)local_f8 + 0x100);
    local_e8 = pvVar13;
    memset(local_f8,0,0x100);
    pvStack_f0 = pvVar13;
    uVar8 = FUN_1400f11f0(param_1,3,local_f8,(longlong)pvVar13 - (longlong)local_f8);
    uVar11 = (longlong)pvStack_f0 - (longlong)local_f8;
    if (uVar8 < uVar11) {
      pvStack_f0 = (void *)((longlong)local_f8 + uVar8);
    }
    else if (uVar11 < uVar8) {
      if ((ulonglong)((longlong)local_e8 - (longlong)local_f8) < uVar8) {
        FUN_1400edd60((longlong *)&local_f8,uVar8);
      }
      else {
        pvVar13 = (void *)((uVar8 - uVar11) + (longlong)pvStack_f0);
        memset(pvStack_f0,0,uVar8 - uVar11);
        pvStack_f0 = pvVar13;
      }
    }
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res10,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x31);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"OEM PK Hash: ");
    plVar7 = FUN_14036ded0((longlong *)&local_e0,(longlong *)&local_f8);
    if (0xf < (ulonglong)plVar7[3]) {
      plVar7 = (longlong *)*plVar7;
    }
    QTextStream::operator<<(pQVar4,(char *)plVar7);
    if (0xf < uStack_c8) {
      puVar12 = local_e0;
      if ((0xfff < uStack_c8 + 1) &&
         (puVar12 = *(undefined4 **)(local_e0 + -2),
         0x1f < (ulonglong)((longlong)local_e0 + (-8 - (longlong)puVar12)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(puVar12);
    }
    local_d0 = (undefined4 *)0x0;
    uStack_c8 = 0xf;
    local_e0 = (undefined4 *)((ulonglong)local_e0 & 0xffffffffffffff00);
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
    pvVar13 = local_f8;
    iVar3 = 0x30;
    local_c0[4] = 0x30;
    local_c0[5] = 0x20;
    local_c0[6] = 0x14;
    piVar14 = local_c0 + 4;
    do {
      if ((ulonglong)(longlong)(iVar3 * 2) <= uVar8) {
        uVar11 = (ulonglong)iVar3;
        iVar3 = memcmp(pvVar13,(void *)((longlong)pvVar13 + uVar11),uVar11);
        if (iVar3 == 0) {
          uVar8 = (longlong)pvStack_f0 - (longlong)pvVar13;
          pvVar1 = (void *)((longlong)pvVar13 + uVar11);
          if ((uVar8 <= uVar11) && (pvVar1 = pvStack_f0, uVar8 < uVar11)) {
            if ((ulonglong)((longlong)local_e8 - (longlong)pvVar13) < uVar11) {
              FUN_1400edd60((longlong *)&local_f8,uVar11);
              pvVar1 = pvStack_f0;
            }
            else {
              pvVar1 = (void *)((uVar11 - uVar8) + (longlong)pvStack_f0);
              memset(pvStack_f0,0,uVar11 - uVar8);
            }
          }
LAB_1400efef7:
          pvStack_f0 = pvVar1;
          FUN_1400e1e10((ulonglong *)(param_1 + 0x248),(ulonglong *)&local_f8);
          puVar10 = (undefined4 *)FUN_140e361a4(0x100);
          puVar12 = puVar10 + 0x40;
          local_e0 = puVar10;
          local_d0 = puVar12;
          memset(puVar10,0,0x100);
          local_d8 = puVar12;
          uVar8 = FUN_1400f11f0(param_1,7,puVar10,0x40);
          uVar8 = uVar8 >> 2;
          if (uVar8 < 0x40) {
            local_d8 = puVar10 + uVar8;
            puVar15 = local_d8;
          }
          else {
            puVar15 = puVar12;
            if (0x40 < uVar8) {
              FUN_1400f35e0((longlong *)&local_e0,uVar8);
              puVar10 = local_e0;
              puVar12 = local_d0;
              puVar15 = local_d8;
            }
          }
          lVar5 = FUN_1400e1f80();
          puVar6 = FUN_140565240(lVar5,&local_res10,4,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                 ,0x3d);
          pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"SBL Version: ");
          plVar7 = FUN_14036e150((longlong *)&local_70,(longlong)puVar10,
                                 (longlong)puVar15 - (longlong)puVar10 & 0xfffffffffffffffc);
          if (0xf < (ulonglong)plVar7[3]) {
            plVar7 = (longlong *)*plVar7;
          }
          QTextStream::operator<<(pQVar4,(char *)plVar7);
          uVar8 = uStack_58;
          if (0xf < uStack_58) {
            uVar8 = uStack_58 + 1;
            pvVar1 = (void *)CONCAT71(uStack_6f,local_70);
            pvVar13 = pvVar1;
            if (0xfff < uVar8) {
              uVar8 = uStack_58 + 0x28;
              pvVar13 = *(void **)((longlong)pvVar1 + -8);
              if (0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar13))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
            }
            thunk_FUN_140e3676c(pvVar13);
          }
          local_60 = 0;
          uStack_58 = 0xf;
          local_70 = 0;
          if (local_res10 != (undefined8 *)0x0) {
            uVar8 = 1;
            (**(code **)*local_res10)();
          }
          if (puVar10 != puVar15) {
            *(undefined4 *)(param_1 + 0x260) = *puVar10;
          }
          uVar8 = FUN_1400f0ba0(param_1,uVar8,'\x01');
          if (puVar10 != (undefined4 *)0x0) {
            puVar15 = puVar10;
            if ((0xfff < (ulonglong)(((longlong)puVar12 - (longlong)puVar10 >> 2) * 4)) &&
               (puVar15 = *(undefined4 **)(puVar10 + -2),
               0x1f < (ulonglong)((longlong)puVar10 + (-8 - (longlong)puVar15)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(puVar15);
          }
          if (local_f8 != (void *)0x0) {
            pvVar13 = local_f8;
            if ((0xfff < (ulonglong)((longlong)local_e8 - (longlong)local_f8)) &&
               (pvVar13 = *(void **)((longlong)local_f8 + -8),
               0x1f < (ulonglong)((longlong)local_f8 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar13);
            local_f8 = (void *)0x0;
            pvStack_f0 = (void *)0x0;
            local_e8 = (void *)0x0;
          }
          if (_Dst_00 != (undefined8 *)0x0) {
            puVar6 = _Dst_00;
            if ((0xfff < (ulonglong)(((longlong)local_res18 - (longlong)_Dst_00 >> 3) * 8)) &&
               (puVar6 = (undefined8 *)_Dst_00[-1],
               0x1f < (ulonglong)((longlong)_Dst_00 + (-8 - (longlong)puVar6)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(puVar6);
          }
          if (_Dst != (undefined4 *)0x0) {
            puVar12 = _Dst;
            if ((0xfff < ((longlong)local_res20 - (longlong)_Dst & 0xfffffffffffffffcU)) &&
               (puVar12 = *(undefined4 **)(_Dst + -2),
               0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)puVar12)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(puVar12);
          }
          return uVar8 & 0xff;
        }
      }
      piVar14 = piVar14 + 1;
      pvVar1 = pvStack_f0;
      if (piVar14 == local_c0 + 7) goto LAB_1400efef7;
      iVar3 = *piVar14;
    } while( true );
  }
  lVar5 = FUN_1400e1f80();
  puVar6 = FUN_140565240(lVar5,&local_res10,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x1a);
  pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"Unexpected response for command mode.");
  if (local_res10 != (undefined8 *)0x0) {
    pQVar4 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
  }
LAB_1400efa00:
  return (ulonglong)pQVar4 & 0xffffffffffffff00;
}


/* [VA: 0x1400f01a0 | MOBILeditForensic.exe.c:79216] */
ulonglong FUN_1400f01a0(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  undefined8 *local_res10 [3];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res10,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x4a);
  pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Not available.");
  if (local_res10[0] != (undefined8 *)0x0) {
    pQVar3 = (QTextStream *)(**(code **)*local_res10[0])(local_res10[0],1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}


/* [VA: 0x1400f0200 | MOBILeditForensic.exe.c:79237] */
ulonglong FUN_1400f0200(longlong param_1,undefined8 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  undefined8 *local_res10 [3];
  
  if ((longlong *)*param_2 != (longlong *)0x0) {
    lVar1 = FUN_14036b2f0((longlong *)*param_2);
    if (lVar1 != 0) {
      uVar2 = FUN_1400f18c0(param_1,param_2);
      return uVar2;
    }
  }
  lVar1 = FUN_1400e1f80();
  puVar3 = FUN_140565240(lVar1,local_res10,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x51);
  pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"No valid programmer provided.");
  if (local_res10[0] != (undefined8 *)0x0) {
    pQVar4 = (QTextStream *)(**(code **)*local_res10[0])(local_res10[0],1);
  }
  return (ulonglong)pQVar4 & 0xffffffffffffff00;
}


/* [VA: 0x1400f02a0 | MOBILeditForensic.exe.c:79266] */
ulonglong FUN_1400f02a0(longlong param_1)

{
  void *pvVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  longlong *plVar6;
  ulonglong uVar7;
  undefined4 extraout_var;
  void *pvVar8;
  undefined8 local_res10;
  undefined8 *local_res18;
  int local_38 [4];
  undefined1 local_28;
  undefined7 uStack_27;
  undefined8 local_18;
  ulonglong uStack_10;
  
  local_res10 = 0x800000007;
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,&local_res18,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x5d);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet write:\n");
  plVar6 = FUN_14036e150((longlong *)&local_28,(longlong)&local_res10,8);
  if (0xf < (ulonglong)plVar6[3]) {
    plVar6 = (longlong *)*plVar6;
  }
  QTextStream::operator<<(pQVar5,(char *)plVar6);
  if (0xf < uStack_10) {
    pvVar1 = (void *)CONCAT71(uStack_27,local_28);
    pvVar8 = pvVar1;
    if ((0xfff < uStack_10 + 1) &&
       (pvVar8 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_18 = 0;
  uStack_10 = 0xf;
  local_28 = 0;
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  uVar7 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),&local_res10,8);
  if (uVar7 != 8) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x60);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Failed to write reset request.");
    goto LAB_1400f05b7;
  }
  local_38[0] = 0;
  local_38[1] = 0;
  local_38[2] = 0;
  uVar2 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),local_38,0xc);
  uVar7 = CONCAT44(extraout_var,uVar2);
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,&local_res18,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x66);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet read:\n");
  plVar6 = FUN_14036e150((longlong *)&local_28,(longlong)local_38,uVar7);
  if (0xf < (ulonglong)plVar6[3]) {
    plVar6 = (longlong *)*plVar6;
  }
  QTextStream::operator<<(pQVar5,(char *)plVar6);
  if (0xf < uStack_10) {
    pvVar1 = (void *)CONCAT71(uStack_27,local_28);
    pvVar8 = pvVar1;
    if ((0xfff < uStack_10 + 1) &&
       (pvVar8 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_18 = 0;
  uStack_10 = 0xf;
  local_28 = 0;
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  if (uVar7 == 0) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x18c);
    QTextStream::operator<<((QTextStream *)*puVar4,"No data to validate");
LAB_1400f050b:
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
  }
  else if (local_38[0] == 4) {
    if ((uVar7 == 0x10) && (local_38[3] != 0)) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x195);
      pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Error response: ");
      QTextStream::operator<<(pQVar5,local_38[3]);
      goto LAB_1400f050b;
    }
  }
  else if (local_38[0] == 8) {
    return 1;
  }
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,&local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x68);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Invalid reset request response");
LAB_1400f05b7:
  if (local_res18 != (undefined8 *)0x0) {
    pQVar5 = (QTextStream *)(**(code **)*local_res18)(local_res18,1);
  }
  return (ulonglong)pQVar5 & 0xffffffffffffff00;
}


/* [VA: 0x1400f0610 | MOBILeditForensic.exe.c:79394] */
undefined8 FUN_1400f0610(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *local_res10 [3];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res10,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x76);
  QTextStream::operator<<((QTextStream *)*puVar2,"Not available.");
  if (local_res10[0] != (undefined8 *)0x0) {
    (**(code **)*local_res10[0])(local_res10[0],1);
  }
  return 0;
}


/* [VA: 0x1400f0670 | MOBILeditForensic.exe.c:79414] */
undefined8 FUN_1400f0670(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *local_18 [3];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x7d);
  QTextStream::operator<<((QTextStream *)*puVar2,"Not available.");
  if (local_18[0] != (undefined8 *)0x0) {
    (**(code **)*local_18[0])(local_18[0],1);
  }
  return 0;
}


/* [VA: 0x1400f06d0 | MOBILeditForensic.exe.c:79434] */
ulonglong FUN_1400f06d0(longlong param_1,char param_2,uint param_3)

{
  undefined4 uVar1;
  void *pvVar2;
  undefined4 uVar3;
  undefined4 extraout_var;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  longlong *plVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  void *pvVar10;
  undefined8 *local_res20;
  undefined1 local_98;
  undefined7 uStack_97;
  undefined8 local_88;
  ulonglong uStack_80;
  int local_78 [17];
  ulonglong local_34;
  undefined8 uStack_2c;
  undefined8 local_24;
  undefined4 local_1c;
  
  if (param_2 == '\0') {
    FUN_1400eefa0(*(undefined8 **)(param_1 + 8));
  }
  else {
    local_78[0] = 0;
    local_78[1] = 0;
    local_78[2] = 0;
    local_78[3] = 0;
    local_78[4] = 0;
    local_78[5] = 0;
    local_78[6] = 0;
    local_78[7] = 0;
    local_78[8] = 0;
    local_78[9] = 0;
    local_78[10] = 0;
    local_78[0xb] = 0;
    puVar5 = (undefined8 *)**(undefined8 **)(param_1 + 8);
    uVar1 = *(undefined4 *)((longlong)puVar5 + 0x14);
    *(undefined4 *)((longlong)puVar5 + 0x14) = 10;
    if (*(char *)(puVar5 + 0x11) != '\0') {
      FUN_1400fff30(puVar5);
    }
    uVar3 = FUN_140100aa0(puVar5,local_78,0x30);
    uVar8 = CONCAT44(extraout_var,uVar3);
    *(undefined4 *)((longlong)puVar5 + 0x14) = uVar1;
    if (*(char *)(puVar5 + 0x11) != '\0') {
      FUN_1400fff30(puVar5);
    }
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res20,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x87);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Packet read:\n");
    plVar7 = FUN_14036e150((longlong *)&local_98,(longlong)local_78,uVar8);
    if (0xf < (ulonglong)plVar7[3]) {
      plVar7 = (longlong *)*plVar7;
    }
    QTextStream::operator<<(pQVar6,(char *)plVar7);
    if (0xf < uStack_80) {
      pvVar2 = (void *)CONCAT71(uStack_97,local_98);
      pvVar10 = pvVar2;
      if ((0xfff < uStack_80 + 1) &&
         (pvVar10 = *(void **)((longlong)pvVar2 + -8),
         0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar10);
    }
    local_88 = 0;
    uStack_80 = 0xf;
    local_98 = 0;
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    if (uVar8 == 0) {
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res20,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x18c);
      QTextStream::operator<<((QTextStream *)*puVar5,"No data to validate");
LAB_1400f0864:
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)(local_res20,1);
      }
    }
    else if (local_78[0] == 4) {
      if ((uVar8 == 0x10) && (local_78[3] != 0)) {
        lVar4 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar4,&local_res20,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x195);
        pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Error response: ");
        QTextStream::operator<<(pQVar6,local_78[3]);
        goto LAB_1400f0864;
      }
    }
    else if (local_78[0] == 1) {
      if (local_78[5] != 0) {
        lVar4 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar4,&local_res20,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x92);
        pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Device is not in expected mode: ");
        QTextStream::operator<<(pQVar6,local_78[5]);
        if (local_res20 != (undefined8 *)0x0) {
          (**(code **)*local_res20)(local_res20,1);
        }
      }
      goto LAB_1400f09d8;
    }
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res20,3,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x8a);
    QTextStream::operator<<((QTextStream *)*puVar5,"No valid hello request.");
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
    uVar8 = FUN_1400f0fa0(param_1);
    if ((char)uVar8 == '\0') {
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x8d);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Did not received hello packet.");
      goto LAB_1400f0b5d;
    }
  }
LAB_1400f09d8:
  uStack_2c = 0;
  local_24 = 0;
  local_1c = 0;
  local_78[0xc] = 2;
  local_78[0xd] = 0x30;
  local_78[0xe] = 2;
  local_78[0xf] = 1;
  local_78[0x10] = 0;
  local_34 = (ulonglong)param_3;
  lVar4 = FUN_1400e1f80();
  puVar5 = FUN_140565240(lVar4,&local_res20,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0xa2);
  pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Packet write:\n");
  plVar7 = FUN_14036e150((longlong *)&local_98,(longlong)(local_78 + 0xc),0x30);
  if (0xf < (ulonglong)plVar7[3]) {
    plVar7 = (longlong *)*plVar7;
  }
  QTextStream::operator<<(pQVar6,(char *)plVar7);
  if (0xf < uStack_80) {
    pvVar2 = (void *)CONCAT71(uStack_97,local_98);
    pvVar10 = pvVar2;
    if ((0xfff < uStack_80 + 1) &&
       (pvVar10 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar10)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar10);
  }
  local_88 = 0;
  uStack_80 = 0xf;
  local_98 = 0;
  if (local_res20 != (undefined8 *)0x0) {
    (**(code **)*local_res20)(local_res20,1);
  }
  puVar5 = (undefined8 *)**(undefined8 **)(param_1 + 8);
  uVar1 = *(undefined4 *)(puVar5 + 3);
  *(undefined4 *)(puVar5 + 3) = 2000;
  if (*(char *)(puVar5 + 0x11) != '\0') {
    FUN_1400fff30(puVar5);
  }
  uVar9 = FUN_140100c90(puVar5,local_78 + 0xc,0x30);
  *(undefined4 *)(puVar5 + 3) = uVar1;
  uVar8 = uVar9;
  if (*(char *)(puVar5 + 0x11) != '\0') {
    uVar8 = FUN_1400fff30(puVar5);
  }
  if (uVar9 == 0x30) {
    return CONCAT71((int7)(uVar8 >> 8),1);
  }
  lVar4 = FUN_1400e1f80();
  puVar5 = FUN_140565240(lVar4,&local_res20,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0xa5);
  pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Failed to write hello response.");
LAB_1400f0b5d:
  if (local_res20 != (undefined8 *)0x0) {
    pQVar6 = (QTextStream *)(**(code **)*local_res20)(local_res20,1);
  }
  return (ulonglong)pQVar6 & 0xffffffffffffff00;
}


/* [VA: 0x1400f0ba0 | MOBILeditForensic.exe.c:79634] */
ulonglong FUN_1400f0ba0(longlong param_1,undefined8 param_2,char param_3)

{
  void *pvVar1;
  uint uVar2;
  undefined4 uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  longlong *plVar7;
  ulonglong uVar8;
  undefined4 extraout_var;
  int *piVar9;
  undefined8 uVar10;
  void *pvVar11;
  undefined8 *local_res20;
  undefined4 local_158;
  undefined8 local_154;
  uint local_148;
  undefined4 uStack_144;
  undefined4 uStack_140;
  uint uStack_13c;
  undefined4 uStack_138;
  undefined4 uStack_134;
  ulonglong uStack_130;
  int local_118 [64];
  
  local_158 = 0xc;
  local_154 = 0xc;
  lVar4 = FUN_1400e1f80();
  puVar5 = FUN_140565240(lVar4,&local_res20,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0xb4);
  pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Packet write:\n");
  plVar7 = FUN_14036e150((longlong *)&local_148,(longlong)&local_158,0xc);
  if (0xf < (ulonglong)plVar7[3]) {
    plVar7 = (longlong *)*plVar7;
  }
  QTextStream::operator<<(pQVar6,(char *)plVar7);
  if (0xf < uStack_130) {
    pvVar1 = (void *)CONCAT44(uStack_144,local_148);
    pvVar11 = pvVar1;
    if ((0xfff < uStack_130 + 1) &&
       (pvVar11 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar11);
  }
  uStack_138 = 0;
  uStack_134 = 0;
  uStack_130 = 0xf;
  local_148 = local_148 & 0xffffff00;
  if (local_res20 != (undefined8 *)0x0) {
    (**(code **)*local_res20)(local_res20,1);
  }
  uVar8 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),&local_158,0xc);
  if (uVar8 == 0xc) {
    uVar3 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),local_118,0x100);
    uVar8 = CONCAT44(extraout_var,uVar3);
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res20,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0xbe);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Packet read:\n");
    plVar7 = FUN_14036e150((longlong *)&local_148,(longlong)local_118,uVar8);
    if (0xf < (ulonglong)plVar7[3]) {
      plVar7 = (longlong *)*plVar7;
    }
    pQVar6 = QTextStream::operator<<(pQVar6,(char *)plVar7);
    if (0xf < uStack_130) {
      pvVar1 = (void *)CONCAT44(uStack_144,local_148);
      pvVar11 = pvVar1;
      if ((0xfff < uStack_130 + 1) &&
         (pvVar11 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar11)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      pQVar6 = (QTextStream *)thunk_FUN_140e3676c(pvVar11);
    }
    uStack_138 = 0;
    uStack_134 = 0;
    uStack_130 = 0xf;
    local_148 = local_148 & 0xffffff00;
    if (local_res20 != (undefined8 *)0x0) {
      pQVar6 = (QTextStream *)(**(code **)*local_res20)();
    }
    if (uVar8 != 0) {
      if (param_3 != '\0') {
        local_148 = 0;
        uStack_144 = 0;
        uStack_140 = 0;
        uStack_13c = 0;
        uStack_138 = 0;
        if (uVar8 < 0x31) {
          memcpy(&local_148,local_118,uVar8);
        }
        else {
          local_148 = 0;
          uStack_144 = 0;
          uStack_140 = 0;
          uStack_13c = 0;
          piVar9 = _errno();
          *piVar9 = 0x22;
          _invalid_parameter_noinfo();
        }
        uVar2 = uStack_13c;
        if (local_148 == 4) {
          if ((uVar8 == 0x10) && (uStack_13c != 0)) {
            lVar4 = FUN_1400e1f80();
            puVar5 = FUN_140565240(lVar4,&local_res20,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                   ,0x195);
            pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Error response: ");
            QTextStream::operator<<(pQVar6,uVar2);
            if (local_res20 != (undefined8 *)0x0) {
              (**(code **)*local_res20)(local_res20,1);
            }
          }
        }
        else if (local_148 == 1) {
          uVar10 = FUN_1400f06d0(param_1,'\0',0);
          return uVar10;
        }
        lVar4 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar4,&local_res20,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0xc5);
        pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Did not received hello packet.");
        goto LAB_1400f0ef4;
      }
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res20,4,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0xcd);
      QTextStream::operator<<((QTextStream *)*puVar5,"Unprocessed packet received.");
      if (local_res20 != (undefined8 *)0x0) {
        (**(code **)*local_res20)();
      }
      pQVar6 = (QTextStream *)FUN_1400f2980(local_res20,0,local_118,uVar8);
    }
    uVar8 = CONCAT71((int7)((ulonglong)pQVar6 >> 8),1);
  }
  else {
    lVar4 = FUN_1400e1f80();
    puVar5 = FUN_140565240(lVar4,&local_res20,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0xb7);
    pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Failed to send packet.");
LAB_1400f0ef4:
    if (local_res20 != (undefined8 *)0x0) {
      pQVar6 = (QTextStream *)(**(code **)*local_res20)(local_res20,1);
    }
    uVar8 = (ulonglong)pQVar6 & 0xffffffffffffff00;
  }
  return uVar8;
}


/* [VA: 0x1400f0fa0 | MOBILeditForensic.exe.c:79796] */
ulonglong FUN_1400f0fa0(longlong param_1)

{
  undefined4 uVar1;
  void *pvVar2;
  undefined4 uVar3;
  QTextStream *pQVar4;
  undefined4 extraout_var;
  longlong lVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  ulonglong uVar8;
  void *pvVar9;
  ulonglong uVar10;
  undefined8 *local_res10;
  int local_38 [4];
  undefined1 local_28;
  undefined7 uStack_27;
  undefined8 local_18;
  ulonglong uStack_10;
  
  pQVar4 = (QTextStream *)FUN_1400f06d0(param_1,'\0',3);
  if ((char)pQVar4 != '\0') {
    local_38[0] = 0;
    local_38[1] = 0;
    local_38[2] = 0;
    local_38[3] = 0;
    puVar6 = (undefined8 *)**(undefined8 **)(param_1 + 8);
    uVar1 = *(undefined4 *)((longlong)puVar6 + 0x14);
    *(undefined4 *)((longlong)puVar6 + 0x14) = 10;
    if (*(char *)(puVar6 + 0x11) != '\0') {
      FUN_1400fff30(puVar6);
    }
    uVar3 = FUN_140100aa0(puVar6,local_38,0x10);
    uVar8 = CONCAT44(extraout_var,uVar3);
    *(undefined4 *)((longlong)puVar6 + 0x14) = uVar1;
    if (*(char *)(puVar6 + 0x11) != '\0') {
      FUN_1400fff30(puVar6);
    }
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res10,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0xdf);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"Packet read:\n");
    plVar7 = FUN_14036e150((longlong *)&local_28,(longlong)local_38,uVar8);
    if (0xf < (ulonglong)plVar7[3]) {
      plVar7 = (longlong *)*plVar7;
    }
    QTextStream::operator<<(pQVar4,(char *)plVar7);
    uVar10 = uStack_10;
    if (0xf < uStack_10) {
      uVar10 = uStack_10 + 1;
      pvVar2 = (void *)CONCAT71(uStack_27,local_28);
      pvVar9 = pvVar2;
      if (0xfff < uVar10) {
        uVar10 = uStack_10 + 0x28;
        pvVar9 = *(void **)((longlong)pvVar2 + -8);
        if (0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar9))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
      }
      thunk_FUN_140e3676c(pvVar9);
    }
    local_18 = 0;
    uStack_10 = 0xf;
    local_28 = 0;
    if (local_res10 != (undefined8 *)0x0) {
      uVar10 = 1;
      (**(code **)*local_res10)();
    }
    if (uVar8 == 0) {
LAB_1400f10fc:
      uVar8 = FUN_1400f0ba0(param_1,uVar10,'\0');
      return uVar8;
    }
    if (local_38[0] == 4) {
      if ((uVar8 == 0x10) && (local_38[3] != 0)) {
        lVar5 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar5,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x195);
        pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"Error response: ");
        QTextStream::operator<<(pQVar4,local_38[3]);
        if (local_res10 != (undefined8 *)0x0) {
          (**(code **)*local_res10)(local_res10,1);
        }
      }
    }
    else if (local_38[0] == 0xb) goto LAB_1400f10fc;
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0xe5);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar6,"Pbl hack failed.");
    if (local_res10 != (undefined8 *)0x0) {
      pQVar4 = (QTextStream *)(**(code **)*local_res10)(local_res10,1);
    }
  }
  return (ulonglong)pQVar4 & 0xffffffffffffff00;
}


/* [VA: 0x1400f11f0 | MOBILeditForensic.exe.c:79900] */
ulonglong FUN_1400f11f0(longlong param_1,uint param_2,void *param_3,ulonglong param_4)

{
  void *pvVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  longlong *plVar6;
  ulonglong uVar7;
  undefined4 extraout_var;
  undefined4 extraout_var_00;
  longlong lVar8;
  void *pvVar9;
  LPVOID _Dst;
  ulonglong _Size;
  undefined8 *local_a8;
  void *local_a0;
  longlong lStack_98;
  longlong local_90;
  ulonglong uStack_88;
  int local_80 [6];
  uint uStack_68;
  undefined4 local_60;
  undefined4 local_5c;
  uint uStack_58;
  undefined1 local_50;
  undefined7 uStack_4f;
  undefined8 local_40;
  ulonglong uStack_38;
  
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,&local_a8,4,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0xef);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Requesting cliend command: ");
  QTextStream::operator<<(pQVar5,param_2);
  if (local_a8 != (undefined8 *)0x0) {
    (**(code **)*local_a8)(local_a8,1);
  }
  local_80[4] = 0xd;
  stack0xffffffffffffff94 = CONCAT44(param_2,0xc);
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,&local_a8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0xf5);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet write:\n");
  plVar6 = FUN_14036e150((longlong *)&local_a0,(longlong)(local_80 + 4),0xc);
  if (0xf < (ulonglong)plVar6[3]) {
    plVar6 = (longlong *)*plVar6;
  }
  QTextStream::operator<<(pQVar5,(char *)plVar6);
  if (0xf < uStack_88) {
    pvVar9 = local_a0;
    if ((0xfff < uStack_88 + 1) &&
       (pvVar9 = *(void **)((longlong)local_a0 + -8),
       0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar9);
  }
  local_90 = 0;
  uStack_88 = 0xf;
  local_a0 = (void *)((ulonglong)local_a0 & 0xffffffffffffff00);
  if (local_a8 != (undefined8 *)0x0) {
    (**(code **)*local_a8)(local_a8,1);
  }
  uVar7 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),local_80 + 4,0xc);
  if (uVar7 == 0xc) {
    local_80[0] = 0;
    local_80[1] = 0;
    local_80[2] = 0;
    local_80[3] = 0;
    uVar2 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),local_80,0x10);
    uVar7 = CONCAT44(extraout_var,uVar2);
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_a8,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0xfe);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet read:\n");
    plVar6 = FUN_14036e150((longlong *)&local_a0,(longlong)local_80,uVar7);
    if (0xf < (ulonglong)plVar6[3]) {
      plVar6 = (longlong *)*plVar6;
    }
    QTextStream::operator<<(pQVar5,(char *)plVar6);
    if (0xf < uStack_88) {
      pvVar9 = local_a0;
      if ((0xfff < uStack_88 + 1) &&
         (pvVar9 = *(void **)((longlong)local_a0 + -8),
         0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar9);
    }
    local_90 = 0;
    uStack_88 = 0xf;
    local_a0 = (void *)((ulonglong)local_a0 & 0xffffffffffffff00);
    if (local_a8 != (undefined8 *)0x0) {
      (**(code **)*local_a8)(local_a8,1);
    }
    if (uVar7 == 0) {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_a8,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x18c);
      QTextStream::operator<<((QTextStream *)*puVar4,"No data to validate");
    }
    else {
      if (local_80[0] != 4) {
        if (local_80[0] != 0xe) {
          return 0;
        }
        if (local_80[3] == 0) {
          lVar3 = FUN_1400e1f80();
          puVar4 = FUN_140565240(lVar3,&local_a8,3,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                 ,0x114);
          QTextStream::operator<<((QTextStream *)*puVar4,"No data?");
        }
        else {
          local_60 = 0xf;
          _local_5c = CONCAT44(param_2,0xc);
          lVar3 = FUN_1400e1f80();
          puVar4 = FUN_140565240(lVar3,&local_a8,5,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                 ,0x106);
          pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet write:\n");
          plVar6 = FUN_14036e150((longlong *)&local_a0,(longlong)&local_60,0xc);
          if (0xf < (ulonglong)plVar6[3]) {
            plVar6 = (longlong *)*plVar6;
          }
          QTextStream::operator<<(pQVar5,(char *)plVar6);
          if (0xf < uStack_88) {
            pvVar9 = local_a0;
            if ((0xfff < uStack_88 + 1) &&
               (pvVar9 = *(void **)((longlong)local_a0 + -8),
               0x1f < (ulonglong)((longlong)local_a0 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
              _invalid_parameter_noinfo_noreturn();
            }
            thunk_FUN_140e3676c(pvVar9);
          }
          local_90 = 0;
          uStack_88 = 0xf;
          local_a0 = (void *)((ulonglong)local_a0 & 0xffffffffffffff00);
          if (local_a8 != (undefined8 *)0x0) {
            (**(code **)*local_a8)(local_a8,1);
          }
          uVar7 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),&local_60,0xc);
          if (uVar7 == 0xc) {
            uVar7 = (ulonglong)(uint)local_80[3];
            local_a0 = (void *)0x0;
            lStack_98 = 0;
            local_90 = 0;
            if (uVar7 == 0) {
              _Dst = (LPVOID)0x0;
            }
            else {
              if (uVar7 < 0x1000) {
                _Dst = (LPVOID)FUN_140e361a4(uVar7);
              }
              else {
                if (uVar7 + 0x27 <= uVar7) {
                    // WARNING: Subroutine does not return
                  FUN_1400eab20();
                }
                lVar3 = FUN_140e361a4(uVar7 + 0x27);
                if (lVar3 == 0) goto LAB_1400f1832;
                _Dst = (LPVOID)(lVar3 + 0x27U & 0xffffffffffffffe0);
                *(longlong *)((longlong)_Dst - 8) = lVar3;
              }
              local_a0 = _Dst;
              local_90 = (longlong)_Dst + uVar7;
              memset(_Dst,0,uVar7);
              lStack_98 = (longlong)_Dst + uVar7;
            }
            lVar3 = lStack_98;
            uVar2 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),_Dst,
                                  lStack_98 - (longlong)_Dst);
            uVar7 = CONCAT44(extraout_var_00,uVar2);
            lVar8 = FUN_1400e1f80();
            puVar4 = FUN_140565240(lVar8,&local_a8,5,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                   ,0x10f);
            pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet read:\n");
            plVar6 = FUN_14036e150((longlong *)&local_50,(longlong)_Dst,uVar7);
            if (0xf < (ulonglong)plVar6[3]) {
              plVar6 = (longlong *)*plVar6;
            }
            QTextStream::operator<<(pQVar5,(char *)plVar6);
            if (0xf < uStack_38) {
              pvVar1 = (void *)CONCAT71(uStack_4f,local_50);
              pvVar9 = pvVar1;
              if ((0xfff < uStack_38 + 1) &&
                 (pvVar9 = *(void **)((longlong)pvVar1 + -8),
                 0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar9)))) {
                    // WARNING: Subroutine does not return
                _invalid_parameter_noinfo_noreturn();
              }
              thunk_FUN_140e3676c(pvVar9);
            }
            local_40 = 0;
            uStack_38 = 0xf;
            local_50 = 0;
            if (local_a8 != (undefined8 *)0x0) {
              (**(code **)*local_a8)(local_a8,1);
            }
            _Size = uVar7;
            if (param_4 < uVar7) {
              _Size = param_4;
            }
            memcpy(param_3,_Dst,_Size);
            if (_Dst == (LPVOID)0x0) {
              return uVar7;
            }
            pvVar9 = _Dst;
            if (((ulonglong)(lVar3 - (longlong)_Dst) < 0x1000) ||
               (pvVar9 = *(void **)((longlong)_Dst + -8),
               (ulonglong)((longlong)_Dst + (-8 - (longlong)pvVar9)) < 0x20)) {
              thunk_FUN_140e3676c(pvVar9);
              return uVar7;
            }
LAB_1400f1832:
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          lVar3 = FUN_1400e1f80();
          puVar4 = FUN_140565240(lVar3,&local_a8,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                 ,0x109);
          QTextStream::operator<<((QTextStream *)*puVar4,"Failed to send packet.");
        }
        goto LAB_1400f1881;
      }
      if (uVar7 != 0x10) {
        return 0;
      }
      if (local_80[3] == 0) {
        return 0;
      }
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_a8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x195);
      pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Error response: ");
      QTextStream::operator<<(pQVar5,local_80[3]);
    }
    if (local_a8 != (undefined8 *)0x0) {
      (**(code **)*local_a8)(local_a8,1);
    }
  }
  else {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_a8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0xf8);
    QTextStream::operator<<((QTextStream *)*puVar4,"Failed to send packet.");
LAB_1400f1881:
    if (local_a8 != (undefined8 *)0x0) {
      (**(code **)*local_a8)(local_a8,1);
    }
  }
  return 0;
}


/* [VA: 0x1400f18c0 | MOBILeditForensic.exe.c:80169] */
undefined8 FUN_1400f18c0(longlong param_1,undefined8 *param_2)

{
  undefined8 *puVar1;
  void *pvVar2;
  undefined4 uVar3;
  uint uVar4;
  BOOL BVar5;
  DWORD DVar6;
  DWORD DVar7;
  longlong lVar8;
  undefined8 *puVar9;
  undefined4 extraout_var;
  QTextStream *pQVar10;
  longlong *plVar11;
  undefined4 extraout_var_00;
  undefined4 extraout_var_01;
  ulonglong uVar12;
  ulonglong uVar13;
  undefined4 extraout_var_02;
  undefined4 extraout_var_03;
  void *pvVar14;
  void *pvVar15;
  undefined8 uVar16;
  void *pvVar17;
  void *_Dst;
  undefined8 *local_res18;
  undefined8 local_res20;
  undefined8 *local_118;
  undefined1 local_110;
  undefined7 uStack_10f;
  undefined8 local_100;
  ulonglong local_f8;
  uint local_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  uint uStack_e4;
  uint uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  int local_d0 [4];
  undefined8 local_c0;
  uint local_b8;
  undefined4 local_b4;
  undefined4 uStack_b0;
  uint local_ac;
  void *local_a8;
  void *pvStack_a0;
  void *local_98;
  undefined8 *local_90;
  undefined8 *local_88;
  undefined8 *local_80;
  undefined8 *local_78;
  undefined8 *local_70;
  undefined8 *local_68;
  undefined1 local_60;
  undefined8 *local_58;
  undefined1 local_50;
  undefined8 *local_48;
  undefined1 local_40;
  
  lVar8 = FUN_1400e1f80();
  puVar9 = FUN_140565240(lVar8,&local_res18,4,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x11c);
  QTextStream::operator<<((QTextStream *)*puVar9,"Writing programmer to device.");
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)();
  }
  local_a8 = (void *)0x0;
  pvStack_a0 = (void *)0x0;
  local_98 = (void *)0x0;
  lVar8 = FUN_140e361a4(0x2027);
  if (lVar8 == 0) {
LAB_1400f2978:
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  _Dst = (void *)(lVar8 + 0x27U & 0xffffffffffffffe0);
  *(longlong *)((longlong)_Dst + -8) = lVar8;
  pvVar17 = (void *)((longlong)_Dst + 0x2000);
  local_a8 = _Dst;
  local_98 = pvVar17;
  memset(_Dst,0,0x2000);
  pvVar14 = pvVar17;
  pvStack_a0 = pvVar17;
  do {
    local_c0 = 0;
    uVar3 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),&local_c0,8);
    if (DAT_143676a10 == (undefined8 *)0x0) {
      local_68 = &DAT_143676a68;
      local_60 = 1;
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        local_80 = (undefined8 *)FUN_140e361a4(0x58);
        DAT_143676a10 = FUN_1405643d0(local_80);
        DAT_143676a90 = 1;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    }
    puVar9 = FUN_140565240((longlong)DAT_143676a10,&local_90,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x124);
    pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Packet header read:\n");
    plVar11 = FUN_14036e150((longlong *)&local_f0,(longlong)&local_c0,CONCAT44(extraout_var,uVar3));
    if (0xf < (ulonglong)plVar11[3]) {
      plVar11 = (longlong *)*plVar11;
    }
    QTextStream::operator<<(pQVar10,(char *)plVar11);
    if (0xf < CONCAT44(uStack_d4,uStack_d8)) {
      pvVar2 = (void *)CONCAT44(uStack_ec,local_f0);
      pvVar15 = pvVar2;
      if ((0xfff < CONCAT44(uStack_d4,uStack_d8) + 1) &&
         (pvVar15 = *(void **)((longlong)pvVar2 + -8),
         0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar15);
    }
    uStack_e0 = 0;
    uStack_dc = 0;
    uStack_d8 = 0xf;
    uStack_d4 = 0;
    local_f0 = local_f0 & 0xffffff00;
    if (local_90 != (undefined8 *)0x0) {
      (**(code **)*local_90)(local_90,1);
    }
    uVar3 = uStack_ec;
    uVar4 = (uint)local_c0;
    uStack_ec = (undefined4)((ulonglong)local_c0 >> 0x20);
    if (uVar4 != 0x12) {
      if (uVar4 == 3) {
        uStack_e8 = 0;
        uStack_e4 = 0;
        uStack_e0 = 0;
        local_f0 = uVar4;
        uVar3 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),&uStack_e8,0xc);
        uVar13 = CONCAT44(extraout_var_01,uVar3);
        if (DAT_143676a10 == (undefined8 *)0x0) {
          local_48 = &DAT_143676a68;
          local_40 = 1;
          EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
          if (DAT_143676a10 == (undefined8 *)0x0) {
            local_70 = (undefined8 *)FUN_140e361a4(0x58);
            DAT_143676a10 = FUN_1405643d0(local_70);
            DAT_143676a90 = 1;
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        }
        puVar9 = FUN_140565240((longlong)DAT_143676a10,&local_118,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x139);
        pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Packet body read:\n");
        plVar11 = FUN_14036e150((longlong *)&local_110,(longlong)&uStack_e8,uVar13);
        if (0xf < (ulonglong)plVar11[3]) {
          plVar11 = (longlong *)*plVar11;
        }
        QTextStream::operator<<(pQVar10,(char *)plVar11);
        if (0xf < local_f8) {
          pvVar2 = (void *)CONCAT71(uStack_10f,local_110);
          pvVar15 = pvVar2;
          if ((0xfff < local_f8 + 1) &&
             (pvVar15 = *(void **)((longlong)pvVar2 + -8),
             0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar15);
        }
        local_100 = 0;
        local_f8 = 0xf;
        local_110 = 0;
        if (local_118 != (undefined8 *)0x0) {
          (**(code **)*local_118)(local_118,1);
        }
        if (uVar13 == 0) {
          lVar8 = FUN_1400e1f80();
          puVar9 = FUN_140565240(lVar8,&local_res18,5,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                 ,0x18c);
          QTextStream::operator<<((QTextStream *)*puVar9,"No data to validate");
        }
        else {
          uVar12 = (ulonglong)uStack_e4;
          if (((local_f0 != 4) || (uVar13 != 0x10)) || (uStack_e4 == 0)) {
            uVar13 = (ulonglong)uStack_e0;
            goto LAB_1400f1dd9;
          }
          lVar8 = FUN_1400e1f80();
          puVar9 = FUN_140565240(lVar8,&local_res18,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                 ,0x195);
          pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Error response: ");
          QTextStream::operator<<(pQVar10,uStack_e4);
        }
        if (local_res18 != (undefined8 *)0x0) {
          (**(code **)*local_res18)(local_res18,1);
        }
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x13b);
        QTextStream::operator<<((QTextStream *)*puVar9,"Failed to read data packet body.");
        goto LAB_1400f22da;
      }
      if (uVar4 != 4) {
        uStack_ec = uVar3;
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x159);
        QTextStream::operator<<((QTextStream *)*puVar9,"Unexpected packet!");
        if (local_res18 != (undefined8 *)0x0) {
          (**(code **)*local_res18)(local_res18,1);
        }
        FUN_1400eefa0(*(undefined8 **)(param_1 + 8));
        goto LAB_1400f22ed;
      }
      uStack_b0 = 0;
      local_ac = 0;
      local_b4 = uStack_ec;
      uStack_ec = uVar3;
      local_b8 = uVar4;
      uVar3 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),&uStack_b0,8);
      uVar13 = CONCAT44(extraout_var_02,uVar3);
      lVar8 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar8,&local_res18,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x162);
      pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Packet body read:\n");
      plVar11 = FUN_14036e150((longlong *)&local_110,(longlong)&uStack_b0,uVar13);
      if (0xf < (ulonglong)plVar11[3]) {
        plVar11 = (longlong *)*plVar11;
      }
      QTextStream::operator<<(pQVar10,(char *)plVar11);
      if (0xf < local_f8) {
        pvVar15 = (void *)CONCAT71(uStack_10f,local_110);
        pvVar14 = pvVar15;
        if ((0xfff < local_f8 + 1) &&
           (pvVar14 = *(void **)((longlong)pvVar15 + -8),
           0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar14);
      }
      local_100 = 0;
      local_f8 = 0xf;
      local_110 = 0;
      if (local_res18 != (undefined8 *)0x0) {
        (**(code **)*local_res18)(local_res18,1);
      }
      if (uVar13 == 0xfffffffffffffff8) {
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_res18,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x18c);
        QTextStream::operator<<((QTextStream *)*puVar9,"No data to validate");
LAB_1400f228f:
        if (local_res18 != (undefined8 *)0x0) {
          (**(code **)*local_res18)(local_res18,1);
        }
      }
      else if (local_b8 == 4) {
        if ((uVar13 == 8) && (local_ac != 0)) {
          lVar8 = FUN_1400e1f80();
          puVar9 = FUN_140565240(lVar8,&local_res18,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                 ,0x195);
          pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Error response: ");
          QTextStream::operator<<(pQVar10,local_ac);
          goto LAB_1400f228f;
        }
        local_res20 = 0x800000005;
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_res18,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x16d);
        pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Packet write:\n");
        plVar11 = FUN_14036e150((longlong *)&local_110,(longlong)&local_res20,8);
        if (0xf < (ulonglong)plVar11[3]) {
          plVar11 = (longlong *)*plVar11;
        }
        QTextStream::operator<<(pQVar10,(char *)plVar11);
        if (0xf < local_f8) {
          pvVar15 = (void *)CONCAT71(uStack_10f,local_110);
          pvVar14 = pvVar15;
          if ((0xfff < local_f8 + 1) &&
             (pvVar14 = *(void **)((longlong)pvVar15 + -8),
             0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar14);
        }
        local_100 = 0;
        local_f8 = 0xf;
        local_110 = 0;
        if (local_res18 != (undefined8 *)0x0) {
          (**(code **)*local_res18)(local_res18,1);
        }
        puVar9 = (undefined8 *)**(longlong **)(param_1 + 8);
        if (*(char *)(puVar9 + 0x11) != '\0') {
          ResetEvent((HANDLE)puVar9[0x10]);
          local_res18 = (undefined8 *)((ulonglong)local_res18 & 0xffffffff00000000);
          BVar5 = WriteFile((HANDLE)*puVar9,&local_res20,8,(LPDWORD)&local_res18,
                            (LPOVERLAPPED)(puVar9 + 0xd));
          DVar6 = GetLastError();
          if (*(int *)(puVar9 + 3) == 0) {
            DVar7 = DVar6;
            if (BVar5 != 0) {
              DVar7 = 0;
            }
            if (((DVar7 != 0x6f8) && (DVar7 != 8)) && (DVar7 != 0x3e3)) {
              if ((DVar7 != 0) && (DVar7 != 0x3e5)) {
                lVar8 = FUN_1400e1f80();
                puVar9 = FUN_140565240(lVar8,&local_118,2,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                       ,0x184);
                pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"\'WriteFile\' failed: ");
                QTextStream::operator<<(pQVar10,DVar6);
                goto LAB_1400f2536;
              }
LAB_1400f266e:
              local_d0[0] = 0;
              local_d0[1] = 0;
              local_d0[2] = 0;
              uVar3 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),local_d0,0xc);
              uVar13 = CONCAT44(extraout_var_03,uVar3);
              lVar8 = FUN_1400e1f80();
              puVar9 = FUN_140565240(lVar8,&local_res18,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                     ,0x176);
              pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Packet read:\n");
              plVar11 = FUN_14036e150((longlong *)&local_110,(longlong)local_d0,uVar13);
              if (0xf < (ulonglong)plVar11[3]) {
                plVar11 = (longlong *)*plVar11;
              }
              QTextStream::operator<<(pQVar10,(char *)plVar11);
              if (0xf < local_f8) {
                pvVar15 = (void *)CONCAT71(uStack_10f,local_110);
                pvVar14 = pvVar15;
                if ((0xfff < local_f8 + 1) &&
                   (pvVar14 = *(void **)((longlong)pvVar15 + -8),
                   0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                thunk_FUN_140e3676c(pvVar14);
              }
              local_100 = 0;
              local_f8 = 0xf;
              local_110 = 0;
              if (local_res18 != (undefined8 *)0x0) {
                (**(code **)*local_res18)(local_res18,1);
              }
              if (uVar13 == 0) {
                lVar8 = FUN_1400e1f80();
                puVar9 = FUN_140565240(lVar8,&local_res18,5,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                       ,0x18c);
                QTextStream::operator<<((QTextStream *)*puVar9,"No data to validate");
LAB_1400f282b:
                if (local_res18 != (undefined8 *)0x0) {
                  (**(code **)*local_res18)(local_res18,1);
                }
              }
              else if (local_d0[0] == 4) {
                if ((uVar13 == 0x10) && (local_d0[3] != 0)) {
                  lVar8 = FUN_1400e1f80();
                  puVar9 = FUN_140565240(lVar8,&local_res18,2,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                         ,0x195);
                  pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Error response: ");
                  QTextStream::operator<<(pQVar10,local_d0[3]);
                  goto LAB_1400f282b;
                }
              }
              else if (local_d0[0] == 6) {
                if (local_d0[2] != 0) {
                  lVar8 = FUN_1400e1f80();
                  puVar9 = FUN_140565240(lVar8,&local_res18,2,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                         ,0x181);
                  pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"done response status: ")
                  ;
                  QTextStream::operator<<(pQVar10,local_d0[2]);
                  goto LAB_1400f22da;
                }
                puVar1 = *(undefined8 **)(param_1 + 8);
                puVar9 = (undefined8 *)*puVar1;
                *(undefined4 *)((longlong)puVar9 + 0x14) = 500;
                if (*(char *)(puVar9 + 0x11) != '\0') {
                  FUN_1400fff30(puVar9);
                }
                puVar1 = (undefined8 *)*puVar1;
                *(undefined4 *)(puVar1 + 3) = 500;
                if (*(char *)(puVar1 + 0x11) != '\0') {
                  FUN_1400fff30(puVar1);
                }
                local_res18 = (undefined8 *)0x1f4;
                FUN_1400f2f50((longlong *)&local_res18);
                uVar16 = 1;
                goto LAB_1400f22ef;
              }
              lVar8 = FUN_1400e1f80();
              puVar9 = FUN_140565240(lVar8,&local_res18,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                                     ,0x178);
              QTextStream::operator<<((QTextStream *)*puVar9,"Invalid done request response");
              goto LAB_1400f22da;
            }
          }
          else {
            if (((BVar5 == 0) && (DVar6 != 0)) && (DVar6 != 0x3e5)) {
              lVar8 = FUN_1400e1f80();
              puVar9 = FUN_140565240(lVar8,&local_118,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                     ,0x167);
              pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"\'WriteFile\' failed: ");
              QTextStream::operator<<(pQVar10,DVar6);
            }
            else {
              BVar5 = GetOverlappedResult((HANDLE)*puVar9,(LPOVERLAPPED)(puVar9 + 0xd),
                                          (LPDWORD)&local_res18,1);
              if (BVar5 != 0) {
                DVar6 = GetLastError();
                if ((DVar6 != 0x3e3) && ((int)local_res18 != 8)) {
                  lVar8 = FUN_1400e1f80();
                  puVar9 = FUN_140565240(lVar8,&local_118,3,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                         ,0x177);
                  pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"write timeout. err: ");
                  QTextStream::operator<<(pQVar10,DVar6);
                  if (local_118 != (undefined8 *)0x0) {
                    (**(code **)*local_118)(local_118,1);
                  }
                }
                if ((int)local_res18 == 8) goto LAB_1400f266e;
                goto LAB_1400f254a;
              }
              DVar6 = GetLastError();
              lVar8 = FUN_1400e1f80();
              puVar9 = FUN_140565240(lVar8,&local_118,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                     ,0x16f);
              pQVar10 = QTextStream::operator<<
                                  ((QTextStream *)*puVar9,"\'GetOverlappedResult\' failed: ");
              QTextStream::operator<<(pQVar10,DVar6);
            }
LAB_1400f2536:
            if (local_118 != (undefined8 *)0x0) {
              (**(code **)*local_118)(local_118,1);
            }
          }
        }
LAB_1400f254a:
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x170);
        QTextStream::operator<<((QTextStream *)*puVar9,"Failed to write done request.");
        goto LAB_1400f22da;
      }
      lVar8 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar8,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x164);
      QTextStream::operator<<((QTextStream *)*puVar9,"Invalid end transfer packet.");
      goto LAB_1400f22da;
    }
    uStack_e8 = 0;
    uStack_e4 = 0;
    uStack_e0 = 0;
    uStack_dc = 0;
    uStack_d8 = 0;
    uStack_d4 = 0;
    local_f0 = uVar4;
    uVar3 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),&uStack_e8,0x18);
    uVar13 = CONCAT44(extraout_var_00,uVar3);
    if (DAT_143676a10 == (undefined8 *)0x0) {
      local_58 = &DAT_143676a68;
      local_50 = 1;
      EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        local_78 = (undefined8 *)FUN_140e361a4(0x58);
        DAT_143676a10 = FUN_1405643d0(local_78);
        DAT_143676a90 = 1;
      }
      LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
    }
    puVar9 = FUN_140565240((longlong)DAT_143676a10,&local_88,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x12d);
    pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Packet body read:\n");
    plVar11 = FUN_14036e150((longlong *)&local_110,(longlong)&uStack_e8,uVar13);
    if (0xf < (ulonglong)plVar11[3]) {
      plVar11 = (longlong *)*plVar11;
    }
    QTextStream::operator<<(pQVar10,(char *)plVar11);
    if (0xf < local_f8) {
      pvVar2 = (void *)CONCAT71(uStack_10f,local_110);
      pvVar15 = pvVar2;
      if ((0xfff < local_f8 + 1) &&
         (pvVar15 = *(void **)((longlong)pvVar2 + -8),
         0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar15)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar15);
    }
    local_100 = 0;
    local_f8 = 0xf;
    local_110 = 0;
    if (local_88 != (undefined8 *)0x0) {
      (**(code **)*local_88)(local_88,1);
    }
    if (uVar13 == 0) {
      lVar8 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar8,&local_res18,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x18c);
      QTextStream::operator<<((QTextStream *)*puVar9,"No data to validate");
LAB_1400f1f1b:
      if (local_res18 != (undefined8 *)0x0) {
        (**(code **)*local_res18)(local_res18,1);
      }
LAB_1400f1f2e:
      lVar8 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar8,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x12f);
      QTextStream::operator<<((QTextStream *)*puVar9,"Failed to read data packet body.");
      goto LAB_1400f22da;
    }
    if (local_f0 == 4) {
      if ((uVar13 == 0x10) && (uStack_e4 != 0)) {
        lVar8 = FUN_1400e1f80();
        puVar9 = FUN_140565240(lVar8,&local_res18,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                               ,0x195);
        pQVar10 = QTextStream::operator<<((QTextStream *)*puVar9,"Error response: ");
        QTextStream::operator<<(pQVar10,uStack_e4);
        goto LAB_1400f1f1b;
      }
      goto LAB_1400f1f2e;
    }
    if (local_f0 != 0x12) goto LAB_1400f1f2e;
    uVar12 = CONCAT44(uStack_dc,uStack_e0);
    uVar13 = CONCAT44(uStack_d4,uStack_d8);
LAB_1400f1dd9:
    uVar12 = FUN_14036b260((longlong *)*param_2,uVar12);
    if ((char)uVar12 == '\0') {
      lVar8 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar8,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x146);
      QTextStream::operator<<((QTextStream *)*puVar9,"Failed to update programmer pointer offset.");
      goto LAB_1400f22da;
    }
    pvVar15 = pvVar14;
    if ((ulonglong)((longlong)pvVar14 - (longlong)_Dst) < uVar13) {
      if ((ulonglong)((longlong)pvVar17 - (longlong)_Dst) < uVar13) {
        FUN_1400edd60((longlong *)&local_a8,uVar13);
        pvVar15 = pvStack_a0;
        pvVar17 = local_98;
        _Dst = local_a8;
      }
      else {
        pvVar15 = (void *)((uVar13 - ((longlong)pvVar14 - (longlong)_Dst)) + (longlong)pvVar14);
        memset(pvVar14,0,(longlong)pvVar15 - (longlong)pvVar14);
        pvStack_a0 = pvVar15;
      }
    }
    uVar12 = FUN_14036a460((longlong *)*param_2,_Dst,uVar13);
    if (uVar12 != uVar13) {
      lVar8 = FUN_1400e1f80();
      puVar9 = FUN_140565240(lVar8,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                             ,0x14e);
      QTextStream::operator<<
                ((QTextStream *)*puVar9,"Failed to read data from flash programmer file.");
      goto LAB_1400f22da;
    }
    uVar13 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),_Dst,uVar12);
    pvVar14 = pvVar15;
  } while (uVar13 == uVar12);
  lVar8 = FUN_1400e1f80();
  puVar9 = FUN_140565240(lVar8,&local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                         ,0x154);
  QTextStream::operator<<((QTextStream *)*puVar9,"Failed to write data to device.");
LAB_1400f22da:
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
LAB_1400f22ed:
  uVar16 = 0;
LAB_1400f22ef:
  if (_Dst != (void *)0x0) {
    pvVar14 = _Dst;
    if ((0xfff < (ulonglong)((longlong)pvVar17 - (longlong)_Dst)) &&
       (pvVar14 = *(void **)((longlong)_Dst + -8),
       0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)pvVar14)))) goto LAB_1400f2978;
    thunk_FUN_140e3676c(pvVar14);
  }
  return uVar16;
}


/* [VA: 0x1400f2980 | MOBILeditForensic.exe.c:80782] */
ulonglong FUN_1400f2980(undefined8 *param_1,int param_2,int *param_3,longlong param_4)

{
  int iVar1;
  uint3 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  undefined8 *local_res8 [4];
  
  local_res8[0] = param_1;
  if (param_4 == 0) {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,local_res8,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x18c);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"No data to validate");
  }
  else {
    iVar1 = *param_3;
    if (((iVar1 != 4) || (param_4 != 0x10)) || (param_3[3] == 0)) {
      uVar2 = (uint3)((uint)iVar1 >> 8);
      if ((param_2 != 0) && (iVar1 != param_2)) {
        return (ulonglong)CONCAT31(uVar2,param_2 == 3);
      }
      return CONCAT71((uint7)uVar2,1);
    }
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SaharaProtocol.cpp"
                           ,0x195);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Error response: ");
    pQVar5 = QTextStream::operator<<(pQVar5,param_3[3]);
  }
  if (local_res8[0] != (undefined8 *)0x0) {
    pQVar5 = (QTextStream *)(**(code **)*local_res8[0])(local_res8[0],1);
  }
  return (ulonglong)pQVar5 & 0xffffffffffffff00;
}


/* [VA: 0x1400f2a90 | MOBILeditForensic.exe.c:80824] */
longlong FUN_1400f2a90(longlong *param_1)

{
  code *pcVar1;
  longlong lVar2;
  
  if (param_1[1] != *param_1) {
    return *param_1;
  }
  FUN_1400f2d30();
  pcVar1 = (code *)swi(3);
  lVar2 = (*pcVar1)();
  return lVar2;
}


/* [VA: 0x1400f2ad0 | MOBILeditForensic.exe.c:80841] */
void FUN_1400f2ad0(longlong *param_1,ulonglong param_2)

{
  size_t _Size;
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1 >> 3;
  if (param_2 < uVar2) {
    param_1[1] = lVar1 + param_2 * 8;
    return;
  }
  if (uVar2 < param_2) {
    if ((ulonglong)(param_1[2] - lVar1 >> 3) < param_2) {
      FUN_1400f3430(param_1,param_2);
      return;
    }
    _Size = (param_2 - uVar2) * 8;
    memset(_Dst,0,_Size);
    param_1[1] = (longlong)(_Size + (longlong)_Dst);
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


/* [VA: 0x1400f2bf0 | MOBILeditForensic.exe.c:80911] */
ulonglong * FUN_1400f2bf0(ulonglong *param_1,ulonglong param_2)

{
  void *_Dst;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_2 != 0) {
    if (0x7fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    FUN_1400e35d0(param_1,param_2);
    _Dst = (void *)*param_1;
    memset(_Dst,0,param_2);
    param_1[1] = (longlong)_Dst + param_2;
  }
  return param_1;
}


/* [VA: 0x1400f2c80 | MOBILeditForensic.exe.c:80934] */
void FUN_1400f2c80(longlong *param_1,ulonglong param_2)

{
  size_t _Size;
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1 >> 2;
  if (param_2 < uVar2) {
    param_1[1] = lVar1 + param_2 * 4;
    return;
  }
  if (uVar2 < param_2) {
    if ((ulonglong)(param_1[2] - lVar1 >> 2) < param_2) {
      FUN_1400f35e0(param_1,param_2);
      return;
    }
    _Size = (param_2 - uVar2) * 4;
    memset(_Dst,0,_Size);
    param_1[1] = (longlong)(_Size + (longlong)_Dst);
  }
  return;
}


/* [VA: 0x1400f2d30 | MOBILeditForensic.exe.c:80963] */
void FUN_1400f2d30(void)

{
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid vector subscript");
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


/* [VA: 0x1400f2e20 | MOBILeditForensic.exe.c:81056] */
undefined8 * FUN_1400f2e20(undefined8 *param_1,undefined8 param_2,longlong *param_3)

{
  longlong *_Dst;
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  _Dst = (longlong *)FUN_140e361a4(0x100);
  *param_1 = _Dst;
  param_1[1] = _Dst;
  lVar1 = 0x20;
  param_1[2] = _Dst + 0x20;
  if (*param_3 == 0) {
    memset(_Dst,0,0x100);
    _Dst = _Dst + 0x20;
  }
  else {
    do {
      *_Dst = *param_3;
      _Dst[1] = *param_3;
      _Dst = _Dst + 2;
      lVar1 = lVar1 + -2;
    } while (lVar1 != 0);
  }
  param_1[1] = _Dst;
  return param_1;
}


/* [VA: 0x1400f2ec0 | MOBILeditForensic.exe.c:81088] */
ulonglong * FUN_1400f2ec0(ulonglong *param_1,ulonglong param_2,byte *param_3)

{
  void *_Dst;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_2 != 0) {
    if (0x7fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    FUN_1400e35d0(param_1,param_2);
    _Dst = (void *)*param_1;
    memset(_Dst,(uint)*param_3,param_2);
    param_1[1] = (longlong)_Dst + param_2;
  }
  return param_1;
}


/* [VA: 0x1400f2f50 | MOBILeditForensic.exe.c:81111] */
void FUN_1400f2f50(longlong *param_1)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  longlong local_res8 [4];
  
  FUN_1400e7f70(local_res8);
  lVar1 = *param_1;
  if ((lVar1 != 0) && (-1 < lVar1)) {
    lVar2 = lVar1 * -1000000 + 0x7fffffffffffffff;
    if (local_res8[0] != lVar2) {
      cVar3 = -1;
      if (lVar2 <= local_res8[0]) {
        cVar3 = '\x01';
      }
      if (cVar3 < '\0') {
        local_res8[0] = lVar1 * 1000000 + local_res8[0];
        FUN_1400e3820(local_res8);
        return;
      }
    }
    local_res8[0] = 0x7fffffffffffffff;
  }
  FUN_1400e3820(local_res8);
  return;
}


/* [VA: 0x1400f2fe0 | MOBILeditForensic.exe.c:81142] */
longlong * FUN_1400f2fe0(longlong *param_1,longlong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  longlong local_res8;
  
  FUN_1400e7f70(&local_res8);
  *param_1 = local_res8;
  lVar1 = *param_2;
  if ((lVar1 != 0) && (-1 < lVar1)) {
    lVar2 = lVar1 * -1000000 + 0x7fffffffffffffff;
    if (local_res8 != lVar2) {
      cVar3 = -1;
      if (lVar2 <= local_res8) {
        cVar3 = '\x01';
      }
      if (cVar3 < '\0') {
        *param_1 = lVar1 * 1000000 + local_res8;
        return param_1;
      }
    }
    *param_1 = 0x7fffffffffffffff;
  }
  return param_1;
}


/* [VA: 0x1400f30a0 | MOBILeditForensic.exe.c:81172] */
void FUN_1400f30a0(longlong *param_1,ulonglong param_2)

{
  size_t _Size;
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1 >> 3;
  if (param_2 < uVar2) {
    param_1[1] = lVar1 + param_2 * 8;
    return;
  }
  if (uVar2 < param_2) {
    if ((ulonglong)(param_1[2] - lVar1 >> 3) < param_2) {
      FUN_1400f3430(param_1,param_2);
      return;
    }
    _Size = (param_2 - uVar2) * 8;
    memset(_Dst,0,_Size);
    param_1[1] = (longlong)(_Size + (longlong)_Dst);
  }
  return;
}


/* [VA: 0x1400f3150 | MOBILeditForensic.exe.c:81201] */
void FUN_1400f3150(ulonglong *param_1,ulonglong param_2)

{
  void *_Dst;
  
  if (param_2 != 0) {
    if (0x7fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    FUN_1400e35d0(param_1,param_2);
    _Dst = (void *)*param_1;
    memset(_Dst,0,param_2);
    param_1[1] = (longlong)_Dst + param_2;
  }
  return;
}


/* [VA: 0x1400f31b0 | MOBILeditForensic.exe.c:81221] */
void FUN_1400f31b0(longlong *param_1,ulonglong param_2)

{
  size_t _Size;
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1 >> 2;
  if (param_2 < uVar2) {
    param_1[1] = lVar1 + param_2 * 4;
    return;
  }
  if (uVar2 < param_2) {
    if ((ulonglong)(param_1[2] - lVar1 >> 2) < param_2) {
      FUN_1400f35e0(param_1,param_2);
      return;
    }
    _Size = (param_2 - uVar2) * 4;
    memset(_Dst,0,_Size);
    param_1[1] = (longlong)(_Size + (longlong)_Dst);
  }
  return;
}


/* [VA: 0x1400f3250 | MOBILeditForensic.exe.c:81250] */
void FUN_1400f3250(undefined8 *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  void *pvVar3;
  
  plVar1 = (longlong *)*param_1;
  if ((plVar1 != (longlong *)0x0) && (pvVar2 = (void *)*plVar1, pvVar2 != (void *)0x0)) {
    pvVar3 = pvVar2;
    if ((0xfff < (ulonglong)(plVar1[2] - (longlong)pvVar2)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
    *plVar1 = 0;
    plVar1[1] = 0;
    plVar1[2] = 0;
  }
  return;
}


/* [VA: 0x1400f32c0 | MOBILeditForensic.exe.c:81276] */
void FUN_1400f32c0(ulonglong *param_1,ulonglong param_2)

{
  if (param_2 < 0x8000000000000000) {
    FUN_1400e35d0(param_1,param_2);
    return;
  }
                    // WARNING: Subroutine does not return
  FUN_1400e35b0();
}


/* [VA: 0x1400f3310 | MOBILeditForensic.exe.c:81289] */
void FUN_1400f3310(undefined8 *param_1,undefined8 param_2,longlong *param_3)

{
  longlong *_Dst;
  longlong lVar1;
  
  _Dst = (longlong *)FUN_140e361a4(0x100);
  *param_1 = _Dst;
  param_1[1] = _Dst;
  lVar1 = 0x20;
  param_1[2] = _Dst + 0x20;
  if (*param_3 == 0) {
    memset(_Dst,0,0x100);
    _Dst = _Dst + 0x20;
  }
  else {
    do {
      *_Dst = *param_3;
      _Dst[1] = *param_3;
      _Dst = _Dst + 2;
      lVar1 = lVar1 + -2;
    } while (lVar1 != 0);
  }
  param_1[1] = _Dst;
  return;
}


/* [VA: 0x1400f33a0 | MOBILeditForensic.exe.c:81318] */
void FUN_1400f33a0(ulonglong *param_1,ulonglong param_2,byte *param_3)

{
  void *_Dst;
  
  if (param_2 != 0) {
    if (0x7fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    FUN_1400e35d0(param_1,param_2);
    _Dst = (void *)*param_1;
    memset(_Dst,(uint)*param_3,param_2);
    param_1[1] = (longlong)_Dst + param_2;
  }
  return;
}


/* [VA: 0x1400f3430 | MOBILeditForensic.exe.c:81338] */
void FUN_1400f3430(longlong *param_1,ulonglong param_2)

{
  void *pvVar1;
  longlong lVar2;
  ulonglong uVar3;
  void *pvVar4;
  void *_Dst;
  ulonglong uVar5;
  longlong lVar6;
  
  if (0x1fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
    FUN_1400f3840();
  }
  uVar3 = param_1[2] - *param_1 >> 3;
  lVar6 = param_1[1] - *param_1 >> 3;
  if ((0x1fffffffffffffff - (uVar3 >> 1) < uVar3) ||
     ((uVar3 = (uVar3 >> 1) + uVar3, uVar5 = param_2, param_2 <= uVar3 &&
      (uVar5 = uVar3, 0x1fffffffffffffff < uVar3)))) {
LAB_1400f3590:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar5 = uVar5 * 8;
  if (uVar5 == 0) {
    _Dst = (void *)0x0;
  }
  else if (uVar5 < 0x1000) {
    _Dst = (void *)FUN_140e361a4(uVar5);
  }
  else {
    if (uVar5 + 0x27 <= uVar5) goto LAB_1400f3590;
    lVar2 = FUN_140e361a4(uVar5 + 0x27);
    if (lVar2 == 0) goto LAB_1400f3583;
    _Dst = (void *)(lVar2 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar2;
  }
  memset((void *)((longlong)_Dst + lVar6 * 8),0,(param_2 - lVar6) * 8);
  memmove(_Dst,(void *)*param_1,param_1[1] - *param_1);
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar4 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffff8U)) &&
       (pvVar4 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar4)))) {
LAB_1400f3583:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  *param_1 = (longlong)_Dst;
  param_1[1] = (longlong)((longlong)_Dst + param_2 * 8);
  param_1[2] = (longlong)(uVar5 + (longlong)_Dst);
  return;
}



// Library Function - Single Match
//  unsigned __int64 * __ptr64 __cdecl std::_Uninitialized_value_construct_n<struct
// std::_Parallelism_allocator<unsigned __int64> >(unsigned __int64 * __ptr64,unsigned
// __int64,struct std::_Parallelism_allocator<unsigned __int64> & __ptr64)
// 
// Library: Visual Studio 2019 Release

__uint64 * __cdecl
std::_Uninitialized_value_construct_n<>
          (__uint64 *param_1,__uint64 param_2,_Parallelism_allocator<> *param_3)

{
  memset(param_1,0,param_2 * 8);
  return param_1 + param_2;
}


/* [VA: 0x1400f35e0 | MOBILeditForensic.exe.c:81416] */
void FUN_1400f35e0(longlong *param_1,ulonglong param_2)

{
  void *pvVar1;
  longlong lVar2;
  ulonglong uVar3;
  void *pvVar4;
  void *_Dst;
  ulonglong uVar5;
  longlong lVar6;
  
  if (0x3fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
    FUN_1400f4140();
  }
  uVar3 = param_1[2] - *param_1 >> 2;
  lVar6 = param_1[1] - *param_1 >> 2;
  if ((0x3fffffffffffffff - (uVar3 >> 1) < uVar3) ||
     ((uVar3 = (uVar3 >> 1) + uVar3, uVar5 = param_2, param_2 <= uVar3 &&
      (uVar5 = uVar3, 0x3fffffffffffffff < uVar3)))) {
LAB_1400f3740:
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  uVar5 = uVar5 * 4;
  if (uVar5 == 0) {
    _Dst = (void *)0x0;
  }
  else if (uVar5 < 0x1000) {
    _Dst = (void *)FUN_140e361a4(uVar5);
  }
  else {
    if (uVar5 + 0x27 <= uVar5) goto LAB_1400f3740;
    lVar2 = FUN_140e361a4(uVar5 + 0x27);
    if (lVar2 == 0) goto LAB_1400f3733;
    _Dst = (void *)(lVar2 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar2;
  }
  memset((void *)((longlong)_Dst + lVar6 * 4),0,(param_2 - lVar6) * 4);
  memmove(_Dst,(void *)*param_1,param_1[1] - *param_1);
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar4 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffffcU)) &&
       (pvVar4 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar4)))) {
LAB_1400f3733:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar4);
  }
  *param_1 = (longlong)_Dst;
  param_1[1] = (longlong)((longlong)_Dst + param_2 * 4);
  param_1[2] = (longlong)(uVar5 + (longlong)_Dst);
  return;
}


/* [VA: 0x1400f3750 | MOBILeditForensic.exe.c:81476] */
void * FUN_1400f3750(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 * 4);
  return (void *)(param_2 * 4 + (longlong)param_1);
}


/* [VA: 0x1400f37b0 | MOBILeditForensic.exe.c:81485] */
void FUN_1400f37b0(undefined8 *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  void *pvVar3;
  
  plVar1 = (longlong *)*param_1;
  if ((plVar1 != (longlong *)0x0) && (pvVar2 = (void *)*plVar1, pvVar2 != (void *)0x0)) {
    pvVar3 = pvVar2;
    if ((0xfff < (plVar1[2] - (longlong)pvVar2 & 0xfffffffffffffff8U)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
    *plVar1 = 0;
    plVar1[1] = 0;
    plVar1[2] = 0;
  }
  return;
}


/* [VA: 0x1400f3840 | MOBILeditForensic.exe.c:81511] */
void FUN_1400f3840(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}



// Library Function - Multiple Matches With Different Base Names
//  private: void __cdecl std::vector<struct CHN * __ptr64,class std::allocator<struct CHN *
// __ptr64> >::_Change_array(struct CHN * __ptr64 * __ptr64 const,unsigned __int64,unsigned __int64)
// __ptr64
//  private: void __cdecl std::vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned
// __int64> >::_Change_array(unsigned __int64 * __ptr64 const,unsigned __int64,unsigned __int64)
// __ptr64
//  private: void __cdecl std::vector<unsigned __int64,class std::allocator<unsigned __int64>
// >::_Change_array(unsigned __int64 * __ptr64 const,unsigned __int64,unsigned __int64) __ptr64
// 
// Library: Visual Studio 2019 Release

void FID_conflict__Change_array
               (longlong *param_1,longlong param_2,longlong param_3,longlong param_4)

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
  }
  *param_1 = param_2;
  param_1[1] = param_2 + param_3 * 8;
  param_1[2] = param_2 + param_4 * 8;
  return;
}


/* [VA: 0x1400f38f0 | MOBILeditForensic.exe.c:81558] */
void FUN_1400f38f0(longlong *param_1)

{
  longlong lVar1;
  
  lVar1 = FUN_140e361a4(0x100);
  *param_1 = lVar1;
  param_1[1] = lVar1;
  param_1[2] = lVar1 + 0x100;
  return;
}



// Library Function - Multiple Matches With Different Base Names
//  private: void __cdecl std::vector<struct CHN * __ptr64,class std::allocator<struct CHN *
// __ptr64> >::_Change_array(struct CHN * __ptr64 * __ptr64 const,unsigned __int64,unsigned __int64)
// __ptr64
//  private: void __cdecl std::vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned
// __int64> >::_Change_array(unsigned __int64 * __ptr64 const,unsigned __int64,unsigned __int64)
// __ptr64
//  private: void __cdecl std::vector<unsigned __int64,class std::allocator<unsigned __int64>
// >::_Change_array(unsigned __int64 * __ptr64 const,unsigned __int64,unsigned __int64) __ptr64
// 
// Library: Visual Studio 2019 Release

void FID_conflict__Change_array
               (longlong *param_1,longlong param_2,longlong param_3,longlong param_4)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffffcU)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *param_1 = param_2;
  param_1[1] = param_2 + param_3 * 4;
  param_1[2] = param_2 + param_4 * 4;
  return;
}


/* [VA: 0x1400f3a50 | MOBILeditForensic.exe.c:81610] */
void FUN_1400f3a50(longlong *param_1)

{
  longlong lVar1;
  
  lVar1 = FUN_140e361a4(0x100);
  *param_1 = lVar1;
  param_1[1] = lVar1;
  param_1[2] = lVar1 + 0x100;
  return;
}


/* [VA: 0x1400f3ad0 | MOBILeditForensic.exe.c:81624] */
longlong * FUN_1400f3ad0(longlong *param_1,longlong param_2,longlong *param_3)

{
  if (*param_3 != 0) {
    for (; param_2 != 0; param_2 = param_2 + -1) {
      *param_1 = *param_3;
      param_1 = param_1 + 1;
    }
    return param_1;
  }
  memset(param_1,0,param_2 * 8);
  return param_1 + param_2;
}


/* [VA: 0x1400f3b30 | MOBILeditForensic.exe.c:81640] */
longlong FUN_1400f3b30(void *param_1,size_t param_2,byte *param_3)

{
  memset(param_1,(uint)*param_3,param_2);
  return (longlong)param_1 + param_2;
}


/* [VA: 0x1400f3b80 | MOBILeditForensic.exe.c:81649] */
ulonglong FUN_1400f3b80(undefined8 param_1,ulonglong *param_2)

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


/* [VA: 0x1400f3c10 | MOBILeditForensic.exe.c:81681] */
void * FUN_1400f3c10(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (void *)((longlong)param_3 + (param_2 - (longlong)param_1 >> 3) * 8);
}


/* [VA: 0x1400f3c60 | MOBILeditForensic.exe.c:81690] */
longlong FUN_1400f3c60(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 - (longlong)param_1);
  return param_2;
}


/* [VA: 0x1400f3cb0 | MOBILeditForensic.exe.c:81699] */
void * FUN_1400f3cb0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (void *)((longlong)param_3 + (param_2 - (longlong)param_1 >> 2) * 4);
}


/* [VA: 0x1400f3cf0 | MOBILeditForensic.exe.c:81708] */
longlong FUN_1400f3cf0(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 - (longlong)param_1);
  return param_2;
}


/* [VA: 0x1400f3d20 | MOBILeditForensic.exe.c:81717] */
ulonglong FUN_1400f3d20(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (param_2 < 0x2000000000000000) {
    uVar2 = param_2 * 8;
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


/* [VA: 0x1400f3d90 | MOBILeditForensic.exe.c:81749] */
bool FUN_1400f3d90(longlong *param_1)

{
  return *param_1 == 0;
}


/* [VA: 0x1400f3da0 | MOBILeditForensic.exe.c:81757] */
void FUN_1400f3da0(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 * 8);
  return;
}


/* [VA: 0x1400f3dc0 | MOBILeditForensic.exe.c:81766] */
void FUN_1400f3dc0(void *param_1,byte param_2,size_t param_3)

{
  memset(param_1,(uint)param_2,param_3);
  return;
}


/* [VA: 0x1400f3df0 | MOBILeditForensic.exe.c:81775] */
longlong FUN_1400f3df0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x1400f3f50 | MOBILeditForensic.exe.c:81784] */
longlong FUN_1400f3f50(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x1400f3fa0 | MOBILeditForensic.exe.c:81793] */
undefined8 FUN_1400f3fa0(undefined8 *param_1,undefined8 param_2,void *param_3,ulonglong param_4)

{
  int *piVar1;
  
  if (param_4 == 0) {
    return 0;
  }
  if (param_1 != (undefined8 *)0x0) {
    if ((param_3 != (void *)0x0) && (param_4 < 0x31)) {
      memcpy(param_1,param_3,param_4);
      return 0;
    }
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    if (param_3 != (void *)0x0) {
      if (param_4 < 0x31) {
        return 0x16;
      }
      piVar1 = _errno();
      *piVar1 = 0x22;
      _invalid_parameter_noinfo();
      return 0x22;
    }
  }
  piVar1 = _errno();
  *piVar1 = 0x16;
  _invalid_parameter_noinfo();
  return 0x16;
}


/* [VA: 0x1400f4050 | MOBILeditForensic.exe.c:81830] */
void FUN_1400f4050(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffffcU)) &&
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


/* [VA: 0x1400f4140 | MOBILeditForensic.exe.c:81855] */
void FUN_1400f4140(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1400f4160 | MOBILeditForensic.exe.c:81864] */
longlong FUN_1400f4160(ulonglong param_1)

{
  if (param_1 < 0x4000000000000000) {
    return param_1 * 4;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x1400f4190 | MOBILeditForensic.exe.c:81876] */
ulonglong FUN_1400f4190(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (param_2 < 0x4000000000000000) {
    uVar2 = param_2 * 4;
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


/* [VA: 0x1400f4200 | MOBILeditForensic.exe.c:81908] */
ulonglong FUN_1400f4200(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (*param_2 < 0x4000000000000000) {
    uVar2 = *param_2 * 4;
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


/* [VA: 0x1400f4280 | MOBILeditForensic.exe.c:81940] */
void FUN_1400f4280(ulonglong *param_1,ulonglong param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  ulonglong uVar3;
  
  if (param_2 < 0x4000000000000000) {
    uVar1 = param_2 * 4;
    if (uVar1 == 0) {
      uVar3 = 0;
    }
    else if (uVar1 < 0x1000) {
      uVar3 = FUN_140e361a4(uVar1);
    }
    else {
      if (uVar1 + 0x27 <= uVar1) goto LAB_1400f4302;
      lVar2 = FUN_140e361a4(uVar1 + 0x27);
      if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      uVar3 = lVar2 + 0x27U & 0xffffffffffffffe0;
      *(longlong *)(uVar3 - 8) = lVar2;
    }
    *param_1 = uVar3;
    param_1[1] = uVar3;
    param_1[2] = uVar3 + uVar1;
    return;
  }
LAB_1400f4302:
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x1400f4310 | MOBILeditForensic.exe.c:81977] */
void FUN_1400f4310(ulonglong *param_1,ulonglong param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  ulonglong uVar3;
  
  if (0x3fffffffffffffff < param_2) {
                    // WARNING: Subroutine does not return
    FUN_1400f4140();
  }
  uVar1 = param_2 * 4;
  if (uVar1 == 0) {
    uVar3 = 0;
  }
  else if (uVar1 < 0x1000) {
    uVar3 = FUN_140e361a4(uVar1);
  }
  else {
    if (uVar1 + 0x27 <= uVar1) {
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    lVar2 = FUN_140e361a4(uVar1 + 0x27);
    if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    uVar3 = lVar2 + 0x27U & 0xffffffffffffffe0;
    *(longlong *)(uVar3 - 8) = lVar2;
  }
  *param_1 = uVar3;
  param_1[1] = uVar3;
  param_1[2] = uVar3 + uVar1;
  return;
}



// Library Function - Multiple Matches With Same Base Name
//  public: void __cdecl std::allocator<struct `void __cdecl
// phmap::container_internal::Deallocate<4,class std::allocator<unsigned long> >(class
// std::allocator<unsigned long> * __ptr64,void * __ptr64,unsigned
// __int64)'::`2'::M>::deallocate(struct `void __cdecl phmap::container_internal::Deallocate<4,class
// std::allocator<unsigned long> >(class std::allocator<unsigned long> * __ptr64,void *
// __ptr64,unsigned __int64)'::`2'::M * __ptr64 const,unsigned __int64) __ptr64
//  public: void __cdecl std::allocator<struct `void __cdecl
// phmap::container_internal::Deallocate<4,class std::allocator<struct std::pair<unsigned long const
// ,unsigned long> > >(class std::allocator<struct std::pair<unsigned long const ,unsigned long> > *
// __ptr64,void * __ptr64,unsigned __int64)'::`2'::M>::deallocate(struct `void __cdecl
// phmap::container_internal::Deallocate<4,class std::allocator<struct std::pair<unsigned long const
// ,unsigned long> > >(class std::allocator<struct std::pair<unsigned long const ,unsigned long> > *
// __ptr64,void * __ptr64,unsigned __int64)'::`2'::M * __ptr64 const,unsigned __int64) __ptr64
//  public: static void __cdecl phmap::allocator_traits<class std::allocator<struct `void __cdecl
// phmap::container_internal::Deallocate<4,class std::allocator<unsigned long> >(class
// std::allocator<unsigned long> * __ptr64,void * __ptr64,unsigned __int64)'::`2'::M>
// >::deallocate(class std::allocator<struct `void __cdecl
// phmap::container_internal::Deallocate<4,class std::allocator<unsigned long> >(class
// std::allocator<unsigned long> * __ptr64,void * __ptr64,unsigned __int64)'::`2'::M> &
// __ptr64,struct `void __cdecl phmap::container_internal::Deallocate<4,class
// std::allocator<unsigned long> >(class std::allocator<unsigned long> * __ptr64,void *
// __ptr64,unsigned __int64)'::`2'::M * __ptr64,unsigned __int64)
// 
// Library: Visual Studio 2019 Release

void deallocate(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 * 4)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}


/* [VA: 0x1400f4410 | MOBILeditForensic.exe.c:82060] */
void FUN_1400f4410(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffffcU)) &&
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


/* [VA: 0x1400f4470 | MOBILeditForensic.exe.c:82085] */
void FUN_1400f4470(undefined8 *param_1)

{
  longlong *plVar1;
  void *pvVar2;
  void *pvVar3;
  
  plVar1 = (longlong *)*param_1;
  if ((plVar1 != (longlong *)0x0) && (pvVar2 = (void *)*plVar1, pvVar2 != (void *)0x0)) {
    pvVar3 = pvVar2;
    if ((0xfff < (plVar1[2] - (longlong)pvVar2 & 0xfffffffffffffffcU)) &&
       (pvVar3 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar3);
    *plVar1 = 0;
    plVar1[1] = 0;
    plVar1[2] = 0;
  }
  return;
}


/* [VA: 0x1400f44e0 | MOBILeditForensic.exe.c:82111] */
bool FUN_1400f44e0(int *param_1)

{
  return *param_1 == 0;
}


/* [VA: 0x1400f4510 | MOBILeditForensic.exe.c:82119] */
void FUN_1400f4510(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 * 4);
  return;
}


/* [VA: 0x1400f45a0 | MOBILeditForensic.exe.c:82128] */
int * FUN_1400f45a0(int *param_1,longlong param_2,int *param_3)

{
  if (*param_3 != 0) {
    for (; param_2 != 0; param_2 = param_2 + -1) {
      *param_1 = *param_3;
      param_1 = param_1 + 1;
    }
    return param_1;
  }
  memset(param_1,0,param_2 * 4);
  return param_1 + param_2;
}


/* [VA: 0x1400f4600 | MOBILeditForensic.exe.c:82144] */
void FUN_1400f4600(undefined8 *param_1,undefined8 param_2,int *param_3)

{
  int *_Dst;
  longlong lVar1;
  
  _Dst = (int *)FUN_140e361a4(0x100);
  *param_1 = _Dst;
  param_1[1] = _Dst;
  lVar1 = 0x40;
  param_1[2] = _Dst + 0x40;
  if (*param_3 == 0) {
    memset(_Dst,0,0x100);
    _Dst = _Dst + 0x40;
  }
  else {
    do {
      *_Dst = *param_3;
      _Dst[1] = *param_3;
      _Dst = _Dst + 2;
      lVar1 = lVar1 + -2;
    } while (lVar1 != 0);
  }
  param_1[1] = _Dst;
  return;
}


/* [VA: 0x1400f4690 | MOBILeditForensic.exe.c:82173] */
undefined8 * FUN_1400f4690(undefined8 *param_1,undefined8 param_2,int *param_3)

{
  int *_Dst;
  longlong lVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  _Dst = (int *)FUN_140e361a4(0x100);
  *param_1 = _Dst;
  param_1[1] = _Dst;
  lVar1 = 0x40;
  param_1[2] = _Dst + 0x40;
  if (*param_3 == 0) {
    memset(_Dst,0,0x100);
    _Dst = _Dst + 0x40;
  }
  else {
    do {
      *_Dst = *param_3;
      _Dst[1] = *param_3;
      _Dst = _Dst + 2;
      lVar1 = lVar1 + -2;
    } while (lVar1 != 0);
  }
  param_1[1] = _Dst;
  return param_1;
}


/* [VA: 0x1400f4780 | MOBILeditForensic.exe.c:82205] */
void FUN_1400f4780(undefined8 param_1,void *param_2,ulonglong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < param_3) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}


/* [VA: 0x1400f47c0 | MOBILeditForensic.exe.c:82223] */
void FUN_1400f47c0(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < param_3 + 1U) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}


/* [VA: 0x1400f4840 | MOBILeditForensic.exe.c:82241] */
void FUN_1400f4840(longlong *param_1)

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


/* [VA: 0x1400f48a0 | MOBILeditForensic.exe.c:82266] */
void FUN_1400f48a0(longlong *param_1)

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


/* [VA: 0x1400f4930 | MOBILeditForensic.exe.c:82291] */
undefined8 * FUN_1400f4930(undefined8 *param_1)

{
  if (0xf < (ulonglong)param_1[3]) {
    return (undefined8 *)*param_1;
  }
  return param_1;
}


/* [VA: 0x1400f49a0 | MOBILeditForensic.exe.c:82302] */
undefined8 * FUN_1400f49a0(undefined8 *param_1,uint param_2)

{
  param_1[1] = 0;
  *param_1 = protocol::CProtocol::vftable;
  FUN_1400f49f0((longlong)(param_1 + 2));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1400f49f0 | MOBILeditForensic.exe.c:82316] */
void FUN_1400f49f0(longlong param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = *(void **)(param_1 + 0x208);
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (*(longlong *)(param_1 + 0x218) - (longlong)pvVar1 & 0xffffffffffffff80U)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    *(undefined8 *)(param_1 + 0x208) = 0;
    *(undefined8 *)(param_1 + 0x210) = 0;
    *(undefined8 *)(param_1 + 0x218) = 0;
  }
  return;
}


/* [VA: 0x1400f4a80 | MOBILeditForensic.exe.c:82341] */
undefined8 FUN_1400f4a80(longlong *param_1,char param_2)

{
  undefined8 in_RAX;
  undefined8 uVar1;
  
  if (((char)param_1[2] != '\0') &&
     ((param_2 != '\0' || (*(char *)((longlong)param_1 + 0x11) != '\0')))) {
    return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
  }
  uVar1 = FUN_1400f4ad0(param_1);
  if (((char)uVar1 != '\0') && (param_2 == '\0')) {
    uVar1 = FUN_1400f4d90(param_1);
  }
  return uVar1;
}


/* [VA: 0x1400f4ad0 | MOBILeditForensic.exe.c:82360] */
undefined8 FUN_1400f4ad0(longlong *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined8 in_RAX;
  longlong lVar4;
  ulonglong uVar5;
  undefined8 *puVar6;
  longlong *plVar7;
  int *piVar8;
  longlong *plVar9;
  longlong *_Dst;
  longlong *plVar10;
  ulonglong _Size;
  undefined8 uVar11;
  undefined1 local_res8 [8];
  undefined8 *local_res10;
  longlong lVar12;
  longlong lVar13;
  undefined8 local_40 [5];
  
  if ((char)param_1[2] != '\0') {
    return CONCAT71((int7)((ulonglong)in_RAX >> 8),1);
  }
  uVar3 = (**(code **)(*param_1 + 0x28))();
  _Size = (ulonglong)uVar3;
  plVar10 = (longlong *)0x0;
  lVar4 = 0;
  lVar13 = 0;
  if (uVar3 == 0) {
    _Dst = (longlong *)0x0;
  }
  else {
    if (_Size < 0x1000) {
      _Dst = (longlong *)FUN_140e361a4(_Size);
    }
    else {
      if (_Size + 0x27 <= _Size) {
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar4 = FUN_140e361a4(_Size + 0x27);
      if (lVar4 == 0) goto LAB_1400f4d49;
      _Dst = (longlong *)(lVar4 + 0x27U & 0xffffffffffffffe0);
      _Dst[-1] = lVar4;
    }
    lVar4 = (longlong)_Dst + _Size;
    plVar10 = _Dst;
    lVar13 = lVar4;
    memset(_Dst,0,_Size);
  }
  lVar12 = lVar4;
  FUN_14124f760(local_40,_Dst,lVar4 - (longlong)_Dst);
  local_res8[0] = 0;
  uVar5 = (**(code **)(*param_1 + 0x30))(param_1,local_res8,local_40,1,1,0,plVar10,lVar12,lVar13);
  if (uVar5 == _Size) {
    plVar10 = param_1 + 3;
    if (plVar10 == (longlong *)0x0) {
LAB_1400f4c94:
      piVar8 = _errno();
      *piVar8 = 0x16;
      _invalid_parameter_noinfo();
    }
    else {
      if (_Dst == (longlong *)0x0) {
        memset(plVar10,0,0x200);
        goto LAB_1400f4c94;
      }
      lVar13 = 4;
      plVar7 = plVar10;
      plVar9 = _Dst;
      do {
        lVar12 = plVar9[1];
        *plVar7 = *plVar9;
        plVar7[1] = lVar12;
        lVar12 = plVar9[3];
        plVar7[2] = plVar9[2];
        plVar7[3] = lVar12;
        lVar12 = plVar9[5];
        plVar7[4] = plVar9[4];
        plVar7[5] = lVar12;
        lVar12 = plVar9[7];
        plVar7[6] = plVar9[6];
        plVar7[7] = lVar12;
        lVar12 = plVar9[9];
        plVar7[8] = plVar9[8];
        plVar7[9] = lVar12;
        lVar12 = plVar9[0xb];
        plVar7[10] = plVar9[10];
        plVar7[0xb] = lVar12;
        uVar1 = *(undefined4 *)((longlong)plVar9 + 100);
        lVar12 = plVar9[0xd];
        uVar2 = *(undefined4 *)((longlong)plVar9 + 0x6c);
        *(int *)(plVar7 + 0xc) = (int)plVar9[0xc];
        *(undefined4 *)((longlong)plVar7 + 100) = uVar1;
        *(int *)(plVar7 + 0xd) = (int)lVar12;
        *(undefined4 *)((longlong)plVar7 + 0x6c) = uVar2;
        lVar12 = plVar9[0xf];
        plVar7[0xe] = plVar9[0xe];
        plVar7[0xf] = lVar12;
        plVar9 = plVar9 + 0x10;
        lVar13 = lVar13 + -1;
        plVar7 = plVar7 + 0x10;
      } while (lVar13 != 0);
    }
    if (*plVar10 != 0x5452415020494645) {
      lVar13 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar13,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\Protocol.cpp"
                             ,0x2e);
      QTextStream::operator<<((QTextStream *)*puVar6,"Invalid gpt header magic.");
      goto LAB_1400f4cf1;
    }
    *(undefined1 *)(param_1 + 2) = 1;
    uVar11 = 1;
  }
  else {
    lVar13 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar13,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\Protocol.cpp"
                           ,0x28);
    QTextStream::operator<<((QTextStream *)*puVar6,"Not enough bytes read.");
LAB_1400f4cf1:
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
    uVar11 = 0;
  }
  FUN_14124f8c0(local_40);
  if (_Dst != (longlong *)0x0) {
    plVar10 = _Dst;
    if ((0xfff < (ulonglong)(lVar4 - (longlong)_Dst)) &&
       (plVar10 = (longlong *)_Dst[-1],
       0x1f < (ulonglong)((longlong)_Dst + (-8 - (longlong)plVar10)))) {
LAB_1400f4d49:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(plVar10);
  }
  return uVar11;
}


/* [VA: 0x1400f4d90 | MOBILeditForensic.exe.c:82507] */
longlong FUN_1400f4d90(longlong *param_1)

{
  longlong *plVar1;
  int iVar2;
  undefined8 in_RAX;
  uint7 uVar5;
  longlong lVar3;
  undefined8 *puVar4;
  ulonglong uVar6;
  size_t _Size;
  void *_Dst;
  undefined1 local_res8 [8];
  undefined8 *local_res10;
  undefined8 local_38 [4];
  
  uVar5 = (uint7)((ulonglong)in_RAX >> 8);
  if ((char)param_1[2] == '\0') {
    lVar3 = (ulonglong)uVar5 << 8;
  }
  else if (*(char *)((longlong)param_1 + 0x11) == '\0') {
    iVar2 = (**(code **)(*param_1 + 0x28))();
    plVar1 = param_1 + 0x43;
    _Dst = (void *)param_1[0x44];
    lVar3 = *plVar1;
    uVar6 = (longlong)_Dst - lVar3 >> 7;
    if (uVar6 < 0x81) {
      if (uVar6 < 0x80) {
        if ((ulonglong)(param_1[0x45] - lVar3 >> 7) < 0x80) {
          FUN_1400f5600(plVar1);
        }
        else {
          if (0x80 - uVar6 != 0) {
            _Size = (0x80 - uVar6) * 0x80;
            memset(_Dst,0,_Size);
            _Dst = (void *)((longlong)_Dst + _Size);
          }
          param_1[0x44] = (longlong)_Dst;
        }
      }
    }
    else {
      param_1[0x44] = lVar3 + 0x4000;
    }
    FUN_14124f760(local_38,*plVar1,(ulonglong)(uint)(iVar2 << 5));
    local_res8[0] = 0;
    uVar6 = (**(code **)(*param_1 + 0x30))(param_1,local_res8,local_38,2,0x20,0);
    if (uVar6 == (uint)(iVar2 << 5)) {
      *(undefined1 *)((longlong)param_1 + 0x11) = 1;
      lVar3 = 1;
    }
    else {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\Protocol.cpp"
                             ,0x45);
      QTextStream::operator<<((QTextStream *)*puVar4,"Not enough bytes read.");
      if (local_res10 != (undefined8 *)0x0) {
        (**(code **)*local_res10)(local_res10,1);
      }
      lVar3 = 0;
    }
    FUN_14124f8c0(local_38);
  }
  else {
    lVar3 = CONCAT71(uVar5,1);
  }
  return lVar3;
}


/* [VA: 0x1400f4f40 | MOBILeditForensic.exe.c:82579] */
longlong FUN_1400f4f40(longlong param_1,ulonglong param_2)

{
  if (param_2 < (ulonglong)(*(longlong *)(param_1 + 0x220) - *(longlong *)(param_1 + 0x218) >> 7)) {
    return *(longlong *)(param_1 + 0x218) + param_2 * 0x80;
  }
                    // WARNING: Subroutine does not return
  FUN_1400f53e0();
}


/* [VA: 0x1400f4f80 | MOBILeditForensic.exe.c:82591] */
longlong FUN_1400f4f80(longlong *param_1,longlong param_2)

{
  uint uVar1;
  
  uVar1 = (**(code **)(*param_1 + 0x28))();
  return ((*(longlong *)(param_2 + 0x28) - *(longlong *)(param_2 + 0x20)) + 1) * (ulonglong)uVar1;
}


/* [VA: 0x1400f4fb0 | MOBILeditForensic.exe.c:82602] */
ulonglong FUN_1400f4fb0(longlong *param_1,undefined8 param_2,longlong param_3,undefined8 param_4)

{
  uint uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  longlong lVar5;
  undefined8 *local_res8;
  
  param_1[0x46] = 0;
  if (*(longlong *)(param_3 + 0x20) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res8,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\Protocol.cpp"
                           ,0x67);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"Not valid partition entry.");
  }
  else {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res8,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\Protocol.cpp"
                           ,0x6b);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"Reading partiton: ");
    QTextStream::operator<<(pQVar4,(void *)(param_3 + 0x38));
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    uVar1 = (**(code **)(*param_1 + 0x28))(param_1);
    lVar5 = (*(longlong *)(param_3 + 0x28) - *(longlong *)(param_3 + 0x20)) + 1;
    lVar2 = (**(code **)(*param_1 + 0x30))
                      (param_1,param_2,param_4,*(longlong *)(param_3 + 0x20),lVar5,0);
    if (lVar2 == (ulonglong)uVar1 * lVar5) {
      return CONCAT71((int7)((ulonglong)lVar2 >> 8),1);
    }
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\Protocol.cpp"
                           ,0x71);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"Failed to read whole partition.");
  }
  if (local_res8 != (undefined8 *)0x0) {
    pQVar4 = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
  }
  return (ulonglong)pQVar4 & 0xffffffffffffff00;
}


/* [VA: 0x1400f5120 | MOBILeditForensic.exe.c:82651] */
ulonglong FUN_1400f5120(longlong *param_1)

{
  QTextStream *in_RAX;
  longlong lVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined8 *local_res8;
  
  param_1[0x46] = 0;
  if ((char)param_1[2] != '\0') {
    lVar3 = param_1[7];
    lVar1 = (**(code **)(*param_1 + 0x30))();
    uVar2 = (**(code **)(*param_1 + 0x28))(param_1);
    if (lVar1 == (uVar2 & 0xffffffff) * lVar3) {
      return CONCAT71((int7)(uVar2 >> 8),1);
    }
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\Protocol.cpp"
                           ,0x81);
    in_RAX = QTextStream::operator<<((QTextStream *)*puVar4,"Failed to read whole dump.");
    if (local_res8 != (undefined8 *)0x0) {
      in_RAX = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
    }
  }
  return (ulonglong)in_RAX & 0xffffffffffffff00;
}


/* [VA: 0x1400f51f0 | MOBILeditForensic.exe.c:82683] */
longlong FUN_1400f51f0(longlong *param_1)

{
  uint uVar1;
  
  if ((char)param_1[2] == '\0') {
    return 0;
  }
  uVar1 = (**(code **)(*param_1 + 0x28))();
  return (ulonglong)uVar1 * param_1[7];
}


/* [VA: 0x1400f5240 | MOBILeditForensic.exe.c:82697] */
longlong FUN_1400f5240(longlong *param_1,ulonglong param_2)

{
  if (param_2 < (ulonglong)(param_1[1] - *param_1 >> 7)) {
    return *param_1 + param_2 * 0x80;
  }
                    // WARNING: Subroutine does not return
  FUN_1400f53e0();
}


/* [VA: 0x1400f52b0 | MOBILeditForensic.exe.c:82709] */
void FUN_1400f52b0(longlong *param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t _Size;
  void *_Dst;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1 >> 7;
  if (0x80 < uVar2) {
    param_1[1] = lVar1 + 0x4000;
    return;
  }
  if (uVar2 < 0x80) {
    if ((ulonglong)(param_1[2] - lVar1 >> 7) < 0x80) {
      FUN_1400f5600(param_1);
      return;
    }
    if (0x80 - uVar2 != 0) {
      _Size = (0x80 - uVar2) * 0x80;
      memset(_Dst,0,_Size);
      _Dst = (void *)((longlong)_Dst + _Size);
    }
    param_1[1] = (longlong)_Dst;
  }
  return;
}


/* [VA: 0x1400f5350 | MOBILeditForensic.exe.c:82741] */
void FUN_1400f5350(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffff80U)) &&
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


/* [VA: 0x1400f53e0 | MOBILeditForensic.exe.c:82766] */
void FUN_1400f53e0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid vector subscript");
}


/* [VA: 0x1400f5400 | MOBILeditForensic.exe.c:82775] */
void FUN_1400f5400(longlong *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffff80U)) &&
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


/* [VA: 0x1400f5470 | MOBILeditForensic.exe.c:82800] */
void FUN_1400f5470(undefined8 param_1,void *param_2,longlong param_3)

{
  void *pvVar1;
  
  pvVar1 = param_2;
  if ((0xfff < (ulonglong)(param_3 << 7)) &&
     (pvVar1 = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)pvVar1)))) {
                    // WARNING: Subroutine does not return
    _invalid_parameter_noinfo_noreturn();
  }
  thunk_FUN_140e3676c(pvVar1);
  return;
}


/* [VA: 0x1400f54f0 | MOBILeditForensic.exe.c:82818] */
void FUN_1400f54f0(longlong *param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t _Size;
  void *_Dst;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1 >> 7;
  if (0x80 < uVar2) {
    param_1[1] = lVar1 + 0x4000;
    return;
  }
  if (uVar2 < 0x80) {
    if ((ulonglong)(param_1[2] - lVar1 >> 7) < 0x80) {
      FUN_1400f5600(param_1);
      return;
    }
    if (0x80 - uVar2 != 0) {
      _Size = (0x80 - uVar2) * 0x80;
      memset(_Dst,0,_Size);
      _Dst = (void *)((longlong)_Dst + _Size);
    }
    param_1[1] = (longlong)_Dst;
  }
  return;
}


/* [VA: 0x1400f5600 | MOBILeditForensic.exe.c:82850] */
void FUN_1400f5600(longlong *param_1)

{
  void *pvVar1;
  longlong lVar2;
  ulonglong uVar3;
  size_t sVar4;
  void *pvVar5;
  void *_Dst;
  longlong lVar6;
  
  lVar6 = param_1[1] - *param_1 >> 7;
  uVar3 = param_1[2] - *param_1 >> 7;
  if (0x1ffffffffffffff - (uVar3 >> 1) < uVar3) {
    uVar3 = 0xffffffffffffff80;
    sVar4 = 0xffffffffffffffa7;
LAB_1400f56a0:
    lVar2 = FUN_140e361a4(sVar4);
    if (lVar2 == 0) goto LAB_1400f5760;
    _Dst = (void *)(lVar2 + 0x27U & 0xffffffffffffffe0);
    *(longlong *)((longlong)_Dst - 8) = lVar2;
  }
  else {
    uVar3 = (uVar3 >> 1) + uVar3;
    if (uVar3 < 0x80) {
      uVar3 = 0x4000;
      sVar4 = 0x4027;
      goto LAB_1400f56a0;
    }
    if (0x1ffffffffffffff < uVar3) {
LAB_1400f5767:
                    // WARNING: Subroutine does not return
      FUN_1400eab20();
    }
    uVar3 = uVar3 * 0x80;
    if (uVar3 == 0) {
      _Dst = (void *)0x0;
    }
    else {
      if (0xfff < uVar3) {
        sVar4 = uVar3 + 0x27;
        if (sVar4 <= uVar3) goto LAB_1400f5767;
        goto LAB_1400f56a0;
      }
      _Dst = (void *)FUN_140e361a4(uVar3);
    }
  }
  lVar2 = 0x80 - lVar6;
  if (lVar2 != 0) {
    memset((void *)(lVar6 * 0x80 + (longlong)_Dst),0,lVar2 * 0x80);
  }
  memmove(_Dst,(void *)*param_1,param_1[1] - *param_1);
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar5 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffff80U)) &&
       (pvVar5 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar5)))) {
LAB_1400f5760:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar5);
  }
  *param_1 = (longlong)_Dst;
  param_1[1] = (longlong)_Dst + 0x4000;
  param_1[2] = uVar3 + (longlong)_Dst;
  return;
}


/* [VA: 0x1400f5770 | MOBILeditForensic.exe.c:82922] */
void * FUN_1400f5770(void *param_1,longlong param_2)

{
  if (param_2 != 0) {
    memset(param_1,0,param_2 * 0x80);
    return (void *)(param_2 * 0x80 + (longlong)param_1);
  }
  return param_1;
}


/* [VA: 0x1400f57e0 | MOBILeditForensic.exe.c:82934] */
void FUN_1400f57e0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}


/* [VA: 0x1400f5800 | MOBILeditForensic.exe.c:82943] */
void FUN_1400f5800(longlong *param_1,longlong param_2,undefined8 param_3,longlong param_4)

{
  void *pvVar1;
  void *pvVar2;
  
  pvVar1 = (void *)*param_1;
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xffffffffffffff80U)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
  }
  *param_1 = param_2;
  param_1[1] = param_2 + 0x4000;
  param_1[2] = param_4 * 0x80 + param_2;
  return;
}


/* [VA: 0x1400f5920 | MOBILeditForensic.exe.c:82968] */
ulonglong FUN_1400f5920(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  
  if (*param_2 < 0x200000000000000) {
    sVar3 = *param_2 * 0x80;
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


/* [VA: 0x1400f59a0 | MOBILeditForensic.exe.c:83001] */
longlong FUN_1400f59a0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (longlong)param_3 + (param_2 - (longlong)param_1 & 0xffffffffffffff80U);
}


/* [VA: 0x1400f5a10 | MOBILeditForensic.exe.c:83010] */
ulonglong FUN_1400f5a10(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (param_2 < 0x200000000000000) {
    uVar2 = param_2 * 0x80;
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


/* [VA: 0x1400f5aa0 | MOBILeditForensic.exe.c:83042] */
longlong FUN_1400f5aa0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x1400f5b60 | MOBILeditForensic.exe.c:83051] */
longlong FUN_1400f5b60(ulonglong param_1)

{
  if (param_1 < 0x200000000000000) {
    return param_1 << 7;
  }
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x1400f5c90 | MOBILeditForensic.exe.c:83063] */
undefined8 FUN_1400f5c90(undefined8 *param_1,undefined8 param_2,undefined8 *param_3)

{
  undefined8 uVar1;
  longlong lVar2;
  int *piVar3;
  
  if (param_1 != (undefined8 *)0x0) {
    if (param_3 != (undefined8 *)0x0) {
      lVar2 = 4;
      do {
        uVar1 = param_3[1];
        *param_1 = *param_3;
        param_1[1] = uVar1;
        uVar1 = param_3[3];
        param_1[2] = param_3[2];
        param_1[3] = uVar1;
        uVar1 = param_3[5];
        param_1[4] = param_3[4];
        param_1[5] = uVar1;
        uVar1 = param_3[7];
        param_1[6] = param_3[6];
        param_1[7] = uVar1;
        uVar1 = param_3[9];
        param_1[8] = param_3[8];
        param_1[9] = uVar1;
        uVar1 = param_3[0xb];
        param_1[10] = param_3[10];
        param_1[0xb] = uVar1;
        uVar1 = param_3[0xd];
        param_1[0xc] = param_3[0xc];
        param_1[0xd] = uVar1;
        uVar1 = param_3[0xf];
        param_1[0xe] = param_3[0xe];
        param_1[0xf] = uVar1;
        lVar2 = lVar2 + -1;
        param_1 = param_1 + 0x10;
        param_3 = param_3 + 0x10;
      } while (lVar2 != 0);
      return 0;
    }
    memset(param_1,0,0x200);
  }
  piVar3 = _errno();
  *piVar3 = 0x16;
  _invalid_parameter_noinfo();
  return 0x16;
}


/* [VA: 0x1400f5d30 | MOBILeditForensic.exe.c:83114] */
undefined8 * FUN_1400f5d30(undefined8 *param_1,undefined8 param_2,undefined8 param_3)

{
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = rapidxml_ns::parse_error::vftable;
  param_1[3] = param_2;
  param_1[4] = param_3;
  return param_1;
}


/* [VA: 0x1400f5d50 | MOBILeditForensic.exe.c:83127] */
undefined8 FUN_1400f5d50(longlong param_1)

{
  return *(undefined8 *)(param_1 + 0x18);
}


/* [VA: 0x1400f5d60 | MOBILeditForensic.exe.c:83135] */
undefined8 * FUN_1400f5d60(undefined8 *param_1,ulonglong param_2)

{
  *param_1 = std::exception::vftable;
  __std_exception_destroy(param_1 + 1);
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1400f5dd0 | MOBILeditForensic.exe.c:83148] */
undefined8 * FUN_1400f5dd0(undefined8 *param_1,undefined8 param_2)

{
  ulonglong *puVar1;
  void *pvVar2;
  longlong lVar3;
  ulonglong uVar4;
  
  param_1[1] = param_2;
  *(undefined2 *)(param_1 + 2) = 0;
  param_1[0x43] = 0;
  param_1[0x44] = 0;
  param_1[0x45] = 0;
  param_1[0x46] = 0;
  *param_1 = firehose::CFirehose::vftable;
  *(undefined4 *)(param_1 + 0x47) = 0x636d6d65;
  *(undefined1 *)((longlong)param_1 + 0x23c) = 0;
  *(undefined4 *)((longlong)param_1 + 0x23d) = 0;
  *(undefined2 *)((longlong)param_1 + 0x241) = 0x100;
  *(undefined4 *)((longlong)param_1 + 0x244) = 0x100000;
  *(undefined4 *)(param_1 + 0x49) = 4;
  *(undefined1 *)((longlong)param_1 + 0x24c) = 0;
  memset((void *)((longlong)param_1 + 0x24d),0,0xff);
  *(undefined4 *)((longlong)param_1 + 0x34c) = 0x100000;
  puVar1 = param_1 + 0x6a;
  *puVar1 = 0;
  param_1[0x6b] = 0;
  param_1[0x6c] = 0;
  FUN_1400e35d0(puVar1,0x100000);
  pvVar2 = (void *)*puVar1;
  memset(pvVar2,0,0x100000);
  param_1[0x6b] = (longlong)pvVar2 + 0x100000;
  param_1[0x6d] = 0;
  param_1[0x6e] = 0;
  param_1[0x6f] = 0;
  lVar3 = FUN_140e361a4(0x100027);
  if (lVar3 != 0) {
    uVar4 = lVar3 + 0x27U & 0xffffffffffffffe0;
    *(longlong *)(uVar4 - 8) = lVar3;
    param_1[0x6d] = uVar4;
    param_1[0x6f] = uVar4 + 0x100000;
    pvVar2 = (void *)param_1[0x6d];
    memset(pvVar2,0,0x100000);
    param_1[0x6e] = (longlong)pvVar2 + 0x100000;
    param_1[0x70] = param_1[0x6d];
    param_1[0x71] = 0;
    return param_1;
  }
                    // WARNING: Subroutine does not return
  _invalid_parameter_noinfo_noreturn();
}


/* [VA: 0x1400f5f60 | MOBILeditForensic.exe.c:83202] */
undefined4 * FUN_1400f5f60(undefined4 *param_1)

{
  *param_1 = 0x636d6d65;
  *(undefined1 *)(param_1 + 1) = 0;
  *(undefined4 *)((longlong)param_1 + 5) = 0;
  *(undefined2 *)((longlong)param_1 + 9) = 0x100;
  param_1[3] = 0x100000;
  param_1[4] = 4;
  *(undefined1 *)(param_1 + 5) = 0;
  memset((void *)((longlong)param_1 + 0x15),0,0xff);
  return param_1;
}


/* [VA: 0x1400f5fc0 | MOBILeditForensic.exe.c:83218] */
undefined8 * FUN_1400f5fc0(undefined8 *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  *param_1 = firehose::CFirehose::vftable;
  pvVar1 = (void *)param_1[0x6d];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0x6f] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1400f60c3;
    thunk_FUN_140e3676c(pvVar2);
    param_1[0x6d] = 0;
    param_1[0x6e] = 0;
    param_1[0x6f] = 0;
  }
  pvVar1 = (void *)param_1[0x6a];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0x6c] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_1400f60c3:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    param_1[0x6a] = 0;
    param_1[0x6b] = 0;
    param_1[0x6c] = 0;
  }
  param_1[1] = 0;
  *param_1 = protocol::CProtocol::vftable;
  FUN_1400f49f0((longlong)(param_1 + 2));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1400f60d0 | MOBILeditForensic.exe.c:83262] */
void FUN_1400f60d0(undefined8 *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  *param_1 = firehose::CFirehose::vftable;
  pvVar1 = (void *)param_1[0x6d];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0x6f] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_1400f61b0;
    thunk_FUN_140e3676c(pvVar2);
    param_1[0x6d] = 0;
    param_1[0x6e] = 0;
    param_1[0x6f] = 0;
  }
  pvVar1 = (void *)param_1[0x6a];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0x6c] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_1400f61b0:
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    param_1[0x6a] = 0;
    param_1[0x6b] = 0;
    param_1[0x6c] = 0;
  }
  param_1[1] = 0;
  *param_1 = protocol::CProtocol::vftable;
  FUN_1400f49f0((longlong)(param_1 + 2));
  return;
}


/* [VA: 0x1400f61c0 | MOBILeditForensic.exe.c:83303] */
bool FUN_1400f61c0(longlong param_1)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  undefined8 *local_res8 [4];
  char local_48 [64];
  
  FUN_1400eefa0(*(undefined8 **)(param_1 + 8));
  builtin_strncpy(local_48,"<?xml version=\"1.0\"  encoding=\"UTF-8\" ?><data><nop/></data>",0x3c);
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                         ,0x25);
  pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Writing xml:\n");
  QTextStream::operator<<(pQVar3,local_48);
  if (local_res8[0] != (undefined8 *)0x0) {
    (**(code **)*local_res8[0])(local_res8[0],1);
  }
  uVar4 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),local_48,0x3c);
  if (uVar4 != 0x3c) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                           ,0x28);
    QTextStream::operator<<((QTextStream *)*puVar2,"Failed to send xml.");
    if (local_res8[0] != (undefined8 *)0x0) {
      (**(code **)*local_res8[0])(local_res8[0],1);
    }
    return false;
  }
  uVar5 = FUN_1400f7960(param_1,(void *)0x0,1);
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res8,4,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                         ,0x2d);
  pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Nop status: ");
  QTextStream::operator<<(pQVar3,(int)uVar5);
  if (local_res8[0] != (undefined8 *)0x0) {
    (**(code **)*local_res8[0])(local_res8[0],1);
  }
  return (int)uVar5 == 0;
}


/* [VA: 0x1400f6370 | MOBILeditForensic.exe.c:83352] */
void FUN_1400f6370(longlong param_1)

{
  longlong lVar1;
  undefined8 *puVar2;
  undefined8 *local_res8 [4];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res8,4,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                         ,0x33);
  QTextStream::operator<<((QTextStream *)*puVar2,"Connecting to programmer.");
  if (local_res8[0] != (undefined8 *)0x0) {
    (**(code **)*local_res8[0])(local_res8[0],1);
  }
  FUN_1400f6bf0(param_1,(void *)(param_1 + 0x238));
  return;
}


/* [VA: 0x1400f63e0 | MOBILeditForensic.exe.c:83373] */
ulonglong FUN_1400f63e0(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  undefined8 *local_res18 [2];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                         ,0x3a);
  pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Not available.");
  if (local_res18[0] != (undefined8 *)0x0) {
    pQVar3 = (QTextStream *)(**(code **)*local_res18[0])(local_res18[0],1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}


/* [VA: 0x1400f6440 | MOBILeditForensic.exe.c:83394] */
bool FUN_1400f6440(longlong param_1)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  ulonglong uVar3;
  undefined8 *local_res8 [4];
  char local_58 [80];
  
  builtin_strncpy(local_58,
                  "<?xml version=\"1.0\"  encoding=\"UTF-8\" ?><data><power value=\"reset\"/></data>"
                  ,0x4c);
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                         ,0x45);
  this = QTextStream::operator<<((QTextStream *)*puVar2,"Writing xml:\n");
  QTextStream::operator<<(this,local_58);
  if (local_res8[0] != (undefined8 *)0x0) {
    (**(code **)*local_res8[0])(local_res8[0],1);
  }
  uVar3 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),local_58,0x4c);
  return uVar3 == 0x4c;
}


/* [VA: 0x1400f6520 | MOBILeditForensic.exe.c:83422] */
undefined8 FUN_1400f6520(longlong param_1)

{
  char *_Str1;
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *this;
  undefined8 *local_res8 [4];
  
  _Str1 = (char *)(param_1 + 0x238);
  iVar1 = _stricmp(_Str1,"ufs");
  if (iVar1 == 0) {
    return 0x1000;
  }
  iVar1 = _stricmp(_Str1,"emmc");
  if (iVar1 != 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                           ,0x53);
    this = QTextStream::operator<<((QTextStream *)*puVar3,"Unknown memory name: ");
    QTextStream::operator<<(this,_Str1);
    if (local_res8[0] != (undefined8 *)0x0) {
      (**(code **)*local_res8[0])(local_res8[0],1);
    }
  }
  return 0x200;
}


/* [VA: 0x1400f65d0 | MOBILeditForensic.exe.c:83454] */
longlong FUN_1400f65d0(longlong *param_1,char *param_2,longlong *param_3,longlong param_4,
                      undefined8 *param_5,byte param_6)

{
  byte bVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  
  bVar1 = param_6;
  param_1[0x46] = 0;
  puVar3 = param_5;
  do {
    if ((longlong)puVar3 < 1) {
LAB_1400f66c1:
      return param_1[0x46];
    }
    if (*param_2 != '\0') {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&param_5,4,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,99);
      QTextStream::operator<<((QTextStream *)*puVar3,"User canceled download.");
      if (param_5 != (undefined8 *)0x0) {
        (**(code **)*param_5)(param_5,1);
      }
      goto LAB_1400f66c1;
    }
    puVar4 = puVar3;
    if ((undefined8 *)0x8000 < puVar3) {
      puVar4 = (undefined8 *)0x8000;
    }
    lVar2 = FUN_1400f66f0(param_1,param_3,param_4,(ulonglong)puVar4,bVar1);
    if (lVar2 == 0) {
      return 0;
    }
    param_4 = param_4 + (longlong)puVar4;
    puVar3 = (undefined8 *)((longlong)puVar3 - (longlong)puVar4);
  } while( true );
}



// WARNING: Function: __chkstk replaced with injection: alloca_probe


/* [VA: 0x1400f66f0 | MOBILeditForensic.exe.c:83499] */
longlong FUN_1400f66f0(longlong *param_1,longlong *param_2,longlong param_3,ulonglong param_4,
                      byte param_5)

{
  void *pvVar1;
  longlong *plVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  size_t sVar6;
  longlong lVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  longlong *plVar10;
  longlong lVar11;
  ulonglong uVar12;
  undefined8 uVar13;
  void *pvVar14;
  undefined **ppuVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  undefined8 *local_res8;
  longlong *local_res10;
  undefined1 local_4058;
  undefined7 uStack_4057;
  undefined8 local_4048;
  ulonglong uStack_4040;
  wchar_t local_4038 [8188];
  undefined8 uStack_40;
  
  uStack_40 = 0x1400f6717;
  local_res10 = param_2;
  sVar6 = FUN_1400f73f0((longlong)param_1,(undefined1 *)param_1[0x6a],param_1[0x6b] - param_1[0x6a],
                        0);
  if (sVar6 != 0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res8,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                           ,0x77);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Unprocessed data:\n");
    plVar10 = FUN_14036e150((longlong *)&local_4058,param_1[0x6a],sVar6);
    if (0xf < (ulonglong)plVar10[3]) {
      plVar10 = (longlong *)*plVar10;
    }
    QTextStream::operator<<(pQVar9,(char *)plVar10);
    if (0xf < uStack_4040) {
      pvVar1 = (void *)CONCAT71(uStack_4057,local_4058);
      pvVar14 = pvVar1;
      if ((0xfff < uStack_4040 + 1) &&
         (pvVar14 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar14)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar14);
    }
    local_4048 = 0;
    uStack_4040 = 0xf;
    local_4058 = 0;
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
  }
  uVar4 = (**(code **)(*param_1 + 0x28))(param_1);
  uVar17 = (ulonglong)uVar4;
  lVar7 = param_1[0x6a];
  ppuVar15 = &PTR_143021428;
  if (param_3 < 0) {
    ppuVar15 = (undefined **)"NUM_DISK_SECTORS";
  }
  iVar5 = FID_conflict_sprintf_s
                    (local_4038,0x4000,
                     (wchar_t *)
                     "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><data><read SECTOR_SIZE_IN_BYTES=\"%u\" num_partition_sectors=\"%lli\" physical_partition_number=\"%i\" start_sector=\"%s%lli\"/></data>"
                     ,uVar17,param_4,(uint)param_5,ppuVar15,param_3);
  if (iVar5 < 0) {
    lVar7 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar7,&local_res8,1,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                           ,0x8b);
    QTextStream::operator<<((QTextStream *)*puVar8,"Error: internal.");
  }
  else {
    lVar11 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar11,&local_res8,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                           ,0x8f);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Writing xml:\n");
    QTextStream::operator<<(pQVar9,(char *)local_4038);
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    uVar12 = FUN_140100c90(*(undefined8 **)param_1[1],local_4038,(longlong)iVar5);
    if (uVar12 == (longlong)iVar5) {
      local_res8 = (undefined8 *)&DAT_00000005;
      FUN_1400f2f50((longlong *)&local_res8);
      uVar12 = FUN_1400f7960((longlong)param_1,(void *)0x0,2);
      plVar10 = local_res10;
      if ((uVar12 & 0xfffffffd) != 0) {
        lVar11 = FUN_1400e1f80();
        puVar8 = FUN_140565240(lVar11,&local_res8,3,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                               ,0x99);
        pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Unexpected status returned: ");
        QTextStream::operator<<(pQVar9,(int)uVar12);
        plVar10 = local_res10;
        if (local_res8 != (undefined8 *)0x0) {
          (**(code **)*local_res8)();
          plVar10 = local_res10;
        }
      }
      while( true ) {
        plVar2 = local_res10;
        local_res10 = plVar10;
        if (param_4 == 0) {
          local_res8 = (undefined8 *)&DAT_00000005;
          FUN_1400f2f50((longlong *)&local_res8);
          uVar13 = FUN_1400f7960((longlong)param_1,(void *)0x0,2);
          iVar5 = (int)uVar13;
          if ((iVar5 != 0) && (iVar5 != 2)) {
            lVar7 = FUN_1400e1f80();
            puVar8 = FUN_140565240(lVar7,&local_res8,3,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                                   ,0xbc);
            pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Unexpected status returned: ");
            QTextStream::operator<<(pQVar9,iVar5);
            if (local_res8 != (undefined8 *)0x0) {
              (**(code **)*local_res8)(local_res8,1);
            }
          }
          return param_1[0x46];
        }
        uVar12 = (ulonglong)(int)*(uint *)((longlong)param_1 + 0x34c);
        if (param_4 < (ulonglong)*(uint *)((longlong)param_1 + 0x34c) / (ulonglong)uVar4) {
          uVar12 = uVar17 * param_4;
        }
        uVar16 = 0;
        if (uVar12 != 0) {
          do {
            sVar6 = FUN_1400f73f0((longlong)param_1,(undefined1 *)(uVar16 + lVar7),uVar12 - uVar16,0
                                 );
            if (sVar6 == 0) {
              lVar7 = FUN_1400e1f80();
              puVar8 = FUN_140565240(lVar7,&local_res8,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                                     ,0xaa);
              QTextStream::operator<<((QTextStream *)*puVar8,"No bytes to read.");
              goto LAB_1400f6b08;
            }
            uVar16 = uVar16 + sVar6;
          } while (uVar16 < uVar12);
        }
        cVar3 = FUN_14124f900(plVar2);
        if (cVar3 == '\0') break;
        param_1[0x46] = param_1[0x46] + uVar12;
        param_4 = param_4 - uVar12 / uVar17;
        plVar10 = local_res10;
        local_res10 = plVar2;
      }
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,0xb2);
      QTextStream::operator<<((QTextStream *)*puVar8,"Failed to store bytes.");
    }
    else {
      lVar7 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar7,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,0x92);
      QTextStream::operator<<((QTextStream *)*puVar8,"Failed to send xml.");
    }
  }
LAB_1400f6b08:
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  return 0;
}



// WARNING: Function: __chkstk replaced with injection: alloca_probe


/* [VA: 0x1400f6bf0 | MOBILeditForensic.exe.c:83683] */
ulonglong FUN_1400f6bf0(longlong param_1,void *param_2)

{
  void *pvVar1;
  BOOL BVar2;
  DWORD DVar3;
  DWORD DVar4;
  longlong lVar5;
  undefined8 *puVar6;
  QTextStream *pQVar7;
  size_t sVar8;
  longlong *plVar9;
  ulonglong uVar10;
  undefined8 uVar11;
  void *pvVar12;
  ulonglong uVar13;
  __uint64 _Var14;
  uint local_res10;
  undefined4 uStackX_14;
  DWORD local_res18;
  undefined4 uStackX_1c;
  undefined8 *local_res20;
  undefined8 in_stack_ffffffffffffbf38;
  undefined4 uVar15;
  undefined1 local_4098;
  undefined7 uStack_4097;
  undefined8 local_4088;
  ulonglong uStack_4080;
  undefined8 *local_4078;
  undefined8 *local_4070;
  undefined8 *local_4068;
  undefined8 *local_4060;
  undefined8 *local_4058;
  undefined8 *local_4050;
  longlong local_4048 [2];
  wchar_t local_4038 [8188];
  undefined8 uStack_40;
  
  uVar15 = (undefined4)((ulonglong)in_stack_ffffffffffffbf38 >> 0x20);
  uStack_40 = 0x1400f6c12;
  if (param_2 == (void *)0x0) {
    lVar5 = FUN_1400e1f80();
    puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                           ,0xc4);
    pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Invalid configuration.");
  }
  else {
    sVar8 = FUN_1400f73f0(param_1,*(undefined1 **)(param_1 + 0x350),
                          *(longlong *)(param_1 + 0x358) -
                          (longlong)*(undefined1 **)(param_1 + 0x350),0);
    if (sVar8 != 0) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,0xcb);
      pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Unprocessed data:\n");
      plVar9 = FUN_14036e150((longlong *)&local_4098,*(longlong *)(param_1 + 0x350),sVar8);
      if (0xf < (ulonglong)plVar9[3]) {
        plVar9 = (longlong *)*plVar9;
      }
      QTextStream::operator<<(pQVar7,(char *)plVar9);
      if (0xf < uStack_4080) {
        pvVar1 = (void *)CONCAT71(uStack_4097,local_4098);
        pvVar12 = pvVar1;
        if ((0xfff < uStack_4080 + 1) &&
           (pvVar12 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar12);
      }
      local_4088 = 0;
      uStack_4080 = 0xf;
      local_4098 = 0;
      puVar6 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
      if (puVar6 != (undefined8 *)0x0) {
        (**(code **)*puVar6)(puVar6,1);
      }
    }
    local_res10 = FID_conflict_sprintf_s
                            (local_4038,0x4000,
                             (wchar_t *)
                             "<?xml version=\"1.0\"  encoding=\"UTF-8\" ?><data><configure MemoryName=\"%s\" ZLPAwareHost=\"%i\" SkipStorageInit=\"%i\" SkipWrite=\"%i\" MaxPayloadSizeToTargetInBytes=\"%i\" AckRawDataEveryNumPackets=\"%i\"/></data>"
                             ,param_2,CONCAT44(uVar15,(uint)*(byte *)((longlong)param_2 + 10)),
                             (uint)*(byte *)((longlong)param_2 + 9),
                             (uint)*(byte *)((longlong)param_2 + 8),*(undefined4 *)(param_1 + 0x34c)
                             ,*(undefined4 *)((longlong)param_2 + 0x10));
    uVar13 = (ulonglong)(int)local_res10;
    if ((int)local_res10 < 0) {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,1,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,0xde);
      pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Error: internal.");
    }
    else {
      lVar5 = FUN_1400e1f80();
      puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res18,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,0xe1);
      pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Writing xml:\n");
      QTextStream::operator<<(pQVar7,(char *)local_4038);
      puVar6 = (undefined8 *)CONCAT44(uStackX_1c,local_res18);
      if (puVar6 != (undefined8 *)0x0) {
        (**(code **)*puVar6)(puVar6,1);
      }
      uVar10 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),local_4038,uVar13);
      if (uVar10 == uVar13) {
        _Var14 = 1;
        uVar13 = (ulonglong)local_res10;
        do {
          uVar11 = FUN_1400f7960(param_1,param_2,1);
          if ((int)uVar11 == 0) {
            sVar8 = FUN_1400f73f0(param_1,*(undefined1 **)(param_1 + 0x350),
                                  (longlong)*(int *)(param_1 + 0x34c),0);
            pQVar7 = (QTextStream *)0x0;
            if (sVar8 != 0) {
              lVar5 = FUN_1400e1f80();
              puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,5,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                                     ,0x107);
              pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Unprocessed data:\n");
              plVar9 = FUN_14036e150((longlong *)&local_4098,*(longlong *)(param_1 + 0x350),sVar8);
              if (0xf < (ulonglong)plVar9[3]) {
                plVar9 = (longlong *)*plVar9;
              }
              pQVar7 = QTextStream::operator<<(pQVar7,(char *)plVar9);
              if (0xf < uStack_4080) {
                pvVar1 = (void *)CONCAT71(uStack_4097,local_4098);
                pvVar12 = pvVar1;
                if ((0xfff < uStack_4080 + 1) &&
                   (pvVar12 = *(void **)((longlong)pvVar1 + -8),
                   0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
                  _invalid_parameter_noinfo_noreturn();
                }
                pQVar7 = (QTextStream *)thunk_FUN_140e3676c(pvVar12);
              }
              local_4088 = 0;
              uStack_4080 = 0xf;
              local_4098 = 0;
              puVar6 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
              if (puVar6 != (undefined8 *)0x0) {
                pQVar7 = (QTextStream *)(**(code **)*puVar6)(puVar6,1);
              }
            }
            return CONCAT71((int7)((ulonglong)pQVar7 >> 8),1);
          }
          if ((int)uVar11 == 1) {
            uVar11 = FUN_1400f6bf0(param_1,param_2);
            return uVar11;
          }
          if (_Var14 == 3) {
            lVar5 = FUN_1400e1f80();
            puVar6 = FUN_140565240(lVar5,&local_res20,5,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                                   ,0xf6);
            pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Writing xml:\n");
            QTextStream::operator<<(pQVar7,(char *)local_4038);
            if (local_res20 != (undefined8 *)0x0) {
              (**(code **)*local_res20)(local_res20,1);
            }
            puVar6 = (undefined8 *)**(longlong **)(param_1 + 8);
            if (*(char *)(puVar6 + 0x11) == '\0') {
LAB_1400f7197:
              uVar10 = 0;
            }
            else {
              ResetEvent((HANDLE)puVar6[0x10]);
              local_res18 = 0;
              BVar2 = WriteFile((HANDLE)*puVar6,local_4038,local_res10,&local_res18,
                                (LPOVERLAPPED)(puVar6 + 0xd));
              DVar3 = GetLastError();
              if (*(int *)(puVar6 + 3) == 0) {
                DVar4 = DVar3;
                if (BVar2 != 0) {
                  DVar4 = 0;
                }
                if (((DVar4 != 0x6f8) && (DVar4 != 8)) && (DVar4 != 0x3e3)) {
                  if ((DVar4 == 0) || (DVar4 == 0x3e5)) {
                    uVar13 = (ulonglong)local_res10;
                    goto LAB_1400f71f5;
                  }
                  lVar5 = FUN_1400e1f80();
                  puVar6 = FUN_140565240(lVar5,&local_4060,2,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                         ,0x184);
                  pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"\'WriteFile\' failed: ");
                  QTextStream::operator<<(pQVar7,DVar3);
                  if (local_4060 != (undefined8 *)0x0) {
                    (**(code **)*local_4060)(local_4060,1);
                  }
                }
LAB_1400f7191:
                uVar13 = (ulonglong)local_res10;
                goto LAB_1400f7197;
              }
              if (((BVar2 == 0) && (DVar3 != 0)) && (DVar3 != 0x3e5)) {
                lVar5 = FUN_1400e1f80();
                puVar6 = FUN_140565240(lVar5,&local_4078,2,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                       ,0x167);
                pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"\'WriteFile\' failed: ");
                QTextStream::operator<<(pQVar7,DVar3);
                puVar6 = local_4078;
LAB_1400f6ff1:
                if (puVar6 != (undefined8 *)0x0) {
                  (**(code **)*puVar6)(puVar6,1);
                }
                goto LAB_1400f7191;
              }
              BVar2 = GetOverlappedResult((HANDLE)*puVar6,(LPOVERLAPPED)(puVar6 + 0xd),&local_res18,
                                          1);
              if (BVar2 == 0) {
                DVar3 = GetLastError();
                lVar5 = FUN_1400e1f80();
                puVar6 = FUN_140565240(lVar5,&local_4070,2,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                       ,0x16f);
                pQVar7 = QTextStream::operator<<
                                   ((QTextStream *)*puVar6,"\'GetOverlappedResult\' failed: ");
                QTextStream::operator<<(pQVar7,DVar3);
                puVar6 = local_4070;
                goto LAB_1400f6ff1;
              }
              DVar3 = GetLastError();
              uVar10 = (ulonglong)local_res18;
              if (DVar3 == 0x3e3) {
                uVar13 = (ulonglong)local_res10;
              }
              else {
                uVar13 = (ulonglong)(int)local_res10;
                if (uVar10 != uVar13) {
                  lVar5 = FUN_1400e1f80();
                  puVar6 = FUN_140565240(lVar5,&local_4068,3,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                         ,0x177);
                  pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"write timeout. err: ");
                  QTextStream::operator<<(pQVar7,DVar3);
                  if (local_4068 != (undefined8 *)0x0) {
                    (**(code **)*local_4068)(local_4068,1);
                  }
                }
                uVar10 = (ulonglong)local_res18;
              }
            }
            if (uVar10 != (longlong)(int)uVar13) {
              lVar5 = FUN_1400e1f80();
              puVar6 = FUN_140565240(lVar5,&local_4058,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                                     ,0xf9);
              QTextStream::operator<<((QTextStream *)*puVar6,"Failed to send xml.");
              if (local_4058 != (undefined8 *)0x0) {
                (**(code **)*local_4058)(local_4058,1);
              }
            }
          }
LAB_1400f71f5:
          lVar5 = FUN_1400e1f80();
          puVar6 = FUN_140565240(lVar5,&local_4050,4,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                                 ,0xfc);
          pQVar7 = QTextStream::operator<<
                             ((QTextStream *)*puVar6,"Firehose connect failed. Retry: ");
          QTextStream::operator<<(pQVar7,_Var14);
          if (local_4050 != (undefined8 *)0x0) {
            (**(code **)*local_4050)(local_4050,1);
          }
          local_4048[0] = _Var14 * 0x4e2;
          FUN_1400f2f50(local_4048);
          _Var14 = _Var14 + 1;
        } while (_Var14 < 6);
        lVar5 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                               ,0x101);
        pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Max retry reached.");
      }
      else {
        lVar5 = FUN_1400e1f80();
        puVar6 = FUN_140565240(lVar5,(undefined8 *)&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                               ,0xe4);
        pQVar7 = QTextStream::operator<<((QTextStream *)*puVar6,"Failed to send xml.");
      }
    }
  }
  puVar6 = (undefined8 *)CONCAT44(uStackX_14,local_res10);
  if (puVar6 != (undefined8 *)0x0) {
    pQVar7 = (QTextStream *)(**(code **)*puVar6)(puVar6,1);
  }
  return (ulonglong)pQVar7 & 0xffffffffffffff00;
}


/* [VA: 0x1400f73f0 | MOBILeditForensic.exe.c:83981] */
size_t FUN_1400f73f0(longlong param_1,undefined1 *param_2,ulonglong param_3,ulonglong param_4)

{
  size_t _Size;
  ulonglong *puVar1;
  undefined1 uVar2;
  LPVOID pvVar3;
  void *pvVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 extraout_var;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  longlong *plVar9;
  ulonglong uVar10;
  longlong lVar11;
  int *piVar12;
  undefined4 extraout_var_01;
  void *pvVar13;
  ulonglong uVar14;
  undefined8 *local_res10;
  undefined8 *local_res18 [2];
  undefined8 *local_98 [2];
  undefined8 *local_88;
  undefined8 *local_80;
  undefined8 *local_78;
  undefined1 local_70;
  undefined8 *local_68;
  undefined1 local_60;
  undefined1 local_58;
  undefined7 uStack_57;
  undefined8 local_48;
  ulonglong local_40;
  undefined4 extraout_var_00;
  
  uVar14 = 0;
  puVar1 = (ulonglong *)(param_1 + 0x388);
  if ((param_4 & 1) != 0) {
    local_res10 = (undefined8 *)0x0;
    do {
      puVar7 = (undefined8 *)(param_1 + 0x380);
      uVar10 = *puVar1;
      while ((uVar10 != 0 && (uVar14 < param_3))) {
        uVar2 = *(undefined1 *)*puVar7;
        *puVar7 = (undefined1 *)*puVar7 + 1;
        *param_2 = uVar2;
        uVar14 = uVar14 + 1;
        if ((6 < param_3) && (iVar5 = strncmp(param_2 + -6,"</data>",7), iVar5 == 0)) {
          *puVar1 = *puVar1 - 1;
          return uVar14;
        }
        *puVar1 = *puVar1 - 1;
        uVar10 = *puVar1;
        param_2 = param_2 + 1;
      }
      memset(*(void **)(param_1 + 0x368),0,
             *(longlong *)(param_1 + 0x370) - (longlong)*(void **)(param_1 + 0x368));
      pvVar3 = *(LPVOID *)(param_1 + 0x368);
      *puVar7 = pvVar3;
      uVar6 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),pvVar3,
                            *(longlong *)(param_1 + 0x370) - (longlong)pvVar3);
      *puVar1 = CONCAT44(extraout_var,uVar6);
      if (DAT_143676a10 == (undefined8 *)0x0) {
        local_78 = &DAT_143676a68;
        local_70 = 1;
        EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        if (DAT_143676a10 == (undefined8 *)0x0) {
          local_88 = (undefined8 *)FUN_140e361a4(0x58);
          DAT_143676a10 = FUN_1405643d0(local_88);
          DAT_143676a90 = 1;
        }
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      }
      puVar7 = FUN_140565240((longlong)DAT_143676a10,local_res18,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,299);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Packet read:\n");
      plVar9 = FUN_14036e150((longlong *)&local_58,*(longlong *)(param_1 + 0x368),*puVar1);
      if (0xf < (ulonglong)plVar9[3]) {
        plVar9 = (longlong *)*plVar9;
      }
      QTextStream::operator<<(pQVar8,(char *)plVar9);
      if (0xf < local_40) {
        pvVar4 = (void *)CONCAT71(uStack_57,local_58);
        pvVar13 = pvVar4;
        if ((0xfff < local_40 + 1) &&
           (pvVar13 = *(void **)((longlong)pvVar4 + -8),
           0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar13);
      }
      local_48 = 0;
      local_40 = 0xf;
      local_58 = 0;
      if (local_res18[0] != (undefined8 *)0x0) {
        (**(code **)*local_res18[0])();
      }
      if (*puVar1 == 0) {
        if (DAT_143676a10 == (undefined8 *)0x0) {
          local_68 = &DAT_143676a68;
          local_60 = 1;
          EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
          if (DAT_143676a10 == (undefined8 *)0x0) {
            local_80 = (undefined8 *)FUN_140e361a4(0x58);
            DAT_143676a10 = FUN_1405643d0(local_80);
            DAT_143676a90 = 1;
          }
          LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        }
        puVar7 = FUN_140565240((longlong)DAT_143676a10,local_98,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                               ,0x12d);
        QTextStream::operator<<((QTextStream *)*puVar7,"No data read.");
        if (local_98[0] != (undefined8 *)0x0) {
          (**(code **)*local_98[0])();
        }
      }
      local_res10 = (undefined8 *)((longlong)local_res10 + 1);
    } while (local_res10 < &DAT_00000003);
    return uVar14;
  }
  uVar10 = *puVar1;
  if ((param_4 & 2) != 0) {
    if (uVar10 == 0) {
      memset(*(void **)(param_1 + 0x368),0,
             *(longlong *)(param_1 + 0x370) - (longlong)*(void **)(param_1 + 0x368));
      pvVar3 = *(LPVOID *)(param_1 + 0x368);
      *(LPVOID *)(param_1 + 0x380) = pvVar3;
      uVar6 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),pvVar3,
                            *(longlong *)(param_1 + 0x370) - (longlong)pvVar3);
      uVar10 = CONCAT44(extraout_var_00,uVar6);
      *puVar1 = uVar10;
    }
    if (((4 < uVar10) && (**(int **)(param_1 + 0x368) == 0x6d783f3c)) &&
       ((char)(*(int **)(param_1 + 0x368))[1] == 'l')) {
      while( true ) {
        _Size = uVar14 + 7;
        if (uVar10 < _Size) {
          return 0;
        }
        pvVar13 = *(void **)(param_1 + 0x380);
        if (((*(int *)((longlong)pvVar13 + uVar14) == 0x61642f3c) &&
            (*(short *)((longlong)pvVar13 + uVar14 + 4) == 0x6174)) &&
           (*(char *)((longlong)pvVar13 + uVar14 + 6) == '>')) break;
        uVar14 = uVar14 + 1;
        if (uVar10 <= uVar14) {
          return 0;
        }
      }
      memcpy(param_2,pvVar13,_Size);
      *(ulonglong *)(param_1 + 0x380) = *(longlong *)(param_1 + 0x380) + 7 + uVar14;
      *(ulonglong *)(param_1 + 0x388) = (*(longlong *)(param_1 + 0x388) - uVar14) + -7;
      return _Size;
    }
    return 0;
  }
  if (uVar10 == 0) goto LAB_1400f791b;
  lVar11 = FUN_1400e1f80();
  puVar7 = FUN_140565240(lVar11,&local_res10,4,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                         ,0x150);
  pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Using ");
  pQVar8 = QTextStream::operator<<(pQVar8,*puVar1);
  QTextStream::operator<<(pQVar8," bytes from mbuffer.");
  if (local_res10 != (undefined8 *)0x0) {
    (**(code **)*local_res10)(local_res10,1);
  }
  uVar14 = *puVar1;
  pvVar13 = *(void **)(param_1 + 0x380);
  if (param_3 <= uVar14) {
    *puVar1 = uVar14 - param_3;
    if (param_3 != 0) {
      if (param_2 != (undefined1 *)0x0) {
        if (pvVar13 != (void *)0x0) {
          memcpy(param_2,pvVar13,param_3);
          *(longlong *)(param_1 + 0x380) = *(longlong *)(param_1 + 0x380) + param_3;
          return param_3;
        }
        memset(param_2,0,param_3);
      }
      piVar12 = _errno();
      *piVar12 = 0x16;
      _invalid_parameter_noinfo();
    }
    *(longlong *)(param_1 + 0x380) = *(longlong *)(param_1 + 0x380) + param_3;
    return param_3;
  }
  if (uVar14 != 0) {
    if (param_2 != (undefined1 *)0x0) {
      if (pvVar13 != (void *)0x0) {
        memcpy(param_2,pvVar13,uVar14);
        goto LAB_1400f790e;
      }
      memset(param_2,0,param_3);
    }
    piVar12 = _errno();
    *piVar12 = 0x16;
    _invalid_parameter_noinfo();
  }
LAB_1400f790e:
  uVar14 = *(ulonglong *)(param_1 + 0x388);
  param_2 = param_2 + uVar14;
  param_3 = param_3 - uVar14;
LAB_1400f791b:
  *(undefined8 *)(param_1 + 0x380) = *(undefined8 *)(param_1 + 0x368);
  *(undefined8 *)(param_1 + 0x388) = 0;
  uVar6 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),param_2,param_3);
  return CONCAT44(extraout_var_01,uVar6) + uVar14;
}



// WARNING: Function: __chkstk replaced with injection: alloca_probe


/* [VA: 0x1400f7960 | MOBILeditForensic.exe.c:84197] */
undefined8 FUN_1400f7960(longlong param_1,void *param_2,uint param_3)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  size_t sVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  longlong *plVar7;
  char *pcVar8;
  longlong lVar9;
  void *pvVar10;
  char cVar11;
  ulonglong uVar12;
  void *pvVar13;
  longlong lVar14;
  longlong lVar15;
  undefined1 *_Src;
  byte *pbVar16;
  longlong lVar17;
  char *pcVar18;
  char *pcVar19;
  byte *pbVar20;
  byte *pbVar21;
  char *pcVar22;
  longlong local_res20;
  longlong lStack_10188;
  undefined8 *puStack_10180;
  undefined8 *puStack_10178;
  undefined8 *puStack_10170;
  undefined8 *puStack_10168;
  undefined8 *puStack_10160;
  undefined8 *apuStack_10158 [2];
  undefined8 *puStack_10148;
  undefined1 uStack_10140;
  undefined7 uStack_1013f;
  undefined8 uStack_10130;
  ulonglong uStack_10128;
  undefined8 *puStack_10120;
  undefined8 *puStack_10118;
  undefined8 *puStack_10110;
  undefined1 uStack_10108;
  undefined8 *puStack_10100;
  undefined1 uStack_100f8;
  undefined8 uStack_100d8;
  undefined8 uStack_100d0;
  undefined8 uStack_100c8;
  undefined8 uStack_100c0;
  undefined8 uStack_100a0;
  undefined4 uStack_10098;
  longlong lStack_10090;
  undefined8 uStack_10080;
  undefined1 *puStack_10060;
  undefined1 *puStack_10058;
  undefined8 *puStack_10050;
  undefined1 auStack_10048 [65536];
  undefined8 local_48;
  undefined8 local_40;
  
  local_40 = 0x1400f7984;
  pcVar22 = (char *)0x0;
  do {
    while( true ) {
      sVar4 = FUN_1400f73f0(param_1,*(undefined1 **)(param_1 + 0x350),
                            *(longlong *)(param_1 + 0x358) -
                            (longlong)*(undefined1 **)(param_1 + 0x350),(ulonglong)param_3);
      if (sVar4 == 0) {
        if ((param_3 & 2) == 0) {
          return 0xffffffff;
        }
        return 2;
      }
      if (DAT_143676a10 == (undefined8 *)0x0) {
        puStack_10110 = &DAT_143676a68;
        uStack_10108 = 1;
        EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        if (DAT_143676a10 == (undefined8 *)0x0) {
          puStack_10120 = (undefined8 *)FUN_140e361a4(0x58);
          DAT_143676a10 = FUN_1405643d0(puStack_10120);
          DAT_143676a90 = 1;
        }
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      }
      puVar5 = FUN_140565240((longlong)DAT_143676a10,&puStack_10180,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,0x174);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Status read:\n");
      plVar7 = FUN_14036e150((longlong *)&uStack_10140,*(longlong *)(param_1 + 0x350),sVar4);
      if (0xf < (ulonglong)plVar7[3]) {
        plVar7 = (longlong *)*plVar7;
      }
      QTextStream::operator<<(pQVar6,(char *)plVar7);
      if (0xf < uStack_10128) {
        pvVar10 = (void *)CONCAT71(uStack_1013f,uStack_10140);
        pvVar13 = pvVar10;
        if ((0xfff < uStack_10128 + 1) &&
           (pvVar13 = *(void **)((longlong)pvVar10 + -8),
           0x1f < (ulonglong)((longlong)pvVar10 + (-8 - (longlong)pvVar13)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar13);
      }
      uStack_10130 = 0;
      uStack_10128 = 0xf;
      uStack_10140 = 0;
      if (puStack_10180 != (undefined8 *)0x0) {
        (**(code **)*puStack_10180)(puStack_10180,1);
      }
      if (4 < sVar4) break;
LAB_1400f83e4:
      if (DAT_143676a10 == (undefined8 *)0x0) {
        puStack_10100 = &DAT_143676a68;
        uStack_100f8 = 1;
        EnterCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
        if (DAT_143676a10 == (undefined8 *)0x0) {
          puStack_10118 = (undefined8 *)FUN_140e361a4(0x58);
          DAT_143676a10 = FUN_1405643d0(puStack_10118);
          DAT_143676a90 = 1;
        }
        LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_143676a68);
      }
      puVar5 = FUN_140565240((longlong)DAT_143676a10,&puStack_10148,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,0x17f);
      QTextStream::operator<<((QTextStream *)*puVar5,"Expected xml data.");
      if (puStack_10148 != (undefined8 *)0x0) {
        (**(code **)*puStack_10148)(puStack_10148,1);
      }
    }
    pcVar19 = *(char **)(param_1 + 0x350);
    uVar12 = (longlong)*(char **)(param_1 + 0x358) - (longlong)pcVar19;
    if (*(char **)(param_1 + 0x358) == pcVar19) {
LAB_1400f84af:
                    // WARNING: Subroutine does not return
      FUN_1400f8d80();
    }
    if (*pcVar19 != '<') goto LAB_1400f83e4;
    if (uVar12 < 2) goto LAB_1400f84af;
    if (pcVar19[1] != '?') goto LAB_1400f83e4;
    if (uVar12 < 3) goto LAB_1400f84af;
    if (pcVar19[2] != 'x') goto LAB_1400f83e4;
    if (uVar12 < 4) goto LAB_1400f84af;
    if (pcVar19[3] != 'm') goto LAB_1400f83e4;
    if (uVar12 < 5) goto LAB_1400f84af;
    if (pcVar19[4] != 'l') goto LAB_1400f83e4;
    pcVar19[sVar4] = '\0';
    uStack_100d8 = 0;
    uStack_100d0 = 0;
    uStack_100c8 = 0;
    uStack_100c0 = 0;
    uStack_100a0 = 0;
    uStack_10098 = 0;
    lStack_10090 = 0;
    uStack_10080 = 0;
    local_48 = 0;
    local_40 = 0;
    puStack_10060 = auStack_10048;
    puStack_10058 = auStack_10048;
    puStack_10050 = &local_48;
    FUN_1400f92b0((undefined *)&uStack_100d8,*(byte **)(param_1 + 0x350));
    pcVar19 = "data";
    do {
      pcVar18 = pcVar19;
      pcVar19 = pcVar18 + 1;
    } while (*pcVar19 != '\0');
    for (lVar9 = lStack_10090; lVar9 != 0; lVar9 = *(longlong *)(lVar9 + 0x70)) {
      pcVar19 = *(char **)(lVar9 + 8);
      if (pcVar19 == (char *)0x0) {
        pcVar19 = &DAT_143676a44;
        pcVar8 = pcVar22;
      }
      else {
        pcVar8 = *(char **)(lVar9 + 0x20);
      }
      if (pcVar8 == pcVar18 + -0x143020163) {
        pcVar8 = pcVar19 + (longlong)pcVar8;
        if (pcVar8 <= pcVar19) {
LAB_1400f7cc4:
          if (lVar9 != 0) {
            lVar14 = *(longlong *)(lVar9 + 0x48);
            goto LAB_1400f7cd1;
          }
          break;
        }
        lVar14 = (longlong)&DAT_143020164 - (longlong)pcVar19;
        while (*pcVar19 == pcVar19[lVar14]) {
          pcVar19 = pcVar19 + 1;
          if (pcVar8 <= pcVar19) goto LAB_1400f7cc4;
        }
      }
    }
LAB_1400f8347:
    FUN_1400f8910((longlong *)&puStack_10060);
    FUN_1400e7f70(&local_res20);
    if (local_res20 == 0x7fffffffffb3b4bf) {
LAB_1400f83c1:
      lStack_10188 = 0x7fffffffffffffff;
    }
    else {
      cVar11 = '\x01';
      if (local_res20 < 0x7fffffffffb3b4bf) {
        cVar11 = -1;
      }
      if (-1 < cVar11) goto LAB_1400f83c1;
      lStack_10188 = local_res20 + 5000000;
    }
    FUN_1400e3820(&lStack_10188);
  } while( true );
LAB_1400f7cd1:
  if (lVar14 != 0) {
    pvVar13 = *(void **)(lVar14 + 8);
    if (pvVar13 != (void *)0x0) {
      if ((*(longlong *)(lVar14 + 0x20) == 8) && (iVar3 = memcmp(pvVar13,"response",8), iVar3 == 0))
      {
        pcVar19 = "value";
        do {
          pcVar18 = pcVar19;
          pcVar19 = pcVar18 + 1;
        } while (*pcVar19 != '\0');
        lVar17 = *(longlong *)(lVar14 + 0x58);
        if (lVar17 != 0) {
          do {
            pcVar19 = *(char **)(lVar17 + 8);
            if (pcVar19 == (char *)0x0) {
              pcVar19 = &DAT_143676a44;
              pcVar8 = pcVar22;
            }
            else {
              pcVar8 = *(char **)(lVar17 + 0x20);
            }
            if (pcVar8 == pcVar18 + -0x14302017b) {
              pcVar8 = pcVar19 + (longlong)pcVar8;
              if (pcVar8 <= pcVar19) {
LAB_1400f7d74:
                if ((lVar17 == 0) || (pvVar13 = *(void **)(lVar17 + 0x10), pvVar13 == (void *)0x0))
                goto LAB_1400f8328;
                if ((*(longlong *)(lVar17 + 0x28) == 3) &&
                   (iVar3 = memcmp(pvVar13,&DAT_143020184,3), iVar3 == 0)) {
                  FUN_1400f8910((longlong *)&puStack_10060);
                  return 0;
                }
                if (((pvVar13 == (void *)0x0) || (*(longlong *)(lVar17 + 0x28) != 3)) ||
                   (iVar3 = memcmp(pvVar13,&DAT_143020188,3), iVar3 != 0)) goto LAB_1400f8328;
                lVar9 = FUN_1400e1f80();
                puVar5 = FUN_140565240(lVar9,&puStack_10178,4,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                                       ,0x191);
                QTextStream::operator<<((QTextStream *)*puVar5,"Target returned NAK");
                if (puStack_10178 != (undefined8 *)0x0) {
                  (**(code **)*puStack_10178)(puStack_10178,1);
                }
                if (param_2 == (void *)0x0) goto LAB_1400f809b;
                pcVar19 = *(char **)(lVar14 + 0x58);
                goto LAB_1400f7e55;
              }
              lVar15 = (longlong)"value" - (longlong)pcVar19;
              while (*pcVar19 == pcVar19[lVar15]) {
                pcVar19 = pcVar19 + 1;
                if (pcVar8 <= pcVar19) goto LAB_1400f7d74;
              }
            }
            lVar17 = *(longlong *)(lVar17 + 0x48);
          } while (lVar17 != 0);
          lVar14 = *(longlong *)(lVar9 + 0x70);
          goto LAB_1400f7cd1;
        }
      }
      else if ((pvVar13 != (void *)0x0) &&
              ((*(longlong *)(lVar14 + 0x20) == 3 &&
               (iVar3 = memcmp(pvVar13,&DAT_1430201e4,3), iVar3 == 0)))) {
        pcVar19 = "value";
        do {
          pcVar18 = pcVar19;
          pcVar19 = pcVar18 + 1;
        } while (*pcVar19 != '\0');
        for (lVar14 = *(longlong *)(lVar14 + 0x58); lVar14 != 0;
            lVar14 = *(longlong *)(lVar14 + 0x48)) {
          pcVar19 = *(char **)(lVar14 + 8);
          if (pcVar19 == (char *)0x0) {
            pcVar19 = &DAT_143676a44;
            pcVar8 = pcVar22;
          }
          else {
            pcVar8 = *(char **)(lVar14 + 0x20);
          }
          if (pcVar8 == pcVar18 + -0x14302017b) {
            pcVar8 = pcVar19 + (longlong)pcVar8;
            if (pcVar8 <= pcVar19) {
LAB_1400f8164:
              if (lVar14 != 0) {
                lVar17 = FUN_1400e1f80();
                puVar5 = FUN_140565240(lVar17,&puStack_10168,4,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                                       ,0x1b4);
                pcVar19 = &DAT_143676a44;
                if (*(char **)(lVar14 + 0x10) != (char *)0x0) {
                  pcVar19 = *(char **)(lVar14 + 0x10);
                }
                QTextStream::operator<<((QTextStream *)*puVar5,pcVar19);
                if (puStack_10168 != (undefined8 *)0x0) {
                  (**(code **)*puStack_10168)(puStack_10168,1);
                }
                pvVar13 = *(void **)(lVar14 + 0x10);
                if (((pvVar13 != (void *)0x0) &&
                    (uVar12 = *(ulonglong *)(lVar14 + 0x28), 0x1a < uVar12)) &&
                   (pvVar10 = memchr(pvVar13,0x4f,uVar12 - 0x1a), pvVar10 != (void *)0x0))
                goto LAB_1400f8210;
              }
              break;
            }
            lVar17 = (longlong)"value" - (longlong)pcVar19;
            while (*pcVar19 == pcVar19[lVar17]) {
              pcVar19 = pcVar19 + 1;
              if (pcVar8 <= pcVar19) goto LAB_1400f8164;
            }
          }
        }
      }
    }
LAB_1400f8328:
    lVar14 = *(longlong *)(lVar9 + 0x70);
    goto LAB_1400f7cd1;
  }
  goto LAB_1400f8347;
  while (pvVar10 = memchr((void *)((longlong)pvVar10 + 1),0x4f,
                          (longlong)pvVar13 + ((uVar12 - 0x1a) - ((longlong)pvVar10 + 1))),
        pvVar10 != (void *)0x0) {
LAB_1400f8210:
    iVar3 = memcmp(pvVar10,"Only nop and sig tag can be",0x1b);
    if (iVar3 == 0) {
      if ((longlong)pvVar10 - (longlong)pvVar13 == -1) goto LAB_1400f8328;
      bVar2 = FUN_1400f84d0(param_1);
      if (bVar2) {
        lVar14 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar14,&puStack_10160,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                               ,0x1b7);
        pQVar6 = QTextStream::operator<<
                           ((QTextStream *)*puVar5,"Success: xiaomi_authcode was written.");
        QTextStream::operator<<(pQVar6,'\n');
        puVar5 = puStack_10160;
      }
      else {
        lVar14 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar14,apuStack_10158,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                               ,0x1b9);
        pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"Error: xiaomi_authcode failed.");
        QTextStream::operator<<(pQVar6,'\n');
        puVar5 = apuStack_10158[0];
      }
      if (puVar5 == (undefined8 *)0x0) goto LAB_1400f8328;
      (**(code **)*puVar5)(puVar5,1);
      lVar14 = *(longlong *)(lVar9 + 0x70);
      goto LAB_1400f7cd1;
    }
  }
  lVar14 = *(longlong *)(lVar9 + 0x70);
  goto LAB_1400f7cd1;
LAB_1400f7e55:
  pcVar18 = pcVar19;
  if (pcVar18 == (char *)0x0) {
LAB_1400f809b:
    FUN_1400f8910((longlong *)&puStack_10060);
    return 1;
  }
  pvVar13 = *(void **)(pcVar18 + 8);
  pcVar19 = pcVar22;
  if (pvVar13 == (void *)0x0) {
LAB_1400f803e:
    if (((pvVar13 != (void *)0x0) && (*(longlong *)(pcVar18 + 0x20) == 10)) &&
       (iVar3 = memcmp(pvVar13,"TargetName",10), iVar3 == 0)) {
      _Src = *(undefined1 **)(pcVar18 + 0x10);
      if (_Src == (undefined1 *)0x0) {
        _Src = &DAT_143676a44;
      }
      else {
        pcVar19 = *(char **)(pcVar18 + 0x28);
      }
      pvVar13 = (void *)((longlong)param_2 + 0x14);
LAB_1400f807e:
      memcpy(pvVar13,_Src,(size_t)pcVar19);
    }
  }
  else {
    if ((*(longlong *)(pcVar18 + 0x20) == 10) &&
       (iVar3 = memcmp(pvVar13,"MemoryName",10), iVar3 == 0)) {
      _Src = *(undefined1 **)(pcVar18 + 0x10);
      pvVar13 = param_2;
      if (_Src == (undefined1 *)0x0) {
        _Src = &DAT_143676a44;
      }
      else {
        pcVar19 = *(char **)(pcVar18 + 0x28);
      }
      goto LAB_1400f807e;
    }
    if (((pvVar13 == (void *)0x0) || (*(longlong *)(pcVar18 + 0x20) != 0x1d)) ||
       (iVar3 = memcmp(pvVar13,"MaxPayloadSizeToTargetInBytes",0x1d), iVar3 != 0))
    goto LAB_1400f803e;
    pbVar20 = *(byte **)(pcVar18 + 0x10);
    lVar9 = 0;
    if (pbVar20 == (byte *)0x0) {
      pbVar21 = &DAT_143676a44;
      pbVar16 = &DAT_143676a44;
LAB_1400f7f1e:
      uVar12 = 7;
      pbVar20 = pbVar16;
    }
    else {
      pbVar21 = pbVar20 + *(longlong *)(pcVar18 + 0x28);
      pbVar16 = pbVar20;
      if ((pbVar20 == pbVar21) || (*pbVar20 != 0x2d)) goto LAB_1400f7f1e;
      lVar9 = 1;
      pbVar16 = pbVar20 + 1;
      uVar12 = 8;
    }
    bVar2 = false;
    while ((pbVar16 != pbVar21 && (bVar1 = (&DAT_1430212e0)[*pbVar16], bVar1 < 10))) {
      if ((pcVar19 < (char *)0xccccccccccccccc) ||
         ((pcVar19 == (char *)0xccccccccccccccc && (bVar1 <= uVar12)))) {
        pcVar19 = (char *)((ulonglong)bVar1 + (longlong)pcVar19 * 10);
      }
      else {
        bVar2 = true;
      }
      pbVar16 = pbVar16 + 1;
    }
    if ((longlong)pbVar16 - (longlong)pbVar20 == lVar9) {
      pcVar19 = pcVar22;
      iVar3 = 0x16;
    }
    else if (bVar2) {
      pcVar19 = pcVar22;
      iVar3 = 0x22;
    }
    else {
      iVar3 = 0;
      if ((char)lVar9 != '\0') {
        pcVar19 = (char *)-(longlong)pcVar19;
      }
    }
    if (iVar3 != 0) {
      lVar9 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar9,&puStack_10170,1,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                             ,0x19d);
      QTextStream::operator<<((QTextStream *)*puVar5,"Error: internal.");
      if (puStack_10170 != (undefined8 *)0x0) {
        (**(code **)*puStack_10170)(puStack_10170,1);
      }
      FUN_1400f8910((longlong *)&puStack_10060);
      return 0xffffffff;
    }
    if ((longlong)*(int *)(param_1 + 0x34c) <= (longlong)pcVar19) {
      FUN_1400f8910((longlong *)&puStack_10060);
      return 0xffffffff;
    }
    *(int *)(param_1 + 0x34c) = (int)pcVar19;
    *(int *)((longlong)param_2 + 0xc) = (int)pcVar19;
  }
  pcVar19 = pcVar22;
  if (*(longlong *)(pcVar18 + 0x38) != 0) {
    pcVar19 = *(char **)(pcVar18 + 0x48);
  }
  goto LAB_1400f7e55;
}


/* [VA: 0x1400f84d0 | MOBILeditForensic.exe.c:84669] */
bool FUN_1400f84d0(longlong param_1)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *this;
  ulonglong uVar3;
  char cVar4;
  bool bVar5;
  undefined8 *local_res8;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  char local_78 [112];
  
  builtin_strncpy(local_78,
                  "<?xml version=\"1.0\" encoding=\"UTF-8\" ?><data><sig TargetName=\"sig\" size_in_bytes=\"256\" verbose=\"1\"/></data>"
                  ,0x6c);
  local_178 = 0x8e3a6e93;
  local_174 = 0x7ad3c57;
  local_170 = 0x4b6467c1;
  local_16c = 0x35782161;
  local_168 = 0xfdd45ad8;
  local_164 = 0xa847ddb;
  local_160 = 0x4325722b;
  local_15c = 0x3aa1cd2f;
  local_158 = 0xfa2c197c;
  local_154 = 0x65d19e97;
  local_150 = 0xb97e617;
  local_14c = 0x6cdf071b;
  local_148 = 0x81ec6f51;
  local_144 = 0xcf8f96f6;
  local_140 = 0xc3dbfd7f;
  local_13c = 0xc262a197;
  local_138 = 0x765d3eca;
  local_134 = 0x76a14a12;
  local_130 = 0x64211b9f;
  local_12c = 0x93769bb3;
  local_128 = 0x75c64c0b;
  local_124 = 0x39f3f719;
  local_120 = 0xf4777687;
  local_11c = 0x8225afe8;
  local_118 = 0xbfbc8286;
  local_114 = 0x573a594e;
  local_110 = 0x3205e3e7;
  local_10c = 0xe0539269;
  local_108 = 0x9d5dccb1;
  local_104 = 0xf24a550d;
  local_100 = 0x6fd546bd;
  local_fc = 0x29e5d618;
  local_f8 = 0xcaa0a40b;
  local_f4 = 0x9f1f43c2;
  local_f0 = 0xa3c1c419;
  local_ec = 0xff64769d;
  local_e8 = 0xe1a948ab;
  local_e4 = 0x8693551a;
  local_e0 = 0xb8359881;
  local_dc = 0x5e67f54d;
  local_d8 = 0xdb5fd270;
  local_d4 = 0xb0e72351;
  local_d0 = 0x1021fe40;
  local_cc = 0xd7e60a8f;
  local_c8 = 0xf267d2d9;
  local_c4 = 0xd01ac6c9;
  local_c0 = 0x9384c654;
  local_bc = 0xf7334ddc;
  local_b8 = 0xd4f20c4d;
  local_b4 = 0x30d4dcaa;
  local_b0 = 0x7cb62d15;
  local_ac = 0xad81a122;
  local_a8 = 0x6361776d;
  local_a4 = 0xdacb707f;
  local_a0 = 0x11dc4c88;
  local_9c = 0x83037233;
  local_98 = 0x84e69077;
  local_94 = 0x76a8a55c;
  local_90 = 0xc2b93079;
  local_8c = 0x2771da6f;
  local_88 = 0x34ca6425;
  local_84 = 0x2f353d76;
  local_80 = 0xb72ae45f;
  local_7c = 0xa538fb38;
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,&local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                         ,0x1e2);
  this = QTextStream::operator<<((QTextStream *)*puVar2,"Writing xml:\n");
  QTextStream::operator<<(this,local_78);
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  uVar3 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),local_78,0x6c);
  FUN_1400e7f70((longlong *)&local_res8);
  if (local_res8 != (undefined8 *)0x7fffffffffb3b4bf) {
    cVar4 = -1;
    if (0x7fffffffffb3b4be < (longlong)local_res8) {
      cVar4 = '\x01';
    }
    if (cVar4 < '\0') {
      local_res8 = local_res8 + 0x98968;
      goto LAB_1400f87f6;
    }
  }
  local_res8 = (undefined8 *)0x7fffffffffffffff;
LAB_1400f87f6:
  FUN_1400e3820((longlong *)&local_res8);
  if (uVar3 == 0x6c) {
    lVar1 = FUN_1400e1f80();
    puVar2 = FUN_140565240(lVar1,&local_res8,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\FirehoseProtocol.cpp"
                           ,0x1e8);
    QTextStream::operator<<((QTextStream *)*puVar2,"Writing xiaomi_authcode\n");
    if (local_res8 != (undefined8 *)0x0) {
      (**(code **)*local_res8)(local_res8,1);
    }
    uVar3 = FUN_140100c90((undefined8 *)**(undefined8 **)(param_1 + 8),&local_178,0x100);
    bVar5 = uVar3 == 0x100;
  }
  else {
    bVar5 = false;
  }
  return bVar5;
}


/* [VA: 0x1400f8910 | MOBILeditForensic.exe.c:84856] */
void FUN_1400f8910(longlong *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  plVar1 = param_1 + 3;
  plVar3 = (longlong *)*param_1;
  while (plVar3 != plVar1) {
    plVar2 = *(longlong **)((ulonglong)(-(int)plVar3 & 7) + (longlong)plVar3);
    if ((code *)param_1[0x2004] == (code *)0x0) {
      thunk_FUN_140e3676c(plVar3);
    }
    else {
      (*(code *)param_1[0x2004])();
    }
    *param_1 = (longlong)plVar2;
    plVar3 = plVar2;
  }
  *param_1 = (longlong)plVar1;
  param_1[1] = (ulonglong)(-(int)plVar1 & 7) + (longlong)plVar1;
  param_1[2] = (longlong)(param_1 + 0x2003);
  return;
}


/* [VA: 0x1400f8990 | MOBILeditForensic.exe.c:84884] */
longlong FUN_1400f8990(longlong param_1,char *param_2)

{
  char *pcVar1;
  char cVar2;
  longlong lVar3;
  char *pcVar4;
  longlong lVar5;
  char *pcVar6;
  
  if (param_2 == (char *)0x0) {
    return *(longlong *)(param_1 + 0x58);
  }
  cVar2 = *param_2;
  pcVar6 = param_2;
  while (cVar2 != '\0') {
    pcVar6 = pcVar6 + 1;
    cVar2 = *pcVar6;
  }
  lVar3 = *(longlong *)(param_1 + 0x58);
  do {
    if (lVar3 == 0) {
      return 0;
    }
    pcVar4 = *(char **)(lVar3 + 8);
    if (pcVar4 == (char *)0x0) {
      lVar5 = 0;
      pcVar4 = &DAT_143676a44;
    }
    else {
      lVar5 = *(longlong *)(lVar3 + 0x20);
    }
    if (lVar5 == (longlong)pcVar6 - (longlong)param_2) {
      pcVar1 = pcVar4 + lVar5;
      if (pcVar1 <= pcVar4) {
        return lVar3;
      }
      lVar5 = (longlong)param_2 - (longlong)pcVar4;
      while (*pcVar4 == pcVar4[lVar5]) {
        pcVar4 = pcVar4 + 1;
        if (pcVar1 <= pcVar4) {
          return lVar3;
        }
      }
    }
    lVar3 = *(longlong *)(lVar3 + 0x48);
  } while( true );
}


/* [VA: 0x1400f8a50 | MOBILeditForensic.exe.c:84935] */
longlong FUN_1400f8a50(longlong param_1,char *param_2)

{
  char *pcVar1;
  char cVar2;
  longlong lVar3;
  char *pcVar4;
  longlong lVar5;
  char *pcVar6;
  
  if (param_2 == (char *)0x0) {
    return *(longlong *)(param_1 + 0x48);
  }
  cVar2 = *param_2;
  pcVar6 = param_2;
  while (cVar2 != '\0') {
    pcVar6 = pcVar6 + 1;
    cVar2 = *pcVar6;
  }
  lVar3 = *(longlong *)(param_1 + 0x48);
  do {
    if (lVar3 == 0) {
      return 0;
    }
    pcVar4 = *(char **)(lVar3 + 8);
    if (pcVar4 == (char *)0x0) {
      lVar5 = 0;
      pcVar4 = &DAT_143676a44;
    }
    else {
      lVar5 = *(longlong *)(lVar3 + 0x20);
    }
    if (lVar5 == (longlong)pcVar6 - (longlong)param_2) {
      pcVar1 = pcVar4 + lVar5;
      if (pcVar1 <= pcVar4) {
        return lVar3;
      }
      lVar5 = (longlong)param_2 - (longlong)pcVar4;
      while (*pcVar4 == pcVar4[lVar5]) {
        pcVar4 = pcVar4 + 1;
        if (pcVar1 <= pcVar4) {
          return lVar3;
        }
      }
    }
    lVar3 = *(longlong *)(lVar3 + 0x70);
  } while( true );
}


/* [VA: 0x1400f8b60 | MOBILeditForensic.exe.c:84986] */
longlong FUN_1400f8b60(longlong *param_1,ulonglong param_2)

{
  if (param_2 < (ulonglong)(param_1[1] - *param_1)) {
    return *param_1 + param_2;
  }
                    // WARNING: Subroutine does not return
  FUN_1400f8d80();
}


/* [VA: 0x1400f8b90 | MOBILeditForensic.exe.c:84998] */
ulonglong FUN_1400f8b90(longlong *param_1,char *param_2,ulonglong param_3)

{
  longlong lVar1;
  char cVar2;
  longlong lVar3;
  int iVar4;
  void *_Buf1;
  ulonglong uVar5;
  ulonglong _Size;
  
  _Size = 0xffffffffffffffff;
  do {
    _Size = _Size + 1;
  } while (param_2[_Size] != '\0');
  if ((_Size <= (ulonglong)param_1[1]) && (uVar5 = param_1[1] - _Size, param_3 <= uVar5)) {
    if (_Size == 0) {
      return param_3;
    }
    cVar2 = *param_2;
    lVar3 = *param_1;
    lVar1 = uVar5 + lVar3;
    _Buf1 = memchr((void *)(lVar3 + param_3),(int)cVar2,(lVar1 + 1) - (longlong)(lVar3 + param_3));
    while( true ) {
      if (_Buf1 == (void *)0x0) {
        return 0xffffffffffffffff;
      }
      iVar4 = memcmp(_Buf1,param_2,_Size);
      if (iVar4 == 0) break;
      _Buf1 = memchr((void *)((longlong)_Buf1 + 1),(int)cVar2,(lVar1 + 1) - ((longlong)_Buf1 + 1));
    }
    return (longlong)_Buf1 - lVar3;
  }
  return 0xffffffffffffffff;
}


/* [VA: 0x1400f8c80 | MOBILeditForensic.exe.c:85036] */
void FUN_1400f8c80(longlong *param_1)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  
  plVar1 = param_1 + 3;
  plVar3 = (longlong *)*param_1;
  while (plVar3 != plVar1) {
    plVar2 = *(longlong **)((ulonglong)(-(int)plVar3 & 7) + (longlong)plVar3);
    if ((code *)param_1[0x2004] == (code *)0x0) {
      thunk_FUN_140e3676c(plVar3);
    }
    else {
      (*(code *)param_1[0x2004])();
    }
    *param_1 = (longlong)plVar2;
    plVar3 = plVar2;
  }
  *param_1 = (longlong)plVar1;
  param_1[1] = (ulonglong)(-(int)plVar1 & 7) + (longlong)plVar1;
  param_1[2] = (longlong)(param_1 + 0x2003);
  return;
}


/* [VA: 0x1400f8d80 | MOBILeditForensic.exe.c:85064] */
void FUN_1400f8d80(void)

{
                    // WARNING: Subroutine does not return
  std::_Xout_of_range("invalid vector subscript");
}


/* [VA: 0x1400f8e60 | MOBILeditForensic.exe.c:85073] */
ulonglong FUN_1400f8e60(longlong param_1,ulonglong param_2,ulonglong param_3,char *param_4,
                       ulonglong param_5)

{
  char cVar1;
  int iVar2;
  void *_Buf1;
  longlong lVar3;
  
  if ((param_5 <= param_2) && (param_3 <= param_2 - param_5)) {
    if (param_5 == 0) {
      return param_3;
    }
    cVar1 = *param_4;
    lVar3 = (param_1 - param_5) + param_2;
    for (_Buf1 = memchr((void *)(param_1 + param_3),(int)cVar1,
                        (lVar3 + 1) - (longlong)(param_1 + param_3)); _Buf1 != (void *)0x0;
        _Buf1 = memchr((void *)((longlong)_Buf1 + 1),(int)cVar1,(lVar3 + 1) - ((longlong)_Buf1 + 1))
        ) {
      iVar2 = memcmp(_Buf1,param_4,param_5);
      if (iVar2 == 0) {
        return (longlong)_Buf1 - param_1;
      }
    }
  }
  return 0xffffffffffffffff;
}


/* [VA: 0x1400f8f40 | MOBILeditForensic.exe.c:85103] */
void FUN_1400f8f40(longlong param_1,byte *param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  char cVar3;
  byte bVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined1 local_res8 [8];
  byte *local_res10;
  undefined8 local_48 [6];
  
  for (lVar5 = *(longlong *)(param_1 + 0x48); lVar5 != 0; lVar5 = *(longlong *)(lVar5 + 0x70)) {
    *(undefined8 *)(lVar5 + 0x38) = 0;
  }
  lVar5 = *(longlong *)(param_1 + 0x58);
  *(undefined8 *)(param_1 + 0x48) = 0;
  for (; lVar5 != 0; lVar5 = *(longlong *)(lVar5 + 0x48)) {
    *(undefined8 *)(lVar5 + 0x38) = 0;
  }
  *(undefined8 *)(param_1 + 0x58) = 0;
  local_res10 = param_2;
  if (((*param_2 == 0xef) && (param_2[1] == 0xbb)) && (param_2[2] == 0xbf)) {
    local_res10 = param_2 + 3;
  }
LAB_1400f8fb5:
  cVar3 = (&DAT_1430210e0)[*local_res10];
  while (cVar3 != '\0') {
    pbVar1 = local_res10 + 1;
    local_res10 = local_res10 + 1;
    cVar3 = (&DAT_1430210e0)[*pbVar1];
  }
  if (*local_res10 == 0) {
    return;
  }
  if (*local_res10 != 0x3c) {
    FUN_1400f5d30(local_48,"expected <",local_res10);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
  }
  pbVar1 = local_res10 + 1;
  if (*pbVar1 == 0x21) {
    bVar4 = local_res10[2];
    if (bVar4 == 0x2d) {
      if (local_res10[3] != 0x2d) goto LAB_1400f91ce;
      for (local_res10 = local_res10 + 4;
          ((*local_res10 != 0x2d || (local_res10[1] != 0x2d)) || (local_res10[2] != 0x3e));
          local_res10 = local_res10 + 1) {
        if (*local_res10 == 0) {
          FUN_1400f5d30(local_48,"unexpected end of data",local_res10);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
        }
      }
      local_res10 = local_res10 + 3;
      goto LAB_1400f8fb5;
    }
    if (bVar4 == 0x44) {
      if (((local_res10[3] != 0x4f) || (local_res10[4] != 0x43)) ||
         ((local_res10[5] != 0x54 ||
          ((((local_res10[6] != 0x59 || (local_res10[7] != 0x50)) || (local_res10[8] != 0x45)) ||
           ((&DAT_1430210e0)[local_res10[9]] == '\0')))))) goto LAB_1400f91ce;
      local_res10 = local_res10 + 10;
      plVar6 = (longlong *)FUN_1400fa440(local_res10,(longlong *)&local_res10);
    }
    else {
      if (((bVar4 != 0x5b) || (local_res10[3] != 0x43)) ||
         (((local_res10[4] != 0x44 || ((local_res10[5] != 0x41 || (local_res10[6] != 0x54)))) ||
          ((local_res10[7] != 0x41 || (local_res10[8] != 0x5b)))))) {
LAB_1400f91ce:
        local_res10 = local_res10 + 2;
        bVar4 = *local_res10;
        while (bVar4 != 0x3e) {
          if (bVar4 == 0) {
            FUN_1400f5d30(local_48,"unexpected end of data",local_res10);
                    // WARNING: Subroutine does not return
            _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
          }
          local_res10 = local_res10 + 1;
          bVar4 = *local_res10;
        }
        local_res10 = local_res10 + 1;
        goto LAB_1400f8fb5;
      }
      local_res10 = local_res10 + 9;
      plVar6 = FUN_1400fa380(param_1,(longlong *)&local_res10);
    }
  }
  else {
    if (*pbVar1 == 0x3f) {
      pbVar2 = local_res10 + 2;
      if (((((*pbVar2 + 0xa8 & 0xdf) == 0) && ((local_res10[3] + 0xb3 & 0xdf) == 0)) &&
          ((local_res10[4] + 0xb4 & 0xdf) == 0)) && ((&DAT_1430210e0)[local_res10[5]] != '\0')) {
        local_res10 = local_res10 + 6;
        plVar6 = (longlong *)FUN_1400fa260(pbVar1,(longlong *)&local_res10);
        goto LAB_1400f9144;
      }
      while ((local_res10 = pbVar2, *local_res10 != 0x3f || (local_res10[1] != 0x3e))) {
        if (*local_res10 == 0) {
          FUN_1400f5d30(local_48,"unexpected end of data",local_res10);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
        }
        pbVar2 = local_res10 + 1;
      }
      local_res10 = local_res10 + 2;
      goto LAB_1400f8fb5;
    }
    local_res10 = pbVar1;
    plVar6 = FUN_1400fa000(param_1,(longlong *)&local_res10,local_res8);
  }
LAB_1400f9144:
  if (plVar6 != (longlong *)0x0) {
    if (*(longlong *)(param_1 + 0x48) == 0) {
      plVar6[0xd] = 0;
      *(longlong **)(param_1 + 0x48) = plVar6;
    }
    else {
      plVar6[0xd] = *(longlong *)(param_1 + 0x50);
      *(longlong **)(*(longlong *)(param_1 + 0x50) + 0x70) = plVar6;
    }
    *(longlong **)(param_1 + 0x50) = plVar6;
    plVar6[7] = param_1;
    plVar6[0xe] = 0;
  }
  goto LAB_1400f8fb5;
}


/* [VA: 0x1400f92b0 | MOBILeditForensic.exe.c:85234] */
void FUN_1400f92b0(undefined *param_1,byte *param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  char cVar3;
  byte bVar4;
  longlong lVar5;
  ulonglong *puVar6;
  void *pvVar7;
  byte *local_res10;
  void *local_78;
  void *pvStack_70;
  longlong local_68;
  void **local_60;
  longlong local_58;
  undefined8 local_50;
  void **local_38;
  undefined8 local_30;
  undefined8 local_28;
  
  for (lVar5 = *(longlong *)(param_1 + 0x48); lVar5 != 0; lVar5 = *(longlong *)(lVar5 + 0x70)) {
    *(undefined8 *)(lVar5 + 0x38) = 0;
  }
  *(undefined8 *)(param_1 + 0x48) = 0;
  for (lVar5 = *(longlong *)(param_1 + 0x58); lVar5 != 0; lVar5 = *(longlong *)(lVar5 + 0x48)) {
    *(undefined8 *)(lVar5 + 0x38) = 0;
  }
  *(undefined8 *)(param_1 + 0x58) = 0;
  local_78 = (void *)0x0;
  pvStack_70 = (void *)0x0;
  local_68 = 0;
  local_38 = &local_78;
  local_30 = 0;
  local_28 = 0;
  local_res10 = param_2;
  if (((*param_2 == 0xef) && (param_2[1] == 0xbb)) && (param_2[2] == 0xbf)) {
    local_res10 = param_2 + 3;
  }
LAB_1400f9351:
  cVar3 = (&DAT_1430210e0)[*local_res10];
  while (cVar3 != '\0') {
    local_res10 = local_res10 + 1;
    cVar3 = (&DAT_1430210e0)[*local_res10];
  }
  if (*local_res10 == 0) {
    if ((longlong)pvStack_70 - (longlong)local_78 >> 3 != 0) {
      pvStack_70 = local_78;
    }
    if (local_78 != (void *)0x0) {
      pvVar7 = local_78;
      if ((0xfff < (local_68 - (longlong)local_78 & 0xfffffffffffffff8U)) &&
         (pvVar7 = *(void **)((longlong)local_78 + -8),
         0x1f < (ulonglong)((longlong)local_78 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar7);
    }
    return;
  }
  if (*local_res10 != 0x3c) {
    FUN_1400f5d30(&local_60,"expected <",local_res10);
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_60,(ThrowInfo *)&DAT_1434a50c0);
  }
  pbVar1 = local_res10 + 1;
  if (*pbVar1 == 0x21) {
    bVar4 = local_res10[2];
    if (bVar4 == 0x2d) {
      if (local_res10[3] != 0x2d) goto LAB_1400f958a;
      for (local_res10 = local_res10 + 4;
          ((*local_res10 != 0x2d || (local_res10[1] != 0x2d)) || (local_res10[2] != 0x3e));
          local_res10 = local_res10 + 1) {
        if (*local_res10 == 0) {
          FUN_1400f5d30(&local_60,"unexpected end of data",local_res10);
                    // WARNING: Subroutine does not return
          _CxxThrowException(&local_60,(ThrowInfo *)&DAT_1434a50c0);
        }
      }
      local_res10 = local_res10 + 3;
      goto LAB_1400f9351;
    }
    if (bVar4 == 0x44) {
      if (((((local_res10[3] != 0x4f) || (local_res10[4] != 0x43)) || (local_res10[5] != 0x54)) ||
          ((local_res10[6] != 0x59 || (local_res10[7] != 0x50)))) ||
         ((local_res10[8] != 0x45 || ((&DAT_1430210e0)[local_res10[9]] == '\0'))))
      goto LAB_1400f958a;
      local_res10 = local_res10 + 10;
      puVar6 = (ulonglong *)FUN_1400fa440(local_res10,(longlong *)&local_res10);
    }
    else {
      if ((((bVar4 != 0x5b) || (local_res10[3] != 0x43)) ||
          ((local_res10[4] != 0x44 ||
           (((local_res10[5] != 0x41 || (local_res10[6] != 0x54)) || (local_res10[7] != 0x41))))))
         || (local_res10[8] != 0x5b)) {
LAB_1400f958a:
        local_res10 = local_res10 + 2;
        bVar4 = *local_res10;
        while (bVar4 != 0x3e) {
          if (bVar4 == 0) {
            FUN_1400f5d30(&local_60,"unexpected end of data",local_res10);
                    // WARNING: Subroutine does not return
            _CxxThrowException(&local_60,(ThrowInfo *)&DAT_1434a50c0);
          }
          local_res10 = local_res10 + 1;
          bVar4 = *local_res10;
        }
        local_res10 = local_res10 + 1;
        goto LAB_1400f9351;
      }
      local_res10 = local_res10 + 9;
      puVar6 = FUN_1400fa380((longlong)param_1,(longlong *)&local_res10);
    }
  }
  else {
    if (*pbVar1 != 0x3f) {
      local_60 = &local_78;
      local_58 = (longlong)pvStack_70 - (longlong)local_78 >> 3;
      local_50 = 0;
      local_res10 = pbVar1;
      puVar6 = FUN_1400fa4f0(param_1,(longlong *)&local_res10,(longlong *)&local_60);
      goto LAB_1400f94ff;
    }
    pbVar2 = local_res10 + 2;
    if ((((*pbVar2 + 0xa8 & 0xdf) != 0) || ((local_res10[3] + 0xb3 & 0xdf) != 0)) ||
       (((local_res10[4] + 0xb4 & 0xdf) != 0 || ((&DAT_1430210e0)[local_res10[5]] == '\0')))) {
      while ((local_res10 = pbVar2, *local_res10 != 0x3f || (local_res10[1] != 0x3e))) {
        if (*local_res10 == 0) {
          FUN_1400f5d30(&local_60,"unexpected end of data",local_res10);
                    // WARNING: Subroutine does not return
          _CxxThrowException(&local_60,(ThrowInfo *)&DAT_1434a50c0);
        }
        pbVar2 = local_res10 + 1;
      }
      local_res10 = local_res10 + 2;
      goto LAB_1400f9351;
    }
    local_res10 = local_res10 + 6;
    puVar6 = (ulonglong *)FUN_1400fa260(pbVar1,(longlong *)&local_res10);
  }
LAB_1400f94ff:
  if (puVar6 != (ulonglong *)0x0) {
    if (*(longlong *)(param_1 + 0x48) == 0) {
      puVar6[0xd] = 0;
      *(ulonglong **)(param_1 + 0x48) = puVar6;
    }
    else {
      puVar6[0xd] = *(ulonglong *)(param_1 + 0x50);
      *(ulonglong **)(*(longlong *)(param_1 + 0x50) + 0x70) = puVar6;
    }
    *(ulonglong **)(param_1 + 0x50) = puVar6;
    puVar6[7] = (ulonglong)param_1;
    puVar6[0xe] = 0;
  }
  goto LAB_1400f9351;
}


/* [VA: 0x1400f96e0 | MOBILeditForensic.exe.c:85394] */
undefined8 * FUN_1400f96e0(undefined8 *param_1,longlong param_2)

{
  *param_1 = std::exception::vftable;
  param_1[1] = 0;
  param_1[2] = 0;
  __std_exception_copy(param_2 + 8);
  *param_1 = rapidxml_ns::parse_error::vftable;
  param_1[3] = *(undefined8 *)(param_2 + 0x18);
  param_1[4] = *(undefined8 *)(param_2 + 0x20);
  return param_1;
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


/* [VA: 0x1400f97a0 | MOBILeditForensic.exe.c:85450] */
void FUN_1400f97a0(undefined8 *param_1)

{
  size_t _Size;
  longlong *plVar1;
  ulonglong uVar2;
  longlong lVar3;
  void *pvVar4;
  ulonglong uVar5;
  
  plVar1 = (longlong *)*param_1;
  uVar2 = param_1[1];
  pvVar4 = (void *)plVar1[1];
  lVar3 = *plVar1;
  uVar5 = (longlong)pvVar4 - lVar3 >> 3;
  if (uVar2 < uVar5) {
    pvVar4 = (void *)(lVar3 + uVar2 * 8);
  }
  else {
    if (uVar2 <= uVar5) {
      return;
    }
    if ((ulonglong)(plVar1[2] - lVar3 >> 3) < uVar2) {
      FUN_1400fa750(plVar1,uVar2);
      return;
    }
    _Size = (uVar2 - uVar5) * 8;
    memset(pvVar4,0,_Size);
    pvVar4 = (void *)(_Size + (longlong)pvVar4);
  }
  plVar1[1] = (longlong)pvVar4;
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


/* [VA: 0x1400f99f0 | MOBILeditForensic.exe.c:85568] */
void FUN_1400f99f0(longlong *param_1,ulonglong param_2)

{
  size_t _Size;
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1 >> 3;
  if (param_2 < uVar2) {
    param_1[1] = lVar1 + param_2 * 8;
    return;
  }
  if (uVar2 < param_2) {
    if ((ulonglong)(param_1[2] - lVar1 >> 3) < param_2) {
      FUN_1400fa750(param_1,param_2);
      return;
    }
    _Size = (param_2 - uVar2) * 8;
    memset(_Dst,0,_Size);
    param_1[1] = (longlong)(_Size + (longlong)_Dst);
  }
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


/* [VA: 0x1400f9b50 | MOBILeditForensic.exe.c:85640] */
undefined8 * FUN_1400f9b50(longlong param_1,longlong *param_2,undefined8 param_3)

{
  char cVar1;
  char *pcVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  char *pcVar5;
  undefined8 local_res18 [2];
  undefined8 local_38 [7];
  
  pcVar2 = (char *)*param_2;
  local_res18[0] = param_3;
  if (*pcVar2 == '!') {
    cVar1 = pcVar2[1];
    pcVar5 = pcVar2 + 1;
    if (cVar1 == '-') {
      if (pcVar2[2] == '-') {
        *param_2 = (longlong)(pcVar2 + 3);
        puVar4 = (undefined8 *)FUN_1400fa320(pcVar5,param_2);
        return puVar4;
      }
    }
    else if (cVar1 == 'D') {
      if ((((pcVar2[2] == 'O') && (pcVar2[3] == 'C')) && (pcVar2[4] == 'T')) &&
         (((pcVar2[5] == 'Y' && (pcVar2[6] == 'P')) &&
          ((pcVar2[7] == 'E' && ((&DAT_1430210e0)[(byte)pcVar2[8]] != '\0')))))) {
        *param_2 = (longlong)(pcVar2 + 9);
        puVar4 = (undefined8 *)FUN_1400fa440(pcVar5,param_2);
        return puVar4;
      }
    }
    else if (((cVar1 == '[') && (pcVar2[2] == 'C')) &&
            ((pcVar2[3] == 'D' &&
             ((((pcVar2[4] == 'A' && (pcVar2[5] == 'T')) && (pcVar2[6] == 'A')) &&
              (pcVar2[7] == '[')))))) {
      *param_2 = (longlong)(pcVar2 + 8);
      puVar4 = FUN_1400fa380(param_1,param_2);
      return puVar4;
    }
    *param_2 = (longlong)pcVar5;
    cVar1 = *pcVar5;
    while( true ) {
      if (cVar1 == '>') {
        *param_2 = (longlong)(pcVar5 + 1);
        return (undefined8 *)0x0;
      }
      if (cVar1 == '\0') break;
      pcVar5 = pcVar5 + 1;
      *param_2 = (longlong)pcVar5;
      cVar1 = *pcVar5;
    }
    FUN_1400f5d30(local_38,"unexpected end of data",pcVar5);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
  }
  if (*pcVar2 != '?') {
    plVar3 = FUN_1400fa000(param_1,param_2,local_res18);
    return plVar3;
  }
  *param_2 = (longlong)(pcVar2 + 1);
  if ((((pcVar2[1] + 0xa8U & 0xdf) == 0) && ((pcVar2[2] + 0xb3U & 0xdf) == 0)) &&
     (((pcVar2[3] + 0xb4U & 0xdf) == 0 && ((&DAT_1430210e0)[(byte)pcVar2[4]] != '\0')))) {
    *param_2 = (longlong)(pcVar2 + 5);
    puVar4 = (undefined8 *)FUN_1400fa260(param_1,param_2);
    return puVar4;
  }
  puVar4 = (undefined8 *)FUN_1400fa2c0(param_1,param_2);
  return puVar4;
}


/* [VA: 0x1400f9cf0 | MOBILeditForensic.exe.c:85713] */
undefined8 * FUN_1400f9cf0(undefined *param_1,longlong *param_2,longlong *param_3)

{
  char cVar1;
  char *pcVar2;
  ulonglong *puVar3;
  undefined8 *puVar4;
  char *pcVar5;
  longlong *local_38;
  longlong local_30;
  longlong local_28;
  
  pcVar2 = (char *)*param_2;
  if (*pcVar2 == '!') {
    cVar1 = pcVar2[1];
    pcVar5 = pcVar2 + 1;
    if (cVar1 == '-') {
      if (pcVar2[2] == '-') {
        *param_2 = (longlong)(pcVar2 + 3);
        puVar4 = (undefined8 *)FUN_1400fa320(param_1,param_2);
        return puVar4;
      }
    }
    else if (cVar1 == 'D') {
      if ((((pcVar2[2] == 'O') && (pcVar2[3] == 'C')) && (pcVar2[4] == 'T')) &&
         (((pcVar2[5] == 'Y' && (pcVar2[6] == 'P')) &&
          ((pcVar2[7] == 'E' && ((&DAT_1430210e0)[(byte)pcVar2[8]] != '\0')))))) {
        *param_2 = (longlong)(pcVar2 + 9);
        puVar4 = (undefined8 *)FUN_1400fa440(&DAT_1430210e0,param_2);
        return puVar4;
      }
    }
    else if (((cVar1 == '[') && (pcVar2[2] == 'C')) &&
            ((pcVar2[3] == 'D' &&
             ((((pcVar2[4] == 'A' && (pcVar2[5] == 'T')) && (pcVar2[6] == 'A')) &&
              (pcVar2[7] == '[')))))) {
      *param_2 = (longlong)(pcVar2 + 8);
      puVar4 = FUN_1400fa380((longlong)param_1,param_2);
      return puVar4;
    }
    *param_2 = (longlong)pcVar5;
    cVar1 = *pcVar5;
    while( true ) {
      if (cVar1 == '>') {
        *param_2 = (longlong)(pcVar5 + 1);
        return (undefined8 *)0x0;
      }
      if (cVar1 == '\0') break;
      pcVar5 = pcVar5 + 1;
      *param_2 = (longlong)pcVar5;
      cVar1 = *pcVar5;
    }
    FUN_1400f5d30(&local_38,"unexpected end of data",pcVar5);
                    // WARNING: Subroutine does not return
    _CxxThrowException(&local_38,(ThrowInfo *)&DAT_1434a50c0);
  }
  if (*pcVar2 != '?') {
    local_38 = (longlong *)*param_3;
    local_28 = param_3[2];
    local_30 = local_38[1] - *local_38 >> 3;
    puVar3 = FUN_1400fa4f0(param_1,param_2,(longlong *)&local_38);
    return puVar3;
  }
  *param_2 = (longlong)(pcVar2 + 1);
  if ((((pcVar2[1] + 0xa8U & 0xdf) == 0) && ((pcVar2[2] + 0xb3U & 0xdf) == 0)) &&
     (((pcVar2[3] + 0xb4U & 0xdf) == 0 &&
      (param_1 = &DAT_1430210e0, (&DAT_1430210e0)[(byte)pcVar2[4]] != '\0')))) {
    *param_2 = (longlong)(pcVar2 + 5);
    puVar4 = (undefined8 *)FUN_1400fa260(&DAT_1430210e0,param_2);
    return puVar4;
  }
  puVar4 = (undefined8 *)FUN_1400fa2c0(param_1,param_2);
  return puVar4;
}


/* [VA: 0x1400f9ee0 | MOBILeditForensic.exe.c:85790] */
void FUN_1400f9ee0(longlong *param_1,ulonglong param_2)

{
  size_t _Size;
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  
  _Dst = (void *)param_1[1];
  lVar1 = *param_1;
  uVar2 = (longlong)_Dst - lVar1 >> 3;
  if (param_2 < uVar2) {
    param_1[1] = lVar1 + param_2 * 8;
    return;
  }
  if (uVar2 < param_2) {
    if ((ulonglong)(param_1[2] - lVar1 >> 3) < param_2) {
      FUN_1400fa750(param_1,param_2);
      return;
    }
    _Size = (param_2 - uVar2) * 8;
    memset(_Dst,0,_Size);
    param_1[1] = (longlong)(_Size + (longlong)_Dst);
  }
  return;
}


/* [VA: 0x1400fa000 | MOBILeditForensic.exe.c:85819] */
longlong * FUN_1400fa000(longlong param_1,longlong *param_2,undefined8 param_3)

{
  byte *pbVar1;
  char cVar2;
  char *pcVar3;
  longlong *plVar4;
  undefined1 *puVar5;
  byte *pbVar6;
  byte *pbVar7;
  longlong lVar8;
  byte *pbVar9;
  char *pcVar10;
  undefined8 local_38 [6];
  
  plVar4 = (longlong *)FUN_1400faab0((longlong *)(param_1 + 0x78),0x78);
  lVar8 = 0;
  *plVar4 = 0;
  plVar4[1] = 0;
  plVar4[2] = 0;
  plVar4[3] = 0;
  plVar4[7] = 0;
  *(undefined4 *)(plVar4 + 8) = 1;
  plVar4[9] = 0;
  plVar4[0xb] = 0;
  pbVar7 = (byte *)*param_2;
  cVar2 = (&DAT_143020d80)[*pbVar7];
  pbVar9 = pbVar7;
  while (cVar2 != '\0') {
    pbVar6 = pbVar9 + 1;
    pbVar9 = pbVar9 + 1;
    cVar2 = (&DAT_143020d80)[*pbVar6];
  }
  *param_2 = (longlong)pbVar9;
  if (pbVar9 == pbVar7) {
    FUN_1400f5d30(local_38,"expected element name",pbVar9);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
  }
  pbVar6 = pbVar7;
  if (*pbVar9 == 0x3a) {
    pbVar6 = pbVar9 + 1;
    *param_2 = (longlong)pbVar6;
    cVar2 = (&DAT_143020d80)[*pbVar6];
    pbVar9 = pbVar6;
    while (cVar2 != '\0') {
      pbVar1 = pbVar9 + 1;
      pbVar9 = pbVar9 + 1;
      cVar2 = (&DAT_143020d80)[*pbVar1];
    }
    *param_2 = (longlong)pbVar9;
    if (*pbVar9 == 0x3a) {
      FUN_1400f5d30(local_38,"second colon in element name",pbVar9);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
    }
    if (pbVar9 == pbVar6) {
      FUN_1400f5d30(local_38,"expected local part of element name",pbVar9);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
    }
  }
  plVar4[1] = (longlong)pbVar7;
  plVar4[4] = (longlong)pbVar9 - (longlong)pbVar7;
  *plVar4 = (longlong)pbVar6;
  pbVar7 = (byte *)*param_2;
  cVar2 = (&DAT_1430210e0)[*pbVar7];
  while (cVar2 != '\0') {
    pbVar9 = pbVar7 + 1;
    pbVar7 = pbVar7 + 1;
    cVar2 = (&DAT_1430210e0)[*pbVar9];
  }
  *param_2 = (longlong)pbVar7;
  FUN_1400fac60(param_1,param_2,(longlong)plVar4);
  pcVar3 = (char *)*param_2;
  if (*pcVar3 == '>') {
    *param_2 = (longlong)(pcVar3 + 1);
    FUN_1400faf80(param_1,param_2,(longlong)plVar4,param_3);
  }
  else {
    if (*pcVar3 != '/') {
      FUN_1400f5d30(local_38,"expected >",pcVar3);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
    }
    pcVar10 = pcVar3 + 1;
    *param_2 = (longlong)pcVar10;
    if (*pcVar10 != '>') {
      FUN_1400f5d30(local_38,"expected >",pcVar10);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
    }
    *param_2 = (longlong)(pcVar3 + 2);
  }
  puVar5 = (undefined1 *)plVar4[1];
  if (puVar5 == (undefined1 *)0x0) {
    puVar5 = &DAT_143676a44;
  }
  else {
    lVar8 = plVar4[4];
  }
  puVar5[lVar8] = 0;
  return plVar4;
}


/* [VA: 0x1400fa260 | MOBILeditForensic.exe.c:85926] */
undefined8 FUN_1400fa260(undefined8 param_1,longlong *param_2)

{
  char *pcVar1;
  undefined8 local_38 [7];
  
  while( true ) {
    pcVar1 = (char *)*param_2;
    if ((*pcVar1 == '?') && (pcVar1[1] == '>')) break;
    if (*pcVar1 == '\0') {
      FUN_1400f5d30(local_38,"unexpected end of data",pcVar1);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
    }
    *param_2 = (longlong)(pcVar1 + 1);
  }
  *param_2 = (longlong)(pcVar1 + 2);
  return 0;
}


/* [VA: 0x1400fa2c0 | MOBILeditForensic.exe.c:85948] */
undefined8 FUN_1400fa2c0(undefined8 param_1,longlong *param_2)

{
  char *pcVar1;
  undefined8 local_38 [7];
  
  while( true ) {
    pcVar1 = (char *)*param_2;
    if ((*pcVar1 == '?') && (pcVar1[1] == '>')) break;
    if (*pcVar1 == '\0') {
      FUN_1400f5d30(local_38,"unexpected end of data",pcVar1);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
    }
    *param_2 = (longlong)(pcVar1 + 1);
  }
  *param_2 = (longlong)(pcVar1 + 2);
  return 0;
}


/* [VA: 0x1400fa320 | MOBILeditForensic.exe.c:85970] */
undefined8 FUN_1400fa320(undefined8 param_1,undefined8 *param_2)

{
  char *pcVar1;
  undefined8 local_38 [7];
  
  while( true ) {
    pcVar1 = (char *)*param_2;
    if (((*pcVar1 == '-') && (pcVar1[1] == '-')) && (pcVar1[2] == '>')) break;
    if (*pcVar1 == '\0') {
      FUN_1400f5d30(local_38,"unexpected end of data",pcVar1);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
    }
    *param_2 = pcVar1 + 1;
  }
  *param_2 = pcVar1 + 3;
  return 0;
}


/* [VA: 0x1400fa380 | MOBILeditForensic.exe.c:85992] */
undefined8 * FUN_1400fa380(longlong param_1,longlong *param_2)

{
  char *pcVar1;
  longlong lVar2;
  undefined8 *puVar3;
  char *pcVar4;
  undefined8 local_38 [6];
  
  pcVar1 = (char *)*param_2;
  pcVar4 = pcVar1;
  while (((*pcVar4 != ']' || (pcVar4[1] != ']')) || (pcVar4[2] != '>'))) {
    if (*pcVar4 == '\0') {
      FUN_1400f5d30(local_38,"unexpected end of data",pcVar4);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
    }
    pcVar4 = pcVar4 + 1;
    *param_2 = (longlong)pcVar4;
  }
  puVar3 = (undefined8 *)FUN_1400faab0((longlong *)(param_1 + 0x78),0x78);
  puVar3[2] = 0;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[3] = 0;
  puVar3[7] = 0;
  puVar3[9] = 0;
  puVar3[0xb] = 0;
  *(undefined4 *)(puVar3 + 8) = 3;
  lVar2 = *param_2;
  puVar3[2] = pcVar1;
  puVar3[5] = lVar2 - (longlong)pcVar1;
  *(undefined1 *)*param_2 = 0;
  *param_2 = *param_2 + 3;
  return puVar3;
}


/* [VA: 0x1400fa440 | MOBILeditForensic.exe.c:86031] */
undefined8 FUN_1400fa440(undefined8 param_1,longlong *param_2)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined8 local_38 [7];
  
  pcVar3 = (char *)*param_2;
  cVar1 = *pcVar3;
  while( true ) {
    if (cVar1 == '>') {
      *param_2 = (longlong)(pcVar3 + 1);
      return 0;
    }
    if (cVar1 == '\0') break;
    pcVar3 = pcVar3 + 1;
    *param_2 = (longlong)pcVar3;
    if (cVar1 == '[') {
      iVar2 = 1;
      do {
        cVar1 = *pcVar3;
        if (cVar1 == '\0') {
          FUN_1400f5d30(local_38,"unexpected end of data",pcVar3);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
        }
        if (cVar1 == '[') {
          iVar2 = iVar2 + 1;
        }
        else if (cVar1 == ']') {
          iVar2 = iVar2 + -1;
        }
        pcVar3 = pcVar3 + 1;
        *param_2 = (longlong)pcVar3;
      } while (0 < iVar2);
    }
    cVar1 = *pcVar3;
  }
  FUN_1400f5d30(local_38,"unexpected end of data",pcVar3);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
}


/* [VA: 0x1400fa4f0 | MOBILeditForensic.exe.c:86077] */
ulonglong * FUN_1400fa4f0(undefined *param_1,longlong *param_2,longlong *param_3)

{
  char cVar1;
  char *pcVar2;
  ulonglong *puVar3;
  undefined1 *puVar4;
  byte *pbVar5;
  byte *pbVar6;
  ulonglong uVar7;
  byte *pbVar8;
  char *pcVar9;
  undefined8 local_48 [6];
  
  puVar3 = (ulonglong *)FUN_1400faab0((longlong *)(param_1 + 0x78),0x78);
  uVar7 = 0;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[3] = 0;
  puVar3[7] = 0;
  *(undefined4 *)(puVar3 + 8) = 1;
  puVar3[9] = 0;
  puVar3[0xb] = 0;
  pbVar6 = (byte *)*param_2;
  cVar1 = (&DAT_143020d80)[*pbVar6];
  pbVar8 = pbVar6;
  while (cVar1 != '\0') {
    pbVar8 = pbVar8 + 1;
    cVar1 = (&DAT_143020d80)[*pbVar8];
  }
  *param_2 = (longlong)pbVar8;
  if (pbVar8 == pbVar6) {
    FUN_1400f5d30(local_48,"expected element name",pbVar8);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
  }
  pbVar5 = pbVar6;
  if (*pbVar8 == 0x3a) {
    pbVar5 = pbVar8 + 1;
    *param_2 = (longlong)pbVar5;
    cVar1 = (&DAT_143020d80)[*pbVar5];
    pbVar8 = pbVar5;
    while (cVar1 != '\0') {
      pbVar8 = pbVar8 + 1;
      cVar1 = (&DAT_143020d80)[*pbVar8];
    }
    *param_2 = (longlong)pbVar8;
    if (*pbVar8 == 0x3a) {
      FUN_1400f5d30(local_48,"second colon in element name",pbVar8);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
    }
    if (pbVar8 == pbVar5) {
      FUN_1400f5d30(local_48,"expected local part of element name",pbVar8);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
    }
  }
  puVar3[1] = (ulonglong)pbVar6;
  puVar3[4] = (longlong)pbVar8 - (longlong)pbVar6;
  *puVar3 = (ulonglong)pbVar5;
  pbVar6 = (byte *)*param_2;
  cVar1 = (&DAT_1430210e0)[*pbVar6];
  while (cVar1 != '\0') {
    pbVar6 = pbVar6 + 1;
    cVar1 = (&DAT_1430210e0)[*pbVar6];
  }
  *param_2 = (longlong)pbVar6;
  FUN_1400fac60((longlong)param_1,param_2,(longlong)puVar3);
  FUN_1400fb560(puVar3,param_3);
  pcVar2 = (char *)*param_2;
  if (*pcVar2 == '>') {
    *param_2 = (longlong)(pcVar2 + 1);
    FUN_1400fb1e0(param_1,param_2,(longlong)puVar3,param_3);
  }
  else {
    if (*pcVar2 != '/') {
      FUN_1400f5d30(local_48,"expected >",pcVar2);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
    }
    pcVar9 = pcVar2 + 1;
    *param_2 = (longlong)pcVar9;
    if (*pcVar9 != '>') {
      FUN_1400f5d30(local_48,"expected >",pcVar9);
                    // WARNING: Subroutine does not return
      _CxxThrowException(local_48,(ThrowInfo *)&DAT_1434a50c0);
    }
    *param_2 = (longlong)(pcVar2 + 2);
  }
  puVar4 = (undefined1 *)puVar3[1];
  if (puVar4 == (undefined1 *)0x0) {
    puVar4 = &DAT_143676a44;
  }
  else {
    uVar7 = puVar3[4];
  }
  puVar4[uVar7] = 0;
  FUN_1400f97a0(param_3);
  return puVar3;
}


/* [VA: 0x1400fa750 | MOBILeditForensic.exe.c:86182] */
void FUN_1400fa750(longlong *param_1,ulonglong param_2)

{
  code *pcVar1;
  longlong lVar2;
  ulonglong uVar3;
  void *_Dst;
  longlong lVar4;
  ulonglong uVar5;
  
  if (0x1fffffffffffffff < param_2) {
    FUN_1400fa8f0();
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  uVar3 = param_1[2] - *param_1 >> 3;
  lVar4 = param_1[1] - *param_1 >> 3;
  if ((uVar3 <= 0x1fffffffffffffff - (uVar3 >> 1)) &&
     ((uVar3 = (uVar3 >> 1) + uVar3, uVar5 = param_2, uVar3 < param_2 ||
      (uVar5 = uVar3, uVar3 < 0x2000000000000000)))) {
    uVar3 = uVar5 * 8;
    if (uVar3 == 0) {
      _Dst = (void *)0x0;
    }
    else if (uVar3 < 0x1000) {
      _Dst = (void *)FUN_140e361a4(uVar3);
    }
    else {
      if (uVar3 + 0x27 <= uVar3) goto LAB_1400fa872;
      lVar2 = FUN_140e361a4(uVar3 + 0x27);
      if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      _Dst = (void *)(lVar2 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)_Dst - 8) = lVar2;
    }
    memset((void *)((longlong)_Dst + lVar4 * 8),0,(param_2 - lVar4) * 8);
    memmove(_Dst,(void *)*param_1,param_1[1] - *param_1);
    FID_conflict__Change_array(param_1,(longlong)_Dst,param_2,uVar5);
    return;
  }
LAB_1400fa872:
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}



// Library Function - Single Match
//  unsigned __int64 * __ptr64 __cdecl std::_Uninitialized_value_construct_n<struct
// std::_Parallelism_allocator<unsigned __int64> >(unsigned __int64 * __ptr64,unsigned
// __int64,struct std::_Parallelism_allocator<unsigned __int64> & __ptr64)
// 
// Library: Visual Studio 2019 Release

__uint64 * __cdecl
std::_Uninitialized_value_construct_n<>
          (__uint64 *param_1,__uint64 param_2,_Parallelism_allocator<> *param_3)

{
  memset(param_1,0,param_2 * 8);
  return param_1 + param_2;
}


/* [VA: 0x1400fa8f0 | MOBILeditForensic.exe.c:86250] */
void FUN_1400fa8f0(void)

{
                    // WARNING: Subroutine does not return
  std::_Xlength_error("vector too long");
}



// Library Function - Multiple Matches With Different Base Names
//  private: void __cdecl std::vector<struct CHN * __ptr64,class std::allocator<struct CHN *
// __ptr64> >::_Change_array(struct CHN * __ptr64 * __ptr64 const,unsigned __int64,unsigned __int64)
// __ptr64
//  private: void __cdecl std::vector<unsigned __int64,struct std::_Parallelism_allocator<unsigned
// __int64> >::_Change_array(unsigned __int64 * __ptr64 const,unsigned __int64,unsigned __int64)
// __ptr64
//  private: void __cdecl std::vector<unsigned __int64,class std::allocator<unsigned __int64>
// >::_Change_array(unsigned __int64 * __ptr64 const,unsigned __int64,unsigned __int64) __ptr64
// 
// Library: Visual Studio 2019 Release

void FID_conflict__Change_array
               (longlong *param_1,longlong param_2,longlong param_3,longlong param_4)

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
  }
  *param_1 = param_2;
  param_1[1] = param_2 + param_3 * 8;
  param_1[2] = param_2 + param_4 * 8;
  return;
}


/* [VA: 0x1400faa00 | MOBILeditForensic.exe.c:86297] */
void FUN_1400faa00(longlong *param_1,undefined4 param_2)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_1400faab0(param_1,0x78);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[7] = 0;
  *(undefined4 *)(puVar1 + 8) = param_2;
  puVar1[9] = 0;
  puVar1[0xb] = 0;
  return;
}


/* [VA: 0x1400faab0 | MOBILeditForensic.exe.c:86316] */
longlong FUN_1400faab0(longlong *param_1,ulonglong param_2)

{
  longlong *plVar1;
  ulonglong uVar2;
  longlong lVar3;
  
  lVar3 = (ulonglong)(-(int)param_1[1] & 7) + param_1[1];
  if ((ulonglong)param_1[2] < lVar3 + param_2) {
    uVar2 = param_2;
    if (param_2 < 0x10001) {
      uVar2 = 0x10000;
    }
    if ((code *)param_1[0x2003] == (code *)0x0) {
      lVar3 = thunk_FUN_140e361a4(uVar2 + 0x16);
    }
    else {
      lVar3 = (*(code *)param_1[0x2003])();
    }
    plVar1 = (longlong *)((ulonglong)(-(int)lVar3 & 7) + lVar3);
    *plVar1 = *param_1;
    plVar1 = plVar1 + 1;
    *param_1 = lVar3;
    param_1[2] = lVar3 + uVar2 + 0x16;
    lVar3 = (ulonglong)(-(int)plVar1 & 7) + (longlong)plVar1;
  }
  param_1[1] = lVar3 + param_2;
  return lVar3;
}


/* [VA: 0x1400fac60 | MOBILeditForensic.exe.c:86348] */
void FUN_1400fac60(longlong param_1,longlong *param_2,longlong param_3)

{
  byte *pbVar1;
  char cVar2;
  byte bVar3;
  longlong *plVar4;
  undefined1 *puVar5;
  byte *pbVar6;
  byte *pbVar7;
  longlong lVar8;
  byte *pbVar9;
  undefined8 local_58 [6];
  
  pbVar9 = (byte *)*param_2;
  if ((&DAT_143020f80)[*pbVar9] != '\0') {
    do {
      pbVar6 = pbVar9 + 1;
      *param_2 = (longlong)pbVar6;
      cVar2 = (&DAT_143020f80)[*pbVar6];
      while (cVar2 != '\0') {
        pbVar7 = pbVar6 + 1;
        pbVar6 = pbVar6 + 1;
        cVar2 = (&DAT_143020f80)[*pbVar7];
      }
      *param_2 = (longlong)pbVar6;
      if (pbVar6 == pbVar9) {
        FUN_1400f5d30(local_58,"expected attribute name",pbVar9);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
      }
      plVar4 = (longlong *)FUN_1400faab0((longlong *)(param_1 + 0x78),0x50);
      *plVar4 = 0;
      plVar4[1] = 0;
      plVar4[2] = 0;
      plVar4[3] = 0;
      plVar4[7] = 0;
      pbVar7 = (byte *)*param_2;
      pbVar6 = pbVar9;
      if (*pbVar7 == 0x3a) {
        pbVar6 = pbVar7 + 1;
        *param_2 = (longlong)pbVar6;
        cVar2 = (&DAT_143020f80)[*pbVar6];
        pbVar7 = pbVar6;
        while (cVar2 != '\0') {
          pbVar1 = pbVar7 + 1;
          pbVar7 = pbVar7 + 1;
          cVar2 = (&DAT_143020f80)[*pbVar1];
        }
        *param_2 = (longlong)pbVar7;
        if (pbVar7 == pbVar6) {
          FUN_1400f5d30(local_58,"expected local part of attribute name",pbVar6);
                    // WARNING: Subroutine does not return
          _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
        }
      }
      plVar4[1] = (longlong)pbVar9;
      plVar4[4] = (longlong)pbVar7 - (longlong)pbVar9;
      *plVar4 = (longlong)pbVar6;
      if (*(longlong *)(param_3 + 0x58) == 0) {
        plVar4[8] = 0;
        *(longlong **)(param_3 + 0x58) = plVar4;
      }
      else {
        plVar4[8] = *(longlong *)(param_3 + 0x60);
        *(longlong **)(*(longlong *)(param_3 + 0x60) + 0x48) = plVar4;
      }
      *(longlong **)(param_3 + 0x60) = plVar4;
      plVar4[7] = param_3;
      plVar4[9] = 0;
      pbVar9 = (byte *)*param_2;
      cVar2 = (&DAT_1430210e0)[*pbVar9];
      while (cVar2 != '\0') {
        pbVar6 = pbVar9 + 1;
        pbVar9 = pbVar9 + 1;
        cVar2 = (&DAT_1430210e0)[*pbVar6];
      }
      *param_2 = (longlong)pbVar9;
      if (*pbVar9 != 0x3d) {
        FUN_1400f5d30(local_58,"expected =",pbVar9);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
      }
      *param_2 = (longlong)(pbVar9 + 1);
      puVar5 = (undefined1 *)plVar4[1];
      if (puVar5 == (undefined1 *)0x0) {
        puVar5 = &DAT_143676a44;
        lVar8 = 0;
      }
      else {
        lVar8 = plVar4[4];
      }
      puVar5[lVar8] = 0;
      pbVar9 = (byte *)*param_2;
      cVar2 = (&DAT_1430210e0)[*pbVar9];
      while (cVar2 != '\0') {
        pbVar6 = pbVar9 + 1;
        pbVar9 = pbVar9 + 1;
        cVar2 = (&DAT_1430210e0)[*pbVar6];
      }
      *param_2 = (longlong)pbVar9;
      bVar3 = *pbVar9;
      if ((bVar3 != 0x27) && (bVar3 != 0x22)) {
        FUN_1400f5d30(local_58,"expected \' or \"",pbVar9);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
      }
      pbVar9 = pbVar9 + 1;
      *param_2 = (longlong)pbVar9;
      if (bVar3 == 0x27) {
        pbVar6 = FUN_1400fbdb0(param_2);
      }
      else {
        pbVar6 = FUN_1400fc010(param_2);
      }
      plVar4[2] = (longlong)pbVar9;
      plVar4[5] = (longlong)pbVar6 - (longlong)pbVar9;
      pbVar9 = (byte *)*param_2;
      if (*pbVar9 != bVar3) {
        FUN_1400f5d30(local_58,"expected \' or \"",pbVar9);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
      }
      *param_2 = (longlong)(pbVar9 + 1);
      puVar5 = (undefined1 *)plVar4[2];
      if (puVar5 == (undefined1 *)0x0) {
        puVar5 = &DAT_143676a44;
        lVar8 = 0;
      }
      else {
        lVar8 = plVar4[5];
      }
      puVar5[lVar8] = 0;
      pbVar9 = (byte *)*param_2;
      cVar2 = (&DAT_1430210e0)[*pbVar9];
      while (cVar2 != '\0') {
        pbVar6 = pbVar9 + 1;
        pbVar9 = pbVar9 + 1;
        cVar2 = (&DAT_1430210e0)[*pbVar6];
      }
      *param_2 = (longlong)pbVar9;
    } while ((&DAT_143020f80)[*pbVar9] != '\0');
  }
  return;
}


/* [VA: 0x1400faf80 | MOBILeditForensic.exe.c:86496] */
void FUN_1400faf80(longlong param_1,longlong *param_2,longlong param_3,undefined8 param_4)

{
  byte *pbVar1;
  char cVar2;
  longlong lVar3;
  byte bVar4;
  undefined8 *puVar5;
  char *pcVar6;
  byte *pbVar7;
  byte *pbVar8;
  undefined8 local_58 [6];
  
  while( true ) {
    pbVar8 = (byte *)*param_2;
    cVar2 = (&DAT_1430210e0)[*pbVar8];
    pbVar7 = pbVar8;
    while (cVar2 != '\0') {
      pbVar1 = pbVar7 + 1;
      pbVar7 = pbVar7 + 1;
      cVar2 = (&DAT_1430210e0)[*pbVar1];
    }
    *param_2 = (longlong)pbVar7;
    bVar4 = *pbVar7;
    while( true ) {
      if (bVar4 == 0) {
        FUN_1400f5d30(local_58,"unexpected end of data",*param_2);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
      }
      if (bVar4 == 0x3c) break;
      *param_2 = (longlong)pbVar8;
      pbVar7 = FUN_1400fc920(param_2);
      puVar5 = (undefined8 *)FUN_1400faab0((longlong *)(param_1 + 0x78),0x78);
      *puVar5 = 0;
      puVar5[1] = 0;
      puVar5[3] = 0;
      puVar5[7] = 0;
      *(undefined4 *)(puVar5 + 8) = 2;
      puVar5[9] = 0;
      puVar5[0xb] = 0;
      puVar5[2] = pbVar8;
      puVar5[5] = (longlong)pbVar7 - (longlong)pbVar8;
      if (*(longlong *)(param_3 + 0x48) == 0) {
        puVar5[0xd] = 0;
        *(undefined8 **)(param_3 + 0x48) = puVar5;
      }
      else {
        puVar5[0xd] = *(undefined8 *)(param_3 + 0x50);
        *(undefined8 **)(*(longlong *)(param_3 + 0x50) + 0x70) = puVar5;
      }
      *(undefined8 **)(param_3 + 0x50) = puVar5;
      puVar5[7] = param_3;
      puVar5[0xe] = 0;
      pcVar6 = &DAT_143676a44;
      if (*(char **)(param_3 + 0x10) != (char *)0x0) {
        pcVar6 = *(char **)(param_3 + 0x10);
      }
      if (*pcVar6 == '\0') {
        *(byte **)(param_3 + 0x10) = pbVar8;
        *(longlong *)(param_3 + 0x28) = (longlong)pbVar7 - (longlong)pbVar8;
      }
      bVar4 = *(byte *)*param_2;
      *pbVar7 = 0;
    }
    lVar3 = *param_2;
    if (*(char *)(lVar3 + 1) == '/') break;
    *param_2 = lVar3 + 1;
    puVar5 = FUN_1400f9b50(param_1,param_2,param_4);
    if (puVar5 != (undefined8 *)0x0) {
      if (*(longlong *)(param_3 + 0x48) == 0) {
        puVar5[0xd] = 0;
        *(undefined8 **)(param_3 + 0x48) = puVar5;
        *(undefined8 **)(param_3 + 0x50) = puVar5;
        puVar5[7] = param_3;
        puVar5[0xe] = 0;
      }
      else {
        puVar5[0xd] = *(undefined8 *)(param_3 + 0x50);
        *(undefined8 **)(*(longlong *)(param_3 + 0x50) + 0x70) = puVar5;
        *(undefined8 **)(param_3 + 0x50) = puVar5;
        puVar5[7] = param_3;
        puVar5[0xe] = 0;
      }
    }
  }
  pbVar8 = (byte *)(lVar3 + 2);
  *param_2 = (longlong)pbVar8;
  cVar2 = (&DAT_143020c80)[*pbVar8];
  while (cVar2 != '\0') {
    pbVar7 = pbVar8 + 1;
    pbVar8 = pbVar8 + 1;
    cVar2 = (&DAT_143020c80)[*pbVar7];
  }
  *param_2 = (longlong)pbVar8;
  cVar2 = (&DAT_1430210e0)[*pbVar8];
  while (cVar2 != '\0') {
    pbVar7 = pbVar8 + 1;
    pbVar8 = pbVar8 + 1;
    cVar2 = (&DAT_1430210e0)[*pbVar7];
  }
  *param_2 = (longlong)pbVar8;
  if (*pbVar8 != 0x3e) {
    FUN_1400f5d30(local_58,"expected >",pbVar8);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
  }
  *param_2 = (longlong)(pbVar8 + 1);
  return;
}


/* [VA: 0x1400fb1e0 | MOBILeditForensic.exe.c:86609] */
void FUN_1400fb1e0(undefined *param_1,longlong *param_2,longlong param_3,longlong *param_4)

{
  byte *pbVar1;
  char cVar2;
  longlong lVar3;
  byte bVar4;
  undefined8 *puVar5;
  char *pcVar6;
  byte *pbVar7;
  byte *pbVar8;
  undefined8 local_58 [6];
  
  while( true ) {
    pbVar8 = (byte *)*param_2;
    cVar2 = (&DAT_1430210e0)[*pbVar8];
    pbVar7 = pbVar8;
    while (cVar2 != '\0') {
      pbVar1 = pbVar7 + 1;
      pbVar7 = pbVar7 + 1;
      cVar2 = (&DAT_1430210e0)[*pbVar1];
    }
    *param_2 = (longlong)pbVar7;
    bVar4 = *pbVar7;
    while( true ) {
      if (bVar4 == 0) {
        FUN_1400f5d30(local_58,"unexpected end of data",*param_2);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
      }
      if (bVar4 == 0x3c) break;
      *param_2 = (longlong)pbVar8;
      pbVar7 = FUN_1400fc920(param_2);
      puVar5 = (undefined8 *)FUN_1400faab0((longlong *)(param_1 + 0x78),0x78);
      *puVar5 = 0;
      puVar5[1] = 0;
      puVar5[3] = 0;
      puVar5[7] = 0;
      *(undefined4 *)(puVar5 + 8) = 2;
      puVar5[9] = 0;
      puVar5[0xb] = 0;
      puVar5[2] = pbVar8;
      puVar5[5] = (longlong)pbVar7 - (longlong)pbVar8;
      if (*(longlong *)(param_3 + 0x48) == 0) {
        puVar5[0xd] = 0;
        *(undefined8 **)(param_3 + 0x48) = puVar5;
      }
      else {
        puVar5[0xd] = *(undefined8 *)(param_3 + 0x50);
        *(undefined8 **)(*(longlong *)(param_3 + 0x50) + 0x70) = puVar5;
      }
      *(undefined8 **)(param_3 + 0x50) = puVar5;
      puVar5[7] = param_3;
      puVar5[0xe] = 0;
      pcVar6 = &DAT_143676a44;
      if (*(char **)(param_3 + 0x10) != (char *)0x0) {
        pcVar6 = *(char **)(param_3 + 0x10);
      }
      if (*pcVar6 == '\0') {
        *(byte **)(param_3 + 0x10) = pbVar8;
        *(longlong *)(param_3 + 0x28) = (longlong)pbVar7 - (longlong)pbVar8;
      }
      bVar4 = *(byte *)*param_2;
      *pbVar7 = 0;
    }
    lVar3 = *param_2;
    if (*(char *)(lVar3 + 1) == '/') break;
    *param_2 = lVar3 + 1;
    puVar5 = FUN_1400f9cf0(param_1,param_2,param_4);
    if (puVar5 != (undefined8 *)0x0) {
      if (*(longlong *)(param_3 + 0x48) == 0) {
        puVar5[0xd] = 0;
        *(undefined8 **)(param_3 + 0x48) = puVar5;
        *(undefined8 **)(param_3 + 0x50) = puVar5;
        puVar5[7] = param_3;
        puVar5[0xe] = 0;
      }
      else {
        puVar5[0xd] = *(undefined8 *)(param_3 + 0x50);
        *(undefined8 **)(*(longlong *)(param_3 + 0x50) + 0x70) = puVar5;
        *(undefined8 **)(param_3 + 0x50) = puVar5;
        puVar5[7] = param_3;
        puVar5[0xe] = 0;
      }
    }
  }
  pbVar8 = (byte *)(lVar3 + 2);
  *param_2 = (longlong)pbVar8;
  cVar2 = (&DAT_143020c80)[*pbVar8];
  while (cVar2 != '\0') {
    pbVar7 = pbVar8 + 1;
    pbVar8 = pbVar8 + 1;
    cVar2 = (&DAT_143020c80)[*pbVar7];
  }
  *param_2 = (longlong)pbVar8;
  cVar2 = (&DAT_1430210e0)[*pbVar8];
  while (cVar2 != '\0') {
    pbVar7 = pbVar8 + 1;
    pbVar8 = pbVar8 + 1;
    cVar2 = (&DAT_1430210e0)[*pbVar7];
  }
  *param_2 = (longlong)pbVar8;
  if (*pbVar8 != 0x3e) {
    FUN_1400f5d30(local_58,"expected >",pbVar8);
                    // WARNING: Subroutine does not return
    _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
  }
  *param_2 = (longlong)(pbVar8 + 1);
  return;
}


/* [VA: 0x1400fb440 | MOBILeditForensic.exe.c:86722] */
ulonglong FUN_1400fb440(undefined8 param_1,ulonglong *param_2)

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


/* [VA: 0x1400fb4d0 | MOBILeditForensic.exe.c:86754] */
void * FUN_1400fb4d0(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (void *)((longlong)param_3 + (param_2 - (longlong)param_1 >> 3) * 8);
}


/* [VA: 0x1400fb520 | MOBILeditForensic.exe.c:86763] */
longlong FUN_1400fb520(void *param_1,longlong param_2)

{
  memset(param_1,0,param_2 - (longlong)param_1);
  return param_2;
}


/* [VA: 0x1400fb560 | MOBILeditForensic.exe.c:86772] */
void FUN_1400fb560(ulonglong *param_1,longlong *param_2)

{
  char *pcVar1;
  ulonglong *puVar2;
  longlong *plVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined1 *puVar6;
  ulonglong uVar7;
  ulonglong *puVar8;
  char *pcVar9;
  longlong lVar10;
  ulonglong *local_res8;
  undefined8 local_58 [6];
  
  puVar8 = (ulonglong *)0x0;
  for (puVar2 = (ulonglong *)param_1[0xb]; puVar2 != (ulonglong *)0x0;
      puVar2 = (ulonglong *)puVar2[9]) {
    pcVar9 = (char *)puVar2[1];
    if (pcVar9 != (char *)0x0) {
      if ((pcVar9 < (char *)*puVar2) && (lVar5 = (longlong)*puVar2 - (longlong)pcVar9, lVar5 != 1))
      {
        if (lVar5 == 4) {
          lVar5 = 0;
          if (pcVar9 < (char *)*puVar2) {
            lVar5 = (*puVar2 - (longlong)pcVar9) + -1;
          }
          if (lVar5 != 3) goto LAB_1400fb6a0;
          pcVar1 = pcVar9 + 3;
          if (pcVar9 < pcVar1) {
            lVar5 = (longlong)&DAT_1430210a8 - (longlong)pcVar9;
            do {
              if (*pcVar9 != pcVar9[lVar5]) goto LAB_1400fb6a0;
              pcVar9 = pcVar9 + 1;
            } while (pcVar9 < pcVar1);
          }
          puVar2[3] = (ulonglong)"http://www.w3.org/XML/1998/namespace";
          puVar2[6] = 0x24;
        }
        else if (lVar5 == 6) {
          pcVar1 = pcVar9 + 5;
          if (pcVar9 < pcVar1) {
            lVar5 = (longlong)"xmlns" - (longlong)pcVar9;
            do {
              if (*pcVar9 != pcVar9[lVar5]) goto LAB_1400fb6a0;
              pcVar9 = pcVar9 + 1;
            } while (pcVar9 < pcVar1);
          }
          puVar2[3] = (ulonglong)"http://www.w3.org/2000/xmlns/";
          puVar2[6] = 0x1d;
          plVar3 = (longlong *)*param_2;
          puVar4 = (undefined8 *)plVar3[1];
          local_res8 = puVar2;
          if (puVar4 == (undefined8 *)plVar3[2]) {
            FUN_1400fcbe0(plVar3,puVar4,&local_res8);
          }
          else {
            *puVar4 = puVar2;
            plVar3[1] = plVar3[1] + 8;
          }
        }
        else {
LAB_1400fb6a0:
          if (puVar8 == (ulonglong *)0x0) {
            puVar8 = puVar2;
          }
        }
      }
      else if (puVar2[4] == 5) {
        pcVar1 = pcVar9 + 5;
        if (pcVar9 < pcVar1) {
          lVar5 = (longlong)"xmlns" - (longlong)pcVar9;
          do {
            if (*pcVar9 != pcVar9[lVar5]) goto LAB_1400fb6e2;
            pcVar9 = pcVar9 + 1;
          } while (pcVar9 < pcVar1);
        }
        puVar2[3] = (ulonglong)"http://www.w3.org/2000/xmlns/";
        puVar2[6] = 0x1d;
        param_2[2] = (longlong)puVar2;
      }
    }
LAB_1400fb6e2:
    if (puVar2[7] == 0) break;
  }
  uVar7 = param_1[1];
  if (((uVar7 == 0) || (*param_1 <= uVar7)) || (*param_1 - uVar7 == 1)) {
    lVar5 = param_2[2];
    if (lVar5 != 0) {
      puVar6 = *(undefined1 **)(lVar5 + 0x10);
      if (puVar6 == (undefined1 *)0x0) {
        uVar7 = 0;
        puVar6 = &DAT_143676a44;
      }
      else {
        uVar7 = *(ulonglong *)(lVar5 + 0x28);
      }
      param_1[3] = (ulonglong)puVar6;
      param_1[6] = uVar7;
    }
  }
  else {
    FUN_1400fb910(param_2,param_1);
  }
joined_r0x0001400fb769:
  if (puVar8 == (ulonglong *)0x0) {
    return;
  }
  uVar7 = puVar8[1];
  if (((uVar7 != 0) && (uVar7 < *puVar8)) &&
     ((*puVar8 - uVar7 != 1 && ((puVar8[3] == 0 || (puVar8[6] == 0)))))) {
    lVar5 = ((longlong *)*param_2)[1];
    do {
      if (lVar5 == *(longlong *)*param_2) {
        FUN_1400f5d30(local_58,"No namespace definition found",0);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_58,(ThrowInfo *)&DAT_1434a50c0);
      }
      plVar3 = *(longlong **)(lVar5 + -8);
      if (*plVar3 == 0) {
        lVar10 = 0;
      }
      else {
        lVar10 = (plVar3[4] + plVar3[1]) - *plVar3;
      }
      pcVar9 = &DAT_143676a44;
      if ((char *)**(undefined8 **)(lVar5 + -8) != (char *)0x0) {
        pcVar9 = (char *)**(undefined8 **)(lVar5 + -8);
      }
      if (lVar10 == (*puVar8 - uVar7) + -1) {
        pcVar1 = pcVar9 + lVar10;
        if (pcVar1 <= pcVar9) goto LAB_1400fb822;
        lVar10 = uVar7 - (longlong)pcVar9;
        while (*pcVar9 == pcVar9[lVar10]) {
          pcVar9 = pcVar9 + 1;
          if (pcVar1 <= pcVar9) goto LAB_1400fb822;
        }
      }
      lVar5 = lVar5 + -8;
    } while( true );
  }
  goto LAB_1400fb848;
LAB_1400fb822:
  puVar6 = *(undefined1 **)(*(longlong *)(lVar5 + -8) + 0x10);
  if (puVar6 == (undefined1 *)0x0) {
    uVar7 = 0;
    puVar6 = &DAT_143676a44;
  }
  else {
    uVar7 = *(ulonglong *)(*(longlong *)(lVar5 + -8) + 0x28);
  }
  puVar8[3] = (ulonglong)puVar6;
  puVar8[6] = uVar7;
LAB_1400fb848:
  if (puVar8[7] == 0) {
    return;
  }
  puVar8 = (ulonglong *)puVar8[9];
  goto joined_r0x0001400fb769;
}


/* [VA: 0x1400fb910 | MOBILeditForensic.exe.c:86936] */
void FUN_1400fb910(undefined8 *param_1,undefined8 *param_2)

{
  char *pcVar1;
  longlong *plVar2;
  longlong *plVar3;
  char *pcVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  longlong lVar8;
  undefined1 *puVar9;
  undefined8 local_38 [6];
  
  puVar9 = (undefined1 *)param_2[1];
  puVar5 = (undefined1 *)0x0;
  puVar6 = puVar5;
  if (puVar9 == (undefined1 *)0x0) {
    puVar9 = &DAT_143676a44;
  }
  else if (puVar9 < (undefined1 *)*param_2) {
    puVar6 = (undefined1 *)*param_2 + (-1 - (longlong)puVar9);
  }
  plVar3 = (longlong *)((undefined8 *)*param_1)[1];
  while( true ) {
    do {
      if (plVar3 == *(longlong **)*param_1) {
        FUN_1400f5d30(local_38,"No namespace definition found",0);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
      }
      plVar2 = (longlong *)plVar3[-1];
      plVar3 = plVar3 + -1;
      puVar7 = puVar5;
      if (*plVar2 != 0) {
        puVar7 = (undefined1 *)((plVar2[4] + plVar2[1]) - *plVar2);
      }
      pcVar4 = &DAT_143676a44;
      if (*(char **)*plVar3 != (char *)0x0) {
        pcVar4 = *(char **)*plVar3;
      }
    } while (puVar7 != puVar6);
    pcVar1 = pcVar4 + (longlong)puVar7;
    if (pcVar1 <= pcVar4) break;
    lVar8 = (longlong)puVar9 - (longlong)pcVar4;
    while (*pcVar4 == pcVar4[lVar8]) {
      pcVar4 = pcVar4 + 1;
      if (pcVar1 <= pcVar4) goto LAB_1400fb9c6;
    }
  }
LAB_1400fb9c6:
  lVar8 = *(longlong *)(*plVar3 + 0x10);
  if (lVar8 == 0) {
    param_2[6] = 0;
    param_2[3] = &DAT_143676a44;
  }
  else {
    param_2[6] = *(undefined8 *)(*plVar3 + 0x28);
    param_2[3] = lVar8;
  }
  return;
}


/* [VA: 0x1400fba70 | MOBILeditForensic.exe.c:87001] */
void FUN_1400fba70(undefined8 *param_1,undefined8 param_2)

{
  longlong *plVar1;
  undefined8 *puVar2;
  undefined8 local_res10 [3];
  
  plVar1 = (longlong *)*param_1;
  puVar2 = (undefined8 *)plVar1[1];
  if (puVar2 != (undefined8 *)plVar1[2]) {
    *puVar2 = param_2;
    plVar1[1] = plVar1[1] + 8;
    return;
  }
  local_res10[0] = param_2;
  FUN_1400fcbe0(plVar1,puVar2,local_res10);
  return;
}


/* [VA: 0x1400fbac0 | MOBILeditForensic.exe.c:87022] */
ulonglong FUN_1400fbac0(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (param_2 < 0x2000000000000000) {
    uVar2 = param_2 * 8;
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


/* [VA: 0x1400fbb30 | MOBILeditForensic.exe.c:87054] */
void FUN_1400fbb30(longlong *param_1)

{
  undefined8 *puVar1;
  
  puVar1 = (undefined8 *)FUN_1400faab0(param_1,0x50);
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  puVar1[7] = 0;
  return;
}


/* [VA: 0x1400fbdb0 | MOBILeditForensic.exe.c:87070] */
byte * FUN_1400fbdb0(undefined8 *param_1)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  ulonglong uVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *local_res8;
  undefined8 local_38 [6];
  
  pbVar5 = (byte *)*param_1;
  cVar1 = (&DAT_143020780)[*pbVar5];
  while (cVar1 != '\0') {
    pbVar6 = pbVar5 + 1;
    pbVar5 = pbVar5 + 1;
    cVar1 = (&DAT_143020780)[*pbVar6];
  }
  *param_1 = pbVar5;
  uVar4 = (ulonglong)*pbVar5;
  cVar1 = (&DAT_143020a80)[uVar4];
  local_res8 = pbVar5;
  do {
    if (cVar1 == '\0') {
      *param_1 = pbVar5;
      return local_res8;
    }
    if ((char)uVar4 != '&') goto LAB_1400fbfa8;
    bVar2 = pbVar5[1];
    if (bVar2 == 0x23) {
      uVar3 = 0;
      if (pbVar5[2] == 0x78) {
        pbVar6 = pbVar5 + 3;
        bVar2 = (&DAT_143020b80)[pbVar5[3]];
        uVar3 = 0;
        while (bVar2 != 0xff) {
          pbVar6 = pbVar6 + 1;
          uVar3 = uVar3 * 0x10 + (uint)bVar2;
          bVar2 = (&DAT_143020b80)[*pbVar6];
        }
      }
      else {
        pbVar6 = pbVar5 + 2;
        bVar2 = (&DAT_143020b80)[pbVar5[2]];
        while (bVar2 != 0xff) {
          pbVar6 = pbVar6 + 1;
          uVar3 = (uint)bVar2 + uVar3 * 10;
          bVar2 = (&DAT_143020b80)[*pbVar6];
        }
      }
      FUN_1400fc550((longlong *)&local_res8,uVar3);
      if (*pbVar6 != 0x3b) {
        FUN_1400f5d30(local_38,"expected ;",pbVar6);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
      }
      pbVar5 = pbVar6 + 1;
    }
    else {
      if (bVar2 == 0x61) {
        if (pbVar5[2] == 0x6d) {
          if ((pbVar5[3] == 0x70) && (pbVar5[4] == 0x3b)) {
            *local_res8 = 0x26;
            pbVar5 = pbVar5 + 5;
          }
          else {
LAB_1400fbfa8:
            bVar2 = *pbVar5;
            pbVar5 = pbVar5 + 1;
            *local_res8 = bVar2;
          }
        }
        else {
          if ((((pbVar5[2] != 0x70) || (pbVar5[3] != 0x6f)) || (pbVar5[4] != 0x73)) ||
             (pbVar5[5] != 0x3b)) goto LAB_1400fbfa8;
          *local_res8 = 0x27;
          pbVar5 = pbVar5 + 6;
        }
      }
      else if (bVar2 == 0x67) {
        if ((pbVar5[2] != 0x74) || (pbVar5[3] != 0x3b)) goto LAB_1400fbfa8;
        *local_res8 = 0x3e;
        pbVar5 = pbVar5 + 4;
      }
      else if (bVar2 == 0x6c) {
        if ((pbVar5[2] != 0x74) || (pbVar5[3] != 0x3b)) goto LAB_1400fbfa8;
        *local_res8 = 0x3c;
        pbVar5 = pbVar5 + 4;
      }
      else {
        if ((((bVar2 != 0x71) || (pbVar5[2] != 0x75)) || (pbVar5[3] != 0x6f)) ||
           ((pbVar5[4] != 0x74 || (pbVar5[5] != 0x3b)))) goto LAB_1400fbfa8;
        *local_res8 = 0x22;
        pbVar5 = pbVar5 + 6;
      }
      local_res8 = local_res8 + 1;
    }
    uVar4 = (ulonglong)*pbVar5;
    cVar1 = (&DAT_143020a80)[*pbVar5];
  } while( true );
}


/* [VA: 0x1400fc010 | MOBILeditForensic.exe.c:87175] */
byte * FUN_1400fc010(undefined8 *param_1)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  ulonglong uVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *local_res8;
  undefined8 local_38 [6];
  
  pbVar5 = (byte *)*param_1;
  cVar1 = (&DAT_143020680)[*pbVar5];
  while (cVar1 != '\0') {
    pbVar6 = pbVar5 + 1;
    pbVar5 = pbVar5 + 1;
    cVar1 = (&DAT_143020680)[*pbVar6];
  }
  *param_1 = pbVar5;
  uVar4 = (ulonglong)*pbVar5;
  cVar1 = (&DAT_143020980)[uVar4];
  local_res8 = pbVar5;
  do {
    if (cVar1 == '\0') {
      *param_1 = pbVar5;
      return local_res8;
    }
    if ((char)uVar4 != '&') goto LAB_1400fc208;
    bVar2 = pbVar5[1];
    if (bVar2 == 0x23) {
      uVar3 = 0;
      if (pbVar5[2] == 0x78) {
        pbVar6 = pbVar5 + 3;
        bVar2 = (&DAT_143020b80)[pbVar5[3]];
        uVar3 = 0;
        while (bVar2 != 0xff) {
          pbVar6 = pbVar6 + 1;
          uVar3 = uVar3 * 0x10 + (uint)bVar2;
          bVar2 = (&DAT_143020b80)[*pbVar6];
        }
      }
      else {
        pbVar6 = pbVar5 + 2;
        bVar2 = (&DAT_143020b80)[pbVar5[2]];
        while (bVar2 != 0xff) {
          pbVar6 = pbVar6 + 1;
          uVar3 = (uint)bVar2 + uVar3 * 10;
          bVar2 = (&DAT_143020b80)[*pbVar6];
        }
      }
      FUN_1400fc550((longlong *)&local_res8,uVar3);
      if (*pbVar6 != 0x3b) {
        FUN_1400f5d30(local_38,"expected ;",pbVar6);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
      }
      pbVar5 = pbVar6 + 1;
    }
    else {
      if (bVar2 == 0x61) {
        if (pbVar5[2] == 0x6d) {
          if ((pbVar5[3] == 0x70) && (pbVar5[4] == 0x3b)) {
            *local_res8 = 0x26;
            pbVar5 = pbVar5 + 5;
          }
          else {
LAB_1400fc208:
            bVar2 = *pbVar5;
            pbVar5 = pbVar5 + 1;
            *local_res8 = bVar2;
          }
        }
        else {
          if ((((pbVar5[2] != 0x70) || (pbVar5[3] != 0x6f)) || (pbVar5[4] != 0x73)) ||
             (pbVar5[5] != 0x3b)) goto LAB_1400fc208;
          *local_res8 = 0x27;
          pbVar5 = pbVar5 + 6;
        }
      }
      else if (bVar2 == 0x67) {
        if ((pbVar5[2] != 0x74) || (pbVar5[3] != 0x3b)) goto LAB_1400fc208;
        *local_res8 = 0x3e;
        pbVar5 = pbVar5 + 4;
      }
      else if (bVar2 == 0x6c) {
        if ((pbVar5[2] != 0x74) || (pbVar5[3] != 0x3b)) goto LAB_1400fc208;
        *local_res8 = 0x3c;
        pbVar5 = pbVar5 + 4;
      }
      else {
        if ((((bVar2 != 0x71) || (pbVar5[2] != 0x75)) || (pbVar5[3] != 0x6f)) ||
           ((pbVar5[4] != 0x74 || (pbVar5[5] != 0x3b)))) goto LAB_1400fc208;
        *local_res8 = 0x22;
        pbVar5 = pbVar5 + 6;
      }
      local_res8 = local_res8 + 1;
    }
    uVar4 = (ulonglong)*pbVar5;
    cVar1 = (&DAT_143020980)[*pbVar5];
  } while( true );
}


/* [VA: 0x1400fc270 | MOBILeditForensic.exe.c:87280] */
undefined1 FUN_1400fc270(longlong param_1,longlong param_2,longlong *param_3,longlong param_4)

{
  undefined1 uVar1;
  byte *pbVar2;
  undefined8 *puVar3;
  char *pcVar4;
  
  *param_3 = param_4;
  pbVar2 = FUN_1400fc920(param_3);
  puVar3 = (undefined8 *)FUN_1400faab0((longlong *)(param_1 + 0x78),0x78);
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[3] = 0;
  puVar3[7] = 0;
  *(undefined4 *)(puVar3 + 8) = 2;
  puVar3[9] = 0;
  puVar3[0xb] = 0;
  puVar3[2] = param_4;
  puVar3[5] = (longlong)pbVar2 - param_4;
  if (*(longlong *)(param_2 + 0x48) == 0) {
    puVar3[0xd] = 0;
    *(undefined8 **)(param_2 + 0x48) = puVar3;
  }
  else {
    puVar3[0xd] = *(undefined8 *)(param_2 + 0x50);
    *(undefined8 **)(*(longlong *)(param_2 + 0x50) + 0x70) = puVar3;
  }
  *(undefined8 **)(param_2 + 0x50) = puVar3;
  puVar3[7] = param_2;
  puVar3[0xe] = 0;
  pcVar4 = &DAT_143676a44;
  if (*(char **)(param_2 + 0x10) != (char *)0x0) {
    pcVar4 = *(char **)(param_2 + 0x10);
  }
  if (*pcVar4 == '\0') {
    *(longlong *)(param_2 + 0x10) = param_4;
    *(longlong *)(param_2 + 0x28) = (longlong)pbVar2 - param_4;
  }
  uVar1 = *(undefined1 *)*param_3;
  *pbVar2 = 0;
  return uVar1;
}


/* [VA: 0x1400fc370 | MOBILeditForensic.exe.c:87326] */
longlong FUN_1400fc370(void *param_1,longlong param_2,void *param_3)

{
  memmove(param_3,param_1,param_2 - (longlong)param_1);
  return (param_2 - (longlong)param_1) + (longlong)param_3;
}


/* [VA: 0x1400fc550 | MOBILeditForensic.exe.c:87335] */
void FUN_1400fc550(longlong *param_1,uint param_2)

{
  byte *pbVar1;
  byte bVar2;
  undefined8 local_38 [7];
  
  bVar2 = (byte)param_2;
  if (param_2 < 0x80) {
    pbVar1 = (byte *)*param_1;
    *pbVar1 = bVar2;
    *param_1 = (longlong)(pbVar1 + 1);
    return;
  }
  pbVar1 = (byte *)*param_1;
  if (param_2 < 0x800) {
    pbVar1[1] = bVar2 & 0x3f | 0x80;
    *pbVar1 = (byte)(param_2 >> 6) | 0xc0;
    *param_1 = (longlong)(pbVar1 + 2);
    return;
  }
  if (param_2 < 0x10000) {
    pbVar1[2] = bVar2 & 0x3f | 0x80;
    pbVar1[1] = (byte)(param_2 >> 6) & 0x3f | 0x80;
    *pbVar1 = (byte)(param_2 >> 0xc) | 0xe0;
    *param_1 = (longlong)(pbVar1 + 3);
    return;
  }
  if (param_2 < 0x110000) {
    pbVar1[3] = bVar2 & 0x3f | 0x80;
    pbVar1[2] = (byte)(param_2 >> 6) & 0x3f | 0x80;
    pbVar1[1] = (byte)(param_2 >> 0xc) & 0x3f | 0x80;
    *pbVar1 = (byte)(param_2 >> 0x12) | 0xf0;
    *param_1 = (longlong)(pbVar1 + 4);
    return;
  }
  FUN_1400f5d30(local_38,"invalid numeric character entity",pbVar1);
                    // WARNING: Subroutine does not return
  _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
}


/* [VA: 0x1400fc6c0 | MOBILeditForensic.exe.c:87378] */
byte * FUN_1400fc6c0(undefined8 *param_1)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *local_res8;
  undefined8 local_38 [6];
  
  pbVar4 = (byte *)*param_1;
  cVar1 = (&DAT_143020480)[*pbVar4];
  while (cVar1 != '\0') {
    pbVar5 = pbVar4 + 1;
    pbVar4 = pbVar4 + 1;
    cVar1 = (&DAT_143020480)[*pbVar5];
  }
  *param_1 = pbVar4;
  local_res8 = pbVar4;
LAB_1400fc70c:
  if ((&DAT_143020880)[*pbVar4] == '\0') {
    *param_1 = pbVar4;
    return local_res8;
  }
  if (*pbVar4 == 0x26) {
    bVar2 = pbVar4[1];
    if (bVar2 == 0x23) {
      uVar3 = 0;
      if (pbVar4[2] == 0x78) {
        pbVar5 = pbVar4 + 3;
        bVar2 = (&DAT_143020b80)[pbVar4[3]];
        while (bVar2 != 0xff) {
          pbVar5 = pbVar5 + 1;
          uVar3 = uVar3 * 0x10 + (uint)bVar2;
          bVar2 = (&DAT_143020b80)[*pbVar5];
        }
      }
      else {
        pbVar5 = pbVar4 + 2;
        bVar2 = (&DAT_143020b80)[pbVar4[2]];
        while (bVar2 != 0xff) {
          pbVar5 = pbVar5 + 1;
          uVar3 = (uint)bVar2 + uVar3 * 10;
          bVar2 = (&DAT_143020b80)[*pbVar5];
        }
      }
      FUN_1400fc550((longlong *)&local_res8,uVar3);
      if (*pbVar5 != 0x3b) {
        FUN_1400f5d30(local_38,"expected ;",pbVar5);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
      }
      pbVar4 = pbVar5 + 1;
      goto LAB_1400fc70c;
    }
    if (bVar2 == 0x61) {
      if (pbVar4[2] == 0x6d) {
        if ((pbVar4[3] == 0x70) && (pbVar4[4] == 0x3b)) {
          *local_res8 = 0x26;
          local_res8 = local_res8 + 1;
          pbVar4 = pbVar4 + 5;
          goto LAB_1400fc70c;
        }
      }
      else if ((((pbVar4[2] == 0x70) && (pbVar4[3] == 0x6f)) && (pbVar4[4] == 0x73)) &&
              (pbVar4[5] == 0x3b)) {
        *local_res8 = 0x27;
        local_res8 = local_res8 + 1;
        pbVar4 = pbVar4 + 6;
        goto LAB_1400fc70c;
      }
    }
    else if (bVar2 == 0x67) {
      if ((pbVar4[2] == 0x74) && (pbVar4[3] == 0x3b)) {
        *local_res8 = 0x3e;
        local_res8 = local_res8 + 1;
        pbVar4 = pbVar4 + 4;
        goto LAB_1400fc70c;
      }
    }
    else {
      if (bVar2 == 0x6c) {
        if ((pbVar4[2] != 0x74) || (pbVar4[3] != 0x3b)) goto LAB_1400fc8cb;
        *local_res8 = 0x3c;
        local_res8 = local_res8 + 1;
        pbVar4 = pbVar4 + 4;
        goto LAB_1400fc70c;
      }
      if ((((bVar2 == 0x71) && (pbVar4[2] == 0x75)) && (pbVar4[3] == 0x6f)) &&
         ((pbVar4[4] == 0x74 && (pbVar4[5] == 0x3b)))) {
        *local_res8 = 0x22;
        local_res8 = local_res8 + 1;
        pbVar4 = pbVar4 + 6;
        goto LAB_1400fc70c;
      }
    }
  }
LAB_1400fc8cb:
  bVar2 = *pbVar4;
  pbVar4 = pbVar4 + 1;
  *local_res8 = bVar2;
  local_res8 = local_res8 + 1;
  goto LAB_1400fc70c;
}


/* [VA: 0x1400fc920 | MOBILeditForensic.exe.c:87486] */
byte * FUN_1400fc920(undefined8 *param_1)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *local_res8;
  undefined8 local_38 [6];
  
  pbVar4 = (byte *)*param_1;
  cVar1 = (&DAT_143020580)[*pbVar4];
  while (cVar1 != '\0') {
    pbVar5 = pbVar4 + 1;
    pbVar4 = pbVar4 + 1;
    cVar1 = (&DAT_143020580)[*pbVar5];
  }
  *param_1 = pbVar4;
  local_res8 = pbVar4;
LAB_1400fc96c:
  if ((&DAT_143020880)[*pbVar4] == '\0') {
    *param_1 = pbVar4;
    return local_res8;
  }
  if (*pbVar4 == 0x26) {
    bVar2 = pbVar4[1];
    if (bVar2 == 0x23) {
      uVar3 = 0;
      if (pbVar4[2] == 0x78) {
        pbVar5 = pbVar4 + 3;
        bVar2 = (&DAT_143020b80)[pbVar4[3]];
        while (bVar2 != 0xff) {
          pbVar5 = pbVar5 + 1;
          uVar3 = uVar3 * 0x10 + (uint)bVar2;
          bVar2 = (&DAT_143020b80)[*pbVar5];
        }
      }
      else {
        pbVar5 = pbVar4 + 2;
        bVar2 = (&DAT_143020b80)[pbVar4[2]];
        while (bVar2 != 0xff) {
          pbVar5 = pbVar5 + 1;
          uVar3 = (uint)bVar2 + uVar3 * 10;
          bVar2 = (&DAT_143020b80)[*pbVar5];
        }
      }
      FUN_1400fc550((longlong *)&local_res8,uVar3);
      if (*pbVar5 != 0x3b) {
        FUN_1400f5d30(local_38,"expected ;",pbVar5);
                    // WARNING: Subroutine does not return
        _CxxThrowException(local_38,(ThrowInfo *)&DAT_1434a50c0);
      }
      pbVar4 = pbVar5 + 1;
      goto LAB_1400fc96c;
    }
    if (bVar2 == 0x61) {
      if (pbVar4[2] == 0x6d) {
        if ((pbVar4[3] == 0x70) && (pbVar4[4] == 0x3b)) {
          *local_res8 = 0x26;
          local_res8 = local_res8 + 1;
          pbVar4 = pbVar4 + 5;
          goto LAB_1400fc96c;
        }
      }
      else if ((((pbVar4[2] == 0x70) && (pbVar4[3] == 0x6f)) && (pbVar4[4] == 0x73)) &&
              (pbVar4[5] == 0x3b)) {
        *local_res8 = 0x27;
        local_res8 = local_res8 + 1;
        pbVar4 = pbVar4 + 6;
        goto LAB_1400fc96c;
      }
    }
    else if (bVar2 == 0x67) {
      if ((pbVar4[2] == 0x74) && (pbVar4[3] == 0x3b)) {
        *local_res8 = 0x3e;
        local_res8 = local_res8 + 1;
        pbVar4 = pbVar4 + 4;
        goto LAB_1400fc96c;
      }
    }
    else {
      if (bVar2 == 0x6c) {
        if ((pbVar4[2] != 0x74) || (pbVar4[3] != 0x3b)) goto LAB_1400fcb2b;
        *local_res8 = 0x3c;
        local_res8 = local_res8 + 1;
        pbVar4 = pbVar4 + 4;
        goto LAB_1400fc96c;
      }
      if ((((bVar2 == 0x71) && (pbVar4[2] == 0x75)) && (pbVar4[3] == 0x6f)) &&
         ((pbVar4[4] == 0x74 && (pbVar4[5] == 0x3b)))) {
        *local_res8 = 0x22;
        local_res8 = local_res8 + 1;
        pbVar4 = pbVar4 + 6;
        goto LAB_1400fc96c;
      }
    }
  }
LAB_1400fcb2b:
  bVar2 = *pbVar4;
  pbVar4 = pbVar4 + 1;
  *local_res8 = bVar2;
  local_res8 = local_res8 + 1;
  goto LAB_1400fc96c;
}


/* [VA: 0x1400fcbe0 | MOBILeditForensic.exe.c:87594] */
void * FUN_1400fcbe0(longlong *param_1,void *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  void *pvVar2;
  void *_Src;
  code *pcVar3;
  longlong lVar4;
  longlong lVar5;
  ulonglong uVar6;
  void *_Dst;
  void *pvVar7;
  longlong lVar8;
  ulonglong uVar9;
  size_t _Size;
  
  lVar5 = *param_1;
  lVar8 = (longlong)param_2 - lVar5 >> 3;
  lVar4 = param_1[1] - lVar5 >> 3;
  if (lVar4 == 0x1fffffffffffffff) {
    FUN_1400fa8f0();
    pcVar3 = (code *)swi(3);
    pvVar7 = (void *)(*pcVar3)();
    return pvVar7;
  }
  uVar6 = param_1[2] - lVar5 >> 3;
  uVar1 = lVar4 + 1;
  if (uVar6 <= 0x1fffffffffffffff - (uVar6 >> 1)) {
    uVar6 = (uVar6 >> 1) + uVar6;
    uVar9 = uVar1;
    if (uVar1 <= uVar6) {
      uVar9 = uVar6;
    }
    if (uVar9 < 0x2000000000000000) {
      uVar6 = uVar9 * 8;
      if (uVar6 == 0) {
        pvVar7 = (void *)0x0;
      }
      else if (uVar6 < 0x1000) {
        pvVar7 = (void *)FUN_140e361a4(uVar6);
      }
      else {
        if (uVar6 + 0x27 <= uVar6) goto LAB_1400fcd36;
        lVar5 = FUN_140e361a4(uVar6 + 0x27);
        if (lVar5 == 0) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        pvVar7 = (void *)(lVar5 + 0x27U & 0xffffffffffffffe0);
        *(longlong *)((longlong)pvVar7 - 8) = lVar5;
      }
      *(undefined8 *)((longlong)pvVar7 + lVar8 * 8) = *param_3;
      _Src = (void *)*param_1;
      pvVar2 = (void *)((longlong)pvVar7 + lVar8 * 8);
      if (param_2 == (void *)param_1[1]) {
        _Size = param_1[1] - (longlong)_Src;
        _Dst = pvVar7;
        param_2 = _Src;
      }
      else {
        memmove(pvVar7,_Src,(longlong)param_2 - (longlong)_Src);
        _Dst = (void *)((longlong)pvVar2 + 8);
        _Size = param_1[1] - (longlong)param_2;
      }
      memmove(_Dst,param_2,_Size);
      FID_conflict__Change_array(param_1,(longlong)pvVar7,uVar1,uVar9);
      return pvVar2;
    }
  }
LAB_1400fcd36:
                    // WARNING: Subroutine does not return
  FUN_1400eab20();
}


/* [VA: 0x1400fced0 | MOBILeditForensic.exe.c:87670] */
undefined8 * FUN_1400fced0(undefined8 *param_1,byte *param_2,byte *param_3,ulonglong *param_4)

{
  byte bVar1;
  bool bVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  longlong lVar5;
  byte *pbVar6;
  
  lVar5 = 0;
  pbVar6 = param_2;
  if ((param_2 != param_3) && (*param_2 == 0x2d)) {
    lVar5 = 1;
    pbVar6 = param_2 + 1;
  }
  uVar4 = 0;
  bVar2 = false;
  while ((pbVar6 != param_3 && (bVar1 = (&DAT_1430212e0)[*pbVar6], bVar1 < 10))) {
    if ((uVar4 < 0xccccccccccccccc) ||
       ((uVar4 == 0xccccccccccccccc && ((ulonglong)bVar1 <= lVar5 + 7U)))) {
      uVar4 = (ulonglong)bVar1 + uVar4 * 10;
    }
    else {
      bVar2 = true;
    }
    pbVar6 = pbVar6 + 1;
  }
  if ((longlong)pbVar6 - (longlong)param_2 != lVar5) {
    *param_1 = pbVar6;
    if (bVar2) {
      *(undefined4 *)(param_1 + 1) = 0x22;
      return param_1;
    }
    *(undefined4 *)(param_1 + 1) = 0;
    uVar3 = -uVar4;
    if ((char)lVar5 == '\0') {
      uVar3 = uVar4;
    }
    *param_4 = uVar3;
    return param_1;
  }
  *param_1 = param_2;
  *(undefined4 *)(param_1 + 1) = 0x16;
  return param_1;
}


/* [VA: 0x1400fcfd0 | MOBILeditForensic.exe.c:87719] */
undefined8 * FUN_1400fcfd0(undefined8 *param_1,byte *param_2,byte *param_3,ulonglong *param_4)

{
  byte bVar1;
  bool bVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  longlong lVar5;
  byte *pbVar6;
  
  lVar5 = 0;
  pbVar6 = param_2;
  if ((param_2 != param_3) && (*param_2 == 0x2d)) {
    lVar5 = 1;
    pbVar6 = param_2 + 1;
  }
  uVar4 = 0;
  bVar2 = false;
  while ((pbVar6 != param_3 && (bVar1 = (&DAT_1430212e0)[*pbVar6], bVar1 < 10))) {
    if ((uVar4 < 0xccccccccccccccc) ||
       ((uVar4 == 0xccccccccccccccc && ((ulonglong)bVar1 <= lVar5 + 7U)))) {
      uVar4 = (ulonglong)bVar1 + uVar4 * 10;
    }
    else {
      bVar2 = true;
    }
    pbVar6 = pbVar6 + 1;
  }
  if ((longlong)pbVar6 - (longlong)param_2 != lVar5) {
    if (bVar2) {
      *(undefined4 *)(param_1 + 1) = 0x22;
      *param_1 = pbVar6;
      return param_1;
    }
    uVar3 = -uVar4;
    if ((char)lVar5 == '\0') {
      uVar3 = uVar4;
    }
    *param_4 = uVar3;
    *(undefined4 *)(param_1 + 1) = 0;
    *param_1 = pbVar6;
    return param_1;
  }
  *(undefined4 *)(param_1 + 1) = 0x16;
  *param_1 = param_2;
  return param_1;
}


/* [VA: 0x1400fd100 | MOBILeditForensic.exe.c:87769] */
longlong * FUN_1400fd100(longlong *param_1,longlong param_2)

{
  longlong lVar1;
  
  *param_1 = param_2;
  lVar1 = -1;
  do {
    lVar1 = lVar1 + 1;
  } while (*(char *)(param_2 + lVar1) != '\0');
  param_1[1] = lVar1;
  return param_1;
}


/* [VA: 0x1400fd140 | MOBILeditForensic.exe.c:87785] */
bool FUN_1400fd140(void *param_1,size_t param_2,void *param_3,size_t param_4)

{
  int iVar1;
  
  if (param_2 != param_4) {
    return false;
  }
  if (param_2 == 0) {
    return true;
  }
  iVar1 = memcmp(param_1,param_3,param_2);
  return iVar1 == 0;
}


/* [VA: 0x1400fd180 | MOBILeditForensic.exe.c:87802] */
bool FUN_1400fd180(undefined8 *param_1,undefined8 *param_2)

{
  size_t _Size;
  int iVar1;
  
  _Size = param_1[1];
  if (_Size != param_2[1]) {
    return false;
  }
  if (_Size == 0) {
    return true;
  }
  iVar1 = memcmp((void *)*param_1,(void *)*param_2,_Size);
  return iVar1 == 0;
}


/* [VA: 0x1400fd1c0 | MOBILeditForensic.exe.c:87821] */
longlong FUN_1400fd1c0(undefined8 *param_1,undefined1 (*param_2) [16])

{
  undefined1 auVar1 [16];
  size_t _Size;
  int iVar2;
  undefined4 extraout_var;
  
  auVar1 = *param_2;
  _Size = param_1[1];
  if (_Size != auVar1._8_8_) {
    return (ulonglong)auVar1._9_7_ << 8;
  }
  if (_Size == 0) {
    return CONCAT71(auVar1._9_7_,1);
  }
  iVar2 = memcmp((void *)*param_1,auVar1._0_8_,_Size);
  return CONCAT71((int7)(CONCAT44(extraout_var,iVar2) >> 8),iVar2 == 0);
}


/* [VA: 0x1400fd210 | MOBILeditForensic.exe.c:87843] */
undefined8 FUN_1400fd210(void *param_1,ulonglong param_2,void *param_3,ulonglong param_4)

{
  int *piVar1;
  
  if (param_4 == 0) {
    return 0;
  }
  if (param_1 != (void *)0x0) {
    if ((param_3 != (void *)0x0) && (param_4 <= param_2)) {
      memcpy(param_1,param_3,param_4);
      return 0;
    }
    memset(param_1,0,param_2);
    if (param_3 != (void *)0x0) {
      if (param_4 <= param_2) {
        return 0x16;
      }
      piVar1 = _errno();
      *piVar1 = 0x22;
      _invalid_parameter_noinfo();
      return 0x22;
    }
  }
  piVar1 = _errno();
  *piVar1 = 0x16;
  _invalid_parameter_noinfo();
  return 0x16;
}


/* [VA: 0x1400fd2d0 | MOBILeditForensic.exe.c:87875] */
undefined * FUN_1400fd2d0(void)

{
  return &DAT_143676a98;
}



// Library Function - Multiple Matches With Different Base Names
//  _vsprintf_s_l
//  _vswprintf_s_l
// 
// Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release

int __cdecl
FID_conflict__vsprintf_s_l
          (wchar_t *_DstBuf,size_t _DstSize,wchar_t *_Format,_locale_t _Locale,va_list _ArgList)

{
  int iVar1;
  undefined8 *puVar2;
  
  puVar2 = (undefined8 *)FUN_1400fd2d0();
  iVar1 = __stdio_common_vsprintf_s(*puVar2,_DstBuf,_DstSize,_Format,_Locale,_ArgList);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  return iVar1;
}



// Library Function - Multiple Matches With Different Base Names
//  sprintf_s
//  swprintf_s
// 
// Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release

int __cdecl FID_conflict_sprintf_s(wchar_t *_Dst,size_t _SizeInWords,wchar_t *_Format,...)

{
  int iVar1;
  undefined8 *puVar2;
  undefined8 in_R9;
  undefined8 local_res20;
  
  local_res20 = in_R9;
  puVar2 = (undefined8 *)FUN_1400fd2d0();
  iVar1 = __stdio_common_vsprintf_s(*puVar2,_Dst,_SizeInWords,_Format,0,&local_res20);
  if (iVar1 < 0) {
    iVar1 = -1;
  }
  return iVar1;
}


/* [VA: 0x1400fd3d0 | MOBILeditForensic.exe.c:87932] */
undefined8 * FUN_1400fd3d0(undefined8 *param_1,undefined8 param_2)

{
  void *_Dst;
  longlong lVar1;
  
  param_1[1] = param_2;
  *(undefined2 *)(param_1 + 2) = 0;
  param_1[0x43] = 0;
  param_1[0x44] = 0;
  param_1[0x45] = 0;
  param_1[0x46] = 0;
  *param_1 = streaming_dload::CStreamingDload::vftable;
  builtin_strncpy((char *)(param_1 + 0x47),"QCOM fas",8);
  builtin_strncpy((char *)(param_1 + 0x48),"t downlo",8);
  builtin_strncpy((char *)(param_1 + 0x49),"ad proto",8);
  builtin_strncpy((char *)(param_1 + 0x4a),"col host",8);
  *(undefined1 *)(param_1 + 0x4b) = 0;
  memset((void *)((longlong)param_1 + 0x259),0,0xdf);
  *(undefined2 *)(param_1 + 0x67) = 0x205;
  *(undefined2 *)((longlong)param_1 + 0x33c) = 0;
  *(undefined1 *)((longlong)param_1 + 0x33e) = 0;
  *(undefined4 *)(param_1 + 0x68) = 0x400;
  *(undefined4 *)((longlong)param_1 + 0x344) = 0x636d6d65;
  *(undefined1 *)(param_1 + 0x69) = 0;
  *(undefined4 *)((longlong)param_1 + 0x349) = 0;
  param_1[0x6a] = 0;
  param_1[0x6b] = 0;
  param_1[0x6c] = 0;
  lVar1 = FUN_140e361a4(0x808);
  param_1[0x6a] = lVar1;
  param_1[0x6c] = lVar1 + 0x808;
  _Dst = (void *)param_1[0x6a];
  memset(_Dst,0,0x808);
  param_1[0x6b] = (longlong)_Dst + 0x808;
  return param_1;
}


/* [VA: 0x1400fd500 | MOBILeditForensic.exe.c:87972] */
undefined8 * FUN_1400fd500(undefined8 *param_1)

{
  *param_1 = 0x736166204d4f4351;
  builtin_strncpy((char *)(param_1 + 1),"t downlo",8);
  builtin_strncpy((char *)(param_1 + 2),"ad proto",8);
  builtin_strncpy((char *)(param_1 + 3),"col host",8);
  *(undefined1 *)(param_1 + 4) = 0;
  memset((void *)((longlong)param_1 + 0x21),0,0xdf);
  *(undefined2 *)(param_1 + 0x20) = 0x205;
  return param_1;
}


/* [VA: 0x1400fd580 | MOBILeditForensic.exe.c:87987] */
undefined8 * FUN_1400fd580(undefined8 *param_1,uint param_2)

{
  void *pvVar1;
  void *pvVar2;
  
  *param_1 = streaming_dload::CStreamingDload::vftable;
  FUN_1400fecb0((longlong)param_1);
  pvVar1 = (void *)param_1[0x6a];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0x6c] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    param_1[0x6a] = 0;
    param_1[0x6b] = 0;
    param_1[0x6c] = 0;
  }
  *param_1 = protocol::CProtocol::vftable;
  param_1[1] = 0;
  FUN_1400f49f0((longlong)(param_1 + 2));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x1400fd640 | MOBILeditForensic.exe.c:88020] */
void FUN_1400fd640(undefined8 *param_1)

{
  void *pvVar1;
  void *pvVar2;
  
  *param_1 = streaming_dload::CStreamingDload::vftable;
  FUN_1400fecb0((longlong)param_1);
  pvVar1 = (void *)param_1[0x6a];
  if (pvVar1 != (void *)0x0) {
    pvVar2 = pvVar1;
    if ((0xfff < (ulonglong)(param_1[0x6c] - (longlong)pvVar1)) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar2);
    param_1[0x6a] = 0;
    param_1[0x6b] = 0;
    param_1[0x6c] = 0;
  }
  *param_1 = protocol::CProtocol::vftable;
  param_1[1] = 0;
  FUN_1400f49f0((longlong)(param_1 + 2));
  return;
}


/* [VA: 0x1400fd6e0 | MOBILeditForensic.exe.c:88050] */
ulonglong FUN_1400fd6e0(longlong param_1)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *pQVar4;
  undefined8 *local_res8 [4];
  
  FUN_1400eefa0(*(undefined8 **)(param_1 + 8));
  uVar1 = FUN_1400fe450(param_1);
  if ((char)uVar1 == '\0') {
    return uVar1;
  }
  if ((*(byte *)(param_1 + 0x34c) & 1) == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x2a);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"Compressed download not supported.");
  }
  else {
    if ((*(byte *)(param_1 + 0x34c) & 8) != 0) {
      uVar1 = FUN_1400fef80(param_1);
      if ((char)uVar1 == '\0') {
        return uVar1;
      }
      uVar1 = FUN_1400fe9e0(param_1);
      return uVar1;
    }
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x2e);
    pQVar4 = QTextStream::operator<<((QTextStream *)*puVar3,"Legacy open mode not supported.");
  }
  if (local_res8[0] != (undefined8 *)0x0) {
    pQVar4 = (QTextStream *)(**(code **)*local_res8[0])(local_res8[0],1);
  }
  return (ulonglong)pQVar4 & 0xffffffffffffff00;
}


/* [VA: 0x1400fd7d0 | MOBILeditForensic.exe.c:88094] */
ulonglong FUN_1400fd7d0(longlong param_1)

{
  void *pvVar1;
  bool bVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  longlong *plVar6;
  ulonglong uVar7;
  void *pvVar8;
  byte local_res10;
  int local_res11;
  undefined8 *local_res18 [2];
  undefined1 local_38;
  undefined7 uStack_37;
  undefined8 local_28;
  ulonglong uStack_20;
  
  local_res10 = 9;
  local_res11 = rand();
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,local_res18,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                         ,0x40);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet write:\n");
  plVar6 = FUN_14036e150((longlong *)&local_38,(longlong)&local_res10,5);
  if (0xf < (ulonglong)plVar6[3]) {
    plVar6 = (longlong *)*plVar6;
  }
  QTextStream::operator<<(pQVar5,(char *)plVar6);
  if (0xf < uStack_20) {
    pvVar1 = (void *)CONCAT71(uStack_37,local_38);
    pvVar8 = pvVar1;
    if ((0xfff < uStack_20 + 1) &&
       (pvVar8 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_28 = 0;
  uStack_20 = 0xf;
  local_38 = 0;
  if (local_res18[0] != (undefined8 *)0x0) {
    (**(code **)*local_res18[0])(local_res18[0],1);
  }
  bVar2 = FUN_140101600(param_1,&local_res10,5,2);
  if (bVar2) {
    uVar7 = FUN_140101410(param_1,*(LPVOID *)(param_1 + 0x350),
                          *(longlong *)(param_1 + 0x358) - (longlong)*(LPVOID *)(param_1 + 0x350),1)
    ;
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,local_res18,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x48);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet read:\n");
    plVar6 = FUN_14036e150((longlong *)&local_38,*(longlong *)(param_1 + 0x350),uVar7);
    if (0xf < (ulonglong)plVar6[3]) {
      plVar6 = (longlong *)*plVar6;
    }
    QTextStream::operator<<(pQVar5,(char *)plVar6);
    if (0xf < uStack_20) {
      pvVar1 = (void *)CONCAT71(uStack_37,local_38);
      pvVar8 = pvVar1;
      if ((0xfff < uStack_20 + 1) &&
         (pvVar8 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_28 = 0;
    uStack_20 = 0xf;
    local_38 = 0;
    puVar4 = local_res18[0];
    if (local_res18[0] != (undefined8 *)0x0) {
      (**(code **)*local_res18[0])(local_res18[0],1);
    }
    uVar7 = FUN_1400ff240(puVar4,10,*(byte **)(param_1 + 0x350),uVar7);
    if ((char)uVar7 == '\0') {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x4a);
      pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Invalid nop request response.");
    }
    else {
      if (local_res11 == *(int *)(*(longlong *)(param_1 + 0x350) + 1)) {
        return CONCAT71((int7)((ulonglong)*(longlong *)(param_1 + 0x350) >> 8),1);
      }
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x4e);
      pQVar5 = QTextStream::operator<<
                         ((QTextStream *)*puVar4,
                          "Received NOP response but identifier did not match.");
    }
  }
  else {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x43);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Failed to write nop request.");
  }
  if (local_res18[0] != (undefined8 *)0x0) {
    pQVar5 = (QTextStream *)(**(code **)*local_res18[0])(local_res18[0],1);
  }
  return (ulonglong)pQVar5 & 0xffffffffffffff00;
}


/* [VA: 0x1400fdac0 | MOBILeditForensic.exe.c:88211] */
ulonglong FUN_1400fdac0(void)

{
  longlong lVar1;
  undefined8 *puVar2;
  QTextStream *pQVar3;
  undefined8 *local_res18 [2];
  
  lVar1 = FUN_1400e1f80();
  puVar2 = FUN_140565240(lVar1,local_res18,2,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                         ,0x57);
  pQVar3 = QTextStream::operator<<((QTextStream *)*puVar2,"Not implemented.");
  if (local_res18[0] != (undefined8 *)0x0) {
    pQVar3 = (QTextStream *)(**(code **)*local_res18[0])(local_res18[0],1);
  }
  return (ulonglong)pQVar3 & 0xffffffffffffff00;
}


/* [VA: 0x1400fdb20 | MOBILeditForensic.exe.c:88232] */
ulonglong FUN_1400fdb20(longlong param_1)

{
  void *pvVar1;
  bool bVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  longlong *plVar6;
  ulonglong uVar7;
  void *pvVar8;
  byte local_res10 [8];
  undefined8 *local_res18;
  undefined1 local_28;
  undefined7 uStack_27;
  undefined8 local_18;
  ulonglong uStack_10;
  
  FUN_1400fecb0(param_1);
  local_res10[0] = 0xb;
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,&local_res18,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                         ,0x61);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet write:\n");
  plVar6 = FUN_14036e150((longlong *)&local_28,(longlong)local_res10,1);
  if (0xf < (ulonglong)plVar6[3]) {
    plVar6 = (longlong *)*plVar6;
  }
  QTextStream::operator<<(pQVar5,(char *)plVar6);
  if (0xf < uStack_10) {
    pvVar1 = (void *)CONCAT71(uStack_27,local_28);
    pvVar8 = pvVar1;
    if ((0xfff < uStack_10 + 1) &&
       (pvVar8 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_18 = 0;
  uStack_10 = 0xf;
  local_28 = 0;
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  bVar2 = FUN_140101600(param_1,local_res10,1,2);
  if (bVar2) {
    uVar7 = FUN_140101410(param_1,*(LPVOID *)(param_1 + 0x350),
                          *(longlong *)(param_1 + 0x358) - (longlong)*(LPVOID *)(param_1 + 0x350),1)
    ;
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x69);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet read:\n");
    plVar6 = FUN_14036e150((longlong *)&local_28,*(longlong *)(param_1 + 0x350),uVar7);
    if (0xf < (ulonglong)plVar6[3]) {
      plVar6 = (longlong *)*plVar6;
    }
    QTextStream::operator<<(pQVar5,(char *)plVar6);
    if (0xf < uStack_10) {
      pvVar1 = (void *)CONCAT71(uStack_27,local_28);
      pvVar8 = pvVar1;
      if ((0xfff < uStack_10 + 1) &&
         (pvVar8 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_18 = 0;
    uStack_10 = 0xf;
    local_28 = 0;
    puVar4 = local_res18;
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    uVar7 = FUN_1400ff240(puVar4,0xc,*(byte **)(param_1 + 0x350),uVar7);
    if ((char)uVar7 != '\0') {
      return CONCAT71((int7)(uVar7 >> 8),1);
    }
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x6b);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Invalid reset request response.");
  }
  else {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,100);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Failed to write reset request.");
  }
  if (local_res18 != (undefined8 *)0x0) {
    pQVar5 = (QTextStream *)(**(code **)*local_res18)(local_res18,1);
  }
  return (ulonglong)pQVar5 & 0xffffffffffffff00;
}


/* [VA: 0x1400fdde0 | MOBILeditForensic.exe.c:88337] */
undefined8 FUN_1400fdde0(longlong param_1)

{
  char *_Str1;
  int iVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *this;
  undefined8 *local_res8 [4];
  
  _Str1 = (char *)(param_1 + 0x344);
  iVar1 = _stricmp(_Str1,"ufs");
  if (iVar1 == 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,4,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x74);
    QTextStream::operator<<((QTextStream *)*puVar3,"Streaming dload protocol with ufs memory!");
    if (local_res8[0] != (undefined8 *)0x0) {
      (**(code **)*local_res8[0])(local_res8[0],1);
    }
    return 0x1000;
  }
  iVar1 = _stricmp(_Str1,"emmc");
  if (iVar1 != 0) {
    lVar2 = FUN_1400e1f80();
    puVar3 = FUN_140565240(lVar2,local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x7c);
    this = QTextStream::operator<<((QTextStream *)*puVar3,"Unknown memory name: ");
    QTextStream::operator<<(this,_Str1);
    if (local_res8[0] != (undefined8 *)0x0) {
      (**(code **)*local_res8[0])(local_res8[0],1);
    }
  }
  return 0x200;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address


/* [VA: 0x1400fdee0 | MOBILeditForensic.exe.c:88379] */
longlong FUN_1400fdee0(longlong *param_1,char *param_2,longlong *param_3,uint param_4,
                      undefined8 param_5)

{
  ushort uVar1;
  uint uVar2;
  char cVar3;
  uint uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  longlong *plVar9;
  ushort uVar10;
  ulonglong uVar11;
  longlong lVar12;
  longlong lVar13;
  ushort uVar14;
  undefined1 local_res8;
  byte bStackX_9;
  byte bStackX_a;
  byte bStackX_b;
  undefined4 uStackX_c;
  
  FUN_1400eefa0((undefined8 *)param_1[1]);
  uVar4 = (**(code **)(*param_1 + 0x28))(param_1);
  local_res8 = (undefined1)param_4;
  bStackX_9 = (byte)(param_4 >> 8);
  bStackX_a = (byte)(param_4 >> 0x10);
  bStackX_b = (byte)(param_4 >> 0x18);
  uVar11 = (ulonglong)uVar4 *
           CONCAT17(param_5._7_1_,
                    CONCAT16(param_5._6_1_,
                             CONCAT15(param_5._5_1_,CONCAT41(param_5._1_4_,(undefined1)param_5))));
  uVar14 = (short)param_1[0x6b] - (short)param_1[0x6a];
  if (((*(char *)((longlong)param_1 + 0x33c) == '\0') ||
      (uVar2 = *(uint *)(param_1 + 0x68), uVar2 == 0)) || (uVar14 <= uVar2)) {
    if (0x400 < uVar14) {
      uVar14 = 0x400;
    }
  }
  else {
    uVar14 = (ushort)uVar2;
  }
  param_1[0x46] = 0;
  do {
    if (uVar11 == 0) {
LAB_1400fe3a7:
      lVar12 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar12,&param_5,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0xbb);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Raw read finished; progress: ");
      pQVar8 = QTextStream::operator<<(pQVar8,param_1[0x46]);
      pQVar8 = QTextStream::operator<<(pQVar8," bytes: ");
      QTextStream::operator<<(pQVar8,uVar11);
      puVar7 = (undefined8 *)
               CONCAT17(param_5._7_1_,
                        CONCAT16(param_5._6_1_,
                                 CONCAT15(param_5._5_1_,CONCAT41(param_5._1_4_,(undefined1)param_5))
                                ));
      if (puVar7 != (undefined8 *)0x0) {
        (**(code **)*puVar7)(puVar7,1);
      }
      return param_1[0x46];
    }
    if (*param_2 != '\0') {
      lVar12 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar12,(undefined8 *)&local_res8,4,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x94);
      QTextStream::operator<<((QTextStream *)*puVar7,"User canceled download.");
      puVar7 = (undefined8 *)
               CONCAT44(uStackX_c,
                        CONCAT13(bStackX_b,CONCAT12(bStackX_a,CONCAT11(bStackX_9,local_res8))));
      if (puVar7 != (undefined8 *)0x0) {
        (**(code **)*puVar7)(puVar7,1);
      }
      goto LAB_1400fe3a7;
    }
    param_5._0_1_ = 3;
    uVar10 = (ushort)uVar11;
    if (uVar14 < uVar11) {
      uVar10 = uVar14;
    }
    param_5._5_1_ = (byte)uVar10;
    param_5._6_1_ = (byte)(uVar10 >> 8);
    _DAT_143676aa0 = 0x37e;
    uVar10 = *(ushort *)(&DAT_143021ce0 + ((ulonglong)(param_4 & 0xff) ^ 0x1c) * 2);
    cVar3 = (char)param_4;
    if ((byte)(cVar3 + 0x83U) < 2) {
      DAT_143676aa2 = '}';
      DAT_143676aa3 = (cVar3 != '}') + ']';
      lVar12 = 4;
    }
    else {
      lVar12 = 3;
      DAT_143676aa2 = cVar3;
    }
    uVar1 = *(ushort *)
             (&DAT_143021ce0 + (((ulonglong)bStackX_9 ^ (ulonglong)(uVar10 ^ 0x3d)) & 0xff) * 2);
    if ((byte)(bStackX_9 + 0x83) < 2) {
      (&DAT_143676aa0)[lVar12] = 0x7d;
      lVar13 = lVar12 + 1;
      *(char *)(lVar12 + 0x143676aa1) = (bStackX_9 != 0x7d) + ']';
    }
    else {
      (&DAT_143676aa0)[lVar12] = bStackX_9;
      lVar13 = lVar12;
    }
    lVar12 = lVar13 + 1;
    uVar10 = *(ushort *)
              (&DAT_143021ce0 +
              (((ulonglong)bStackX_a ^ (ulonglong)(ushort)(uVar10 >> 8 ^ uVar1)) & 0xff) * 2);
    if ((byte)(bStackX_a + 0x83) < 2) {
      *(undefined1 *)(lVar13 + 0x143676aa1) = 0x7d;
      lVar12 = lVar13 + 2;
      (&DAT_143676aa2)[lVar13] = (bStackX_a != 0x7d) + ']';
    }
    else {
      *(byte *)(lVar13 + 0x143676aa1) = bStackX_a;
    }
    lVar13 = lVar12 + 1;
    uVar1 = *(ushort *)
             (&DAT_143021ce0 +
             (((ulonglong)bStackX_b ^ (ulonglong)(ushort)(uVar1 >> 8 ^ uVar10)) & 0xff) * 2);
    if ((byte)(bStackX_b + 0x83) < 2) {
      *(undefined1 *)(lVar12 + 0x143676aa1) = 0x7d;
      lVar13 = lVar12 + 2;
      (&DAT_143676aa2)[lVar12] = (bStackX_b != 0x7d) + ']';
    }
    else {
      *(byte *)(lVar12 + 0x143676aa1) = bStackX_b;
    }
    lVar12 = lVar13 + 1;
    uVar10 = *(ushort *)
              (&DAT_143021ce0 +
              (((ulonglong)param_5._5_1_ ^ (ulonglong)(ushort)(uVar10 >> 8 ^ uVar1)) & 0xff) * 2);
    if ((byte)(param_5._5_1_ + 0x83) < 2) {
      *(undefined1 *)(lVar13 + 0x143676aa1) = 0x7d;
      lVar12 = lVar13 + 2;
      (&DAT_143676aa2)[lVar13] = (param_5._5_1_ != 0x7d) + ']';
    }
    else {
      *(byte *)(lVar13 + 0x143676aa1) = param_5._5_1_;
    }
    lVar13 = lVar12 + 1;
    uVar1 = *(ushort *)
             (&DAT_143021ce0 +
             (((ulonglong)param_5._6_1_ ^ (ulonglong)(ushort)(uVar1 >> 8 ^ uVar10)) & 0xff) * 2);
    if ((byte)(param_5._6_1_ + 0x83) < 2) {
      *(undefined1 *)(lVar12 + 0x143676aa1) = 0x7d;
      lVar13 = lVar12 + 2;
      (&DAT_143676aa2)[lVar12] = (param_5._6_1_ != 0x7d) + ']';
    }
    else {
      *(byte *)(lVar12 + 0x143676aa1) = param_5._6_1_;
    }
    lVar12 = lVar13 + 1;
    uVar10 = ~(uVar10 >> 8 ^ uVar1);
    cVar3 = (char)uVar10;
    if ((byte)(cVar3 + 0x83U) < 2) {
      *(undefined1 *)(lVar13 + 0x143676aa1) = 0x7d;
      lVar12 = lVar13 + 2;
      (&DAT_143676aa2)[lVar13] = (cVar3 != '}') + ']';
    }
    else {
      *(char *)(lVar13 + 0x143676aa1) = cVar3;
    }
    lVar13 = lVar12 + 1;
    cVar3 = (char)(uVar10 >> 8);
    if ((byte)(cVar3 + 0x83U) < 2) {
      *(undefined1 *)(lVar12 + 0x143676aa1) = 0x7d;
      lVar13 = lVar12 + 2;
      (&DAT_143676aa2)[lVar12] = (cVar3 != '}') + ']';
    }
    else {
      *(char *)(lVar12 + 0x143676aa1) = cVar3;
    }
    *(undefined1 *)(lVar13 + 0x143676aa1) = 0x7e;
    uVar6 = lVar13 + 2;
    param_5._1_4_ = param_4;
    if ((uVar6 == 0) ||
       (uVar5 = FUN_140100c90(*(undefined8 **)param_1[1],&DAT_143676aa0,uVar6), uVar5 != uVar6)) {
      lVar12 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar12,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x9f);
      QTextStream::operator<<((QTextStream *)*puVar7,"Failed to send read packet.");
LAB_1400fe33f:
      puVar7 = (undefined8 *)
               CONCAT44(uStackX_c,
                        CONCAT13(bStackX_b,CONCAT12(bStackX_a,CONCAT11(bStackX_9,local_res8))));
      if (puVar7 != (undefined8 *)0x0) {
        (**(code **)*puVar7)(puVar7,1);
      }
      return 0;
    }
    plVar9 = param_1;
    uVar6 = FUN_140101410((longlong)param_1,(LPVOID)param_1[0x6a],param_1[0x6b] - param_1[0x6a],5);
    uVar5 = FUN_1400ff240(plVar9,4,(byte *)param_1[0x6a],uVar6);
    if ((char)uVar5 == '\0') {
      lVar12 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar12,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0xa5);
      QTextStream::operator<<((QTextStream *)*puVar7,"Invalid read data response.");
      goto LAB_1400fe33f;
    }
    if (param_5._1_4_ != *(uint *)(param_1[0x6a] + 1)) {
      lVar12 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar12,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0xab);
      QTextStream::operator<<((QTextStream *)*puVar7,"Packet address and response address differ");
      goto LAB_1400fe33f;
    }
    cVar3 = FUN_14124f900(param_3);
    if (cVar3 == '\0') {
      lVar12 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar12,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0xb3);
      QTextStream::operator<<((QTextStream *)*puVar7,"Failed to store bytes.");
      goto LAB_1400fe33f;
    }
    param_4 = param_4 + (int)((uVar6 - 5) / (ulonglong)uVar4);
    local_res8 = (undefined1)param_4;
    bStackX_9 = (byte)(param_4 >> 8);
    bStackX_a = (byte)(param_4 >> 0x10);
    bStackX_b = (byte)(param_4 >> 0x18);
    param_1[0x46] = param_1[0x46] + (ulonglong)CONCAT11(param_5._6_1_,param_5._5_1_);
    uVar11 = uVar11 - CONCAT11(param_5._6_1_,param_5._5_1_);
  } while( true );
}


/* [VA: 0x1400fe450 | MOBILeditForensic.exe.c:88617] */
ulonglong FUN_1400fe450(longlong param_1)

{
  ulonglong uVar1;
  undefined1 uVar2;
  void *pvVar3;
  bool bVar4;
  ushort uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  longlong *plVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  void *pvVar12;
  int *piVar13;
  ushort *puVar14;
  undefined8 *local_res8;
  byte local_2c8;
  undefined8 local_2c7;
  undefined8 uStack_2bf;
  undefined8 local_2b7;
  undefined8 uStack_2af;
  undefined1 local_2a7;
  undefined1 local_2a6;
  undefined1 local_2a5;
  undefined1 local_2a0;
  undefined7 uStack_29f;
  undefined8 local_290;
  ulonglong uStack_288;
  undefined1 local_278 [32];
  undefined8 local_258;
  undefined4 local_250;
  undefined1 local_24c [36];
  undefined1 local_228 [528];
  
  local_2c8 = 1;
  local_2a7 = *(undefined1 *)(param_1 + 0x338);
  local_2a6 = *(undefined1 *)(param_1 + 0x339);
  local_2a5 = 0x1f;
  if ((undefined8 *)(param_1 + 0x238) == (undefined8 *)0x0) {
    local_2c7 = 0;
    uStack_2bf = 0;
    local_2b7 = 0;
    uStack_2af = 0;
    piVar13 = _errno();
    *piVar13 = 0x16;
    _invalid_parameter_noinfo();
  }
  else {
    local_2c7 = *(undefined8 *)(param_1 + 0x238);
    uStack_2bf = *(undefined8 *)(param_1 + 0x240);
    local_2b7 = *(undefined8 *)(param_1 + 0x248);
    uStack_2af = *(undefined8 *)(param_1 + 0x250);
  }
  lVar6 = FUN_1400e1f80();
  puVar7 = FUN_140565240(lVar6,&local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                         ,0xc9);
  pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Packet write:\n");
  plVar9 = FUN_14036e150((longlong *)&local_2a0,(longlong)&local_2c8,0x24);
  if (0xf < (ulonglong)plVar9[3]) {
    plVar9 = (longlong *)*plVar9;
  }
  QTextStream::operator<<(pQVar8,(char *)plVar9);
  if (0xf < uStack_288) {
    pvVar3 = (void *)CONCAT71(uStack_29f,local_2a0);
    pvVar12 = pvVar3;
    if ((0xfff < uStack_288 + 1) &&
       (pvVar12 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  local_290 = 0;
  uStack_288 = 0xf;
  local_2a0 = 0;
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  bVar4 = FUN_140101600(param_1,&local_2c8,0x24,2);
  if (!bVar4) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0xcc);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Failed to write hello request.");
    goto LAB_1400fe961;
  }
  uVar10 = FUN_140101410(param_1,*(LPVOID *)(param_1 + 0x350),
                         *(longlong *)(param_1 + 0x358) - (longlong)*(LPVOID *)(param_1 + 0x350),1);
  lVar6 = FUN_1400e1f80();
  puVar7 = FUN_140565240(lVar6,&local_res8,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                         ,0xd1);
  pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Packet read:\n");
  plVar9 = FUN_14036e150((longlong *)&local_2a0,*(longlong *)(param_1 + 0x350),uVar10);
  if (0xf < (ulonglong)plVar9[3]) {
    plVar9 = (longlong *)*plVar9;
  }
  QTextStream::operator<<(pQVar8,(char *)plVar9);
  if (0xf < uStack_288) {
    pvVar3 = (void *)CONCAT71(uStack_29f,local_2a0);
    pvVar12 = pvVar3;
    if ((0xfff < uStack_288 + 1) &&
       (pvVar12 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar12)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar12);
  }
  local_290 = 0;
  uStack_288 = 0xf;
  local_2a0 = 0;
  puVar7 = local_res8;
  if (local_res8 != (undefined8 *)0x0) {
    (**(code **)*local_res8)(local_res8,1);
  }
  uVar11 = FUN_1400ff240(puVar7,2,*(byte **)(param_1 + 0x350),uVar10);
  if ((char)uVar11 == '\0') {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0xd3);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Invalid nop request response");
    goto LAB_1400fe961;
  }
  memset(local_278,0,0x251);
  lVar6 = *(longlong *)(param_1 + 0x350);
  if (lVar6 == 0) {
    piVar13 = _errno();
    *piVar13 = 0x16;
    _invalid_parameter_noinfo();
  }
  else {
    local_258 = *(undefined8 *)(lVar6 + 0x20);
    local_250 = *(undefined4 *)(lVar6 + 0x28);
  }
  uVar11 = (ulonglong)local_250._3_1_;
  if (uVar10 < uVar11 + 0x2c) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0xdb);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Flash id overflow.");
    goto LAB_1400fe961;
  }
  pvVar12 = (void *)(*(longlong *)(param_1 + 0x350) + 0x2c);
  if (local_250._3_1_ != 0) {
    if (pvVar12 == (void *)0x0) {
LAB_1400fe818:
      piVar13 = _errno();
      *piVar13 = 0x16;
    }
    else {
      if (uVar11 < 0x21) {
        memcpy(local_24c,pvVar12,uVar11);
        uVar11 = (ulonglong)local_250._3_1_;
        goto LAB_1400fe83e;
      }
      if (pvVar12 == (void *)0x0) goto LAB_1400fe818;
      if (uVar11 < 0x21) goto LAB_1400fe83e;
      piVar13 = _errno();
      *piVar13 = 0x22;
    }
    _invalid_parameter_noinfo();
  }
LAB_1400fe83e:
  if (uVar10 < uVar11 + 0x2e) {
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0xe3);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Window Size overflow");
  }
  else {
    if (uVar11 + 0x2c + *(longlong *)(param_1 + 0x350) == 0) {
      piVar13 = _errno();
      *piVar13 = 0x16;
      _invalid_parameter_noinfo();
    }
    uVar1 = uVar11 + 0x30;
    if (uVar10 < uVar1) {
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0xea);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Number of sectors overflow");
    }
    else {
      puVar14 = (ushort *)(*(longlong *)(param_1 + 0x350) + uVar11 + 0x2e);
      if (puVar14 == (ushort *)0x0) {
        piVar13 = _errno();
        *piVar13 = 0x16;
        _invalid_parameter_noinfo();
        uVar5 = 0;
      }
      else {
        uVar5 = *puVar14;
      }
      uVar11 = (ulonglong)uVar5 * 4 + uVar1;
      if (uVar11 <= uVar10) {
        lVar6 = *(longlong *)(param_1 + 0x350);
        memcpy(local_228,(void *)(lVar6 + uVar1),(ulonglong)uVar5 * 4);
        if (uVar11 < (ulonglong)(*(longlong *)(param_1 + 0x358) - lVar6)) {
          uVar2 = *(undefined1 *)(lVar6 + uVar11);
          *(undefined1 *)(param_1 + 0x33c) = 1;
          *(undefined4 *)(param_1 + 0x340) = local_258._3_4_;
          *(undefined1 *)(param_1 + 0x34c) = uVar2;
          return CONCAT71((uint7)(uint3)((ulonglong)local_258 >> 0x20),1);
        }
                    // WARNING: Subroutine does not return
        FUN_1400f8d80();
      }
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0xf2);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Sectors overflow");
    }
  }
LAB_1400fe961:
  if (local_res8 != (undefined8 *)0x0) {
    pQVar8 = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
  }
  return (ulonglong)pQVar8 & 0xffffffffffffff00;
}


/* [VA: 0x1400fe9e0 | MOBILeditForensic.exe.c:88850] */
ulonglong FUN_1400fe9e0(longlong param_1)

{
  void *pvVar1;
  bool bVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  longlong *plVar6;
  ulonglong uVar7;
  void *pvVar8;
  byte local_res10 [8];
  undefined8 *local_res18;
  undefined1 local_28;
  undefined7 uStack_27;
  undefined8 local_18;
  ulonglong uStack_10;
  
  local_res10[0] = 0x1b;
  local_res10[1] = 0x21;
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,&local_res18,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                         ,0x106);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet write:\n");
  plVar6 = FUN_14036e150((longlong *)&local_28,(longlong)local_res10,2);
  if (0xf < (ulonglong)plVar6[3]) {
    plVar6 = (longlong *)*plVar6;
  }
  QTextStream::operator<<(pQVar5,(char *)plVar6);
  if (0xf < uStack_10) {
    pvVar1 = (void *)CONCAT71(uStack_27,local_28);
    pvVar8 = pvVar1;
    if ((0xfff < uStack_10 + 1) &&
       (pvVar8 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_18 = 0;
  uStack_10 = 0xf;
  local_28 = 0;
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  bVar2 = FUN_140101600(param_1,local_res10,2,2);
  if (bVar2) {
    uVar7 = FUN_140101410(param_1,*(LPVOID *)(param_1 + 0x350),
                          *(longlong *)(param_1 + 0x358) - (longlong)*(LPVOID *)(param_1 + 0x350),1)
    ;
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x10e);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet read:\n");
    plVar6 = FUN_14036e150((longlong *)&local_28,*(longlong *)(param_1 + 0x350),uVar7);
    if (0xf < (ulonglong)plVar6[3]) {
      plVar6 = (longlong *)*plVar6;
    }
    QTextStream::operator<<(pQVar5,(char *)plVar6);
    if (0xf < uStack_10) {
      pvVar1 = (void *)CONCAT71(uStack_27,local_28);
      pvVar8 = pvVar1;
      if ((0xfff < uStack_10 + 1) &&
         (pvVar8 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_18 = 0;
    uStack_10 = 0xf;
    local_28 = 0;
    puVar4 = local_res18;
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    uVar7 = FUN_1400ff240(puVar4,0x1c,*(byte **)(param_1 + 0x350),uVar7);
    if ((char)uVar7 != '\0') {
      *(undefined1 *)(param_1 + 0x33e) = 0x21;
      return CONCAT71((int7)(uVar7 >> 8),1);
    }
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x110);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Invalid multi mode request response");
  }
  else {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x109);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Failed to write multi mode request.");
  }
  if (local_res18 != (undefined8 *)0x0) {
    pQVar5 = (QTextStream *)(**(code **)*local_res18)(local_res18,1);
  }
  return (ulonglong)pQVar5 & 0xffffffffffffff00;
}


/* [VA: 0x1400fecb0 | MOBILeditForensic.exe.c:88956] */
void FUN_1400fecb0(longlong param_1)

{
  void *pvVar1;
  bool bVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  longlong *plVar6;
  ulonglong uVar7;
  void *pvVar8;
  byte local_res8 [8];
  undefined8 *local_res10;
  undefined1 local_28;
  undefined7 uStack_27;
  undefined8 local_18;
  ulonglong uStack_10;
  
  if (*(char *)(param_1 + 0x33e) != '\0') {
    local_res8[0] = 0x15;
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res10,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x11f);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet write:\n");
    plVar6 = FUN_14036e150((longlong *)&local_28,(longlong)local_res8,1);
    if (0xf < (ulonglong)plVar6[3]) {
      plVar6 = (longlong *)*plVar6;
    }
    QTextStream::operator<<(pQVar5,(char *)plVar6);
    if (0xf < uStack_10) {
      pvVar1 = (void *)CONCAT71(uStack_27,local_28);
      pvVar8 = pvVar1;
      if ((0xfff < uStack_10 + 1) &&
         (pvVar8 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_18 = 0;
    uStack_10 = 0xf;
    local_28 = 0;
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
    bVar2 = FUN_140101600(param_1,local_res8,1,2);
    if (bVar2) {
      uVar7 = FUN_140101410(param_1,*(LPVOID *)(param_1 + 0x350),
                            *(longlong *)(param_1 + 0x358) - (longlong)*(LPVOID *)(param_1 + 0x350),
                            1);
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res10,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x127);
      pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet read:\n");
      plVar6 = FUN_14036e150((longlong *)&local_28,*(longlong *)(param_1 + 0x350),uVar7);
      if (0xf < (ulonglong)plVar6[3]) {
        plVar6 = (longlong *)*plVar6;
      }
      QTextStream::operator<<(pQVar5,(char *)plVar6);
      if (0xf < uStack_10) {
        pvVar1 = (void *)CONCAT71(uStack_27,local_28);
        pvVar8 = pvVar1;
        if ((0xfff < uStack_10 + 1) &&
           (pvVar8 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar8);
      }
      local_18 = 0;
      uStack_10 = 0xf;
      local_28 = 0;
      puVar4 = local_res10;
      if (local_res10 != (undefined8 *)0x0) {
        (**(code **)*local_res10)(local_res10,1);
      }
      uVar7 = FUN_1400ff240(puVar4,0x16,*(byte **)(param_1 + 0x350),uVar7);
      if ((char)uVar7 != '\0') {
        *(undefined1 *)(param_1 + 0x33e) = 0;
        return;
      }
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x129);
      QTextStream::operator<<((QTextStream *)*puVar4,"Invalid close request response");
    }
    else {
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x122);
      QTextStream::operator<<((QTextStream *)*puVar4,"Failed to write close request.");
    }
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
      return;
    }
  }
  return;
}


/* [VA: 0x1400fef80 | MOBILeditForensic.exe.c:89064] */
ulonglong FUN_1400fef80(longlong param_1)

{
  void *pvVar1;
  bool bVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  longlong *plVar6;
  ulonglong uVar7;
  void *pvVar8;
  byte local_res10 [8];
  undefined8 *local_res18;
  undefined1 local_28;
  undefined7 uStack_27;
  undefined8 local_18;
  ulonglong uStack_10;
  
  local_res10[0] = 0x17;
  local_res10[1] = 0;
  lVar3 = FUN_1400e1f80();
  puVar4 = FUN_140565240(lVar3,&local_res18,5,
                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                         ,0x135);
  pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet write:\n");
  plVar6 = FUN_14036e150((longlong *)&local_28,(longlong)local_res10,2);
  if (0xf < (ulonglong)plVar6[3]) {
    plVar6 = (longlong *)*plVar6;
  }
  QTextStream::operator<<(pQVar5,(char *)plVar6);
  if (0xf < uStack_10) {
    pvVar1 = (void *)CONCAT71(uStack_27,local_28);
    pvVar8 = pvVar1;
    if ((0xfff < uStack_10 + 1) &&
       (pvVar8 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pvVar8);
  }
  local_18 = 0;
  uStack_10 = 0xf;
  local_28 = 0;
  if (local_res18 != (undefined8 *)0x0) {
    (**(code **)*local_res18)(local_res18,1);
  }
  bVar2 = FUN_140101600(param_1,local_res10,2,2);
  if (bVar2) {
    uVar7 = FUN_140101410(param_1,*(LPVOID *)(param_1 + 0x350),
                          *(longlong *)(param_1 + 0x358) - (longlong)*(LPVOID *)(param_1 + 0x350),1)
    ;
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,5,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x13d);
    pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"Packet read:\n");
    plVar6 = FUN_14036e150((longlong *)&local_28,*(longlong *)(param_1 + 0x350),uVar7);
    if (0xf < (ulonglong)plVar6[3]) {
      plVar6 = (longlong *)*plVar6;
    }
    QTextStream::operator<<(pQVar5,(char *)plVar6);
    if (0xf < uStack_10) {
      pvVar1 = (void *)CONCAT71(uStack_27,local_28);
      pvVar8 = pvVar1;
      if ((0xfff < uStack_10 + 1) &&
         (pvVar8 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar8)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar8);
    }
    local_18 = 0;
    uStack_10 = 0xf;
    local_28 = 0;
    puVar4 = local_res18;
    if (local_res18 != (undefined8 *)0x0) {
      (**(code **)*local_res18)(local_res18,1);
    }
    uVar7 = FUN_1400ff240(puVar4,0x18,*(byte **)(param_1 + 0x350),uVar7);
    if ((char)uVar7 != '\0') {
      return CONCAT71((int7)(uVar7 >> 8),1);
    }
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x13f);
    pQVar5 = QTextStream::operator<<
                       ((QTextStream *)*puVar4,"Invalid security mode request response");
  }
  else {
    lVar3 = FUN_1400e1f80();
    puVar4 = FUN_140565240(lVar3,&local_res18,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x138);
    pQVar5 = QTextStream::operator<<
                       ((QTextStream *)*puVar4,"Failed to write security mode request.");
  }
  if (local_res18 != (undefined8 *)0x0) {
    pQVar5 = (QTextStream *)(**(code **)*local_res18)(local_res18,1);
  }
  return (ulonglong)pQVar5 & 0xffffffffffffff00;
}


/* [VA: 0x1400ff240 | MOBILeditForensic.exe.c:89171] */
ulonglong FUN_1400ff240(undefined8 *param_1,uint param_2,byte *param_3,longlong param_4)

{
  byte bVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  char ***pppcVar5;
  QTextStream *in_RAX;
  longlong lVar6;
  undefined8 *puVar7;
  QTextStream *pQVar8;
  ulonglong uVar9;
  char ****ppppcVar10;
  undefined8 *local_res8;
  char ***local_28;
  undefined8 uStack_20;
  undefined8 local_18;
  ulonglong uStack_10;
  
  if (param_4 == 0) goto LAB_1400ff36a;
  bVar1 = *param_3;
  in_RAX = (QTextStream *)0x0;
  local_res8 = param_1;
  if (bVar1 == param_2) {
    if ((bVar1 != 0x1c) || (bVar1 = param_3[1], bVar1 == 0)) {
      return 1;
    }
    lVar6 = FUN_1400e1f80();
    puVar7 = FUN_140565240(lVar6,&local_res8,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                           ,0x168);
    pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Invalid multi image open state: ");
    in_RAX = QTextStream::operator<<(pQVar8,(uint)bVar1);
LAB_1400ff50b:
    if (local_res8 != (undefined8 *)0x0) {
      uVar9 = (**(code **)*local_res8)(local_res8,1);
      return uVar9 & 0xffffffffffffff00;
    }
  }
  else {
    if (bVar1 == 0xe) {
      if (param_4 != 0x41) {
        lVar6 = FUN_1400e1f80();
        puVar7 = FUN_140565240(lVar6,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                               ,0x155);
        in_RAX = QTextStream::operator<<
                           ((QTextStream *)*puVar7,"Response size doesn\'t match log response size")
        ;
        goto LAB_1400ff50b;
      }
      local_28 = (char ***)0x0;
      uStack_20 = 0;
      local_18 = 0;
      uStack_10 = 0;
      local_28 = (char ***)FUN_140e361a4(0x50);
      local_18 = 0x40;
      uStack_10 = 0x4f;
      pppcVar5 = *(char ****)(param_3 + 9);
      *local_28 = (char **)*(char ****)(param_3 + 1);
      local_28[1] = (char **)pppcVar5;
      pppcVar5 = *(char ****)(param_3 + 0x19);
      local_28[2] = (char **)*(char ****)(param_3 + 0x11);
      local_28[3] = (char **)pppcVar5;
      pppcVar5 = *(char ****)(param_3 + 0x29);
      local_28[4] = (char **)*(char ****)(param_3 + 0x21);
      local_28[5] = (char **)pppcVar5;
      uVar2 = *(undefined4 *)(param_3 + 0x35);
      uVar3 = *(undefined4 *)(param_3 + 0x39);
      uVar4 = *(undefined4 *)(param_3 + 0x3d);
      *(undefined4 *)(local_28 + 6) = *(undefined4 *)(param_3 + 0x31);
      *(undefined4 *)((longlong)local_28 + 0x34) = uVar2;
      *(undefined4 *)(local_28 + 7) = uVar3;
      *(undefined4 *)((longlong)local_28 + 0x3c) = uVar4;
      *(char *)(local_28 + 8) = '\0';
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x152);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Log: ");
      ppppcVar10 = &local_28;
      if (0xf < uStack_10) {
        ppppcVar10 = (char ****)local_28;
      }
      in_RAX = QTextStream::operator<<(pQVar8,(char *)ppppcVar10);
      if (local_res8 != (undefined8 *)0x0) {
        in_RAX = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
      }
      if (uStack_10 < 0x10) goto LAB_1400ff36a;
      ppppcVar10 = (char ****)local_28;
      if ((0xfff < uStack_10 + 1) &&
         (ppppcVar10 = (char ****)local_28[-1],
         (char *)0x1f < (char *)((longlong)local_28 + (-8 - (longlong)local_28[-1])))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
    else {
      if (bVar1 != 0xd) goto LAB_1400ff36a;
      if (param_4 != 0x45) {
        lVar6 = FUN_1400e1f80();
        puVar7 = FUN_140565240(lVar6,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                               ,0x15f);
        in_RAX = QTextStream::operator<<
                           ((QTextStream *)*puVar7,
                            "Response size doesn\'t match error response size");
        goto LAB_1400ff50b;
      }
      local_28 = (char ***)0x0;
      uStack_20 = 0;
      local_18 = 0;
      uStack_10 = 0;
      local_28 = (char ***)FUN_140e361a4(0x50);
      local_18 = 0x40;
      uStack_10 = 0x4f;
      pppcVar5 = *(char ****)(param_3 + 0xd);
      *local_28 = (char **)*(char ****)(param_3 + 5);
      local_28[1] = (char **)pppcVar5;
      pppcVar5 = *(char ****)(param_3 + 0x1d);
      local_28[2] = (char **)*(char ****)(param_3 + 0x15);
      local_28[3] = (char **)pppcVar5;
      pppcVar5 = *(char ****)(param_3 + 0x2d);
      local_28[4] = (char **)*(char ****)(param_3 + 0x25);
      local_28[5] = (char **)pppcVar5;
      uVar2 = *(undefined4 *)(param_3 + 0x39);
      uVar3 = *(undefined4 *)(param_3 + 0x3d);
      uVar4 = *(undefined4 *)(param_3 + 0x41);
      *(undefined4 *)(local_28 + 6) = *(undefined4 *)(param_3 + 0x35);
      *(undefined4 *)((longlong)local_28 + 0x34) = uVar2;
      *(undefined4 *)(local_28 + 7) = uVar3;
      *(undefined4 *)((longlong)local_28 + 0x3c) = uVar4;
      *(char *)(local_28 + 8) = '\0';
      lVar6 = FUN_1400e1f80();
      puVar7 = FUN_140565240(lVar6,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\StreamingDloadProtocol.cpp"
                             ,0x15c);
      pQVar8 = QTextStream::operator<<((QTextStream *)*puVar7,"Error(");
      pQVar8 = QTextStream::operator<<(pQVar8,*(uint *)(param_3 + 1));
      pQVar8 = QTextStream::operator<<(pQVar8,"): ");
      ppppcVar10 = &local_28;
      if (0xf < uStack_10) {
        ppppcVar10 = (char ****)local_28;
      }
      in_RAX = QTextStream::operator<<(pQVar8,(char *)ppppcVar10);
      if (local_res8 != (undefined8 *)0x0) {
        in_RAX = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
      }
      if (uStack_10 < 0x10) goto LAB_1400ff36a;
      ppppcVar10 = (char ****)local_28;
      if ((0xfff < uStack_10 + 1) &&
         (ppppcVar10 = (char ****)local_28[-1],
         (char *)0x1f < (char *)((longlong)local_28 + (-8 - (longlong)ppppcVar10)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
    }
    in_RAX = (QTextStream *)thunk_FUN_140e3676c(ppppcVar10);
  }
LAB_1400ff36a:
  return (ulonglong)in_RAX & 0xffffffffffffff00;
}


/* [VA: 0x1400ff660 | MOBILeditForensic.exe.c:89337] */
ulonglong FUN_1400ff660(undefined8 param_1,ulonglong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  if (param_2 == 0) {
    return 0;
  }
  if (param_2 < 0x1000) {
    uVar2 = FUN_140e361a4(param_2);
    return uVar2;
  }
  if (param_2 + 0x27 <= param_2) {
                    // WARNING: Subroutine does not return
    FUN_1400eab20();
  }
  lVar1 = FUN_140e361a4(param_2 + 0x27);
  if (lVar1 != 0) {
    uVar2 = lVar1 + 0x27U & 0xffffffffffffffe0;
    *(longlong *)(uVar2 - 8) = lVar1;
    return uVar2;
  }
                    // WARNING: Subroutine does not return
  _invalid_parameter_noinfo_noreturn();
}


/* [VA: 0x1400ff6c0 | MOBILeditForensic.exe.c:89366] */
ulonglong FUN_1400ff6c0(undefined8 param_1,ulonglong *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  uVar2 = *param_2;
  if (uVar2 == 0) {
    return 0;
  }
  if (uVar2 < 0x1000) {
    uVar2 = FUN_140e361a4(uVar2);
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
    return uVar2;
  }
                    // WARNING: Subroutine does not return
  _invalid_parameter_noinfo_noreturn();
}


/* [VA: 0x1400ff730 | MOBILeditForensic.exe.c:89396] */
ulonglong FUN_1400ff730(undefined8 param_1,ulonglong *param_2)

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


/* [VA: 0x1400ff7d0 | MOBILeditForensic.exe.c:89430] */
void FUN_1400ff7d0(undefined8 *param_1,undefined8 *param_2)

{
  *param_1 = *param_2;
  return;
}


/* [VA: 0x1400ff7e0 | MOBILeditForensic.exe.c:89439] */
void * FUN_1400ff7e0(void *param_1,void *param_2,size_t param_3)

{
  memcpy(param_1,param_2,param_3);
  return param_1;
}


/* [VA: 0x1400ff800 | MOBILeditForensic.exe.c:89448] */
void FUN_1400ff800(undefined8 *param_1,void *param_2,size_t param_3)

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
      goto LAB_1400ff8cb;
    }
    if (puVar1 < (undefined1 *)0x1000) {
      _Dst = (void *)FUN_140e361a4((size_t)puVar1);
      goto LAB_1400ff8cb;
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
LAB_1400ff8cb:
  *param_1 = _Dst;
  param_1[2] = param_3;
  param_1[3] = uVar2;
  memcpy(_Dst,param_2,param_3);
  *(undefined1 *)((longlong)_Dst + param_3) = 0;
  return;
}


/* [VA: 0x1400ff910 | MOBILeditForensic.exe.c:89510] */
undefined8 * FUN_1400ff910(undefined8 *param_1,void *param_2,size_t param_3)

{
  undefined1 *puVar1;
  ulonglong uVar2;
  undefined1 *puVar3;
  longlong lVar4;
  void *_Dst;
  
  _Dst = (void *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if (0x7fffffffffffffff < param_3) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (param_3 < 0x10) {
    param_1[2] = param_3;
    param_1[3] = 0xf;
    memcpy(param_1,param_2,param_3);
    *(undefined1 *)(param_3 + (longlong)param_1) = 0;
    return param_1;
  }
  uVar2 = param_3 | 0xf;
  if (uVar2 < 0x8000000000000000) {
    if (uVar2 < 0x16) {
      uVar2 = 0x16;
    }
    puVar1 = (undefined1 *)(uVar2 + 1);
    if (puVar1 == (undefined1 *)0x0) goto LAB_1400ff9e6;
    if (puVar1 < (undefined1 *)0x1000) {
      _Dst = (void *)FUN_140e361a4((size_t)puVar1);
      goto LAB_1400ff9e6;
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
LAB_1400ff9e6:
  *param_1 = _Dst;
  param_1[2] = param_3;
  param_1[3] = uVar2;
  memcpy(_Dst,param_2,param_3);
  *(undefined1 *)((longlong)_Dst + param_3) = 0;
  return param_1;
}


/* [VA: 0x1400ffa30 | MOBILeditForensic.exe.c:89574] */
undefined8 FUN_1400ffa30(void *param_1,ulonglong param_2,void *param_3,ulonglong param_4)

{
  int *piVar1;
  
  if (param_4 == 0) {
    return 0;
  }
  if (param_1 != (void *)0x0) {
    if ((param_3 != (void *)0x0) && (param_4 <= param_2)) {
      memcpy(param_1,param_3,param_4);
      return 0;
    }
    memset(param_1,0,param_2);
    if (param_3 != (void *)0x0) {
      if (param_4 <= param_2) {
        return 0x16;
      }
      piVar1 = _errno();
      *piVar1 = 0x22;
      _invalid_parameter_noinfo();
      return 0x22;
    }
  }
  piVar1 = _errno();
  *piVar1 = 0x16;
  _invalid_parameter_noinfo();
  return 0x16;
}


/* [VA: 0x1400ffae0 | MOBILeditForensic.exe.c:89606] */
undefined8 * FUN_1400ffae0(undefined8 *param_1,void *param_2,undefined4 param_3,undefined4 param_4)

{
  *(undefined4 *)((longlong)param_1 + 0xc) = 8;
  *(undefined2 *)(param_1 + 2) = 0;
  param_1[4] = 0;
  *(undefined4 *)((longlong)param_1 + 0x14) = 1000;
  param_1[3] = 1000;
  *(undefined2 *)(param_1 + 5) = 0x101;
  *param_1 = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  *(undefined1 *)(param_1 + 0x11) = 0;
  *(undefined4 *)(param_1 + 1) = param_3;
  *(undefined4 *)((longlong)param_1 + 0x14) = param_4;
  FUN_140100200(param_1,param_2);
  return param_1;
}


/* [VA: 0x1400ffb90 | MOBILeditForensic.exe.c:89636] */
void FUN_1400ffb90(undefined8 *param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *this;
  undefined8 *local_res8;
  
  if ((HANDLE)*param_1 != (HANDLE)0x0) {
    BVar1 = SetCommTimeouts((HANDLE)*param_1,(LPCOMMTIMEOUTS)(param_1 + 6));
    if (BVar1 == 0) {
      DVar2 = GetLastError();
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x11d);
      this = QTextStream::operator<<((QTextStream *)*puVar4,"\'SetCommTimeouts\' failed: ");
      QTextStream::operator<<(this,DVar2);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    if (param_1[0xc] != 0) {
      FUN_140100ef0(param_1,(LPOVERLAPPED)(param_1 + 9));
      CloseHandle((HANDLE)param_1[0xc]);
      param_1[0xc] = 0;
    }
    if (param_1[0x10] != 0) {
      FUN_140100ef0(param_1,(LPOVERLAPPED)(param_1 + 0xd));
      CloseHandle((HANDLE)param_1[0x10]);
      param_1[0x10] = 0;
    }
    CloseHandle((HANDLE)*param_1);
    *param_1 = 0;
    *(undefined1 *)(param_1 + 0x11) = 0;
    return;
  }
  *(undefined1 *)(param_1 + 0x11) = 0;
  return;
}


/* [VA: 0x1400ffcf0 | MOBILeditForensic.exe.c:89681] */
undefined4 FUN_1400ffcf0(undefined8 *param_1,LPVOID param_2,ulonglong param_3,int param_4)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (param_4 == 0) {
    uVar1 = FUN_140100aa0(param_1,param_2,param_3);
    return uVar1;
  }
  uVar1 = *(undefined4 *)((longlong)param_1 + 0x14);
  *(int *)((longlong)param_1 + 0x14) = param_4;
  if (*(char *)(param_1 + 0x11) != '\0') {
    FUN_1400fff30(param_1);
  }
  uVar2 = FUN_140100aa0(param_1,param_2,param_3);
  *(undefined4 *)((longlong)param_1 + 0x14) = uVar1;
  if (*(char *)(param_1 + 0x11) != '\0') {
    FUN_1400fff30(param_1);
  }
  return uVar2;
}


/* [VA: 0x1400ffd80 | MOBILeditForensic.exe.c:89706] */
ulonglong FUN_1400ffd80(undefined8 *param_1,LPCVOID param_2,ulonglong param_3,int param_4)

{
  undefined4 uVar1;
  ulonglong uVar2;
  
  if (param_4 == 0) {
    uVar2 = FUN_140100c90(param_1,param_2,param_3);
    return uVar2;
  }
  uVar1 = *(undefined4 *)(param_1 + 3);
  *(int *)(param_1 + 3) = param_4;
  if (*(char *)(param_1 + 0x11) != '\0') {
    FUN_1400fff30(param_1);
  }
  uVar2 = FUN_140100c90(param_1,param_2,param_3);
  *(undefined4 *)(param_1 + 3) = uVar1;
  if (*(char *)(param_1 + 0x11) != '\0') {
    FUN_1400fff30(param_1);
  }
  return uVar2;
}


/* [VA: 0x1400ffe10 | MOBILeditForensic.exe.c:89731] */
void FUN_1400ffe10(undefined8 *param_1)

{
  undefined4 uVar1;
  BOOL BVar2;
  DWORD DVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *this;
  undefined8 *local_res8;
  undefined1 local_408 [1024];
  
  if (*(char *)(param_1 + 0x11) != '\0') {
    uVar1 = *(undefined4 *)((longlong)param_1 + 0x14);
    *(undefined4 *)((longlong)param_1 + 0x14) = 1;
    FUN_1400fff30(param_1);
    FUN_140100aa0(param_1,local_408,0x400);
    *(undefined4 *)((longlong)param_1 + 0x14) = uVar1;
    if (*(char *)(param_1 + 0x11) != '\0') {
      FUN_1400fff30(param_1);
    }
    BVar2 = PurgeComm((HANDLE)*param_1,0xf);
    if (BVar2 == 0) {
      DVar3 = GetLastError();
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x54);
      this = QTextStream::operator<<((QTextStream *)*puVar5,"\'PurgeComm\' failed: ");
      QTextStream::operator<<(this,DVar3);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    FUN_140100ef0(param_1,(LPOVERLAPPED)(param_1 + 0xd));
    FUN_140100ef0(param_1,(LPOVERLAPPED)(param_1 + 9));
  }
  return;
}


/* [VA: 0x1400fff30 | MOBILeditForensic.exe.c:89773] */
ulonglong FUN_1400fff30(undefined8 *param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  uint uVar3;
  QTextStream *in_RAX;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  undefined4 extraout_var;
  uint uVar7;
  undefined8 *local_res8;
  _COMMTIMEOUTS local_48;
  _DCB local_30;
  
  if ((HANDLE)*param_1 != (HANDLE)0x0) {
    local_48.ReadTotalTimeoutMultiplier = 0xffffffff;
    local_48.ReadTotalTimeoutConstant = 0xffffffff;
    local_48.ReadIntervalTimeout = 0xffffffff;
    local_48.WriteTotalTimeoutMultiplier = 0xffffffff;
    if (*(DWORD *)((longlong)param_1 + 0x14) != 0) {
      local_48.ReadTotalTimeoutConstant = *(DWORD *)((longlong)param_1 + 0x14);
      local_48.ReadTotalTimeoutMultiplier = 0xffffffff;
      local_48.ReadIntervalTimeout = 0xffffffff;
      if (*(DWORD *)((longlong)param_1 + 0x1c) != 0) {
        local_48.ReadIntervalTimeout = *(DWORD *)((longlong)param_1 + 0x1c);
      }
    }
    local_48.WriteTotalTimeoutConstant = *(DWORD *)(param_1 + 3);
    if (local_48.WriteTotalTimeoutConstant == 0) {
      local_48.WriteTotalTimeoutConstant = 0xffffffff;
    }
    BVar1 = SetCommTimeouts((HANDLE)*param_1,&local_48);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x92);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"\'SetCommTimeouts\' failed: ");
      in_RAX = QTextStream::operator<<(pQVar6,DVar2);
    }
    else {
      BVar1 = SetCommMask((HANDLE)*param_1,0x80);
      if (BVar1 == 0) {
        DVar2 = GetLastError();
        lVar4 = FUN_1400e1f80();
        puVar5 = FUN_140565240(lVar4,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                               ,0x98);
        pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"\'SetCommMask\' failed: ");
        in_RAX = QTextStream::operator<<(pQVar6,DVar2);
      }
      else {
        BVar1 = GetCommState((HANDLE)*param_1,&local_30);
        if (BVar1 == 0) {
          DVar2 = GetLastError();
          lVar4 = FUN_1400e1f80();
          puVar5 = FUN_140565240(lVar4,&local_res8,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                 ,0xa1);
          pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"\'GetCommState\' failed: ");
          in_RAX = QTextStream::operator<<(pQVar6,DVar2);
        }
        else {
          local_30.BaudRate = *(DWORD *)(param_1 + 1);
          local_30.ByteSize = *(BYTE *)((longlong)param_1 + 0xc);
          local_30.Parity = *(BYTE *)((longlong)param_1 + 0xd);
          if (local_30.Parity == '\0') {
            local_30._8_4_ = local_30._8_4_ & 0xfffffffd;
          }
          else {
            local_30._8_4_ = local_30._8_4_ | 2;
          }
          local_30.StopBits = *(BYTE *)((longlong)param_1 + 0xe);
          in_RAX = (QTextStream *)0x0;
          if (param_1[4] != 0) goto LAB_1401000b2;
          if (*(byte *)((longlong)param_1 + 0x11) == 0) {
            uVar7 = -(uint)(*(char *)(param_1 + 5) != '\0') & 0x1000 |
                    local_30._8_4_ & 0xffffcfff | 1;
          }
          else {
            uVar7 = local_30._8_4_ & 0xffffefff | 0x2001;
          }
          uVar7 = ((uint)*(byte *)((longlong)param_1 + 0x11) << 2 ^ uVar7) & 4 ^ uVar7;
          if (*(byte *)(param_1 + 2) == 0) {
            uVar7 = -(uint)(*(char *)((longlong)param_1 + 0x29) != '\0') & 0x10 | uVar7 & 0xffffffcf
            ;
          }
          else {
            uVar7 = uVar7 & 0xffffffef | 0x20;
          }
          uVar3 = *(byte *)((longlong)param_1 + 0xf) & 1;
          local_30._8_4_ =
               ((uVar3 * 2 | uVar3) << 5 | *(byte *)(param_1 + 2) & 1) << 3 | uVar7 & 0xffffb0f7;
          local_30.XonChar = '\x11';
          local_30.XoffChar = '\x13';
          BVar1 = SetCommState((HANDLE)*param_1,&local_30);
          if (BVar1 != 0) {
            return CONCAT71((int7)(CONCAT44(extraout_var,BVar1) >> 8),1);
          }
          DVar2 = GetLastError();
          lVar4 = FUN_1400e1f80();
          puVar5 = FUN_140565240(lVar4,&local_res8,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                 ,0xd1);
          pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"\'SetCommState\' failed: ");
          in_RAX = QTextStream::operator<<(pQVar6,DVar2);
        }
      }
    }
    if (local_res8 != (undefined8 *)0x0) {
      in_RAX = (QTextStream *)(**(code **)*local_res8)(local_res8,1);
    }
  }
LAB_1401000b2:
  return (ulonglong)in_RAX & 0xffffffffffffff00;
}


/* [VA: 0x140100200 | MOBILeditForensic.exe.c:89895] */
void FUN_140100200(undefined8 *param_1,void *param_2)

{
  void *pvVar1;
  long lVar2;
  DWORD DVar3;
  BOOL BVar4;
  uint uVar5;
  LPCWSTR ******pppppppWVar6;
  undefined1 *puVar7;
  undefined8 *puVar8;
  QTextStream *pQVar9;
  HANDLE pvVar10;
  short *psVar11;
  LPCWSTR ******pppppppWVar12;
  void *pvVar13;
  uint uVar14;
  longlong lVar15;
  ulonglong uVar16;
  undefined8 *local_res10;
  _COMMTIMEOUTS local_68;
  undefined1 local_48 [32];
  LPCWSTR *****local_28;
  LPCWSTR ****pppppWStack_20;
  LPCWSTR ****local_18;
  LPCWSTR ****pppppWStack_10;
  
  if (param_2 == (void *)0x0) {
    return;
  }
  if (*(char *)(param_1 + 0x11) != '\0') {
    return;
  }
  local_28 = (LPCWSTR *****)0x0;
  pppppWStack_20 = (LPCWSTR ****)0x0;
  local_18 = (LPCWSTR ****)0x0;
  pppppWStack_10 = (LPCWSTR ****)0x0;
  uVar16 = 0xffffffffffffffff;
  do {
    uVar16 = uVar16 + 1;
  } while (*(short *)((longlong)param_2 + uVar16 * 2) != 0);
  FUN_1400e7d70(&local_28,param_2,uVar16);
  pppppppWVar6 = &local_28;
  if ((LPCWSTR *****)0x7 < pppppWStack_10) {
    pppppppWVar6 = (LPCWSTR ******)local_28;
  }
  if ((LPCWSTR *****)0x2 < local_18) {
    psVar11 = &DAT_1430219d0;
    lVar15 = 3;
    do {
      if (*(short *)((longlong)(pppppppWVar6 + -0x2860433a) + (longlong)psVar11) != *psVar11)
      goto LAB_1401003a4;
      psVar11 = psVar11 + 1;
      lVar15 = lVar15 + -1;
    } while (lVar15 != 0);
    pppppppWVar6 = &local_28;
    if ((LPCWSTR *****)0x7 < pppppWStack_10) {
      pppppppWVar6 = (LPCWSTR ******)local_28;
    }
    lVar2 = wcstol((wchar_t *)((longlong)pppppppWVar6 + 6),(wchar_t **)0x0,10);
    if (8 < lVar2) {
      pppppppWVar6 = (LPCWSTR ******)FUN_140100fc0((undefined8 *)local_48,L"\\\\.\\",&local_28);
      if (&local_28 != pppppppWVar6) {
        if ((LPCWSTR *****)0x7 < pppppWStack_10) {
          pppppppWVar12 = (LPCWSTR ******)local_28;
          if ((0xfff < (longlong)pppppWStack_10 * 2 + 2U) &&
             (pppppppWVar12 = (LPCWSTR ******)local_28[-1],
             0x1f < (ulonglong)((longlong)local_28 + (-8 - (longlong)pppppppWVar12))))
          goto LAB_140100390;
          thunk_FUN_140e3676c(pppppppWVar12);
        }
        local_28 = *pppppppWVar6;
        pppppWStack_20 = (LPCWSTR ****)pppppppWVar6[1];
        local_18 = (LPCWSTR ****)pppppppWVar6[2];
        pppppWStack_10 = (LPCWSTR ****)pppppppWVar6[3];
        pppppppWVar6[2] = (LPCWSTR *****)0x0;
        pppppppWVar6[3] = (LPCWSTR *****)0x7;
        *(undefined2 *)pppppppWVar6 = 0;
      }
      if (7 < (ulonglong)local_48._24_8_) {
        pvVar1 = (void *)CONCAT44(local_48._4_4_,local_48._0_4_);
        pvVar13 = pvVar1;
        if ((0xfff < local_48._24_8_ * 2 + 2U) &&
           (pvVar13 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar13)))) {
LAB_140100390:
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar13);
      }
    }
  }
LAB_1401003a4:
  pppppppWVar6 = &local_28;
  if ((LPCWSTR *****)0x7 < pppppWStack_10) {
    pppppppWVar6 = (LPCWSTR ******)local_28;
  }
  puVar7 = CreateFileW((LPCWSTR)pppppppWVar6,0xc0000000,0,(LPSECURITY_ATTRIBUTES)0x0,3,0x40000080,
                       (HANDLE)0x0);
  *param_1 = puVar7;
  if (puVar7 == &DAT_ffffffffffffffff) {
    DVar3 = GetLastError();
    lVar15 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar15,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                           ,0xeb);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"Failed to open comm port: ");
    pppppppWVar6 = &local_28;
    if ((LPCWSTR *****)0x7 < pppppWStack_10) {
      pppppppWVar6 = (LPCWSTR ******)local_28;
    }
    local_68.ReadIntervalTimeout = (DWORD)local_18;
    local_68.ReadTotalTimeoutMultiplier = (DWORD)((ulonglong)local_18 >> 0x20);
    local_68.ReadTotalTimeoutConstant = (DWORD)pppppppWVar6;
    local_68.WriteTotalTimeoutMultiplier = (DWORD)((ulonglong)pppppppWVar6 >> 0x20);
    pQVar9 = QTextStream::operator<<(pQVar9,&local_68);
    pQVar9 = QTextStream::operator<<(pQVar9," Err code:");
    QTextStream::operator<<(pQVar9,DVar3);
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
    *param_1 = 0;
    goto LAB_14010092e;
  }
  pvVar10 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,1,0,(LPCWSTR)0x0);
  param_1[0xc] = pvVar10;
  if (pvVar10 == (HANDLE)0x0) {
    DVar3 = GetLastError();
    lVar15 = FUN_1400e1f80();
    puVar8 = FUN_140565240(lVar15,&local_res10,2,
                           "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                           ,0xf3);
    pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"\'CreateEventW\' failed: ");
    QTextStream::operator<<(pQVar9,DVar3);
  }
  else {
    pvVar10 = CreateEventW((LPSECURITY_ATTRIBUTES)0x0,0,0,(LPCWSTR)0x0);
    param_1[0x10] = pvVar10;
    if (pvVar10 == (HANDLE)0x0) {
      DVar3 = GetLastError();
      lVar15 = FUN_1400e1f80();
      puVar8 = FUN_140565240(lVar15,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0xf9);
      pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"\'CreateEventW\' failed: ");
      QTextStream::operator<<(pQVar9,DVar3);
    }
    else {
      BVar4 = SetupComm((HANDLE)*param_1,0x1000,0x1000);
      if (BVar4 == 0) {
        DVar3 = GetLastError();
        lVar15 = FUN_1400e1f80();
        puVar8 = FUN_140565240(lVar15,&local_res10,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                               ,0x100);
        pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"\'SetupComm\' failed: ");
        QTextStream::operator<<(pQVar9,DVar3);
      }
      else {
        BVar4 = GetCommTimeouts((HANDLE)*param_1,(LPCOMMTIMEOUTS)(param_1 + 6));
        if (BVar4 == 0) {
          DVar3 = GetLastError();
          lVar15 = FUN_1400e1f80();
          puVar8 = FUN_140565240(lVar15,&local_res10,2,
                                 "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                 ,0x107);
          pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"\'GetCommTimeouts\' failed: ");
          QTextStream::operator<<(pQVar9,DVar3);
        }
        else {
          if ((HANDLE)*param_1 == (HANDLE)0x0) goto LAB_14010092e;
          local_68.ReadTotalTimeoutMultiplier = 0xffffffff;
          local_68.ReadTotalTimeoutConstant = 0xffffffff;
          local_68.ReadIntervalTimeout = 0xffffffff;
          local_68.WriteTotalTimeoutMultiplier = 0xffffffff;
          DVar3 = *(DWORD *)((longlong)param_1 + 0x14);
          if (DVar3 != 0) {
            local_68.ReadIntervalTimeout = 0xffffffff;
            local_68.ReadTotalTimeoutConstant = DVar3;
            if (*(DWORD *)((longlong)param_1 + 0x1c) != 0) {
              local_68.ReadIntervalTimeout = *(DWORD *)((longlong)param_1 + 0x1c);
            }
          }
          local_68.WriteTotalTimeoutConstant = *(DWORD *)(param_1 + 3);
          if (local_68.WriteTotalTimeoutConstant == 0) {
            local_68.WriteTotalTimeoutConstant = 0xffffffff;
          }
          BVar4 = SetCommTimeouts((HANDLE)*param_1,&local_68);
          if (BVar4 == 0) {
            DVar3 = GetLastError();
            lVar15 = FUN_1400e1f80();
            puVar8 = FUN_140565240(lVar15,&local_res10,2,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                   ,0x92);
            pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"\'SetCommTimeouts\' failed: ");
            QTextStream::operator<<(pQVar9,DVar3);
          }
          else {
            BVar4 = SetCommMask((HANDLE)*param_1,0x80);
            if (BVar4 == 0) {
              DVar3 = GetLastError();
              lVar15 = FUN_1400e1f80();
              puVar8 = FUN_140565240(lVar15,&local_res10,2,
                                     "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                     ,0x98);
              pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"\'SetCommMask\' failed: ");
              QTextStream::operator<<(pQVar9,DVar3);
            }
            else {
              BVar4 = GetCommState((HANDLE)*param_1,(LPDCB)local_48);
              if (BVar4 == 0) {
                DVar3 = GetLastError();
                lVar15 = FUN_1400e1f80();
                puVar8 = FUN_140565240(lVar15,&local_res10,2,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                       ,0xa1);
                pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"\'GetCommState\' failed: ")
                ;
                QTextStream::operator<<(pQVar9,DVar3);
              }
              else {
                local_48._4_4_ = *(undefined4 *)(param_1 + 1);
                local_48[0x12] = *(BYTE *)((longlong)param_1 + 0xc);
                local_48[0x13] = *(BYTE *)((longlong)param_1 + 0xd);
                if (local_48[0x13] == '\0') {
                  uVar14 = local_48._8_4_ & 0xfffffffd;
                }
                else {
                  uVar14 = local_48._8_4_ | 2;
                }
                local_48[0x14] = *(BYTE *)((longlong)param_1 + 0xe);
                local_48._8_4_ = uVar14 | 1;
                if (param_1[4] != 0) goto LAB_14010092e;
                if (*(byte *)((longlong)param_1 + 0x11) == 0) {
                  uVar14 = -(uint)(*(char *)(param_1 + 5) != '\0') & 0x1000 |
                           uVar14 & 0xffffcfff | 1;
                }
                else {
                  uVar14 = uVar14 & 0xffffefff | 0x2001;
                }
                uVar14 = ((uint)*(byte *)((longlong)param_1 + 0x11) << 2 ^ uVar14) & 4 ^ uVar14;
                if (*(byte *)(param_1 + 2) == 0) {
                  uVar14 = -(uint)(*(char *)((longlong)param_1 + 0x29) != '\0') & 0x10 |
                           uVar14 & 0xffffffcf;
                }
                else {
                  uVar14 = uVar14 & 0xffffffef | 0x20;
                }
                uVar5 = *(byte *)((longlong)param_1 + 0xf) & 1;
                local_48._8_4_ =
                     ((uVar5 * 2 | uVar5) << 5 | *(byte *)(param_1 + 2) & 1) << 3 |
                     uVar14 & 0xffffb0f7;
                local_48[0x15] = '\x11';
                local_48[0x16] = '\x13';
                BVar4 = SetCommState((HANDLE)*param_1,(LPDCB)local_48);
                if (BVar4 == 0) {
                  DVar3 = GetLastError();
                  lVar15 = FUN_1400e1f80();
                  puVar8 = FUN_140565240(lVar15,&local_res10,2,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                         ,0xd1);
                  pQVar9 = QTextStream::operator<<
                                     ((QTextStream *)*puVar8,"\'SetCommState\' failed: ");
                  QTextStream::operator<<(pQVar9,DVar3);
                }
                else {
                  BVar4 = PurgeComm((HANDLE)*param_1,0xf);
                  if (BVar4 != 0) {
                    *(undefined1 *)(param_1 + 0x11) = 1;
                    goto LAB_14010092e;
                  }
                  DVar3 = GetLastError();
                  lVar15 = FUN_1400e1f80();
                  puVar8 = FUN_140565240(lVar15,&local_res10,2,
                                         "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                         ,0x111);
                  pQVar9 = QTextStream::operator<<((QTextStream *)*puVar8,"\'PurgeComm\' failed: ");
                  QTextStream::operator<<(pQVar9,DVar3);
                }
              }
            }
          }
        }
      }
    }
  }
  if (local_res10 != (undefined8 *)0x0) {
    (**(code **)*local_res10)(local_res10,1);
  }
LAB_14010092e:
  if ((LPCWSTR *****)0x7 < pppppWStack_10) {
    pppppppWVar6 = (LPCWSTR ******)local_28;
    if ((0xfff < (longlong)pppppWStack_10 * 2 + 2U) &&
       (pppppppWVar6 = (LPCWSTR ******)local_28[-1],
       0x1f < (ulonglong)((longlong)local_28 + (-8 - (longlong)pppppppWVar6)))) {
                    // WARNING: Subroutine does not return
      _invalid_parameter_noinfo_noreturn();
    }
    thunk_FUN_140e3676c(pppppppWVar6);
  }
  return;
}


/* [VA: 0x140100990 | MOBILeditForensic.exe.c:90201] */
void FUN_140100990(undefined8 *param_1)

{
  BOOL BVar1;
  DWORD DVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *this;
  undefined8 *local_res8;
  
  if ((HANDLE)*param_1 != (HANDLE)0x0) {
    BVar1 = SetCommTimeouts((HANDLE)*param_1,(LPCOMMTIMEOUTS)(param_1 + 6));
    if (BVar1 == 0) {
      DVar2 = GetLastError();
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x11d);
      this = QTextStream::operator<<((QTextStream *)*puVar4,"\'SetCommTimeouts\' failed: ");
      QTextStream::operator<<(this,DVar2);
      if (local_res8 != (undefined8 *)0x0) {
        (**(code **)*local_res8)(local_res8,1);
      }
    }
    if (param_1[0xc] != 0) {
      FUN_140100ef0(param_1,(LPOVERLAPPED)(param_1 + 9));
      CloseHandle((HANDLE)param_1[0xc]);
      param_1[0xc] = 0;
    }
    if (param_1[0x10] != 0) {
      FUN_140100ef0(param_1,(LPOVERLAPPED)(param_1 + 0xd));
      CloseHandle((HANDLE)param_1[0x10]);
      param_1[0x10] = 0;
    }
    CloseHandle((HANDLE)*param_1);
    *param_1 = 0;
    *(undefined1 *)(param_1 + 0x11) = 0;
    return;
  }
  *(undefined1 *)(param_1 + 0x11) = 0;
  return;
}


/* [VA: 0x140100aa0 | MOBILeditForensic.exe.c:90246] */
undefined4 FUN_140100aa0(undefined8 *param_1,LPVOID param_2,ulonglong param_3)

{
  BOOL BVar1;
  DWORD DVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *pQVar5;
  ulonglong uVar6;
  DWORD local_res8;
  undefined4 uStackX_c;
  DWORD local_res20 [2];
  undefined8 *local_38;
  _COMSTAT local_30 [2];
  
  if (*(char *)(param_1 + 0x11) != '\0') {
    if (param_3 == 0) {
      return 0;
    }
    ResetEvent((HANDLE)param_1[0xc]);
    BVar1 = ClearCommError((HANDLE)*param_1,local_res20,local_30);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,(undefined8 *)&local_res8,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x13d);
      pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"\'ClearCommError\' failed: ");
      QTextStream::operator<<(pQVar5,DVar2);
      local_38 = (undefined8 *)CONCAT44(uStackX_c,local_res8);
    }
    else {
      uVar6 = param_3;
      if (*(int *)((longlong)param_1 + 0x14) == 0) {
        uVar6 = (ulonglong)local_30[0].cbInQue;
        if (param_3 < local_30[0].cbInQue) {
          uVar6 = param_3;
        }
        if (uVar6 == 0) {
          return 0;
        }
      }
      local_res8 = 0;
      BVar1 = ReadFile((HANDLE)*param_1,param_2,(DWORD)uVar6,&local_res8,(LPOVERLAPPED)(param_1 + 9)
                      );
      if (((BVar1 == 0) && (DVar2 = GetLastError(), DVar2 != 0)) && (DVar2 != 0x3e5)) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_38,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                               ,0x148);
        pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"\'ReadFile\' failed: ");
        QTextStream::operator<<(pQVar5,DVar2);
      }
      else {
        BVar1 = GetOverlappedResult((HANDLE)*param_1,(LPOVERLAPPED)(param_1 + 9),&local_res8,1);
        if (BVar1 != 0) {
          return local_res8;
        }
        DVar2 = GetLastError();
        if (DVar2 == 0x3e3) {
          return local_res8;
        }
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_38,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                               ,0x150);
        pQVar5 = QTextStream::operator<<((QTextStream *)*puVar4,"\'GetOverlappedResult\' failed: ");
        QTextStream::operator<<(pQVar5,DVar2);
      }
    }
    if (local_38 != (undefined8 *)0x0) {
      (**(code **)*local_38)(local_38,1);
    }
  }
  return 0;
}


/* [VA: 0x140100c90 | MOBILeditForensic.exe.c:90325] */
ulonglong FUN_140100c90(undefined8 *param_1,LPCVOID param_2,ulonglong param_3)

{
  DWORD DVar1;
  BOOL BVar2;
  DWORD DVar3;
  longlong lVar4;
  undefined8 *puVar5;
  QTextStream *pQVar6;
  DWORD local_res8 [2];
  undefined8 *local_res20;
  
  if (*(char *)(param_1 + 0x11) != '\0') {
    ResetEvent((HANDLE)param_1[0x10]);
    local_res8[0] = 0;
    BVar2 = WriteFile((HANDLE)*param_1,param_2,(DWORD)param_3,local_res8,
                      (LPOVERLAPPED)(param_1 + 0xd));
    DVar3 = GetLastError();
    if (*(int *)(param_1 + 3) == 0) {
      DVar1 = DVar3;
      if (BVar2 != 0) {
        DVar1 = 0;
      }
      if (DVar1 == 0x6f8) {
        return 0;
      }
      if (DVar1 == 8) {
        return 0;
      }
      if (DVar1 == 0x3e3) {
        return 0;
      }
      if ((DVar1 == 0) || (DVar1 == 0x3e5)) {
        return param_3;
      }
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x184);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"\'WriteFile\' failed: ");
      QTextStream::operator<<(pQVar6,DVar3);
    }
    else if (((BVar2 == 0) && (DVar3 != 0)) && (DVar3 != 0x3e5)) {
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x167);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"\'WriteFile\' failed: ");
      QTextStream::operator<<(pQVar6,DVar3);
    }
    else {
      BVar2 = GetOverlappedResult((HANDLE)*param_1,(LPOVERLAPPED)(param_1 + 0xd),local_res8,1);
      if (BVar2 != 0) {
        DVar3 = GetLastError();
        if (DVar3 != 0x3e3) {
          if (local_res8[0] != param_3) {
            lVar4 = FUN_1400e1f80();
            puVar5 = FUN_140565240(lVar4,&local_res20,3,
                                   "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                                   ,0x177);
            pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"write timeout. err: ");
            QTextStream::operator<<(pQVar6,DVar3);
            if (local_res20 != (undefined8 *)0x0) {
              (**(code **)*local_res20)(local_res20,1);
            }
          }
          return (ulonglong)local_res8[0];
        }
        return (ulonglong)local_res8[0];
      }
      DVar3 = GetLastError();
      lVar4 = FUN_1400e1f80();
      puVar5 = FUN_140565240(lVar4,&local_res20,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x16f);
      pQVar6 = QTextStream::operator<<((QTextStream *)*puVar5,"\'GetOverlappedResult\' failed: ");
      QTextStream::operator<<(pQVar6,DVar3);
    }
    if (local_res20 != (undefined8 *)0x0) {
      (**(code **)*local_res20)(local_res20,1);
    }
  }
  return 0;
}


/* [VA: 0x140100ef0 | MOBILeditForensic.exe.c:90412] */
void FUN_140100ef0(undefined8 *param_1,LPOVERLAPPED param_2)

{
  BOOL BVar1;
  DWORD DVar2;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *this;
  DWORD local_res8 [2];
  undefined8 *local_res18;
  
  local_res8[0] = 0;
  BVar1 = GetOverlappedResult((HANDLE)*param_1,param_2,local_res8,0);
  DVar2 = GetLastError();
  if ((BVar1 == 0) && (DVar2 != 0x3e5)) {
    BVar1 = CancelIoEx((HANDLE)*param_1,param_2);
    if (BVar1 == 0) {
      DVar2 = GetLastError();
      lVar3 = FUN_1400e1f80();
      puVar4 = FUN_140565240(lVar3,&local_res18,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\SerialPortImpl.cpp"
                             ,0x195);
      this = QTextStream::operator<<((QTextStream *)*puVar4,"\'CancelIoEx\' failed: ");
      QTextStream::operator<<(this,DVar2);
      if (local_res18 != (undefined8 *)0x0) {
        (**(code **)*local_res18)(local_res18,1);
      }
    }
  }
  return;
}


/* [VA: 0x140100fc0 | MOBILeditForensic.exe.c:90446] */
undefined8 * FUN_140100fc0(undefined8 *param_1,void *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  longlong lVar2;
  longlong lVar3;
  size_t sVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  undefined8 *puVar7;
  undefined8 *_Dst;
  
  puVar7 = (undefined8 *)0x0;
  uVar5 = 0xffffffffffffffff;
  do {
    uVar5 = uVar5 + 1;
  } while (*(short *)((longlong)param_2 + uVar5 * 2) != 0);
  lVar2 = param_3[2];
  if (0x7ffffffffffffffeU - lVar2 < uVar5) {
                    // WARNING: Subroutine does not return
    FUN_1400e7ad0();
  }
  if (7 < (ulonglong)param_3[3]) {
    param_3 = (undefined8 *)*param_3;
  }
  uVar1 = lVar2 + uVar5;
  *param_1 = 0;
  param_1[1] = 0;
  uVar6 = 7;
  param_1[2] = 0;
  param_1[3] = 0;
  _Dst = param_1;
  if (uVar1 < 8) goto LAB_1401010cd;
  uVar6 = uVar1 | 7;
  if (uVar6 < 0x7fffffffffffffff) {
    if (uVar6 < 10) {
      uVar6 = 10;
    }
    if (0x7fffffffffffffff < uVar6 + 1) goto LAB_140101122;
    sVar4 = (uVar6 + 1) * 2;
    if (sVar4 != 0) goto LAB_140101061;
  }
  else {
    uVar6 = 0x7ffffffffffffffe;
    sVar4 = 0xfffffffffffffffe;
LAB_140101061:
    if (sVar4 < 0x1000) {
      puVar7 = (undefined8 *)FUN_140e361a4(sVar4);
    }
    else {
      if (sVar4 + 0x27 <= sVar4) {
LAB_140101122:
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar3 = FUN_140e361a4(sVar4 + 0x27);
      if (lVar3 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      puVar7 = (undefined8 *)(lVar3 + 0x27U & 0xffffffffffffffe0);
      puVar7[-1] = lVar3;
    }
  }
  *param_1 = puVar7;
  _Dst = puVar7;
LAB_1401010cd:
  param_1[2] = uVar1;
  param_1[3] = uVar6;
  memcpy(_Dst,param_2,uVar5 * 2);
  memcpy((void *)(uVar5 * 2 + (longlong)_Dst),param_3,lVar2 * 2);
  *(undefined2 *)((longlong)_Dst + uVar1 * 2) = 0;
  return param_1;
}


/* [VA: 0x140101130 | MOBILeditForensic.exe.c:90523] */
undefined8 *
FUN_140101130(undefined8 *param_1,undefined8 param_2,undefined8 param_3,void *param_4,
             longlong param_5,void *param_6,longlong param_7)

{
  ulonglong uVar1;
  longlong lVar2;
  size_t sVar3;
  ulonglong uVar4;
  undefined8 *puVar5;
  undefined8 *_Dst;
  
  puVar5 = (undefined8 *)0x0;
  *param_1 = 0;
  param_1[1] = 0;
  uVar4 = 7;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar1 = param_5 + param_7;
  _Dst = param_1;
  if (uVar1 < 8) goto LAB_140101217;
  uVar4 = uVar1 | 7;
  if (uVar4 < 0x7fffffffffffffff) {
    if (uVar4 < 10) {
      uVar4 = 10;
    }
    if (0x7fffffffffffffff < uVar4 + 1) goto LAB_140101268;
    sVar3 = (uVar4 + 1) * 2;
    if (sVar3 != 0) goto LAB_1401011a8;
  }
  else {
    sVar3 = 0xfffffffffffffffe;
    uVar4 = 0x7ffffffffffffffe;
LAB_1401011a8:
    if (sVar3 < 0x1000) {
      puVar5 = (undefined8 *)FUN_140e361a4(sVar3);
    }
    else {
      if (sVar3 + 0x27 <= sVar3) {
LAB_140101268:
                    // WARNING: Subroutine does not return
        FUN_1400eab20();
      }
      lVar2 = FUN_140e361a4(sVar3 + 0x27);
      if (lVar2 == 0) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      puVar5 = (undefined8 *)(lVar2 + 0x27U & 0xffffffffffffffe0);
      puVar5[-1] = lVar2;
    }
  }
  *param_1 = puVar5;
  _Dst = puVar5;
LAB_140101217:
  param_1[3] = uVar4;
  param_1[2] = uVar1;
  memcpy(_Dst,param_4,param_5 * 2);
  memcpy((void *)(param_5 * 2 + (longlong)_Dst),param_6,param_7 * 2);
  *(undefined2 *)((longlong)_Dst + uVar1 * 2) = 0;
  return param_1;
}


/* [VA: 0x140101280 | MOBILeditForensic.exe.c:90588] */
longlong * FUN_140101280(longlong *param_1,longlong *param_2)

{
  void *pvVar1;
  longlong lVar2;
  void *pvVar3;
  
  if (param_1 != param_2) {
    if (7 < (ulonglong)param_1[3]) {
      pvVar1 = (void *)*param_1;
      pvVar3 = pvVar1;
      if ((0xfff < param_1[3] * 2 + 2U) &&
         (pvVar3 = *(void **)((longlong)pvVar1 + -8),
         0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar3)))) {
                    // WARNING: Subroutine does not return
        _invalid_parameter_noinfo_noreturn();
      }
      thunk_FUN_140e3676c(pvVar3);
    }
    param_1[3] = 7;
    param_1[2] = 0;
    *(undefined2 *)param_1 = 0;
    lVar2 = param_2[1];
    *param_1 = *param_2;
    param_1[1] = lVar2;
    lVar2 = param_2[3];
    param_1[2] = param_2[2];
    param_1[3] = lVar2;
    param_2[2] = 0;
    param_2[3] = 7;
    *(undefined2 *)param_2 = 0;
  }
  return param_1;
}


/* [VA: 0x140101320 | MOBILeditForensic.exe.c:90625] */
undefined8 * FUN_140101320(undefined8 *param_1,void *param_2)

{
  ulonglong uVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  uVar1 = 0xffffffffffffffff;
  do {
    uVar1 = uVar1 + 1;
  } while (*(short *)((longlong)param_2 + uVar1 * 2) != 0);
  FUN_1400e7d70(param_1,param_2,uVar1);
  return param_1;
}


/* [VA: 0x1401013a0 | MOBILeditForensic.exe.c:90644] */
undefined8 * FUN_1401013a0(undefined8 *param_1,uint param_2)

{
  param_1[1] = 0;
  *param_1 = protocol::CProtocol::vftable;
  FUN_1400f49f0((longlong)(param_1 + 2));
  if ((param_2 & 1) != 0) {
    thunk_FUN_140e3676c(param_1);
  }
  return param_1;
}


/* [VA: 0x140101410 | MOBILeditForensic.exe.c:90658] */
ulonglong FUN_140101410(longlong param_1,LPVOID param_2,ulonglong param_3,byte param_4)

{
  void *pvVar1;
  undefined4 uVar2;
  undefined4 extraout_var;
  longlong lVar3;
  undefined8 *puVar4;
  QTextStream *this;
  longlong *plVar5;
  ulonglong uVar6;
  undefined4 extraout_var_00;
  void *pvVar7;
  ulonglong uVar8;
  undefined8 *local_res8;
  longlong local_58;
  undefined1 local_50;
  undefined7 uStack_4f;
  undefined8 local_40;
  ulonglong local_38;
  
  uVar2 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),param_2,param_3);
  uVar6 = CONCAT44(extraout_var,uVar2);
  uVar8 = uVar6;
  if ((param_4 & 1) != 0) {
    while (uVar6 = 0, uVar8 != 0) {
      if ((param_4 & 4) == 0) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_res8,5,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\HdlcSerialProtocol.cpp"
                               ,0x14);
        this = QTextStream::operator<<((QTextStream *)*puVar4,"Packed encoded read:\n");
        plVar5 = FUN_14036e150((longlong *)&local_50,(longlong)param_2,uVar8);
        if (0xf < (ulonglong)plVar5[3]) {
          plVar5 = (longlong *)*plVar5;
        }
        QTextStream::operator<<(this,(char *)plVar5);
        if (0xf < local_38) {
          pvVar1 = (void *)CONCAT71(uStack_4f,local_50);
          pvVar7 = pvVar1;
          if ((0xfff < local_38 + 1) &&
             (pvVar7 = *(void **)((longlong)pvVar1 + -8),
             0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar7)))) {
                    // WARNING: Subroutine does not return
            _invalid_parameter_noinfo_noreturn();
          }
          thunk_FUN_140e3676c(pvVar7);
        }
        local_40 = 0;
        local_38 = 0xf;
        local_50 = 0;
        if (local_res8 != (undefined8 *)0x0) {
          (**(code **)*local_res8)(local_res8,1);
        }
      }
      uVar6 = FUN_140101af0((longlong)param_2,uVar8,param_2);
      if (uVar6 == 0xffffffffffffffff) {
        return 0;
      }
      if (param_3 < uVar6) {
        lVar3 = FUN_1400e1f80();
        puVar4 = FUN_140565240(lVar3,&local_res8,2,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\HdlcSerialProtocol.cpp"
                               ,0x1d);
        QTextStream::operator<<
                  ((QTextStream *)*puVar4,
                   "HDLC decoded response is larger than provided read buffer");
        if (local_res8 == (undefined8 *)0x0) {
          return 0;
        }
        (**(code **)*local_res8)(local_res8,1);
        return 0;
      }
      if (uVar6 != 0) {
        return uVar6;
      }
      local_58 = 10;
      FUN_1400f2f50(&local_58);
      uVar2 = FUN_140100aa0((undefined8 *)**(undefined8 **)(param_1 + 8),param_2,param_3);
      uVar8 = CONCAT44(extraout_var_00,uVar2);
    }
  }
  return uVar6;
}


/* [VA: 0x140101600 | MOBILeditForensic.exe.c:90745] */
bool FUN_140101600(longlong param_1,byte *param_2,ulonglong param_3,byte param_4)

{
  void *pvVar1;
  longlong lVar2;
  undefined8 *puVar3;
  QTextStream *this;
  longlong *plVar4;
  ulonglong uVar5;
  void *pvVar6;
  undefined8 *local_38;
  undefined1 local_30;
  undefined7 uStack_2f;
  undefined8 local_20;
  ulonglong uStack_18;
  
  if ((param_4 & 2) == 0) {
    puVar3 = *(undefined8 **)(param_1 + 8);
  }
  else {
    param_3 = FUN_1401019e0(param_2,param_3,&DAT_143676aa0);
    if (param_3 == 0) {
      return false;
    }
    if ((param_4 & 4) == 0) {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_38,5,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\HdlcSerialProtocol.cpp"
                             ,0x35);
      this = QTextStream::operator<<((QTextStream *)*puVar3,"Packed encoded write:\n");
      plVar4 = FUN_14036e150((longlong *)&local_30,0x143676aa0,param_3);
      if (0xf < (ulonglong)plVar4[3]) {
        plVar4 = (longlong *)*plVar4;
      }
      QTextStream::operator<<(this,(char *)plVar4);
      if (0xf < uStack_18) {
        pvVar1 = (void *)CONCAT71(uStack_2f,local_30);
        pvVar6 = pvVar1;
        if ((0xfff < uStack_18 + 1) &&
           (pvVar6 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar6)))) {
                    // WARNING: Subroutine does not return
          _invalid_parameter_noinfo_noreturn();
        }
        thunk_FUN_140e3676c(pvVar6);
      }
      local_20 = 0;
      uStack_18 = 0xf;
      local_30 = 0;
      if (local_38 != (undefined8 *)0x0) {
        (**(code **)*local_38)(local_38,1);
      }
    }
    puVar3 = *(undefined8 **)(param_1 + 8);
    param_2 = &DAT_143676aa0;
  }
  uVar5 = FUN_140100c90((undefined8 *)*puVar3,param_2,param_3);
  return uVar5 == param_3;
}


/* [VA: 0x1401017a0 | MOBILeditForensic.exe.c:90807] */
ulonglong * FUN_1401017a0(ulonglong *param_1,byte *param_2,longlong param_3)

{
  void *_Dst;
  ulonglong uVar1;
  
  uVar1 = param_3 * 2 + 4;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (uVar1 != 0) {
    if (0x7fffffffffffffff < uVar1) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    FUN_1400e35d0(param_1,uVar1);
    _Dst = (void *)*param_1;
    memset(_Dst,0,uVar1);
    param_1[1] = (longlong)_Dst + uVar1;
  }
  uVar1 = FUN_1401019e0(param_2,param_3,(undefined1 *)*param_1);
  FUN_1400ed6c0((longlong *)param_1,uVar1);
  return param_1;
}


/* [VA: 0x140101850 | MOBILeditForensic.exe.c:90834] */
ulonglong * FUN_140101850(ulonglong *param_1,longlong param_2,ulonglong param_3)

{
  void *_Dst;
  ulonglong uVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_3 != 0) {
    if (0x7fffffffffffffff < param_3) {
                    // WARNING: Subroutine does not return
      FUN_1400e35b0();
    }
    FUN_1400e35d0(param_1,param_3);
    _Dst = (void *)*param_1;
    memset(_Dst,0,param_3);
    param_1[1] = (longlong)_Dst + param_3;
  }
  uVar1 = FUN_140101af0(param_2,param_3,(byte *)*param_1);
  if (uVar1 != 0xffffffffffffffff) {
    FUN_1400ed6c0((longlong *)param_1,uVar1);
  }
  return param_1;
}


/* [VA: 0x140101900 | MOBILeditForensic.exe.c:90862] */
undefined8 * FUN_140101900(undefined8 *param_1,byte *param_2,longlong param_3)

{
  longlong lVar1;
  undefined *puVar2;
  
  puVar2 = &DAT_143676aa0;
  lVar1 = FUN_1401019e0(param_2,param_3,&DAT_143676aa0);
  param_1[1] = lVar1;
  *param_1 = puVar2;
  return param_1;
}


/* [VA: 0x140101940 | MOBILeditForensic.exe.c:90877] */
undefined8 * FUN_140101940(undefined8 *param_1,longlong param_2,ulonglong param_3)

{
  ulonglong uVar1;
  
  uVar1 = FUN_140101af0(param_2,param_3,&DAT_143676aa0);
  param_1[1] = uVar1;
  *param_1 = &DAT_143676aa0;
  return param_1;
}


/* [VA: 0x1401019e0 | MOBILeditForensic.exe.c:90890] */
longlong FUN_1401019e0(byte *param_1,longlong param_2,undefined1 *param_3)

{
  byte bVar1;
  char cVar2;
  longlong lVar3;
  ushort uVar4;
  
  if (param_2 == 0) {
    return 0;
  }
  *param_3 = 0x7e;
  uVar4 = 0xffff;
  lVar3 = 1;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    bVar1 = *param_1;
    uVar4 = uVar4 >> 8 ^ *(ushort *)(&DAT_143021ce0 + (ulonglong)(byte)(bVar1 ^ (byte)uVar4) * 2);
    if ((byte)(bVar1 + 0x83) < 2) {
      param_3[lVar3] = 0x7d;
      lVar3 = lVar3 + 1;
      param_3[lVar3] = (*param_1 != 0x7d) + ']';
    }
    else {
      param_3[lVar3] = bVar1;
    }
    lVar3 = lVar3 + 1;
    param_1 = param_1 + 1;
  }
  cVar2 = (char)~uVar4;
  if ((byte)(cVar2 + 0x83U) < 2) {
    param_3[lVar3] = 0x7d;
    lVar3 = lVar3 + 1;
    param_3[lVar3] = (cVar2 != '}') + ']';
  }
  else {
    param_3[lVar3] = cVar2;
  }
  cVar2 = (char)((ushort)~uVar4 >> 8);
  if (1 < (byte)(cVar2 + 0x83U)) {
    param_3[lVar3 + 1] = cVar2;
    param_3[lVar3 + 2] = 0x7e;
    return lVar3 + 3;
  }
  param_3[lVar3 + 1] = 0x7d;
  param_3[lVar3 + 2] = (cVar2 != '}') + ']';
  param_3[lVar3 + 3] = 0x7e;
  return lVar3 + 4;
}


/* [VA: 0x140101af0 | MOBILeditForensic.exe.c:90941] */
ulonglong FUN_140101af0(longlong param_1,ulonglong param_2,byte *param_3)

{
  ushort uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  QTextStream *pQVar6;
  byte bVar7;
  ushort uVar8;
  char cVar10;
  byte *pbVar11;
  undefined8 *local_res10;
  ulonglong uVar9;
  
  if (param_2 == 0) {
LAB_140101bde:
    uVar5 = 0;
  }
  else {
    if (param_2 < 0x808) {
      uVar4 = 0;
      uVar9 = 0xffff;
      uVar8 = 0xffff;
      cVar10 = '\x02';
      uVar5 = uVar4;
      pbVar11 = param_3;
      if (param_2 != 0) {
        do {
          uVar8 = (ushort)uVar9;
          bVar7 = *(byte *)(uVar4 + param_1);
          if (bVar7 == 0x7e) {
            if (uVar4 != 0) break;
          }
          else {
            if (bVar7 == 0x7d) {
              uVar4 = uVar4 + 1;
              if (param_2 <= uVar4) {
                lVar2 = FUN_1400e1f80();
                puVar3 = FUN_140565240(lVar2,&local_res10,2,
                                       "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\HdlcEncoder.cpp"
                                       ,0xa4);
                QTextStream::operator<<((QTextStream *)*puVar3,"Invalid encoded data.");
                goto LAB_140101cbd;
              }
              bVar7 = *(byte *)(uVar4 + param_1) ^ 0x20;
            }
            param_3[uVar5] = bVar7;
            if (cVar10 == '\0') {
              uVar9 = (ulonglong)
                      (ushort)(uVar8 >> 8 ^
                              *(ushort *)(&DAT_143021ce0 + ((*pbVar11 ^ uVar9) & 0xff) * 2));
              pbVar11 = pbVar11 + 1;
            }
            else {
              cVar10 = cVar10 + -1;
            }
            uVar5 = uVar5 + 1;
          }
          uVar8 = (ushort)uVar9;
          uVar4 = uVar4 + 1;
        } while (uVar4 < param_2);
      }
      if (uVar5 == 0) {
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_res10,4,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\HdlcEncoder.cpp"
                               ,0xb7);
        QTextStream::operator<<((QTextStream *)*puVar3,"Empty response accepted.");
        if (local_res10 != (undefined8 *)0x0) {
          (**(code **)*local_res10)(local_res10,1);
        }
        goto LAB_140101bde;
      }
      if (1 < uVar5) {
        uVar1 = *(ushort *)(param_3 + (uVar5 - 2));
        if ((ushort)~uVar8 == uVar1) {
          return uVar5 - 2;
        }
        lVar2 = FUN_1400e1f80();
        puVar3 = FUN_140565240(lVar2,&local_res10,3,
                               "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\HdlcEncoder.cpp"
                               ,0xc2);
        pQVar6 = QTextStream::operator<<((QTextStream *)*puVar3,"Invalid Response CRC Expected: ");
        pQVar6 = QTextStream::operator<<(pQVar6,~uVar8);
        pQVar6 = QTextStream::operator<<(pQVar6," - Received: ");
        QTextStream::operator<<(pQVar6,uVar1);
        if (local_res10 == (undefined8 *)0x0) {
          return uVar5;
        }
        (**(code **)*local_res10)(local_res10,1);
        return uVar5;
      }
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\HdlcEncoder.cpp"
                             ,0xbc);
      QTextStream::operator<<((QTextStream *)*puVar3,"Invalid encoded data.");
    }
    else {
      lVar2 = FUN_1400e1f80();
      puVar3 = FUN_140565240(lVar2,&local_res10,2,
                             "c:\\Build\\Temporary\\ExpressRelease2601\\qme\\src\\edl_dump\\HdlcEncoder.cpp"
                             ,0x8e);
      QTextStream::operator<<((QTextStream *)*puVar3,"Data size too big to decode.");
    }
LAB_140101cbd:
    if (local_res10 != (undefined8 *)0x0) {
      (**(code **)*local_res10)(local_res10,1);
    }
    uVar5 = 0xffffffffffffffff;
  }
  return uVar5;
}


