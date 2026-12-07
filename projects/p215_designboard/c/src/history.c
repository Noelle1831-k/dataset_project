#include "app.h"

static Frame RING[MAX_HISTORY];

int should_record(const char *cmd) {
    return strcmp(cmd, "CANVAS") == 0 || strcmp(cmd, "ADD") == 0 ||
           strcmp(cmd, "MOVE") == 0 || strcmp(cmd, "STYLE") == 0 ||
           strcmp(cmd, "LINK") == 0 || strcmp(cmd, "DEL") == 0;
}

void history_init(History *history) {
    history->head = 0;
    history->count = 0;
}

void history_snapshot(History *history, const Canvas *canvas, const char *cmd) {
    history->pending.state = *canvas;
    strncpy(history->pending.cmd, cmd, 15);
    history->pending.cmd[15] = '\0';
}

void history_push(History *history) {
    int slot = history->head + history->count;
    if (slot >= MAX_HISTORY) {
        slot -= MAX_HISTORY;
    }
    RING[slot] = history->pending;
    if (history->count < MAX_HISTORY) {
        history->count += 1;
    } else {
        history->head += 1;
        if (history->head >= MAX_HISTORY) {
            history->head = 0;
        }
    }
}

void cmd_undo(Canvas *canvas, char args[][MAX_TOKEN], int nargs, History *history, Out *out) {
    (void)args;
    if (nargs != 0) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    if (history->count == 0) {
        out_add(out, "ERR EMPTY_HISTORY");
        return;
    }
    int slot = history->head + history->count - 1;
    if (slot >= MAX_HISTORY) {
        slot -= MAX_HISTORY;
    }
    *canvas = RING[slot].state;
    canvas->link_count = count_link_pairs(canvas);
    char name[16];
    strncpy(name, RING[slot].cmd, 15);
    name[15] = '\0';
    history->count -= 1;
    out_add(out, "OK UNDO %s", name);
}
