#include "app.hpp"

int history_apply(std::map<int, Entry> &entries, std::vector<HistoryRecord> &stack, int &next_hint, int k) {
    int applied = 0;
    while (applied < k && !stack.empty()) {
        HistoryRecord rec = stack.back();
        stack.pop_back();
        if (rec.op == "ADD") {
            entries.erase(rec.id);
            if (rec.id < next_hint) {
                next_hint = rec.id;
            }
        } else {
            entries[rec.id] = rec.before;
        }
        applied += 1;
    }
    return applied;
}

std::vector<std::string> history_render(const Entry &ent) {
    std::vector<std::string> out;
    out.push_back("HISTORY " + std::to_string(ent.id) + " revs=" + std::to_string(ent.rev));
    for (size_t i = 0; i < ent.history.size(); i++) {
        const HistoryPoint &point = ent.history[i];
        out.push_back("  r" + std::to_string(point.rev) + " chars=" + std::to_string(point.chars) +
                      " score=" + fmt2(point.millis));
    }
    return out;
}
