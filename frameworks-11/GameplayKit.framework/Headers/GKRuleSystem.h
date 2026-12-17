/*
 * GKRuleSystem.h: a system of rules that makes facts from a state.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameplayKit documentation.
 */
#import <GameplayKit/GameplayKitBase.h>

@class GKRule;

@interface GKRuleSystem : NSObject
- (instancetype)init;
- (void)evaluate;
@property (nonatomic, retain, readonly) NSMutableDictionary *state;
@property (nonatomic, retain, readonly) NSArray *rules;
- (void)addRule:(GKRule *)rule;
- (void)addRulesFromArray:(NSArray *)rules;
- (void)removeAllRules;
@property (nonatomic, retain, readonly) NSArray *agenda;
@property (nonatomic, retain, readonly) NSArray *executed;
@property (nonatomic, retain, readonly) NSSet *facts;
- (float)gradeForFact:(id <NSObject>)fact;
- (float)minimumGradeForFacts:(NSArray *)facts;
- (float)maximumGradeForFacts:(NSArray *)facts;
- (void)assertFact:(id <NSObject>)fact;
- (void)assertFact:(id <NSObject>)fact grade:(float)grade;
- (void)retractFact:(id <NSObject>)fact;
- (void)retractFact:(id <NSObject>)fact grade:(float)grade;
- (void)reset;
@end

/* A rule: a test and an action. */
@interface GKRule : NSObject
@property (nonatomic, assign) NSInteger salience;
- (BOOL)evaluatePredicateWithSystem:(GKRuleSystem *)system;
- (void)performActionWithSystem:(GKRuleSystem *)system;
+ (instancetype)ruleWithPredicate:(NSPredicate *)predicate assertingFact:(id <NSObject>)fact
		grade:(float)grade;
+ (instancetype)ruleWithPredicate:(NSPredicate *)predicate retractingFact:(id <NSObject>)fact
		grade:(float)grade;
+ (instancetype)ruleWithBlockPredicate:(BOOL (^)(GKRuleSystem *))predicate
		action:(void (^)(GKRuleSystem *))action;
@end
