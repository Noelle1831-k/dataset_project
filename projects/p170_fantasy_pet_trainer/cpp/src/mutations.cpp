#include "app.hpp"

#include <sstream>
#include <string>
#include <vector>

using namespace std;

string addPet(Game &game, const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR SYNTAX";
    }
    string petId;
    if (!parseId(args[0], petId)) {
        return "ERR ID";
    }
    if (!game.hasRoom()) {
        return "ERR RANGE";
    }
    if (game.find(petId) != nullptr) {
        return "ERR DUPLICATE";
    }
    string species;
    if (!parseSpecies(args[1], false, species)) {
        return "ERR SPECIES";
    }
    int power = 0;
    int speed = 0;
    int wisdom = 0;
    if (!parseInteger(args[2], 1, 100, power) ||
        !parseInteger(args[3], 1, 100, speed) ||
        !parseInteger(args[4], 1, 100, wisdom)) {
        return "ERR RANGE";
    }
    historyRecord(game);
    Pet pet{petId, species, power, speed, wisdom, 0, 0, 0, 100, 0, 0};
    game.insert(pet);
    return "OK ADD " + petId;
}

string trainPet(Game &game, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    string petId;
    if (!parseId(args[0], petId)) {
        return "ERR ID";
    }
    Pet *pet = game.find(petId);
    if (pet == nullptr) {
        return "ERR UNKNOWN_PET";
    }
    string skill;
    if (!parseSkill(args[1], skill)) {
        return "ERR SKILL";
    }
    int amount = 0;
    if (!parseInteger(args[2], 1, 20, amount)) {
        return "ERR RANGE";
    }
    int cost = 2 * amount;
    if (pet->energy < cost) {
        return "ERR ENERGY";
    }
    historyRecord(game);
    pet->energy -= cost;
    if (skill == "fly") {
        pet->fly += amount;
    } else if (skill == "race") {
        pet->race += amount;
    } else {
        pet->battle += amount;
    }
    ostringstream out;
    int value = skill == "fly" ? pet->fly : (skill == "race" ? pet->race : pet->battle);
    out << "OK TRAIN " << petId << " " << skill << " " << value << " " << pet->energy;
    return out.str();
}

string runContest(Game &game, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    string mode = args[0];
    if (mode != "fly" && mode != "race" && mode != "battle") {
        return "ERR ARG";
    }
    string firstId;
    string secondId;
    if (!parseId(args[1], firstId) || !parseId(args[2], secondId)) {
        return "ERR ID";
    }
    if (firstId == secondId) {
        return "ERR SAME_PET";
    }
    Pet *first = game.find(firstId);
    Pet *second = game.find(secondId);
    if (first == nullptr || second == nullptr) {
        return "ERR UNKNOWN_PET";
    }
    if (first->energy < 8 || second->energy < 8) {
        return "ERR ENERGY";
    }
    historyRecord(game);
    string winnerId;
    string loserId;
    int firstScore = 0;
    int secondScore = 0;
    contestWinner(*first, *second, mode, winnerId, loserId, firstScore, secondScore);
    Pet *winner = game.find(winnerId);
    Pet *loser = game.find(loserId);
    winner->wins += 1;
    loser->losses += 1;
    winner->energy -= 8;
    loser->energy -= 8;
    ostringstream out;
    out << "OK CONTEST " << mode << " " << winnerId << " "
        << firstScore << " " << secondScore;
    return out.str();
}

string runTournament(Game &game, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    string species;
    if (!parseSpecies(args[0], false, species)) {
        return "ERR SPECIES";
    }
    vector<Pet *> all = game.mutablePets();
    bool speciesExists = false;
    vector<Pet *> contenders;
    for (size_t i = 0; i < all.size(); i += 1) {
        if (all[i]->species == species) {
            speciesExists = true;
            if (all[i]->energy >= 10) {
                contenders.push_back(all[i]);
            }
        }
    }
    if (contenders.empty()) {
        return speciesExists ? "ERR ENERGY" : "ERR EMPTY";
    }
    historyRecord(game);
    vector<Pet *> ranked = rankPets(contenders);
    Pet *winner = ranked[0];
    winner->wins += 3;
    for (size_t i = 1; i < ranked.size(); i += 1) {
        ranked[i]->losses += 1;
    }
    for (size_t i = 0; i < ranked.size(); i += 1) {
        ranked[i]->energy -= 10;
    }
    ostringstream out;
    out << "OK TOURNAMENT " << species << " " << winner->petId << " "
        << ranked.size() << " " << overallScore(*winner);
    return out.str();
}
