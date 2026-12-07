#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
void Journal::push(const Registry &state, const string &label, int at) {
    entries.push_back(Snapshot{state, label, at});
    trim();
}

bool Journal::empty() const {
    return entries.empty();
}

bool Journal::pop(Snapshot &out) {
    if (empty()) return false;
    out = entries.back();
    entries.pop_back();
    return true;
}

void Journal::trim() {
    while (static_cast<int>(entries.size()) > HISTORY_DEPTH) entries.pop_front();
}

int Journal::depth() const {
    return static_cast<int>(entries.size());
}
}
