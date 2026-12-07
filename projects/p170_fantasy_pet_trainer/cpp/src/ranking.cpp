#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int overallScore(const Pet &pet) {
    int skillTotal = pet.fly + pet.race + pet.battle;
    int base = 2 * skillTotal + 3 * pet.power + 2 * pet.speed + 2 * pet.wisdom;
    return base + 8 * pet.wins - 4 * pet.losses;
}

int contestScore(const Pet &pet, const string &mode) {
    int common = 3 * pet.wins - 2 * pet.losses + pet.energy / 10;
    if (mode == "fly") {
        return 4 * pet.fly + 2 * pet.wisdom + pet.speed + common;
    }
    if (mode == "race") {
        return 4 * pet.race + 2 * pet.speed + pet.power + common;
    }
    return 4 * pet.battle + 2 * pet.power + pet.wisdom + common;
}

vector<const Pet *> rankPets(const vector<const Pet *> &pets) {
    vector<const Pet *> ranked = pets;
    sort(ranked.begin(), ranked.end(), [](const Pet *first, const Pet *second) {
        int firstScore = overallScore(*first);
        int secondScore = overallScore(*second);
        if (firstScore != secondScore) {
            return firstScore > secondScore;
        }
        return first->petId < second->petId;
    });
    return ranked;
}

vector<Pet *> rankPets(const vector<Pet *> &pets) {
    vector<Pet *> ranked = pets;
    sort(ranked.begin(), ranked.end(), [](const Pet *first, const Pet *second) {
        int firstScore = overallScore(*first);
        int secondScore = overallScore(*second);
        if (firstScore != secondScore) {
            return firstScore > secondScore;
        }
        return first->petId < second->petId;
    });
    return ranked;
}

bool contestWinner(const Pet &first, const Pet &second, const string &mode,
                   string &winnerId, string &loserId,
                   int &firstScore, int &secondScore) {
    firstScore = contestScore(first, mode);
    secondScore = contestScore(second, mode);
    if (firstScore > secondScore) {
        winnerId = first.petId;
        loserId = second.petId;
        return true;
    }
    if (secondScore > firstScore) {
        winnerId = second.petId;
        loserId = first.petId;
        return true;
    }
    if (first.petId < second.petId) {
        winnerId = first.petId;
        loserId = second.petId;
    } else {
        winnerId = second.petId;
        loserId = first.petId;
    }
    return true;
}
