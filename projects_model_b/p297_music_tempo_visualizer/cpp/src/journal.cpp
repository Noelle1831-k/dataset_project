#include "common.hpp"

namespace engine {
using namespace std;

void Journal::record(const string& id, int bar, i64 old_value) {
    undo[id].push_back(make_pair(bar, old_value));
}

bool Journal::has_undo(const string& id) const {
    auto it = undo.find(id);
    return it != undo.end() && !it->second.empty();
}

bool Journal::pop(const string& id, int& bar, i64& old_value) {
    auto it = undo.find(id);
    if (it == undo.end() || it->second.empty()) {
        return false;
    }
    pair<int, i64> entry = it->second.back();
    it->second.pop_back();
    bar = entry.first;
    old_value = entry.second;
    return true;
}

void Journal::clear(const string& id) {
    undo.erase(id);
}
}
