#include "app.h"

static const Planet kPlanets[6] = {
    {1, "Terra", 5, 20, 40},
    {2, "Mars", 8, 35, 60},
    {3, "Kepler", 14, 55, 90},
    {4, "Nova", 21, 80, 130},
    {5, "Orion", 30, 120, 200},
    {6, "Void", 42, 180, 300},
};

static const ShipClass kShips[4] = {
    {"SCOUT", 100, 20, 8},
    {"CRUISER", 250, 45, 20},
    {"HAULER", 180, 60, 5},
    {"DREADNOUGHT", 600, 120, 55},
};

static const Tech kTechs[3] = {
    {"PROPULSION", 60, 2},
    {"WEAPONS", 90, 3},
    {"SHIELDS", 75, 15},
};

const Planet *planet_table(void) {
    return kPlanets;
}

int planet_count(void) {
    return 6;
}

const ShipClass *ship_table(void) {
    return kShips;
}

const Tech *tech_table(void) {
    return kTechs;
}

const Planet *find_planet(int pid) {
    for (int i = 0; i < 6; i += 1) {
        if (kPlanets[i].id == pid) {
            return &kPlanets[i];
        }
    }
    return NULL;
}

int tech_level(const Game *game, int tid) {
    if (tid < 1 || tid > 3) {
        return 0;
    }
    return game->tech[tid];
}

int ship_power(const Game *game, const Ship *ship) {
    const ShipClass *row = &kShips[ship->cls];
    return row->power + tech_level(game, 2) * kTechs[1].bonus +
           tech_level(game, 1) * kTechs[0].bonus;
}

long long colony_income(const Colony *colony) {
    const Planet *row = find_planet(colony->pid);
    if (row == NULL) {
        return 0;
    }
    return (long long)row->yield * colony->pop / 100;
}

long long total_income(const Game *game) {
    long long total = 0;
    for (int i = 0; i < game->colony_count; i += 1) {
        total += colony_income(&game->colonies[i]);
    }
    return total;
}

long long total_pop(const Game *game) {
    long long total = 0;
    for (int i = 0; i < game->colony_count; i += 1) {
        total += game->colonies[i].pop;
    }
    return total;
}

long long total_power(const Game *game) {
    long long total = 0;
    for (int i = 0; i < game->ship_count; i += 1) {
        total += ship_power(game, &game->ships[i]);
    }
    return total;
}

void reset_game(Game *game, long long credits, long long fuel) {
    game->ready = true;
    game->credits = credits;
    game->fuel = fuel;
    game->tick = 0;
    game->ship_count = 0;
    game->colony_count = 0;
    game->past_count = 0;
    for (int i = 0; i < 4; i += 1) {
        game->tech[i] = 0;
    }
}

Ship *find_ship(Game *game, int sid) {
    for (int i = 0; i < game->ship_count; i += 1) {
        if (game->ships[i].id == sid) {
            return &game->ships[i];
        }
    }
    return NULL;
}

Colony *find_colony(Game *game, int pid) {
    for (int i = 0; i < game->colony_count; i += 1) {
        if (game->colonies[i].pid == pid) {
            return &game->colonies[i];
        }
    }
    return NULL;
}

void take_snapshot(const Game *game, Snapshot *snap) {
    snap->credits = game->credits;
    snap->fuel = game->fuel;
    snap->tick = game->tick;
    snap->ship_count = game->ship_count;
    snap->colony_count = game->colony_count;
    for (int i = 0; i < 4; i += 1) {
        snap->tech[i] = game->tech[i];
    }
    for (int i = 0; i < game->ship_count; i += 1) {
        snap->ships[i] = game->ships[i];
    }
    for (int i = 0; i < game->colony_count; i += 1) {
        snap->colonies[i] = game->colonies[i];
    }
}

void restore_snapshot(Game *game, const Snapshot *snap) {
    game->credits = snap->credits;
    game->fuel = snap->fuel;
    game->tick = snap->tick;
    game->ship_count = snap->ship_count;
    game->colony_count = snap->colony_count;
    for (int i = 0; i < 4; i += 1) {
        game->tech[i] = snap->tech[i];
    }
    for (int i = 0; i < snap->ship_count; i += 1) {
        game->ships[i] = snap->ships[i];
    }
    for (int i = 0; i < snap->colony_count; i += 1) {
        game->colonies[i] = snap->colonies[i];
    }
}
