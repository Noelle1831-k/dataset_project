#include "app.h"

const char *background_label(const Canvas *canvas) {
    if (canvas->newbg[0] == '\0') {
        return "-";
    }
    return canvas->newbg;
}

void show_line(const Canvas *canvas, char *out, size_t cap) {
    snprintf(out, cap, "OK %s %d %d %s %s %d %d %d",
             canvas->id, canvas->w, canvas->h, canvas->bg,
             background_label(canvas), canvas->subject,
             coverage_bp(canvas), canvas->applied);
}

int cmd_show(State *st, const char *cid) {
    const Canvas *canvas = find_canvas_const(st, cid);
    if (canvas == NULL) {
        printf("ERR NOT_FOUND\n");
        return 1;
    }
    char line[128];
    show_line(canvas, line, sizeof(line));
    printf("%s\n", line);
    return 1;
}

int select_by_coverage(const State *st, int floor, const Canvas **out) {
    int used = 0;
    for (int i = 0; i < st->count; i += 1) {
        const Canvas *canvas = &st->canvases[i];
        int score = coverage_bp(canvas);
        if (score < floor) {
            continue;
        }
        out[used] = canvas;
        used += 1;
    }
    return used;
}
