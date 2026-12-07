#include "common.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int64_t met_mean(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

int met_median(const int *sorted_values, int count) {
    if (count <= 0) {
        return 0;
    }
    return sorted_values[count / 2];
}

int met_percentile(const int *sorted_values, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    int index = (count - 1) * percent / 100;
    return sorted_values[index];
}

void met_state(char *out, size_t cap, const Player *player, int64_t score,
               int kills, int wave, int tick, const Registry *registry) {
    snprintf(out, cap,
             "STATE state=%s hp=%d ammo=%d armor=%d sector=%d wave=%d "
             "score=%" PRId64 " kills=%d tick=%d alive=%d total=%d",
             dom_alive(player) ? "alive" : "dead", player->hp, player->ammo,
             player->armor, player->sector, wave, score, kills, tick,
             reg_active(registry), reg_total(registry));
}

void met_summary(char *out, size_t cap, const Player *player,
                 const Registry *registry, int64_t score, int kills, int tick) {
    int threats[ENEMY_CAP];
    int threat_count = 0;
    Enemy active[ENEMY_CAP];
    int active_count = 0;
    for (int i = 0; i < registry->count; ++i) {
        threats[threat_count++] = registry->items[i].threat;
        if (registry->items[i].active) {
            active[active_count++] = registry->items[i];
        }
    }
    qsort(threats, (size_t)threat_count, sizeof(int), compare_ints);
    const char *top_id = "none";
    if (active_count > 0) {
        int best = 0;
        for (int i = 1; i < active_count; ++i) {
            if (active[i].threat > active[best].threat ||
                (active[i].threat == active[best].threat &&
                 strcmp(active[i].ident, active[best].ident) < 0)) {
                best = i;
            }
        }
        top_id = active[best].ident;
    }
    snprintf(out, cap,
             "SUMMARY state=%s hp=%d ammo=%d armor=%d sector=%d wave=%d "
             "score=%" PRId64 " kills=%d tick=%d alive=%d down=%d total=%d "
             "avg_threat=%" PRId64 " median_threat=%d p90_threat=%d top_id=%s",
             dom_alive(player) ? "alive" : "dead", player->hp, player->ammo,
             player->armor, player->sector, dom_current_wave(player, kills),
             score, kills, tick, reg_active(registry), reg_down(registry),
             reg_total(registry), met_mean(threats, threat_count),
             met_median(threats, threat_count), met_percentile(threats, threat_count, 90),
             top_id);
}

void met_filter_header(char *out, size_t cap, int matches, int returned,
                       int total) {
    snprintf(out, cap, "FILTER matches=%d returned=%d total=%d", matches,
             returned, total);
}

void met_enemy(char *out, size_t cap, const Enemy *enemy) {
    snprintf(out, cap,
             "ENEMY id=%s kind=%s hp=%d max_hp=%d threat=%d sector=%d state=%s",
             enemy->ident, enemy->kind, enemy->hp, enemy->max_hp,
             enemy->threat, enemy->sector, dom_enemy_state(enemy));
}
