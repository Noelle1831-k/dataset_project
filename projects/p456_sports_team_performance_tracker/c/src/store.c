#include "app.h"

static void copy_text(char *dst, size_t cap, const char *src) {
    snprintf(dst, cap, "%s", src);
}

void store_init(Store *st) {
    st->team_total = 0;
    st->game_total = 0;
    st->team_count = 0;
    st->game_count = 0;
}

Team *store_find_team(Store *st, const char *tid) {
    for (int i = 0; i < st->team_total; i += 1) {
        if (st->teams[i].active && strcmp(st->teams[i].tid, tid) == 0) {
            return &st->teams[i];
        }
    }
    return NULL;
}

Game *store_find_game(Store *st, const char *gid) {
    for (int i = 0; i < st->game_total; i += 1) {
        if (st->games[i].active && strcmp(st->games[i].gid, gid) == 0) {
            return &st->games[i];
        }
    }
    return NULL;
}

bool store_add_team(Store *st, const char *tid, const char *name) {
    if (store_find_team(st, tid) != NULL) {
        return false;
    }
    if (st->team_total >= MAX_TEAMS) {
        return false;
    }
    Team *team = &st->teams[st->team_total];
    copy_text(team->tid, sizeof(team->tid), tid);
    copy_text(team->name, sizeof(team->name), name);
    team->active = true;
    st->team_total += 1;
    st->team_count += 1;
    return true;
}

bool store_add_game(Store *st, const char *gid, const char *tid, int goals, int assists, int shots, int poss) {
    if (store_find_game(st, gid) != NULL) {
        return false;
    }
    if (st->game_total >= MAX_GAMES) {
        return false;
    }
    Game *game = &st->games[st->game_total];
    copy_text(game->gid, sizeof(game->gid), gid);
    copy_text(game->tid, sizeof(game->tid), tid);
    game->goals = goals;
    game->assists = assists;
    game->shots = shots;
    game->poss = poss;
    game->active = true;
    st->game_total += 1;
    st->game_count += 1;
    return true;
}

bool store_remove_game(Store *st, const char *gid) {
    Game *game = store_find_game(st, gid);
    if (game == NULL) {
        return false;
    }
    game->active = false;
    st->game_count -= 1;
    return true;
}

bool store_remove_team(Store *st, const char *tid) {
    Team *team = store_find_team(st, tid);
    if (team == NULL) {
        return false;
    }
    for (int i = 0; i < st->game_total; i += 1) {
        if (st->games[i].active && strcmp(st->games[i].tid, tid) == 0) {
            st->games[i].active = false;
            st->game_count -= 1;
        }
    }
    team->active = false;
    st->team_count -= 1;
    return true;
}

int store_games_of(Store *st, const char *tid, Game **out, int cap) {
    int count = 0;
    for (int i = 0; i < st->game_total; i += 1) {
        if (st->games[i].active && strcmp(st->games[i].tid, tid) == 0) {
            if (count < cap) {
                out[count] = &st->games[i];
            }
            count += 1;
        }
    }
    return count;
}
