#include "common.h"

static StatusCode main_dispatch(Engine *eng, const TokenList *tokens,
                                OutBuf *out, OpError *err) {
    char verb[TOKEN_LEN];
    snprintf(verb, sizeof(verb), "%s", tokens->tokens[0]);
    lex_upcase(verb);
    if (strcmp(verb, "REGISTER") == 0) {
        return ops_register(eng, tokens, out, err);
    }
    if (strcmp(verb, "UPDATE") == 0) {
        return ops_update(eng, tokens, out, err);
    }
    if (strcmp(verb, "REMOVE") == 0) {
        return ops_remove(eng, tokens, out, err);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        return ops_rollback(eng, tokens, out, err);
    }
    if (strcmp(verb, "FILTER") == 0) {
        return srch_filter(eng, tokens, out, err);
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        return srch_leaderboard(eng, tokens, out, err);
    }
    if (strcmp(verb, "REPORT") == 0) {
        return met_report(eng, tokens, out, err);
    }
    err->code = ST_SYNTAX;
    err->field = "unknown_command";
    snprintf(err->value, sizeof(err->value), "%s", tokens->tokens[0]);
    return err->code;
}

static bool main_stop_word(const TokenList *tokens) {
    char verb[TOKEN_LEN];
    snprintf(verb, sizeof(verb), "%s", tokens->tokens[0]);
    lex_upcase(verb);
    return strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0;
}

static void main_session(void) {
    Registry registry;
    Journal journal;
    Engine engine;
    if (!reg_init(&registry)) {
        printf("ERR MEMORY field=registry\n");
        return;
    }
    if (!jrn_init(&journal, JOURNAL_LIMIT)) {
        reg_free(&registry);
        printf("ERR MEMORY field=journal\n");
        return;
    }
    engine.reg = &registry;
    engine.jrn = &journal;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length--;
        }
        TokenList tokens;
        if (lex_split(line, &tokens) == 0) {
            continue;
        }
        if (main_stop_word(&tokens)) {
            printf("BYE\n");
            fflush(stdout);
            break;
        }
        OutBuf out;
        out_init(&out);
        OpError err;
        memset(&err, 0, sizeof(err));
        StatusCode code = main_dispatch(&engine, &tokens, &out, &err);
        if (code == ST_OK) {
            fputs(out.data, stdout);
        } else {
            char message[256];
            met_render_error(&err, message, sizeof(message));
            printf("%s\n", message);
        }
        fflush(stdout);
    }
    jrn_free(&journal);
    reg_free(&registry);
}

int main(void) {
    main_session();
    return 0;
}
