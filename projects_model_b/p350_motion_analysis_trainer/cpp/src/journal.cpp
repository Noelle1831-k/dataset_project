#include "common.hpp"

namespace engine {
using namespace std;

void Journal::record(const string &command, const vector<string> &args) {
    string entry = command;
    for (const string &arg : args) {
        entry.push_back(' ');
        entry += arg;
    }
    entries_.push_back(entry);
}

size_t Journal::size() const {
    return entries_.size();
}

size_t Journal::truncate(size_t count) {
    if (count < 1 || count > entries_.size()) {
        throw EngineError("ROLLBACK_RANGE");
    }
    entries_.resize(entries_.size() - count);
    return entries_.size();
}

vector<string> Journal::snapshot() const {
    return entries_;
}

string Journal::lastEntry() const {
    if (entries_.empty()) {
        return string();
    }
    return entries_.back();
}

}  // namespace engine
