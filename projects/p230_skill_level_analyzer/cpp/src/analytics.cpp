#include "app.hpp"

#include <algorithm>

using namespace std;

int difficulty(const Skill &skill) {
    int weighted = skill.attr * 3 + skill.complexity * 5 + skill.progression * 2;
    return weighted / 10;
}

int tier_index(int score) {
    if (score >= 80) {
        return 4;
    } else if (score >= 60) {
        return 3;
    } else if (score >= 40) {
        return 2;
    } else if (score >= 20) {
        return 1;
    }
    return 0;
}

string tier_for(int score) {
    return tier_name(tier_index(score));
}

Stats statistics(const Store &store) {
    Stats result;
    result.count = 0;
    result.average = 0;
    result.minimum = 0;
    result.maximum = 0;
    result.median = 0;
    for (int index = 0; index < 5; index++) {
        result.tiers[index] = 0;
    }
    vector<Skill> records;
    store.values(records);
    int count = static_cast<int>(records.size());
    if (count == 0) {
        return result;
    }
    vector<int> scores;
    int total = 0;
    int minimum = 101;
    int maximum = 0;
    for (int index = 0; index < count; index++) {
        int score = difficulty(records[index]);
        scores.push_back(score);
        total += score;
        if (score < minimum) {
            minimum = score;
        }
        if (score > maximum) {
            maximum = score;
        }
        result.tiers[tier_index(score)] += 1;
    }
    sort(scores.begin(), scores.end());
    int middle = count / 2;
    int median = 0;
    if (count % 2 == 1) {
        median = scores[middle];
    } else {
        median = (scores[middle - 1] + scores[middle]) / 2;
    }
    result.count = count;
    result.average = total / count;
    result.minimum = minimum;
    result.maximum = maximum;
    result.median = median;
    return result;
}
