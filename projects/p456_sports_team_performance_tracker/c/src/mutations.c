#include "app.h"

bool check_stats(const Tokens *tokens, int start, int values[4], const char **err) {
    if (tokens->count - start != 4) {
        *err = "ERR USAGE";
        return false;
    }
    long long parsed[4];
    for (int i = 0; i < 4; i += 1) {
        if (!parse_int(tokens->tokens[start + i], &parsed[i])) {
            *err = "ERR BAD_ARG";
            return false;
        }
    }
    int goals = (int)parsed[0];
    int assists = (int)parsed[1];
    int shots = (int)parsed[2];
    int poss = (int)parsed[3];
    if (goals < 0 || goals > STAT_MAX) {
        *err = "ERR BAD_STAT";
        return false;
    }
    if (assists < 0 || assists > STAT_MAX) {
        *err = "ERR BAD_STAT";
        return false;
    }
    if (shots < 0 || shots > STAT_MAX) {
        *err = "ERR BAD_STAT";
        return false;
    }
    if (poss < 0 || poss > POSS_MAX) {
        *err = "ERR BAD_POSS";
        return false;
    }
    values[0] = goals;
    values[1] = assists;
    values[2] = shots;
    values[3] = poss;
    return true;
}

void cmd_team(Store *st, History *hist, const Tokens *tokens) {
    if (tokens->count != 3) {
        printf("ERR USAGE\n");
        return;
    }
    const char *tid = tokens->tokens[1];
    const char *name = tokens->tokens[2];
    if (!valid_id(tid)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!valid_name(name)) {
        printf("ERR BAD_NAME\n");
        return;
    }
    if (store_find_team(st, tid) != NULL) {
        printf("ERR DUP_TEAM\n");
        return;
    }
    if (!store_add_team(st, tid, name)) {
        printf("ERR CAPACITY\n");
        return;
    }
    HistoryEntry entry;
    entry.kind = HIST_TEAM;
    snprintf(entry.tid, sizeof(entry.tid), "%s", tid);
    entry.gid[0] = '\0';
    entry.goals = 0;
    entry.assists = 0;
    entry.shots = 0;
    entry.poss = 0;
    history_record(hist, &entry);
    printf("OK TEAM %s\n", tid);
}

void cmd_game(Store *st, History *hist, const Tokens *tokens) {
    if (tokens->count != 7) {
        printf("ERR USAGE\n");
        return;
    }
    const char *gid = tokens->tokens[1];
    const char *tid = tokens->tokens[2];
    if (!valid_id(gid)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!valid_id(tid)) {
        printf("ERR BAD_ID\n");
        return;
    }
    int values[4];
    const char *err = NULL;
    if (!check_stats(tokens, 3, values, &err)) {
        printf("%s\n", err);
        return;
    }
    if (store_find_team(st, tid) == NULL) {
        printf("ERR NO_TEAM\n");
        return;
    }
    if (store_find_game(st, gid) != NULL) {
        printf("ERR DUP_GAME\n");
        return;
    }
    if (!store_add_game(st, gid, tid, values[0], values[1], values[2], values[3])) {
        printf("ERR CAPACITY\n");
        return;
    }
    HistoryEntry entry;
    entry.kind = HIST_GAME;
    snprintf(entry.tid, sizeof(entry.tid), "%s", tid);
    snprintf(entry.gid, sizeof(entry.gid), "%s", gid);
    entry.goals = 0;
    entry.assists = 0;
    entry.shots = 0;
    entry.poss = 0;
    history_record(hist, &entry);
    printf("OK GAME %s\n", gid);
}

void cmd_update(Store *st, History *hist, const Tokens *tokens) {
    if (tokens->count != 6) {
        printf("ERR USAGE\n");
        return;
    }
    const char *gid = tokens->tokens[1];
    if (!valid_id(gid)) {
        printf("ERR BAD_ID\n");
        return;
    }
    int values[4];
    const char *err = NULL;
    if (!check_stats(tokens, 2, values, &err)) {
        printf("%s\n", err);
        return;
    }
    Game *game = store_find_game(st, gid);
    if (game == NULL) {
        printf("ERR NO_GAME\n");
        return;
    }
    HistoryEntry entry;
    entry.kind = HIST_UPDATE;
    snprintf(entry.tid, sizeof(entry.tid), "%s", game->tid);
    snprintf(entry.gid, sizeof(entry.gid), "%s", gid);
    entry.goals = game->goals;
    entry.assists = game->assists;
    entry.shots = game->shots;
    entry.poss = game->poss;
    history_record(hist, &entry);
    game->goals = values[0];
    game->assists = values[1];
    game->shots = values[2];
    game->poss = values[3];
    printf("OK UPDATE %s\n", gid);
}

void cmd_del(Store *st, History *hist, const Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR USAGE\n");
        return;
    }
    const char *gid = tokens->tokens[1];
    if (!valid_id(gid)) {
        printf("ERR BAD_ID\n");
        return;
    }
    Game *game = store_find_game(st, gid);
    if (game == NULL) {
        printf("ERR NO_GAME\n");
        return;
    }
    HistoryEntry entry;
    entry.kind = HIST_DEL;
    snprintf(entry.tid, sizeof(entry.tid), "%s", game->tid);
    snprintf(entry.gid, sizeof(entry.gid), "%s", gid);
    entry.goals = game->goals;
    entry.assists = game->assists;
    entry.shots = game->shots;
    entry.poss = game->poss;
    history_record(hist, &entry);
    store_remove_game(st, gid);
    printf("OK DEL %s\n", gid);
}
