#include "app.hpp"

#include <algorithm>

long long score_of(const Entry &e) {
    long long base = e.amount;
    if (e.kind == "expense") {
        base = static_cast<long long>(e.amount) + e.goal;
    }
    return base * 100 + e.prio;
}

std::vector<Entry> rank_rows(const std::vector<Entry> &entries,
                             const std::string &selector, int topn) {
    std::vector<Entry> pool;
    for (int i = 0; i < static_cast<int>(entries.size()); i += 1) {
        if (selector == "ALL" || entries[i].kind == selector) {
            pool.push_back(entries[i]);
        }
    }
    std::sort(pool.begin(), pool.end(), [](const Entry &a, const Entry &b) {
        long long sa = score_of(a);
        long long sb = score_of(b);
        if (sa != sb) {
            return sa > sb;
        }
        return a.eid < b.eid;
    });
    while (static_cast<int>(pool.size()) > topn) {
        pool.pop_back();
    }
    return pool;
}

std::vector<std::string> format_rows(const std::vector<Entry> &rows) {
    std::vector<std::string> lines;
    for (int i = 0; i < static_cast<int>(rows.size()); i += 1) {
        char buf[200];
        std::snprintf(buf, sizeof(buf), "RANK %d %s %s %d %s %d %d %lld",
                      i + 1, rows[i].eid.c_str(), rows[i].kind.c_str(),
                      rows[i].amount, rows[i].cat.c_str(), rows[i].goal,
                      rows[i].prio, score_of(rows[i]));
        lines.push_back(std::string(buf));
    }
    return lines;
}

std::vector<std::string> rank(Store &st, const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    if (tokens.size() != 3) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string selector;
    std::string code = parse_selector_tok(tokens[1], selector);
    if (!code.empty()) {
        lines.push_back("ERR " + code);
        return lines;
    }
    int topn = 0;
    code = parse_count_tok(tokens[2], 64, topn);
    if (!code.empty()) {
        lines.push_back("ERR " + code);
        return lines;
    }
    std::vector<Entry> entries;
    std::vector<std::string> ids = st.ids_sorted();
    for (int i = 0; i < static_cast<int>(ids.size()); i += 1) {
        entries.push_back(*st.find(ids[i]));
    }
    std::vector<Entry> rows = rank_rows(entries, selector, topn);
    std::vector<std::string> body = format_rows(rows);
    for (int i = 0; i < static_cast<int>(body.size()); i += 1) {
        lines.push_back(body[i]);
    }
    char buf[64];
    std::snprintf(buf, sizeof(buf), "RANKED %d %d",
                  static_cast<int>(rows.size()), static_cast<int>(entries.size()));
    lines.push_back(std::string(buf));
    return lines;
}
