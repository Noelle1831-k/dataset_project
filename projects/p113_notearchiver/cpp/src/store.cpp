#include "app.hpp"
using namespace std;

void initApp(App &app) {
    app.state.notes.clear();
    app.history.snapshots.clear();
}

Note *findNote(State &state, int noteId) {
    for (Note &note : state.notes) {
        if (note.id == noteId) {
            return &note;
        }
    }
    return nullptr;
}

bool hasTag(const Note &note, const string &tag) {
    for (const string &existing : note.tags) {
        if (existing == tag) {
            return true;
        }
    }
    return false;
}

Note makeNote(int noteId, const string &notebook, int score, const string &tag) {
    Note note;
    note.id = noteId;
    note.notebook = notebook;
    note.score = score;
    note.tags.push_back(tag);
    note.archived = false;
    return note;
}

vector<Note *> notesInNotebook(State &state, const string &notebook) {
    vector<Note *> result;
    for (Note &note : state.notes) {
        if (note.notebook == notebook) {
            result.push_back(&note);
        }
    }
    return result;
}
