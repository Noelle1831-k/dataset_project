#include "common.h"

static int filter_id_order(const void *left, const void *right)
{
    const FilterRow *a = (const FilterRow *)left;
    const FilterRow *b = (const FilterRow *)right;
    return strcmp(a->id, b->id);
}

static int rank_order(const void *left, const void *right)
{
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->delay != b->delay) {
        return a->delay > b->delay ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void srch_filter(const Registry *registry, const char *corridor,
                 int64_t hour, int64_t max_delay, FilterResult *result)
{
    Segment segments[MAX_SEGMENTS];
    int count = reg_in_corridor(registry, corridor, segments, MAX_SEGMENTS);
    result->count = 0;
    for (int i = 0; i < count; i++) {
        if (!segments[i].closed) {
            Forecast forecast = dom_predict(&segments[i], hour);
            if (forecast.delay <= max_delay) {
                FilterRow *row = &result->rows[result->count];
                snprintf(row->id, sizeof(row->id), "%s", segments[i].id);
                row->delay = forecast.delay;
                result->count++;
            }
        }
    }
    qsort(result->rows, (size_t)result->count, sizeof(FilterRow),
          filter_id_order);
}

void srch_leaderboard(const Registry *registry, int64_t hour,
                      int64_t limit, Board *board)
{
    Segment segments[MAX_SEGMENTS];
    int count = reg_open_segments(registry, segments, MAX_SEGMENTS);
    board->count = 0;
    board->total = count;
    for (int i = 0; i < count; i++) {
        Forecast forecast = dom_predict(&segments[i], hour);
        RankRow *row = &board->rows[board->count];
        snprintf(row->id, sizeof(row->id), "%s", segments[i].id);
        row->delay = forecast.delay;
        row->level = forecast.level;
        board->count++;
    }
    qsort(board->rows, (size_t)board->count, sizeof(RankRow), rank_order);
    if ((int64_t)board->count > limit) {
        board->count = (int)limit;
    }
}
