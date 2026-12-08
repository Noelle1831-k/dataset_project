#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(const vector<Entity> &initial_snapshot) {
    records_.push_back(Record{"INIT", initial_snapshot});
}

int JournalLog::history() const {
    return static_cast<int>(records_.size()) - 1;
}

void JournalLog::record(const string &label, const vector<Entity> &snapshot) {
    records_.push_back(Record{label, snapshot});
}

JournalLog::RollbackResult JournalLog::rollback(Registry &registry, int steps) {
    RollbackResult result;
    int available = history();
    if (available <= 0) {
        result.status = Status::Empty;
        return result;
    }
    if (steps < 1 || steps > available) {
        result.status = Status::BadArg;
        return result;
    }
    for (int i = 0; i < steps; ++i) {
        records_.pop_back();
    }
    registry.restore(records_.back().snapshot);
    result.status = Status::Ok;
    result.remaining = history();
    return result;
}

const string &JournalLog::last_label() const {
    return records_.back().label;
}
