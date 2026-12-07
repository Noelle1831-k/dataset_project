#include "app.h"

int main(void) {
    static Store store;
    static History hist;
    char line[4096];
    store_init(&store);
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char cmd[32];
        int len = 0;
        while (tokens.tok[0][len] != '\0' && len < 31) {
            cmd[len] = (char)toupper((unsigned char)tokens.tok[0][len]);
            len += 1;
        }
        cmd[len] = '\0';
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        } else if (strcmp(cmd, "ADD") == 0) {
            cmd_add(&store, &hist, &tokens);
        } else if (strcmp(cmd, "UPD") == 0) {
            cmd_update(&store, &hist, &tokens);
        } else if (strcmp(cmd, "DEL") == 0) {
            cmd_delete(&store, &hist, &tokens);
        } else if (strcmp(cmd, "BOOK") == 0) {
            cmd_book(&store, &hist, &tokens);
        } else if (strcmp(cmd, "CANCEL") == 0) {
            cmd_cancel(&store, &hist, &tokens);
        } else if (strcmp(cmd, "REVIEW") == 0) {
            cmd_review(&store, &hist, &tokens);
        } else if (strcmp(cmd, "PREF") == 0) {
            cmd_pref(&store, &hist, &tokens);
        } else if (strcmp(cmd, "FIND") == 0) {
            cmd_find(&store, &hist, &tokens);
        } else if (strcmp(cmd, "REC") == 0) {
            cmd_recommend(&store, &hist, &tokens);
        } else if (strcmp(cmd, "STATS") == 0) {
            cmd_stats(&store, &hist, &tokens);
        } else if (strcmp(cmd, "UNDO") == 0) {
            cmd_undo(&store, &hist);
        } else {
            printf("ERR PARSE\n");
        }
    }
    return 0;
}
