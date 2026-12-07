#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(int limit) : cap(limit), pushed(0), rollbacks(0) {}

void JournalLog::record(const string &tag, const vector<Vendor> &snapshot) {
    if (static_cast<int>(records.size()) >= cap) {
        records.pop_front();
    }
    Entry entry;
    entry.tag = tag;
    entry.snapshot = snapshot;
    records.push_back(entry);
    pushed += 1;
}

int JournalLog::depth() const {
    return static_cast<int>(records.size());
}

bool JournalLog::canRollback(int steps) const {
    return steps >= 1 && steps <= depth();
}

int JournalLog::rollback(int steps, vector<Vendor> &target) {
    int count = 0;
    while (count < steps && !records.empty()) {
        target = records.back().snapshot;
        records.pop_back();
        count += 1;
    }
    rollbacks += 1;
    return count;
}

string JournalLog::lastTag() const {
    if (records.empty()) {
        return "-";
    }
    return records.back().tag;
}

i64 JournalLog::pushedCount() const {
    return pushed;
}

i64 JournalLog::rollbackCount() const {
    return rollbacks;
}
