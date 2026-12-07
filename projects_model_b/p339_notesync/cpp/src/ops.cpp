#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::create(const string &note_id, const string &owner,
                               i64 words, const string &tag) {
    if (registry_.contains(note_id)) {
        throw ProtocolError("EXISTS");
    }
    Note note = make_note(note_id, owner, tag, words);
    registry_.add(note);
    journal_.record(note, owner, "create");
    return "OK CREATE id=" + note_id + " version=1 size=" + size_policy(words);
}

string OperationEngine::edit(const string &note_id, i64 delta,
                             const string &actor) {
    Note &note = registry_.lookup(note_id);
    if (delta == 0) {
        throw ProtocolError("STATE");
    }
    i64 target = note.words + delta;
    if (target < 0 || target > MAX_WORDS) {
        throw ProtocolError("RANGE");
    }
    registry_.set_content(note, target, note.tag, note.owner);
    note.version += 1;
    journal_.record(note, actor, "edit");
    return "OK EDIT id=" + note_id + " version=" + to_string(note.version) +
        " words=" + to_string(target) + " delta=" + to_string(delta) +
        " size=" + size_policy(target);
}

string OperationEngine::share(const string &note_id, const string &actor) {
    Note &note = registry_.lookup(note_id);
    add_collaborator(note, actor);
    journal_.event(note, "share");
    return "OK SHARE id=" + note_id + " collaborators=" +
        to_string(note.collaborators.size());
}

string OperationEngine::remove(const string &note_id) {
    Note &note = registry_.lookup(note_id);
    registry_.tombstone(note);
    journal_.event(note, "remove");
    return "OK REMOVE id=" + note_id + " revisions=" +
        to_string(journal_.count(note_id));
}

string OperationEngine::restore(const string &note_id, i64 version) {
    Note &note = registry_.lookup(note_id, true);
    Revision old = journal_.select_revision(note, version);
    bool was_deleted = !is_active(note);
    if (was_deleted) {
        note.words = old.words;
        note.tag = old.tag;
        note.owner = old.owner;
        note.collaborators = old.collaborators;
        note.status = ACTIVE;
        registry_.revive(note);
    } else {
        registry_.set_content(note, old.words, old.tag, old.owner);
        note.collaborators = old.collaborators;
    }
    note.version += 1;
    journal_.record(note, old.actor, "restore");
    return "OK RESTORE id=" + note_id + " version=" + to_string(note.version) +
        " from=" + to_string(version) + " words=" + to_string(note.words);
}
