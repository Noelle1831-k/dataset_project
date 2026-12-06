#include "app.h"

static State g_state;
static History g_history;

static void print_init_line(const State *state) {
    printf("OK INIT planet=%s pop=%d cap=%d metal=%d energy=%d food=%d science=%d\n",
           state->planet, state->pop, total_capacity(state), state->metal,
           state->energy, state->food, state->science);
}

static void handle_query(State *state, const Tokens *tokens) {
    char mode[MAX_TOKEN_LEN];
    char line[512];
    int ids[MAX_STRUCTURES];
    int count = 0;
    int index = 0;
    if (tokens->count < 2 || tokens->overflow) {
        printf("ERR ARGS\n");
        return;
    }
    normalize_word(tokens->items[1], mode, sizeof(mode));
    if (strcmp(mode, "STATE") == 0) {
        if (tokens->count != 2) {
            printf("ERR ARGS\n");
        } else {
            format_state_line(state, line, sizeof(line));
            printf("%s\n", line);
        }
    } else if (strcmp(mode, "ALL") == 0) {
        if (tokens->count != 2) {
            printf("ERR ARGS\n");
        } else {
            count = ordered_ids(state, ids);
            for (index = 0; index < count; index += 1) {
                Structure *item = lookup_structure(state, ids[index]);
                format_structure(item, line, sizeof(line));
                printf("%s\n", line);
            }
            printf("END count=%d\n", count);
        }
    } else if (strcmp(mode, "TYPE") == 0) {
        int type_id = 0;
        if (tokens->count != 3) {
            printf("ERR ARGS\n");
            return;
        }
        type_id = type_index(tokens->items[2]);
        if (type_id < 0) {
            printf("ERR TYPE\n");
        } else {
            count = list_type_ids(state, type_id, ids);
            for (index = 0; index < count; index += 1) {
                Structure *item = lookup_structure(state, ids[index]);
                format_structure(item, line, sizeof(line));
                printf("%s\n", line);
            }
            printf("END count=%d\n", count);
        }
    } else if (strcmp(mode, "GET") == 0) {
        int structure_id = 0;
        Structure *item = NULL;
        if (tokens->count != 3) {
            printf("ERR ARGS\n");
            return;
        }
        if (!parse_integer(tokens->items[2], &structure_id)) {
            printf("ERR ARGS\n");
            return;
        }
        item = lookup_structure(state, structure_id);
        if (item == NULL) {
            printf("ERR ID\n");
        } else {
            format_structure(item, line, sizeof(line));
            printf("%s\n", line);
        }
    } else if (strcmp(mode, "TOP") == 0) {
        int limit = 0;
        int shown = 0;
        if (tokens->count != 3) {
            printf("ERR ARGS\n");
            return;
        }
        if (!parse_integer(tokens->items[2], &limit)) {
            printf("ERR ARGS\n");
            return;
        }
        if (limit < 1 || limit > MAX_STRUCTURES) {
            printf("ERR RANGE\n");
            return;
        }
        count = rank_structures(state, ids);
        shown = count < limit ? count : limit;
        for (index = 0; index < shown; index += 1) {
            Structure *item = lookup_structure(state, ids[index]);
            format_rank(item, index + 1, line, sizeof(line));
            printf("%s\n", line);
        }
        printf("END count=%d\n", shown);
    } else if (strcmp(mode, "STATS") == 0) {
        if (tokens->count != 2) {
            printf("ERR ARGS\n");
        } else {
            format_stats_line(state, line, sizeof(line));
            printf("%s\n", line);
        }
    } else {
        printf("ERR ARGS\n");
    }
}

int main(void) {
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        char command[MAX_TOKEN_LEN];
        if (tokenize_line(line, &tokens) == 0) {
            continue;
        }
        normalize_word(tokens.items[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            return 0;
        }
        if (strcmp(command, "INIT") == 0) {
            char planet[16];
            if (tokens.overflow || tokens.count != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            normalize_word(tokens.items[1], planet, sizeof(planet));
            if (!is_planet(planet)) {
                printf("ERR PLANET\n");
                continue;
            }
            create_state(&g_state, planet);
            history_clear(&g_history);
            print_init_line(&g_state);
            continue;
        }
        if (!g_state.initialized) {
            printf("ERR INIT\n");
            continue;
        }
        if (strcmp(command, "BUILD") == 0) {
            int type_id = 0;
            const char *error = NULL;
            if (tokens.overflow || tokens.count != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            type_id = type_index(tokens.items[1]);
            if (type_id < 0) {
                printf("ERR TYPE\n");
                continue;
            }
            history_record(&g_history, &g_state, "BUILD");
            error = mutate_build(&g_state, type_id);
            if (error != NULL) {
                g_history.count -= 1;
                printf("%s\n", error);
            } else {
                Structure *item = &g_state.structures[g_state.structure_count - 1];
                printf("OK BUILD id=%d type=%s metal=%d energy=%d food=%d\n",
                       item->id, type_name(item->type), g_state.metal,
                       g_state.energy, g_state.food);
            }
        } else if (strcmp(command, "UPGRADE") == 0) {
            int structure_id = 0;
            Structure *item = NULL;
            const char *error = NULL;
            if (tokens.overflow || tokens.count != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            if (!parse_integer(tokens.items[1], &structure_id)) {
                printf("ERR ARGS\n");
                continue;
            }
            item = find_structure(&g_state, structure_id);
            history_record(&g_history, &g_state, "UPGRADE");
            error = mutate_upgrade(&g_state, structure_id);
            if (error != NULL) {
                g_history.count -= 1;
                printf("%s\n", error);
            } else {
                printf("OK UPGRADE id=%d type=%s level=%d metal=%d energy=%d\n",
                       structure_id, type_name(item->type), item->level,
                       g_state.metal, g_state.energy);
            }
        } else if (strcmp(command, "DEMOLISH") == 0) {
            int structure_id = 0;
            Structure *item = NULL;
            const char *kind = "NONE";
            const char *error = NULL;
            if (tokens.overflow || tokens.count != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            if (!parse_integer(tokens.items[1], &structure_id)) {
                printf("ERR ARGS\n");
                continue;
            }
            item = find_structure(&g_state, structure_id);
            if (item != NULL) {
                kind = type_name(item->type);
            }
            history_record(&g_history, &g_state, "DEMOLISH");
            error = mutate_demolish(&g_state, structure_id);
            if (error != NULL) {
                g_history.count -= 1;
                printf("%s\n", error);
            } else {
                printf("OK DEMOLISH id=%d type=%s metal=%d energy=%d food=%d\n",
                       structure_id, kind, g_state.metal, g_state.energy,
                       g_state.food);
            }
        } else if (strcmp(command, "STEP") == 0) {
            int ticks = 0;
            if (tokens.overflow || tokens.count != 2) {
                printf("ERR ARGS\n");
                continue;
            }
            if (!parse_integer(tokens.items[1], &ticks)) {
                printf("ERR ARGS\n");
                continue;
            }
            if (ticks < 1 || ticks > MAX_STEP) {
                printf("ERR RANGE\n");
                continue;
            }
            history_record(&g_history, &g_state, "STEP");
            advance_state(&g_state, ticks);
            printf("OK STEP ticks=%d tick=%d pop=%d cap=%d metal=%d energy=%d "
                   "food=%d science=%d alerts=%d\n",
                   ticks, g_state.tick, g_state.pop, total_capacity(&g_state),
                   g_state.metal, g_state.energy, g_state.food, g_state.science,
                   g_state.alerts);
        } else if (strcmp(command, "QUERY") == 0) {
            handle_query(&g_state, &tokens);
        } else if (strcmp(command, "UNDO") == 0) {
            char action[16];
            State restored;
            if (tokens.overflow || tokens.count != 1) {
                printf("ERR ARGS\n");
                continue;
            }
            if (!history_undo(&g_history, action, &restored)) {
                printf("ERR UNDO\n");
            } else {
                g_state = restored;
                printf("OK UNDO action=%s\n", action);
            }
        } else {
            printf("ERR CMD\n");
        }
    }
    return 0;
}
