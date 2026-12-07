#include "common.hpp"
using namespace std;
using namespace engine;

Article* Registry::get(const string& id) {
    auto found = items.find(id);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::add(const Article& article) {
    if (items.count(article.id) != 0) return false;
    Article stored = article;
    stored.seq = next_seq;
    next_seq += 1;
    items.emplace(stored.id, stored);
    return true;
}

bool Registry::remove(const string& id) {
    return items.erase(id) > 0;
}

vector<Article> Registry::values() const {
    vector<Article> result;
    result.reserve(items.size());
    for (const auto& entry : items) result.push_back(entry.second);
    return result;
}

RegistryState Registry::snapshot() const {
    RegistryState state;
    state.items = items;
    state.next_seq = next_seq;
    return state;
}

void Registry::restore(const RegistryState& state) {
    items = state.items;
    next_seq = state.next_seq;
}

size_t Registry::count() const {
    return items.size();
}
