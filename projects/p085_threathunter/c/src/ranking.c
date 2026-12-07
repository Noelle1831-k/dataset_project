#include "app.h"

int risk_of(const Event *event) {
    int weight = category_weight(event->cat);
    return event->score * (100 + weight);
}

static int compare_rank(const void *left, const void *right) {
    const Event *a = (const Event *)left;
    const Event *b = (const Event *)right;
    int ra = risk_of(a);
    int rb = risk_of(b);
    if (ra != rb) {
        return (ra > rb) ? -1 : 1;
    }
    if (a->score != b->score) {
        return (a->score > b->score) ? -1 : 1;
    }
    int host_order = strcmp(a->host, b->host);
    if (host_order != 0) {
        return host_order;
    }
    if (a->eid < b->eid) {
        return -1;
    }
    if (a->eid > b->eid) {
        return 1;
    }
    return 0;
}

void cmd_rank(Store *store, const TokenList *args) {
    if (args->count != 2) {
        printf("ERR E_CMD\n");
        return;
    }
    int k = 0;
    if (!parse_integer(args->items[0], 1, K_MAX, &k)) {
        printf("ERR E_RANGE\n");
        return;
    }
    const char *cat = args->items[1];
    if (strcmp(cat, "ALL") != 0 && !valid_category(cat)) {
        printf("ERR E_CAT\n");
        return;
    }
    static Event rows[MAX_EVENTS];
    int count = scan_events(store, cat, SCORE_MIN, SCORE_MAX, rows);
    if (count == 0) {
        printf("OK 0\n");
        return;
    }
    qsort(rows, (size_t)count, sizeof(Event), compare_rank);
    int shown = k;
    if (shown > count) {
        shown = count;
    }
    printf("OK %d\n", shown);
    int pos = 0;
    while (pos < shown) {
        printf("%d %d %d %d %s\n", pos + 1, rows[pos].eid, risk_of(&rows[pos]),
               rows[pos].score, rows[pos].host);
        pos += 1;
    }
}
