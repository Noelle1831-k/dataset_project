#include "app.hpp"

void History::record_add(int road_index) {
    HistoryEntry entry;
    entry.action = 1;
    entry.road_index = road_index;
    entry.congestion = 0;
    entry.accidents = 0;
    entries.push_back(entry);
}

void History::record_update(int road_index, int congestion, int accidents) {
    HistoryEntry entry;
    entry.action = 2;
    entry.road_index = road_index;
    entry.congestion = congestion;
    entry.accidents = accidents;
    entries.push_back(entry);
}

void History::record_delete(int road_index) {
    HistoryEntry entry;
    entry.action = 3;
    entry.road_index = road_index;
    entry.congestion = 0;
    entry.accidents = 0;
    entries.push_back(entry);
}

std::string History::undo(Store &store) {
    if (entries.empty()) {
        return "";
    }
    HistoryEntry entry = entries.back();
    entries.pop_back();
    if (entry.road_index < 0 || entry.road_index >= static_cast<int>(store.roads.size())) {
        return "";
    }
    Road &road = store.roads[entry.road_index];
    if (entry.action == 1) {
        if (road.active) {
            store.deactivate(entry.road_index);
        }
        return "ADD";
    }
    if (entry.action == 2) {
        road.congestion = entry.congestion;
        road.accidents = entry.accidents;
        if (!road.active) {
            store.activate(entry.road_index);
        }
        return "UPDATE";
    }
    if (entry.action == 3) {
        if (!road.active) {
            store.activate(entry.road_index);
        }
        return "DEL";
    }
    return "";
}

int History::size() const {
    return static_cast<int>(entries.size());
}
