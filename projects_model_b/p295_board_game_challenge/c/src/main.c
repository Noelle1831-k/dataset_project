#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_STATE: return "STATE";
        case ST_ENERGY: return "ENERGY";
        case ST_LIMIT: return "LIMIT";
    }
    return "BAD_ARG";
}

static void emit_error(StatusCode status) {
    printf("ERR %s\n", st_code(status));
}

static void handle_command(const char *command, const TokenList *args, OperationEngine *engine) {
    FieldMap fields;
    static const char *const move_keys[3] = {"id", "points", "cost"};
    static const char *const id_keys[1] = {"id"};
    Challenge *challenge = NULL;
    StatusCode status;
    char line[256];
    if (strcmp(command, "INIT") == 0) {
        if (!lex_decode_fields(args, INIT_KEYS, INIT_KEY_COUNT, &fields)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        status = ops_init(engine, &fields, &challenge);
        if (status == ST_OK) printf("OK INIT %s\n", challenge->cid);
        else emit_error(status);
        return;
    }
    if (strcmp(command, "MOVE") == 0) {
        if (!lex_decode_fields(args, move_keys, 3, &fields)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        status = ops_move(engine, &fields, &challenge);
        if (status == ST_OK) {
            printf("OK MOVE %s status=%s score=%d energy=%d moves=%d\n",
                   challenge->cid, challenge->status, challenge->score,
                   challenge->energy, challenge->moves);
        } else {
            emit_error(status);
        }
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!lex_decode_fields(args, id_keys, 1, &fields)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        status = ops_undo(engine, &fields, &challenge);
        if (status == ST_OK) {
            printf("OK UNDO %s status=%s score=%d energy=%d moves=%d\n",
                   challenge->cid, challenge->status, challenge->score,
                   challenge->energy, challenge->moves);
        } else {
            emit_error(status);
        }
        return;
    }
    if (strcmp(command, "SCORE") == 0) {
        if (!lex_decode_fields(args, id_keys, 1, &fields) ||
            !lex_require(&fields, id_keys, 1)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        const char *cid = lex_get(&fields, "id");
        challenge = reg_get(engine->registry, cid);
        if (challenge == NULL) {
            emit_error(ST_NOT_FOUND);
            return;
        }
        met_score(challenge, line, sizeof(line));
        printf("%s\n", line);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        if (!lex_decode_fields(args, QUERY_KEYS, QUERY_KEY_COUNT, &fields)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        Criteria criteria;
        if (!srch_build(&fields, &criteria)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        Challenge *rows[MAX_CHALLENGES];
        const int count = srch_run(engine->registry, &criteria, rows, MAX_CHALLENGES);
        met_query_header(count, line, sizeof(line));
        printf("%s\n", line);
        for (int i = 0; i < count; ++i) {
            met_rank(i + 1, rows[i], line, sizeof(line));
            printf("%s\n", line);
        }
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (args->count > 0) {
            emit_error(ST_BAD_ARG);
            return;
        }
        met_stats(engine->registry, line, sizeof(line));
        printf("%s\n", line);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OperationEngine engine = {&registry, &journal};
    char input[512];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        TokenList tokens;
        if (lex_tokenize(input, &tokens) <= 0) continue;
        char command[TOKEN_LEN];
        strcpy(command, tokens.items[0]);
        for (char *cursor = command; *cursor != '\0'; ++cursor) {
            *cursor = (char)toupper((unsigned char)*cursor);
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count > 1) {
                emit_error(ST_BAD_ARG);
                continue;
            }
            break;
        }
        TokenList args;
        args.count = tokens.count - 1;
        for (int i = 1; i < tokens.count; ++i) strcpy(args.items[i - 1], tokens.items[i]);
        handle_command(command, &args, &engine);
    }
    return 0;
}
