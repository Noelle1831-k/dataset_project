#include "app.h"

void cmd_ds(Store *st, char **argv, int argc, char *out) {
    if (argc != 2) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *name = argv[0];
    const char *fmt = argv[1];
    if (!valid_name(name)) {
        strcpy(out, "ERR BAD_NAME");
        return;
    }
    if (!valid_format(fmt)) {
        strcpy(out, "ERR BAD_FORMAT");
        return;
    }
    if (find_ds(st, name) != NULL) {
        strcpy(out, "ERR EXISTS");
        return;
    }
    if (st->nds >= MAX_DS) {
        strcpy(out, "ERR LIMIT");
        return;
    }
    history_push(st);
    create_ds(st, name, fmt);
    snprintf(out, OUT_CAP, "OK DS %s %s", name, fmt);
}

void cmd_col(Store *st, char **argv, int argc, char *out) {
    if (argc != 3) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *name = argv[0];
    const char *cname = argv[1];
    const char *ctype = argv[2];
    if (!valid_name(name) || !valid_name(cname)) {
        strcpy(out, "ERR BAD_NAME");
        return;
    }
    if (!valid_type(ctype)) {
        strcpy(out, "ERR BAD_TYPE");
        return;
    }
    Dataset *ds = find_ds(st, name);
    if (ds == NULL) {
        strcpy(out, "ERR NO_DS");
        return;
    }
    if (find_col(ds, cname) >= 0) {
        strcpy(out, "ERR DUP_COL");
        return;
    }
    if (ds->ncols >= MAX_COLS) {
        strcpy(out, "ERR LIMIT");
        return;
    }
    history_push(st);
    add_col(ds, cname, ctype);
    snprintf(out, OUT_CAP, "OK COL %s %s %s %d", name, cname, ctype, ds->ncols);
}

void cmd_row(Store *st, char **argv, int argc, char *out) {
    if (argc < 1) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *name = argv[0];
    if (!valid_name(name)) {
        strcpy(out, "ERR BAD_NAME");
        return;
    }
    Dataset *ds = find_ds(st, name);
    if (ds == NULL) {
        strcpy(out, "ERR NO_DS");
        return;
    }
    if (ds->ncols == 0) {
        strcpy(out, "ERR EMPTY");
        return;
    }
    if (argc - 1 != ds->ncols) {
        strcpy(out, "ERR ARITY");
        return;
    }
    char cells[MAX_COLS][MAX_CELL];
    for (int idx = 0; idx < ds->ncols; idx += 1) {
        if (!coerce_cell(argv[idx + 1], ds->cols[idx].type, cells[idx])) {
            strcpy(out, "ERR BAD_VALUE");
            return;
        }
    }
    if (ds->nrows >= MAX_ROWS) {
        strcpy(out, "ERR LIMIT");
        return;
    }
    history_push(st);
    int ridx = add_row(ds, cells);
    snprintf(out, OUT_CAP, "OK ROW %s %d", name, ridx);
}

void cmd_set(Store *st, char **argv, int argc, char *out) {
    if (argc != 4) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *name = argv[0];
    const char *cname = argv[2];
    const char *raw = argv[3];
    if (!valid_name(name)) {
        strcpy(out, "ERR BAD_NAME");
        return;
    }
    int ridx = 0;
    if (!parse_index(argv[1], &ridx)) {
        strcpy(out, "ERR SYNTAX");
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
    if (ridx >= ds->nrows) {
        strcpy(out, "ERR NO_ROW");
        return;
    }
    char value[MAX_CELL];
    if (!coerce_cell(raw, ds->cols[cidx].type, value)) {
        strcpy(out, "ERR BAD_VALUE");
        return;
    }
    history_push(st);
    set_cell(ds, ridx, cidx, value);
    snprintf(out, OUT_CAP, "OK SET %s %d %s", name, ridx, cname);
}

void cmd_delrow(Store *st, char **argv, int argc, char *out) {
    if (argc != 2) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *name = argv[0];
    if (!valid_name(name)) {
        strcpy(out, "ERR BAD_NAME");
        return;
    }
    int ridx = 0;
    if (!parse_index(argv[1], &ridx)) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    Dataset *ds = find_ds(st, name);
    if (ds == NULL) {
        strcpy(out, "ERR NO_DS");
        return;
    }
    if (ridx >= ds->nrows) {
        strcpy(out, "ERR NO_ROW");
        return;
    }
    history_push(st);
    int left = delete_row(ds, ridx);
    snprintf(out, OUT_CAP, "OK DELROW %s %d %d", name, ridx, left);
}
