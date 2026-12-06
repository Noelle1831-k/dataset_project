#include "app.h"

void qry_terr_line(const Terr *item, char *out, int cap) {
    const char *who = item->rep[0] == '\0' ? "-" : item->rep;
    snprintf(out, (size_t)cap, "TERR %s %lld %lld %s %s %s",
             item->tid, item->quota, item->sales, item->region, who, item->name);
}

static void qry_sort_indices(Store *st, int *idx, int n) {
    int i;
    int j;
    int hold;
    for (i = 1; i < n; i += 1) {
        hold = idx[i];
        j = i - 1;
        while (j >= 0 && strcmp(st->terrs[idx[j]].tid, st->terrs[hold].tid) > 0) {
            idx[j + 1] = idx[j];
            j -= 1;
        }
        idx[j + 1] = hold;
    }
}

static void qry_print_sorted(Store *st, const char *region) {
    int i;
    int n = st->terr_count;
    int *idx;
    char line[640];
    if (n == 0) {
        return;
    }
    idx = (int *)malloc(sizeof(int) * (size_t)n);
    if (idx == NULL) {
        return;
    }
    for (i = 0; i < n; i += 1) {
        idx[i] = i;
    }
    qry_sort_indices(st, idx, n);
    for (i = 0; i < n; i += 1) {
        Terr *item = &st->terrs[idx[i]];
        if (region != NULL && strcmp(item->region, region) != 0) {
            continue;
        }
        qry_terr_line(item, line, 640);
        printf("%s\n", line);
    }
    free(idx);
}

void qry_all(Store *st) {
    if (st->terr_count == 0) {
        printf("OK EMPTY\n");
        return;
    }
    qry_print_sorted(st, NULL);
}

void qry_one(Store *st, const char *tid) {
    Terr *item = store_find_terr(st, tid);
    char line[640];
    if (item == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    qry_terr_line(item, line, 640);
    printf("%s\n", line);
}

void qry_region(Store *st, const char *region) {
    int i;
    long long count = 0;
    long long sales = 0;
    long long quota = 0;
    for (i = 0; i < st->terr_count; i += 1) {
        if (strcmp(st->terrs[i].region, region) != 0) {
            continue;
        }
        count += 1;
        sales += st->terrs[i].sales;
        quota += st->terrs[i].quota;
    }
    if (count == 0) {
        printf("OK EMPTY\n");
        return;
    }
    printf("REGION %s %lld %lld %lld\n", region, count, sales, quota);
    qry_print_sorted(st, region);
}

void qry_rep(Store *st, const char *rid) {
    int i;
    Rep *rep = store_find_rep(st, rid);
    long long held = 0;
    long long total = 0;
    char line[640];
    if (rep == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    for (i = 0; i < st->terr_count; i += 1) {
        if (strcmp(st->terrs[i].rep, rid) == 0) {
            held += 1;
            total += st->terrs[i].sales;
        }
    }
    printf("REP %s %d %lld %lld %s\n", rep->rid, rep->active, held, total, rep->name);
    for (i = 0; i < st->terr_count; i += 1) {
        if (strcmp(st->terrs[i].rep, rid) == 0) {
            qry_terr_line(&st->terrs[i], line, 640);
            printf("%s\n", line);
        }
    }
}

void qry_cmd(Store *st, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = prs_split_fields(rest, 2, fields, MAX_FIELDS, tail, MAX_TAIL_LEN);
    if (count < 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(fields[0], "ALL") == 0) {
        if (count != 1 || tail[0] != '\0') {
            printf("ERR ARGS\n");
            return;
        }
        qry_all(st);
        return;
    }
    if (strcmp(fields[0], "REP") == 0) {
        if (count != 2 || tail[0] != '\0') {
            printf("ERR ARGS\n");
            return;
        }
        qry_rep(st, fields[1]);
        return;
    }
    if (strcmp(fields[0], "REGION") == 0) {
        if (count != 2 || tail[0] != '\0') {
            printf("ERR ARGS\n");
            return;
        }
        if (!prs_valid_region(fields[1])) {
            printf("ERR ARGS\n");
            return;
        }
        qry_region(st, fields[1]);
        return;
    }
    if (count != 1 || tail[0] != '\0') {
        printf("ERR ARGS\n");
        return;
    }
    qry_one(st, fields[0]);
}
