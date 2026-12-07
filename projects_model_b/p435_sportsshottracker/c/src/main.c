#include "common.h"

typedef StatusCode (*Handler)(OpEngine *, const Args *, char (*)[LINE_CAP], int *);

struct Route {
    const char *name;
    Handler handler;
};

static Shot g_shots[MAX_SHOTS];
static Shot g_selected[MAX_SHOTS];
static Athlete g_athletes[MAX_ATHLETES];
static Entry g_entries[MAX_ATHLETES];

static StatusCode route_register(OpEngine *engine, const Args *args, char (*out)[LINE_CAP],
                                 int *out_count) {
    RegisterResult payload;
    StatusCode status = ops_register(engine, args, &payload);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out[0], LINE_CAP, "OK REGISTER id=%s name=%s sport=%s",
             payload.id, payload.name, payload.sport);
    *out_count = 1;
    return ST_OK;
}

static StatusCode route_log(OpEngine *engine, const Args *args, char (*out)[LINE_CAP],
                            int *out_count) {
    LogResult payload;
    StatusCode status = ops_log(engine, args, &payload);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out[0], LINE_CAP, "OK LOG shot=%" PRId64 " athlete=%s dist=%" PRId64 " outcome=%s",
             payload.shot, payload.athlete, payload.dist, payload.outcome);
    *out_count = 1;
    return ST_OK;
}

static StatusCode route_update(OpEngine *engine, const Args *args, char (*out)[LINE_CAP],
                               int *out_count) {
    UpdateResult payload;
    StatusCode status = ops_update(engine, args, &payload);
    if (status != ST_OK) {
        return status;
    }
    met_format_update(&payload, out[0], LINE_CAP);
    *out_count = 1;
    return ST_OK;
}

static StatusCode route_remove(OpEngine *engine, const Args *args, char (*out)[LINE_CAP],
                               int *out_count) {
    RemoveResult payload;
    StatusCode status = ops_remove(engine, args, &payload);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out[0], LINE_CAP, "OK REMOVE shot=%" PRId64 " athlete=%s", payload.shot, payload.athlete);
    *out_count = 1;
    return ST_OK;
}

static StatusCode route_rollback(OpEngine *engine, const Args *args, char (*out)[LINE_CAP],
                                 int *out_count) {
    RollbackResult payload;
    StatusCode status = ops_rollback(engine, args, &payload);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out[0], LINE_CAP, "OK ROLLBACK steps=%" PRId64 " shots=%" PRId64 " athletes=%" PRId64,
             payload.steps, payload.shots, payload.athletes);
    *out_count = 1;
    return ST_OK;
}

static StatusCode route_report(OpEngine *engine, const Args *args, char (*out)[LINE_CAP],
                               int *out_count) {
    static const char *const REPORT_KEYS[] = {"athlete", "type", "outcome", "min_dist", "max_dist"};
    StatusCode status = lex_check_keys(args, REPORT_KEYS, 5);
    const char *raw;
    char athlete_id[ID_CAP];
    Athlete *athlete;
    Args filter_args;
    Filters filters;
    Summary stats;
    int idx;
    int shot_count;
    int selected_count;
    if (status != ST_OK) {
        return status;
    }
    raw = lex_fetch(args, "athlete");
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    status = lex_decode_id(raw, athlete_id, ID_CAP);
    if (status != ST_OK) {
        return status;
    }
    athlete = reg_find_athlete(engine->registry, athlete_id);
    if (athlete == NULL) {
        return ST_NO_ATHLETE;
    }
    filter_args.count = 0;
    filter_args.command[0] = '\0';
    for (idx = 0; idx < args->count; idx++) {
        if (strcmp(args->args[idx].key, "athlete") != 0) {
            filter_args.args[filter_args.count] = args->args[idx];
            filter_args.count++;
        }
    }
    status = srch_parse_filters(&filter_args, &filters);
    if (status != ST_OK) {
        return status;
    }
    shot_count = reg_shots_for(engine->registry, athlete_id, g_shots, MAX_SHOTS);
    selected_count = srch_select(g_shots, shot_count, &filters, g_selected, MAX_SHOTS);
    met_summarize(g_selected, selected_count, &stats);
    met_format_report(athlete, &stats, ops_alert_for(engine, athlete_id), out[0], LINE_CAP);
    *out_count = 1;
    return ST_OK;
}

static StatusCode route_leaderboard(OpEngine *engine, const Args *args, char (*out)[LINE_CAP],
                                    int *out_count) {
    static const char *const LB_KEYS[] = {"metric", "top", "sport"};
    StatusCode status = lex_check_keys(args, LB_KEYS, 3);
    const char *raw;
    char metric[TYPE_CAP];
    char sport[SPORT_CAP];
    bool has_sport = false;
    int64_t top = 3;
    int athlete_count;
    int entry_count = 0;
    int idx;
    if (status != ST_OK) {
        return status;
    }
    raw = lex_fetch(args, "metric");
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    if (!srch_parse_metric(raw, metric, TYPE_CAP)) {
        return ST_BAD_ARG;
    }
    raw = lex_fetch(args, "top");
    status = lex_decode_int(raw == NULL ? "3" : raw, 1, 50, &top);
    if (status != ST_OK) {
        return status;
    }
    raw = lex_fetch(args, "sport");
    if (raw != NULL) {
        status = lex_decode_choice(raw, SPORTS, SPORT_COUNT, sport, SPORT_CAP);
        if (status != ST_OK) {
            return status;
        }
        has_sport = true;
    }
    athlete_count = reg_all_athletes(engine->registry, g_athletes, MAX_ATHLETES);
    for (idx = 0; idx < athlete_count; idx++) {
        int shot_count;
        int pos;
        Entry *entry;
        if (has_sport && strcmp(g_athletes[idx].sport, sport) != 0) {
            continue;
        }
        shot_count = reg_shots_for(engine->registry, g_athletes[idx].id, g_shots, MAX_SHOTS);
        if (shot_count == 0) {
            continue;
        }
        entry = &g_entries[entry_count];
        entry->athlete_id[0] = '\0';
        entry->name[0] = '\0';
        entry->sport[0] = '\0';
        memcpy(entry->athlete_id, g_athletes[idx].id, sizeof(entry->athlete_id));
        memcpy(entry->name, g_athletes[idx].name, sizeof(entry->name));
        memcpy(entry->sport, g_athletes[idx].sport, sizeof(entry->sport));
        entry->attempts = shot_count;
        entry->made = 0;
        for (pos = 0; pos < shot_count; pos++) {
            if (dom_is_made(&g_shots[pos])) {
                entry->made++;
            }
        }
        entry->acc_bps = entry->made * 10000 / entry->attempts;
        entry->rank = 0;
        entry_count++;
    }
    srch_rank_athletes(g_entries, entry_count, metric);
    if (entry_count > (int)top) {
        entry_count = (int)top;
    }
    *out_count = met_format_leaderboard(metric, g_entries, entry_count, out, MAX_LINES);
    return ST_OK;
}

static const struct Route ROUTES[] = {
    {"REGISTER", route_register},
    {"LOG", route_log},
    {"UPDATE", route_update},
    {"REMOVE", route_remove},
    {"ROLLBACK", route_rollback},
    {"REPORT", route_report},
    {"LEADERBOARD", route_leaderboard},
};

static Handler find_route(const char *command) {
    size_t idx;
    for (idx = 0; idx < sizeof(ROUTES) / sizeof(ROUTES[0]); idx++) {
        if (strcmp(ROUTES[idx].name, command) == 0) {
            return ROUTES[idx].handler;
        }
    }
    return NULL;
}

int main(void) {
    Registry registry;
    Journal journal;
    OpEngine engine;
    char line[1024];
    char lines[MAX_LINES][LINE_CAP];
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Args args;
        StatusCode status;
        Handler handler;
        bool blank = true;
        int line_count = 0;
        int idx;
        for (idx = 0; line[idx] != '\0'; idx++) {
            if (!isspace((unsigned char)line[idx])) {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        status = lex_tokenize(line, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
            continue;
        }
        if (strcmp(args.command, "EXIT") == 0 || strcmp(args.command, "QUIT") == 0) {
            break;
        }
        handler = find_route(args.command);
        if (handler == NULL) {
            printf("ERR UNKNOWN_CMD\n");
            continue;
        }
        status = handler(&engine, &args, lines, &line_count);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
            continue;
        }
        for (idx = 0; idx < line_count; idx++) {
            printf("%s\n", lines[idx]);
        }
    }
    return 0;
}
