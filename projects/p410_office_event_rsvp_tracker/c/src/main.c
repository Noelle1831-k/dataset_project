#include "app.h"

static void dispatch(State *state, char **parts, int count) {
    if (count == 0) {
        return;
    }
    const char *command = parts[0];
    if (strcmp(command, "EVENT") == 0) {
        handle_event(state, parts, count);
    } else if (strcmp(command, "INVITE") == 0) {
        handle_invite(state, parts, count);
    } else if (strcmp(command, "RSVP") == 0) {
        handle_rsvp(state, parts, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(state, parts, count);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(state, parts, count);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(state, parts, count);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(state, parts, count);
    } else if (strcmp(command, "CAL") == 0) {
        handle_cal(state, parts, count);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}

static void run(void) {
    State state;
    state_init(&state);
    char *buffer = NULL;
    size_t cap = 0;
    char *parts[32];
    while (read_line(stdin, &buffer, &cap) >= 0) {
        if (is_blank(buffer)) {
            continue;
        }
        int count = split_tokens(buffer, parts, 32);
        if (count == 0) {
            continue;
        }
        if (strcmp(parts[0], "QUIT") == 0) {
            break;
        }
        dispatch(&state, parts, count);
    }
    free(buffer);
}

int main(void) {
    run();
    return 0;
}
