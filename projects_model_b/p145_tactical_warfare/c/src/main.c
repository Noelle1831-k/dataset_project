#include "common.h"

#define MAX_REPORT_LINES 100

const char *status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_STATE: return "STATE";
        case ST_BOUNDS: return "BOUNDS";
        case ST_DUP: return "DUP";
        case ST_FULL: return "FULL";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_OCCUPIED: return "OCCUPIED";
        case ST_EMPTY: return "EMPTY";
        default: return "SERVER";
    }
}

int main(void) {
    Registry registry;
    memset(&registry, 0, sizeof(registry));
    Journal journal;
    if (!jrn_init(&journal, MAX_JOURNAL)) {
        fputs("ERR SERVER\n", stdout);
        return 1;
    }
    OpsContext context = {&registry, &journal};
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] != '\n' && !feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
                /* Discard the rest of an overlong physical line. */
            }
            fputs("ERR SYNTAX\n", stdout);
            continue;
        }
        Parsed parsed;
        StatusCode status = lex_parse_line(line, &parsed);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            fprintf(stdout, "ERR %s\n", status_text(status));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0) {
            if (parsed.argc != 0) {
                fputs("ERR SYNTAX\n", stdout);
                continue;
            }
            fputs("BYE\n", stdout);
            break;
        }
        char messages[MAX_REPORT_LINES][LINE_CAP];
        int message_count = 0;
        if (strcmp(parsed.command, "REPORT") == 0) {
            if (!registry.initialized) {
                status = ST_STATE;
            } else {
                status = met_dispatch_report(&registry, &parsed, messages,
                                             MAX_REPORT_LINES, &message_count);
            }
        } else {
            status = ops_handle(&context, &parsed, messages[0], LINE_CAP);
            message_count = status == ST_OK ? 1 : 0;
        }
        if (status != ST_OK) {
            fprintf(stdout, "ERR %s\n", status_text(status));
            continue;
        }
        for (int index = 0; index < message_count; ++index) {
            fputs(messages[index], stdout);
            fputc('\n', stdout);
        }
    }
    jrn_free(&journal);
    return 0;
}
