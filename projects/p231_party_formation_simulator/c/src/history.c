#include "app.h"

void history_reset(History *history) {
    history->frameCount = 0;
}

void history_record(History *history, const Store *store) {
    while (history->frameCount >= HISTORY_MAX) {
        for (int i = 0; i + 1 < history->frameCount; i += 1) {
            memcpy(history->frames[i], history->frames[i + 1],
                   sizeof(Hero) * MAX_HEROES);
            history->frameCounts[i] = history->frameCounts[i + 1];
        }
        history->frameCount -= 1;
    }
    int slot = history->frameCount;
    for (int i = 0; i < store->count; i += 1) {
        history->frames[slot][i] = store->heroes[i];
    }
    history->frameCounts[slot] = store->count;
    history->frameCount += 1;
}

int history_undo(History *history, Store *store, int steps) {
    int restored = 0;
    while (restored < steps) {
        if (history->frameCount == 0) {
            break;
        }
        history->frameCount -= 1;
        int slot = history->frameCount;
        int n = history->frameCounts[slot];
        for (int i = 0; i < n; i += 1) {
            store->heroes[i] = history->frames[slot][i];
        }
        store->count = n;
        clear_formation(store);
        restored += 1;
    }
    return restored;
}

static bool parse_steps(const char *token, int *value) {
    size_t len = strlen(token);
    if (len == 0) {
        return false;
    }
    int parsed = 0;
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000) {
            return false;
        }
    }
    if (parsed < 1) {
        return false;
    }
    *value = parsed;
    return true;
}

void undo_command(Store *store, History *history, const Tokens *args, Lines *out) {
    char buf[128];
    lines_clear(out);
    if (args->count > 1) {
        lines_push(out, "ERR ARGS");
        return;
    }
    int steps = 1;
    if (args->count == 1) {
        int parsed = 0;
        if (!parse_steps(args->items[0], &parsed)) {
            lines_push(out, "ERR ARGS");
            return;
        }
        steps = parsed;
    }
    int restored = history_undo(history, store, steps);
    snprintf(buf, sizeof(buf), "OK UNDO %d %d", restored, store->count);
    lines_push(out, buf);
}
