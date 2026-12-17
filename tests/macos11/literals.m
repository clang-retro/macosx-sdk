// Uses Objective-C literals, subscripts, ARC and blocks. The clang of clang-retro/llvm
// makes the literals as constant objects of CoreFoundation
// (NSConstantArray, NSConstantIntegerNumber and the other classes).
#import <Foundation/Foundation.h>

// Make literals of each kind, then call a block that reads them.
int main(void) {
  @autoreleasepool {
    NSArray *empty = @[];
    NSDictionary *none = @{};
    NSArray *numbers = @[ @1, @2.5f, @3.25, @YES, @NO ];
    NSDictionary *names = @{@"one" : @1, @"two" : @2};
    __block NSUInteger count = 0;
    void (^add)(NSArray *) = ^(NSArray *a) {
      count += [a count];
    };
    add(empty);
    add(numbers);
    NSMutableDictionary *more = [names mutableCopy];
    more[@"three"] = numbers[0];
    NSLog(@"%lu %lu %@ %@", (unsigned long)count, (unsigned long)[none count],
          names[@"two"], more);
  }
  return 0;
}
