#include "common.h"

StatusCode ops_register(Registry *reg, char **tokens, int ntok, Lines *out)
{
    Car car;
    int64_t top = 0;
    int64_t accel = 0;
    int64_t grip = 0;

    if (ntok != 5) {
        err_add(out, "ERR BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(tokens[1])) {
        err_add(out, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    if (!lex_decode_bounded(tokens[2], 100, 400, &top) ||
        !lex_decode_bounded(tokens[3], 1, 100, &accel) ||
        !lex_decode_bounded(tokens[4], 1, 100, &grip)) {
        err_add(out, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    car = dom_build_car(tokens[1], top, accel, grip);
    if (!reg_add_car(reg, &car)) {
        err_add(out, "ERR DUP_ID");
        return ST_BAD_ARG;
    }
    lines_add(out, "OK CAR %s %" PRId64 " %" PRId64 " %" PRId64, car.id, top, accel, grip);
    return ST_OK;
}

StatusCode ops_race(Registry *reg, char **tokens, int ntok, Lines *out)
{
    Race race;
    char *roster[MAX_CSV];
    int64_t laps = 0;
    int64_t track = 0;
    int roster_count;
    int index;

    if (ntok != 5) {
        err_add(out, "ERR BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(tokens[1])) {
        err_add(out, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    if (!lex_decode_bounded(tokens[2], 1, 20, &laps) ||
        !lex_decode_bounded(tokens[3], 100, 5000, &track)) {
        err_add(out, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    roster_count = lex_split_csv(tokens[4], roster, MAX_CSV);
    if (roster_count <= 0 || roster_count > MAX_ENTRANTS) {
        err_add(out, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    memset(&race, 0, sizeof(race));
    strncpy(race.id, tokens[1], (size_t)ID_MAX);
    race.laps = laps;
    race.track = track;
    for (index = 0; index < roster_count; index++) {
        Car *car;
        Entrant row;
        int seen;
        if (!lex_valid_id(roster[index]) || !reg_has_car(reg, roster[index])) {
            err_add(out, "ERR BAD_ARG");
            return ST_BAD_ARG;
        }
        car = reg_find_car(reg, roster[index]);
        row = dom_build_entrant(car);
        for (seen = 0; seen < race.entrant_count; seen++) {
            if (strcmp(race.entrants[seen].id, row.id) == 0) {
                err_add(out, "ERR BAD_ARG");
                return ST_BAD_ARG;
            }
        }
        race.entrants[race.entrant_count] = row;
        strncpy(race.order[race.order_count], row.id, (size_t)ID_MAX);
        race.entrant_count++;
        race.order_count++;
    }
    if (!reg_add_race(reg, &race)) {
        err_add(out, "ERR DUP_ID");
        return ST_BAD_ARG;
    }
    lines_add(out, "OK RACE %s %" PRId64 " %" PRId64 " %d",
              race.id, race.laps, race.track, race.entrant_count);
    return ST_OK;
}

StatusCode ops_shift(Registry *reg, Journal *jrn, char **tokens, int ntok, Lines *out)
{
    Race *race;
    Entrant *row;
    Advance next;
    int64_t gear = 0;
    int64_t laps;

    if (ntok != 4) {
        err_add(out, "ERR BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    race = reg_find_race(reg, tokens[1]);
    if (race == NULL) {
        err_add(out, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (!lex_valid_id(tokens[2])) {
        err_add(out, "ERR BAD_ARG");
        return ST_BAD_ARG;
    }
    if (!lex_decode_int(tokens[3], &gear) || gear < 1 || gear > 8) {
        err_add(out, "ERR BAD_GEAR");
        return ST_BAD_ARG;
    }
    row = reg_entrant(race, tokens[2]);
    if (row == NULL) {
        err_add(out, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (row->finished) {
        err_add(out, "ERR RACE_OVER");
        return ST_BAD_ARG;
    }
    jrn_record(jrn, race->id, row->id, race->tick, race);
    next = dom_advance(row, gear);
    row->speed = next.speed;
    row->dist = next.dist;
    row->gear = next.gear;
    race->tick++;
    row->tick = race->tick;
    laps = dom_laps_for(next.dist, race->track);
    row->laps = laps < race->laps ? laps : race->laps;
    if (laps >= race->laps) {
        row->finished = 1;
    }
    lines_add(out, "TICK %" PRId64 " %s %" PRId64 " %" PRId64 " %" PRId64,
              race->tick, row->id, next.speed, next.gear, next.dist);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *jrn, char **tokens, int ntok, Lines *out)
{
    Race *race;
    JournalEntry entry;
    int index;

    if (ntok != 2) {
        err_add(out, "ERR BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    race = reg_find_race(reg, tokens[1]);
    if (race == NULL) {
        err_add(out, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (!jrn_rewind(jrn, race->id, &entry)) {
        err_add(out, "ERR NO_HISTORY");
        return ST_BAD_ARG;
    }
    for (index = 0; index < entry.entrant_count; index++) {
        race->entrants[index] = entry.entrants[index];
    }
    race->entrant_count = entry.entrant_count;
    race->tick = entry.tick;
    lines_add(out, "ROLLBACK %s %" PRId64 " %s", race->id, entry.tick, entry.car);
    return ST_OK;
}
