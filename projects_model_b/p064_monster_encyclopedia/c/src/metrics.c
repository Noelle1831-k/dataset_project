#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

void met_report(const Registry *reg) {
    int64_t hp[MAX_MONSTERS];
    int count = reg->count;
    int64_t bosses = 0, max_reward = 0, hp_total = 0;
    for (int i = 0; i < count; ++i) {
        hp[i] = reg->items[i].hp;
        hp_total += hp[i];
        if (reg->items[i].reward >= 50) ++bosses;
        if (reg->items[i].reward > max_reward) max_reward = reg->items[i].reward;
    }
    qsort(hp, (size_t)count, sizeof(hp[0]), compare_values);
    int64_t median = count == 0 ? 0 : hp[(count - 1) / 2];
    int64_t p90 = count == 0 ? 0 : hp[((count - 1) * 90) / 100];
    int64_t avg_reward = count == 0 ? 0 : reg->earned / count;
    int64_t avg_hp = count == 0 ? 0 : hp_total / count;
    printf("REPORT monsters=%d defeated=%d reward_total=%" PRId64 " bosses=%" PRId64
           " avg_reward=%" PRId64 " avg_hp=%" PRId64 " median_hp=%" PRId64
           " p90_hp=%" PRId64 " max_reward=%" PRId64 "\n",
           count, reg_defeated(reg), reg->earned, bosses, avg_reward, avg_hp,
           median, p90, max_reward);
}
