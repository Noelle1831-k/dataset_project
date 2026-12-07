#include "app.hpp"

#include <algorithm>

using namespace std;

bool matches_tier(const Skill &skill, const string &wanted) {
    if (wanted == "ALL") {
        return true;
    }
    return tier_for(difficulty(skill)) == wanted;
}

vector<Skill> query_tier(const Store &store, const string &wanted) {
    vector<Skill> all;
    store.values(all);
    vector<Skill> found;
    for (const Skill &skill : all) {
        if (!matches_tier(skill, wanted)) {
            continue;
        }
        found.push_back(skill);
    }
    sort(found.begin(), found.end(), [](const Skill &left, const Skill &right) {
        return left.id < right.id;
    });
    return found;
}

vector<Skill> query_range(const Store &store, int low, int high) {
    vector<Skill> all;
    store.values(all);
    vector<Skill> found;
    for (const Skill &skill : all) {
        int score = difficulty(skill);
        if (score >= low && score <= high) {
            found.push_back(skill);
        }
    }
    sort(found.begin(), found.end(), [](const Skill &left, const Skill &right) {
        if (left.id != right.id) {
            return left.id < right.id;
        }
        return left.name < right.name;
    });
    return found;
}
