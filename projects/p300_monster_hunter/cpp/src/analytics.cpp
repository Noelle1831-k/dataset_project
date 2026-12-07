#include "app.hpp"

using namespace std;

long long integerMedian(vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

vector<long long> huntedBounties(const World &world) {
    vector<long long> values;
    vector<Monster> hunted = huntedRoster(world);
    for (size_t i = 0; i < hunted.size(); i++) {
        values.push_back(bountyOf(hunted[i]));
    }
    return values;
}

long long meanActiveHp(const World &world) {
    int count = activeCount(world);
    if (count == 0) {
        return 0;
    }
    return activeHpTotal(world) / count;
}

string statsLine(const World &world) {
    return "STATS active=" + to_string(activeCount(world)) +
           " hunted=" + to_string(world.hunted) +
           " escaped=" + to_string(world.escaped) +
           " reward=" + to_string(world.totalReward) +
           " damage=" + to_string(world.totalDamage) +
           " tracks=" + to_string(world.tracks) +
           " undos=" + to_string(world.undos) +
           " avg_hp=" + to_string(meanActiveHp(world)) +
           " median_bounty=" + to_string(integerMedian(huntedBounties(world))) +
           " max_threat=" + to_string(maxActiveThreat(world));
}

vector<string> handleStats(World &world, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return err("ARGS");
    }
    return vector<string>(1, statsLine(world));
}
