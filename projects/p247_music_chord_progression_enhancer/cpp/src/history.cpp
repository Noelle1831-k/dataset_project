// LIFO undo stack holding inverse snapshots for every mutation.

#include "app.hpp"

int History::depth() const {
    return (int)stack.size();
}

void History::clear() {
    stack.clear();
}

void History::recordLoad(const std::string &pid) {
    if ((int)stack.size() >= MAX_HISTORY) {
        stack.erase(stack.begin());
    }
    HistEntry entry;
    entry.kind = "load";
    entry.id = pid;
    stack.push_back(entry);
}

void History::recordEdit(const std::string &pid, const std::vector<Chord> &chords) {
    if ((int)stack.size() >= MAX_HISTORY) {
        stack.erase(stack.begin());
    }
    HistEntry entry;
    entry.kind = "edit";
    entry.id = pid;
    entry.chords = chords;
    stack.push_back(entry);
}

std::string History::undo(Store &store) {
    if (stack.empty()) {
        return "";
    }
    HistEntry entry = stack.back();
    stack.pop_back();
    if (entry.kind == "load") {
        store.remove(entry.id);
        return "LOAD " + entry.id;
    }
    if (store.setChords(entry.id, entry.chords)) {
        return "EDIT " + entry.id;
    }
    return "";
}
