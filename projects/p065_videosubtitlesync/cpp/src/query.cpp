#include "app.hpp"

using namespace std;

static const ll TIME_MAX = 1000000000;

struct CueView {
    ll index;
    ll start;
    ll end;
    ll text;
};

static vector<CueView> buildViews(const Track &track) {
    vector<CueView> views;
    for (size_t i = 0; i < track.cues.size(); i += 1) {
        CueView view;
        view.index = (ll)i;
        view.start = effectiveStart(track, track.cues[i]);
        view.end = effectiveEnd(track, track.cues[i]);
        view.text = track.cues[i].text;
        views.push_back(view);
    }
    return views;
}

static bool overlaps(const CueView &view, ll fromMs, ll toMs) {
    if (view.start > toMs) {
        return false;
    }
    if (view.end < fromMs) {
        return false;
    }
    return true;
}

static bool viewLess(const CueView &left, const CueView &right) {
    if (left.start != right.start) {
        return left.start < right.start;
    }
    if (left.end != right.end) {
        return left.end < right.end;
    }
    return left.index < right.index;
}

vector<string> doQuery(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (!arity(args, 3)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    string tid;
    ll fromMs = 0;
    ll toMs = 0;
    if (!parseIdent(args[0], tid)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    if (!parseBounded(args[1], 0, TIME_MAX, fromMs)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    if (!parseBounded(args[2], 0, TIME_MAX, toMs)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    if (fromMs > toMs) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    Track *track = store.find(tid);
    if (track == NULL) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    vector<CueView> views = buildViews(*track);
    vector<CueView> picked;
    for (size_t i = 0; i < views.size(); i += 1) {
        if (overlaps(views[i], fromMs, toMs)) {
            picked.push_back(views[i]);
        }
    }
    sort(picked.begin(), picked.end(), viewLess);
    lines.push_back("QUERY " + to_string(picked.size()));
    for (size_t i = 0; i < picked.size(); i += 1) {
        string line = "CUE " + to_string(picked[i].index) + " " + to_string(picked[i].start);
        line += " " + to_string(picked[i].end) + " " + to_string(picked[i].text);
        lines.push_back(line);
    }
    lines.push_back("END");
    return lines;
}
