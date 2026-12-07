#include "app.hpp"

#include <algorithm>
#include <sstream>
#include <string>

using namespace std;

string parseFilter(const string &token, const vector<string> &choices,
                   const string &code) {
    string value = upperCopy(token);
    bool found = false;
    for (size_t i = 0; i < choices.size(); i += 1) {
        if (choices[i] == value) {
            found = true;
            break;
        }
    }
    if (!found) {
        throw EngineError(code);
    }
    return value;
}

bool compareTanks(const Tank &left, const Tank &right) {
    if (left.kills != right.kills) {
        return left.kills > right.kills;
    }
    if (left.damage != right.damage) {
        return left.damage > right.damage;
    }
    if (left.hp != right.hp) {
        return left.hp > right.hp;
    }
    return left.id < right.id;
}

string rankTanks(World &state, const vector<string> &args) {
    if (args.empty() || args.size() > 3) {
        throw EngineError("SYNTAX");
    }
    requireReady(state);
    int limit = parseBounded(args[0], 0, 200);
    string team = "ALL";
    string type = "ALL";
    vector<string> teamChoices = {"ALL", "A", "B"};
    vector<string> typeChoices = {"ALL", "LT", "MT", "HT"};
    if (args.size() >= 2) {
        team = parseFilter(args[1], teamChoices, "TEAM");
    }
    if (args.size() == 3) {
        type = parseFilter(args[2], typeChoices, "TYPE");
    }
    vector<Tank> candidates = selectTanks(state, team, type);
    sort(candidates.begin(), candidates.end(), compareTanks);
    size_t shown = min(static_cast<size_t>(limit), candidates.size());
    ostringstream out;
    for (size_t i = 0; i < shown; i += 1) {
        const Tank &tank = candidates[i];
        out << "RANK " << (i + 1) << " " << tank.id << " " << tank.team
            << " " << tank.type << " " << tank.kills << " " << tank.damage
            << " " << tank.hp << "\n";
    }
    out << "END RANK " << shown;
    return out.str();
}
