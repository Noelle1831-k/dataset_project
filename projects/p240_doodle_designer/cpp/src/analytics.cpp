#include "app.hpp"

vector<string> statsView(Doodle &doodle) {
    int count = static_cast<int>(doodle.strokes.size());
    long long total = 0;
    vector<long long> inks;
    for (const Stroke &stroke : doodle.strokes) {
        total += stroke.ink;
        inks.push_back(stroke.ink);
    }
    sort(inks.begin(), inks.end());
    long long mean = 0;
    long long median = 0;
    long long minimum = 0;
    long long maximum = 0;
    if (count > 0) {
        mean = total / count;
        median = inks[(count - 1) / 2];
        minimum = inks[0];
        maximum = inks[count - 1];
    }
    string line = "STATS layers=" + to_string(doodle.layers.size());
    line += " strokes=" + to_string(count);
    line += " ink=" + to_string(total);
    line += " mean=" + to_string(mean);
    line += " median=" + to_string(median);
    line += " min=" + to_string(minimum);
    line += " max=" + to_string(maximum);
    line += " undo=" + to_string(depth(doodle));
    return {line};
}

vector<string> histogramView(Doodle &doodle, int buckets) {
    vector<int> counts(buckets, 0);
    long long maximum = 0;
    for (const Stroke &stroke : doodle.strokes) {
        if (stroke.ink > maximum) {
            maximum = stroke.ink;
        }
    }
    for (const Stroke &stroke : doodle.strokes) {
        long long slot = stroke.ink * buckets / (maximum + 1);
        counts[slot] += 1;
    }
    string line = "HIST " + to_string(buckets);
    for (int value : counts) {
        line += " " + to_string(value);
    }
    return {line};
}
