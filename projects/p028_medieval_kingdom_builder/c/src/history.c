#include "app.h"

void capture(Kingdom *kingdom, const char *label) {
    if (kingdom->hist_count >= MAX_HISTORY) {
        int i = 0;
        while (i + 1 < kingdom->hist_count) {
            kingdom->history[i] = kingdom->history[i + 1];
            i += 1;
        }
        kingdom->hist_count -= 1;
    }
    HistoryEntry *entry = &kingdom->history[kingdom->hist_count];
    strncpy(entry->label, label, LABEL_MAX - 1);
    entry->label[LABEL_MAX - 1] = '\0';
    entry->tick = kingdom->tick;
    entry->gold = kingdom->gold;
    entry->food = kingdom->food;
    entry->stone = kingdom->stone;
    entry->prestige = kingdom->prestige;
    entry->defense = kingdom->defense;
    entry->army = kingdom->army;
    entry->row_count = kingdom->count;
    int i = 0;
    while (i < kingdom->count) {
        entry->rows[i] = kingdom->buildings[i];
        i += 1;
    }
    kingdom->hist_count += 1;
}

void drop_last(Kingdom *kingdom) {
    if (kingdom->hist_count > 0) {
        kingdom->hist_count -= 1;
    }
}

bool undo(Kingdom *kingdom, char *label_out) {
    if (kingdom->hist_count == 0) {
        return false;
    }
    kingdom->hist_count -= 1;
    HistoryEntry *entry = &kingdom->history[kingdom->hist_count];
    kingdom->tick = entry->tick;
    kingdom->gold = entry->gold;
    kingdom->food = entry->food;
    kingdom->stone = entry->stone;
    kingdom->prestige = entry->prestige;
    kingdom->defense = entry->defense;
    kingdom->army = entry->army;
    kingdom->count = entry->row_count;
    int i = 0;
    while (i < entry->row_count) {
        kingdom->buildings[i] = entry->rows[i];
        i += 1;
    }
    strncpy(label_out, entry->label, LABEL_MAX - 1);
    label_out[LABEL_MAX - 1] = '\0';
    return true;
}
