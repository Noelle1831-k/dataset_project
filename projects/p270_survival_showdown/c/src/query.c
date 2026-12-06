#include "app.h"

static int matches(const Enemy *enemy, const char *kind) {
    if (strcmp(kind, "ALL") == 0) {
        return 1;
    }
    return strcmp(enemy->kind, kind) == 0;
}

int cmd_list(GameState *state, char *args[], int argc) {
    int limit = 0;
    guard_init(state);
    if (!state->initialized) {
        return 0;
    }
    if (argc != 2) {
        set_error("ARGS");
        return 0;
    }
    const char *kind = args[0];
    int known = strcmp(kind, "ALL") == 0;
    int index = 0;
    while (index < 4) {
        if (strcmp(kind, KIND_NAMES[index]) == 0) {
            known = 1;
        }
        index += 1;
    }
    if (!known) {
        set_error("KIND");
        return 0;
    }
    if (!parse_int(args[1], 0, 1000, "LIMIT", &limit)) {
        return 0;
    }
    Enemy matched[MAX_ENEMIES];
    int found = 0;
    index = 0;
    while (index < state->count) {
        if (matches(&state->enemies[index], kind)) {
            matched[found] = state->enemies[index];
            found += 1;
        }
        index += 1;
    }
    Enemy ordered[MAX_ENEMIES];
    rank_enemies(matched, found, ordered);
    int stop = found;
    if (limit != 0 && limit < stop) {
        stop = limit;
    }
    printf("LIST count=%d\n", stop);
    index = 0;
    while (index < stop) {
        printf("ENEMY id=%s kind=%s hp=%d bounty=%d dist=%d speed=%d\n", ordered[index].eid,
               ordered[index].kind, ordered[index].hp, ordered[index].bounty, ordered[index].dist,
               ordered[index].speed);
        index += 1;
    }
    return 1;
}
