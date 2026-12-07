#include "common.hpp"

using namespace std;
using namespace engine;

string engine::track_line(const Track &track) {
    ostringstream out;
    out << "TRACK id=" << track.id << " key=" << track.key
        << " style=" << track.style << " level=" << track.level
        << " score=" << track.score << " notes=" << track.notes.size()
        << " harmony=" << track.harmony.size();
    return out.str();
}

string engine::report_track(const Track &track, i64 version) {
    const i64 mean = track.harmony.empty()
                         ? 0
                         : track.total_interval / static_cast<i64>(track.harmony.size());
    ostringstream out;
    out << "REPORT id=" << track.id << " key=" << track.key
        << " style=" << track.style << " level=" << track.level
        << " notes=" << track.notes.size() << " harmony=" << track.harmony.size()
        << " mean=" << mean << " span=" << track.span
        << " tension=" << track.tension << " score=" << track.score
        << " version=" << version;
    return out.str();
}

string engine::report_global(const Registry &registry, i64 version) {
    const Registry::Aggregate totals = registry.aggregate();
    if (totals.tracks == 0) {
        return "REPORT tracks=0 notes=0 harmony=0 mean=0 span=0 tension=0 "
               "score=0 top=- version=" + to_string(version);
    }
    const i64 mean = totals.harmony == 0 ? 0 : totals.total_interval / totals.harmony;
    const i64 span = totals.harmony == 0 ? 0 : totals.max_note - totals.min_note;
    const i64 average = totals.score / totals.tracks;
    vector<const Track *> ordered = registry.all_tracks();
    sort(ordered.begin(), ordered.end(), [](const Track *left, const Track *right) {
        if (left->score != right->score) {
            return left->score > right->score;
        }
        return left->id < right->id;
    });
    const string top = ordered.empty() ? "-" : ordered.front()->id;
    ostringstream out;
    out << "REPORT tracks=" << totals.tracks << " notes=" << totals.notes
        << " harmony=" << totals.harmony << " mean=" << mean
        << " span=" << span << " tension=" << totals.tension
        << " score=" << average << " top=" << top << " version=" << version;
    return out.str();
}
