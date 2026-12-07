#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::is_token(const string& value) {
    if (value.empty() || value.size() > 16) {
        return false;
    }
    for (char character : value) {
        bool valid = (character >= 'a' && character <= 'z') ||
                     (character >= 'A' && character <= 'Z') ||
                     (character >= '0' && character <= '9') || character == '_';
        if (!valid) {
            return false;
        }
    }
    return true;
}

string engine::status_for(i64 progress) {
    if (progress <= 0) {
        return "open";
    }
    if (progress >= 100) {
        return "cleared";
    }
    return "rehab";
}

i64 engine::episode_penalty(const Episode& episode) {
    i64 penalty = episode.severity * 4 + episode.days / 30;
    if (episode.progress < 50) {
        penalty += 2;
    }
    return penalty;
}

i64 engine::prevention_score(const Athlete& athlete, const vector<Episode>& episodes) {
    i64 penalties = 0;
    for (const Episode& episode : episodes) {
        if (episode.athlete_id == athlete.athlete_id &&
            status_for(episode.progress) != "cleared") {
            penalties += episode_penalty(episode);
        }
    }
    i64 score = athlete.readiness - penalties;
    if (score < 0) {
        score = 0;
    }
    if (score > 100) {
        score = 100;
    }
    return score;
}

string engine::advice_for(i64 score, i64 active_count) {
    if (score < 50 || active_count >= 2) {
        return "CLINICAL";
    }
    if (score < 70) {
        return "MOBILITY";
    }
    return "DYNAMIC";
}
