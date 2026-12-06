#include "app.h"

static void dispatch(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count) {
    if (strcmp(tokens[0], "INIT") == 0) {
        cmd_init(engine, tokens, count);
    } else if (strcmp(tokens[0], "ADD") == 0) {
        cmd_add(engine, tokens, count);
    } else if (strcmp(tokens[0], "TRACK") == 0) {
        cmd_track(engine, tokens, count);
    } else if (strcmp(tokens[0], "PHOTO") == 0) {
        cmd_photo(engine, tokens, count);
    } else if (strcmp(tokens[0], "REMOVE") == 0) {
        cmd_remove(engine, tokens, count);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(engine, tokens, count);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        cmd_query(engine, tokens, count);
    } else {
        printf("ERR UNKNOWN\n");
    }
}

int main(void) {
    static Engine engine;
    char line[1024];
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    init_engine(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&engine, tokens, count);
    }
    return 0;
}
