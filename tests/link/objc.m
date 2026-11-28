/* An Objective-C program that uses Foundation: a class, a string, the
 * collections and NS_DURING. tests/link-check.sh links it for each
 * release. */
#import <Foundation/Foundation.h>

/* A class with one counter. */
@interface Counter : NSObject {
  int count;
}
- (int)bump;
@end

@implementation Counter
/* bump: adds one to the counter and gives the new value. */
- (int)bump { return ++count; }
@end

/* main: uses each part once and gives 0 when all are correct. */
int main(void) {
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  Counter *c = [[Counter alloc] init];
  NSMutableArray *list = [NSMutableArray array];
  NSDictionary *d = [NSDictionary dictionaryWithObject:@"v" forKey:@"k"];
  volatile int fails = 0;

  [list addObject:[NSNumber numberWithInt:[c bump]]];
  if ([[list objectAtIndex:0] intValue] != 1) fails++;
  if (![[d objectForKey:@"k"] isEqualToString:@"v"]) fails++;
  NS_DURING
    [NSException raise:NSInvalidArgumentException format:@"bad %d", 7];
    fails++;
  NS_HANDLER
    if (![[localException reason] isEqualToString:@"bad 7"]) fails++;
  NS_ENDHANDLER
  printf("%s %s\n", [NSStringFromClass([c class]) UTF8String], fails ? "FAILED" : "passed");
  [c release];
  [pool release];
  return fails != 0;
}
