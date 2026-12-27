# The frameworks of 10.9 to 10.14

`frameworks-11/` has clean-room headers for frameworks that are new in
macOS 10.9 to 10.14. The sysroots of 10.9 and later get the frameworks
of their release, and the macOS 11 sysroot gets all of them (see
[macOS 11](macos11.md)). `QTKit.framework` is not new: it has the QTKit
headers of macOS 10.12 and later, which declare only
`QTMovieModernizer`. They replace the QTKit headers of `frameworks/` in
the sysroots of 10.12 and later. We wrote each header from the published
documentation of its framework. The names that the headers declare are
in the exports of 10.14 (`exports/10.14/x86_64.exports`).

Each framework has an umbrella header (`<Name>/<Name>.h`). The
umbrella header compiles alone for x86_64 and arm64.

The headers use the conventions of the other headers of this SDK:

- An enumeration is an `enum` and a `typedef` of `NSInteger` or
  `NSUInteger`, because our Foundation does not have `NS_ENUM`.
- Collections are `NSArray`, `NSSet` and `NSDictionary`, without type
  parameters.
- The headers do not have nullability annotations.

## simd

`include-11/simd/` has the simd headers. `make-macos11.py` copies them
into `usr/include`. They declare:

- The vector types `simd_TYPEn` (and the older `vector_TYPEn`) of
  char, uchar, short, ushort, int, uint, float, long, ulong and double.
  They use the `ext_vector_type` extension of clang.
- The matrices of float and double (`simd_floatCxR`, `matrix_floatCxR`)
  and the quaternion types.
- `simd_make_TYPEn`, the geometric functions (`simd_dot`,
  `simd_length`, `simd_distance`, `simd_normalize`, `simd_cross`) and
  the matrix functions (`simd_mul`, `simd_transpose`,
  `simd_diagonal_matrix`, `matrix_identity_*`).

All the functions are inline. The library of the system has no simd
names that a program must link. `simd/base.h` stops the `-Wpsabi`
warning of clang for 256-bit vectors, because inline functions do not
pass arguments through the ABI.

## Metal

Refer to [The headers](headers.md#metal).

## Core Image (10.11)

In 10.11, Core Image became a framework of its own. The headers of
`CoreImage.framework` include the Core Image headers of QuartzCore. See
[The headers](headers.md#core-video-core-image-and-core-animation-quartzcore).

## MetalKit (10.11)

- `MTKView`, an `NSView` that draws with Metal, and the
  `MTKViewDelegate` protocol.
- `MTKTextureLoader` and its option keys and values.
- `MTKMesh`, `MTKSubmesh`, `MTKMeshBuffer` and `MTKMeshBufferAllocator`.
- The functions that convert vertex descriptors and vertex formats
  between Model I/O and Metal.

## Network (10.14)

- The object model (`nw_retain`, `nw_release`). In Objective-C, the
  `nw_` types are Objective-C objects. In C and C++, they are pointers
  to incomplete structs, because the `os/object.h` of the sysroot
  (libdispatch 228) declares `OS_OBJECT_DECL` only for Objective-C.
- Errors, interfaces and endpoints.
- The protocol options of IP, TCP, UDP and TLS, and the parameters.
- Content contexts, paths and path monitors.
- Connections, listeners and advertise descriptors.

## vmnet (10.10)

`vmnet.h` declares the interface of the virtual network: the start, the
event callback, the packet read and write, and the stop. It also
declares the return codes, the operating modes and the keys.

## Hypervisor (10.10, x86_64 only)

- `hv_error.h` and `hv_types.h`: the return codes and the types.
- `hv_arch_x86.h`: the x86 registers.
- `hv_arch_vmx.h`: the VMX capabilities, the VMCS fields and the exit
  reasons.
- `hv.h` and `hv_vmx.h`: the functions. They are declared only for
  x86_64. On arm64 the umbrella header compiles, but declares only the
  types.

## LocalAuthentication (10.10)

`LAContext`, the policies, the biometry types and the error codes.

## UserNotifications (10.14)

- `UNUserNotificationCenter` and its delegate protocol.
- The notification content, sounds and attachments.
- The time interval, calendar and push triggers.
- The requests, notifications, responses, actions and categories.
- The settings and the authorization options.
- `UNNotificationServiceExtension`.

## GameController (10.9)

- `GCController` and the connect and disconnect notifications.
- The gamepad, extended gamepad and micro gamepad profiles and their
  snapshots.
- The buttons, axes and direction pads.
- `GCMotion`.

## Core ML (10.13)

- `MLModel`, `MLModelConfiguration` and `MLPredictionOptions`.
- `MLFeatureValue`, `MLMultiArray` and the feature types.
- The feature provider and batch provider protocols and their
  dictionary and array classes.
- The model and feature descriptions, the metadata keys and the error
  codes.

## Core Bluetooth (10.10)

- `CBCentralManager`, `CBPeripheralManager` and their delegate
  protocols.
- `CBPeripheral`, `CBCentral`, `CBUUID` and the attributes (services,
  characteristics and descriptors).
- The advertisement data keys, the option keys and the error codes.

## Model I/O (10.11)

- `MDLAsset`, `MDLObject`, `MDLMesh`, `MDLSubmesh` and `MDLTransform`.
- The mesh buffers, their allocators and zones.
- `MDLVertexDescriptor`, its attributes and layouts, the vertex formats
  and the attribute names.
- `MDLTexture`, `MDLURLTexture` and `MDLCheckerboardTexture`.
- `MDLMaterial`, its properties and the scattering functions.
- `MDLCamera`, `MDLLight`, `MDLPhysicallyPlausibleLight` and
  `MDLAreaLight`.

## Natural Language (10.14)

The languages, `NLLanguageRecognizer`, `NLTokenizer`, `NLTagger`, the
tag schemes and tags, and `NLModel`.

## Vision (10.13)

- `VNImageRequestHandler` and `VNSequenceRequestHandler`.
- The requests that find faces, face landmarks, rectangles, barcodes,
  text and the horizon.
- `VNCoreMLModel` and `VNCoreMLRequest`.
- The tracking and image registration requests.
- The observations, the face landmarks, the error codes and the
  functions that convert coordinates.

## SpriteKit (10.9)

- `SKView`, `SKScene`, `SKSceneDelegate` and `SKTransition`.
- `SKNode` and the sprite, label, shape, emitter, effect, crop, camera
  and light nodes.
- `SKTexture`, `SKTextureAtlas` and `SKAction`.
- `SKPhysicsBody`, `SKPhysicsWorld`, `SKPhysicsContact` and the contact
  delegate.

## GameplayKit (10.11)

- `GKEntity`, `GKComponent` and `GKComponentSystem`.
- `GKState` and `GKStateMachine`.
- The random sources and random distributions.
- The graphs (`GKGraph`, `GKGridGraph`, `GKObstacleGraph`), their nodes
  and the obstacles.
- `GKAgent2D`, `GKAgent3D`, `GKGoal`, `GKBehavior` and `GKPath`.
- `GKRuleSystem` and `GKRule`.

## Contacts (10.11)

- `CNContact`, `CNMutableContact` and the keys of the contact
  properties.
- `CNLabeledValue`, `CNPhoneNumber`, `CNPostalAddress` and the other
  values, and the labels.
- `CNContactStore`, `CNContactFetchRequest`, `CNSaveRequest` and
  `CNGroup`.
- `CNContactFormatter`, `CNContactVCardSerialization`,
  `CNContactProperty` and the error codes.

## Contacts UI (10.11)

- `CNContactPicker` and its delegate protocol.
- `CNContactViewController`.

## Core Spotlight (10.13)

- `CSSearchableItem` and `CSSearchableItemAttributeSet`.
- `CSSearchableIndex` and `CSSearchQuery`.

## Photos (10.11)

- `PHPhotoLibrary`, the authorization status and the change observer.
- `PHAsset`, `PHAssetCollection`, `PHCollectionList`, `PHFetchResult`
  and `PHFetchOptions`.
- `PHImageManager` and the image request options.
- The change requests, the content editing input and output, and
  `PHLivePhoto`.

macOS does not have `PHCachingImageManager`. Thus the headers do not
declare it.

## Photos UI (10.11)

- `PHLivePhotoView` and its delegate protocol.
- The `PHContentEditingController` protocol of photo editing
  extensions.

## MapKit (10.9)

- `MKMapView` and its delegate protocol, `MKMapCamera` and
  `MKMapSnapshotter`.
- The coordinate, map point and map rectangle types and functions.
- The annotation and overlay protocols, the shapes, `MKAnnotationView`,
  `MKPinAnnotationView` and the overlay renderers.
- `MKPlacemark`, `MKMapItem`, `MKLocalSearch` and `MKDirections`.

macOS 10.14 does not export `MKMarkerAnnotationView`. Thus the headers
do not declare it.

## CloudKit (10.10)

- `CKContainer`, `CKDatabase` and the operations.
- `CKRecord`, `CKRecordZone`, `CKAsset`, `CKReference` and `CKShare`.
- `CKQuery`, `CKSubscription`, `CKNotification` and the error codes.

## AVKit (10.9)

- `AVPlayerView` and the picture in picture delegate protocol.
- `AVCaptureView` and its delegate protocol (10.10).
- `AVRoutePickerView` and its delegate protocol.

## Media Player (10.12.2)

- `MPNowPlayingInfoCenter` and the now-playing keys.
- `MPRemoteCommandCenter`, the commands and the command events.
- `MPMediaItem`, the item property keys and `MPMediaItemArtwork`.
- The language options and the error codes.

## Finder Sync (10.10)

- `FIFinderSync`, `FIFinderSyncController` and the menu kinds.

## Ad Support (10.14)

- `ASIdentifierManager`.

## AppleScriptObjC (10.6)

- `-[NSBundle loadAppleScriptObjectiveCScripts]`.

## Multipeer Connectivity (10.10)

- `MCPeerID`, `MCSession` and its delegate protocol.
- `MCNearbyServiceAdvertiser`, `MCNearbyServiceBrowser` and their
  delegate protocols.
- `MCBrowserViewController`, `MCAdvertiserAssistant` and the error
  codes.

## Safari Services (10.12)

- `SFSafariApplication`, `SFSafariWindow`, `SFSafariTab`,
  `SFSafariPage` and `SFSafariToolbarItem`.
- The `SFSafariExtensionHandling` protocol, `SFSafariExtensionHandler`
  and `SFSafariExtensionViewController`.
- `SFContentBlockerManager`, `SFSafariExtensionManager` and the error
  codes.

## Notification Center (10.10)

- The `NCWidgetProviding` protocol and `NCWidgetController`.
- `NCWidgetListViewController`, `NCWidgetSearchViewController` and
  their delegate protocols.

## Business Chat (10.13.4)

- `BCChatAction`, `BCChatButton` and the parameter names.

## iTunes Library

- `ITLibrary`, `ITLibMediaItem`, `ITLibPlaylist`, `ITLibAlbum`,
  `ITLibArtist`, `ITLibArtwork` and `ITLibMediaItemVideoInfo`.
- All the property keys of the media items and the playlists.

## Media Library (10.9)

- `MLMediaLibrary`, `MLMediaSource`, `MLMediaGroup` and
  `MLMediaObject`.
- The media types, the source identifiers, the group type identifiers
  and the object keys.

## CryptoTokenKit (10.10)

- `TKSmartCardSlotManager`, `TKSmartCardSlot`, `TKSmartCard` and
  `TKSmartCardATR`.
- The BER, simple and compact TLV records.
- `TKTokenWatcher` and the error codes.

The headers do not declare the classes of token driver extensions.

## Media Accessibility (10.9)

- The caption appearance functions, domains, display types, font
  styles and text edge styles.
- `MAAudibleMediaCopyPreferredCharacteristics` and the media
  characteristics.

## Metal Performance Shaders (10.13)

- `MPSKernel`, `MPSImage`, `MPSImageDescriptor`, `MPSTemporaryImage`
  and the basic types.
- `MPSUnaryImageKernel`, `MPSBinaryImageKernel` and the image filters:
  convolution, blur, edge detection, morphology, resampling,
  thresholds, conversion, histogram, arithmetic and statistics.
- `MPSMatrix`, `MPSVector`, their descriptors and
  `MPSMatrixMultiplication`.

The headers do not declare the neural network and ray intersection
classes. Our Core Graphics does not have `CGColorConversionInfoRef`,
thus `MPSCoreTypes.h` declares it.

## Video Subscriber Account (10.14)

- `VSAccountManager` and its delegate protocol.
- `VSAccountMetadataRequest`, `VSAccountMetadata` and
  `VSAccountProviderResponse`.
- `VSSubscription`, `VSSubscriptionRegistrationCenter` and the error
  codes.

## Network Extension (10.11)

- `NEVPNManager`, `NEVPNConnection`, the IPsec and IKEv2 protocols and
  the on demand rules.
- `NETunnelProviderManager`, `NETunnelProviderProtocol`,
  `NETunnelProviderSession`, `NEAppProxyProviderManager` and
  `NEAppRule`.
- `NEProvider`, `NETunnelProvider`, `NEPacketTunnelProvider`,
  `NEPacketTunnelFlow` and `NEPacket`.
- `NEAppProxyProvider` and the TCP and UDP flows.
- The tunnel network settings: IPv4, IPv6, routes, DNS and proxies.
- `NWEndpoint` and `NWHostEndpoint`.

The classes `NWEndpoint` and `NWHostEndpoint` are in the Network
library. Thus a program that uses them must also link
`-framework Network`. The headers do not declare the content filter
and DNS proxy classes, because macOS 10.14 does not support them.

## Media Toolbox (10.9)

- `MTAudioProcessingTap` and its callbacks.
- `MTCopyLocalizedNameForMediaType`,
  `MTCopyLocalizedNameForMediaSubType` and
  `MTRegisterProfessionalVideoWorkflowFormatReaders`.

## Audio Video Bridging (10.8)

- `AVBMACAddress`, `AVBInterface` and `AVBEthernetInterface`.
- `AVB17221Entity`, `AVB17221EntityDiscovery` and its delegate
  protocol.

The headers do not declare the ACMP, AECP and AEM interfaces.

## Intents (10.12)

- `INIntent`, `INIntentResponse`, `INInteraction`, `INExtension`, the
  `INIntentHandlerProviding` protocol and `INPreferences`.
- `INPerson`, `INPersonHandle`, `INSpeakableString` and `INImage`.
- The send message, start audio call and start video call intents and
  their responses.

## Tests

`tests/macos11/metal.m` uses Metal Performance Shaders.
`tests/macos11/services.m` uses MetalKit, LocalAuthentication,
UserNotifications, GameController, Core ML and Core Bluetooth.
`tests/macos11/netvm.c` uses Network, vmnet and (on x86_64) Hypervisor.
`tests/macos11/games.m` uses Model I/O, Natural Language, Vision,
Core Image, SpriteKit and GameplayKit. `tests/macos11/apps.m` uses
Contacts, Contacts UI, Core Spotlight, Photos, Photos UI, MapKit,
CloudKit, AVKit, Media Player and the Core Location geocoder.
`tests/macos11/extensions.m` uses Finder Sync, Ad Support,
AppleScriptObjC, Multipeer Connectivity, Safari Services, Notification
Center, Business Chat, iTunes Library, Media Library, CryptoTokenKit,
Media Accessibility and Video Subscriber Account. `tests/macos11/vpn.m`
uses Network Extension, Media Toolbox, Audio Video Bridging and
Intents.
`tests/macos11/simd.cpp` uses simd from C++.
Refer to [Tests](tests.md#macos-11-link-tests).
