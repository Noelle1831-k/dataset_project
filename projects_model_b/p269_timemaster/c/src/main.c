#include "common.h"

static FaultCode dispatch(Registry *registry, Journal *journal,
                          const Command *command, bool *stop) {
    char out[160];
    FaultCode fault = FC_NONE;
    *stop = false;
    if (strcmp(command->verb, "INIT") == 0) {
        fault = ops_init(registry, journal, command, out, sizeof(out));
        if (fault == FC_NONE) {
            printf("%s\n", out);
        }
    } else if (strcmp(command->verb, "ADD") == 0) {
        fault = ops_add(registry, journal, command, out, sizeof(out));
        if (fault == FC_NONE) {
            printf("%s\n", out);
        }
    } else if (strcmp(command->verb, "PROGRESS") == 0) {
        fault = ops_progress(registry, journal, command, out, sizeof(out));
        if (fault == FC_NONE) {
            printf("%s\n", out);
        }
    } else if (strcmp(command->verb, "REMOVE") == 0) {
        fault = ops_remove(registry, journal, command, out, sizeof(out));
        if (fault == FC_NONE) {
            printf("%s\n", out);
        }
    } else if (strcmp(command->verb, "ROLLBACK") == 0) {
        fault = ops_rollback(registry, journal, command, out, sizeof(out));
        if (fault == FC_NONE) {
            printf("%s\n", out);
        }
    } else if (strcmp(command->verb, "FILTER") == 0) {
        if (!registry->initialized) {
            return FC_INIT;
        }
        fault = srch_filter(registry, command);
    } else if (strcmp(command->verb, "REPORT") == 0) {
        if (command->argc != 0) {
            return FC_ARG;
        }
        if (!registry->initialized) {
            return FC_INIT;
        }
        met_report(registry);
    } else if (strcmp(command->verb, "EXIT") == 0 ||
               strcmp(command->verb, "QUIT") == 0) {
        if (command->argc != 0) {
            return FC_ARG;
        }
        printf("BYE\n");
        *stop = true;
    } else {
        return FC_CMD;
    }
    return fault;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[1024];
    memset(&registry, 0, sizeof(registry));
    jrn_clear(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command command;
        bool blank = false;
        bool stop = false;
        FaultCode fault = lex_parse_line(line, &command, &blank);
        if (fault != FC_NONE) {
            printf("ERR %s\n", lex_fault_name(fault));
            continue;
        }
        if (blank) {
            continue;
        }
        fault = dispatch(&registry, &journal, &command, &stop);
        if (fault != FC_NONE) {
            printf("ERR %s\n", lex_fault_name(fault));
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
