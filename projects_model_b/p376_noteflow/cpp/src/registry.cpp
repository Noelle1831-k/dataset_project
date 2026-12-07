#include "common.hpp"
using namespace std;
using namespace engine;

Note *Registry::get_any(const string &ident) {
    auto found = notes.find(ident);
    return found == notes.end() ? nullptr : &found->second;
}

const Note *Registry::get_any(const string &ident) const {
    auto found = notes.find(ident);
    return found == notes.end() ? nullptr : &found->second;
}

Note *Registry::get_active(const string &ident) {
    Note *note = get_any(ident);
    return note != nullptr && note->active ? note : nullptr;
}

const Note *Registry::get_active(const string &ident) const {
    const Note *note = get_any(ident);
    return note != nullptr && note->active ? note : nullptr;
}

void Registry::add(const Note &note) {
    if (notes.find(note.ident) != notes.end()) fail(Status::BadArg, "EXISTS");
    notes.emplace(note.ident, note);
}

vector<Note> Registry::active_notes() const {
    vector<Note> rows;
    for (const auto &entry : notes) {
        if (entry.second.active) rows.push_back(entry.second);
    }
    return rows;
}

int Registry::active_count() const {
    int total = 0;
    for (const auto &entry : notes) {
        if (entry.second.active) total += 1;
    }
    return total;
}

void Registry::add_link(const string &source, const string &target) {
    pair<string, string> edge(source, target);
    if (links.find(edge) != links.end()) fail(Status::BadArg, "LINK_EXISTS");
    links.insert(edge);
}

bool Registry::has_link(const string &source, const string &target) const {
    return links.find(make_pair(source, target)) != links.end();
}

pair<int, int> Registry::degrees(const string &ident) const {
    int outgoing = 0;
    int incoming = 0;
    for (const auto &edge : links) {
        if (edge.first == ident && get_active(edge.second) != nullptr) outgoing += 1;
        if (edge.second == ident && get_active(edge.first) != nullptr) incoming += 1;
    }
    return make_pair(outgoing, incoming);
}

bool Registry::linked(const string &ident) const {
    pair<int, int> degree = degrees(ident);
    return degree.first + degree.second > 0;
}

Registry Registry::snapshot() const {
    return *this;
}
