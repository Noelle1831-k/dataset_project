#include "app.h"

static const char *dispatch(char tokens[][TOKEN_SIZE], int count, App *app,
                            TextBuffer *out) {
    const char *verb = tokens[0];
    if (strcmp(verb, "ENV") == 0) {
        if (count < 2) {
            return "SYNTAX";
        }
        char action[TOKEN_SIZE];
        memcpy(action, tokens[1], TOKEN_SIZE);
        char (*tail)[TOKEN_SIZE] = tokens + 2;
        if (strcmp(action, "CREATE") == 0) {
            return handle_env_create(tail, count - 2, app, out);
        }
        if (strcmp(action, "DELETE") == 0) {
            return handle_env_delete(tail, count - 2, app, out);
        }
        if (strcmp(action, "SHOW") == 0) {
            return handle_env_show(tail, count - 2, app, out);
        }
        return "UNKNOWN";
    }
    if (strcmp(verb, "BODY") == 0) {
        if (count < 2) {
            return "SYNTAX";
        }
        return handle_body(tokens + 2, count - 2, tokens[1], app, out);
    }
    if (strcmp(verb, "STEP") == 0) {
        return handle_step(tokens + 1, count - 1, app, out);
    }
    if (strcmp(verb, "QUERY") == 0) {
        if (count < 2) {
            return "SYNTAX";
        }
        return handle_query(tokens + 2, count - 2, tokens[1], app, out);
    }
    if (strcmp(verb, "RANK") == 0) {
        return handle_rank(tokens + 1, count - 1, app, out);
    }
    if (strcmp(verb, "STATS") == 0) {
        return handle_stats(tokens + 1, count - 1, app, out);
    }
    if (strcmp(verb, "UNDO") == 0) {
        return handle_undo(tokens + 1, count - 1, app, out);
    }
    return "UNKNOWN";
}

int main(void) {
    App app;
    app_init(&app);
    char line[8192];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_SIZE];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        TextBuffer out;
        buffer_init(&out);
        const char *error = dispatch(tokens, count, &app, &out);
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else if (out.data != NULL) {
            fputs(out.data, stdout);
        }
        buffer_free(&out);
    }
    app_free(&app);
    return 0;
}
