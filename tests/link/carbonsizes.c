/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py. It checks that the structs of the Carbon
 * headers have the size that the definitions give, which is the size
 * of the classic Mac OS structs (mac68k alignment).
 */
#include <Carbon/Carbon.h>
#include <QuickTime/QuickTime.h>

#define CHECK(type, size) \
    typedef char check_##type[sizeof(type) == (size) ? 1 : -1]

#ifdef __AEHELPERS__
CHECK(AEBuildError, 8);
#endif
#ifdef __AEOBJECTS__
CHECK(ccntTokenRecord, 12);
#endif
#ifdef __APPLEEVENTS__
CHECK(AERemoteProcessResolverContext, 20);
CHECK(AEDesc, 8);
CHECK(AEKeyDesc, 12);
CHECK(AEArrayData, 12);
#endif
#ifdef __ATSFONT__
CHECK(ATSFontFilter, 12);
#endif
#ifdef __ATSLAYOUTTYPES__
CHECK(ATSLayoutRecord, 14);
CHECK(ATSTrapezoid, 32);
CHECK(ATSJustWidthDeltaEntryOverride, 20);
CHECK(ATSULayoutOperationOverrideSpecifier, 8);
#endif
#ifdef __ATSTYPES__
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
#ifdef __ALIASES__
CHECK(AliasRecord, 6);
CHECK(FolderDesc, 96);
CHECK(FolderRouting, 20);
#endif
#ifdef __CODEFRAGMENTS__
CHECK(cfrg_resource_t, 32);
CHECK(cfir_t, 44);
CHECK(MemFragment, 12);
CHECK(DiskFragment, 12);
CHECK(SegmentedFragment, 12);
CHECK(FragmentLocator, 16);
CHECK(InitBlock, 36);
#endif
#ifdef __COMPONENTS__
CHECK(ComponentRecord, 4);
CHECK(ComponentInstanceRecord, 4);
CHECK(ComponentDescription, 20);
CHECK(ResourceSpec, 6);
CHECK(ComponentResource, 44);
CHECK(ComponentParameters, 8);
#endif
#ifdef __DEVICES__
CHECK(ramdriver, 20);
CHECK(DCtlEntry, 40);
CHECK(DRVRHeader, 274);
#endif
#ifdef __DRIVERSERVICES__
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
#ifdef __FSEVENTS__
CHECK(FSEventStreamContext, 20);
#endif
#ifdef __FILES__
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
CHECK(GetVolParmsInfoBuffer, 20);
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
#ifdef __FINDER__
CHECK(DTPBRec, 104);
#endif
#ifdef __INTLRESOURCES__
CHECK(Intl0Rec, 32);
CHECK(Intl1Rec, 332);
#endif
#ifdef __MACMEMORY__
CHECK(Zone, 54);
CHECK(MemoryBlock, 8);
CHECK(LogicalToPhysicalTable, 72);
#endif
#ifdef __MACHINEEXCEPTIONS__
CHECK(MachineInformationPowerPC, 64);
CHECK(RegisterInformationPowerPC, 256);
CHECK(FPUInformationPowerPC, 264);
CHECK(MachineInformationIntel, 44);
CHECK(RegisterInformationIntel, 32);
CHECK(FPUInformationIntel, 104);
#endif
#ifdef __MIXEDMODE__
CHECK(RoutineRecord, 20);
#endif
#ifdef __OSUTILS__
CHECK(SysParmType, 20);
CHECK(QHdr, 10);
CHECK(DateTimeRec, 14);
CHECK(SysEnvRec, 16);
CHECK(MachineLocationDelta, 4);
CHECK(MachineLocation, 12);
CHECK(DeferredTask, 20);
#endif
#ifdef __PEFBINARYFORMAT__
CHECK(PEFContainerHeader, 40);
CHECK(PEFSectionHeader, 28);
CHECK(PEFLoaderInfoHeader, 56);
CHECK(PEFImportedLibrary, 24);
CHECK(PEFLoaderRelocationHeader, 12);
CHECK(PEFExportedSymbol, 10);
#endif
#ifdef __SCRIPT__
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
#ifdef __TEXTCOMMON__
CHECK(TextEncodingRun, 8);
CHECK(ScriptCodeRun, 6);
#endif
#ifdef __TEXTENCODINGCONVERTER__
CHECK(TECConversionInfo, 12);
#endif
#ifdef __THREADS__
CHECK(SchedulerInfoRec, 16);
#endif
#ifdef __TIMER__
CHECK(TMTask, 22);
#endif
#ifdef __TOOLUTILS__
CHECK(Int64Bit, 8);
#endif
#ifdef __UNICODECONVERTER__
CHECK(UnicodeMapping, 12);
#endif
#ifdef __SOUND__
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
#ifdef __CMAPPLICATION__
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
#ifdef __CMDEVICEINTEGRATION__
CHECK(CMDeviceScope, 8);
CHECK(CMDeviceInfo, 40);
CHECK(CMDeviceProfileInfo, 274);
CHECK(NCMDeviceProfileInfo, 282);
CHECK(CMDeviceProfileArray, 278);
#endif
#ifdef __CMFLOATBITMAP__
CHECK(CMFloatBitmap, 92);
#endif
#ifdef __CMICCPROFILE__
CHECK(CMDateTimeType, 12);
CHECK(CMFixedXYZColor, 12);
CHECK(CMFixedXYColor, 8);
CHECK(CM2Header, 128);
CHECK(CM4Header, 128);
CHECK(CMDateTime, 12);
#endif
#ifdef __CMTYPES__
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
#ifdef __FONTPANEL__
CHECK(FontSelectionQDStyle, 18);
#endif
#ifdef __NSL__
CHECK(NSLDialogOptions, 1030);
#endif
#ifdef __ICONS__
CHECK(CIcon, 84);
#endif
#ifdef __INTERNETCONFIG__
CHECK(ICFontRecord, 260);
CHECK(ICCharTable, 512);
CHECK(ICAppSpec, 68);
CHECK(ICAppSpecList, 70);
CHECK(ICServiceEntry, 260);
CHECK(ICServices, 262);
#endif
#ifdef __PROCESSES__
CHECK(LaunchParamBlockRec, 44);
CHECK(ProcessInfoRec, 60);
CHECK(ProcessInfoExtendedRec, 68);
CHECK(SizeResourceRec, 10);
#endif
#ifdef __APPEARANCE__
CHECK(ScrollBarTrackInfo, 6);
CHECK(SliderTrackInfo, 2);
CHECK(ProgressTrackInfo, 2);
CHECK(ThemeTrackInfo, 6);
CHECK(ThemeTrackDrawInfo, 36);
CHECK(ThemeWindowMetrics, 12);
CHECK(ThemeButtonDrawInfo, 8);
#endif
#ifdef __CARBONEVENTS__
CHECK(HICommand, 14);
CHECK(HICommandExtended, 14);
CHECK(MouseTrackingRegionID, 8);
CHECK(TabletPointRec, 32);
#endif
#ifdef __CARBONEVENTSCORE__
CHECK(EventTypeSpec, 8);
CHECK(EventHotKeyID, 8);
#endif
#ifdef __CONTROLS__
CHECK(ControlKind, 8);
CHECK(CtlCTab, 16);
CHECK(ControlFontStyleRec, 24);
CHECK(ControlButtonContentUnion, 4);
CHECK(ControlButtonContentInfo, 6);
CHECK(ControlEditTextSelectionRec, 4);
CHECK(ControlID, 8);
#endif
#ifdef __DIALOGS__
CHECK(DialogTemplate, 276);
CHECK(AlertTemplate, 12);
CHECK(AlertStdAlertParamRec, 24);
#endif
#ifdef __DRAG__
CHECK(HFSFlavor, 80);
CHECK(PromiseHFSFlavor, 14);
#endif
#ifdef __EVENTS__
CHECK(EvQEl, 22);
CHECK(EventRecord, 16);
#endif
#ifdef __LISTS__
CHECK(ListRec, 88);
#endif
#ifdef __MACHELP__
CHECK(HMStringResType, 4);
CHECK(HMMessageRecord, 258);
#endif
#ifdef __MACWINDOWS__
CHECK(WStateData, 16);
#endif
#ifdef __MENUS__
CHECK(MCEntry, 30);
#endif
#ifdef __NOTIFICATION__
CHECK(NMRec, 36);
#endif
#ifdef __SCRAP__
CHECK(ScrapFlavorInfo, 8);
#endif
#ifdef __TSMTE__
CHECK(TSMTERec, 20);
#endif
#ifdef __TEXTEDIT__
CHECK(TERec, 98);
CHECK(StyleRun, 4);
CHECK(STElement, 18);
CHECK(LHElement, 4);
CHECK(TextStyle, 12);
CHECK(ScrpSTElement, 20);
CHECK(StScrpRec, 22);
CHECK(NullSTRec, 8);
CHECK(TEStyleRec, 24);
#endif
#ifdef __TEXTSERVICES__
CHECK(ScriptLanguageRecord, 4);
CHECK(ScriptLanguageSupport, 6);
CHECK(TextServiceInfo, 260);
CHECK(TextServiceList, 262);
#endif
#ifdef __TRANSLATION__
CHECK(FileTypeSpec, 18);
CHECK(FileTranslationSpec, 44);
#endif
#ifdef __TYPESELECT__
CHECK(TypeSelectRecord, 70);
#endif
#ifdef __INK__
CHECK(InkPoint, 44);
#endif
#ifdef __LANGUAGEANALYSIS__
CHECK(LAMorphemeRec, 20);
CHECK(LAMorphemesArray, 32);
#endif
#ifdef __ICONSCORE__
CHECK(IconFamilyElement, 10);
CHECK(IconFamilyResource, 18);
#endif
#ifdef __LSINFO__
CHECK(LSItemInfoRecord, 24);
#endif
#ifdef __LSOPEN__
CHECK(LSLaunchFSRefSpec, 24);
CHECK(LSLaunchURLSpec, 20);
CHECK(LSApplicationParameters, 28);
#endif
#ifdef __NAVIGATION__
CHECK(NavDialogCreationOptions, 66);
CHECK(NavReplyRecord, 256);
CHECK(NavMenuItemSpec, 512);
CHECK(NavDialogOptions, 2048);
CHECK(NavCBRec, 254);
#endif
#ifdef __KEYCHAINCORE__
CHECK(KCCallbackInfo, 36);
CHECK(KCAttribute, 12);
CHECK(KCAttributeList, 8);
#endif
#ifdef __NSLCORE__
CHECK(NSLError, 8);
#endif
#ifdef __OPENTRANSPORT__
CHECK(TRegisterRequest, 28);
CHECK(TRegisterReply, 16);
CHECK(TLookupRequest, 36);
CHECK(TLookupReply, 16);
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
#ifdef __OPENTRANSPORTPROVIDERS__
CHECK(InetAddress, 16);
CHECK(DNSAddress, 258);
CHECK(InetHostInfo, 296);
CHECK(InetSysInfo, 64);
CHECK(InetMailExchange, 258);
CHECK(DNSQueryInfo, 272);
CHECK(InetInterfaceInfo, 552);
#endif
#ifdef __POWER__
CHECK(SleepQRec, 12);
CHECK(BatteryInfo, 4);
CHECK(BatteryTimeRec, 16);
CHECK(WakeupTime, 6);
CHECK(StartupTime, 6);
CHECK(ActivityInfo, 6);
CHECK(HDQueueElement, 16);
CHECK(PMgrQueueElement, 20);
#endif
#ifdef __SCSI__
CHECK(SCSIInstr, 10);
CHECK(DeviceIdent, 4);
CHECK(CDB, 16);
CHECK(SGRecord, 8);
CHECK(SCSIHdr, 36);
CHECK(SCSIExecIOPB, 176);
#endif
#ifdef __WSTYPES__
CHECK(WSClientContext, 20);
#endif
#ifdef __PMDEFINITIONS__
CHECK(PMRect, 32);
CHECK(PMResolution, 16);
CHECK(PMLanguageInfo, 100);
#endif
#ifdef __ATSUNICODETYPES__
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
#ifdef __FONTSYNC__
CHECK(FNSSysInfo, 26);
#endif
#ifdef __FONTS__
CHECK(FMetricRec, 20);
CHECK(FamRec, 52);
CHECK(WidthTable, 1072);
CHECK(FMInput, 16);
CHECK(FMOutput, 26);
CHECK(FontRec, 26);
#endif
#ifdef __QUICKDRAW__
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
#ifdef __IMAGECOMPRESSION__
CHECK(MovieRecord, 4);
#endif
#ifdef __MEDIAHANDLERS__
CHECK(QTCustomActionTargetRecord, 36);
CHECK(LevelMeterInfo, 4);
CHECK(MediaEQSpectrumBandsRecord, 6);
#endif
#ifdef __MOVIES__
CHECK(QTUUID, 16);
CHECK(QTNewMoviePropertyElement, 20);
CHECK(SampleReferenceRecord, 18);
CHECK(SampleReference64Record, 22);
CHECK(QTEventRecord, 32);
CHECK(ModifierTrackGraphicsModeRecord, 10);
CHECK(QTAtomSpec, 8);
CHECK(QTErrorReplacementRecord, 8);
#endif
#ifdef __QUICKTIMECOMPONENTS__
CHECK(VDGammaRecord, 4);
CHECK(TimeCodeTime, 4);
CHECK(TimeCodeCounter, 4);
CHECK(TimeCodeRecord, 4);
CHECK(TimeCodeDef, 14);
CHECK(TCTextOptions, 20);
#endif
#ifdef __QUICKTIMEMUSIC__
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
#ifdef __QUICKTIMEVR__
CHECK(QTVRFloatPoint, 8);
CHECK(QTVRCursorRecord, 8);
CHECK(QTVRAreaOfInterest, 20);
CHECK(QTVRInterceptRecord, 44);
#endif
#ifdef __URLACCESS__
CHECK(URLCallbackInfo, 20);
#endif
#ifdef __SPEECHRECOGNITION__
CHECK(SRCallBackStruct, 20);
CHECK(SRCallBackParam, 8);
#endif
#ifdef __SPEECHSYNTHESIS__
CHECK(SpeechErrorInfo, 14);
CHECK(SpeechVersionInfo, 20);
#endif

int main(void) { return 0; }
