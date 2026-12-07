#include "app.h"

static int compare_uid(const void *left, const void *right) {
    const Unit *a = *(const Unit **)left;
    const Unit *b = *(const Unit **)right;
    return strcmp(a->uid, b->uid);
}

void cmd_list(Arena *arena, const Tokens *tokens) {
    if (!arena->initialized) {
        printf("ERR NO_STATE\n");
        return;
    }
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    char team = parse_team(tokens->text[1]);
    if (team == 0) {
        printf("ERR ARG\n");
        return;
    }
    const Unit *rows[MAX_UNITS];
    int count = 0;
    for (int i = 0; i < arena->count; i += 1) {
        const Unit *unit = &arena->units[i];
        if (unit->team == team && is_alive(unit)) {
            rows[count] = unit;
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(const Unit *), compare_uid);
    printf("OK LIST %c %d\n", team, count);
    for (int i = 0; i < count; i += 1) {
        printf("%s %d %d %d\n", rows[i]->uid, rows[i]->hp, rows[i]->atk, rows[i]->kills);
    }
}

void cmd_state(Arena *arena, const Tokens *tokens) {
    if (!arena->initialized) {
        printf("ERR NO_STATE\n");
        return;
    }
    if (tokens->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    printf("OK STATE %d\n", arena->count);
    for (int i = 0; i < arena->count; i += 1) {
        const Unit *unit = &arena->units[i];
        const char *status = is_alive(unit) ? "ALIVE" : "DEAD";
        printf("%s %c %d %d %d %d %s\n", unit->uid, unit->team, unit->hp,
               unit->max_hp, unit->atk, unit->kills, status);
    }
}
