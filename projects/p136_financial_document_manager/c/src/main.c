#include "app.h"

static void print_rows(const RowList *rows) {
    char line[128];
    for (int index = 0; index < rows->count; index += 1) {
        document_format(rows->items[index], line, sizeof(line));
        printf("%s\n", line);
    }
}

int main(void) {
    Store store;
    History history;
    char raw[4096];
    char out[256];
    store_init(&store);
    history_init(&history);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char *line = trim_line(raw);
        char *tokens[64];
        int count = 0;
        if (line[0] == '\0') {
            continue;
        }
        if (strcmp(line, "QUIT") == 0) {
            break;
        }
        count = tokenize_line(line, tokens, 64);
        if (count == 0) {
            continue;
        }
        const char *command = tokens[0];
        char **args = tokens + 1;
        int nargs = count - 1;
        const char *error = NULL;
        if (strcmp(command, "ADD") == 0) {
            error = add_document(&store, &history, args, nargs);
            if (error == NULL) {
                printf("OK ADD %s\n", args[0]);
            } else {
                printf("%s\n", error);
            }
        } else if (strcmp(command, "UPDATE") == 0) {
            error = update_document(&store, &history, args, nargs);
            if (error == NULL) {
                printf("OK UPDATE %s\n", args[0]);
            } else {
                printf("%s\n", error);
            }
        } else if (strcmp(command, "DELETE") == 0) {
            error = delete_document(&store, &history, args, nargs);
            if (error == NULL) {
                printf("OK DELETE %s\n", args[0]);
            } else {
                printf("%s\n", error);
            }
        } else if (strcmp(command, "UNDO") == 0) {
            if (nargs != 0) {
                printf("ERR SYNTAX\n");
            } else {
                error = history_undo(&history, &store, out, sizeof(out));
                printf("%s\n", error == NULL ? out : error);
            }
        } else if (strcmp(command, "LIST") == 0) {
            RowList rows = {NULL, 0};
            error = list_documents(&store, args, nargs, &rows);
            if (error != NULL) {
                printf("%s\n", error);
            } else {
                printf("OK LIST %d\n", rows.count);
                print_rows(&rows);
            }
            free(rows.items);
        } else if (strcmp(command, "TOP") == 0) {
            RowList rows = {NULL, 0};
            error = top_documents(&store, args, nargs, &rows);
            if (error != NULL) {
                printf("%s\n", error);
            } else {
                printf("OK TOP %d\n", rows.count);
                print_rows(&rows);
            }
            free(rows.items);
        } else if (strcmp(command, "STATS") == 0) {
            error = stats_documents(&store, args, nargs, out, sizeof(out));
            printf("%s\n", error == NULL ? out : error);
        } else {
            printf("ERR CMD\n");
        }
    }
    store_free(&store);
    history_free(&history);
    return 0;
}
