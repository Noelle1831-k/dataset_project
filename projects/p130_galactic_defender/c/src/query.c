#include "app.h"

static OpResult query_result(int ok, const char *message) {
    OpResult result;
    result.ok = ok;
    snprintf(result.message, MESSAGE_SIZE, "%s", message);
    return result;
}

OpResult query_ship(const GameState *state, char *args[], int argc) {
    if (argc != 1) {
        return query_result(0, "ERR BAD_ARG");
    }
    int ship_id = 0;
    if (!parser_parse_bounded(args[0], 1, 999999, &ship_id)) {
        return query_result(0, "ERR BAD_ARG");
    }
    const Ship *ship = store_find_const(state, ship_id);
    if (ship == NULL) {
        return query_result(0, "ERR UNKNOWN_SHIP");
    }
    OpResult result;
    result.ok = 1;
    snprintf(result.message, MESSAGE_SIZE, "SHIP %d %d %d %d %d %d %d",
             ship->id, ship->planet, ship->attack, ship->hull,
             ship->fuel, ship->kills, ship->alive);
    return result;
}

OpResult query_planet(const GameState *state, char *args[], int argc) {
    if (argc != 1) {
        return query_result(0, "ERR BAD_ARG");
    }
    int planet = 0;
    if (!parser_parse_int(args[0], &planet)) {
        return query_result(0, "ERR BAD_ARG");
    }
    if (planet < 1 || planet > state->planet_count) {
        return query_result(0, "ERR PLANET");
    }
    int ids[MAX_SHIPS];
    int count = store_ship_ids_at(state, planet, ids, MAX_SHIPS);
    OpResult result;
    result.ok = 1;
    int used = snprintf(result.message, MESSAGE_SIZE, "PLANET %d %d %d",
                        planet, store_planet_value(planet, state->planet_count),
                        count);
    int index = 0;
    while (index < count) {
        if (used < MESSAGE_SIZE - 8) {
            used += snprintf(result.message + used,
                             (size_t)(MESSAGE_SIZE - used), " %d", ids[index]);
        }
        index += 1;
    }
    return result;
}

OpResult query_top(const GameState *state, char *args[], int argc) {
    if (argc != 1) {
        return query_result(0, "ERR BAD_ARG");
    }
    int count = 0;
    if (!parser_parse_int(args[0], &count)) {
        return query_result(0, "ERR BAD_ARG");
    }
    if (count < 0 || count > 512) {
        return query_result(0, "ERR BAD_ARG");
    }
    RankItem entries[MAX_SHIPS];
    int ranked = ranking_build(state, entries, MAX_SHIPS);
    int limit = count;
    if (limit > ranked) {
        limit = ranked;
    }
    OpResult result;
    result.ok = 1;
    int used = snprintf(result.message, MESSAGE_SIZE, "RANK %d", limit);
    int index = 0;
    while (index < limit) {
        if (used < MESSAGE_SIZE - 64) {
            used += snprintf(result.message + used,
                             (size_t)(MESSAGE_SIZE - used),
                             "\nRANK %d %d %d %d %d %d %d",
                             index + 1, entries[index].id, entries[index].score,
                             entries[index].kills, entries[index].attack,
                             entries[index].hull, entries[index].planet);
        }
        index += 1;
    }
    return result;
}

OpResult query_stats(const GameState *state, char *args[], int argc) {
    (void)args;
    if (argc != 0) {
        return query_result(0, "ERR BAD_ARG");
    }
    Analytics stats = compute_stats(state);
    OpResult result;
    result.ok = 1;
    snprintf(result.message, MESSAGE_SIZE,
             "STATS %d %d %d %d %d %d %d %d %d %d",
             stats.ships, stats.alive, stats.total_attack, stats.total_hull,
             stats.total_fuel, stats.kills, stats.mean_attack,
             stats.median_attack, stats.best_planet, stats.best_score);
    return result;
}

OpResult handle_query(GameState *state, char *args[], int argc) {
    if (argc < 1) {
        return query_result(0, "ERR BAD_ARG");
    }
    parser_upper(args[0]);
    if (strcmp(args[0], "SHIP") == 0) {
        return query_ship(state, args + 1, argc - 1);
    }
    if (strcmp(args[0], "PLANET") == 0) {
        return query_planet(state, args + 1, argc - 1);
    }
    if (strcmp(args[0], "TOP") == 0) {
        return query_top(state, args + 1, argc - 1);
    }
    if (strcmp(args[0], "STATS") == 0) {
        return query_stats(state, args + 1, argc - 1);
    }
    return query_result(0, "ERR BAD_SYNTAX");
}
