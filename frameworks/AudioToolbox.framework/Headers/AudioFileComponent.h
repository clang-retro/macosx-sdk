/*
 * AudioFileComponent.h: the interface of the components that read and
 * write one audio file format for the Audio File Services. A program
 * calls these functions on an instance of an audio file component
 * ('afil'). Mac OS X 10.4 and later; the CFURL functions are of 10.5.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AudioFileComponent_h__
#define __AudioFileComponent_h__

#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>
#include <AudioToolbox/AudioFile.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

typedef ComponentInstance AudioFileComponent;
typedef UInt32 AudioFileComponentPropertyID;

/* Make, open and close a file. */
extern OSStatus AudioFileComponentCreate(AudioFileComponent inComponent, const FSRef *inParentRef, CFStringRef inFileName, const AudioStreamBasicDescription *inFormat, UInt32 inFlags, FSRef *outNewFileRef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentInitialize(AudioFileComponent inComponent, const FSRef *inFileRef, const AudioStreamBasicDescription *inFormat, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentOpenFile(AudioFileComponent inComponent, const FSRef *inFileRef, SInt8 inPermissions, SInt16 inRefNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentOpenWithCallbacks(AudioFileComponent inComponent, void *inClientData, AudioFile_ReadProc inReadFunc, AudioFile_WriteProc inWriteFunc, AudioFile_GetSizeProc inGetSizeFunc, AudioFile_SetSizeProc inSetSizeFunc) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentInitializeWithCallbacks(AudioFileComponent inComponent, void *inClientData, AudioFile_ReadProc inReadFunc, AudioFile_WriteProc inWriteFunc, AudioFile_GetSizeProc inGetSizeFunc, AudioFile_SetSizeProc inSetSizeFunc, UInt32 inFileType, const AudioStreamBasicDescription *inFormat, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentCloseFile(AudioFileComponent inComponent) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentOptimize(AudioFileComponent inComponent) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Read and write bytes and packets. */
extern OSStatus AudioFileComponentReadBytes(AudioFileComponent inComponent, Boolean inUseCache, SInt64 inStartingByte, UInt32 *ioNumBytes, void *outBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentWriteBytes(AudioFileComponent inComponent, Boolean inUseCache, SInt64 inStartingByte, UInt32 *ioNumBytes, const void *inBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentReadPackets(AudioFileComponent inComponent, Boolean inUseCache, UInt32 *outNumBytes, AudioStreamPacketDescription *outPacketDescriptions, SInt64 inStartingPacket, UInt32 *ioNumPackets, void *outBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Read packets of audio data, as AudioFileReadPacketData does. */
extern OSStatus AudioFileComponentReadPacketData(AudioFileComponent inComponent, Boolean inUseCache, UInt32 *ioNumBytes, AudioStreamPacketDescription *outPacketDescriptions, SInt64 inStartingPacket, UInt32 *ioNumPackets, void *outBuffer) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
extern OSStatus AudioFileComponentWritePackets(AudioFileComponent inComponent, Boolean inUseCache, UInt32 inNumBytes, const AudioStreamPacketDescription *inPacketDescriptions, SInt64 inStartingPacket, UInt32 *ioNumPackets, const void *inBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Properties of the open file. */
extern OSStatus AudioFileComponentGetPropertyInfo(AudioFileComponent inComponent, AudioFileComponentPropertyID inPropertyID, UInt32 *outPropertySize, UInt32 *outWritable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentGetProperty(AudioFileComponent inComponent, AudioFileComponentPropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentSetProperty(AudioFileComponent inComponent, AudioFileComponentPropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* User data (chunks) of the file. */
extern OSStatus AudioFileComponentCountUserData(AudioFileComponent inComponent, UInt32 inUserDataID, UInt32 *outNumberItems) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentGetUserDataSize(AudioFileComponent inComponent, UInt32 inUserDataID, UInt32 inIndex, UInt32 *outUserDataSize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentGetUserData(AudioFileComponent inComponent, UInt32 inUserDataID, UInt32 inIndex, UInt32 *ioUserDataSize, void *outUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentSetUserData(AudioFileComponent inComponent, UInt32 inUserDataID, UInt32 inIndex, UInt32 inUserDataSize, const void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Tell if a file, a file extension or data is of the format of the component. */
extern OSStatus AudioFileComponentExtensionIsThisFormat(AudioFileComponent inComponent, CFStringRef inExtension, UInt32 *outResult) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentFileIsThisFormat(AudioFileComponent inComponent, SInt16 inFileRefNum, UInt32 *outResult) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentDataIsThisFormat(AudioFileComponent inComponent, void *inClientData, AudioFile_ReadProc inReadFunc, AudioFile_WriteProc inWriteFunc, AudioFile_GetSizeProc inGetSizeFunc, AudioFile_SetSizeProc inSetSizeFunc, UInt32 *outResult) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Global information of the component (for example its file extensions). */
extern OSStatus AudioFileComponentGetGlobalInfoSize(AudioFileComponent inComponent, AudioFileComponentPropertyID inPropertyID, UInt32 inSpecifierSize, const void *inSpecifier, UInt32 *outPropertySize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus AudioFileComponentGetGlobalInfo(AudioFileComponent inComponent, AudioFileComponentPropertyID inPropertyID, UInt32 inSpecifierSize, const void *inSpecifier, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The CFURL and file data functions of 10.5. */
extern OSStatus AudioFileComponentCreateURL(AudioFileComponent inComponent, CFURLRef inFileRef, const AudioStreamBasicDescription *inFormat, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileComponentOpenURL(AudioFileComponent inComponent, CFURLRef inFileRef, SInt8 inPermissions, int inFileDescriptor) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileComponentFileDataIsThisFormat(AudioFileComponent inComponent, UInt32 inDataByteSize, const void *inData, UInt32 *outResult) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioFileComponentRemoveUserData(AudioFileComponent inComponent, UInt32 inUserDataID, UInt32 inIndex) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1040 */

#ifdef __cplusplus
}
#endif

#endif /* __AudioFileComponent_h__ */
