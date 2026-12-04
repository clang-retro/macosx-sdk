/*
 * yppasswd.h: the types of the NIS password update protocol, in the form
 * that rpcgen makes from the yppasswd.x protocol file. Mac OS X 10.0 to
 * 10.3 have this header.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published yppasswd protocol specification.
 */
#ifndef _RPCSVC_YPPASSWD_H_RPCGEN
#define _RPCSVC_YPPASSWD_H_RPCGEN

#include <sys/cdefs.h>
#include <rpc/rpc.h>

/* The password entry that the update sends. */
struct x_passwd {
	char *pw_name;
	char *pw_passwd;
	int pw_uid;
	int pw_gid;
	char *pw_gecos;
	char *pw_dir;
	char *pw_shell;
};
typedef struct x_passwd x_passwd;

/* The old password and the new password entry. */
struct yppasswd {
	char *oldpass;
	x_passwd newpw;
};
typedef struct yppasswd yppasswd;

/* The yppasswd program and its procedure. */
#define YPPASSWDPROG ((unsigned long)100009)
#define YPPASSWDVERS ((unsigned long)1)
#define YPPASSWDPROC_UPDATE ((unsigned long)1)

__BEGIN_DECLS
/* Encode or decode a password entry. */
extern bool_t xdr_x_passwd(XDR *, x_passwd *);
/* Encode or decode an update request. */
extern bool_t xdr_yppasswd(XDR *, yppasswd *);
__END_DECLS

#endif /* !_RPCSVC_YPPASSWD_H_RPCGEN */
