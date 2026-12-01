/*
 * lion.c: use the C library and Grand Central Dispatch functions that
 * are new in Mac OS X 10.7, so that the program links against the
 * libSystem stub of 10.7. It uses strndup, strnlen, wcsdup, getline,
 * dprintf, dispatch I/O and dispatch data. Compile it with -fblocks.
 */
#include <dispatch/dispatch.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wchar.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	static const char text[] = "lion";
	char *copy = strndup("lion and tiger", 4);
	wchar_t *wide = wcsdup(L"lion");
	char *line = NULL;
	size_t cap = 0;
	dispatch_queue_t queue = dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0);
	dispatch_data_t data;
	dispatch_io_t channel;
	__block int done = 0;

	if (copy == NULL || strcmp(copy, text) != 0 || strnlen(copy, 2) != 2)
		return 1;
	if (wide == NULL || wcslen(wide) != 4)
		return 2;
	if (dprintf(STDOUT_FILENO, "%s\n", copy) != 5)
		return 3;
	(void)getline(&line, &cap, stdin);
	data = dispatch_data_create(text, sizeof text - 1, queue, DISPATCH_DATA_DESTRUCTOR_DEFAULT);
	if (dispatch_data_get_size(data) != sizeof text - 1)
		return 4;
	channel = dispatch_io_create(DISPATCH_IO_STREAM, STDOUT_FILENO, queue, ^(int error) {
		(void)error;
	});
	dispatch_io_write(channel, 0, data, queue, ^(bool finished, dispatch_data_t rest, int error) {
		(void)rest;
		(void)error;
		if (finished)
			done = 1;
	});
	dispatch_io_close(channel, 0);
	dispatch_release(channel);
	dispatch_release(data);
	free(line);
	free(wide);
	free(copy);
	/* The write ends after main returns; the program only links. */
	(void)done;
	return 0;
}
