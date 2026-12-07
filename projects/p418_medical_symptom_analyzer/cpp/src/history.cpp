#include "app.hpp"

History::History() : next_seq(1) {}

void History::record(const std::string &kind, const std::string &entity,
                     const Condition *before) {
    Action action;
    action.seq = next_seq;
    action.kind = kind;
    action.entity = entity;
    action.has_before = before != nullptr;
    if (before != nullptr) {
        action.before = before->clone();
    }
    next_seq += 1;
    actions.push_back(action);
}

bool History::undo(Store &store, Action &out) {
    if (actions.empty()) {
        return false;
    }
    out = actions.back();
    actions.pop_back();
    if (out.kind == "ADD") {
        store.delete_condition(out.entity);
    } else if (out.kind == "UPDATE" || out.kind == "DEL") {
        store.put_condition(out.before.clone());
    } else if (out.kind == "ANALYZE") {
        store.remove_case(out.entity);
    }
    return true;
}

std::vector<Action> History::recent(int limit) const {
    int count = limit;
    if (count > static_cast<int>(actions.size())) {
        count = static_cast<int>(actions.size());
    }
    std::vector<Action> result;
    int index = static_cast<int>(actions.size()) - 1;
    while (index >= static_cast<int>(actions.size()) - count) {
        result.push_back(actions[static_cast<std::size_t>(index)]);
        index -= 1;
    }
    return result;
}
