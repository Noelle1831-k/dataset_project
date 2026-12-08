#include "common.h"

static void emit(Output *out, const char *text) {
    out->count = 1;
    snprintf(out->lines[0], OUTPUT_LEN, "%s", text);
}

static void uppercase_copy(const char *source, char *target, size_t size) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < size) {
        target[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    target[index] = '\0';
}

static void query_filter(OperationEngine *engine, const char **args, Output *out) {
    char role_token[16];
    char role[16];
    uppercase_copy(args[0], role_token, sizeof(role_token));
    out->count = 0;
    if (strcmp(role_token, "ALL") == 0) {
        snprintf(role, sizeof(role), "%s", "ALL");
    } else if (!lex_decode_role(args[0], role, sizeof(role))) {
        emit(out, "ERR BAD_ROLE");
        return;
    }
    int64_t low = 0;
    int64_t high = 0;
    if (!lex_decode_int(args[1], 0, 10000, &low) ||
        !lex_decode_int(args[2], 0, 10000, &high) || low > high) {
        emit(out, "ERR BAD_ARG");
        return;
    }
    size_t count = 0;
    Color *values = reg_values(engine->repo, &count);
    Color *selected = NULL;
    if (count > 0) {
        selected = (Color *)malloc(sizeof(Color) * count);
    }
    int found = 0;
    if (selected != NULL) {
        found = srch_filter(values, count, role, (int)low, (int)high, selected);
    }
    free(values);
    if (found == 0) {
        emit(out, "NONE");
        free(selected);
        return;
    }
    for (int index = 0; index < found && out->count < OUTPUT_LINES; ++index) {
        dom_render(&selected[index], out->lines[out->count], OUTPUT_LEN);
        ++out->count;
    }
    free(selected);
}

static void query_leaderboard(OperationEngine *engine, const char **args, Output *out) {
    int64_t limit = 0;
    if (!lex_decode_int(args[0], 1, 1000000, &limit)) {
        emit(out, "ERR BAD_ARG");
        return;
    }
    size_t count = 0;
    Color *values = reg_values(engine->repo, &count);
    Color *ranked = NULL;
    if (count > 0) {
        ranked = (Color *)malloc(sizeof(Color) * count);
    }
    int found = 0;
    if (ranked != NULL) {
        found = srch_leaderboard(values, count, (int)limit, ranked);
    }
    free(values);
    if (found == 0) {
        emit(out, "NONE");
        free(ranked);
        return;
    }
    out->count = 0;
    for (int index = 0; index < found && out->count < OUTPUT_LINES; ++index) {
        snprintf(out->lines[out->count], OUTPUT_LEN,
                 "RANK rank=%d id=%s score=%d",
                 index + 1, ranked[index].ident, ranked[index].score);
        ++out->count;
    }
    free(ranked);
}

static void dispatch(const char *command, const char **args, int argc,
                     OperationEngine *engine, Output *out) {
    if (strcmp(command, "DEFINE") == 0) {
        ops_define(engine, args, argc, out);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(engine, args, argc, out);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(engine, args, argc, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(engine, args, argc, out);
    } else if (strcmp(command, "FILTER") == 0) {
        query_filter(engine, args, out);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        query_leaderboard(engine, args, out);
    } else if (strcmp(command, "REPORT") == 0) {
        size_t count = 0;
        Color *values = reg_values(engine->repo, &count);
        met_report(values, count, out);
        free(values);
    } else {
        emit(out, "ERR UNKNOWN_CMD");
    }
}

int main(void) {
    Registry repo;
    Journal journal;
    OperationEngine engine;
    if (!reg_init(&repo)) {
        return 0;
    }
    if (!jrn_init(&journal, 10000)) {
        reg_free(&repo);
        return 0;
    }
    if (!ops_init(&engine, &repo, &journal)) {
        jrn_free(&journal);
        reg_free(&repo);
        return 0;
    }
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexTokens tokens;
        lex_split(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char command[TOKEN_LEN];
        uppercase_copy(tokens.items[0], command, sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR ARITY\n");
                continue;
            }
            break;
        }
        const char *args[MAX_TOKENS];
        for (int index = 1; index < tokens.count; ++index) {
            args[index - 1] = tokens.items[index];
        }
        const int argc = tokens.count - 1;
        const bool known = strcmp(command, "DEFINE") == 0 ||
                           strcmp(command, "UPDATE") == 0 ||
                           strcmp(command, "REMOVE") == 0 ||
                           strcmp(command, "ROLLBACK") == 0 ||
                           strcmp(command, "FILTER") == 0 ||
                           strcmp(command, "LEADERBOARD") == 0 ||
                           strcmp(command, "REPORT") == 0;
        Output out;
        out.count = 0;
        if (!known) {
            emit(&out, "ERR UNKNOWN_CMD");
        } else if (!lex_check_arity(command, argc)) {
            emit(&out, "ERR ARITY");
        } else {
            dispatch(command, args, argc, &engine, &out);
        }
        for (int index = 0; index < out.count; ++index) {
            printf("%s\n", out.lines[index]);
        }
        fflush(stdout);
    }
    jrn_free(&journal);
    reg_free(&repo);
    return 0;
}
