#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::exists(const string &loop_id) const {
    return loops_.find(loop_id) != loops_.end();
}

const Loop *Registry::get(const string &loop_id) const {
    auto found = loops_.find(loop_id);
    return found == loops_.end() ? nullptr : &found->second;
}

Loop *Registry::get_mutable(const string &loop_id) {
    auto found = loops_.find(loop_id);
    return found == loops_.end() ? nullptr : &found->second;
}

void Registry::insert(const Loop &loop) {
    loops_[loop.id] = loop;
}

void Registry::replace(const Loop &loop) {
    loops_[loop.id] = loop;
}

vector<const Loop *> Registry::all_loops() const {
    vector<const Loop *> result;
    for (const auto &entry : loops_) {
        result.push_back(&entry.second);
    }
    return result;
}

size_t Registry::loop_count() const {
    return loops_.size();
}

int Registry::chord_count() const {
    int total = 0;
    for (const auto &entry : loops_) {
        total += static_cast<int>(entry.second.chords.size());
    }
    return total;
}
