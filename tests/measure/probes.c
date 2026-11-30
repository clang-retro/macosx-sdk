/*
 * probes.c: compare some struct sizes and constants of the headers of
 * this SDK with the behavior of a real Mac OS X system (10.4 and later).
 *
 * The program prints one line for each probe:
 *
 *     OK    NAME header H system S
 *     DIFF  NAME header H system S
 *
 * A struct size probe fills a buffer with two marker patterns, calls the
 * function and finds the last byte that the function changed. The result
 * is the smallest size that the system can have. A constant probe calls
 * the function with the value of the header and checks the result.
 * The program prints numbers only.
 */
#include <CoreFoundation/CoreFoundation.h>
#include <CommonCrypto/CommonDigest.h>
#include <stdio.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <unistd.h>
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
#include <notify.h>
#include <utmpx.h>
#endif

#define BUF 4096

static unsigned char buf[BUF];
static int diffs;

/* report: print one result line. same is nonzero when the values agree. */
static void report(const char *name, long header, long system, int same)
{
  printf("%s  %s header %ld system %ld\n", same ? "OK  " : "DIFF", name, header, system);
  if (!same)
    diffs++;
}

/* fill: fill the buffer with the byte b. */
static void fill(int b)
{
  memset(buf, b, sizeof buf);
}

/* used: return the number of bytes before and with the last byte that
   is not b. */
static long used(int b)
{
  long n = BUF;

  while (n > 0 && buf[n - 1] == b)
    n--;
  return n;
}

/* Run CALL twice with two marker patterns and keep the larger result. */
#define WRITTEN(var, CALL)                 \
  do {                                     \
    long a_, b_;                           \
    fill(0xa5); CALL; a_ = used(0xa5);     \
    fill(0x5a); CALL; b_ = used(0x5a);     \
    var = a_ > b_ ? a_ : b_;               \
  } while (0)

/* size: report a struct size. The system writes at least n bytes, so the
   header size must not be smaller. The probe also reports a header size
   that is much larger, because the write normally fills the struct. */
static void size(const char *name, long header, long n)
{
  report(name, header, n, header >= n && header - n < 8);
}

static const unsigned char data[300] = { 1, 2, 3 };

/* digests: probe the sizes of the CommonCrypto digest contexts. Update
   and Final write all the state fields. */
static void digests(void)
{
  long n;

  WRITTEN(n, (CC_MD5_Init((CC_MD5_CTX *)buf), CC_MD5_Update((CC_MD5_CTX *)buf, data, sizeof data),
              CC_MD5_Update((CC_MD5_CTX *)buf, data, 7)));
  size("CC_MD5_CTX", sizeof(CC_MD5_CTX), n);
  WRITTEN(n, (CC_SHA1_Init((CC_SHA1_CTX *)buf), CC_SHA1_Update((CC_SHA1_CTX *)buf, data, sizeof data),
              CC_SHA1_Update((CC_SHA1_CTX *)buf, data, 7)));
  size("CC_SHA1_CTX", sizeof(CC_SHA1_CTX), n);
  WRITTEN(n, (CC_SHA256_Init((CC_SHA256_CTX *)buf), CC_SHA256_Update((CC_SHA256_CTX *)buf, data, sizeof data),
              CC_SHA256_Update((CC_SHA256_CTX *)buf, data, 7)));
  size("CC_SHA256_CTX", sizeof(CC_SHA256_CTX), n);
  WRITTEN(n, (CC_SHA512_Init((CC_SHA512_CTX *)buf), CC_SHA512_Update((CC_SHA512_CTX *)buf, data, sizeof data),
              CC_SHA512_Update((CC_SHA512_CTX *)buf, data, 7)));
  size("CC_SHA512_CTX", sizeof(CC_SHA512_CTX), n);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
  WRITTEN(n, (CC_MD2_Init((CC_MD2_CTX *)buf), CC_MD2_Update((CC_MD2_CTX *)buf, data, sizeof data),
              CC_MD2_Update((CC_MD2_CTX *)buf, data, 7)));
  size("CC_MD2_CTX", sizeof(CC_MD2_CTX), n);
  WRITTEN(n, (CC_MD4_Init((CC_MD4_CTX *)buf), CC_MD4_Update((CC_MD4_CTX *)buf, data, sizeof data),
              CC_MD4_Update((CC_MD4_CTX *)buf, data, 7)));
  size("CC_MD4_CTX", sizeof(CC_MD4_CTX), n);
#endif
}

/* files: probe struct stat and struct statfs, and on 10.5 the 64-bit
   variants. The field probes compare one field with the older call. */
static void files(void)
{
  struct stat st;
  struct statfs sf;
  long n;

  WRITTEN(n, stat("/", (struct stat *)buf));
  size("struct stat", sizeof(struct stat), n);
  stat("/", &st);
  WRITTEN(n, statfs("/", (struct statfs *)buf));
  size("struct statfs", sizeof(struct statfs), n);
  statfs("/", &sf);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
  {
    struct stat64 *s64 = (struct stat64 *)buf;
    struct statfs64 *f64 = (struct statfs64 *)buf;

    WRITTEN(n, stat64("/", s64));
    size("struct stat64", sizeof(struct stat64), n);
    report("stat64.st_ino", (long)st.st_ino, (long)s64->st_ino, st.st_ino == s64->st_ino);
    report("stat64.st_size", (long)st.st_size, (long)s64->st_size, st.st_size == s64->st_size);
    report("stat64.st_mtime", (long)st.st_mtime, (long)s64->st_mtimespec.tv_sec,
           st.st_mtime == s64->st_mtimespec.tv_sec);
    report("stat64.st_blksize", (long)st.st_blksize, (long)s64->st_blksize, st.st_blksize == s64->st_blksize);
    report("stat64.st_flags", (long)st.st_flags, (long)s64->st_flags, st.st_flags == s64->st_flags);
    report("stat64.st_gen", (long)st.st_gen, (long)s64->st_gen, st.st_gen == s64->st_gen);
    WRITTEN(n, statfs64("/", f64));
    size("struct statfs64", sizeof(struct statfs64), n);
    report("statfs64.f_bsize", (long)sf.f_bsize, (long)f64->f_bsize, (long)sf.f_bsize == (long)f64->f_bsize);
    report("statfs64.f_blocks", (long)sf.f_blocks, (long)f64->f_blocks, sf.f_blocks == f64->f_blocks);
    report("statfs64.f_flags", (long)sf.f_flags, (long)f64->f_flags, sf.f_flags == f64->f_flags);
    report("statfs64.f_mntonname", 1, strcmp(f64->f_mntonname, "/") == 0,
           strcmp(f64->f_mntonname, "/") == 0);
    report("statfs64.f_fstypename", 1, strcmp(f64->f_fstypename, sf.f_fstypename) == 0,
           strcmp(f64->f_fstypename, sf.f_fstypename) == 0);
    WRITTEN(n, getlastlogx(0, (struct lastlogx *)buf));
    size("struct lastlogx", sizeof(struct lastlogx), n);
  }
#endif
}

#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
/* tokens: return the number of tokens of text for the tokenizer unit. */
static long tokens(CFStringRef text, CFOptionFlags unit)
{
  CFStringTokenizerRef t = CFStringTokenizerCreate(NULL, text, CFRangeMake(0, CFStringGetLength(text)), unit, NULL);
  long n = 0;

  if (t == NULL)
    return -1;
  while (CFStringTokenizerAdvanceToNextToken(t) != kCFStringTokenizerTokenNone)
    n++;
  CFRelease(t);
  return n;
}

/* strings: probe the 10.5 CFString compare and tokenizer constants. */
static void strings(void)
{
  static const UniChar e_acute = 0x00e9, e = 'e', wide_a = 0xff21, a = 'A';
  CFStringRef s1 = CFStringCreateWithCharacters(NULL, &e_acute, 1);
  CFStringRef s2 = CFStringCreateWithCharacters(NULL, &e, 1);
  CFStringRef s3 = CFStringCreateWithCharacters(NULL, &wide_a, 1);
  CFStringRef s4 = CFStringCreateWithCharacters(NULL, &a, 1);
  CFStringRef text = CFSTR("One two three. Four five.\nSix seven.");
  long r;

  r = CFStringCompare(s1, s2, kCFCompareDiacriticInsensitive);
  report("kCFCompareDiacriticInsensitive", kCFCompareDiacriticInsensitive, r, r == kCFCompareEqualTo);
  r = CFStringCompare(s3, s4, kCFCompareWidthInsensitive);
  report("kCFCompareWidthInsensitive", kCFCompareWidthInsensitive, r, r == kCFCompareEqualTo);
  r = tokens(text, kCFStringTokenizerUnitWord);
  report("kCFStringTokenizerUnitWord", 7, r, r == 7);
  r = tokens(text, kCFStringTokenizerUnitSentence);
  report("kCFStringTokenizerUnitSentence", 3, r, r == 3);
  r = tokens(text, kCFStringTokenizerUnitParagraph);
  report("kCFStringTokenizerUnitParagraph", 2, r, r == 2);
  r = tokens(text, kCFStringTokenizerUnitLineBreak);
  report("kCFStringTokenizerUnitLineBreak", 7, r, r == 7);
  CFRelease(s1);
  CFRelease(s2);
  CFRelease(s3);
  CFRelease(s4);
}

/* notifications: probe the width of the notify state. */
static void notifications(void)
{
  int token;
  uint64_t state = 0;

  if (notify_register_check("org.clang-retro.probe", &token) != NOTIFY_STATUS_OK) {
    report("notify_register_check", 0, 1, 0);
    return;
  }
  notify_set_state(token, 0x0102030405060708ULL);
  notify_get_state(token, &state);
  report("notify state bits", 64, state == 0x0102030405060708ULL ? 64 : 32, state == 0x0102030405060708ULL);
  notify_cancel(token);
}
#endif

/* main: run the probes and return 1 when one of them differs. */
int main(void)
{
  digests();
  files();
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
  strings();
  notifications();
#endif
  printf("%d differences\n", diffs);
  return diffs != 0;
}
