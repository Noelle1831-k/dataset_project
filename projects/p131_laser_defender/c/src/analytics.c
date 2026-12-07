#include "app.h"

void analytics_print_state(const GameState *state) {
    const Ship *ship = &state->ship;
    const char *status = store_ship_down(state) ? "DESTROYED" : "ACTIVE";
    printf("STATE %s hull=%d maxhull=%d energy=%d maxenergy=%d shield=%d laser=%d "
           "x=%d y=%d tick=%d score=%d kills=%d damage=%d\n",
           status, ship->hull, ship->max_hull, ship->energy, ship->max_energy,
           ship->shield, ship->laser, ship->x, ship->y, state->tick,
           state->score, state->kills, state->damage);
}

void analytics_print_stats(const GameState *state) {
    int enemies = 0;
    int obstacles = 0;
    int powerups = 0;
    int total_hp = 0;
    int index = 0;
    while (index < state->entity_count) {
        const Entity *entity = &state->entities[index];
        if (entity->kind == 'E') {
            enemies += 1;
            total_hp += entity->hp;
        } else if (entity->kind == 'O') {
            obstacles += 1;
        } else {
            powerups += 1;
        }
        index += 1;
    }
    ThreatSummary summary = ranking_threat_summary(state);
    int nearest = ranking_nearest_enemy(state);
    printf("STATS enemies=%d obstacles=%d powerups=%d total_hp=%d total_threat=%d "
           "avg_threat=%d median_threat=%d max_threat=%d high_threat=%d nearest=%d "
           "score=%d kills=%d damage=%d tick=%d\n",
           enemies, obstacles, powerups, total_hp, summary.total, summary.average,
           summary.median, summary.maximum, summary.high, nearest, state->score,
           state->kills, state->damage, state->tick);
}
