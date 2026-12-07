#include "app.h"

static int cmp_name(const void *left, const void *right) {
    const char *a = (const char *)left;
    const char *b = (const char *)right;
    return strcmp(a, b);
}

static int cmp_long(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int gather(const Store *store, const char *project, Record *out) {
    int ids[MAX_RECORDS];
    int total = 0;
    int found = 0;
    int i = 0;
    Record *rec = NULL;
    total = store_ids(store, ids);
    for (i = 0; i < total; i += 1) {
        rec = store_get((Store *)store, ids[i]);
        if (strcmp(project, "*") != 0 && strcmp(rec->project, project) != 0) {
            continue;
        }
        out[found] = *rec;
        found += 1;
    }
    return found;
}

long long median_weight(const long long *weights, int n) {
    int middle = 0;
    if (n <= 0) {
        return 0;
    }
    middle = n / 2;
    if (n % 2 == 1) {
        return weights[middle];
    }
    return (weights[middle - 1] + weights[middle]) / 2;
}

void cmd_stats(Store *store, char **tokens, int ntokens) {
    static Record pool[MAX_RECORDS];
    static long long weights[MAX_RECORDS];
    int total = 0;
    int i = 0;
    int j = 0;
    int nnames = 0;
    long long opened = 0;
    long long resolved = 0;
    long long sumw = 0;
    long long maxw = 0;
    long long tagged = 0;
    long long meanw = 0;
    long long medianw = 0;
    char names[MAX_RECORDS][MAX_SLUG];
    const Record *top = NULL;
    if (ntokens != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(tokens[1], "*") != 0 && !valid_slug(tokens[1], 32)) {
        printf("ERR PROJ\n");
        return;
    }
    total = gather(store, tokens[1], pool);
    for (i = 0; i < total; i += 1) {
        const Record *rec = &pool[i];
        long long weight = severity_weight(rec->sev);
        sumw += weight;
        if (weight > maxw) {
            maxw = weight;
        }
        if (rec->ntags > 0) {
            tagged += 1;
        }
        weights[i] = weight;
        if (strcmp(rec->status, "open") == 0) {
            opened += 1;
        } else {
            resolved += 1;
        }
    }
    if (total > 0) {
        meanw = sumw / total;
    }
    qsort(weights, (size_t)total, sizeof(long long), cmp_long);
    medianw = median_weight(weights, total);
    printf("STATS %d %lld %lld %lld %lld %lld %lld %lld\n", total, opened, resolved, sumw, meanw,
           medianw, maxw, tagged);
    top = best_record(pool, total);
    if (top == NULL) {
        printf("TOP -1 0\n");
    } else {
        printf("TOP %d %d\n", top->id, record_score(top));
    }
    for (i = 0; i < total; i += 1) {
        int seen = 0;
        for (j = 0; j < nnames; j += 1) {
            if (strcmp(names[j], pool[i].project) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            snprintf(names[nnames], MAX_SLUG, "%s", pool[i].project);
            nnames += 1;
        }
    }
    qsort(names, (size_t)nnames, sizeof(names[0]), cmp_name);
    for (i = 0; i < nnames; i += 1) {
        long long count = 0;
        long long open_count = 0;
        for (j = 0; j < total; j += 1) {
            if (strcmp(pool[j].project, names[i]) != 0) {
                continue;
            }
            count += 1;
            if (strcmp(pool[j].status, "open") == 0) {
                open_count += 1;
            }
        }
        printf("P %s %lld %lld\n", names[i], count, open_count);
    }
}
