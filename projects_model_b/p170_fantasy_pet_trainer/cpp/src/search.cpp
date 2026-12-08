#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::statValue(const Pet& pet, int stat) {
    if (stat == 0) return pet.power;
    if (stat == 1) return pet.speed;
    if (stat == 2) return pet.bond;
    return pet.total();
}

bool engine::predicate(i64 value, const string& op, i64 threshold) {
    if (op == "eq") return value == threshold;
    if (op == "ge") return value >= threshold;
    if (op == "le") return value <= threshold;
    if (op == "gt") return value > threshold;
    return value < threshold;
}

vector<Pet> engine::ranked(vector<Pet> pets) {
    sort(pets.begin(), pets.end(), [](const Pet& left, const Pet& right) {
        if (left.total() != right.total()) {
            return left.total() > right.total();
        }
        return left.id < right.id;
    });
    return pets;
}

string engine::applyFilter(const Registry& registry, const vector<string>& args) {
    if (args.size() != 4) return "ERR SYNTAX";
    string speciesRaw = lowercase(args[0]);
    int species = -1;
    if (speciesRaw != "all") {
        species = speciesCode(speciesRaw);
        if (species < 0) return "ERR SPECIES";
    }
    string statRaw = lowercase(args[1]);
    int stat = -1;
    if (statRaw == "power") stat = 0;
    if (statRaw == "speed") stat = 1;
    if (statRaw == "bond") stat = 2;
    if (statRaw == "total") stat = 3;
    string op = lowercase(args[2]);
    if (stat < 0 || (op != "eq" && op != "ge" && op != "le" &&
                     op != "gt" && op != "lt")) {
        return "ERR RANGE";
    }
    i64 value = 0;
    if (!parseInteger(args[3], value)) return "ERR NUMBER";
    if (value < 0 || value > 30000) return "ERR RANGE";
    vector<Pet> chosen;
    for (const Pet& pet : registry.allPets()) {
        if (species >= 0 && pet.species != species) continue;
        if (predicate(statValue(pet, stat), op, value)) chosen.push_back(pet);
    }
    chosen = ranked(chosen);
    string ids;
    for (size_t index = 0; index < chosen.size(); ++index) {
        if (index > 0) ids += ",";
        ids += chosen[index].id;
    }
    if (ids.empty()) ids = "-";
    return "OK FILTER count=" + to_string(chosen.size()) + " ids=" + ids;
}

string engine::leaderboard(const Registry& registry, const vector<string>& args) {
    if (args.size() != 1) return "ERR SYNTAX";
    i64 limit = 0;
    if (!parseInteger(args[0], limit)) return "ERR NUMBER";
    if (limit < 1 || limit > 1000) return "ERR RANGE";
    vector<Pet> chosen = ranked(registry.allPets());
    if (static_cast<i64>(chosen.size()) > limit) {
        chosen.resize(static_cast<size_t>(limit));
    }
    string entries;
    for (size_t index = 0; index < chosen.size(); ++index) {
        if (index > 0) entries += ",";
        entries += chosen[index].id + ":" + to_string(chosen[index].total());
    }
    if (entries.empty()) entries = "-";
    return "OK LEADERBOARD count=" + to_string(chosen.size()) + " entries=" + entries;
}
