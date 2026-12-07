#include "common.h"

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->best != right->best) {
        return left->best > right->best ? -1 : 1;
    }
    if (left->total != right->total) {
        return left->total > right->total ? -1 : 1;
    }
    return strcmp(left->athlete, right->athlete);
}

StatusCode srch_leaderboard(const Registry *registry, const char *sport,
                            int64_t limit, Ranking *ranking) {
    if (!dom_valid_sport(sport)) {
        return ST_BAD_SPORT;
    }
    ranking->total = 0;
    ranking->row_count = 0;
    for (int index = 0; index < registry->athlete_count; ++index) {
        const Athlete *athlete = &registry->athletes[index];
        if (strcmp(athlete->sport, sport) != 0 || athlete->record_count == 0) {
            continue;
        }
        RankRow *row = &ranking->rows[ranking->row_count];
        snprintf(row->athlete, sizeof(row->athlete), "%s", athlete->athlete_id);
        row->best = -1;
        row->total = 0;
        row->games = athlete->record_count;
        for (int record = 0; record < athlete->record_count; ++record) {
            row->total += athlete->records[record].score;
            if (athlete->records[record].score > row->best) {
                row->best = athlete->records[record].score;
            }
        }
        ranking->row_count += 1;
    }
    if (ranking->row_count == 0) {
        return ST_EMPTY;
    }
    ranking->total = ranking->row_count;
    qsort(ranking->rows, (size_t)ranking->row_count, sizeof(RankRow), rank_compare);
    if (limit < (int64_t)ranking->row_count) {
        ranking->row_count = (int)limit;
    }
    return ST_OK;
}
