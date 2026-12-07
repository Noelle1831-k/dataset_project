#include "app.h"

const char *dispatch(Store *store, History *history, const char *command,
                     char **args, int nargs) {
    if (strcmp(command, "ADD_COND") == 0) {
        return cmd_add(store, history, args, nargs);
    }
    if (strcmp(command, "UPDATE_COND") == 0) {
        return cmd_update(store, history, args, nargs);
    }
    if (strcmp(command, "DEL_COND") == 0) {
        return cmd_delete(store, history, args, nargs);
    }
    if (strcmp(command, "ANALYZE") == 0) {
        return cmd_analyze(store, history, args, nargs);
    }
    if (strcmp(command, "LIST") == 0) {
        return cmd_list(store, args, nargs);
    }
    if (strcmp(command, "STATS") == 0) {
        if (nargs == 0) {
            print_global_stats(store);
            return NULL;
        }
        if (nargs == 1) {
            char patient[MAX_WORD];
            const char *error = parse_case_id(args[0], patient);
            if (error != NULL) {
                return error;
            }
            print_patient_stats(store, patient);
            return NULL;
        }
        return "SYNTAX";
    }
    if (strcmp(command, "HISTORY") == 0) {
        int limit = 10;
        int count = 0;
        int index = 0;
        Action actions[100];
        const char *error = NULL;
        if (nargs == 1) {
            error = parse_int(args[0], 0, 100, &limit);
            if (error != NULL) {
                return error;
            }
        } else if (nargs != 0) {
            return "SYNTAX";
        }
        count = history_recent(history, limit, actions, 100);
        for (index = 0; index < count; index += 1) {
            printf("ACT %d %s %s\n", actions[index].seq, actions[index].kind,
                   actions[index].entity);
        }
        printf("END %d\n", count);
        return NULL;
    }
    if (strcmp(command, "UNDO") == 0) {
        Action action;
        if (nargs != 0) {
            return "SYNTAX";
        }
        if (!history_undo(history, store, &action)) {
            return "NO_HISTORY";
        }
        printf("UNDO %s %s\n", action.kind, action.entity);
        return NULL;
    }
    return "UNKNOWN_CMD";
}

static void trim_line(char *text) {
    size_t begin = 0;
    size_t end = strlen(text);
    size_t index = 0;
    while (begin < end && isspace((unsigned char)text[begin])) {
        begin += 1;
    }
    while (end > begin && isspace((unsigned char)text[end - 1])) {
        end -= 1;
    }
    for (index = begin; index < end; index += 1) {
        text[index - begin] = text[index];
    }
    text[end - begin] = '\0';
}

int main(void) {
    Store store;
    History history;
    char line[4096];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *args[MAX_TOKENS];
        char *token = NULL;
        int nargs = 0;
        int index = 0;
        const char *error = NULL;
        trim_line(line);
        if (line[0] == '\0') {
            continue;
        }
        token = strtok(line, " \t\r\n");
        if (token == NULL) {
            continue;
        }
        char command[MAX_WORD];
        snprintf(command, sizeof(command), "%s", token);
        for (index = 0; command[index] != '\0'; index += 1) {
            command[index] = (char)toupper((unsigned char)command[index]);
        }
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        token = strtok(NULL, " \t\r\n");
        while (token != NULL && nargs < MAX_TOKENS) {
            args[nargs] = token;
            nargs += 1;
            token = strtok(NULL, " \t\r\n");
        }
        error = dispatch(&store, &history, command, args, nargs);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
