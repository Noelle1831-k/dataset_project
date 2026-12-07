#include "common.hpp"
using namespace std;
using namespace engine;

void engine::Journal::seed(const std::map<string, Item>& initial) {
    snapshots.clear();
    record(initial);
}

int engine::Journal::record(const std::map<string, Item>& snapshot) {
    for (const auto& entry : snapshot) {
        if (entry.second.ident != entry.first) {
            return -1;
        }
    }
    snapshots.push_back(snapshot);
    return static_cast<int>(snapshots.size()) - 1;
}

int engine::Journal::current() const {
    return static_cast<int>(snapshots.size()) - 1;
}

bool engine::Journal::contains(i64 version) const {
    return version >= 0 && version < static_cast<i64>(snapshots.size());
}

std::map<string, engine::Item> engine::Journal::replay(int version) const {
    return snapshots.at(static_cast<size_t>(version));
}

int engine::jrn_record(Journal& journal, const std::map<string, Item>& snapshot) {
    return journal.record(snapshot);
}

int engine::jrn_current(const Journal& journal) {
    return journal.current();
}

bool engine::jrn_contains(const Journal& journal, i64 version) {
    return journal.contains(version);
}

std::map<string, engine::Item> engine::jrn_replay(const Journal& journal, int version) {
    return journal.replay(version);
}
