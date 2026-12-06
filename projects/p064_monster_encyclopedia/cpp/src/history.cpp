#include "app.hpp"

void history_init(Store &state) {
    state.history.clear();
}

void history_record(Store &state, const MutationResult &result) {
    if (!result.has_entry) {
        return;
    }
    state.history.push_back(result.entry);
    while (static_cast<int>(state.history.size()) > MAX_HISTORY) {
        state.history.pop_front();
    }
}

static void restore_value(Monster &mon, const std::string &field,
                          const std::string &raw) {
    if (field == "name") {
        mon.name = raw;
        return;
    }
    if (field == "family") {
        mon.family = raw;
        return;
    }
    if (field == "weakness") {
        mon.weakness = raw;
        return;
    }
    int value = 0;
    if (!parse_uint(raw, value)) {
        return;
    }
    if (field == "tier") {
        mon.tier = value;
    } else if (field == "hp") {
        mon.hp = value;
    } else if (field == "atk") {
        mon.atk = value;
    } else if (field == "def") {
        mon.dfn = value;
    } else {
        mon.reward = value;
    }
}

MutationResult history_undo(Store &state) {
    if (state.history.empty()) {
        return make_err("UNDO");
    }
    HistoryEntry entry = state.history.back();
    state.history.pop_back();
    int remaining = static_cast<int>(state.history.size());
    if (entry.op == "ADD") {
        store_remove(state, entry.mid);
    } else {
        Monster *mon = store_find(state, entry.mid);
        if (mon == NULL) {
            return make_err("NOENT");
        }
        if (entry.op == "UPDATE") {
            restore_value(*mon, entry.field, entry.old_value);
        } else {
            mon->defeated = false;
            state.defeats -= 1;
            state.total_reward -= entry.reward;
        }
    }
    state.version += 1;
    return make_ok("UNDO " + entry.op + " " + std::to_string(entry.mid) + " " +
                   std::to_string(remaining));
}
