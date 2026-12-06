#include "app.h"

int history_depth(int depth) {
    return depth;
}

int history_push(Record *stack, int depth, const Record *record) {
    if (depth >= MAX_HISTORY) {
        return 0;
    }
    stack[depth] = *record;
    return 1;
}

void history_undo(Match *match, Record *stack, int *depth, Result *result) {
    if (*depth == 0) {
        result_add(result, "ERR UNDO");
        return;
    }
    *depth = *depth - 1;
    Record record = stack[*depth];
    int idx = find_player(match, record.player);
    if (idx < 0) {
        result_add(result, "ERR UNDO");
        return;
    }
    Player *player = &match->players[idx];
    if (strcmp(record.kind, "SCORE") == 0) {
        player->pts -= record.points;
        match->score[record.team] -= record.points;
        if (match->plays > 0) {
            match->plays--;
        }
    } else {
        player->fouls--;
        int opponent = 1 - record.team;
        match->score[opponent] -= record.points;
        if (match->fouls > 0) {
            match->fouls--;
        }
        if (record.ejected) {
            player->ejected = 0;
            player->yellow = record.yellow_before;
        }
    }
    char line[MAX_LINE];
    snprintf(line, MAX_LINE, "OK UNDO %s %s", record.kind, record.player);
    result_add(result, line);
}
