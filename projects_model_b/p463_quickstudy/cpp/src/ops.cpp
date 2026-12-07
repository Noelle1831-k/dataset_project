#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::applyAdd(OperationEngine &engine, const Summary &summary) {
    if (engine.registry.contains(summary.sid)) {
        return Status::Duplicate;
    }
    if (!engine.journal.push("ADD", summary)) {
        return Status::Full;
    }
    engine.registry.insert(summary);
    return Status::Ok;
}

Status engine::applyUpdate(OperationEngine &engine, const string &sid,
                           const Patch &patch) {
    const Summary *current = engine.registry.find(sid);
    if (current == nullptr) {
        return Status::NotFound;
    }
    Summary previous = *current;
    if (!engine.journal.push("UPDATE", previous)) {
        return Status::Full;
    }
    Summary updated = previous;
    if (patch.has_title) {
        updated.title = patch.title;
    }
    if (patch.has_category) {
        updated.category = patch.category;
    }
    if (patch.has_pages) {
        updated.pages = patch.pages;
    }
    if (patch.has_rating) {
        updated.rating = patch.rating;
    }
    if (patch.has_minutes) {
        updated.minutes = patch.minutes;
    }
    engine.registry.insert(updated);
    ++engine.registry.updates;
    return Status::Ok;
}

Status engine::applyRemove(OperationEngine &engine, const string &sid) {
    const Summary *current = engine.registry.find(sid);
    if (current == nullptr) {
        return Status::NotFound;
    }
    if (!engine.journal.push("REMOVE", *current)) {
        return Status::Full;
    }
    engine.registry.remove(sid);
    return Status::Ok;
}

RollbackResult engine::applyRollback(OperationEngine &engine) {
    JournalEntry entry;
    if (!engine.journal.pop(entry)) {
        return RollbackResult{Status::Empty, "", ""};
    }
    const string sid = entry.snapshot.sid;
    if (entry.op == "ADD") {
        if (!engine.registry.remove(sid)) {
            return RollbackResult{Status::NotFound, sid, entry.op};
        }
    } else if (entry.op == "UPDATE") {
        if (engine.registry.find(sid) == nullptr) {
            return RollbackResult{Status::NotFound, sid, entry.op};
        }
        engine.registry.insert(entry.snapshot);
    } else {
        if (engine.registry.contains(sid)) {
            return RollbackResult{Status::Duplicate, sid, entry.op};
        }
        engine.registry.insert(entry.snapshot);
    }
    return RollbackResult{Status::Ok, sid, entry.op};
}
