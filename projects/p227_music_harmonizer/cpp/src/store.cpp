#include "app.hpp"

#include <sstream>

namespace app {

Event::Event(int pitch_value, int duration_value, int source_value)
    : pitch(pitch_value), duration(duration_value), src(source_value) {}

Track::Track(const std::string &track_id, int root_value, int mode_value,
             int tempo_value, int level_value)
    : id(track_id), root(root_value), mode(mode_value), tempo(tempo_value),
      level(level_value), score(0) {}

int Track::note_count() const {
    return static_cast<int>(notes.size());
}

int Track::harmony_count() const {
    return static_cast<int>(harmony.size());
}

void Track::clear_harmony() {
    harmony.clear();
    score = 0;
}

Track Track::clone() const {
    Track copy(id, root, mode, tempo, level);
    copy.notes = notes;
    copy.harmony = harmony;
    copy.score = score;
    return copy;
}

std::string Track::note_summary() const {
    if (notes.empty()) {
        return "NONE";
    }
    std::ostringstream stream;
    for (std::size_t index = 0; index < notes.size(); ++index) {
        if (index > 0) {
            stream << ",";
        }
        stream << notes[index].pitch << "/" << notes[index].duration;
    }
    return stream.str();
}

std::string Track::harmony_summary() const {
    if (harmony.empty()) {
        return "NONE";
    }
    std::ostringstream stream;
    for (std::size_t index = 0; index < harmony.size(); ++index) {
        if (index > 0) {
            stream << ",";
        }
        stream << harmony[index].pitch << "/" << harmony[index].duration;
    }
    return stream.str();
}

int Store::count() const {
    return static_cast<int>(tracks.size());
}

Track *Store::find(const std::string &track_id) {
    for (std::size_t index = 0; index < tracks.size(); ++index) {
        if (tracks[index].id == track_id) {
            return &tracks[index];
        }
    }
    return nullptr;
}

void Store::append(const Track &track) {
    tracks.push_back(track);
}

bool Store::remove(const Track &track) {
    for (std::size_t index = 0; index < tracks.size(); ++index) {
        if (tracks[index].id == track.id) {
            tracks.erase(tracks.begin() + static_cast<std::ptrdiff_t>(index));
            return true;
        }
    }
    return false;
}

Store Store::clone() const {
    Store copy;
    copy.tracks = tracks;
    return copy;
}

void Store::restore(const Store &snapshot) {
    tracks = snapshot.tracks;
}

int Store::total_notes() const {
    int total = 0;
    for (std::size_t index = 0; index < tracks.size(); ++index) {
        total += tracks[index].note_count();
    }
    return total;
}

int Store::total_harmony() const {
    int total = 0;
    for (std::size_t index = 0; index < tracks.size(); ++index) {
        total += tracks[index].harmony_count();
    }
    return total;
}

}  // namespace app
