#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Registry::add(const Character &character) {
    auto result = chars.emplace(character.id, character);
    if (!result.second) return false;
    ++createdTotal;
    return true;
}

const Character *Registry::get(const string &id) const {
    auto found = chars.find(id);
    return found == chars.end() ? nullptr : &found->second;
}

Character *Registry::find(const string &id) {
    auto found = chars.find(id);
    return found == chars.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &id) {
    auto found = chars.find(id);
    if (found == chars.end()) return false;
    chars.erase(found);
    ++removedTotal;
    return true;
}

vector<Character> Registry::all() const {
    vector<Character> rows;
    rows.reserve(chars.size());
    for (const auto &entry : chars) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), [](const Character &left, const Character &right) {
        return left.id < right.id;
    });
    return rows;
}

size_t Registry::count() const { return chars.size(); }

unordered_map<string, Character> Registry::snapshot() const {
    unordered_map<string, Character> copy;
    for (const auto &entry : chars) copy.emplace(entry.first, entry.second.clone());
    return copy;
}

void Registry::restore(const unordered_map<string, Character> &snapshotState) {
    chars.clear();
    for (const auto &entry : snapshotState) chars.emplace(entry.first, entry.second.clone());
}

} // namespace engine
