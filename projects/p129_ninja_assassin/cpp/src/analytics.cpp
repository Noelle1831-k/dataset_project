#include "app.hpp"
#include <algorithm>
using namespace std;

int sumValue(const Mission &mission) {
    int total = 0;
    vector<Target> rows = aliveTargets(mission);
    for (size_t i = 0; i < rows.size(); i += 1) {
        total += targetValue(mission, rows[i]);
    }
    return total;
}

int sumArmor(const Mission &mission) {
    int total = 0;
    vector<Target> rows = aliveTargets(mission);
    for (size_t i = 0; i < rows.size(); i += 1) {
        total += rows[i].armor;
    }
    return total;
}

int meanValue(const Mission &mission, int count) {
    if (count <= 0) {
        return 0;
    }
    return sumValue(mission) / count;
}

int medianPri(const Mission &mission, int count) {
    if (count <= 0) {
        return 0;
    }
    vector<int> pris;
    vector<Target> rows = aliveTargets(mission);
    for (size_t i = 0; i < rows.size(); i += 1) {
        pris.push_back(rows[i].pri);
    }
    sort(pris.begin(), pris.end());
    return pris[(size_t)((count - 1) / 2)];
}

string statsLine(const Mission &mission) {
    vector<Target> alive = aliveTargets(mission);
    vector<Target> dead = deadTargets(mission);
    int count = (int)alive.size();
    return "OK STATS tiles=" + to_string(mission.tiles) + " pos=" + to_string(mission.pos) +
           " energy=" + to_string(mission.energy) + " noise=" + to_string(mission.noise) +
           " alive=" + to_string(count) + " dead=" + to_string((int)dead.size()) +
           " kills=" + to_string(mission.kills) + " combo=" + to_string(mission.combo) +
           " score=" + to_string(mission.score) + " avg=" + to_string(meanValue(mission, count)) +
           " median=" + to_string(medianPri(mission, count)) +
           " armor=" + to_string(sumArmor(mission));
}

string stateLine(const Mission &mission) {
    return "OK STATE tiles=" + to_string(mission.tiles) + " pos=" + to_string(mission.pos) +
           " energy=" + to_string(mission.energy) + " noise=" + to_string(mission.noise) +
           " combo=" + to_string(mission.combo) + " kills=" + to_string(mission.kills) +
           " score=" + to_string(mission.score) +
           " alive=" + to_string((int)aliveTargets(mission).size()) +
           " dead=" + to_string((int)deadTargets(mission).size());
}
