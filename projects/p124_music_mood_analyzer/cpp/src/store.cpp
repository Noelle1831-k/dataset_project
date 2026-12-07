#include "app.hpp"

Track::Track() : id(""), tempo(30), energy(0), valence(0), acoustic(0), score(0), mood("tense") {
}

Track::Track(const std::string &trackId, int t, int e, int v, int a)
    : id(trackId), tempo(t), energy(e), valence(v), acoustic(a), score(0), mood("tense") {
    recompute();
}

int Track::tempoScaled() const {
    int span = tempo - 30;
    return (span * 100) / 270;
}

void Track::recompute() {
    int air = 100 - acoustic;
    int weighted = energy * 6 + valence * 2 + tempoScaled() + air * 2;
    score = weighted / 5;
    mood = classify(score, energy, valence);
}

std::vector<int> Track::features() const {
    std::vector<int> values;
    values.push_back(tempo);
    values.push_back(energy);
    values.push_back(valence);
    values.push_back(acoustic);
    return values;
}

std::string classify(int score, int energy, int valence) {
    if (score >= 145 && energy >= 80) {
        return "euphoric";
    }
    if (score >= 145) {
        return "energetic";
    }
    if (score >= 105 && valence >= 60) {
        return "happy";
    }
    if (score >= 105) {
        return "calm";
    }
    if (score >= 60 && valence <= 35) {
        return "melancholic";
    }
    if (score >= 60) {
        return "mellow";
    }
    return "tense";
}

Store::Store() : revision(0) {
}

bool Store::has(const std::string &trackId) const {
    return tracks.find(trackId) != tracks.end();
}

const Track *Store::get(const std::string &trackId) const {
    std::map<std::string, Track>::const_iterator it = tracks.find(trackId);
    if (it == tracks.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::put(const Track &track) {
    tracks[track.id] = track;
    revision += 1;
}

bool Store::remove(const std::string &trackId) {
    std::map<std::string, Track>::iterator it = tracks.find(trackId);
    if (it == tracks.end()) {
        return false;
    }
    tracks.erase(it);
    revision += 1;
    return true;
}

int Store::count() const {
    return (int)tracks.size();
}

std::vector<Track> Store::all() const {
    std::vector<Track> found;
    std::map<std::string, Track>::const_iterator it = tracks.begin();
    while (it != tracks.end()) {
        found.push_back(it->second);
        ++it;
    }
    return found;
}
