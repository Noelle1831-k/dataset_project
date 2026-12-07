#include "app.h"

int main(void) {
    static Store db;
    static History hist;
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[TOKEN_LEN];
        int cursor = 0;
        while (tokens[0][cursor] != '\0' && cursor < TOKEN_LEN - 1) {
            char ch = tokens[0][cursor];
            if (ch >= 'a' && ch <= 'z') {
                ch = (char)(ch - 'a' + 'A');
            }
            command[cursor] = ch;
            cursor++;
        }
        command[cursor] = '\0';
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "ADD") == 0) {
            add_task(&db, &hist, tokens + 1, count - 1);
        } else if (strcmp(command, "UPDATE") == 0) {
            update_task(&db, &hist, tokens + 1, count - 1);
        } else if (strcmp(command, "DEL") == 0) {
            delete_task(&db, &hist, tokens + 1, count - 1);
        } else if (strcmp(command, "DONE") == 0) {
            complete_task(&db, &hist, tokens + 1, count - 1);
        } else if (strcmp(command, "UNDO") == 0) {
            if (count != 1) {
                printf("ERR ARG\n");
            } else {
                undo(&db, &hist);
            }
        } else if (strcmp(command, "PLAN") == 0) {
            handle_plan(&db, tokens + 1, count - 1);
        } else if (strcmp(command, "RANK") == 0) {
            handle_rank(&db, tokens + 1, count - 1);
        } else if (strcmp(command, "QUERY") == 0) {
            handle_query(&db, tokens + 1, count - 1);
        } else if (strcmp(command, "STATS") == 0) {
            if (count != 1) {
                printf("ERR ARG\n");
            } else {
                handle_stats(&db);
            }
        } else {
            printf("ERR CMD\n");
        }
    }
    return 0;
}
