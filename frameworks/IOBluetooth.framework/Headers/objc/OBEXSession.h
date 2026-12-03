/*
 * OBEXSession.h: the abstract superclass of an OBEX session over a
 * transport (IOBluetoothOBEXSession gives the Bluetooth transport).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/OBEX.h>

/* The events that a transport gives to its session. */
/* The private data of an OBEX session. */
typedef struct OpaquePrivOBEXSessionData *PrivOBEXSessionDataRef;

typedef uint32_t OBEXTransportEventType;
enum {
	kOBEXTransportEventTypeDataReceived = 0x44617441, /* 'DatA' */
	kOBEXTransportEventTypeStatus = 0x53746154        /* 'StaT' */
};

typedef struct OBEXTransportEvent OBEXTransportEvent;
struct OBEXTransportEvent {
	OBEXTransportEventType type;
	OBEXError status;
	void *dataPtr;
	size_t dataLength;
};

/* An OBEX session. The event selector has the form
   - (void)handleSessionEvent:(const OBEXSessionEvent *)event. */
@interface OBEXSession : NSObject {
	void *_retro_OBEXSession_reserved[7];
}

/* Client commands. */
- (OBEXError)OBEXConnect:(OBEXFlags)inFlags
         maxPacketLength:(OBEXMaxPacketLength)inMaxPacketLength
         optionalHeaders:(void *)inOptionalHeaders
   optionalHeadersLength:(size_t)inOptionalHeadersLength
           eventSelector:(SEL)inSelector
          selectorTarget:(id)inTarget
                  refCon:(void *)inUserRefCon;
- (OBEXError)OBEXDisconnect:(void *)inOptionalHeaders
      optionalHeadersLength:(size_t)inOptionalHeadersLength
              eventSelector:(SEL)inSelector
             selectorTarget:(id)inTarget
                     refCon:(void *)inUserRefCon;
- (OBEXError)OBEXPut:(Boolean)isFinalChunk
         headersData:(void *)inHeadersData
   headersDataLength:(size_t)inHeadersDataLength
            bodyData:(void *)inBodyData
      bodyDataLength:(size_t)inBodyDataLength
       eventSelector:(SEL)inSelector
      selectorTarget:(id)inTarget
              refCon:(void *)inUserRefCon;
- (OBEXError)OBEXGet:(Boolean)isFinalChunk
             headers:(void *)inHeaders
       headersLength:(size_t)inHeadersLength
       eventSelector:(SEL)inSelector
      selectorTarget:(id)inTarget
              refCon:(void *)inUserRefCon;
- (OBEXError)OBEXAbort:(void *)inOptionalHeaders
 optionalHeadersLength:(size_t)inOptionalHeadersLength
         eventSelector:(SEL)inSelector
        selectorTarget:(id)inTarget
                refCon:(void *)inUserRefCon;
- (OBEXError)OBEXSetPath:(OBEXFlags)inFlags
               constants:(OBEXConstants)inConstants
         optionalHeaders:(void *)inOptionalHeaders
   optionalHeadersLength:(size_t)inOptionalHeadersLength
           eventSelector:(SEL)inSelector
          selectorTarget:(id)inTarget
                  refCon:(void *)inUserRefCon;

/* Server responses. */
- (OBEXError)OBEXConnectResponse:(OBEXOpCode)inResponseOpCode
                           flags:(OBEXFlags)inFlags
                 maxPacketLength:(OBEXMaxPacketLength)inMaxPacketLength
                 optionalHeaders:(void *)inOptionalHeaders
           optionalHeadersLength:(size_t)inOptionalHeadersLength
                   eventSelector:(SEL)inSelector
                  selectorTarget:(id)inTarget
                          refCon:(void *)inUserRefCon;
- (OBEXError)OBEXDisconnectResponse:(OBEXOpCode)inResponseOpCode
                    optionalHeaders:(void *)inOptionalHeaders
              optionalHeadersLength:(size_t)inOptionalHeadersLength
                      eventSelector:(SEL)inSelector
                     selectorTarget:(id)inTarget
                             refCon:(void *)inUserRefCon;
- (OBEXError)OBEXGetResponse:(OBEXOpCode)inResponseOpCode
             optionalHeaders:(void *)inOptionalHeaders
       optionalHeadersLength:(size_t)inOptionalHeadersLength
               eventSelector:(SEL)inSelector
              selectorTarget:(id)inTarget
                      refCon:(void *)inUserRefCon;
- (OBEXError)OBEXPutResponse:(OBEXOpCode)inResponseOpCode
             optionalHeaders:(void *)inOptionalHeaders
       optionalHeadersLength:(size_t)inOptionalHeadersLength
               eventSelector:(SEL)inSelector
              selectorTarget:(id)inTarget
                      refCon:(void *)inUserRefCon;
- (OBEXError)OBEXAbortResponse:(OBEXOpCode)inResponseOpCode
               optionalHeaders:(void *)inOptionalHeaders
         optionalHeadersLength:(size_t)inOptionalHeadersLength
                 eventSelector:(SEL)inSelector
                selectorTarget:(id)inTarget
                        refCon:(void *)inUserRefCon;
- (OBEXError)OBEXSetPathResponse:(OBEXOpCode)inResponseOpCode
                 optionalHeaders:(void *)inOptionalHeaders
           optionalHeadersLength:(size_t)inOptionalHeadersLength
                   eventSelector:(SEL)inSelector
                  selectorTarget:(id)inTarget
                          refCon:(void *)inUserRefCon;

/* Session state. */
- (OBEXMaxPacketLength)getAvailableCommandPayloadLength:(OBEXOpCode)inOpCode;
- (OBEXMaxPacketLength)getAvailableCommandResponsePayloadLength:(OBEXOpCode)inOpCode;
- (OBEXMaxPacketLength)getMaxPacketLength;
- (BOOL)hasOpenOBEXConnection;
- (void)setEventCallback:(OBEXSessionEventCallback)inEventCallback;
- (void)setEventRefCon:(void *)inRefCon;
- (void)setEventSelector:(SEL)inEventSelector target:(id)inEventSelectorTarget refCon:(void *)inUserRefCon;

/* The interface to the transport, for subclasses. */
- (void)serverHandleIncomingData:(OBEXTransportEvent *)event;
- (void)clientHandleIncomingData:(OBEXTransportEvent *)event;
- (OBEXError)sendDataToTransport:(void *)inDataToSend dataLength:(size_t)inDataLength;
- (OBEXError)openTransportConnection:(SEL)inSelector selectorTarget:(id)inTarget refCon:(void *)inUserRefCon;
- (BOOL)hasOpenTransportConnection;
- (OBEXError)closeTransportConnection;
@end
