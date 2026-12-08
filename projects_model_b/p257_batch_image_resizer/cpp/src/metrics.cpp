#include "common.hpp"
#include <algorithm>
#include <sstream>
using namespace std;
using namespace engine;

Metrics engine::calculateMetrics(const vector<ImageRecord> &records, i64 resized) {
    vector<i64> sizes;
    for (const ImageRecord &record : records) {
        sizes.push_back(record.area());
    }
    sort(sizes.begin(), sizes.end());
    Metrics data;
    data.resized = resized;
    data.count = static_cast<i64>(sizes.size());
    if (sizes.empty()) {
        return data;
    }
    for (i64 value : sizes) {
        data.total += value;
    }
    data.mean = data.total / data.count;
    i64 middle = data.count / 2;
    if (data.count % 2 == 1) {
        data.median = sizes[static_cast<size_t>(middle)];
    } else {
        data.median = (sizes[static_cast<size_t>(middle - 1)] +
                       sizes[static_cast<size_t>(middle)]) / 2;
    }
    i64 rank = (9 * data.count + 9) / 10;
    data.p90 = sizes[static_cast<size_t>(rank - 1)];
    for (i64 value : sizes) {
        if (value > data.mean * 2) {
            data.outliers += 1;
        }
    }
    return data;
}

string engine::renderReport(const vector<ImageRecord> &records, i64 resized) {
    Metrics data = calculateMetrics(records, resized);
    ostringstream out;
    out << "OK REPORT count=" << data.count << " resized=" << data.resized
        << " total=" << data.total << " mean=" << data.mean
        << " median=" << data.median << " p90=" << data.p90
        << " outliers=" << data.outliers;
    return out.str();
}
