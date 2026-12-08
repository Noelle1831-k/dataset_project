#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::clear() {
    stack.clear();
}

void Journal::record(const Snapshot &snapshot) {
    stack.push_back(snapshot);
}

int Journal::depth() const {
    return static_cast<int>(stack.size());
}

bool Journal::rollback(int steps, Snapshot &chosen, int &applied) {
    if (stack.empty()) {
        return false;
    }
    applied = 0;
    while (applied < steps && !stack.empty()) {
        chosen = stack.back();
        stack.pop_back();
        ++applied;
    }
    return true;
}
