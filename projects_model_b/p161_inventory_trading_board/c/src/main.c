#include "common.h"

int main(void) {
    Engine engine;
    memset(&engine, 0, sizeof(engine));
    jrn_init(&engine.journal);
    char line[P161_LINE_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[P161_MAX_TOKENS][P161_TOKEN_MAX];
        int argc = lex_tokenize(line, tokens, P161_MAX_TOKENS);
        if (argc <= 0) {
            continue;
        }
        char cmd[P161_TOKEN_MAX];
        lex_upper(tokens[0], cmd, sizeof(cmd));
        char storage[8192];
        OutBuf out;
        out_init(&out, storage, sizeof(storage));
        bool stop = false;
        if (strcmp(cmd, "REGISTER") == 0) {
            ops_register(&engine, tokens, argc, &out);
        } else if (strcmp(cmd, "POST") == 0) {
            ops_post(&engine, tokens, argc, &out);
        } else if (strcmp(cmd, "BUY") == 0) {
            ops_buy(&engine, tokens, argc, &out);
        } else if (strcmp(cmd, "REMOVE") == 0) {
            ops_remove(&engine, tokens, argc, &out);
        } else if (strcmp(cmd, "FILTER") == 0) {
            ops_filter(&engine, tokens, argc, &out);
        } else if (strcmp(cmd, "RATE") == 0) {
            ops_rate(&engine, tokens, argc, &out);
        } else if (strcmp(cmd, "ROLLBACK") == 0) {
            ops_rollback(&engine, tokens, argc, &out);
        } else if (strcmp(cmd, "EXIT") == 0 || strcmp(cmd, "QUIT") == 0) {
            stop = true;
        } else {
            out_line(&out, "ERR UNKNOWN_CMD %s", cmd);
        }
        if (out.len > 0) {
            fputs(out.text, stdout);
        }
        if (stop) {
            break;
        }
    }
    jrn_destroy(&engine.journal);
    return 0;
}
