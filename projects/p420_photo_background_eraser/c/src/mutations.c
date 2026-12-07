#include "app.h"

static Reply reply_make(int ok, const char *text) {
    Reply reply;
    reply.ok = ok;
    strncpy(reply.text, text, APP_TEXT - 1);
    reply.text[APP_TEXT - 1] = '\0';
    return reply;
}

static const int NEIGHBOR_X[4] = {1, -1, 0, 0};
static const int NEIGHBOR_Y[4] = {0, 0, 1, -1};

Reply op_init(Engine *engine, const ParsedLine *line) {
    char dims[32];
    char text[APP_TEXT];
    int width = line->nums[0];
    int height = line->nums[1];
    if (!app_capacity_ok(width, height)) {
        return reply_make(0, "ERR RANGE");
    }
    if (!canvas_build(&engine->canvas, width, height, 1)) {
        return reply_make(0, "ERR RANGE");
    }
    engine->live = 1;
    dims_text(&engine->canvas, dims, sizeof(dims));
    snprintf(text, sizeof(text), "OK INIT %s", dims);
    return reply_make(1, text);
}

Reply op_set(Engine *engine, const ParsedLine *line) {
    int x = line->nums[0];
    int y = line->nums[1];
    int value = line->nums[2];
    if (!engine->live) {
        return reply_make(0, "ERR NO_CANVAS");
    }
    if (!app_in_range(value, 0, 1)) {
        return reply_make(0, "ERR RANGE");
    }
    if (!canvas_inside(&engine->canvas, x, y)) {
        return reply_make(0, "ERR RANGE");
    }
    canvas_put(&engine->canvas, x, y, value);
    return reply_make(1, "OK SET");
}

Reply op_rect(Engine *engine, const ParsedLine *line) {
    int x1 = line->nums[0];
    int y1 = line->nums[1];
    int x2 = line->nums[2];
    int y2 = line->nums[3];
    int value = line->nums[4];
    int changed = 0;
    int y = 0;
    int x = 0;
    if (!engine->live) {
        return reply_make(0, "ERR NO_CANVAS");
    }
    if (!app_in_range(value, 0, 1)) {
        return reply_make(0, "ERR RANGE");
    }
    if (x1 > x2 || y1 > y2) {
        return reply_make(0, "ERR RANGE");
    }
    if (!canvas_inside(&engine->canvas, x1, y1) || !canvas_inside(&engine->canvas, x2, y2)) {
        return reply_make(0, "ERR RANGE");
    }
    for (y = y1; y <= y2; y += 1) {
        for (x = x1; x <= x2; x += 1) {
            if (canvas_get(&engine->canvas, x, y) == value) {
                continue;
            }
            canvas_put(&engine->canvas, x, y, value);
            changed += 1;
        }
    }
    {
        char text[64];
        snprintf(text, sizeof(text), "OK RECT %d", changed);
        return reply_make(1, text);
    }
}

Reply op_flood(Engine *engine, const ParsedLine *line) {
    int stack[APP_MAX_CELLS * 2];
    int sp = 0;
    int x = line->nums[0];
    int y = line->nums[1];
    int value = line->nums[2];
    int target = 0;
    int changed = 1;
    if (!engine->live) {
        return reply_make(0, "ERR NO_CANVAS");
    }
    if (!app_in_range(value, 0, 1)) {
        return reply_make(0, "ERR RANGE");
    }
    if (!canvas_inside(&engine->canvas, x, y)) {
        return reply_make(0, "ERR RANGE");
    }
    target = canvas_get(&engine->canvas, x, y);
    if (target == value) {
        return reply_make(1, "OK FLOOD 0");
    }
    stack[sp] = x;
    sp += 1;
    stack[sp] = y;
    sp += 1;
    canvas_put(&engine->canvas, x, y, value);
    while (sp > 0) {
        int cy = 0;
        int cx = 0;
        int d = 0;
        sp -= 1;
        cy = stack[sp];
        sp -= 1;
        cx = stack[sp];
        for (d = 0; d < 4; d += 1) {
            int nx = cx + NEIGHBOR_X[d];
            int ny = cy + NEIGHBOR_Y[d];
            if (!canvas_inside(&engine->canvas, nx, ny)) {
                continue;
            }
            if (canvas_get(&engine->canvas, nx, ny) != target) {
                continue;
            }
            canvas_put(&engine->canvas, nx, ny, value);
            changed += 1;
            if (sp + 2 <= (int)(sizeof(stack) / sizeof(stack[0]))) {
                stack[sp] = nx;
                sp += 1;
                stack[sp] = ny;
                sp += 1;
            }
        }
    }
    {
        char text[64];
        snprintf(text, sizeof(text), "OK FLOOD %d", changed);
        return reply_make(1, text);
    }
}

Reply op_crop(Engine *engine, const ParsedLine *line) {
    Canvas cropped;
    char dims[32];
    char text[APP_TEXT];
    int x1 = line->nums[0];
    int y1 = line->nums[1];
    int x2 = line->nums[2];
    int y2 = line->nums[3];
    int width = 0;
    int height = 0;
    int y = 0;
    int x = 0;
    if (!engine->live) {
        return reply_make(0, "ERR NO_CANVAS");
    }
    if (x1 > x2 || y1 > y2) {
        return reply_make(0, "ERR RANGE");
    }
    if (!canvas_inside(&engine->canvas, x1, y1) || !canvas_inside(&engine->canvas, x2, y2)) {
        return reply_make(0, "ERR RANGE");
    }
    width = x2 - x1 + 1;
    height = y2 - y1 + 1;
    cropped.w = 0;
    cropped.h = 0;
    cropped.cells = NULL;
    if (!canvas_build(&cropped, width, height, 0)) {
        return reply_make(0, "ERR RANGE");
    }
    for (y = 0; y < height; y += 1) {
        for (x = 0; x < width; x += 1) {
            canvas_put(&cropped, x, y, canvas_get(&engine->canvas, x1 + x, y1 + y));
        }
    }
    canvas_move(&engine->canvas, &cropped);
    dims_text(&engine->canvas, dims, sizeof(dims));
    snprintf(text, sizeof(text), "OK CROP %s", dims);
    return reply_make(1, text);
}
