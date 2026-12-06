#include "app.hpp"

#include <algorithm>

namespace pm {

namespace {

const int DONE_BONUS = 400;
const int LATE_PENALTY = 400;
const int SCORE_UNIT = 5;

bool rankLess(const Project *left, const Project *right) {
    int leftScore = scoreOf(*left);
    int rightScore = scoreOf(*right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left->progress != right->progress) {
        return left->progress > right->progress;
    }
    return left->id < right->id;
}

}

int scoreOf(const Project &project) {
    int score = (project.progress * project.priority) / SCORE_UNIT;
    if (project.status == STATUS_DONE) {
        score += DONE_BONUS;
    } else if (project.status == STATUS_LATE) {
        score -= LATE_PENALTY;
    }
    if (score < 0) {
        score = 0;
    }
    return score;
}

std::vector<Project *> rankedRows(State &state) {
    std::vector<Project *> rows = liveProjects(state);
    std::sort(rows.begin(), rows.end(), rankLess);
    return rows;
}

std::vector<Project *> topK(State &state, int limit) {
    std::vector<Project *> ordered = rankedRows(state);
    if (limit <= 0 || limit >= static_cast<int>(ordered.size())) {
        return ordered;
    }
    ordered.resize(static_cast<size_t>(limit));
    return ordered;
}

}
