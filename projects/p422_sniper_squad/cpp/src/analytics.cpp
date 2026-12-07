// Integer aggregate statistics and report formatting.

#include "app.hpp"

int hitRateBp(int hits, int shots) {
    if (shots <= 0) {
        return 0;
    }
    return (hits * 10000) / shots;
}

int medianScore(std::vector<int> scores) {
    if (scores.empty()) {
        return 0;
    }
    std::sort(scores.begin(), scores.end());
    std::size_t mid = scores.size() / 2;
    if (scores.size() % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

int bestTarget(const Game &game) {
    const Target *best = nullptr;
    for (std::size_t i = 0; i < game.targets.size(); i += 1) {
        const Target &target = game.targets[i];
        if (best == nullptr) {
            best = &target;
            continue;
        }
        if (target.score > best->score) {
            best = &target;
        } else if (target.score == best->score && target.id < best->id) {
            best = &target;
        }
    }
    if (best == nullptr) {
        return 0;
    }
    return best->id;
}

StrVec buildStats(const Game &game) {
    int total = static_cast<int>(game.targets.size());
    std::vector<int> scores;
    int totalScore = 0;
    for (std::size_t i = 0; i < game.targets.size(); i += 1) {
        scores.push_back(game.targets[i].score);
        totalScore += game.targets[i].score;
    }
    int avg = 0;
    if (total > 0) {
        avg = totalScore / total;
    }
    int xp = game.baseXp + game.score / 10;
    StrVec out;
    out.push_back("TARGETS " + std::to_string(total));
    out.push_back("ACTIVE " + std::to_string(aliveCount(game)));
    out.push_back("KILLED " + std::to_string(killedCount(game)));
    out.push_back("SHOTS " + std::to_string(game.shots));
    out.push_back("HITS " + std::to_string(game.hits));
    out.push_back("HITRATE " + std::to_string(hitRateBp(game.hits, game.shots)));
    out.push_back("SCORE " + std::to_string(game.score));
    out.push_back("AVG " + std::to_string(avg));
    out.push_back("MEDIAN " + std::to_string(medianScore(scores)));
    out.push_back("BEST " + std::to_string(bestTarget(game)));
    out.push_back("XP " + std::to_string(xp));
    return out;
}

StrVec cmdStats(Game &game, const StrVec &toks) {
    if (!game.ready) {
        return StrVec{"ERR NO_INIT"};
    }
    if (toks.size() != 1) {
        return StrVec{"ERR BAD_ARGS"};
    }
    return buildStats(game);
}
