/*
 * probes105.c: compare constants and structures of the 10.5 headers of
 * this SDK with the behavior of a real Mac OS X 10.5 system.
 *
 * The program prints one line for each probe:
 *
 *     OK    NAME header H system S
 *     DIFF  NAME header H system S
 *
 *     INFO  NAME A B
 *
 * An error code probe makes the system give the error: it talks to a
 * fake server on the loopback interface or calls a function with bad
 * data. An INFO line gives numbers that the program does not compare.
 * The program prints numbers only.
 */
#include <CoreFoundation/CoreFoundation.h>
#include <CoreFoundation/CFPlugInCOM.h>
#include <CoreServices/CoreServices.h>
#include <arpa/inet.h>
#include <QuickLook/QuickLook.h>
#include <Security/Security.h>
#include <Security/SecureDownload.h>
#include <copyfile.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <utmp.h>
#include <removefile.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
#include <utmpx.h>

static int diffs;

/* report: print one result line. same is nonzero when the values agree. */
static void report(const char *name, long header, long system, int same)
{
  printf("%s  %s header %ld system %ld\n", same ? "OK  " : "DIFF", name, header, system);
  if (!same)
    diffs++;
}

/* info: print a line with numbers that the program does not compare. */
static void info(const char *name, long a, long b)
{
  printf("INFO  %s %ld %ld\n", name, a, b);
}

/* listener: open a loopback TCP listener. Store the port in *port and
   return the socket, or -1. */
static int listener(int *port)
{
  struct sockaddr_in sa;
  socklen_t len = sizeof sa;
  int s = socket(AF_INET, SOCK_STREAM, 0), one = 1;

  if (s < 0)
    return -1;
  setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
  memset(&sa, 0, sizeof sa);
  sa.sin_len = sizeof sa;
  sa.sin_family = AF_INET;
  sa.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  if (bind(s, (struct sockaddr *)&sa, sizeof sa) != 0 || listen(s, 8) != 0 ||
      getsockname(s, (struct sockaddr *)&sa, &len) != 0) {
    close(s);
    return -1;
  }
  *port = ntohs(sa.sin_port);
  return s;
}

/* A reply of a fake server: the server reads once and then writes the
   bytes. A reply with len -1 ends the list. */
struct reply {
  const char *bytes;
  int len;
};

/* serve: start a child process that accepts up to conns connections on
   the socket s. On each connection it gives the replies in sequence and
   then closes the connection. Return the child process id. */
static pid_t serve(int s, const struct reply *replies, int conns)
{
  pid_t pid = fork();
  char in[2048];
  int c, i;

  if (pid != 0) {
    close(s);
    return pid;
  }
  alarm(30);
  while (conns-- > 0) {
    c = accept(s, NULL, NULL);
    if (c < 0)
      break;
    for (i = 0; replies[i].len >= 0; i++) {
      if (read(c, in, sizeof in) <= 0)
        break;
      write(c, replies[i].bytes, replies[i].len);
    }
    sleep(1);
    close(c);
  }
  _exit(0);
}

/* outcome: print the errors of the stream r and compare the CFError code
   with the header value code. A code of 0 makes the line an INFO line. */
static void outcome(const char *name, CFReadStreamRef r, long code)
{
  CFStreamError se = CFReadStreamGetError(r);
  CFErrorRef e = CFReadStreamCopyError(r);
  long got = e ? (long)CFErrorGetCode(e) : 0;
  int cfn = e ? CFEqual(CFErrorGetDomain(e), kCFErrorDomainCFNetwork) : 0;
  char line[128];

  snprintf(line, sizeof line, "%s stream-domain/error", name);
  info(line, (long)se.domain, (long)se.error);
  if (se.domain == kCFStreamErrorDomainSOCKS) {
    snprintf(line, sizeof line, "%s SOCKS subdomain/error", name);
    info(line, (long)CFSocketStreamSOCKSGetErrorSubdomain(&se), (long)CFSocketStreamSOCKSGetError(&se));
  }
  snprintf(line, sizeof line, "%s CFError in kCFErrorDomainCFNetwork/code", name);
  info(line, cfn, got);
  if (code != 0)
    report(name, code, got, cfn && got == code);
  if (e != NULL)
    CFRelease(e);
}

/* drain: open the stream and read until an error or the end. */
static void drain(CFReadStreamRef r)
{
  UInt8 b[512];
  CFIndex n;

  if (!CFReadStreamOpen(r))
    return;
  do
    n = CFReadStreamRead(r, b, sizeof b);
  while (n > 0);
}

/* socks: probe one SOCKS error. The fake proxy gives the replies. version
   is 4 or 5, or another number for a version that is not known. user is
   nonzero to give a user name and password. code is the header value. */
static void socks(const char *name, int version, int user, const struct reply *replies, long code)
{
  CFReadStreamRef r = NULL;
  CFWriteStreamRef w = NULL;
  CFMutableDictionaryRef d;
  CFNumberRef port;
  int p, s = listener(&p), status;
  pid_t pid;

  if (s < 0)
    return;
  pid = serve(s, replies, 1);
  d = CFDictionaryCreateMutable(NULL, 0, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
  port = CFNumberCreate(NULL, kCFNumberIntType, &p);
  CFDictionarySetValue(d, kCFStreamPropertySOCKSProxyHost, CFSTR("127.0.0.1"));
  CFDictionarySetValue(d, kCFStreamPropertySOCKSProxyPort, port);
  CFDictionarySetValue(d, kCFStreamPropertySOCKSVersion,
                       version == 4 ? kCFStreamSocketSOCKSVersion4
                       : version == 5 ? kCFStreamSocketSOCKSVersion5 : CFSTR("SOCKS9"));
  if (user) {
    CFDictionarySetValue(d, kCFStreamPropertySOCKSUser, CFSTR("probe"));
    CFDictionarySetValue(d, kCFStreamPropertySOCKSPassword, CFSTR("probe"));
  }
  CFStreamCreatePairWithSocketToHost(NULL, CFSTR("10.0.0.1"), 9, &r, &w);
  CFReadStreamSetProperty(r, kCFStreamPropertySOCKSProxy, d);
  drain(r);
  outcome(name, r, code);
  CFReadStreamClose(r);
  CFRelease(r);
  CFRelease(w);
  CFRelease(port);
  CFRelease(d);
  kill(pid, SIGTERM);
  waitpid(pid, &status, 0);
}

/* http: probe one HTTP error. The fake server gives the replies on up to
   conns connections. path is the request path. proxy is nonzero to use a
   proxy port where nothing listens. code is the header value. */
static void http(const char *name, const struct reply *replies, int conns, int proxy, long code)
{
  char url[128];
  int p, s = listener(&p), q, t, status;
  pid_t pid;
  CFURLRef u;
  CFHTTPMessageRef m;
  CFReadStreamRef r;

  if (s < 0)
    return;
  pid = serve(s, replies, conns);
  snprintf(url, sizeof url, "http://127.0.0.1:%d/probe", p);
  u = CFURLCreateWithBytes(NULL, (const UInt8 *)url, strlen(url), kCFStringEncodingASCII, NULL);
  m = CFHTTPMessageCreateRequest(NULL, CFSTR("GET"), u, kCFHTTPVersion1_1);
  r = CFReadStreamCreateForHTTPRequest(NULL, m);
  CFReadStreamSetProperty(r, kCFStreamPropertyHTTPShouldAutoredirect, kCFBooleanTrue);
  if (proxy) {
    CFMutableDictionaryRef d = CFDictionaryCreateMutable(NULL, 0, &kCFTypeDictionaryKeyCallBacks,
                                                         &kCFTypeDictionaryValueCallBacks);
    CFNumberRef n;

    /* A port that was free a moment ago: nothing listens on it. */
    t = listener(&q);
    close(t);
    n = CFNumberCreate(NULL, kCFNumberIntType, &q);
    CFDictionarySetValue(d, kCFStreamPropertyHTTPProxyHost, CFSTR("127.0.0.1"));
    CFDictionarySetValue(d, kCFStreamPropertyHTTPProxyPort, n);
    CFReadStreamSetProperty(r, kCFStreamPropertyHTTPProxy, d);
    CFRelease(n);
    CFRelease(d);
  }
  drain(r);
  outcome(name, r, code);
  CFReadStreamClose(r);
  CFRelease(r);
  CFRelease(m);
  CFRelease(u);
  kill(pid, SIGTERM);
  waitpid(pid, &status, 0);
}

/* ftp: probe the FTP error for a server that gives an unexpected status. */
static void ftp(void)
{
  static const struct reply replies[] = { { "", 0 }, { NULL, -1 } };
  char url[128];
  int p, s = listener(&p), c, status;
  pid_t pid;
  CFURLRef u;
  CFReadStreamRef r;

  if (s < 0)
    return;
  /* The FTP server talks first: give the greeting before the read. */
  pid = fork();
  if (pid == 0) {
    alarm(30);
    c = accept(s, NULL, NULL);
    write(c, "421 probe\r\n", 11);
    sleep(2);
    close(c);
    _exit(0);
  }
  close(s);
  (void)replies;
  snprintf(url, sizeof url, "ftp://127.0.0.1:%d/probe", p);
  u = CFURLCreateWithBytes(NULL, (const UInt8 *)url, strlen(url), kCFStringEncodingASCII, NULL);
  r = CFReadStreamCreateWithFTPURL(NULL, u);
  drain(r);
  outcome("kCFFTPErrorUnexpectedStatusCode", r, kCFFTPErrorUnexpectedStatusCode);
  CFReadStreamClose(r);
  CFRelease(r);
  CFRelease(u);
  kill(pid, SIGTERM);
  waitpid(pid, &status, 0);
}

static CFStreamError registered;

/* registerdone: the CFNetService callback. It keeps the error. */
static void registerdone(CFNetServiceRef s, CFStreamError *error, void *info)
{
  (void)s;
  (void)info;
  registered = *error;
  CFRunLoopStop(CFRunLoopGetCurrent());
}

/* netservice: start the registration of a service and return the error
   after the run loop runs for some seconds. */
static CFStreamError netservice(CFNetServiceRef s, CFOptionFlags flags)
{
  CFNetServiceClientContext ctx = { 0, NULL, NULL, NULL, NULL };
  CFStreamError e = { 0, 0 };

  registered = e;
  CFNetServiceSetClient(s, registerdone, &ctx);
  CFNetServiceScheduleWithRunLoop(s, CFRunLoopGetCurrent(), kCFRunLoopDefaultMode);
  if (!CFNetServiceRegisterWithOptions(s, flags, &e))
    return e;
  CFRunLoopRunInMode(kCFRunLoopDefaultMode, 4, false);
  return registered;
}

/* services: probe the CFNetService error codes. */
static void services(void)
{
  CFNetServiceRef a = CFNetServiceCreate(NULL, CFSTR("local."), CFSTR("_probe._tcp"), CFSTR("probe"), 4242);
  CFNetServiceRef b = CFNetServiceCreate(NULL, CFSTR("local."), CFSTR("_probe._tcp"), CFSTR("probe"), 4243);
  CFNetServiceRef c = CFNetServiceCreate(NULL, CFSTR("local."), CFSTR("_probe._tcp"), CFSTR("none here"), 0);
  CFNetServiceRef d = CFNetServiceCreate(NULL, CFSTR("local."), CFSTR("bad type"), CFSTR("probe"), 4244);
  CFStreamError e;

  e = netservice(a, 0);
  info("netservice register domain/error", (long)e.domain, (long)e.error);
  e = netservice(b, kCFNetServiceFlagNoAutoRename);
  info("netservice collision domain/error", (long)e.domain, (long)e.error);
  report("kCFNetServiceErrorCollision", kCFNetServiceErrorCollision, (long)e.error,
         e.domain == kCFStreamErrorDomainNetServices && e.error == kCFNetServiceErrorCollision);
  e = netservice(d, 0);
  info("netservice bad type domain/error", (long)e.domain, (long)e.error);
  e.domain = 0;
  e.error = 0;
  CFNetServiceResolveWithTimeout(c, 3.0, &e);
  info("netservice timeout domain/error", (long)e.domain, (long)e.error);
  report("kCFNetServiceErrorTimeout", kCFNetServiceErrorTimeout, (long)e.error,
         e.domain == kCFStreamErrorDomainNetServices && e.error == kCFNetServiceErrorTimeout);
  e.domain = 0;
  e.error = 0;
  CFNetServiceResolveWithTimeout(a, 3.0, &e);
  info("netservice resolve in progress domain/error", (long)e.domain, (long)e.error);
  CFNetServiceCancel(a);
  CFNetServiceCancel(b);
  CFRelease(a);
  CFRelease(b);
  CFRelease(c);
  CFRelease(d);
}

/* hosts: probe the CFHost error for a name that does not exist. */
static void hosts(void)
{
  CFHostRef h = CFHostCreateWithName(NULL, CFSTR("probe.invalid"));
  CFStreamError e = { 0, 0 };

  CFHostStartInfoResolution(h, kCFHostAddresses, &e);
  info("cfhost not found domain/error", (long)e.domain, (long)e.error);
  info("kCFStreamErrorDomainNetDB", (long)kCFStreamErrorDomainNetDB, 0);
  CFRelease(h);
}

/* authentication: probe the HTTP authentication error for a scheme that
   is not known. The test needs no network. */
static void authentication(void)
{
  CFHTTPMessageRef m = CFHTTPMessageCreateResponse(NULL, 401, NULL, kCFHTTPVersion1_1);
  CFHTTPAuthenticationRef a;
  CFStreamError e = { 0, 0 };

  CFHTTPMessageSetHeaderFieldValue(m, CFSTR("WWW-Authenticate"), CFSTR("Probe realm=\"x\""));
  a = CFHTTPAuthenticationCreateFromResponse(NULL, m);
  if (a != NULL && !CFHTTPAuthenticationIsValid(a, &e))
    report("kCFStreamErrorHTTPAuthenticationTypeUnsupported", kCFStreamErrorHTTPAuthenticationTypeUnsupported,
           (long)e.error, e.domain == kCFStreamErrorDomainHTTP &&
           e.error == kCFStreamErrorHTTPAuthenticationTypeUnsupported);
  else
    report("kCFStreamErrorHTTPAuthenticationTypeUnsupported", kCFStreamErrorHTTPAuthenticationTypeUnsupported,
           a == NULL ? -1 : 0, 0);
  info("authentication domain/error", (long)e.domain, (long)e.error);
  if (a != NULL)
    CFRelease(a);
  CFRelease(m);
}

/* errors: probe the error codes that the headers give from documentation.
   Each probe makes the system give the error. */
static void errors(void)
{
  static const struct reply s4a[] = { { "\0\x5b\0\0\0\0\0\0", 8 }, { NULL, -1 } };
  static const struct reply s4b[] = { { "\0\x5c\0\0\0\0\0\0", 8 }, { NULL, -1 } };
  static const struct reply s4c[] = { { "\0\x5d\0\0\0\0\0\0", 8 }, { NULL, -1 } };
  static const struct reply s4d[] = { { "\0\x77\0\0\0\0\0\0", 8 }, { NULL, -1 } };
  static const struct reply s4e[] = { { "\x09\x5a\0\0\0\0\0\0", 8 }, { NULL, -1 } };
  static const struct reply s5a[] = { { "\x05\xff", 2 }, { NULL, -1 } };
  static const struct reply s5b[] = { { "\x05\x01", 2 }, { NULL, -1 } };
  static const struct reply s5c[] = { { "\x04\x00", 2 }, { NULL, -1 } };
  static const struct reply s5d[] = { { "\x05\x02", 2 }, { "\x01\x01", 2 }, { NULL, -1 } };
  static const struct reply s5e[] = { { "\x05\x00", 2 }, { "\x05\x00\x00\x09\0\0\0\0\0\0", 10 }, { NULL, -1 } };
  static const struct reply s5f[] = { { "\x05\x00", 2 }, { "\x05\x01\x00\x01\0\0\0\0\0\0", 10 }, { NULL, -1 } };
  static const struct reply s5g[] = { { "\x05\x00", 2 }, { "\x09\x00\x00\x01\0\0\0\0\0\0", 10 }, { NULL, -1 } };
  static const char h1[] = "HTTP/1.1 abc\r\n\x01\x02\r\n\r\n";
  static const char h2[] = "HTTP/1.1 200 OK\r\nContent-Length: 100\r\n\r\nabc";
  static const char h3[] = "HTTP/1.1 302 Found\r\nLocation: /probe\r\nContent-Length: 0\r\n\r\n";
  static const char h4[] = "HTTP/1.1 302 Found\r\nLocation: ht%tp://[::\r\nContent-Length: 0\r\n\r\n";
  static const struct reply r1[] = { { h1, sizeof h1 - 1 }, { NULL, -1 } };
  static const struct reply r2[] = { { h2, sizeof h2 - 1 }, { NULL, -1 } };
  static const struct reply r3[] = { { h3, sizeof h3 - 1 }, { h3, sizeof h3 - 1 }, { h3, sizeof h3 - 1 },
                                     { h3, sizeof h3 - 1 }, { h3, sizeof h3 - 1 }, { NULL, -1 } };
  static const struct reply r4[] = { { h4, sizeof h4 - 1 }, { NULL, -1 } };
  SecureDownloadRef sd = NULL;
  CFDataRef ticket = CFDataCreate(NULL, (const UInt8 *)"probe ticket", 12);
  OSStatus st;

  signal(SIGPIPE, SIG_IGN);
  socks("kCFSOCKS4ErrorRequestFailed", 4, 0, s4a, kCFSOCKS4ErrorRequestFailed);
  socks("kCFSOCKS4ErrorIdentdFailed", 4, 0, s4b, kCFSOCKS4ErrorIdentdFailed);
  socks("kCFSOCKS4ErrorIdConflict", 4, 0, s4c, kCFSOCKS4ErrorIdConflict);
  socks("kCFSOCKS4ErrorUnknownStatusCode", 4, 0, s4d, kCFSOCKS4ErrorUnknownStatusCode);
  socks("SOCKS4 bad reply version", 4, 0, s4e, 0);
  socks("kCFSOCKS5ErrorNoAcceptableMethod", 5, 0, s5a, kCFSOCKS5ErrorNoAcceptableMethod);
  socks("kCFSOCKS5ErrorUnsupportedNegotiationMethod", 5, 0, s5b, kCFSOCKS5ErrorUnsupportedNegotiationMethod);
  socks("kCFSOCKSErrorUnsupportedServerVersion", 5, 0, s5c, kCFSOCKSErrorUnsupportedServerVersion);
  socks("kCFSOCKS5ErrorBadCredentials", 5, 1, s5d, kCFSOCKS5ErrorBadCredentials);
  socks("kCFSOCKS5ErrorBadResponseAddr", 5, 0, s5e, kCFSOCKS5ErrorBadResponseAddr);
  socks("SOCKS5 connect refused", 5, 0, s5f, 0);
  socks("SOCKS5 bad connect reply version", 5, 0, s5g, 0);
  socks("SOCKS version not known", 9, 0, s5a, 0);
  http("kCFErrorHTTPParseFailure", r1, 1, 0, kCFErrorHTTPParseFailure);
  http("kCFErrorHTTPConnectionLost", r2, 1, 0, kCFErrorHTTPConnectionLost);
  http("kCFErrorHTTPRedirectionLoopDetected", r3, 20, 0, kCFErrorHTTPRedirectionLoopDetected);
  http("kCFErrorHTTPBadURL", r4, 1, 0, kCFErrorHTTPBadURL);
  http("kCFErrorHTTPProxyConnectionFailure", r2, 1, 1, kCFErrorHTTPProxyConnectionFailure);
  ftp();
  services();
  hosts();
  authentication();
  st = SecureDownloadCreateWithTicket(ticket, NULL, NULL, NULL, NULL, &sd);
  report("errSecureDownloadInvalidTicket", errSecureDownloadInvalidTicket, (long)st,
         st == errSecureDownloadInvalidTicket);
  CFRelease(ticket);
}

/* architectures: probe the CFBundle architecture constants with the
   architectures of the CoreFoundation framework. */
static void architectures(void)
{
  CFBundleRef b = CFBundleGetBundleWithIdentifier(CFSTR("com.apple.CoreFoundation"));
  CFArrayRef a = b ? CFBundleCopyExecutableArchitectures(b) : NULL;
  CFIndex i;
  int ppc = 0, intel = 0;

  for (i = 0; a != NULL && i < CFArrayGetCount(a); i++) {
    SInt32 v = 0;
    CFNumberGetValue((CFNumberRef)CFArrayGetValueAtIndex(a, i), kCFNumberSInt32Type, &v);
    if (v == kCFBundleExecutableArchitecturePPC)
      ppc = 1;
    if (v == kCFBundleExecutableArchitectureI386)
      intel = 1;
  }
  report("kCFBundleExecutableArchitecturePPC", kCFBundleExecutableArchitecturePPC, ppc, ppc);
  report("kCFBundleExecutableArchitectureI386", kCFBundleExecutableArchitectureI386, intel, intel);
  if (a != NULL)
    CFRelease(a);
}

static void *seen;

/* readable: the CFFileDescriptor callback. It keeps the info pointer. */
static void readable(CFFileDescriptorRef f, CFOptionFlags types, void *info)
{
  (void)f;
  (void)types;
  seen = info;
  CFRunLoopStop(CFRunLoopGetCurrent());
}

/* descriptors: probe the layout of CFFileDescriptorContext and the
   read callback constant. */
static void descriptors(void)
{
  int fds[2];
  CFFileDescriptorContext ctx = { 0, (void *)0x5a5a1234, NULL, NULL, NULL }, back;
  CFFileDescriptorRef f;
  CFRunLoopSourceRef src;

  if (pipe(fds) != 0)
    return;
  f = CFFileDescriptorCreate(NULL, fds[0], true, readable, &ctx);
  memset(&back, 0, sizeof back);
  CFFileDescriptorGetContext(f, &back);
  report("CFFileDescriptorContext.info", (long)ctx.info, (long)back.info, back.info == ctx.info);
  src = CFFileDescriptorCreateRunLoopSource(NULL, f, 0);
  CFRunLoopAddSource(CFRunLoopGetCurrent(), src, kCFRunLoopDefaultMode);
  CFFileDescriptorEnableCallBacks(f, kCFFileDescriptorReadCallBack);
  write(fds[1], "x", 1);
  CFRunLoopRunInMode(kCFRunLoopDefaultMode, 5, false);
  report("kCFFileDescriptorReadCallBack", kCFFileDescriptorReadCallBack, seen == ctx.info, seen == ctx.info);
  CFFileDescriptorInvalidate(f);
  CFRelease(src);
  CFRelease(f);
  close(fds[1]);
}

/* quicklook: probe the generator type and interface UUIDs with the
   generators of the system. */
static void quicklook(void)
{
  CFURLRef dir = CFURLCreateWithFileSystemPath(NULL, CFSTR("/System/Library/QuickLook"), kCFURLPOSIXPathStyle, true);
  CFArrayRef plugins = CFBundleCreateBundlesFromDirectory(NULL, dir, CFSTR("qlgenerator"));
  CFIndex i, n = plugins ? CFArrayGetCount(plugins) : 0;
  long types = 0, interfaces = 0;

  for (i = 0; i < n; i++) {
    CFPlugInRef p = (CFPlugInRef)CFArrayGetValueAtIndex(plugins, i);
    CFArrayRef factories = CFPlugInFindFactoriesForPlugInTypeInPlugIn(kQLGeneratorTypeID, p);
    IUnknownVTbl **unknown;
    void *iface = NULL;

    if (factories == NULL || CFArrayGetCount(factories) == 0) {
      if (factories != NULL)
        CFRelease(factories);
      continue;
    }
    types++;
    unknown = (IUnknownVTbl **)CFPlugInInstanceCreate(NULL, (CFUUIDRef)CFArrayGetValueAtIndex(factories, 0),
                                                       kQLGeneratorTypeID);
    if (unknown != NULL) {
      if ((*unknown)->QueryInterface(unknown, CFUUIDGetUUIDBytes(kQLGeneratorCallbacksInterfaceID), &iface) == S_OK &&
          iface != NULL) {
        interfaces++;
        (*(IUnknownVTbl **)iface)->Release(iface);
      }
      (*unknown)->Release(unknown);
    }
    CFRelease(factories);
  }
  report("kQLGeneratorTypeID (generators)", n, types, types > 0);
  report("kQLGeneratorCallbacksInterfaceID (generators)", types, interfaces, interfaces > 0 && interfaces == types);
  if (plugins != NULL)
    CFRelease(plugins);
  CFRelease(dir);
}

/* fsize: return the size of the file path, or -1. */
static long fsize(const char *path)
{
  struct stat st;

  return stat(path, &st) == 0 ? (long)st.st_size : -1;
}

/* files: probe the copyfile and removefile flags. */
static void files(void)
{
  const char *src = "/tmp/probe-src", *dst = "/tmp/probe-dst";
  struct stat st;
  int fd;

  unlink(src);
  unlink(dst);
  fd = open(src, O_CREAT | O_WRONLY, 0640);
  write(fd, "0123456789", 10);
  close(fd);
  chmod(src, 0604);
  copyfile(src, dst, NULL, COPYFILE_DATA);
  report("COPYFILE_DATA", COPYFILE_DATA, fsize(dst), fsize(dst) == 10);
  unlink(dst);
  fd = open(dst, O_CREAT | O_WRONLY, 0600);
  close(fd);
  copyfile(src, dst, NULL, COPYFILE_STAT);
  stat(dst, &st);
  report("COPYFILE_STAT", COPYFILE_STAT, st.st_mode & 0777, (st.st_mode & 0777) == 0604 && fsize(dst) == 0);
  unlink(dst);
  copyfile(src, dst, NULL, COPYFILE_ALL);
  report("COPYFILE_ALL", COPYFILE_ALL, fsize(dst), fsize(dst) == 10);
  report("COPYFILE_EXCL", COPYFILE_EXCL, copyfile(src, dst, NULL, COPYFILE_DATA | COPYFILE_EXCL),
         copyfile(src, dst, NULL, COPYFILE_DATA | COPYFILE_EXCL) < 0);
  unlink(dst);
  copyfile(src, dst, NULL, COPYFILE_ALL | COPYFILE_MOVE);
  /* Libc copyfile.c does not use COPYFILE_MOVE: the source stays. */
  info("COPYFILE_MOVE source size", COPYFILE_MOVE, fsize(src));
  unlink(dst);
  mkdir("/tmp/probe-dir", 0755);
  mkdir("/tmp/probe-dir/sub", 0755);
  removefile("/tmp/probe-dir", NULL, REMOVEFILE_RECURSIVE | REMOVEFILE_KEEP_PARENT);
  report("REMOVEFILE_KEEP_PARENT", REMOVEFILE_KEEP_PARENT, fsize("/tmp/probe-dir/sub"),
         fsize("/tmp/probe-dir") >= 0 && fsize("/tmp/probe-dir/sub") < 0);
  removefile("/tmp/probe-dir", NULL, REMOVEFILE_RECURSIVE);
  report("REMOVEFILE_RECURSIVE", REMOVEFILE_RECURSIVE, fsize("/tmp/probe-dir"), fsize("/tmp/probe-dir") < 0);
}

void getutmpx(const struct utmp *, struct utmpx *);

static unsigned char ubuf[2048], lbuf[2048];

/* used: return the number of bytes of buf before and with the last byte
   that is not b. */
static long used(const unsigned char *buf, long size, int b)
{
  while (size > 0 && buf[size - 1] == b)
    size--;
  return size;
}

/* find: return the offset of the n bytes of s in buf, or -1. */
static long find(const unsigned char *buf, long size, const void *s, long n)
{
  long i;

  for (i = 0; i + n <= size; i++)
    if (memcmp(buf + i, s, n) == 0)
      return i;
  return -1;
}

/* field: report the offset of a field. */
static void field(const char *name, long header, long system)
{
  report(name, header, system, header == system);
}

/* records: probe the layout of struct utmpx and struct lastlogx. The
   system converts a struct utmp, which has the same layout in all
   releases, to a struct utmpx. The program finds the fields by their
   values. Then it writes this system record and reads it back as a
   struct lastlogx. The runner runs as root on a disk image that is not
   kept. */
static void records(void)
{
  static const char line[] = "LLLLLLLL", host[] = "probe.host.HHHHH";
  struct utmp u;
  uint32_t now = (uint32_t)time(NULL), be;
  uint16_t seven = USER_PROCESS;
  long a, b, i;

  memset(&u, 0, sizeof u);
  memcpy(u.ut_line, line, sizeof u.ut_line);
  strncpy(u.ut_name, "root", sizeof u.ut_name);
  memcpy(u.ut_host, host, sizeof u.ut_host);
  u.ut_time = (time_t)now;
  memset(ubuf, 0xa5, sizeof ubuf);
  getutmpx(&u, (struct utmpx *)ubuf);
  a = used(ubuf, sizeof ubuf, 0xa5);
  memset(ubuf, 0x5a, sizeof ubuf);
  getutmpx(&u, (struct utmpx *)ubuf);
  b = used(ubuf, sizeof ubuf, 0x5a);
  report("struct utmpx (bytes written by getutmpx)", sizeof(struct utmpx), a > b ? a : b,
         (long)sizeof(struct utmpx) == (a > b ? a : b));
  be = htonl(now);
  field("utmpx.ut_user", offsetof(struct utmpx, ut_user), find(ubuf, sizeof ubuf, "root", 5));
  field("utmpx.ut_line", offsetof(struct utmpx, ut_line), find(ubuf, sizeof ubuf, line, 8));
  field("utmpx.ut_host", offsetof(struct utmpx, ut_host), find(ubuf, sizeof ubuf, host, 16));
  field("utmpx.ut_tv", offsetof(struct utmpx, ut_tv), find(ubuf, sizeof ubuf, &be, 4));
  report("utmpx.ut_type", offsetof(struct utmpx, ut_type), ((struct utmpx *)ubuf)->ut_type,
         ((struct utmpx *)ubuf)->ut_type == USER_PROCESS);
  for (i = 0; i + 2 <= (a > b ? a : b); i += 2)
    if (memcmp(ubuf + i, &seven, 2) == 0)
      info("utmpx 16-bit USER_PROCESS at offset", i, 0);

  /* Write the record that the system made, with zero fill. */
  memset(ubuf, 0, sizeof ubuf);
  getutmpx(&u, (struct utmpx *)ubuf);
  info("pututxline result", pututxline((struct utmpx *)ubuf) != NULL, 0);
  memset(lbuf, 0xa5, sizeof lbuf);
  if (getlastlogx(0, (struct lastlogx *)lbuf) == NULL) {
    report("struct lastlogx (no record)", sizeof(struct lastlogx), 0, 0);
    return;
  }
  a = used(lbuf, sizeof lbuf, 0xa5);
  memset(lbuf, 0x5a, sizeof lbuf);
  getlastlogx(0, (struct lastlogx *)lbuf);
  b = used(lbuf, sizeof lbuf, 0x5a);
  report("struct lastlogx (bytes written)", sizeof(struct lastlogx), a > b ? a : b,
         (long)sizeof(struct lastlogx) == (a > b ? a : b));
  field("lastlogx.ll_tv", offsetof(struct lastlogx, ll_tv), find(lbuf, sizeof lbuf, &be, 4));
  field("lastlogx.ll_line", offsetof(struct lastlogx, ll_line), find(lbuf, sizeof lbuf, line, 8));
  field("lastlogx.ll_host", offsetof(struct lastlogx, ll_host), find(lbuf, sizeof lbuf, host, 16));
}

/* main: run the probes and return 1 when one of them differs. */
int main(void)
{
  errors();
  architectures();
  descriptors();
  quicklook();
  files();
  records();
  printf("%d differences\n", diffs);
  return diffs != 0;
}
