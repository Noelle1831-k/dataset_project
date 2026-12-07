#include "app.h"

static int compare_bytes(const void *left_pointer, const void *right_pointer) {
    const long long *left = (const long long *)left_pointer;
    const long long *right = (const long long *)right_pointer;
    if (*left < *right) {
        return -1;
    }
    if (*left > *right) {
        return 1;
    }
    return 0;
}

Stats collect_stats(const Engine *engine) {
    Stats stats;
    long long values[MAX_EVENTS];
    int index = 0;
    int value_count = 0;
    memset(&stats, 0, sizeof(Stats));
    stats.events = engine->event_count;
    stats.rules = engine->rule_count;
    stats.alerts = engine->alert_count;
    for (index = 0; index < engine->event_count; index += 1) {
        const Event *event = &engine->events[index];
        stats.bytes += event->bytes;
        values[value_count] = event->bytes;
        value_count += 1;
        if (event->deny) {
            stats.deny += 1;
        }
    }
    for (index = 0; index < engine->alert_count; index += 1) {
        if (!engine->alerts[index].acked) {
            stats.pending += 1;
        }
    }
    qsort(values, (size_t)value_count, sizeof(long long), compare_bytes);
    if (value_count == 0) {
        stats.avg = 0;
        stats.median = 0;
    } else {
        stats.avg = stats.bytes / stats.events;
        stats.median = values[(value_count - 1) / 2];
    }
    return stats;
}

void cmd_stats(Engine *engine, const Tokens *tokens) {
    Stats stats;
    if (tokens->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    stats = collect_stats(engine);
    printf("OK STATS events=%lld rules=%lld alerts=%lld pending=%lld bytes=%lld "
           "avg=%lld median=%lld deny=%lld\n",
           stats.events, stats.rules, stats.alerts, stats.pending, stats.bytes,
           stats.avg, stats.median, stats.deny);
}
