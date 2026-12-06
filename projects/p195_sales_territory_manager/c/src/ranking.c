#include "app.h"

long long rank_attainment(const Terr *item) {
    if (item->quota > 0) {
        return (item->sales * 10000) / item->quota;
    }
    if (item->sales > 0) {
        return 10000;
    }
    return 0;
}

static int rank_zero_flag(const Terr *item) {
    return item->quota == 0 ? 1 : 0;
}

static int rank_cmp(const void *pa, const void *pb) {
    const Terr *a = (const Terr *)pa;
    const Terr *b = (const Terr *)pb;
    long long ba = rank_attainment(a);
    long long bb = rank_attainment(b);
    int za;
    int zb;
    if (ba != bb) {
        return ba > bb ? -1 : 1;
    }
    za = rank_zero_flag(a);
    zb = rank_zero_flag(b);
    if (za != zb) {
        return za < zb ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

void rank_cmd(Store *st, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = prs_split_fields(rest, 1, fields, MAX_FIELDS, tail, MAX_TAIL_LEN);
    long long limit = 0;
    int take;
    int i;
    Terr *copy;
    if (count != 1 || tail[0] != '\0') {
        printf("ERR ARGS\n");
        return;
    }
    if (!prs_parse_non_negative(fields[0], &limit)) {
        printf("ERR ARGS\n");
        return;
    }
    if (limit < 1) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (st->terr_count == 0) {
        printf("OK EMPTY\n");
        return;
    }
    copy = (Terr *)malloc(sizeof(Terr) * (size_t)st->terr_count);
    if (copy == NULL) {
        printf("ERR DOMAIN\n");
        return;
    }
    memcpy(copy, st->terrs, sizeof(Terr) * (size_t)st->terr_count);
    qsort(copy, (size_t)st->terr_count, sizeof(Terr), rank_cmp);
    take = st->terr_count;
    if (limit < (long long)take) {
        take = (int)limit;
    }
    for (i = 0; i < take; i += 1) {
        printf("RANK %d %s %lld %lld %lld\n", i + 1, copy[i].tid,
               rank_attainment(&copy[i]), copy[i].sales, copy[i].quota);
    }
    free(copy);
}
