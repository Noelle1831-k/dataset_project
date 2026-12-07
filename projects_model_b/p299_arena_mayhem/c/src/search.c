#include "common.h"

static bool srch_optional_int(const ParsedLine *parsed, const char *key,
                              int64_t low, int64_t high, int64_t fallback,
                              int64_t *value, char err[16]) {
    const char *raw = NULL;
    if (!lex_find_option(parsed, key, &raw)) {
        *value = fallback;
        return true;
    }
    if (!lex_parse_int(raw, value, err)) {
        return false;
    }
    if (*value < low || *value > high) {
        strcpy(err, "RANGE");
        return false;
    }
    return true;
}

static void srch_render_player(const Player *player, char *out, size_t out_size) {
    snprintf(out, out_size,
             "id=%" PRId64 " name=%s team=%s weapon=%s hp=%d atk=%d armor=%d"
             " status=%s score=%" PRId64 " kills=%" PRId64 " credits=%" PRId64,
             player->id, player->name, player->team, player->weapon, player->hp,
             player->atk, player->armor, player->status, player->score,
             player->kills, player->credits);
}

static int srch_cmp_score(const void *left_ptr, const void *right_ptr) {
    const Player *left = *(const Player *const *)left_ptr;
    const Player *right = *(const Player *const *)right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->kills != right->kills) {
        return left->kills > right->kills ? -1 : 1;
    }
    return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
}

static int srch_cmp_id(const void *left_ptr, const void *right_ptr) {
    const Player *left = *(const Player *const *)left_ptr;
    const Player *right = *(const Player *const *)right_ptr;
    return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
}

static int srch_cmp_name(const void *left_ptr, const void *right_ptr) {
    const Player *left = *(const Player *const *)left_ptr;
    const Player *right = *(const Player *const *)right_ptr;
    int order = strcmp(left->name, right->name);
    if (order != 0) {
        return order;
    }
    return left->id < right->id ? -1 : (left->id > right->id ? 1 : 0);
}

void srch_filter(const Registry *registry, const ParsedLine *parsed, QueryResult *result) {
    static const char *const allowed[] = {
        "team", "weapon", "status", "min_score", "max_score", "sort", "limit"
    };
    static const char *const teams[] = {"red", "blue"};
    static const char *const weapons[] = {"rifle", "shotgun", "sniper"};
    static const char *const statuses[] = {"alive", "down"};
    static const char *const sorts[] = {"score", "id", "name"};
    const Player *rows[ARENA_MAX_PLAYERS];
    int nrows = 0;
    int index;
    int shown = 0;
    int64_t minimum;
    int64_t maximum;
    int64_t limit;
    char team[8];
    char weapon[16];
    char status[8];
    char mode[16];
    char err[16];
    result->ok = false;
    result->nlines = 0;
    if (!lex_ensure_options(parsed, allowed, 7, NULL, 0, err)) {
        strcpy(result->code, err);
        return;
    }
    if (!lex_read_choice(parsed, "team", teams, 2, false, team, sizeof(team), err) ||
        !lex_read_choice(parsed, "weapon", weapons, 3, false, weapon, sizeof(weapon), err) ||
        !lex_read_choice(parsed, "status", statuses, 2, false, status, sizeof(status), err) ||
        !lex_read_choice(parsed, "sort", sorts, 3, false, mode, sizeof(mode), err)) {
        strcpy(result->code, err);
        return;
    }
    if (mode[0] == '\0') {
        strcpy(mode, "score");
    }
    if (!srch_optional_int(parsed, "min_score", 0, 999999, 0, &minimum, err) ||
        !srch_optional_int(parsed, "max_score", 0, 999999, 999999, &maximum, err) ||
        !srch_optional_int(parsed, "limit", 1, 48, 48, &limit, err)) {
        strcpy(result->code, err);
        return;
    }
    if (minimum > maximum) {
        strcpy(result->code, "RANGE");
        return;
    }
    for (index = 0; index < registry->count; ++index) {
        const Player *player = &registry->players[index];
        if (team[0] != '\0' && strcmp(player->team, team) != 0) {
            continue;
        }
        if (weapon[0] != '\0' && strcmp(player->weapon, weapon) != 0) {
            continue;
        }
        if (status[0] != '\0' && strcmp(player->status, status) != 0) {
            continue;
        }
        if (player->score < minimum || player->score > maximum) {
            continue;
        }
        rows[nrows] = player;
        nrows += 1;
    }
    if (strcmp(mode, "score") == 0) {
        qsort(rows, (size_t)nrows, sizeof(rows[0]), srch_cmp_score);
    } else if (strcmp(mode, "id") == 0) {
        qsort(rows, (size_t)nrows, sizeof(rows[0]), srch_cmp_id);
    } else {
        qsort(rows, (size_t)nrows, sizeof(rows[0]), srch_cmp_name);
    }
    snprintf(result->lines[0], sizeof(result->lines[0]), "FILTER count=%" PRId64,
             limit < (int64_t)nrows ? limit : (int64_t)nrows);
    result->nlines = 1;
    for (index = 0; index < nrows && (int64_t)shown < limit; ++index) {
        srch_render_player(rows[index], result->lines[result->nlines],
                           sizeof(result->lines[result->nlines]));
        result->nlines += 1;
        shown += 1;
    }
    result->ok = true;
}

void srch_leaderboard(const Registry *registry, const ParsedLine *parsed, QueryResult *result) {
    static const char *const allowed[] = {"k", "team"};
    static const char *const teams[] = {"red", "blue"};
    const Player *rows[ARENA_MAX_PLAYERS];
    int nrows = 0;
    int index;
    int64_t k;
    char team[8];
    char err[16];
    result->ok = false;
    result->nlines = 0;
    if (!lex_ensure_options(parsed, allowed, 2, NULL, 0, err)) {
        strcpy(result->code, err);
        return;
    }
    if (!lex_read_choice(parsed, "team", teams, 2, false, team, sizeof(team), err) ||
        !srch_optional_int(parsed, "k", 1, 20, 5, &k, err)) {
        strcpy(result->code, err);
        return;
    }
    for (index = 0; index < registry->count; ++index) {
        const Player *player = &registry->players[index];
        if (team[0] == '\0' || strcmp(player->team, team) == 0) {
            rows[nrows] = player;
            nrows += 1;
        }
    }
    qsort(rows, (size_t)nrows, sizeof(rows[0]), srch_cmp_score);
    if ((int64_t)nrows > k) {
        nrows = (int)k;
    }
    snprintf(result->lines[0], sizeof(result->lines[0]), "LEADERBOARD count=%d", nrows);
    result->nlines = 1;
    for (index = 0; index < nrows; ++index) {
        const Player *player = rows[index];
        snprintf(result->lines[result->nlines], sizeof(result->lines[result->nlines]),
                 "rank=%d id=%" PRId64 " name=%s team=%s score=%" PRId64
                 " kills=%" PRId64 " status=%s",
                 index + 1, player->id, player->name, player->team, player->score,
                 player->kills, player->status);
        result->nlines += 1;
    }
    result->ok = true;
}
