#include "app.h"

#include <stdarg.h>

void reply_line(Reply *reply, const char *text) {
    if (reply->count >= MAX_REPLY) {
        return;
    }
    snprintf(reply->lines[reply->count].line, REPLY_LEN, "%s", text);
    reply->count += 1;
}

void reply_format(Reply *reply, const char *fmt, ...) {
    if (reply->count >= MAX_REPLY) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(reply->lines[reply->count].line, REPLY_LEN, fmt, args);
    va_end(args);
    reply->count += 1;
}

void cmd_undo(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply) {
    if (tokens->count != 1) {
        reply->count = 0;
        reply_line(reply, "ERR ARGS");
        return;
    }
    rewind_stack(store, stack, reply);
}

int dispatch(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply) {
    char name[TOKEN_LEN];
    reply->count = 0;
    command_name(tokens, name, TOKEN_LEN);
    if (name[0] == '\0') {
        return 1;
    }
    if (strcmp(name, "QUIT") == 0) {
        return 0;
    }
    if (strcmp(name, "CAR") == 0) {
        cmd_car(store, stack, tokens, reply);
        return 1;
    }
    if (strcmp(name, "TRACK") == 0) {
        cmd_track(store, stack, tokens, reply);
        return 1;
    }
    if (strcmp(name, "RUN") == 0) {
        cmd_run(store, stack, tokens, reply);
        return 1;
    }
    if (strcmp(name, "UNDO") == 0) {
        cmd_undo(store, stack, tokens, reply);
        return 1;
    }
    if (strcmp(name, "BEST") == 0) {
        cmd_best(store, stack, tokens, reply);
        return 1;
    }
    if (strcmp(name, "QUERY") == 0) {
        cmd_query(store, stack, tokens, reply);
        return 1;
    }
    if (strcmp(name, "STATS") == 0) {
        cmd_stats(store, stack, tokens, reply);
        return 1;
    }
    reply_line(reply, "ERR UNKNOWN");
    return 1;
}

int serve(void) {
    static Store store;
    static UndoStack stack;
    store_init(&store);
    stack_init(&stack);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        if (!tokenize_line(line, &tokens)) {
            continue;
        }
        Reply reply;
        reply.count = 0;
        int alive = dispatch(&store, &stack, &tokens, &reply);
        if (!alive) {
            return 0;
        }
        for (int i = 0; i < reply.count; i += 1) {
            printf("%s\n", reply.lines[i].line);
        }
    }
    return 0;
}

int main(void) {
    return serve();
}
