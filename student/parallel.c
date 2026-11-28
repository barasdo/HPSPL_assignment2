#include "cache.h"

int cache_read_parallel(cache_t *cache, const uint8_t *ram, size_t ram_size,
                        const size_t *requests, size_t count, uint8_t *results)
{
    /* TODO: Validate the complete batch before launching the workers. */
    /* TODO: Give each worker its sets and store each result at its original index. */
    /* TODO: Join the started workers and handle thread creation and join errors. */
    (void)cache;
    (void)ram;
    (void)ram_size;
    (void)requests;
    (void)count;
    (void)results;
    return -1;
}
