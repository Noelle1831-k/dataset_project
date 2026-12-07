#include "app.hpp"

#include <sstream>
#include <string>

using namespace std;

string queryTank(World &state, const vector<string> &args) {
    expectArgs(args, 1);
    requireReady(state);
    string id = args[0];
    if (!isIdToken(id)) {
        throw EngineError("ID");
    }
    Tank *tank = findTank(state, id);
    if (tank == nullptr) {
        throw EngineError("NOTFOUND");
    }
    ostringstream out;
    out << "TANK " << tank->id << " " << tank->team << " " << tank->x
        << " " << tank->y << " " << tank->type << " " << tank->hp
        << " " << tank->maxhp << " " << tank->ammo << " " << tank->shield
        << " " << tank->kills << " " << tank->damage;
    return out.str();
}

vector<Tank> selectTanks(const World &state, const string &team,
                         const string &type) {
    vector<Tank> selected;
    for (size_t i = 0; i < state.tanks.size(); i += 1) {
        const Tank &tank = state.tanks[i];
        if (team != "ALL" && tank.team != team) {
            continue;
        }
        if (type != "ALL" && tank.type != type) {
            continue;
        }
        selected.push_back(tank);
    }
    return selected;
}
