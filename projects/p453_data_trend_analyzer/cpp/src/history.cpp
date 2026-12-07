#include "app.hpp"

using namespace std;

namespace app {

void History::push_create(int ident) {
    if (records_.size() >= static_cast<size_t>(MAX_HISTORY)) {
        return;
    }
    HistoryRecord record;
    record.kind = "CREATE";
    record.id = ident;
    records_.push_back(record);
}

void History::push_set(int ident, const SetInfo &info) {
    if (records_.size() >= static_cast<size_t>(MAX_HISTORY)) {
        return;
    }
    HistoryRecord record;
    record.kind = "SET";
    record.id = ident;
    record.pos = info.pos;
    record.old_value = info.old_value;
    record.old_len = info.old_len;
    records_.push_back(record);
}

void History::push_delete(const Series &series) {
    if (records_.size() >= static_cast<size_t>(MAX_HISTORY)) {
        return;
    }
    HistoryRecord record;
    record.kind = "DELETE";
    record.deleted = series;
    records_.push_back(record);
}

bool History::undo(Store &store, string &error, int &count) {
    if (records_.empty()) {
        error = "EMPTY_HISTORY";
        count = 0;
        return false;
    }
    HistoryRecord record = records_.back();
    records_.pop_back();
    if (record.kind == "CREATE") {
        store.erase(record.id);
    } else if (record.kind == "SET") {
        Series *series = store.find(record.id);
        if (series == nullptr) {
            error = "NOT_FOUND";
            count = 0;
            return false;
        }
        if (record.pos == record.old_len) {
            if (static_cast<int>(series->length()) > record.old_len) {
                series->values.pop_back();
            }
        } else {
            series->values[record.pos] = record.old_value;
        }
    } else {
        if (!store.restore(record.deleted)) {
            error = "LIMIT";
            count = 0;
            return false;
        }
    }
    count = static_cast<int>(store.items.size());
    return true;
}

}  // namespace app
