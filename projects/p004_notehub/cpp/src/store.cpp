#include "app.hpp"

std::string Note::render() const {
    std::ostringstream out;
    out << "NOTE " << id << " " << title << " " << lang << " "
        << topic << " " << score << " " << lines;
    return out.str();
}

Store::Store() : capacity(STORE_CAPACITY) {
}

bool Store::has(const std::string &ident) const {
    return notes.find(ident) != notes.end();
}

Note *Store::get(const std::string &ident) {
    std::map<std::string, Note>::iterator it = notes.find(ident);
    if (it == notes.end()) {
        return NULL;
    }
    return &it->second;
}

const Note *Store::get(const std::string &ident) const {
    std::map<std::string, Note>::const_iterator it = notes.find(ident);
    if (it == notes.end()) {
        return NULL;
    }
    return &it->second;
}

int Store::count() const {
    return static_cast<int>(notes.size());
}

std::string Store::add(const Note &note) {
    if (has(note.id)) {
        return "EXISTS";
    }
    if (count() >= capacity) {
        return "CAPACITY";
    }
    notes[note.id] = note;
    return "";
}

bool Store::remove(const std::string &ident, Note &out) {
    std::map<std::string, Note>::iterator it = notes.find(ident);
    if (it == notes.end()) {
        return false;
    }
    out = it->second;
    notes.erase(it);
    return true;
}

std::vector<Note> Store::ordered() const {
    std::vector<Note> result;
    std::map<std::string, Note>::const_iterator it = notes.begin();
    while (it != notes.end()) {
        result.push_back(it->second);
        ++it;
    }
    return result;
}

std::map<std::string, int> Store::languageCounts() const {
    std::map<std::string, int> counts;
    for (std::size_t i = 0; i < LANGS.size(); ++i) {
        counts[LANGS[i]] = 0;
    }
    std::map<std::string, Note>::const_iterator it = notes.begin();
    while (it != notes.end()) {
        if (counts.find(it->second.lang) != counts.end()) {
            counts[it->second.lang] += 1;
        }
        ++it;
    }
    return counts;
}
