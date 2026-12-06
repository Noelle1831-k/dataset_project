#include "app.h"

long long trunc_div(long long total, long long count) {
    long long magnitude = 0;
    if (count == 0) {
        return 0;
    }
    magnitude = (total < 0 ? -total : total) / count;
    return total < 0 ? -magnitude : magnitude;
}

void column_stats(const Table *table, int idx, long long out[5]) {
    long long count = 0;
    long long total = 0;
    long long low = 0;
    long long high = 0;
    for (int i = 0; i < table->nrows; i += 1) {
        long long value = table->rows[i].vals[idx];
        if (count == 0) {
            low = value;
            high = value;
        } else if (value < low) {
            low = value;
        } else if (value > high) {
            high = value;
        }
        count += 1;
        total += value;
    }
    out[0] = count;
    out[1] = total;
    out[2] = low;
    out[3] = high;
    out[4] = trunc_div(total, count);
}

long long select_agg(const Table *table, long long key, int gidx, int vidx, const char *agg) {
    long long count = 0;
    long long total = 0;
    long long low = 0;
    long long high = 0;
    for (int i = 0; i < table->nrows; i += 1) {
        if (table->rows[i].vals[gidx] != key) {
            continue;
        }
        long long value = table->rows[i].vals[vidx];
        if (count == 0) {
            low = value;
            high = value;
        } else if (value < low) {
            low = value;
        } else if (value > high) {
            high = value;
        }
        count += 1;
        total += value;
    }
    if (strcmp(agg, "sum") == 0) {
        return total;
    }
    if (strcmp(agg, "avg") == 0) {
        return trunc_div(total, count);
    }
    if (strcmp(agg, "min") == 0) {
        return low;
    }
    if (strcmp(agg, "max") == 0) {
        return high;
    }
    return count;
}

int group_rows(const Table *table, int gidx, int vidx, const char *agg, long long *keys, long long *values) {
    int nkeys = 0;
    for (int i = 0; i < table->nrows; i += 1) {
        long long key = table->rows[i].vals[gidx];
        int seen = 0;
        for (int j = 0; j < nkeys; j += 1) {
            if (keys[j] == key) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            keys[nkeys] = key;
            nkeys += 1;
        }
    }
    for (int i = 1; i < nkeys; i += 1) {
        long long current = keys[i];
        int j = i - 1;
        while (j >= 0 && keys[j] > current) {
            keys[j + 1] = keys[j];
            j -= 1;
        }
        keys[j + 1] = current;
    }
    for (int i = 0; i < nkeys; i += 1) {
        values[i] = select_agg(table, keys[i], gidx, vidx, agg);
    }
    return nkeys;
}

void handle_stats(Store *store, History *hist, char *args[], int nargs) {
    (void)hist;
    if (nargs != 2) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store_find(store, args[0]);
    if (table == NULL) {
        fail(ERR_NO_TABLE);
        return;
    }
    int idx = table_col_index(table, args[1]);
    if (idx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    long long stats[5];
    column_stats(table, idx, stats);
    printf("STATS %lld %lld %lld %lld %lld\n", stats[0], stats[1], stats[2], stats[3], stats[4]);
}

void handle_group(Store *store, History *hist, char *args[], int nargs) {
    (void)hist;
    if (nargs != 4) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store_find(store, args[0]);
    if (table == NULL) {
        fail(ERR_NO_TABLE);
        return;
    }
    int gidx = table_col_index(table, args[1]);
    if (gidx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    int vidx = table_col_index(table, args[2]);
    if (vidx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    const char *agg = args[3];
    if (strcmp(agg, "sum") != 0 && strcmp(agg, "avg") != 0 && strcmp(agg, "min") != 0 &&
        strcmp(agg, "max") != 0 && strcmp(agg, "count") != 0) {
        fail(ERR_BAD_AGG);
        return;
    }
    long long keys[MAX_TABLES * 4];
    long long values[MAX_TABLES * 4];
    if (table->nrows > (int)(sizeof(keys) / sizeof(keys[0]))) {
        fail(ERR_TOO_MANY);
        return;
    }
    int nkeys = group_rows(table, gidx, vidx, agg, keys, values);
    for (int i = 0; i < nkeys; i += 1) {
        printf("GROUP %lld %lld\n", keys[i], values[i]);
    }
    printf("END %d\n", nkeys);
}
