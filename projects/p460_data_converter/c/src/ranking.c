#include "app.h"

int compare_cells(const char *raw_a, const char *raw_b, const char *ctype, bool desc) {
    bool null_a = strcmp(raw_a, "NULL") == 0;
    bool null_b = strcmp(raw_b, "NULL") == 0;
    if (null_a || null_b) {
        if (null_a && null_b) {
            return 0;
        }
        return null_a ? 1 : -1;
    }
    bool less = false;
    if (strcmp(ctype, "str") == 0) {
        int cmp = strcmp(raw_a, raw_b);
        if (cmp == 0) {
            return 0;
        }
        less = cmp < 0;
    } else {
        long long val_a = strtoll(raw_a, NULL, 10);
        long long val_b = strtoll(raw_b, NULL, 10);
        if (val_a == val_b) {
            return 0;
        }
        less = val_a < val_b;
    }
    if (desc) {
        less = !less;
    }
    return less ? -1 : 1;
}

int order_rows(const Dataset *ds, int cidx, bool desc, int *indices) {
    int count = ds->nrows;
    const char *ctype = ds->cols[cidx].type;
    for (int idx = 0; idx < count; idx += 1) {
        indices[idx] = idx;
    }
    for (int pos = 1; pos < count; pos += 1) {
        int key = indices[pos];
        int scan = pos - 1;
        while (scan >= 0) {
            int other = indices[scan];
            int res = compare_cells(ds->rows[key].cells[cidx], ds->rows[other].cells[cidx], ctype, desc);
            if (res == 0) {
                res = key - other;
            }
            if (res >= 0) {
                break;
            }
            indices[scan + 1] = other;
            scan -= 1;
        }
        indices[scan + 1] = key;
    }
    return count;
}

bool parse_order(const char *tok, bool *desc) {
    if (strcmp(tok, "asc") == 0) {
        *desc = false;
        return true;
    }
    if (strcmp(tok, "desc") == 0) {
        *desc = true;
        return true;
    }
    return false;
}

void join_indices(const int *indices, int count, char *out) {
    if (count == 0) {
        strcpy(out, "-");
        return;
    }
    size_t used = 0;
    out[0] = '\0';
    for (int pos = 0; pos < count; pos += 1) {
        char part[24];
        snprintf(part, sizeof(part), pos == 0 ? "%d" : ",%d", indices[pos]);
        size_t add = strlen(part);
        if (used + add >= OUT_CAP - 1) {
            break;
        }
        memcpy(out + used, part, add);
        used += add;
        out[used] = '\0';
    }
}

void cmd_sort(Store *st, char **argv, int argc, char *out) {
    static Row reordered[MAX_ROWS];
    static int indices[MAX_ROWS];
    if (argc != 3) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *name = argv[0];
    const char *cname = argv[1];
    const char *order = argv[2];
    if (!valid_name(name)) {
        strcpy(out, "ERR BAD_NAME");
        return;
    }
    Dataset *ds = find_ds(st, name);
    if (ds == NULL) {
        strcpy(out, "ERR NO_DS");
        return;
    }
    int cidx = find_col(ds, cname);
    if (cidx < 0) {
        strcpy(out, "ERR NO_COL");
        return;
    }
    bool desc = false;
    if (!parse_order(order, &desc)) {
        strcpy(out, "ERR BAD_ARG");
        return;
    }
    int count = order_rows(ds, cidx, desc, indices);
    history_push(st);
    for (int pos = 0; pos < count; pos += 1) {
        reordered[pos] = ds->rows[indices[pos]];
    }
    for (int pos = 0; pos < count; pos += 1) {
        ds->rows[pos] = reordered[pos];
    }
    char list[OUT_CAP];
    join_indices(indices, count, list);
    snprintf(out, OUT_CAP, "OK SORT %s %s %s %s", name, cname, order, list);
}

void cmd_top(Store *st, char **argv, int argc, char *out) {
    static int indices[MAX_ROWS];
    if (argc != 4) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *name = argv[0];
    const char *cname = argv[1];
    const char *ktok = argv[2];
    const char *order = argv[3];
    if (!valid_name(name)) {
        strcpy(out, "ERR BAD_NAME");
        return;
    }
    int limit = 0;
    if (!parse_index(ktok, &limit)) {
        strcpy(out, "ERR BAD_ARG");
        return;
    }
    Dataset *ds = find_ds(st, name);
    if (ds == NULL) {
        strcpy(out, "ERR NO_DS");
        return;
    }
    int cidx = find_col(ds, cname);
    if (cidx < 0) {
        strcpy(out, "ERR NO_COL");
        return;
    }
    bool desc = false;
    if (!parse_order(order, &desc)) {
        strcpy(out, "ERR BAD_ARG");
        return;
    }
    int count = order_rows(ds, cidx, desc, indices);
    int picked = limit < count ? limit : count;
    char list[OUT_CAP];
    join_indices(indices, picked, list);
    snprintf(out, OUT_CAP, "OK TOP %s %s %d %d %s", name, cname, limit, picked, list);
}
