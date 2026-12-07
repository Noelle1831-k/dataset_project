#include "app.hpp"

vector<int> totals(const World &world) {
    int troops = 0;
    int gold = 0;
    int power = 0;
    for (map<string, Territory>::const_iterator it = world.items.begin(); it != world.items.end(); ++it) {
        troops += it->second.troops;
        gold += it->second.gold;
        power += it->second.power;
    }
    vector<int> out;
    out.push_back(world.count());
    out.push_back((int)world.owners().size());
    out.push_back(troops);
    out.push_back(gold);
    out.push_back(power);
    return out;
}

vector<string> do_stats(const World &world) {
    vector<int> sums = totals(world);
    vector<string> lines;
    string head = "STATS " + to_string(sums[0]) + " " + to_string(sums[1]);
    head += " " + to_string(sums[2]) + " " + to_string(sums[3]) + " " + to_string(sums[4]);
    lines.push_back(head);
    vector<pair<string, Territory>> tops = top_territories(world, 3);
    int rank = 0;
    for (size_t i = 0; i < tops.size(); i += 1) {
        rank += 1;
        lines.push_back("TOP " + to_string(rank) + " " + tops[i].first + " " + to_string(tops[i].second.power));
    }
    return lines;
}

int average_power(const World &world) {
    int count = world.count();
    if (count == 0) {
        return 0;
    }
    int total = 0;
    for (map<string, Territory>::const_iterator it = world.items.begin(); it != world.items.end(); ++it) {
        total += it->second.power;
    }
    return total / count;
}

vector<int> report_owner(const World &world, const string &owner) {
    int owned = 0;
    int power = 0;
    for (map<string, Territory>::const_iterator it = world.items.begin(); it != world.items.end(); ++it) {
        if (it->second.owner == owner) {
            owned += 1;
            power += it->second.power;
        }
    }
    pair<string, int> best = strongest_owner(world);
    int share = 0;
    if (best.second > 0) {
        share = (power * 100) / best.second;
    }
    vector<int> out;
    out.push_back(owned);
    out.push_back(power);
    out.push_back(share);
    return out;
}
