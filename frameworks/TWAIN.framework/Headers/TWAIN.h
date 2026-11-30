/*
 * TWAIN.h: the entry point of the TWAIN data source manager and the
 * basic TWAIN types that it takes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published TWAIN specification. Only the types of
 * DSM_Entry and a few codes are here; the full set of TWAIN capabilities
 * and messages is not.
 */
#ifndef __TWAIN_H__
#define __TWAIN_H__

#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(push, 2)

typedef char           TW_STR32[34];
typedef unsigned short TW_UINT16, *pTW_UINT16;
typedef unsigned long  TW_UINT32, *pTW_UINT32;
typedef short          TW_INT16, *pTW_INT16;
typedef long           TW_INT32, *pTW_INT32;
typedef void          *TW_MEMREF;

typedef struct {
    TW_UINT16 MajorNum;
    TW_UINT16 MinorNum;
    TW_UINT16 Language;
    TW_UINT16 Country;
    TW_STR32  Info;
} TW_VERSION, *pTW_VERSION;

typedef struct {
    TW_UINT32  Id;
    TW_VERSION Version;
    TW_UINT16  ProtocolMajor;
    TW_UINT16  ProtocolMinor;
    TW_UINT32  SupportedGroups;
    TW_STR32   Manufacturer;
    TW_STR32   ProductFamily;
    TW_STR32   ProductName;
} TW_IDENTITY, *pTW_IDENTITY;

#pragma pack(pop)

/* Data groups. */
#define DG_CONTROL   0x0001L
#define DG_IMAGE     0x0002L
#define DG_AUDIO     0x0004L

/* Return codes. */
#define TWRC_SUCCESS      0
#define TWRC_FAILURE      1
#define TWRC_CHECKSTATUS  2
#define TWRC_CANCEL       3
#define TWRC_DSEVENT      4
#define TWRC_NOTDSEVENT   5
#define TWRC_XFERDONE     6
#define TWRC_ENDOFLIST    7

TW_UINT16 DSM_Entry(pTW_IDENTITY pOrigin, pTW_IDENTITY pDest,
                    TW_UINT32 DG, TW_UINT16 DAT, TW_UINT16 MSG,
                    TW_MEMREF pData);

#ifdef __cplusplus
}
#endif

#endif /* __TWAIN_H__ */
