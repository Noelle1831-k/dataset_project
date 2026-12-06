#include "app.hpp"

void history_init(History &history) {
    history.actions.clear();
    history.replays = 0;
}

void history_record(History &history, const Action &action) {
    if (static_cast<int>(history.actions.size()) >= MAX_HISTORY) {
        history.actions.erase(history.actions.begin());
    }
    history.actions.push_back(action);
}

bool history_pop(History &history, Action *out) {
    if (history.actions.empty()) {
        return false;
    }
    *out = history.actions.back();
    history.actions.pop_back();
    return true;
}

std::string apply_inverse(Store &store, const Action &action) {
    if (action.op == "ADD") {
        if (!has_record(store, action.id)) {
            return action.op;
        }
        remove_record(store, action.id, nullptr);
    } else if (action.op == "UPDATE") {
        if (has_record(store, action.id)) {
            replace_record(store, action.id, action.amount, action.units);
        }
    } else if (action.op == "DEL") {
        if (!has_record(store, action.id)) {
            insert_record(store, make_record(action.id, action.rec.rep, action.rec.region,
                                             action.rec.amount, action.rec.units));
        }
    } else {
        return "NONE";
    }
    return action.op;
}
