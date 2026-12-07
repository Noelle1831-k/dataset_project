#include "app.h"

int compare_heroes(const void *left, const void *right) {
    const Hero *a = *(const Hero *const *)left;
    const Hero *b = *(const Hero *const *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->wins != b->wins) {
        return a->wins > b->wins ? -1 : 1;
    }
    if (a->power != b->power) {
        return a->power > b->power ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int collect_ranked(Store *store, Hero **output, int capacity) {
    int count = store_active(store, output, capacity);
    qsort(output, (size_t)count, sizeof(Hero *), compare_heroes);
    return count;
}

void report_top(Store *store, char **tokens, int count,
                char *output, size_t capacity) {
    if (count != 3) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    ParseResult limit = parse_bounded(tokens[2], 0, 256);
    if (!result_ok(limit)) {
        appendf(output, capacity, "ERR %s", limit.code);
        return;
    }
    Hero *ordered[MAX_HEROES];
    int ranked = collect_ranked(store, ordered, MAX_HEROES);
    int visible = ranked;
    if (visible > limit.value) {
        visible = (int)limit.value;
    }
    appendf(output, capacity, "TOP %d", visible);
    for (int i = 0; i < visible; i += 1) {
        appendf(output, capacity, "\nRANK %d %s %s %lld",
                i + 1, ordered[i]->id, ordered[i]->name, ordered[i]->score);
    }
}

Hero *best_hero(Store *store) {
    Hero *ordered[MAX_HEROES];
    int count = collect_ranked(store, ordered, MAX_HEROES);
    if (count == 0) {
        return NULL;
    }
    return ordered[0];
}
