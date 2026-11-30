/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * The start and stop routines of a small kernel extension in C: they
 * check that the BSD and Mach headers of Kernel.framework compile.
 */
#include <mach/mach_types.h>
#include <mach/kmod.h>
#include <libkern/libkern.h>
#include <libkern/OSMalloc.h>
#include <libkern/OSAtomic.h>
#include <libkern/version.h>
#include <kern/locks.h>
#include <kern/thread_call.h>
#include <kern/clock.h>
#include <sys/param.h>
#include <sys/systm.h>
#include <sys/types.h>
#include <sys/kernel_types.h>
#include <sys/sysctl.h>
#include <sys/kpi_mbuf.h>
#include <sys/kpi_socket.h>
#include <sys/kpi_socketfilter.h>
#include <sys/kern_control.h>
#include <sys/vnode.h>
#include <sys/mount.h>
#include <sys/proc.h>
#include <net/kpi_interface.h>
#include <netinet/in.h>
#include <netinet/kpi_ipfilter.h>

kern_return_t TestKext_start(kmod_info_t *ki, void *data);
kern_return_t TestKext_stop(kmod_info_t *ki, void *data);

static OSMallocTag tag;
static lck_grp_t *group;
static lck_mtx_t *mutex;
static SInt32 starts;

kern_return_t TestKext_start(kmod_info_t *ki, void *data)
{
    uint64_t now;
    char *p;

    (void)data;
    tag = OSMalloc_Tagalloc("org.clangretro.test", OSMT_DEFAULT);
    group = lck_grp_alloc_init("org.clangretro.test", LCK_GRP_ATTR_NULL);
    mutex = lck_mtx_alloc_init(group, LCK_ATTR_NULL);
    if (tag == NULL || group == NULL || mutex == NULL)
        return KERN_FAILURE;
    lck_mtx_lock(mutex);
    OSIncrementAtomic(&starts);
    lck_mtx_unlock(mutex);
    p = OSMalloc(16, tag);
    if (p != NULL) {
        strncpy(p, ki->name, 15);
        p[15] = '\0';
        OSFree(p, 16, tag);
    }
    clock_get_uptime(&now);
    printf("TestKext %s started on Darwin %d.%d (pid %d)\n", ki->version,
           VERSION_MAJOR, VERSION_MINOR, proc_selfpid());
    return KERN_SUCCESS;
}

kern_return_t TestKext_stop(kmod_info_t *ki, void *data)
{
    (void)ki;
    (void)data;
    lck_mtx_free(mutex, group);
    lck_grp_free(group);
    OSMalloc_Tagfree(tag);
    return KERN_SUCCESS;
}
