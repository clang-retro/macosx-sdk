/*
 * NLTagScheme.h: the tag schemes and the tags of Natural Language.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Natural Language documentation.
 */
#ifndef NLTagScheme_h
#define NLTagScheme_h

#import <NaturalLanguage/NLLanguage.h>

/* A kind of linguistic information. */
typedef NSString *NLTagScheme;
NL_EXTERN NLTagScheme const NLTagSchemeTokenType;
NL_EXTERN NLTagScheme const NLTagSchemeLexicalClass;
NL_EXTERN NLTagScheme const NLTagSchemeNameType;
NL_EXTERN NLTagScheme const NLTagSchemeNameTypeOrLexicalClass;
NL_EXTERN NLTagScheme const NLTagSchemeLemma;
NL_EXTERN NLTagScheme const NLTagSchemeLanguage;
NL_EXTERN NLTagScheme const NLTagSchemeScript;

/* A tag of a token. */
typedef NSString *NLTag;
NL_EXTERN NLTag const NLTagWord;
NL_EXTERN NLTag const NLTagPunctuation;
NL_EXTERN NLTag const NLTagWhitespace;
NL_EXTERN NLTag const NLTagOther;
NL_EXTERN NLTag const NLTagNoun;
NL_EXTERN NLTag const NLTagVerb;
NL_EXTERN NLTag const NLTagAdjective;
NL_EXTERN NLTag const NLTagAdverb;
NL_EXTERN NLTag const NLTagPronoun;
NL_EXTERN NLTag const NLTagDeterminer;
NL_EXTERN NLTag const NLTagParticle;
NL_EXTERN NLTag const NLTagPreposition;
NL_EXTERN NLTag const NLTagNumber;
NL_EXTERN NLTag const NLTagConjunction;
NL_EXTERN NLTag const NLTagInterjection;
NL_EXTERN NLTag const NLTagClassifier;
NL_EXTERN NLTag const NLTagIdiom;
NL_EXTERN NLTag const NLTagOtherWord;
NL_EXTERN NLTag const NLTagSentenceTerminator;
NL_EXTERN NLTag const NLTagOpenQuote;
NL_EXTERN NLTag const NLTagCloseQuote;
NL_EXTERN NLTag const NLTagOpenParenthesis;
NL_EXTERN NLTag const NLTagCloseParenthesis;
NL_EXTERN NLTag const NLTagWordJoiner;
NL_EXTERN NLTag const NLTagDash;
NL_EXTERN NLTag const NLTagOtherPunctuation;
NL_EXTERN NLTag const NLTagParagraphBreak;
NL_EXTERN NLTag const NLTagOtherWhitespace;
NL_EXTERN NLTag const NLTagPersonalName;
NL_EXTERN NLTag const NLTagPlaceName;
NL_EXTERN NLTag const NLTagOrganizationName;

#endif
