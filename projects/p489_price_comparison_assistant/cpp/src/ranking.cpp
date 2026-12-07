#include "app.hpp"

using namespace std;

bool compare_offer(const Offer &a, const Offer &b) {
    long long ta = a.total();
    long long tb = b.total();
    if (ta != tb) {
        return ta < tb;
    }
    if (a.rating != b.rating) {
        return a.rating > b.rating;
    }
    return a.oid < b.oid;
}

vector<Offer> sort_offers(const vector<Offer> &rows) {
    vector<Offer> ordered = rows;
    sort(ordered.begin(), ordered.end(), compare_offer);
    return ordered;
}

vector<Offer> top_k(const vector<Offer> &rows, size_t k) {
    vector<Offer> ordered = sort_offers(rows);
    if (k >= ordered.size()) {
        return ordered;
    }
    ordered.resize(k);
    return ordered;
}

vector<string> rank_lines(const vector<Offer> &rows) {
    vector<string> lines;
    int pos = 1;
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(format_ranked(pos, rows[i]));
        pos += 1;
    }
    return lines;
}

vector<string> listing_lines(const vector<Offer> &rows) {
    vector<string> lines;
    vector<Offer> ordered = sort_offers(rows);
    for (size_t i = 0; i < ordered.size(); i += 1) {
        lines.push_back(format_offer(ordered[i]));
    }
    return lines;
}

bool cheapest(const vector<Offer> &rows, Offer *out) {
    if (rows.empty()) {
        return false;
    }
    vector<Offer> ordered = sort_offers(rows);
    *out = ordered[0];
    return true;
}
