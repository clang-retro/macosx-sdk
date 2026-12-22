/* Calls C library, POSIX and dyld functions of macOS 11. */
#include <dirent.h>
#include <mach-o/dyld.h>
#include <pthread.h>
#include <resolv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

/* Count the entries of the current folder. */
static int count_entries(void) {
  DIR *d = opendir(".");
  int n = 0;
  if (!d)
    return -1;
  while (readdir(d))
    n++;
  closedir(d);
  return n;
}

/* Run the checks and print the results. */
int main(void) {
  struct stat st;
  struct timespec ts;
  char *s = strdup("hello");
  _Static_assert(sizeof(long) == 8, "LP64");
  clock_gettime(CLOCK_MONOTONIC, &ts);
  printf("%s %d %d %d %d\n", s, stat(".", &st), count_entries(),
         pthread_self() != 0, _dyld_image_count() > 0);
  free(s);
  return 0;
}
