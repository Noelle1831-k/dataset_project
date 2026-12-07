#include "app.hpp"

using namespace std;

bool record_event_add(Engine &engine, size_t index) {
    if (!engine.history_capacity()) {
        return false;
    }
    HistoryEntry entry{"event", index, true, Event{}};
    engine.history.push_back(entry);
    return true;
}

bool record_event_update(Engine &engine, size_t index,
                         const Event &old_event) {
    if (!engine.history_capacity()) {
        return false;
    }
    HistoryEntry entry{"event", index, false, old_event};
    engine.history.push_back(entry);
    return true;
}

bool record_rule_add(Engine &engine, size_t index) {
    if (!engine.history_capacity()) {
        return false;
    }
    HistoryEntry entry{"rule", index, false, Event{}};
    engine.history.push_back(entry);
    return true;
}

bool record_scan(Engine &engine, size_t first_alert) {
    if (!engine.history_capacity()) {
        return false;
    }
    HistoryEntry entry{"scan", first_alert, false, Event{}};
    engine.history.push_back(entry);
    return true;
}

bool record_ack(Engine &engine, size_t index) {
    if (!engine.history_capacity()) {
        return false;
    }
    HistoryEntry entry{"ack", index, false, Event{}};
    engine.history.push_back(entry);
    return true;
}

string undo_last(Engine &engine) {
    if (engine.history.empty()) {
        return "";
    }
    HistoryEntry entry = engine.history.back();
    engine.history.pop_back();
    if (entry.kind == "event") {
        if (entry.created) {
            engine.remove_event(entry.index);
        } else {
            engine.events[entry.index] = entry.old_event;
        }
        return "event";
    }
    if (entry.kind == "rule") {
        engine.remove_rule(entry.index);
        return "rule";
    }
    if (entry.kind == "scan") {
        engine.alerts.resize(entry.index);
        return "scan";
    }
    if (entry.kind == "ack") {
        engine.alerts[entry.index].acked = false;
        return "ack";
    }
    return "";
}
