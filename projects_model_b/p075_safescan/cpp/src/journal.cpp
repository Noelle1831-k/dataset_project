#include "common.hpp"

using namespace std;

namespace engine {

size_t Journal::depth() const {
    return stack_.size();
}

void Journal::record(const vector<Record> &snap) {
    stack_.push_back(snap);
    if (stack_.size() > MAX_JOURNAL) {
        stack_.pop_front();
    }
}

bool Journal::rewind(int steps, vector<Record> &out) {
    if (steps < 1 || static_cast<size_t>(steps) > stack_.size()) {
        return false;
    }
    size_t index = stack_.size() - static_cast<size_t>(steps);
    out = stack_[index];
    stack_.erase(stack_.begin() + static_cast<long>(index), stack_.end());
    return true;
}

}
