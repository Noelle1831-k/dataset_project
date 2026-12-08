#include "common.h"

static const char *const ALL_KEYS[] = {"id", "power", "skill", "time", "tier"};
static const char *const ID_KEYS[] = {"id"};
static const char *const STEP_KEYS[] = {"steps"};

void ops_init(Engine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(Engine *engine) {
    reg_free(&engine->registry);
    jrn_free(&engine->journal);
}

StatusCode ops_register(Engine *engine, const ParsedLine *line) {
    StatusCode status = lex_require_keys(line, ALL_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    const char *raw_id = lex_field_find(line, "id");
    if (raw_id == NULL) {
        return ST_SYNTAX;
    }
    char qid[LEX_MAX_ID + 1];
    status = lex_parse_id(raw_id, qid);
    if (status != ST_OK) {
        return status;
    }
    bool has_power = false, has_skill = false, has_time = false, has_tier = false;
    int64_t power = 0, skill = 0, time_limit = 240, tier = 1;
    if (lex_read_int(line, "power", 0, 999, 0, &has_power, &power) != ST_OK ||
        lex_read_int(line, "skill", 0, 999, 0, &has_skill, &skill) != ST_OK ||
        lex_read_int(line, "time", 1, 240, 240, &has_time, &time_limit) != ST_OK ||
        lex_read_int(line, "tier", 1, 5, 1, &has_tier, &tier) != ST_OK) {
        return ST_BAD_ARG;
    }
    Quest quest;
    status = dom_build_quest(qid, power, skill, time_limit, tier, &quest);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&engine->registry, &quest);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record_add(&engine->journal, qid);
    if (status != ST_OK) {
        reg_remove(&engine->registry, qid, NULL);
        return status;
    }
    printf("OK REGISTER id=%s score=%" PRId64 " grade=%s revision=%zu\n",
           qid, quest.score, quest.grade, jrn_revision(&engine->journal));
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const ParsedLine *line) {
    StatusCode status = lex_require_keys(line, ALL_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    const char *raw_id = lex_field_find(line, "id");
    if (raw_id == NULL) {
        return ST_SYNTAX;
    }
    char qid[LEX_MAX_ID + 1];
    status = lex_parse_id(raw_id, qid);
    if (status != ST_OK) {
        return status;
    }
    bool has_power = false, has_skill = false, has_time = false, has_tier = false;
    int64_t power = 0, skill = 0, time_limit = 0, tier = 0;
    if (lex_read_int(line, "power", 0, 999, 0, &has_power, &power) != ST_OK ||
        lex_read_int(line, "skill", 0, 999, 0, &has_skill, &skill) != ST_OK ||
        lex_read_int(line, "time", 1, 240, 0, &has_time, &time_limit) != ST_OK ||
        lex_read_int(line, "tier", 1, 5, 0, &has_tier, &tier) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!has_power && !has_skill && !has_time && !has_tier) {
        return ST_BAD_ARG;
    }
    int index = reg_find(&engine->registry, qid);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    Quest prior = engine->registry.items[index];
    Quest revised;
    status = dom_revise_quest(&prior, has_power, power, has_skill, skill,
                              has_time, time_limit, has_tier, tier, &revised);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record_modify(&engine->journal, &prior);
    if (status != ST_OK) {
        return status;
    }
    reg_replace(&engine->registry, &revised);
    printf("OK UPDATE id=%s score=%" PRId64 " grade=%s revision=%zu\n",
           qid, revised.score, revised.grade, jrn_revision(&engine->journal));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const ParsedLine *line) {
    StatusCode status = lex_require_keys(line, ID_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *raw_id = lex_field_find(line, "id");
    if (raw_id == NULL) {
        return ST_SYNTAX;
    }
    char qid[LEX_MAX_ID + 1];
    status = lex_parse_id(raw_id, qid);
    if (status != ST_OK) {
        return status;
    }
    Quest removed;
    status = reg_remove(&engine->registry, qid, &removed);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record_delete(&engine->journal, &removed);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REMOVE id=%s remaining=%zu revision=%zu\n",
           qid, reg_count(&engine->registry), jrn_revision(&engine->journal));
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const ParsedLine *line) {
    StatusCode status = lex_require_keys(line, STEP_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    bool present = false;
    int64_t steps = 1;
    status = lex_read_int(line, "steps", 1, 10000, 1, &present, &steps);
    if (status != ST_OK) {
        return status;
    }
    size_t restored = jrn_rollback(&engine->journal, &engine->registry, (size_t)steps);
    printf("OK ROLLBACK steps=%zu revision=%zu restored=%zu\n",
           restored, jrn_revision(&engine->journal), restored);
    return ST_OK;
}
