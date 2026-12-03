/*
 * CWChannel.h: a Wi-Fi channel (Mac OS X 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_CHANNEL_H_
#define _CORE_WLAN_CHANNEL_H_

#import <Foundation/Foundation.h>
#import <CoreWLAN/CoreWLANTypes.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* A channel: its number, its width and its band. */
@interface CWChannel : NSObject <NSCopying, NSCoding>
{
@private
	id _retro_CWChannel_reserved[1];
}
/* The number of the channel. */
@property(readonly) NSUInteger channelNumber;
/* The width of the channel. */
@property(readonly) CWChannelWidth channelWidth;
/* The band of the channel. */
@property(readonly) CWChannelBand channelBand;

/* Tell if the channel is equal to CHANNEL. */
- (BOOL)isEqualToChannel:(CWChannel *)channel;
@end

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _CORE_WLAN_CHANNEL_H_ */
