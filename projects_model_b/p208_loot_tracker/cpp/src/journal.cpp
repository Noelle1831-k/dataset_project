#include "common.hpp"

using namespace std;
using namespace engine;

void engine::Journal::push(Kind kind, const Item &snapshot) {
    entries_.push_back(Entry{kind, snapshot});
    while (entries_.size() > limit_) {
        entries_.pop_front();
    }
}

void engine::Journal::recordCreate(const Item &item) {
    push(Kind::Create, item);
}

void engine::Journal::recordUpdate(const string &id, const Item &before) {
    Item snapshot = before;
    snapshot.id = id;
    push(Kind::Update, snapshot);
}

void engine::Journal::recordRemove(const Item &item) {
    push(Kind::Remove, item);
}

i64 engine::Journal::revert(Registry &registry, i64 count) {
    if (count < 1 || static_cast<size_t>(count) > entries_.size()) {
        throw ProtocolError{Code::NoHistory};
    }
    i64 applied = 0;
    while (applied < count) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == Kind::Create) {
            registry.remove(entry.snapshot.id);
        } else {
            registry.insert(entry.snapshot);
        }
        applied += 1;
    }
    return applied;
}

namespace engine {

i64 journalReplay(Journal &journal, Registry &registry, i64 count) {
    if (count < 1) throw ProtocolError{Code::NoHistory};
    return journal.revert(registry, count);
}

}  // namespace engine
