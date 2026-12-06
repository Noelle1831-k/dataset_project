#include "app.hpp"

std::string project(const Receipt &receipt) {
    return "REC " + receipt.rid + " " + format_date(receipt.date) + " " +
           receipt.merchant + " " + std::to_string(receipt.amount) + " " +
           receipt.category;
}

bool in_window(const Receipt &receipt, const std::string &category,
               long long date_lo, long long date_hi,
               long long amount_lo, long long amount_hi) {
    if (category != "*" && receipt.category != category) {
        return false;
    }
    if (receipt.date < date_lo || receipt.date > date_hi) {
        return false;
    }
    if (receipt.amount < amount_lo || receipt.amount > amount_hi) {
        return false;
    }
    return true;
}

bool compare_ranked(const Receipt &left, const Receipt &right) {
    if (left.amount != right.amount) {
        return left.amount > right.amount;
    }
    return left.rid < right.rid;
}

std::vector<Receipt> scan(const Store &store, const std::string &category,
                          long long date_lo, long long date_hi,
                          long long amount_lo, long long amount_hi) {
    std::vector<Receipt> found;
    std::vector<Receipt> items = store.all_items();
    for (size_t i = 0; i < items.size(); ++i) {
        if (in_window(items[i], category, date_lo, date_hi,
                      amount_lo, amount_hi)) {
            found.push_back(items[i]);
        }
    }
    return found;
}

std::vector<std::string> handle_get(Store &store,
                                    const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string rid;
    if (!parse_id(args[0], rid)) {
        lines.push_back("ERR ID");
        return lines;
    }
    Receipt *receipt = store.get(rid);
    if (receipt == NULL) {
        lines.push_back("ERR NOTFOUND");
        return lines;
    }
    lines.push_back(project(*receipt));
    return lines;
}

std::vector<std::string> handle_list(Store &store,
                                     const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 3) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::string category;
    if (!parse_category(args[0], true, category)) {
        lines.push_back("ERR NAME");
        return lines;
    }
    long long low = 0;
    if (!parse_amount(args[1], true, low)) {
        lines.push_back("ERR AMOUNT");
        return lines;
    }
    long long high = 0;
    if (!parse_amount(args[2], true, high)) {
        lines.push_back("ERR AMOUNT");
        return lines;
    }
    if (low > high) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    std::vector<Receipt> found = scan(store, category, 0, 99999999, low, high);
    std::sort(found.begin(), found.end(), compare_ranked);
    lines.push_back("LIST " + std::to_string(found.size()));
    for (size_t i = 0; i < found.size(); ++i) {
        lines.push_back(project(found[i]));
    }
    return lines;
}
