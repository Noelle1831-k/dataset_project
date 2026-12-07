#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::exerciseScore(const Profile &profile, const Exercise &exercise) {
    i64 weight = GOAL_WEIGHTS.at(profile.goal).at(exercise.muscle);
    i64 levelGap = abs(profile.level - exercise.level);
    i64 score = 100 + weight + exercise.intensity * 15 + (5 - levelGap) * 10;
    if (exercise.equipment == "none") {
        score += 5;
    } else if (exercise.equipment == profile.equipment) {
        score += 15;
    }
    return score;
}

PlanResult engine::buildPlan(const Registry &registry, const Profile &profile) {
    vector<pair<Exercise, i64>> ranked;
    for (const Exercise &exercise : registry.exerciseValues()) {
        if (isCompatible(profile, exercise)) {
            ranked.push_back({exercise, exerciseScore(profile, exercise)});
        }
    }
    sort(ranked.begin(), ranked.end(), [](const pair<Exercise, i64> &left,
                                          const pair<Exercise, i64> &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        if (left.first.intensity != right.first.intensity) {
            return left.first.intensity > right.first.intensity;
        }
        if (left.first.minutes != right.first.minutes) {
            return left.first.minutes < right.first.minutes;
        }
        return left.first.ex < right.first.ex;
    });
    PlanResult result;
    map<string, int> muscleCounts;
    int remaining = profile.minutes;
    for (const pair<Exercise, i64> &candidate : ranked) {
        if (result.items.size() >= 6 || candidate.first.minutes > remaining) {
            continue;
        }
        if (muscleCounts[candidate.first.muscle] >= 2) {
            continue;
        }
        muscleCounts[candidate.first.muscle] += 1;
        remaining -= candidate.first.minutes;
        PlanItem item;
        item.slot = static_cast<int>(result.items.size()) + 1;
        item.exercise = candidate.first;
        item.score = candidate.second;
        result.items.push_back(item);
        result.totalMinutes += candidate.first.minutes;
        result.totalScore += candidate.second;
    }
    return result;
}

i64 engine::metricValue(const Profile &profile, const string &metric) {
    if (metric == "points") {
        return profile.points;
    }
    if (metric == "minutes") {
        return profile.totalMinutes;
    }
    return profile.sessions;
}

vector<RankRow> engine::leaderboard(const Registry &registry, const string &metric,
                                    size_t limit) {
    vector<Profile> ordered = registry.orderedProfiles();
    sort(ordered.begin(), ordered.end(), [&metric](const Profile &left, const Profile &right) {
        i64 leftValue = metricValue(left, metric);
        i64 rightValue = metricValue(right, metric);
        if (leftValue != rightValue) {
            return leftValue > rightValue;
        }
        return left.user < right.user;
    });
    vector<RankRow> rows;
    size_t count = min(limit, ordered.size());
    for (size_t index = 0; index < count; ++index) {
        RankRow row;
        row.position = static_cast<int>(index) + 1;
        row.profile = ordered[index];
        row.value = metricValue(ordered[index], metric);
        rows.push_back(row);
    }
    return rows;
}
