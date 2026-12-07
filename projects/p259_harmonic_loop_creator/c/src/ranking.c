#include "app.h"

static int tritone_pairs(const int *intervals, int length) {
    int count = 0;
    for (int left = 0; left < length; left += 1) {
        for (int right = left + 1; right < length; right += 1) {
            if ((intervals[right] - intervals[left]) % 12 == 6) {
                count += 1;
            }
        }
    }
    return count;
}

static int second_gaps(const int *intervals, int length) {
    int count = 0;
    for (int index = 1; index < length; index += 1) {
        int gap = intervals[index] - intervals[index - 1];
        if (gap <= 2) {
            count += 1;
        }
    }
    return count;
}

static int tension_score(int root, int quality) {
    const int *intervals = QUAL_IVS[quality];
    int length = QUAL_LEN[quality];
    int span = intervals[length - 1] - intervals[0];
    int score = 4 * length;
    score += 3 * tritone_pairs(intervals, length);
    score += 2 * span;
    score -= second_gaps(intervals, length);
    score += (root * 7) % 5;
    return score;
}

typedef struct {
    int score;
    char id[ID_MAX];
    int pos;
} Scored;

void cmd_rank(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    int top = 0;
    if (!parse_int(tokens[1], 1, 64, &top)) {
        printf("ERR RANGE\n");
        return;
    }
    Scored rows[MAX_STEPS];
    for (int index = 0; index < store->count; index += 1) {
        Step *step = &store->steps[index];
        rows[index].score = tension_score(step->root, quality_index(step->quality));
        strcpy(rows[index].id, step->id);
        rows[index].pos = index;
    }
    int size = store->count;
    for (int index = 1; index < size; index += 1) {
        Scored key = rows[index];
        int slot = index - 1;
        while (slot >= 0) {
            int lower = rows[slot].score < key.score;
            int tie = rows[slot].score == key.score && strcmp(rows[slot].id, key.id) > 0;
            if (!lower && !tie) {
                break;
            }
            rows[slot + 1] = rows[slot];
            slot -= 1;
        }
        rows[slot + 1] = key;
    }
    int limit = top < size ? top : size;
    printf("RANK %d\n", limit);
    for (int index = 0; index < limit; index += 1) {
        printf("%d %s %d\n", rows[index].pos, rows[index].id, rows[index].score);
    }
    printf("END\n");
}
