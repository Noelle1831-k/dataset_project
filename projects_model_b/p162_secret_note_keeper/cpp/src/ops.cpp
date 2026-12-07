#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const string BAD_ERR = "ERR BAD_ARG";
const string RANGE_ERR = "ERR RANGE";
}

namespace engine {

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
    return registry_;
}

Result OperationEngine::integer(const string &token, i64 &value) const {
    if (!lexer::decode_int(token, value)) {
        return Result{false, {BAD_ERR}};
    }
    return Result{true, {}};
}

Result OperationEngine::add(const vector<string> &args) {
    i64 id = 0;
    i64 priority_value = 0;
    const Result first = integer(args[0], id);
    if (!first.ok) return first;
    const Result second = integer(args[4], priority_value);
    if (!second.ok) return second;
    if (priority_value < MIN_PRIORITY || priority_value > MAX_PRIORITY) {
        return Result{false, {BAD_ERR}};
    }
    const int priority = static_cast<int>(priority_value);
    if (!domain::note_fields_ok(args[1], args[2], args[3], priority)) {
        return Result{false, {BAD_ERR}};
    }
    const optional<Note> note = domain::make_note(id, args[1], args[2], args[3],
                                                  priority);
    if (!note.has_value()) {
        return Result{false, {RANGE_ERR}};
    }
    if (registry_.was_used(id)) {
        return Result{false, {"ERR EXISTS"}};
    }
    registry_.add(*note);
    journal_.record(JournalKind::Add, *note);
    const string line =
        "OK id=" + to_string(note->id) + " notebook=" + note->notebook +
        " title=" + note->title + " priority=" + to_string(note->priority) +
        " rev=1";
    return Result{true, {line}};
}

Result OperationEngine::edit(const vector<string> &args) {
    i64 id = 0;
    i64 priority_value = 0;
    const Result first = integer(args[0], id);
    if (!first.ok) return first;
    const Result second = integer(args[3], priority_value);
    if (!second.ok) return second;
    if (priority_value < MIN_PRIORITY || priority_value > MAX_PRIORITY) {
        return Result{false, {BAD_ERR}};
    }
    const int priority = static_cast<int>(priority_value);
    if (!domain::note_fields_ok("placeholder", args[1], args[2], priority)) {
        return Result{false, {BAD_ERR}};
    }
    const Note *old = registry_.get(id);
    if (old == nullptr) {
        return Result{false, {"ERR NOT_FOUND"}};
    }
    const optional<Note> updated =
        domain::edited_note(*old, args[1], args[2], priority);
    if (!updated.has_value()) {
        return Result{false, {RANGE_ERR}};
    }
    journal_.record(JournalKind::Edit, *old);
    registry_.replace(*updated);
    const string line = "OK id=" + to_string(updated->id) +
                        " priority=" + to_string(updated->priority) +
                        " rev=" + to_string(updated->rev);
    return Result{true, {line}};
}

Result OperationEngine::remove(const vector<string> &args) {
    i64 id = 0;
    const Result check = integer(args[0], id);
    if (!check.ok) return check;
    const Note *old = registry_.get(id);
    if (old == nullptr) {
        return Result{false, {"ERR NOT_FOUND"}};
    }
    const Note snapshot = *old;
    registry_.remove(id);
    journal_.record(JournalKind::Delete, snapshot);
    return Result{true, {"OK id=" + to_string(id) + " deleted=1"}};
}

Result OperationEngine::undo(const vector<string> &args) {
    i64 steps_value = 0;
    const Result check = integer(args[0], steps_value);
    if (!check.ok) return check;
    if (steps_value < MIN_STEPS || steps_value > MAX_STEPS) {
        return Result{false, {RANGE_ERR}};
    }
    const int steps = static_cast<int>(steps_value);
    if (!journal_.can_replay(steps)) {
        return Result{false, {"ERR EMPTY"}};
    }
    for (int count = 0; count < steps; ++count) {
        JournalEntry entry{JournalKind::Add, Note{}};
        if (!journal_.pop(entry)) break;
        if (entry.kind == JournalKind::Add) {
            registry_.remove(entry.note.id);
        } else if (entry.kind == JournalKind::Edit) {
            registry_.replace(entry.note);
        } else {
            registry_.restore(entry.note);
        }
    }
    return Result{true, {"OK undone=" + to_string(steps) +
                         " size=" + to_string(registry_.size())}};
}

}  // namespace engine
