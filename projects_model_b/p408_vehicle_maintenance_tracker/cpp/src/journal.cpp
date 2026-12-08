#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(int limit) : limit_(limit) {}

int engine::Journal::depth() const {
    return static_cast<int>(entries_.size());
}

bool engine::Journal::can_record() const {
    return static_cast<int>(entries_.size()) < limit_;
}

void engine::Journal::record_register(const string& id) {
    if (!can_record()) {
        throw EngineError(Status::Capacity);
    }
    Entry entry;
    entry.kind = "REGISTER";
    entry.id = id;
    entries_.push_back(std::move(entry));
}

void engine::Journal::record_service(const Vehicle& snapshot) {
    if (!can_record()) {
        throw EngineError(Status::Capacity);
    }
    Entry entry;
    entry.kind = "SERVICE";
    entry.id = snapshot.id;
    entry.snapshot = snapshot;
    entries_.push_back(std::move(entry));
}

int engine::Journal::rollback(int steps, Registry& registry) {
    if (steps < 1 || steps > static_cast<int>(entries_.size())) {
        throw EngineError(Status::Range);
    }
    int reverted = 0;
    while (reverted < steps) {
        Entry entry = std::move(entries_.back());
        entries_.pop_back();
        if (entry.kind == "REGISTER") {
            registry_erase(registry, entry.id);
        } else {
            registry_restore(registry, entry.snapshot);
        }
        reverted += 1;
    }
    return reverted;
}

int engine::journal_depth_count(const Journal& journal) {
    return journal.depth();
}

Status engine::journal_record_register(Journal& journal, const string& id) {
    if (!journal.can_record()) {
        return Status::Capacity;
    }
    journal.record_register(id);
    return Status::Ok;
}

Status engine::journal_record_service(Journal& journal, const Vehicle& snapshot) {
    if (!journal.can_record()) {
        return Status::Capacity;
    }
    journal.record_service(snapshot);
    return Status::Ok;
}

int engine::journal_replay(Journal& journal, Registry& registry, int steps) {
    return journal.rollback(steps, registry);
}
