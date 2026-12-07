#include "common.h"

static const char *SPORTS[] = {"SPRINT", "JUMP", "LIFT", "SWIM", "SERVE", "DUNK"};
static const char *JOINTS[] = {"KNEE", "ELBOW", "HIP", "ANKLE", "SHOULDER", "TORSO"};
static const int64_t TARGETS[] = {90, 120, 45, 20, 160, 10};
static const int SPORT_COUNT = 6;
static const int JOINT_COUNT = 6;

bool dom_is_sport(const char *token) {
    for (int i = 0; i < SPORT_COUNT; i += 1) {
        if (strcmp(SPORTS[i], token) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_is_joint(const char *token) {
    for (int i = 0; i < JOINT_COUNT; i += 1) {
        if (strcmp(JOINTS[i], token) == 0) {
            return true;
        }
    }
    return false;
}

const char *dom_grade_for(int64_t score) {
    if (score >= 9000) {
        return "ELITE";
    }
    if (score >= 8000) {
        return "STRONG";
    }
    if (score >= 6500) {
        return "SOLID";
    }
    if (score >= 5000) {
        return "DEVELOPING";
    }
    return "NEEDS_WORK";
}

int dom_target_angle(const char *joint, int64_t *out) {
    for (int i = 0; i < JOINT_COUNT; i += 1) {
        if (strcmp(JOINTS[i], joint) == 0) {
            *out = TARGETS[i];
            return EC_NONE;
        }
    }
    return EC_JOINT;
}

void dom_sample_accuracy(const char *joint, int64_t angle, int64_t *deviation, int64_t *accuracy) {
    int64_t target = 0;
    if (dom_target_angle(joint, &target) != EC_NONE) {
        *deviation = 0;
        *accuracy = 0;
        return;
    }
    int64_t diff = angle - target;
    if (diff < 0) {
        diff = -diff;
    }
    *deviation = diff;
    *accuracy = SCORE_MAX_VALUE - (diff * SCORE_MAX_VALUE) / DEVIATION_SPAN;
}

int dom_build_athlete(Athlete *out, const char *aid, const char *sport) {
    if (!dom_is_sport(sport)) {
        return EC_SPORT;
    }
    memset(out, 0, sizeof(*out));
    memcpy(out->aid, aid, strlen(aid) + 1);
    memcpy(out->sport, sport, strlen(sport) + 1);
    out->last_tick = -1;
    out->sample_count = 0;
    return EC_NONE;
}

int dom_append_sample(Athlete *athlete, int64_t tick, const char *joint, int64_t angle, int64_t *accuracy) {
    if (!dom_is_joint(joint)) {
        return EC_JOINT;
    }
    if (tick <= athlete->last_tick) {
        return EC_TICK_ORDER;
    }
    if (athlete->sample_count >= MAX_SAMPLES) {
        return EC_FULL;
    }
    Sample *sample = &athlete->samples[athlete->sample_count];
    int64_t deviation = 0;
    int64_t gain = 0;
    dom_sample_accuracy(joint, angle, &deviation, &gain);
    sample->tick = tick;
    memcpy(sample->joint, joint, strlen(joint) + 1);
    sample->angle = angle;
    sample->deviation = deviation;
    sample->accuracy = gain;
    athlete->sample_count += 1;
    athlete->last_tick = tick;
    *accuracy = gain;
    return EC_NONE;
}

void dom_flags(const Athlete *athlete, char *out, size_t cap) {
    bool low = athlete->sample_count < LOW_SAMPLE_LIMIT;
    bool over = false;
    for (int i = 0; i < athlete->sample_count; i += 1) {
        if (athlete->samples[i].deviation > OVEREXTEND_LIMIT) {
            over = true;
            break;
        }
    }
    out[0] = '\0';
    if (low) {
        snprintf(out, cap, "LOW_SAMPLE");
    }
    if (over) {
        if (out[0] != '\0') {
            snprintf(out + strlen(out), cap - strlen(out), ",OVEREXTEND");
        } else {
            snprintf(out, cap, "OVEREXTEND");
        }
    }
    if (out[0] == '\0') {
        snprintf(out, cap, "NONE");
    }
}
