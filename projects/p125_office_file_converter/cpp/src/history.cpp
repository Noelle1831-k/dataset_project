#include "app.hpp"

namespace app {

static const std::size_t HISTORY_CAPACITY = 4096;

static void trim_oldest(History &hist) {
    while (hist.stack.size() > HISTORY_CAPACITY) {
        hist.stack.erase(hist.stack.begin());
    }
}

void push_record(History &hist, const Record &record) {
    hist.stack.push_back(record);
    trim_oldest(hist);
}

Record pop_record(History &hist) {
    if (hist.stack.empty()) {
        throw AppError("EMPTY");
    }
    Record record = hist.stack.back();
    hist.stack.pop_back();
    return record;
}

std::string undo(Store &store, History &hist) {
    if (hist.stack.empty()) {
        throw AppError("EMPTY");
    }
    Record record = pop_record(hist);
    store.restore(record.id, record.has_snap, record.snap);
    return "OK UNDO " + record.cmd + " " + record.id;
}

}  // namespace app
