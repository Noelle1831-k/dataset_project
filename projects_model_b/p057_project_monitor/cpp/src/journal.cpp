#include "common.hpp"
using namespace std;

namespace engine {

void Journal::recordRegister(const string &ident) {
    Entry entry;
    entry.kind = "register";
    entry.ident = ident;
    entries_.push_back(entry);
}

void Journal::recordSnapshot(const string &kind, const Project &project) {
    Entry entry;
    entry.kind = kind;
    entry.ident = project.ident;
    entry.project = project;
    entry.hasProject = true;
    entries_.push_back(entry);
}

Journal::Entry Journal::pop() {
    if (entries_.empty()) {
        fail("EMPTY");
    }
    Entry entry = entries_.back();
    entries_.pop_back();
    return entry;
}

size_t Journal::remaining() const {
    return entries_.size();
}

bool Journal::empty() const {
    return entries_.empty();
}

}  // namespace engine
