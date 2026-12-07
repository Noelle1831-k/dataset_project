#include "common.h"

static bool is_exit_word(const char *line) {
    const char *cursor = line;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    size_t length = 0;
    while (cursor[length] != '\0' && !isspace((unsigned char)cursor[length])) {
        length++;
    }
    if (length != 4) {
        return false;
    }
    char word[5];
    for (size_t index = 0; index < 4; index++) {
        word[index] = (char)toupper((unsigned char)cursor[index]);
    }
    word[4] = '\0';
    return strcmp(word, "EXIT") == 0 || strcmp(word, "QUIT") == 0;
}

int main(void) {
    static Engine engine;
    static char out[OUT_CAP];
    char line[1024];
    ops_init(&engine);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        size_t start = 0;
        while (line[start] != '\0' && isspace((unsigned char)line[start])) {
            start++;
        }
        if (line[start] == '\0') {
            continue;
        }
        if (is_exit_word(line + start)) {
            break;
        }
        ParsedLine parsed;
        const char *err = NULL;
        StatusCode status = lex_tokenize(line, &parsed, &err);
        if (status != ST_OK) {
            printf("ERR %s\n", err);
            continue;
        }
        FieldMap values;
        status = lex_field_map(&parsed, &values, &err);
        if (status != ST_OK) {
            printf("ERR %s\n", err);
            continue;
        }
        out[0] = '\0';
        if (ops_handles(parsed.command)) {
            status = ops_execute(&engine, parsed.command, &values, out, sizeof(out));
        } else if (strcmp(parsed.command, "FILTER") == 0) {
            status = srch_filter(&engine.reg, &values, out, sizeof(out), &err);
        } else if (strcmp(parsed.command, "LEADERBOARD") == 0) {
            status = srch_leaderboard(&engine.reg, &values, out, sizeof(out), &err);
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            if (values.count > 0) {
                err = "EXTRA_ARG";
                status = ST_BAD_ARG;
            } else {
                status = met_report(&engine.reg, out, sizeof(out), &err);
            }
        } else {
            err = "UNKNOWN_CMD";
            status = ST_BAD_ARG;
        }
        if (status == ST_OK) {
            fputs(out, stdout);
        } else {
            const char *code = err != NULL ? err : engine.err;
            printf("ERR %s\n", code != NULL ? code : "INTERNAL");
        }
    }
    return 0;
}
