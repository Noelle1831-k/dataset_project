#include "common.h"

static bool dom_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

int64_t dom_compute_score(int64_t power, int64_t skill, int64_t time_limit, int64_t tier) {
    int64_t base = (power * 40 + skill * 30) / 100;
    int64_t urgency = ((240 - time_limit) * 15) / 100;
    int64_t tier_bonus = (tier - 1) * 40;
    return base + urgency + tier_bonus;
}

const char *dom_grade_for(int64_t score) {
    if (score <= 150) {
        return "EASY";
    }
    if (score <= 350) {
        return "NORMAL";
    }
    if (score <= 600) {
        return "HARD";
    }
    return "EPIC";
}

StatusCode dom_build_quest(const char *qid, int64_t power, int64_t skill, int64_t time_limit,
                           int64_t tier, Quest *out) {
    if (qid == NULL || qid[0] == '\0' || !dom_in_range(power, 0, 999) ||
        !dom_in_range(skill, 0, 999) || !dom_in_range(time_limit, 1, 240) ||
        !dom_in_range(tier, 1, 5)) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    memcpy(out->id, qid, strlen(qid) + 1);
    out->power = power;
    out->skill = skill;
    out->time = time_limit;
    out->tier = tier;
    out->score = dom_compute_score(power, skill, time_limit, tier);
    memcpy(out->grade, dom_grade_for(out->score), sizeof(out->grade));
    return ST_OK;
}

StatusCode dom_revise_quest(const Quest *prior, bool has_power, int64_t power, bool has_skill,
                            int64_t skill, bool has_time, int64_t time, bool has_tier,
                            int64_t tier, Quest *out) {
    int64_t next_power = has_power ? power : prior->power;
    int64_t next_skill = has_skill ? skill : prior->skill;
    int64_t next_time = has_time ? time : prior->time;
    int64_t next_tier = has_tier ? tier : prior->tier;
    return dom_build_quest(prior->id, next_power, next_skill, next_time, next_tier, out);
}
