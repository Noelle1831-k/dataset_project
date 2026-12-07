#include "app.hpp"

std::string summarize(Store &store, const std::string &category, bool filtered) {
    std::vector<Item> chosen;
    std::vector<Item> items = store.allItems();
    for (std::size_t index = 0; index < items.size(); index += 1) {
        if (!filtered || lowerAscii(items[index].category) == lowerAscii(category)) {
            chosen.push_back(items[index]);
        }
    }
    int count = static_cast<int>(chosen.size());
    if (count == 0) {
        return "STATS 0 0 0 0 0 0 0 0";
    }
    int total = 0;
    int bookmarks = 0;
    int highlights = 0;
    int notes = 0;
    int minimumYear = chosen[0].year;
    int maximumYear = chosen[0].year;
    std::vector<int> ratings;
    for (std::size_t index = 0; index < chosen.size(); index += 1) {
        const Item &item = chosen[index];
        total += item.rating;
        ratings.push_back(item.rating);
        if (item.bookmark != 0) {
            bookmarks += 1;
        }
        if (item.highlight != 0) {
            highlights += 1;
        }
        notes += static_cast<int>(item.notes.size());
        if (item.year < minimumYear) {
            minimumYear = item.year;
        }
        if (item.year > maximumYear) {
            maximumYear = item.year;
        }
    }
    std::sort(ratings.begin(), ratings.end());
    int middle = count / 2;
    int median = 0;
    if (count % 2 == 1) {
        median = ratings[middle];
    } else {
        median = (ratings[middle - 1] + ratings[middle]) / 2;
    }
    int average = total / count;
    std::ostringstream stream;
    stream << "STATS " << count << " " << average << " " << median << " "
           << bookmarks << " " << highlights << " " << notes << " "
           << minimumYear << " " << maximumYear;
    return stream.str();
}

std::vector<std::string> runStats(Store &store, const std::vector<std::string> &args) {
    if (args.size() > 1) {
        return std::vector<std::string>(1, "ERR ARG");
    }
    if (args.size() == 1) {
        if (!validText(args[0], 24)) {
            return std::vector<std::string>(1, "ERR ARG");
        }
        return std::vector<std::string>(1, summarize(store, args[0], true));
    }
    return std::vector<std::string>(1, summarize(store, "", false));
}
