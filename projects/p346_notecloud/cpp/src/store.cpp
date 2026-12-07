#include "app.hpp"

Store::Store() : rev(0) {}

int Store::notebook_index(const string &id) {
    for (size_t i = 0; i < notebooks.size(); i++) {
        if (notebooks[i].nb_id == id) {
            return (int)i;
        }
    }
    return -1;
}

Notebook *Store::get_notebook(const string &id) {
    int index = notebook_index(id);
    if (index < 0) {
        return nullptr;
    }
    return &notebooks[index];
}

bool Store::has_note(const string &id) {
    return note_index(id) >= 0;
}

int Store::note_index(const string &id) {
    for (size_t i = 0; i < notes.size(); i++) {
        if (notes[i].note_id == id) {
            return (int)i;
        }
    }
    return -1;
}

Note *Store::get_note(const string &id) {
    int index = note_index(id);
    if (index < 0 || !notes[index].alive) {
        return nullptr;
    }
    return &notes[index];
}

void Store::add_notebook(const Notebook &notebook) {
    notebooks.push_back(notebook);
}

void Store::add_note(const Note &note) {
    notes.push_back(note);
    Notebook *notebook = get_notebook(note.nb_id);
    if (notebook != nullptr) {
        notebook->note_count += 1;
    }
}

Note *Store::remove_note(const string &id) {
    int index = note_index(id);
    if (index < 0 || !notes[index].alive) {
        return nullptr;
    }
    notes[index].alive = false;
    Note *note = &notes[index];
    Notebook *notebook = get_notebook(note->nb_id);
    if (notebook != nullptr) {
        notebook->note_count -= 1;
    }
    return note;
}

void Store::restore_note(const Note &note) {
    int index = note_index(note.note_id);
    if (index < 0) {
        notes.push_back(note);
    } else {
        notes[index] = note;
    }
    Notebook *notebook = get_notebook(note.nb_id);
    if (notebook != nullptr) {
        notebook->note_count += 1;
    }
}

void Store::restore_fields(Note *note, const Note &snap) {
    note->body_len = snap.body_len;
    note->score = snap.score;
    note->tags = snap.tags;
    note->synced = snap.synced;
}

vector<Note *> Store::alive_notes() {
    vector<Note *> result;
    for (size_t i = 0; i < notes.size(); i++) {
        if (notes[i].alive) {
            result.push_back(&notes[i]);
        }
    }
    return result;
}

int Store::total_bytes() {
    int total = 0;
    for (size_t i = 0; i < notes.size(); i++) {
        if (notes[i].alive) {
            total += notes[i].body_len;
        }
    }
    return total;
}
