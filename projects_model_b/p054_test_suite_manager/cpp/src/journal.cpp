#include "common.hpp"

using namespace std;

namespace engine {

Journal::Journal(i64 capacity) : limit(capacity) {}

void Journal::push(const map<string, TestCase> &snapshot) {
    states.push_back(snapshot);
    while (static_cast<i64>(states.size()) > 4 * limit) {
        states.pop_front();
    }
}

size_t Journal::length() const {
    return states.size();
}

bool Journal::empty() const {
    return states.empty();
}

map<string, TestCase> Journal::rewind(i64 steps) {
    size_t index = states.size() - static_cast<size_t>(steps);
    map<string, TestCase> target = states[index];
    states.erase(states.begin() + static_cast<long>(index), states.end());
    return target;
}

}  // namespace engine
