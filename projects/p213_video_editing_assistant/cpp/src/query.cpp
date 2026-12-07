#include "app.hpp"

std::vector<Item> list_clips(const Store &store, int min_score) {
    std::vector<Item> matches;
    for (std::map<std::string, Item>::const_iterator it = store.items.begin();
         it != store.items.end(); ++it) {
        if (score_of(it->second) >= min_score) {
            matches.push_back(it->second);
        }
    }
    return matches;
}

std::string clip_row(const Item &item) {
    return item.id + " " + std::to_string(item.duration_ms) + " " +
           std::to_string(item.quality) + " " + std::to_string(item.cuts) + " " +
           std::to_string(item.cut_ms) + " " + std::to_string(item.transition_ms) + " " +
           std::to_string(item.boost) + " " + std::to_string(score_of(item));
}

std::vector<std::string> format_listing(const std::vector<Item> &matches) {
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(matches.size()));
    for (std::size_t i = 0; i < matches.size(); i += 1) {
        lines.push_back(clip_row(matches[i]));
    }
    return lines;
}
