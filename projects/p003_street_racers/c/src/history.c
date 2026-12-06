#include "../src/app.h"

void history_init(History *hist) {
    hist->depth = 0;
}

void history_clear(History *hist) {
    hist->depth = 0;
}

void history_record(History *hist, const Race *race) {
    int i = 0;
    if (hist->depth >= MAX_HISTORY) {
        while (i + 1 < hist->depth) {
            hist->stack[i] = hist->stack[i + 1];
            i += 1;
        }
        hist->depth -= 1;
    }
    race_snapshot(race, &hist->stack[hist->depth]);
    hist->depth += 1;
}

void history_discard(History *hist) {
    if (hist->depth > 0) {
        hist->depth -= 1;
    }
}

int history_undo(History *hist, Race *race, int count) {
    int popped = 0;
    while (popped < count && hist->depth > 0) {
        hist->depth -= 1;
        race_restore(race, &hist->stack[hist->depth]);
        popped += 1;
    }
    return popped;
}

const char *handle_undo(Race *race, History *hist, char **parts, int count) {
    if (!race->initialized) {
        return "ERR STATE";
    }
    if (count != 2) {
        return "ERR ARG";
    }
    const char *text = parts[1];
    size_t len = strlen(text);
    if (len < 1 || len > 4) {
        return "ERR ARG";
    }
    size_t i = 0;
    int value = 0;
    while (i < len) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return "ERR ARG";
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    if (value < 1 || value > 100) {
        return "ERR ARG";
    }
    int popped = history_undo(hist, race, value);
    printf("OK UNDO %d %d\n", popped, race->car_count);
    return NULL;
}
