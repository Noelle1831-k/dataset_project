#include "app.hpp"

static bool rankLess(const Character &a, const Character &b) {
    if (a.power != b.power) {
        return a.power > b.power;
    }
    if (a.synergy != b.synergy) {
        return a.synergy > b.synergy;
    }
    return a.id < b.id;
}

std::vector<Character> topK(const std::vector<Character> &roster, int k) {
    std::vector<Character> ordered = roster;
    std::sort(ordered.begin(), ordered.end(), rankLess);
    if (k <= 0) {
        return std::vector<Character>();
    }
    std::size_t limit = static_cast<std::size_t>(k);
    if (limit < ordered.size()) {
        ordered.resize(limit);
    }
    return ordered;
}

static int scoreOf(const std::vector<Character> &roster, const std::vector<int> &ids) {
    return evaluateParty(roster, ids).total;
}

static std::vector<int> greedyPicks(const std::vector<Character> &roster, int maxsize) {
    std::vector<Character> pool = roster;
    std::sort(pool.begin(), pool.end(), [](const Character &a, const Character &b) {
        return a.id < b.id;
    });
    std::vector<int> selected;
    while (static_cast<int>(selected.size()) < maxsize) {
        const Character *best = NULL;
        int bestScore = 0;
        int bestPower = 0;
        int bestId = 0;
        for (std::size_t i = 0; i < pool.size(); i += 1) {
            const Character &ch = pool[i];
            if (std::find(selected.begin(), selected.end(), ch.id) != selected.end()) {
                continue;
            }
            std::vector<int> trial = selected;
            trial.push_back(ch.id);
            int score = scoreOf(roster, trial);
            bool better = best == NULL;
            if (!better && score > bestScore) {
                better = true;
            }
            if (!better && score == bestScore && ch.power > bestPower) {
                better = true;
            }
            if (!better && score == bestScore && ch.power == bestPower && ch.id < bestId) {
                better = true;
            }
            if (better) {
                best = &ch;
                bestScore = score;
                bestPower = ch.power;
                bestId = ch.id;
            }
        }
        if (best == NULL) {
            break;
        }
        selected.push_back(best->id);
    }
    return selected;
}

static std::vector<int> improve(const std::vector<Character> &roster, std::vector<int> picks) {
    std::vector<Character> pool = roster;
    std::sort(pool.begin(), pool.end(), [](const Character &a, const Character &b) {
        return a.id < b.id;
    });
    int passes = 0;
    bool improved = true;
    while (improved && passes < 4) {
        improved = false;
        passes += 1;
        std::vector<int> slots = picks;
        std::sort(slots.begin(), slots.end());
        for (std::size_t s = 0; s < slots.size(); s += 1) {
            int slot = slots[s];
            std::vector<int> baseIds;
            for (std::size_t i = 0; i < picks.size(); i += 1) {
                if (picks[i] != slot) {
                    baseIds.push_back(picks[i]);
                }
            }
            int bestScore = scoreOf(roster, baseIds);
            int bestId = -1;
            for (std::size_t i = 0; i < pool.size(); i += 1) {
                const Character &ch = pool[i];
                if (std::find(baseIds.begin(), baseIds.end(), ch.id) != baseIds.end()) {
                    continue;
                }
                std::vector<int> trial = baseIds;
                trial.push_back(ch.id);
                int score = scoreOf(roster, trial);
                if (score > bestScore) {
                    bestScore = score;
                    bestId = ch.id;
                }
            }
            if (bestId >= 0) {
                baseIds.push_back(bestId);
                picks = baseIds;
                improved = true;
            }
        }
    }
    return picks;
}

PartyResult buildParty(const std::vector<Character> &roster, int maxsize) {
    PartyResult result;
    result.score = 0;
    if (roster.empty() || maxsize <= 0) {
        return result;
    }
    std::vector<int> selected = greedyPicks(roster, maxsize);
    selected = improve(roster, selected);
    std::sort(selected.begin(), selected.end());
    result.ids = selected;
    result.score = scoreOf(roster, selected);
    return result;
}
