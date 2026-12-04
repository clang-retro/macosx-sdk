/*
 * yp.h: the types of the NIS (YP) protocol, in the form that rpcgen
 * makes from the yp.x protocol file. Mac OS X 10.0 to 10.3 have this
 * header. Do not include it together with <rpcsvc/yp_prot.h>, which
 * declares the same names in another form.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published NIS protocol specification.
 */
#ifndef _RPCSVC_YP_H_RPCGEN
#define _RPCSVC_YP_H_RPCGEN

#include <sys/cdefs.h>
#include <rpc/rpc.h>

#define YPMAXRECORD 1024
#define YPMAXDOMAIN 64
#define YPMAXMAP 64
#define YPMAXPEER 64

/* The status of a reply. */
enum ypstat {
	YP_TRUE = 1,
	YP_NOMORE = 2,
	YP_FALSE = 0,
	YP_NOMAP = -1,
	YP_NODOM = -2,
	YP_NOKEY = -3,
	YP_BADOP = -4,
	YP_BADDB = -5,
	YP_YPERR = -6,
	YP_BADARGS = -7,
	YP_VERS = -8
};
typedef enum ypstat ypstat;

/* The status of a map transfer. */
enum ypxfrstat {
	YPXFR_SUCC = 1,
	YPXFR_AGE = 2,
	YPXFR_NOMAP = -1,
	YPXFR_NODOM = -2,
	YPXFR_RSRC = -3,
	YPXFR_RPC = -4,
	YPXFR_MADDR = -5,
	YPXFR_YPERR = -6,
	YPXFR_BADARGS = -7,
	YPXFR_DBM = -8,
	YPXFR_FILE = -9,
	YPXFR_SKEW = -10,
	YPXFR_CLEAR = -11,
	YPXFR_FORCE = -12,
	YPXFR_XFRERR = -13,
	YPXFR_REFUSED = -14
};
typedef enum ypxfrstat ypxfrstat;

typedef char *domainname;
typedef char *mapname;
typedef char *peername;

/* A key of a map. */
typedef struct {
	u_int keydat_len;
	char *keydat_val;
} keydat;

/* A value of a map. */
typedef struct {
	u_int valdat_len;
	char *valdat_val;
} valdat;

/* The parameters of a map. */
struct ypmap_parms {
	domainname domain;
	mapname map;
	u_int ordernum;
	peername peer;
};
typedef struct ypmap_parms ypmap_parms;

/* A request with a key. */
struct ypreq_key {
	domainname domain;
	mapname map;
	keydat key;
};
typedef struct ypreq_key ypreq_key;

/* A request without a key. */
struct ypreq_nokey {
	domainname domain;
	mapname map;
};
typedef struct ypreq_nokey ypreq_nokey;

/* A request to transfer a map. */
struct ypreq_xfr {
	ypmap_parms map_parms;
	u_int transid;
	u_int prog;
	u_int port;
};
typedef struct ypreq_xfr ypreq_xfr;

/* A reply with a value. */
struct ypresp_val {
	ypstat stat;
	valdat val;
};
typedef struct ypresp_val ypresp_val;

/* A reply with a key and a value. */
struct ypresp_key_val {
	ypstat stat;
	valdat val;
	keydat key;
};
typedef struct ypresp_key_val ypresp_key_val;

/* A reply with the master server of a map. */
struct ypresp_master {
	ypstat stat;
	peername peer;
};
typedef struct ypresp_master ypresp_master;

/* A reply with the order number of a map. */
struct ypresp_order {
	ypstat stat;
	u_int ordernum;
};
typedef struct ypresp_order ypresp_order;

/* One reply of YPPROC_ALL. */
struct ypresp_all {
	bool_t more;
	union {
		ypresp_key_val val;
	} ypresp_all_u;
};
typedef struct ypresp_all ypresp_all;

/* A reply to a map transfer. */
struct ypresp_xfr {
	u_int transid;
	ypxfrstat xfrstat;
};
typedef struct ypresp_xfr ypresp_xfr;

/* A list of map names. */
struct ypmaplist {
	mapname map;
	struct ypmaplist *next;
};
typedef struct ypmaplist ypmaplist;

/* A reply with a list of map names. */
struct ypresp_maplist {
	ypstat stat;
	ypmaplist *maps;
};
typedef struct ypresp_maplist ypresp_maplist;

/* The status of a push of a map. */
enum yppush_status {
	YPPUSH_SUCC = 1,
	YPPUSH_AGE = 2,
	YPPUSH_NOMAP = -1,
	YPPUSH_NODOM = -2,
	YPPUSH_RSRC = -3,
	YPPUSH_RPC = -4,
	YPPUSH_MADDR = -5,
	YPPUSH_YPERR = -6,
	YPPUSH_BADARGS = -7,
	YPPUSH_DBM = -8,
	YPPUSH_FILE = -9,
	YPPUSH_SKEW = -10,
	YPPUSH_CLEAR = -11,
	YPPUSH_FORCE = -12,
	YPPUSH_XFRERR = -13,
	YPPUSH_REFUSED = -14
};
typedef enum yppush_status yppush_status;

/* A reply to a push of a map. */
struct yppushresp_xfr {
	u_int transid;
	yppush_status status;
};
typedef struct yppushresp_xfr yppushresp_xfr;

/* The type of a reply of ypbind. */
enum ypbind_resptype {
	YPBIND_SUCC_VAL = 1,
	YPBIND_FAIL_VAL = 2
};
typedef enum ypbind_resptype ypbind_resptype;

/* The address and the port of a server. */
struct ypbind_binding {
	char ypbind_binding_addr[4];
	char ypbind_binding_port[2];
};
typedef struct ypbind_binding ypbind_binding;

/* A reply of ypbind. */
struct ypbind_resp {
	ypbind_resptype ypbind_status;
	union {
		u_int ypbind_error;
		ypbind_binding ypbind_bindinfo;
	} ypbind_resp_u;
};
typedef struct ypbind_resp ypbind_resp;

/* The errors of ypbind. */
#define YPBIND_ERR_ERR 1
#define YPBIND_ERR_NOSERV 2
#define YPBIND_ERR_RESC 3

/* The parameters to set the server of a domain. */
struct ypbind_setdom {
	domainname ypsetdom_domain;
	ypbind_binding ypsetdom_binding;
	u_int ypsetdom_vers;
};
typedef struct ypbind_setdom ypbind_setdom;

/* The NIS program and its procedures. */
#define YPPROG ((unsigned long)100004)
#define YPVERS ((unsigned long)2)
#define YPPROC_NULL ((unsigned long)0)
#define YPPROC_DOMAIN ((unsigned long)1)
#define YPPROC_DOMAIN_NONACK ((unsigned long)2)
#define YPPROC_MATCH ((unsigned long)3)
#define YPPROC_FIRST ((unsigned long)4)
#define YPPROC_NEXT ((unsigned long)5)
#define YPPROC_XFR ((unsigned long)6)
#define YPPROC_CLEAR ((unsigned long)7)
#define YPPROC_ALL ((unsigned long)8)
#define YPPROC_MASTER ((unsigned long)9)
#define YPPROC_ORDER ((unsigned long)10)
#define YPPROC_MAPLIST ((unsigned long)11)

/* The ypbind program and its procedures. */
#define YPBINDPROG ((unsigned long)100007)
#define YPBINDVERS ((unsigned long)2)
#define YPBINDPROC_NULL ((unsigned long)0)
#define YPBINDPROC_DOMAIN ((unsigned long)1)
#define YPBINDPROC_SETDOM ((unsigned long)2)

__BEGIN_DECLS
/* Encode or decode a reply status. */
extern bool_t xdr_ypstat(XDR *, ypstat *);
/* Encode or decode a domain name. */
extern bool_t xdr_domainname(XDR *, domainname *);
/* Encode or decode a map name. */
extern bool_t xdr_mapname(XDR *, mapname *);
/* Encode or decode a server name. */
extern bool_t xdr_peername(XDR *, peername *);
/* Encode or decode a key. */
extern bool_t xdr_keydat(XDR *, keydat *);
/* Encode or decode a value. */
extern bool_t xdr_valdat(XDR *, valdat *);
/* Encode or decode a request with a key. */
extern bool_t xdr_ypreq_key(XDR *, ypreq_key *);
/* Encode or decode a request without a key. */
extern bool_t xdr_ypreq_nokey(XDR *, ypreq_nokey *);
/* Encode or decode a reply with a value. */
extern bool_t xdr_ypresp_val(XDR *, ypresp_val *);
/* Encode or decode a reply with a key and a value. */
extern bool_t xdr_ypresp_key_val(XDR *, ypresp_key_val *);
/* Encode or decode a reply with the master server. */
extern bool_t xdr_ypresp_master(XDR *, ypresp_master *);
/* Encode or decode a reply with the order number. */
extern bool_t xdr_ypresp_order(XDR *, ypresp_order *);
/* Encode or decode a reply of YPPROC_ALL. */
extern bool_t xdr_ypresp_all(XDR *, ypresp_all *);
/* Encode or decode a list of map names. */
extern bool_t xdr_ypmaplist(XDR *, ypmaplist *);
/* Encode or decode a reply with a list of map names. */
extern bool_t xdr_ypresp_maplist(XDR *, ypresp_maplist *);
/* Encode or decode the type of a ypbind reply. */
extern bool_t xdr_ypbind_resptype(XDR *, ypbind_resptype *);
/* Encode or decode the address and port of a server. */
extern bool_t xdr_ypbind_binding(XDR *, ypbind_binding *);
/* Encode or decode a ypbind reply. */
extern bool_t xdr_ypbind_resp(XDR *, ypbind_resp *);
/* Encode or decode the parameters to set the server of a domain. */
extern bool_t xdr_ypbind_setdom(XDR *, ypbind_setdom *);
__END_DECLS

#endif /* !_RPCSVC_YP_H_RPCGEN */
