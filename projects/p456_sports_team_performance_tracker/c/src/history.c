#include "app.h"

void history_init(History *hist) {
    hist->count = 0;
}

void history_record(History *hist, const HistoryEntry *entry) {
    if (hist->count >= MAX_HISTORY) {
        for (int i = 1; i < hist->count; i += 1) {
            hist->entries[i - 1] = hist->entries[i];
        }
        hist->count -= 1;
    }
    hist->entries[hist->count] = *entry;
    hist->count += 1;
}

void cmd_undo(Store *st, History *hist, const Tokens *tokens) {
    if (tokens->count != 1) {
        printf("ERR USAGE\n");
        return;
    }
    if (hist->count == 0) {
        printf("ERR NOTHING\n");
        return;
    }
    hist->count -= 1;
    HistoryEntry entry = hist->entries[hist->count];
    if (entry.kind == HIST_TEAM) {
        store_remove_team(st, entry.tid);
    } else if (entry.kind == HIST_GAME) {
        store_remove_game(st, entry.gid);
    } else if (entry.kind == HIST_UPDATE) {
        Game *game = store_find_game(st, entry.gid);
        if (game != NULL) {
            game->goals = entry.goals;
            game->assists = entry.assists;
            game->shots = entry.shots;
            game->poss = entry.poss;
        }
    } else if (entry.kind == HIST_DEL) {
        if (store_find_game(st, entry.gid) == NULL) {
            store_add_game(st, entry.gid, entry.tid, entry.goals, entry.assists, entry.shots, entry.poss);
        }
    }
    printf("OK UNDO %d\n", hist->count);
}
