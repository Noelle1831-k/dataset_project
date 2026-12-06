#include "app.hpp"
using namespace std;

string mutateAdd(App &app, int noteId, const string &notebook, int score,
                 const string &tag) {
    if (findNote(app.state, noteId) != nullptr) {
        return "DUP_ID";
    }
    if (static_cast<int>(app.state.notes.size()) >= MAX_NOTES) {
        return "FULL";
    }
    pushHistory(app);
    app.state.notes.push_back(makeNote(noteId, notebook, score, tag));
    return "";
}

string mutateArchive(App &app, int noteId) {
    Note *note = findNote(app.state, noteId);
    if (note == nullptr) {
        return "NO_ID";
    }
    if (note->archived) {
        return "STATE";
    }
    pushHistory(app);
    note->archived = true;
    return "";
}

string mutateRestore(App &app, int noteId) {
    Note *note = findNote(app.state, noteId);
    if (note == nullptr) {
        return "NO_ID";
    }
    if (!note->archived) {
        return "STATE";
    }
    pushHistory(app);
    note->archived = false;
    return "";
}

string mutateTag(App &app, int noteId, const string &tag) {
    Note *note = findNote(app.state, noteId);
    if (note == nullptr) {
        return "NO_ID";
    }
    if (hasTag(*note, tag)) {
        return "DUP_TAG";
    }
    if (static_cast<int>(note->tags.size()) >= MAX_TAGS) {
        return "TAG_LIMIT";
    }
    pushHistory(app);
    note->tags.push_back(tag);
    return "";
}
