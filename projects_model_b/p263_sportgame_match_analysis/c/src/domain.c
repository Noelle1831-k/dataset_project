#include "common.h"

#define VERDICT_ELITE 20000
#define VERDICT_STRONG 12000
#define VERDICT_SOLID 6000

void dom_build(Match *match, const char *id, const char *sport,
               const char *home, const char *away) {
    memset(match, 0, sizeof(Match));
    snprintf(match->id, sizeof(match->id), "%s", id);
    snprintf(match->sport, sizeof(match->sport), "%s", sport);
    snprintf(match->home, sizeof(match->home), "%s", home);
    snprintf(match->away, sizeof(match->away), "%s", away);
    match->recorded = false;
}

bool dom_is_recorded(const Match *match) {
    return match->recorded;
}

int64_t dom_score(const Match *match) {
    if (!match->recorded) {
        return 0;
    }
    return match->goals * 400 + match->assists * 250 + match->minutes * 5;
}

const char *dom_status(const Match *match) {
    return match->recorded ? "recorded" : "pending";
}

const char *dom_verdict(int64_t score, bool recorded) {
    if (!recorded) {
        return "PENDING";
    }
    if (score >= VERDICT_ELITE) {
        return "ELITE";
    }
    if (score >= VERDICT_STRONG) {
        return "STRONG";
    }
    if (score >= VERDICT_SOLID) {
        return "SOLID";
    }
    return "DEVELOPING";
}

int64_t dom_field_value(const Match *match, FieldId field) {
    if (!match->recorded) {
        return -1;
    }
    if (field == FIELD_GOALS) {
        return match->goals;
    }
    if (field == FIELD_ASSISTS) {
        return match->assists;
    }
    return match->minutes;
}

int64_t dom_field_limit(FieldId field) {
    return field == FIELD_MINUTES ? 999 : 99;
}

const char *dom_field_name(FieldId field) {
    if (field == FIELD_GOALS) {
        return "goals";
    }
    if (field == FIELD_ASSISTS) {
        return "assists";
    }
    return "minutes";
}

void dom_apply(Match *match, FieldId field, int64_t value) {
    if (field == FIELD_GOALS) {
        match->goals = value;
    } else if (field == FIELD_ASSISTS) {
        match->assists = value;
    } else {
        match->minutes = value;
    }
    match->recorded = true;
}

void dom_render_metric(const Match *match, FieldId field, char *out, size_t cap) {
    if (!match->recorded) {
        snprintf(out, cap, "-");
        return;
    }
    snprintf(out, cap, "%" PRId64, dom_field_value(match, field));
}

void dom_render_score(const Match *match, char *out, size_t cap) {
    if (!match->recorded) {
        snprintf(out, cap, "-");
        return;
    }
    snprintf(out, cap, "%" PRId64, dom_score(match));
}
