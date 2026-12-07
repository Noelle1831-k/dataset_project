#include "app.hpp"

std::vector<std::string> analytics_stats() {
    int count = store_size();
    int total_minutes = 0;
    int total_rating = 0;
    for (std::size_t index = 0; index < g_store.items.size(); ++index) {
        total_minutes += g_store.items[index].minutes;
        total_rating += g_store.items[index].rating;
    }
    int median_x2 = 0;
    if (count > 0) {
        std::vector<int> minutes;
        for (std::size_t index = 0; index < g_store.items.size(); ++index) {
            minutes.push_back(g_store.items[index].minutes);
        }
        std::sort(minutes.begin(), minutes.end());
        int middle = count / 2;
        if (count % 2 == 1) {
            median_x2 = minutes[static_cast<std::size_t>(middle)] * 2;
        } else {
            median_x2 = minutes[static_cast<std::size_t>(middle - 1)] +
                        minutes[static_cast<std::size_t>(middle)];
        }
    }
    int avg_rating = 0;
    if (count > 0) {
        avg_rating = (total_rating * 100) / count;
    }
    std::vector<std::string> lines;
    std::string first = "STATS " + std::to_string(count) + "|" + std::to_string(avg_rating);
    lines.push_back(first + "|" + std::to_string(median_x2) + "|" + std::to_string(total_minutes));
    std::map<std::string, std::pair<int, int>> groups;
    for (std::size_t index = 0; index < g_store.items.size(); ++index) {
        const std::string &category = g_store.items[index].category;
        if (groups.find(category) == groups.end()) {
            groups[category] = std::make_pair(0, 0);
        }
        groups[category].first += 1;
        groups[category].second += g_store.items[index].rating;
    }
    for (std::map<std::string, std::pair<int, int>>::const_iterator it = groups.begin();
         it != groups.end(); ++it) {
        int item_count = it->second.first;
        int rating_sum = it->second.second;
        int category_avg = (rating_sum * 100) / item_count;
        lines.push_back("CAT " + it->first + "|" + std::to_string(item_count) + "|" +
                        std::to_string(category_avg));
    }
    return lines;
}
