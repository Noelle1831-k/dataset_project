#include "app.hpp"

using namespace std;

struct Stats {
    ll count;
    ll minStart;
    ll maxEnd;
    ll meanStart;
    ll outliers;
};

static bool collectMetrics(const Track &track, Stats &out) {
    size_t count = track.cues.size();
    if (count == 0) {
        return false;
    }
    ll totalStart = 0;
    ll totalDur = 0;
    ll minStart = effectiveStart(track, track.cues[0]);
    ll maxEnd = effectiveEnd(track, track.cues[0]);
    for (size_t i = 0; i < count; i += 1) {
        ll es = effectiveStart(track, track.cues[i]);
        ll ee = effectiveEnd(track, track.cues[i]);
        totalStart += es;
        totalDur += effectiveDuration(track, track.cues[i]);
        if (es < minStart) {
            minStart = es;
        }
        if (ee > maxEnd) {
            maxEnd = ee;
        }
    }
    ll meanStart = totalStart / (ll)count;
    ll meanDur = totalDur / (ll)count;
    ll threshold = meanDur * 2;
    ll outliers = 0;
    for (size_t i = 0; i < count; i += 1) {
        if (effectiveDuration(track, track.cues[i]) > threshold) {
            outliers += 1;
        }
    }
    out.count = (ll)count;
    out.minStart = minStart;
    out.maxEnd = maxEnd;
    out.meanStart = meanStart;
    out.outliers = outliers;
    return true;
}

string formatStats(const Track &track) {
    Stats stats;
    if (!collectMetrics(track, stats)) {
        return "STATS 0 0 0 0 0";
    }
    string body = "STATS " + to_string(stats.count) + " " + to_string(stats.minStart);
    body += " " + to_string(stats.maxEnd) + " " + to_string(stats.meanStart);
    body += " " + to_string(stats.outliers);
    return body;
}

vector<string> doStats(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (!arity(args, 1)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string tid;
    if (!parseIdent(args[0], tid)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    Track *track = store.find(tid);
    if (track == NULL) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    lines.push_back(formatStats(*track));
    return lines;
}

ll totalTimeline(Store &store) {
    ll acc = 0;
    vector<Track *> tracks = store.activeTracks();
    for (size_t i = 0; i < tracks.size(); i += 1) {
        for (size_t j = 0; j < tracks[i]->cues.size(); j += 1) {
            acc += effectiveDuration(*tracks[i], tracks[i]->cues[j]);
        }
    }
    return acc;
}
