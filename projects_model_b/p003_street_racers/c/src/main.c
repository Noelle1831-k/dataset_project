#include "common.h"

static void init_command(const LexedLine *line, Registry *registry,
                         Journal *journal, char *out, size_t cap) {
    static const char *allowed[] = {"max"};
    if (lex_extra(line, allowed, 1)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int maximum = 8;
    if (lex_arg(line, "max") != NULL
        && !lex_parse_int(lex_arg(line, "max"), 1, 32, &maximum)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    reg_reset(registry, maximum);
    jrn_clear(journal);
    snprintf(out, cap, "OK INIT max=%d count=0", maximum);
}

static bool handle_line(char *raw, Registry *registry, Journal *journal, bool *ready) {
    LexedLine line;
    lex_line(raw, &line);
    if (strcmp(line.error, "BLANK") == 0) {
        return false;
    }
    if (line.error[0] != '\0') {
        printf("ERR SYNTAX\n");
        return false;
    }
    if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
        if (line.arg_count > 0) {
            printf("ERR ARG\n");
            return false;
        }
        return true;
    }
    char out[4096];
    out[0] = '\0';
    if (strcmp(line.command, "INIT") == 0) {
        init_command(&line, registry, journal, out, sizeof(out));
        if (strncmp(out, "OK ", 3) == 0) {
            *ready = true;
        }
        printf("%s\n", out);
        return false;
    }
    if (!*ready) {
        printf("ERR STATE\n");
        return false;
    }
    if (strcmp(line.command, "REGISTER") == 0) {
        (void)ops_register(registry, journal, &line, out, sizeof(out));
    } else if (strcmp(line.command, "TUNE") == 0) {
        (void)ops_tune(registry, journal, &line, out, sizeof(out));
    } else if (strcmp(line.command, "RUN") == 0) {
        (void)ops_run(registry, journal, &line, out, sizeof(out));
    } else if (strcmp(line.command, "UNDO") == 0) {
        (void)ops_undo(registry, journal, &line, out, sizeof(out));
    } else if (strcmp(line.command, "STANDINGS") == 0) {
        srch_standings(registry, &line, out, sizeof(out));
    } else if (strcmp(line.command, "STATS") == 0) {
        met_stats(registry, &line, out, sizeof(out));
    } else {
        snprintf(out, sizeof(out), "ERR UNKNOWN");
    }
    if (out[0] != '\0') {
        printf("%s\n", out);
    }
    return false;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry, 8);
    memset(&journal, 0, sizeof(journal));
    bool ready = false;
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (handle_line(line, &registry, &journal, &ready)) {
            break;
        }
    }
    return 0;
}
