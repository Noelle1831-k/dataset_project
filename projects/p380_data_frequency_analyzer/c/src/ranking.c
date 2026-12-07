#include "app.h"

void ranked_entries(const Dataset *ds, FreqRow **out_rows, int *out_n) {
    long long matched = 0;
    freq_table(ds, false, 0, false, 0, out_rows, out_n, &matched);
    int n = *out_n;
    FreqRow *rows = *out_rows;
    int i = 0;
    while (i < n - 1) {
        int best = i;
        int j = i + 1;
        while (j < n) {
            if (rows[j].count > rows[best].count) {
                best = j;
            } else if (rows[j].count == rows[best].count && rows[j].value < rows[best].value) {
                best = j;
            }
            j += 1;
        }
        if (best != i) {
            FreqRow swap = rows[i];
            rows[i] = rows[best];
            rows[best] = swap;
        }
        i += 1;
    }
}

void print_top(const Dataset *ds, const char *name, int count) {
    FreqRow *rows = NULL;
    int n = 0;
    ranked_entries(ds, &rows, &n);
    int returned = count;
    if (returned > n) {
        returned = n;
    }
    printf("TOP %s %d\n", name, returned);
    int rank = 1;
    while (rank <= returned) {
        printf("r %d v %lld c %d\n", rank, rows[rank - 1].value, rows[rank - 1].count);
        rank += 1;
    }
    free(rows);
}
