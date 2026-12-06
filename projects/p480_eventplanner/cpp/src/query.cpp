#include "app.hpp"

#include <algorithm>

using namespace std;

static bool query_less(const Vendor *a, const Vendor *b) {
    if (a->rating != b->rating) {
        return a->rating > b->rating;
    }
    if (a->price != b->price) {
        return a->price < b->price;
    }
    return a->vid < b->vid;
}

vector<string> cmd_query(Store &store, const vector<string> &toks) {
    if (toks.size() != 3) {
        return {"ERR SYNTAX"};
    }
    string category;
    int min_rating = 0;
    if (!parse_category(toks[1], category) || !parse_int(toks[2], 0, 10000, min_rating)) {
        return {"ERR ARG"};
    }
    vector<const Vendor *> picked;
    for (size_t i = 0; i < store.vendors.size(); i += 1) {
        const Vendor &vendor = store.vendors[i];
        if (vendor.category != category) {
            continue;
        }
        if (vendor.rating < min_rating) {
            continue;
        }
        picked.push_back(&vendor);
    }
    sort(picked.begin(), picked.end(), query_less);
    vector<string> lines;
    for (size_t i = 0; i < picked.size(); i += 1) {
        const Vendor *vendor = picked[i];
        lines.push_back("Q " + to_string(vendor->vid) + " " + vendor->name + " "
                        + to_string(vendor->price) + " "
                        + to_string(vendor->capacity) + " "
                        + to_string(vendor->rating));
    }
    lines.push_back("END " + to_string(picked.size()));
    return lines;
}
