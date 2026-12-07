#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool comes_before(const CueRef &left, const CueRef &right, const FilterSpec &spec) {
    bool ascending = spec.order == "asc";
    if (spec.sort_key == "track") {
        if (left.track->track_id != right.track->track_id) {
            return ascending
                ? left.track->track_id < right.track->track_id
                : left.track->track_id > right.track->track_id;
        }
    } else {
        i64 left_value = 0;
        i64 right_value = 0;
        if (spec.sort_key == "conf") {
            left_value = left.cue->confidence;
            right_value = right.cue->confidence;
        } else if (spec.sort_key == "start") {
            left_value = left.cue->start_ms;
            right_value = right.cue->start_ms;
        } else {
            left_value = left.cue->end_ms;
            right_value = right.cue->end_ms;
        }
        if (left_value != right_value) {
            return ascending ? left_value < right_value : left_value > right_value;
        }
    }
    if (left.track->track_id != right.track->track_id) {
        return left.track->track_id < right.track->track_id;
    }
    if (left.cue->start_ms != right.cue->start_ms) {
        return left.cue->start_ms < right.cue->start_ms;
    }
    return left.cue->end_ms < right.cue->end_ms;
}

}  // namespace

pair<int, vector<CueRef>> engine::select_cues(const Registry &registry, const FilterSpec &spec) {
    vector<CueRef> matched;
    for (const CueRef &row : registry.all_cues()) {
        const Track &track = *row.track;
        const Cue &cue = *row.cue;
        if (spec.track_id.has_value() && track.track_id != *spec.track_id) {
            continue;
        }
        if (spec.lang.has_value() && track.lang != *spec.lang) {
            continue;
        }
        if (spec.color.has_value() && cue.color != *spec.color) {
            continue;
        }
        if (cue.confidence < spec.min_conf || cue.confidence > spec.max_conf) {
            continue;
        }
        if (cue.duration() < spec.min_duration) {
            continue;
        }
        matched.push_back(row);
    }
    sort(matched.begin(), matched.end(), [&spec](const CueRef &left, const CueRef &right) {
        return comes_before(left, right, spec);
    });
    int total = static_cast<int>(matched.size());
    if (total > spec.limit) {
        matched.resize(static_cast<size_t>(spec.limit));
    }
    return make_pair(total, matched);
}

vector<Track *> engine::rank_tracks(Registry &registry, int top) {
    vector<Track *> ranked;
    for (Track *track : registry.all_tracks()) {
        if (track->cue_count() > 0) {
            ranked.push_back(track);
        }
    }
    sort(ranked.begin(), ranked.end(), [](const Track *left, const Track *right) {
        int left_avg = left->average_conf();
        int right_avg = right->average_conf();
        if (left_avg != right_avg) {
            return left_avg > right_avg;
        }
        if (left->cue_count() != right->cue_count()) {
            return left->cue_count() > right->cue_count();
        }
        return left->track_id < right->track_id;
    });
    if (static_cast<int>(ranked.size()) > top) {
        ranked.resize(static_cast<size_t>(top));
    }
    return ranked;
}

i64 engine::duration_total(const vector<CueRef> &rows) {
    i64 total = 0;
    for (const CueRef &row : rows) {
        total += row.cue->duration();
    }
    return total;
}
