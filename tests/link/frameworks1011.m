/*
 * Link check for the frameworks that are new in Mac OS X 10.11. The
 * program uses one class or function of each framework. It is built
 * for x86_64 only, because most of the frameworks have no i386 library.
 */
#import <Contacts/Contacts.h>
#import <ContactsUI/ContactsUI.h>
#import <GameplayKit/GameplayKit.h>
#import <Metal/Metal.h>
#import <MetalKit/MetalKit.h>
#import <ModelIO/ModelIO.h>
#import <Photos/Photos.h>
#import <PhotosUI/PhotosUI.h>

/* Use one API of each framework, so that the linker needs each library. */
int main(void)
{
    id objects[] = {
        [[CNContactStore alloc] init],
        [CNContactPicker class],
        [GKRandomSource sharedRandom],
        MTLCreateSystemDefaultDevice(),
        [MTKView class],
        [MDLAsset class],
        [PHAdjustmentData class],
        [PHLivePhotoView class],
    };
    int n = 0;
    for (unsigned i = 0; i < sizeof objects / sizeof objects[0]; i++)
        if (objects[i] != nil)
            n++;
    return n;
}
