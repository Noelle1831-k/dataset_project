#include "app.hpp"

using namespace std;

void catalogInit(Catalog &cat) {
    cat.items.clear();
    cat.order.clear();
}

int catalogCount(const Catalog &cat) {
    return (int)cat.order.size();
}

bool catalogFull(const Catalog &cat) {
    return (int)cat.order.size() >= MAX_OBJECTS;
}

Object *catalogFind(Catalog &cat, int id) {
    map<int, Object>::iterator it = cat.items.find(id);
    if (it == cat.items.end()) {
        return NULL;
    }
    return &it->second;
}

bool catalogInsert(Catalog &cat, const Object &obj) {
    if (cat.items.count(obj.id) > 0) {
        return false;
    }
    if (catalogFull(cat)) {
        return false;
    }
    cat.items[obj.id] = obj;
    cat.order.push_back(obj.id);
    return true;
}

bool catalogRemove(Catalog &cat, int id) {
    if (cat.items.count(id) == 0) {
        return false;
    }
    cat.items.erase(id);
    vector<int>::iterator it = cat.order.begin();
    while (it != cat.order.end()) {
        if (*it == id) {
            cat.order.erase(it);
            break;
        }
        it += 1;
    }
    return true;
}

vector<int> catalogIds(const Catalog &cat) {
    vector<int> out = cat.order;
    sort(out.begin(), out.end());
    return out;
}

void observerInit(Observer &obs) {
    obs.lat = 0;
    obs.lon = 0;
    obs.utc = 0;
    obs.active = false;
}

void observerConfigure(Observer &obs, int lat, int lon, int utc) {
    obs.lat = lat;
    obs.lon = lon;
    obs.utc = utc;
    obs.active = true;
}

int normalizeDeg(int value, int span) {
    int r = value % span;
    if (r < 0) {
        r += span;
    }
    return r;
}

int observerLst(const Observer &obs) {
    return normalizeDeg(obs.utc * 250 + obs.lon, 360000);
}

int idiv(int num, int den) {
    if (den == 0) {
        return 0;
    }
    bool neg = (num < 0) != (den < 0);
    int q = (int)(abs(num) / abs(den));
    return neg ? -q : q;
}
