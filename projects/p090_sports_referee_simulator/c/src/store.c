#include "app.h"

static const char *SPORTS[3] = {"SOCCER", "BASKET", "HOCKEY"};

int sport_index(const char *name) {
    for (int i = 0; i < 3; i++) {
        if (strcmp(SPORTS[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

const char *sport_name(const Match *match) {
    if (match->sport < 0 || match->sport >= 3) {
        return "";
    }
    return SPORTS[match->sport];
}

void new_match(Match *match) {
    memset(match, 0, sizeof(Match));
    match->init = 0;
    match->sport = -1;
    match->teams[0][0] = '\0';
    match->teams[1][0] = '\0';
    match->player_count = 0;
    match->plays = 0;
    match->fouls = 0;
}

int team_index(const Match *match, const char *name) {
    for (int i = 0; i < 2; i++) {
        if (strcmp(match->teams[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

int find_player(const Match *match, const char *name) {
    for (int i = 0; i < match->player_count; i++) {
        if (strcmp(match->players[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int add_player(Match *match, const char *name, int team) {
    if (match->player_count >= MAX_PLAYERS) {
        return -1;
    }
    int idx = match->player_count;
    Player *player = &match->players[idx];
    strncpy(player->name, name, MAX_NAME);
    player->name[MAX_NAME] = '\0';
    player->team = team;
    player->pts = 0;
    player->fouls = 0;
    player->yellow = 0;
    player->ejected = 0;
    match->player_count++;
    return idx;
}

int count_ejected(const Match *match) {
    int total = 0;
    for (int i = 0; i < match->player_count; i++) {
        if (match->players[i].ejected) {
            total++;
        }
    }
    return total;
}

int play_points(const Match *match) {
    int total = 0;
    for (int i = 0; i < match->plays; i++) {
        total += match->play_log[i];
    }
    return total;
}

void result_init(Result *result) {
    result->count = 0;
    result->applied = 0;
    memset(&result->record, 0, sizeof(Record));
}

void result_add(Result *result, const char *text) {
    if (result->count >= MAX_OUT) {
        return;
    }
    snprintf(result->lines[result->count], MAX_LINE, "%s", text);
    result->count++;
}
