#include "common.h"

static void cli_report(Registry *reg, Journal *journal, const Command *cmd) {
    const char *allowed[] = {"top"};
    char error[8];
    if (lex_require_keys(cmd, allowed, 1, NULL, 0, error) != ST_OK) {
        printf("ERR %s\n", error);
        return;
    }
    int top = 0;
    bool bounded = false;
    if (lex_has_arg(cmd, "top")) {
        int64_t raw = 0;
        if (lex_parse_int(lex_arg(cmd, "top"), 1, 10, &raw) != ST_OK) {
            printf("ERR ARG\n");
            return;
        }
        top = (int)raw;
        bounded = true;
    }
    Shape ordered[REG_MAX];
    const int count = reg_ordered(reg, ordered, REG_MAX);
    MetSummary summary;
    met_summarize(ordered, count, &summary);
    char line[OUT_LINE_MAX];
    met_format_report(line, &summary, jrn_version(journal));
    printf("%s\n", line);
    if (bounded) {
        Shape rows[10];
        const int found = srch_leaderboard(reg, rows, top);
        for (int i = 0; i < found; ++i) {
            met_format_top(line, i + 1, &rows[i]);
            printf("%s\n", line);
        }
    }
}

static void cli_filter(Registry *reg, const Command *cmd) {
    Shape rows[REG_MAX];
    int count = 0;
    char error[8];
    if (srch_filter(reg, cmd, rows, &count, error) != ST_OK) {
        printf("ERR %s\n", error);
        return;
    }
    printf("FILTER count=%d\n", count);
    char line[OUT_LINE_MAX];
    for (int i = 0; i < count; ++i) {
        met_format_match(line, &rows[i]);
        printf("%s\n", line);
    }
    printf("END count=%d\n", count);
}

static void cli_inspect(Registry *reg, const Command *cmd) {
    const char *allowed[] = {"id"};
    const char *required[] = {"id"};
    char error[8];
    if (lex_require_keys(cmd, allowed, 1, required, 1, error) != ST_OK) {
        printf("ERR %s\n", error);
        return;
    }
    const Shape *shape = reg_get(reg, lex_arg(cmd, "id"));
    if (shape == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    char line[OUT_LINE_MAX];
    met_format_shape(line, shape);
    printf("%s\n", line);
}

static int cli_dispatch(Registry *reg, Journal *journal, const Command *cmd) {
    char line[OUT_LINE_MAX];
    if (strcmp(cmd->name, "REGISTER") == 0) {
        ops_register(reg, journal, cmd, line);
        printf("%s\n", line);
    } else if (strcmp(cmd->name, "TRANSFORM") == 0) {
        ops_transform(reg, journal, cmd, line);
        printf("%s\n", line);
    } else if (strcmp(cmd->name, "REMOVE") == 0) {
        ops_remove(reg, journal, cmd, line);
        printf("%s\n", line);
    } else if (strcmp(cmd->name, "ROLLBACK") == 0) {
        ops_rollback(reg, journal, cmd, line);
        printf("%s\n", line);
    } else if (strcmp(cmd->name, "INSPECT") == 0) {
        cli_inspect(reg, cmd);
    } else if (strcmp(cmd->name, "FILTER") == 0) {
        cli_filter(reg, cmd);
    } else if (strcmp(cmd->name, "REPORT") == 0) {
        cli_report(reg, journal, cmd);
    } else if (strcmp(cmd->name, "EXIT") == 0 || strcmp(cmd->name, "QUIT") == 0) {
        char error[8];
        if (lex_require_keys(cmd, NULL, 0, NULL, 0, error) != ST_OK) {
            printf("ERR %s\n", error);
            return 0;
        }
        return 1;
    } else {
        printf("ERR CMD\n");
    }
    return 0;
}

int main(void) {
    Registry reg;
    Journal journal;
    reg_init(&reg);
    if (!jrn_init(&journal)) {
        return 0;
    }
    char input[512];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        Command cmd;
        char error[8];
        const StatusCode status = lex_parse_line(input, &cmd, error);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", error);
            continue;
        }
        if (cli_dispatch(&reg, &journal, &cmd)) {
            break;
        }
    }
    return 0;
}
