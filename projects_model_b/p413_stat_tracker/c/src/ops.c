#include "common.h"

static StatusCode ops_keys(const ParsedLine *parsed, const char **allowed,
                           int count)
{
    return lex_check_keys(parsed, allowed, count);
}

StatusCode ops_register(Registry *reg, Journal *journal,
                        const ParsedLine *parsed)
{
    const char *allowed[] = {"id", "name", "sport", "role"};
    const char *raw_id;
    const char *raw_name;
    const char *raw_sport;
    const char *raw_role;
    char pid[ID_CAP];
    char name[NAME_CAP];
    char sport[SPORT_CAP];
    char role[ROLE_CAP];
    Player player;

    if (ops_keys(parsed, allowed, 4) != ST_OK) {
        return ST_BAD_ARG;
    }
    raw_id = lex_get(parsed, "id");
    raw_name = lex_get(parsed, "name");
    raw_sport = lex_get(parsed, "sport");
    raw_role = lex_get(parsed, "role");
    if (raw_id == NULL || raw_name == NULL || raw_sport == NULL || raw_role == NULL) {
        return ST_BAD_ARG;
    }
    if (lex_validate_id(raw_id, pid) != ST_OK ||
        lex_validate_name(raw_name, name) != ST_OK ||
        lex_validate_sport(raw_sport, sport) != ST_OK ||
        lex_validate_role(raw_role, role) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, pid) != NULL) {
        return ST_DUPLICATE;
    }
    dom_make_player(&player, pid, name, sport, role);
    if (jrn_record(journal, "REGISTER", reg) == 0) {
        return ST_OVERFLOW;
    }
    if (!reg_add(reg, &player)) {
        return ST_OVERFLOW;
    }
    printf("OK REGISTER id=%s name=%s sport=%s role=%s score=0\n",
           pid, name, sport, role);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, Journal *journal,
                      const ParsedLine *parsed)
{
    const char *allowed[] = {"id", "name", "role"};
    const char *raw_id;
    const char *raw_name;
    const char *raw_role;
    char pid[ID_CAP];
    Player *player;
    char name[NAME_CAP];
    char role[ROLE_CAP];

    if (ops_keys(parsed, allowed, 3) != ST_OK) {
        return ST_BAD_ARG;
    }
    raw_id = lex_get(parsed, "id");
    raw_name = lex_get(parsed, "name");
    raw_role = lex_get(parsed, "role");
    if (raw_id == NULL || (raw_name == NULL && raw_role == NULL)) {
        return ST_BAD_ARG;
    }
    if (lex_validate_id(raw_id, pid) != ST_OK) {
        return ST_BAD_ARG;
    }
    player = reg_find(reg, pid);
    if (player == NULL) {
        return ST_NOT_FOUND;
    }
    strcpy(name, player->name);
    strcpy(role, player->role);
    if (raw_name != NULL && lex_validate_name(raw_name, name) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (raw_role != NULL && lex_validate_role(raw_role, role) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (jrn_record(journal, "UPDATE", reg) == 0) {
        return ST_OVERFLOW;
    }
    strcpy(player->name, name);
    strcpy(player->role, role);
    printf("OK UPDATE id=%s name=%s role=%s\n", pid, name, role);
    return ST_OK;
}

StatusCode ops_record(Registry *reg, Journal *journal,
                      const ParsedLine *parsed)
{
    const char *allowed[] = {"id", "goals", "assists", "saves"};
    const char *stat_keys[] = {"goals", "assists", "saves"};
    const char *raw_id;
    char pid[ID_CAP];
    Player *player;
    int64_t deltas[3] = {0, 0, 0};
    int index;

    if (ops_keys(parsed, allowed, 4) != ST_OK) {
        return ST_BAD_ARG;
    }
    raw_id = lex_get(parsed, "id");
    if (raw_id == NULL) {
        return ST_BAD_ARG;
    }
    if (lex_validate_id(raw_id, pid) != ST_OK) {
        return ST_BAD_ARG;
    }
    player = reg_find(reg, pid);
    if (player == NULL) {
        return ST_NOT_FOUND;
    }
    for (index = 0; index < 3; ++index) {
        const char *raw = lex_get(parsed, stat_keys[index]);
        if (raw != NULL && lex_uint(raw, 1000000, &deltas[index]) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    if (deltas[0] == 0 && deltas[1] == 0 && deltas[2] == 0) {
        return ST_BAD_ARG;
    }
    if (player->goals + deltas[0] > 1000000 ||
        player->assists + deltas[1] > 1000000 ||
        player->saves + deltas[2] > 1000000) {
        return ST_OVERFLOW;
    }
    if (jrn_record(journal, "RECORD", reg) == 0) {
        return ST_OVERFLOW;
    }
    player->goals += deltas[0];
    player->assists += deltas[1];
    player->saves += deltas[2];
    printf("OK RECORD id=%s goals=%" PRId64 " assists=%" PRId64
           " saves=%" PRId64 " score=%" PRId64 "\n",
           pid, player->goals, player->assists, player->saves,
           dom_score(player));
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal,
                      const ParsedLine *parsed)
{
    const char *allowed[] = {"id"};
    const char *raw_id;
    char pid[ID_CAP];

    if (ops_keys(parsed, allowed, 1) != ST_OK) {
        return ST_BAD_ARG;
    }
    raw_id = lex_get(parsed, "id");
    if (raw_id == NULL || lex_validate_id(raw_id, pid) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_find(reg, pid) == NULL) {
        return ST_NOT_FOUND;
    }
    if (jrn_record(journal, "REMOVE", reg) == 0) {
        return ST_OVERFLOW;
    }
    reg_remove(reg, pid);
    printf("OK REMOVE id=%s\n", pid);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal,
                        const ParsedLine *parsed)
{
    const char *allowed[] = {"steps"};
    const char *raw_steps;
    int64_t steps = 1;
    int seq = 0;
    int players = 0;

    if (ops_keys(parsed, allowed, 1) != ST_OK) {
        return ST_BAD_ARG;
    }
    raw_steps = lex_get(parsed, "steps");
    if (raw_steps != NULL && lex_uint(raw_steps, 10000, &steps) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!jrn_rollback(journal, (int)steps, reg, &seq, &players)) {
        return ST_RANGE;
    }
    printf("OK ROLLBACK steps=%" PRId64 " seq=%d players=%d\n",
           steps, seq, players);
    return ST_OK;
}
