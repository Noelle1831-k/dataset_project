#include "app.hpp"

#include <algorithm>

using namespace std;

const char *RANK_KEYS[] = {"mag", "ra", "dec"};

long long rankKeyValue(const Star &star, const string &key) {
    if (key == "mag") {
        return star.mag;
    }
    if (key == "ra") {
        return star.ra;
    }
    return star.dec;
}

bool rankKeyKnown(const string &key) {
    for (size_t i = 0; i < 3; i += 1) {
        if (key == RANK_KEYS[i]) {
            return true;
        }
    }
    return false;
}

vector<Star> topK(Store &store, long long k, const string &key) {
    vector<Star> rows;
    if (k < 0) {
        return rows;
    }
    for (map<string, Star>::const_iterator it = store.stars.begin();
         it != store.stars.end(); ++it) {
        rows.push_back(it->second);
    }
    sort(rows.begin(), rows.end(), [&key](const Star &a, const Star &b) {
        long long left = rankKeyValue(a, key);
        long long right = rankKeyValue(b, key);
        if (left != right) {
            return left > right;
        }
        return a.sid < b.sid;
    });
    if (k == 0) {
        return vector<Star>();
    }
    if (k < static_cast<long long>(rows.size())) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}
