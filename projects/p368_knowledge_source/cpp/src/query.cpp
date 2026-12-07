#include "app.hpp"

struct SearchHit {
    Item item;
    int score;
};

static int relevance(const Item &item, const std::string &needle) {
    int score = 0;
    std::string title = lowerAscii(item.title);
    if (title == needle) {
        score += 80;
    }
    if (title.find(needle) != std::string::npos) {
        score += 40;
    }
    if (lowerAscii(item.category).find(needle) != std::string::npos) {
        score += 15;
    }
    for (std::size_t index = 0; index < item.notes.size(); index += 1) {
        if (lowerAscii(item.notes[index]).find(needle) != std::string::npos) {
            score += 10;
        }
    }
    return score;
}

static bool hitLess(const SearchHit &left, const SearchHit &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.item.rating != right.item.rating) {
        return left.item.rating > right.item.rating;
    }
    if (left.item.year != right.item.year) {
        return left.item.year > right.item.year;
    }
    return left.item.ident < right.item.ident;
}

std::vector<std::string> runSearch(Store &store, const std::vector<std::string> &args) {
    if (args.size() < 1 || args.size() > 3) {
        return std::vector<std::string>(1, "ERR ARG");
    }
    const std::string &keyword = args[0];
    if (!validText(keyword, 48)) {
        return std::vector<std::string>(1, "ERR ARG");
    }
    std::string category;
    bool filtered = false;
    int minimum = 0;
    bool hasMinimum = false;
    if (args.size() >= 2) {
        category = args[1];
        filtered = true;
        if (!validText(category, 24)) {
            return std::vector<std::string>(1, "ERR ARG");
        }
    }
    if (args.size() == 3) {
        if (!parseInteger(args[2], minimum)) {
            return std::vector<std::string>(1, "ERR ARG");
        }
        hasMinimum = true;
        if (!inRange(minimum, 0, 100)) {
            return std::vector<std::string>(1, "ERR RANGE");
        }
    }
    std::string needle = lowerAscii(keyword);
    std::vector<SearchHit> hits;
    std::vector<Item> items = store.allItems();
    for (std::size_t index = 0; index < items.size(); index += 1) {
        const Item &item = items[index];
        if (filtered && lowerAscii(item.category) != lowerAscii(category)) {
            continue;
        }
        if (hasMinimum && item.rating < minimum) {
            continue;
        }
        int score = relevance(item, needle);
        if (score > 0) {
            hits.push_back(SearchHit{item, score});
        }
    }
    std::sort(hits.begin(), hits.end(), hitLess);
    std::vector<std::string> lines;
    lines.push_back("RESULT " + std::to_string(hits.size()));
    for (std::size_t index = 0; index < hits.size(); index += 1) {
        const Item &item = hits[index].item;
        std::ostringstream stream;
        stream << "HIT " << item.ident << " " << hits[index].score << " "
               << item.rating << " " << item.year << " " << item.bookmark << " "
               << item.highlight << " " << item.notes.size() << " "
               << item.title << " " << item.category;
        lines.push_back(stream.str());
    }
    return lines;
}
