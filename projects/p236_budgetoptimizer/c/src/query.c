#include "app.h"

static int list_before(const void *a, const void *b) {
    const Entry *left = *(Entry *const *)a;
    const Entry *right = *(Entry *const *)b;
    if (left->cents != right->cents) {
        return left->cents > right->cents ? -1 : 1;
    }
    if (strcmp(left->cat, right->cat) != 0) {
        return strcmp(left->cat, right->cat);
    }
    return strcmp(left->id, right->id);
}

static void append_line(char *out, size_t cap, size_t *used, const char *fmt,
                        const char *id, const char *kind, const char *cat,
                        long long cents) {
    int wrote = 0;
    if (*used >= cap) {
        return;
    }
    wrote = snprintf(out + *used, cap - *used, fmt, id, kind, cat, cents);
    if (wrote < 0) {
        return;
    }
    *used += (size_t)wrote;
    if (*used >= cap) {
        *used = cap - 1;
    }
}

void do_list(State *state, char **toks, int count, char *out, size_t cap) {
    Entry **pool = NULL;
    int total_count = 0;
    int kept = 0;
    int i = 0;
    long long sum = 0;
    size_t used = 0;
    if (count == 2 && !valid_cat(toks[1])) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    pool = (Entry **)malloc((size_t)(state->entry_count + 1) * sizeof(Entry *));
    if (pool == NULL) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    total_count = collect_entries(state, pool, state->entry_count);
    if (count == 2) {
        for (i = 0; i < total_count; i += 1) {
            if (strcmp(pool[i]->cat, toks[1]) == 0) {
                pool[kept] = pool[i];
                kept += 1;
            }
        }
    } else {
        kept = total_count;
    }
    qsort(pool, (size_t)kept, sizeof(Entry *), list_before);
    for (i = 0; i < kept; i += 1) {
        sum += pool[i]->cents;
    }
    used = (size_t)snprintf(out, cap, "LIST %d %lld", kept, sum);
    for (i = 0; i < kept; i += 1) {
        append_line(out, cap, &used, "\n%s %s %s %lld", pool[i]->id,
                    pool[i]->kind, pool[i]->cat, pool[i]->cents);
    }
    free(pool);
}
