#include "app.hpp"

using namespace std;

struct Totals {
    long long count;
    long long sumSize;
    long long sumDur;
    long long oldest;
    long long newest;
    vector<long long> durations;
};

Totals summarize(Store &store) {
    Totals agg;
    agg.count = 0;
    agg.sumSize = 0;
    agg.sumDur = 0;
    agg.oldest = 0;
    agg.newest = 0;
    for (size_t i = 0; i < store.items.size(); ++i) {
        const Media &rec = store.items[i];
        agg.count += 1;
        agg.sumSize += rec.size;
        agg.sumDur += rec.dur;
        agg.durations.push_back(rec.dur);
        if (agg.oldest == 0 || rec.date < agg.oldest) {
            agg.oldest = rec.date;
        }
        if (rec.date > agg.newest) {
            agg.newest = rec.date;
        }
    }
    sort(agg.durations.begin(), agg.durations.end());
    return agg;
}

string statsLine(Store &store) {
    Totals agg = summarize(store);
    long long mean = 0;
    long long median = 0;
    if (agg.count > 0) {
        mean = agg.sumSize / agg.count;
        median = agg.durations[(agg.count - 1) / 2];
    }
    return "OK STATS " + to_string(agg.count) + " " + to_string(agg.sumSize) + " " +
           to_string(agg.sumDur) + " " + to_string(mean) + " " + to_string(median) + " " +
           to_string(kindCount(store, "IMG")) + " " + to_string(kindCount(store, "VID")) + " " +
           to_string(kindCount(store, "AUD")) + " " + to_string(agg.oldest) + " " +
           to_string(agg.newest);
}
