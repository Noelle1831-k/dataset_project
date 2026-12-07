#include "app.hpp"

using namespace std;

static bool powerBefore(const Character *left, const Character *right) {
    if (left->power() != right->power()) {
        return left->power() > right->power();
    }
    if (left->hp != right->hp) {
        return left->hp > right->hp;
    }
    return left->id < right->id;
}

string runRank(const Battle &battle, const vector<string> &args) {
    int limit = parseRank(args);
    vector<const Character *> alive;
    for (const Character &unit : battle.chars) {
        if (unit.hp > 0) {
            alive.push_back(&unit);
        }
    }
    sort(alive.begin(), alive.end(), powerBefore);
    int count = static_cast<int>(alive.size());
    if (count > limit) {
        count = limit;
    }
    string output = "OK RANK " + to_string(count);
    for (int index = 0; index < count; index += 1) {
        const Character *unit = alive[index];
        output += "\n" + to_string(index + 1) + " " + unit->id
            + " " + to_string(unit->power());
    }
    return output;
}
