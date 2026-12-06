#include "app.h"

static int cmd_undo(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 0) {
        return DASH_ARG;
    }
    (void)args;
    return undo_cmd(world, out, out_size);
}

static int dispatch(World *world, const char *name, char **args, int argc,
                    char *out, size_t out_size) {
    if (strcmp(name, "INIT") == 0) {
        return cmd_init(world, args, argc, out, out_size);
    }
    if (strcmp(name, "ADD_CAR") == 0) {
        return cmd_add_car(world, args, argc, out, out_size);
    }
    if (strcmp(name, "STEP") == 0) {
        return cmd_step(world, args, argc, out, out_size);
    }
    if (strcmp(name, "TRAFFIC") == 0) {
        return cmd_traffic(world, args, argc, out, out_size);
    }
    if (strcmp(name, "BOOST") == 0) {
        return cmd_boost(world, args, argc, out, out_size);
    }
    if (strcmp(name, "UNDO") == 0) {
        return cmd_undo(world, args, argc, out, out_size);
    }
    if (strcmp(name, "STANDINGS") == 0) {
        return cmd_standings(world, args, argc, out, out_size);
    }
    if (strcmp(name, "STATE") == 0) {
        return cmd_state(world, args, argc, out, out_size);
    }
    if (strcmp(name, "STATS") == 0) {
        return cmd_stats(world, args, argc, out, out_size);
    }
    return DASH_UNKNOWN;
}

int main(void) {
    World world;
    world_init(&world);
    char line[2048];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int argc = tokenize(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        for (char *p = tokens[0]; *p != '\0'; p += 1) {
            *p = (char)toupper((unsigned char)*p);
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        char out[40000];
        int code = dispatch(&world, tokens[0], tokens + 1, argc - 1, out, sizeof(out));
        if (code == DASH_OK) {
            printf("%s\n", out);
        } else {
            printf("%s\n", error_code(code));
        }
    }
    clear_undo(&world);
    return 0;
}
