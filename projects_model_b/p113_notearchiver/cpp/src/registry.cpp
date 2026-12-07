#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Note &note) {
    if (notes_.count(note.nid) > 0) {
        return false;
    }
    if (std::find(order_.begin(), order_.end(), note.nid) == order_.end()) {
        order_.push_back(note.nid);
    }
    books_[note.book] += 1;
    notes_.emplace(note.nid, note);
    return true;
}

void Registry::put(const Note &note) {
    auto it = notes_.find(note.nid);
    if (it == notes_.end()) {
        if (std::find(order_.begin(), order_.end(), note.nid) == order_.end()) {
            order_.push_back(note.nid);
        }
        books_[note.book] += 1;
    } else if (it->second.book != note.book) {
        books_[it->second.book] -= 1;
        books_[note.book] += 1;
    }
    notes_[note.nid] = note;
}

bool Registry::drop(const string &nid) {
    auto it = notes_.find(nid);
    if (it == notes_.end()) {
        return false;
    }
    books_[it->second.book] -= 1;
    notes_.erase(it);
    if (!order_.empty() && order_.back() == nid) {
        order_.pop_back();
    }
    return true;
}

Note *Registry::get(const string &nid) {
    auto it = notes_.find(nid);
    return it == notes_.end() ? nullptr : &it->second;
}

const Note *Registry::find(const string &nid) const {
    auto it = notes_.find(nid);
    return it == notes_.end() ? nullptr : &it->second;
}

bool Registry::has(const string &nid) const {
    return notes_.count(nid) > 0;
}

vector<Note> Registry::all_notes() const {
    vector<Note> live;
    for (size_t i = 0; i < order_.size(); ++i) {
        auto it = notes_.find(order_[i]);
        if (it != notes_.end()) {
            live.push_back(it->second);
        }
    }
    return live;
}

int Registry::size() const {
    return static_cast<int>(notes_.size());
}

int Registry::count_status(const string &status) const {
    int total = 0;
    for (auto it = notes_.begin(); it != notes_.end(); ++it) {
        if (it->second.status == status) {
            total += 1;
        }
    }
    return total;
}

int Registry::book_size(const string &book) const {
    auto it = books_.find(book);
    return it == books_.end() ? 0 : it->second;
}
