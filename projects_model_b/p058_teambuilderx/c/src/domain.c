#include "common.h"

int64_t dom_train(Athlete *athlete, int64_t delta)
{
    athlete->rating += delta;
    if (athlete->rating > 99) {
        athlete->rating = 99;
    }
    athlete->sessions++;
    return athlete->rating;
}

StatusCode dom_build(char tokens[][MAX_TOKEN], int count, Athlete *athlete)
{
    if (count != 5) {
        return ST_BAD_SYNTAX;
    }
    char ident[MAX_TOKEN];
    StatusCode status = lex_parse_word(tokens[0], 1, 12, ident);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_sport(tokens[1]);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_role(tokens[2]);
    if (status != ST_OK) {
        return status;
    }
    int64_t rating = 0;
    int64_t salary = 0;
    status = lex_parse_int(tokens[3], 1, 99, &rating);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(tokens[4], 0, 50000, &salary);
    if (status != ST_OK) {
        return status;
    }
    snprintf(athlete->ident, sizeof(athlete->ident), "%s", ident);
    snprintf(athlete->sport, sizeof(athlete->sport), "%s", tokens[1]);
    snprintf(athlete->role, sizeof(athlete->role), "%s", tokens[2]);
    athlete->rating = rating;
    athlete->salary = salary;
    athlete->sessions = 0;
    return ST_OK;
}
