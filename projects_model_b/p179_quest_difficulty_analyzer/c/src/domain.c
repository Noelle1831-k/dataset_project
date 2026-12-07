#include "common.h"

int64_t dom_score(const Quest *quest) {
    int64_t urgency = 0;
    if (quest->minutes < 720) {
        urgency = (720 - quest->minutes) * 2;
    }
    return quest->base * 10 + quest->enemy * 3 + quest->skills * 90 +
           quest->risk * 2 + urgency;
}

const char *dom_tier(const Quest *quest) {
    const int64_t value = dom_score(quest);
    if (value < 1500) {
        return "EASY";
    }
    if (value < 3000) {
        return "MODERATE";
    }
    if (value < 4500) {
        return "HARD";
    }
    if (value < 6000) {
        return "SEVERE";
    }
    return "LEGENDARY";
}

const char *dom_advice(const Quest *quest) {
    const int64_t value = dom_score(quest);
    if (value < 3000) {
        return "READY";
    }
    if (value < 5000) {
        return "PREPARE";
    }
    return "DEFER";
}

bool dom_build_quest(const char *qid, int64_t base, int64_t enemy, int64_t skills,
                     int64_t minutes, int64_t risk, Quest *out) {
    const bool valid = base >= 1 && base <= 100 && enemy >= 0 && enemy <= 1000 &&
                       skills >= 0 && skills <= 10 && minutes >= 1 && minutes <= 1440 &&
                       risk >= 0 && risk <= 100;
    if (!valid || !lex_identifier(qid)) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->qid, sizeof(out->qid), "%s", qid);
    out->base = base;
    out->enemy = enemy;
    out->skills = skills;
    out->minutes = minutes;
    out->risk = risk;
    return true;
}
