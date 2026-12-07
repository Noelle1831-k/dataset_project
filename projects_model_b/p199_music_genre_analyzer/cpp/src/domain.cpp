#include "common.hpp"

using namespace std;

namespace engine {

bool genreValid(const string &genre) {
    static const vector<string> genres = {
        "rock", "pop", "jazz", "electronic", "hiphop", "classical", "folk", "ambient"
    };
    return find(genres.begin(), genres.end(), genre) != genres.end();
}

bool rangesValid(i64 confidence, i64 energy, i64 tempo) {
    return confidence >= 0 && confidence <= 10000 &&
           energy >= 0 && energy <= 100 && tempo >= 40 && tempo <= 300;
}

Track makeTrack(const string &id, const string &genre, i64 confidence, i64 energy, i64 tempo) {
    Track track;
    track.id = id;
    track.genre = genre;
    track.confidence = confidence;
    track.energy = energy;
    track.tempo = tempo;
    return track;
}

Track applyUpdates(const Track &track, const map<string, i64> &changes) {
    Track result = track;
    auto confidence = changes.find("confidence");
    if (confidence != changes.end()) {
        result.confidence = confidence->second;
    }
    auto energy = changes.find("energy");
    if (energy != changes.end()) {
        result.energy = energy->second;
    }
    auto tempo = changes.find("tempo");
    if (tempo != changes.end()) {
        result.tempo = tempo->second;
    }
    return result;
}

string tierFor(i64 confidence) {
    if (confidence >= 8500) {
        return "high";
    }
    if (confidence >= 6500) {
        return "medium";
    }
    return "low";
}

} // namespace engine
