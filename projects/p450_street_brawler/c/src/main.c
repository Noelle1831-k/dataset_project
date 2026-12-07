#include "app.h"
#include <ctype.h>

static bool read_range(const char *text, int low, int high, int *value, char *error) {
    int parsed = 0;
    if (!parse_int(text, &parsed)) {
        snprintf(error, LINE_MAX_LEN, "ARG");
        return false;
    }
    if (parsed < low || parsed > high) {
        snprintf(error, LINE_MAX_LEN, "RANGE");
        return false;
    }
    *value = parsed;
    return true;
}

static int handle_init(World *world, char tokens[][TOKEN_MAX], int count,
                       char lines[][LINE_MAX_LEN]) {
    if (!expect_tokens(count, 4, 4)) {
        snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
        return 1;
    }
    int level = 0;
    int max_hp = 0;
    int energy = 0;
    char error[LINE_MAX_LEN];
    if (!read_range(tokens[1], 1, 5, &level, error)) {
        snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
        return 1;
    }
    if (!read_range(tokens[2], 50, 200, &max_hp, error)) {
        snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
        return 1;
    }
    if (!read_range(tokens[3], 0, 120, &energy, error)) {
        snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
        return 1;
    }
    world_reset(world, level, max_hp, energy);
    snprintf(lines[0], LINE_MAX_LEN, "OK %d %d %d", level, max_hp, energy);
    return 1;
}

static int handle_query(World *world, char tokens[][TOKEN_MAX], int count,
                        char lines[][LINE_MAX_LEN]) {
    if (!expect_tokens(count, 2, 3)) {
        snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
        return 1;
    }
    char mode[TOKEN_MAX];
    snprintf(mode, sizeof(mode), "%s", tokens[1]);
    for (int i = 0; mode[i] != '\0'; i += 1) {
        mode[i] = (char)tolower((unsigned char)mode[i]);
    }
    int int_arg = 0;
    const char *text_arg = "";
    char error[LINE_MAX_LEN];
    if (strcmp(mode, "all") == 0 || strcmp(mode, "alive") == 0) {
        if (count != 2) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
    } else if (strcmp(mode, "tier") == 0) {
        if (count != 3) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        if (!read_range(tokens[2], 1, 3, &int_arg, error)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
            return 1;
        }
    } else if (strcmp(mode, "hp") == 0) {
        if (count != 3) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        if (!read_range(tokens[2], 0, 500, &int_arg, error)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
            return 1;
        }
    } else if (strcmp(mode, "name") == 0) {
        if (count != 3 || !is_identifier(tokens[2])) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        text_arg = tokens[2];
    } else {
        snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
        return 1;
    }
    return run_query(world, mode, text_arg, int_arg, lines, 64);
}

int dispatch(World *world, char tokens[][TOKEN_MAX], int count, char lines[][LINE_MAX_LEN]) {
    char cmd[TOKEN_MAX];
    snprintf(cmd, sizeof(cmd), "%s", tokens[0]);
    for (int i = 0; cmd[i] != '\0'; i += 1) {
        cmd[i] = (char)toupper((unsigned char)cmd[i]);
    }
    if (strcmp(cmd, "INIT") == 0) {
        return handle_init(world, tokens, count, lines);
    }
    if (!world->initialized) {
        snprintf(lines[0], LINE_MAX_LEN, "ERR STATE");
        return 1;
    }
    if (strcmp(cmd, "SPAWN") == 0) {
        if (!expect_tokens(count, 6, 6)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        if (!is_identifier(tokens[1]) || !is_name(tokens[2])) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR ARG");
            return 1;
        }
        int hp = 0;
        int atk = 0;
        int tier = 0;
        char error[LINE_MAX_LEN];
        if (!read_range(tokens[3], 1, 500, &hp, error) ||
            !read_range(tokens[4], 1, 80, &atk, error) ||
            !read_range(tokens[5], 1, 3, &tier, error)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
            return 1;
        }
        if (!spawn(world, tokens[1], tokens[2], hp, atk, tier, error, lines[0])) {
            char temp[LINE_MAX_LEN];
            snprintf(temp, sizeof(temp), "%s", error);
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", temp);
            return 1;
        }
        return 1;
    }
    if (strcmp(cmd, "STRIKE") == 0) {
        if (!expect_tokens(count, 3, 3)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        int combo = 0;
        char error[LINE_MAX_LEN];
        if (!read_range(tokens[2], 1, 8, &combo, error)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
            return 1;
        }
        if (!strike(world, tokens[1], combo, error, lines[0])) {
            char temp[LINE_MAX_LEN];
            snprintf(temp, sizeof(temp), "%s", error);
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", temp);
            return 1;
        }
        return 1;
    }
    if (strcmp(cmd, "GUARD") == 0) {
        if (!expect_tokens(count, 3, 3)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        int shield = 0;
        char error[LINE_MAX_LEN];
        if (!read_range(tokens[2], 0, 40, &shield, error)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
            return 1;
        }
        if (!guard_move(world, tokens[1], shield, error, lines[0])) {
            char temp[LINE_MAX_LEN];
            snprintf(temp, sizeof(temp), "%s", error);
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", temp);
            return 1;
        }
        return 1;
    }
    if (strcmp(cmd, "SPECIAL") == 0) {
        if (!expect_tokens(count, 3, 3)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        char kind[TOKEN_MAX];
        snprintf(kind, sizeof(kind), "%s", tokens[2]);
        for (int i = 0; kind[i] != '\0'; i += 1) {
            kind[i] = (char)tolower((unsigned char)kind[i]);
        }
        if (strcmp(kind, "flurry") != 0 && strcmp(kind, "heavy") != 0 &&
            strcmp(kind, "sweep") != 0) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR ARG");
            return 1;
        }
        char error[LINE_MAX_LEN];
        if (!special(world, tokens[1], kind, error, lines[0])) {
            char temp[LINE_MAX_LEN];
            snprintf(temp, sizeof(temp), "%s", error);
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", temp);
            return 1;
        }
        return 1;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (!expect_tokens(count, 2, 2)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        int limit = 0;
        char error[LINE_MAX_LEN];
        if (!read_range(tokens[1], 1, 64, &limit, error)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
            return 1;
        }
        int applied = undo(world, limit);
        if (applied == 0) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR NOUNDO");
            return 1;
        }
        snprintf(lines[0], LINE_MAX_LEN, "UNDO %d %d", applied, world->score);
        return 1;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        return handle_query(world, tokens, count, lines);
    }
    if (strcmp(cmd, "RANK") == 0) {
        if (!expect_tokens(count, 2, 2)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        int k = 0;
        char error[LINE_MAX_LEN];
        if (!read_range(tokens[1], 1, 48, &k, error)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR %s", error);
            return 1;
        }
        return rank(world, k, lines, 64);
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (!expect_tokens(count, 1, 1)) {
            snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
            return 1;
        }
        return build_stats(world, lines, 64);
    }
    snprintf(lines[0], LINE_MAX_LEN, "ERR SYNTAX");
    return 1;
}

int main(void) {
    World world;
    world_init(&world);
    char raw[1024];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    char lines[64][LINE_MAX_LEN];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        int count = tokenize_line(raw, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char cmd[TOKEN_MAX];
        snprintf(cmd, sizeof(cmd), "%s", tokens[0]);
        for (int i = 0; cmd[i] != '\0'; i += 1) {
            cmd[i] = (char)toupper((unsigned char)cmd[i]);
        }
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        int used = dispatch(&world, tokens, count, lines);
        for (int i = 0; i < used; i += 1) {
            printf("%s\n", lines[i]);
        }
    }
    return 0;
}
