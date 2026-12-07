#include "app.h"

void dispatch(Store *store, char **tokens, int count) {
    char **args = tokens + 1;
    int argc = count - 1;
    if (equals_ci(tokens[0], "VIDEO")) {
        handle_video(store, args, argc);
        return;
    }
    if (equals_ci(tokens[0], "FRAME")) {
        handle_frame(store, args, argc);
        return;
    }
    if (equals_ci(tokens[0], "SCENE")) {
        handle_scene(store, args, argc);
        return;
    }
    if (equals_ci(tokens[0], "QUERY")) {
        handle_query(store, args, argc);
        return;
    }
    if (equals_ci(tokens[0], "TOP")) {
        handle_top(store, args, argc);
        return;
    }
    if (equals_ci(tokens[0], "STATS")) {
        handle_stats(store, args, argc);
        return;
    }
    if (equals_ci(tokens[0], "UNDO")) {
        handle_undo(store, args, argc);
        return;
    }
    emit_error("CMD");
}

int main(void) {
    static Store store;
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[16];
        int count = tokenize_line(line, tokens, 16);
        if (count == 0) {
            continue;
        }
        if (equals_ci(tokens[0], "QUIT")) {
            break;
        }
        dispatch(&store, tokens, count);
    }
    return 0;
}
