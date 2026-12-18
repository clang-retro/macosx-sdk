/*
 * mountainlion.c: use the C library and user lookup functions that are
 * new in Mac OS X 10.8, so that the program links against the libSystem
 * stub of 10.8. It uses mkpath_np, sync_volume_np, regncomp, regnexec,
 * asl_log_descriptor, getpwuuid and getgruuid.
 */
#include <asl.h>
#include <grp.h>
#include <pwd.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <uuid/uuid.h>

/* From 10.12, asl.h marks asl_log_descriptor as deprecated. */
#pragma clang diagnostic ignored "-Wdeprecated-declarations"

/* Return 0 when every call gives the expected result. */
int main(void)
{
	static const char pattern[] = "li(on)";
	static const char text[] = "mountain lion";
	regex_t re;
	regmatch_t match[2];
	uuid_t id;

	if (regncomp(&re, pattern, strlen(pattern), REG_EXTENDED) != 0)
		return 1;
	if (regnexec(&re, text, strlen(text), 2, match, 0) != 0)
		return 2;
	regfree(&re);
	if (match[0].rm_so != 9)
		return 3;
	(void)mkpath_np("/tmp/mountainlion/a/b", 0755);
	(void)sync_volume_np("/", 0);
	(void)asl_log_descriptor(NULL, NULL, ASL_LEVEL_NOTICE, STDOUT_FILENO, ASL_LOG_DESCRIPTOR_WRITE);
	uuid_clear(id);
	(void)getpwuuid(id);
	(void)getgruuid(id);
	return 0;
}
