#include "app.h"

static int same_tokens(const Block *left, const Block *right) {
    if (left->ntok != right->ntok) {
        return 0;
    }
    for (int index = 0; index < left->ntok; index += 1) {
        if (strcmp(left->tokens[index], right->tokens[index]) != 0) {
            return 0;
        }
    }
    return 1;
}

void print_stats(Store *store) {
    if (store->count == 0) {
        printf("STATS blocks=0 files=0 tokens=0 avg_tokens=0 avg_line=0 "
               "max_tokens=0 exact_pairs=0 near_pairs=0\n");
        printf("END 1\n");
        return;
    }
    long long total_tokens = 0;
    long long total_line = 0;
    int max_tokens = 0;
    int file_count = 0;
    for (int index = 0; index < store->count; index += 1) {
        Block *block = &store->blocks[index];
        total_tokens += block->ntok;
        total_line += block->line;
        if (block->ntok > max_tokens) {
            max_tokens = block->ntok;
        }
        int seen = 0;
        for (int prior = 0; prior < index; prior += 1) {
            if (strcmp(block->file, store->blocks[prior].file) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            file_count += 1;
        }
    }
    int exact_pairs = 0;
    int near_pairs = 0;
    for (int i = 0; i < store->count; i += 1) {
        for (int j = i + 1; j < store->count; j += 1) {
            if (same_tokens(&store->blocks[i], &store->blocks[j])) {
                exact_pairs += 1;
            }
            int lcs = 0;
            int longest = 0;
            if (similarity(&store->blocks[i], &store->blocks[j], &lcs, &longest) >= 7000) {
                near_pairs += 1;
            }
        }
    }
    long long avg_tokens = total_tokens / store->count;
    long long avg_line = total_line / store->count;
    printf("STATS blocks=%d files=%d tokens=%lld avg_tokens=%lld avg_line=%lld "
           "max_tokens=%d exact_pairs=%d near_pairs=%d\n",
           store->count, file_count, total_tokens, avg_tokens, avg_line, max_tokens,
           exact_pairs, near_pairs);
    printf("END 1\n");
}
