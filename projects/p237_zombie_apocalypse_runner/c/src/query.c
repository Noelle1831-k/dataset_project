#include "app.h"

static void add_field(Buffer *out, const char *word) {
    buffer_add(out, " ");
    buffer_add(out, word);
}

int cmd_state(World *w, char **tok, int n, Buffer *out, const char **err) {
    char sid[MAX_ID_LEN + 1];
    Survivor *s = NULL;
    if (!require_tokens(n, 2, err)) {
        return 0;
    }
    if (!parse_id(tok[1], sid, err)) {
        return 0;
    }
    s = world_find(w, sid, err);
    if (s == NULL) {
        return 0;
    }
    buffer_add(out, "STATE ");
    buffer_add(out, s->sid);
    add_field(out, s->char_name);
    buffer_add(out, " ");
    buffer_add_int(out, s->zone);
    buffer_add(out, " ");
    buffer_add_int(out, s->hp);
    buffer_add(out, " ");
    buffer_add_int(out, s->max_hp);
    buffer_add(out, " ");
    buffer_add_int(out, s->stam);
    buffer_add(out, " ");
    buffer_add_int(out, s->max_stam);
    buffer_add(out, " ");
    buffer_add_int(out, s->supply);
    buffer_add(out, " ");
    buffer_add_int(out, s->score);
    add_field(out, survivor_status(s));
    return 1;
}

static int matches(const Survivor *s, int zone, int minimum) {
    if (s->zone != zone) {
        return 0;
    }
    if (s->score < minimum) {
        return 0;
    }
    return 1;
}

static int compare_scan(const void *left, const void *right) {
    const Survivor *a = *(const Survivor *const *)left;
    const Survivor *b = *(const Survivor *const *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

int cmd_query(World *w, char **tok, int n, Buffer *out, const char **err) {
    int zone = 0;
    int minimum = 0;
    int i = 0;
    int rows = 0;
    Survivor *found[MAX_SURVIVORS];
    if (!require_tokens(n, 3, err)) {
        return 0;
    }
    if (!parse_zone(tok[1], &zone, err)) {
        return 0;
    }
    if (!parse_int(tok[2], &minimum, err)) {
        return 0;
    }
    while (i < w->count) {
        if (matches(&w->survivors[i], zone, minimum)) {
            found[rows] = &w->survivors[i];
            rows += 1;
        }
        i += 1;
    }
    qsort(found, (size_t)rows, sizeof(Survivor *), compare_scan);
    buffer_add(out, "QUERY ");
    buffer_add_int(out, rows);
    for (i = 0; i < rows; ++i) {
        buffer_add(out, "\nQ ");
        buffer_add(out, found[i]->sid);
        buffer_add(out, " ");
        buffer_add_int(out, found[i]->zone);
        buffer_add(out, " ");
        buffer_add_int(out, found[i]->hp);
        buffer_add(out, " ");
        buffer_add_int(out, found[i]->score);
    }
    return 1;
}
