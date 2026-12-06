#include "app.hpp"

using namespace std;

static bool brighterFirst(const Object &a, const Object &b) {
    if (a.mag != b.mag) {
        return a.mag < b.mag;
    }
    return a.id < b.id;
}

vector<int> rankCatalog(Catalog &cat, int k) {
    if (k <= 0) {
        return vector<int>();
    }
    vector<Object> rows;
    vector<int> ids = catalogIds(cat);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Object *obj = catalogFind(cat, ids[i]);
        if (obj != NULL) {
            rows.push_back(*obj);
        }
    }
    sort(rows.begin(), rows.end(), brighterFirst);
    vector<int> out;
    int limit = k;
    if (limit > (int)rows.size()) {
        limit = (int)rows.size();
    }
    for (int i = 0; i < limit; i += 1) {
        out.push_back(rows[i].id);
    }
    return out;
}

vector<int> topByField(Catalog &cat, const string &field, int limit) {
    vector<pair<int, int> > rows;
    vector<int> ids = catalogIds(cat);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Object *obj = catalogFind(cat, ids[i]);
        if (obj == NULL) {
            continue;
        }
        int key = obj->mag;
        if (field == "ra") {
            key = obj->ra;
        } else if (field == "dec") {
            key = obj->dec;
        }
        rows.push_back(make_pair(key, ids[i]));
    }
    sort(rows.begin(), rows.end());
    vector<int> out;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (limit >= 0 && (int)i >= limit) {
            break;
        }
        out.push_back(rows[i].second);
    }
    return out;
}

int magnitudeSpread(Catalog &cat) {
    vector<int> ids = catalogIds(cat);
    if (ids.empty()) {
        return 0;
    }
    int lo = 0;
    int hi = 0;
    bool first = true;
    for (size_t i = 0; i < ids.size(); i += 1) {
        Object *obj = catalogFind(cat, ids[i]);
        if (obj == NULL) {
            continue;
        }
        if (first) {
            lo = obj->mag;
            hi = obj->mag;
            first = false;
        } else {
            if (obj->mag < lo) {
                lo = obj->mag;
            }
            if (obj->mag > hi) {
                hi = obj->mag;
            }
        }
    }
    if (first) {
        return 0;
    }
    return idiv(hi - lo, 1);
}
