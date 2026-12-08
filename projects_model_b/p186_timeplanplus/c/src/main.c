#include "common.h"
#include <ctype.h>

static void trim_line(char *text) {
    char *begin = text;
    char *end;
    size_t len;
    while (*begin && isspace((unsigned char)*begin)) {
        ++begin;
    }
    if (begin != text) {
        len = strlen(begin);
        memmove(text, begin, len + 1);
    }
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
}

static bool split_command(char *line, char *command, size_t cap,
                          char **rest) {
    size_t len = 0;
    char *p = line;
    while (*p && !isspace((unsigned char)*p)) {
        if (len + 1 >= cap) {
            return false;
        }
        command[len++] = *p;
        ++p;
    }
    command[len] = '\0';
    while (*p && isspace((unsigned char)*p)) {
        ++p;
    }
    *rest = p;
    return len > 0;
}

static void dispatch(Registry *reg, Journal *journal, const char *command,
                     const LexPairs *pairs, OutBuf *out) {
    if (strcmp(command, "TASK") == 0) {
        op_task(reg, journal, pairs, out);
    } else if (strcmp(command, "SLOT") == 0) {
        op_slot(reg, journal, pairs, out);
    } else if (strcmp(command, "PROGRESS") == 0) {
        op_progress(reg, journal, pairs, out);
    } else if (strcmp(command, "HABIT") == 0) {
        op_habit(reg, journal, pairs, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        op_rollback(reg, journal, pairs, out);
    } else if (strcmp(command, "QUERY") == 0) {
        op_query(reg, pairs, out);
    } else if (strcmp(command, "REPORT") == 0) {
        op_report(reg, pairs, out);
    } else {
        out_error(out, "COMMAND");
    }
}

static void print_output(const OutBuf *out) {
    int i;
    for (i = 0; i < out->n; ++i) {
        printf("%s\n", out->lines[i]);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[LINE_CAP];
    char command[64];
    char *rest = NULL;
    bool finished = false;
    registry_init(&registry);
    journal_init(&journal);
    while (!finished && fgets(line, sizeof(line), stdin) != NULL) {
        LexPairs pairs;
        OutBuf out;
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        if (!split_command(line, command, sizeof(command), &rest)) {
            printf("ERR COMMAND\n");
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (rest[0] != '\0') {
                printf("ERR SYNTAX\n");
                continue;
            }
            finished = true;
            continue;
        }
        if (!lex_parse_pairs(rest, &pairs)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        out_init(&out);
        dispatch(&registry, &journal, command, &pairs, &out);
        print_output(&out);
    }
    journal_free(&journal);
    return 0;
}
