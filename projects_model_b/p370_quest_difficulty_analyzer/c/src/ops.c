#include "common.h"

static StatusCode only(const Command *command, const char **allowed, int allowed_count,
                       const char **required, int required_count)
{
    for (int i = 0; i < required_count; ++i) {
        if (cmd_field(command, required[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    for (int i = 0; i < command->field_count; ++i) {
        bool known = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(command->fields[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

void ops_init(Engine *engine)
{
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_register(Engine *engine, const Command *command)
{
    const char *allowed[] = {"id", "tier", "enemy", "skills", "time"};
    StatusCode status = only(command, allowed, 5, allowed, 5);
    if (status != ST_OK) {
        return status;
    }
    Quest quest;
    status = dom_build(command, &quest);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&engine->registry, &quest);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->journal, "register", NULL, &quest);
    printf("OK REGISTERED id=%s score=%d band=%s alert=%s\n",
           quest.id, dom_score(&quest), dom_band(&quest), dom_alert(&quest));
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const Command *command)
{
    const char *allowed[] = {"id", "tier", "enemy", "skills", "time"};
    StatusCode status = only(command, allowed, 5, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *stats[] = {"tier", "enemy", "skills", "time"};
    bool changed = false;
    for (int i = 0; i < 4; ++i) {
        if (cmd_field(command, stats[i]) != NULL) {
            changed = true;
        }
    }
    if (!changed) {
        return ST_BAD_ARG;
    }
    const Field *id_field = cmd_field(command, "id");
    int index = reg_find(&engine->registry, id_field->value);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    Quest before = engine->registry.items[index];
    Quest after;
    status = dom_changed(&before, command, &after);
    if (status != ST_OK) {
        return status;
    }
    engine->registry.items[index] = after;
    jrn_record(&engine->journal, "update", &before, &after);
    printf("OK UPDATED id=%s score=%d band=%s alert=%s\n",
           after.id, dom_score(&after), dom_band(&after), dom_alert(&after));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Command *command)
{
    const char *allowed[] = {"id"};
    StatusCode status = only(command, allowed, 1, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    const Field *id_field = cmd_field(command, "id");
    int index = reg_find(&engine->registry, id_field->value);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    Quest removed;
    status = reg_remove(&engine->registry, index, &removed);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->journal, "remove", &removed, NULL);
    printf("OK REMOVED id=%s\n", removed.id);
    return ST_OK;
}

StatusCode ops_filter(Engine *engine, const Command *command)
{
    const char *allowed[] = {"id", "tier", "min", "max", "sort", "order", "top"};
    StatusCode status = only(command, allowed, 7, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    Quest rows[MAX_QUESTS];
    int count = 0;
    status = srch_filter(&engine->registry, command, rows, &count);
    if (status != ST_OK) {
        return status;
    }
    met_render_quests(rows, count, "FILTER");
    return ST_OK;
}

StatusCode ops_leaderboard(Engine *engine, const Command *command)
{
    const char *allowed[] = {"k"};
    StatusCode status = only(command, allowed, 1, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t k = 0;
    if (!lex_parse_int(cmd_field(command, "k")->value, &k)) {
        return ST_BAD_ARG;
    }
    if (k < 1 || k > 100) {
        return ST_RANGE;
    }
    Quest rows[MAX_QUESTS];
    int count = 0;
    status = srch_leaderboard(&engine->registry, (int)k, rows, &count);
    if (status != ST_OK) {
        return status;
    }
    return met_render_leaderboard(rows, count);
}

StatusCode ops_rollback(Engine *engine, const Command *command)
{
    const char *allowed[] = {"n"};
    StatusCode status = only(command, allowed, 1, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t n = 0;
    if (!lex_parse_int(cmd_field(command, "n")->value, &n)) {
        return ST_BAD_ARG;
    }
    if (n < 1 || n > 50) {
        return ST_RANGE;
    }
    int reverted = jrn_rollback(&engine->journal, &engine->registry, (int)n);
    printf("OK ROLLBACK reverted=%d remaining=%d\n", reverted, jrn_size(&engine->journal));
    return ST_OK;
}

StatusCode ops_execute(Engine *engine, const Command *command)
{
    if (strcmp(command->command, "REGISTER") == 0) {
        return ops_register(engine, command);
    }
    if (strcmp(command->command, "UPDATE") == 0) {
        return ops_update(engine, command);
    }
    if (strcmp(command->command, "REMOVE") == 0) {
        return ops_remove(engine, command);
    }
    if (strcmp(command->command, "FILTER") == 0) {
        return ops_filter(engine, command);
    }
    if (strcmp(command->command, "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, command);
    }
    if (strcmp(command->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, command);
    }
    return ST_SYNTAX;
}
