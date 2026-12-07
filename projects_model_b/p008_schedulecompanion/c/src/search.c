#include "common.h"

int srch_decode_filter(const PairSet *args, FilterSpec *spec, char *error,
                       size_t cap) {
    memset(spec, 0, sizeof(FilterSpec));
    spec->pri_min = 1;
    spec->due_max = 365;
    for (int i = 0; i < args->count; ++i) {
        const char *key = args->items[i].key;
        const char *raw = args->items[i].value;
        if (strcmp(key, "pri_min") == 0) {
            Decoded value;
            if (!lex_parse_int(raw, 1, 5, key, &value)) {
                (void)snprintf(error, cap, "%s", value.error);
                return 0;
            }
            spec->has_pri_min = 1;
            spec->pri_min = value.value;
        } else if (strcmp(key, "due_max") == 0) {
            Decoded value;
            if (!lex_parse_int(raw, 0, 365, key, &value)) {
                (void)snprintf(error, cap, "%s", value.error);
                return 0;
            }
            spec->has_due_max = 1;
            spec->due_max = value.value;
        } else if (strcmp(key, "tag") == 0) {
            WordResult value;
            if (!lex_parse_word(raw, key, 12, &value)) {
                (void)snprintf(error, cap, "%s", value.error);
                return 0;
            }
            spec->has_tag = 1;
            (void)snprintf(spec->tag, sizeof(spec->tag), "%s", value.value);
        }
    }
    return 1;
}

int srch_matches(const Task *task, const FilterSpec *spec) {
    if (spec->has_pri_min && task->pri < spec->pri_min) {
        return 0;
    }
    if (spec->has_due_max && task->due > spec->due_max) {
        return 0;
    }
    if (spec->has_tag && strcmp(task->tag, spec->tag) != 0) {
        return 0;
    }
    return 1;
}

Task *srch_filter(const Task *tasks, int count, const FilterSpec *spec,
                  int *out_count) {
    *out_count = 0;
    if (count <= 0) {
        return NULL;
    }
    Task *hits = (Task *)malloc((size_t)count * sizeof(Task));
    if (hits == NULL) {
        return NULL;
    }
    for (int i = 0; i < count; ++i) {
        if (srch_matches(&tasks[i], spec)) {
            hits[*out_count] = tasks[i];
            *out_count += 1;
        }
    }
    srch_rank(hits, *out_count);
    return hits;
}

void srch_rank(Task *tasks, int count) {
    if (tasks != NULL && count > 1) {
        qsort(tasks, (size_t)count, sizeof(Task), dom_compare);
    }
}

int srch_top_k(const Task *tasks, int count, int k, Task *out) {
    if (k <= 0 || count <= 0) {
        return 0;
    }
    Task *ranked = (Task *)malloc((size_t)count * sizeof(Task));
    if (ranked == NULL) {
        return 0;
    }
    memcpy(ranked, tasks, (size_t)count * sizeof(Task));
    srch_rank(ranked, count);
    int take = count < k ? count : k;
    for (int i = 0; i < take; ++i) {
        out[i] = ranked[i];
    }
    free(ranked);
    return take;
}

void srch_render_filter(const Task *hits, int count, LineBuf *out) {
    char line[192];
    (void)snprintf(line, sizeof(line), "FILTER count=%d", count);
    lb_push(out, line);
    for (int i = 0; i < count; ++i) {
        (void)snprintf(line, sizeof(line),
                       "TASK %s pri=%" PRId64 " dur=%" PRId64 " due=%" PRId64
                       " tag=%s score=%" PRId64,
                       hits[i].tid, hits[i].pri, hits[i].dur, hits[i].due,
                       hits[i].tag, dom_score(&hits[i]));
        lb_push(out, line);
    }
    (void)snprintf(line, sizeof(line), "END count=%d", count);
    lb_push(out, line);
}
