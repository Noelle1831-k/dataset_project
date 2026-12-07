#include "app.hpp"

int itemScore(const Item &item) {
    int notes = static_cast<int>(item.notes.size());
    return item.rating * 100 + item.year + item.bookmark * 30 +
           item.highlight * 20 + notes * 10;
}

static bool rankLess(const Item &left, const Item &right) {
    int leftScore = itemScore(left);
    int rightScore = itemScore(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    if (left.rating != right.rating) {
        return left.rating > right.rating;
    }
    if (left.year != right.year) {
        return left.year > right.year;
    }
    return left.ident < right.ident;
}

std::vector<std::string> runRank(Store &store, const std::vector<std::string> &args) {
    if (args.size() < 1 || args.size() > 2) {
        return std::vector<std::string>(1, "ERR ARG");
    }
    int limit = 0;
    if (!parseInteger(args[0], limit)) {
        return std::vector<std::string>(1, "ERR ARG");
    }
    if (!inRange(limit, 1, 100)) {
        return std::vector<std::string>(1, "ERR RANGE");
    }
    std::string category;
    bool filtered = false;
    if (args.size() == 2) {
        category = args[1];
        filtered = true;
        if (!validText(category, 24)) {
            return std::vector<std::string>(1, "ERR ARG");
        }
    }
    std::vector<Item> ordered = store.allItems();
    if (filtered) {
        std::vector<Item> kept;
        for (std::size_t index = 0; index < ordered.size(); index += 1) {
            if (lowerAscii(ordered[index].category) == lowerAscii(category)) {
                kept.push_back(ordered[index]);
            }
        }
        ordered = kept;
    }
    std::sort(ordered.begin(), ordered.end(), rankLess);
    std::size_t count = static_cast<std::size_t>(limit);
    if (count > ordered.size()) {
        count = ordered.size();
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(count));
    for (std::size_t position = 0; position < count; position += 1) {
        const Item &item = ordered[position];
        std::ostringstream stream;
        stream << "ENTRY " << (position + 1) << " " << item.ident << " "
               << itemScore(item) << " " << item.rating << " " << item.year;
        lines.push_back(stream.str());
    }
    return lines;
}
