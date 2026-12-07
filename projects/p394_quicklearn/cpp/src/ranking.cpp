#include "app.hpp"

bool rankCompare(const Card &a, const Card &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.minutes != b.minutes) {
        return a.minutes < b.minutes;
    }
    return a.cid < b.cid;
}

bool densityCompare(const Card &a, const Card &b) {
    int da = a.density();
    int db = b.density();
    if (da != db) {
        return da > db;
    }
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.minutes != b.minutes) {
        return a.minutes < b.minutes;
    }
    return a.cid < b.cid;
}

std::vector<Card> rankCards(std::vector<Card> cards) {
    std::sort(cards.begin(), cards.end(), rankCompare);
    return cards;
}

std::vector<Card> topCards(const Store &store, int k,
                           const std::string &category, int minScore) {
    std::vector<Card> picked = select(store, category, minScore);
    std::sort(picked.begin(), picked.end(), rankCompare);
    if (k > static_cast<int>(picked.size())) {
        k = static_cast<int>(picked.size());
    }
    picked.resize(static_cast<std::size_t>(k));
    return picked;
}

Plan buildPlan(const Store &store, int budget) {
    Plan plan;
    std::vector<Card> candidates = select(store, "*", 0);
    std::sort(candidates.begin(), candidates.end(), densityCompare);
    for (std::size_t i = 0; i < candidates.size(); i += 1) {
        const Card &card = candidates[i];
        if (card.minutes > budget - plan.used) {
            continue;
        }
        plan.used += card.minutes;
        plan.total += card.score;
        plan.picks.push_back(card);
    }
    return plan;
}
