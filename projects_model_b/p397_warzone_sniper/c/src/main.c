#include "common.h"

static void main_consume_line(void) {
    int value = 0;
    while ((value = fgetc(stdin)) != EOF && value != '\n') {
        continue;
    }
}

static void main_print_error(const char *error) {
    printf("ERR %s\n", error);
}

int main(void) {
    Engine *engine = (Engine *)calloc(1, sizeof(Engine));
    if (engine == NULL) {
        return 1;
    }
    ops_engine_init(engine);
    char raw[SNIPER_LINE_MAX + 2];
    char error[ERROR_MAX];
    Response response;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        const size_t length = strlen(raw);
        if (length > 0 && raw[length - 1] != '\n' && !feof(stdin)) {
            main_consume_line();
            main_print_error("BAD_SYNTAX");
            continue;
        }
        response.count = 0;
        LexLine line;
        const StatusCode parsed = lex_parse_line(raw, &line, error, sizeof(error));
        if (parsed == ST_EMPTY) {
            continue;
        }
        if (parsed != ST_OK) {
            main_print_error(error);
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            if (lex_require_no_args(&line, error, sizeof(error)) != ST_OK) {
                main_print_error(error);
                continue;
            }
            break;
        }
        StatusCode status = ST_OK;
        if (strcmp(line.command, "INIT") == 0) {
            status = ops_initialize(engine, &line, &response, error, sizeof(error));
        } else if (strcmp(line.command, "TARGET") == 0) {
            status = ops_add_target(engine, &line, &response, error, sizeof(error));
        } else if (strcmp(line.command, "ENGAGE") == 0) {
            status = ops_engage(engine, &line, &response, error, sizeof(error));
        } else if (strcmp(line.command, "UNDO") == 0) {
            status = ops_undo(engine, &line, &response, error, sizeof(error));
        } else if (strcmp(line.command, "FILTER") == 0) {
            if (!engine->mission.initialized) {
                snprintf(error, sizeof(error), "%s", "NO_MISSION");
                status = ST_BAD_ARG;
            } else {
                status = srch_execute(&engine->registry, &line, &response,
                                      error, sizeof(error));
            }
        } else if (strcmp(line.command, "REPORT") == 0) {
            status = ops_report(engine, &line, &response, error, sizeof(error));
        } else if (strcmp(line.command, "STATS") == 0) {
            if (lex_require_no_args(&line, error, sizeof(error)) != ST_OK) {
                status = ST_BAD_ARG;
            } else if (!engine->mission.initialized) {
                snprintf(error, sizeof(error), "%s", "NO_MISSION");
                status = ST_BAD_ARG;
            } else {
                status = met_summarize(&engine->registry, &line, &response,
                                       error, sizeof(error));
            }
        } else {
            snprintf(error, sizeof(error), "%s", "UNKNOWN_CMD");
            status = ST_BAD_ARG;
        }
        if (status != ST_OK) {
            main_print_error(error);
            continue;
        }
        for (int index = 0; index < response.count; ++index) {
            printf("%s\n", response.lines[index]);
        }
    }
    free(engine);
    return 0;
}
