#include "app.hpp"

#include <algorithm>

using namespace std;

static bool rankLess(const Item &a, const Item &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.year != b.year) {
        return a.year > b.year;
    }
    return a.id < b.id;
}

vector<Item> rankItems(Store &st, const string &medium) {
    vector<Item> out;
    for (const Item &rec : st.ordered()) {
        if (medium == "*" || rec.medium == medium) {
            out.push_back(rec);
        }
    }
    sort(out.begin(), out.end(), rankLess);
    return out;
}

vector<Item> topK(Store &st, const string &medium, int k) {
    vector<Item> pool = rankItems(st, medium);
    if (k < (int)pool.size()) {
        pool.resize((size_t)k);
    }
    return pool;
}

vector<string> renderRank(const vector<Item> &rows) {
    vector<string> lines;
    lines.push_back("RANK " + to_string(rows.size()));
    int pos = 1;
    while (pos <= (int)rows.size()) {
        const Item &rec = rows[(size_t)(pos - 1)];
        lines.push_back("POS " + to_string(pos) + " " + rec.id + " " + to_string(rec.score) +
                        " " + to_string(rec.year));
        pos += 1;
    }
    return lines;
}
