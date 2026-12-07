#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

string formatPet(const Pet &pet) {
    int score = overallScore(pet);
    string line = "PET " + pet.petId + " " + pet.species + " " +
        to_string(pet.power) + " " + to_string(pet.speed) + " " +
        to_string(pet.wisdom) + " " + to_string(pet.fly) + " " +
        to_string(pet.race) + " " + to_string(pet.battle) + " " +
        to_string(pet.energy) + " " + to_string(pet.wins) + " " +
        to_string(pet.losses) + " " + to_string(score);
    return line;
}

vector<const Pet *> selectPets(const vector<const Pet *> &pets,
                               const string &species, int minimum,
                               bool useMinimum) {
    vector<const Pet *> chosen;
    for (size_t i = 0; i < pets.size(); i += 1) {
        const Pet *pet = pets[i];
        if (species != "all" && pet->species != species) {
            continue;
        }
        if (useMinimum && overallScore(*pet) < minimum) {
            continue;
        }
        chosen.push_back(pet);
    }
    return rankPets(chosen);
}

vector<string> runQuery(Game &game, const vector<string> &args) {
    vector<string> lines;
    if (args.size() < 1 || args.size() > 2) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    string species;
    if (!parseSpecies(args[0], true, species)) {
        lines.push_back("ERR SPECIES");
        return lines;
    }
    bool useMinimum = args.size() == 2;
    int minimum = 0;
    if (useMinimum && !parseInteger(args[1], -100000, 100000, minimum)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    vector<const Pet *> chosen = selectPets(
        game.view(), species, minimum, useMinimum);
    lines.push_back("COUNT " + to_string(chosen.size()));
    for (size_t i = 0; i < chosen.size(); i += 1) {
        lines.push_back(formatPet(*chosen[i]));
    }
    return lines;
}
