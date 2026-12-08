#include "common.hpp"

namespace engine {

using namespace std;

i64 JournalLog::depth() const {
    return static_cast<i64>(entries.size());
}

void JournalLog::push(const string &label, const Snapshot &snap) {
    entries.push_back(snap);
    labels_log.push_back(label);
}

bool JournalLog::rollback(i64 steps, Snapshot &out) {
    if (steps < 1 || steps > depth()) {
        return false;
    }
    for (i64 i = 0; i < steps; i += 1) {
        out = entries.back();
        entries.pop_back();
        labels_log.pop_back();
    }
    return true;
}

vector<string> JournalLog::recent(i64 limit) const {
    vector<string> out;
    if (limit < 1) {
        return out;
    }
    i64 start = depth() - limit;
    if (start < 0) {
        start = 0;
    }
    for (i64 i = depth() - 1; i >= start; i -= 1) {
        out.push_back(labels_log[static_cast<size_t>(i)]);
    }
    return out;
}

string JournalLog::summary() const {
    if (labels_log.empty()) {
        return "EMPTY";
    }
    size_t start = labels_log.size() > 6 ? labels_log.size() - 6 : 0;
    string out;
    for (size_t i = start; i < labels_log.size(); i += 1) {
        if (!out.empty()) {
            out += " ";
        }
        out += labels_log[i];
    }
    return out;
}

}  // namespace engine
