#include "app.hpp"

#include <algorithm>

using namespace std;

static vector<Star> collectRows(Store &store, const string &cons) {
    vector<Star> rows;
    vector<string> ids = idsFor(store, cons);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Star *star = storeGet(store, ids[i]);
        if (star != NULL) {
            rows.push_back(*star);
        }
    }
    return rows;
}

static long long meanOf(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

static long long medianOf(vector<Star> &rows) {
    if (rows.empty()) {
        return 0;
    }
    sort(rows.begin(), rows.end(), [](const Star &a, const Star &b) {
        if (a.mag != b.mag) {
            return a.mag < b.mag;
        }
        return a.sid < b.sid;
    });
    size_t index = (rows.size() - 1) / 2;
    return rows[index].mag;
}

static string extreme(vector<Star> &rows, bool wantBright) {
    if (rows.empty()) {
        return "-";
    }
    const Star *best = &rows[0];
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Star &star = rows[i];
        if (wantBright) {
            if (star.mag > best->mag) {
                best = &star;
            } else if (star.mag == best->mag && star.sid < best->sid) {
                best = &star;
            }
        } else if (star.mag < best->mag) {
            best = &star;
        } else if (star.mag == best->mag && star.sid < best->sid) {
            best = &star;
        }
    }
    return best->sid;
}

Stats summarize(Store &store, const string &cons) {
    vector<Star> rows = collectRows(store, cons);
    long long total = 0;
    for (size_t i = 0; i < rows.size(); i += 1) {
        total += rows[i].mag;
    }
    Stats stats;
    stats.count = static_cast<long long>(rows.size());
    stats.total = total;
    stats.mean = meanOf(total, stats.count);
    stats.median = medianOf(rows);
    stats.brightest = extreme(rows, true);
    stats.faintest = extreme(rows, false);
    return stats;
}
