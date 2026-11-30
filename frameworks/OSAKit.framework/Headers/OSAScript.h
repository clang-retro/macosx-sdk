/*
 * OSAScript.h: a script of an OSA language: compile, run and save it (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published OSA Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <OSAKit/OSALanguage.h>

@class OSAScriptPrivate;

/* The keys of the error information dictionaries. */
extern NSString * const OSAScriptErrorMessage;
extern NSString * const OSAScriptErrorNumber;
extern NSString * const OSAScriptErrorAppName;
extern NSString * const OSAScriptErrorBriefMessage;
extern NSString * const OSAScriptErrorRange;

/* The storage types of writeToURL:ofType:error:. */
extern NSString * const OSAStorageScriptType;
extern NSString * const OSAStorageScriptBundleType;
extern NSString * const OSAStorageApplicationType;
extern NSString * const OSAStorageApplicationBundleType;
extern NSString * const OSAStorageTextType;

/* The storage options (bit masks). */
typedef enum {
	OSANull = 0x00000000,
	OSAPreventGetSource = 0x00000001,
	OSACompileIntoContext = 0x00000002,
	OSADontSetScriptLocation = 0x01000000,
	OSAStayOpenApplet = 0x10000000,
	OSAShowStartupScreen = 0x20000000
} OSAStorageOptions;

@interface OSAScript : NSObject <NSCopying>
{
@private
	OSAScriptPrivate *_private;
	void *_retro_OSAScript_reserved[6];
}
- (id)initWithSource:(NSString *)source;
- (id)initWithSource:(NSString *)source language:(OSALanguage *)language;
- (id)initWithContentsOfURL:(NSURL *)url error:(NSDictionary **)errorInfo;
- (id)initWithContentsOfURL:(NSURL *)url language:(OSALanguage *)language error:(NSDictionary **)errorInfo;
- (id)initWithCompiledData:(NSData *)data error:(NSDictionary **)errorInfo;

- (NSString *)source;
- (NSURL *)url;
- (OSALanguage *)language;
- (void)setLanguage:(OSALanguage *)language;
- (BOOL)isCompiled;

/* Compile and run. */
- (BOOL)compileAndReturnError:(NSDictionary **)errorInfo;
- (NSAppleEventDescriptor *)executeAndReturnError:(NSDictionary **)errorInfo;
- (NSAppleEventDescriptor *)executeAppleEvent:(NSAppleEventDescriptor *)event error:(NSDictionary **)errorInfo;
- (NSAppleEventDescriptor *)executeAndReturnDisplayValue:(NSAttributedString **)displayValue error:(NSDictionary **)errorInfo;
- (NSAppleEventDescriptor *)executeHandlerWithName:(NSString *)name arguments:(NSArray *)arguments error:(NSDictionary **)errorInfo;

/* Styled source. */
- (NSAttributedString *)richTextSource;
- (NSAttributedString *)richTextFromDescriptor:(NSAppleEventDescriptor *)descriptor;

/* Save. */
- (BOOL)writeToURL:(NSURL *)url ofType:(NSString *)type error:(NSDictionary **)errorInfo;
- (BOOL)writeToURL:(NSURL *)url ofType:(NSString *)type usingStorageOptions:(OSAStorageOptions)storageOptions error:(NSDictionary **)errorInfo;
- (NSData *)compiledDataForType:(NSString *)type usingStorageOptions:(OSAStorageOptions)storageOptions error:(NSDictionary **)errorInfo;
@end
