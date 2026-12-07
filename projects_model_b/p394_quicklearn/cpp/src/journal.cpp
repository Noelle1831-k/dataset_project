#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &kind, optional<Entry> before,
                     optional<Entry> after) {
    records_.push_back(Record{kind, before, after});
}

bool Journal::empty() const {
    return records_.empty();
}

size_t Journal::depth() const {
    return records_.size();
}

vector<string> Journal::undo(Registry &registry, int steps) {
    vector<string> reverted;
    while (steps > 0 && !records_.empty()) {
        Record record = records_.back();
        records_.pop_back();
        if (record.before.has_value()) {
            registry.replace(*record.before);
            reverted.push_back(record.before->id);
        } else if (record.after.has_value()) {
            registry.remove(record.after->id);
            reverted.push_back(record.after->id);
        }
        --steps;
    }
    return reverted;
}
