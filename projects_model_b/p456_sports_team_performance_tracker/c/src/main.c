#include "common.h"

static void emit_error(StatusCode status, const char *detail) {
    char line[128];
    lex_format_error(status, detail, line, sizeof(line));
    printf("%s\n", line);
}

static void emit_lines(const LineList *list) {
    for (int index = 0; index < list->count; ++index) {
        printf("%s\n", list->lines[index]);
    }
}

int main(void) {
    static Registry registry;
    static Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OpsContext context = {&registry, &journal};
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command command;
        StatusCode status = lex_tokenize(line, &command);
        if (status != ST_OK) {
            emit_error(ST_SYNTAX, "");
            continue;
        }
        if (command.name[0] == '\0') {
            continue;
        }
        if (strcmp(command.name, "EXIT") == 0 || strcmp(command.name, "QUIT") == 0) {
            if (command.argc > 0) {
                emit_error(ST_BAD_ARG, command.args[0].key);
                continue;
            }
            break;
        }
        char output[OUT_LINE_CAP];
        LineList lines;
        char detail[32];
        if (strcmp(command.name, "REGISTER") == 0) {
            status = ops_register(&context, &command, output, sizeof(output));
        } else if (strcmp(command.name, "AMEND") == 0) {
            status = ops_amend(&context, &command, output, sizeof(output));
        } else if (strcmp(command.name, "RECORD") == 0) {
            status = ops_record(&context, &command, output, sizeof(output));
        } else if (strcmp(command.name, "ROLLBACK") == 0) {
            status = ops_rollback(&context, &command, output, sizeof(output));
        } else if (strcmp(command.name, "REPORT") == 0) {
            status = met_report(&registry, &command, &lines, detail, sizeof(detail));
            if (status == ST_OK) {
                emit_lines(&lines);
            } else {
                emit_error(status, detail);
            }
            continue;
        } else if (strcmp(command.name, "FILTER") == 0) {
            status = srch_filter(&registry, &command, &lines, detail, sizeof(detail));
            if (status == ST_OK) {
                emit_lines(&lines);
            } else {
                emit_error(status, detail);
            }
            continue;
        } else if (strcmp(command.name, "LEADERBOARD") == 0) {
            status = srch_leaderboard(&registry, &command, &lines, detail, sizeof(detail));
            if (status == ST_OK) {
                emit_lines(&lines);
            } else {
                emit_error(status, detail);
            }
            continue;
        } else {
            char unknown[64];
            snprintf(unknown, sizeof(unknown), "cmd=%s", command.name);
            emit_error(ST_UNKNOWN, unknown);
            continue;
        }
        if (status == ST_OK) {
            printf("%s\n", output);
        } else {
            emit_error(status, output);
        }
    }
    return 0;
}
