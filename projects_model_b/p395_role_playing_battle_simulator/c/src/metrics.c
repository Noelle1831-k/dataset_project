#include "common.h"

StatusCode met_aggregate(const Unit *units, int count, Aggregate *out) {
    memset(out, 0, sizeof(*out));
    out->units = count;
    if (count == 0) return ST_OK;
    int64_t values[MAX_UNITS];
    for (int i = 0; i < count; ++i) values[i] = units[i].hp;
    for (int i = 0; i < count; ++i) {
        int best = i;
        for (int j = i + 1; j < count; ++j) if (values[j] < values[best]) best = j;
        if (best != i) { int64_t temp = values[i]; values[i] = values[best]; values[best] = temp; }
    }
    for (int i = 0; i < count; ++i) out->hp_total += values[i];
    out->hp_mean = out->hp_total / count;
    out->hp_median = count % 2 == 0 ? (values[count / 2 - 1] + values[count / 2]) / 2 : values[count / 2];
    out->hp_p90 = values[(count - 1) * 9 / 10];
    int64_t energy = 0;
    for (int i = 0; i < count; ++i) energy += units[i].energy;
    out->energy_mean = energy / count;
    return ST_OK;
}

StatusCode met_report(const Unit *units, int count, const char *field, int top, Output *out) {
    Aggregate stats;
    met_aggregate(units, count, &stats);
    char line[LINE_LEN];
    snprintf(line, sizeof(line), "REPORT units=%" PRId64 " hp_total=%" PRId64 " hp_mean=%" PRId64
             " hp_median=%" PRId64 " hp_p90=%" PRId64 " energy_mean=%" PRId64,
             stats.units, stats.hp_total, stats.hp_mean, stats.hp_median, stats.hp_p90, stats.energy_mean);
    out_add(out, line);
    Unit ranked[MAX_UNITS];
    int ranked_count = 0;
    int limit = top < (count > 0 ? count : 1) ? top : (count > 0 ? count : 1);
    srch_rank(units, count, field, limit, ranked, &ranked_count);
    for (int i = 0; i < ranked_count; ++i) {
        snprintf(line, sizeof(line), "RANK n=%d id=%s side=%c role=%s sort=%s value=%" PRId64
                 " hp=%" PRId64 " energy=%" PRId64, i + 1, ranked[i].uid, ranked[i].side, ranked[i].role,
                 field, srch_value(&ranked[i], field), ranked[i].hp, ranked[i].energy);
        out_add(out, line);
    }
    return ST_OK;
}
