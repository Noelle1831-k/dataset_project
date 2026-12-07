#include "app.hpp"

using namespace std;

vector<Monster> activeMatches(const World &world, int zone, int minThreat) {
    vector<Monster> picked;
    for (size_t i = 0; i < world.roster.size(); i++) {
        Monster mon = world.roster[i];
        if (mon.status != STATUS_ACTIVE) {
            continue;
        }
        if (zone != 0 && mon.zone != zone) {
            continue;
        }
        if (mon.threat < minThreat) {
            continue;
        }
        picked.push_back(mon);
    }
    return picked;
}

bool queryLess(const Monster &left, const Monster &right) {
    if (left.threat != right.threat) {
        return left.threat > right.threat;
    }
    if (left.hp != right.hp) {
        return left.hp < right.hp;
    }
    return left.id < right.id;
}

void sortQueryRows(vector<Monster> &rows) {
    sort(rows.begin(), rows.end(), queryLess);
}

vector<string> handleQuery(World &world, const vector<string> &tokens) {
    vector<long long> args;
    if (!parseArgs(tokens, 2, args)) {
        return err("ARGS");
    }
    long long zone = args[0];
    long long minThreat = args[1];
    if (!inRange(zone, 0, 9)) {
        return err("RANGE");
    }
    if (!inRange(minThreat, 0, 5)) {
        return err("RANGE");
    }

    vector<Monster> rows = activeMatches(world, static_cast<int>(zone), static_cast<int>(minThreat));
    sortQueryRows(rows);
    vector<string> lines;
    lines.push_back("COUNT " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i++) {
        const Monster &mon = rows[i];
        lines.push_back("M " + to_string(mon.id) + " " + to_string(mon.zone) + " " +
                        to_string(mon.threat) + " " + to_string(mon.hp) + " " +
                        to_string(mon.reward));
    }
    return lines;
}

vector<Monster> huntedRoster(const World &world) {
    vector<Monster> picked;
    for (size_t i = 0; i < world.roster.size(); i++) {
        if (world.roster[i].status == STATUS_HUNTED) {
            picked.push_back(world.roster[i]);
        }
    }
    return picked;
}
