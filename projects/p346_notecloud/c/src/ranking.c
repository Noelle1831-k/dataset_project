#include "app.h"

int compare_notes(const void *pa, const void *pb) {
    Note *a = *(Note * const *)pa;
    Note *b = *(Note * const *)pb;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    int cmp = strcmp(a->title, b->title);
    if (cmp != 0) {
        return cmp;
    }
    return strcmp(a->id, b->id);
}

void sort_notes(Note **notes, int count) {
    qsort(notes, (size_t)count, sizeof(Note *), compare_notes);
}

int build_ranking(Note **notes, int count, int limit) {
    sort_notes(notes, count);
    if (limit < count) {
        return limit;
    }
    return count;
}

void cmd_top(Store *st, char **args, int argc, Out *out) {
    if (argc != 1) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int limit = 0;
    if (!parse_int(args[0], 1, 100, &limit)) {
        out_add(out, "ERR ARG");
        return;
    }
    Note *live[MAX_NOTES];
    int count = store_alive_notes(st, live, MAX_NOTES);
    int keep = build_ranking(live, count, limit);
    out_add(out, "TOP %d", keep);
    for (int i = 0; i < keep; i++) {
        out_add(out, "%s %d %s %s", live[i]->id, live[i]->score,
                live[i]->title, live[i]->nb_id);
    }
}
