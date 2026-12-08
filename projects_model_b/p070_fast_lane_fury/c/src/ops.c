#include "common.h"

static const char *const REGISTER_REQUIRED[] = {"id", "car", "speed", "grip"};
static const char *const RUN_REQUIRED[] = {"id", "laps", "boost"};
static const char *const ID_REQUIRED[] = {"id"};
static const char *const FILTER_OPTIONAL[] = {"min_speed", "car", "top", "sort"};
static const char *const ROLLBACK_OPTIONAL[] = {"steps"};
static const char *const SORT_KEYS[] = {"points", "speed", "grip", "id", "best"};

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_error_text(status));
}

static bool parse_range(const Command *command, const char *key, int64_t low, int64_t high,
                        int64_t *out) {
    const char *text = lex_get(command, key);
    int64_t value = 0;
    if (text == NULL || !lex_parse_int(text, &value) || value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

static void record_mutation(Operations *ops, const char *event, const char *id) {
    jrn_record(&ops->journal, event, id, &ops->registry);
    reg_bump_revision(&ops->registry);
}

static void handle_register(Operations *ops, const Command *command) {
    if (!lex_has_keys(command, REGISTER_REQUIRED, 4, NULL, 0)) {
        print_error(ST_SYNTAX);
        return;
    }
    char id[FURY_ID_CAP];
    char car[FURY_CAR_CAP];
    int64_t speed = 0;
    int64_t grip = 0;
    if (!dom_normalize_id(lex_get(command, "id"), id) ||
        !dom_normalize_car(lex_get(command, "car"), car) ||
        !parse_range(command, "speed", 80, 400, &speed) ||
        !parse_range(command, "grip", 0, 100, &grip)) {
        print_error(ST_BAD_ARG);
        return;
    }
    if (reg_find(&ops->registry, id) != NULL) {
        print_error(ST_DUPLICATE);
        return;
    }
    record_mutation(ops, "REGISTER", id);
    Racer racer = dom_make_racer(id, car, speed, grip);
    if (!reg_add(&ops->registry, &racer)) {
        print_error(ST_BAD_ARG);
        return;
    }
    printf("OK REGISTER id=%s\n", id);
}

static void handle_run(Operations *ops, const Command *command) {
    if (!lex_has_keys(command, RUN_REQUIRED, 3, NULL, 0)) {
        print_error(ST_SYNTAX);
        return;
    }
    char id[FURY_ID_CAP];
    int64_t laps = 0;
    int64_t boost = 0;
    if (!dom_normalize_id(lex_get(command, "id"), id) ||
        !parse_range(command, "laps", 1, 60, &laps) ||
        !parse_range(command, "boost", 0, 40, &boost)) {
        print_error(ST_BAD_ARG);
        return;
    }
    Racer *racer = reg_find(&ops->registry, id);
    if (racer == NULL) {
        print_error(ST_NOT_FOUND);
        return;
    }
    record_mutation(ops, "RUN", id);
    int64_t score = dom_score(racer->speed, racer->grip, boost, laps);
    int64_t lap = dom_lap(racer->speed, racer->grip, boost);
    racer->runs += 1;
    racer->points += score;
    if (racer->best == 0 || lap < racer->best) {
        racer->best = lap;
    }
    printf("OK RUN id=%s score=%" PRId64 " lap=%" PRId64 " points=%" PRId64
           " status=%s\n", id, score, lap, racer->points,
           dom_class_name(dom_classify(racer->points)));
}

static void handle_retire(Operations *ops, const Command *command) {
    if (!lex_has_keys(command, ID_REQUIRED, 1, NULL, 0)) {
        print_error(ST_SYNTAX);
        return;
    }
    char id[FURY_ID_CAP];
    if (!dom_normalize_id(lex_get(command, "id"), id)) {
        print_error(ST_BAD_ARG);
        return;
    }
    if (reg_find(&ops->registry, id) == NULL) {
        print_error(ST_NOT_FOUND);
        return;
    }
    record_mutation(ops, "RETIRE", id);
    reg_remove(&ops->registry, id);
    printf("OK RETIRE id=%s\n", id);
}

static void handle_filter(Operations *ops, const Command *command) {
    if (!lex_has_keys(command, NULL, 0, FILTER_OPTIONAL, 4)) {
        print_error(ST_SYNTAX);
        return;
    }
    int64_t min_speed = 0;
    if (lex_get(command, "min_speed") != NULL &&
        !parse_range(command, "min_speed", 0, 400, &min_speed)) {
        print_error(ST_BAD_ARG);
        return;
    }
    char car[FURY_CAR_CAP];
    const char *car_value = NULL;
    if (lex_get(command, "car") != NULL) {
        if (!dom_normalize_car(lex_get(command, "car"), car)) {
            print_error(ST_BAD_ARG);
            return;
        }
        car_value = car;
    }
    int64_t top = 0;
    if (lex_get(command, "top") != NULL && !parse_range(command, "top", 1, 100, &top)) {
        print_error(ST_BAD_ARG);
        return;
    }
    const char *sort_key = lex_get(command, "sort");
    if (sort_key == NULL) {
        sort_key = "points";
    }
    bool valid_sort = false;
    for (size_t index = 0; index < sizeof(SORT_KEYS) / sizeof(SORT_KEYS[0]); ++index) {
        valid_sort = valid_sort || strcmp(sort_key, SORT_KEYS[index]) == 0;
    }
    if (!valid_sort) {
        print_error(ST_BAD_ARG);
        return;
    }
    Selection selection;
    if (!srch_select(&ops->registry, min_speed, car_value, top, sort_key, &selection)) {
        print_error(ST_BAD_ARG);
        return;
    }
    for (int index = 0; index < selection.count; ++index) {
        met_print_row(selection.rows[index]);
    }
    printf("END count=%d\n", selection.count);
    srch_free(&selection);
}

static void handle_report(Operations *ops, const Command *command) {
    if (!lex_has_keys(command, NULL, 0, NULL, 0)) {
        print_error(ST_SYNTAX);
        return;
    }
    MetricsSummary summary;
    met_calculate(ops->registry.items, ops->registry.count, &summary);
    met_print_report(&summary, reg_total_runs(&ops->registry), reg_total_points(&ops->registry));
}

static void handle_rollback(Operations *ops, const Command *command) {
    if (!lex_has_keys(command, NULL, 0, ROLLBACK_OPTIONAL, 1)) {
        print_error(ST_SYNTAX);
        return;
    }
    int64_t steps = 1;
    if (lex_get(command, "steps") != NULL && !parse_range(command, "steps", 1, 100, &steps)) {
        print_error(ST_BAD_ARG);
        return;
    }
    Snapshot restored;
    if (!jrn_rollback(&ops->journal, (int)steps, &restored)) {
        print_error(ST_NO_HISTORY);
        return;
    }
    int64_t rev = restored.rev;
    reg_restore(&ops->registry, &restored);
    snap_free(&restored);
    printf("OK ROLLBACK steps=%" PRId64 " rev=%" PRId64 "\n", steps, rev);
}

int ops_init(Operations *ops) {
    reg_init(&ops->registry);
    jrn_init(&ops->journal);
    return 1;
}

void ops_free(Operations *ops) {
    jrn_free(&ops->journal);
    reg_free(&ops->registry);
}

bool ops_execute(Operations *ops, const char *line, bool *stop) {
    Command command;
    StatusCode status = lex_parse(line, &command);
    *stop = false;
    if (status == ST_EMPTY) {
        return true;
    }
    if (status != ST_OK) {
        print_error(status);
        return true;
    }
    if (strcmp(command.name, "EXIT") == 0 || strcmp(command.name, "QUIT") == 0) {
        if (command.count != 0) {
            print_error(ST_SYNTAX);
        } else {
            *stop = true;
        }
        return true;
    }
    if (strcmp(command.name, "REGISTER") == 0) {
        handle_register(ops, &command);
    } else if (strcmp(command.name, "RUN") == 0) {
        handle_run(ops, &command);
    } else if (strcmp(command.name, "RETIRE") == 0) {
        handle_retire(ops, &command);
    } else if (strcmp(command.name, "FILTER") == 0) {
        handle_filter(ops, &command);
    } else if (strcmp(command.name, "REPORT") == 0) {
        handle_report(ops, &command);
    } else if (strcmp(command.name, "ROLLBACK") == 0) {
        handle_rollback(ops, &command);
    } else {
        print_error(ST_UNKNOWN);
    }
    return true;
}
