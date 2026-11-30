/*
 * dpsOpenStep.h: the Display PostScript context type, exceptions and
 * client functions of AppKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Display PostScript client library and
 * OpenStep documentation. Mac OS X has no Display PostScript server;
 * these names are there for old programs.
 */
#ifndef _APPKIT_DPSOPENSTEP_H
#define _APPKIT_DPSOPENSTEP_H

#import <AppKit/AppKitDefines.h>

#ifdef __OBJC__
@class NSString;
#else
typedef struct NSString NSString;
#endif

/* A Display PostScript context. */
typedef struct _t_DPSContextRec *DPSContext;

/* The names of the exceptions of the Display PostScript client. */
APPKIT_EXTERN NSString *DPSPostscriptErrorException;
APPKIT_EXTERN NSString *DPSNameTooLongException;
APPKIT_EXTERN NSString *DPSResultTagCheckException;
APPKIT_EXTERN NSString *DPSResultTypeCheckException;
APPKIT_EXTERN NSString *DPSInvalidContextException;
APPKIT_EXTERN NSString *DPSSelectException;
APPKIT_EXTERN NSString *DPSConnectionClosedException;
APPKIT_EXTERN NSString *DPSReadException;
APPKIT_EXTERN NSString *DPSWriteException;
APPKIT_EXTERN NSString *DPSInvalidFDException;
APPKIT_EXTERN NSString *DPSInvalidTEException;
APPKIT_EXTERN NSString *DPSInvalidPortException;
APPKIT_EXTERN NSString *DPSOutOfMemoryException;
APPKIT_EXTERN NSString *DPSCantConnectException;

/* Return the current context. */
APPKIT_EXTERN DPSContext DPSGetCurrentContext(void);

/* Give a user object index to the object on the operand stack, or remove it. */
APPKIT_EXTERN int DPSDefineUserObject(int index);
APPKIT_EXTERN void DPSUndefineUserObject(int index);

/* Return the name of an encoded name of a user name table. */
APPKIT_EXTERN const char *DPSNameFromTypeAndIndex(short type, int index);

/* Save and restore the graphics state of a context. */
APPKIT_EXTERN void DPSgsave(DPSContext ctxt);
APPKIT_EXTERN void DPSgrestore(DPSContext ctxt);

#endif /* _APPKIT_DPSOPENSTEP_H */
