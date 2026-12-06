#include "app.hpp"

#include <algorithm>

using namespace std;

Store::Store() : cacheValid(false) {
}

Star *storeGet(Store &store, const string &sid) {
    map<string, Star>::iterator it = store.stars.find(sid);
    if (it == store.stars.end()) {
        return NULL;
    }
    return &it->second;
}

void storePut(Store &store, const Star &star) {
    store.stars[star.sid] = star;
    store.cacheValid = false;
}

bool storeDrop(Store &store, const string &sid) {
    map<string, Star>::iterator it = store.stars.find(sid);
    if (it == store.stars.end()) {
        return false;
    }
    store.stars.erase(it);
    store.cacheValid = false;
    return true;
}

static void buildCache(Store &store) {
    store.consCache.clear();
    for (map<string, Star>::const_iterator it = store.stars.begin();
         it != store.stars.end(); ++it) {
        store.consCache[it->second.cons].push_back(it->first);
    }
    store.cacheValid = true;
}

vector<string> idsFor(Store &store, const string &cons) {
    if (cons == "*") {
        vector<string> all;
        for (map<string, Star>::const_iterator it = store.stars.begin();
             it != store.stars.end(); ++it) {
            all.push_back(it->first);
        }
        sort(all.begin(), all.end());
        return all;
    }
    if (!store.cacheValid) {
        buildCache(store);
    }
    map<string, vector<string> >::iterator bucket = store.consCache.find(cons);
    if (bucket == store.consCache.end()) {
        return vector<string>();
    }
    vector<string> ids = bucket->second;
    sort(ids.begin(), ids.end());
    return ids;
}
