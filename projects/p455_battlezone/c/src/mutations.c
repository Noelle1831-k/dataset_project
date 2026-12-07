#include "app.h"

Result init_arena(World *state, const ParsedCommand *command) {
    int width = 0;
    int height = 0;
    if (command->argc != 2) {
        return result_error("SYNTAX");
    }
    if (!parse_bounded(command->args[0], MIN_DIM, MAX_DIM, &width) ||
        !parse_bounded(command->args[1], MIN_DIM, MAX_DIM, &height)) {
        return result_error("ARG");
    }
    world_reset(state, width, height);
    char text[64];
    snprintf(text, sizeof(text), "OK INIT %d %d", width, height);
    return result_text(text);
}

Result deploy(World *state, const ParsedCommand *command) {
    int x = 0;
    int y = 0;
    if (command->argc != 5) {
        return result_error("SYNTAX");
    }
    if (!ensure_ready(state)) {
        return result_error("INIT");
    }
    const char *id = command->args[0];
    if (!valid_id(id)) {
        return result_error("ID");
    }
    if (!valid_team(command->args[1])) {
        return result_error("TEAM");
    }
    if (!parse_bounded(command->args[2], 0, state->w - 1, &x) ||
        !parse_bounded(command->args[3], 0, state->h - 1, &y)) {
        return result_error("ARG");
    }
    if (!valid_type(command->args[4])) {
        return result_error("TYPE");
    }
    if (find_tank(state, id) != NULL) {
        return result_error("ID");
    }
    if (state->tank_count >= MAX_TANKS) {
        return result_error("FULL");
    }
    char team[3];
    char type[4];
    copy_upper(command->args[1], team, sizeof(team));
    copy_upper(command->args[4], type, sizeof(type));
    Tank tank;
    make_tank(&tank, id, team, x, y, type);
    add_tank(state, &tank);
    char text[64];
    snprintf(text, sizeof(text), "OK DEPLOY %s", id);
    return result_text(text);
}

Result drop_power(World *state, const ParsedCommand *command) {
    int x = 0;
    int y = 0;
    if (command->argc != 4) {
        return result_error("SYNTAX");
    }
    if (!ensure_ready(state)) {
        return result_error("INIT");
    }
    const char *id = command->args[0];
    if (!valid_id(id)) {
        return result_error("ID");
    }
    if (!parse_bounded(command->args[1], 0, state->w - 1, &x) ||
        !parse_bounded(command->args[2], 0, state->h - 1, &y)) {
        return result_error("ARG");
    }
    if (!valid_kind(command->args[3])) {
        return result_error("KIND");
    }
    if (find_power(state, id) != NULL) {
        return result_error("ID");
    }
    if (state->power_count >= MAX_POWERS) {
        return result_error("FULL");
    }
    Power power;
    memset(&power, 0, sizeof(power));
    snprintf(power.id, sizeof(power.id), "%s", id);
    power.x = x;
    power.y = y;
    copy_upper(command->args[3], power.kind, sizeof(power.kind));
    add_power(state, &power);
    char text[64];
    snprintf(text, sizeof(text), "OK DROP %s", id);
    return result_text(text);
}

void resolve_power(Tank *tank, const Power *power, char *suffix, size_t cap) {
    if (strcmp(power->kind, "REP") == 0) {
        tank->hp += 25;
        if (tank->hp > tank->maxhp) {
            tank->hp = tank->maxhp;
        }
    } else if (strcmp(power->kind, "AMMO") == 0) {
        tank->ammo += 3;
        if (tank->ammo > 9) {
            tank->ammo = 9;
        }
    } else {
        tank->shield += 1;
        if (tank->shield > 3) {
            tank->shield = 3;
        }
    }
    snprintf(suffix, cap, " PICK %s %s", power->id, power->kind);
}

Result move_tank(World *state, const ParsedCommand *command) {
    int dx = 0;
    int dy = 0;
    if (command->argc != 3) {
        return result_error("SYNTAX");
    }
    if (!ensure_ready(state)) {
        return result_error("INIT");
    }
    const char *id = command->args[0];
    if (!valid_id(id)) {
        return result_error("ID");
    }
    if (!parse_bounded(command->args[1], -3, 3, &dx) ||
        !parse_bounded(command->args[2], -3, 3, &dy)) {
        return result_error("ARG");
    }
    if (dx == 0 && dy == 0) {
        return result_error("ARG");
    }
    Tank *tank = find_tank(state, id);
    if (tank == NULL) {
        return result_error("NOTFOUND");
    }
    int nx = tank->x + dx;
    int ny = tank->y + dy;
    if (nx < 0 || nx >= state->w || ny < 0 || ny >= state->h) {
        return result_error("BOUNDS");
    }
    if (tank_at(state, nx, ny, id) != NULL) {
        return result_error("OCCUPIED");
    }
    tank->x = nx;
    tank->y = ny;
    char suffix[64] = "";
    Power *power = power_at(state, nx, ny);
    if (power != NULL) {
        Power picked = *power;
        remove_power(state, picked.id);
        resolve_power(tank, &picked, suffix, sizeof(suffix));
    }
    char text[160];
    snprintf(text, sizeof(text), "OK MOVE %s %d %d%s", id, nx, ny, suffix);
    return result_text(text);
}

Result fire_shot(World *state, const ParsedCommand *command) {
    if (command->argc != 2) {
        return result_error("SYNTAX");
    }
    if (!ensure_ready(state)) {
        return result_error("INIT");
    }
    const char *shooter_id = command->args[0];
    const char *target_id = command->args[1];
    if (!valid_id(shooter_id) || !valid_id(target_id)) {
        return result_error("ID");
    }
    Tank *shooter = find_tank(state, shooter_id);
    Tank *target = find_tank(state, target_id);
    if (shooter == NULL || target == NULL) {
        return result_error("NOTFOUND");
    }
    if (strcmp(shooter_id, target_id) == 0) {
        return result_error("SELF");
    }
    if (strcmp(shooter->team, target->team) == 0) {
        return result_error("FRIENDLY");
    }
    if (shooter->ammo <= 0) {
        return result_error("AMMO");
    }
    int distance = abs(shooter->x - target->x) +
                   abs(shooter->y - target->y);
    if (distance > shooter->range) {
        return result_error("RANGE");
    }
    shooter->ammo -= 1;
    int residual = shooter->attack;
    if (target->shield > 0) {
        target->shield -= 1;
        int absorbed = residual < 6 ? residual : 6;
        residual -= absorbed;
    }
    int damage = residual - target->armor;
    if (damage < 0) {
        damage = 0;
    }
    int applied = damage < target->hp ? damage : target->hp;
    target->hp -= applied;
    shooter->damage += applied;
    int index = team_index(shooter->team);
    state->team_damage[index] += applied;
    char text[160];
    snprintf(text, sizeof(text), "OK FIRE %s %s %d", shooter_id, target_id,
             applied);
    if (target->hp <= 0) {
        state->destroyed += 1;
        state->team_kills[index] += 1;
        shooter->kills += 1;
        remove_tank(state, target_id);
        strncat(text, " DESTROYED", sizeof(text) - strlen(text) - 1);
    }
    return result_text(text);
}
