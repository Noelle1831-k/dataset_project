#include "common.h"

typedef struct {
    const Record *record;
    const Athlete *athlete;
} FilterRow;

typedef struct {
    const Athlete *athlete;
    Aggregate aggregate;
} BoardRow;

static bool row_before(const FilterRow *left, const FilterRow *right, const char *metric)
{
    i64 left_value = dom_metric(left->record, metric);
    i64 right_value = dom_metric(right->record, metric);
    if (left_value != right_value) {
        return left_value > right_value;
    }
    return left->record->rec < right->record->rec;
}

static i64 board_value(const BoardRow *row, const char *metric)
{
    if (strcmp(metric, "goals") == 0) {
        return row->aggregate.goals;
    }
    if (strcmp(metric, "assists") == 0) {
        return row->aggregate.assists;
    }
    if (strcmp(metric, "minutes") == 0) {
        return row->aggregate.minutes;
    }
    if (strcmp(metric, "rating") == 0) {
        return row->aggregate.rating;
    }
    return row->aggregate.score;
}

static bool board_before(const BoardRow *left, const BoardRow *right, const char *metric)
{
    i64 left_value = board_value(left, metric);
    i64 right_value = board_value(right, metric);
    if (left_value != right_value) {
        return left_value > right_value;
    }
    return strcmp(left->athlete->athlete, right->athlete->athlete) < 0;
}

StatusCode srch_filter(const Registry *registry, const Args *args)
{
    const char *required[] = {"sport", "min_goals", "sort", "limit"};
    if (!lex_exact(args, required, 4)) {
        return ST_SYNTAX;
    }
    const char *sport = lex_get(args, "sport");
    if (strcmp(sport, "ANY") != 0 && !dom_valid_sport(sport)) {
        return ST_ARG;
    }
    i64 min_goals = 0;
    i64 limit = 0;
    if (!lex_int(lex_get(args, "min_goals"), &min_goals) ||
        !lex_int(lex_get(args, "limit"), &limit)) {
        return ST_ARG;
    }
    if (min_goals < 0 || min_goals > 20 || limit < 1 || limit > 50) {
        return ST_BOUNDS;
    }
    const char *sort = lex_get(args, "sort");
    if (!dom_is_filter_sort(sort)) {
        return ST_ARG;
    }
    FilterRow rows[REG_MAX_RECORDS];
    int count = 0;
    for (int index = 0; index < registry->record_count; index++) {
        const Record *record = &registry->records[index];
        const Athlete *athlete = reg_get_athlete(registry, record->athlete);
        if (athlete == NULL || record->goals < min_goals) {
            continue;
        }
        if (strcmp(sport, "ANY") != 0 && strcmp(athlete->sport, sport) != 0) {
            continue;
        }
        rows[count].record = record;
        rows[count].athlete = athlete;
        count++;
    }
    for (int index = 1; index < count; index++) {
        FilterRow key = rows[index];
        int position = index - 1;
        while (position >= 0 && row_before(&key, &rows[position], sort)) {
            rows[position + 1] = rows[position];
            position--;
        }
        rows[position + 1] = key;
    }
    int shown = (int)limit < count ? (int)limit : count;
    printf("OK FILTER count=%d\n", shown);
    for (int index = 0; index < shown; index++) {
        const FilterRow *row = &rows[index];
        printf("ROW rec=R%" PRId64 " athlete=%s match=%s sport=%s goals=%" PRId64
               " assists=%" PRId64 " minutes=%" PRId64 " rating=%" PRId64 "\n",
               row->record->rec, row->record->athlete, row->record->match,
               row->athlete->sport, row->record->goals, row->record->assists,
               row->record->minutes, row->record->rating);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const Args *args)
{
    const char *required[] = {"sport", "metric", "top"};
    if (!lex_exact(args, required, 3)) {
        return ST_SYNTAX;
    }
    const char *sport = lex_get(args, "sport");
    if (!dom_valid_sport(sport)) {
        return ST_ARG;
    }
    const char *metric = lex_get(args, "metric");
    if (!dom_is_rank_metric(metric)) {
        return ST_ARG;
    }
    i64 top = 0;
    if (!lex_int(lex_get(args, "top"), &top)) {
        return ST_ARG;
    }
    if (top < 1 || top > 50) {
        return ST_BOUNDS;
    }
    BoardRow rows[REG_MAX_ATHLETES];
    int count = 0;
    for (int index = 0; index < registry->athlete_count; index++) {
        const Athlete *athlete = &registry->athletes[index];
        if (strcmp(athlete->sport, sport) != 0) {
            continue;
        }
        Aggregate aggregate = reg_aggregate(registry, athlete->athlete);
        if (aggregate.games < 1) {
            continue;
        }
        rows[count].athlete = athlete;
        rows[count].aggregate = aggregate;
        count++;
    }
    for (int index = 1; index < count; index++) {
        BoardRow key = rows[index];
        int position = index - 1;
        while (position >= 0 && board_before(&key, &rows[position], metric)) {
            rows[position + 1] = rows[position];
            position--;
        }
        rows[position + 1] = key;
    }
    int shown = (int)top < count ? (int)top : count;
    printf("OK LEADERBOARD count=%d\n", shown);
    for (int index = 0; index < shown; index++) {
        const BoardRow *row = &rows[index];
        printf("RANK place=%d athlete=%s games=%" PRId64 " goals=%" PRId64
               " assists=%" PRId64 " minutes=%" PRId64 " rating=%" PRId64
               " score=%" PRId64 "\n", index + 1, row->athlete->athlete,
               row->aggregate.games, row->aggregate.goals, row->aggregate.assists,
               row->aggregate.minutes, row->aggregate.rating, row->aggregate.score);
    }
    return ST_OK;
}
