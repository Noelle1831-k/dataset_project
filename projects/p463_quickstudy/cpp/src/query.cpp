#include "app.hpp"

namespace {
std::string lower_copy(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); ++index) {
        result[index] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[index])));
    }
    return result;
}
}

bool query_matches(const Item &record, const std::string &needle) {
    std::string title = lower_copy(record.title);
    std::string category = lower_copy(record.category);
    if (title.find(needle) != std::string::npos) {
        return true;
    }
    return category.find(needle) != std::string::npos;
}

std::vector<std::string> query_search(const std::string &payload) {
    std::string keyword = qs_trim(payload);
    if (keyword.empty()) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    std::string needle = lower_copy(keyword);
    std::vector<Item> found;
    for (std::size_t index = 0; index < g_store.items.size(); ++index) {
        if (query_matches(g_store.items[index], needle)) {
            found.push_back(g_store.items[index]);
        }
    }
    std::sort(found.begin(), found.end(), [](const Item &left, const Item &right) {
        return left.id < right.id;
    });
    std::vector<std::string> lines;
    lines.push_back("RESULTS " + std::to_string(found.size()));
    for (std::size_t index = 0; index < found.size(); ++index) {
        const Item &record = found[index];
        std::string line = "S " + record.id + "|" + record.title + "|" + record.category;
        line += "|" + std::to_string(record.minutes) + "|" + std::to_string(record.rating);
        lines.push_back(line);
    }
    return lines;
}
