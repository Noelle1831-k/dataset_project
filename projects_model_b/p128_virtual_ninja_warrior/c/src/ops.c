#include "common.h"

static Status parse_arity(size_t actual, size_t expected)
{
    return lex_require_arity(actual, expected);
}

static void print_move_alerts(const Ninja *ninja, int before_rank)
{
    if (dom_tier_rank(ninja->score) > before_rank) {
        printf("ALERT PROMOTED id=%s tier=%s\n", ninja->id, dom_tier_for(ninja->score));
    }
    if (ninja->stamina <= 10) {
        printf("ALERT STAMINA_LOW id=%s\n", ninja->id);
    }
    if (ninja->hp > 0 && ninja->hp <= 20) {
        printf("ALERT HP_LOW id=%s\n", ninja->id);
    }
    if (ninja->hp == 0) {
        printf("ALERT DOWN id=%s\n", ninja->id);
    }
}

void ops_init(OpsContext *ops)
{
    if (ops == NULL) {
        return;
    }
    reg_init(&ops->registry);
    jrn_init(&ops->journal);
}

Status ops_register(OpsContext *ops, char **args, size_t argc)
{
    Ninja fresh;
    char id[ID_CAP];
    char name[NAME_CAP];
    int64_t hp;
    int64_t stamina;
    int64_t stealth;
    Status status;

    status = parse_arity(argc, 5);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_ident(args[0], ID_MAX, id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_ident(args[1], NINJA_NAME_MAX, name, sizeof(name));
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(args[2], 1, 100, &hp);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(args[3], 0, 100, &stamina);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(args[4], 0, 100, &stealth);
    if (status != ST_OK) {
        return status;
    }
    dom_init(&fresh, id, name, (int)hp, (int)stamina, (int)stealth);
    if (!reg_add(&ops->registry, &fresh)) {
        return ST_EXISTS;
    }
    jrn_record_add(&ops->journal, id);
    printf("OK REGISTER id=%s name=%s hp=%d stamina=%d stealth=%d\n",
           id, name, (int)hp, (int)stamina, (int)stealth);
    return ST_OK;
}

Status ops_update(OpsContext *ops, char **args, size_t argc)
{
    Ninja *found;
    Ninja before;
    char id[ID_CAP];
    int64_t hp;
    int64_t stamina;
    int64_t stealth;
    Status status;

    status = parse_arity(argc, 4);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_ident(args[0], ID_MAX, id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(args[1], 0, 100, &hp);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(args[2], 0, 100, &stamina);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(args[3], 0, 100, &stealth);
    if (status != ST_OK) {
        return status;
    }
    found = reg_find(&ops->registry, id);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    dom_clone(&before, found);
    jrn_record_restore(&ops->journal, &before);
    found->hp = (int)hp;
    found->stamina = (int)stamina;
    found->stealth = (int)stealth;
    dom_refresh_state(found);
    printf("OK UPDATE id=%s hp=%d stamina=%d stealth=%d status=%s\n",
           id, (int)hp, (int)stamina, (int)stealth, dom_state_name(found->state));
    return ST_OK;
}

Status ops_remove(OpsContext *ops, char **args, size_t argc)
{
    Ninja *found;
    Ninja before;
    char id[ID_CAP];
    Status status;

    status = parse_arity(argc, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_ident(args[0], ID_MAX, id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    found = reg_find(&ops->registry, id);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    dom_clone(&before, found);
    reg_remove(&ops->registry, id);
    jrn_record_restore(&ops->journal, &before);
    printf("OK REMOVE id=%s\n", id);
    return ST_OK;
}

Status ops_move(OpsContext *ops, char **args, size_t argc)
{
    Ninja *found;
    Ninja before;
    char id[ID_CAP];
    int64_t distance;
    int64_t cost;
    int64_t before_rank;
    Status status;

    status = parse_arity(argc, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_ident(args[0], ID_MAX, id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(args[1], 1, 1000, &distance);
    if (status != ST_OK) {
        return status;
    }
    found = reg_find(&ops->registry, id);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    if (found->hp <= 0) {
        return ST_DOWN;
    }
    cost = (distance + 4) / 5;
    if ((int64_t)found->stamina < cost) {
        return ST_NO_STAMINA;
    }
    before_rank = dom_tier_rank(found->score);
    dom_clone(&before, found);
    jrn_record_restore(&ops->journal, &before);
    found->stamina -= (int)cost;
    found->hp -= (int)(distance / 50);
    if (found->hp < 0) {
        found->hp = 0;
    }
    found->score += distance * 2 + found->stealth / 10;
    found->missions += 1;
    dom_refresh_state(found);
    printf("OK MOVE id=%s score=%" PRId64 " hp=%d stamina=%d missions=%" PRId64 "\n",
           id, found->score, found->hp, found->stamina, found->missions);
    print_move_alerts(found, (int)before_rank);
    return ST_OK;
}

Status ops_rollback(OpsContext *ops, char **args, size_t argc)
{
    int64_t steps;
    int64_t done = 0;
    Status status;

    status = parse_arity(argc, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_int(args[0], 1, 1000, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_rollback(&ops->journal, &ops->registry, steps, &done);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK steps=%" PRId64 " remaining=%zu\n", done, jrn_depth(&ops->journal));
    return ST_OK;
}
