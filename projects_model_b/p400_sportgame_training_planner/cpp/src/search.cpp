#include "common.hpp"
#include <algorithm>

namespace engine {
using namespace std;

bool srch_before(const Athlete &left, const Athlete &right) {
    if (left.total != right.total) {
        return left.total > right.total;
    }
    if (left.completed != right.completed) {
        return left.completed > right.completed;
    }
    return left.id < right.id;
}

vector<Athlete> srch_top_k(const vector<Athlete> &athletes, int limit,
                           const string &sport) {
    vector<Athlete> candidates;
    for (const Athlete &athlete : athletes) {
        if (sport.empty() || athlete.sport == sport) {
            candidates.push_back(athlete);
        }
    }
    sort(candidates.begin(), candidates.end(), srch_before);
    if (candidates.size() > static_cast<size_t>(limit)) {
        candidates.resize(static_cast<size_t>(limit));
    }
    return candidates;
}

vector<Athlete> srch_range_scan(const vector<Athlete> &athletes,
                                i64 lowTotal, i64 highTotal) {
    vector<Athlete> rows;
    for (const Athlete &athlete : athletes) {
        if (athlete.total >= lowTotal && athlete.total <= highTotal) {
            rows.push_back(athlete);
        }
    }
    return rows;
}
}
