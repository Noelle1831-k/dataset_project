#include "app.h"

int cmd_stats(Store *store, char *out, int cap, Error *err) {
    int count = store->count;
    int total_min = 0;
    int completions = 0;
    int skips = 0;
    int best_streak = 0;
    char best_id[17];
    snprintf(best_id, sizeof(best_id), "%s", "-");
    if (count == 0) {
        snprintf(out, (size_t)cap, "STATS 0 0 0 0 0 0 -");
        return 1;
    }
    int best = -1;
    for (int i = 0; i < count; i += 1) {
        const Routine *item = &store->items[i];
        total_min += item->duration;
        completions += item->ok;
        skips += item->skip;
        if (item->streak > best) {
            best = item->streak;
            snprintf(best_id, sizeof(best_id), "%s", item->rid);
        } else if (item->streak == best && strcmp(item->rid, best_id) < 0) {
            snprintf(best_id, sizeof(best_id), "%s", item->rid);
        }
    }
    best_streak = best;
    int mean = total_min / count;
    snprintf(out, (size_t)cap, "STATS %d %d %d %d %d %d %s",
             count, total_min, mean, completions, skips, best_streak, best_id);
    (void)err;
    return 1;
}
