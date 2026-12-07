#include "app.hpp"

using namespace std;

int History::depth() const {
    return static_cast<int>(entries.size());
}

void History::push(const Entry &entry) {
    if (static_cast<int>(entries.size()) >= MAX_HISTORY) {
        entries.erase(entries.begin());
    }
    entries.push_back(entry);
}

bool History::pop(Entry &out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

void History::clear() {
    entries.clear();
}
