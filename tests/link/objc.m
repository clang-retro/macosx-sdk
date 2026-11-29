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
  {
    /* The value, formatter, coder and URL classes of Foundation. */
    NSScanner *scan = [NSScanner scannerWithString:@"12 ab"];
    int n = 0;
    NSDecimalNumber *dn = [NSDecimalNumber decimalNumberWithString:@"1.5"];
    NSData *archive = [NSArchiver archivedDataWithRootObject:list];
    NSURL *url = [NSURL URLWithString:@"http://example.com/a"];
    NSCharacterSet *digits = [NSCharacterSet decimalDigitCharacterSet];
    NSMapTable *map = NSCreateMapTable(NSObjectMapKeyCallBacks, NSObjectMapValueCallBacks, 4);
    NSHashTable *hash = NSCreateHashTable(NSObjectHashCallBacks, 4);
    NSFormatter *fmt = [[NSDateFormatter alloc] initWithDateFormat:@"%Y" allowNaturalLanguage:NO];
    NSCalendarDate *cd = [NSCalendarDate calendarDate];
    if (![scan scanInt:&n] || n != 12) fails++;
    if ([dn doubleValue] != 1.5) fails++;
    if ([[NSUnarchiver unarchiveObjectWithData:archive] count] != 1) fails++;
    if (![[url host] isEqualToString:@"example.com"]) fails++;
    if (![digits characterIsMember:'7']) fails++;
    NSMapInsert(map, @"k", @"v");
    if (NSMapGet(map, @"k") == NULL) fails++;
    NSFreeMapTable(map);
    NSHashInsert(hash, @"k");
    if (NSCountHashTable(hash) != 1) fails++;
    NSFreeHashTable(hash);
    if ([fmt stringForObjectValue:cd] == nil) fails++;
    [fmt release];
    if ([[NSUserDefaults standardUserDefaults] objectForKey:@"retro-none"] != nil) fails++;
    if (NSSwapBigIntToHost(NSSwapHostIntToBig(5)) != 5) fails++;
    if ([[NSTimeZone timeZoneForSecondsFromGMT:0] secondsFromGMT] != 0) fails++;
  }
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
  {
    NSData *keyed = [NSKeyedArchiver archivedDataWithRootObject:d];
    if (![[[NSKeyedUnarchiver unarchiveObjectWithData:keyed] objectForKey:@"k"] isEqual:@"v"]) fails++;
    (void)[NSPropertyListSerialization dataFromPropertyList:d format:NSPropertyListXMLFormat_v1_0 errorDescription:NULL];
  }
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
  {
    NSMutableIndexSet *set = [NSMutableIndexSet indexSet];
    NSError *err = [NSError errorWithDomain:NSPOSIXErrorDomain code:2 userInfo:nil];
    NSSortDescriptor *sd = [[NSSortDescriptor alloc] initWithKey:@"self" ascending:YES];
    [set addIndexesInRange:NSMakeRange(2, 3)];
    if ([set count] != 3 || [set firstIndex] != 2) fails++;
    if ([err code] != 2 || [NSLocalizedDescriptionKey length] == 0) fails++;
    if ([[list sortedArrayUsingDescriptors:[NSArray arrayWithObject:sd]] count] != 1) fails++;
    [sd release];
    (void)[NSValueTransformer valueTransformerForName:NSNegateBooleanTransformerName];
  }
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
  {
    NSCalendar *cal = [NSCalendar currentCalendar];
    NSDateComponents *comps = [cal components:NSYearCalendarUnit fromDate:[NSDate date]];
    NSNumberFormatter *nf = [[NSNumberFormatter alloc] init];
    NSLocale *loc = [NSLocale currentLocale];
    NSAffineTransform *xf = [NSAffineTransform transform];
    NSIndexPath *ip = [NSIndexPath indexPathWithIndex:3];
    [nf setNumberStyle:NSNumberFormatterDecimalStyle];
    if ([comps year] < 2000 || [nf stringFromNumber:[NSNumber numberWithInt:5]] == nil) fails++;
    if ([loc objectForKey:NSLocaleIdentifier] == nil || [ip length] != 1) fails++;
    [xf translateXBy:1 yBy:2];
    if ([xf transformPoint:NSMakePoint(0, 0)].y != 2) fails++;
    [nf release];
  }
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
  {
    NSPointerArray *pa = [NSPointerArray pointerArrayWithStrongObjects];
    NSMapTable *mt = [NSMapTable mapTableWithStrongToStrongObjects];
    [pa addPointer:c];
    [mt setObject:@"v" forKey:@"k"];
    if ([pa count] != 1 || [mt count] != 1) fails++;
  }
#endif
  printf("%s %s\n", [NSStringFromClass([c class]) UTF8String], fails ? "FAILED" : "passed");
  [c release];
  [pool release];
  return fails != 0;
}
