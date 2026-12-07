#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

Pet *Game::find(const string &petId) {
    for (size_t i = 0; i < pets.size(); i += 1) {
        if (pets[i].petId == petId) {
            return &pets[i];
        }
    }
    return nullptr;
}

const Pet *Game::find(const string &petId) const {
    for (size_t i = 0; i < pets.size(); i += 1) {
        if (pets[i].petId == petId) {
            return &pets[i];
        }
    }
    return nullptr;
}

bool Game::hasRoom() const {
    return pets.size() < static_cast<size_t>(MAX_PETS);
}

void Game::insert(const Pet &pet) {
    pets.push_back(pet);
}

vector<Pet *> Game::mutablePets() {
    vector<Pet *> result;
    for (size_t i = 0; i < pets.size(); i += 1) {
        result.push_back(&pets[i]);
    }
    return result;
}

vector<const Pet *> Game::view() const {
    vector<const Pet *> result;
    for (size_t i = 0; i < pets.size(); i += 1) {
        result.push_back(&pets[i]);
    }
    return result;
}

Snapshot Game::capture() const {
    Snapshot snapshot;
    snapshot.pets = pets;
    return snapshot;
}

void Game::restore(const Snapshot &snapshot) {
    pets = snapshot.pets;
}
