#include "app.hpp"
#include <algorithm>

int candidateScore(const Exercise &item, const User &user) {
    int score = goalBonus(user.goal, item.category);
    int difference = item.intensity > user.level ? item.intensity - user.level : user.level - item.intensity;
    score += 50 - 10 * difference;
    if (item.equipment == user.equipment) {
        score += 20;
    }
    return score;
}

std::vector<PlanItem> buildRoute(const App &app, const User &user) {
    std::vector<Exercise> candidates;
    int limit = equipmentTier(user.equipment);
    for (const auto &entry : app.exercises) {
        if (equipmentTier(entry.second.equipment) <= limit) {
            candidates.push_back(entry.second);
        }
    }
    std::sort(candidates.begin(), candidates.end(), [&user](const Exercise &left, const Exercise &right) {
        int leftScore = candidateScore(left, user);
        int rightScore = candidateScore(right, user);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        if (left.intensity != right.intensity) {
            return left.intensity > right.intensity;
        }
        return left.id < right.id;
    });
    int remaining = user.maxMinutes;
    std::vector<PlanItem> chosen;
    for (const Exercise &item : candidates) {
        if (chosen.size() >= 8) {
            break;
        }
        if (item.minutes > remaining) {
            continue;
        }
        PlanItem part;
        part.id = item.id;
        part.minutes = item.minutes;
        part.intensity = item.intensity;
        chosen.push_back(part);
        remaining -= item.minutes;
    }
    return chosen;
}

std::vector<Exercise> topExercises(const App &app, int count, bool hasCategory, const std::string &category) {
    std::vector<Exercise> items;
    for (const auto &entry : app.exercises) {
        if (!hasCategory || entry.second.category == category) {
            items.push_back(entry.second);
        }
    }
    std::sort(items.begin(), items.end(), [](const Exercise &left, const Exercise &right) {
        if (left.popularity != right.popularity) {
            return left.popularity > right.popularity;
        }
        if (left.intensity != right.intensity) {
            return left.intensity > right.intensity;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(items.size()) > count) {
        items.resize(count);
    }
    return items;
}
