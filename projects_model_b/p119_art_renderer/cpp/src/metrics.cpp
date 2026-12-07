#include "common.hpp"

using namespace std;
using namespace engine;

i64 met::score(const Layer &layer) {
    const i64 density = dom::density(layer);
    const i64 tone = layer.intensity;
    i64 bonus = (layer.filterTotal * 3) / 2;
    if (bonus > kBonusCap) {
        bonus = kBonusCap;
    }
    return (density * 3) / 4 + (tone * 2) / 5 + bonus;
}

void met::aggregate(const vector<i64> &values, i64 &mean, i64 &median) {
    mean = 0;
    median = 0;
    if (values.empty()) {
        return;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    const size_t count = ordered.size();
    mean = total / static_cast<i64>(count);
    if (count % 2 == 1) {
        median = ordered[count / 2];
    } else {
        median = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
}

string met::layerLine(const Layer &layer) {
    return "OK LAYER id=" + layer.id + " cols=" + to_string(layer.cols) + " rows=" +
           to_string(layer.rows) + " palette=" + to_string(layer.palette) + " strokes=" +
           to_string(layer.strokes) + " intensity=" + to_string(layer.intensity) +
           " filters=" + to_string(layer.filterCount) + " score=" + to_string(score(layer)) +
           " status=" + (layer.live ? "LIVE" : "ARCHIVED");
}

string met::rankLine(i64 position, const Layer &layer, i64 value) {
    return "RANK " + to_string(position) + " id=" + layer.id + " score=" + to_string(value);
}

string met::rankFooter(i64 count, i64 mean, i64 median) {
    return "OK RANK count=" + to_string(count) + " mean=" + to_string(mean) +
           " median=" + to_string(median);
}

string met::packetLine(const string &id, i64 strokes, i64 intensity) {
    return "OK STROKE id=" + id + " strokes=" + to_string(strokes) +
           " intensity=" + to_string(intensity);
}
