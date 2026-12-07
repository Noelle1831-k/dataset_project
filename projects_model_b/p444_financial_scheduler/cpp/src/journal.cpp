#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const map<string, Entry> &snapshot,
                        const string &operation, const string &entryId) {
    JournalRecord item;
    item.snapshot = snapshot;
    item.operation = operation;
    item.entryId = entryId;
    records_.push_back(std::move(item));
}

int JournalLog::depth() const {
    return static_cast<int>(records_.size());
}

bool JournalLog::target(i64 steps, map<string, Entry> &out) {
    if (steps < 1 || steps > static_cast<i64>(records_.size())) return false;
    size_t index = records_.size() - static_cast<size_t>(steps);
    out = records_[index].snapshot;
    while (records_.size() > index) records_.pop_back();
    return true;
}

vector<string> JournalLog::labels() const {
    vector<string> rows;
    rows.reserve(records_.size());
    for (const JournalRecord &item : records_) {
        rows.push_back(item.operation + ":" + item.entryId);
    }
    return rows;
}

} // namespace engine
