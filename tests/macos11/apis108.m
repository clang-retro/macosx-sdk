// Uses interfaces of Mac OS X 10.6 to 10.8: block methods, JSON, regular
// expressions, UUIDs, caches, AVFoundation and Core Location.
#import <AVFoundation/AVFoundation.h>
#import <AppKit/AppKit.h>
#import <CoreLocation/CoreLocation.h>
#import <Foundation/Foundation.h>

// Call one method or function of each interface and print the results.
int main(void) {
  @autoreleasepool {
    NSData *json = [@"{\"a\":[1,2,3]}" dataUsingEncoding:NSUTF8StringEncoding];
    NSDictionary *d = [NSJSONSerialization JSONObjectWithData:json options:0 error:NULL];
    __block NSInteger sum = 0;
    [d[@"a"] enumerateObjectsUsingBlock:^(id obj, NSUInteger idx, BOOL *stop) {
      sum += [obj integerValue];
    }];
    NSRegularExpression *re =
        [NSRegularExpression regularExpressionWithPattern:@"a+" options:0 error:NULL];
    NSUInteger n = [re numberOfMatchesInString:@"aa b aaa"
                                       options:0
                                         range:NSMakeRange(0, 8)];
    NSCache *cache = [[NSCache alloc] init];
    [cache setObject:[NSUUID UUID] forKey:@"id"];
    NSOperationQueue *q = [[NSOperationQueue alloc] init];
    [q addOperationWithBlock:^{
      sum++;
    }];
    [q waitUntilAllOperationsAreFinished];
    AVPlayer *player = [AVPlayer playerWithURL:[NSURL URLWithString:@"file:///x.mp4"]];
    CLLocation *where = [[CLLocation alloc] initWithLatitude:47.0 longitude:8.0];
    NSColor *c = [NSColor colorWithCalibratedRed:1 green:0 blue:0 alpha:1];
    NSLog(@"%ld %lu %@ %@ %@ %@", (long)sum, (unsigned long)n, [cache objectForKey:@"id"],
          player, where, c);
  }
  return 0;
}
