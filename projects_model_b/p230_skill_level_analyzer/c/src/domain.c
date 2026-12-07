#include "common.h"

int64_t dom_score(int64_t attr, int64_t complexity, int64_t progression) {
    return 100 + 3 * attr + 40 * complexity + 2 * (100 - progression);
}

int64_t dom_score_skill(const Skill *skill) {
    return dom_score(skill->attr, skill->complexity, skill->progression);
}

const char *dom_band(int64_t score) {
    if (score <= 350) {
        return "READY";
    }
    if (score <= 650) {
        return "TRAINING";
    }
    return "BLOCKED";
}

bool dom_build(const char *id, int64_t attr, int64_t complexity,
               int64_t progression, Skill *out) {
    if (id == NULL || *id == '\0' || attr < 0 || attr > 100 ||
        complexity < 1 || complexity > 10 ||
        progression < 0 || progression > 100) {
        return false;
    }
    snprintf(out->id, sizeof(out->id), "%s", id);
    out->attr = attr;
    out->complexity = complexity;
    out->progression = progression;
    return true;
}

void dom_apply(const Skill *current, const DecodedSkill *fields, Skill *out) {
    *out = *current;
    if (fields->has_attr) {
        out->attr = fields->attr;
    }
    if (fields->has_complexity) {
        out->complexity = fields->complexity;
    }
    if (fields->has_progression) {
        out->progression = fields->progression;
    }
}

void dom_render(const Skill *skill, char *line, size_t capacity) {
    int64_t score = dom_score_skill(skill);
    snprintf(line, capacity,
             "SKILL %s score=%" PRId64 " status=%s attr=%" PRId64
             " complexity=%" PRId64 " progression=%" PRId64,
             skill->id, score, dom_band(score), skill->attr,
             skill->complexity, skill->progression);
}
