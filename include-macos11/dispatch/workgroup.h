/*
 * clang-retro macosx-sdk changed this file on 2026-12-22: the RC_HIDE_ blocks were removed, TARGET_OS_BRIDGE became 0 and 10.16 became 11.0 in the availability, as the SDK of macOS 11 and later has the header.
 * The original file is libdispatch-1271.100.5/os/workgroup.h of the Darwin sources.
 */
/*
 * Copyright (c) 2020 Apple Inc. All rights reserved.
 *
 * @APPLE_APACHE_LICENSE_HEADER_START@
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * @APPLE_APACHE_LICENSE_HEADER_END@
 */

#ifndef __OS_WORKGROUP__
#define __OS_WORKGROUP__

#ifndef __OS_WORKGROUP_INDIRECT__
#define __OS_WORKGROUP_INDIRECT__
#endif /* __OS_WORKGROUP_INDIRECT__ */

#include <os/workgroup_base.h>
#include <os/workgroup_object.h>
#include <os/workgroup_interval.h>
#include <os/workgroup_parallel.h>

#undef __OS_WORKGROUP_INDIRECT__

#endif /* __OS_WORKGROUP__ */
