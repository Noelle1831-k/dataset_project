#include "app.h"

void dispatch(World *world, const TokenList *tokens) {
    const char *name = tokens->items[0];
    if (strcmp(name, "OPEN") == 0) {
        cmd_open(world, tokens);
        return;
    }
    if (strcmp(name, "FRAME") == 0) {
        cmd_frame(world, tokens);
        return;
    }
    if (strcmp(name, "REC") == 0) {
        cmd_rec(world, tokens);
        return;
    }
    if (strcmp(name, "DEL") == 0) {
        cmd_del(world, tokens);
        return;
    }
    if (strcmp(name, "LIST") == 0) {
        cmd_list(world, tokens);
        return;
    }
    if (strcmp(name, "RANK") == 0) {
        cmd_rank(world, tokens);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        cmd_stats(world, tokens);
        return;
    }
    if (strcmp(name, "HOT") == 0) {
        cmd_hot(world, tokens);
        return;
    }
    if (strcmp(name, "UNDO") == 0) {
        cmd_undo(world, tokens);
        return;
    }
    printf("ERR BAD_CMD\n");
}

int main(void) {
    World world;
    world.cap = MAX_SESSIONS;
    world.count = 0;
    world.sessions = (Session *)calloc((size_t)MAX_SESSIONS, sizeof(Session));
    if (world.sessions == NULL) {
        return 1;
    }
    char line[1024];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0) {
            char last = line[length - 1];
            if (last != '\n' && last != '\r') {
                break;
            }
            line[length - 1] = '\0';
            length -= 1;
        }
        if (line_is_blank(line) != 0) {
            continue;
        }
        TokenList tokens;
        tokens_split(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        dispatch(&world, &tokens);
    }
    free(world.sessions);
    return 0;
}
