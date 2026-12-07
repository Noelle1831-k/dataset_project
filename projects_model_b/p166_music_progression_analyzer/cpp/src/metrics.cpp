#include "common.hpp"

using namespace std;
using namespace engine;

string engine::renderTrack(const Track &track) {
    return "TRACK id=" + track.ident + " key=" + track.key + " mode=" + track.mode +
           " len=" + to_string(track.length()) + " tension=" + to_string(track.tension) +
           " complexity=" + to_string(track.complexity) + " density=" + to_string(track.density) +
           " chords=" + progressionText(track.chords);
}

i64 engine::integerMean(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return values.empty() ? 0 : total / static_cast<i64>(values.size());
}

i64 engine::integerMedian(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

string engine::metricLine(const string &label, const vector<i64> &values) {
    if (values.empty()) {
        return label + " mean=0 median=0 min=0 max=0";
    }
    i64 low = *min_element(values.begin(), values.end());
    i64 high = *max_element(values.begin(), values.end());
    return label + " mean=" + to_string(integerMean(values)) +
           " median=" + to_string(integerMedian(values)) +
           " min=" + to_string(low) + " max=" + to_string(high);
}

vector<string> engine::applyReport(const Registry &registry, const Args &args) {
    rejectUnknown(args, set<string>{"top"});
    i64 top = parseInteger(hasArg(args, "top") ? args.at("top") : "3", 0, 10);
    vector<Track> tracks = registry.values();
    vector<i64> lengths;
    vector<i64> tensions;
    vector<i64> complexities;
    i64 totalChords = 0;
    for (const Track &track : tracks) {
        lengths.push_back(track.length());
        tensions.push_back(track.tension);
        complexities.push_back(track.complexity);
        totalChords += track.length();
    }
    pair<int, int> modes = registry.counters();
    vector<string> lines = {
        "REPORT tracks=" + to_string(tracks.size()) + " chords=" + to_string(totalChords) +
        " major=" + to_string(modes.first) + " minor=" + to_string(modes.second)
    };
    lines.push_back(metricLine("LENGTH", lengths));
    lines.push_back(metricLine("TENSION", tensions));
    lines.push_back(metricLine("COMPLEXITY", complexities));
    const vector<string> &order = qualityOrder();
    vector<i64> counts(order.size(), 0);
    for (const Track &track : tracks) {
        for (const Chord &chord : track.chords) {
            for (size_t index = 0; index < order.size(); ++index) {
                if (order[index] == chord.quality) {
                    counts[index] += 1;
                }
            }
        }
    }
    string qualityLine = "QUALITY";
    for (size_t index = 0; index < order.size(); ++index) {
        qualityLine += " " + order[index] + "=" + to_string(counts[index]);
    }
    lines.push_back(qualityLine);
    vector<Track> leaders = tracks;
    sort(leaders.begin(), leaders.end(), [](const Track &left, const Track &right) {
        if (left.complexity != right.complexity) {
            return left.complexity > right.complexity;
        }
        if (left.tension != right.tension) {
            return left.tension > right.tension;
        }
        return left.ident < right.ident;
    });
    size_t limit = static_cast<size_t>(min<i64>(top, static_cast<i64>(leaders.size())));
    for (size_t index = 0; index < limit; ++index) {
        const Track &track = leaders[index];
        lines.push_back("TOP " + to_string(index + 1) + " id=" + track.ident +
                        " complexity=" + to_string(track.complexity));
    }
    return lines;
}
