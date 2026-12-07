#include "app.h"

static int cmp_top(const void *pa, const void *pb) {
    const Item *a = *(Item *const *)pa;
    const Item *b = *(Item *const *)pb;
    if (a->risk != b->risk) {
        return b->risk - a->risk;
    }
    if (a->obs != b->obs) {
        return b->obs - a->obs;
    }
    return strcmp(a->id, b->id);
}

void do_top(Store *store, char **args, int argc, OutBuf *out) {
    char line[OUT_CAP];
    Item *rows[OUT_MAX];
    int limit = 0;
    if (argc < 1 || argc > 2) {
        out_push(out, "ERR ARGS");
        return;
    }
    if (!parse_bounded(args[0], 1, 100, &limit)) {
        out_push(out, "ERR BAD_K");
        return;
    }
    const char *kind = "";
    bool has_kind = false;
    if (argc == 2) {
        if (!valid_kind(args[1])) {
            out_push(out, "ERR BAD_KIND");
            return;
        }
        kind = args[1];
        has_kind = true;
    }
    int n = store_active(store, rows, OUT_MAX);
    if (has_kind) {
        int kept = 0;
        for (int i = 0; i < n; i += 1) {
            if (strcmp(rows[i]->kind, kind) == 0) {
                rows[kept] = rows[i];
                kept += 1;
            }
        }
        n = kept;
    }
    qsort(rows, (size_t)n, sizeof(Item *), cmp_top);
    if (n > limit) {
        n = limit;
    }
    snprintf(line, OUT_CAP, "OK TOP %d", n);
    out_push(out, line);
    for (int i = 0; i < n; i += 1) {
        snprintf(line, OUT_CAP, "%d %s %s %d %d", i + 1, rows[i]->id,
                 rows[i]->kind, rows[i]->risk, rows[i]->obs);
        out_push(out, line);
    }
}
