#include "common.hpp"

using namespace std;
using namespace engine;

Track &Registry::find(const string &track_id) {
    auto found = tracks_.find(track_id);
    if (found == tracks_.end()) {
        throw AppError(Status::NotFound);
    }
    return found->second;
}

Track &Registry::add_track(const string &track_id, const string &lang, i64 duration_ms) {
    if (tracks_.count(track_id) != 0) {
        throw AppError(Status::Duplicate);
    }
    if (static_cast<int>(tracks_.size()) >= kMaxTracks) {
        throw AppError(Status::Limit);
    }
    sequence_ += 1;
    Track track = make_track(track_id, lang, duration_ms, sequence_);
    auto inserted = tracks_.emplace(track_id, track);
    return inserted.first->second;
}

Track &Registry::add_cue(const string &track_id, const Cue &cue) {
    Track &track = find(track_id);
    if (track.cues.count(cue.start_ms) != 0) {
        throw AppError(Status::Duplicate);
    }
    if (track.cue_count() >= kMaxCuesPerTrack || total_cues_ >= kMaxTotalCues) {
        throw AppError(Status::Limit);
    }
    track.cues[cue.start_ms] = cue;
    total_cues_ += 1;
    return track;
}

void Registry::put_cue(Track &track, const Cue &cue) {
    track.cues[cue.start_ms] = cue;
}

Cue Registry::remove_cue(const string &track_id, i64 start_ms) {
    Track &track = find(track_id);
    auto found = track.cues.find(start_ms);
    if (found == track.cues.end()) {
        throw AppError(Status::NotFound);
    }
    Cue cue = found->second;
    track.cues.erase(found);
    total_cues_ -= 1;
    return cue;
}

void Registry::restore_cue(const string &track_id, const Cue &cue) {
    Track &track = find(track_id);
    track.cues[cue.start_ms] = cue;
    total_cues_ += 1;
}

void Registry::remove_track(const string &track_id) {
    auto found = tracks_.find(track_id);
    if (found == tracks_.end()) {
        throw AppError(Status::NotFound);
    }
    total_cues_ -= static_cast<i64>(found->second.cues.size());
    tracks_.erase(found);
}

vector<Track *> Registry::all_tracks() {
    vector<Track *> result;
    for (auto &entry : tracks_) {
        result.push_back(&entry.second);
    }
    return result;
}

vector<CueRef> Registry::all_cues() const {
    vector<CueRef> result;
    for (const auto &entry : tracks_) {
        const Track &track = entry.second;
        for (const auto &cue_entry : track.cues) {
            result.push_back(CueRef{&track, &cue_entry.second});
        }
    }
    return result;
}

size_t Registry::track_count() const {
    return tracks_.size();
}

i64 Registry::total_cues() const {
    return total_cues_;
}
