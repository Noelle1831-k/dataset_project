#include "app.h"

void sort_times(long long *values, int count) {
    for (int index = 1; index < count; index += 1) {
        long long value = values[index];
        int slot = index - 1;
        while (slot >= 0 && values[slot] > value) {
            values[slot + 1] = values[slot];
            slot -= 1;
        }
        values[slot + 1] = value;
    }
}

long long median_ms(const long long *ordered, int count) {
    if (count == 0) {
        return -1;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

void format_dash(long long value, char *out, int cap) {
    if (value < 0) {
        snprintf(out, (size_t)cap, "-");
        return;
    }
    snprintf(out, (size_t)cap, "%lld", value);
}

void cmd_stats(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply) {
    (void)stack;
    reply->count = 0;
    if (tokens->count != 1) {
        reply_line(reply, "ERR ARGS");
        return;
    }
    long long lengths[MAX_LAPS];
    int count = store->lap_count;
    for (int i = 0; i < count; i += 1) {
        lengths[i] = store->laps[i].ms;
    }
    sort_times(lengths, count);
    long long mean = -1;
    if (count > 0) {
        long long total = 0;
        for (int i = 0; i < count; i += 1) {
            total += lengths[i];
        }
        mean = total / (long long)count;
    }
    long long best = count > 0 ? lengths[0] : -1;
    long long worst = count > 0 ? lengths[count - 1] : -1;
    char mean_text[32];
    char median_text[32];
    char best_text[32];
    char worst_text[32];
    format_dash(mean, mean_text, sizeof(mean_text));
    format_dash(median_ms(lengths, count), median_text, sizeof(median_text));
    format_dash(best, best_text, sizeof(best_text));
    format_dash(worst, worst_text, sizeof(worst_text));
    reply_format(reply, "STATS cars=%d tracks=%d laps=%d mean=%s median=%s best=%s worst=%s",
                 store->car_count, store->track_count, count, mean_text, median_text,
                 best_text, worst_text);
}
