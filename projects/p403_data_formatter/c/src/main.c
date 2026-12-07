#include "app.h"

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char command[TOKEN_MAX];
        char args[MAX_ARGS][TOKEN_MAX];
        int argc = 0;
        split_line(line, command, args, &argc);
        if (command[0] == '\0') {
            continue;
        }
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        char output[TOKEN_MAX];
        output[0] = '\0';
        if (strcmp(command, "ADD") == 0) {
            add_record(&store, &history, args, argc, output, sizeof(output));
            puts(output);
        } else if (strcmp(command, "UPDATE") == 0) {
            update_record(&store, &history, args, argc, output, sizeof(output));
            puts(output);
        } else if (strcmp(command, "DELETE") == 0) {
            delete_record(&store, &history, args, argc, output, sizeof(output));
            puts(output);
        } else if (strcmp(command, "FORMAT") == 0) {
            format_data(&store, &history, args, argc, output, sizeof(output));
            puts(output);
        } else if (strcmp(command, "QUERY") == 0) {
            query_records(&store, args, argc, stdout);
        } else if (strcmp(command, "TOP") == 0) {
            rank_records(&store, args, argc, stdout);
        } else if (strcmp(command, "STATS") == 0) {
            if (argc != 0) {
                puts("ERR ARGS");
            } else {
                stats_report(&store, stdout);
            }
        } else if (strcmp(command, "UNDO") == 0) {
            if (argc != 0) {
                puts("ERR ARGS");
            } else if (history_can_undo(&history)) {
                history_undo(&history, &store);
                printf("OK UNDO %d\n", (int)store.records.len);
            } else {
                puts("ERR EMPTY");
            }
        } else {
            puts("ERR CMD");
        }
    }
    store_free(&store);
    history_free(&history);
    return 0;
}
