#include "app.hpp"

void history_push(History &history, const UndoRecord &record) {
    if (history.records.size() >= 4096) {
        history.records.pop_front();
    }
    history.records.push_back(record);
}

const UndoRecord *history_peek(const History &history) {
    if (history.records.empty()) {
        return nullptr;
    }
    return &history.records.back();
}

void history_pop(History &history) {
    if (!history.records.empty()) {
        history.records.pop_back();
    }
}

long long history_depth(const History &history) {
    return static_cast<long long>(history.records.size());
}

bool history_empty(const History &history) {
    return history.records.empty();
}

void history_clear(History &history) {
    history.records.clear();
}
