#include "app.hpp"

#include <algorithm>
#include <map>
#include <set>
#include <sstream>

int median_quantity(const std::vector<Card> &cards) {
    if (cards.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (const Card &card : cards) {
        values.push_back(card.qty);
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

Stats compute_stats(const State &state) {
    Stats stats;
    std::vector<Card> cards = all_cards(state);
    stats.cards = static_cast<int>(cards.size());
    std::map<std::string, int> folders;
    std::set<std::string> tags;
    for (const Card &card : cards) {
        stats.qty += card.qty;
        stats.value += card_value(card);
        if (card.qty >= 2) {
            stats.available += 1;
        }
        folders[card.folder] += card.qty;
        for (const std::string &tag : card.tags) {
            tags.insert(tag);
        }
        const std::vector<std::string> &names = condition_names();
        for (std::size_t index = 0; index < names.size(); index += 1) {
            if (names[index] == card.cond) {
                stats.cond_counts[index] += 1;
                break;
            }
        }
    }
    if (stats.cards > 0) {
        stats.avg_value = stats.value / stats.cards;
    }
    stats.median_qty = median_quantity(cards);
    stats.tags = static_cast<int>(tags.size());
    stats.undo = static_cast<int>(state.history.size());
    bool found_folder = false;
    for (const auto &entry : folders) {
        if (!found_folder || entry.second > stats.folder_qty ||
            (entry.second == stats.folder_qty && entry.first < stats.folder)) {
            stats.folder = entry.first;
            stats.folder_qty = entry.second;
            found_folder = true;
        }
    }
    if (!found_folder) {
        stats.folder = "-";
        stats.folder_qty = 0;
    }
    return stats;
}

std::vector<std::string> format_stats(const Stats &stats) {
    std::ostringstream first;
    first << "STATS cards=" << stats.cards << " qty=" << stats.qty
          << " value=" << stats.value << " available=" << stats.available
          << " avg_value=" << stats.avg_value << " median_qty=" << stats.median_qty
          << " top_folder=" << stats.folder << ":" << stats.folder_qty
          << " tags=" << stats.tags << " undo=" << stats.undo;
    std::string second = "COND";
    const std::vector<std::string> &names = condition_names();
    for (std::size_t index = 0; index < names.size(); index += 1) {
        second += " " + names[index] + "=" + std::to_string(stats.cond_counts[index]);
    }
    return {first.str(), second};
}
