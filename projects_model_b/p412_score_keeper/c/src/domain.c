#include "common.h"

bool dom_make_team(const char *team_id, Team *out) {
    if (!lex_is_team(team_id)) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    strncpy(out->team, team_id, TEAM_NAME_CAP - 1);
    out->team[TEAM_NAME_CAP - 1] = '\0';
    out->score = 0;
    out->ticks = 0;
    out->updates = 0;
    out->status = TEAM_ACTIVE;
    return true;
}

StatusCode dom_apply_update(Team *team, int64_t delta, int64_t ticks) {
    if (delta < -MAX_DELTA || delta > MAX_DELTA) {
        return ST_DOMAIN;
    }
    if (ticks < 0 || ticks > MAX_TICK_STEP) {
        return ST_DOMAIN;
    }
    int64_t next_score = team->score + delta;
    int64_t next_ticks = team->ticks + ticks;
    if (next_score < 0 || next_score > MAX_SCORE) {
        return ST_DOMAIN;
    }
    if (next_ticks < 0 || next_ticks > MAX_TICKS) {
        return ST_DOMAIN;
    }
    team->score = next_score;
    team->ticks = next_ticks;
    team->updates += 1;
    return ST_OK;
}
