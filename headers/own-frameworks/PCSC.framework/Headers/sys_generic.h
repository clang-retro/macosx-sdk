/*
 * sys_generic.h: the system call layer of PC/SC Lite (Mac OS X 10.1).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PC/SC Lite documentation.
 *
 * Only the PCSC framework of Mac OS X 10.1 has these functions. For a
 * later release, this header declares nothing.
 */
#ifndef __sys_generic_h__
#define __sys_generic_h__

#include <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1020

#ifdef __cplusplus
extern "C" {
#endif

/* Stops the thread for a number of seconds. */
int SYS_Sleep(int seconds);
/* Stops the thread for a number of microseconds. */
int SYS_USleep(int microseconds);
/* Opens a file with flags and a mode. Returns the descriptor. */
int SYS_OpenFile(char *path, int flags, int mode);
/* Closes a file descriptor. */
int SYS_CloseFile(int fd);
/* Removes a file. */
int SYS_RemoveFile(char *path);
/* Changes the mode of a file. */
int SYS_Chmod(const char *path, int mode);
/* Makes a FIFO. */
int SYS_Mkfifo(const char *path, int mode);
/* Makes a special file. */
int SYS_Mknod(const char *path, int mode, int device);
/* Returns the user ID of the process. */
int SYS_GetUID();
/* Returns the group ID of the process. */
int SYS_GetGID();
/* Changes the owner and the group of a file. */
int SYS_Chown(const char *path, int owner, int group);
/* Changes the permissions of a file. */
int SYS_ChangePermissions(char *path, int mode);
/* Locks a file. */
int SYS_LockFile(int fd);
/* Locks a file and waits until the lock is available. */
int SYS_LockAndBlock(int fd);
/* Unlocks a file. */
int SYS_UnlockFile(int fd);
/* Sets the position in a file. */
int SYS_SeekFile(int fd, int offset);
/* Reads from a file. */
int SYS_ReadFile(int fd, char *buffer, int count);
/* Writes to a file. */
int SYS_WriteFile(int fd, char *buffer, int count);
/* Returns the size of a memory page. */
int SYS_GetPageSize(void);
/* Maps a file into memory for the process. */
void *SYS_MemoryMap(int size, int fd, int offset);
/* Maps a file into memory that other processes can share. */
void *SYS_PublicMemoryMap(int size, int fd, int offset);
/* Makes a new process. */
int SYS_Fork();
/* Waits for a process. */
int SYS_Wait(int pid, int flags);
/* Gets the status of a file descriptor. */
int SYS_Stat(int fd);
/* Returns a random number in a range. */
int SYS_Random(int seed, float low, float high);
/* Returns a seed for SYS_Random. */
int SYS_GetSeed();
/* Stops the process. */
int SYS_Exit(int status);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED < 1020 */

#endif /* __sys_generic_h__ */
