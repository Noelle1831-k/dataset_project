#include "common.h"

void out_clear(Output *out) {
    out->count = 0;
}

bool out_add(Output *out, const char *line) {
    if (out->count >= MAX_OUT_LINES) {
        return false;
    }
    snprintf(out->lines[out->count], MAX_OUT_LINE, "%s", line);
    out->count++;
    return true;
}

bool out_error(Output *out, const char *code) {
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "ERR %s", code);
    return out_add(out, line);
}

int64_t met_basis_points(int64_t total, int64_t count) {
    return count == 0 ? 0 : (total * 100) / count;
}

int met_render_filter(Output *out, const CharacterClass *entries, int count) {
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "FILTER %d", count);
    out_add(out, line);
    for (int i = 0; i < count; i++) {
        snprintf(line, sizeof(line), "R %s %s %" PRId64 " %" PRId64 " %" PRId64,
                 entries[i].id, entries[i].role, entries[i].power,
                 entries[i].synergy, entries[i].cost);
        out_add(out, line);
    }
    return count;
}

int met_render_leaderboard(Output *out, const CharacterClass *entries, int count) {
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "LEADERBOARD %d", count);
    out_add(out, line);
    for (int i = 0; i < count; i++) {
        snprintf(line, sizeof(line), "L %d %s %" PRId64,
                 i + 1, entries[i].id, dom_score(&entries[i]));
        out_add(out, line);
    }
    return count;
}

int met_render_recommendation(Output *out, const Recommendation *result) {
    if (!result->found) {
        out_error(out, "NO_PARTY");
        return 0;
    }
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "RECOMMEND %d %" PRId64 " %" PRId64,
             result->member_count, result->value, result->cost);
    out_add(out, line);
    for (int i = 0; i < result->member_count; i++) {
        snprintf(line, sizeof(line), "P %s %s",
                 result->members[i].role, result->members[i].id);
        out_add(out, line);
    }
    return result->member_count;
}

int met_render_report(Output *out, Registry *reg) {
    CharacterClass items[MAX_ENTITIES];
    int total = reg_all(reg, items, MAX_ENTITIES);
    int64_t counts[4];
    reg_role_counts(reg, counts);
    int64_t total_power = 0;
    int64_t total_synergy = 0;
    int best_index = -1;
    for (int i = 0; i < total; i++) {
        total_power += items[i].power;
        total_synergy += items[i].synergy;
        if (best_index < 0 || dom_score(&items[i]) > dom_score(&items[best_index])
                || (dom_score(&items[i]) == dom_score(&items[best_index])
                    && strcmp(items[i].id, items[best_index].id) < 0)) {
            best_index = i;
        }
    }
    const char *best_id = best_index < 0 ? "NONE" : items[best_index].id;
    int64_t best_score = best_index < 0 ? 0 : dom_score(&items[best_index]);
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line),
             "REPORT total=%d tank=%" PRId64 " heal=%" PRId64 " dps=%" PRId64
             " support=%" PRId64 " avg_power_bp=%" PRId64 " avg_synergy_bp=%" PRId64
             " best=%s best_score=%" PRId64,
             total, counts[0], counts[1], counts[2], counts[3],
             met_basis_points(total_power, total),
             met_basis_points(total_synergy, total), best_id, best_score);
    out_add(out, line);
    return 1;
}
