/*
 * InstallerState.h: the state of the installation that a plug-in can
 * read: the license, the target and the choices of the user.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Installer plug-in documentation.
 */
#import <Foundation/Foundation.h>

/* The keys of a choice dictionary. */
extern NSString *InstallerState_Choice_Identifier;
extern NSString *InstallerState_Choice_Installed;
extern NSString *InstallerState_Choice_CustomLocation;

@interface InstallerState : NSObject
{
@private
	id _private;
}
- (BOOL)licenseAgreed;
- (NSString *)licenseAgreedLanguage;
- (BOOL)installStarted;
- (BOOL)installSucceeded;
- (NSString *)targetVolumePath;
- (NSString *)targetPath;
- (NSArray *)choiceDictionaries;
- (NSDictionary *)choiceDictionaryForIdentifier:(NSString *)choiceIdentifier;
@end
