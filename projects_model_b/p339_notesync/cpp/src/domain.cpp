#include "common.hpp"
using namespace std;
using namespace engine;

string engine::size_policy(i64 words) {
    if (words <= SHORT_LIMIT) {
        return "small";
    }
    if (words <= LONG_LIMIT) {
        return "medium";
    }
    return "large";
}

bool engine::is_active(const Note &note) {
    return note.status == ACTIVE;
}

Note engine::make_note(const string &note_id, const string &owner,
                       const string &tag, i64 words) {
    if (words < 0 || words > MAX_WORDS) {
        throw ProtocolError("RANGE");
    }
    Note note;
    note.note_id = note_id;
    note.owner = owner;
    note.tag = tag;
    note.words = words;
    note.version = 1;
    note.status = ACTIVE;
    return note;
}

void engine::add_collaborator(Note &note, const string &actor) {
    if (find(note.collaborators.begin(), note.collaborators.end(), actor) !=
        note.collaborators.end()) {
        throw ProtocolError("STATE");
    }
    if (note.collaborators.size() >= MAX_COLLABORATORS) {
        throw ProtocolError("STATE");
    }
    note.collaborators.push_back(actor);
}

string engine::collaborators_text(const Note &note) {
    if (note.collaborators.empty()) {
        return "-";
    }
    vector<string> ordered = note.collaborators;
    sort(ordered.begin(), ordered.end());
    string text;
    for (size_t index = 0; index < ordered.size(); ++index) {
        if (index != 0) {
            text += ",";
        }
        text += ordered[index];
    }
    return text;
}

void engine::assert_note(const Note &note) {
    if (note.version < 1 || note.words < 0 || note.words > MAX_WORDS ||
        note.collaborators.size() > MAX_COLLABORATORS) {
        throw ProtocolError("STATE");
    }
}
