#include "common.hpp"
using namespace std;
using namespace engine;
Journal::Journal(Registry &registry) : registry_(registry) {
    states_.push_back(registry_.snapshot());
}
int Journal::commit(const string &action) {
    states_.push_back(registry_.snapshot());
    entries_.push_back(action);
    return depth();
}
int Journal::rollback(int steps) {
    if (steps < 1 || steps > depth()) throw Error("ERR_NO_HISTORY");
    states_.erase(states_.end() - steps, states_.end());
    entries_.erase(entries_.end() - steps, entries_.end());
    registry_.restore(states_.back());
    return depth();
}
int Journal::depth() const { return static_cast<int>(entries_.size()); }
vector<string> Journal::history() const { return entries_; }
