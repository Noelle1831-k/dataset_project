#include "common.h"

static const char *const skill_names[4] = {
    "COMMUNICATION", "EMPATHY", "LISTENING", "RESILIENCE"
};

bool dom_build(const char *id, const char *name, const char *track, Member *member) {
    char canonical_track[16];
    if (!lex_parse_word(id) || !lex_parse_word(name)) return false;
    if (!lex_parse_track(track, canonical_track)) return false;
    memset(member, 0, sizeof(*member));
    snprintf(member->id, sizeof(member->id), "%s", id);
    snprintf(member->name, sizeof(member->name), "%s", name);
    snprintf(member->track, sizeof(member->track), "%s", canonical_track);
    return true;
}

int dom_skill_index(const char *skill) {
    for (int index = 0; index < 4; ++index) {
        if (strcmp(skill, skill_names[index]) == 0) return index;
    }
    return -1;
}

int64_t dom_total(const Member *member) {
    int64_t total = 0;
    for (int index = 0; index < 4; ++index) total += member->skills[index];
    return total;
}

bool dom_practice_allowed(const Member *member, int index, int64_t points) {
    return index >= 0 && index < 4 && points >= 0 && points <= 100 &&
           member->skills[index] + points <= 1000;
}

bool dom_goal_achieved(const Member *member, int index) {
    return member->goals[index] > 0 && member->skills[index] >= member->goals[index];
}
