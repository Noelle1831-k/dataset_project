#include "app.h"

static int candidates_slots[MAX_FRAMES];
static int chosen_slots[MAX_FRAMES];
static int pool_slots[MAX_FRAMES];

static int seed_sorted(Store *store, const int *source, int count, int *target) {
    int out = 0;
    for (int i = 0; i < count; i += 1) {
        int frameSlot = source[i];
        int pos = out;
        for (int j = 0; j < out; j += 1) {
            if (frame_compare(&store->frames[frameSlot], &store->frames[target[j]]) < 0) {
                pos = j;
                break;
            }
        }
        for (int j = out; j > pos; j -= 1) {
            target[j] = target[j - 1];
        }
        target[pos] = frameSlot;
        out += 1;
    }
    return out;
}

void cmd_rank(Store *store, int k) {
    if (k <= 0 || k > 100) {
        print_err("RANGE");
        return;
    }
    for (int i = 0; i < store->orderCount; i += 1) {
        candidates_slots[i] = store->order[i];
    }
    int candidateCount = store->orderCount;
    int sortedCount;
    if (candidateCount > 64) {
        sortedCount = seed_sorted(store, candidates_slots, candidateCount, pool_slots);
        int take = k + 8;
        if (sortedCount < take) {
            take = sortedCount;
        }
        candidateCount = take;
        for (int i = 0; i < take; i += 1) {
            chosen_slots[i] = pool_slots[i];
        }
    } else {
        sortedCount = seed_sorted(store, candidates_slots, candidateCount, pool_slots);
        candidateCount = sortedCount;
        for (int i = 0; i < sortedCount; i += 1) {
            chosen_slots[i] = pool_slots[i];
        }
    }
    int chosen = 0;
    while (chosen < k && chosen < candidateCount) {
        int best = chosen;
        for (int i = chosen + 1; i < candidateCount; i += 1) {
            if (frame_compare(&store->frames[chosen_slots[i]], &store->frames[chosen_slots[best]]) < 0) {
                best = i;
            }
        }
        if (best != chosen) {
            int tmp = chosen_slots[chosen];
            chosen_slots[chosen] = chosen_slots[best];
            chosen_slots[best] = tmp;
        }
        chosen += 1;
    }
    printf("RANK %d\n", chosen);
    for (int i = 0; i < chosen; i += 1) {
        Frame *frame = &store->frames[chosen_slots[i]];
        printf("#%d %s %d\n", i + 1, frame->fid, frame->rating);
    }
}
