#include "app.hpp"

using namespace std;

Filters::Filters() {
    ok = false;
    has_max = false;
    max_total = 0;
    has_min = false;
    min_rating = 0;
    has_retailer = false;
}

Filters parse_filters(const vector<string> &args) {
    Filters bad;
    if (args.size() < 1 || args.size() > 4) {
        return bad;
    }
    if (!is_ident(args[0])) {
        return bad;
    }
    Filters good;
    good.ok = true;
    good.product = args[0];
    if (args.size() >= 2 && args[1] != "-") {
        long long value = 0;
        if (!parse_int(args[1], &value)) {
            return bad;
        }
        if (value < 0 || value > 99999999) {
            return bad;
        }
        good.has_max = true;
        good.max_total = value;
    }
    if (args.size() >= 3 && args[2] != "-") {
        long long value = 0;
        if (!parse_int(args[2], &value)) {
            return bad;
        }
        if (value < 0 || value > 500) {
            return bad;
        }
        good.has_min = true;
        good.min_rating = value;
    }
    if (args.size() >= 4 && args[3] != "-") {
        if (!is_ident(args[3])) {
            return bad;
        }
        good.has_retailer = true;
        good.retailer = args[3];
    }
    return good;
}

bool matches(const Offer &offer, const Filters &filters) {
    if (!offer.buyable()) {
        return false;
    }
    if (filters.has_max && offer.total() > filters.max_total) {
        return false;
    }
    if (filters.has_min && offer.rating < filters.min_rating) {
        return false;
    }
    if (filters.has_retailer && offer.retailer != filters.retailer) {
        return false;
    }
    return true;
}

vector<Offer> collect(const Store &store, const Filters &filters) {
    vector<Offer> rows;
    vector<Offer> everything = store.all();
    for (size_t i = 0; i < everything.size(); i += 1) {
        if (everything[i].product != filters.product) {
            continue;
        }
        if (matches(everything[i], filters)) {
            rows.push_back(everything[i]);
        }
    }
    return rows;
}

string format_offer(const Offer &offer) {
    string line = "OFFER " + offer.oid + " " + offer.product + " " + offer.retailer;
    line += " " + to_string(offer.total());
    line += " " + to_string(offer.rating);
    line += " " + to_string(offer.stock);
    line += " " + to_string(offer.coupon);
    return line;
}

string format_ranked(int pos, const Offer &offer) {
    string line = "RANK " + to_string(pos) + " " + offer.oid;
    line += " " + offer.product + " " + offer.retailer;
    line += " " + to_string(offer.total());
    line += " " + to_string(offer.rating);
    return line;
}
