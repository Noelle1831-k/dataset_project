#include "common.h"

static const char *const INIT_KEYS[] = {"track", "laps", "limit"};
static const char *const REG_KEYS[] = {"id", "name", "speed", "grip", "fuel"};
static const char *const MOVE_KEYS[] = {"id", "dist", "mode"};
static const char *const UNDO_KEYS[] = {"n"};
static const char *const SCORE_KEYS[] = {"id"};

StatusCode ops_init(Registry *reg, Journal *journal, const FieldMap *fields) {
    char track[TRACK_LEN];
    int64_t laps = 0;
    int64_t limit = 0;
    StatusCode status;
    status = lex_reject_unknown(fields, INIT_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_word_or(fields, "track", 1, 24, "monza", track, TRACK_LEN);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int_or(fields, "laps", 1, 9, 3, &laps);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int_or(fields, "limit", 50, 20000, 900, &limit);
    if (status != ST_OK) {
        return status;
    }
    reg_reset(reg, track, laps, limit);
    jrn_clear(journal);
    printf("OK INIT track=%s laps=%" PRId64 " limit=%" PRId64
           " target=%" PRId64 "\n",
           track, laps, limit, dom_target_distance(&reg->session));
    return ST_OK;
}

StatusCode ops_register(Registry *reg, const FieldMap *fields) {
    char cid[ID_LEN];
    char name[NAME_LEN];
    int64_t speed = 0;
    int64_t grip = 0;
    int64_t fuel = 0;
    Car car;
    StatusCode status;
    status = lex_reject_unknown(fields, REG_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(fields, REG_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_id(fields, "id", 1, 16, cid, ID_LEN);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_word(fields, "name", 1, 16, name, NAME_LEN);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(fields, "speed", 10, 400, &speed);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(fields, "grip", 0, 100, &grip);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(fields, "fuel", 10, 999, &fuel);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_has_session(reg)) {
        return ST_STATE;
    }
    if (reg_find(reg, cid) != NULL) {
        return ST_DUP;
    }
    dom_car_init(&car, cid, name, speed, grip, fuel);
    if (reg_add(reg, &car) < 0) {
        return ST_RANGE;
    }
    printf("OK REGISTER id=%s speed=%" PRId64 " grip=%" PRId64
           " fuel=%" PRId64 "\n",
           cid, speed, grip, fuel);
    return ST_OK;
}

StatusCode ops_move(Registry *reg, Journal *journal, const FieldMap *fields) {
    char cid[ID_LEN];
    char mode[VALUE_LEN];
    int64_t dist = 0;
    int64_t cap = 0;
    int64_t actual = 0;
    int64_t fuel_cost = 0;
    int64_t wear_total = 0;
    int64_t ticks_added = 0;
    int64_t bands = 0;
    Snapshot snap;
    ModeRule rule;
    Car *car;
    StatusCode status;
    status = lex_reject_unknown(fields, MOVE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(fields, MOVE_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_id(fields, "id", 1, 16, cid, ID_LEN);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(fields, "dist", 1, 500, &dist);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_choice(fields, "mode", dom_mode_names(&(int){0}), 3,
                               "normal", mode, VALUE_LEN);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_has_session(reg)) {
        return ST_STATE;
    }
    car = reg_find(reg, cid);
    if (car == NULL) {
        return ST_NOT_FOUND;
    }
    if (!dom_car_active(car)) {
        return ST_STATE;
    }
    rule = dom_mode(mode);
    cap = car->speed * rule.mult / 100;
    actual = dist < cap ? dist : cap;
    fuel_cost = actual * rule.fuel_num / 10;
    if (car->fuel < fuel_cost) {
        snprintf(car->status, STATUS_LEN, "%s", STATUS_OUT_OF_FUEL);
        return ST_FUEL;
    }
    wear_total = car->wear + actual / rule.wear_div;
    if (wear_total >= 100) {
        car->wear = 100;
        snprintf(car->status, STATUS_LEN, "%s", STATUS_WORN);
        return ST_WORN;
    }
    snap = dom_snapshot(car);
    jrn_push(journal, &snap);
    ticks_added = actual * 100 / car->speed + (100 - car->grip) / 5 + rule.lat;
    car->dist += actual;
    car->ticks += ticks_added;
    car->fuel -= fuel_cost;
    car->wear = wear_total;
    car->moves += 1;
    if (actual == cap) {
        car->bonus += rule.bonus;
    }
    bands = car->dist / 250 - snap.dist / 250;
    if (bands > 0) {
        car->bonus += bands * 25;
    }
    if (car->dist >= dom_target_distance(&reg->session)) {
        if (car->ticks <= reg->session.limit) {
            snprintf(car->status, STATUS_LEN, "%s", STATUS_FINISHED);
        } else {
            snprintf(car->status, STATUS_LEN, "%s", STATUS_TIMEOUT);
        }
    }
    reg->session.moves += 1;
    printf("OK MOVE id=%s dist=%" PRId64 " ticks=%" PRId64 " fuel=%" PRId64
           " wear=%" PRId64 " bonus=%" PRId64 " status=%s\n",
           car->cid, actual, ticks_added, car->fuel, car->wear, car->bonus,
           car->status);
    return ST_OK;
}

StatusCode ops_undo(Registry *reg, Journal *journal, const FieldMap *fields) {
    Snapshot picked[MAX_UNDO];
    int picked_count = 0;
    int64_t count = 0;
    int64_t restored = 0;
    int i;
    StatusCode status;
    status = lex_reject_unknown(fields, UNDO_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int_or(fields, "n", 1, 100, 1, &count);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_has_session(reg)) {
        return ST_STATE;
    }
    if (!jrn_take_back(journal, count, picked, MAX_UNDO, &picked_count)) {
        return ST_RANGE;
    }
    for (i = 0; i < picked_count; i += 1) {
        Car *car = reg_find(reg, picked[i].cid);
        if (car != NULL) {
            dom_restore(car, &picked[i]);
            restored += 1;
        }
    }
    reg->session.undos += 1;
    printf("OK UNDO n=%" PRId64 " restored=%" PRId64 "\n", count, restored);
    return ST_OK;
}

StatusCode ops_score(Registry *reg, const FieldMap *fields) {
    char cid[ID_LEN];
    Car *car;
    int64_t value;
    StatusCode status;
    status = lex_reject_unknown(fields, SCORE_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require(fields, SCORE_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_id(fields, "id", 1, 16, cid, ID_LEN);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_has_session(reg)) {
        return ST_STATE;
    }
    car = reg_find(reg, cid);
    if (car == NULL) {
        return ST_NOT_FOUND;
    }
    if (car->moves == 0) {
        return ST_EMPTY;
    }
    value = met_score(car, &reg->session);
    printf("OK SCORE id=%s score=%" PRId64 " dist=%" PRId64
           " ticks=%" PRId64 " bonus=%" PRId64 " wear=%" PRId64 "\n",
           car->cid, value, car->dist, car->ticks, car->bonus, car->wear);
    return ST_OK;
}

StatusCode ops_state(Registry *reg, const FieldMap *fields) {
    StatusCode status = lex_reject_unknown(fields, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_has_session(reg)) {
        return ST_STATE;
    }
    met_state(reg);
    return ST_OK;
}
