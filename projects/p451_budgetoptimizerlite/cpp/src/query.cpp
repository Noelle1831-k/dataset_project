#include "app.hpp"

std::string row_of(const Entry &e) {
    char buf[160];
    std::snprintf(buf, sizeof(buf), "ENTRY %s %s %d %s %d %d %d",
                  e.eid.c_str(), e.kind.c_str(), e.amount, e.cat.c_str(),
                  e.goal, e.prio, e.balance());
    return std::string(buf);
}

static std::vector<Entry> select_kind(Store &st, const std::string &kind) {
    std::vector<Entry> out;
    std::vector<std::string> ids = st.ids_sorted();
    for (int i = 0; i < static_cast<int>(ids.size()); i += 1) {
        Entry *e = st.find(ids[i]);
        if (kind == "ALL" || e->kind == kind) {
            out.push_back(*e);
        }
    }
    return out;
}

std::vector<std::string> list_category_rows(Store &st, const std::string &cat) {
    std::vector<Entry> rows = st.by_category(cat);
    std::vector<std::string> lines;
    for (int i = 0; i < static_cast<int>(rows.size()); i += 1) {
        lines.push_back(row_of(rows[i]));
    }
    char buf[96];
    std::snprintf(buf, sizeof(buf), "SUBCAT %s %d", cat.c_str(),
                  static_cast<int>(rows.size()));
    lines.push_back(std::string(buf));
    return lines;
}

std::vector<std::string> list_entries(Store &st, const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string selector;
    std::string code = parse_selector_tok(tokens[1], selector);
    if (!code.empty()) {
        std::string cat;
        std::string catCode = parse_cat_tok(tokens[1], cat);
        if (!catCode.empty()) {
            lines.push_back("ERR " + catCode);
            return lines;
        }
        return list_category_rows(st, cat);
    }
    std::vector<Entry> rows = select_kind(st, selector);
    for (int i = 0; i < static_cast<int>(rows.size()); i += 1) {
        lines.push_back(row_of(rows[i]));
    }
    char buf[64];
    std::snprintf(buf, sizeof(buf), "TOTAL %d", static_cast<int>(rows.size()));
    lines.push_back(std::string(buf));
    return lines;
}

std::vector<Entry> over_goal(Store &st) {
    std::vector<Entry> hits;
    std::vector<Entry> exps = st.expenses();
    for (int i = 0; i < static_cast<int>(exps.size()); i += 1) {
        if (exps[i].goal <= 0) {
            continue;
        }
        if (exps[i].amount > exps[i].goal) {
            hits.push_back(exps[i]);
        }
    }
    return hits;
}

std::vector<Entry> in_band(Store &st, int low, int high) {
    std::vector<Entry> hits;
    std::vector<std::string> ids = st.ids_sorted();
    for (int i = 0; i < static_cast<int>(ids.size()); i += 1) {
        Entry *e = st.find(ids[i]);
        if (e->amount < low) {
            continue;
        }
        if (e->amount > high) {
            continue;
        }
        hits.push_back(*e);
    }
    return hits;
}
