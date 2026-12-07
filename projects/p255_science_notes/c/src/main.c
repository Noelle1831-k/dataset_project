#include "app.h"

int main(void) {
    Store store;
    store_init(&store);
    History *history = (History *)calloc(1, sizeof(History));
    if (history == NULL) {
        return 1;
    }
    history->limit = MAX_HISTORY;
    char line[256];
    char command[KEY_LEN];
    char *args[MAX_TOKENS];
    int argc = 0;
    char result[OUT_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        parse_line(line, command, args, &argc);
        if (command[0] == '\0') {
            continue;
        }
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        int mutation = strcmp(command, "NEW") == 0 || strcmp(command, "ADD") == 0
            || strcmp(command, "UPD") == 0 || strcmp(command, "DEL") == 0
            || strcmp(command, "MARK") == 0;
        if (mutation) {
            history_push(history, &store);
        }
        if (strcmp(command, "NEW") == 0) {
            create_book(&store, args, argc, result, sizeof(result));
        } else if (strcmp(command, "ADD") == 0) {
            create_note(&store, args, argc, result, sizeof(result));
        } else if (strcmp(command, "UPD") == 0) {
            update_note(&store, args, argc, result, sizeof(result));
        } else if (strcmp(command, "DEL") == 0) {
            delete_note(&store, args, argc, result, sizeof(result));
        } else if (strcmp(command, "MARK") == 0) {
            toggle_mark(&store, args, argc, result, sizeof(result));
        } else if (strcmp(command, "FIND") == 0) {
            if (argc != 1 || !valid_key(args[0])) {
                snprintf(result, sizeof(result), "ERR BAD_ARGS");
            } else {
                NoteList found;
                find_notes(&store, args[0], &found);
                render_notes(&found, -1, result, sizeof(result));
            }
        } else if (strcmp(command, "TOP") == 0) {
            long value = 0;
            if (argc != 1 || !parse_long(args[0], &value)) {
                snprintf(result, sizeof(result), "ERR BAD_INT");
            } else if (value < 1) {
                snprintf(result, sizeof(result), "ERR RANGE");
            } else {
                NoteList ranked;
                int limit = value > MAX_NOTES ? MAX_NOTES : (int)value;
                top_notes(&store, limit, &ranked);
                render_notes(&ranked, -1, result, sizeof(result));
            }
        } else if (strcmp(command, "STATS") == 0) {
            if (argc != 0) {
                snprintf(result, sizeof(result), "ERR BAD_ARGS");
            } else {
                build_stats(&store, result, sizeof(result));
            }
        } else if (strcmp(command, "UNDO") == 0) {
            history_undo(history, &store, result, sizeof(result));
        } else {
            snprintf(result, sizeof(result), "ERR BAD_CMD");
        }
        if (mutation && strncmp(result, "ERR ", 4) == 0) {
            history_discard(history);
        }
        printf("%s\n", result);
    }
    free(history);
    return 0;
}
