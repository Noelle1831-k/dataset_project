#include "common.h"

typedef struct {
    Engine engine;
} Application;

static bool app_inspect(Application *app, const Fields *fields, Output *output) {
    if (!app->engine.registry.initialized) {
        printf("ERR %s\n", st_text(ST_NOT_READY));
        return false;
    }
    char ident[MAX_ID + 1];
    char line[MAX_OUTPUT_LEN];
    if (fields->count == 1 && lex_field(fields, "pilot") != NULL) {
        StatusCode status = lex_parse_id(
            lex_field(fields, "pilot")->value, ident, MAX_ID);
        if (status != ST_OK) {
            printf("ERR %s\n", st_text(status));
            return false;
        }
        Pilot *pilot = reg_find_pilot(&app->engine.registry, ident);
        if (pilot == NULL) {
            printf("ERR %s\n", st_text(ST_NOT_FOUND));
            return false;
        }
        snprintf(line, sizeof(line),
                 "PILOT id=%s ship=%" PRId64 " hull=%" PRId64
                 " max_hull=%" PRId64 " status=%s kills=%" PRId64
                 " score=%" PRId64 " shots=%" PRId64,
                 ident, pilot->ship, pilot->hull, pilot->max_hull,
                 pilot_state_text(pilot->status), pilot->kills,
                 pilot->score, pilot->shots);
        out_add(output, line);
        return true;
    }
    if (fields->count == 1 && lex_field(fields, "sector") != NULL) {
        StatusCode status = lex_parse_id(
            lex_field(fields, "sector")->value, ident, MAX_ID);
        if (status != ST_OK) {
            printf("ERR %s\n", st_text(status));
            return false;
        }
        Sector *sector = reg_find_sector(&app->engine.registry, ident);
        if (sector == NULL) {
            printf("ERR %s\n", st_text(ST_NOT_FOUND));
            return false;
        }
        snprintf(line, sizeof(line),
                 "SECTOR id=%s threat=%" PRId64 " integrity=%" PRId64
                 " max_integrity=%" PRId64 " reward=%" PRId64
                 " status=%s visits=%" PRId64 " damage=%" PRId64,
                 ident, sector->threat, sector->integrity,
                 sector->max_integrity, sector->reward,
                 sector_state_text(sector->status), sector->visits,
                 sector->damage);
        out_add(output, line);
        return true;
    }
    printf("ERR %s\n", st_text(ST_BAD_ARG));
    return false;
}

static bool app_rank(Application *app, const Fields *fields, Output *output) {
    if (!app->engine.registry.initialized) {
        printf("ERR %s\n", st_text(ST_NOT_READY));
        return false;
    }
    const char *keys[] = {"metric", "limit"};
    StatusCode status = lex_require_keys(fields, keys, 2);
    if (status != ST_OK) {
        printf("ERR %s\n", st_text(status));
        return false;
    }
    char metric[16];
    const char *raw = lex_field(fields, "metric")->value;
    if (strlen(raw) >= sizeof(metric)) {
        printf("ERR %s\n", st_text(ST_BAD_ARG));
        return false;
    }
    for (size_t i = 0; raw[i] != '\0'; ++i) {
        metric[i] = (char)tolower((unsigned char)raw[i]);
    }
    metric[strlen(raw)] = '\0';
    Pilot probe;
    memset(&probe, 0, sizeof(probe));
    int64_t value = 0;
    if (!srch_metric_value(&probe, metric, &value)) {
        printf("ERR %s\n", st_text(ST_BAD_ARG));
        return false;
    }
    int64_t limit = 0;
    status = lex_parse_int(lex_field(fields, "limit")->value, 1, 10, &limit);
    if (status != ST_OK) {
        printf("ERR %s\n", st_text(status));
        return false;
    }
    const Pilot *ordered[MAX_PILOTS];
    int count = srch_rank(&app->engine.registry, metric, limit, ordered);
    char line[MAX_OUTPUT_LEN];
    snprintf(line, sizeof(line), "RANK metric=%s count=%d", metric, count);
    out_add(output, line);
    for (int i = 0; i < count; ++i) {
        met_rank_row(i + 1, ordered[i], metric, line, sizeof(line));
        out_add(output, line);
    }
    Metrics stats = met_compute(&app->engine.registry,
                                (int64_t)jrn_depth(&app->engine.journal));
    met_stats_line(&stats, line, sizeof(line));
    out_add(output, line);
    return true;
}

static bool app_handle(Application *app, const char *text) {
    char command[16];
    Fields fields;
    bool blank = false;
    StatusCode status = lex_split_line(text, command, &fields, &blank);
    if (status != ST_OK) {
        printf("ERR %s\n", st_text(status));
        return false;
    }
    if (blank) return false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (fields.count != 0) {
            printf("ERR %s\n", st_text(ST_BAD_ARG));
            return false;
        }
        printf("OK BYE\n");
        return true;
    }
    Output output;
    out_init(&output);
    if (strcmp(command, "INIT") == 0) {
        status = ops_init(&app->engine, &fields, &output);
    } else if (strcmp(command, "REGISTER") == 0) {
        status = ops_register(&app->engine, &fields, &output);
    } else if (strcmp(command, "SCAN") == 0) {
        status = ops_scan(&app->engine, &fields, &output);
    } else if (strcmp(command, "ENGAGE") == 0) {
        status = ops_engage(&app->engine, &fields, &output);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        status = ops_rollback(&app->engine, &fields, &output);
    } else if (strcmp(command, "INSPECT") == 0) {
        app_inspect(app, &fields, &output);
        status = ST_OK;
    } else if (strcmp(command, "RANK") == 0) {
        app_rank(app, &fields, &output);
        status = ST_OK;
    } else {
        status = ST_UNKNOWN;
    }
    if (status != ST_OK) {
        printf("ERR %s\n", st_text(status));
        return false;
    }
    for (int i = 0; i < output.count; ++i) {
        printf("%s\n", output.items[i]);
    }
    return false;
}

int main(void) {
    Application app;
    memset(&app, 0, sizeof(app));
    jrn_init(&app.engine.journal);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' ||
                              line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        if (app_handle(&app, line)) break;
    }
    jrn_dispose(&app.engine.journal);
    return 0;
}
