#include "app.h"

static int compare_ids(const void *left, const void *right) {
    const Character *const *first = (const Character *const *)left;
    const Character *const *second = (const Character *const *)right;
    return strcmp((*first)->id, (*second)->id);
}

static int query_matches(const Character *unit, const char *team,
                         const char *status) {
    if (strcmp(team, "ALL") != 0 && unit->team != team[0]) {
        return 0;
    }
    if (strcmp(status, "ALIVE") == 0) {
        return unit->hp > 0;
    }
    if (strcmp(status, "DEAD") == 0) {
        return unit->hp == 0;
    }
    return 1;
}

const char *run_query(const Battle *battle, char **tokens, int count,
                      char *out, size_t cap) {
    QueryArgs selector;
    const char *error = parse_query_args(tokens, count, &selector);
    if (error != NULL) {
        return error;
    }
    const Character *selected[MAX_CHARS];
    int selected_count = 0;
    int index = 0;
    while (index < battle->count) {
        const Character *unit = &battle->chars[index];
        if (query_matches(unit, selector.team, selector.status)) {
            selected[selected_count] = unit;
            selected_count += 1;
        }
        index += 1;
    }
    qsort(selected, (size_t)selected_count, sizeof(const Character *), compare_ids);
    size_t used = (size_t)snprintf(out, cap, "OK QUERY %d", selected_count);
    index = 0;
    while (index < selected_count && used + 1 < cap) {
        const Character *unit = selected[index];
        int added = snprintf(out + used, cap - used, "\n%s %c %d %d %d %d",
                             unit->id, unit->team, unit->hp, unit->atk,
                             unit->def, unit->spd);
        if (added < 0) {
            break;
        }
        used += (size_t)added;
        if (used >= cap) {
            used = cap - 1;
            break;
        }
        index += 1;
    }
    return NULL;
}
