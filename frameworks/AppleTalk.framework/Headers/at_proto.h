/*
 * at_proto.h: the functions of the AppleTalk library: ADSP sockets,
 * ATP transactions, NBP names, PAP printer connections, ZIP zones and
 * the default address and zone of an interface.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AppleTalk documentation. The data types
 * (at_inet_t, at_entity_t and the others) are in <netat/appletalk.h>.
 */
#ifndef _APPLETALK_AT_PROTO_H_
#define _APPLETALK_AT_PROTO_H_

#include <sys/types.h>
#include <sys/cdefs.h>
#include <netat/appletalk.h>

__BEGIN_DECLS

/* ADSP: a socket interface to the AppleTalk Data Stream Protocol. */
int ADSPaccept(int fd, void *name, int *namelen);
int ADSPbind(int fd, void *name, int namelen);
int ADSPclose(int fd);
int ADSPconnect(int fd, void *name, int namelen);
int ADSPfwdreset(int fd);
int ADSPgetpeername(int fd, void *name, int *namelen);
int ADSPgetsockname(int fd, void *name, int *namelen);
int ADSPgetsockopt(int fd, int level, int optname, char *optval, int *optlen);
int ADSPlisten(int fd, int backlog);
int ADSPrecv(int fd, char *buf, int len, int flags);
int ADSPsend(int fd, char *buf, int len, int flags);
int ADSPsetsockopt(int fd, int level, int optname, char *optval, int optlen);
int ADSPsocket(int domain, int type, int protocol);

/* ATP: the AppleTalk Transaction Protocol. */
int atp_abort(int fd, at_inet_t *dest, u_short tid);
int atp_close(int fd);
int atp_getreq(int fd, at_inet_t *src, u_char *buf, int *len, int *userdata,
               int *xo, u_short *tid, u_char *bitmap, int nowait);
int atp_getresp(int fd, u_short *tid, at_resp_t *resp);
int atp_look(int fd);
int atp_open(at_socket *sock);
int atp_sendreq(int fd, at_inet_t *dest, char *buf, int len, int userdata,
                int xo, int xo_relt, u_short *tid, at_resp_t *resp,
                at_retry_t *retry, int nowait);
int atp_sendrsp(int fd, at_inet_t *dest, int xo, u_short tid,
                at_resp_t *resp);

/* NBP: the Name Binding Protocol. */
int nbp_parse_entity(at_entity_t *entity, char *str);
int nbp_make_entity(at_entity_t *entity, char *object, char *type,
                    char *zone);
int nbp_confirm(at_entity_t *entity, at_inet_t *dest, at_retry_t *retry);
int nbp_lookup(at_entity_t *entity, at_nbptuple_t *buf, int max,
               at_retry_t *retry);
int nbp_register(at_entity_t *entity, int fd, at_retry_t *retry);
int nbp_remove(at_entity_t *entity, int fd);

/* PAP: the Printer Access Protocol. */
int pap_open(at_nbptuple_t *tuple);
int pap_read(int fd, u_char *data, int len);
int pap_read_ignore(int fd);
char *pap_status(at_nbptuple_t *tuple);
int pap_write(int fd, char *data, int len, int eof, int flush);
int pap_close(int fd);

/* ZIP: the Zone Information Protocol. */
int zip_getmyzone(char *ifName, at_nvestr_t *zone);
int zip_getzonelist(char *ifName, int *context, u_char *zones, int size);
int zip_getlocalzones(char *ifName, int *context, u_char *zones, int size);

/* The default node address and zone of an interface. */
int at_getdefaultaddr(char *ifName, struct at_addr *netAddr);
int at_getdefaultzone(char *ifName, at_nvestr_t *zone_name);
int at_setdefaultaddr(char *ifName, struct at_addr *netAddr);
int at_setdefaultzone(char *ifName, at_nvestr_t *zone_name);

__END_DECLS

#endif /* _APPLETALK_AT_PROTO_H_ */
