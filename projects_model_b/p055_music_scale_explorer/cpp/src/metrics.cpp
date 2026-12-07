#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 averageBasisPoints(i64 total, i64 count) {
    if (count == 0) {
        return 0;
    }
    return (total * 10000) / count;
}

i64 percentile(const vector<int> &values, int percent) {
    if (values.empty()) {
        return 0;
    }
    size_t index = ((values.size() - 1) * static_cast<size_t>(percent)) / 100;
    return values[index];
}

ReportValues evaluateMetrics(const vector<Scale> &scales) {
    ReportValues values;
    if (scales.empty()) {
        return values;
    }
    vector<int> ratings;
    ratings.reserve(scales.size());
    i64 unique_min = numeric_limits<i64>::max();
    i64 unique_max = numeric_limits<i64>::min();
    for (const Scale &scale : scales) {
        ratings.push_back(scale.rating);
        i64 unique = scale.uniqueCount();
        unique_min = min(unique_min, unique);
        unique_max = max(unique_max, unique);
    }
    sort(ratings.begin(), ratings.end());
    values.count = static_cast<i64>(scales.size());
    for (int rating : ratings) {
        values.total_rating += rating;
    }
    values.avg_bp = averageBasisPoints(values.total_rating, values.count);
    values.median = ratings[ratings.size() / 2];
    values.p90 = percentile(ratings, 90);
    const Scale *leader = topScale(scales);
    values.top = leader == nullptr ? "-" : leader->id;
    values.unique_min = unique_min;
    values.unique_max = unique_max;
    return values;
}

string renderReport(const ReportValues &values) {
    ostringstream out;
    out << "OK REPORT count=" << values.count
        << " total_rating=" << values.total_rating
        << " avg_bp=" << values.avg_bp
        << " median=" << values.median
        << " p90=" << values.p90
        << " top=" << values.top
        << " unique_min=" << values.unique_min
        << " unique_max=" << values.unique_max;
    return out.str();
}

string renderFilterRow(const Scale &scale) {
    ostringstream out;
    out << "ITEM id=" << scale.id << " name=" << scale.name
        << " root=" << scale.root << " rating=" << scale.rating
        << " degrees=" << scale.degrees() << " span=" << scale.span();
    return out.str();
}

string renderScale(const Scale &scale) {
    ostringstream out;
    out << "OK SCALE id=" << scale.id << " name=" << scale.name
        << " root=" << scale.root << " rating=" << scale.rating
        << " degrees=" << scale.degrees() << " span=" << scale.span()
        << " unique=" << scale.uniqueCount()
        << " pattern=" << scale.patternText()
        << " pitches=" << scale.pitchesText();
    return out.str();
}

} // namespace engine
