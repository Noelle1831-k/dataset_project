#include "common.hpp"

using namespace std;
using namespace engine;

static const vector<string> EASINGS = {"linear", "ease_in", "ease_out", "ease_in_out"};
static const vector<string> SORTS = {"frame", "value", "track"};
static const vector<string> ORDERS = {"asc", "desc"};

struct Row {
    string name;
    Keyframe key;
};

static int compare_rows(const Row &left, const Row &right, const string &sort) {
    if (sort == "frame") {
        if (left.key.frame != right.key.frame) {
            return left.key.frame < right.key.frame ? -1 : 1;
        }
        return left.name < right.name ? -1 : (left.name > right.name ? 1 : 0);
    }
    if (sort == "value") {
        if (left.key.value != right.key.value) {
            return left.key.value < right.key.value ? -1 : 1;
        }
        if (left.name != right.name) {
            return left.name < right.name ? -1 : 1;
        }
        return left.key.frame < right.key.frame ? -1 : (left.key.frame > right.key.frame ? 1 : 0);
    }
    if (left.name != right.name) {
        return left.name < right.name ? -1 : 1;
    }
    return left.key.frame < right.key.frame ? -1 : (left.key.frame > right.key.frame ? 1 : 0);
}

vector<string> engine::filter_lines(const Registry &registry, const Args &args) {
    require_keys(args, {"track", "easing", "frame_min", "frame_max", "value_min",
                        "value_max", "sort", "order", "limit"}, {});
    string wanted = args.count("track") == 0 ? "" : decode_name(args.at("track"));
    string easing = args.count("easing") == 0 ? "" : decode_enum(args.at("easing"), EASINGS);
    i64 fmin = decode_int(args.count("frame_min") == 0 ? "0" : args.at("frame_min"), 0, 10000);
    i64 fmax = decode_int(args.count("frame_max") == 0 ? "10000" : args.at("frame_max"), 0, 10000);
    i64 vmin = decode_int(args.count("value_min") == 0 ? "0" : args.at("value_min"), 0, 10000);
    i64 vmax = decode_int(args.count("value_max") == 0 ? "10000" : args.at("value_max"), 0, 10000);
    if (fmin > fmax || vmin > vmax) {
        throw LexError("RANGE");
    }
    string sort_key = decode_enum(args.count("sort") == 0 ? "frame" : args.at("sort"), SORTS);
    string order = decode_enum(args.count("order") == 0 ? "asc" : args.at("order"), ORDERS);
    i64 limit = decode_int(args.count("limit") == 0 ? "1000" : args.at("limit"), 1, 10000);
    int direction = order == "asc" ? 1 : -1;
    vector<Row> rows;
    for (const Track &track : registry.tracks) {
        if (!wanted.empty() && track.name != wanted) {
            continue;
        }
        for (const Keyframe &key : track.keys) {
            if (!easing.empty() && key.easing != easing) {
                continue;
            }
            if (key.frame < fmin || key.frame > fmax || key.value < vmin || key.value > vmax) {
                continue;
            }
            rows.push_back({track.name, key});
        }
    }
    sort(rows.begin(), rows.end(), [&](const Row &left, const Row &right) {
        return direction * compare_rows(left, right, sort_key) < 0;
    });
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    vector<string> lines = {"FILTER count=" + to_string(rows.size())};
    for (const Row &row : rows) {
        lines.push_back("TRACK " + row.name + " FRAME " + to_string(row.key.frame) +
                        " VALUE " + to_string(row.key.value) + " EASING " + row.key.easing);
    }
    return lines;
}
