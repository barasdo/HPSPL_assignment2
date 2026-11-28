#include "cache.h"

#include <stdlib.h>
#include <string.h>

cache_t *cache_create(unsigned s, unsigned t, unsigned b, size_t E)
{
    const unsigned W = (unsigned)(sizeof(size_t) * 8);

    if (E == 0)
        return NULL;
    if ((unsigned long long)s + t + b >= W)
        return NULL;

    size_t S = (size_t)1 << s;
    size_t B = (size_t)1 << b;

    if (S > SIZE_MAX / sizeof(cache_line_t *))
        return NULL;
    if (E > SIZE_MAX / sizeof(cache_line_t))
        return NULL;
    if (E > SIZE_MAX / S)
        return NULL;
    if (S * E > SIZE_MAX / B)
        return NULL;

    cache_t *cache = calloc(1, sizeof(*cache));
    if (cache == NULL)
        return NULL;
    cache->s = s;
    cache->t = t;
    cache->b = b;
    cache->E = E;
    cache->S = S;
    cache->B = B;

    cache->sets = calloc(S, sizeof(cache_line_t *));
    if (cache->sets == NULL) {
        free(cache);
        return NULL;
    }

#ifdef CACHE_BONUS_POOL
    /* Optional TODO: Allocate one block-data pool and assign each line its slice. */
#endif

    for (size_t i = 0; i < S; i++) {
        cache->sets[i] = calloc(E, sizeof(cache_line_t));
        if (cache->sets[i] == NULL) {
            cache_destroy(cache);
            return NULL;
        }
        for (size_t j = 0; j < E; j++) {
            cache->sets[i][j].block = calloc(B, 1);
            if (cache->sets[i][j].block == NULL) {
                cache_destroy(cache);
                return NULL;
            }
        }
    }
    return cache;
}

void cache_destroy(cache_t *cache)
{
    if (cache == NULL)
        return;
    if (cache->sets != NULL) {
        for (size_t i = 0; i < cache->S; i++) {
            if (cache->sets[i] == NULL)
                continue;
            for (size_t j = 0; j < cache->E; j++)
                free(cache->sets[i][j].block);
            free(cache->sets[i]);
        }
        free(cache->sets);
    }
    free(cache->block_pool);
    free(cache);
}

static int cache_access(cache_t *cache, const uint8_t *ram, size_t ram_size,
                        size_t address, cache_line_t **line_out, size_t *offset_out)
{
    if (cache == NULL || ram == NULL)
        return -1;
    if ((unsigned long long)cache->s + cache->t + cache->b >= sizeof(size_t) * 8)
        return -1;
    if (ram_size != (size_t)1 << (cache->s + cache->t + cache->b))
        return -1;
    if (address >= ram_size)
        return -1;

    size_t offset = address & (cache->B - 1);
    size_t set_index = (address >> cache->b) & (cache->S - 1);
    size_t tag = address >> (cache->s + cache->b);
    cache_line_t *set = cache->sets[set_index];

    for (size_t way = 0; way < cache->E; way++) {
        if (set[way].valid && set[way].tag == tag) {
            if (set[way].frequency != UINT32_MAX)
                set[way].frequency++;
            *line_out = &set[way];
            *offset_out = offset;
            return 0;
        }
    }

    cache_line_t *victim = NULL;
    for (size_t way = 0; way < cache->E; way++) {
        if (!set[way].valid) {
            victim = &set[way];
            break;
        }
    }
    if (victim == NULL) {
        victim = &set[0];
        for (size_t way = 1; way < cache->E; way++) {
            if (set[way].frequency < victim->frequency)
                victim = &set[way];
        }
    }

    memcpy(victim->block, ram + (address - offset), cache->B);
    victim->tag = tag;
    victim->valid = 1;
    victim->frequency = 1;
    *line_out = victim;
    *offset_out = offset;
    return 0;
}

int cache_read(cache_t *cache, const uint8_t *ram, size_t ram_size,
               size_t address, uint8_t *result)
{
    if (result == NULL)
        return -1;

    cache_line_t *line;
    size_t offset;
    if (cache_access(cache, ram, ram_size, address, &line, &offset) != 0)
        return -1;

    *result = line->block[offset];
    return 0;
}

int cache_write(cache_t *cache, uint8_t *ram, size_t ram_size,
                size_t address, uint8_t value)
{
    cache_line_t *line;
    size_t offset;
    if (cache_access(cache, ram, ram_size, address, &line, &offset) != 0)
        return -1;

    line->block[offset] = value;
    ram[address] = value;
    return 0;
}
