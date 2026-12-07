#include "app.hpp"

/* Filtering queries over the ledger plus ranked top-K slices. */

std::vector<std::string> list_category(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2u) {
        return {"ERR SYNTAX"};
    }
    const std::string &cat = tokens[1];
    if (!valid_cat(cat)) {
        return {"ERR CAT"};
    }
    std::vector<Expense> rows = store_all(store);
    std::vector<Expense> kept;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (rows[i].cat == cat) {
            kept.push_back(rows[i]);
        }
    }
    std::vector<Expense> ordered = by_amount_then_id(kept);
    std::ostringstream head;
    head << "LIST " << cat << " " << ordered.size();
    std::vector<std::string> lines;
    lines.push_back(head.str());
    for (size_t i = 0; i < ordered.size(); i += 1) {
        std::ostringstream row;
        row << ordered[i].eid << " " << ordered[i].amount << " " << ordered[i].day;
        lines.push_back(row.str());
    }
    return lines;
}

std::vector<std::string> top_expenses(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2u) {
        return {"ERR SYNTAX"};
    }
    if (!all_digits(tokens[1])) {
        return {"ERR SYNTAX"};
    }
    ll k = 0;
    if (!parse_uint(tokens[1], MAX_TOP, k) || k < 1) {
        return {"ERR ARG"};
    }
    std::vector<Expense> ordered = top_k(store_all(store), static_cast<size_t>(k));
    std::ostringstream head;
    head << "TOP " << k << " " << ordered.size();
    std::vector<std::string> lines;
    lines.push_back(head.str());
    size_t index = 0;
    while (index < ordered.size()) {
        std::ostringstream row;
        row << ordered[index].eid << " " << ordered[index].cat << " " << ordered[index].amount;
        lines.push_back(row.str());
        index += 1;
    }
    return lines;
}
