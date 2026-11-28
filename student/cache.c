#include "cache.h"

cache_t *cache_create(unsigned s, unsigned t, unsigned b, size_t E)
{
    /* TODO: Check the geometry and allocation sizes before creating the Cache. */
    /* TODO: Allocate and initialize the sets, lines and blocks.
       Release any storage already acquired if construction fails. */
#ifdef CACHE_BONUS_POOL
    /* Optional TODO: Allocate one block-data pool and assign each line its slice. */
#endif
    (void)s;
    (void)t;
    (void)b;
    (void)E;
    return NULL;
}

void cache_destroy(cache_t *cache)
{
    /* TODO: Release all storage owned by the Cache. Handle NULL safely. */
    /* Optional bonus: Release the pool once when lines refer to borrowed slices. */
    (void)cache;
}

int cache_read(cache_t *cache, const uint8_t *ram, size_t ram_size,
               size_t address, uint8_t *result)
{
    /* TODO: Validate the request and decode its address fields. */
    /* TODO (Mission 2): Search for a hit and handle a miss into a vacant line. */
    /* TODO (Mission 3): On a miss in a full set, select the LFU victim. */
    (void)cache;
    (void)ram;
    (void)ram_size;
    (void)address;
    (void)result;
    return -1;
}

int cache_write(cache_t *cache, uint8_t *ram, size_t ram_size,
                size_t address, uint8_t value)
{
    /* TODO (Mission 4): Reuse the read path's validation, lookup and fill.
       Apply write-through on a hit and write-allocate on a miss. */
    (void)cache;
    (void)ram;
    (void)ram_size;
    (void)address;
    (void)value;
    return -1;
}
