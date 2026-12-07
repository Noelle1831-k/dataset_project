#include "app.hpp"

bool matchesCategory(const Card &card, const std::string &category) {
    if (category.empty() || category == "*") {
        return true;
    }
    return card.category == category;
}

bool matchesScore(const Card &card, int minScore) {
    return card.score >= minScore;
}

std::vector<Card> select(const Store &store, const std::string &category,
                         int minScore) {
    std::vector<Card> picked;
    for (std::size_t i = 0; i < store.cards.size(); i += 1) {
        const Card &card = store.cards[i];
        if (!matchesCategory(card, category)) {
            continue;
        }
        if (!matchesScore(card, minScore)) {
            continue;
        }
        picked.push_back(card);
    }
    return picked;
}

std::vector<std::string> distinctCategories(const Store &store) {
    std::vector<std::string> names;
    for (std::size_t i = 0; i < store.cards.size(); i += 1) {
        names.push_back(store.cards[i].category);
    }
    std::sort(names.begin(), names.end());
    names.erase(std::unique(names.begin(), names.end()), names.end());
    return names;
}

std::vector<Card> cardsInCategory(const Store &store,
                                  const std::string &category) {
    return select(store, category, 0);
}
