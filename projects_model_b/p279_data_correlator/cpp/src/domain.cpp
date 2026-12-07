#include "common.hpp"

using namespace std;
using namespace engine;

Series engine::buildSeries(const string &ident, const string &name,
                           const string &group) {
    if (group != "X" && group != "Y" && group != "Z") {
        throw ProtocolError("GROUP");
    }
    Series series;
    series.ident = ident;
    series.name = name;
    series.group = group;
    return series;
}

Series engine::cloneSeries(const Series &series) {
    Series copy;
    copy.ident = series.ident;
    copy.name = series.name;
    copy.group = series.group;
    copy.samples = series.samples;
    return copy;
}

void engine::appendSample(Series &series, i64 value) {
    series.samples.push_back(value);
}

void engine::replaceSample(Series &series, size_t index, i64 value) {
    series.samples[index] = value;
}

bool engine::isEligiblePair(const Series &left, const Series &right) {
    return min(left.samples.size(), right.samples.size()) >= 3;
}

string engine::classifyStrength(i64 basis_points) {
    i64 magnitude = llabs(basis_points);
    if (magnitude == 0) {
        return "none";
    }
    if (magnitude < 3000) {
        return "weak";
    }
    if (magnitude < 7000) {
        return "moderate";
    }
    return "strong";
}

string engine::coefficientDirection(i64 basis_points) {
    if (basis_points > 0) {
        return "positive";
    }
    if (basis_points < 0) {
        return "negative";
    }
    return "none";
}

vector<Series> engine::snapshotPayload(const vector<Series> &series_list) {
    vector<Series> result;
    result.reserve(series_list.size());
    for (const Series &series : series_list) {
        result.push_back(cloneSeries(series));
    }
    return result;
}
