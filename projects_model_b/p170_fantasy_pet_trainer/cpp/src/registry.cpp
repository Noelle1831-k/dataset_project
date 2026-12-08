#include "common.hpp"

using namespace std;
using namespace engine;

int Registry::count() const {
    return static_cast<int>(pets_.size());
}

bool Registry::contains(const string& petId) const {
    return pets_.find(petId) != pets_.end();
}

const Pet* Registry::find(const string& petId) const {
    auto found = pets_.find(petId);
    if (found == pets_.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::add(const Pet& pet) {
    if (pet.id.empty() || contains(pet.id) || count() >= REGISTRY_CAP) {
        return false;
    }
    pets_.emplace(pet.id, pet);
    return true;
}

bool Registry::replace(const Pet& pet) {
    auto found = pets_.find(pet.id);
    if (found == pets_.end()) {
        return false;
    }
    found->second = pet;
    return true;
}

bool Registry::remove(const string& petId) {
    return pets_.erase(petId) > 0;
}

vector<Pet> Registry::allPets() const {
    vector<Pet> result;
    result.reserve(pets_.size());
    for (const auto& entry : pets_) {
        result.push_back(entry.second);
    }
    return result;
}

i64 Registry::totalSum() const {
    i64 total = 0;
    for (const auto& entry : pets_) {
        total += entry.second.total();
    }
    return total;
}

unordered_map<string, Pet> Registry::snapshot() const {
    return pets_;
}

void Registry::restore(const unordered_map<string, Pet>& state) {
    pets_ = state;
}
