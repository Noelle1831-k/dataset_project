#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Stats {
    i64 sessions;
    i64 total;
    i64 mean;
    i64 median;
    i64 maximum;
    i64 p90;
    string top;
};

i64 lowerMedian(const vector<i64> &ordered) {
    size_t size = ordered.size();
    size_t middle = size / 2;
    if (size % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

Stats summarize(const User &user) {
    if (user.entries.empty()) {
        throw EngineError(Status::Empty, "EMPTY", user.uid);
    }
    vector<i64> loads;
    map<string, i64> muscles;
    i64 total = 0;
    for (const Entry &entry : user.entries) {
        loads.push_back(entry.load);
        total += entry.load;
        muscles[entry.muscle] += entry.load;
    }
    sort(loads.begin(), loads.end());
    size_t count = loads.size();
    size_t p90Index = ((count - 1) * 9) / 10;
    string top;
    i64 topLoad = -1;
    for (const auto &pair : muscles) {
        if (pair.second > topLoad || (pair.second == topLoad && (top.empty() || pair.first < top))) {
            top = pair.first;
            topLoad = pair.second;
        }
    }
    return {static_cast<i64>(count), total, total / static_cast<i64>(count),
            lowerMedian(loads), loads.back(), loads[p90Index], top};
}

} // namespace

vector<string> MetricsCalculator::report(const UserRegistry &registry,
                                         const string &uidToken) const {
    string uid = decodeUid(uidToken);
    const User &user = registry.get(uid);
    Stats stats = summarize(user);
    string line = "REPORT " + uid
        + " sessions=" + to_string(stats.sessions)
        + " total=" + to_string(stats.total)
        + " mean=" + to_string(stats.mean)
        + " median=" + to_string(stats.median)
        + " max=" + to_string(stats.maximum)
        + " p90=" + to_string(stats.p90)
        + " top=" + stats.top;
    return {line};
}
