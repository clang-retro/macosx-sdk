/*
 * NEOnDemandRule.h: the rules that start and stop a VPN on demand.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NEDefines.h>

/* The action of a rule. */
enum {
	NEOnDemandRuleActionConnect = 1,
	NEOnDemandRuleActionDisconnect = 2,
	NEOnDemandRuleActionEvaluateConnection = 3,
	NEOnDemandRuleActionIgnore = 4
};
typedef NSInteger NEOnDemandRuleAction;

/* The interface type that a rule matches. */
enum {
	NEOnDemandRuleInterfaceTypeAny = 0,
	NEOnDemandRuleInterfaceTypeEthernet = 1,
	NEOnDemandRuleInterfaceTypeWiFi = 2,
	NEOnDemandRuleInterfaceTypeCellular = 3
};
typedef NSInteger NEOnDemandRuleInterfaceType;

/* The base class of the rules. */
@interface NEOnDemandRule : NSObject <NSSecureCoding, NSCopying>
@property (readonly) NEOnDemandRuleAction action;
@property (copy) NSArray *DNSSearchDomainMatch;
@property (copy) NSArray *DNSServerAddressMatch;
@property NEOnDemandRuleInterfaceType interfaceTypeMatch;
@property (copy) NSArray *SSIDMatch;
@property (copy) NSURL *probeURL;
@end

/* A rule that connects the VPN. */
@interface NEOnDemandRuleConnect : NEOnDemandRule
@end

/* A rule that disconnects the VPN. */
@interface NEOnDemandRuleDisconnect : NEOnDemandRule
@end

/* A rule that does not change the VPN. */
@interface NEOnDemandRuleIgnore : NEOnDemandRule
@end

/* A rule that looks at each connection. */
@interface NEOnDemandRuleEvaluateConnection : NEOnDemandRule
@property (copy) NSArray *connectionRules;
@end

/* What a connection rule does. */
enum {
	NEEvaluateConnectionRuleActionConnectIfNeeded = 1,
	NEEvaluateConnectionRuleActionNeverConnect = 2
};
typedef NSInteger NEEvaluateConnectionRuleAction;

/* A rule for the connections to a set of domains. */
@interface NEEvaluateConnectionRule : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithMatchDomains:(NSArray *)domains andAction:(NEEvaluateConnectionRuleAction)action;
@property (readonly) NEEvaluateConnectionRuleAction action;
@property (readonly) NSArray *matchDomains;
@property (copy) NSArray *useDNSServers;
@property (copy) NSURL *probeURL;
@end
