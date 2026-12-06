#include "app.hpp"

using namespace std;

static int countKind(Catalog &cat, const string &kind) {
    int n = 0;
    vector<int> ids = catalogIds(cat);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Object *obj = catalogFind(cat, ids[i]);
        if (obj == NULL) {
            continue;
        }
        if (obj->kind == kind) {
            n += 1;
        }
    }
    return n;
}

int medianMagnitude(Catalog &cat, int &meanOut) {
    vector<int> mags;
    long long total = 0;
    vector<int> ids = catalogIds(cat);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Object *obj = catalogFind(cat, ids[i]);
        if (obj == NULL) {
            continue;
        }
        mags.push_back(obj->mag);
        total += obj->mag;
    }
    if (mags.empty()) {
        meanOut = 0;
        return 0;
    }
    sort(mags.begin(), mags.end());
    int count = (int)mags.size();
    meanOut = (int)(total / count);
    int mid = count / 2;
    if (count % 2 == 1) {
        return mags[mid];
    }
    long long pairSum = (long long)mags[mid - 1] + mags[mid];
    return (int)(pairSum / 2);
}

static string brightestId(Catalog &cat) {
    vector<int> ids = catalogIds(cat);
    Object *best = NULL;
    for (size_t i = 0; i < ids.size(); i += 1) {
        Object *obj = catalogFind(cat, ids[i]);
        if (obj == NULL) {
            continue;
        }
        if (best == NULL) {
            best = obj;
        } else if (obj->mag < best->mag) {
            best = obj;
        } else if (obj->mag == best->mag && obj->id < best->id) {
            best = obj;
        }
    }
    if (best == NULL) {
        return "none";
    }
    return to_string(best->id);
}

string statsLine(Catalog &cat) {
    int mean = 0;
    int median = medianMagnitude(cat, mean);
    int count = catalogCount(cat);
    char buf[256];
    snprintf(buf, sizeof(buf),
             "STATS count=%d star=%d planet=%d galaxy=%d nebula=%d mean=%d median=%d brightest=%s",
             count, countKind(cat, "star"), countKind(cat, "planet"),
             countKind(cat, "galaxy"), countKind(cat, "nebula"),
             mean, median, brightestId(cat).c_str());
    return string(buf);
}
