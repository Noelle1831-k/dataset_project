#include "app.h"

static void append_line(char *out, size_t cap, const char *line) {
    size_t used = strlen(out);
    if (used >= cap - 2) {
        return;
    }
    snprintf(out + used, cap - used, "%s\n", line);
}

static void query_ships(Game *game, char tokens[][MAX_TOKEN_LEN], int count,
                        char *out, size_t cap) {
    Ship chosen[MAX_SHIPS];
    int chosen_count = 0;
    if (count == 2) {
        rank_ships(game, game->ships, game->ship_count, chosen);
        chosen_count = game->ship_count;
    } else if (count == 4) {
        to_upper(tokens[2]);
        if (strcmp(tokens[2], "CLASS") == 0) {
            int cls = class_index(tokens[3]);
            if (cls < 0) {
                append_line(out, cap, "ERR CLASS");
                return;
            }
            Ship filtered[MAX_SHIPS];
            int filtered_count = 0;
            for (int i = 0; i < game->ship_count; i += 1) {
                if (game->ships[i].cls == cls) {
                    filtered[filtered_count] = game->ships[i];
                    filtered_count += 1;
                }
            }
            rank_ships(game, filtered, filtered_count, chosen);
            chosen_count = filtered_count;
        } else if (strcmp(tokens[2], "TOP") == 0) {
            int limit = 0;
            if (!parse_int(tokens[3], 1, 100, &limit)) {
                append_line(out, cap, "ERR LIMIT");
                return;
            }
            chosen_count = top_ships(game, game->ships, game->ship_count, limit, chosen);
        } else {
            append_line(out, cap, "ERR SYNTAX");
            return;
        }
    } else {
        append_line(out, cap, "ERR SYNTAX");
        return;
    }
    for (int i = 0; i < chosen_count; i += 1) {
        const ShipClass *row = &ship_table()[chosen[i].cls];
        char line[96];
        snprintf(line, sizeof(line), "SHIP %d %s %d %d", chosen[i].id, row->name,
                 chosen[i].hull, ship_power(game, &chosen[i]));
        append_line(out, cap, line);
    }
    char total[32];
    snprintf(total, sizeof(total), "TOTAL %d", chosen_count);
    append_line(out, cap, total);
}

static void query_colonies(Game *game, int count, char *out, size_t cap) {
    if (count != 2) {
        append_line(out, cap, "ERR SYNTAX");
        return;
    }
    Colony chosen[MAX_COLONIES];
    rank_colonies(game->colonies, game->colony_count, chosen);
    for (int i = 0; i < game->colony_count; i += 1) {
        const Planet *row = find_planet(chosen[i].pid);
        char line[96];
        snprintf(line, sizeof(line), "COLONY %d %s %d %lld", chosen[i].pid, row->name,
                 chosen[i].pop, colony_income(&chosen[i]));
        append_line(out, cap, line);
    }
    char total[32];
    snprintf(total, sizeof(total), "TOTAL %d", game->colony_count);
    append_line(out, cap, total);
}

static void query_planets(Game *game, int count, char *out, size_t cap) {
    if (count != 2) {
        append_line(out, cap, "ERR SYNTAX");
        return;
    }
    const Planet *table = planet_table();
    int total_count = planet_count();
    for (int i = 0; i < total_count; i += 1) {
        const char *status = find_colony(game, table[i].id) != NULL ? "COLONY" : "FREE";
        char line[128];
        snprintf(line, sizeof(line), "PLANET %d %s %d %d %d %s", table[i].id, table[i].name,
                 table[i].dist, table[i].def, table[i].yield, status);
        append_line(out, cap, line);
    }
    char total[32];
    snprintf(total, sizeof(total), "TOTAL %d", total_count);
    append_line(out, cap, total);
}

static void query_techs(Game *game, int count, char *out, size_t cap) {
    if (count != 2) {
        append_line(out, cap, "ERR SYNTAX");
        return;
    }
    int rows[3][4];
    tech_rows(game, rows);
    const Tech *table = tech_table();
    for (int i = 0; i < 3; i += 1) {
        char line[96];
        snprintf(line, sizeof(line), "TECH %d %s %d %d", rows[i][0], table[i].name,
                 rows[i][2], rows[i][3]);
        append_line(out, cap, line);
    }
    append_line(out, cap, "TOTAL 3");
}

void cmd_query(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap) {
    out[0] = '\0';
    if (!game->ready) {
        append_line(out, cap, "ERR STATE");
        return;
    }
    if (count < 2) {
        append_line(out, cap, "ERR SYNTAX");
        return;
    }
    to_upper(tokens[1]);
    if (strcmp(tokens[1], "SHIPS") == 0) {
        query_ships(game, tokens, count, out, cap);
    } else if (strcmp(tokens[1], "COLONIES") == 0) {
        query_colonies(game, count, out, cap);
    } else if (strcmp(tokens[1], "PLANETS") == 0) {
        query_planets(game, count, out, cap);
    } else if (strcmp(tokens[1], "TECHS") == 0) {
        query_techs(game, count, out, cap);
    } else {
        append_line(out, cap, "ERR QUERY");
    }
}
