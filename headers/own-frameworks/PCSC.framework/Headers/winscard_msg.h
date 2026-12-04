/*
 * winscard_msg.h: the messages between the PC/SC Lite library and the
 * pcscd server (Mac OS X 10.1).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PC/SC Lite documentation.
 *
 * Only the PCSC framework of Mac OS X 10.1 has these interfaces. For a
 * later release, this header declares nothing.
 */
#ifndef __winscard_msg_h__
#define __winscard_msg_h__

#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020

#include <time.h>
#include <PCSC/wintypes.h>
#include <PCSC/pcsclite.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A message in the shared memory segment. */
typedef struct rxSharedSegment {
	unsigned int mtype;
	unsigned int user_id;
	unsigned int group_id;
	unsigned int command;
	unsigned int request_id;
	time_t date;
	unsigned char data[PCSCLITE_MAX_MESSAGE_SIZE];
} sharedSegmentMsg, *psharedSegmentMsg;

/* The commands of a message. */
enum pcsc_msg_commands {
	CMD_FAILED = -1,
	CMD_SERVER_DIED = -2,
	CMD_CLIENT_DIED = -3,
	CMD_READER_EVENT = -4,
	SCARD_ESTABLISH_CONTEXT = 1,
	SCARD_RELEASE_CONTEXT = 2,
	SCARD_LIST_READERS = 3,
	SCARD_CONNECT = 4,
	SCARD_RECONNECT = 5,
	SCARD_DISCONNECT = 6,
	SCARD_BEGIN_TRANSACTION = 7,
	SCARD_END_TRANSACTION = 8,
	SCARD_TRANSMIT = 9,
	SCARD_CONTROL = 10,
	SCARD_STATUS = 11,
	SCARD_GET_STATUS_CHANGE = 12,
	SCARD_CANCEL = 13,
	SCARD_CANCEL_TRANSACTION = 14
};

/* The data of a message from a client. */
struct client_struct {
	SCARDCONTEXT hContext;
};
typedef struct client_struct client_struct;

/* The data of SCARD_ESTABLISH_CONTEXT. */
struct establish_struct {
	DWORD dwScope;
	SCARDCONTEXT phContext;
	LONG rv;
};
typedef struct establish_struct establish_struct;

/* The data of SCARD_RELEASE_CONTEXT. */
struct release_struct {
	SCARDCONTEXT hContext;
	LONG rv;
};
typedef struct release_struct release_struct;

/* The data of SCARD_CONNECT. */
struct connect_struct {
	SCARDCONTEXT hContext;
	char szReader[MAX_READERNAME];
	DWORD dwShareMode;
	DWORD dwPreferredProtocols;
	SCARDHANDLE phCard;
	DWORD pdwActiveProtocol;
	LONG rv;
};
typedef struct connect_struct connect_struct;

/* The data of SCARD_RECONNECT. */
struct reconnect_struct {
	SCARDHANDLE hCard;
	DWORD dwShareMode;
	DWORD dwPreferredProtocols;
	DWORD dwInitialization;
	DWORD pdwActiveProtocol;
	LONG rv;
};
typedef struct reconnect_struct reconnect_struct;

/* The data of SCARD_DISCONNECT. */
struct disconnect_struct {
	SCARDHANDLE hCard;
	DWORD dwDisposition;
	LONG rv;
};
typedef struct disconnect_struct disconnect_struct;

/* The data of SCARD_BEGIN_TRANSACTION. */
struct begin_struct {
	SCARDHANDLE hCard;
	LONG rv;
};
typedef struct begin_struct begin_struct;

/* The data of SCARD_END_TRANSACTION. */
struct end_struct {
	SCARDHANDLE hCard;
	DWORD dwDisposition;
	LONG rv;
};
typedef struct end_struct end_struct;

/* The data of SCARD_CANCEL. */
struct cancel_struct {
	SCARDHANDLE hCard;
	LONG rv;
};
typedef struct cancel_struct cancel_struct;

/* The data of SCARD_TRANSMIT. */
struct transmit_struct {
	SCARDHANDLE hCard;
	SCARD_IO_REQUEST pioSendPci;
	UCHAR pbSendBuffer[MAX_BUFFER_SIZE];
	DWORD cbSendLength;
	SCARD_IO_REQUEST pioRecvPci;
	BYTE pbRecvBuffer[MAX_BUFFER_SIZE];
	DWORD pcbRecvLength;
	LONG rv;
};
typedef struct transmit_struct transmit_struct;

/* Makes the shared memory segment. */
int SHMInitializeSharedSegment();
/* Makes the locks of a client. */
int SHMClientSetupLocks();
/* Locks the segment for a client. */
int SHMClientLock();
/* Unlocks the segment for a client. */
int SHMClientUnlock();
/* Writes a message from a client, with a time-out. */
int SHMClientWrite(psharedSegmentMsg msg, int timeout);
/* Reads a message for a client, with a time-out. */
int SHMClientRead(psharedSegmentMsg msg, int timeout);
/* Writes a message from the server, with a time-out. */
int SHMServerWrite(psharedSegmentMsg msg, int timeout);
/* Reads a message for the server, with a time-out. */
int SHMServerRead(psharedSegmentMsg msg, int timeout);
/* Puts a message in the receive area. */
int SHMMessageToRX(psharedSegmentMsg msg, int timeout);
/* Gets a message from the receive area. */
int SHMMessageFromRX(psharedSegmentMsg msg, int timeout);
/* Puts a message in the transmit area. */
int SHMMessageToTX(psharedSegmentMsg msg, int timeout);
/* Gets a message from the transmit area. */
int SHMMessageFromTX(psharedSegmentMsg msg, int timeout);
/* Makes a message from its parts and writes it from a client. */
int WrapSHMWrite(unsigned int command, unsigned int mtype, unsigned int size,
                 unsigned int timeout, void *data);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED < 1020 */

#endif /* __winscard_msg_h__ */
