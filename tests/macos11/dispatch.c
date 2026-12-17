/* Uses the libdispatch, QoS and Audio Toolbox headers of macOS 11. */
#include <AudioToolbox/AudioToolbox.h>
#include <dispatch/dispatch.h>
#include <stdio.h>

/* Run one block on a queue of the system and wait for it. */
int main(void) {
  __block int done = 0;
  dispatch_queue_t q = dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0);
  dispatch_queue_t u = dispatch_get_global_queue(QOS_CLASS_UTILITY, 0);
  dispatch_group_t g = dispatch_group_create();
  AudioQueueRef aq = NULL;

  dispatch_group_async(g, q, ^{ done = 1; });
  dispatch_group_async(g, u, ^{ done += 1; });
  dispatch_group_wait(g, DISPATCH_TIME_FOREVER);
  dispatch_release(g);
  printf("%d %d\n", done, aq == NULL);
  return done ? 0 : 1;
}
