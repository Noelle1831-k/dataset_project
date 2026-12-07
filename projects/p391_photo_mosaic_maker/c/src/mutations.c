#include "app.h"

int apply_style(int color, int style) {
    if (style == 1) {
        return 255 - color;
    }
    if (style == 2) {
        return color / 2;
    }
    return color;
}

void command_canvas(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out) {
    if (count != 3 && count != 4) {
        output_add(out, "ERR SYNTAX");
        return;
    }
    int width = 0;
    int height = 0;
    int style = 0;
    char error[16];
    if (!parse_integer(tokens[1], 1, MAX_SIDE, &width, error)) {
        output_add(out, "ERR %s", error);
        return;
    }
    if (!parse_integer(tokens[2], 1, MAX_SIDE, &height, error)) {
        output_add(out, "ERR %s", error);
        return;
    }
    if (count == 4) {
        if (!parse_style(tokens[3], &style, error)) {
            output_add(out, "ERR %s", error);
            return;
        }
    }
    engine_reset(engine, width, height, style);
    output_add(out, "OK CANVAS %d %d %d", width, height, style);
}

void command_tile(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out) {
    if (!engine->active) {
        output_add(out, "ERR NO_CANVAS");
        return;
    }
    if (count != 6) {
        output_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_identifier(tokens[1])) {
        output_add(out, "ERR BAD_ID");
        return;
    }
    int color = 0;
    int width = 0;
    int height = 0;
    int focus = 0;
    char error[16];
    if (!parse_integer(tokens[2], 0, 255, &color, error) ||
        !parse_integer(tokens[3], 1, 32, &width, error) ||
        !parse_integer(tokens[4], 1, 32, &height, error) ||
        !parse_integer(tokens[5], 0, 100, &focus, error)) {
        output_add(out, "ERR %s", error);
        return;
    }
    bool created = false;
    int slot = tile_register(&engine->canvas, tokens[1], color, width, height, focus, &created);
    if (slot == 0) {
        output_add(out, "ERR CAPACITY");
        return;
    }
    output_add(out, "OK TILE %s %s", tokens[1], created ? "CREATED" : "UPDATED");
}

void command_place(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out) {
    if (!engine->active) {
        output_add(out, "ERR NO_CANVAS");
        return;
    }
    if (count != 5) {
        output_add(out, "ERR SYNTAX");
        return;
    }
    if (!parse_identifier(tokens[1])) {
        output_add(out, "ERR BAD_ID");
        return;
    }
    Canvas *canvas = &engine->canvas;
    Tile *tile = tile_lookup(canvas, tokens[1]);
    if (tile == NULL) {
        output_add(out, "ERR UNKNOWN_TILE");
        return;
    }
    int x = 0;
    int y = 0;
    int scale = 0;
    char error[16];
    if (!parse_integer(tokens[2], -500, 500, &x, error) ||
        !parse_integer(tokens[3], -500, 500, &y, error) ||
        !parse_integer(tokens[4], 25, 400, &scale, error)) {
        output_add(out, "ERR %s", error);
        return;
    }
    int span_x = parse_scaled_span(tile->width, scale);
    int span_y = parse_scaled_span(tile->height, scale);
    int x1 = 0;
    int x2 = 0;
    int y1 = 0;
    int y2 = 0;
    if (!clip_interval(x, span_x, canvas->width, &x1, &x2) ||
        !clip_interval(y, span_y, canvas->height, &y1, &y2)) {
        output_add(out, "ERR OUT_OF_CANVAS");
        return;
    }
    if (!push_snapshot(canvas)) {
        output_add(out, "ERR CAPACITY");
        return;
    }
    int owner = (int)(tile - canvas->tiles) + 1;
    int color = apply_style(tile->color, canvas->style);
    for (int row = y1; row <= y2; row += 1) {
        for (int col = x1; col <= x2; col += 1) {
            canvas->colors[row * canvas->width + col] = color;
            canvas->owners[row * canvas->width + col] = owner;
        }
    }
    int area = (x2 - x1 + 1) * (y2 - y1 + 1);
    output_add(out, "OK PLACE %s %d %d %d %d %d", tokens[1], area, x1, y1, x2, y2);
}

void command_erase(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out) {
    if (!engine->active) {
        output_add(out, "ERR NO_CANVAS");
        return;
    }
    if (count != 5) {
        output_add(out, "ERR SYNTAX");
        return;
    }
    int values[4] = {0, 0, 0, 0};
    char error[16];
    for (int index = 0; index < 4; index += 1) {
        if (!parse_integer(tokens[index + 1], 0, MAX_SIDE - 1, &values[index], error)) {
            output_add(out, "ERR %s", error);
            return;
        }
    }
    int x1 = values[0];
    int y1 = values[1];
    int x2 = values[2];
    int y2 = values[3];
    if (x1 > x2 || y1 > y2) {
        output_add(out, "ERR BAD_RECT");
        return;
    }
    Canvas *canvas = &engine->canvas;
    if (x2 >= canvas->width || y2 >= canvas->height) {
        output_add(out, "ERR OUT_OF_CANVAS");
        return;
    }
    int changed = 0;
    for (int row = y1; row <= y2; row += 1) {
        for (int col = x1; col <= x2; col += 1) {
            int at = row * canvas->width + col;
            if (canvas->owners[at] != 0 || canvas->colors[at] != 0) {
                changed += 1;
            }
        }
    }
    if (changed > 0) {
        if (!push_snapshot(canvas)) {
            output_add(out, "ERR CAPACITY");
            return;
        }
        for (int row = y1; row <= y2; row += 1) {
            for (int col = x1; col <= x2; col += 1) {
                int at = row * canvas->width + col;
                canvas->colors[at] = 0;
                canvas->owners[at] = 0;
            }
        }
    }
    output_add(out, "OK ERASE %d", changed);
}
