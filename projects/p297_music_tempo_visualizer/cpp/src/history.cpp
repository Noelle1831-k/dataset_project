#include "app.hpp"

using namespace std;

bool history_push(History &history, const Record &record) {
    if (record.op.empty()) {
        return false;
    }
    history.records.push_back(record);
    while (history.records.size() > history.limit) {
        history.records.erase(history.records.begin());
    }
    return true;
}

bool history_empty(const History &history) {
    return history.records.empty();
}

Record history_pop(History &history) {
    Record blank;
    blank.op = "";
    blank.id = "";
    blank.ms = 0;
    blank.bpm = 0;
    if (history.records.empty()) {
        return blank;
    }
    Record record = history.records.back();
    history.records.pop_back();
    return record;
}

string history_label(const Record &record) {
    if (record.op == "DROP") {
        return "LOAD";
    }
    if (record.op == "REMSAMPLE") {
        return "SAMPLE";
    }
    if (record.op == "SET") {
        return "SET";
    }
    if (record.op == "ADD") {
        return "DEL";
    }
    return "NONE";
}

bool history_apply(Store &store, const Record &record) {
    if (record.op == "DROP") {
        return store_drop(store, record.id);
    }
    Track *track = store_get(store, record.id);
    if (track == NULL) {
        return false;
    }
    if (record.op == "REMSAMPLE") {
        return del_sample(*track, record.ms);
    }
    if (record.op == "SET") {
        return set_sample(*track, record.ms, static_cast<int>(record.bpm));
    }
    if (record.op == "ADD") {
        return insert_sample(*track, record.ms, static_cast<int>(record.bpm));
    }
    return false;
}
