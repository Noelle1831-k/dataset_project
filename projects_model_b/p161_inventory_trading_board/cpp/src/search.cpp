#include "common.hpp"

namespace engine {
using namespace std;

bool srch_less(const SearchRow &left, const SearchRow &right) {
    // Price ascending, then rating descending, then listing id ascending.
    if (left.listing.price != right.listing.price) {
        return left.listing.price < right.listing.price;
    }
    if (left.rating != right.rating) {
        return left.rating > right.rating;
    }
    return left.listing.id < right.listing.id;
}

vector<SearchRow> srch_query(Registry &reg, const string &cat,
                             i64 max_price, i64 limit, size_t &total) {
    vector<SearchRow> matched;
    for (const auto &entry : reg.listings) {
        const Listing &listing = entry.second;
        if (!dom_category_matches(cat, listing.cat)) {
            continue;
        }
        if (listing.price > max_price) {
            continue;
        }
        SearchRow row;
        row.listing = listing;
        row.rating = reg_mean_bps(reg, listing.seller);
        matched.push_back(row);
    }
    sort(matched.begin(), matched.end(), srch_less);
    total = matched.size();
    vector<SearchRow> selected;
    for (size_t i = 0; i < matched.size(); i += 1) {
        if (static_cast<i64>(i) >= limit) {
            break;
        }
        selected.push_back(matched[i]);
    }
    return selected;
}

}  // namespace engine
