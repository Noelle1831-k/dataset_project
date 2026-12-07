#include "common.h"

static const char *INIT_KEYS[] = {"tower", "dice", "sides", "seed"};
static const char *ROLL_KEYS[] = {"player"};
static const char *INSPECT_KEYS[] = {"id"};
static const char *FILTER_KEYS[] = {"player", "min_total", "max_total", "face"};
static const char *BOARD_KEYS[] = {"top"};
static const char *UNDO_KEYS[] = {"n"};

void ops_init_engine(Engine *engine) {
    memset(engine, 0, sizeof(*engine));
    engine->next_roll = 1;
}

static StatusCode require_state(const Engine *engine) {
    if (!engine->reg.ready) {
        return ST_STATE;
    }
    return ST_OK;
}

StatusCode ops_init(Engine *engine, const Fields *fields, char *out, size_t cap) {
    if (!lex_fields_only(fields, INIT_KEYS, 4)) {
        return ST_BAD_ARG;
    }
    char tower[FIELD_KEY];
    int64_t dice = 0;
    int64_t sides = 0;
    int64_t seed = 0;
    StatusCode status = lex_decode_name(lex_fields_get(fields, "tower"), 24,
                                        tower, sizeof(tower));
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(lex_fields_get(fields, "dice"), 1, MAX_DICE, &dice);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(lex_fields_get(fields, "sides"), 2, MAX_SIDES, &sides);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(lex_fields_get(fields, "seed"), 0, MAX_SEED, &seed);
    if (status != ST_OK) {
        return status;
    }
    Config config = dom_make_config(tower, (int)dice, (int)sides, (int)seed);
    reg_reset(&engine->reg, &config);
    jrn_clear(&engine->jrn);
    engine->sequence = 0;
    engine->next_roll = 1;
    snprintf(out, cap, "OK INIT tower=%s dice=%d sides=%d seed=%d",
             tower, (int)dice, (int)sides, (int)seed);
    return ST_OK;
}

StatusCode ops_roll(Engine *engine, const Fields *fields, char *out, size_t cap) {
    if (!lex_fields_only(fields, ROLL_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    char player[FIELD_KEY];
    StatusCode status = lex_decode_name(lex_fields_get(fields, "player"), 24,
                                        player, sizeof(player));
    if (status != ST_OK) {
        return status;
    }
    status = require_state(engine);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->jrn, &engine->reg, engine->sequence, engine->next_roll);
    engine->sequence += 1;
    int64_t player_id = reg_player_id(&engine->reg, player);
    Roll roll = dom_build_roll(&engine->reg.config, engine->next_roll,
                               player, player_id, engine->sequence);
    if (!reg_add(&engine->reg, &roll)) {
        return ST_RANGE;
    }
    engine->next_roll += 1;
    char csv[FIELD_VALUE];
    dom_csv(&roll, csv, sizeof(csv));
    snprintf(out, cap, "ROLL id=%" PRId64 " player=%s dice=%s total=%" PRId64
             " best=%" PRId64, roll.roll_id, player, csv, roll.total, roll.best);
    return ST_OK;
}

StatusCode ops_inspect(Engine *engine, const Fields *fields, char *out, size_t cap) {
    if (!lex_fields_only(fields, INSPECT_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    int64_t roll_id = 0;
    StatusCode status = lex_decode_int(lex_fields_get(fields, "id"), 1, 1000000, &roll_id);
    if (status != ST_OK) {
        return status;
    }
    status = require_state(engine);
    if (status != ST_OK) {
        return status;
    }
    const Roll *roll = reg_get(&engine->reg, roll_id);
    if (roll == NULL) {
        return ST_NOT_FOUND;
    }
    char csv[FIELD_VALUE];
    dom_csv(roll, csv, sizeof(csv));
    snprintf(out, cap, "INSPECT id=%" PRId64 " player=%s dice=%s total=%" PRId64
             " best=%" PRId64, roll->roll_id, roll->player, csv, roll->total, roll->best);
    return ST_OK;
}

StatusCode ops_filter(Engine *engine, const Fields *fields, char *out, size_t cap) {
    if (!lex_fields_subset(fields, FILTER_KEYS, 4)) {
        return ST_BAD_ARG;
    }
    StatusCode status = require_state(engine);
    if (status != ST_OK) {
        return status;
    }
    char player[FIELD_KEY];
    int has_player = lex_fields_get(fields, "player") != NULL;
    if (has_player) {
        status = lex_decode_name(lex_fields_get(fields, "player"), 24,
                                 player, sizeof(player));
        if (status != ST_OK) {
            return status;
        }
    }
    const char *min_text = lex_fields_get(fields, "min_total");
    const char *max_text = lex_fields_get(fields, "max_total");
    int64_t minimum = 0;
    int64_t maximum = 0;
    status = lex_decode_int(min_text == NULL ? "0" : min_text, 0, 1000000, &minimum);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(max_text == NULL ? "1000000" : max_text, 0, 1000000, &maximum);
    if (status != ST_OK) {
        return status;
    }
    if (minimum > maximum) {
        return ST_RANGE;
    }
    int face_value = 0;
    int *face = NULL;
    if (lex_fields_get(fields, "face") != NULL) {
        int64_t parsed = 0;
        status = lex_decode_int(lex_fields_get(fields, "face"), 1,
                                engine->reg.config.sides, &parsed);
        if (status != ST_OK) {
            return status;
        }
        face_value = (int)parsed;
        if (!dom_valid_face(face_value, engine->reg.config.sides)) {
            return ST_RANGE;
        }
        face = &face_value;
    }
    int chosen[MAX_ROLLS];
    int count = srch_filter(engine->reg.rolls, engine->reg.roll_count,
                            has_player ? player : NULL, has_player,
                            minimum, maximum, face, chosen, MAX_ROLLS);
    size_t used = (size_t)snprintf(out, cap, "FILTER count=%d ids=", count);
    if (count == 0) {
        snprintf(out + used, cap - used, "-");
    }
    for (int at = 0; at < count && used < cap; at++) {
        int written = snprintf(out + used, cap - used,
                               at == 0 ? "%" PRId64 : ",%" PRId64,
                               engine->reg.rolls[chosen[at]].roll_id);
        if (written > 0) {
            used += (size_t)written;
        }
    }
    return ST_OK;
}

StatusCode ops_leaderboard(Engine *engine, const Fields *fields, char *out, size_t cap) {
    if (!lex_fields_only(fields, BOARD_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    int64_t top = 0;
    StatusCode status = lex_decode_int(lex_fields_get(fields, "top"), 1, 10, &top);
    if (status != ST_OK) {
        return status;
    }
    status = require_state(engine);
    if (status != ST_OK) {
        return status;
    }
    int ranked[10];
    int count = srch_rank(engine->reg.rolls, engine->reg.roll_count,
                          (int)top, ranked, 10);
    if (count == 0) {
        snprintf(out, cap, "LEADERBOARD empty");
        return ST_OK;
    }
    size_t used = 0;
    out[0] = '\0';
    for (int at = 0; at < count && used < cap; at++) {
        const Roll *roll = &engine->reg.rolls[ranked[at]];
        int written = snprintf(out + used, cap - used,
                               "%sRANK %d id=%" PRId64 " player=%s total=%" PRId64
                               " best=%" PRId64,
                               at == 0 ? "" : "\n", at + 1, roll->roll_id,
                               roll->player, roll->total, roll->best);
        if (written > 0) {
            used += (size_t)written;
        }
    }
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, const Fields *fields, char *out, size_t cap) {
    if (!lex_fields_only(fields, UNDO_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    int64_t count = 0;
    StatusCode status = lex_decode_int(lex_fields_get(fields, "n"), 1, 4, &count);
    if (status != ST_OK) {
        return status;
    }
    status = require_state(engine);
    if (status != ST_OK) {
        return status;
    }
    if (engine->reg.roll_count == 0) {
        return ST_EMPTY;
    }
    if (count > engine->reg.roll_count) {
        return ST_RANGE;
    }
    Replay replay = jrn_rollback(&engine->jrn, &engine->reg, count);
    engine->sequence = replay.sequence;
    engine->next_roll = replay.next_roll;
    snprintf(out, cap, "UNDO removed=%" PRId64 " active=%d",
             replay.removed, engine->reg.roll_count);
    return ST_OK;
}

StatusCode ops_stats(Engine *engine, const Fields *fields, char *out, size_t cap) {
    if (fields->count > 0) {
        return ST_BAD_ARG;
    }
    StatusCode status = require_state(engine);
    if (status != ST_OK) {
        return status;
    }
    Stats stats = met_compute(engine->reg.rolls, engine->reg.roll_count);
    met_stats_line(&stats, out, cap);
    return ST_OK;
}
