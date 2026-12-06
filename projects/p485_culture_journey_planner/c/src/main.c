#include "app.h"

static void dispatch(State *state, const Tokens *args, Buffer *out) {
    const char *command = args->tokens[0];
    if (strcmp(command, "ADD_SITE") == 0) {
        cmd_add_site(state, args, out);
    } else if (strcmp(command, "ADD_TRIP") == 0) {
        cmd_add_trip(state, args, out);
    } else if (strcmp(command, "PLAN") == 0) {
        cmd_plan(state, args, out);
    } else if (strcmp(command, "UNPLAN") == 0) {
        cmd_unplan(state, args, out);
    } else if (strcmp(command, "RATE") == 0) {
        cmd_rate(state, args, out);
    } else if (strcmp(command, "UNDO") == 0) {
        if (args->count != 1) {
            buf_init(out);
            buf_add(out, "ERR SYNTAX");
            return;
        }
        cmd_undo(state, out);
    } else if (strcmp(command, "QUERY") == 0) {
        cmd_query(state, args, out);
    } else if (strcmp(command, "FIND") == 0) {
        cmd_find(state, args, out);
    } else if (strcmp(command, "TOP") == 0) {
        cmd_top(state, args, out);
    } else if (strcmp(command, "STATS") == 0) {
        cmd_stats(state, args, out);
    } else {
        buf_init(out);
        buf_add(out, "ERR UNKNOWN");
    }
}

int main(void) {
    static State state;
    Buffer out;
    char line[LINE_MAX];
    state_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens args = tokenize(line);
        if (args.count == 0) {
            continue;
        }
        if (strcmp(args.tokens[0], "QUIT") == 0) {
            if (args.count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        dispatch(&state, &args, &out);
        printf("%s\n", out.data);
    }
    return 0;
}
