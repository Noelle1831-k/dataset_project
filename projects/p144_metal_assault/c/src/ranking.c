#include "app.h"

static int cmp_soldiers(const void *pa, const void *pb) {
    const Soldier *a = (const Soldier *)pa;
    const Soldier *b = (const Soldier *)pb;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

static int cmp_contacts(const void *pa, const void *pb) {
    const Enemy *a = (const Enemy *)pa;
    const Enemy *b = (const Enemy *)pb;
    if (a->threat != b->threat) {
        return a->threat > b->threat ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

int rank_soldiers(const World *w, int k, Soldier *out) {
    int n = w->soldier_count;
    int i;
    for (i = 0; i < n; i += 1) {
        out[i] = w->soldiers[i];
    }
    qsort(out, (size_t)n, sizeof(Soldier), cmp_soldiers);
    int limit = k < n ? k : n;
    if (limit < 1) {
        return 0;
    }
    return limit;
}

int sort_contacts(Enemy *arr, int n) {
    if (n > 1) {
        qsort(arr, (size_t)n, sizeof(Enemy), cmp_contacts);
    }
    return n;
}

char *rank_report(const World *w, int k) {
    Soldier rows[MAX_SOLDIERS];
    int n = rank_soldiers(w, k, rows);
    char *out = make_msg("RANK n=%d", n);
    int i;
    for (i = 0; i < n; i += 1) {
        char *line = make_msg("\nPOS %d id=%d score=%d kills=%d",
                              i + 1, rows[i].id, rows[i].score, rows[i].kills);
        out = str_append(out, line);
        free(line);
    }
    return out;
}
