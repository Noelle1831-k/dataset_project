#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_UNITS];
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    int mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int64_t pct) {
    if (count == 0) {
        return 0;
    }
    int64_t ordered[MAX_UNITS];
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t rank = (pct * count + 99) / 100;
    int64_t index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return ordered[index];
}

int64_t met_outliers(const int64_t *values, int count) {
    if (count == 0) {
        return 0;
    }
    int64_t center = met_mean(values, count);
    int64_t low = center / 2;
    int64_t high = center * 2;
    int64_t outliers = 0;
    for (int i = 0; i < count; ++i) {
        if (values[i] < low || values[i] > high) {
            outliers += 1;
        }
    }
    return outliers;
}

int64_t met_holder_count(const Registry *registry, Team team) {
    int64_t total = 0;
    const char *name = dom_team_name(team);
    for (int i = 0; i < 3; ++i) {
        if (strcmp(registry->zones[i].holder, name) == 0) {
            total += 1;
        }
    }
    return total;
}

int64_t met_team_score(const Registry *registry, Team team) {
    Unit roster[MAX_UNITS];
    int count = reg_team_units(registry, team, roster, MAX_UNITS);
    int64_t active = 0;
    int64_t total_damage = 0;
    int64_t kills = 0;
    for (int i = 0; i < count; ++i) {
        total_damage += roster[i].damage;
        kills += roster[i].kills;
        if (roster[i].status == UNIT_ACTIVE) {
            active += 1;
        }
    }
    return active * 100 + kills * 50 + met_holder_count(registry, team) * 300
        + total_damage / 10;
}

void met_format_unit(const Unit *unit, char *buffer, size_t capacity) {
    snprintf(buffer, capacity,
             "UNIT id=%s team=%s weapon=%s hp=%" PRId64 "/%" PRId64
             " armor=%" PRId64 " damage=%" PRId64 " kills=%" PRId64
             " status=%s zone=%s",
             unit->callsign, dom_team_name(unit->team),
             dom_weapon_name(unit->weapon), unit->hp, unit->max_hp,
             unit->armor, unit->damage, unit->kills,
             dom_status_name(unit->status), unit->last_zone);
}

void met_format_team(const Registry *registry, Team team, char *buffer,
                     size_t capacity) {
    Unit roster[MAX_UNITS];
    int count = reg_team_units(registry, team, roster, MAX_UNITS);
    int64_t hp = 0;
    int64_t max_hp = 0;
    int64_t damage = 0;
    int64_t kills = 0;
    int64_t active = 0;
    for (int i = 0; i < count; ++i) {
        hp += roster[i].hp;
        max_hp += roster[i].max_hp;
        damage += roster[i].damage;
        kills += roster[i].kills;
        if (roster[i].status == UNIT_ACTIVE) {
            active += 1;
        }
    }
    snprintf(buffer, capacity,
             "TEAM name=%s units=%d active=%" PRId64 " hp=%" PRId64 "/%"
             PRId64 " damage=%" PRId64 " kills=%" PRId64 " zones=%" PRId64
             " score=%" PRId64,
             dom_team_name(team), count, active, hp, max_hp, damage, kills,
             met_holder_count(registry, team), met_team_score(registry, team));
}

void met_summary(const Registry *registry, char *buffer, size_t capacity) {
    Unit roster[MAX_UNITS];
    int count = reg_all_units(registry, roster, MAX_UNITS);
    if (count == 0) {
        snprintf(buffer, capacity,
                 "SUMMARY count=0 damage=0 kills=0 hp_mean=0 hp_median=0 "
                 "hp_p90=0 outliers=0 history=0");
        return;
    }
    int64_t hp_values[MAX_UNITS];
    int64_t damage = 0;
    int64_t kills = 0;
    for (int i = 0; i < count; ++i) {
        hp_values[i] = roster[i].hp;
        damage += roster[i].damage;
        kills += roster[i].kills;
    }
    snprintf(buffer, capacity,
             "SUMMARY count=%d damage=%" PRId64 " kills=%" PRId64
             " hp_mean=%" PRId64 " hp_median=%" PRId64 " hp_p90=%" PRId64
             " outliers=%" PRId64 " history=%d",
             count, damage, kills, met_mean(hp_values, count),
             met_median(hp_values, count),
             met_percentile(hp_values, count, 90),
             met_outliers(hp_values, count), count);
}

void met_report(const Registry *registry, const char *metric, int64_t limit,
                LineList *out) {
    Unit roster[MAX_UNITS];
    Unit ranked[MAX_UNITS];
    int count = reg_all_units(registry, roster, MAX_UNITS);
    int ranked_count = srch_rank(roster, count, metric, limit, ranked,
                                 MAX_UNITS);
    for (int i = 0; i < ranked_count; ++i) {
        char line[LINE_CAP];
        snprintf(line, sizeof(line),
                 "RANK n=%d id=%s team=%s metric=%s value=%" PRId64,
                 i + 1, ranked[i].callsign, dom_team_name(ranked[i].team),
                 metric, srch_metric_value(&ranked[i], metric));
        ll_add(out, line);
    }
    char summary[LINE_CAP];
    met_summary(registry, summary, sizeof(summary));
    ll_add(out, summary);
}
