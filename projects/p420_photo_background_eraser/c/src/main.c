#include "app.h"

Reply dispatch(Engine *engine, History *history, const ParsedLine *line) {
    Reply reply;
    Snapshot snap;
    reply.ok = 0;
    strncpy(reply.text, "ERR UNKNOWN_CMD", APP_TEXT - 1);
    reply.text[APP_TEXT - 1] = '\0';
    if (strcmp(line->cmd, "UNDO") == 0) {
        if (history_rollback(history, engine)) {
            reply.ok = 1;
            strncpy(reply.text, "OK UNDO", APP_TEXT - 1);
            return reply;
        }
        strncpy(reply.text, "ERR EMPTY_HISTORY", APP_TEXT - 1);
        return reply;
    }
    if (strcmp(line->cmd, "QUERY") == 0) {
        return op_query(engine, line);
    }
    history_capture(engine, &snap);
    if (strcmp(line->cmd, "INIT") == 0) {
        reply = op_init(engine, line);
    } else if (strcmp(line->cmd, "SET") == 0) {
        reply = op_set(engine, line);
    } else if (strcmp(line->cmd, "RECT") == 0) {
        reply = op_rect(engine, line);
    } else if (strcmp(line->cmd, "FLOOD") == 0) {
        reply = op_flood(engine, line);
    } else if (strcmp(line->cmd, "CROP") == 0) {
        reply = op_crop(engine, line);
    }
    if (reply.ok) {
        history_push(history, &snap);
    } else {
        snapshot_free(&snap);
    }
    return reply;
}

int run(void) {
    static char line[2048];
    Engine engine;
    History history;
    engine.live = 0;
    engine.canvas.w = 0;
    engine.canvas.h = 0;
    engine.canvas.cells = NULL;
    history_init(&history, APP_MAX_UNDO);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed = app_parse_line(line);
        Reply reply;
        if (parsed.kind == APP_KIND_SKIP) {
            continue;
        }
        if (parsed.kind == APP_KIND_QUIT) {
            break;
        }
        if (parsed.kind == APP_KIND_ERR) {
            printf("ERR %s\n", parsed.code);
            continue;
        }
        reply = dispatch(&engine, &history, &parsed);
        printf("%s\n", reply.text);
    }
    engine_reset(&engine);
    free(history.entries);
    return 0;
}

int main(void) {
    return run();
}
