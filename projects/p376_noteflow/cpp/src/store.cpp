#include "app.hpp"

void store_init(App &app) {
    app.notes.clear();
    app.links.clear();
    app.history.clear();
}

bool has_note(const App &app, const std::string &note_id) {
    return app.notes.find(note_id) != app.notes.end();
}

const Note *get_note(const App &app, const std::string &note_id) {
    auto iter = app.notes.find(note_id);
    if (iter == app.notes.end()) {
        return nullptr;
    }
    return &iter->second;
}

void add_note_raw(App &app, const Note &note) {
    app.notes[note.id] = note;
    if (app.links.find(note.id) == app.links.end()) {
        app.links[note.id] = std::set<std::string>();
    }
}

void remove_note_raw(App &app, const std::string &note_id) {
    auto links_iter = app.links.find(note_id);
    if (links_iter != app.links.end()) {
        for (const std::string &other : links_iter->second) {
            auto other_iter = app.links.find(other);
            if (other_iter != app.links.end()) {
                other_iter->second.erase(note_id);
            }
        }
    }
    app.links.erase(note_id);
    app.notes.erase(note_id);
}

void set_link_raw(App &app, const std::string &first,
                  const std::string &second, int mode) {
    if (app.links.find(first) == app.links.end()) {
        app.links[first] = std::set<std::string>();
    }
    if (app.links.find(second) == app.links.end()) {
        app.links[second] = std::set<std::string>();
    }
    if (mode == 1) {
        app.links[first].insert(second);
        app.links[second].insert(first);
    } else {
        app.links[first].erase(second);
        app.links[second].erase(first);
    }
}

bool are_linked(const App &app, const std::string &first,
                const std::string &second) {
    auto iter = app.links.find(first);
    if (iter == app.links.end()) {
        return false;
    }
    return iter->second.find(second) != iter->second.end();
}

std::vector<std::string> neighbors(const App &app, const std::string &note_id) {
    std::vector<std::string> result;
    auto iter = app.links.find(note_id);
    if (iter == app.links.end()) {
        return result;
    }
    for (const std::string &other : iter->second) {
        result.push_back(other);
    }
    return result;
}

int degree(const App &app, const std::string &note_id) {
    auto iter = app.links.find(note_id);
    if (iter == app.links.end()) {
        return 0;
    }
    return static_cast<int>(iter->second.size());
}

int note_count(const App &app) {
    return static_cast<int>(app.notes.size());
}

int edge_count(const App &app) {
    int total = 0;
    for (const auto &entry : app.notes) {
        total += degree(app, entry.first);
    }
    return total / 2;
}

std::vector<std::string> sorted_ids(const App &app) {
    std::vector<std::string> ids;
    for (const auto &entry : app.notes) {
        ids.push_back(entry.first);
    }
    return ids;
}

std::vector<Note> all_notes(const App &app) {
    std::vector<Note> notes;
    for (const auto &entry : app.notes) {
        notes.push_back(entry.second);
    }
    return notes;
}
