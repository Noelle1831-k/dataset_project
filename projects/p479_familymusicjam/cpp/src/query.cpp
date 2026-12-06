#include "app.hpp"

using namespace std;
using namespace jam;

namespace jam {

string formatTrack(const Track &track) {
    string flag = track.muted == 1 ? "1" : "0";
    return "TRACK " + track.id + " " + track.instrument + " " +
           to_string(track.tempo) + " " + to_string(track.start) + " " +
           to_string(track.duration) + " " + to_string(track.volume) + " " + flag;
}

ListArgs parseListArgs(const vector<string> &tokens) {
    ListArgs args;
    args.err = "";
    args.hasInstrument = false;
    args.instrument = "";
    args.sortKey = "id";
    args.limit = -1;
    if (tokens.size() >= 2 && tokens[1] != "*") {
        if (!isInstrument(tokens[1])) {
            args.err = ERR_ARG;
            return args;
        }
        args.hasInstrument = true;
        args.instrument = toLower(tokens[1]);
    }
    if (tokens.size() >= 3) {
        string key = toLower(tokens[2]);
        if (!(key == "id" || key == "tempo" || key == "duration" || key == "score")) {
            args.err = ERR_ARG;
            return args;
        }
        args.sortKey = key;
    }
    if (tokens.size() >= 4) {
        if (!parseBounded(tokens[3], 0, 1000, args.limit)) {
            args.err = ERR_RANGE;
            return args;
        }
    }
    if (tokens.size() > 4) {
        args.err = ERR_SYNTAX;
        return args;
    }
    return args;
}

vector<Track> filterTracks(const Store &store, bool hasInstrument, const string &instrument) {
    vector<Track> rows;
    vector<Track> all = store.all();
    for (size_t i = 0; i < all.size(); i++) {
        const Track &track = all[i];
        if (hasInstrument && track.instrument != instrument) {
            continue;
        }
        rows.push_back(track);
    }
    return rows;
}

vector<string> doList(const Store &store, const vector<string> &tokens) {
    ListArgs args = parseListArgs(tokens);
    if (!args.err.empty()) {
        return {"ERR " + args.err};
    }
    vector<Track> rows = filterTracks(store, args.hasInstrument, args.instrument);
    vector<Track> ordered = order(rows, args.sortKey, false);
    if (args.limit >= 0 && args.limit < (int)ordered.size()) {
        ordered.resize(args.limit);
    }
    vector<string> out;
    for (size_t i = 0; i < ordered.size(); i++) {
        out.push_back(formatTrack(ordered[i]));
    }
    out.push_back("COUNT " + to_string(ordered.size()));
    return out;
}

vector<string> doMix(const vector<Track> &rows) {
    vector<Lane> lanes;
    int span = 0;
    packLanes(rows, lanes, span);
    vector<string> out;
    for (size_t i = 0; i < lanes.size(); i++) {
        for (size_t j = 0; j < lanes[i].rows.size(); j++) {
            const Track &track = lanes[i].rows[j];
            int end = track.start + track.duration;
            out.push_back("LANE " + to_string((int)i) + " " + track.id + " " +
                          to_string(track.start) + " " + to_string(end));
        }
    }
    out.push_back("LANES " + to_string(lanes.size()));
    out.push_back("SPAN " + to_string(span));
    return out;
}

long long totalScore(const vector<Track> &rows) {
    long long total = 0;
    for (size_t i = 0; i < rows.size(); i++) {
        total += trackScore(rows[i]);
    }
    return total;
}

}  // namespace jam
