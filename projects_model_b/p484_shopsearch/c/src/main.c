#include "common.h"

static OperationEngine engine;

static const char *status_name(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_EXISTS: return "EXISTS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        default: return "SYNTAX";
    }
}

static StatusCode dispatch(const char *command, const Tokens *tokens, TextBuf *out) {
    size_t start = 1;
    if (strcmp(command, "REGISTER") == 0) {
        char pid[17];
        StatusCode status = ops_register(&engine, tokens, start, pid, sizeof(pid));
        if (status == ST_OK) met_buf_line(out, "OK REGISTER id=%s", pid);
        return status;
    }
    if (strcmp(command, "UPDATE") == 0) {
        char pid[17];
        StatusCode status = ops_update(&engine, tokens, start, pid, sizeof(pid));
        if (status == ST_OK) met_buf_line(out, "OK UPDATE id=%s", pid);
        return status;
    }
    if (strcmp(command, "REMOVE") == 0) {
        char pid[17];
        StatusCode status = ops_remove(&engine, tokens, start, pid, sizeof(pid));
        if (status == ST_OK) met_buf_line(out, "OK REMOVE id=%s", pid);
        return status;
    }
    if (strcmp(command, "SEARCH") == 0) {
        return srch_search(&engine.registry, tokens, start, out);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return srch_leaderboard(&engine.registry, tokens, start, out);
    }
    if (strcmp(command, "REPORT") == 0) {
        if (tokens->count != 1) return ST_SYNTAX;
        met_report(engine.registry.items, engine.registry.count, out);
        return ST_OK;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t undone = 0;
        int64_t remaining = 0;
        StatusCode status = ops_rollback(&engine, tokens, start, &undone, &remaining);
        if (status == ST_OK) {
            met_buf_line(out, "OK ROLLBACK undone=%" PRId64 " remaining=%" PRId64,
                         undone, remaining);
        }
        return status;
    }
    return ST_SYNTAX;
}

int main(void) {
    static char line[2048];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        StatusCode status = lex_tokenize(line, &tokens);
        if (status != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) continue;
        char command[LEX_TOKEN_CAP];
        size_t length = strlen(tokens.items[0]);
        if (length >= sizeof(command)) length = sizeof(command) - 1;
        for (size_t index = 0; index < length; index++) {
            command[index] = (char)toupper((unsigned char)tokens.items[0][index]);
        }
        command[length] = '\0';
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        TextBuf out;
        met_buf_init(&out);
        status = dispatch(command, &tokens, &out);
        if (status == ST_OK) {
            fputs(out.data, stdout);
        } else {
            printf("ERR %s\n", status_name(status));
        }
    }
    return 0;
}
