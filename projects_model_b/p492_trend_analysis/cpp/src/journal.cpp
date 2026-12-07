#include "common.hpp"

using namespace std;
using namespace engine;

void engine::Journal::record_add(const string &id) {
    Entry entry;
    entry.add_mode = true;
    entry.id = id;
    entries_.push_back(entry);
}

void engine::Journal::record_before(const Entity &entity) {
    Entry entry;
    entry.add_mode = false;
    entry.id = entity.id;
    entry.before = entity;
    entries_.push_back(entry);
}

size_t engine::Journal::size() const {
    return entries_.size();
}

i64 engine::Journal::rollback(Registry &registry, i64 steps) {
    i64 applied = 0;
    while (applied < steps && !entries_.empty()) {
        const Entry entry = entries_.back();
        if (entry.add_mode) registry.discard(entry.id);
        else registry.put(entry.before);
        entries_.pop_back();
        ++applied;
    }
    return applied;
}

void engine::jrn_init(Journal &journal) {
    journal = Journal{};
}

void engine::jrn_record_add(Journal &journal, const string &id) {
    journal.record_add(id);
}

void engine::jrn_record_before(Journal &journal, const Entity &entity) {
    journal.record_before(entity);
}

size_t engine::jrn_size(const Journal &journal) {
    return journal.size();
}

i64 engine::jrn_rollback(Registry &registry, Journal &journal, i64 steps) {
    return journal.rollback(registry, steps);
}
