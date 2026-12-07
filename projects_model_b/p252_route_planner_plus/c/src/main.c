#include "common.h"

static void upper_command(const char *raw, char *out, size_t capacity) {
    size_t index = 0;
    while (raw[index] != '\0' && index + 1 < capacity) {
        out[index] = (char)toupper((unsigned char)raw[index]);
        index++;
    }
    out[index] = '\0';
}

static int dispatch(Registry *registry, Journal *journal, const Parsed *parsed,
                    const char *command, char *out, size_t capacity, bool *stop) {
    *stop = false;
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(registry, journal, parsed, out, capacity);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(registry, journal, parsed, out, capacity);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(registry, journal, parsed, out, capacity);
    }
    if (strcmp(command, "INSPECT") == 0) {
        return ops_inspect(registry, parsed, out, capacity);
    }
    if (strcmp(command, "PLAN") == 0) {
        return ops_plan(registry, parsed, out, capacity);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, parsed, out, capacity);
    }
    if (strcmp(command, "REPORT") == 0) {
        if (parsed->npos != 0 || parsed->nfields != 0) {
            return cli_fail("SYNTAX");
        }
        return ops_report(registry, out, capacity);
    }
    return cli_fail("UNKNOWN_CMD");
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[LINE_MAX_BYTES];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        if (lex_split(line, &tokens) != 0) {
            fprintf(stdout, "ERR %s\n", g_error_code);
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char command[16];
        upper_command(tokens.items[0], command, sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                fprintf(stdout, "ERR SYNTAX\n");
                continue;
            }
            fprintf(stdout, "BYE\n");
            break;
        }
        Parsed parsed;
        if (lex_partition(&tokens, 1, &parsed) != 0) {
            fprintf(stdout, "ERR %s\n", g_error_code);
            continue;
        }
        char out[LINE_MAX_BYTES];
        bool stop = false;
        int status = dispatch(&registry, &journal, &parsed, command,
                              out, sizeof(out), &stop);
        if (status != 0) {
            fprintf(stdout, "ERR %s\n", g_error_code);
            continue;
        }
        fprintf(stdout, "%s\n", out);
        if (stop) {
            break;
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
