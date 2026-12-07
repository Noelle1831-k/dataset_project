#include "common.h"

static bool run_command(const ParsedLine *parsed, Registry *registry,
                        JournalLog *journal, StatusCode *status) {
    char out[OUT_CAP];
    char group[GROUP_LIMIT + 1] = "";
    SampleList selection;
    *status = ST_OK;
    if (strcmp(parsed->command, "EXIT") == 0 || strcmp(parsed->command, "QUIT") == 0) {
        return true;
    }
    if (strcmp(parsed->command, "REGISTER") == 0) {
        *status = ops_register(registry, journal, parsed, out, sizeof(out));
        if (*status == ST_OK) printf("%s\n", out);
        return false;
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        *status = ops_update(registry, journal, parsed, out, sizeof(out));
        if (*status == ST_OK) printf("%s\n", out);
        return false;
    }
    if (strcmp(parsed->command, "REMOVE") == 0) {
        *status = ops_remove(registry, journal, parsed, out, sizeof(out));
        if (*status == ST_OK) printf("%s\n", out);
        return false;
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        *status = ops_rollback(registry, journal, parsed, out, sizeof(out));
        if (*status == ST_OK) printf("%s\n", out);
        return false;
    }
    if (strcmp(parsed->command, "FILTER") == 0) {
        list_init(&selection);
        *status = srch_filter(registry, parsed, &selection);
        if (*status == ST_OK) met_print_filter(&selection, stdout);
        list_free(&selection);
        return false;
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        list_init(&selection);
        *status = srch_group(registry, parsed, &selection, group);
        if (*status == ST_OK) {
            if (selection.count == 0) {
                *status = ST_EMPTY;
            } else {
                met_print_report(&selection, group, stdout);
            }
        }
        list_free(&selection);
        return false;
    }
    if (strcmp(parsed->command, "LEADERBOARD") == 0) {
        list_init(&selection);
        *status = srch_leaderboard(registry, parsed, &selection);
        if (*status == ST_OK) {
            if (selection.count == 0) {
                *status = ST_EMPTY;
            } else {
                met_print_leaderboard(&selection, stdout);
            }
        }
        list_free(&selection);
        return false;
    }
    *status = ST_SYNTAX;
    return false;
}

int main(void) {
    Registry registry;
    JournalLog journal;
    ParsedLine parsed;
    StatusCode status = ST_OK;
    char line[4096];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        status = lex_parse_line(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", st_code(status));
            continue;
        }
        if (parsed.blank) continue;
        if (run_command(&parsed, &registry, &journal, &status)) break;
        if (status != ST_OK) printf("ERR %s\n", st_code(status));
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
