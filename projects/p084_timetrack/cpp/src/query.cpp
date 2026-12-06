#include "app.hpp"

std::vector<Entry> collect_entries(const Store &store, const std::string &category,
                                   bool has_filter) {
    std::vector<Entry> rows;
    std::vector<Entry> ordered = store.entries_by_id();
    for (std::size_t index = 0; index < ordered.size(); ++index) {
        if (has_filter && ordered[index].category != category) {
            continue;
        }
        rows.push_back(ordered[index]);
    }
    return rows;
}

std::vector<Entry> list_entries(const Store &store, const std::string &category,
                                bool has_filter, int offset, int limit) {
    std::vector<Entry> rows = collect_entries(store, category, has_filter);
    int total = static_cast<int>(rows.size());
    int start = offset;
    if (start > total) {
        start = total;
    }
    int end = start + limit;
    if (end > total) {
        end = total;
    }
    if (end < start) {
        end = start;
    }
    std::vector<Entry> window;
    for (int index = start; index < end; ++index) {
        window.push_back(rows[index]);
    }
    return window;
}

bool parse_filter(const std::string &text, std::string &category, bool &has_filter) {
    if (text == "*") {
        category = "";
        has_filter = false;
        return true;
    }
    if (!valid_category(text)) {
        category = "";
        has_filter = false;
        return false;
    }
    category = text;
    has_filter = true;
    return true;
}
