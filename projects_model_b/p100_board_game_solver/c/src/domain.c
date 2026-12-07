#include "common.h"

World dom_default_world(void)
{
    World world;
    world.rows = 5;
    world.cols = 5;
    world.budget = 100;
    world.limit = 10;
    world.goal_r = 0;
    world.goal_c = 0;
    world.energy = 100;
    world.tick = 0;
    world.claimed_by[0] = '\0';
    world.claimed_team[0] = '\0';
    world.ready = false;
    return world;
}

bool dom_in_bounds(const World *world, int64_t r, int64_t c)
{
    return r >= 0 && r < world->rows && c >= 0 && c < world->cols;
}

static int64_t absolute_value(int64_t value)
{
    return value < 0 ? -value : value;
}

int64_t dom_score(const Unit *unit, const World *world)
{
    int64_t distance = absolute_value(unit->r - world->goal_r) +
                       absolute_value(unit->c - world->goal_c);
    int64_t raw = unit->power * 100 + (unit->claimed != 0 ? 1000 : 0) - distance * 5;
    return raw > 0 ? raw : 0;
}

StatusCode dom_validate_unit(const Unit *unit)
{
    if (strcmp(unit->team, "RED") != 0 && strcmp(unit->team, "BLUE") != 0) {
        return ST_BAD_ARG;
    }
    if (unit->r < 0 || unit->c < 0 || unit->power < 0 || unit->power > 10000 ||
        unit->cost < 0 || unit->cost > 1000) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}
