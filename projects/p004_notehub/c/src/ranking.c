#include "app.h"

int validate_top(char **parts, int count, TopSpec *spec, char *error) {
    if (count != 3) {
        snprintf(error, 16, "ARGS");
        return 0;
    }
    if (!parse_integer(parts[1], 1, 100, &spec->limit) ||
        !parse_lang(parts[2], 1, spec->lang, sizeof(spec->lang))) {
        snprintf(error, 16, "VALUE");
        return 0;
    }
    return 1;
}

int rank_compare(const void *left, const void *right) {
    const Note *a = (const Note *)left;
    const Note *b = (const Note *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    if (a->lines != b->lines) {
        return b->lines - a->lines;
    }
    return strcmp(a->id, b->id);
}

void render_top(Store *store, char **parts, int count, char *out, size_t cap) {
    TopSpec spec;
    char error[16];
    Note *candidates;
    int found;
    int chosen;
    int index;
    int used = 0;
    if (!validate_top(parts, count, &spec, error)) {
        snprintf(out, cap, "ERR %s", error);
        return;
    }
    candidates = (Note *)malloc(sizeof(Note) * (size_t)(store->count > 0
                                                        ? store->count
                                                        : 1));
    if (candidates == NULL) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    found = collect_notes(store, spec.lang, "*", 0, 100, candidates,
                          store->count);
    qsort(candidates, (size_t)found, sizeof(Note), rank_compare);
    chosen = found < spec.limit ? found : spec.limit;
    used += snprintf(out + used, cap - (size_t)used, "TOP %d", spec.limit);
    index = 0;
    while (index < chosen) {
        used += snprintf(out + used, cap - (size_t)used,
                         "\nRANK %d %s %d %d", index + 1,
                         candidates[index].id, candidates[index].score,
                         candidates[index].lines);
        index += 1;
    }
    snprintf(out + used, cap - (size_t)used, "\nEND %d", chosen);
    free(candidates);
}
