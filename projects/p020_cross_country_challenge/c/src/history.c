#include "app.h"

void history_init(History *history) {
    memset(history, 0, sizeof(History));
    history->depth = 0;
}

void history_free(History *history) {
    for (int index = 0; index < history->depth; index += 1) {
        free(history->snapshots[index]);
    }
    history->depth = 0;
}

bool history_push(History *history, Race *race) {
    if (history->depth >= MAX_HISTORY) {
        return false;
    }
    Race *copy = (Race *)malloc(sizeof(Race));
    if (copy == NULL) {
        return false;
    }
    *copy = *race;
    history->snapshots[history->depth] = copy;
    history->depth += 1;
    return true;
}

void history_undo(History *history, Race *race,
                  char args[][MAX_TOKEN], int argc) {
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    long long count = 0;
    if (!parse_int(args[0], &count)) {
        printf("ERR TYPE\n");
        return;
    }
    if (count < 1 || count > history->depth) {
        printf("ERR UNDO_RANGE\n");
        return;
    }
    int remove_from = history->depth - (int)count;
    Race *target = history->snapshots[remove_from];
    *race = *target;
    for (int index = remove_from; index < history->depth; index += 1) {
        free(history->snapshots[index]);
        history->snapshots[index] = NULL;
    }
    history->depth = remove_from;
    if (!race->initialized) {
        printf("OK UNDO %lld 0 0 %d\n", count, history->depth);
    } else {
        printf("OK UNDO %lld %d %d %d\n", count, race->clock,
               race->count, history->depth);
    }
}
