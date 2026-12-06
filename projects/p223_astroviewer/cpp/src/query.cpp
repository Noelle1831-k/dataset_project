#include "app.hpp"

using namespace std;

int sinScaled(int angleMdeg) {
    int x = normalizeDeg(angleMdeg, 360000);
    int sign = 1;
    if (x >= 180000) {
        x -= 180000;
        sign = -1;
    }
    int deg = x / 1000;
    long long f = (long long)deg * (180 - deg);
    long long num = 4LL * f * SCALE;
    long long den = 40500LL - f;
    int value = (int)(num / den);
    return sign * value;
}

int cosScaled(int angleMdeg) {
    return sinScaled(angleMdeg + 90000);
}

int hourAngle(int lstMdeg, int raMdeg) {
    int diff = normalizeDeg(lstMdeg - raMdeg, 360000);
    if (diff > 180000) {
        diff -= 360000;
    }
    return diff;
}

int altitudeMdeg(const Observer &obs, const Object &obj) {
    int ha = hourAngle(observerLst(obs), obj.ra);
    long long termA = (long long)sinScaled(obj.dec) * sinScaled(obs.lat) / SCALE;
    long long termB = (long long)cosScaled(obj.dec) * cosScaled(obs.lat) / SCALE;
    termB = termB * cosScaled(ha) / SCALE;
    long long sinAlt = termA + termB;
    return (int)(sinAlt * 57296LL / SCALE);
}

bool objectMatches(const Object &obj, const string &needle) {
    if (startsWith(lowerAscii(obj.name), needle)) {
        return true;
    }
    if (startsWith(lowerAscii(obj.cons), needle)) {
        return true;
    }
    if (lowerAscii(obj.kind) == needle) {
        return true;
    }
    return false;
}

vector<int> searchCatalog(Catalog &cat, const string &token) {
    string needle = lowerAscii(token);
    vector<int> hits;
    vector<int> ids = catalogIds(cat);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Object *obj = catalogFind(cat, ids[i]);
        if (obj == NULL) {
            continue;
        }
        if (objectMatches(*obj, needle)) {
            hits.push_back(ids[i]);
        }
    }
    return hits;
}

vector<int> visibleCatalog(Catalog &cat, const Observer &obs,
                           int minAlt, int maxMag) {
    vector<pair<int, int> > rows;
    vector<int> ids = catalogIds(cat);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Object *obj = catalogFind(cat, ids[i]);
        if (obj == NULL) {
            continue;
        }
        if (obj->mag > maxMag) {
            continue;
        }
        int alt = altitudeMdeg(obs, *obj);
        if (alt < minAlt) {
            continue;
        }
        rows.push_back(make_pair(alt, ids[i]));
    }
    sort(rows.begin(), rows.end(), [](const pair<int, int> &a, const pair<int, int> &b) {
        if (a.first != b.first) {
            return a.first > b.first;
        }
        return a.second < b.second;
    });
    vector<int> out;
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i].second);
    }
    return out;
}
