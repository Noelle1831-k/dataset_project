#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 average_duration_bp(const Track& track) {
    if (track.notes.empty()) return 0;
    return track_beats(track) * 10000 / static_cast<i64>(track.notes.size());
}

i64 velocity_average(const Track& track) {
    if (track.notes.empty()) return 0;
    return track_velocity(track) / static_cast<i64>(track.notes.size());
}

vector<string> query_tracks(const Args& args, const vector<Track>& tracks) {
    string style_filter;
    bool filter_style = has_key(args, "style");
    if (filter_style) style_filter = normalize_style(args.at("style"));
    string instrument_filter;
    bool filter_instrument = has_key(args, "instrument");
    if (filter_instrument) instrument_filter = normalize_instrument(args.at("instrument"));
    i64 minimum = parse_int(args, "min_notes", false, 0, 0, 64);
    i64 maximum = parse_int(args, "max_notes", false, 64, 0, 64);
    i64 limit = parse_int(args, "limit", false, 10, 1, 50);
    string sort_key = has_key(args, "sort") ? args.at("sort") : "id";
    string order = has_key(args, "order") ? args.at("order") : "asc";
    if (sort_key != "id" && sort_key != "notes" && sort_key != "beats" &&
        sort_key != "avgdur") throw Fault{"ARG"};
    if (order != "asc" && order != "desc") throw Fault{"ARG"};
    vector<Track> selected;
    for (const Track& track : tracks) {
        if (filter_style && track.style != style_filter) continue;
        if (filter_instrument && track.instrument != instrument_filter) continue;
        i64 count = static_cast<i64>(track.notes.size());
        if (count < minimum || count > maximum) continue;
        selected.push_back(track);
    }
    stable_sort(selected.begin(), selected.end(), [&](const Track& left, const Track& right) {
        if (sort_key == "id") return left.ident < right.ident;
        i64 delta = 0;
        if (sort_key == "notes") delta = static_cast<i64>(left.notes.size()) - static_cast<i64>(right.notes.size());
        if (sort_key == "beats") delta = track_beats(left) - track_beats(right);
        if (sort_key == "avgdur") delta = average_duration_bp(left) - average_duration_bp(right);
        if (order == "desc") delta = -delta;
        if (delta != 0) return delta < 0;
        return left.ident < right.ident;
    });
    vector<string> lines;
    size_t page = selected.size() < static_cast<size_t>(limit) ? selected.size() : static_cast<size_t>(limit);
    lines.push_back("OK QUERY count=" + to_string(page));
    for (size_t index = 0; index < page; ++index) {
        const Track& track = selected[index];
        pair<int, int> bounds = pitch_bounds(track);
        ostringstream out;
        out << "TRACK id=" << track.ident << " style=" << track.style
            << " instrument=" << track.instrument << " tempo=" << track.tempo
            << " notes=" << track.notes.size() << " beats=" << track_beats(track)
            << " avgdur_bp=" << average_duration_bp(track) << " low=" << bounds.first
            << " high=" << bounds.second << " velavg=" << velocity_average(track);
        lines.push_back(out.str());
    }
    return lines;
}

vector<string> leaderboard(const Args& args, const vector<Track>& tracks) {
    string metric = has_key(args, "metric") ? args.at("metric") : "";
    if (metric != "beats" && metric != "notes" && metric != "avgdur" &&
        metric != "velocity") throw Fault{"ARG"};
    string style_filter;
    bool filter_style = has_key(args, "style");
    if (filter_style) style_filter = normalize_style(args.at("style"));
    i64 limit = parse_int(args, "limit", false, 3, 1, 20);
    vector<pair<string, i64>> rows;
    for (const Track& track : tracks) {
        if (filter_style && track.style != style_filter) continue;
        i64 value = track_velocity(track);
        if (metric == "beats") value = track_beats(track);
        if (metric == "notes") value = static_cast<i64>(track.notes.size());
        if (metric == "avgdur") value = average_duration_bp(track);
        rows.emplace_back(track.ident, value);
    }
    sort(rows.begin(), rows.end(), [](const pair<string, i64>& left, const pair<string, i64>& right) {
        if (left.second != right.second) return left.second > right.second;
        return left.first < right.first;
    });
    size_t page = rows.size() < static_cast<size_t>(limit) ? rows.size() : static_cast<size_t>(limit);
    vector<string> lines;
    lines.push_back("OK LEADERBOARD count=" + to_string(page));
    for (size_t index = 0; index < page; ++index) {
        ostringstream out;
        out << "RANK rank=" << index + 1 << " id=" << rows[index].first
            << " metric=" << metric << " value=" << rows[index].second;
        lines.push_back(out.str());
    }
    return lines;
}

}  // namespace engine
