/*
 * DiscRecording.h: the umbrella header of the Disc Recording framework
 * (Mac OS X 10.2 and later): the C interface of the engine and of the
 * content, and in Objective-C the classes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DiscRecording
#define _H_DiscRecording

#include <DiscRecording/DiscRecordingEngine.h>
#include <DiscRecording/DiscRecordingContent.h>

#ifdef __OBJC__
#import <DiscRecording/DRDevice.h>
#import <DiscRecording/DRBurn.h>
#import <DiscRecording/DRErase.h>
#import <DiscRecording/DRStatus.h>
#import <DiscRecording/DRTrack.h>
#import <DiscRecording/DRNotificationCenter.h>
#import <DiscRecording/DRMSF.h>
#import <DiscRecording/DRMSFFormatter.h>
#import <DiscRecording/DRCDTextBlock.h>
#import <DiscRecording/DRFSObject.h>
#import <DiscRecording/DRFile.h>
#import <DiscRecording/DRFolder.h>
#endif

#endif
