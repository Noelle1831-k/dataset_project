#include "app.h"

void history_init(History *history) {
    history->limit = HISTORY_LIMIT;
    history->head = 0;
    history->depth = 0;
    history->slots = (Snapshot *)malloc(sizeof(Snapshot) * (size_t)HISTORY_LIMIT);
}

void history_record(History *history, const Arena *arena) {
    if (history->slots == NULL) {
        return;
    }
    if (history->depth < history->limit) {
        int position = (history->head + history->depth) % history->limit;
        take_snapshot(arena, &history->slots[position]);
        history->depth += 1;
        return;
    }
    take_snapshot(arena, &history->slots[history->head]);
    history->head = (history->head + 1) % history->limit;
}

int history_depth(const History *history) {
    return history->depth;
}

void history_clear(History *history) {
    history->head = 0;
    history->depth = 0;
}

int history_undo(History *history, Arena *arena, int count) {
    if (history->depth == 0 || history->slots == NULL) {
        return -1;
    }
    int restored = 0;
    Snapshot *chosen = NULL;
    while (restored < count && history->depth > 0) {
        int position = (history->head + history->depth - 1) % history->limit;
        chosen = &history->slots[position];
        history->depth -= 1;
        restored += 1;
    }
    if (chosen != NULL) {
        apply_snapshot(arena, chosen);
    }
    return restored;
}

void cmd_undo(Arena *arena, History *history, const Tokens *tokens) {
    if (!arena->initialized) {
        printf("ERR NO_STATE\n");
        return;
    }
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int count = 0;
    if (!parse_ranged(tokens->text[1], 1, HISTORY_LIMIT, &count)) {
        printf("ERR ARG\n");
        return;
    }
    if (history_depth(history) == 0) {
        printf("ERR NO_HISTORY\n");
        return;
    }
    int restored = history_undo(history, arena, count);
    printf("OK UNDO %d %d\n", count, restored);
}
