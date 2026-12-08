#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record_register(const string &ident) {
    Record record;
    record.ident = ident;
    record.had_before = false;
    records_.push_back(record);
}

void JournalLog::record_mutation(const Entity &entity) {
    Record record;
    record.ident = entity.ident;
    record.had_before = true;
    record.before = dom_clone(entity);
    records_.push_back(record);
}

size_t JournalLog::size() const {
    return records_.size();
}

pair<int, string> JournalLog::replay(Registry &registry, int count) {
    if (count > static_cast<int>(records_.size())) {
        return {0, "NO_HISTORY"};
    }
    int restored = 0;
    for (int index = 0; index < count; ++index) {
        Record record = records_.back();
        records_.pop_back();
        if (record.had_before) {
            registry.put(dom_clone(record.before));
        } else {
            registry.remove(record.ident);
        }
        restored += 1;
    }
    return {restored, ""};
}
