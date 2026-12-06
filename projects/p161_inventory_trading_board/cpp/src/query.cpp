#include "app.hpp"

namespace {

bool matches(const Listing *listing, const std::string &keyword,
             ll max_price) {
    if (!listing->active() || listing->price > max_price) {
        return false;
    }
    std::string name = lower_ascii(listing->name);
    std::string category = lower_ascii(listing->category);
    if (name.find(keyword) != std::string::npos) {
        return true;
    }
    return category.find(keyword) != std::string::npos;
}

bool listing_compare(const Listing *left, const Listing *right) {
    if (left->price != right->price) {
        return left->price < right->price;
    }
    return compare_ids(left->item_id, right->item_id) < 0;
}

}

std::string search_listings(Board &board,
                            const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    ll max_price = 0;
    if (!valid_word(args[0]) ||
        !bounded_int(args[1], 0, 1000000000, max_price)) {
        return "ERR ARG";
    }
    std::string keyword = lower_ascii(args[0]);
    std::vector<const Listing *> rows;
    for (const Listing *listing : board.active_listings()) {
        if (matches(listing, keyword, max_price)) {
            rows.push_back(listing);
        }
    }
    std::sort(rows.begin(), rows.end(), listing_compare);
    std::string output = "RESULT " + std::to_string(rows.size());
    for (const Listing *item : rows) {
        output += "\n" + item->item_id + " " + item->owner + " " +
                  std::to_string(item->price) + " " +
                  std::to_string(item->qty) + " " + item->name + " " +
                  item->category;
    }
    return output;
}
