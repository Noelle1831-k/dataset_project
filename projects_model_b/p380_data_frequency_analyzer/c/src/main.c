#include "common.h"

#define MAIN_LINE_MAX 4096

static int route(Engine *engine, const LexLine *lex, Reply *reply) {
    const char *verb = lex->items[0];
    size_t argc = lex->count - 1;
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
        if (argc != 0) {
            reply_add(reply, ERR_SYNTAX);
            return 0;
        }
        return 1;
    }
    if (strcmp(verb, "REGISTER") == 0) {
        if (argc != 2) {
            reply_add(reply, ERR_SYNTAX);
            return 0;
        }
        if (!lex_id(lex->items[1]) || !lex_label(lex->items[2])) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        ops_register(engine, lex->items[1], lex->items[2], reply);
        return 0;
    }
    if (strcmp(verb, "ADD") == 0) {
        int64_t value = 0;
        if (argc != 2) {
            reply_add(reply, ERR_SYNTAX);
            return 0;
        }
        if (!lex_id(lex->items[1])) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        if (lex_int(lex->items[2], &value) != ST_OK) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        ops_add(engine, lex->items[1], value, reply);
        return 0;
    }
    if (strcmp(verb, "FREQ") == 0 || strcmp(verb, "STATS") == 0 ||
        strcmp(verb, "INSPECT") == 0) {
        if (argc != 1) {
            reply_add(reply, ERR_SYNTAX);
            return 0;
        }
        if (!lex_id(lex->items[1])) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        if (strcmp(verb, "FREQ") == 0) {
            ops_freq(engine, lex->items[1], reply);
        } else if (strcmp(verb, "STATS") == 0) {
            ops_stats(engine, lex->items[1], reply);
        } else {
            ops_inspect(engine, lex->items[1], reply);
        }
        return 0;
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        int64_t limit = 0;
        if (argc != 2) {
            reply_add(reply, ERR_SYNTAX);
            return 0;
        }
        if (!lex_id(lex->items[1])) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        if (lex_int(lex->items[2], &limit) != ST_OK) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        if (limit < 1 || limit > DOM_TOP_K_MAX) {
            reply_add(reply, ERR_RANGE);
            return 0;
        }
        ops_leaderboard(engine, lex->items[1], (size_t)limit, reply);
        return 0;
    }
    if (strcmp(verb, "FILTER") == 0) {
        int64_t low = 0;
        int64_t high = 0;
        if (argc != 3) {
            reply_add(reply, ERR_SYNTAX);
            return 0;
        }
        if (!lex_id(lex->items[1])) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        if (lex_int(lex->items[2], &low) != ST_OK ||
            lex_int(lex->items[3], &high) != ST_OK) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        if (low > high) {
            reply_add(reply, ERR_RANGE);
            return 0;
        }
        ops_filter(engine, lex->items[1], low, high, reply);
        return 0;
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        int64_t steps = 0;
        if (argc != 1) {
            reply_add(reply, ERR_SYNTAX);
            return 0;
        }
        if (lex_int(lex->items[1], &steps) != ST_OK) {
            reply_add(reply, ERR_BAD_ARG);
            return 0;
        }
        if (steps < 0 || steps > DOM_ROLLBACK_MAX) {
            reply_add(reply, ERR_RANGE);
            return 0;
        }
        ops_rollback(engine, (size_t)steps, reply);
        return 0;
    }
    reply_add(reply, ERR_UNKNOWN);
    return 0;
}

int main(void) {
    Registry registry;
    Engine engine;
    Reply reply;
    LexLine lex;
    char line[MAIN_LINE_MAX];

    reg_init(&registry);
    eng_init(&engine, &registry);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (lex_tokenize(line, &lex) == 0) {
            continue;
        }
        reply_init(&reply);
        int stop = route(&engine, &lex, &reply);
        for (size_t index = 0; index < reply.count; index += 1) {
            fputs(reply.items[index], stdout);
            fputc('\n', stdout);
        }
        reply_free(&reply);
        if (stop) {
            break;
        }
    }
    eng_free(&engine);
    reg_free(&registry);
    return 0;
}
