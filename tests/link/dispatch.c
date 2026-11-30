/*
 * dispatch.c: use blocks (Block.h) and Grand Central Dispatch
 * (<dispatch/dispatch.h>) of Mac OS X 10.6, so that the program links
 * against the libSystem stub of 10.6. It uses a global queue, a group, a
 * semaphore, dispatch_once, dispatch_apply, a timer source and a copied
 * block. Compile it with -fblocks.
 */
#include <Block.h>
#include <dispatch/dispatch.h>
#include <stdio.h>

static dispatch_once_t once;
static int once_count;

/* Add one to the integer at CONTEXT (the function form of dispatch_async). */
static void add_one(void *context)
{
	++*(int *)context;
}

/* Return 0 when the blocks and the dispatch calls give the expected results. */
int main(void)
{
	__block int sum = 0;
	int base = 40;
	int (^add)(int) = ^(int x) { return base + x; };
	int (^copy)(int) = Block_copy(add);
	dispatch_queue_t q = dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0);
	dispatch_queue_t serial = dispatch_queue_create("org.clang-retro.dispatch", NULL);
	dispatch_group_t group = dispatch_group_create();
	dispatch_semaphore_t sem = dispatch_semaphore_create(0);
	dispatch_source_t timer;
	int calls = 0;

	if (copy(2) != 42)
		return 1;
	Block_release(copy);
	dispatch_group_async(group, serial, ^{ sum += 1; });
	dispatch_async_f(serial, &calls, add_one);
	dispatch_group_wait(group, DISPATCH_TIME_FOREVER);
	dispatch_apply(4, q, ^(size_t i) { (void)i; });
	dispatch_once(&once, ^{ once_count++; });
	dispatch_once(&once, ^{ once_count++; });
	timer = dispatch_source_create(DISPATCH_SOURCE_TYPE_TIMER, 0, 0, q);
	dispatch_source_set_timer(timer, dispatch_time(DISPATCH_TIME_NOW, 1000000), 1000000, 0);
	dispatch_source_set_event_handler(timer, ^{
		dispatch_source_cancel(timer);
		dispatch_semaphore_signal(sem);
	});
	dispatch_resume(timer);
	dispatch_semaphore_wait(sem, DISPATCH_TIME_FOREVER);
	dispatch_sync(serial, ^{ });
	dispatch_release(timer);
	dispatch_release(group);
	dispatch_release(serial);
	dispatch_release(sem);
	printf("sum %d calls %d once %d\n", sum, calls, once_count);
	return sum == 1 && calls == 1 && once_count == 1 ? 0 : 2;
}
