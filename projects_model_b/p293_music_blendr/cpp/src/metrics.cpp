#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_metric_value(const Track &track, const string &metric) {
    if (metric == "bpm") return track.bpm;
    if (metric == "gain") return track.gain;
    if (metric == "beats") return track.beats;
    return dom_energy(track);
}

string engine::met_status_name(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Exists: return "EXISTS";
        case Status::Syntax: return "SYNTAX";
        default: return "OK";
    }
}

string engine::met_summary_line(const vector<Track> &tracks) {
    vector<i64> values;
    values.reserve(tracks.size());
    for (const Track &track : tracks) values.push_back(dom_energy(track));
    sort(values.begin(), values.end());
    i64 total = 0;
    for (i64 value : values) total += value;
    size_t count = values.size();
    i64 mean = total / static_cast<i64>(count);
    size_t middle = count / 2;
    i64 median = (count % 2 == 0)
        ? (values[middle - 1] + values[middle]) / 2
        : values[middle];
    return "SUMMARY count=" + to_string(count) + " mean=" + to_string(mean) +
           " median=" + to_string(median) + " max=" + to_string(values.back());
}

string engine::met_track_line(const Track &track) {
    return "TRACK id=" + track.id + " bpm=" + to_string(track.bpm) +
           " gain=" + to_string(track.gain) + " beats=" + to_string(track.beats) +
           " energy=" + to_string(dom_energy(track));
}

string engine::met_action_line(const string &action, const Track &track) {
    return "OK " + action + " id=" + track.id + " bpm=" + to_string(track.bpm) +
           " gain=" + to_string(track.gain) + " beats=" + to_string(track.beats) +
           " energy=" + to_string(dom_energy(track));
}

string engine::met_rank_line(const RankRow &row) {
    return "RANK " + to_string(row.position) + " id=" + row.track.id +
           " value=" + to_string(row.value);
}
