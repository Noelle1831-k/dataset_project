#include "common.h"

static const char *arg_value(const KeyValue *args, int count,
                             const char *key) {
    int index = 0;
    for (index = 0; index < count; ++index) {
        if (strcmp(args[index].key, key) == 0) {
            return args[index].value;
        }
    }
    return NULL;
}

StatusCode ops_check_keys(const KeyValue *args, int arg_count,
                          const char *const *allowed,
                          const char *const *required, int allowed_count,
                          int required_count, char *error) {
    int index = 0;
    int other = 0;
    for (index = 0; index < arg_count; ++index) {
        bool known = false;
        for (other = 0; other < allowed_count; ++other) {
            if (strcmp(args[index].key, allowed[other]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            strcpy(error, "ERR ARG");
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < required_count; ++index) {
        if (arg_value(args, arg_count, required[index]) == NULL) {
            strcpy(error, "ERR ARG");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static StatusCode commit(Engine *engine, const char *label, char *error) {
    if (jrn_record(&engine->journal, &engine->registry, &engine->parties,
                   label) != ST_OK) {
        strcpy(error, "ERR BOUNDS");
        return ST_BOUNDS;
    }
    return ST_OK;
}

StatusCode ops_engine_init(Engine *engine, char *error) {
    memset(engine, 0, sizeof(*engine));
    if (jrn_init(&engine->journal) != ST_OK) {
        strcpy(error, "ERR BAD_STATE");
        return ST_BAD_ARG;
    }
    if (jrn_record(&engine->journal, &engine->registry, &engine->parties,
                   "init") != ST_OK) {
        jrn_free(&engine->journal);
        strcpy(error, "ERR BAD_STATE");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

void ops_engine_free(Engine *engine) {
    jrn_free(&engine->journal);
}

static StatusCode op_register(Engine *engine, const KeyValue *args, int count,
                              char *output, size_t size, char *error) {
    const char *allowed[] = {"id", "role", "power", "synergy"};
    const char *required[] = {"id", "role", "power", "synergy"};
    const char *id_raw = arg_value(args, count, "id");
    char id[MAX_ID_LEN + 1];
    Hero hero;
    int64_t power = 0;
    int64_t synergy = 0;
    StatusCode status = ops_check_keys(args, count, allowed, required, 4, 4,
                                       error);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_id(id_raw, id, error);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(arg_value(args, count, "power"), 0, 10000, &power,
                            error);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(arg_value(args, count, "synergy"), 0, 10000,
                            &synergy, error);
    if (status != ST_OK) {
        return status;
    }
    status = dom_make_hero(id, arg_value(args, count, "role"), power, synergy,
                           jrn_current(&engine->journal) + 1, &hero, error);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&engine->registry, &hero, error);
    if (status != ST_OK) {
        return status;
    }
    status = commit(engine, "register", error);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, size,
             "OK REGISTER id=%s role=%s power=%" PRId64 " synergy=%" PRId64,
             hero.id, hero.role, hero.power, hero.synergy);
    return ST_OK;
}

static StatusCode op_form(Engine *engine, const KeyValue *args, int count,
                          char *output, size_t size, char *error) {
    const char *allowed[] = {"party", "members"};
    const char *required[] = {"party", "members"};
    const char *party_raw = arg_value(args, count, "party");
    char party_id[MAX_ID_LEN + 1];
    char members[MAX_PARTY_MEMBERS][MAX_ID_LEN + 1];
    Hero heroes[MAX_PARTY_MEMBERS];
    Party party;
    ScoreParts parts;
    int member_count = 0;
    int index = 0;
    StatusCode status = ops_check_keys(args, count, allowed, required, 2, 2,
                                       error);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_id(party_raw, party_id, error);
    if (status != ST_OK) {
        return status;
    }
    if (reg_party_find(&engine->parties, party_id) != NULL) {
        strcpy(error, "ERR DUPLICATE");
        return ST_DUPLICATE;
    }
    status = lex_decode_list(arg_value(args, count, "members"), members,
                             &member_count, error);
    if (status != ST_OK) {
        return status;
    }
    for (index = 0; index < member_count; ++index) {
        const Hero *hero = reg_find_const(&engine->registry, members[index]);
        if (hero == NULL) {
            strcpy(error, "ERR NOT_FOUND");
            return ST_NOT_FOUND;
        }
        heroes[index] = *hero;
    }
    status = dom_make_party(party_id, members, member_count,
                            jrn_current(&engine->journal) + 1, &party, error);
    if (status != ST_OK) {
        return status;
    }
    status = reg_party_add(&engine->parties, &party, error);
    if (status != ST_OK) {
        return status;
    }
    status = commit(engine, "form", error);
    if (status != ST_OK) {
        return status;
    }
    met_score_components(heroes, member_count, &parts);
    snprintf(output, size, "OK FORM party=%s score=%" PRId64 " members=%d",
             party_id, parts.score, member_count);
    return ST_OK;
}

static StatusCode op_update(Engine *engine, const KeyValue *args, int count,
                            char *output, size_t size, char *error) {
    const char *allowed[] = {"id", "power", "synergy"};
    const char *required[] = {"id"};
    const char *power_raw = arg_value(args, count, "power");
    const char *synergy_raw = arg_value(args, count, "synergy");
    const char *id_raw = arg_value(args, count, "id");
    char id[MAX_ID_LEN + 1];
    Hero hero;
    int64_t power = 0;
    int64_t synergy = 0;
    StatusCode status = ops_check_keys(args, count, allowed, required, 3, 1,
                                       error);
    if (status != ST_OK) {
        return status;
    }
    if (power_raw == NULL && synergy_raw == NULL) {
        strcpy(error, "ERR ARG");
        return ST_BAD_ARG;
    }
    status = lex_require_id(id_raw, id, error);
    if (status != ST_OK) {
        return status;
    }
    if (power_raw != NULL) {
        status = lex_decode_int(power_raw, 0, 10000, &power, error);
        if (status != ST_OK) {
            return status;
        }
    }
    if (synergy_raw != NULL) {
        status = lex_decode_int(synergy_raw, 0, 10000, &synergy, error);
        if (status != ST_OK) {
            return status;
        }
    }
    status = reg_update(&engine->registry, id, power_raw != NULL, power,
                        synergy_raw != NULL, synergy, &hero, error);
    if (status != ST_OK) {
        return status;
    }
    status = commit(engine, "update", error);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, size,
             "OK UPDATE id=%s power=%" PRId64 " synergy=%" PRId64, hero.id,
             hero.power, hero.synergy);
    return ST_OK;
}

static StatusCode op_remove(Engine *engine, const KeyValue *args, int count,
                            char *output, size_t size, char *error) {
    const char *allowed[] = {"id"};
    const char *required[] = {"id"};
    char id[MAX_ID_LEN + 1];
    Hero removed;
    int dropped = 0;
    int index = 0;
    StatusCode status = ops_check_keys(args, count, allowed, required, 1, 1,
                                       error);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_id(arg_value(args, count, "id"), id, error);
    if (status != ST_OK) {
        return status;
    }
    status = reg_remove(&engine->registry, id, &removed, error);
    if (status != ST_OK) {
        return status;
    }
    while (index < engine->parties.party_count) {
        Party *party = &engine->parties.parties[index];
        int member = 0;
        bool contains = false;
        for (member = 0; member < party->member_count; ++member) {
            if (strcmp(party->members[member], id) == 0) {
                contains = true;
                break;
            }
        }
        if (contains) {
            reg_party_drop(&engine->parties, index);
            ++dropped;
        } else {
            ++index;
        }
    }
    status = commit(engine, "remove", error);
    if (status != ST_OK) {
        return status;
    }
    snprintf(output, size, "OK REMOVE id=%s parties_dropped=%d", id, dropped);
    return ST_OK;
}

static StatusCode op_evaluate(Engine *engine, const KeyValue *args, int count,
                              char *output, size_t size, char *error) {
    const char *allowed[] = {"party"};
    const char *required[] = {"party"};
    char party_id[MAX_ID_LEN + 1];
    Party *party = NULL;
    Hero heroes[MAX_PARTY_MEMBERS];
    ScoreParts parts;
    int index = 0;
    StatusCode status = ops_check_keys(args, count, allowed, required, 1, 1,
                                       error);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_id(arg_value(args, count, "party"), party_id, error);
    if (status != ST_OK) {
        return status;
    }
    party = reg_party_find(&engine->parties, party_id);
    if (party == NULL) {
        strcpy(error, "ERR NOT_FOUND");
        return ST_NOT_FOUND;
    }
    for (index = 0; index < party->member_count; ++index) {
        const Hero *hero = reg_find_const(&engine->registry,
                                          party->members[index]);
        if (hero == NULL) {
            strcpy(error, "ERR NOT_FOUND");
            return ST_NOT_FOUND;
        }
        heroes[index] = *hero;
    }
    met_score_components(heroes, party->member_count, &parts);
    met_format_eval(output, size, party_id, party->member_count, &parts);
    return ST_OK;
}

static StatusCode op_rollback(Engine *engine, const KeyValue *args, int count,
                              char *output, size_t size, char *error) {
    const char *allowed[] = {"step"};
    const char *required[] = {"step"};
    int64_t target = 0;
    StatusCode status = ops_check_keys(args, count, allowed, required, 1, 1,
                                       error);
    if (status != ST_OK) {
        return status;
    }
    status = lex_decode_int(arg_value(args, count, "step"), 0,
                            jrn_current(&engine->journal), &target, error);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_restore(&engine->journal, target, &engine->registry,
                     &engine->parties)) {
        strcpy(error, "ERR BOUNDS");
        return ST_BOUNDS;
    }
    snprintf(output, size,
             "OK ROLLBACK step=%" PRId64 " heroes=%d parties=%d", target,
             reg_size(&engine->registry), engine->parties.party_count);
    return ST_OK;
}

StatusCode ops_execute(Engine *engine, const char *command,
                       const KeyValue *args, int arg_count, char *output,
                       size_t output_size, char *error) {
    if (strcmp(command, "REGISTER") == 0) {
        return op_register(engine, args, arg_count, output, output_size, error);
    }
    if (strcmp(command, "FORM") == 0) {
        return op_form(engine, args, arg_count, output, output_size, error);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return op_update(engine, args, arg_count, output, output_size, error);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return op_remove(engine, args, arg_count, output, output_size, error);
    }
    if (strcmp(command, "EVAL") == 0) {
        return op_evaluate(engine, args, arg_count, output, output_size, error);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return op_rollback(engine, args, arg_count, output, output_size, error);
    }
    strcpy(error, "ERR UNKNOWN");
    return ST_UNKNOWN;
}
