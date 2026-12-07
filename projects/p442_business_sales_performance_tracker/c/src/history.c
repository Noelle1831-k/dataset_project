#include "app.h"

void record_action(Ledger *ledger, const char *kind, const char *key,
                   const Sale *before, long long prev_target, bool had_goal) {
    if (ledger->hist_count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < ledger->hist_count; ++i) {
            ledger->history[i] = ledger->history[i + 1];
        }
        ledger->hist_count -= 1;
    }
    HistEntry *entry = &ledger->history[ledger->hist_count];
    entry->seq = next_seq(ledger);
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->key, IDENT_MAX + 1, "%s", key);
    entry->has_before = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    } else {
        memset(&entry->before, 0, sizeof(entry->before));
    }
    entry->prev_target = prev_target;
    entry->had_goal = had_goal ? 1 : 0;
    ledger->hist_count += 1;
}

bool undo_last(Ledger *ledger, char *kind, char *key) {
    if (ledger->hist_count == 0) {
        return false;
    }
    ledger->hist_count -= 1;
    HistEntry entry = ledger->history[ledger->hist_count];
    snprintf(kind, 16, "%s", entry.kind);
    snprintf(key, IDENT_MAX + 1, "%s", entry.key);
    if (strcmp(entry.kind, "ADD") == 0) {
        Sale removed;
        erase_sale(ledger, entry.key, &removed);
    } else if (strcmp(entry.kind, "UPDATE") == 0) {
        int pos = find_sale(ledger, entry.key);
        if (pos >= 0 && entry.has_before) {
            ledger->sales[pos].amount = entry.before.amount;
            ledger->sales[pos].units = entry.before.units;
        }
    } else if (strcmp(entry.kind, "DEL") == 0) {
        if (entry.has_before) {
            insert_sale(ledger, &entry.before);
        }
    } else if (strcmp(entry.kind, "GOAL") == 0) {
        if (!entry.had_goal) {
            drop_goal(ledger, entry.key);
        } else {
            set_goal(ledger, entry.key, entry.prev_target);
        }
    }
    return true;
}

int recent_actions(const Ledger *ledger, int limit, HistView *rows) {
    if (limit > ledger->hist_count) {
        limit = ledger->hist_count;
    }
    int count = 0;
    int idx = ledger->hist_count - 1;
    while (count < limit && idx >= 0) {
        rows[count].seq = ledger->history[idx].seq;
        snprintf(rows[count].kind, sizeof(rows[count].kind), "%s",
                 ledger->history[idx].kind);
        snprintf(rows[count].key, IDENT_MAX + 1, "%s",
                 ledger->history[idx].key);
        count += 1;
        idx -= 1;
    }
    return count;
}
