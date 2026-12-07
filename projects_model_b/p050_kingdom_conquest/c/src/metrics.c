#include "common.h"

static int compare_values(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int met_owned_rows(const State *state, const Province *rows[WORLD_COUNT])
{
    int count = 0;
    for (int i = 0; i < WORLD_COUNT; ++i) {
        bool owned = false;
        for (int j = 0; j < state->owned_count; ++j) {
            if (state->owned[j] == WORLD[i].id) {
                owned = true;
                break;
            }
        }
        if (owned) {
            rows[count++] = &WORLD[i];
        }
    }
    return count;
}

void met_stats(const Province *const *rows, int count, DefenseStats *stats)
{
    memset(stats, 0, sizeof(*stats));
    stats->count = count;
    if (count <= 0) {
        return;
    }
    int64_t values[WORLD_COUNT];
    for (int i = 0; i < count; ++i) {
        values[i] = rows[i]->defense;
        stats->total += values[i];
    }
    qsort(values, (size_t)count, sizeof(values[0]), compare_values);
    stats->mean = stats->total / stats->count;
    stats->median = values[(count - 1) / 2];
    stats->p90 = values[((count - 1) * 9) / 10];
    for (int i = 0; i < count; ++i) {
        if (values[i] > 2 * stats->mean) {
            stats->outliers += 1;
        }
    }
}

int64_t met_top_income(const Province *const *rows, int count)
{
    int64_t best_id = 0;
    int64_t best_income = 0;
    for (int i = 0; i < count; ++i) {
        const Province *row = rows[i];
        if (best_id == 0 || row->income > best_income
            || (row->income == best_income && row->id < best_id)) {
            best_id = row->id;
            best_income = row->income;
        }
    }
    return best_id;
}

StatusCode met_report(const State *state, LineList *out)
{
    const Province *rows[WORLD_COUNT];
    int count = met_owned_rows(state, rows);
    DefenseStats stats;
    met_stats(rows, count, &stats);
    int64_t total_income = 0;
    for (int i = 0; i < count; ++i) {
        total_income += rows[i]->income;
    }
    int64_t top_id = met_top_income(rows, count);
    lines_pushf(out,
                "REPORT turn=%" PRId64 " gold=%" PRId64 " food=%" PRId64
                " wood=%" PRId64 " pop=%" PRId64 " land=%" PRId64
                " troops=%" PRId64 " owned=%d score=%" PRId64,
                state->turn, state->gold, state->food, state->wood, state->pop,
                state->land, dom_troops(state), count, dom_score(state));
    lines_pushf(out, "REPORT ARMY inf=%" PRId64 " arc=%" PRId64 " cav=%" PRId64
                " cap=%" PRId64, state->inf, state->arc, state->cav,
                dom_capacity(state));
    lines_pushf(out, "REPORT BUILD farm=%" PRId64 " market=%" PRId64
                " lumber=%" PRId64 " barracks=%" PRId64,
                state->farm, state->market, state->lumber, state->barracks);
    lines_pushf(out, "REPORT METRIC count=%d total_income=%" PRId64
                " mean_def=%" PRId64 " median_def=%" PRId64 " p90_def=%" PRId64
                " outliers=%" PRId64 " top_id=%" PRId64,
                count, total_income, stats.mean, stats.median, stats.p90,
                stats.outliers, top_id);
    lines_pushf(out, "REPORT OPS wins=%" PRId64 " losses=%" PRId64
                " marches=%" PRId64 " develops=%" PRId64 " steps=%" PRId64
                " undos=%" PRId64,
                state->wins, state->losses, state->marches, state->develops,
                state->steps, state->undos);
    return ST_OK;
}
