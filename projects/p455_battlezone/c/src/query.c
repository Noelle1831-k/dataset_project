#include "app.h"

Result query_tank(World *state, const ParsedCommand *command) {
    if (command->argc != 1) {
        return result_error("SYNTAX");
    }
    if (!ensure_ready(state)) {
        return result_error("INIT");
    }
    const char *id = command->args[0];
    if (!valid_id(id)) {
        return result_error("ID");
    }
    Tank *tank = find_tank(state, id);
    if (tank == NULL) {
        return result_error("NOTFOUND");
    }
    char text[256];
    snprintf(text, sizeof(text),
             "TANK %s %s %d %d %s %d %d %d %d %d %d",
             tank->id, tank->team, tank->x, tank->y, tank->type, tank->hp,
             tank->maxhp, tank->ammo, tank->shield, tank->kills,
             tank->damage);
    return result_text(text);
}

int select_tanks(World *state, const char *team, const char *type,
                 Tank **chosen) {
    int count = 0;
    for (int i = 0; i < state->tank_count; i += 1) {
        Tank *tank = &state->tanks[i];
        if (strcmp(team, "ALL") != 0 && strcmp(tank->team, team) != 0) {
            continue;
        }
        if (strcmp(type, "ALL") != 0 && strcmp(tank->type, type) != 0) {
            continue;
        }
        chosen[count] = tank;
        count += 1;
    }
    return count;
}
