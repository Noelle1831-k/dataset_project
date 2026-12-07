#include "common.h"

bool dom_is_token(const char *value) {
    size_t length = strlen(value);
    if (length == 0 || length > TOKEN_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char character = value[index];
        bool valid = (character >= 'a' && character <= 'z') ||
                     (character >= 'A' && character <= 'Z') ||
                     (character >= '0' && character <= '9') || character == '_';
        if (!valid) {
            return false;
        }
    }
    return true;
}

const char *dom_status_for(int64_t progress) {
    if (progress <= 0) {
        return "open";
    }
    if (progress >= 100) {
        return "cleared";
    }
    return "rehab";
}

int64_t dom_episode_penalty(const Episode *episode) {
    int64_t penalty = episode->severity * 4 + episode->days / 30;
    if (episode->progress < 50) {
        penalty += 2;
    }
    return penalty;
}

int64_t dom_prevention_score(const Athlete *athlete, const Episode *episodes, size_t count) {
    int64_t penalties = 0;
    for (size_t index = 0; index < count; ++index) {
        if (strcmp(episodes[index].athlete_id, athlete->athlete_id) == 0 &&
            strcmp(dom_status_for(episodes[index].progress), "cleared") != 0) {
            penalties += dom_episode_penalty(&episodes[index]);
        }
    }
    int64_t score = athlete->readiness - penalties;
    if (score < 0) {
        score = 0;
    }
    if (score > 100) {
        score = 100;
    }
    return score;
}

const char *dom_advice_for(int64_t score, int64_t active_count) {
    if (score < 50 || active_count >= 2) {
        return "CLINICAL";
    }
    if (score < 70) {
        return "MOBILITY";
    }
    return "DYNAMIC";
}
