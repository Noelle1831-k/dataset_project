#include "app.hpp"

#include <algorithm>

namespace app {
namespace {

bool row_less(const Snippet &left, const Snippet &right) {
    if (left.size != right.size) {
        return left.size < right.size;
    }
    return left.sid < right.sid;
}

}

bool matches(const Snippet &item, const std::string &lang,
    const std::string &tag, int low, int high) {
    if (item.size < low || item.size > high) {
        return false;
    }
    if (lang != "*" && item.lang != lang) {
        return false;
    }
    if (tag != "*") {
        bool found = false;
        for (const auto &value : item.tags) {
            if (value == tag) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

std::vector<Snippet> search_items(Store &store, const std::string &lang,
    const std::string &tag, int low, int high) {
    std::vector<Snippet> found;
    for (const auto &item : store.items) {
        if (matches(item, lang, tag, low, high)) {
            found.push_back(item);
        }
    }
    std::sort(found.begin(), found.end(), row_less);
    return found;
}

std::vector<std::string> format_search(const std::vector<Snippet> &rows) {
    std::vector<std::string> lines;
    lines.push_back("RESULT " + std::to_string(rows.size()));
    for (const auto &item : rows) {
        lines.push_back("SNIP " + item.sid + " " + item.lang + " " +
            std::to_string(item.size) + " " + std::to_string(item.score) +
            " " + std::to_string(item.uses) + " " + tag_csv(item.tags));
    }
    return lines;
}

}
