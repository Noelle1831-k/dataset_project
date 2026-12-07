#include "common.h"

static const char *const SKILL_LIST[] = {
    "vocab", "grammar", "listening", "speaking", "reading", "writing"
};

const char *const *dom_skills(int *count) {
    *count = (int)(sizeof(SKILL_LIST) / sizeof(SKILL_LIST[0]));
    return SKILL_LIST;
}

StatusCode dom_build_session(int64_t sid, const char *lang, const char *skill,
                             int64_t minutes, int64_t difficulty,
                             Session *out, Err *err) {
    int count = 0;
    const char *const *skills = dom_skills(&count);
    bool known = false;
    for (int index = 0; index < count; index++) {
        if (strcmp(skills[index], skill) == 0) {
            known = true;
            break;
        }
    }
    if (!known) {
        err_set(err, "BAD_SKILL");
        return ST_BAD_ARG;
    }
    if (minutes < 5 || minutes > 600) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    if (difficulty < 1 || difficulty > 5) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    out->sid = sid;
    snprintf(out->lang, sizeof(out->lang), "%s", lang);
    snprintf(out->skill, sizeof(out->skill), "%s", skill);
    out->minutes = minutes;
    out->difficulty = difficulty;
    snprintf(out->status, sizeof(out->status), "%s", "planned");
    return ST_OK;
}

StatusCode dom_apply_log(Session *session, int64_t minutes, int64_t score, Err *err) {
    if (minutes < 1 || minutes > 600) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    if (score < 0 || score > 10000) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    session->actual += minutes;
    session->logs += 1;
    snprintf(session->status, sizeof(session->status), "%s", "completed");
    if (score > session->score) {
        session->score = score;
    }
    return ST_OK;
}

int64_t dom_pace_bps(const Session *session) {
    if (session->minutes <= 0) {
        return 0;
    }
    return (session->actual * 10000) / session->minutes;
}

int dom_overrun(const Session *session) {
    return session->actual > session->minutes ? 1 : 0;
}

void dom_row(const Session *session, char *buf, size_t cap) {
    snprintf(buf, cap,
             "ROW id=%" PRId64 " lang=%s skill=%s minutes=%" PRId64
             " difficulty=%" PRId64 " score=%" PRId64 " status=%s actual=%" PRId64,
             session->sid, session->lang, session->skill, session->minutes,
             session->difficulty, session->score, session->status,
             session->actual);
}
