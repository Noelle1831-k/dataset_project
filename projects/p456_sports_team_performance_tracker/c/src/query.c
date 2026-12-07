#include "app.h"

void sort_by_gid(Game **games, int count) {
    int index = 1;
    while (index < count) {
        Game *current = games[index];
        int cursor = index - 1;
        while (cursor >= 0 && strcmp(games[cursor]->gid, current->gid) > 0) {
            games[cursor + 1] = games[cursor];
            cursor -= 1;
        }
        games[cursor + 1] = current;
        index += 1;
    }
}

void cmd_list(Store *st, const Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR USAGE\n");
        return;
    }
    const char *tid = tokens->tokens[1];
    if (!valid_id(tid)) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (store_find_team(st, tid) == NULL) {
        printf("ERR NO_TEAM\n");
        return;
    }
    Game *games[MAX_GAMES];
    int count = store_games_of(st, tid, games, MAX_GAMES);
    sort_by_gid(games, count);
    if (count == 0) {
        printf("OK LIST EMPTY\n");
        return;
    }
    for (int i = 0; i < count; i += 1) {
        Game *game = games[i];
        printf("GAME %s %s %d %d %d %d\n", game->gid, game->tid, game->goals, game->assists, game->shots, game->poss);
    }
}
