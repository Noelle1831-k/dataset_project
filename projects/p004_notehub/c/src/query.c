#include "app.h"

int validate_query(char **parts, int count, QuerySpec *spec, char *error) {
    if (count != 5) {
        snprintf(error, 16, "ARGS");
        return 0;
    }
    if (!parse_lang(parts[1], 1, spec->lang, sizeof(spec->lang))) {
        snprintf(error, 16, "VALUE");
        return 0;
    }
    if (strcmp(parts[2], "*") != 0 && !is_token(parts[2])) {
        snprintf(error, 16, "VALUE");
        return 0;
    }
    if (!parse_integer(parts[3], 0, 100, &spec->low) ||
        !parse_integer(parts[4], 0, 100, &spec->high)) {
        snprintf(error, 16, "VALUE");
        return 0;
    }
    if (spec->low > spec->high) {
        snprintf(error, 16, "VALUE");
        return 0;
    }
    snprintf(spec->topic, sizeof(spec->topic), "%s", parts[2]);
    return 1;
}

int collect_notes(const Store *store, const char *lang, const char *topic,
                  int low, int high, Note *out, int max_count) {
    int index = 0;
    int found = 0;
    while (index < store->count && found < max_count) {
        Note *note = &store->items[index];
        if (lang != NULL && strcmp(lang, "*") != 0 &&
            strcmp(note->lang, lang) != 0) {
            index += 1;
            continue;
        }
        if (topic != NULL && strcmp(topic, "*") != 0 &&
            strcmp(note->topic, topic) != 0) {
            index += 1;
            continue;
        }
        if (note->score < low || note->score > high) {
            index += 1;
            continue;
        }
        out[found] = *note;
        found += 1;
        index += 1;
    }
    return found;
}

static int query_compare(const void *left, const void *right) {
    const Note *a = (const Note *)left;
    const Note *b = (const Note *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return strcmp(a->id, b->id);
}

void render_query(Store *store, char **parts, int count, char *out, size_t cap) {
    QuerySpec spec;
    char error[16];
    Note *notes;
    int found;
    int index;
    int used = 0;
    if (!validate_query(parts, count, &spec, error)) {
        snprintf(out, cap, "ERR %s", error);
        return;
    }
    notes = (Note *)malloc(sizeof(Note) * (size_t)(store->count > 0
                                                    ? store->count
                                                    : 1));
    if (notes == NULL) {
        snprintf(out, cap, "ERR CAPACITY");
        return;
    }
    found = collect_notes(store, spec.lang, spec.topic, spec.low, spec.high,
                          notes, store->count);
    qsort(notes, (size_t)found, sizeof(Note), query_compare);
    used += snprintf(out + used, cap - (size_t)used, "OK QUERY %d", found);
    index = 0;
    while (index < found) {
        char line[256];
        note_render(&notes[index], line, sizeof(line));
        used += snprintf(out + used, cap - (size_t)used, "\n%s", line);
        index += 1;
    }
    snprintf(out + used, cap - (size_t)used, "\nEND %d", found);
    free(notes);
}
