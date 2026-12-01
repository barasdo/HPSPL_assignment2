#include "cache.h"

#include <pthread.h>
#include <stdlib.h>

typedef struct {
    cache_t *cache;
    const uint8_t *ram;
    size_t ram_size;
    const size_t *requests;
    size_t count;
    uint8_t *results;
    unsigned id;
} worker_args_t;

static void *worker(void *arg)
{
    const worker_args_t *a = arg;

    for (size_t i = 0; i < a->count; i++) {
        size_t set = (a->requests[i] >> a->cache->b) & (a->cache->S - 1);
        if ((set & 1) == a->id)
            cache_read(a->cache, a->ram, a->ram_size, a->requests[i], &a->results[i]);
    }
    return NULL;
}

int cache_read_parallel(cache_t *cache, const uint8_t *ram, size_t ram_size,
                        const size_t *requests, size_t count, uint8_t *results)
{
    if (cache == NULL || ram == NULL)
        return -1;
    if ((unsigned long long)cache->s + cache->t + cache->b >= sizeof(size_t) * 8)
        return -1;
    if (ram_size != (size_t)1 << (cache->s + cache->t + cache->b))
        return -1;
    if (count > 0) {
        if (requests == NULL || results == NULL)
            return -1;
        for (size_t i = 0; i < count; i++) {
            if (requests[i] >= ram_size)
                return -1;
        }
    }

    worker_args_t args[2];
    pthread_t threads[2];
    for (unsigned id = 0; id < 2; id++) {
        args[id].cache = cache;
        args[id].ram = ram;
        args[id].ram_size = ram_size;
        args[id].requests = requests;
        args[id].count = count;
        args[id].results = results;
        args[id].id = id;
    }

    if (pthread_create(&threads[0], NULL, worker, &args[0]) != 0)
        return -1;
    if (pthread_create(&threads[1], NULL, worker, &args[1]) != 0) {
        if (pthread_join(threads[0], NULL) != 0)
            abort();
        return -1;
    }

    if (pthread_join(threads[0], NULL) != 0)
        abort();
    if (pthread_join(threads[1], NULL) != 0)
        abort();
    return 0;
}
