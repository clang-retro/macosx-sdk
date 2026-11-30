/*
 * DiscRecordingUI.h: the umbrella header of the Disc Recording UI
 * framework (Mac OS X 10.2 and later): the setup and progress panels
 * of burns and erases.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 */
#ifndef _H_DiscRecordingUI
#define _H_DiscRecordingUI

#include <DiscRecordingUI/DRBurnSession.h>
#include <DiscRecordingUI/DREraseSession.h>

#ifdef __OBJC__
#import <DiscRecordingUI/DRSetupPanel.h>
#import <DiscRecordingUI/DRBurnSetupPanel.h>
#import <DiscRecordingUI/DRBurnProgressPanel.h>
#import <DiscRecordingUI/DREraseSetupPanel.h>
#import <DiscRecordingUI/DREraseProgressPanel.h>

/* The names of the burn and erase icons. */
extern NSString *const DRBurnIcon;
extern NSString *const DREraseIcon;
#endif

#endif
