#include "app.hpp"

void History::push(const Record &record) {
    entries.push_back(record);
    while (entries.size() > static_cast<std::size_t>(HISTORY_CAP)) {
        entries.pop_front();
    }
}

bool History::pop(Record &out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

std::size_t History::size() const {
    return entries.size();
}

std::string History::describe() const {
    if (entries.empty()) {
        return "OK HIST 0 -";
    }
    std::string text = "OK HIST " + std::to_string(entries.size()) + " ";
    for (std::size_t offset = 0; offset < entries.size(); ++offset) {
        std::size_t index = entries.size() - 1 - offset;
        if (offset > 0) {
            text += ",";
        }
        text += entries[index].kind + ":" + entries[index].rid;
    }
    return text;
}

std::string replay(Store &state, const Record &record) {
    if (record.kind == "ADD") {
        state.drop(record.rid);
        return "OK UNDO ADD " + record.rid;
    }
    if (record.kind == "UPD") {
        Route *route = state.get(record.rid);
        if (route == NULL) {
            return "ERR NOENT";
        }
        route->apply_metrics(record.prev_dist, record.prev_dur, record.prev_cost);
        state.invalidate();
        return "OK UNDO UPD " + record.rid;
    }
    if (record.kind == "DEL") {
        if (!record.has_route) {
            return "ERR NOENT";
        }
        state.put(record.saved.clone());
        return "OK UNDO DEL " + record.rid;
    }
    return "ERR CMD";
}

std::string undo(Store &state) {
    Record record;
    if (!state.history.pop(record)) {
        return "ERR EMPTY";
    }
    return replay(state, record);
}
