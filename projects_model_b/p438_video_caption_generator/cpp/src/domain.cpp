#include "common.hpp"
using namespace std;
using namespace engine;

i64 Cue::end_ms() const {
    return start_ms + dur_ms;
}

Video engine::make_video(const string& vid, i64 dur_ms, const string& lang) {
    Video video;
    video.vid = vid;
    video.dur_ms = dur_ms;
    video.lang = lang;
    return video;
}

Cue engine::make_cue(i64 start_ms, i64 dur_ms, const string& text) {
    Cue cue;
    cue.start_ms = start_ms;
    cue.dur_ms = dur_ms;
    cue.text = text;
    return cue;
}

i64 Video::coverage_bp() const {
    i64 covered = 0;
    for (const Cue& cue : cues) covered += cue.dur_ms;
    return (covered * 10000LL) / dur_ms;
}

i64 Video::chars() const {
    i64 total = 0;
    for (const Cue& cue : cues) total += static_cast<i64>(cue.text.size());
    return total;
}

i64 Video::gaps() const {
    if (cues.empty()) return 0;
    i64 count = 0;
    i64 cursor = 0;
    for (const Cue& cue : cues) {
        if (cue.start_ms > cursor) count += 1;
        cursor = cue.end_ms();
    }
    if (cursor < dur_ms) count += 1;
    return count;
}

Cue* Video::cue_at(i64 start_ms) {
    for (Cue& cue : cues) {
        if (cue.start_ms == start_ms) return &cue;
    }
    return nullptr;
}

const Cue* Video::cue_at(i64 start_ms) const {
    for (const Cue& cue : cues) {
        if (cue.start_ms == start_ms) return &cue;
    }
    return nullptr;
}

bool engine::fits(const Video& video, const Cue& cue) {
    return cue.start_ms >= 0 && cue.dur_ms > 0 && cue.end_ms() <= video.dur_ms;
}

string engine::install_cue(Video& video, const Cue& cue) {
    for (const Cue& other : video.cues) {
        if (cue.start_ms == other.start_ms) return "EXISTS";
        if (cue.start_ms < other.end_ms() && other.start_ms < cue.end_ms()) {
            return "OVERLAP";
        }
    }
    video.cues.push_back(cue);
    sort(video.cues.begin(), video.cues.end(), [](const Cue& left, const Cue& right) {
        return left.start_ms < right.start_ms;
    });
    return "";
}

bool engine::remove_cue(Video& video, i64 start_ms, Cue& removed) {
    for (auto it = video.cues.begin(); it != video.cues.end(); ++it) {
        if (it->start_ms == start_ms) {
            removed = *it;
            video.cues.erase(it);
            return true;
        }
    }
    return false;
}
