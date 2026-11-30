/*
 * NSSerialization.h: the old binary serialization of property lists
 * and of Objective-C types (obsolete; use NSPropertyListSerialization
 * or NSKeyedArchiver).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSData.h>

/* The object that writes and reads the objects in serialized data. */
@protocol NSObjCTypeSerializationCallBack
- (void)serializeObjectAt:(id *)object ofObjCType:(const char *)type intoData:(NSMutableData *)data;
- (void)deserializeObjectAt:(id *)object ofObjCType:(const char *)type fromData:(NSData *)data atCursor:(unsigned *)cursor;
@end

/* Add integers and typed data to mutable data. */
@interface NSMutableData (NSMutableDataSerialization)
- (void)serializeInt:(int)value;
- (void)serializeInts:(int *)intBuffer count:(unsigned)numInts;
- (void)serializeInt:(int)value atIndex:(unsigned)index;
- (void)serializeInts:(int *)intBuffer count:(unsigned)numInts atIndex:(unsigned)index;
- (void)serializeAlignedBytesLength:(unsigned)length;
- (void)serializeDataAt:(const void *)data ofObjCType:(const char *)type context:(id <NSObjCTypeSerializationCallBack>)callback;
@end

/* Read integers and typed data from data. */
@interface NSData (NSDataDeserialization)
- (unsigned)deserializeIntAtIndex:(unsigned)index;
- (void)deserializeInts:(int *)intBuffer count:(unsigned)numInts atIndex:(unsigned)index;
- (unsigned)deserializeIntAtCursor:(unsigned *)cursor;
- (void)deserializeInts:(int *)intBuffer count:(unsigned)numInts atCursor:(unsigned *)cursor;
- (unsigned)deserializeAlignedBytesLengthAtCursor:(unsigned *)cursor;
- (void)deserializeBytes:(void *)buffer length:(unsigned)bytes atCursor:(unsigned *)cursor;
- (void)deserializeDataAt:(void *)data ofObjCType:(const char *)type atCursor:(unsigned *)cursor context:(id <NSObjCTypeSerializationCallBack>)callback;
@end

/* Write a property list as serialized data. */
@interface NSSerializer : NSObject
+ (void)serializePropertyList:(id)aPropertyList intoData:(NSMutableData *)mdata;
+ (NSData *)serializePropertyList:(id)aPropertyList;
@end

/* Read a property list from serialized data. */
@interface NSDeserializer : NSObject
+ (id)deserializePropertyListFromData:(NSData *)data atCursor:(unsigned *)cursor mutableContainers:(BOOL)mut;
+ (id)deserializePropertyListLazilyFromData:(NSData *)data atCursor:(unsigned *)cursor length:(unsigned)length mutableContainers:(BOOL)mut;
+ (id)deserializePropertyListFromData:(NSData *)serialization mutableContainers:(BOOL)mut;
@end
