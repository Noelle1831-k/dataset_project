#include "common.h"


static const char *const EVENT_KEYS[] = {"id", "sport", "capacity", "fee"};
static const char *const TEAM_KEYS[] = {"event", "team", "seed"};
static const char *const REF_KEYS[] = {"event", "ref", "grade"};
static const char *const FIX_KEYS[] = {"event", "fixture", "home", "away", "ref", "slot"};
static const char *const PLAY_KEYS[] = {"fixture", "home_score", "away_score"};
static const char *const ROLL_KEYS[] = {"n"};
static const char *const REPORT_KEYS[] = {"kind", "event", "sport", "status", "k"};
static const char *const PAIR_KEYS[] = {"kind", "event"};
static const char *const SOLO_KEYS[] = {"kind"};
static const char *const FILTER_KEYS[] = {"kind", "sport", "status"};
static const char *const TOP_KEYS[] = {"kind", "event", "k"};
static const char *const KIND_KEYS[] = {"EVENT", "TABLE", "STATS", "FILTER", "TOP"};
static const char *const SPORT_KEYS[] = {"SOCCER", "HOOPS", "TENNIS", "RELAY"};
static const char *const STATE_KEYS[] = {"OPEN", "FULL", "LIVE"};

static void ops_emit(OpsOut *out, const char *text) {
    if (out->n_lines < OPS_MAX_LINES) {
        snprintf(out->lines[out->n_lines], OPS_LINE_BUF, "%s", text);
        out->n_lines += 1;
    }
}

static void ops_fail(OpsOut *out, StatusCode code) {
    out->status = code;
}

static void ops_event(Ops *ops, const LexLine *line, OpsOut *out) {
    char eid[LEX_VAL_BUF];
    char sport[DOM_SPORT_BUF];
    int64_t capacity = 0;
    int64_t fee = 0;
    char status[DOM_STATUS_BUF];
    char text[OPS_LINE_BUF];
    DomEvent *dup;
    if (!lex_keys_ok(line, EVENT_KEYS, 4, EVENT_KEYS, 4)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (!lex_decode_id(lex_get(line, "id"), 16, eid) ||
        !lex_decode_enum(lex_get(line, "sport"), SPORT_KEYS, 4, sport) ||
        !lex_decode_int(lex_get(line, "capacity"), 1, MAX_SEED, &capacity) ||
        !lex_decode_int(lex_get(line, "fee"), 0, 100000, &fee)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (ops->reg->n_events >= MAX_EVENTS) {
        ops_fail(out, ST_LIMIT);
        return;
    }
    dup = reg_event(ops->reg, eid);
    if (dup != NULL) {
        ops_fail(out, ST_DUP);
        return;
    }
    dom_init_event(&ops->reg->events[ops->reg->n_events], eid, sport, capacity, fee);
    ops->reg->n_events += 1;
    dom_event_status(0, capacity, 0, status);
    snprintf(text, sizeof(text), "OK EVENT id=%s sport=%s capacity=%" PRId64
             " fee=%" PRId64 " status=%s", eid, sport, capacity, fee, status);
    ops_emit(out, text);
}

static void ops_team(Ops *ops, const LexLine *line, OpsOut *out) {
    char eid[LEX_VAL_BUF];
    char tid[LEX_VAL_BUF];
    int64_t seed = 0;
    int64_t count;
    char status[DOM_STATUS_BUF];
    char text[OPS_LINE_BUF];
    DomEvent *ev;
    DomTeam roster[MAX_TEAMS_PER_EVENT];
    size_t n_roster;
    if (!lex_keys_ok(line, TEAM_KEYS, 3, TEAM_KEYS, 3)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (!lex_decode_id(lex_get(line, "event"), 16, eid) ||
        !lex_decode_id(lex_get(line, "team"), 16, tid) ||
        !lex_decode_int(lex_get(line, "seed"), 1, MAX_SEED, &seed)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    ev = reg_event(ops->reg, eid);
    if (ev == NULL) {
        ops_fail(out, ST_NOT_FOUND);
        return;
    }
    n_roster = reg_teams_of(ops->reg, eid, roster, MAX_TEAMS_PER_EVENT);
    if (n_roster >= (size_t)ev->capacity) {
        ops_fail(out, ST_LIMIT);
        return;
    }
    if (!dom_seed_allowed(seed, ev->capacity)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (reg_team(ops->reg, eid, tid) != NULL) {
        ops_fail(out, ST_DUP);
        return;
    }
    for (size_t index = 0; index < n_roster; index += 1) {
        if (roster[index].seed == seed) {
            ops_fail(out, ST_DUP);
            return;
        }
    }
    dom_init_team(&ops->reg->teams[ops->reg->n_teams], eid, tid, seed);
    ops->reg->n_teams += 1;
    count = (int64_t)n_roster + 1;
    dom_event_status(count, ev->capacity, reg_final_count(ops->reg, eid), status);
    snprintf(text, sizeof(text), "OK TEAM event=%s team=%s seed=%" PRId64
             " count=%" PRId64 " status=%s", eid, tid, seed, count, status);
    ops_emit(out, text);
}

static void ops_ref(Ops *ops, const LexLine *line, OpsOut *out) {
    char eid[LEX_VAL_BUF];
    char rid[LEX_VAL_BUF];
    int64_t grade = 0;
    char text[OPS_LINE_BUF];
    size_t n_refs;
    if (!lex_keys_ok(line, REF_KEYS, 3, REF_KEYS, 3)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (!lex_decode_id(lex_get(line, "event"), 16, eid) ||
        !lex_decode_id(lex_get(line, "ref"), 16, rid) ||
        !lex_decode_int(lex_get(line, "grade"), 1, 5, &grade)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (reg_event(ops->reg, eid) == NULL) {
        ops_fail(out, ST_NOT_FOUND);
        return;
    }
    n_refs = (size_t)0;
    for (size_t index = 0; index < ops->reg->n_refs; index += 1) {
        if (strcmp(ops->reg->refs[index].event, eid) == 0) {
            n_refs += 1;
        }
    }
    if (n_refs >= MAX_REFS_PER_EVENT) {
        ops_fail(out, ST_LIMIT);
        return;
    }
    if (reg_ref(ops->reg, eid, rid) != NULL) {
        ops_fail(out, ST_DUP);
        return;
    }
    dom_init_ref(&ops->reg->refs[ops->reg->n_refs], eid, rid, grade);
    ops->reg->n_refs += 1;
    snprintf(text, sizeof(text), "OK REF event=%s ref=%s grade=%" PRId64
             " refs=%zu", eid, rid, grade, n_refs + 1);
    ops_emit(out, text);
}

static void ops_fixture(Ops *ops, const LexLine *line, OpsOut *out) {
    char eid[LEX_VAL_BUF];
    char fid[LEX_VAL_BUF];
    char home[LEX_VAL_BUF];
    char away[LEX_VAL_BUF];
    char ref[LEX_VAL_BUF];
    int64_t slot = 0;
    char text[OPS_LINE_BUF];
    DomFixture fixtures[MAX_FIXTURES_PER_EVENT];
    size_t n_fixtures;
    if (!lex_keys_ok(line, FIX_KEYS, 6, FIX_KEYS, 6)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (!lex_decode_id(lex_get(line, "event"), 16, eid) ||
        !lex_decode_id(lex_get(line, "fixture"), 16, fid) ||
        !lex_decode_id(lex_get(line, "home"), 16, home) ||
        !lex_decode_id(lex_get(line, "away"), 16, away) ||
        !lex_decode_id(lex_get(line, "ref"), 16, ref) ||
        !lex_decode_int(lex_get(line, "slot"), 1, MAX_SLOT, &slot)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (reg_event(ops->reg, eid) == NULL ||
        reg_team(ops->reg, eid, home) == NULL ||
        reg_team(ops->reg, eid, away) == NULL ||
        reg_ref(ops->reg, eid, ref) == NULL) {
        ops_fail(out, ST_NOT_FOUND);
        return;
    }
    if (strcmp(home, away) == 0) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    n_fixtures = reg_fixtures_of(ops->reg, eid, fixtures, MAX_FIXTURES_PER_EVENT);
    if (n_fixtures >= MAX_FIXTURES_PER_EVENT) {
        ops_fail(out, ST_LIMIT);
        return;
    }
    if (reg_fixture(ops->reg, fid) != NULL) {
        ops_fail(out, ST_DUP);
        return;
    }
    for (size_t index = 0; index < n_fixtures; index += 1) {
        if (fixtures[index].slot == slot) {
            ops_fail(out, ST_DUP);
            return;
        }
    }
    dom_init_fixture(&ops->reg->fixtures[ops->reg->n_fixtures], eid, fid, home, away, ref, slot);
    ops->reg->n_fixtures += 1;
    snprintf(text, sizeof(text),
             "OK FIXTURE event=%s fixture=%s home=%s away=%s ref=%s slot=%" PRId64
             " fixtures=%zu", eid, fid, home, away, ref, slot, n_fixtures + 1);
    ops_emit(out, text);
}

static void ops_play(Ops *ops, const LexLine *line, OpsOut *out) {
    char fid[LEX_VAL_BUF];
    int64_t hs = 0;
    int64_t as = 0;
    char result[DOM_STATUS_BUF];
    char text[OPS_LINE_BUF];
    DomFixture *fx;
    DomTeam *home;
    DomTeam *away;
    if (!lex_keys_ok(line, PLAY_KEYS, 3, PLAY_KEYS, 3)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (!lex_decode_id(lex_get(line, "fixture"), 16, fid) ||
        !lex_decode_int(lex_get(line, "home_score"), 0, MAX_SCORE, &hs) ||
        !lex_decode_int(lex_get(line, "away_score"), 0, MAX_SCORE, &as)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    fx = reg_fixture(ops->reg, fid);
    if (fx == NULL) {
        ops_fail(out, ST_NOT_FOUND);
        return;
    }
    if (strcmp(fx->status, DOM_FIX_STATES[0]) != 0) {
        ops_fail(out, ST_STATE);
        return;
    }
    home = reg_team(ops->reg, fx->event, fx->home);
    away = reg_team(ops->reg, fx->event, fx->away);
    if (home == NULL || away == NULL) {
        ops_fail(out, ST_NOT_FOUND);
        return;
    }
    snprintf(fx->status, DOM_STATUS_BUF, "%s", DOM_FIX_STATES[1]);
    fx->home_score = hs;
    fx->away_score = as;
    home->played += 1;
    away->played += 1;
    home->goals_for += hs;
    home->goals_against += as;
    away->goals_for += as;
    away->goals_against += hs;
    dom_score_result(hs, as, result);
    if (strcmp(result, DOM_RESULTS[0]) == 0) {
        home->wins += 1;
        away->losses += 1;
        home->points += 3;
    } else if (strcmp(result, DOM_RESULTS[1]) == 0) {
        home->draws += 1;
        away->draws += 1;
        home->points += 1;
        away->points += 1;
    } else {
        away->wins += 1;
        home->losses += 1;
        away->points += 3;
    }
    snprintf(text, sizeof(text), "OK PLAY fixture=%s home=%s away=%s hs=%" PRId64
             " as=%" PRId64 " result=%s", fid, fx->home, fx->away, hs, as, result);
    ops_emit(out, text);
}

static void ops_rollback(Ops *ops, const LexLine *line, OpsOut *out) {
    int64_t count = 0;
    JrnResult rolled;
    char text[OPS_LINE_BUF];
    if (!lex_keys_ok(line, ROLL_KEYS, 1, ROLL_KEYS, 1)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (!lex_decode_int(lex_get(line, "n"), 1, 99, &count)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    rolled = jrn_rollback(ops->journal, (size_t)count);
    if (rolled.snapshot != NULL) {
        reg_restore(ops->reg, rolled.snapshot);
        free(rolled.snapshot);
    }
    snprintf(text, sizeof(text), "OK ROLLBACK n=%zu depth=%zu",
             rolled.actual, jrn_depth(ops->journal));
    ops_emit(out, text);
}

static void ops_report(Ops *ops, const LexLine *line, OpsOut *out) {
    char kind[DOM_SPORT_BUF];
    char sport[DOM_SPORT_BUF];
    char status[DOM_STATUS_BUF];
    char eid[LEX_VAL_BUF];
    char text[OPS_LINE_BUF];
    int64_t k = 0;
    DomEvent *ev;
    size_t n_lines;
    const char *raw_kind = lex_get(line, "kind");
    if (!lex_keys_ok(line, REPORT_KEYS, 5, SOLO_KEYS, 1)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (!lex_decode_enum(raw_kind, KIND_KEYS, 5, kind)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (strcmp(kind, "EVENT") == 0 || strcmp(kind, "TABLE") == 0) {
        if (!lex_keys_ok(line, PAIR_KEYS, 2, PAIR_KEYS, 2) ||
            !lex_decode_id(lex_get(line, "event"), 16, eid)) {
            ops_fail(out, ST_BAD_ARG);
            return;
        }
        ev = reg_event(ops->reg, eid);
        if (ev == NULL) {
            ops_fail(out, ST_NOT_FOUND);
            return;
        }
        if (strcmp(kind, "EVENT") == 0) {
            met_event_line(ops->reg, ev, text);
            ops_emit(out, text);
            return;
        }
        n_lines = met_table_lines(ops->reg, ev, out->lines + out->n_lines,
                                  OPS_MAX_LINES - out->n_lines);
        out->n_lines += n_lines;
        return;
    }
    if (strcmp(kind, "STATS") == 0) {
        if (!lex_keys_ok(line, SOLO_KEYS, 1, SOLO_KEYS, 1)) {
            ops_fail(out, ST_BAD_ARG);
            return;
        }
        met_stats_line(ops->reg, text);
        ops_emit(out, text);
        return;
    }
    if (strcmp(kind, "FILTER") == 0) {
        const char *want_sport = lex_get(line, "sport");
        const char *want_state = lex_get(line, "status");
        if (!lex_keys_ok(line, FILTER_KEYS, 3, SOLO_KEYS, 1)) {
            ops_fail(out, ST_BAD_ARG);
            return;
        }
        if (want_sport != NULL && !lex_decode_enum(want_sport, SPORT_KEYS, 4, sport)) {
            ops_fail(out, ST_BAD_ARG);
            return;
        }
        if (want_state != NULL && !lex_decode_enum(want_state, STATE_KEYS, 3, status)) {
            ops_fail(out, ST_BAD_ARG);
            return;
        }
        n_lines = met_filter_lines(ops->reg, want_sport != NULL ? sport : NULL,
                                   want_state != NULL ? status : NULL,
                                   out->lines + out->n_lines,
                                   OPS_MAX_LINES - out->n_lines);
        out->n_lines += n_lines;
        return;
    }
    if (!lex_keys_ok(line, TOP_KEYS, 3, PAIR_KEYS, 2) ||
        !lex_decode_id(lex_get(line, "event"), 16, eid)) {
        ops_fail(out, ST_BAD_ARG);
        return;
    }
    if (lex_get(line, "k") != NULL) {
        if (!lex_decode_int(lex_get(line, "k"), 1, 32, &k)) {
            ops_fail(out, ST_BAD_ARG);
            return;
        }
    } else {
        k = 3;
    }
    ev = reg_event(ops->reg, eid);
    if (ev == NULL) {
        ops_fail(out, ST_NOT_FOUND);
        return;
    }
    n_lines = met_top_lines(ops->reg, ev, k, out->lines + out->n_lines,
                            OPS_MAX_LINES - out->n_lines);
    out->n_lines += n_lines;
}

void ops_init(Ops *ops, Registry *reg, Journal *journal) {
    ops->reg = reg;
    ops->journal = journal;
}

void ops_execute(Ops *ops, const LexLine *line, OpsOut *out) {
    Registry *snapshot = NULL;
    bool mutating = strcmp(line->command, "EVENT") == 0 ||
                    strcmp(line->command, "TEAM") == 0 ||
                    strcmp(line->command, "REF") == 0 ||
                    strcmp(line->command, "FIXTURE") == 0 ||
                    strcmp(line->command, "PLAY") == 0;
    out->status = ST_OK;
    out->n_lines = 0;
    if (mutating) {
        snapshot = reg_snapshot(ops->reg);
    }
    if (strcmp(line->command, "EVENT") == 0) {
        ops_event(ops, line, out);
    } else if (strcmp(line->command, "TEAM") == 0) {
        ops_team(ops, line, out);
    } else if (strcmp(line->command, "REF") == 0) {
        ops_ref(ops, line, out);
    } else if (strcmp(line->command, "FIXTURE") == 0) {
        ops_fixture(ops, line, out);
    } else if (strcmp(line->command, "PLAY") == 0) {
        ops_play(ops, line, out);
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        ops_rollback(ops, line, out);
    } else if (strcmp(line->command, "REPORT") == 0) {
        ops_report(ops, line, out);
    } else {
        out->status = ST_SYNTAX;
    }
    if (snapshot != NULL) {
        if (out->status == ST_OK) {
            if (!jrn_push_owned(ops->journal, snapshot)) {
                free(snapshot);
            }
        } else {
            free(snapshot);
        }
    }
    if (out->status != ST_OK) {
        char text[OPS_LINE_BUF];
        snprintf(text, sizeof(text), "ERR %s", dom_status_code(out->status));
        out->n_lines = 0;
        ops_emit(out, text);
    }
}
