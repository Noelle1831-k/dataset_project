#include "common.h"

static void print_error(StatusCode code) {
    printf("ERR %s\n", status_text(code));
}

static int is_mutation(const char *command) {
    return strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
           strcmp(command, "REMOVE") == 0 || strcmp(command, "CONVERT") == 0;
}

static void run_mutation(const char *command, char tokens[][TOKEN_LEN], int count,
                         Registry *store, Journal *journal) {
    Snapshot before = reg_snapshot(store);
    StatusCode code = ST_OK;
    char id[TOKEN_LEN] = "";
    int64_t changes = 0, score = 0;
    Record record;
    memset(&record, 0, sizeof(Record));
    if (strcmp(command, "REGISTER") == 0) code = ops_register(store, tokens, count, &record);
    else if (strcmp(command, "UPDATE") == 0) code = ops_update(store, tokens, count, id, &changes);
    else if (strcmp(command, "REMOVE") == 0) code = ops_remove(store, tokens, count, id);
    else code = ops_convert(store, tokens, count, id, &score);
    if (code != ST_OK) {
        snap_free(&before);
        print_error(code);
        return;
    }
    jrn_push(journal, &before);
    if (strcmp(command, "REGISTER") == 0) printf("OK REGISTER id=%s\n", record.id);
    else if (strcmp(command, "UPDATE") == 0) printf("OK UPDATE id=%s changes=%lld\n", id, (long long)changes);
    else if (strcmp(command, "REMOVE") == 0) printf("OK REMOVE id=%s\n", id);
    else printf("OK CONVERT id=%s score=%lld status=converted\n", id, (long long)score);
}

int main(void) {
    Registry store;
    Journal journal;
    reg_init(&store);
    jrn_init(&journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) continue;
        char command[TOKEN_LEN];
        size_t index = 0;
        for (; tokens[0][index] != '\0'; index++) command[index] = (char)toupper((unsigned char)tokens[0][index]);
        command[index] = '\0';
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (count != 1) { print_error(ST_BAD_SYNTAX); continue; }
            break;
        }
        if (is_mutation(command)) {
            run_mutation(command, tokens + 1, count - 1, &store, &journal);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            int64_t steps = 1;
            if (count > 2) print_error(ST_BAD_SYNTAX);
            else if (count == 2 && !lex_int(tokens[1], 1, 50, &steps)) print_error(ST_BAD_ARG);
            else if (jrn_depth(&journal) == 0) print_error(ST_EMPTY);
            else if (!jrn_rollback(&journal, &store, steps)) print_error(ST_BAD_ARG);
            else printf("OK ROLLBACK steps=%lld records=%d\n", (long long)steps, store.count);
        } else if (strcmp(command, "FILTER") == 0) {
            Record selected[MAX_RECORDS];
            int selected_count = 0;
            StatusCode code = srch_run(&store, tokens + 1, count - 1, selected, &selected_count);
            if (code != ST_OK) print_error(code);
            else {
                char rendered[256];
                for (int cursor = 0; cursor < selected_count; cursor++) {
                    met_record(&selected[cursor], rendered, sizeof(rendered));
                    printf("%s\n", rendered);
                }
                printf("OK FILTER n=%d\n", selected_count);
            }
        } else if (strcmp(command, "REPORT") == 0) {
            if (count != 1) print_error(ST_BAD_SYNTAX);
            else {
                char report[1024];
                met_report(&store, jrn_depth(&journal), report, sizeof(report));
                printf("%s\n", report);
            }
        } else if (strcmp(command, "INSPECT") == 0) {
            char id[TOKEN_LEN];
            if (count != 2) print_error(ST_BAD_SYNTAX);
            else if (!lex_id(tokens[1], id)) print_error(ST_NOT_FOUND);
            else {
                Record *record = reg_find(&store, id);
                if (record == NULL) print_error(ST_NOT_FOUND);
                else {
                    char rendered[256];
                    met_record(record, rendered, sizeof(rendered));
                    printf("ITEM%s\n", rendered + 3);
                }
            }
        } else print_error(ST_BAD_SYNTAX);
    }
    jrn_free(&journal);
    return 0;
}
