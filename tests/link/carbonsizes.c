/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py. It checks that the structs of the Carbon
 * headers have the size that the definitions give, which is the size
 * of the classic Mac OS structs (mac68k alignment). In 64-bit code it
 * checks the sizes of the 64-bit SDK of Mac OS X 10.6
 * (headers/carbon-lp64-sizes.txt).
 */
#include <Carbon/Carbon.h>
#include <QuickTime/QuickTime.h>

#define CHECK(type, size) \
    typedef char check_##type[sizeof(type) == (size) ? 1 : -1]

#ifdef __AEHELPERS__
#if __LP64__
CHECK(AEBuildError, 8);
#else
CHECK(AEBuildError, 8);
#endif
#endif
#ifdef __AEOBJECTS__
#if __LP64__
CHECK(ccntTokenRecord, 16);
#else
CHECK(ccntTokenRecord, 12);
#endif
#endif
#ifdef __APPLEEVENTS__
#if __LP64__
CHECK(AERemoteProcessResolverContext, 40);
CHECK(AEDesc, 12);
CHECK(AEKeyDesc, 16);
CHECK(AEArrayData, 16);
#else
CHECK(AERemoteProcessResolverContext, 20);
CHECK(AEDesc, 8);
CHECK(AEKeyDesc, 12);
CHECK(AEArrayData, 12);
#endif
#endif
#ifdef __ATSFONT__
#if __LP64__
CHECK(ATSFontFilter, 16);
#else
CHECK(ATSFontFilter, 12);
#endif
#endif
#ifdef __ATSLAYOUTTYPES__
#if __LP64__
CHECK(ATSLayoutRecord, 18);
CHECK(ATSTrapezoid, 32);
CHECK(ATSJustWidthDeltaEntryOverride, 20);
CHECK(ATSULayoutOperationOverrideSpecifier, 12);
#else
CHECK(ATSLayoutRecord, 14);
CHECK(ATSTrapezoid, 32);
CHECK(ATSJustWidthDeltaEntryOverride, 20);
CHECK(ATSULayoutOperationOverrideSpecifier, 8);
#endif
#endif
#ifdef __ATSTYPES__
#if __LP64__
CHECK(FMFontFamilyInstance, 4);
CHECK(FMFontFamilyIterator, 64);
CHECK(FMFontIterator, 64);
CHECK(FMFontFamilyInstanceIterator, 64);
CHECK(FMFontDirectoryFilter, 10);
CHECK(FMFilter, 78);
CHECK(ATSFontMetrics, 116);
CHECK(ATSUCurvePath, 24);
CHECK(ATSUCurvePaths, 28);
CHECK(ATSGlyphIdealMetrics, 48);
CHECK(ATSGlyphScreenMetrics, 72);
#else
CHECK(FMFontFamilyInstance, 4);
CHECK(FMFontFamilyIterator, 64);
CHECK(FMFontIterator, 64);
CHECK(FMFontFamilyInstanceIterator, 64);
CHECK(FMFontDirectoryFilter, 10);
CHECK(FMFilter, 78);
CHECK(ATSFontMetrics, 60);
CHECK(ATSUCurvePath, 16);
CHECK(ATSUCurvePaths, 20);
CHECK(ATSGlyphIdealMetrics, 24);
CHECK(ATSGlyphScreenMetrics, 40);
#endif
#endif
#ifdef __ALIASES__
#if __LP64__
CHECK(AliasRecord, 6);
CHECK(FolderDesc, 100);
CHECK(FolderRouting, 24);
#else
CHECK(AliasRecord, 6);
CHECK(FolderDesc, 96);
CHECK(FolderRouting, 20);
#endif
#endif
#ifdef __CODEFRAGMENTS__
#if __LP64__
#else
CHECK(cfrg_resource_t, 32);
CHECK(cfir_t, 44);
CHECK(MemFragment, 12);
CHECK(DiskFragment, 12);
CHECK(SegmentedFragment, 12);
CHECK(FragmentLocator, 16);
CHECK(InitBlock, 36);
#endif
#endif
#ifdef __COMPONENTS__
#if __LP64__
CHECK(ComponentRecord, 8);
CHECK(ComponentInstanceRecord, 8);
CHECK(ComponentDescription, 20);
CHECK(ResourceSpec, 6);
CHECK(ComponentResource, 44);
CHECK(ComponentParameters, 16);
#else
CHECK(ComponentRecord, 4);
CHECK(ComponentInstanceRecord, 4);
CHECK(ComponentDescription, 20);
CHECK(ResourceSpec, 6);
CHECK(ComponentResource, 44);
CHECK(ComponentParameters, 8);
#endif
#endif
#ifdef __DEVICES__
#if __LP64__
#else
CHECK(ramdriver, 20);
CHECK(DCtlEntry, 40);
CHECK(DRVRHeader, 274);
#endif
#endif
#ifdef __DRIVERSERVICES__
#if __LP64__
CHECK(Nanoseconds, 8);
#else
CHECK(Nanoseconds, 8);
CHECK(InterruptSetMember, 8);
CHECK(AddressRange, 8);
CHECK(MultipleAddressRange, 8);
CHECK(IOPreparationTable, 48);
CHECK(DriverType, 36);
CHECK(DriverOSRuntime, 68);
CHECK(DriverServiceInfo, 12);
CHECK(DriverOSService, 16);
CHECK(DriverDescription, 128);
#endif
#endif
#ifdef __FSEVENTS__
#if __LP64__
CHECK(FSEventStreamContext, 40);
#else
CHECK(FSEventStreamContext, 20);
#endif
#endif
#ifdef __FILES__
#if __LP64__
CHECK(FInfo, 16);
CHECK(FXInfo, 16);
CHECK(DInfo, 16);
CHECK(DXInfo, 16);
CHECK(GetVolParmsInfoBuffer, 44);
CHECK(CatPositionRec, 16);
CHECK(HFSUniStr255, 512);
CHECK(FSRef, 80);
CHECK(UTCDateTime, 8);
CHECK(FSCatalogInfo, 148);
CHECK(FSRefParam, 120);
CHECK(FSSearchParams, 40);
CHECK(FSCatalogBulkParam, 112);
CHECK(FSForkIOParam, 130);
CHECK(FSForkInfo, 48);
CHECK(FSForkCBInfoParam, 66);
CHECK(FSVolumeInfo, 128);
CHECK(FSVolumeInfoParam, 72);
#else
CHECK(XCInfoPBRec, 52);
CHECK(XVolumeParam, 138);
CHECK(FSRangeLockParam, 46);
CHECK(FSRefForkIOParam, 54);
CHECK(FSPermissionInfo, 16);
CHECK(CSParam, 76);
CHECK(VolMountInfoHeader, 6);
CHECK(AFPVolMountInfo, 168);
CHECK(AFPXVolMountInfo, 206);
CHECK(AFPTagData, 4);
CHECK(AFPAlternateAddress, 4);
CHECK(FInfo, 16);
CHECK(FXInfo, 16);
CHECK(DInfo, 16);
CHECK(DXInfo, 16);
CHECK(IOParam, 50);
CHECK(FileParam, 80);
CHECK(VolumeParam, 64);
CHECK(CntrlParam, 50);
CHECK(ParamBlockRec, 80);
CHECK(HIoParam, 50);
CHECK(HFileParam, 80);
CHECK(HVolumeParam, 122);
CHECK(HParamBlockRec, 122);
CHECK(HFileInfo, 108);
CHECK(DirInfo, 104);
CHECK(CInfoPBRec, 108);
CHECK(CMovePBRec, 52);
CHECK(WDPBRec, 52);
CHECK(FCBPBRec, 62);
CHECK(VCB, 178);
CHECK(DrvQEl, 16);
CHECK(GetVolParmsInfoBuffer, 32);
CHECK(CatPositionRec, 16);
CHECK(HFSUniStr255, 512);
CHECK(FSRef, 80);
CHECK(UTCDateTime, 8);
CHECK(FSCatalogInfo, 144);
CHECK(FSRefParam, 72);
CHECK(FSSearchParams, 24);
CHECK(FSCatalogBulkParam, 64);
CHECK(FSForkIOParam, 92);
CHECK(FSForkInfo, 48);
CHECK(FSForkCBInfoParam, 38);
CHECK(FSVolumeInfo, 126);
CHECK(FSVolumeInfoParam, 44);
#endif
#endif
#ifdef __FINDER__
#if __LP64__
#else
CHECK(DTPBRec, 104);
#endif
#endif
#ifdef __INTLRESOURCES__
#if __LP64__
CHECK(Intl0Rec, 32);
CHECK(Intl1Rec, 332);
#else
CHECK(Intl0Rec, 32);
CHECK(Intl1Rec, 332);
#endif
#endif
#ifdef __MACMEMORY__
#if __LP64__
#else
CHECK(Zone, 54);
CHECK(MemoryBlock, 8);
CHECK(LogicalToPhysicalTable, 72);
#endif
#endif
#ifdef __MACHINEEXCEPTIONS__
#if __LP64__
CHECK(MachineInformationPowerPC, 88);
CHECK(RegisterInformationPowerPC, 256);
CHECK(FPUInformationPowerPC, 272);
#else
CHECK(MachineInformationPowerPC, 64);
CHECK(RegisterInformationPowerPC, 256);
CHECK(FPUInformationPowerPC, 264);
CHECK(MachineInformationIntel, 44);
CHECK(RegisterInformationIntel, 32);
CHECK(FPUInformationIntel, 104);
#endif
#endif
#ifdef __MIXEDMODE__
#if __LP64__
CHECK(RoutineRecord, 28);
#else
CHECK(RoutineRecord, 20);
#endif
#endif
#ifdef __OSUTILS__
#if __LP64__
CHECK(QHdr, 18);
CHECK(DateTimeRec, 14);
CHECK(MachineLocation, 16);
CHECK(DeferredTask, 36);
#else
CHECK(SysParmType, 20);
CHECK(QHdr, 10);
CHECK(DateTimeRec, 14);
CHECK(SysEnvRec, 16);
CHECK(MachineLocationDelta, 4);
CHECK(MachineLocation, 12);
CHECK(DeferredTask, 20);
#endif
#endif
#ifdef __PEFBINARYFORMAT__
#if __LP64__
CHECK(PEFContainerHeader, 40);
CHECK(PEFSectionHeader, 28);
CHECK(PEFLoaderInfoHeader, 56);
CHECK(PEFImportedLibrary, 24);
CHECK(PEFLoaderRelocationHeader, 12);
CHECK(PEFExportedSymbol, 10);
#else
CHECK(PEFContainerHeader, 40);
CHECK(PEFSectionHeader, 28);
CHECK(PEFLoaderInfoHeader, 56);
CHECK(PEFImportedLibrary, 24);
CHECK(PEFLoaderRelocationHeader, 12);
CHECK(PEFExportedSymbol, 10);
#endif
#endif
#ifdef __SCRIPT__
#if __LP64__
CHECK(LongDateRec, 28);
CHECK(NumFormatStringRec, 256);
CHECK(WideCharArr, 22);
CHECK(NumberParts, 172);
CHECK(TogglePB, 48);
CHECK(FVector, 4);
CHECK(TokenRec, 26);
CHECK(TokenBlock, 168);
#else
CHECK(DateCacheRec, 512);
CHECK(LongDateRec, 28);
CHECK(NumFormatStringRec, 256);
CHECK(WideCharArr, 22);
CHECK(NumberParts, 172);
CHECK(TogglePB, 28);
CHECK(BreakTable, 260);
CHECK(OffsetPair, 4);
CHECK(FVector, 4);
CHECK(TokenRec, 14);
CHECK(TokenBlock, 100);
#endif
#endif
#ifdef __TEXTCOMMON__
#if __LP64__
CHECK(TextEncodingRun, 12);
CHECK(ScriptCodeRun, 10);
#else
CHECK(TextEncodingRun, 8);
CHECK(ScriptCodeRun, 6);
#endif
#endif
#ifdef __TEXTENCODINGCONVERTER__
#if __LP64__
CHECK(TECConversionInfo, 12);
#else
CHECK(TECConversionInfo, 12);
#endif
#endif
#ifdef __THREADS__
#if __LP64__
CHECK(SchedulerInfoRec, 28);
#else
CHECK(SchedulerInfoRec, 16);
#endif
#endif
#ifdef __TIMER__
#if __LP64__
CHECK(TMTask, 42);
#else
CHECK(TMTask, 22);
#endif
#endif
#ifdef __TOOLUTILS__
#if __LP64__
#else
CHECK(Int64Bit, 8);
#endif
#endif
#ifdef __UNICODECONVERTER__
#if __LP64__
CHECK(UnicodeMapping, 12);
#else
CHECK(UnicodeMapping, 12);
#endif
#endif
#ifdef __SOUND__
#if __LP64__
#else
CHECK(SndCommand, 8);
CHECK(SndChannel, 1060);
CHECK(ModRef, 6);
CHECK(SndListResource, 22);
CHECK(Snd2ListResource, 16);
CHECK(SoundHeader, 24);
CHECK(StateBlock, 128);
CHECK(LeftOverBlock, 36);
CHECK(CmpSoundHeader, 66);
CHECK(ExtSoundHeader, 66);
CHECK(ConversionBlock, 12);
CHECK(SCStatus, 24);
CHECK(SMStatus, 6);
CHECK(AudioSelection, 12);
CHECK(SoundInfoList, 6);
CHECK(SoundComponentData, 28);
CHECK(ExtendedSoundComponentData, 40);
CHECK(SoundParamBlock, 62);
CHECK(CompressionInfo, 20);
CHECK(SoundComponentLink, 28);
CHECK(SPB, 38);
#endif
#endif
#ifdef __CMAPPLICATION__
#if __LP64__
CHECK(CMAppleProfileHeader, 128);
CHECK(CMConcatProfileSet, 16);
CHECK(NCMConcatProfileSpec, 16);
CHECK(NCMConcatProfileSet, 32);
CHECK(CMMakeAndModel, 32);
CHECK(CMMInfo, 904);
#else
CHECK(CMAppleProfileHeader, 128);
CHECK(CMConcatProfileSet, 8);
CHECK(NCMConcatProfileSpec, 12);
CHECK(NCMConcatProfileSet, 28);
CHECK(CMMInfoRecord, 8);
CHECK(CMCWInfoRecord, 20);
CHECK(CMMakeAndModel, 32);
CHECK(CMMInfo, 888);
CHECK(CMSearchRecord, 44);
CHECK(CMProfileIdentifier, 146);
#endif
#endif
#ifdef __CMDEVICEINTEGRATION__
#if __LP64__
CHECK(CMDeviceScope, 16);
CHECK(CMDeviceInfo, 56);
CHECK(CMDeviceProfileInfo, 1056);
CHECK(NCMDeviceProfileInfo, 1072);
CHECK(CMDeviceProfileArray, 1064);
#else
CHECK(CMDeviceScope, 8);
CHECK(CMDeviceInfo, 40);
CHECK(CMDeviceProfileInfo, 274);
CHECK(NCMDeviceProfileInfo, 282);
CHECK(CMDeviceProfileArray, 278);
#endif
#endif
#ifdef __CMFLOATBITMAP__
#if __LP64__
CHECK(CMFloatBitmap, 176);
#else
CHECK(CMFloatBitmap, 92);
#endif
#endif
#ifdef __CMICCPROFILE__
#if __LP64__
CHECK(CMDateTimeType, 20);
CHECK(CMFixedXYZColor, 12);
CHECK(CMFixedXYColor, 8);
CHECK(CM2Header, 128);
CHECK(CM4Header, 128);
CHECK(CMDateTime, 12);
#else
CHECK(CMDateTimeType, 20);
CHECK(CMFixedXYZColor, 12);
CHECK(CMFixedXYColor, 8);
CHECK(CM2Header, 128);
CHECK(CM4Header, 128);
CHECK(CMDateTime, 12);
#endif
#endif
#ifdef __CMTYPES__
#if __LP64__
CHECK(CMRGBColor, 6);
CHECK(CMCMYKColor, 8);
CHECK(CMCMYColor, 6);
CHECK(CMHLSColor, 6);
CHECK(CMHSVColor, 6);
CHECK(CMLabColor, 6);
CHECK(CMLuvColor, 6);
CHECK(CMYxyColor, 6);
CHECK(CMGrayColor, 2);
CHECK(CMXYZColor, 6);
CHECK(CMMultichannel5Color, 5);
CHECK(CMMultichannel6Color, 6);
CHECK(CMMultichannel7Color, 7);
CHECK(CMMultichannel8Color, 8);
CHECK(CMNamedColor, 4);
CHECK(CMColor, 8);
CHECK(CMBitmap, 56);
CHECK(CMHandleLocation, 8);
CHECK(CMPathLocation, 1024);
CHECK(CMBufferLocation, 16);
CHECK(CMProfLoc, 1024);
CHECK(CMProfileLocation, 1032);
#else
CHECK(CMRGBColor, 6);
CHECK(CMCMYKColor, 8);
CHECK(CMCMYColor, 6);
CHECK(CMHLSColor, 6);
CHECK(CMHSVColor, 6);
CHECK(CMLabColor, 6);
CHECK(CMLuvColor, 6);
CHECK(CMYxyColor, 6);
CHECK(CMGrayColor, 2);
CHECK(CMXYZColor, 6);
CHECK(CMMultichannel5Color, 6);
CHECK(CMMultichannel6Color, 6);
CHECK(CMMultichannel7Color, 8);
CHECK(CMMultichannel8Color, 8);
CHECK(CMNamedColor, 4);
CHECK(CMColor, 8);
CHECK(CMBitmap, 32);
CHECK(CMFileLocation, 70);
CHECK(CMHandleLocation, 4);
CHECK(CMPtrLocation, 4);
CHECK(CMProcedureLocation, 8);
CHECK(CMPathLocation, 256);
CHECK(CMBufferLocation, 8);
CHECK(CMProfLoc, 256);
CHECK(CMProfileLocation, 258);
#endif
#endif
#ifdef __FONTPANEL__
#if __LP64__
CHECK(FontSelectionQDStyle, 18);
#else
CHECK(FontSelectionQDStyle, 18);
#endif
#endif
#ifdef __NSL__
#if __LP64__
CHECK(NSLDialogOptions, 1030);
#else
CHECK(NSLDialogOptions, 1030);
#endif
#endif
#ifdef __ICONS__
#if __LP64__
#else
CHECK(CIcon, 84);
#endif
#endif
#ifdef __INTERNETCONFIG__
#if __LP64__
CHECK(ICFontRecord, 260);
CHECK(ICCharTable, 512);
CHECK(ICAppSpec, 68);
CHECK(ICAppSpecList, 70);
CHECK(ICServiceEntry, 260);
CHECK(ICServices, 262);
#else
CHECK(ICFontRecord, 260);
CHECK(ICCharTable, 512);
CHECK(ICAppSpec, 68);
CHECK(ICAppSpecList, 70);
CHECK(ICServiceEntry, 260);
CHECK(ICServices, 262);
#endif
#endif
#ifdef __PROCESSES__
#if __LP64__
CHECK(LaunchParamBlockRec, 52);
CHECK(ProcessInfoRec, 72);
CHECK(ProcessInfoExtendedRec, 80);
CHECK(SizeResourceRec, 10);
#else
CHECK(LaunchParamBlockRec, 44);
CHECK(ProcessInfoRec, 60);
CHECK(ProcessInfoExtendedRec, 68);
CHECK(SizeResourceRec, 10);
#endif
#endif
#ifdef __APPEARANCE__
#if __LP64__
CHECK(ScrollBarTrackInfo, 6);
CHECK(SliderTrackInfo, 2);
CHECK(ProgressTrackInfo, 1);
CHECK(ThemeTrackDrawInfo, 36);
CHECK(ThemeWindowMetrics, 12);
CHECK(ThemeButtonDrawInfo, 8);
#else
CHECK(ScrollBarTrackInfo, 6);
CHECK(SliderTrackInfo, 2);
CHECK(ProgressTrackInfo, 2);
CHECK(ThemeTrackInfo, 6);
CHECK(ThemeTrackDrawInfo, 36);
CHECK(ThemeWindowMetrics, 12);
CHECK(ThemeButtonDrawInfo, 8);
#endif
#endif
#ifdef __CARBONEVENTS__
#if __LP64__
CHECK(HICommand, 18);
CHECK(HICommandExtended, 18);
CHECK(TabletPointRec, 32);
#else
CHECK(HICommand, 14);
CHECK(HICommandExtended, 14);
CHECK(MouseTrackingRegionID, 8);
CHECK(TabletPointRec, 32);
#endif
#endif
#ifdef __CARBONEVENTSCORE__
#if __LP64__
CHECK(EventTypeSpec, 8);
CHECK(EventHotKeyID, 8);
#else
CHECK(EventTypeSpec, 8);
CHECK(EventHotKeyID, 8);
#endif
#endif
#ifdef __CONTROLS__
#if __LP64__
CHECK(ControlKind, 8);
CHECK(CtlCTab, 40);
CHECK(ControlFontStyleRec, 24);
CHECK(ControlButtonContentInfo, 10);
CHECK(ControlEditTextSelectionRec, 4);
CHECK(ControlID, 8);
#else
CHECK(ControlKind, 8);
CHECK(CtlCTab, 40);
CHECK(ControlFontStyleRec, 24);
CHECK(ControlButtonContentUnion, 4);
CHECK(ControlButtonContentInfo, 6);
CHECK(ControlEditTextSelectionRec, 4);
CHECK(ControlID, 8);
#endif
#endif
#ifdef __DIALOGS__
#if __LP64__
CHECK(DialogTemplate, 276);
CHECK(AlertTemplate, 12);
CHECK(AlertStdAlertParamRec, 40);
#else
CHECK(DialogTemplate, 276);
CHECK(AlertTemplate, 12);
CHECK(AlertStdAlertParamRec, 24);
#endif
#endif
#ifdef __DRAG__
#if __LP64__
CHECK(HFSFlavor, 80);
CHECK(PromiseHFSFlavor, 14);
#else
CHECK(HFSFlavor, 80);
CHECK(PromiseHFSFlavor, 14);
#endif
#endif
#ifdef __EVENTS__
#if __LP64__
CHECK(EvQEl, 30);
CHECK(EventRecord, 20);
#else
CHECK(EvQEl, 22);
CHECK(EventRecord, 16);
#endif
#endif
#ifdef __LISTS__
#if __LP64__
CHECK(ListRec, 124);
#else
CHECK(ListRec, 88);
#endif
#endif
#ifdef __MACHELP__
#if __LP64__
CHECK(HMStringResType, 4);
#else
CHECK(HMStringResType, 4);
CHECK(HMMessageRecord, 258);
#endif
#endif
#ifdef __MACWINDOWS__
#if __LP64__
CHECK(WStateData, 16);
#else
CHECK(WStateData, 16);
#endif
#endif
#ifdef __MENUS__
#if __LP64__
CHECK(MCEntry, 30);
#else
CHECK(MCEntry, 30);
#endif
#endif
#ifdef __NOTIFICATION__
#if __LP64__
CHECK(NMRec, 64);
#else
CHECK(NMRec, 36);
#endif
#endif
#ifdef __SCRAP__
#if __LP64__
CHECK(ScrapFlavorInfo, 8);
#else
CHECK(ScrapFlavorInfo, 8);
#endif
#endif
#ifdef __TSMTE__
#if __LP64__
#else
CHECK(TSMTERec, 20);
#endif
#endif
#ifdef __TEXTEDIT__
#if __LP64__
CHECK(TERec, 32134);
CHECK(StyleRun, 4);
CHECK(STElement, 18);
CHECK(LHElement, 4);
CHECK(TextStyle, 12);
CHECK(ScrpSTElement, 20);
CHECK(StScrpRec, 32022);
CHECK(TEStyleRec, 32040);
#else
CHECK(TERec, 32098);
CHECK(StyleRun, 4);
CHECK(STElement, 18);
CHECK(LHElement, 4);
CHECK(TextStyle, 12);
CHECK(ScrpSTElement, 20);
CHECK(StScrpRec, 32022);
CHECK(NullSTRec, 8);
CHECK(TEStyleRec, 32024);
#endif
#endif
#ifdef __TEXTSERVICES__
#if __LP64__
CHECK(ScriptLanguageRecord, 4);
CHECK(ScriptLanguageSupport, 6);
CHECK(TextServiceInfo, 264);
CHECK(TextServiceList, 266);
#else
CHECK(ScriptLanguageRecord, 4);
CHECK(ScriptLanguageSupport, 6);
CHECK(TextServiceInfo, 260);
CHECK(TextServiceList, 262);
#endif
#endif
#ifdef __TRANSLATION__
#if __LP64__
CHECK(FileTypeSpec, 24);
CHECK(FileTranslationSpec, 60);
#else
CHECK(FileTypeSpec, 20);
CHECK(FileTranslationSpec, 48);
#endif
#endif
#ifdef __TYPESELECT__
#if __LP64__
CHECK(TypeSelectRecord, 70);
#else
CHECK(TypeSelectRecord, 70);
#endif
#endif
#ifdef __INK__
#if __LP64__
CHECK(InkPoint, 52);
#else
CHECK(InkPoint, 44);
#endif
#endif
#ifdef __LANGUAGEANALYSIS__
#if __LP64__
CHECK(LAMorphemeRec, 40);
CHECK(LAMorphemesArray, 56);
#else
CHECK(LAMorphemeRec, 20);
CHECK(LAMorphemesArray, 32);
#endif
#endif
#ifdef __ICONSCORE__
#if __LP64__
CHECK(IconFamilyElement, 10);
CHECK(IconFamilyResource, 18);
#else
CHECK(IconFamilyElement, 10);
CHECK(IconFamilyResource, 18);
#endif
#endif
#ifdef __LSINFO__
#if __LP64__
CHECK(LSItemInfoRecord, 20);
#else
CHECK(LSItemInfoRecord, 24);
#endif
#endif
#ifdef __LSOPEN__
#if __LP64__
CHECK(LSLaunchFSRefSpec, 44);
CHECK(LSLaunchURLSpec, 36);
CHECK(LSApplicationParameters, 52);
#else
CHECK(LSLaunchFSRefSpec, 24);
CHECK(LSLaunchURLSpec, 20);
CHECK(LSApplicationParameters, 28);
#endif
#endif
#ifdef __NAVIGATION__
#if __LP64__
#else
CHECK(NavDialogCreationOptions, 66);
CHECK(NavReplyRecord, 256);
CHECK(NavMenuItemSpec, 512);
CHECK(NavDialogOptions, 2048);
CHECK(NavCBRec, 254);
#endif
#endif
#ifdef __KEYCHAINCORE__
#if __LP64__
CHECK(KCCallbackInfo, 44);
CHECK(KCAttribute, 16);
CHECK(KCAttributeList, 16);
#else
CHECK(KCCallbackInfo, 36);
CHECK(KCAttribute, 12);
CHECK(KCAttributeList, 8);
#endif
#endif
#ifdef __NSLCORE__
#if __LP64__
CHECK(NSLError, 8);
#else
CHECK(NSLError, 8);
#endif
#endif
#ifdef __OPENTRANSPORT__
#if __LP64__
#else
CHECK(TRegisterRequest, 28);
CHECK(TRegisterReply, 16);
CHECK(TLookupRequest, 36);
CHECK(TLookupReply, 16);
CHECK(OTPortRecord, 296);
CHECK(OTBuffer, 28);
CHECK(OTBufferInfo, 10);
CHECK(TNetbuf, 12);
CHECK(OTData, 12);
CHECK(OTAddress, 4);
CHECK(TBind, 16);
CHECK(TDiscon, 20);
CHECK(TCall, 40);
CHECK(TUnitData, 36);
CHECK(TUDErr, 28);
CHECK(TOptMgmt, 16);
CHECK(TOptionHeader, 16);
CHECK(TOption, 20);
CHECK(TEndpointInfo, 32);
CHECK(OTLink, 4);
CHECK(OTLIFO, 4);
CHECK(OTList, 4);
#endif
#endif
#ifdef __OPENTRANSPORTPROVIDERS__
#if __LP64__
#else
CHECK(DDPAddress, 8);
CHECK(NBPEntity, 100);
CHECK(NBPAddress, 108);
CHECK(DDPNBPAddress, 114);
CHECK(InetAddress, 16);
CHECK(DNSAddress, 258);
CHECK(InetHostInfo, 296);
CHECK(InetSysInfo, 64);
CHECK(InetMailExchange, 258);
CHECK(DNSQueryInfo, 272);
CHECK(InetInterfaceInfo, 552);
#endif
#endif
#ifdef __POWER__
#if __LP64__
CHECK(SleepQRec, 20);
#else
CHECK(SleepQRec, 12);
CHECK(BatteryInfo, 4);
CHECK(BatteryTimeRec, 16);
CHECK(WakeupTime, 6);
CHECK(StartupTime, 6);
CHECK(ActivityInfo, 6);
CHECK(HDQueueElement, 16);
CHECK(PMgrQueueElement, 20);
#endif
#endif
#ifdef __SCSI__
#if __LP64__
#else
CHECK(SCSIInstr, 10);
CHECK(DeviceIdent, 4);
CHECK(CDB, 16);
CHECK(SGRecord, 8);
CHECK(SCSIHdr, 36);
CHECK(SCSIExecIOPB, 176);
#endif
#endif
#ifdef __WSTYPES__
#if __LP64__
CHECK(WSClientContext, 40);
#else
CHECK(WSClientContext, 20);
#endif
#endif
#ifdef __PMDEFINITIONS__
#if __LP64__
CHECK(PMRect, 32);
CHECK(PMResolution, 16);
CHECK(PMLanguageInfo, 99);
#else
CHECK(PMRect, 32);
CHECK(PMResolution, 16);
CHECK(PMLanguageInfo, 100);
#endif
#endif
#ifdef __ATSUNICODETYPES__
#if __LP64__
CHECK(ATSUAttributeInfo, 12);
CHECK(ATSUCaret, 16);
CHECK(ATSUTab, 6);
CHECK(ATSURGBAlphaColor, 16);
CHECK(ATSUGlyphSelector, 4);
CHECK(ATSUGlyphInfo, 36);
CHECK(ATSUGlyphInfoArray, 52);
CHECK(ATSUBackgroundData, 16);
CHECK(ATSUUnhighlightData, 20);
CHECK(ATSUStyleRunInfo, 8);
#else
CHECK(ATSUAttributeInfo, 8);
CHECK(ATSUCaret, 16);
CHECK(ATSUTab, 6);
CHECK(ATSURGBAlphaColor, 16);
CHECK(ATSUGlyphSelector, 4);
CHECK(ATSUGlyphInfo, 28);
CHECK(ATSUGlyphInfoArray, 36);
CHECK(ATSUBackgroundData, 16);
CHECK(ATSUUnhighlightData, 20);
CHECK(ATSUStyleRunInfo, 8);
#endif
#endif
#ifdef __FONTSYNC__
#if __LP64__
CHECK(FNSSysInfo, 28);
#else
CHECK(FNSSysInfo, 28);
#endif
#endif
#ifdef __FONTS__
#if __LP64__
CHECK(FMetricRec, 24);
CHECK(FamRec, 52);
CHECK(WidthTable, 1088);
CHECK(FMInput, 16);
CHECK(FMOutput, 30);
CHECK(FontRec, 26);
#else
CHECK(FMetricRec, 20);
CHECK(FamRec, 52);
CHECK(WidthTable, 1072);
CHECK(FMInput, 16);
CHECK(FMOutput, 26);
CHECK(FontRec, 26);
#endif
#endif
#ifdef __QUICKDRAW__
#if __LP64__
CHECK(ITab, 8);
CHECK(SProcRec, 16);
CHECK(CProcRec, 16);
CHECK(GDevice, 94);
CHECK(ColorInfo, 16);
CHECK(Palette, 32);
CHECK(ReqListRec, 4);
CHECK(OpenCPicParams, 24);
CHECK(FontSpec, 46);
CHECK(PictInfo, 188);
CHECK(BitMap, 18);
CHECK(Cursor, 68);
CHECK(Polygon, 14);
CHECK(FontInfo, 8);
CHECK(QDProcs, 104);
CHECK(Picture, 10);
CHECK(PenState, 18);
CHECK(RGBColor, 6);
CHECK(ColorSpec, 8);
CHECK(ColorTable, 16);
CHECK(CQDProcs, 160);
CHECK(PixMap, 62);
CHECK(PixPat, 44);
CHECK(CCrsr, 112);
CHECK(MatchRec, 14);
#else
CHECK(ITab, 8);
CHECK(SProcRec, 8);
CHECK(CProcRec, 8);
CHECK(GDevice, 62);
CHECK(ColorInfo, 16);
CHECK(Palette, 32);
CHECK(ReqListRec, 4);
CHECK(OpenCPicParams, 24);
CHECK(FontSpec, 26);
CHECK(PictInfo, 104);
CHECK(BitMap, 14);
CHECK(Cursor, 68);
CHECK(Polygon, 14);
CHECK(FontInfo, 8);
CHECK(QDProcs, 52);
CHECK(Picture, 10);
CHECK(PenState, 18);
CHECK(RGBColor, 6);
CHECK(HSVColor, 6);
CHECK(HSLColor, 6);
CHECK(CMYColor, 6);
CHECK(ColorSpec, 8);
CHECK(ColorTable, 16);
CHECK(CQDProcs, 80);
CHECK(PixMap, 50);
CHECK(PixPat, 28);
CHECK(CCrsr, 96);
CHECK(MatchRec, 10);
#endif
#endif
#ifdef __IMAGECOMPRESSION__
#if __LP64__
#else
CHECK(MovieRecord, 4);
#endif
#endif
#ifdef __MEDIAHANDLERS__
#if __LP64__
#else
CHECK(QTCustomActionTargetRecord, 36);
CHECK(LevelMeterInfo, 4);
CHECK(MediaEQSpectrumBandsRecord, 6);
#endif
#endif
#ifdef __MOVIES__
#if __LP64__
#else
CHECK(QTUUID, 16);
CHECK(QTNewMoviePropertyElement, 20);
CHECK(SampleReferenceRecord, 18);
CHECK(SampleReference64Record, 22);
CHECK(QTEventRecord, 32);
CHECK(ModifierTrackGraphicsModeRecord, 10);
CHECK(QTAtomSpec, 8);
CHECK(QTErrorReplacementRecord, 8);
#endif
#endif
#ifdef __QUICKTIMECOMPONENTS__
#if __LP64__
CHECK(VDGammaRecord, 8);
CHECK(TimeCodeDef, 14);
#else
CHECK(VDGammaRecord, 4);
CHECK(TimeCodeTime, 4);
CHECK(TimeCodeCounter, 4);
CHECK(TimeCodeRecord, 4);
CHECK(TimeCodeDef, 14);
CHECK(TCTextOptions, 20);
#endif
#endif
#ifdef __QUICKTIMEMUSIC__
#if __LP64__
#else
CHECK(ToneDescription, 76);
CHECK(NoteRequestInfo, 8);
CHECK(NoteRequest, 84);
CHECK(SynthesizerConnections, 32);
CHECK(SynthesizerDescription, 132);
CHECK(KnobDescription, 84);
CHECK(InstrumentAboutInfo, 16);
CHECK(InstrumentInfoRecord, 16);
CHECK(InstrumentInfoList, 28);
CHECK(MusicMIDIPacket, 256);
CHECK(QTMIDIPort, 96);
CHECK(QTMIDIPortList, 98);
CHECK(TuneStatus, 32);
#endif
#endif
#ifdef __QUICKTIMEVR__
#if __LP64__
#else
CHECK(QTVRFloatPoint, 8);
CHECK(QTVRCursorRecord, 8);
CHECK(QTVRAreaOfInterest, 20);
CHECK(QTVRInterceptRecord, 44);
#endif
#endif
#ifdef __URLACCESS__
#if __LP64__
CHECK(URLCallbackInfo, 32);
#else
CHECK(URLCallbackInfo, 20);
#endif
#endif
#ifdef __SPEECHRECOGNITION__
#if __LP64__
CHECK(SRCallBackStruct, 32);
CHECK(SRCallBackParam, 16);
#else
CHECK(SRCallBackStruct, 20);
CHECK(SRCallBackParam, 8);
#endif
#endif
#ifdef __SPEECHSYNTHESIS__
#if __LP64__
CHECK(SpeechErrorInfo, 22);
CHECK(SpeechVersionInfo, 20);
#else
CHECK(SpeechErrorInfo, 14);
CHECK(SpeechVersionInfo, 20);
#endif
#endif

int main(void) { return 0; }
