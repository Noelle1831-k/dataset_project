#include "common.h"

static int compare_health(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

int met_player_line(const Player *player, int64_t radius, char *buffer, size_t size) {
    return snprintf(buffer, size,
        "OK PLAYER id=%s team=%s weapon=%s hp=%" PRId64 " armor=%" PRId64
        " kills=%" PRId64 " deaths=%" PRId64 " status=%s x=%" PRId64
        " y=%" PRId64 " kits=%" PRId64 " score=%" PRId64,
        player->id, player->team, player->weapon, player->hp, player->armor,
        player->kills, player->deaths, dom_status(player), player->x, player->y,
        player->kits, dom_score(player, radius));
}

int met_stats_line(const Registry *registry, int64_t tick, int64_t radius,
                   char *buffer, size_t size) {
    int64_t health[MAX_PLAYERS];
    int64_t average_x100 = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t outliers = 0;
    int64_t top_score = 0;
    int64_t in_zone = 0;
    int64_t total = 0;
    int count = registry->count;
    int index;
    char average[32];
    for (index = 0; index < count; ++index) {
        health[index] = registry->players[index].hp;
        total += health[index];
        if (dom_in_zone(&registry->players[index], radius)) in_zone += 1;
    }
    qsort(health, (size_t)count, sizeof(int64_t), compare_health);
    if (count > 0) {
        int64_t p90_index;
        average_x100 = total * 100 / count;
        if (count % 2 != 0) {
            median = health[count / 2];
        } else {
            median = (health[count / 2 - 1] + health[count / 2]) / 2;
        }
        p90_index = (9LL * count + 9) / 10 - 1;
        if (p90_index < 0) p90_index = 0;
        p90 = health[p90_index];
        for (index = 0; index < count; ++index) {
            if (health[index] * 100 < average_x100) outliers += 1;
        }
        top_score = dom_score(&registry->players[0], radius);
        for (index = 1; index < count; ++index) {
            int64_t score = dom_score(&registry->players[index], radius);
            if (score > top_score) top_score = score;
        }
    }
    snprintf(average, sizeof(average), "%" PRId64 ".%02" PRId64,
             average_x100 / 100, average_x100 % 100);
    return snprintf(buffer, size,
        "OK STATS players=%d alive=%d dead=%d avg_hp=%s median_hp=%" PRId64
        " p90_hp=%" PRId64 " min_hp=%" PRId64 " max_hp=%" PRId64
        " outliers=%" PRId64 " kills=%" PRId64 " in_zone=%" PRId64
        " top_score=%" PRId64 " tick=%" PRId64 " zone=%" PRId64,
        count, reg_alive_count(registry), reg_dead_count(registry), average,
        median, p90, count > 0 ? health[0] : 0, count > 0 ? health[count - 1] : 0,
        outliers, reg_total_kills(registry), in_zone, top_score, tick, radius);
}
