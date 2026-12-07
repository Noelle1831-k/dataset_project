#include "app.h"

long long trunc_div(long long num, long long den) {
    long long magnitude = num < 0 ? -num : num;
    long long quo = magnitude / den;
    return num < 0 ? -quo : quo;
}

int collect_ints(const Dataset *ds, long long *values, int *nulls) {
    int count = 0;
    int empty = 0;
    for (int ridx = 0; ridx < ds->nrows; ridx += 1) {
        for (int cidx = 0; cidx < ds->ncols; cidx += 1) {
            const char *raw = ds->rows[ridx].cells[cidx];
            if (strcmp(raw, "NULL") == 0) {
                empty += 1;
            } else if (strcmp(ds->cols[cidx].type, "int") == 0) {
                values[count] = strtoll(raw, NULL, 10);
                count += 1;
            }
        }
    }
    *nulls = empty;
    return count;
}

long long median_of(long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    for (int pos = 1; pos < count; pos += 1) {
        long long key = values[pos];
        int scan = pos - 1;
        while (scan >= 0 && values[scan] > key) {
            values[scan + 1] = values[scan];
            scan -= 1;
        }
        values[scan + 1] = key;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return trunc_div(values[mid - 1] + values[mid], 2);
}

void cmd_stat(Store *st, char **argv, int argc, char *out) {
    long long values[MAX_ROWS * MAX_COLS];
    if (argc != 1) {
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
    int nulls = 0;
    int count = collect_ints(ds, values, &nulls);
    long long total = 0;
    long long smallest = 0;
    long long largest = 0;
    long long mean = 0;
    long long median = 0;
    if (count > 0) {
        smallest = values[0];
        largest = values[0];
        for (int idx = 0; idx < count; idx += 1) {
            total += values[idx];
            if (values[idx] < smallest) {
                smallest = values[idx];
            }
            if (values[idx] > largest) {
                largest = values[idx];
            }
        }
        mean = trunc_div(total, (long long)count);
        median = median_of(values, count);
    }
    int cells = ds->nrows * ds->ncols;
    snprintf(out, OUT_CAP, "OK STAT %s %d %d %d %d %d %lld %lld %lld %lld %lld", name,
             ds->nrows, ds->ncols, cells, nulls, count, total, mean, median, smallest, largest);
}
