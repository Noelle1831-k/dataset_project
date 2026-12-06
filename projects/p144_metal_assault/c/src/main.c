#include "app.h"

static bool is_mutation(const char *name) {
    return strcmp(name, "SPAWN") == 0 || strcmp(name, "ENGAGE") == 0 ||
           strcmp(name, "RELOAD") == 0 || strcmp(name, "UPGRADE") == 0;
}

char *handle_init(World *w, History *h, const Tokens *tokens) {
    int soldiers = 0;
    int funds = 0;
    if (!has_args(tokens, 2)) {
        return err_msg("ARGS");
    }
    if (!arg_int(tokens, 1, &soldiers) || !arg_int(tokens, 2, &funds)) {
        return err_msg("ARGS");
    }
    if (!in_range(soldiers, 1, 20) || !in_range(funds, 0, 100000)) {
        return err_msg("RANGE");
    }
    history_clear(h);
    world_init(w, soldiers, funds);
    return make_msg("OK INIT soldiers=%d funds=%d", soldiers, funds);
}

char *handle_mutation(World *w, History *h, const Tokens *tokens) {
    char name[MAX_TOKEN_LEN];
    char *out;
    cmd_name(tokens, name, MAX_TOKEN_LEN);
    history_push(h, w);
    if (strcmp(name, "SPAWN") == 0) {
        out = cmd_spawn(w, tokens);
    } else if (strcmp(name, "ENGAGE") == 0) {
        out = cmd_engage(w, tokens);
    } else if (strcmp(name, "RELOAD") == 0) {
        out = cmd_reload(w, tokens);
    } else {
        out = cmd_upgrade(w, tokens);
    }
    if (strncmp(out, "OK ", 3) != 0) {
        history_pop(h);
    }
    return out;
}

char *process_tokens(World *w, History *h, const Tokens *tokens) {
    char name[MAX_TOKEN_LEN];
    cmd_name(tokens, name, MAX_TOKEN_LEN);
    if (strcmp(name, "INIT") == 0) {
        return handle_init(w, h, tokens);
    }
    if (!w->inited) {
        return err_msg("NO_INIT");
    }
    if (strcmp(name, "UNDO") == 0) {
        if (!has_args(tokens, 0)) {
            return err_msg("ARGS");
        }
        return history_undo(w, h);
    }
    if (strcmp(name, "QUERY") == 0) {
        return query_dispatch(w, tokens);
    }
    if (strcmp(name, "STATS") == 0) {
        if (!has_args(tokens, 0)) {
            return err_msg("ARGS");
        }
        return stats_report(w);
    }
    if (is_mutation(name)) {
        return handle_mutation(w, h, tokens);
    }
    return err_msg("UNKNOWN_CMD");
}

int main(void) {
    World world;
    History history;
    char line[512];
    world_reset(&world);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        char name[MAX_TOKEN_LEN];
        tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        cmd_name(&tokens, name, MAX_TOKEN_LEN);
        if (strcmp(name, "QUIT") == 0) {
            break;
        }
        char *out = process_tokens(&world, &history, &tokens);
        if (out != NULL) {
            printf("%s\n", out);
            free(out);
        }
    }
    history_free(&history);
    return 0;
}
