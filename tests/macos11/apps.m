/*
 * apps.m: use the clean-room headers of Contacts, Contacts UI, Core
 * Spotlight, Photos, Photos UI, MapKit, CloudKit, AVKit and Media
 * Player of the macOS 11 sysroot, and the Core Location geocoder. The
 * program makes one object of each framework and prints a short report.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Contacts/Contacts.h>
#import <ContactsUI/ContactsUI.h>
#import <CoreSpotlight/CoreSpotlight.h>
#import <Photos/Photos.h>
#import <PhotosUI/PhotosUI.h>
#import <MapKit/MapKit.h>
#import <CloudKit/CloudKit.h>
#import <AVKit/AVKit.h>
#import <MediaPlayer/MediaPlayer.h>
#import <CoreLocation/CoreLocation.h>
#include <stdio.h>

/* Make a contact and return its full name. */
static NSString *make_contact(void)
{
	CNMutableContact *contact = [CNMutableContact new];
	contact.givenName = @"Ada";
	contact.familyName = @"Lovelace";
	contact.emailAddresses = @[ [CNLabeledValue labeledValueWithLabel:CNLabelHome
	    value:@"ada@example.com"] ];
	return [CNContactFormatter stringFromContact:contact
	    style:CNContactFormatterStyleFullName];
}

/* Make a searchable item that describes the contact. */
static CSSearchableItem *make_item(NSString *name)
{
	CSSearchableItemAttributeSet *set = [[CSSearchableItemAttributeSet alloc]
	    initWithItemContentType:@"public.contact"];
	set.title = name;
	return [[CSSearchableItem alloc] initWithUniqueIdentifier:@"ada"
	    domainIdentifier:@"people" attributeSet:set];
}

/* Make a CloudKit record with a name and a location. */
static CKRecord *make_record(NSString *name)
{
	CKRecord *record = [[CKRecord alloc] initWithRecordType:@"Person"];
	record[@"name"] = name;
	record[@"place"] = [[CLLocation alloc] initWithLatitude:51.5 longitude:-0.12];
	return record;
}

/* Give the system the now-playing information and a play command. */
static void set_now_playing(void)
{
	MPNowPlayingInfoCenter *center = [MPNowPlayingInfoCenter defaultCenter];
	center.nowPlayingInfo = @{ MPMediaItemPropertyTitle : @"Test tone",
	    MPNowPlayingInfoPropertyPlaybackRate : @1.0 };
	center.playbackState = MPNowPlayingPlaybackStatePlaying;
	[[MPRemoteCommandCenter sharedCommandCenter].playCommand
	    addTargetWithHandler:^MPRemoteCommandHandlerStatus(MPRemoteCommandEvent *event) {
		(void)event;
		return MPRemoteCommandHandlerStatusSuccess;
	}];
}

int main(void)
{
	@autoreleasepool {
		NSString *name = make_contact();
		CSSearchableItem *item = make_item(name);
		CKRecord *record = make_record(name);
		PHFetchOptions *options = [PHFetchOptions new];
		options.fetchLimit = 1;
		MKCoordinateRegion region = MKCoordinateRegionMakeWithDistance(
		    CLLocationCoordinate2DMake(51.5, -0.12), 1000, 1000);
		MKMapView *map = [[MKMapView alloc] initWithFrame:NSMakeRect(0, 0, 200, 200)];
		map.region = region;
		AVPlayerView *player = [[AVPlayerView alloc] initWithFrame:NSMakeRect(0, 0, 160, 90)];
		player.controlsStyle = AVPlayerViewControlsStyleMinimal;
		PHLivePhotoView *live = [[PHLivePhotoView alloc] initWithFrame:NSZeroRect];
		CNContactPicker *picker = [CNContactPicker new];
		picker.displayedKeys = @[ CNContactEmailAddressesKey ];
		CLGeocoder *geocoder = [CLGeocoder new];
		set_now_playing();
		printf("contact %s, item %s, record %s\n", name.UTF8String,
		    item.uniqueIdentifier.UTF8String, record.recordType.UTF8String);
		printf("map span %.4f, fetch limit %lu, live muted %d, geocoding %d\n",
		    map.region.span.latitudeDelta, (unsigned long)options.fetchLimit,
		    (int)live.muted, (int)geocoder.geocoding);
		(void)player;
	}
	return 0;
}
