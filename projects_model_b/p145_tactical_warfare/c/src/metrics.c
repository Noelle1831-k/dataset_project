#include "common.h"

void met_compute(const Unit *units, int count, Stats *out) {
    int values[MAX_UNITS];
    memset(out, 0, sizeof(*out));
    out->total = count;
    for (int index = 0; index < count; ++index) {
        values[index] = units[index].hp;
        if (strcmp(units[index].status, "active") == 0) {
            out->active += 1;
        }
    }
    out->dead = out->total - out->active;
    for (int index = 1; index < count; ++index) {
        int value = values[index];
        int position = index - 1;
        while (position >= 0 && values[position] > value) {
            values[position + 1] = values[position];
            position -= 1;
        }
        values[position + 1] = value;
    }
    int sum = 0;
    for (int index = 0; index < count; ++index) {
        sum += values[index];
    }
    if (count > 0) {
        out->avg_hp = sum / count;
        out->median_hp = values[(count - 1) / 2];
        int rank = (9 * count + 9) / 10;
        out->p90_hp = values[rank - 1];
        if (out->avg_hp > 0) {
            int cutoff = out->avg_hp / 2;
            for (int index = 0; index < count; ++index) {
                if (values[index] < cutoff) {
                    out->outliers += 1;
                }
            }
        }
    }
}

const char *met_top_side(const Registry *reg) {
    int64_t blue = reg->totals[0].score;
    int64_t red = reg->totals[1].score;
    if (blue > red) {
        return "blue";
    }
    if (red > blue) {
        return "red";
    }
    return "tie";
}

StatusCode met_stats_report(Registry *reg, const Parsed *parsed,
                            char out[][LINE_CAP], int cap, int *line_count) {
    static const char *allowed[] = {"mode"};
    (void)cap;
    if (!lex_only(parsed, allowed, 1)) {
        return ST_SYNTAX;
    }
    Stats stats;
    met_compute(reg->units, reg->count, &stats);
    snprintf(out[0], LINE_CAP,
             "STATS total=%d active=%d dead=%d avg_hp=%d median_hp=%d "
             "p90_hp=%d outliers=%d top_side=%s",
             stats.total, stats.active, stats.dead, stats.avg_hp, stats.median_hp,
             stats.p90_hp, stats.outliers, met_top_side(reg));
    *line_count = 1;
    return ST_OK;
}

StatusCode met_dispatch_report(Registry *reg, const Parsed *parsed,
                               char out[][LINE_CAP], int cap, int *line_count) {
    const char *mode = lex_get(parsed, "mode");
    if (mode == NULL) {
        return ST_SYNTAX;
    }
    if (strcmp(mode, "units") == 0) {
        return srch_units_report(reg, parsed, out, cap, line_count);
    }
    if (strcmp(mode, "leaderboard") == 0) {
        return srch_leaderboard(reg, parsed, out, cap, line_count);
    }
    if (strcmp(mode, "stats") == 0) {
        return met_stats_report(reg, parsed, out, cap, line_count);
    }
    return ST_BAD_ARG;
}
