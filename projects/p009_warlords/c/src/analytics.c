#include "app.h"

static int analytics_compare_int(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    } else if (left > right) {
        return 1;
    }
    return 0;
}

Stats analytics_collect(World *world, const char *owner, int has_owner) {
    int troops[MAX_PROVINCES];
    int count = 0;
    int total_gold = 0;
    for (int index = 0; index < world->count; index += 1) {
        Province *province = &world->items[index];
        if (has_owner && strcmp(province->owner, owner) != 0) {
            continue;
        }
        troops[count] = province->troops;
        count += 1;
        total_gold += province->gold;
    }
    Stats stats;
    stats.count = count;
    stats.troops = 0;
    stats.gold = total_gold;
    for (int index = 0; index < count; index += 1) {
        stats.troops += troops[index];
    }
    if (count == 0) {
        stats.mean = 0;
        stats.median = 0;
        stats.maximum = 0;
    } else {
        stats.mean = stats.troops / count;
        qsort(troops, (size_t)count, sizeof(int), analytics_compare_int);
        if (count % 2 == 1) {
            stats.median = troops[count / 2];
        } else {
            int left = troops[count / 2 - 1];
            int right = troops[count / 2];
            stats.median = (left + right) / 2;
        }
        stats.maximum = troops[count - 1];
    }
    return stats;
}

void analytics_stats_line(World *world, const char *owner, int has_owner,
                          char *buffer) {
    Stats stats = analytics_collect(world, owner, has_owner);
    snprintf(buffer, LINE_LEN,
             "STATS count=%d troops=%d gold=%d mean=%d median=%d max=%d",
             stats.count, stats.troops, stats.gold, stats.mean,
             stats.median, stats.maximum);
}

int analytics_power_total(World *world, const char *owner, int has_owner) {
    int total = 0;
    for (int index = 0; index < world->count; index += 1) {
        Province *province = &world->items[index];
        if (has_owner && strcmp(province->owner, owner) != 0) {
            continue;
        }
        total += province->troops * 10 + store_score_bonus(province->terrain);
    }
    return total;
}
