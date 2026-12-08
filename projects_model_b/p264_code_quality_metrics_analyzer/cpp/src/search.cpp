#include "common.hpp"
using namespace std;
using namespace engine;

vector<Project> engine::filterProjects(const vector<Project>& projects,
                                       const string& fieldName, i64 minimum, i64 maximum) {
    vector<Project> matched;
    for (const Project& project : projects) {
        i64 value = fieldValue(project, fieldName);
        if (value >= minimum && value <= maximum) matched.push_back(project);
    }
    sort(matched.begin(), matched.end(), [](const Project& left, const Project& right) {
        return left.projectId < right.projectId;
    });
    return matched;
}

vector<Project> engine::leaderboard(const vector<Project>& projects, int limit) {
    vector<Project> ordered = projects;
    sort(ordered.begin(), ordered.end(), [](const Project& left, const Project& right) {
        i64 leftScore = computeScore(left);
        i64 rightScore = computeScore(right);
        if (leftScore != rightScore) return leftScore > rightScore;
        if (left.complexity != right.complexity) return left.complexity < right.complexity;
        return left.projectId < right.projectId;
    });
    if (limit < static_cast<int>(ordered.size())) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}
