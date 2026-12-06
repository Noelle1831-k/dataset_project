#include "app.h"

void push_snapshot(Engine *engine) {
    Snapshot snap;
    clone_snapshot(engine, &snap);
    if (engine->history_count < MAX_HISTORY) {
        engine->history[engine->history_count] = snap;
        engine->history_count += 1;
    } else {
        memmove(&engine->history[0], &engine->history[1], sizeof(Snapshot) * (MAX_HISTORY - 1));
        engine->history[MAX_HISTORY - 1] = snap;
    }
}

int history_depth(const Engine *engine) {
    return engine->history_count;
}

void cmd_undo(Engine *engine, char tokens[][MAX_TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!engine->initialized || engine->history_count == 0) {
        printf("ERR NO_UNDO\n");
        return;
    }
    engine->history_count -= 1;
    Snapshot snap = engine->history[engine->history_count];
    restore_snapshot(engine, &snap);
    printf("OK UNDO day=%d animals=%d\n", engine->day, engine->animal_count);
}
