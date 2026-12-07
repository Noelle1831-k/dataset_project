#include "app.hpp"

void record(Ledger &ledger, const std::string &kind, const std::string &key,
            const Sale *before, long long prev_target, bool had_goal) {
    HistEntry entry;
    entry.seq = next_seq(ledger);
    entry.kind = kind;
    entry.key = key;
    entry.has_before = before != NULL;
    if (before != NULL) {
        entry.before = *before;
    } else {
        Sale blank;
        blank.amount = 0;
        blank.units = 0;
        blank.month = 0;
        entry.before = blank;
    }
    entry.prev_target = prev_target;
    entry.had_goal = had_goal;
    if (static_cast<int>(ledger.history.size()) >= MAX_HISTORY) {
        ledger.history.erase(ledger.history.begin());
    }
    ledger.history.push_back(entry);
}

bool undo_last(Ledger &ledger, std::string &kind, std::string &key) {
    if (ledger.history.empty()) {
        return false;
    }
    HistEntry entry = ledger.history.back();
    ledger.history.pop_back();
    kind = entry.kind;
    key = entry.key;
    if (kind == "ADD") {
        Sale removed;
        erase_sale(ledger, key, removed);
    } else if (kind == "UPDATE") {
        Sale *rec = find_sale(ledger, key);
        if (rec != NULL && entry.has_before) {
            rec->amount = entry.before.amount;
            rec->units = entry.before.units;
        }
    } else if (kind == "DEL") {
        if (entry.has_before) {
            insert_sale(ledger, entry.before);
        }
    } else if (kind == "GOAL") {
        if (!entry.had_goal) {
            drop_goal(ledger, key);
        } else {
            set_goal(ledger, key, entry.prev_target);
        }
    }
    return true;
}

std::vector<HistView> recent(const Ledger &ledger, int limit) {
    std::vector<HistView> rows;
    int count = static_cast<int>(ledger.history.size());
    if (limit > count) {
        limit = count;
    }
    int idx = count - 1;
    while (static_cast<int>(rows.size()) < limit && idx >= 0) {
        HistView view;
        view.seq = ledger.history[idx].seq;
        view.kind = ledger.history[idx].kind;
        view.key = ledger.history[idx].key;
        rows.push_back(view);
        idx -= 1;
    }
    return rows;
}
