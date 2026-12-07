#include "app.h"

void cmd_query(char tokens[][TOKEN_LEN], int count, Store *store) {
    if (!store->ready) {
        printf("ERR NO_INIT\n");
        return;
    }
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_int(tokens[1], &low) || !parse_int(tokens[2], &high) || low < 0 || high < 0) {
        printf("ERR ARG\n");
        return;
    }
    if (low > high) {
        printf("ERR RANGE\n");
        return;
    }
    int found = 0;
    int total = 0;
    int peak = 0;
    for (int i = 0; i < store->event_count; ++i) {
        Event *event = &store->events[i];
        if (event->seq < low || event->seq > high) {
            continue;
        }
        printf("EVT seq=%d car=%s speed=%d angle=%d ticks=%d gain=%d end=%d\n",
               event->seq, event->car, event->speed, event->angle,
               event->ticks, event->gain, event->end);
        total += event->gain;
        if (event->gain > peak) {
            peak = event->gain;
        }
        found += 1;
    }
    printf("QUERY count=%d sum=%d max=%d\n", found, total, peak);
}
