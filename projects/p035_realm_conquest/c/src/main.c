#include "app.h"

static char *trim_line(char *line) {
    while (*line != '\0' && isspace((unsigned char)*line)) {
        line += 1;
    }
    if (*line == '\0') {
        return line;
    }
    size_t length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1])) {
        length -= 1;
    }
    line[length] = '\0';
    return line;
}

static bool dispatch(Store *store, char *line) {
    char *tokens[32];
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < 32) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    if (count == 0) {
        return true;
    }
    for (int i = 0; tokens[0][i] != '\0'; i += 1) {
        tokens[0][i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    char **args = count > 1 ? &tokens[1] : NULL;
    int argc = count - 1;
    if (strcmp(tokens[0], "INIT") == 0) {
        cmd_init(store, args, argc);
    } else if (strcmp(tokens[0], "ADD") == 0) {
        cmd_add(store, args, argc);
    } else if (strcmp(tokens[0], "TRAIN") == 0) {
        cmd_train(store, args, argc);
    } else if (strcmp(tokens[0], "MOVE") == 0) {
        cmd_move(store, args, argc);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(store, args, argc);
    } else if (strcmp(tokens[0], "LIST") == 0) {
        cmd_list(store, args, argc);
    } else if (strcmp(tokens[0], "RANK") == 0) {
        cmd_rank(store, args, argc);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        cmd_stats(store, args, argc);
    } else if (strcmp(tokens[0], "QUIT") == 0) {
        return false;
    } else {
        print_err("CMD");
    }
    return true;
}

int main(void) {
    Store *store = (Store *)malloc(sizeof(Store));
    if (store == NULL) {
        return 1;
    }
    store_init(store);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *clean = trim_line(line);
        if (clean[0] == '\0') {
            continue;
        }
        bool running = dispatch(store, clean);
        if (!running) {
            break;
        }
    }
    free(store);
    return 0;
}
