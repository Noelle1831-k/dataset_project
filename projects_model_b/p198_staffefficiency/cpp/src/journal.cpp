#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit) {}

void Journal::record(const vector<Employee> &snapshot) {
    entries_.push_back(snapshot);
    if (entries_.size() > limit_) {
        entries_.pop_front();
    }
}

size_t Journal::depth() const {
    return entries_.size();
}

int Journal::restore(Registry &registry, int steps) {
    int available = static_cast<int>(entries_.size());
    int actual = min(steps, available);
    for (int index = 0; index < actual; ++index) {
        registry.restore(entries_.back());
        entries_.pop_back();
    }
    return actual;
}
