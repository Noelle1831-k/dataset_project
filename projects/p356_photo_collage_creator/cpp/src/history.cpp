#include "app.hpp"

void History::clear() {
    records.clear();
}

void History::recordPlaceNew(int tileId) {
    HistoryRecord record;
    record.kind = "place_new";
    record.id = tileId;
    records.push_back(record);
}

void History::recordPlaceUpdate(int tileId, const Tile &previous) {
    HistoryRecord record;
    record.kind = "place_update";
    record.id = tileId;
    record.hasTile = true;
    record.tile = copyTile(previous);
    records.push_back(record);
}

void History::recordRemove(int tileId, const Tile &previous) {
    HistoryRecord record;
    record.kind = "remove";
    record.id = tileId;
    record.hasTile = true;
    record.tile = copyTile(previous);
    records.push_back(record);
}

std::string History::undo(Store &store) {
    if (records.empty()) {
        return "ERR NO_HISTORY";
    }
    HistoryRecord record = records.back();
    records.pop_back();
    if (record.kind == "place_new") {
        store.erase(record.id);
        return "OK UNDO PLACE " + std::to_string(record.id);
    }
    if (record.kind == "place_update") {
        store.replace(record.tile);
        return "OK UNDO PLACE " + std::to_string(record.id);
    }
    if (record.kind == "remove") {
        store.insert(record.tile);
        return "OK UNDO REMOVE " + std::to_string(record.id);
    }
    return "ERR NO_HISTORY";
}
