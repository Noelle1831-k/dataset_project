#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr size_t MAX_RECORDS = 1000;
}

void Journal::clear() {
    records_.clear();
}

void Journal::log(const string &kind, const optional<Player> &before,
                  const optional<Player> &after) {
    if (records_.size() >= MAX_RECORDS) records_.erase(records_.begin());
    JournalRecord record;
    record.kind = kind;
    record.has_before = before.has_value();
    record.has_after = after.has_value();
    if (before.has_value()) record.before = *before;
    if (after.has_value()) record.after = *after;
    records_.push_back(record);
}

int Journal::depth() const {
    return static_cast<int>(records_.size());
}

int Journal::rollback(Registry &registry, int steps) {
    int restored = 0;
    while (restored < steps && !records_.empty()) {
        JournalRecord record = records_.back();
        records_.pop_back();
        if (record.kind == "REGISTER") {
            registry.remove(record.after.ident);
        } else {
            registry.put(record.before);
        }
        ++restored;
    }
    return restored;
}
