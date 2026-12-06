#include "app.hpp"

#include <algorithm>

using namespace std;

static bool brighter(const Star &a, const Star &b) {
    if (a.mag != b.mag) {
        return a.mag > b.mag;
    }
    return a.sid < b.sid;
}

vector<Star> listRange(Store &store, const string &cons,
                       long long low, long long high) {
    vector<Star> rows;
    vector<string> ids = idsFor(store, cons);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Star *star = storeGet(store, ids[i]);
        if (star == NULL) {
            continue;
        }
        if (star->mag < low || star->mag > high) {
            continue;
        }
        rows.push_back(*star);
    }
    sort(rows.begin(), rows.end(), brighter);
    return rows;
}

long long zoomBox(Store &store, long long ra0, long long ra1,
                  long long dec0, long long dec1, string &label) {
    vector<Star> hits;
    for (map<string, Star>::const_iterator it = store.stars.begin();
         it != store.stars.end(); ++it) {
        const Star &star = it->second;
        if (star.ra < ra0 || star.ra > ra1) {
            continue;
        }
        if (star.dec < dec0 || star.dec > dec1) {
            continue;
        }
        hits.push_back(star);
    }
    const Star *best = NULL;
    for (size_t i = 0; i < hits.size(); i += 1) {
        const Star &star = hits[i];
        if (best == NULL) {
            best = &star;
            continue;
        }
        if (star.mag > best->mag) {
            best = &star;
        } else if (star.mag == best->mag && star.sid < best->sid) {
            best = &star;
        }
    }
    if (best == NULL) {
        label = "-";
    } else {
        label = best->sid;
    }
    return static_cast<long long>(hits.size());
}
