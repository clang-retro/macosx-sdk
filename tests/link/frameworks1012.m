/*
 * Link check for the frameworks that are new in macOS 10.12. The
 * program uses one class of each framework. It is built for x86_64
 * only, because the frameworks have no i386 library.
 */
#import <Intents/Intents.h>
#import <MediaPlayer/MediaPlayer.h>
#import <SafariServices/SafariServices.h>

/* Use one API of each framework, so that the linker needs each library. */
int main(void)
{
    id objects[] = {
        [INPerson class],
        [MPRemoteCommandCenter sharedCommandCenter],
        [SFContentBlockerManager class],
    };
    int n = 0;
    for (unsigned i = 0; i < sizeof objects / sizeof objects[0]; i++)
        if (objects[i] != nil)
            n++;
    return n;
}
