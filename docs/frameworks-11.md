# The frameworks of 10.9 to 10.14

`frameworks-11/` has clean-room headers for frameworks that are new in
macOS 10.9 to 10.14. Only the macOS 11 sysroot has them (see
[macOS 11](macos11.md)). We wrote each header from the published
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

## Metal

See [The headers](headers.md#metal).

## MetalKit (10.11)

- `MTKView`, an `NSView` that draws with Metal, and the
  `MTKViewDelegate` protocol.
- `MTKTextureLoader` and its option keys and values.
- `MTKMesh`, `MTKSubmesh`, `MTKMeshBuffer` and `MTKMeshBufferAllocator`.
- The functions that convert vertex descriptors between Model I/O and
  Metal. The Model I/O and `MTLVertexDescriptor` types are forward
  declarations only.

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

## Tests

`tests/macos11/services.m` uses MetalKit, LocalAuthentication,
UserNotifications, GameController, Core ML and Core Bluetooth.
`tests/macos11/netvm.c` uses Network, vmnet and (on x86_64) Hypervisor.
See [Tests](tests.md#macos-11-link-tests).
