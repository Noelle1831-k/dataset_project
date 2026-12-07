#include "common.h"

static bool ops_parse_rec(const char *text, i64 *rec)
{
    if (text == NULL || strlen(text) < 2 || text[0] != 'R') {
        return false;
    }
    for (size_t index = 1; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    return lex_int(text + 1, rec);
}

static StatusCode ops_register(Registry *registry, Journal *journal, const Args *args)
{
    const char *required[] = {"athlete", "sport", "position"};
    if (!lex_exact(args, required, 3)) {
        return ST_SYNTAX;
    }
    Athlete athlete;
    if (!dom_make_athlete(&athlete, lex_get(args, "athlete"),
                          lex_get(args, "sport"), lex_get(args, "position"))) {
        return ST_ARG;
    }
    if (reg_get_athlete(registry, athlete.athlete) != NULL) {
        return ST_DUP_ID;
    }
    if (!jrn_capture(journal, registry)) {
        return ST_RANGE;
    }
    reg_add_athlete(registry, &athlete);
    printf("OK REGISTER athlete=%s sport=%s position=%s\n",
           athlete.athlete, athlete.sport, athlete.position);
    return ST_OK;
}

static StatusCode ops_log(Registry *registry, Journal *journal, const Args *args)
{
    const char *required[] = {"athlete", "match", "goals", "assists", "minutes", "rating"};
    if (!lex_exact(args, required, 6)) {
        return ST_SYNTAX;
    }
    const char *names[] = {"goals", "assists", "minutes", "rating"};
    i64 values[4];
    for (int index = 0; index < 4; index++) {
        if (!lex_int(lex_get(args, names[index]), &values[index])) {
            return ST_ARG;
        }
    }
    const char *athlete_id = lex_get(args, "athlete");
    const char *match = lex_get(args, "match");
    if (!dom_valid_token(athlete_id) || !dom_valid_token(match)) {
        return ST_ARG;
    }
    if (reg_get_athlete(registry, athlete_id) == NULL) {
        return ST_NOT_FOUND;
    }
    for (int index = 0; index < 4; index++) {
        if (!dom_field_in_range(names[index], values[index])) {
            return ST_BOUNDS;
        }
    }
    if (reg_match_exists(registry, athlete_id, match)) {
        return ST_DUP_MATCH;
    }
    if (!jrn_capture(journal, registry)) {
        return ST_RANGE;
    }
    i64 rec = reg_next_record_id(registry);
    Record record;
    dom_make_record(&record, rec, athlete_id, match, values[0], values[1],
                    values[2], values[3]);
    reg_add_record(registry, &record);
    printf("OK LOG rec=R%" PRId64 " athlete=%s match=%s\n", rec, athlete_id, match);
    return ST_OK;
}

static StatusCode ops_update(Registry *registry, Journal *journal, const Args *args)
{
    const char *required[] = {"rec", "field", "value"};
    if (!lex_exact(args, required, 3)) {
        return ST_SYNTAX;
    }
    const char *field = lex_get(args, "field");
    if (!dom_is_field(field)) {
        return ST_ARG;
    }
    i64 rec_id = 0;
    if (!ops_parse_rec(lex_get(args, "rec"), &rec_id)) {
        return ST_ARG;
    }
    i64 value = 0;
    if (!lex_int(lex_get(args, "value"), &value)) {
        return ST_ARG;
    }
    if (reg_get_record(registry, rec_id) == NULL) {
        return ST_NOT_FOUND;
    }
    if (!dom_field_in_range(field, value)) {
        return ST_BOUNDS;
    }
    if (!jrn_capture(journal, registry)) {
        return ST_RANGE;
    }
    reg_set_field(registry, rec_id, field, value);
    printf("OK UPDATE rec=R%" PRId64 " field=%s value=%" PRId64 "\n",
           rec_id, field, value);
    return ST_OK;
}

static StatusCode ops_remove(Registry *registry, Journal *journal, const Args *args)
{
    const char *required[] = {"rec"};
    if (!lex_exact(args, required, 1)) {
        return ST_SYNTAX;
    }
    i64 rec_id = 0;
    if (!ops_parse_rec(lex_get(args, "rec"), &rec_id)) {
        return ST_ARG;
    }
    const Record *record = reg_get_record(registry, rec_id);
    if (record == NULL) {
        return ST_NOT_FOUND;
    }
    char athlete_id[DOM_TOKEN_LIMIT + 1];
    strcpy(athlete_id, record->athlete);
    if (!jrn_capture(journal, registry)) {
        return ST_RANGE;
    }
    reg_remove_record(registry, rec_id);
    printf("OK REMOVE rec=R%" PRId64 " athlete=%s\n", rec_id, athlete_id);
    return ST_OK;
}

static StatusCode ops_rollback(Registry *registry, Journal *journal, const Args *args)
{
    const char *required[] = {"steps"};
    if (!lex_exact(args, required, 1)) {
        return ST_SYNTAX;
    }
    i64 steps = 0;
    if (!lex_int(lex_get(args, "steps"), &steps)) {
        return ST_ARG;
    }
    StatusCode status = jrn_check(journal, steps);
    if (status != ST_OK) {
        return status;
    }
    jrn_undo(journal, registry, steps);
    printf("OK ROLLBACK steps=%" PRId64 " history=%d\n", steps, jrn_depth(journal));
    return ST_OK;
}

StatusCode ops_handle(Registry *registry, Journal *journal, const char *command,
                      const Args *args)
{
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(registry, journal, args);
    }
    if (strcmp(command, "LOG") == 0) {
        return ops_log(registry, journal, args);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(registry, journal, args);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(registry, journal, args);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, args);
    }
    return ST_CMD;
}
