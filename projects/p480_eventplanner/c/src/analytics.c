#include "app.h"

static int int_cmp(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long median_price(const int *prices, int count) {
    int ordered[MAX_REQS];
    int i = 0;
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        ordered[i] = prices[i];
    }
    qsort(ordered, (size_t)count, sizeof(int), int_cmp);
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return ((long long)ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

void cmd_stats(Store *store, char *toks[], int count) {
    int eid = 0;
    int prices[MAX_REQS];
    int n = 0;
    int i = 0;
    int top_rating = 0;
    long long spent = 0;
    long long util = 0;
    long long mean = 0;
    Event *event = NULL;
    Plan plan;
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(toks[1], 1, 9999, &eid)) {
        printf("ERR ARG\n");
        return;
    }
    event = find_event(store, eid);
    if (event == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    plan = plan_event(store, event);
    for (i = 0; i < plan.assigned_count; i += 1) {
        const Vendor *vendor = plan.assigned_vendor[i];
        prices[n] = vendor->price;
        n += 1;
        if (vendor->rating > top_rating) {
            top_rating = vendor->rating;
        }
    }
    spent = (long long)event->budget - plan.remaining;
    util = spent * 10000LL / event->budget;
    mean = (n > 0) ? spent / n : 0;
    printf("STATS %d %d %d %d %d %lld %lld %lld %lld %lld %d\n",
           eid, event->guests, event->budget, event->req_count, n,
           spent, plan.remaining, util, mean, median_price(prices, n), top_rating);
}
