#include "app.hpp"

namespace app {

bool matches_language(const CodeFile &record, const std::string &lang_filter) {
    if (lang_filter == "*") {
        return true;
    }
    return record.lang == lang_filter;
}

std::vector<CodeFile> select_records(const Store &store, const std::string &lang_filter) {
    std::vector<CodeFile> rows;
    for (const CodeFile &record : store.values()) {
        if (!matches_language(record, lang_filter)) {
            continue;
        }
        rows.push_back(record);
    }
    return rows;
}

std::map<std::string, int> count_by_language(const Store &store) {
    std::map<std::string, int> counts;
    for (const CodeFile &record : store.values()) {
        std::map<std::string, int>::iterator it = counts.find(record.lang);
        if (it == counts.end()) {
            counts[record.lang] = 1;
        } else {
            it->second += 1;
        }
    }
    return counts;
}

}  // namespace app
