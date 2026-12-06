#include "app.h"

static int cmp_ll(const void *pa, const void *pb) {
    long long a = *(const long long *)pa;
    long long b = *(const long long *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void ana_median(const long long *values, int n, long long *out) {
    long long *ordered;
    int mid;
    if (n <= 0) {
        *out = 0;
        return;
    }
    ordered = (long long *)malloc(sizeof(long long) * (size_t)n);
    if (ordered == NULL) {
        *out = 0;
        return;
    }
    memcpy(ordered, values, sizeof(long long) * (size_t)n);
    qsort(ordered, (size_t)n, sizeof(long long), cmp_ll);
    mid = n / 2;
    if (n % 2 == 1) {
        *out = ordered[mid];
    } else {
        *out = (ordered[mid - 1] + ordered[mid]) / 2;
    }
    free(ordered);
}

void ana_stats(Store *st, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = prs_split_fields(rest, 1, fields, MAX_FIELDS, tail, MAX_TAIL_LEN);
    const char *scope = "ALL";
    long long n = 0;
    long long assigned = 0;
    long long sales = 0;
    long long quota = 0;
    long long bps;
    long long mean;
    long long med = 0;
    long long *values;
    int i;
    const char *labels[7];
    long long parts[7];
    if (count > 1 || (count == 1 && tail[0] != '\0')) {
        printf("ERR ARGS\n");
        return;
    }
    if (count == 1) {
        scope = fields[0];
        if (!prs_valid_region(scope)) {
            printf("ERR ARGS\n");
            return;
        }
    }
    values = (long long *)malloc(sizeof(long long) * (size_t)(st->terr_count > 0 ? st->terr_count : 1));
    if (values == NULL) {
        printf("ERR DOMAIN\n");
        return;
    }
    for (i = 0; i < st->terr_count; i += 1) {
        if (count == 1 && strcmp(st->terrs[i].region, scope) != 0) {
            continue;
        }
        n += 1;
        if (st->terrs[i].rep[0] != '\0') {
            assigned += 1;
        }
        sales += st->terrs[i].sales;
        quota += st->terrs[i].quota;
        values[n - 1] = st->terrs[i].sales;
    }
    if (n == 0 && count == 1) {
        free(values);
        printf("ERR NOENT\n");
        return;
    }
    bps = quota > 0 ? (sales * 10000) / quota : 0;
    mean = n > 0 ? sales / n : 0;
    ana_median(values, (int)n, &med);
    free(values);
    labels[0] = "TERR";
    labels[1] = "ASSIGNED";
    labels[2] = "SALES";
    labels[3] = "QUOTA";
    labels[4] = "BPS";
    labels[5] = "MEAN";
    labels[6] = "MEDIAN";
    parts[0] = n;
    parts[1] = assigned;
    parts[2] = sales;
    parts[3] = quota;
    parts[4] = bps;
    parts[5] = mean;
    parts[6] = med;
    printf("STATS %s", scope);
    for (i = 0; i < 7; i += 1) {
        printf(" %s %lld", labels[i], parts[i]);
    }
    printf("\n");
}
