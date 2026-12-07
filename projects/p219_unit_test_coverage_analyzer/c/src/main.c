#include "app.h"

static Store g_store;
static Journal g_journal;

static void handle(char *tokens[], int count) {
    const char *verb = tokens[0];
    int argc = count - 1;
    char **argv = &tokens[1];
    if (strcmp(verb, "FILE") == 0) {
        cmd_file(&g_store, &g_journal, argc, argv);
    } else if (strcmp(verb, "TEST") == 0) {
        cmd_test(&g_store, &g_journal, argc, argv);
    } else if (strcmp(verb, "DROP") == 0) {
        cmd_drop(&g_store, &g_journal, argc, argv);
    } else if (strcmp(verb, "UNDO") == 0) {
        if (argc != 0) {
            printf("ERR ARGS\n");
        } else {
            undo_command(&g_store, &g_journal);
        }
    } else if (strcmp(verb, "COVERAGE") == 0) {
        coverage_cmd(&g_store, argc, argv);
    } else if (strcmp(verb, "GAPS") == 0) {
        gaps_cmd(&g_store, argc, argv);
    } else if (strcmp(verb, "RANK") == 0) {
        rank_cmd(&g_store, argc, argv);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    char line[4096];
    char *tokens[MAX_TOKENS];
    store_init(&g_store);
    journal_init(&g_journal);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        handle(tokens, count);
    }
    return 0;
}
