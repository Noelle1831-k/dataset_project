#include "common.hpp"

using namespace std;
using namespace engine;

i64 Registry::touch() {
    rev += 1;
    return rev;
}

bool Registry::name_taken(const string& name) const {
    return names.find(name) != names.end();
}

Notebook* Registry::add_notebook(const string& name, const string& visibility) {
    Notebook nb;
    nb.id = next_nb;
    next_nb += 1;
    nb.name = name;
    nb.visibility = visibility;
    notebooks[nb.id] = nb;
    names[name] = nb.id;
    return &notebooks[nb.id];
}

Notebook* Registry::notebook(i64 id) {
    auto it = notebooks.find(id);
    return it == notebooks.end() ? nullptr : &it->second;
}

Note* Registry::add_note(i64 nb_id, const string& title,
                         const vector<string>& tags, i64 words, i64 pinned) {
    Note note;
    note.id = next_note;
    next_note += 1;
    note.nb = nb_id;
    note.title = title;
    note.tags = tags;
    note.words = words;
    note.pinned = pinned;
    note.rev = 1;
    notes[note.id] = note;
    notebooks[nb_id].notes.push_back(note.id);
    return &notes[note.id];
}

Note* Registry::note(i64 id) {
    auto it = notes.find(id);
    return it == notes.end() ? nullptr : &it->second;
}

vector<Note*> Registry::notes_in(i64 nb_id) {
    vector<Note*> rows;
    auto nb = notebooks.find(nb_id);
    if (nb == notebooks.end()) {
        return rows;
    }
    vector<i64> ids = nb->second.notes;
    sort(ids.begin(), ids.end());
    for (i64 id : ids) {
        auto it = notes.find(id);
        if (it != notes.end()) {
            rows.push_back(&it->second);
        }
    }
    return rows;
}

vector<Note*> Registry::live_notes() {
    vector<Note*> rows;
    for (auto& item : notes) {
        rows.push_back(&item.second);
    }
    return rows;
}

bool Registry::delete_note(i64 id) {
    auto it = notes.find(id);
    if (it == notes.end()) {
        return false;
    }
    i64 owner = it->second.nb;
    notes.erase(it);
    auto nb = notebooks.find(owner);
    if (nb != notebooks.end()) {
        auto& links = nb->second.notes;
        links.erase(remove(links.begin(), links.end(), id), links.end());
    }
    return true;
}

void Registry::restore_note(const Note& note) {
    notes[note.id] = note;
    auto nb = notebooks.find(note.nb);
    if (nb == notebooks.end()) {
        return;
    }
    auto& links = nb->second.notes;
    if (find(links.begin(), links.end(), note.id) == links.end()) {
        links.push_back(note.id);
        sort(links.begin(), links.end());
    }
}

void Registry::drop_notebook(i64 id) {
    auto nb = notebooks.find(id);
    if (nb == notebooks.end()) {
        return;
    }
    for (i64 note_id : nb->second.notes) {
        notes.erase(note_id);
    }
    names.erase(nb->second.name);
    notebooks.erase(nb);
}
