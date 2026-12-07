#include "common.h"

static Registry registry;
static Journal journal;

static bool is_blank(const char *line) {
    for (size_t i = 0; line[i] != '\0'; ++i) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

static void emit_result(StatusCode status, const OpsResult *result, int kind) {
    char line[256];
    if (status != ST_OK) {
        met_render_error(status, line, sizeof(line));
        printf("%s\n", line);
        return;
    }
    if (kind == 1) {
        met_render_register(result, line, sizeof(line));
    } else if (kind == 2 || kind == 3) {
        met_render_status(result, line, sizeof(line));
    } else if (kind == 4) {
        met_render_remove(result, line, sizeof(line));
    } else {
        met_render_rollback(result, line, sizeof(line));
    }
    printf("%s\n", line);
}

static int dispatch(const Command *cmd, Piece **selected, int *selected_count) {
    OpsResult result;
    StatusCode status;
    if (strcmp(cmd->name, "REGISTER") == 0) {
        status = ops_register(&registry, cmd, &result);
        emit_result(status, &result, 1);
        return 0;
    }
    if (strcmp(cmd->name, "PLACE") == 0) {
        status = ops_place(&registry, &journal, cmd, &result);
        emit_result(status, &result, 2);
        return 0;
    }
    if (strcmp(cmd->name, "ROTATE") == 0) {
        status = ops_rotate(&registry, &journal, cmd, &result);
        emit_result(status, &result, 3);
        return 0;
    }
    if (strcmp(cmd->name, "REMOVE") == 0) {
        status = ops_remove(&registry, &journal, cmd, &result);
        emit_result(status, &result, 4);
        return 0;
    }
    if (strcmp(cmd->name, "ROLLBACK") == 0) {
        status = ops_rollback(&registry, &journal, cmd, &result);
        emit_result(status, &result, 5);
        return 0;
    }
    if (strcmp(cmd->name, "FILTER") == 0) {
        FilterSpec spec;
        status = srch_parse(cmd, &spec);
        if (status != ST_OK) {
            char line[256];
            met_render_error(status, line, sizeof(line));
            printf("%s\n", line);
            return 0;
        }
        *selected_count = srch_filter(&registry, &spec, selected, MAX_PIECES);
        met_print_filter(selected, *selected_count);
        return 0;
    }
    if (strcmp(cmd->name, "REPORT") == 0) {
        if (cmd->argc > 0) {
            char line[256];
            met_render_error(ST_BAD_ARG, line, sizeof(line));
            printf("%s\n", line);
            return 0;
        }
        Aggregate agg;
        met_aggregate(&registry, &agg);
        met_print_report(&agg);
        return 0;
    }
    if (strcmp(cmd->name, "EXIT") == 0 || strcmp(cmd->name, "QUIT") == 0) {
        return 1;
    }
    char line[256];
    met_render_error(ST_UNKNOWN_CMD, line, sizeof(line));
    printf("%s\n", line);
    return 0;
}

int main(void) {
    reg_reset(&registry);
    jrn_reset(&journal);
    Piece *selected[MAX_PIECES];
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_blank(line)) {
            continue;
        }
        Command cmd;
        if (!lex_tokenize(line, &cmd)) {
            char error[256];
            met_render_error(ST_SYNTAX, error, sizeof(error));
            printf("%s\n", error);
            continue;
        }
        int selected_count = 0;
        if (dispatch(&cmd, selected, &selected_count)) {
            break;
        }
    }
    return 0;
}
