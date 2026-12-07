#include "app.h"

typedef struct {
    char *data;
    size_t cap;
    size_t len;
} Builder;

static void buf_reset(Builder *b, char *mem, size_t cap) {
    b->data = mem;
    b->cap = cap;
    b->len = 0;
    if (cap > 0) {
        b->data[0] = '\0';
    }
}

static void buf_add(Builder *b, const char *text) {
    size_t add = strlen(text);
    if (b->len + 1 >= b->cap) {
        return;
    }
    if (b->len + add >= b->cap) {
        add = b->cap - b->len - 1;
    }
    memcpy(b->data + b->len, text, add);
    b->len += add;
    b->data[b->len] = '\0';
}

uint32_t fnv1a(const char *text) {
    uint32_t digest = 2166136261u;
    const char *pos = text;
    while (*pos != '\0') {
        digest ^= (uint32_t)(unsigned char)(*pos);
        digest *= 16777619u;
        pos += 1;
    }
    return digest;
}

void cell_text(const Column *col, const char *raw, const char *fmt, char *out) {
    if (strcmp(raw, "NULL") == 0) {
        strcpy(out, strcmp(fmt, "json") == 0 ? "null" : "");
        return;
    }
    if (strcmp(col->type, "bool") == 0) {
        if (strcmp(fmt, "json") == 0 || strcmp(fmt, "xml") == 0) {
            strcpy(out, strcmp(raw, "1") == 0 ? "true" : "false");
        } else {
            strcpy(out, raw);
        }
        return;
    }
    if (strcmp(fmt, "json") == 0 && strcmp(col->type, "str") == 0) {
        snprintf(out, MAX_CELL + 2, "\"%s\"", raw);
        return;
    }
    strcpy(out, raw);
}

int select_cols(const Dataset *ds, const char *spec, int *indices) {
    if (strcmp(spec, "*") == 0) {
        for (int idx = 0; idx < ds->ncols; idx += 1) {
            indices[idx] = idx;
        }
        return ds->ncols;
    }
    int nsel = 0;
    const char *start = spec;
    while (true) {
        const char *comma = strchr(start, ',');
        size_t len = comma == NULL ? strlen(start) : (size_t)(comma - start);
        if (len >= MAX_TOKEN || nsel >= MAX_COLS) {
            return -1;
        }
        char part[MAX_TOKEN];
        memcpy(part, start, len);
        part[len] = '\0';
        int idx = find_col(ds, part);
        if (idx < 0) {
            return -1;
        }
        for (int seen = 0; seen < nsel; seen += 1) {
            if (indices[seen] == idx) {
                return -1;
            }
        }
        indices[nsel] = idx;
        nsel += 1;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    return nsel;
}

void render_payload(const Dataset *ds, const char *fmt, const int *indices, int nsel, char *out) {
    Builder builder;
    buf_reset(&builder, out, PAYLOAD_CAP);
    char cell[MAX_CELL + 2];
    if (strcmp(fmt, "csv") == 0 || strcmp(fmt, "tsv") == 0) {
        const char *sep = strcmp(fmt, "csv") == 0 ? "," : "\t";
        const char *rowsep = strcmp(fmt, "csv") == 0 ? ";" : "\n";
        for (int pos = 0; pos < nsel; pos += 1) {
            if (pos > 0) {
                buf_add(&builder, sep);
            }
            buf_add(&builder, ds->cols[indices[pos]].name);
        }
        for (int ridx = 0; ridx < ds->nrows; ridx += 1) {
            buf_add(&builder, rowsep);
            for (int pos = 0; pos < nsel; pos += 1) {
                if (pos > 0) {
                    buf_add(&builder, sep);
                }
                int cidx = indices[pos];
                cell_text(&ds->cols[cidx], get_cell(ds, ridx, cidx), fmt, cell);
                buf_add(&builder, cell);
            }
        }
        return;
    }
    if (strcmp(fmt, "json") == 0) {
        buf_add(&builder, "{\"columns\":[");
        for (int pos = 0; pos < nsel; pos += 1) {
            if (pos > 0) {
                buf_add(&builder, ",");
            }
            buf_add(&builder, "\"");
            buf_add(&builder, ds->cols[indices[pos]].name);
            buf_add(&builder, "\"");
        }
        buf_add(&builder, "],\"rows\":[");
        for (int ridx = 0; ridx < ds->nrows; ridx += 1) {
            if (ridx > 0) {
                buf_add(&builder, ",");
            }
            buf_add(&builder, "[");
            for (int pos = 0; pos < nsel; pos += 1) {
                if (pos > 0) {
                    buf_add(&builder, ",");
                }
                int cidx = indices[pos];
                cell_text(&ds->cols[cidx], get_cell(ds, ridx, cidx), fmt, cell);
                buf_add(&builder, cell);
            }
            buf_add(&builder, "]");
        }
        buf_add(&builder, "]}");
        return;
    }
    buf_add(&builder, "<data cols=\"");
    for (int pos = 0; pos < nsel; pos += 1) {
        if (pos > 0) {
            buf_add(&builder, ",");
        }
        buf_add(&builder, ds->cols[indices[pos]].name);
    }
    buf_add(&builder, "\">");
    for (int ridx = 0; ridx < ds->nrows; ridx += 1) {
        buf_add(&builder, "<row>");
        for (int pos = 0; pos < nsel; pos += 1) {
            int cidx = indices[pos];
            const char *name = ds->cols[cidx].name;
            buf_add(&builder, "<");
            buf_add(&builder, name);
            buf_add(&builder, ">");
            cell_text(&ds->cols[cidx], get_cell(ds, ridx, cidx), fmt, cell);
            buf_add(&builder, cell);
            buf_add(&builder, "</");
            buf_add(&builder, name);
            buf_add(&builder, ">");
        }
        buf_add(&builder, "</row>");
    }
    buf_add(&builder, "</data>");
}

void cmd_conv(Store *st, char **argv, int argc, char *out) {
    static char payload[PAYLOAD_CAP];
    if (argc != 3) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    const char *name = argv[0];
    const char *fmt = argv[1];
    const char *spec = argv[2];
    if (!valid_name(name)) {
        strcpy(out, "ERR BAD_NAME");
        return;
    }
    Dataset *ds = find_ds(st, name);
    if (ds == NULL) {
        strcpy(out, "ERR NO_DS");
        return;
    }
    if (!valid_format(fmt)) {
        strcpy(out, "ERR BAD_FORMAT");
        return;
    }
    int indices[MAX_COLS];
    int nsel = select_cols(ds, spec, indices);
    if (nsel < 0) {
        strcpy(out, "ERR BAD_ARG");
        return;
    }
    render_payload(ds, fmt, indices, nsel, payload);
    snprintf(out, OUT_CAP, "OK CONV %s %s %d %d %d %u", name, fmt, nsel, ds->nrows,
             (int)strlen(payload), (unsigned)fnv1a(payload));
}
