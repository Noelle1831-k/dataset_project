#include "common.h"

static void trim_line(char *line) {
    size_t len = strlen(line);
    char *start = line;
    while (len > 0 && isspace((unsigned char)line[len - 1])) {
        line[len - 1] = '\0';
        len -= 1;
    }
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start += 1;
    }
    if (start != line) {
        memmove(line, start, strlen(start) + 1);
    }
}

static const char **schema_for(const char *cmd, int *count) {
    static const char *REGISTER_KEYS[] = {
        "id", "path", "bytes", "files", "tier", "depth", "status"};
    static const char *UPDATE_KEYS[] = {
        "id", "bytes", "files", "depth", "tier", "status"};
    static const char *ID_KEYS[] = {"id"};
    static const char *ROLLBACK_KEYS[] = {"steps"};
    static const char *FILTER_KEYS[] = {
        "tier", "status", "min_bytes", "max_bytes", "depth", "sort", "order", "limit"};
    *count = 0;
    if (strcmp(cmd, "REGISTER") == 0) {
        *count = 7;
        return REGISTER_KEYS;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        *count = 6;
        return UPDATE_KEYS;
    }
    if (strcmp(cmd, "REMOVE") == 0) {
        *count = 1;
        return ID_KEYS;
    }
    if (strcmp(cmd, "ROLLBACK") == 0) {
        *count = 1;
        return ROLLBACK_KEYS;
    }
    if (strcmp(cmd, "FILTER") == 0) {
        *count = 8;
        return FILTER_KEYS;
    }
    if (strcmp(cmd, "REPORT") == 0) {
        return ID_KEYS;
    }
    if (strcmp(cmd, "INSPECT") == 0) {
        *count = 1;
        return ID_KEYS;
    }
    return NULL;
}

int main(void) {
    Engine engine;
    CliError err;
    char line[4096];
    ops_init(&engine, &err);
    while (fgets(line, sizeof line, stdin) != NULL) {
        LexedLine lexed;
        Args args;
        OutLines out;
        int key_count = 0;
        const char **keys;
        bool ok = false;
        bool multi = false;
        char result[512];
        trim_line(line);
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }
        if (!lex_tokenize(line, &lexed, &err)) {
            printf("ERR %s\n", st_name(err.code));
            continue;
        }
        if (strcmp(lexed.cmd, "EXIT") == 0 || strcmp(lexed.cmd, "QUIT") == 0) {
            break;
        }
        keys = schema_for(lexed.cmd, &key_count);
        if (keys == NULL) {
            err_set(&err, ST_SYNTAX, "unknown command");
            printf("ERR %s\n", st_name(err.code));
            continue;
        }
        if (!lex_pairs(&lexed, keys, key_count, &args, &err)) {
            printf("ERR %s\n", st_name(err.code));
            continue;
        }
        out_init(&out);
        if (strcmp(lexed.cmd, "REGISTER") == 0) {
            ok = ops_register(&engine, &args, result, sizeof result, &err);
        } else if (strcmp(lexed.cmd, "UPDATE") == 0) {
            ok = ops_update(&engine, &args, result, sizeof result, &err);
        } else if (strcmp(lexed.cmd, "REMOVE") == 0) {
            ok = ops_remove(&engine, &args, result, sizeof result, &err);
        } else if (strcmp(lexed.cmd, "ROLLBACK") == 0) {
            ok = ops_rollback(&engine, &args, result, sizeof result, &err);
        } else if (strcmp(lexed.cmd, "FILTER") == 0) {
            ok = met_filter(&engine.reg, &args, &out, &err);
            multi = true;
        } else if (strcmp(lexed.cmd, "REPORT") == 0) {
            ok = met_report(&engine.reg, &out);
            multi = true;
        } else if (strcmp(lexed.cmd, "INSPECT") == 0) {
            const char *raw = args_get(&args, "id");
            char id[LEX_ID_MAX + 1];
            if (raw == NULL) {
                err_set(&err, ST_ARG_REQUIRED, "missing id");
            } else if (!lex_id(raw, id, &err)) {
                ok = false;
            } else {
                ok = met_inspect(&engine.reg, id, result, sizeof result, &err);
            }
        }
        if (ok) {
            if (multi) {
                for (size_t i = 0; i < out.count; ++i) {
                    printf("%s\n", out.lines[i]);
                }
            } else {
                printf("%s\n", result);
            }
        } else {
            printf("ERR %s\n", st_name(err.code));
        }
        out_free(&out);
    }
    ops_free(&engine);
    return 0;
}
