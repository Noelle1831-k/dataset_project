#include "common.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static int median_score(int *scores, int count) {
    if (count == 0) return 0;
    qsort(scores, (size_t)count, sizeof(int), compare_ints);
    if (count % 2 == 1) return scores[count / 2];
    return (scores[count / 2 - 1] + scores[count / 2]) / 2;
}

void met_report(Registry *reg) {
    int scores[MAX_STRATS];
    int total, moves = 0, high = 0, low = 0, i, arch;
    if (reg->count == 0) {
        printf("REPORT strategies=0 moves=0 total_score=0 avg_score=0 median_score=0 max_score=0 min_score=0\n");
        return;
    }
    total = reg_total_score(reg);
    for (i = 0; i < reg->count; ++i) {
        Strategy *item = &reg->items[i];
        moves += item->moves;
        scores[i] = item->score;
        if (i == 0 || item->score > high) high = item->score;
        if (i == 0 || item->score < low) low = item->score;
    }
    printf("REPORT strategies=%d moves=%d total_score=%d avg_score=%d median_score=%d max_score=%d min_score=%d\n",
           reg_count(reg), moves, total, total / reg_count(reg), median_score(scores, reg_count(reg)), high, low);
    for (arch = ARCH_RUSH; arch <= ARCH_HYBRID; ++arch) {
        int group_count = 0, group_moves = 0, group_score = 0;
        for (i = 0; i < reg->count; ++i) {
            if (reg->items[i].archetype != arch) continue;
            group_count += 1;
            group_moves += reg->items[i].moves;
            group_score += reg->items[i].score;
        }
        if (group_count > 0) {
            printf("ARCH %s count=%d moves=%d score=%d avg=%d\n", dom_arch_name(arch),
                   group_count, group_moves, group_score, group_score / group_count);
        }
    }
}
