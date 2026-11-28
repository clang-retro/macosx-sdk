/* A C program that uses the C library, a static constructor and the
 * math library. tests/link-check.sh links it for each release. */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int value;

/* setup: runs before main and sets value. */
__attribute__((constructor)) static void setup(void) { value = 42; }

/* main: prints a line that uses the C library and the constructor. */
int main(int argc, char **argv) {
  char buf[32];
  snprintf(buf, sizeof buf, "%d", value + (int)floor(1.5));
  printf("hello %s %s %d\n", buf, argv[0], toupper('a') == 'A' && argc > 0);
  return strcmp(buf, "43") != 0;
}
