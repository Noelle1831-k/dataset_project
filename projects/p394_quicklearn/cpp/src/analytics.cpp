#include "app.hpp"

int totalMinutes(const std::vector<Card> &cards) {
    int total = 0;
    for (std::size_t i = 0; i < cards.size(); i += 1) {
        total += cards[i].minutes;
    }
    return total;
}

int totalScore(const std::vector<Card> &cards) {
    int total = 0;
    for (std::size_t i = 0; i < cards.size(); i += 1) {
        total += cards[i].score;
    }
    return total;
}

int meanScore(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int medianScore(std::vector<Card> cards) {
    if (cards.empty()) {
        return 0;
    }
    std::sort(cards.begin(), cards.end(),
              [](const Card &a, const Card &b) {
                  return a.score < b.score;
              });
    std::size_t idx = (cards.size() - 1) / 2;
    return cards[idx].score;
}

std::vector<int> difficultyHistogram(const std::vector<Card> &cards) {
    std::vector<int> buckets(5, 0);
    for (std::size_t i = 0; i < cards.size(); i += 1) {
        int level = cards[i].difficulty;
        if (level >= 1 && level <= 5) {
            buckets[static_cast<std::size_t>(level - 1)] += 1;
        }
    }
    return buckets;
}

std::vector<CategoryRow> categoryRows(const Store &store) {
    std::vector<CategoryRow> rows;
    std::vector<std::string> names = distinctCategories(store);
    for (std::size_t i = 0; i < names.size(); i += 1) {
        std::vector<Card> members = cardsInCategory(store, names[i]);
        rows.push_back(CategoryRow(names[i], static_cast<int>(members.size()),
                                   totalMinutes(members)));
    }
    return rows;
}

std::vector<std::string> renderStats(const Store &store) {
    std::vector<Card> cards = select(store, "*", 0);
    int count = static_cast<int>(cards.size());
    int minutes = totalMinutes(cards);
    int scores = totalScore(cards);
    std::vector<std::string> lines;
    std::string head = "STATS " + std::to_string(count) + " " +
                       std::to_string(minutes) + " " +
                       std::to_string(meanScore(scores, count)) + " " +
                       std::to_string(medianScore(cards));
    lines.push_back(head);
    std::vector<int> buckets = difficultyHistogram(cards);
    std::string diffLine = "DIFF";
    for (std::size_t i = 0; i < buckets.size(); i += 1) {
        diffLine += " " + std::to_string(buckets[i]);
    }
    lines.push_back(diffLine);
    std::vector<CategoryRow> rows = categoryRows(store);
    lines.push_back("CATS " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back("CAT " + rows[i].name + " " +
                        std::to_string(rows[i].count) + " " +
                        std::to_string(rows[i].minutes));
    }
    return lines;
}
