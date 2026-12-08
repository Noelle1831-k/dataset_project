#include "common.h"

static const char *const TEAM_CHOICES[] = {"ALPHA", "BETA"};
static const char *const WEAPON_CHOICES[] = {
    "RIFLE", "SMG", "SNIPER", "SHOTGUN"
};
static const char *const TACTIC_CHOICES[] = {"ASSAULT", "COVER", "FLANK"};
static const char *const ZONE_CHOICES[] = {"ALPHA", "BRAVO", "CHARLIE"};
static const char *const STATUS_CHOICES[] = {"ACTIVE", "DOWN"};
static const char *const SORT_CHOICES[] = {
    "ID", "HP", "DAMAGE", "KILLS", "ARMOR", "SCORE"
};

static int count_of(const char *const *items) {
    int count = 0;
    while (items[count] != NULL) {
        count += 1;
    }
    return count;
}

static void add_error(LineList *out, const char *code) {
    ll_add(out, code);
}

static void handle_units(Registry *repo, const LexResult *parsed,
                         LineList *out) {
    const char *error = NULL;
    char team_text[40] = "";
    char status_text[40] = "";
    char weapon_text[40] = "";
    char sort_key[40] = "";
    char order[40] = "";
    int64_t min_hp = 0;
    int64_t limit = 50;
    if (!lex_read_enum(parsed, "team", TEAM_CHOICES, count_of(TEAM_CHOICES),
                       false, "", team_text, sizeof(team_text), &error)
        || !lex_read_enum(parsed, "status", STATUS_CHOICES,
                          count_of(STATUS_CHOICES), false, "", status_text,
                          sizeof(status_text), &error)
        || !lex_read_enum(parsed, "weapon", WEAPON_CHOICES,
                          count_of(WEAPON_CHOICES), false, "", weapon_text,
                          sizeof(weapon_text), &error)
        || !lex_read_int(parsed, "min_hp", 0, 1000, false, 0, &min_hp, &error)
        || !lex_read_enum(parsed, "sort", SORT_CHOICES, count_of(SORT_CHOICES),
                          false, "ID", sort_key, sizeof(sort_key), &error)
        || !lex_read_enum(parsed, "order", (const char *const[]){"ASC", "DESC"},
                          2, false, "ASC", order, sizeof(order), &error)
        || !lex_read_int(parsed, "limit", 1, 100, false, 50, &limit, &error)) {
        add_error(out, error);
        return;
    }
    UnitFilter filter;
    memset(&filter, 0, sizeof(filter));
    if (team_text[0] != '\0') {
        filter.use_team = true;
        dom_team_from(team_text, &filter.team);
    }
    if (status_text[0] != '\0') {
        filter.use_status = true;
        dom_status_from(status_text, &filter.status);
    }
    if (weapon_text[0] != '\0') {
        filter.use_weapon = true;
        dom_weapon_from(weapon_text, &filter.weapon);
    }
    if (lex_has(parsed, "min_hp")) {
        filter.use_min_hp = true;
        filter.min_hp = min_hp;
    }
    Unit roster[MAX_UNITS];
    Unit kept[MAX_UNITS];
    int count = reg_all_units(repo, roster, MAX_UNITS);
    int kept_count = srch_filter(roster, count, &filter, kept, MAX_UNITS);
    srch_sort(kept, kept_count, sort_key, strcmp(order, "DESC") == 0);
    if (limit < kept_count) {
        kept_count = (int)limit;
    }
    for (int i = 0; i < kept_count; ++i) {
        char line[LINE_CAP];
        met_format_unit(&kept[i], line, sizeof(line));
        ll_add(out, line);
    }
    char count_line[LINE_CAP];
    snprintf(count_line, sizeof(count_line), "COUNT view=UNITS n=%d",
             kept_count);
    ll_add(out, count_line);
}

static void handle_query(Registry *repo, OperationEngine *engine,
                         const LexResult *parsed, LineList *out) {
    const char *allowed[] = {"view", "team", "status", "weapon", "min_hp",
                             "sort", "order", "limit"};
    const char *error = lex_ensure_keys(parsed, allowed, 8);
    if (error != NULL) {
        add_error(out, error);
        return;
    }
    char view[40];
    if (!lex_read_enum(parsed, "view",
                       (const char *const[]){"STATE", "UNITS", "TEAM",
                                             "ZONES"}, 4,
                       true, "", view, sizeof(view), &error)) {
        add_error(out, error);
        return;
    }
    if (strcmp(view, "STATE") == 0) {
        if (parsed->arg_count != 1) {
            add_error(out, "ERR ARG");
            return;
        }
        char line[LINE_CAP];
        ops_status(engine, line, sizeof(line));
        ll_add(out, line);
        return;
    }
    if (strcmp(view, "ZONES") == 0) {
        if (parsed->arg_count != 1) {
            add_error(out, "ERR ARG");
            return;
        }
        const char *names[] = {"ALPHA", "BRAVO", "CHARLIE"};
        for (int i = 0; i < 3; ++i) {
            Zone *zone = reg_zone(repo, names[i]);
            char line[LINE_CAP];
            snprintf(line, sizeof(line),
                     "ZONE name=%s pressure=%" PRId64 " holder=%s",
                     names[i], zone->pressure, zone->holder);
            ll_add(out, line);
        }
        return;
    }
    if (strcmp(view, "TEAM") == 0) {
        char team_text[40] = "";
        if (!lex_read_enum(parsed, "team", TEAM_CHOICES,
                           count_of(TEAM_CHOICES), false, "", team_text,
                           sizeof(team_text), &error)) {
            add_error(out, error);
            return;
        }
        if (parsed->arg_count > 2) {
            add_error(out, "ERR ARG");
            return;
        }
        if (team_text[0] == '\0') {
            for (int i = 0; i < 2; ++i) {
                char line[LINE_CAP];
                met_format_team(repo, i == 0 ? TEAM_ALPHA : TEAM_BETA, line,
                                sizeof(line));
                ll_add(out, line);
            }
            return;
        }
        Team team = TEAM_NONE;
        dom_team_from(team_text, &team);
        char line[LINE_CAP];
        met_format_team(repo, team, line, sizeof(line));
        ll_add(out, line);
        return;
    }
    handle_units(repo, parsed, out);
}

static void handle_report(Registry *repo, const LexResult *parsed,
                          LineList *out) {
    const char *error = lex_ensure_keys(parsed, (const char *const[]){"metric",
                                 "limit"}, 2);
    if (error != NULL) {
        add_error(out, error);
        return;
    }
    if (reg_size(repo) == 0) {
        add_error(out, "ERR EMPTY");
        return;
    }
    char metric[40];
    int64_t limit = 5;
    if (!lex_read_enum(parsed, "metric", SORT_CHOICES,
                       count_of(SORT_CHOICES), false, "DAMAGE", metric,
                       sizeof(metric), &error)
        || !lex_read_int(parsed, "limit", 1, 20, false, 5, &limit, &error)) {
        add_error(out, error);
        return;
    }
    met_report(repo, metric, limit, out);
}

static void dispatch(Registry *repo, OperationEngine *engine,
                     const LexResult *parsed, LineList *out, bool *stop) {
    const char *error = NULL;
    *stop = false;
    if (strcmp(parsed->verb, "EXIT") == 0
        || strcmp(parsed->verb, "QUIT") == 0) {
        if (parsed->arg_count > 0) {
            add_error(out, "ERR ARG");
        }
        *stop = true;
        return;
    }
    if (strcmp(parsed->verb, "INIT") == 0) {
        const char *allowed[] = {"unit", "team", "weapon", "hp", "armor"};
        error = lex_ensure_keys(parsed, allowed, 5);
        if (error != NULL) {
            add_error(out, error);
            return;
        }
        char callsign[17];
        char team_text[40];
        char weapon_text[40];
        int64_t hp = 300;
        int64_t armor = 20;
        if (!lex_read_callsign(parsed, "unit", callsign, sizeof(callsign),
                               &error)
            || !lex_read_enum(parsed, "team", TEAM_CHOICES,
                              count_of(TEAM_CHOICES), true, "", team_text,
                              sizeof(team_text), &error)
            || !lex_read_enum(parsed, "weapon", WEAPON_CHOICES,
                              count_of(WEAPON_CHOICES), true, "", weapon_text,
                              sizeof(weapon_text), &error)
            || !lex_read_int(parsed, "hp", 100, 1000, false, 300, &hp, &error)
            || !lex_read_int(parsed, "armor", 0, 80, false, 20, &armor,
                             &error)) {
            add_error(out, error);
            return;
        }
        Team team = TEAM_NONE;
        Weapon weapon = WEAPON_NONE;
        dom_team_from(team_text, &team);
        dom_weapon_from(weapon_text, &weapon);
        OpResult result;
        ops_initialize(engine, callsign, team, weapon, hp, armor, &result);
        if (result.status == ST_OK) {
            ll_add(out, result.lines[0]);
        } else {
            add_error(out, status_text(result.status));
        }
        return;
    }
    if (strcmp(parsed->verb, "ENGAGE") == 0) {
        const char *allowed[] = {"attacker", "target", "tactic"};
        error = lex_ensure_keys(parsed, allowed, 3);
        if (error != NULL) {
            add_error(out, error);
            return;
        }
        char attacker[17];
        char target[17];
        char tactic_text[40];
        if (!lex_read_callsign(parsed, "attacker", attacker, sizeof(attacker),
                               &error)
            || !lex_read_callsign(parsed, "target", target, sizeof(target),
                                  &error)
            || !lex_read_enum(parsed, "tactic", TACTIC_CHOICES,
                              count_of(TACTIC_CHOICES), false, "ASSAULT",
                              tactic_text, sizeof(tactic_text), &error)) {
            add_error(out, error);
            return;
        }
        Tactic tactic = TACTIC_ASSAULT;
        dom_tactic_from(tactic_text, &tactic);
        OpResult result;
        ops_engage(engine, attacker, target, tactic, &result);
        if (result.status == ST_OK) {
            ll_add(out, result.lines[0]);
        } else {
            add_error(out, status_text(result.status));
        }
        return;
    }
    if (strcmp(parsed->verb, "SECURE") == 0) {
        const char *allowed[] = {"unit", "zone"};
        error = lex_ensure_keys(parsed, allowed, 2);
        if (error != NULL) {
            add_error(out, error);
            return;
        }
        char callsign[17];
        char zone[40];
        if (!lex_read_callsign(parsed, "unit", callsign, sizeof(callsign),
                               &error)
            || !lex_read_enum(parsed, "zone", ZONE_CHOICES,
                              count_of(ZONE_CHOICES), true, "", zone,
                              sizeof(zone), &error)) {
            add_error(out, error);
            return;
        }
        OpResult result;
        ops_secure(engine, callsign, zone, &result);
        if (result.status == ST_OK) {
            ll_add(out, result.lines[0]);
        } else {
            add_error(out, status_text(result.status));
        }
        return;
    }
    if (strcmp(parsed->verb, "ROLLBACK") == 0) {
        const char *allowed[] = {"steps"};
        error = lex_ensure_keys(parsed, allowed, 1);
        if (error != NULL) {
            add_error(out, error);
            return;
        }
        int64_t steps = 0;
        if (!lex_read_int(parsed, "steps", 1, 64, true, 0, &steps, &error)) {
            add_error(out, error);
            return;
        }
        OpResult result;
        ops_rollback(engine, steps, &result);
        if (result.status == ST_OK) {
            ll_add(out, result.lines[0]);
        } else {
            add_error(out, status_text(result.status));
        }
        return;
    }
    if (strcmp(parsed->verb, "QUERY") == 0) {
        handle_query(repo, engine, parsed, out);
        return;
    }
    if (strcmp(parsed->verb, "REPORT") == 0) {
        handle_report(repo, parsed, out);
        return;
    }
    add_error(out, "ERR UNKNOWN_CMD");
}

int main(void) {
    Registry repo;
    JournalLog journal;
    OperationEngine engine;
    reg_init(&repo);
    jrn_init(&journal);
    ops_bind(&engine, &repo, &journal);
    char input[1024];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        LexResult parsed;
        if (!lex_parse(input, &parsed)) {
            printf("%s\n", parsed.code);
            continue;
        }
        if (parsed.verb[0] == '\0') {
            continue;
        }
        LineList output;
        memset(&output, 0, sizeof(output));
        bool stop = false;
        dispatch(&repo, &engine, &parsed, &output, &stop);
        for (int i = 0; i < output.line_count; ++i) {
            printf("%s\n", output.lines[i]);
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
