#include "app.hpp"

std::vector<Receipt> order_by_rank(std::vector<Receipt> items) {
    std::sort(items.begin(), items.end(), compare_ranked);
    return items;
}

std::vector<Receipt> select_top(const Store &store, long long k,
                                const std::string &category,
                                long long date_lo, long long date_hi) {
    std::vector<Receipt> found = scan(store, category, date_lo, date_hi,
                                      0, MAX_AMOUNT);
    std::vector<Receipt> ordered = order_by_rank(found);
    if ((long long)ordered.size() > k) {
        ordered.resize((size_t)k);
    }
    return ordered;
}

std::vector<std::string> handle_top(const Store &store,
                                    const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 4) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    long long k = 0;
    if (!parse_int(args[0], 1, RANK_LIMIT, k)) {
        lines.push_back("ERR LIMIT");
        return lines;
    }
    std::string category;
    if (!parse_category(args[1], true, category)) {
        lines.push_back("ERR NAME");
        return lines;
    }
    long long date_lo = 0;
    if (!parse_date(args[2], date_lo)) {
        lines.push_back("ERR DATE");
        return lines;
    }
    long long date_hi = 0;
    if (!parse_date(args[3], date_hi)) {
        lines.push_back("ERR DATE");
        return lines;
    }
    if (date_lo > date_hi) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    std::vector<Receipt> chosen = select_top(store, k, category,
                                            date_lo, date_hi);
    lines.push_back("TOP " + std::to_string(chosen.size()));
    for (size_t i = 0; i < chosen.size(); ++i) {
        lines.push_back(project(chosen[i]));
    }
    return lines;
}
