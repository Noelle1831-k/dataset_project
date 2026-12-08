#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

string report_track(const Track& track) {
    i64 notes = static_cast<i64>(track.notes.size());
    i64 beats = track_beats(track);
    i64 avg_dur = 0;
    i64 vel_avg = 0;
    i64 density = 0;
    pair<int, int> bounds = pitch_bounds(track);
    if (notes > 0) {
        avg_dur = beats * 10000 / notes;
        vel_avg = track_velocity(track) / notes;
        density = notes * 10000 / beats;
    }
    ostringstream out;
    out << "OK REPORT id=" << track.ident << " style=" << track.style
        << " instrument=" << track.instrument << " tempo=" << track.tempo
        << " notes=" << notes << " beats=" << beats << " avgdur_bp=" << avg_dur
        << " low=" << bounds.first << " high=" << bounds.second
        << " range=" << (notes > 0 ? bounds.second - bounds.first : 0)
        << " velavg=" << vel_avg << " density_bp=" << density;
    return out.str();
}

map<string, i64> collection_rollup(const Registry& registry) {
    map<string, i64> stats;
    vector<Track> tracks = registry.ordered();
    stats["tracks"] = static_cast<i64>(tracks.size());
    stats["notes"] = registry.note_total();
    stats["beats"] = registry.beat_total();
    stats["mean_notes_bp"] = tracks.empty() ? 0 :
        stats["notes"] * 10000 / static_cast<i64>(tracks.size());
    for (const auto& entry : registry.style_counts()) {
        stats["style_" + entry.first] = entry.second;
    }
    return stats;
}

}  // namespace engine
