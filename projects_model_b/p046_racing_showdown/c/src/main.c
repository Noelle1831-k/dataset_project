#include "common.h"

typedef struct {
    RaceState state;
    Journal journal;
    bool stop;
} App;

static StatusCode cmd_init(App *app, const LexLine *line) {
    static const char *allowed[] = {"track", "laps", "grip"};
    int64_t track;
    int64_t laps;
    int64_t grip;
    StatusCode status;
    if (lex_check_keys(line, allowed, 3) != ST_OK) return ST_SYNTAX;
    status = lex_get_int(line, "track", 1000, 5000, true, &track);
    if (status != ST_OK) return status;
    status = lex_get_int(line, "laps", 1, 20, true, &laps);
    if (status != ST_OK) return status;
    status = lex_get_int(line, "grip", 20, 100, true, &grip);
    if (status != ST_OK) return status;
    dom_init_state(&app->state, track, laps, grip);
    jrn_clear(&app->journal);
    printf("OK INIT track=%" PRId64 " laps=%" PRId64 " grip=%" PRId64 " tick=0 cars=0\n",
           track, laps, grip);
    return ST_OK;
}

static StatusCode cmd_register(App *app, const LexLine *line) {
    static const char *allowed[] = {"id", "team", "speed", "grip", "boost", "mode", "aggression"};
    static const char *modes[] = {"PACE", "ATTACK", "CONSERVE", NULL};
    char cid[MAX_NAME + 1];
    char team[MAX_NAME + 1];
    char mode_text[MAX_TOKEN];
    int64_t speed;
    int64_t grip;
    int64_t boost;
    int64_t aggression;
    int mode;
    Car car;
    StatusCode status;
    if (lex_check_keys(line, allowed, 7) != ST_OK) return ST_SYNTAX;
    status = lex_get_name(line, "id", true, cid, sizeof(cid));
    if (status != ST_OK) return status;
    status = lex_get_name(line, "team", true, team, sizeof(team));
    if (status != ST_OK) return status;
    status = lex_get_int(line, "speed", 1, 100, true, &speed);
    if (status != ST_OK) return status;
    status = lex_get_int(line, "grip", 1, 100, true, &grip);
    if (status != ST_OK) return status;
    status = lex_get_int(line, "boost", 1, 100, true, &boost);
    if (status != ST_OK) return status;
    status = lex_get_int(line, "aggression", 0, 100, false, &aggression);
    if (status != ST_OK) return status;
    status = lex_get_choice(line, "mode", modes, false, mode_text, sizeof(mode_text));
    if (status != ST_OK) return status;
    mode = mode_text[0] == '\0' ? MODE_PACE : dom_mode_from_text(mode_text);
    if (!dom_valid_fields(speed, grip, boost, aggression)) return ST_BAD_ARG;
    if (reg_has(&app->state, cid)) return ST_DUPLICATE;
    if (reg_count(&app->state) >= MAX_CARS) return ST_BAD_ARG;
    jrn_push(&app->journal, &app->state);
    dom_make_car(&car, cid, team, speed, grip, boost, mode, aggression);
    reg_add(&app->state, &car);
    printf("OK REGISTER id=%s team=%s speed=%" PRId64 " grip=%" PRId64
           " boost=%" PRId64 " mode=%s aggression=%" PRId64 "\n",
           cid, team, speed, grip, boost, dom_mode_name(mode), aggression);
    return ST_OK;
}

static StatusCode cmd_strategy(App *app, const LexLine *line) {
    static const char *allowed[] = {"id", "mode", "aggression"};
    static const char *modes[] = {"PACE", "ATTACK", "CONSERVE", NULL};
    char cid[MAX_NAME + 1];
    char mode_text[MAX_TOKEN];
    int64_t aggression;
    Car *car;
    StatusCode status;
    if (lex_check_keys(line, allowed, 3) != ST_OK) return ST_SYNTAX;
    status = lex_get_name(line, "id", true, cid, sizeof(cid));
    if (status != ST_OK) return status;
    status = lex_get_choice(line, "mode", modes, true, mode_text, sizeof(mode_text));
    if (status != ST_OK) return status;
    status = lex_get_int(line, "aggression", 0, 100, false, &aggression);
    if (status != ST_OK) return status;
    car = reg_find(&app->state, cid);
    if (car == NULL) return ST_NOT_FOUND;
    jrn_push(&app->journal, &app->state);
    status = ops_apply_strategy(car, dom_mode_from_text(mode_text), aggression);
    if (status != ST_OK) {
        jrn_pop(&app->journal);
        return status;
    }
    printf("OK STRATEGY id=%s mode=%s aggression=%" PRId64 "\n", cid, mode_text, aggression);
    return ST_OK;
}

static StatusCode cmd_step(App *app, const LexLine *line) {
    static const char *allowed[] = {"n"};
    int64_t count;
    StatusCode status;
    if (lex_check_keys(line, allowed, 1) != ST_OK) return ST_SYNTAX;
    status = lex_get_int(line, "n", 1, 20, true, &count);
    if (status != ST_OK) return status;
    if (reg_count(&app->state) == 0) return ST_EMPTY;
    if (reg_active_count(&app->state) == 0) return ST_COMPLETE;
    jrn_push(&app->journal, &app->state);
    ops_run_steps(&app->state, count);
    return ST_OK;
}

static int sort_mode_value(const char *text) {
    if (strcmp(text, "dist") == 0) return 1;
    if (strcmp(text, "energy") == 0) return 2;
    return 0;
}

static StatusCode cmd_standings(App *app, const LexLine *line) {
    static const char *allowed[] = {"team", "min_score", "sort", "top"};
    static const char *sorts[] = {"score", "dist", "energy", NULL};
    char team[MAX_NAME + 1];
    char sort_text[MAX_TOKEN];
    int64_t min_score;
    int64_t top;
    int indices[MAX_CARS];
    int cohort_count;
    int shown_count;
    int i;
    const char *team_filter;
    MetricSummary summary;
    StatusCode status;
    team[0] = '\0';
    sort_text[0] = '\0';
    if (lex_check_keys(line, allowed, 4) != ST_OK) return ST_SYNTAX;
    status = lex_get_name(line, "team", false, team, sizeof(team));
    if (status != ST_OK) return status;
    status = lex_get_int(line, "min_score", 0, 1000000, false, &min_score);
    if (status != ST_OK) return status;
    status = lex_get_choice(line, "sort", sorts, false, sort_text, sizeof(sort_text));
    if (status != ST_OK) return status;
    status = lex_get_int(line, "top", 1, MAX_CARS, false, &top);
    if (status != ST_OK) return status;
    if (sort_text[0] == '\0') strcpy(sort_text, "score");
    if (top == 0) top = MAX_CARS;
    team_filter = team[0] == '\0' ? NULL : team;
    cohort_count = srch_select(&app->state, team_filter, min_score, indices);
    if (cohort_count == 0) return ST_EMPTY;
    srch_sort(&app->state, indices, cohort_count, sort_mode_value(sort_text));
    shown_count = cohort_count;
    if (shown_count > (int)top) shown_count = (int)top;
    printf("LEADERBOARD count=%d shown=%d sort=%s\n", cohort_count, shown_count, sort_text);
    for (i = 0; i < shown_count; ++i) {
        met_print_rank(i + 1, &app->state.cars[indices[i]]);
    }
    met_evaluate(&app->state, indices, cohort_count, &summary);
    met_print_metric(&summary);
    return ST_OK;
}

static StatusCode cmd_inspect(App *app, const LexLine *line) {
    static const char *allowed[] = {"id"};
    char cid[MAX_NAME + 1];
    Car *car;
    StatusCode status;
    if (lex_check_keys(line, allowed, 1) != ST_OK) return ST_SYNTAX;
    status = lex_get_name(line, "id", true, cid, sizeof(cid));
    if (status != ST_OK) return status;
    car = reg_find(&app->state, cid);
    if (car == NULL) return ST_NOT_FOUND;
    met_print_car(car);
    return ST_OK;
}

static StatusCode cmd_undo(App *app, const LexLine *line) {
    static const char *allowed[] = {"steps"};
    int64_t steps;
    RaceState restored;
    StatusCode status;
    if (lex_check_keys(line, allowed, 1) != ST_OK) return ST_SYNTAX;
    status = lex_get_int(line, "steps", 1, 50, false, &steps);
    if (status != ST_OK) return status;
    if (steps == 0) steps = 1;
    status = jrn_undo(&app->journal, (int)steps, &restored);
    if (status != ST_OK) return status;
    app->state = restored;
    printf("OK UNDO steps=%" PRId64 " tick=%" PRId64 " cars=%d\n",
           steps, app->state.tick, app->state.count);
    return ST_OK;
}

static StatusCode execute_line(App *app, const char *raw) {
    LexLine line;
    StatusCode status = lex_parse(raw, &line);
    if (status != ST_OK) return status;
    if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
        if (line.pair_count != 0) return ST_SYNTAX;
        app->stop = true;
        return ST_OK;
    }
    if (strcmp(line.command, "INIT") == 0) return cmd_init(app, &line);
    if (strcmp(line.command, "REGISTER") == 0) return cmd_register(app, &line);
    if (strcmp(line.command, "STRATEGY") == 0) return cmd_strategy(app, &line);
    if (strcmp(line.command, "STEP") == 0) return cmd_step(app, &line);
    if (strcmp(line.command, "STANDINGS") == 0) return cmd_standings(app, &line);
    if (strcmp(line.command, "INSPECT") == 0) return cmd_inspect(app, &line);
    if (strcmp(line.command, "UNDO") == 0) return cmd_undo(app, &line);
    return ST_UNKNOWN;
}

int main(void) {
    App app;
    char raw[MAX_LINE + 2];
    dom_init_state(&app.state, 1200, 3, 80);
    jrn_init(&app.journal);
    app.stop = false;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        bool blank = true;
        const char *ch;
        StatusCode status;
        for (ch = raw; *ch != '\0'; ++ch) {
            if (!isspace((unsigned char)*ch)) {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        status = execute_line(&app, raw);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
        }
        if (app.stop) {
            break;
        }
    }
    return 0;
}
