#include "common.hpp"

using namespace std;
using namespace engine;

vector<RankRow> engine::srch_rank_tracks(const vector<Track> &tracks,
                                          const string &metric,
                                          size_t limit) {
    vector<Track> ordered = tracks;
    sort(ordered.begin(), ordered.end(), [&](const Track &left, const Track &right) {
        i64 leftValue = met_metric_value(left, metric);
        i64 rightValue = met_metric_value(right, metric);
        if (leftValue != rightValue) return leftValue > rightValue;
        return left.id < right.id;
    });
    vector<RankRow> rows;
    for (size_t index = 0; index < ordered.size() && index < limit; ++index) {
        RankRow row;
        row.position = index + 1;
        row.track = ordered[index];
        row.value = met_metric_value(ordered[index], metric);
        rows.push_back(row);
    }
    return rows;
}

vector<Track> engine::srch_select_energy(const vector<Track> &tracks, i64 minimum) {
    vector<Track> selected;
    for (const Track &track : tracks) {
        if (dom_energy(track) >= minimum) selected.push_back(track);
    }
    return selected;
}
