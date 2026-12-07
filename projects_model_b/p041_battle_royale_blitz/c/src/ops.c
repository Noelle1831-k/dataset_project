#include "common.h"

static const char *const INIT_KEYS[] = {"size", "zone", NULL};
static const char *const REGISTER_KEYS[] = {
    "id", "hp", "armor", "weapon", "team", "x", "y", "kits", NULL
};
static const char *const ACT_KEYS[] = {"id", "action", "dx", "dy", "target", NULL};
static const char *const MOVE_KEYS[] = {"id", "action", "dx", "dy", NULL};
static const char *const ATTACK_KEYS[] = {"id", "action", "target", NULL};
static const char *const SIMPLE_ACT_KEYS[] = {"id", "action", NULL};
static const char *const ZONE_KEYS[] = {"radius", "damage", NULL};
static const char *const ROLLBACK_KEYS[] = {"steps", NULL};

static void take_snapshot(const Engine *engine, Snapshot *state) {
    state->tick = engine->tick;
    state->size = engine->size;
    state->radius = engine->radius;
    state->count = engine->registry.count;
    memcpy(state->players, engine->registry.players,
           sizeof(Player) * (size_t)state->count);
}

static void restore_snapshot(Engine *engine, const Snapshot *state) {
    engine->tick = state->tick;
    engine->size = state->size;
    engine->radius = state->radius;
    reg_replace(&engine->registry, state->players, state->count);
    engine->initialized = true;
}

static StatusCode move_player(Engine *engine, Player *player, const Command *command,
                              Output *out) {
    int64_t dx, dy, nx, ny;
    Snapshot state;
    StatusCode status = lex_ensure(command, MOVE_KEYS);
    if (status != ST_OK) return status;
    status = lex_int(command, "dx", false, 0, &dx);
    if (status != ST_OK) return status;
    status = lex_int(command, "dy", false, 0, &dy);
    if (status != ST_OK) return status;
    if (dx == 0 && dy == 0) return ST_BAD_ARG;
    nx = player->x + dx;
    ny = player->y + dy;
    if (llabs(nx) > engine->size || llabs(ny) > engine->size) return ST_RANGE;
    take_snapshot(engine, &state);
    jrn_record(&engine->journal, &state);
    player->x = nx;
    player->y = ny;
    engine->tick += 1;
    out_add(out, "OK ACT id=%s action=move x=%" PRId64 " y=%" PRId64
            " dist=%" PRId64 " tick=%" PRId64,
            player->id, nx, ny, llabs(dx) + llabs(dy), engine->tick);
    return ST_OK;
}

static StatusCode attack_player(Engine *engine, Player *player, const Command *command,
                                Output *out) {
    const char *target_id;
    Player *target;
    int weapon_range, weapon_damage;
    int64_t distance, absorbed, hp_loss, killed = 0;
    Snapshot state;
    StatusCode status = lex_ensure(command, ATTACK_KEYS);
    if (status != ST_OK) return status;
    status = lex_text(command, "target", true, NULL, &target_id);
    if (status != ST_OK) return status;
    target = reg_find(&engine->registry, target_id);
    if (target == NULL) return ST_NOT_FOUND;
    if (target == player) return ST_BAD_ARG;
    if (!dom_alive(target)) return ST_DEAD;
    if (strcmp(player->team, target->team) == 0 &&
        strcmp(player->team, "solo") != 0) return ST_TEAM;
    dom_weapon(player->weapon, &weapon_range, &weapon_damage);
    distance = dom_distance(player, target);
    take_snapshot(engine, &state);
    jrn_record(&engine->journal, &state);
    engine->tick += 1;
    if (distance > weapon_range) {
        out_add(out, "OK ACT id=%s action=attack target=%s hit=0 distance=%" PRId64
                " damage=0 hp=%" PRId64 " killed=0 tick=%" PRId64,
                player->id, target->id, distance, target->hp, engine->tick);
        return ST_OK;
    }
    absorbed = target->armor < weapon_damage * 35LL / 100 ?
               target->armor : weapon_damage * 35LL / 100;
    hp_loss = weapon_damage - absorbed;
    target->armor -= target->armor < weapon_damage / 2 ?
                     target->armor : weapon_damage / 2;
    target->hp -= hp_loss;
    if (target->hp < 0) target->hp = 0;
    if (target->hp == 0) {
        target->deaths += 1;
        player->kills += 1;
        killed = 1;
    }
    out_add(out, "OK ACT id=%s action=attack target=%s hit=1 distance=%" PRId64
            " damage=%" PRId64 " hp=%" PRId64 " killed=%" PRId64 " tick=%" PRId64,
            player->id, target->id, distance, hp_loss, target->hp, killed,
            engine->tick);
    return ST_OK;
}

static StatusCode heal_player(Engine *engine, Player *player, const Command *command,
                              Output *out) {
    Snapshot state;
    StatusCode status = lex_ensure(command, SIMPLE_ACT_KEYS);
    if (status != ST_OK) return status;
    if (player->kits <= 0) return ST_EMPTY;
    if (player->hp >= 150) return ST_FULL;
    take_snapshot(engine, &state);
    jrn_record(&engine->journal, &state);
    player->kits -= 1;
    player->hp = player->hp + 25 > 150 ? 150 : player->hp + 25;
    engine->tick += 1;
    out_add(out, "OK ACT id=%s action=heal hp=%" PRId64 " kits=%" PRId64
            " tick=%" PRId64, player->id, player->hp, player->kits, engine->tick);
    return ST_OK;
}

static StatusCode retire_player(Engine *engine, Player *player, const Command *command,
                                Output *out) {
    char id[ID_MAX];
    Snapshot state;
    StatusCode status = lex_ensure(command, SIMPLE_ACT_KEYS);
    if (status != ST_OK) return status;
    take_snapshot(engine, &state);
    jrn_record(&engine->journal, &state);
    strncpy(id, player->id, ID_MAX - 1);
    id[ID_MAX - 1] = '\0';
    reg_remove(&engine->registry, id);
    engine->tick += 1;
    out_add(out, "OK ACT id=%s action=retire removed=1 alive=%d tick=%" PRId64,
            id, reg_alive_count(&engine->registry), engine->tick);
    return ST_OK;
}

StatusCode ops_init(Engine *engine, const Command *command, Output *out) {
    int64_t size, zone;
    StatusCode status = lex_ensure(command, INIT_KEYS);
    out_reset(out);
    if (status != ST_OK) return status;
    status = lex_int(command, "size", false, 100, &size);
    if (status != ST_OK) return status;
    status = lex_int(command, "zone", false, size, &zone);
    if (status != ST_OK) return status;
    if (size < 50 || size > 1000 || zone < 1 || zone > size) return ST_BAD_ARG;
    reg_reset(&engine->registry);
    jrn_clear(&engine->journal);
    engine->tick = 0;
    engine->size = size;
    engine->radius = zone;
    engine->initialized = true;
    out_add(out, "OK INIT size=%" PRId64 " zone=%" PRId64 " tick=0", size, zone);
    return ST_OK;
}

StatusCode ops_register(Engine *engine, const Command *command, Output *out) {
    Player player;
    Snapshot state;
    StatusCode status = lex_ensure(command, REGISTER_KEYS);
    out_reset(out);
    if (status != ST_OK) return status;
    if (!engine->initialized) return ST_STATE;
    status = dom_build_player(command, engine->size, &player);
    if (status != ST_OK) return status;
    if (reg_find(&engine->registry, player.id) != NULL) return ST_DUP;
    if (engine->registry.count >= MAX_PLAYERS) return ST_FULL;
    take_snapshot(engine, &state);
    jrn_record(&engine->journal, &state);
    status = reg_add(&engine->registry, &player);
    if (status != ST_OK) return status;
    out_add(out, "OK REGISTER id=%s hp=%" PRId64 " armor=%" PRId64
            " weapon=%s team=%s x=%" PRId64 " y=%" PRId64,
            player.id, player.hp, player.armor, player.weapon, player.team,
            player.x, player.y);
    return ST_OK;
}

StatusCode ops_act(Engine *engine, const Command *command, Output *out) {
    const char *id;
    const char *action;
    Player *player;
    StatusCode status = lex_ensure(command, ACT_KEYS);
    out_reset(out);
    if (status != ST_OK) return status;
    if (!engine->initialized) return ST_STATE;
    status = lex_text(command, "id", true, NULL, &id);
    if (status != ST_OK) return status;
    player = reg_find(&engine->registry, id);
    if (player == NULL) return ST_NOT_FOUND;
    if (!dom_alive(player)) return ST_DEAD;
    status = lex_text(command, "action", true, NULL, &action);
    if (status != ST_OK) return status;
    if (strcmp(action, "move") == 0) return move_player(engine, player, command, out);
    if (strcmp(action, "attack") == 0) {
        return attack_player(engine, player, command, out);
    }
    if (strcmp(action, "heal") == 0) return heal_player(engine, player, command, out);
    if (strcmp(action, "retire") == 0) {
        return retire_player(engine, player, command, out);
    }
    return ST_BAD_ARG;
}

StatusCode ops_zone(Engine *engine, const Command *command, Output *out) {
    int64_t radius, damage;
    int64_t affected = 0;
    int64_t eliminated = 0;
    int index;
    Snapshot state;
    StatusCode status = lex_ensure(command, ZONE_KEYS);
    out_reset(out);
    if (status != ST_OK) return status;
    if (!engine->initialized) return ST_STATE;
    status = lex_int(command, "radius", true, 0, &radius);
    if (status != ST_OK) return status;
    status = lex_int(command, "damage", false, 5, &damage);
    if (status != ST_OK) return status;
    if (radius < 1 || radius > engine->size || damage < 1 || damage > 50) {
        return ST_BAD_ARG;
    }
    if (radius >= engine->radius) return ST_ZONE;
    take_snapshot(engine, &state);
    jrn_record(&engine->journal, &state);
    engine->radius = radius;
    engine->tick += 1;
    for (index = 0; index < engine->registry.count; ++index) {
        Player *player = &engine->registry.players[index];
        if (!dom_alive(player) || dom_in_zone(player, radius)) continue;
        affected += 1;
        player->hp -= damage;
        if (player->hp < 0) player->hp = 0;
        if (player->hp == 0) {
            player->deaths += 1;
            eliminated += 1;
        }
    }
    out_add(out, "OK ZONE radius=%" PRId64 " damage=%" PRId64
            " affected=%" PRId64 " eliminated=%" PRId64 " alive=%d tick=%" PRId64,
            radius, damage, affected, eliminated, reg_alive_count(&engine->registry),
            engine->tick);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Command *command, Output *out) {
    int64_t steps;
    Snapshot state;
    StatusCode status = lex_ensure(command, ROLLBACK_KEYS);
    out_reset(out);
    if (status != ST_OK) return status;
    status = lex_int(command, "steps", false, 1, &steps);
    if (status != ST_OK) return status;
    if (steps < 1) return ST_RANGE;
    if (jrn_count(&engine->journal) == 0) return ST_EMPTY;
    if (steps > jrn_count(&engine->journal)) return ST_RANGE;
    status = jrn_rewind(&engine->journal, steps, &state);
    if (status != ST_OK) return status;
    restore_snapshot(engine, &state);
    out_add(out, "OK ROLLBACK steps=%" PRId64 " tick=%" PRId64
            " alive=%d journal=%d", steps, engine->tick,
            reg_alive_count(&engine->registry), jrn_count(&engine->journal));
    return ST_OK;
}

StatusCode ops_query(Engine *engine, const Command *command, Output *out) {
    const char *mode;
    const char *id;
    Player *player;
    const Player *rows[MAX_PLAYERS];
    int count = 0;
    int index;
    char line[OUT_WIDTH];
    static const char *const ID_KEYS[] = {"mode", "id", NULL};
    static const char *const STATS_KEYS[] = {"mode", NULL};
    StatusCode status;
    out_reset(out);
    status = lex_text(command, "mode", true, NULL, &mode);
    if (status != ST_OK) return status;
    if (strcmp(mode, "id") == 0) {
        status = lex_ensure(command, ID_KEYS);
        if (status != ST_OK) return status;
        status = lex_text(command, "id", true, NULL, &id);
        if (status != ST_OK) return status;
        player = reg_find(&engine->registry, id);
        if (player == NULL) return ST_NOT_FOUND;
        met_player_line(player, engine->radius, line, sizeof(line));
        out_add(out, "%s", line);
        return ST_OK;
    }
    if (strcmp(mode, "filter") == 0) {
        status = srch_filter(&engine->registry, command, engine->radius, rows, &count);
        if (status != ST_OK) return status;
        out_add(out, "OK FILTER n=%d", count);
        for (index = 0; index < count; ++index) {
            met_player_line(rows[index], engine->radius, line, sizeof(line));
            out_add(out, "%s", line);
        }
        return ST_OK;
    }
    if (strcmp(mode, "top") == 0) {
        status = srch_top(&engine->registry, command, engine->radius, rows, &count);
        if (status != ST_OK) return status;
        out_add(out, "OK TOP n=%d", count);
        for (index = 0; index < count; ++index) {
            out_add(out, "RANK pos=%d id=%s score=%" PRId64 " kills=%" PRId64
                    " hp=%" PRId64, index + 1, rows[index]->id,
                    dom_score(rows[index], engine->radius), rows[index]->kills,
                    rows[index]->hp);
        }
        return ST_OK;
    }
    if (strcmp(mode, "stats") == 0) {
        status = lex_ensure(command, STATS_KEYS);
        if (status != ST_OK) return status;
        met_stats_line(&engine->registry, engine->tick, engine->radius,
                       line, sizeof(line));
        out_add(out, "%s", line);
        return ST_OK;
    }
    return ST_BAD_ARG;
}
