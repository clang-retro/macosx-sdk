/*
 * Copyright (c) 2002 Apple Computer, Inc. All rights reserved.
 *
 * @APPLE_LICENSE_HEADER_START@
 * 
 * The contents of this file constitute Original Code as defined in and
 * are subject to the Apple Public Source License Version 1.1 (the
 * "License").  You may not use this file except in compliance with the
 * License.  Please obtain a copy of the License at
 * http://www.apple.com/publicsource and read it before using this file.
 * 
 * This Original Code and all software distributed under the License are
 * distributed on an "AS IS" basis, WITHOUT WARRANTY OF ANY KIND, EITHER
 * EXPRESS OR IMPLIED, AND APPLE HEREBY DISCLAIMS ALL SUCH WARRANTIES,
 * INCLUDING WITHOUT LIMITATION, ANY WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE OR NON-INFRINGEMENT.  Please see the
 * License for the specific language governing rights and limitations
 * under the License.
 * 
 * @APPLE_LICENSE_HEADER_END@
 */
/*
 * Mach bootstrap interfaces (obsolete: header included only for compatibility)
 */
#ifndef	_MACH_BOOTSTRAP_H_
#define _MACH_BOOTSTRAP_H_

/*
 * clang-retro macosx-sdk changed this file on 2026-12-04: the interfaces
 * that Mac OS X 10.0 and 10.1 declare here (xnu-201) were added for these
 * releases.
 */
#include <AvailabilityMacros.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020
#include <sys/cdefs.h>
#include <mach/std_types.h>
#include <mach/mach_types.h>
__BEGIN_DECLS
extern kern_return_t bootstrap_ports(bootstrap_t bootstrap, mach_port_t *priv_host,
	mach_port_t *device_master, mach_port_t *wired_ledger, mach_port_t *paged_ledger,
	mach_port_t *host_security);
extern kern_return_t bootstrap_arguments(bootstrap_t bootstrap, task_t task,
	pointer_t *arguments, mach_msg_type_number_t *argumentsCnt);
extern kern_return_t bootstrap_environment(bootstrap_t bootstrap, task_t task,
	pointer_t *environment, mach_msg_type_number_t *environmentCnt);
extern kern_return_t bootstrap_completed(bootstrap_t bootstrap, task_t task);
__END_DECLS
#endif	/* MAC_OS_X_VERSION_MAX_ALLOWED < 1020 */

#endif /* _MACH_BOOTSTRAP_H_ */
