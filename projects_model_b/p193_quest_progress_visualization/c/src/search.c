#include "common.h"

static int global_sort_key = SORT_ID;
static int global_direction = DIR_ASC;

static int compare_ids(const Quest *left, const Quest *right)
{
    return strcmp(left->id, right->id);
}

static int compare_filtered(const void *left_ptr, const void *right_ptr)
{
    const Quest *left = (const Quest *)left_ptr;
    const Quest *right = (const Quest *)right_ptr;
    if (global_sort_key == SORT_ID) {
        int comparison = compare_ids(left, right);
        return global_direction == DIR_DESC ? -comparison : comparison;
    }
    int64_t left_value = global_sort_key == SORT_REWARD ? left->reward : dom_percent_bps(left);
    int64_t right_value = global_sort_key == SORT_REWARD ? right->reward : dom_percent_bps(right);
    if (left_value != right_value) {
        if (global_direction == DIR_DESC) {
            return left_value > right_value ? -1 : 1;
        }
        return left_value < right_value ? -1 : 1;
    }
    return compare_ids(left, right);
}

static int compare_leaderboard(const void *left_ptr, const void *right_ptr)
{
    const Quest *left = (const Quest *)left_ptr;
    const Quest *right = (const Quest *)right_ptr;
    if (left->reward != right->reward) {
        return left->reward > right->reward ? -1 : 1;
    }
    return compare_ids(left, right);
}

void srch_filter(const Quest *quests, int count, const FilterSpec *spec)
{
    Quest selected[QUEST_MAX];
    int found = 0;
    for (int i = 0; i < count; i++) {
        const Quest *quest = &quests[i];
        if (spec->has_status && quest->status != spec->status) {
            continue;
        }
        if (quest->reward < spec->min_reward || quest->reward > spec->max_reward) {
            continue;
        }
        selected[found] = *quest;
        found++;
    }
    global_sort_key = spec->sort_key;
    global_direction = spec->direction;
    if (found > 1) {
        qsort(selected, (size_t)found, sizeof(Quest), compare_filtered);
    }
    int shown = found;
    if ((int64_t)shown > spec->limit) {
        shown = (int)spec->limit;
    }
    printf("FILTER matched=%d count=%d\n", found, shown);
    for (int i = 0; i < shown; i++) {
        printf("Q ");
        dom_print_row(&selected[i]);
        printf("\n");
    }
}

void srch_leaderboard(const Quest *quests, int count, int64_t limit)
{
    Quest ranked[QUEST_MAX];
    for (int i = 0; i < count; i++) {
        ranked[i] = quests[i];
    }
    if (count > 1) {
        qsort(ranked, (size_t)count, sizeof(Quest), compare_leaderboard);
    }
    int shown = count;
    if ((int64_t)shown > limit) {
        shown = (int)limit;
    }
    printf("LEADERBOARD count=%d\n", shown);
    for (int i = 0; i < shown; i++) {
        printf("RANK %d id=%s reward=%" PRId64 " percent=%" PRId64 "\n",
               i + 1, ranked[i].id, ranked[i].reward, dom_percent_bps(&ranked[i]));
    }
}
