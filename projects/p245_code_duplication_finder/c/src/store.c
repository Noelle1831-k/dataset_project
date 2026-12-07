#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->hist_count = 0;
}

Block *find_block(Store *store, int block_id) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->blocks[index].id == block_id) {
            return &store->blocks[index];
        }
    }
    return NULL;
}

int insert_block(Store *store, const Block *block) {
    if (store->count >= MAX_BLOCKS) {
        return 0;
    }
    store->blocks[store->count] = *block;
    store->count += 1;
    return 1;
}

int remove_block(Store *store, int block_id) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->blocks[index].id == block_id) {
            for (int next = index; next + 1 < store->count; next += 1) {
                store->blocks[next] = store->blocks[next + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int replace_block(Store *store, const Block *block) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->blocks[index].id == block->id) {
            store->blocks[index] = *block;
            return 1;
        }
    }
    return 0;
}

static int compare_ids(const void *left, const void *right) {
    const Block *first = *(const Block *const *)left;
    const Block *second = *(const Block *const *)right;
    if (first->id < second->id) {
        return -1;
    }
    if (first->id > second->id) {
        return 1;
    }
    return 0;
}

void blocks_by_id(Store *store, Block *out[], int *out_count) {
    int count = 0;
    for (int index = 0; index < store->count; index += 1) {
        out[count] = &store->blocks[index];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(Block *), compare_ids);
    *out_count = count;
}

void clone_block(Block *dest, const Block *source) {
    *dest = *source;
}
