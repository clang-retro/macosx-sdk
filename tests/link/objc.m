/* An Objective-C program that uses Foundation: a class, a string, the
 * collections and NS_DURING. tests/link-check.sh links it for each
 * release. */
#import <Foundation/Foundation.h>
#include <stdlib.h>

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
  {
    /* The file, bundle, thread, lock, timer, task and port classes. */
    NSFileManager *fm = [NSFileManager defaultManager];
    NSFileHandle *null = [NSFileHandle fileHandleWithNullDevice];
    NSBundle *main = [NSBundle mainBundle];
    NSLock *lock = [[NSLock alloc] init];
    NSRecursiveLock *rlock = [[NSRecursiveLock alloc] init];
    NSTimer *timer = [NSTimer timerWithTimeInterval:1 target:c selector:@selector(bump) userInfo:nil repeats:NO];
    NSTask *task = [[NSTask alloc] init];
    NSPort *port = [NSPort port];
    NSUndoManager *undo = [[NSUndoManager alloc] init];
    NSArray *dirs = NSSearchPathForDirectoriesInDomains(NSLibraryDirectory, NSUserDomainMask, YES);
    NSNotificationQueue *queue = [NSNotificationQueue defaultQueue];
    NSPipe *pipe = [NSPipe pipe];
    if (![fm fileExistsAtPath:@"/"] || [null fileDescriptor] < 0) fails++;
    if (main == nil || [NSThread currentThread] == nil) fails++;
    [lock lock];
    [lock unlock];
    [rlock lock];
    [rlock lock];
    [rlock unlock];
    [rlock unlock];
    if (![timer isValid] || [dirs count] == 0 || queue == nil || pipe == nil) fails++;
    [timer invalidate];
    [task setLaunchPath:@"/usr/bin/true"];
    if (![[task launchPath] isEqualToString:@"/usr/bin/true"] || port == nil) fails++;
    [undo disableUndoRegistration];
    if ([undo isUndoRegistrationEnabled] || [NSHost currentHost] == nil) fails++;
    [undo release];
    [task release];
    [lock release];
    [rlock release];
    (void)[NSDistributedNotificationCenter defaultCenter];
    (void)[NSPortNameServer systemDefaultPortNameServer];
    (void)[[NSDictionary dictionary] fileSize];
    if ([NSFileType length] == 0 || NSFoundationVersionNumber < 1) fails++;
  }
  {
    NSProtocolChecker *pc = [NSProtocolChecker protocolCheckerWithTarget:d protocol:@protocol(NSCopying)];
    if ([pc target] != d || [NSConnectionReplyMode length] == 0) fails++;
    (void)[NSConnection defaultConnection];
    (void)[NSURLHandle cachedHandleForURL:[NSURL URLWithString:@"file:///"]];
    (void)[NSPortCoder class];
    (void)[NSDistantObject class];
  }
  {
    NSAppleEventDescriptor *ae = [NSAppleEventDescriptor descriptorWithInt32:5];
    if ([ae int32Value] != 5 || [ae descriptorType] != typeSInt32) fails++;
    (void)[NSAppleEventManager sharedAppleEventManager];
    (void)[NSClassDescription classDescriptionForClass:[Counter class]];
    (void)[NSSpellServer class];
  }
  {
    NSScriptObjectSpecifier *spec = [[NSIndexSpecifier alloc] initWithContainerClassDescription:nil containerSpecifier:nil key:@"items" index:2];
    NSScriptWhoseTest *wt = [[NSLogicalTest alloc] initAndTestWithTests:[NSArray array]];
    if ([(NSIndexSpecifier *)spec index] != 2 || ![[spec key] isEqual:@"items"]) fails++;
    if (![@"a" isEqualTo:@"a"]) fails++;
    (void)[NSScriptSuiteRegistry class];
    (void)[NSScriptCoercionHandler sharedCoercionHandler];
    (void)[NSScriptExecutionContext sharedScriptExecutionContext];
    (void)[NSSetCommand class];
    [wt release];
    [spec release];
  }
  {
    if (NSHFSTypeCodeFromFileType(NSFileTypeForHFSTypeCode('TEXT')) != 'TEXT') fails++;
  }
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
  {
    NSAppleScript *as = [[NSAppleScript alloc] initWithSource:@"return 1"];
    if ([[as source] length] != 8) fails++;
    [as release];
  }
  {
    NSData *keyed = [NSKeyedArchiver archivedDataWithRootObject:d];
    if (![[[NSKeyedUnarchiver unarchiveObjectWithData:keyed] objectForKey:@"k"] isEqual:@"v"]) fails++;
    (void)[NSPropertyListSerialization dataFromPropertyList:d format:NSPropertyListXMLFormat_v1_0 errorDescription:NULL];
  }
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
  {
    NSNetServiceBrowser *b = [[NSNetServiceBrowser alloc] init];
    [b release];
    if ([NSNetServicesErrorDomain length] == 0) fails++;
  }
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
  {
    {
      NSXMLParser *xp = [[NSXMLParser alloc] initWithData:[@"<a/>" dataUsingEncoding:NSUTF8StringEncoding]];
      if (![xp parse] || [NSXMLParserErrorDomain length] == 0) fails++;
      [xp release];
    }
    {
      NSURL *u = [NSURL URLWithString:@"http://localhost/"];
      NSMutableURLRequest *req = [NSMutableURLRequest requestWithURL:u];
      Counter *kc = [[Counter alloc] init];
      [req setHTTPMethod:@"HEAD"];
      if (![[req HTTPMethod] isEqual:@"HEAD"]) fails++;
      (void)[NSURLCache sharedURLCache];
      (void)[NSHTTPCookieStorage sharedHTTPCookieStorage];
      (void)[NSURLCredentialStorage sharedCredentialStorage];
      if ([NSURLErrorDomain length] == 0 || [NSKeyValueChangeNewKey length] == 0) fails++;
      [kc addObserver:d forKeyPath:@"count" options:NSKeyValueObservingOptionNew context:NULL];
      [kc removeObserver:d forKeyPath:@"count"];
      [kc setValue:[NSNumber numberWithInt:3] forKey:@"count"];
      if ([[kc valueForKey:@"count"] intValue] != 3) fails++;
      [kc release];
    }
    NSMutableIndexSet *set = [NSMutableIndexSet indexSet];
    NSError *err = [NSError errorWithDomain:NSPOSIXErrorDomain code:2 userInfo:nil];
    NSSortDescriptor *sd = [[NSSortDescriptor alloc] initWithKey:@"self" ascending:YES];
    [set addIndexesInRange:NSMakeRange(2, 3)];
    if ([set count] != 3 || [set firstIndex] != 2) fails++;
    if ([err code] != 2 || [NSLocalizedDescriptionKey length] == 0) fails++;
    if ([[list sortedArrayUsingDescriptors:[NSArray arrayWithObject:sd]] count] != 1) fails++;
    [sd release];
    (void)[NSValueTransformer valueTransformerForName:NSNegateBooleanTransformerName];
    {
      NSInputStream *in = [NSInputStream inputStreamWithData:[NSData data]];
      [in open];
      if ([in streamStatus] == NSStreamStatusNotOpen) fails++;
      [in close];
    }
  }
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
  {
    void *mem = NSAllocateCollectable(16, 0);
    if (mem == NULL) fails++;
    free(mem);
  }
  {
    NSPredicate *pr = [NSPredicate predicateWithFormat:@"length > 1"];
    NSXMLElement *el = [NSXMLElement elementWithName:@"a" stringValue:@"b"];
    NSXMLDocument *doc = [[NSXMLDocument alloc] initWithRootElement:el];
    NSMetadataQuery *mq = [[NSMetadataQuery alloc] init];
    if (![pr evaluateWithObject:@"ab"]) fails++;
    if ([[list filteredArrayUsingPredicate:[NSCompoundPredicate notPredicateWithSubpredicate:pr]] count] != 1) fails++;
    if ([[NSExpression expressionForKeyPath:@"length"] expressionType] != NSKeyPathExpressionType) fails++;
    if (![[[doc rootElement] stringValue] isEqual:@"b"] || [el kind] != NSXMLElementKind) fails++;
    [doc release];
    [mq release];
  }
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
    CFStringRef cfs = CFStringCreateWithCString(NULL, "gc", kCFStringEncodingASCII);
    id gs = NSMakeCollectable(cfs);
    if ([gs length] != 2) fails++;
    [gs release];
  }
  {
    NSOperationQueue *q = [[NSOperationQueue alloc] init];
    NSInvocationOperation *op = [[NSInvocationOperation alloc] initWithTarget:list selector:@selector(count) object:nil];
    [q addOperation:op];
    [q waitUntilAllOperationsAreFinished];
    if (![op isFinished]) fails++;
    [op release];
    [q release];
    (void)[NSGarbageCollector defaultCollector];
  }
  {
    NSPointerArray *pa = [NSPointerArray pointerArrayWithStrongObjects];
    NSMapTable *mt = [NSMapTable mapTableWithStrongToStrongObjects];
    [pa addPointer:c];
    [mt setObject:@"v" forKey:@"k"];
    if ([pa count] != 1 || [mt count] != 1) fails++;
    if (![NSThread isMainThread] || [NSRunLoopCommonModes length] == 0) fails++;
  }
#endif
  {
    /* The old serialization of property lists. */
    NSData *ser = [NSSerializer serializePropertyList:[NSArray arrayWithObject:@"s"]];
#ifdef NSINTEGER_DEFINED
    NSUInteger cursor = 0;
#else
    unsigned cursor = 0;
#endif
    id back = [NSDeserializer deserializePropertyListFromData:ser atCursor:&cursor mutableContainers:NO];
    if (ser == nil || [back count] != 1) fails++;
  }
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
  if (NSURLAuthenticationMethodNTLM == nil || NSURLAuthenticationMethodNegotiate == nil) fails++;
#endif
  printf("%s %s\n", [NSStringFromClass([c class]) UTF8String], fails ? "FAILED" : "passed");
  [c release];
  [pool release];
  return fails != 0;
}
