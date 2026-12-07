#include "app.h"

const char *const GRADE_NAMES[5] = {"TRIVIAL", "EASY", "NORMAL", "HARD", "BRUTAL"};
static const long long THRESHOLDS[4] = {20, 40, 60, 80};

long long compute_difficulty(const Quest *quest) {
    long long risk = quest->enemy * 3 + quest->skills * 7;
    long long slack = quest->timeLimit - 100;
    long long penalty = 0;
    if (slack < 0) {
        penalty = (-slack) * 2;
    }
    long long raw = risk + penalty;
    return (raw + 5) / 10;
}

const char *grade_of(long long difficulty) {
    int index = 0;
    while (index < 4) {
        if (difficulty < THRESHOLDS[index]) {
            return GRADE_NAMES[index];
        }
        index += 1;
    }
    return GRADE_NAMES[4];
}

int grade_index(const char *name) {
    int index = 0;
    while (index < 5) {
        if (strcmp(GRADE_NAMES[index], name) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int rank_compare(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->difficulty != b->difficulty) {
        if (a->difficulty > b->difficulty) {
            return -1;
        }
        return 1;
    }
    return strcmp(a->quest->qid, b->quest->qid);
}

void rank_sort(RankEntry *entries, size_t *count, long long limit) {
    if (*count > 1) {
        qsort(entries, *count, sizeof(RankEntry), rank_compare);
    }
    if ((long long)*count > limit) {
        *count = (size_t)limit;
    }
}

void cmd_rate(Store *store, char tokens[][MAX_TOKEN], int ntok) {
    int argc = ntok - 1;
    if (argc != 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    Quest *quest = store_find_active(store, tokens[1]);
    if (quest == NULL) {
        printf("ERR NO_ENTRY\n");
        return;
    }
    long long difficulty = compute_difficulty(quest);
    printf("RATE %s %lld %s\n", quest->qid, difficulty, grade_of(difficulty));
}
