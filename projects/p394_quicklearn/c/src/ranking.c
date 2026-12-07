#include "app.h"

int rank_compare(const void *a, const void *b) {
    const Card *ca = (const Card *)a;
    const Card *cb = (const Card *)b;
    if (ca->score != cb->score) {
        return cb->score - ca->score;
    }
    if (ca->minutes != cb->minutes) {
        return ca->minutes - cb->minutes;
    }
    return strcmp(ca->cid, cb->cid);
}

int density_compare(const void *a, const void *b) {
    const Card *ca = (const Card *)a;
    const Card *cb = (const Card *)b;
    int da = card_density(ca);
    int db = card_density(cb);
    if (da != db) {
        return db - da;
    }
    if (ca->score != cb->score) {
        return cb->score - ca->score;
    }
    if (ca->minutes != cb->minutes) {
        return ca->minutes - cb->minutes;
    }
    return strcmp(ca->cid, cb->cid);
}

void cmd_top(Store *store, char *tokens[], int count) {
    if (count < 3 || count > 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    int k = 0;
    if (!parse_range(tokens[1], 1, K_LIMIT, &k)) {
        printf("ERR ARG\n");
        return;
    }
    char catbuf[ID_MAX + 1];
    const char *category = tokens[2];
    if (strcmp(tokens[2], "*") != 0) {
        if (!parse_category(tokens[2], catbuf)) {
            printf("ERR ARG\n");
            return;
        }
        category = catbuf;
    }
    int min_score = 0;
    if (count == 4) {
        if (!parse_range(tokens[3], 0, 100, &min_score)) {
            printf("ERR ARG\n");
            return;
        }
    }
    Card *buf = (Card *)malloc(sizeof(Card) * (size_t)MAX_CARDS);
    if (buf == NULL) {
        printf("ERR CAP\n");
        return;
    }
    int picked = query_select(store, category, min_score, buf, MAX_CARDS);
    qsort(buf, (size_t)picked, sizeof(Card), rank_compare);
    if (k > picked) {
        k = picked;
    }
    printf("TOP %d\n", k);
    int i = 0;
    while (i < k) {
        printf("CARD %d %s %d %d %s\n", i + 1, buf[i].cid, buf[i].score,
               buf[i].minutes, buf[i].category);
        i += 1;
    }
    free(buf);
}

void cmd_plan(Store *store, char *tokens[], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int budget = 0;
    if (!parse_range(tokens[1], 1, 100000, &budget)) {
        printf("ERR ARG\n");
        return;
    }
    Card *buf = (Card *)malloc(sizeof(Card) * (size_t)MAX_CARDS);
    if (buf == NULL) {
        printf("ERR CAP\n");
        return;
    }
    int picked = query_select(store, "*", 0, buf, MAX_CARDS);
    qsort(buf, (size_t)picked, sizeof(Card), density_compare);
    int used = 0;
    int total = 0;
    int take = 0;
    int i = 0;
    while (i < picked) {
        if (buf[i].minutes > budget - used) {
            i += 1;
            continue;
        }
        used += buf[i].minutes;
        total += buf[i].score;
        take += 1;
        i += 1;
    }
    printf("PLAN %d %d %d\n", used, total, take);
    int printed = 0;
    int used2 = 0;
    i = 0;
    while (i < picked && printed < take) {
        if (buf[i].minutes > budget - used2) {
            i += 1;
            continue;
        }
        used2 += buf[i].minutes;
        printf("PICK %s %d %d\n", buf[i].cid, buf[i].minutes, buf[i].score);
        printed += 1;
        i += 1;
    }
    free(buf);
}
