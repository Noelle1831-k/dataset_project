#include "app.h"

int main(void) {
    static Store store;
    static History history;
    static char words[MAX_WORDS][WORD_LEN + 1];
    char line[4096];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int argc = split_line(line, words, MAX_WORDS);
        if (argc == 0) {
            continue;
        }
        const char *verb = words[0];
        if (strcmp(verb, "QUIT") == 0) {
            break;
        } else if (strcmp(verb, "ADD") == 0) {
            cmd_add(&store, &history, &words[1], argc - 1);
        } else if (strcmp(verb, "DEL") == 0) {
            cmd_del(&store, &history, &words[1], argc - 1);
        } else if (strcmp(verb, "GET") == 0) {
            cmd_get(&store, &words[1], argc - 1);
        } else if (strcmp(verb, "LIST") == 0) {
            cmd_list(&store, &words[1], argc - 1);
        } else if (strcmp(verb, "MERGE") == 0) {
            cmd_merge(&store, &history, &words[1], argc - 1);
        } else if (strcmp(verb, "SIM") == 0) {
            cmd_sim(&store, &words[1], argc - 1);
        } else if (strcmp(verb, "NEAR") == 0) {
            cmd_near(&store, &words[1], argc - 1);
        } else if (strcmp(verb, "UNDO") == 0) {
            if (argc != 1) {
                printf("ERR SYNTAX\n");
            } else {
                cmd_undo(&store, &history);
            }
        } else if (strcmp(verb, "STATS") == 0) {
            if (argc != 1) {
                printf("ERR SYNTAX\n");
            } else {
                cmd_stats(&store);
            }
        } else {
            printf("ERR UNKNOWN\n");
        }
    }
    return 0;
}
