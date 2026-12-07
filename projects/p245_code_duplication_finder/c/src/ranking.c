#include "app.h"

typedef struct {
    int first;
    int second;
    int score;
    int lcs;
    int longest;
} Candidate;

int lcs_length(const Block *left, const Block *right) {
    int table[MAX_TOKENS + 1][MAX_TOKENS + 1];
    memset(table, 0, sizeof(table));
    for (int i = 1; i <= left->ntok; i += 1) {
        for (int j = 1; j <= right->ntok; j += 1) {
            if (strcmp(left->tokens[i - 1], right->tokens[j - 1]) == 0) {
                table[i][j] = table[i - 1][j - 1] + 1;
            } else if (table[i - 1][j] >= table[i][j - 1]) {
                table[i][j] = table[i - 1][j];
            } else {
                table[i][j] = table[i][j - 1];
            }
        }
    }
    return table[left->ntok][right->ntok];
}

int similarity(const Block *left, const Block *right, int *lcs, int *longest) {
    *lcs = lcs_length(left, right);
    *longest = left->ntok > right->ntok ? left->ntok : right->ntok;
    return (10000 * (*lcs)) / (*longest);
}

static int compare_pairs(const void *left, const void *right) {
    const Candidate *first = (const Candidate *)left;
    const Candidate *second = (const Candidate *)right;
    if (first->score != second->score) {
        return first->score > second->score ? -1 : 1;
    }
    if (first->first != second->first) {
        return first->first < second->first ? -1 : 1;
    }
    if (first->second != second->second) {
        return first->second < second->second ? -1 : 1;
    }
    return 0;
}

void find_pairs(Store *store, int threshold, int limit) {
    Block *ordered[MAX_BLOCKS];
    int ordered_count = 0;
    Candidate pairs[MAX_BLOCKS * (MAX_BLOCKS - 1) / 2];
    int pair_count = 0;
    blocks_by_id(store, ordered, &ordered_count);
    for (int i = 0; i < ordered_count; i += 1) {
        for (int j = i + 1; j < ordered_count; j += 1) {
            int lcs = 0;
            int longest = 0;
            int score = similarity(ordered[i], ordered[j], &lcs, &longest);
            if (score >= threshold) {
                pairs[pair_count].first = ordered[i]->id;
                pairs[pair_count].second = ordered[j]->id;
                pairs[pair_count].score = score;
                pairs[pair_count].lcs = lcs;
                pairs[pair_count].longest = longest;
                pair_count += 1;
            }
        }
    }
    qsort(pairs, (size_t)pair_count, sizeof(Candidate), compare_pairs);
    int shown = pair_count < limit ? pair_count : limit;
    for (int index = 0; index < shown; index += 1) {
        printf("PAIR %d %d %d %d %d\n", pairs[index].first, pairs[index].second,
               pairs[index].score, pairs[index].lcs, pairs[index].longest);
    }
    printf("END %d\n", shown);
}
