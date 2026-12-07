#include "common.h"

const char *const DOM_SPORTS[4] = {"SOCCER", "HOOPS", "TENNIS", "RELAY"};
const char *const DOM_STATUSES[3] = {"OPEN", "FULL", "LIVE"};
const char *const DOM_FIX_STATES[2] = {"SCHED", "FINAL"};
const char *const DOM_RESULTS[3] = {"WIN_HOME", "DRAW", "WIN_AWAY"};

const char *dom_status_code(StatusCode status) {
    switch (status) {
        case ST_OK:
            return "";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOTFOUND";
        case ST_DUP:
            return "DUP";
        case ST_LIMIT:
            return "LIMIT";
        case ST_STATE:
            return "STATE";
    }
    return "ARG";
}

bool dom_event_status(int64_t teams, int64_t capacity, int64_t finals,
                      char out[DOM_STATUS_BUF]) {
    if (finals > 0) {
        snprintf(out, DOM_STATUS_BUF, "%s", DOM_STATUSES[2]);
    } else if (teams >= capacity) {
        snprintf(out, DOM_STATUS_BUF, "%s", DOM_STATUSES[1]);
    } else {
        snprintf(out, DOM_STATUS_BUF, "%s", DOM_STATUSES[0]);
    }
    return true;
}

bool dom_score_result(int64_t home_score, int64_t away_score, char out[DOM_STATUS_BUF]) {
    if (home_score > away_score) {
        snprintf(out, DOM_STATUS_BUF, "%s", DOM_RESULTS[0]);
    } else if (home_score == away_score) {
        snprintf(out, DOM_STATUS_BUF, "%s", DOM_RESULTS[1]);
    } else {
        snprintf(out, DOM_STATUS_BUF, "%s", DOM_RESULTS[2]);
    }
    return true;
}

bool dom_seed_allowed(int64_t seed, int64_t capacity) {
    return seed >= 1 && seed <= capacity;
}

void dom_init_event(DomEvent *ev, const char *eid, const char *sport, int64_t capacity,
                    int64_t fee) {
    memset(ev, 0, sizeof(*ev));
    snprintf(ev->eid, DOM_ID_BUF, "%s", eid);
    snprintf(ev->sport, DOM_SPORT_BUF, "%s", sport);
    ev->capacity = capacity;
    ev->fee = fee;
}

void dom_init_team(DomTeam *tm, const char *event, const char *tid, int64_t seed) {
    memset(tm, 0, sizeof(*tm));
    snprintf(tm->event, DOM_ID_BUF, "%s", event);
    snprintf(tm->tid, DOM_ID_BUF, "%s", tid);
    tm->seed = seed;
}

void dom_init_ref(DomReferee *rf, const char *event, const char *rid, int64_t grade) {
    memset(rf, 0, sizeof(*rf));
    snprintf(rf->event, DOM_ID_BUF, "%s", event);
    snprintf(rf->rid, DOM_ID_BUF, "%s", rid);
    rf->grade = grade;
}

void dom_init_fixture(DomFixture *fx, const char *event, const char *fid, const char *home,
                      const char *away, const char *ref, int64_t slot) {
    memset(fx, 0, sizeof(*fx));
    snprintf(fx->event, DOM_ID_BUF, "%s", event);
    snprintf(fx->fid, DOM_ID_BUF, "%s", fid);
    snprintf(fx->home, DOM_ID_BUF, "%s", home);
    snprintf(fx->away, DOM_ID_BUF, "%s", away);
    snprintf(fx->ref, DOM_ID_BUF, "%s", ref);
    snprintf(fx->status, DOM_STATUS_BUF, "%s", DOM_FIX_STATES[0]);
    fx->slot = slot;
}
