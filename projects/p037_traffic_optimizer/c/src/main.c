#include "app.h"

void dispatch(struct Store *store, struct History *history, const char *command,
              char **args, int argc, char *out, size_t cap) {
    if (strcmp(command, "ADD") == 0) {
        cmd_add(store, history, args, argc, out, cap);
    } else if (strcmp(command, "UPDATE") == 0) {
        cmd_update(store, history, args, argc, out, cap);
    } else if (strcmp(command, "DEL") == 0) {
        cmd_del(store, history, args, argc, out, cap);
    } else if (strcmp(command, "ROUTE") == 0) {
        cmd_route(store, args, argc, out, cap);
    } else if (strcmp(command, "ALT") == 0) {
        cmd_alt(store, args, argc, out, cap);
    } else if (strcmp(command, "LIST") == 0) {
        cmd_list(store, args, argc, out, cap);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(store, args, argc, out, cap);
    } else if (strcmp(command, "UNDO") == 0) {
        if (argc != 0) {
            set_output(out, cap, "ERR ARGS");
        } else {
            cmd_undo(store, history, out, cap);
        }
    } else {
        set_output(out, cap, "ERR CMD");
    }
}

int main(void) {
    struct Store store;
    struct History history;
    store.count = 0;
    history.count = 0;
    char raw[8192];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char *command = NULL;
        char *args[MAX_ARGS];
        int argc = 0;
        if (!parse_line(raw, &command, args, &argc)) {
            continue;
        }
        if (strcmp(command, "QUIT") == 0) {
            if (argc != 0) {
                printf("ERR ARGS\n");
                continue;
            }
            break;
        }
        char answer[262144];
        answer[0] = '\0';
        dispatch(&store, &history, command, args, argc, answer, sizeof(answer));
        fputs(answer, stdout);
        fputc('\n', stdout);
    }
    return 0;
}
