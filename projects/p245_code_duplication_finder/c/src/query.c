#include "app.h"

int matches(const Block *block, const char *prefix, long long min_line, long long max_line) {
    if (block->line < min_line || block->line > max_line) {
        return 0;
    }
    if (strcmp(prefix, "*") != 0 &&
        strncmp(block->file, prefix, strlen(prefix)) != 0) {
        return 0;
    }
    return 1;
}

static int compare_order(const void *left, const void *right) {
    const Block *first = *(const Block *const *)left;
    const Block *second = *(const Block *const *)right;
    if (first->line < second->line) {
        return -1;
    }
    if (first->line > second->line) {
        return 1;
    }
    int file_order = strcmp(first->file, second->file);
    if (file_order != 0) {
        return file_order;
    }
    if (first->id < second->id) {
        return -1;
    }
    if (first->id > second->id) {
        return 1;
    }
    return 0;
}

static void print_block(const Block *block) {
    printf("BLOCK %d %s %lld %d ", block->id, block->file, block->line, block->ntok);
    for (int index = 0; index < block->ntok; index += 1) {
        if (index > 0) {
            printf(",");
        }
        printf("%s", block->tokens[index]);
    }
    printf("\n");
}

void list_blocks(Store *store, const char *prefix, long long min_line, long long max_line) {
    Block *ordered[MAX_BLOCKS];
    Block *chosen[MAX_BLOCKS];
    int ordered_count = 0;
    int chosen_count = 0;
    blocks_by_id(store, ordered, &ordered_count);
    for (int index = 0; index < ordered_count; index += 1) {
        if (matches(ordered[index], prefix, min_line, max_line)) {
            chosen[chosen_count] = ordered[index];
            chosen_count += 1;
        }
    }
    qsort(chosen, (size_t)chosen_count, sizeof(Block *), compare_order);
    for (int index = 0; index < chosen_count; index += 1) {
        print_block(chosen[index]);
    }
    printf("END %d\n", chosen_count);
}
