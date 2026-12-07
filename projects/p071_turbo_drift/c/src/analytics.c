#include "app.h"

void cmd_stats(char tokens[][TOKEN_LEN], int count, Store *store) {
    (void)tokens;
    if (!store->ready) {
        printf("ERR NO_INIT\n");
        return;
    }
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int values[MAX_EVENTS];
    int total = 0;
    for (int i = 0; i < store->event_count; ++i) {
        values[i] = store->events[i].gain;
        total += values[i];
    }
    int events = store->event_count;
    int best = 0;
    int mean = 0;
    int median = 0;
    if (events > 0) {
        best = values[0];
        for (int i = 1; i < events; ++i) {
            if (values[i] > best) {
                best = values[i];
            }
        }
        mean = total / events;
        for (int i = 1; i < events; ++i) {
            int key = values[i];
            int pos = i;
            while (pos > 0 && values[pos - 1] > key) {
                values[pos] = values[pos - 1];
                pos -= 1;
            }
            values[pos] = key;
        }
        if (events % 2 == 1) {
            median = values[events / 2];
        } else {
            median = (values[events / 2 - 1] + values[events / 2]) / 2;
        }
    }
    const char *active = store->active[0] == '\0' ? "-" : store->active;
    printf("STATS events=%d total=%d best=%d mean=%d median=%d pos=%d track=%d tire=%d active=%s\n",
           events, total, best, mean, median, store->pos, store->track, store->tire, active);
    char lines[3][TEXT_LEN];
    int tops = top_lines(store, lines);
    for (int i = 0; i < tops; ++i) {
        printf("%s\n", lines[i]);
    }
}
