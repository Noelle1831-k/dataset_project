#include "common.h"

static char *trim_line(char *line) {
    char *start = line;
    char *end;
    while (*start != '\0' && isspace((unsigned char)*start)) start += 1;
    end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) end -= 1;
    *end = '\0';
    return start;
}

static void uppercase_copy(const char *source, char *target) {
    size_t i;
    for (i = 0; source[i] != '\0' && i < 31; ++i) {
        target[i] = (char)toupper((unsigned char)source[i]);
    }
    target[i] = '\0';
}

int main(void) {
    char buffer[2048];
    char upper[32];
    OperationEngine engine;
    Output output;
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *line = trim_line(buffer);
        Command command;
        int success;
        int i;
        if (line[0] == '\0') continue;
        uppercase_copy(line, upper);
        if (strcmp(upper, "EXIT") == 0 || strcmp(upper, "QUIT") == 0) {
            printf("BYE\n");
            break;
        }
        err_clear();
        out_reset(&output);
        if (!lex_parse(line, &command)) {
            printf("ERR %s\n", err_get());
            continue;
        }
        if (strcmp(command.verb, "FILTER") == 0) {
            success = srch_filter(&engine.registry, &command, &output);
        } else if (strcmp(command.verb, "REPORT") == 0) {
            success = met_report(&engine.registry, &engine.journal, &command,
                                 &output);
        } else {
            success = ops_apply(&engine, &command, &output);
        }
        if (!success) {
            printf("ERR %s\n", err_get());
            continue;
        }
        for (i = 0; i < output.count; ++i) printf("%s\n", output.lines[i]);
    }
    return 0;
}
