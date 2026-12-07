#include "app.h"

bool push_snapshot(Canvas *canvas) {
    int cells = canvas->width * canvas->height;
    int *colors = (int *)malloc((size_t)cells * sizeof(int));
    if (colors == NULL) {
        return false;
    }
    int *owners = (int *)malloc((size_t)cells * sizeof(int));
    if (owners == NULL) {
        free(colors);
        return false;
    }
    memcpy(colors, canvas->colors, (size_t)cells * sizeof(int));
    memcpy(owners, canvas->owners, (size_t)cells * sizeof(int));
    if (canvas->history_count >= HISTORY_LIMIT) {
        free(canvas->history[0].colors);
        free(canvas->history[0].owners);
        for (int index = 1; index < canvas->history_count; index += 1) {
            canvas->history[index - 1] = canvas->history[index];
        }
        canvas->history_count -= 1;
    }
    Snapshot *snapshot = &canvas->history[canvas->history_count];
    snapshot->colors = colors;
    snapshot->owners = owners;
    canvas->history_count += 1;
    return true;
}

void restore_snapshot(Canvas *canvas, const Snapshot *snapshot) {
    int cells = canvas->width * canvas->height;
    memcpy(canvas->colors, snapshot->colors, (size_t)cells * sizeof(int));
    memcpy(canvas->owners, snapshot->owners, (size_t)cells * sizeof(int));
}

void command_undo(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out) {
    if (!engine->active) {
        output_add(out, "ERR NO_CANVAS");
        return;
    }
    if (count > 2) {
        output_add(out, "ERR SYNTAX");
        return;
    }
    int steps = 1;
    if (count == 2) {
        char error[16];
        if (!parse_integer(tokens[1], 1, HISTORY_LIMIT, &steps, error)) {
            output_add(out, "ERR %s", error);
            return;
        }
    }
    Canvas *canvas = &engine->canvas;
    if (canvas->history_count == 0) {
        output_add(out, "ERR NO_HISTORY");
        return;
    }
    int take = steps < canvas->history_count ? steps : canvas->history_count;
    Snapshot chosen;
    chosen.colors = NULL;
    chosen.owners = NULL;
    for (int index = 0; index < take; index += 1) {
        Snapshot current = canvas->history[canvas->history_count - 1];
        canvas->history_count -= 1;
        if (index + 1 < take) {
            free(current.colors);
            free(current.owners);
        } else {
            chosen = current;
        }
    }
    restore_snapshot(canvas, &chosen);
    free(chosen.colors);
    free(chosen.owners);
    output_add(out, "OK UNDO %d %d", take, canvas->history_count);
}
