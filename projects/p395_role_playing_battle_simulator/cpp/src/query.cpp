#include "app.hpp"

using namespace std;

static bool matches(const Character &unit, const string &team,
                    const string &status) {
    if (team != "ALL" && unit.team != team[0]) {
        return false;
    }
    if (status == "ALIVE") {
        return unit.hp > 0;
    }
    if (status == "DEAD") {
        return unit.hp == 0;
    }
    return true;
}

string runQuery(const Battle &battle, const vector<string> &args) {
    QueryArgs selector = parseQuery(args);
    vector<const Character *> selected;
    for (const Character &unit : battle.chars) {
        if (matches(unit, selector.team, selector.status)) {
            selected.push_back(&unit);
        }
    }
    sort(selected.begin(), selected.end(),
         [](const Character *left, const Character *right) {
             return left->id < right->id;
         });
    string output = "OK QUERY " + to_string(selected.size());
    for (const Character *unit : selected) {
        output += "\n" + unit->id + " " + string(1, unit->team) + " "
            + to_string(unit->hp) + " " + to_string(unit->atk) + " "
            + to_string(unit->def) + " " + to_string(unit->spd);
    }
    return output;
}
