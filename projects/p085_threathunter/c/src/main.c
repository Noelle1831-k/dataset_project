#include "app.h"

void cmd_undo(Store *store, const TokenList *args) {
    if (args->count != 0) {
        printf("ERR E_CMD\n");
        return;
    }
    Event reverted;
    if (!undo_step(store, &reverted)) {
        printf("ERR E_EMPTY\n");
        return;
    }
    printf("OK UNDO %d\n", reverted.eid);
}

static void shift_args(TokenList *args, const TokenList *tokens) {
    int total = tokens->count - 1;
    args->count = total;
    int i = 0;
    while (i < total && i < MAX_TOKENS - 1) {
        memcpy(args->items[i], tokens->items[i + 1], TOKEN_CAP);
        i += 1;
    }
}

void dispatch(Store *store, const TokenList *tokens) {
    const char *cmd = tokens->items[0];
    TokenList args;
    shift_args(&args, tokens);
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(store, &args);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        cmd_update(store, &args);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(store, &args);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(store, &args);
    } else if (strcmp(cmd, "FIND") == 0) {
        cmd_find(store, &args);
    } else if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(store, &args);
    } else if (strcmp(cmd, "HUNT") == 0) {
        cmd_hunt(store, &args);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(store, &args);
    } else {
        printf("ERR E_CMD\n");
    }
}

void process_line(Store *store, const char *line, int *running) {
    TokenList tokens;
    int count = tokenize_line(line, &tokens);
    if (count == 0) {
        return;
    }
    if (strcmp(tokens.items[0], "QUIT") == 0) {
        *running = 0;
        return;
    }
    dispatch(store, &tokens);
}

void run_text(Store *store, char *text) {
    int running = 1;
    char *start = text;
    char *cursor = text;
    while (running) {
        if (*cursor == '\n' || *cursor == '\0') {
            int last = (*cursor == '\0');
            *cursor = '\0';
            process_line(store, start, &running);
            if (last) {
                break;
            }
            start = cursor + 1;
        }
        cursor += 1;
    }
}

int main(void) {
    size_t cap = 4096;
    size_t length = 0;
    char *buffer = (char *)malloc(cap);
    if (buffer == NULL) {
        return 0;
    }
    int ch = fgetc(stdin);
    while (ch != EOF) {
        if (length + 1 >= cap) {
            size_t next = cap * 2;
            char *grown = (char *)realloc(buffer, next);
            if (grown == NULL) {
                free(buffer);
                return 0;
            }
            buffer = grown;
            cap = next;
        }
        buffer[length] = (char)ch;
        length += 1;
        ch = fgetc(stdin);
    }
    buffer[length] = '\0';
    Store *store = (Store *)malloc(sizeof(Store));
    if (store == NULL) {
        free(buffer);
        return 0;
    }
    store_init(store);
    run_text(store, buffer);
    free(store);
    free(buffer);
    return 0;
}
