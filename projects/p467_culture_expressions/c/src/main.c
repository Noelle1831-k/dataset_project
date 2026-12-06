#include "app.h"

void app_dispatch(int argc, char **argv, Store *store, History *history) {
    const char *command = argv[0];
    char **args = argv + 1;
    int arg_count = argc - 1;
    if (strcmp(command, "ADD") == 0) {
        const char *error = mutation_add(store, history, arg_count, args);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        printf("OK ADD %s\n", args[0]);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        char normalized[64];
        const char *error = mutation_update(store, history, arg_count, args, normalized, sizeof(normalized));
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        printf("OK UPDATE %s %s %s\n", args[0], args[1], normalized);
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        const char *error = mutation_remove(store, history, arg_count, args);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        printf("OK REMOVE %s\n", args[0]);
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        Filters filters;
        const char *error = query_parse(arg_count, args, &filters);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        Record selected[MAX_RECORDS];
        int found = query_list(store, &filters, selected);
        printf("COUNT %d\n", found);
        for (int pos = 0; pos < found; pos += 1) {
            Record *record = &selected[pos];
            printf(
                "REC %s %s %s %s %d %d\n",
                record->id,
                record->culture,
                record->form,
                record->title,
                record->duration,
                record->rating);
        }
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        char form[8];
        int count = 0;
        const char *error = ranking_parse(arg_count, args, form, sizeof(form), &count);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        Record selected[MAX_RECORDS];
        int found = ranking_list(store, form, count, selected);
        printf("TOP %d\n", found);
        for (int pos = 0; pos < found; pos += 1) {
            Record *record = &selected[pos];
            printf("RANK %d %s %d %d\n", pos + 1, record->id, record->rating, record->duration);
        }
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (arg_count != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        char output[256];
        analytics_line(store, output, sizeof(output));
        printf("%s\n", output);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (arg_count != 0) {
            printf("ERR SYNTAX\n");
            return;
        }
        char op[8];
        char ident[MAX_ID + 1];
        if (!history_undo(history, store, op, sizeof(op), ident, sizeof(ident))) {
            printf("ERR NO_HISTORY\n");
            return;
        }
        printf("OK UNDO %s %s\n", op, ident);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Store store;
    History history;
    memset(&store, 0, sizeof(store));
    memset(&history, 0, sizeof(history));
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        char *tokens[MAX_TOKENS];
        int argc = tokenize(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        if (argc < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (argc == 1) {
                break;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        app_dispatch(argc, tokens, &store, &history);
    }
    return 0;
}
