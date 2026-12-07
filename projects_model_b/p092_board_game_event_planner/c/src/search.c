#include "common.h"

static int compare_games(const void *left_ptr, const void *right_ptr)
{
    const Game *left = (const Game *)left_ptr;
    const Game *right = (const Game *)right_ptr;
    if (left->complexity != right->complexity) {
        return left->complexity < right->complexity ? -1 : 1;
    }
    if (left->minutes != right->minutes) {
        return left->minutes < right->minutes ? -1 : 1;
    }
    return strcmp(left->game_id, right->game_id);
}

static int compare_plans(const void *left_ptr, const void *right_ptr)
{
    const Plan *left = (const Plan *)left_ptr;
    const Plan *right = (const Plan *)right_ptr;
    if (left->complexity != right->complexity) {
        return left->complexity > right->complexity ? -1 : 1;
    }
    if (left->minutes != right->minutes) {
        return left->minutes > right->minutes ? -1 : 1;
    }
    return strcmp(left->game_id, right->game_id);
}

StatusCode srch_eligible(const Registry *registry, const Event *event,
                         int64_t max_complexity, int64_t max_minutes,
                         Game games[MAX_GAMES], int *count)
{
    int64_t players = (int64_t)event->attendee_count;
    *count = 0;
    for (int index = 0; index < registry->game_count; index += 1) {
        const Game *game = &registry->games[index];
        bool planned = false;
        for (int pos = 0; pos < event->plan_count; pos += 1) {
            if (strcmp(event->plans[pos].game_id, game->game_id) == 0) {
                planned = true;
                break;
            }
        }
        if (planned) {
            continue;
        }
        if (players < game->min_players || players > game->max_players) {
            continue;
        }
        if (game->complexity > max_complexity ||
            game->minutes > max_minutes ||
            game->minutes > event->duration) {
            continue;
        }
        if (*count < MAX_GAMES) {
            games[*count] = *game;
            *count += 1;
        }
    }
    qsort(games, (size_t)*count, sizeof(Game), compare_games);
    return ST_OK;
}

void srch_top(const Event *event, Plan plans[MAX_PLANS], int limit, int *count)
{
    *count = event->plan_count;
    for (int index = 0; index < event->plan_count; index += 1) {
        plans[index] = event->plans[index];
    }
    qsort(plans, (size_t)*count, sizeof(Plan), compare_plans);
    if (*count > limit) {
        *count = limit;
    }
}

StatusCode srch_render_recs(const char *event_id, const Game games[MAX_GAMES],
                            int count, OutputLines *out)
{
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "REC %s count=%d", event_id, count);
    if (!out_add(out, line)) {
        return ST_LIMIT;
    }
    for (int index = 0; index < count; index += 1) {
        snprintf(line, sizeof(line),
                 "GAME %s players=%" PRId64 "-%" PRId64 " minutes=%" PRId64
                 " complexity=%" PRId64,
                 games[index].game_id, games[index].min_players,
                 games[index].max_players, games[index].minutes,
                 games[index].complexity);
        if (!out_add(out, line)) {
            return ST_LIMIT;
        }
    }
    return ST_OK;
}

StatusCode srch_render_top(const char *event_id, const Plan plans[MAX_PLANS],
                           int count, OutputLines *out)
{
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "TOP %s count=%d", event_id, count);
    if (!out_add(out, line)) {
        return ST_LIMIT;
    }
    for (int index = 0; index < count; index += 1) {
        snprintf(line, sizeof(line),
                 "SESSION %" PRId64 " game=%s players=%" PRId64
                 " minutes=%" PRId64 " complexity=%" PRId64,
                 plans[index].seq, plans[index].game_id,
                 plans[index].players, plans[index].minutes,
                 plans[index].complexity);
        if (!out_add(out, line)) {
            return ST_LIMIT;
        }
    }
    return ST_OK;
}
