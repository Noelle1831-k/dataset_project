#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr size_t kMaxSnapshots = 1000;
constexpr size_t kMaxEvents = 2000;
}

void JournalLog::reset() {
    snapshots.clear();
    events.clear();
}

void JournalLog::record(const string &action, const string &piece_id,
                        int tick) {
    events.push_back(action + ":" + piece_id + ":" + to_string(tick));
    if (events.size() > kMaxEvents) {
        events.erase(events.begin(), events.begin() +
                     static_cast<long>(events.size() - kMaxEvents));
    }
}

void JournalLog::push(const Snapshot &snapshot) {
    if (snapshots.size() >= kMaxSnapshots) {
        throw InputError("CAPACITY");
    }
    snapshots.push_back(snapshot);
}

bool JournalLog::pop(Snapshot &out) {
    if (snapshots.empty()) {
        return false;
    }
    out = snapshots.back();
    snapshots.pop_back();
    return true;
}

size_t JournalLog::depth() const {
    return snapshots.size();
}
