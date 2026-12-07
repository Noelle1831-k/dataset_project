#include "common.h"

static const char *const ANALYZE_FIELDS[] = {"id"};

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_code(status));
}

static int run(FILE *input) {
    Registry *registry = (Registry *)malloc(sizeof(Registry));
    Journal *journal = (Journal *)malloc(sizeof(Journal));
    if (registry == NULL || journal == NULL) {
        free(registry);
        free(journal);
        return 0;
    }
    reg_init(registry);
    jrn_init(journal);
    Operations operations;
    operations.registry = registry;
    operations.journal = journal;
    char line[LINE_BUFFER];
    while (fgets(line, sizeof(line), input) != NULL) {
        char verb[16];
        FieldMap fields;
        bool present = false;
        StatusCode status = lex_parse_line(line, verb, &fields, &present);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (!present) continue;
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            if (fields.count != 0) {
                print_error(ST_BAD_ARG);
                continue;
            }
            break;
        }
        if (strcmp(verb, "REGISTER") == 0 || strcmp(verb, "UPDATE") == 0 ||
            strcmp(verb, "REMOVE") == 0 || strcmp(verb, "ROLLBACK") == 0) {
            char message[160];
            if (strcmp(verb, "REGISTER") == 0) status = ops_register(&operations, &fields, message, sizeof(message));
            else if (strcmp(verb, "UPDATE") == 0) status = ops_update(&operations, &fields, message, sizeof(message));
            else if (strcmp(verb, "REMOVE") == 0) status = ops_remove(&operations, &fields, message, sizeof(message));
            else status = ops_rollback(&operations, &fields, message, sizeof(message));
            if (status == ST_OK) printf("%s\n", message);
            else print_error(status);
            continue;
        }
        if (strcmp(verb, "ANALYZE") == 0) {
            status = lex_reject_unknown(&fields, ANALYZE_FIELDS, 1);
            if (status != ST_OK) { print_error(status); continue; }
            char sid[MAX_ID_LEN + 1];
            status = lex_text_arg(&fields, "id", true, MAX_ID_LEN, sid, sizeof(sid));
            if (status != ST_OK) { print_error(status); continue; }
            const Song *song = reg_get(registry, sid);
            if (song == NULL) { print_error(ST_NOT_FOUND); continue; }
            Stats stats;
            met_calculate(song, &stats);
            printf("OK ANALYZE id=%s\n", song->sid);
            char message[192];
            met_render_stats(song, &stats, message, sizeof(message));
            printf("%s\n", message);
            continue;
        }
        if (strcmp(verb, "FILTER") == 0) {
            status = srch_filter(registry, &fields, stdout);
            if (status != ST_OK) print_error(status);
            continue;
        }
        if (strcmp(verb, "LEADERBOARD") == 0) {
            status = srch_leaderboard(registry, &fields, stdout);
            if (status != ST_OK) print_error(status);
            continue;
        }
        print_error(ST_UNKNOWN);
    }
    free(registry);
    free(journal);
    return 0;
}

int main(void) {
    return run(stdin);
}
