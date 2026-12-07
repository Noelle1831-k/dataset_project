#include "app.h"

void render_stats(const Store *store) {
    int total = store->count;
    int scheduled = 0;
    int used = 0;
    int sum_priority = 0;
    int counts[4] = {0, 0, 0, 0};
    int minutes[4] = {0, 0, 0, 0};
    for (int i = 0; i < store->count; i += 1) {
        const Task *task = &store->items[i];
        sum_priority += task->priority;
        int slot = category_index(task->category);
        if (slot >= 0) {
            counts[slot] += 1;
            minutes[slot] += task->duration;
        }
        if (task->start >= 0) {
            scheduled += 1;
            used += task->duration;
        }
    }
    int mean = 0;
    if (total > 0) {
        mean = (sum_priority * 100) / total;
    }
    int utilisation = (used * 10000) / DAY_MINUTES;
    printf("STATS %d\n", total);
    printf("SCHED %d\n", scheduled);
    printf("USED %d\n", used);
    printf("IDLE %d\n", DAY_MINUTES - used);
    printf("PRIO %d %d\n", sum_priority, mean);
    printf("UTIL %d\n", utilisation);
    for (int i = 0; i < 4; i += 1) {
        if (counts[i] > 0) {
            printf("CAT %s %d %d\n", category_name(i), counts[i], minutes[i]);
        }
    }
}
