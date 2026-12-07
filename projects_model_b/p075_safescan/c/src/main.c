#include "common.h"

static const char *const FILTER_NAMES[5] = {
    "status", "minrisk", "maxrisk", "minsize", "path"
};

static bool main_syntax_only(int argc) {
    return argc != 0;
}

static bool main_filter(const Registry *reg, const LexLine *cmd) {
    if (cmd->argc != 2) {
        printf("%s\n", dom_error(ST_SYNTAX));
        return false;
    }
    char mode[SC_ID_MAX + 1];
    if (!lex_mode(cmd->args[0], FILTER_NAMES, 5, mode)) {
        printf("%s\n", dom_error(ST_BAD_ARG));
        return false;
    }
    if (!srch_filter_mode(mode)) {
        printf("%s\n", dom_error(ST_BAD_ARG));
        return false;
    }
    int64_t number = 0;
    char text[SC_PATH_MAX + 1];
    text[0] = '\0';
    if (!srch_decode(mode, cmd->args[1], &number, text)) {
        bool numeric = strcmp(mode, "minrisk") == 0 ||
                       strcmp(mode, "maxrisk") == 0 ||
                       strcmp(mode, "minsize") == 0;
        printf("%s\n", dom_error(numeric ? ST_BOUNDS : ST_BAD_ARG));
        return false;
    }
    if (srch_filter(reg, mode, number, text) == 0) {
        printf("EMPTY\n");
    }
    return false;
}

static bool main_leaderboard(const Registry *reg, const LexLine *cmd) {
    if (cmd->argc != 1) {
        printf("%s\n", dom_error(ST_SYNTAX));
        return false;
    }
    int64_t top_k = 0;
    if (!lex_uint(cmd->args[0], 1, 64, &top_k)) {
        printf("%s\n", dom_error(ST_BOUNDS));
        return false;
    }
    if (reg_size(reg) == 0) {
        printf("EMPTY\n");
        return false;
    }
    srch_leaderboard(reg, top_k);
    return false;
}

static bool main_inspect(const Registry *reg, const LexLine *cmd) {
    if (cmd->argc != 1) {
        printf("%s\n", dom_error(ST_SYNTAX));
        return false;
    }
    char rid[SC_ID_MAX + 1];
    if (!lex_id(cmd->args[0], rid)) {
        printf("%s\n", dom_error(ST_BAD_ARG));
        return false;
    }
    StatusCode code = met_inspect(reg, rid);
    if (code != ST_OK) {
        printf("%s\n", dom_error(code));
    }
    return false;
}

static bool main_mutate(Registry *reg, Journal *jrn, const LexLine *cmd) {
    StatusCode code = ST_UNKNOWN;
    if (strcmp(cmd->verb, "REGISTER") == 0) {
        code = ops_register(reg, jrn, cmd);
    } else if (strcmp(cmd->verb, "UPDATE") == 0) {
        code = ops_update(reg, jrn, cmd);
    } else if (strcmp(cmd->verb, "REMOVE") == 0) {
        code = ops_remove(reg, jrn, cmd);
    } else if (strcmp(cmd->verb, "ROLLBACK") == 0) {
        code = ops_rollback(reg, jrn, cmd);
    }
    if (code != ST_OK) {
        printf("%s\n", dom_error(code));
    }
    return false;
}

static bool main_dispatch(Registry *reg, Journal *jrn, const LexLine *cmd) {
    if (strcmp(cmd->verb, "EXIT") == 0 || strcmp(cmd->verb, "QUIT") == 0) {
        if (main_syntax_only(cmd->argc)) {
            printf("%s\n", dom_error(ST_SYNTAX));
            return false;
        }
        return true;
    }
    if (strcmp(cmd->verb, "REPORT") == 0) {
        if (main_syntax_only(cmd->argc)) {
            printf("%s\n", dom_error(ST_SYNTAX));
        } else {
            met_report(reg);
        }
        return false;
    }
    if (strcmp(cmd->verb, "INSPECT") == 0) {
        return main_inspect(reg, cmd);
    }
    if (strcmp(cmd->verb, "FILTER") == 0) {
        return main_filter(reg, cmd);
    }
    if (strcmp(cmd->verb, "LEADERBOARD") == 0) {
        return main_leaderboard(reg, cmd);
    }
    if (strcmp(cmd->verb, "REGISTER") == 0 || strcmp(cmd->verb, "UPDATE") == 0 ||
        strcmp(cmd->verb, "REMOVE") == 0 || strcmp(cmd->verb, "ROLLBACK") == 0) {
        return main_mutate(reg, jrn, cmd);
    }
    printf("%s\n", dom_error(ST_UNKNOWN));
    return false;
}

int main(void) {
    Registry reg;
    Journal jrn;
    reg_init(&reg);
    jrn_init(&jrn);
    char line[2048];
    while (fgets(line, (int)sizeof line, stdin) != NULL) {
        size_t length = strlen(line);
        if (length == sizeof line - 1 && line[length - 1] != '\n') {
            int ch = 0;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
                /* discard the tail of an over-long protocol line */
            }
            printf("%s\n", dom_error(ST_SYNTAX));
            continue;
        }
        if (lex_blank(line)) {
            continue;
        }
        LexLine cmd;
        if (!lex_split(line, &cmd)) {
            printf("%s\n", dom_error(ST_SYNTAX));
            continue;
        }
        if (main_dispatch(&reg, &jrn, &cmd)) {
            break;
        }
    }
    return 0;
}
