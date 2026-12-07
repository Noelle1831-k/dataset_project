#include "common.h"

void eng_init(Engine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

StatusCode eng_register(Engine *engine, const Parsed *parsed, char *out, size_t cap) {
    Player player;
    StatusCode status = dom_parse_register(parsed, &player);
    if (status != ST_OK) {
        return status;
    }
    if (reg_has(engine->registry, player.id)) {
        return err_status(ST_DUPLICATE, "id=%s", player.id);
    }
    if (!jrn_capture(engine->journal, engine->registry) ||
        !reg_add(engine->registry, &player)) {
        return err_status(ST_BAD_ARG, "capacity");
    }
    snprintf(out, cap, "OK REGISTER id=%s players=%d", player.id,
             engine->registry->count);
    return ST_OK;
}

StatusCode eng_record(Engine *engine, const Parsed *parsed, char *out, size_t cap) {
    RecordValues values;
    StatusCode status = dom_parse_record(parsed, &values);
    if (status != ST_OK) {
        return status;
    }
    Player *player = reg_find(engine->registry, values.id);
    if (player == NULL) {
        return err_status(ST_NOT_FOUND, "id=%s", values.id);
    }
    if (!jrn_capture(engine->journal, engine->registry)) {
        return err_status(ST_BAD_ARG, "capacity");
    }
    player->games++;
    player->points += values.points;
    player->assists += values.assists;
    player->minutes += values.minutes;
    if (strcmp(values.result, "win") == 0) {
        player->wins++;
    } else if (strcmp(values.result, "draw") == 0) {
        player->draws++;
    }
    snprintf(out, cap,
             "OK RECORD id=%s games=%" PRId64 " wins=%" PRId64 " points=%" PRId64
             " assists=%" PRId64 " minutes=%" PRId64,
             player->id, player->games, player->wins, player->points,
             player->assists, player->minutes);
    return ST_OK;
}

StatusCode eng_update(Engine *engine, const Parsed *parsed, char *out, size_t cap) {
    UpdateValues values;
    StatusCode status = dom_parse_update(parsed, &values);
    if (status != ST_OK) {
        return status;
    }
    Player *player = reg_find(engine->registry, values.id);
    if (player == NULL) {
        return err_status(ST_NOT_FOUND, "id=%s", values.id);
    }
    if (!jrn_capture(engine->journal, engine->registry)) {
        return err_status(ST_BAD_ARG, "capacity");
    }
    if (values.has_name) {
        memcpy(player->name, values.name, sizeof(player->name));
    }
    if (values.has_team) {
        memcpy(player->team, values.team, sizeof(player->team));
    }
    if (values.has_rating) {
        player->rating = values.rating;
    }
    snprintf(out, cap, "OK UPDATE id=%s name=%s team=%s rating=%" PRId64,
             player->id, player->name, player->team, player->rating);
    return ST_OK;
}

StatusCode eng_remove(Engine *engine, const Parsed *parsed, char *out, size_t cap) {
    static const char *required[] = {"id"};
    static const char *allowed[] = {"id"};
    StatusCode status = lex_require(parsed, required, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_unknown(parsed, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    char id[ID_SIZE];
    status = lex_ident(lex_get(parsed, "id"), "id", ID_SIZE - 1, id);
    if (status != ST_OK) {
        return status;
    }
    if (!reg_has(engine->registry, id)) {
        return err_status(ST_NOT_FOUND, "id=%s", id);
    }
    if (!jrn_capture(engine->journal, engine->registry)) {
        return err_status(ST_BAD_ARG, "capacity");
    }
    reg_remove(engine->registry, id);
    snprintf(out, cap, "OK REMOVE id=%s players=%d", id, engine->registry->count);
    return ST_OK;
}

StatusCode eng_rollback(Engine *engine, const Parsed *parsed, char *out, size_t cap) {
    static const char *required[] = {"steps"};
    static const char *allowed[] = {"steps"};
    StatusCode status = lex_require(parsed, required, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_unknown(parsed, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps;
    status = lex_parse_int(lex_get(parsed, "steps"), 0, 1000, "steps", &steps);
    if (status != ST_OK) {
        return status;
    }
    int remaining = 0;
    status = jrn_rewind(engine->journal, engine->registry, steps, &remaining);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " history=%d", steps, remaining);
    return ST_OK;
}
