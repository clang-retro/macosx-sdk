/*
 * DOMCSS.h: the CSS classes of the Document Object Model (DOM Level 2
 * CSS).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation and the W3C DOM
 * Level 2 Style specification.
 */
#import <WebKit/DOMCore.h>
#import <WebKit/DOMStylesheets.h>
#import <AppKit/NSColor.h>

@class DOMCSSRule;
@class DOMCSSRuleList;
@class DOMCSSStyleDeclaration;
@class DOMCSSStyleSheet;
@class DOMCSSValue;
@class DOMCounter;
@class DOMRGBColor;
@class DOMRect;

/* The types of CSS rules. */
enum {
	DOM_UNKNOWN_RULE = 0,
	DOM_STYLE_RULE = 1,
	DOM_CHARSET_RULE = 2,
	DOM_IMPORT_RULE = 3,
	DOM_MEDIA_RULE = 4,
	DOM_FONT_FACE_RULE = 5,
	DOM_PAGE_RULE = 6
};

/* The types of CSS values. */
enum {
	DOM_CSS_INHERIT = 0,
	DOM_CSS_PRIMITIVE_VALUE = 1,
	DOM_CSS_VALUE_LIST = 2,
	DOM_CSS_CUSTOM = 3
};

/* The types of CSS primitive values. */
enum {
	DOM_CSS_UNKNOWN = 0,
	DOM_CSS_NUMBER = 1,
	DOM_CSS_PERCENTAGE = 2,
	DOM_CSS_EMS = 3,
	DOM_CSS_EXS = 4,
	DOM_CSS_PX = 5,
	DOM_CSS_CM = 6,
	DOM_CSS_MM = 7,
	DOM_CSS_IN = 8,
	DOM_CSS_PT = 9,
	DOM_CSS_PC = 10,
	DOM_CSS_DEG = 11,
	DOM_CSS_RAD = 12,
	DOM_CSS_GRAD = 13,
	DOM_CSS_MS = 14,
	DOM_CSS_S = 15,
	DOM_CSS_HZ = 16,
	DOM_CSS_KHZ = 17,
	DOM_CSS_DIMENSION = 18,
	DOM_CSS_STRING = 19,
	DOM_CSS_URI = 20,
	DOM_CSS_IDENT = 21,
	DOM_CSS_ATTR = 22,
	DOM_CSS_COUNTER = 23,
	DOM_CSS_RECT = 24,
	DOM_CSS_RGBCOLOR = 25
};

@interface DOMCSSStyleSheet : DOMStyleSheet
- (DOMCSSRule *)ownerRule;
- (DOMCSSRuleList *)cssRules;
- (unsigned long)insertRule:(NSString *)rule :(unsigned long)index;
- (void)deleteRule:(unsigned long)index;
@end

@interface DOMCSSRuleList : DOMObject
- (unsigned long)length;
- (DOMCSSRule *)item:(unsigned long)index;
@end

@interface DOMCSSRule : DOMObject
- (unsigned short)type;
- (NSString *)cssText;
- (void)setCssText:(NSString *)cssText;
- (DOMCSSStyleSheet *)parentStyleSheet;
- (DOMCSSRule *)parentRule;
@end

@interface DOMCSSStyleRule : DOMCSSRule
- (NSString *)selectorText;
- (void)setSelectorText:(NSString *)selectorText;
- (DOMCSSStyleDeclaration *)style;
@end

@interface DOMCSSMediaRule : DOMCSSRule
- (DOMMediaList *)media;
- (DOMCSSRuleList *)cssRules;
- (unsigned long)insertRule:(NSString *)rule :(unsigned long)index;
- (void)deleteRule:(unsigned long)index;
@end

@interface DOMCSSFontFaceRule : DOMCSSRule
- (DOMCSSStyleDeclaration *)style;
@end

@interface DOMCSSPageRule : DOMCSSRule
- (NSString *)selectorText;
- (void)setSelectorText:(NSString *)selectorText;
- (DOMCSSStyleDeclaration *)style;
@end

@interface DOMCSSImportRule : DOMCSSRule
- (NSString *)href;
- (DOMMediaList *)media;
- (DOMCSSStyleSheet *)styleSheet;
@end

@interface DOMCSSCharsetRule : DOMCSSRule
- (NSString *)encoding;
@end

@interface DOMCSSUnknownRule : DOMCSSRule
@end

@interface DOMCSSStyleDeclaration : DOMObject
- (NSString *)cssText;
- (void)setCssText:(NSString *)cssText;
- (NSString *)getPropertyValue:(NSString *)propertyName;
- (DOMCSSValue *)getPropertyCSSValue:(NSString *)propertyName;
- (NSString *)removeProperty:(NSString *)propertyName;
- (NSString *)getPropertyPriority:(NSString *)propertyName;
- (void)setProperty:(NSString *)propertyName :(NSString *)value :(NSString *)priority;
- (unsigned long)length;
- (NSString *)item:(unsigned long)index;
- (DOMCSSRule *)parentRule;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setProperty:(NSString *)propertyName value:(NSString *)value priority:(NSString *)priority AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMCSSValue : DOMObject
- (NSString *)cssText;
- (void)setCssText:(NSString *)cssText;
- (unsigned short)cssValueType;
@end

@interface DOMCSSPrimitiveValue : DOMCSSValue
- (unsigned short)primitiveType;
- (void)setFloatValue:(unsigned short)unitType :(float)floatValue;
- (float)getFloatValue:(unsigned short)unitType;
- (void)setStringValue:(unsigned short)stringType :(NSString *)stringValue;
- (NSString *)getStringValue;
- (DOMCounter *)getCounterValue;
- (DOMRect *)getRectValue;
- (DOMRGBColor *)getRGBColorValue;
@end

@interface DOMCSSValueList : DOMCSSValue
- (unsigned long)length;
- (DOMCSSValue *)item:(unsigned long)index;
@end

@interface DOMRGBColor : DOMObject
- (DOMCSSPrimitiveValue *)red;
- (DOMCSSPrimitiveValue *)green;
- (DOMCSSPrimitiveValue *)blue;
@end

@interface DOMRect : DOMObject
- (DOMCSSPrimitiveValue *)top;
- (DOMCSSPrimitiveValue *)right;
- (DOMCSSPrimitiveValue *)bottom;
- (DOMCSSPrimitiveValue *)left;
@end

@interface DOMCounter : DOMObject
- (NSString *)identifier;
- (NSString *)listStyle;
- (NSString *)separator;
@end

@interface DOMRGBColor (DOMRGBColorExtensions)
- (NSColor *)color;
@end

@interface DOMDocument (DOMDocumentCSS)
- (DOMCSSStyleDeclaration *)getOverrideStyle:(DOMElement *)element :(NSString *)pseudoElement;
- (DOMCSSStyleDeclaration *)getComputedStyle:(DOMElement *)element :(NSString *)pseudoElement;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (DOMCSSStyleDeclaration *)getOverrideStyle:(DOMElement *)element pseudoElement:(NSString *)pseudoElement AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (DOMCSSStyleDeclaration *)getComputedStyle:(DOMElement *)element pseudoElement:(NSString *)pseudoElement AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

@interface DOMElement (DOMElementCSSInlineStyle)
- (DOMCSSStyleDeclaration *)style;
@end

@interface DOMImplementation (DOMImplementationCSS)
- (DOMCSSStyleSheet *)createCSSStyleSheet:(NSString *)title :(NSString *)media;
@end
