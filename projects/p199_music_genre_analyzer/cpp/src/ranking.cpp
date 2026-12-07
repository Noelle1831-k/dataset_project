#include "app.hpp"

#include <algorithm>

static std::map<std::string, std::vector<int> > buildProfiles() {
    std::map<std::string, std::vector<int> > profiles;
    profiles["classical"] = std::vector<int>{90, 25, 90, 45};
    profiles["electronic"] = std::vector<int>{128, 80, 10, 65};
    profiles["jazz"] = std::vector<int>{120, 45, 75, 55};
    profiles["pop"] = std::vector<int>{118, 70, 30, 75};
    profiles["rock"] = std::vector<int>{140, 85, 20, 60};
    return profiles;
}

int distanceTo(const Track &track, const std::vector<int> &profile) {
    int bpmGap = std::abs(track.bpm - profile[0]);
    int energyGap = std::abs(track.energy - profile[1]);
    int acousticGap = std::abs(track.acoustic - profile[2]);
    int valenceGap = std::abs(track.valence - profile[3]);
    return bpmGap * 20 + energyGap * 15 + acousticGap * 10 + valenceGap * 10;
}

Prediction classify(const Track &track) {
    static std::map<std::string, std::vector<int> > profiles = buildProfiles();
    Prediction best;
    best.genre = "classical";
    best.confidence = -1;
    std::map<std::string, int> scores;
    for (std::map<std::string, std::vector<int> >::iterator it = profiles.begin();
         it != profiles.end(); it++) {
        int score = 10000 - distanceTo(track, it->second);
        scores[it->first] = score;
        if (score > best.confidence) {
            best.confidence = score;
            best.genre = it->first;
        }
    }
    best.runner = -1;
    for (std::map<std::string, int>::iterator it = scores.begin();
         it != scores.end(); it++) {
        if (it->first != best.genre && it->second > best.runner) {
            best.runner = it->second;
        }
    }
    best.margin = best.confidence - best.runner;
    return best;
}

std::vector<QueryItem> ranked(Store &store, const std::string &genreFilter, int limit) {
    std::vector<QueryItem> rows = matching(store, genreFilter, classify);
    std::sort(rows.begin(), rows.end(), [](const QueryItem &left, const QueryItem &right) {
        if (left.prediction.confidence != right.prediction.confidence) {
            return left.prediction.confidence > right.prediction.confidence;
        }
        if (left.track.energy != right.track.energy) {
            return left.track.energy > right.track.energy;
        }
        return left.track.id < right.track.id;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
