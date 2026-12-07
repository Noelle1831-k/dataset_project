#include "app.h"

static void order_entries(int tones[], char idents[][MAX_TOKEN], int count) {
    for (int left = 1; left < count; left += 1) {
        int tone = tones[left];
        char ident[MAX_TOKEN];
        strcpy(ident, idents[left]);
        int cursor = left - 1;
        while (cursor >= 0) {
            bool brighter = tones[cursor] < tone;
            bool same_tone = tones[cursor] == tone;
            bool later_id = strcmp(idents[cursor], ident) > 0;
            if (!(brighter || (same_tone && later_id))) {
                break;
            }
            tones[cursor + 1] = tones[cursor];
            strcpy(idents[cursor + 1], idents[cursor]);
            cursor -= 1;
        }
        tones[cursor + 1] = tone;
        strcpy(idents[cursor + 1], ident);
    }
}

void rank_line(Store *store, char ids[][MAX_TOKEN], int count, int limit, char *out) {
    int tones[MAX_IMAGES];
    char order[MAX_IMAGES][MAX_TOKEN];
    for (int idx = 0; idx < count; idx += 1) {
        int slot = store_find(store, ids[idx]);
        tones[idx] = slot < 0 ? 0 : mean_luma(&store->items[slot]);
        strcpy(order[idx], ids[idx]);
    }
    order_entries(tones, order, count);
    int picked = count;
    if (limit < picked) {
        picked = limit;
    }
    int used = snprintf(out, MAX_OUT, "OK RANK %d", picked);
    for (int idx = 0; idx < picked && used < MAX_OUT; idx += 1) {
        used += snprintf(out + used, (size_t)(MAX_OUT - used), " %s:%d", order[idx], tones[idx]);
    }
}

void list_line(char ids[][MAX_TOKEN], int count, char *out) {
    int used = snprintf(out, MAX_OUT, "OK LIST %d", count);
    for (int idx = 0; idx < count && used < MAX_OUT; idx += 1) {
        used += snprintf(out + used, (size_t)(MAX_OUT - used), " %s", ids[idx]);
    }
}
