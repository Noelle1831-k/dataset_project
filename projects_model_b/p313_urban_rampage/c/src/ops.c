#include "common.h"

static bool ops_state(Engine *eng, LineBuf *out) {
    if (!reg_ready(eng->registry)) {
        lb_add(out, "ERR STATE");
        return false;
    }
    return true;
}

void ops_init(Engine *eng) {
    reg_init(eng->registry);
    jrn_init(eng->journal, MAX_DEPTH);
}

void ops_handle_init(Engine *eng, const ParsedLine *line, LineBuf *out) {
    static const char *const allowed[] = {"districts", "budget"};
    char stray[KEY_MAX + 1];
    IntResult district_res;
    IntResult budget_res;
    if (reg_ready(eng->registry)) {
        lb_add(out, "ERR STATE");
        return;
    }
    if (lex_reject_unknown(line, allowed, 2, stray)) {
        lb_add(out, "ERR SYNTAX %s", stray);
        return;
    }
    district_res = lex_require_int(line, "districts", 2, 12);
    if (!district_res.ok) {
        lb_add(out, "%s", district_res.code);
        return;
    }
    budget_res = lex_require_int(line, "budget", 0, 9999);
    if (!budget_res.ok) {
        lb_add(out, "%s", budget_res.code);
        return;
    }
    reg_bind(eng->registry, dom_build_campaign(district_res.value, budget_res.value));
    lb_add(out, "OK INIT districts=%lld budget=%lld turn=%lld",
           (long long)eng->registry->campaign.districts,
           (long long)eng->registry->campaign.budget,
           (long long)eng->registry->campaign.turn);
}

void ops_handle_recruit(Engine *eng, const ParsedLine *line, LineBuf *out) {
    static const char *const allowed[] = {"id", "skill", "stealth"};
    char stray[KEY_MAX + 1];
    IdResult ident;
    IntResult skill_res;
    IntResult stealth_res;
    Vigilante vig;
    if (!ops_state(eng, out)) {
        return;
    }
    if (lex_reject_unknown(line, allowed, 3, stray)) {
        lb_add(out, "ERR SYNTAX %s", stray);
        return;
    }
    ident = lex_require_id(line, "id");
    if (!ident.ok) {
        lb_add(out, "%s", ident.code);
        return;
    }
    skill_res = lex_require_int(line, "skill", 1, 10);
    if (!skill_res.ok) {
        lb_add(out, "%s", skill_res.code);
        return;
    }
    stealth_res = lex_require_int(line, "stealth", 1, 10);
    if (!stealth_res.ok) {
        lb_add(out, "%s", stealth_res.code);
        return;
    }
    if (reg_has(eng->registry, ident.value)) {
        lb_add(out, "ERR DUPLICATE %s", ident.value);
        return;
    }
    jrn_capture(eng->journal, eng->registry);
    vig = dom_build_vigilante(ident.value, skill_res.value, stealth_res.value);
    reg_add(eng->registry, &vig);
    lb_add(out, "OK RECRUIT id=%s skill=%lld stealth=%lld weapon=%lld score=%lld heat=%lld",
           vig.vid, (long long)vig.skill, (long long)vig.stealth,
           (long long)vig.weapon, (long long)vig.score, (long long)vig.heat);
}

void ops_handle_deploy(Engine *eng, const ParsedLine *line, LineBuf *out) {
    static const char *const allowed[] = {"id", "district", "threat"};
    char stray[KEY_MAX + 1];
    IdResult ident;
    IntResult district_res;
    IntResult threat_res;
    Vigilante *vig;
    Campaign *camp;
    int64_t margin;
    int64_t gained = 0;
    const char *outcome = "";
    if (!ops_state(eng, out)) {
        return;
    }
    camp = &eng->registry->campaign;
    if (lex_reject_unknown(line, allowed, 3, stray)) {
        lb_add(out, "ERR SYNTAX %s", stray);
        return;
    }
    ident = lex_require_id(line, "id");
    if (!ident.ok) {
        lb_add(out, "%s", ident.code);
        return;
    }
    district_res = lex_require_int(line, "district", 1, camp->districts);
    if (!district_res.ok) {
        lb_add(out, "%s", district_res.code);
        return;
    }
    threat_res = lex_require_int(line, "threat", 1, 10);
    if (!threat_res.ok) {
        lb_add(out, "%s", threat_res.code);
        return;
    }
    vig = reg_get(eng->registry, ident.value);
    if (vig == NULL) {
        lb_add(out, "ERR NOTFOUND %s", ident.value);
        return;
    }
    if (vig->heat >= 60) {
        lb_add(out, "ERR ALERT %s heat=%lld", vig->vid, (long long)vig->heat);
        return;
    }
    jrn_capture(eng->journal, eng->registry);
    margin = dom_effective(vig) - threat_res.value * 4;
    if (margin > 0) {
        gained = 5 + margin * 2;
        if (threat_res.value >= 7) {
            gained += 4;
        }
        outcome = "WIN";
        vig->captures += 1;
        camp->budget += 12 + threat_res.value * 2;
        dom_add_heat(vig, threat_res.value * 2);
    } else if (margin == 0) {
        gained = threat_res.value;
        outcome = "HOLD";
        camp->budget += 4;
        dom_add_heat(vig, threat_res.value * 2);
    } else {
        int64_t lost = -margin < vig->score ? -margin : vig->score;
        int64_t cut;
        gained = -lost;
        outcome = "LOSS";
        cut = threat_res.value < camp->budget ? threat_res.value : camp->budget;
        camp->budget -= cut;
        dom_add_heat(vig, threat_res.value * 3);
    }
    dom_add_score(vig, gained);
    vig->deployments += 1;
    camp->turn += 1;
    lb_add(out, "OK DEPLOY id=%s outcome=%s district=%lld threat=%lld gained=%lld score=%lld heat=%lld budget=%lld alert=%s",
           vig->vid, outcome, (long long)district_res.value, (long long)threat_res.value,
           (long long)gained, (long long)vig->score, (long long)vig->heat,
           (long long)camp->budget, dom_alert(vig));
}

void ops_handle_upgrade(Engine *eng, const ParsedLine *line, LineBuf *out) {
    static const char *const allowed[] = {"id", "track", "points"};
    char stray[KEY_MAX + 1];
    IdResult ident;
    TrackResult track;
    IntResult points_res;
    Vigilante *vig;
    Campaign *camp;
    int64_t value;
    int64_t cost;
    if (!ops_state(eng, out)) {
        return;
    }
    if (lex_reject_unknown(line, allowed, 3, stray)) {
        lb_add(out, "ERR SYNTAX %s", stray);
        return;
    }
    ident = lex_require_id(line, "id");
    if (!ident.ok) {
        lb_add(out, "%s", ident.code);
        return;
    }
    track = lex_require_track(line, DOM_TRACKS, 3);
    if (!track.ok) {
        lb_add(out, "%s", track.code);
        return;
    }
    points_res = lex_require_int(line, "points", 1, 5);
    if (!points_res.ok) {
        lb_add(out, "%s", points_res.code);
        return;
    }
    vig = reg_get(eng->registry, ident.value);
    if (vig == NULL) {
        lb_add(out, "ERR NOTFOUND %s", ident.value);
        return;
    }
    value = dom_track_value(vig, track.value) + points_res.value;
    if (value > dom_track_cap(track.value)) {
        lb_add(out, "ERR LIMIT %s", track.value);
        return;
    }
    cost = dom_upgrade_cost(track.value) * points_res.value;
    camp = &eng->registry->campaign;
    if (cost > camp->budget) {
        lb_add(out, "ERR BUDGET need=%lld have=%lld", (long long)cost, (long long)camp->budget);
        return;
    }
    jrn_capture(eng->journal, eng->registry);
    dom_set_track(vig, track.value, value);
    camp->budget -= cost;
    lb_add(out, "OK UPGRADE id=%s track=%s value=%lld cost=%lld budget=%lld",
           vig->vid, track.value, (long long)value, (long long)cost, (long long)camp->budget);
}

void ops_handle_rollback(Engine *eng, const ParsedLine *line, LineBuf *out) {
    static const char *const allowed[] = {"steps"};
    char stray[KEY_MAX + 1];
    IntResult steps_res;
    int64_t turn = 0;
    char code[CODE_MAX];
    if (lex_reject_unknown(line, allowed, 1, stray)) {
        lb_add(out, "ERR SYNTAX %s", stray);
        return;
    }
    steps_res = lex_require_int(line, "steps", 1, MAX_DEPTH);
    if (!steps_res.ok) {
        lb_add(out, "%s", steps_res.code);
        return;
    }
    if (!ops_state(eng, out)) {
        return;
    }
    if (jrn_replay(eng->journal, eng->registry, (int)steps_res.value, &turn, code) != ST_OK) {
        lb_add(out, "%s", code);
        return;
    }
    lb_add(out, "OK ROLLBACK steps=%lld restored=%lld turn=%lld",
           (long long)steps_res.value, (long long)turn, (long long)turn);
}
