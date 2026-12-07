#include "app.h"

static int cmp_list(const void *pa, const void *pb) {
    const Item *a = *(Item *const *)pa;
    const Item *b = *(Item *const *)pb;
    if (a->risk != b->risk) {
        return b->risk - a->risk;
    }
    return strcmp(a->id, b->id);
}

static void to_upper_field(char *dst, const char *src, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

void do_list(Store *store, char **args, int argc, OutBuf *out) {
    char status[STATUS_CAP];
    char lower[STATUS_CAP];
    char line[OUT_CAP];
    Item *rows[OUT_MAX];
    if (argc < 1 || argc > 2) {
        out_push(out, "ERR ARGS");
        return;
    }
    to_upper_field(status, args[0], STATUS_CAP);
    if (strcmp(status, "OPEN") != 0 && strcmp(status, "QUARANTINED") != 0 &&
        strcmp(status, "REMOVED") != 0 && strcmp(status, "ALL") != 0) {
        out_push(out, "ERR BAD_STATUS");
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
    for (int i = 0; status[i] != '\0'; i += 1) {
        lower[i] = (char)(status[i] - 'A' + 'a');
    }
    lower[strlen(status)] = '\0';
    int n = store_collect(store, strcmp(status, "ALL") == 0 ? "ALL" : lower,
                          rows, OUT_MAX);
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
    qsort(rows, (size_t)n, sizeof(Item *), cmp_list);
    snprintf(line, OUT_CAP, "OK LIST %d", n);
    out_push(out, line);
    for (int i = 0; i < n; i += 1) {
        snprintf(line, OUT_CAP, "%s %s %d %d %s %s", rows[i]->id,
                 rows[i]->kind, rows[i]->risk, rows[i]->obs, rows[i]->status,
                 rows[i]->name);
        out_push(out, line);
    }
}
