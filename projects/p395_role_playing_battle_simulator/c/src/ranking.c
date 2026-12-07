#include "app.h"

static int compare_power(const void *left, const void *right) {
    const Character *const *first = (const Character *const *)left;
    const Character *const *second = (const Character *const *)right;
    int left_power = character_power(*first);
    int right_power = character_power(*second);
    if (left_power != right_power) {
        return left_power > right_power ? -1 : 1;
    }
    if ((*first)->hp != (*second)->hp) {
        return (*first)->hp > (*second)->hp ? -1 : 1;
    }
    return strcmp((*first)->id, (*second)->id);
}

const char *run_rank(const Battle *battle, char **tokens, int count,
                     char *out, size_t cap) {
    int limit = 0;
    const char *error = parse_rank_args(tokens, count, &limit);
    if (error != NULL) {
        return error;
    }
    const Character *alive[MAX_CHARS];
    int alive_count = 0;
    int index = 0;
    while (index < battle->count) {
        const Character *unit = &battle->chars[index];
        if (unit->hp > 0) {
            alive[alive_count] = unit;
            alive_count += 1;
        }
        index += 1;
    }
    qsort(alive, (size_t)alive_count, sizeof(const Character *), compare_power);
    if (alive_count > limit) {
        alive_count = limit;
    }
    size_t used = (size_t)snprintf(out, cap, "OK RANK %d", alive_count);
    index = 0;
    while (index < alive_count && used + 1 < cap) {
        const Character *unit = alive[index];
        int added = snprintf(out + used, cap - used, "\n%d %s %d",
                             index + 1, unit->id, character_power(unit));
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
