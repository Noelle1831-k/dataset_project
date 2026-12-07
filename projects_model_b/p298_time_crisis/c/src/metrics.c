#include "common.h"

void linebuf_init(LineBuffer *buffer) {
    buffer->count = 0;
}

StatusCode linebuf_add(LineBuffer *buffer, const char *text) {
    if (buffer->count >= OUT_LINES) return ST_CAPACITY;
    snprintf(buffer->lines[buffer->count], OUT_LINE_CAP, "%s", text);
    buffer->count++;
    return ST_OK;
}

static void sort_values(int64_t *values, int count) {
    for (int index = 1; index < count; index++) {
        int64_t key = values[index];
        int pos = index - 1;
        while (pos >= 0 && values[pos] > key) {
            values[pos + 1] = values[pos];
            pos--;
        }
        values[pos + 1] = key;
    }
}

int64_t met_percentile(const int64_t *values, int count, int64_t percent) {
    if (count <= 0) return 0;
    int64_t ordered[MAX_AGENTS];
    for (int index = 0; index < count; index++) ordered[index] = values[index];
    sort_values(ordered, count);
    int64_t rank = (percent * count + 99) / 100;
    if (rank < 1) rank = 1;
    return ordered[rank - 1];
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) return 0;
    int64_t ordered[MAX_AGENTS];
    for (int index = 0; index < count; index++) ordered[index] = values[index];
    sort_values(ordered, count);
    int middle = count / 2;
    if (count % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

StatusCode met_report_mission(const Registry *registry, LineBuffer *buffer) {
    int64_t active = 0;
    int64_t alert = 0;
    int64_t critical = 0;
    int64_t kills = 0;
    int64_t shots = 0;
    int64_t engagements = 0;
    int64_t ammo = 0;
    int64_t total = 0;
    int64_t scores[MAX_AGENTS];
    reg_status_counts(registry, &active, &alert, &critical);
    for (int index = 0; index < registry->count; index++) {
        const Agent *agent = &registry->agents[index];
        scores[index] = agent->score;
        total += agent->score;
        kills += agent->kills;
        shots += agent->shots;
        engagements += agent->engagements;
        ammo += agent->ammo;
    }
    int64_t mean = registry->count ? total / registry->count : 0;
    char line[OUT_LINE_CAP];
    snprintf(line, sizeof(line),
             "REPORT agents=%d active=%" PRId64 " alert=%" PRId64 " critical=%" PRId64
             " kills=%" PRId64 " shots=%" PRId64 " engagements=%" PRId64
             " score_total=%" PRId64 " score_mean=%" PRId64 " score_median=%" PRId64
             " score_p90=%" PRId64 " ammo_total=%" PRId64,
             registry->count, active, alert, critical, kills, shots, engagements,
             total, mean, met_median(scores, registry->count),
             met_percentile(scores, registry->count, 90), ammo);
    return linebuf_add(buffer, line);
}

StatusCode met_leaderboard(const Registry *registry, const Command *command, LineBuffer *buffer) {
    static const char *const allowed[] = {"limit"};
    StatusCode status = lex_check_keys(command, allowed, 1, NULL, 0);
    if (status != ST_OK) return status;
    bool has_limit = false;
    int64_t limit = 0;
    status = lex_read_opt_int(command, "limit", 0, 100, &limit, &has_limit);
    if (status != ST_OK) return status;
    int64_t shown_limit = has_limit ? limit : 3;
    Agent ordered[MAX_AGENTS];
    int64_t scores[MAX_AGENTS];
    int count = registry->count;
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        ordered[index] = registry->agents[index];
        scores[index] = registry->agents[index].score;
        total += scores[index];
    }
    status = srch_sort(ordered, count, "score_desc");
    if (status != ST_OK) return status;
    int shown = count;
    if (shown_limit < shown) shown = (int)shown_limit;
    int64_t mean = count ? total / count : 0;
    char line[OUT_LINE_CAP];
    snprintf(line, sizeof(line),
             "LEADERBOARD count=%d total=%d avg_score=%" PRId64
             " median_score=%" PRId64 " p90=%" PRId64,
             shown, count, mean, met_median(scores, count), met_percentile(scores, count, 90));
    status = linebuf_add(buffer, line);
    if (status != ST_OK) return status;
    for (int index = 0; index < shown; index++) {
        char row[OUT_LINE_CAP];
        dom_rank_line(index + 1, &ordered[index], row, sizeof(row));
        status = linebuf_add(buffer, row);
        if (status != ST_OK) return status;
    }
    return ST_OK;
}

StatusCode met_report(const Registry *registry, const Command *command, LineBuffer *buffer) {
    static const char *const allowed[] = {"id"};
    StatusCode status = lex_check_keys(command, allowed, 1, NULL, 0);
    if (status != ST_OK) return status;
    bool has_id = false;
    int64_t id = 0;
    status = lex_read_opt_int(command, "id", 1, 999999, &id, &has_id);
    if (status != ST_OK) return status;
    if (!has_id) return met_report_mission(registry, buffer);
    for (int index = 0; index < registry->count; index++) {
        if (registry->agents[index].id == id) {
            char line[OUT_LINE_CAP];
            dom_agent_line(&registry->agents[index], line, sizeof(line));
            return linebuf_add(buffer, line);
        }
    }
    return ST_NOT_FOUND;
}
