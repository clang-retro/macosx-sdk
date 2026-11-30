/*
 * libsystem105.c: call some functions of the libSystem, libedit, CUPS,
 * curl, SQLite and iODBC headers of Mac OS X 10.5 (posix_spawn,
 * copyfile, the atomic queues, backtrace, libproc and the newer library
 * functions), so that the program links against their stubs.
 */
#include <spawn.h>
#include <copyfile.h>
#include <removefile.h>
#include <execinfo.h>
#include <libproc.h>
#include <string.h>
#include <unistd.h>
#include <libkern/OSAtomic.h>
#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <cups/cups.h>
#include <cups/array.h>
#include <cups/file.h>
#include <curl/curl.h>
#include <sqlite3.h>
#include <iodbcinst.h>

extern char **environ;

/* Return 0. The calls are made only when argc is large, so the program
   does not do anything when it runs. */
int main(int argc, char **argv)
{
	static OSQueueHead queue = OS_ATOMIC_QUEUE_INIT;
	posix_spawnattr_t attr;
	pid_t pid;
	void *frames[4];
	char path[PROC_PIDPATHINFO_MAXSIZE];
	unsigned char uuid[16];
	struct timespec wait = { 0, 0 };
	cups_array_t *array;
	sqlite3_stmt *stmt;

	if (argc < 100)
		return 0;
	posix_spawnattr_init(&attr);
	posix_spawn(&pid, argv[0], NULL, &attr, argv, environ);
	posix_spawnattr_destroy(&attr);
	copyfile(argv[0], argv[1], NULL, COPYFILE_ALL);
	removefile(argv[1], NULL, REMOVEFILE_RECURSIVE);
	backtrace(frames, 4);
	proc_pidpath(getpid(), path, sizeof(path));
	OSAtomicEnqueue(&queue, frames, 0);
	OSAtomicDequeue(&queue, 0);
	memset_pattern4(path, "abcd", sizeof(path));
	gethostuuid(uuid, &wait);
	rl_insert_text("x");
	history_truncate_file(NULL, 10);
	array = cupsArrayNew(NULL, NULL);
	cupsArrayDelete(array);
	cupsFileClose(cupsFileOpen(argv[0], "r"));
	cupsRemoveDest(NULL, 0, 0, NULL);
	curl_multi_socket_action(curl_multi_init(), CURL_SOCKET_TIMEOUT, 0, &argc);
	curl_easy_escape(curl_easy_init(), "a b", 3);
	sqlite3_prepare_v2(NULL, "", 0, &stmt, NULL);
	sqlite3_enable_shared_cache(1);
	SQLValidDSNW(L"x");
	return 0;
}
