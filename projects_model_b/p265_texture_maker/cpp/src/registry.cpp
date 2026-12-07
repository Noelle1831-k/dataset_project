#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(Texture texture) {
    if (items.find(texture.ident) != items.end()) return false;
    items.emplace(texture.ident, std::move(texture));
    ++created;
    return true;
}

bool Registry::has(const string& ident) const {
    return items.find(ident) != items.end();
}

Texture* Registry::get(const string& ident) {
    auto found = items.find(ident);
    if (found == items.end()) throw ProtocolError{Status::NotFound};
    return &found->second;
}

vector<Texture*> Registry::all() {
    vector<Texture*> result;
    for (auto& entry : items) result.push_back(&entry.second);
    sort(result.begin(), result.end(), [](Texture* left, Texture* right) {
        return left->ident < right->ident;
    });
    return result;
}
