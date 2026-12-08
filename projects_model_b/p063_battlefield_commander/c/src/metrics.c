#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static int64_t median_value(int64_t *values, size_t count) {
    if (count == 0) return 0;
    qsort(values, count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

ReportSummary met_evaluate(const GameState *state, const SquadList *squads) {
    ReportSummary summary;
    bool seen[BF_NAME_MAX];
    int64_t *strengths = NULL;
    int64_t score_total = 0;
    size_t idx;
    memset(&summary, 0, sizeof(summary));
    memset(seen, 0, sizeof(seen));
    strncpy(summary.top_id, "-", ID_MAX - 1);
    if (squads->len > 0) {
        strengths = (int64_t *)malloc(squads->len * sizeof(int64_t));
    }
    for (idx = 0; idx < squads->len; idx++) {
        const Squad *squad = &squads->items[idx];
        summary.total_strength += squad->strength;
        score_total += dom_score(squad);
        if (strengths != NULL) strengths[idx] = squad->strength;
        if (squad->sector >= 0 && squad->sector < BF_NAME_MAX) seen[squad->sector] = true;
        if (idx == 0 || squad->strength < summary.min_strength) summary.min_strength = squad->strength;
        if (idx == 0 || squad->strength > summary.max_strength) summary.max_strength = squad->strength;
    }
    summary.squads = (int64_t)squads->len;
    for (idx = 0; idx < BF_NAME_MAX; idx++) {
        if (seen[idx]) summary.sectors++;
    }
    summary.mean_strength = squads->len == 0 ? 0 : summary.total_strength / (int64_t)squads->len;
    summary.median_strength = strengths == NULL ? 0 : median_value(strengths, squads->len);
    summary.avg_score = squads->len == 0 ? 0 : score_total / (int64_t)squads->len;
    if (squads->len > 0) {
        const Squad *top = &squads->items[0];
        for (idx = 1; idx < squads->len; idx++) {
            if (srch_precedes(&squads->items[idx], top, "score")) top = &squads->items[idx];
        }
        strncpy(summary.top_id, top->id, ID_MAX - 1);
        summary.top_id[ID_MAX - 1] = '\0';
        summary.top_score = dom_score(top);
    }
    summary.battles = state->battles;
    summary.wins = state->wins;
    summary.losses = state->losses;
    free(strengths);
    return summary;
}

void met_format_squad(const Squad *squad, char *out, size_t cap) {
    snprintf(out, cap,
             "SQUAD id=%s type=%s strength=%" PRId64 " sector=%d stance=%s score=%" PRId64,
             squad->id, squad->unit, squad->strength, squad->sector,
             squad->stance, dom_score(squad));
}

void met_format_report(const ReportSummary *summary, char *out, size_t cap) {
    snprintf(out, cap,
             "OK REPORT squads=%" PRId64 " sectors=%" PRId64 " total_strength=%" PRId64
             " mean_strength=%" PRId64 " median_strength=%" PRId64 " min_strength=%" PRId64
             " max_strength=%" PRId64 " avg_score=%" PRId64 " top_id=%s top_score=%" PRId64
             " battles=%" PRId64 " wins=%" PRId64 " losses=%" PRId64,
             summary->squads, summary->sectors, summary->total_strength,
             summary->mean_strength, summary->median_strength, summary->min_strength,
             summary->max_strength, summary->avg_score, summary->top_id, summary->top_score,
             summary->battles, summary->wins, summary->losses);
}
