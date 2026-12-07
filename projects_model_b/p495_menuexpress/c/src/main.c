#include "common.h"

void app_rollback(Journal *journal, Repository *repository, const Line *line,
                  Output *output) {
    const char *required[] = {"n"};
    int64_t steps;
    int applied;
    if (lex_schema(line, required, 1, NULL, 0) != ST_OK
        || lex_int(lex_value(line, "n"), 1, 1000, &steps) != ST_OK) {
        out_error(output, "ARG");
        return;
    }
    if (jrn_depth(journal) == 0) {
        out_error(output, "EMPTY");
        return;
    }
    applied = jrn_rollback(journal, repository, (int)steps);
    out_add(output, "OK ROLLBACK applied=%d seq=%" PRId64,
            applied, jrn_sequence(journal));
}

int main(void) {
    static Repository repository;
    static Journal journal;
    char buffer[ME_LINE_MAX];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        const char *cursor = buffer;
        char head[16];
        size_t head_length = 0;
        Line parsed;
        Output output;
        int index;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)
               && head_length + 1 < sizeof(head)) {
            head[head_length] = (char)toupper((unsigned char)*cursor);
            head_length += 1;
            cursor += 1;
        }
        head[head_length] = '\0';
        if (strcmp(head, "EXIT") == 0 || strcmp(head, "QUIT") == 0) {
            break;
        }
        lex_parse(buffer, &parsed);
        if (parsed.syntax) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (parsed.empty) {
            continue;
        }
        out_reset(&output);
        if (strcmp(parsed.command, "REGISTER") == 0) {
            ops_register(&repository, &journal, &parsed, &output);
        } else if (strcmp(parsed.command, "ADD_DISH") == 0) {
            ops_add_dish(&repository, &journal, &parsed, &output);
        } else if (strcmp(parsed.command, "BUILD") == 0) {
            ops_build(&repository, &journal, &parsed, &output);
        } else if (strcmp(parsed.command, "UPDATE") == 0) {
            ops_update(&repository, &journal, &parsed, &output);
        } else if (strcmp(parsed.command, "SEARCH") == 0) {
            srch_command(&repository, &parsed, &output);
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            met_report(&repository, &parsed, &output);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            app_rollback(&journal, &repository, &parsed, &output);
        } else {
            out_error(&output, "UNKNOWN");
        }
        for (index = 0; index < output.count; ++index) {
            printf("%s\n", output.lines[index]);
        }
    }
    return 0;
}
