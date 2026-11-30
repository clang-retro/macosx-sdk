/*
 * DOMException.h: the names and codes of the exceptions of the Document
 * Object Model.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation and the W3C DOM
 * specifications.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The names of the exceptions that the DOM methods raise (Mac OS X 10.5
   and later). */
extern NSString * const DOMException AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const DOMRangeException AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const DOMEventException AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const DOMXPathException AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The codes of DOMException. */
enum DOMExceptionCode {
	DOM_INDEX_SIZE_ERR = 1,
	DOM_DOMSTRING_SIZE_ERR = 2,
	DOM_HIERARCHY_REQUEST_ERR = 3,
	DOM_WRONG_DOCUMENT_ERR = 4,
	DOM_INVALID_CHARACTER_ERR = 5,
	DOM_NO_DATA_ALLOWED_ERR = 6,
	DOM_NO_MODIFICATION_ALLOWED_ERR = 7,
	DOM_NOT_FOUND_ERR = 8,
	DOM_NOT_SUPPORTED_ERR = 9,
	DOM_INUSE_ATTRIBUTE_ERR = 10,
	DOM_INVALID_STATE_ERR = 11,
	DOM_SYNTAX_ERR = 12,
	DOM_INVALID_MODIFICATION_ERR = 13,
	DOM_NAMESPACE_ERR = 14,
	DOM_INVALID_ACCESS_ERR = 15
};

/* The codes of DOMRangeException. */
enum DOMRangeExceptionCode {
	DOM_BAD_BOUNDARYPOINTS_ERR = 1,
	DOM_INVALID_NODE_TYPE_ERR = 2
};

/* The codes of DOMEventException. */
enum DOMEventExceptionCode {
	DOM_UNSPECIFIED_EVENT_TYPE_ERR = 0
};

/* The codes of DOMXPathException. */
enum DOMXPathExceptionCode {
	DOM_INVALID_EXPRESSION_ERR = 51,
	DOM_TYPE_ERR = 52
};
