#include "app.h"

static void dispatch_command(const char *command, const char *payload) {
    if (strcmp(command, "ADD") == 0) {
        do_add(payload);
    } else if (strcmp(command, "UPDATE") == 0) {
        do_update(payload);
    } else if (strcmp(command, "DELETE") == 0) {
        do_delete(payload);
    } else if (strcmp(command, "SEARCH") == 0) {
        query_search(payload);
    } else if (strcmp(command, "TOP") == 0) {
        ranking_top(payload);
    } else if (strcmp(command, "PLAN") == 0) {
        ranking_plan(payload);
    } else if (strcmp(command, "STATS") == 0) {
        if (payload[0] != '\0') {
            printf("ERR SYNTAX\n");
        } else {
            analytics_stats();
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (payload[0] != '\0') {
            printf("ERR SYNTAX\n");
        } else {
            history_undo();
        }
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    store_reset();
    history_clear();
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char command[32];
        char payload[768];
        command_split(line, command, payload, sizeof(payload));
        if (command[0] == '\0') {
            continue;
        }
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch_command(command, payload);
    }
    return 0;
}
