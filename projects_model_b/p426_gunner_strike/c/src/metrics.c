#include "common.h"

void met_enemy_line(const Enemy *enemy, char *buffer, size_t size) {
    snprintf(buffer, size, "ENEMY id=%lld kind=%s hp=%lld max=%lld pos=%lld,%lld bounty=%lld status=%s",
             (long long)enemy->eid, enemy->kind, (long long)enemy->hp, (long long)enemy->max_hp,
             (long long)enemy->x, (long long)enemy->y, (long long)enemy->bounty, enemy->status);
}

static void sort_values(i64 *values, int count) {
    int index = 0;
    for (index = 1; index < count; index++) {
        i64 key = values[index];
        int slot = index;
        while (slot > 0 && values[slot - 1] > key) {
            values[slot] = values[slot - 1];
            slot--;
        }
        values[slot] = key;
    }
}

i64 met_median(const i64 *values, int count) {
    i64 ordered[MAX_ENEMIES];
    int index = 0;
    if (count == 0) {
        return 0;
    }
    for (index = 0; index < count; index++) {
        ordered[index] = values[index];
    }
    sort_values(ordered, count);
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

i64 met_percentile(const i64 *values, int count, i64 percent) {
    i64 ordered[MAX_ENEMIES];
    i64 position = 0;
    int index = 0;
    if (count == 0) {
        return 0;
    }
    for (index = 0; index < count; index++) {
        ordered[index] = values[index];
    }
    sort_values(ordered, count);
    position = ((i64)count * percent + 99) / 100 - 1;
    if (position < 0) {
        position = 0;
    }
    if (position > count - 1) {
        position = count - 1;
    }
    return ordered[position];
}

Result met_report(const RunState *state, Registry *registry, const Journal *journal) {
    Result result;
    i64 hps[MAX_ENEMIES];
    i64 hp_sum = 0;
    i64 best_bounty = 0;
    i64 mean_hp = 0;
    int index = 0;
    res_init(&result);
    if (!state->initialized) {
        res_fail(&result, ST_NOT_INIT);
        return result;
    }
    for (index = 0; index < registry->count; index++) {
        hps[index] = registry->items[index].hp;
        if (registry->items[index].bounty > best_bounty) {
            best_bounty = registry->items[index].bounty;
        }
    }
    hp_sum = reg_hp_total(registry);
    if (registry->count > 0) {
        mean_hp = hp_sum / registry->count;
    }
    res_add(&result, "OK REPORT");
    res_addf(&result, "RUN turns=%lld kills=%lld moves=%lld upgrades=%lld rollbacks=%lld depth=%zu",
             (long long)state->turn, (long long)state->kills, (long long)state->moves,
             (long long)state->upgrades, (long long)journal->rollbacks, journal->count);
    res_addf(&result, "COMBAT hp=%lld/%lld ammo=%lld score=%lld damage=%lld upgrades=%lld/%lld/%lld",
             (long long)state->hp, (long long)state->max_hp, (long long)state->ammo,
             (long long)state->score, (long long)state->damage_dealt, (long long)state->damage_level,
             (long long)state->armor_level, (long long)state->mag_level);
    res_addf(&result, "ENEMIES total=%d alive=%d dead=%d hp_sum=%lld hp_mean=%lld hp_median=%lld hp_p90=%lld",
             registry->count, reg_count_status(registry, "alive"), reg_count_status(registry, "dead"),
             (long long)hp_sum, (long long)mean_hp, (long long)met_median(hps, registry->count),
             (long long)met_percentile(hps, registry->count, 90));
    res_addf(&result, "SCORE value=%lld best_bounty=%lld", (long long)state->score, (long long)best_bounty);
    return result;
}
