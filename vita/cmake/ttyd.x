/* Script for -z combreloc */
/* Copyright (C) 2014-2026 Free Software Foundation, Inc.
   Copying and distribution of this script, with or without modification,
   are permitted in any medium without royalty provided the copyright
   notice and this notice are preserved.  */
OUTPUT_FORMAT("elf32-littlearm", "elf32-bigarm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(_start)
SEARCH_DIR("=//arm-vita-eabi/lib"); SEARCH_DIR("=/usr/local/lib"); SEARCH_DIR("=/lib"); SEARCH_DIR("=/usr/lib");
SECTIONS
{
  /* Read-only sections, merged into text segment: */
  PROVIDE (__executable_start = SEGMENT_START("text-segment", 0x81000000));
  . = SEGMENT_START("text-segment", 0x81000000);
  /* Place the build-id as close to the ELF headers as possible.  This
     maximises the chance the build-id will be present in core files,
     which GDB can then use to locate the associated debuginfo file.  */
  .note.gnu.build-id  : { *(.note.gnu.build-id) }
  .interp         : { *(.interp) }
  .hash           : { *(.hash) }
  .gnu.hash       : { *(.gnu.hash) }
  .dynsym         : { *(.dynsym) }
  .dynstr         : { *(.dynstr) }
  .gnu.version    : { *(.gnu.version) }
  .gnu.version_d  : { *(.gnu.version_d) }
  .gnu.version_r  : { *(.gnu.version_r) }
  .rel.dyn        :
    {
      *(.rel.init)
      *(.rel.text .rel.text.* .rel.gnu.linkonce.t.*)
      *(.rel.fini)
      *(.rel.rodata .rel.rodata.* .rel.gnu.linkonce.r.*)
      *(.rel.data.rel.ro .rel.data.rel.ro.* .rel.gnu.linkonce.d.rel.ro.*)
      *(.rel.data .rel.data.* .rel.gnu.linkonce.d.*)
      *(.rel.tdata .rel.tdata.* .rel.gnu.linkonce.td.*)
      *(.rel.tbss .rel.tbss.* .rel.gnu.linkonce.tb.*)
      *(.rel.ctors)
      *(.rel.dtors)
      *(.rel.got)
      *(.rel.bss .rel.bss.* .rel.gnu.linkonce.b.*)
      PROVIDE_HIDDEN (__rel_iplt_start = .);
      *(.rel.iplt)
      PROVIDE_HIDDEN (__rel_iplt_end = .);
    }
  .rela.dyn       :
    {
      *(.rela.init)
      *(.rela.text .rela.text.* .rela.gnu.linkonce.t.*)
      *(.rela.fini)
      *(.rela.rodata .rela.rodata.* .rela.gnu.linkonce.r.*)
      *(.rela.data .rela.data.* .rela.gnu.linkonce.d.*)
      *(.rela.tdata .rela.tdata.* .rela.gnu.linkonce.td.*)
      *(.rela.tbss .rela.tbss.* .rela.gnu.linkonce.tb.*)
      *(.rela.ctors)
      *(.rela.dtors)
      *(.rela.got)
      *(.rela.bss .rela.bss.* .rela.gnu.linkonce.b.*)
      PROVIDE_HIDDEN (__rela_iplt_start = .);
      *(.rela.iplt)
      PROVIDE_HIDDEN (__rela_iplt_end = .);
    }
  .rel.plt        :
    {
      *(.rel.plt)
    }
  .rela.plt       :
    {
      *(.rela.plt)
    }
  /* Start of the executable code region.  */
  .init           :
  {
    KEEP (*(SORT_NONE(.init)))
  }
  .plt            : { *(.plt) }
  .iplt           : { *(.iplt) }
  .gnu.sgstubs    : { *(.gnu.sgstubs*) }
  .text           :
  {
    *(.text.unlikely .text.*_unlikely .text.unlikely.*)
    *(.text.exit .text.exit.*)
    *(.text.startup .text.startup.*)
    *(.text.hot .text.hot.*)
    /* ttyd-vita: the functions that run every few frames (counted on a PC in nine rooms and a battle), side by side: they
       were spread over 22 MB of code, and the processor holds 32 KB of it at hand */
    *(.text.ballsInReach .text.flush .text.fetchNull .text.C_MTXConcat)
    *(.text.triNext .text.portHeadlessArena .text.compareSyms .text._sort)
    *(.text.pageOf .text.slotOf .text.known .text.bitGet)
    *(.text.mapReCalcMatrix .text.portGXArrayInfo .text.mapGetWork .text.camGetPtr)
    *(.text.C_VECDotProduct .text.camGetCurPtr .text.portGXSetArraySized .text.arenaSize)
    *(.text.arenaBase .text.portWidescreenEdgeScale .text.C_VECSubtract .text.portLean)
    *(.text.portRemakeMapsOn .text.boxSetCurrentMtx .text.boxLoadPosMtxImm .text.marioGetPtr)
    *(.text.__OSs8tof32 .text.C_MTXMultVec .text.walkNext .text.compare)
    *(.text.portFlip3dMapAlpha .text.dispProc .text.boxSetVtxDesc .text.boxSetVtxAttrFmt)
    *(.text.triFirst .text.portDecodeCheck .text.portGXSetTexCoordGen2 .text.portGXSetBlendMode)
    *(.text.C_MTXCopy .text.partOutOfView .text.portTplIsLive .text.texLookup)
    *(.text.decodeField .text.trisOf .text.TEXGet .text.tempfunc)
    *(.text.C_MTXTrans .text.putNativeInt .text.chkfilterVec .text.crVecSub)
    *(.text.animTooDeep .text.be32 .text.portFunHeadScale .text.portFunCoolMark)
    *(.text.portJointBend .text.renderProc .text.portLuigiGroupScale .text.dispEntry)
    *(.text.BattleAudienceBaseGetPtr .text.boxSetArray .text.portGXLoadPosMtxImmAt .text.pushGXModelMtx_TransformNode__)
    *(.text.fstName .text.partyGetPtr .text.inRange .text.mapSetMaterialLastStageBlend)
    *(.text.portV3f .text.ppc_flush_denormal .text.boxClearVtxDesc .text.portDecodeRead8)
    *(.text.mapOnce .text.portRemakeDeferredCharLight .text.send .text.portGxMesh)
    *(.text.mapSetTextureMatrix .text.portFlip3dFog .text._mapDispMapObj .text.mapSetPolygonVtxDescOnce)
    *(.text.callPackedLists .text.markDone .text.C_MTX44MultVec .text.C_MTXInvXpose)
    *(.text.portBE32 .text.salPcPtrHandle .text.mapSetObjFog .text.inlineCount)
    *(.text.mapObjIsTranslucent .text.crVecDot .text.ttyd___kernel_cos .text.rpCurData)
    *(.text.portSleepArmed .text.animSetMaterial_Texture .text.animFansNative .text.portPm64ShapeTexOn)
    *(.text.animMaterialSame .text.C_MTXScale .text.ttyd_sin .text.animTexKeptSame)
    *(.text.isDone .text.ttyd_cos .text.animSetCullMode .text.portAnimMaskOn)
    *(.text.ttyd___kernel_sin .text.portEmblemFlipCenter .text.animTexObjKeep .text.animTexStatsTick)
    *(.text.portAnimRoot .text.PSVECSquareMag .text.BattleAudienceGetPtr .text.portDecodeRead32)
    *(.text.mapDispMapObj .text.C_MTXRotTrig .text.angleABf .text.checkTriVec_xz)
    *(.text.seqGetSeq .text.marioGetPartyId .text.portPartyIdOverride .text.mutexUnlock)
    *(.text.mutexLock .text.ensureMutex .text.crVecCross .text.reviseAngle)
    *(.text.portGXBboxProjection .text.ttyd___ieee754_rem_pio2 .text.applyUpdates .text.sal_update_hostplayinfo)
    *(.text.adsrHandle .text.cmpSlot .text.ttyd_atan2 .text.ttyd___ieee754_atan2)
    *(.text.animSinCos .text.mapCornerSeen .text.hitGetAttr .text.rd16)
    *(.text.portBadgeComboIconSlot .text.portNostalgicIconBin .text.portPm64IconBinId .text.portPm64FoodIcon)
    *(.text.portStarFinderIconBin .text.portRandoPoolIconItem .text.portGoldBumpIconBin .text.portSsThingIconBin)
    *(.text.portPm64SpiritIconBin .text.portIconOwnFaceGame .text.portRemakeIconPickBin .text.portIconBinIdPc)
    *(.text.HandleJobQueue .text.dispGetCurWork .text.memoHash .text.animOutTangent)
    *(.text.apmMul .text.sw16 .text.C_VECAdd .text.GetInputValue)
    *(.text.portRemakeModelsOn .text.BattleAudience_GetExist .text.camGetRy .text.animPoseGetAnimPosePtr)
    *(.text.portBoxProjection .text.evtGetWork .text.smartTexObj .text.C_VECScale)
    *(.text.mapGetActiveGroup .text.hwIRQLeaveCritical .text.hwIRQEnterCritical .text.ballsReady)
    *(.text.hitCheckVecFilter .text.C_MTXRotRad .text.portAnimPoseBad .text.GET_DEMO_PAD_STATUS)
    *(.text.C_VECCrossProduct .text.C_VECNormalize .text.rd32 .text.salCheckVolErrorAndResetDelta)
    *(.text.pouchGetPtr .text.moveView .text.moveSheetForget .text._filter)
    *(.text.GXLoadTexObjPreLoaded .text.TEXGetGXTexObjFromPalette .text.animRotRad .text.gundan1000tai_seq01)
    *(.text.DoDepopFade .text.intplGetValue .text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE7_M_dataEv .text.memoPut)
    *(.text.portWordIsHostText .text.isDiscData .text.arrayInfo .text.collisionTri_simple)
    *(.text.mapSetPolygonVtxDesc .text.BattleGetUnitPtr .text.chkfilter .text.portGXIsDiscData)
    *(.text.portAnimArrayRange .text.portGXRegisterArrayRange .text.iconGX .text.portRemakeSpIconTex)
    *(.text.portIconTexOverride .text._mapDispMapGrp .text.iconGetBinData .text.iconDispGxCol)
    *(.text.portSplitScreenShown .text.sw32 .text.resolve2 .text.salPcPtrResolve)
    *(.text.isEmblem .text.portHudSplitPlace .text.portHudSplitPlaceOf .text.statusShift)
    *(.text.portRemakeDrawAsEnemy .text.portRemakeDrawAsThrown .text.mapHermiteCh .text.portGXBboxViewport)
    *(.text.elemCount .text.hwGetTimeOffset .text.marioHitCheckVecInl .text.portWideHudDx)
    *(.text.evtGetValue .text.portBE16 .text.C_MTXIdentity .text.memcpy_as4)
    *(.text.priceOf .text.fsort .text._ZN12_GLOBAL__N_16taggedEi .text.hwEnableIrq)
    *(.text.hwDisableIrq .text.bitSet .text.portGXBboxScissor .text.portBusBalanceRun)
    *(.text.hwSetTimeOffset .text.portBusBalanceOn .text.portPaperShadowPass .text.portGXSetProjectionAt)
    *(.text.mapFlgOn .text.portBEF32 .text.memoGet .text.shadowDrawVolume)
    *(.text.lightCheckCharaLight .text._ZN12_GLOBAL__N_18labIndexEPKc .text.portLabStashed .text._ZL7pixlLabPKc)
    *(.text.portLabOn .text._ZN12_GLOBAL__N_116envLabsGraduatedEPKc .text.ppc_rsqrte .text.frsqrte)
    *(.text.ttyd_sinf .text.ttyd_cosf .text.ensure .text.chkFilterAttr2)
    *(.text.portSpmLinked .text._ZL11pixlsSwitchv .text.portSpmPixlPartyOn .text.animPoseGetAnimBaseDataPtr)
    *(.text.synthHandle .text.macHandle .text.hwFrameDone .text.seqHandle)
    *(.text.HandleVoices .text.portVolumeGain .text.vidGetInternalId .text.portSpmPixlOnHost)
    *(.text.pixlDef .text.hostOutField .text.pixlOut .text.cylinder)
    *(.text.get_vidlist .text.modelDraw .text.portRemakeModelDraw .text.portRemakeModelDrawAudited)
    *(.text.portRemakeDeferredCharBegin .text.animAudit .text.animPoseDrawMtx .text.pixlMarioAttr)
    *(.text.portPm64MarioAttr .text.C_MTXLookAt .text.SortVoices .text.portMapLoadU16)
    *(.text.marioChkBeroInl .text.BattleAudience_GetPPAudienceNum_Sub .text.DCFlushRangeNoSync .text.DCStoreRangeNoSync)
    *(.text.mapSetMaterialTev .text.portBatteryUndrawn .text.decodeInto .text.mapSetMaterialLight)
    *(.text.lightGetCharaAmbient .text.mapSetMaterialFog .text.DCFlushRange .text.portLuigiDrawMtx)
    *(.text.portFunDeclare .text.portFunOn .text.portGXSetViewportJ .text.portApEvtCommand)
    *(.text.portTraceCmd .text.portCoopNpcTargetBegin .text.portStateSyncNpcTargetBegin .text.portStateSyncNpcTargetEnd)
    *(.text.portCoopNpcTargetEnd .text.portRemakeZoomCamera .text.sysDummyDraw .text.portWidescreenCamera)
    *(.text.mirrored .text.imgCapture .text.dispDraw .text.C_MTXTransApply)
    *(.text.ttyd_sincosf .text.portGXSetProjectionv .text.find .text.msg_compare)
    *(.text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE11_M_is_localEv .text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE13_M_local_dataEv .text._ZNSt19__ptr_traits_ptr_toIPKcS0_Lb0EE10pointer_toERS0_ .text.portMapLoadF32)
    *(.text.fast .text.processPbNull .text.cover .text.hitDequant)
    *(.text.portMapLoadS16 .text.portFlip3dPoseYaw .text.mtx_setup .text.npcDisp)
    *(.text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE4sizeEv .text.portInterpInBetween .text.sndFXCheck .text.PSVECNormalize)
    *(.text.shadowSetMat .text.portSettingsFind .text.workPush .text.portV3s)
    *(.text.HSV2RGB .text.fontHue .text.ttyd_atan .text.putPtr)
    *(.text.readPtr .text.HandleReverb .text.salPcMono .text.portSplitScreenActive)
    *(.text.portSplitScreenAmount .text.portSplitScreenShift .text.vivianGetStatus__body .text.vivianGetStatus)
    *(.text.tempfunc2 .text.declare .text.mapObjGetPosSub .text.portPutBE32)
    *(.text.isRelocated .text.inpSetMidiCtrl .text.shadowSetupPolygon .text.portOtherHpOnly)
    *(.text._ZNSt11char_traitsIcE6assignERcRKc .text.synthAddJob .text.deltaOk .text.portViewMirrored)
    *(.text.hwIsActive .text.UpdateTimeMIDICtrl .text.gundan1000tai_seq00 .text.portFlip3dFogColor)
    *(.text.check_float .text.OSGetTime .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE9_M_lengthEm .text.shadowDisp)
    *(.text.portOtherHpFpOnly .text.npcMoveG .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE7_S_copyEPcPKcm .text.PSVECSquareDistance)
    *(.text.pushGXModelMtx_JointNode__ .text.revise360 .text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE8capacityEv .text.nameAt)
    *(.text.mapDispMapGrp .text.PSVECDistance .text.portV1x16 .text.CalcBus)
    *(.text.hwSetVolume .text.salCalcVolume .text.CalcBusDPL2 .text.finiteScreen)
    *(.text.nanBad .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE13_M_set_lengthEm .text.iconNumberDispGx .text.numDisp)
    *(.text.BattleAudienceItemGetPtr .text._animClampAngle .text._animCamAngle .text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE16_M_get_allocatorEv)
    *(.text.OSInitFastCast .text.portPeachHairPose .text.animPoseMain .text.yoshiGetStatus)
    *(.text._ZNSt16allocator_traitsISaIcEE8max_sizeERKS0_ .text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE8max_sizeEv .text.npcCheckHitMarioSide .text.get32)
    *(.text.mapMainFindTbl_ .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE16_M_get_allocatorEv .text.BtlUnit_GetStatus .text.hitGetName)
    *(.text.ttyd_rand .text.irand .text._animPoseDrawMtx .text.animMaterialNewPose)
    *(.text.mapTestXLU .text.portFunPoseMtx .text.portFunCoolDraw .text.addSlot)
    *(.text._ZNSt11char_traitsIcE4copyEPcPKcm .text.shadowSetMatZero .text.portPaperShadowSkip .text.shadowSetTev)
    *(.text.portRemakeCharShadow .text.marioStGetSystemLevel__body .text.marioStGetSystemLevel .text.GXPreLoadEntireTexture)
    *(.text.GXInitTexPreLoadRegion .text.npcHitCheckSide .text.npcMoveSide .text.portFieldRate)
    *(.text.hwSetPriority .text.BtlUnit_CheckStatus .text.relocPtr .text.partyNrmTo)
    *(.text.portExtGlyph .text.portTildeGlyph .text.ZeroOffsetHandler .text.evt_user_func)
    *(.text.partyNrmSet .text.hwSetFilter .text.inpGetFilterSwitch .text.inpGetReverb)
    *(.text.inpGetPreAuxB .text.inpGetPreAuxA .text.inpGetPanning .text.inpGetVolume)
    *(.text.inpGetPostAuxB .text.swByteGet .text.check_float_word .text.portSplitScreenSees)
    *(.text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE6lengthEv .text.indexRunOk .text.gameNpc .text.SoundEfxGetVoiceID)
    *(.text.shadowEntry .text._ZNKSt15__new_allocatorIcE11_M_max_sizeEv .text.portMarioLeads .text.portStateSyncCoopGuest)
    *(.text.coopGuestRole .text.evtGetPtrID .text.marioHitNrmAnglePtr .text.sigMix)
    *(.text.fontHueX .text.marioShipChanging .text.reserveArray .text._animClampAngle2)
    *(.text.dispCalcZ .text.portGameplusDeclare .text.portGameplus .text.portBadgeEquippedGrants)
    *(.text.pouchEquipCheckBadge .text._ZNSt15__new_allocatorIcE8allocateEmPKv .text._ZNSt16allocator_traitsISaIcEE8allocateERS0_m .text._ZNSaIcE8allocateEm)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE9_M_createERmm .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE11_S_allocateERS3_m .text.effGetTexObjN64 .text.sndFXCtrl)
    *(.text.synthFXSetCtrl .text.mapGetMapObj .text.settingOn .text.VIGetRetraceCount)
    *(.text.several .text.game .text.held .text.portTroublesMoreOn)
    *(.text.portTroubleEvtBegin .text.evtmgrCmd .text.portStateSyncBattleEvtEnd .text.portApEvtBegin)
    *(.text.portApEvtEnd .text.portStateSyncBattleEvtBegin .text.portTroubleEvtEnd .text.roomFocus)
    *(.text.portTildeTexel .text.fieldCount .text.iconGetWork .text.readIndex)
    *(.text.envLink .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE9_M_appendEPKcm .text.portSplitScreenSeesBox .text.walkNode)
    *(.text.portConsoleAccurate .text.heldInit .text.portPm64Linked .text.partyHitCheckInl)
    *(.text.sinfd .text.animPoseSetMaterialFlagOff .text.evtGetFloat .text.portMapLoadVec)
    *(.text.portPlatformReadPad .text.applyPress .text.padGetRumbleStatus .text.DEMOPadCopy)
    *(.text.portInputUnplugged .text.cylinderShadowDraw .text.shadowCharShadowDisp_Texture .text.shadowCharShadowDisp_Polygon)
    *(.text.portDecodeArenaAlloc .text.keyGetButtonTrg .text.portStateSyncOn .text.inpGetMidiCtrl)
    *(.text.ttyd___kernel_tan .text.ttyd_tan .text.marioGetParty .text.portLuigiNpcUpdate)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE7_M_dataEPc .text.portNpcTalkExtra .text.C_MTXPerspective .text.waitNpc)
    *(.text.portDrawFramesPose .text.npcLuigiPoseFlip .text.npcFlipPoseMain .text.swGet)
    *(.text.hitCheckFilter .text.fbat_canHit .text.portMusicLogOn .text.portBrothersStandIn)
    *(.text.fontGetWidth .text.readHost .text.duckStep .text.portAudioMixUpdate)
    *(.text.dtkMix .text.salPcRunCommandList .text.portAudioMixExtra .text.portMusicMix)
    *(.text.portDTKMix .text.salBuildCommandList .text.salPcRender .text.sndAuxCallbackReverbHI)
    *(.text.ReverbHICallback .text.portSpmSfxMix .text.salCtrlDsp .text.portPm64SfxMix)
    *(.text.runQuantum .text.vsSampleUpdates .text.s3dHandle .text.salStartDsp)
    *(.text.streamCorrectLoops .text.salGetStartDelay .text.salAiGetDest .text.salHandleAuxProcessing)
    *(.text.mixFiles .text.portSoundPackMix .text.salPcQuantumTick .text.snd_handle_irq)
    *(.text.portRemakeSfxMix .text.salPcHeadlessWrite .text.streamHandle .text.nodeSize)
    *(.text.ctxAlloc .text.portBrothersOn .text.mixChunk .text.portRemakeReverbProcess)
    *(.text.portRemakeLimit .text.portMusicDuckGain .text.portStateSyncSharedBattle .text.iconNameToPtr)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE10_M_disposeEv .text.marioAnimeId .text.marioBgmodeChk .text.lightNameToPtr)
    *(.text.portRemakeLookHeld .text.portHostReadableBytes .text.DVDGetDriveStatus .text.evtSetValue)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE11_M_capacityEm .text.C_VECSquareDistance .text.C_VECDistance .text.OSGetTick)
    *(.text.portOpenOn .text.shadowRestoreView .text.shadowBegin .text.toMovedir)
    *(.text.portLuigiPartnersSetting .text.portLuigiFriendsFit .text.fxOn .text.mapFlgOff)
    *(.text.readWidth .text.mobjHitObjPtrToPtr .text.portRemakeShotActive .text.marioChkKey)
    *(.text.pouchGetHP .text.luigi .text.animPoseDraw .text.keyGetButtonRep)
    *(.text.portDecodeRead16 .text.mobjDisp .text.setting .text.wanted)
    *(.text.portPm64PartnersActive .text.portStateSyncLinked .text.npcCheckInterrupt__body .text.npcCheckInterrupt)
    *(.text.shadowSetCollision .text.fontPos .text._JUTFont_DrawPos .text.portFieldHostStateMasked)
    *(.text.marioHitCheck2 .text.portGXProjectAt .text.winCheck .text.marioHitCheckAttr2Inl)
    *(.text.change_float .text.evtSetFloat .text.marioGetDispDir .text.grow)
    *(.text.portMembersLent .text.gameOwnLog .text.portRemakeMapsChosen .text.keyHash)
    *(.text.portAramPtr .text.aramUploadData .text.portMusicStreamStop .text.portRemakeRoadOn)
    *(.text.portRemakeLookPart .text.qqsort .text.fontDrawCodeEdge .text.mapMainMatKeys_)
    *(.text.registerRange .text.coopOn .text.anyJoined .text.portStateSyncCoopLocalSeat)
    *(.text.portStateSyncCoopSeatTaken .text.portStateSyncCoopHost .text.OSYieldThread .text.portFlip3dFlipped)
    *(.text.mattesWanted .text.portViewFreeActive .text.FontDrawCode .text.FontDrawScale)
    *(.text.switchToMain .text.LowPrecisionHandler .text.distABf .text.portGxSettle)
    *(.text.inField .text.camEffMain .text.clampStick .text.clampTrigger)
    *(.text.portDispEffects .text.portGameClockPeek .text.offscreenGetWorkGp .text.projShadowEnd)
    *(.text.C_MTXFrustum .text.portStateSyncWatcher .text.hwSetPitch .text.sndGetPitch)
    *(.text.apply_portamento .text.inpGetDoppler .text.convert_cents .text.inpGetPitchBend)
    *(.text.pouchGetAP .text.marioSlitKeyDisable .text.marioRollKeyDisable .text.nokonoko_holdItem)
    *(.text.mario_bomhei_keychk2 .text.mario_bomhei_keychk2__body .text.nokonoko_holdItem__body .text.christineGetStatus)
    *(.text.statusGetValue .text.pouchGetStarPoint .text.pouchGetMaxAP .text.pouchGetCoin)
    *(.text.evtSearchElse .text.sal_setup_dspvol .text.extGetWork .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE13_M_local_dataEv)
    *(.text._ZNSt19__ptr_traits_ptr_toIPccLb0EE10pointer_toERc .text.angleView .text.pouchGetMaxHP .text.pouchGetMaxFP)
    *(.text.pouchGetFP .text.DEMOGetRenderModeObj .text.keyGetButton .text.clampScaled)
    *(.text._GetInputValue .text.evt_if_equal .text.animPoseGetMaterialEvtColor .text.marioFrontActionValidChk)
    *(.text.worldDataPtr .text._ZN12_GLOBAL__N_16listedEPKPKcmS1_ .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE9_M_mutateEmmPKcm .text.readFolder)
    *(.text.portRemakeMusicFolder .text.portFieldRemakeDeclare .text.InsertData .text.portRemakeRoadActive)
    *(.text.psndSFXChk .text.marioKeyOffChk .text._ZN12_GLOBAL__N_15optInEi .text._ZN12_GLOBAL__N_16ownRowEPKc)
    *(.text.portDangerLinesDraw .text.wornOn .text._ZSt4sizeIPKcLm12EEmRAT0__KT_ .text._ZNSt15__new_allocatorIcED2Ev)
    *(.text.inpSetMidiCtrl14 .text.portInputActive .text.hostIndex .text.fxcmp)
    *(.text.bgGetWork .text.animPoseGetPeraEnd .text.portPm64PartnerOn .text.evtNpcNameToPtr)
    *(.text.GetPrivateIndex .text.SetupVolume .text.SetupVolumeAndPan .text.CheckOutputMode)
    *(.text._ZStanSt12memory_orderSt23__memory_order_modifier .text.sndStreamMixParameter .text.SetHWMix .text._ZNKSt13__atomic_baseIaE4loadESt12memory_order)
    *(.text.animPoseSetLocalTimeRate .text.marioChkCtrl .text.aramGetStreamBufferAddress .text.hwFlushStream)
    *(.text.movePos .text.mapGetBlend .text.evt_set .text.SoundSSCheck)
    *(.text.N_fbatPreventMarioEventChk__body .text.N_fbatPreventMarioEventChk .text.kpaGetStageViewType .text.hitNameToPtr)
    *(.text.animPoseGetMaterialFlag .text.marioGetScreenPos .text.portMapIsDiscData .text.portMemberWornGet)
    *(.text.sfxvol .text.SoundEfxCheckCh .text.SoundEfxSetVolume .text.marioCtrlOffChk)
    *(.text.evt_while .text.C_MTXOrtho .text.portPm64SfxSlot .text.portRemakeSfxSlot)
    *(.text.portSoundPackSlot .text.synthFXSetCtrl14 .text.sndFXCtrl14 .text.mobjGetWork)
    *(.text.dangerBadgeWorn .text.mapCalcAnimMatrix .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE17_M_init_local_bufEv .text.SoundEfxSetPan)
    *(.text.SoundEfxGetVolume .text.portMemberStandIn .text.SoundEfxCheck .text.OSGetResetCode)
    *(.text.portRemakeFxHidden .text.texelBytes .text.payloadOk .text.portCaptionPan)
    *(.text.psndAngleABf .text.calc3D .text._ZNSaIcEC2ERKS_ .text._ZNSt15__new_allocatorIcEC2ERKS0_)
    *(.text.hwSetStreamLoopPS .text._sscallback .text.hwGetPos .text.portRuleTracing)
    *(.text.fbatGetPointer__body .text.fbatGetPointer .text.SoundEfxSetSrndPan .text.portRuleTrace)
    *(.text.sysMsec2Frame .text.npcNameToPtr_NoAssert__body .text.npcNameToPtr_NoAssert .text.tri2)
    *(.text.seqCheckSeq .text.portBrothersSetting .text.portPlayAs .text.portHitBallsChanged)
    *(.text.evt_wait_frm .text.partyGetHeight .text.mapSetMaterial .text.lightGetAmbient)
    *(.text.mapSetLight .text.portRemakeMusicOn .text.mapAnimFps .text.portRemakeBgSkip)
    *(.text.statusWinCheck .text.portSettingsDeclare .text.effGetTexObj .text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE15_M_check_lengthEmmPKc)
    *(.text.windowGetPointer .text.portMembersPlaceRanks .text.portStateSyncSceneShown .text.partyCountActive)
    *(.text.parseCopyTag .text.portMarioLeadParty .text._ZNKSt10unique_ptrIN7port_ap6ClientESt14default_deleteIS1_EE3getEv .text._ZNSt10_Head_baseILm0EPN7port_ap6ClientELb0EE7_M_headERKS3_)
    *(.text._ZSt3getILm0EJPN7port_ap6ClientESt14default_deleteIS1_EEERKNSt13tuple_elementIXT_ESt5tupleIJDpT0_EEE4typeERKS9_ .text._ZNKSt10unique_ptrIN7port_ap6ClientESt14default_deleteIS1_EEcvbEv .text._ZNSt11_Tuple_implILm0EJPN7port_ap6ClientESt14default_deleteIS1_EEE7_M_headERKS5_ .text._ZNKSt15__uniq_ptr_implIN7port_ap6ClientESt14default_deleteIS1_EE6_M_ptrEv)
    *(.text._ZSt12__get_helperILm0EPN7port_ap6ClientEJSt14default_deleteIS1_EEERKT0_RKSt11_Tuple_implIXT_EJS5_DpT1_EE .text.portNoticeDistScale .text.portNpcFieldWork .text.portNoticeLook)
    *(.text.N_marioChkUseParty .text.worldMirrorHeld .text.worldGuest .text.ssWorldMirrorHeld)
    *(.text.shadowEntryMode .text.mapTexObjKept .text.mapTexNameKept .text.portDrawnCount)
    *(.text.portRemakeRoadShiftXRate .text.portReplayActive .text.interludeChar .text.chosen)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE9_M_assignERKS4_ .text.marioGetPlaneStatus .text.fireAlarms .text.portThreadsRunSlice)
    *(.text.sndIsInstalled .text.DVDMgrMain .text.SoundCloseCover .text.portBrothersIsLuigi)
    *(.text.GXReadDrawSync .text.GXSetDrawSync .text.portGxDrain .text.sysGetToken)
    *(.text.portInterpOwnFramePass .text.VIFlush .text.portGxCopyNow .text.portGxFrameBegin)
    *(.text.netMsOffset .text.portARQPoll .text.ssNetMs .text.portGxFrameEnd)
    *(.text.VIWaitForRetrace .text.portDTKPump .text.paceFrame .text.portShotFrame)
    *(.text.portLogFlushFrame .text.portPlatformPoll .text.portWidescreenFrame .text.paceTest)
    *(.text._ZNSt6atomicIbE8exchangeEbSt12memory_order .text.portFastClockFrame .text.portTraceFrame .text.warpFrame)
    *(.text._ZNSt13__atomic_baseIbE8exchangeEbSt12memory_order .text.portWatchdogFrame .text.portWidescreenEnabled .text.salPcHeadlessPump)
    *(.text.portStallStage .text.portGameWaitFrame .text.sceneLimit .text.paceTestFrame)
    *(.text.waitUntil .text.nowMs .text.portTrophyGalleryUp .text.portFingerprintFrame)
    *(.text.zonesOn .text.portRemakeMusicFrame .text.portAutosaveOn .text.blocked)
    *(.text.portRemakeMusicWalkFrame .text.portRemakeLookFrame .text.eventFrame .text.portStoryTestEventFrame)
    *(.text.portAutosaveFrame .text.portCompanionFrame .text.portWarpFrame .text.portPromptAuditFrame)
    *(.text.auditOn .text.GXGetOverflowCount .text.__NoHangRetraceCallback .text.portRemakeColLink)
    *(.text.modesFrame .text.hitPreCheck .text.bero_get_BeroEXEC .text.bgMain)
    *(.text.preHook .text.winMain .text.mapMain .text.effMain)
    *(.text.portUiKitFrame .text.mapDisp .text.frameHook .text.houseShot)
    *(.text.portPartnerGrabbers .text.portRemakeFxAmbient .text.portRemakePrintsFrame .text.portRowsPublish)
    *(.text.portRemakeMapDisp .text.fadeMain .text.bedShot .text.applyScript)
    *(.text.koopsAimFrame .text.danceFrame .text.applyUnplug .text.portFlowsFrame)
    *(.text.feetLog .text.viPostCallback .text.portStoryTestFramePost .text.camMain)
    *(.text.npcMain__body .text.lightMain .text.portRemakeFxTick .text.make_pri_table)
    *(.text.L_gcResetCheck .text.animMain .text.marioMain .text.seqMain)
    *(.text.gcRumbleCheck .text.battleDisableHResetCheck .text.psndMain .text.caseMain)
    *(.text.PADRead .text.battleMain .text.cam3dMain .text.portTravelSweepPad)
    *(.text.applyScriptSteps .text.luigiSync .text.frame .text.fxRoomFlames)
    *(.text.offscreenMain .text.psndMainInt .text.portRumbleTestFrame .text.loopStop)
    *(.text.VISetNextFrameBuffer .text.itemMain .text.wantedFriendsMask .text.portApFrame)
    *(.text.portMarioLeadEnd .text._ZN12_GLOBAL__N_110movesFrameEv .text.unlock .text.portStateSyncFrameEnd)
    *(.text.statusWinMain .text.portStoryTestPad .text.throughApply .text.lock)
    *(.text.voidFill .text.portRemakeMovieFrame .text.extMain .text.portCompanionApplyPad)
    *(.text.portTrLanguage .text.portRemakePrintsHere .text.npcMain .text.nameEntMain)
    *(.text.spinFrame .text.cardMain .text.makeKey .text.portRemakeFxFrame)
    *(.text.portMarioLeadBegin .text.itemGetCheck .text.autosFrame .text.zoomOn)
    *(.text.mobjMain .text.winMgrMain .text.itemHitCheck .text.windowMain)
    *(.text.DEMOPadRead .text.mashFrame .text.portRemakeGroundFrame .text.shadowMain)
    *(.text.fxArea .text.portReplayApplyPad .text.viPostCallback__body .text.imgMain)
    *(.text.PADReset .text.evtmgrMain .text.portChaosPad .text.PADClamp)
    *(.text.countDownMain .text.iconMain .text.hitMain .text.groundMario)
    *(.text.promptFrame .text.portSoftResetCheck .text.testEnvFrame .text.memberFrame)
    *(.text.cam3dImgMain .text.marioStMain__body .text.OSGetResetButtonState .text.portMenuApplyPad)
    *(.text.marioStMain .text.portRemake3dGroundUnit .text.portWideMapDrawn .text.portMemberFrame)
    *(.text.portMemberMendFrame .text.portRemakeGrassFrame .text.portInputApply .text.nowFrame)
    *(.text.envMain .text.itemGrabCheck .text.portFieldClickWalkPad .text.portCoinStep)
    *(.text.portRemake3dFrame .text.valueUpdate .text.portFieldRemakeFrame .text.portStickCalPad)
    *(.text.strayHostFrame .text.portGXCopyDisp .text.feetOn .text.groundOn)
    *(.text.portGxParallel .text.shadowCharShadowDisp_Projection .text.marioStDisp .text.envDisp_FF)
    *(.text.editorBegin .text.portInterpSceneDrawn .text.offscreenDisp .text.marioStDisp__body)
    *(.text.portCoopViewBar .text.portWidescreenCameraDone .text.dispReInit .text.viewBegin)
    *(.text.portRemakeStatusDisp .text.spectateBegin .text.envCapture .text.viewPlayer)
    *(.text.DEMOBeforeRender .text.portViewEnd .text.portBatterySkipDraw .text.envDisp2)
    *(.text.DEMOSwapBuffers .text.envCapture2 .text.portPaperShadowTurn .text.camLetterBoxDraw)
    *(.text.shadowCharShadowDisp_Collision .text.portRemakeEvfEnvBlurOwns .text.gaugeDisp .text.disp_texture)
    *(.text.envDisp_DepthOfField .text.depthShadowEnd .text.camDraw .text.portWideHudSpDx)
    *(.text.portViewBegin .text.envDisp .text.animPaperPoseDisp .text.__NoHangDoneRender)
    *(.text.portViewTurned .text.dispSort .text.envDisp_Blur .text.DEMODoneRender)
    *(.text.portMemDeferredFreesFlush .text.statusWinDisp .text.portRowsNote .text.camLetterBox)
    *(.text.portRowsDrawn .text.portRemakeHudOn .text.portStatusWinDispSplit .text.portPlatformPresent)
    *(.text.battleMenuUp .text.psndBGMMain .text.SoundMainInt .text.SoundSSMainInt)
    *(.text.marioChkSts .text.sndUpdateListener .text.SoundMain .text.portMusicSync)
    *(.text.portSfxCuts .text.discoverFrame .text.MakeListenerMatrix .text.portRemakeMusicAuditFrame)
    *(.text.SoundSSMain .text.mapMusicFrame .text.SoundDVDMain .text.psndENVMain)
    *(.text.voicesFrame .text.salCrossProduct .text.portRemakeMusicLoopNoteFrame .text.salInvertMatrix)
    *(.text.portPm64SfxFrame .text.portMusicFollowSettings .text.portRemakeMusicLateStems .text.portMenuOpen)
    *(.text.SoundEfxMain .text.psndSFXMain .text.portNicetiesFrame .text.portRemakeSfxFrame)
    *(.text.__OSs16tof32 .text.__frsqrte .text.sfwVecSetNested .text.searchFrontWall)
    *(.text.sfwVecSet .text.arenaAlloc .text.portRemakeShotsFrame .text.C_MTX44Copy)
    *(.text.portRemakeRoadDepth .text.evt_light_bind_mapobj .text._ZNSt11char_traitsIcE6lengthEPKc .text.maxAreaInWorld)
    *(.text.partyMarioHosei .text.partyGetMoveDirSpd .text.portPm64FoodIs .text.portSsThingIndex)
    *(.text.foodOf .text.portItemIsHeld .text.GetPoolAddr .text.portSsThingIs)
    *(.text.portOpenItemAlias .text.pouchCheckItem .text.get16 .text.bitOf)
    *(.text.portMoveHas .text.brothersField .text.marioGetHammerLevel .text.portRemake3dPrintsReady)
    *(.text.portRemakeGrassOn .text.portRemakeFxOn .text.portMarioHouseInside .text.portFlip3dBackdrop)
    *(.text.portRemakeEvfFeedbackOwns .text.marioCaseEventValidChk .text.marioChkWallAround .text.wallBase)
    *(.text.isoLookup .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE10_M_destroyEm .text._ZNSt16allocator_traitsISaIcEE10deallocateERS0_Pcm .text._ZNSt15__new_allocatorIcE10deallocateEPcm)
    *(.text.hostLookup .text.DVDConvertPathToEntrynum .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEED2Ev .text.mapGetBlend2)
    *(.text.dataInsertMacro .text.GetMacroAddr .text.shadowGetCharShadowProjection .text.portItemModelDraw)
    *(.text.marioChkSlitThrouh .text.portSettingsExtraRaw .text.calcStep .text.areaDataPtr)
    *(.text.maxMapInArea .text.urouro_main_func .text.iconSetPos .text.DarkByPoint)
    *(.text.iconSetAlpha .text.anotherPartyGetPtr .text._ZNSaIcE10deallocateEPcm .text.StartContinousEmitters)
    *(.text.ClearStartList .text.iconFlagOn .text.trackOf .text.fxBound)
    *(.text.msgEntryText .text.DVDOpen .text.DVDFastOpen .text.DVDClose)
    *(.text.isoSeek .text.smpcmp .text.JUTFont_CodeToGlyph .text.portFontExtSlot)
    *(.text.portFontExtLead .text.psndClearFlag .text.shadowSetSize .text.shadowSetType)
    *(.text.isoRead .text.DVDReadPrio .text.readEntry .text.portOpenApFile)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE12_Alloc_hiderC2EPcOS3_ .text.hitCheckPost .text.fbatHitCheck .text.fbatHitCheck__body)
    *(.text.fontByteGlyph .text.portTextCharLen .text.portTextLead .text.jpRelease)
    *(.text.SoundSSSetPanCh .text.portMusicStreamVolume .text._ZNSt15__new_allocatorIcEC2Ev .text._ZNSaIcEC2Ev)
    *(.text.portMusicStreamGameLoops .text.portMemberSceneHeld .text.portMemberWorn .text.portPracticeFileLoads)
    *(.text.dataAddSampleReference .text.portOpenTrack .text.noteRoom .text.portOpenStoryGet)
    *(.text.apWays .text.gustLive .text.iconDisp .text.SoundSSSetVolCh)
    *(.text.portRemakeSfxActive .text.archive .text.crVecAdd .text.crVecScale)
    *(.text.aramGetFirstUserAddress .text.hwSaveSample .text.aramStoreData .text.loadDVD_callback)
    *(.text.convert_length .text.BtlUnit_GetPartsWorldPos .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE17_M_use_local_dataEv .text.iconSetScale)
    *(.text.evt_end_if .text.itemKeepOf .text.itemKeepCheck .text.DCInvalidateRange)
    *(.text.GXResetWriteGatherPipe .text.nameDump .text.portPm64JoinFrame .text.portPartyRowNew)
    *(.text.portDecodeArray .text.portDecode .text.evt_mario_get_pos .text.psndGetFlag)
    *(.text.hashTag .text.psndENVVolume .text.npcKoopaModeMain .text.fbatEncountCheck)
    *(.text.psndENVApply .text.portRemakeEnvVolume .text.SoundEfxSetLPF .text.portAloneOn)
    *(.text.sndFXSetFilter .text.portLuigiUpdate .text.mapGrpFlagOn .text.portPipeByA)
    *(.text.psndSetPosDirListener .text._ZNKSt15__new_allocatorIcE8max_sizeEv .text.noFile .text.portMarioLeadMoves)
    *(.text.portFileInPlay .text.idxPut .text.evt_else .text.evtSearchEndIf)
    *(.text.BtlUnit_GetPos .text._partySearchGround .text.marioChkInScreen .text.valueCheck)
    *(.text.partyToMovedir .text.portRemakeBgGain .text.bgDisp .text.logOn)
    *(.text.driveParty .text.hoverStep .text.portCoopRideFloorAfter .text.portPm64PartyAfter)
    *(.text.partyMakeDispDir .text.portPm64PartyFrame .text.hoverTarget .text.N_vivianDisplayTailCheck)
    *(.text.partyPreDisp .text.partyDisp .text.portCoopRideFloor .text.partyModeTail)
    *(.text.party_kemuri .text.portPartyStrandedNet .text.p3PartnerField .text.portBrothersLuigiPartner)
    *(.text.mobj_kururing_floor .text.portFieldHammerNear .text.BattleBreakSlotGetPtr .text.curRoot)
    *(.text.rtRemakeVersion .text.evt_if_large_equal .text.C_MTXRotAxisRad .text.BtlUnit_GetPartsOffsetPos)
    *(.text.portLuigiOn .text.portMemberLuigi .text.portFlip3dCamera .text.camShiftClock)
    *(.text.animPoseGetMaterialLightFlag .text.camShiftPostMain .text.portRemakeShotArc .text.portCoopCameraProbe)
    *(.text.portPartySlotsLitAsMario .text.marioPreDisp .text.partyMain .text.standInFrame)
    *(.text.marioUsePartyMain .text.portSpinDashFrame .text.marioMainEnd .text.marioSetDirEventMain)
    *(.text.marioCamZoomOff .text.marioRearAnime .text.portSpinDashPressed .text.portMarioLeadSkip)
    *(.text.marioPreCamera .text.marioCamZoomUpLevelMain .text.marioHitCheckWidth .text.marioBottomless)
    *(.text.portBrothersFieldFrame .text.portLoadPlaceLost .text.marioUpdateCam .text.portNoclipStep)
    *(.text.wantKind .text.marioCamMain .text.hostFlies .text.portLuigiOutfitStale)
    *(.text.marioGetStick .text.marioUpdateKeyData .text.marioMotion .text.marioMakeDispDir)
    *(.text.marioUseParty .text.effSetVtxDescN64 .text.mapHasAny .text.portMemberMigrate)
    *(.text.metAllSetting .text.on .text.gameNpcsFrame .text.partnerFrame)
    *(.text.noticeFrame .text.metAllFrame .text.partnerEntry .text.marioPartner)
    *(.text.seq_gameMain .text.lentExact .text.tripFrame .text.engineStateFrame)
    *(.text.sceneHoldFrame .text.waitNpcsFrame .text.ownMoveNet .text.portDarkBooOn)
    *(.text.partnerShow .text.portCoopOwnPartnersOn .text.portDarkBooDue .text.portHostWornEntry)
    *(.text.portFieldPartnerIsLuigi .text.marioChkCtrl2 .text.keyGetDirTrg .text.winLectureKeyMask)
    *(.text.portMemberMendNow .text.marioCheckMenuDisable .text.keyGetDirRep .text.marioCtrlDisable)
    *(.text.portCoopBatonHelperSlot .text.guestGame .text.ownPartners .text.helperParty)
    *(.text.portSpectateCamera .text.perspectiveShown .text.loadedWatchFrame .text.portFileOwn)
    *(.text.portRemake3dRoomPlace .text.portRemakeRoadMain .text.calcCurrentCamState .text.calcCamRoad)
    *(.text.camRoadMain .text.collisionCurve .text.compareCamRoad .text.camRoadGetCurrentShiftXRate)
    *(.text.portRemakeRoadLeadLimit .text.camShiftMain .text.remakeLead .text.portCoopCameraZoom)
    *(.text.leadNew .text.port_abs .text.marioGetCamFollowRate .text.portRemakeRoadHeightRate)
    *(.text.portInterpKeep .text.getRollEvtFlag .text.interludeSlotLook .text.marioSearchUnder)
    *(.text.portCoopSlotPose .text.partyIsPinch .text.marioGetCamId .text.partyChgPoseId)
    *(.text.marioDisp .text.marioChkRevDir .text.marioGetScale .text.partySearchFrontWall)
    *(.text.party_slit .text.party_roll .text.partySearchHead .text.ridesFloor)
    *(.text.helperOf .text.partyChkNoStandMobj .text.N_itemPickUpFromFieldCheck .text.marioSearchGround)
    *(.text.marioBusy .text.marioChkDeepSleep .text.partyChgStayPose .text.portRemakeFighterDraw)
    *(.text.remakeFighterKey .text.partyWalkChkGnd .text.maccmp .text.mapSetPolygon)
    *(.text.portCoopAfterMove .text.partyWalkMain .text.portBrothersWalk .text.partyPutFootmark)
    *(.text.walkMain .text.party_move_mode_walk .text.partyGetFootmarkId .text.portPm64PartyMove)
    *(.text.partyMoveWalk .text.fadeIsFinish .text.marioMainBlur .text.kemuri)
    *(.text.marioBalloonMain .text.mario_kemuri .text.portCoopCamera .text.kpaGetBodyStatus)
    *(.text.marioForceMoveMain .text.marioMoveMain .text.marioSearchHeadOfs .text.marioChkOverhead)
    *(.text.marioBoots .text.marioMove .text.marioMove_screenPos .text.marioSearchHead)
    *(.text.synthKeyStateUpdate .text.BattleGetSeq .text.partyGetHp .text.dou10_yoko_yari)
    *(.text.marioChkRub .text.marioGetMoveRate .text.marioSearchFrontWall_staying .text.marioCheckWall)
    *(.text.marioChkToge .text.effButterflyMain .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE6appendEPKc .text.effButterflyDisp)
    *(.text.portBrothersLuigiUnit .text.marioBalloonOff .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE12_Alloc_hiderC2EPcRKS3_ .text.partyChkMarioJumpFlag)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE13_S_copy_charsEPcPKcS7_ .text._ZSt10__distanceIPKcENSt15iterator_traitsIT_E15difference_typeES3_S3_St26random_access_iterator_tag .text._ZSt8distanceIPKcENSt15iterator_traitsIT_E15difference_typeES3_S3_ .text._ZZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE12_M_constructIPKcEEvT_S8_St20forward_iterator_tagEN6_GuardC2EPS4_)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE12_M_constructIPKcEEvT_S8_St20forward_iterator_tag .text._ZZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE12_M_constructIPKcEEvT_S8_St20forward_iterator_tagEN6_GuardD2Ev .text._ZSt19__iterator_categoryIPKcENSt15iterator_traitsIT_E17iterator_categoryERKS3_ .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEC2IS3_EEPKcRKS3_)
    *(.text.marioSlitAbilityChk .text.marioChkJump .text.marioChkTransform .text.marioUpdateCamCollision)
    *(.text.marioChkYoshiKey .text.mario_bomhei_keychk .text.marioKeyDisable .text.mario_bomhei_keychk__body)
    *(.text.marioChkGnd .text.marioChkGndOk .text.marioChkFrontStep .text.marioHitCheckVecChk)
    *(.text.marioChkHammer2 .text.marioChkItemMotion .text.portVersusOn .text.partySpdRate)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEC2EOS4_ .text.mot_stay .text.portHoldSpringStay .text.enabled)
    *(.text.mapGetJointsSub .text._ZStplIcSt11char_traitsIcESaIcEENSt7__cxx1112basic_stringIT_T0_T1_EEOS8_PKS5_ .text.marioChkJabara .text.priChk)
    *(.text.party_force_reset_outofscreen .text.portCoopPartnerWalk .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE10_M_replaceEmmPKcm .text.BattleGetMarioPtr)
    *(.text.toFrontPose .text.partyChkWallAround .text.party_motion_stay .text.portStoryTestHands)
    *(.text.enemyOfUnit .text.mobj_save_blk .text.BattleBreakSlotReelGetPtr .text.portWorldNpcIsOurs)
    *(.text._bsi_default_turn .text.partyChkMarioFollowY .text.marioChkTalkable .text.effFunemizuGetMapColor)
    *(.text.portRemakeFxSetLevel .text.portRemakeFxSetPos .text.effFunemizuMain .text.effFunemizuDisp)
    *(.text.funemizuCallDL .text.badgeShop_get .text.component .text.evt_wait_msec)
    *(.text.portRemakeUnitLookPart .text.gravityOffsetControl .text.statusPoseControl .text.floatOffsetControl)
    *(.text.partSlot .text.BtlUnit_ControlPoseSoundMain .text.btlDispAnimeSpeed .text.sndBSearch)
    *(.text.mapBuildTexture .text.partyGetTargetDist3D .text._ZNSt11char_traitsIcE4findEPKcmRS1_ .text.decodeMesh)
    *(.text.portRemakeTrackCount .text.BattleStageGetPtr .text.portMarioLeadHitsBegin .text.portCoopFieldTouch)
    *(.text.portNpcTraceTouch .text.npcKoopaModeEncountCheck .text.portBrothersStompHit .text.portSlFieldTouch)
    *(.text.portMarioLeadHitsEnd .text.portSpinDashHit .text.pixlFieldTouch .text.portCoinsChangedAlone)
    *(.text.portWarpLimitOver .text.partyGetTargetDist .text.evt_add .text._ZNKSt4lessIPKcEclES1_S1_)
    *(.text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE11_M_disjunctEPKc .text.mapEntrySub .text._mapEnt .text.npcNameToPtr__body)
    *(.text.npcNameToPtr .text.winMgrSeq .text.marioGetTouchNpcPtr .text.portRemakeMap)
    *(.text.BtlPad_WorkUpdate .text.mapSearchTexName .text.fbatNpcTalkCheck .text.fbatNpcTalkCheck__body)
    *(.text.chkBalloonJump .text.chkBalloonStand .text.chkBalloonPush .text.portPromptFrame)
    *(.text.encodeField .text.battleCheckUnitMonosiriFlag .text.portSeeEnemyHp .text.portRulesRetattle)
    *(.text.putBE .text.getNativeInt .text.portIntroFrame .text.seq_logoMain)
    *(.text.waitWanted .text.unitSlot .text.BSE_FreezeDelete .text.BSE_BiribiriDelete)
    *(.text.BSE_SleepDelete .text.BSE_KagegakureDelete .text.BSE_FireDelete .text.BSE_Sleep)
    *(.text.BSE_Fire .text.BattleStatusEffectMain .text.portRemakeUnitLookUnit .text.portPm64DrawVeiled)
    *(.text.BSE_Freeze .text.BattleStatusIconMain .text.BtlUnit_OffUnitFlag .text.BSE_Biribiri)
    *(.text.BSE_Kagegakure .text.BtlUnit_HpGaugeMain .text.parsePush .text.portPsndBgmOwed)
    *(.text.lowHP .text._ZNSt11char_traitsIcE7compareEPKcS2_m .text.BattleGetPartyPtr .text.psndPushGroup)
    *(.text.caseCheckHitObj .text.marioChkBero .text.mobjCheckExec .text.portFileWatch)
    *(.text.portTalkTick .text.portMarioLeadTalk .text.sndPitchUpOne .text.portSfxLevelsScan)
    *(.text.portRemakeSfxWanted .text.SoundLoadDVD2Free .text.portCompanionPartner .text.portCompanionDiary)
    *(.text.portQuickSwapPoll .text.portCompanionFieldItem .text.portCompanionFieldMore .text.portCompanionFieldBadge)
    *(.text.portAloneRecall .text.quickSwapPoll .text.portMemberRelookWanted .text.portAloneCurrent)
    *(.text.portPartnerStressPoll .text.mobj_itembox .text._ZNKSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE5c_strEv .text.GetNextEventTime)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEC2Ev .text.parseGet1Next .text.OSGetEuRgb60Mode .text.logoDisp)
    *(.text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEE5clearEv .text._ZSt15__alloc_on_moveISaIcEEvRT_S2_ .text._ZNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEaSEOS4_ .text.btlDispGXPoint2D)
    *(.text.portBrothersStandInTalk .text.fileAsyncf .text.fileAsync .text.EventHandler)
    *(.text.hapticsOn .text.unplace .text.mobj_powerupblk .text.rangeOk)
    *(.text.BtlUnit_CheckPinchStatus .text.evt_npc_move_position .text.fontDrawCodeEdgeI .text.decodeWords)
    *(.text._pose_def .text.evt_mapobj_flag_onoff .text.watch .text.portRandoCheckFrame)
    *(.text.npcTuningRy .text.npcTuningRy__body .text.macMakeInactive .text.animPoseSetMaterialFlagOn)
    *(.text.toRearPose .text.SetTickDelta .text.HandleMasterTrack .text.HandleKeyOffNotes)
    *(.text.synthIsFadeOutActive .text.HandleTrackEvents .text.HandleNotes .text.animPoseSetMaterialEvtColor)
    *(.text.UnYieldMacro .text.roomFor .text.portDecodeEnd .text.portDecodeBegin)
    *(.text.searchPoseTbl .text._GetStatusPoseType .text.BattleGetFloorHeight .text.lookOn)
    *(.text.animPoseTestXLU .text._partsBlurControl .text.portRemakeUnitLookEnd .text.portRemakeFighterRound)
    *(.text.btlUnitPartsDisp .text.btlUnitPartsBlurControl .text.getFloatDispOffset .text.portRemakeUnitLookBegin)
    *(.text.getGravityDispOffset .text.remakeFighterDark .text.evt_mario_get_motion .text.fileAsyncMissing)
    *(.text.DLAddFront .text.OSAllocFromHeap .text.portApInFile .text.__memAlloc)
    *(.text.portTroubleSwitchMark .text.evt_switch .text.evt_end_switch .text.evt_sub_check_intersect)
    *(.text.pixlStrikePending .text.evt_nannpc_set_animtbl_sub .text.nanNPCSearch)
    *(SORT(.text.sorted.*))
    *(.text .stub .text.* .gnu.linkonce.t.*)
    /* .gnu.warning sections are handled specially by elf.em.  */
    *(.gnu.warning)
    *(.glue_7t) *(.glue_7) *(.vfp11_veneer) *(.v4_bx)
  }
  .fini           :
  {
    KEEP (*(SORT_NONE(.fini)))
  }
  PROVIDE (__etext = .);
  PROVIDE (_etext = .);
  PROVIDE (etext = .);
  /* Start of the Read Only Data region.  */
  .rodata         : { *(.rodata .rodata.* .gnu.linkonce.r.*) }
  .rodata1        : { *(.rodata1) }
  .ARM.extab   : { *(.ARM.extab* .gnu.linkonce.armextab.*) }
  .ARM.exidx   :
    {
      PROVIDE_HIDDEN (__exidx_start = .);
      *(.ARM.exidx* .gnu.linkonce.armexidx.*)
      PROVIDE_HIDDEN (__exidx_end = .);
    }
  .eh_frame_hdr   : { *(.eh_frame_hdr) *(.eh_frame_entry .eh_frame_entry.*) }
  .eh_frame       : ONLY_IF_RO { KEEP (*(.eh_frame)) *(.eh_frame.*) }
  .sframe         : ONLY_IF_RO { KEEP (*(.sframe)) *(.sframe.*) }
  .gcc_except_table   : ONLY_IF_RO { *(.gcc_except_table .gcc_except_table.*) }
  .gnu_extab   : ONLY_IF_RO { *(.gnu_extab*) }
  /* These sections are generated by the Sun/Oracle C++ compiler.  */
  .exception_ranges   : ONLY_IF_RO { *(.exception_ranges*) }
  /* Various note sections.  Placed here so that they are always included
     in the read-only segment and not treated as orphan sections.  The
     current orphan handling algorithm does place note sections after R/O
     data, but this is not guaranteed to always be the case.  */
  .note.build-id :      { *(.note.build-id) }
  .note.GNU-stack :     { *(.note.GNU-stack) }
  .note.gnu.property :  { *(.note.gnu.property) }
  .note.ABI-tag :       { *(.note.ABI-tag) }
  .note.package :       { *(.note.package) }
  .note.dlopen :        { *(.note.dlopen) }
  .note.netbsd.ident :  { *(.note.netbsd.ident) }
  .note.openbsd.ident : { *(.note.openbsd.ident) }
  /* Start of the Read Write Data region.  */
  /* Adjust the address for the data segment.  We want to adjust up to
     the same address within the page on the next page up.  */
  . = . + 0x2000; /* room for the tables vita-elf-create puts after this segment */
  . = DATA_SEGMENT_ALIGN (0x10000, 0x10000);
  /* Vita load segments require 64 KiB alignment and optional headroom for SCE metadata */
  . += DEFINED(__sce_headroom) ? __sce_headroom : 0;
  . = ALIGN(0x10000);
  /* Exception handling.  */
  .eh_frame       : ONLY_IF_RW { KEEP (*(.eh_frame)) *(.eh_frame.*) }
  .sframe         : ONLY_IF_RW { KEEP (*(.sframe)) *(.sframe.*) }
  .gnu_extab      : ONLY_IF_RW { *(.gnu_extab) }
  .gcc_except_table   : ONLY_IF_RW { *(.gcc_except_table .gcc_except_table.*) }
  .exception_ranges   : ONLY_IF_RW { *(.exception_ranges*) }
  /* Thread Local Storage sections.  */
  .tdata	  :
   {
     PROVIDE_HIDDEN (__tdata_start = .);
     *(.tdata .tdata.* .gnu.linkonce.td.*)
   }
  .tbss		  : { *(.tbss .tbss.* .gnu.linkonce.tb.*) *(.tcommon) }
  .preinit_array    :
  {
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array))
    PROVIDE_HIDDEN (__preinit_array_end = .);
  }
  .init_array    :
  {
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
    KEEP (*(.init_array EXCLUDE_FILE (*crtbegin.o *crtbegin?.o *crtend.o *crtend?.o ) .ctors))
    PROVIDE_HIDDEN (__init_array_end = .);
  }
  .fini_array    :
  {
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP (*(SORT_BY_INIT_PRIORITY(.fini_array.*) SORT_BY_INIT_PRIORITY(.dtors.*)))
    KEEP (*(.fini_array EXCLUDE_FILE (*crtbegin.o *crtbegin?.o *crtend.o *crtend?.o ) .dtors))
    PROVIDE_HIDDEN (__fini_array_end = .);
  }
  .ctors          :
  {
    /* gcc uses crtbegin.o to find the start of
       the constructors, so we make sure it is
       first.  Because this is a wildcard, it
       doesn't matter if the user does not
       actually link against crtbegin.o; the
       linker won't look for a file to match a
       wildcard.  The wildcard also means that it
       doesn't matter which directory crtbegin.o
       is in.  */
    KEEP (*crtbegin.o(.ctors))
    KEEP (*crtbegin?.o(.ctors))
    /* We don't want to include the .ctor section from
       the crtend.o file until after the sorted ctors.
       The .ctor section from the crtend file contains the
       end of ctors marker and it must be last */
    KEEP (*(EXCLUDE_FILE (*crtend.o *crtend?.o ) .ctors))
    KEEP (*(SORT(.ctors.*)))
    KEEP (*(.ctors))
  }
  .dtors          :
  {
    KEEP (*crtbegin.o(.dtors))
    KEEP (*crtbegin?.o(.dtors))
    KEEP (*(EXCLUDE_FILE (*crtend.o *crtend?.o ) .dtors))
    KEEP (*(SORT(.dtors.*)))
    KEEP (*(.dtors))
  }
  .jcr            : { KEEP (*(.jcr)) }
  .data.rel.ro : { *(.data.rel.ro.local* .gnu.linkonce.d.rel.ro.local.*) *(.data.rel.ro .data.rel.ro.* .gnu.linkonce.d.rel.ro.*) }
  .dynamic        : { *(.dynamic) }
  . = DATA_SEGMENT_RELRO_END (0, .);
  .got            : { *(.got.plt) *(.igot.plt) *(.got) *(.igot) }
  .data           :
  {
    __data_start = .;
    *(.data .data.* .gnu.linkonce.d.*)
    SORT(CONSTRUCTORS)
  }
  .data1          : { *(.data1) }
  _edata = .;
  PROVIDE (edata = .);
    /* This section contains data that is initialized during load,
     but not during the application's initialization sequence.  */
  .persistent   : ALIGN(32 / 8)
  {
    PROVIDE (__persistent_start = .);
    *(.persistent .persistent.* .gnu.linkonce.p.*)
      . = ALIGN(32 / 8);
    PROVIDE (__persistent_end = .);
  }
  . = ALIGN(ALIGNOF(NEXT_SECTION));
  __bss_start = .;
  __bss_start__ = .;
  .bss            :
  {
    *(.dynbss)
    *(.bss .bss.* .gnu.linkonce.b.*)
    *(COMMON)
    /* Align here to ensure that in the common case of there only being one
       type of .bss section, the section occupies space up to _end.
       Align after .bss to ensure correct alignment even if the
       .bss section disappears because there are no input sections.
       FIXME: Why do we need it? When there is no .bss section, we do not
       pad the .data section.  */
      . = ALIGN(. != 0 ? 32 / 8 : 1);
  }
  _bss_end__ = .; __bss_end__ = .;
    /* This section contains data that is not initialized during load,
     or during the application's initialization sequence.  */
  .noinit   (NOLOAD) : ALIGN(32 / 8)
  {
    PROVIDE (__noinit_start = .);
    *(.noinit .noinit.* .gnu.linkonce.n.*)
      . = ALIGN(32 / 8);
    PROVIDE (__noinit_end = .);
  }
    . = ALIGN(32 / 8);
  /* Start of the Large Data region.  */
  . = SEGMENT_START("ldata-segment", .);
  . = ALIGN(32 / 8);
  __end__ = .;
  _end = .;
  PROVIDE (end = .);
  . = DATA_SEGMENT_END (.);
  /* Start of the Tiny Data region.  */
  /* Stack.  */
  .stack         0x80000 :
  {
    _stack = .;
    *(.stack)
  }
  /* Stabs debugging sections.  */
  .stab          0 : { *(.stab) }
  .stabstr       0 : { *(.stabstr) }
  .stab.excl     0 : { *(.stab.excl) }
  .stab.exclstr  0 : { *(.stab.exclstr) }
  .stab.index    0 : { *(.stab.index) }
  .stab.indexstr 0 : { *(.stab.indexstr) }
  .comment 0 (INFO) : { *(.comment); LINKER_VERSION; }
  .gnu.build.attributes : { *(.gnu.build.attributes .gnu.build.attributes.*) }
  /* DWARF debug sections.
     Symbols in the DWARF debugging sections are relative to the beginning
     of the section so we begin them at 0.  */
  /* DWARF 1.  */
  .debug          0 : { *(.debug) }
  .line           0 : { *(.line) }
  /* GNU DWARF 1 extensions.  */
  .debug_srcinfo  0 : { *(.debug_srcinfo) }
  .debug_sfnames  0 : { *(.debug_sfnames) }
  /* DWARF 1.1 and DWARF 2.  */
  .debug_aranges  0 : { *(.debug_aranges) }
  .debug_pubnames 0 : { *(.debug_pubnames) }
  /* DWARF 2.  */
  .debug_info     0 : { *(.debug_info .gnu.linkonce.wi.*) }
  .debug_abbrev   0 : { *(.debug_abbrev) }
  .debug_line     0 : { *(.debug_line .debug_line.* .debug_line_end) }
  .debug_frame    0 : { *(.debug_frame) }
  .debug_str      0 : { *(.debug_str) }
  .debug_loc      0 : { *(.debug_loc) }
  .debug_macinfo  0 : { *(.debug_macinfo) }
  /* SGI/MIPS DWARF 2 extensions.  */
  .debug_weaknames 0 : { *(.debug_weaknames) }
  .debug_funcnames 0 : { *(.debug_funcnames) }
  .debug_typenames 0 : { *(.debug_typenames) }
  .debug_varnames  0 : { *(.debug_varnames) }
  /* DWARF 3.  */
  .debug_pubtypes 0 : { *(.debug_pubtypes) }
  .debug_ranges   0 : { *(.debug_ranges) }
  /* DWARF 5.  */
  .debug_addr     0 : { *(.debug_addr) }
  .debug_line_str 0 : { *(.debug_line_str) }
  .debug_loclists 0 : { *(.debug_loclists) }
  .debug_macro    0 : { *(.debug_macro) }
  .debug_names    0 : { *(.debug_names) }
  .debug_rnglists 0 : { *(.debug_rnglists) }
  .debug_str_offsets 0 : { *(.debug_str_offsets) }
  .debug_sup      0 : { *(.debug_sup) }
  .ARM.attributes 0 : { KEEP (*(.ARM.attributes)) KEEP (*(.gnu.attributes)) }
  .note.gnu.arm.ident 0 : { KEEP (*(.note.gnu.arm.ident)) }
  /DISCARD/ : { *(.note.GNU-stack) *(.gnu_debuglink) *(.gnu.lto_*) *(.gnu_object_only) }
}
