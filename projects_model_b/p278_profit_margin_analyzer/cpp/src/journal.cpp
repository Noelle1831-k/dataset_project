#include "common.hpp"

using namespace std;
using namespace engine;

size_t JournalLog::size() const {
    return entries_.size();
}

void JournalLog::recordRegister(const Entity &entity) {
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::Register;
    entry.nextEntity = entity;
    entry.hasNext = true;
    entries_.push_back(entry);
}

void JournalLog::recordUpdate(const Entity &oldEntity, const Entity &nextEntity) {
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::Update;
    entry.oldEntity = oldEntity;
    entry.nextEntity = nextEntity;
    entry.hasOld = true;
    entry.hasNext = true;
    entries_.push_back(entry);
}

void JournalLog::recordRemove(const Entity &entity) {
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::Remove;
    entry.oldEntity = entity;
    entry.hasOld = true;
    entries_.push_back(entry);
}

Status JournalLog::rollback(Registry &registry, i64 steps, string &error) {
    if (steps <= 0 || static_cast<size_t>(steps) > entries_.size()) {
        return fail(Status::Rollback, error);
    }
    const size_t start = entries_.size() - static_cast<size_t>(steps);
    for (size_t index = entries_.size(); index > start; --index) {
        const JournalEntry &entry = entries_[index - 1];
        if (entry.kind == JournalEntry::Kind::Register) {
            if (!registry.remove(entry.nextEntity.id)) {
                return fail(Status::Rollback, error);
            }
        } else if (entry.kind == JournalEntry::Kind::Update) {
            if (!registry.replace(entry.oldEntity)) {
                return fail(Status::Rollback, error);
            }
        } else if (!registry.add(entry.oldEntity)) {
            return fail(Status::Rollback, error);
        }
    }
    entries_.resize(start);
    return Status::Ok;
}
