/*
 * Link check for the frameworks that are new in macOS 10.13. The
 * program uses one class of each framework. It is built for x86_64
 * only, because the frameworks have no i386 library.
 */
#import <BusinessChat/BusinessChat.h>
#import <CoreML/CoreML.h>
#import <CoreSpotlight/CoreSpotlight.h>
#import <MetalPerformanceShaders/MetalPerformanceShaders.h>
#import <Vision/Vision.h>

/* Use one API of each framework, so that the linker needs each library. */
int main(void)
{
    id objects[] = {
        [BCChatAction class],
        [MLModel class],
        [CSSearchableItem class],
        [MPSImage class],
        [VNImageRequestHandler class],
    };
    int n = 0;
    for (unsigned i = 0; i < sizeof objects / sizeof objects[0]; i++)
        if (objects[i] != nil)
            n++;
    return n;
}
