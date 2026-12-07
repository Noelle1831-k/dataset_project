#include "common.h"

static const char *const REG_KEYS[] = {"id", "hp", "power", "armor"};
static const char *const REG_ALL[] = {"id", "hp", "power", "armor", "cell"};
static const char *const MOVE_KEYS[] = {"id", "dir", "steps"};
static const char *const ENGAGE_KEYS[] = {"id", "threat", "kind"};
static const char *const UPGRADE_KEYS[] = {"id", "power", "armor"};

static StatusCode live_hero(Registry *reg, const Command *cmd, int *index) {
    char hero_id[ID_LIMIT + 1];
    StatusCode status = lex_parse_id(lex_get(cmd, "id"), hero_id, sizeof(hero_id));
    if (status != ST_OK) {
        return status;
    }
    *index = reg_find(reg, hero_id);
    if (*index < 0) {
        return ST_NO_HERO;
    }
    if (reg->heroes[*index].fallen) {
        return ST_HERO_FALLEN;
    }
    return ST_OK;
}

StatusCode ops_register(Registry *reg, Journal *journal, const Command *cmd, char *out, size_t cap) {
    char hero_id[ID_LIMIT + 1];
    Hero hero;
    const Param *cell_param;
    int64_t hp = 0;
    int64_t power = 0;
    int64_t armor = 0;
    int64_t cell = 0;
    StatusCode status = lex_require(cmd, REG_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_extra(cmd, REG_ALL, 5);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_id(lex_get(cmd, "id"), hero_id, sizeof(hero_id));
    if (status != ST_OK) {
        return status;
    }
    if (reg_has(reg, hero_id)) {
        return ST_DUP_ID;
    }
    status = lex_parse_uint(lex_get(cmd, "hp"), 1, 999, &hp);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(lex_get(cmd, "power"), 1, 999, &power);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(lex_get(cmd, "armor"), 0, 999, &armor);
    if (status != ST_OK) {
        return status;
    }
    cell_param = lex_get(cmd, "cell");
    if (cell_param != NULL) {
        status = lex_parse_uint(cell_param, 0, 99, &cell);
        if (status != ST_OK) {
            return status;
        }
    }
    if (reg->count >= MAX_HEROES) {
        return ST_RANGE;
    }
    jrn_record(journal, "REGISTER", reg);
    dom_make_hero(&hero, hero_id, hp, power, armor, cell);
    reg_add(reg, &hero);
    snprintf(out, cap, "OK REGISTER id=%s cell=%lld hp=%lld", hero_id, (long long)cell, (long long)hp);
    return ST_OK;
}

StatusCode ops_move(Registry *reg, Journal *journal, const Command *cmd, char *out, size_t cap) {
    const Param *dir_param;
    char direction;
    int index = -1;
    int64_t steps = 0;
    int64_t floor;
    int64_t room;
    StatusCode status = lex_require(cmd, MOVE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_extra(cmd, MOVE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = live_hero(reg, cmd, &index);
    if (status != ST_OK) {
        return status;
    }
    dir_param = lex_get(cmd, "dir");
    if (dir_param->raw_len != 1) {
        return ST_BAD_ARG;
    }
    direction = (char)toupper((unsigned char)dir_param->value[0]);
    if (direction != 'N' && direction != 'S' && direction != 'E' && direction != 'W') {
        return ST_BAD_ARG;
    }
    status = lex_parse_uint(lex_get(cmd, "steps"), 1, 9, &steps);
    if (status != ST_OK) {
        return status;
    }
    floor = reg->heroes[index].cell / GRID_SIZE;
    room = reg->heroes[index].cell % GRID_SIZE;
    if (direction == 'N') {
        floor -= steps;
    } else if (direction == 'S') {
        floor += steps;
    } else if (direction == 'W') {
        room -= steps;
    } else {
        room += steps;
    }
    if (floor < 0 || floor >= GRID_SIZE || room < 0 || room >= GRID_SIZE) {
        return ST_WALL;
    }
    jrn_record(journal, "MOVE", reg);
    reg->heroes[index].cell = floor * GRID_SIZE + room;
    reg->heroes[index].moves += 1;
    snprintf(out, cap, "OK MOVE id=%s cell=%lld floor=%lld room=%lld", reg->heroes[index].id,
             (long long)reg->heroes[index].cell, (long long)floor, (long long)room);
    return ST_OK;
}

StatusCode ops_engage(Registry *reg, Journal *journal, const Command *cmd, char *out, size_t cap) {
    char kind_name[PARAM_VALUE];
    int index = -1;
    int64_t threat = 0;
    int64_t mult_bp = 0;
    int64_t damage;
    size_t kind_len = 0;
    StatusCode status = lex_require(cmd, ENGAGE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_extra(cmd, ENGAGE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = live_hero(reg, cmd, &index);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(lex_get(cmd, "threat"), 1, 99, &threat);
    if (status != ST_OK) {
        return status;
    }
    kind_len = lex_get(cmd, "kind")->raw_len;
    if (kind_len >= sizeof(kind_name)) {
        kind_len = sizeof(kind_name) - 1;
    }
    for (size_t i = 0; i < kind_len; i++) {
        kind_name[i] = (char)tolower((unsigned char)lex_get(cmd, "kind")->value[i]);
    }
    kind_name[kind_len] = '\0';
    if (!dom_kind_mult(kind_name, &mult_bp)) {
        return ST_BAD_ARG;
    }
    damage = threat * mult_bp / 10000 - reg->heroes[index].armor;
    if (damage < 1) {
        damage = 1;
    }
    jrn_record(journal, "ENGAGE", reg);
    reg->heroes[index].hp -= damage;
    if (reg->heroes[index].hp < 0) {
        reg->heroes[index].hp = 0;
    }
    reg->heroes[index].kills += 1;
    reg->heroes[index].score += threat * 10 + reg->heroes[index].power;
    if (reg->heroes[index].hp == 0) {
        reg->heroes[index].fallen = 1;
    }
    snprintf(out, cap, "OK ENGAGE id=%s damage=%lld hp=%lld kills=%lld score=%lld status=%s",
             reg->heroes[index].id, (long long)damage, (long long)reg->heroes[index].hp,
             (long long)reg->heroes[index].kills, (long long)reg->heroes[index].score,
             dom_status_name(reg->heroes[index].fallen));
    return ST_OK;
}

StatusCode ops_upgrade(Registry *reg, Journal *journal, const Command *cmd, char *out, size_t cap) {
    Hero *hero;
    int index = -1;
    int64_t power_delta = 0;
    int64_t armor_delta = 0;
    int64_t cost;
    StatusCode status = lex_require(cmd, UPGRADE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_extra(cmd, UPGRADE_KEYS, 3);
    if (status != ST_OK) {
        return status;
    }
    status = live_hero(reg, cmd, &index);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(lex_get(cmd, "power"), 0, 50, &power_delta);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(lex_get(cmd, "armor"), 0, 50, &armor_delta);
    if (status != ST_OK) {
        return status;
    }
    if (power_delta + armor_delta < 1) {
        return ST_BAD_ARG;
    }
    hero = reg_at(reg, index);
    cost = power_delta * 3 + armor_delta * 2;
    if (hero->score < cost) {
        return ST_INSUFFICIENT;
    }
    jrn_record(journal, "UPGRADE", reg);
    hero->power = (hero->power + power_delta > 999) ? 999 : hero->power + power_delta;
    hero->armor = (hero->armor + armor_delta > 999) ? 999 : hero->armor + armor_delta;
    hero->score -= cost;
    snprintf(out, cap, "OK UPGRADE id=%s power=%lld armor=%lld score=%lld", hero->id,
             (long long)hero->power, (long long)hero->armor, (long long)hero->score);
    return ST_OK;
}
