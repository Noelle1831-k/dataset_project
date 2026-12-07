#include "app.hpp"

vector<string> cmd_nb(Store &state, const vector<string> &args) {
    if (args.size() != 3) {
        return {"ERR SYNTAX"};
    }
    int capacity = 0;
    if (!is_ident(args[0], MAX_ID_LEN) || !is_ident(args[1], MAX_TITLE_LEN)
            || !parse_int(args[2], 1, 200, capacity)) {
        return {"ERR ARG"};
    }
    if (state.get_notebook(args[0]) != nullptr) {
        return {"ERR DUP"};
    }
    if ((int)state.notebooks.size() >= MAX_NOTEBOOKS) {
        return {"ERR CAP"};
    }
    Notebook notebook;
    notebook.nb_id = args[0];
    notebook.name = args[1];
    notebook.capacity = capacity;
    notebook.note_count = 0;
    state.add_notebook(notebook);
    state.rev += 1;
    return {"OK NB " + args[0] + " " + to_string(capacity)};
}

vector<string> cmd_note(Store &state, History &history, const vector<string> &args) {
    if (args.size() != 6) {
        return {"ERR SYNTAX"};
    }
    int body_len = 0;
    int score = 0;
    vector<string> tags;
    if (!is_ident(args[1], MAX_ID_LEN) || !is_ident(args[2], MAX_TITLE_LEN)) {
        return {"ERR ARG"};
    }
    if (!parse_int(args[3], 0, 100000, body_len) || !parse_int(args[4], 0, 1000, score)
            || !parse_tags(args[5], tags)) {
        return {"ERR ARG"};
    }
    Notebook *notebook = state.get_notebook(args[0]);
    if (notebook == nullptr) {
        return {"ERR NOENT"};
    }
    if (state.has_note(args[1])) {
        return {"ERR DUP"};
    }
    if (notebook->note_count >= notebook->capacity) {
        return {"ERR CAP"};
    }
    if (history.is_full()) {
        return {"ERR CAP"};
    }
    Note note;
    note.note_id = args[1];
    note.nb_id = args[0];
    note.title = args[2];
    note.body_len = body_len;
    note.score = score;
    note.tags = tags;
    note.synced = false;
    note.alive = true;
    state.add_note(note);
    history.push_create(note);
    state.rev += 1;
    return {"OK NOTE " + note.note_id + " " + note.nb_id + " "
            + to_string(notebook->note_count)};
}

vector<string> cmd_edit(Store &state, History &history, const vector<string> &args) {
    if (args.size() != 4) {
        return {"ERR SYNTAX"};
    }
    int body_len = 0;
    int score = 0;
    vector<string> tags;
    if (!is_ident(args[0], MAX_ID_LEN)) {
        return {"ERR ARG"};
    }
    if (!parse_int(args[1], 0, 100000, body_len) || !parse_int(args[2], 0, 1000, score)
            || !parse_tags(args[3], tags)) {
        return {"ERR ARG"};
    }
    Note *note = state.get_note(args[0]);
    if (note == nullptr) {
        return {"ERR NOENT"};
    }
    if (history.is_full()) {
        return {"ERR CAP"};
    }
    Note before = *note;
    note->body_len = body_len;
    note->score = score;
    note->tags = tags;
    note->synced = false;
    history.push_edit(before);
    state.rev += 1;
    return {"OK EDIT " + args[0] + " " + to_string(body_len) + " "
            + to_string(score) + " " + to_string((int)tags.size())};
}

vector<string> cmd_del(Store &state, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    if (!is_ident(args[0], MAX_ID_LEN)) {
        return {"ERR ARG"};
    }
    Note *note = state.get_note(args[0]);
    if (note == nullptr) {
        return {"ERR NOENT"};
    }
    if (history.is_full()) {
        return {"ERR CAP"};
    }
    Note before = *note;
    Notebook *notebook = state.get_notebook(note->nb_id);
    state.remove_note(args[0]);
    history.push_delete(before);
    state.rev += 1;
    int remaining = notebook == nullptr ? 0 : notebook->note_count;
    return {"OK DEL " + args[0] + " " + to_string(remaining)};
}

#include "app.hpp"

vector<string> cmd_undo(Store &state, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int count = 0;
    if (!parse_int(args[0], 1, 1000, count)) {
        return {"ERR ARG"};
    }
    if (count > history.depth()) {
        return {"ERR UNDO"};
    }
    history.undo(count, state);
    return {"OK UNDO " + to_string(count) + " " + to_string(state.rev)};
}

vector<string> cmd_sync(Store &state, const vector<string> &args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    int dirty = 0;
    vector<Note *> notes = state.alive_notes();
    for (size_t i = 0; i < notes.size(); i++) {
        if (!notes[i]->synced) {
            dirty += 1;
            notes[i]->synced = true;
        }
    }
    state.rev += 1;
    int total = state.total_bytes();
    return {"SYNC rev=" + to_string(state.rev) + " dirty=" + to_string(dirty)
            + " bytes=" + to_string(total) + " notes=" + to_string((int)notes.size())};
}
