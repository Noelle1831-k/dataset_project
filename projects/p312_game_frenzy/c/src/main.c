#include "app.h"

static int parse_numbers(char tokens[][MAX_TOKEN], int start, int count,
                         long long *values) {
    int used = 0;
    for (int i = start; i < count; i += 1) {
        if (!parse_integer(tokens[i], &values[used])) {
            return 0;
        }
        used += 1;
    }
    return 1;
}

static void dispatch_state(World *world, char tokens[][MAX_TOKEN], int count, char *out) {
    if (count != 2) {
        snprintf(out, OUT_SIZE, "ERR ARGS");
        return;
    }
    Fighter *fighter = world_find(world, tokens[1]);
    if (fighter == NULL) {
        snprintf(out, OUT_SIZE, "ERR ID");
        return;
    }
    format_state(fighter, out);
}

static void dispatch_query(World *world, char tokens[][MAX_TOKEN], int count, char *out) {
    if (count < 2) {
        snprintf(out, OUT_SIZE, "ERR ARGS");
        return;
    }
    char mode[MAX_TOKEN];
    lowercase_copy(mode, tokens[1], sizeof(mode));
    if (strcmp(mode, "hp") == 0) {
        long long bounds[2] = {0, 0};
        if (count != 4 || !parse_numbers(tokens, 2, 4, bounds)) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
            return;
        }
        if (bounds[0] < 0 || bounds[1] > 1000000000 || bounds[0] > bounds[1]) {
            snprintf(out, OUT_SIZE, "ERR RANGE");
            return;
        }
        cmd_query(world, mode, bounds[0], bounds[1], 1, out);
        return;
    }
    if (!query_known_mode(mode)) {
        snprintf(out, OUT_SIZE, "ERR MODE");
        return;
    }
    if (count != 2) {
        snprintf(out, OUT_SIZE, "ERR ARGS");
        return;
    }
    cmd_query(world, mode, 0, 0, 0, out);
}

int dispatch_line(World *world, char tokens[][MAX_TOKEN], int count, char *out) {
    char verb[MAX_TOKEN];
    long long values[MAX_TOKENS];
    lowercase_copy(verb, tokens[0], sizeof(verb));
    if (strcmp(verb, "quit") == 0) {
        return 1;
    }
    if (strcmp(verb, "init") == 0) {
        if (count != 3 || !parse_numbers(tokens, 1, 3, values)) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else {
            cmd_init(world, values[0], values[1], out);
        }
        return 0;
    }
    if (strcmp(verb, "add") == 0) {
        if (count != 5 || !parse_numbers(tokens, 2, 5, values)) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else {
            cmd_add(world, tokens[1], values[0], values[1], values[2], out);
        }
        return 0;
    }
    if (strcmp(verb, "act") == 0) {
        if (count != 4) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else {
            char weapon[MAX_TOKEN];
            lowercase_copy(weapon, tokens[3], sizeof(weapon));
            cmd_act(world, tokens[1], tokens[2], weapon, out);
        }
        return 0;
    }
    if (strcmp(verb, "step") == 0) {
        if (count != 2 || !parse_numbers(tokens, 1, 2, values)) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else {
            cmd_step(world, values[0], out);
        }
        return 0;
    }
    if (strcmp(verb, "undo") == 0) {
        if (count != 2 || !parse_numbers(tokens, 1, 2, values)) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else if (values[0] < 0) {
            snprintf(out, OUT_SIZE, "ERR RANGE");
        } else {
            long long applied = history_undo(world, values[0]);
            snprintf(out, OUT_SIZE, "OK UNDO %lld", applied);
        }
        return 0;
    }
    if (strcmp(verb, "unlock") == 0) {
        if (count != 2) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else {
            char weapon[MAX_TOKEN];
            lowercase_copy(weapon, tokens[1], sizeof(weapon));
            cmd_unlock(world, weapon, out);
        }
        return 0;
    }
    if (strcmp(verb, "state") == 0) {
        dispatch_state(world, tokens, count, out);
        return 0;
    }
    if (strcmp(verb, "query") == 0) {
        dispatch_query(world, tokens, count, out);
        return 0;
    }
    if (strcmp(verb, "rank") == 0) {
        if (count != 2 || !parse_numbers(tokens, 1, 2, values)) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else if (!in_range(values[0], 1, 1000)) {
            snprintf(out, OUT_SIZE, "ERR RANGE");
        } else {
            cmd_rank(world, values[0], out);
        }
        return 0;
    }
    if (strcmp(verb, "stats") == 0) {
        if (count != 1) {
            snprintf(out, OUT_SIZE, "ERR ARGS");
        } else {
            cmd_stats(world, out);
        }
        return 0;
    }
    snprintf(out, OUT_SIZE, "ERR CMD");
    return 0;
}

int main(void) {
    static World world;
    char line[4096];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char out[OUT_SIZE];
    world_reset(&world);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        out[0] = '\0';
        int quit = dispatch_line(&world, tokens, count, out);
        if (quit) {
            break;
        }
        fputs(out, stdout);
        fputc('\n', stdout);
    }
    return 0;
}
