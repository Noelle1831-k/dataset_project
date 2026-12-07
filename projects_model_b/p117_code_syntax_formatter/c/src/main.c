#include "common.h"

static const char *const k_none[] = {NULL};
static const char *const k_register_allowed[] = {"id", "lang", "indent", "code", NULL};
static const char *const k_register_required[] = {"id", "lang", "indent", "code", NULL};
static const char *const k_update_allowed[] = {"id", "code", "indent", NULL};
static const char *const k_id_required[] = {"id", NULL};
static const char *const k_id_allowed[] = {"id", NULL};
static const char *const k_rollback_allowed[] = {"id", "steps", NULL};
static const char *const k_leaderboard_allowed[] = {"limit", "lang", "grade", NULL};

static bool blank_line(const char *line) {
    for (int index = 0; line[index] != '\0'; index += 1) {
        if (!isspace((unsigned char)line[index])) {
            return false;
        }
    }
    return true;
}

static const char *param_value(const Params *params, const char *key) {
    for (int index = 0; index < params->count; index += 1) {
        if (strcmp(params->items[index].key, key) == 0) {
            return params->items[index].value;
        }
    }
    return NULL;
}

static void print_error(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: printf("ERR SYNTAX\n"); break;
        case ST_BAD_ARG: printf("ERR ARG\n"); break;
        case ST_NOT_FOUND: printf("ERR NOT_FOUND\n"); break;
        case ST_EXISTS: printf("ERR EXISTS\n"); break;
        case ST_RANGE: printf("ERR RANGE\n"); break;
        case ST_UNKNOWN: printf("ERR UNKNOWN_CMD\n"); break;
        case ST_EMPTY: printf("ERR EMPTY\n"); break;
        default: printf("ERR ARG\n"); break;
    }
}

static StatusCode parse_grade(const Params *params, char grade[8], const char **pointer) {
    const char *text = param_value(params, "grade");
    if (text == NULL) {
        *pointer = NULL;
        return ST_OK;
    }
    size_t length = strlen(text);
    if (length == 0 || length >= 8) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index <= length; index += 1) {
        grade[index] = (char)toupper((unsigned char)text[index]);
    }
    if (strcmp(grade, "CLEAN") != 0 && strcmp(grade, "WARN") != 0 &&
        strcmp(grade, "COMPLEX") != 0 && strcmp(grade, "RAW") != 0) {
        return ST_BAD_ARG;
    }
    *pointer = grade;
    return ST_OK;
}

int main(void) {
    OperationEngine engine;
    char line[4096];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (blank_line(line)) {
            continue;
        }
        char command[MAX_CMD];
        Params params;
        StatusCode status = lex_parse_line(line, command, &params);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            status = lex_require(&params, k_none, k_none);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            break;
        }
        if (strcmp(command, "REGISTER") == 0) {
            char ident[MAX_ID + 1];
            char lang[5];
            char code[MAX_CODE + 1];
            int indent = 0;
            status = lex_require(&params, k_register_allowed, k_register_required);
            if (status == ST_OK) status = lex_get_id(&params, "id", ident);
            if (status == ST_OK) status = lex_get_lang(&params, "lang", lang);
            if (status == ST_OK) status = lex_get_int(&params, "indent", 2, 8, &indent);
            if (status == ST_OK) status = lex_get_code(&params, "code", code);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            Document out;
            status = ops_register(&engine, ident, lang, indent, code, &out);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            printf("OK REGISTER id=%s lang=%s indent=%d rev=%d\n",
                   out.ident, out.lang, out.indent, out.revision);
            continue;
        }
        if (strcmp(command, "UPDATE") == 0) {
            if (!lex_has(&params, "code") && !lex_has(&params, "indent")) {
                print_error(ST_BAD_ARG);
                continue;
            }
            char ident[MAX_ID + 1];
            char code[MAX_CODE + 1];
            const char *code_pointer = NULL;
            int indent = 0;
            const int *indent_pointer = NULL;
            status = lex_require(&params, k_update_allowed, k_id_required);
            if (status == ST_OK) status = lex_get_id(&params, "id", ident);
            if (status == ST_OK && lex_has(&params, "code")) {
                status = lex_get_code(&params, "code", code);
                code_pointer = code;
            }
            if (status == ST_OK && lex_has(&params, "indent")) {
                status = lex_get_int(&params, "indent", 2, 8, &indent);
                indent_pointer = &indent;
            }
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            Document out;
            status = ops_update(&engine, ident, code_pointer, indent_pointer, &out);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            printf("OK UPDATE id=%s rev=%d\n", out.ident, out.revision);
            continue;
        }
        if (strcmp(command, "FORMAT") == 0) {
            char ident[MAX_ID + 1];
            status = lex_require(&params, k_id_allowed, k_id_required);
            if (status == ST_OK) status = lex_get_id(&params, "id", ident);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            Document out;
            FormatResult result;
            status = ops_format(&engine, ident, &out, &result);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            met_render_format(&out, &result);
            continue;
        }
        if (strcmp(command, "REMOVE") == 0) {
            char ident[MAX_ID + 1];
            status = lex_require(&params, k_id_allowed, k_id_required);
            if (status == ST_OK) status = lex_get_id(&params, "id", ident);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            Document out;
            status = ops_remove(&engine, ident, &out);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            printf("OK REMOVE id=%s rev=%d\n", out.ident, out.revision);
            continue;
        }
        if (strcmp(command, "ROLLBACK") == 0) {
            char ident[MAX_ID + 1];
            int steps = 1;
            status = lex_require(&params, k_rollback_allowed, k_id_required);
            if (status == ST_OK) status = lex_get_id(&params, "id", ident);
            if (status == ST_OK && lex_has(&params, "steps")) {
                status = lex_steps(&params, "steps", &steps);
            }
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            Document out;
            status = ops_rollback(&engine, ident, steps, &out);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            printf("OK ROLLBACK id=%s rev=%d steps=%d\n", out.ident, out.revision, steps);
            continue;
        }
        if (strcmp(command, "LEADERBOARD") == 0) {
            int limit = 3;
            char lang[5];
            char grade[8];
            const char *lang_pointer = NULL;
            const char *grade_pointer = NULL;
            status = lex_require(&params, k_leaderboard_allowed, k_none);
            if (status == ST_OK && lex_has(&params, "limit")) {
                status = lex_get_int(&params, "limit", 1, 10, &limit);
            }
            if (status == ST_OK && lex_has(&params, "lang")) {
                status = lex_get_lang(&params, "lang", lang);
                lang_pointer = lang;
            }
            if (status == ST_OK) {
                status = parse_grade(&params, grade, &grade_pointer);
            }
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            status = ops_leaderboard(&engine, limit, lang_pointer, grade_pointer);
            if (status != ST_OK) {
                print_error(status);
            }
            continue;
        }
        print_error(ST_UNKNOWN);
    }
    return 0;
}
