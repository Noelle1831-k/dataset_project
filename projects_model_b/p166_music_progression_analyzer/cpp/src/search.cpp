#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool progressionHas(const Track &track, const string &quality) {
    for (const Chord &chord : track.chords) {
        if (chord.quality == quality) {
            return true;
        }
    }
    return false;
}

i64 trackField(const Track &track, const string &name) {
    if (name == "length") {
        return track.length();
    }
    if (name == "tension") {
        return track.tension;
    }
    if (name == "complexity") {
        return track.complexity;
    }
    return track.density;
}
} // namespace

vector<string> engine::applyFilter(const Registry &registry, const Args &args) {
    rejectUnknown(args, set<string>{"id", "key", "mode", "quality", "min_len",
                                    "max_len", "sort", "order", "top"});
    string filterKey;
    if (hasArg(args, "key")) {
        filterKey = decodeNote(args.at("key")).name;
    }
    if (hasArg(args, "mode") && args.at("mode") != "major" && args.at("mode") != "minor") {
        throw EngineError("BAD_ARG");
    }
    if (hasArg(args, "quality") && !qualityValid(args.at("quality"))) {
        throw EngineError("BAD_ARG");
    }
    i64 low = parseInteger(hasArg(args, "min_len") ? args.at("min_len") : "1", 1, 16);
    i64 high = parseInteger(hasArg(args, "max_len") ? args.at("max_len") : "16", 1, 16);
    if (low > high) {
        throw EngineError("BAD_ARG");
    }
    string sortKey = hasArg(args, "sort") ? args.at("sort") : "id";
    set<string> sorts = {"id", "length", "tension", "complexity", "density"};
    if (sorts.find(sortKey) == sorts.end()) {
        throw EngineError("BAD_ARG");
    }
    string order = hasArg(args, "order") ? args.at("order") : "asc";
    if (order != "asc" && order != "desc") {
        throw EngineError("BAD_ARG");
    }
    i64 top = hasArg(args, "top") ? parseInteger(args.at("top"), 0, 64) : -1;
    vector<Track> selected;
    for (const Track &track : registry.values()) {
        if (hasArg(args, "id") && track.ident != args.at("id")) {
            continue;
        }
        if (hasArg(args, "key") && track.key != filterKey) {
            continue;
        }
        if (hasArg(args, "mode") && track.mode != args.at("mode")) {
            continue;
        }
        if (hasArg(args, "quality") && !progressionHas(track, args.at("quality"))) {
            continue;
        }
        if (track.length() < low || track.length() > high) {
            continue;
        }
        selected.push_back(track);
    }
    bool descending = order == "desc";
    sort(selected.begin(), selected.end(), [&](const Track &left, const Track &right) {
        if (sortKey == "id") {
            return descending ? left.ident > right.ident : left.ident < right.ident;
        }
        i64 a = trackField(left, sortKey);
        i64 b = trackField(right, sortKey);
        if (a != b) {
            return descending ? a > b : a < b;
        }
        return left.ident < right.ident;
    });
    if (top >= 0 && static_cast<i64>(selected.size()) > top) {
        selected.resize(static_cast<size_t>(top));
    }
    vector<string> lines;
    for (const Track &track : selected) {
        lines.push_back(renderTrack(track));
    }
    lines.push_back("RESULT count=" + to_string(selected.size()));
    return lines;
}
