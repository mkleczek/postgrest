/*
 * The number of bytes allocated with malloc() and not freed yet, or -1 where
 * the C library doesn't tell.
 */
#include <stdlib.h>

#if defined(__APPLE__)
#include <malloc/malloc.h>
#elif defined(__GLIBC__)
#include <malloc.h>
#endif

long long
malloc_in_use(void)
{
#if defined(__APPLE__)
	malloc_statistics_t stats;

	malloc_zone_statistics(NULL, &stats);
	return (long long) stats.size_in_use;
#elif defined(__GLIBC__) && (__GLIBC__ > 2 || __GLIBC_MINOR__ >= 33)
	struct mallinfo2 info = mallinfo2();

	return (long long) (info.uordblks + info.hblkhd);
#else
	return -1;
#endif
}
