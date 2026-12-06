#include "app.h"

static bool resolve_target(Store *state, const Command *cmd, Image **image_out,
                           int *x0, int *y0, int *x1, int *y1, const char **error) {
    if (cmd->argc != 6) {
        *error = "ERR SYNTAX";
        return false;
    }
    char ident[17];
    if (!parse_id(cmd->args[0], ident, sizeof(ident))) {
        *error = "ERR ARG";
        return false;
    }
    Image *image = find_image(state, ident);
    if (image == NULL) {
        *error = "ERR ID";
        return false;
    }
    long long coords[4];
    for (int i = 0; i < 4; i += 1) {
        if (!parse_int_strict(cmd->args[i + 1], &coords[i])) {
            *error = "ERR ARG";
            return false;
        }
        if (coords[i] > 1000000LL || coords[i] < -1000000LL) {
            *error = "ERR RANGE";
            return false;
        }
    }
    *x0 = (int)coords[0];
    *y0 = (int)coords[1];
    *x1 = (int)coords[2];
    *y1 = (int)coords[3];
    if (!valid_rect(image, *x0, *y0, *x1, *y1)) {
        *error = "ERR RANGE";
        return false;
    }
    *image_out = image;
    return true;
}

void cmd_img(Store *state, const Command *cmd, Lines *out) {
    if (cmd->argc != 3) {
        lines_addf(out, "ERR SYNTAX");
        return;
    }
    char ident[17];
    if (!parse_id(cmd->args[0], ident, sizeof(ident))) {
        lines_addf(out, "ERR ARG");
        return;
    }
    long long width = 0;
    long long height = 0;
    if (!parse_int_strict(cmd->args[1], &width) || !parse_int_strict(cmd->args[2], &height)) {
        lines_addf(out, "ERR ARG");
        return;
    }
    if (width < 1 || height < 1 || width > MAX_DIM || height > MAX_DIM) {
        lines_addf(out, "ERR RANGE");
        return;
    }
    if (width * height > MAX_PIXELS) {
        lines_addf(out, "ERR RANGE");
        return;
    }
    if (has_image(state, ident)) {
        lines_addf(out, "ERR DUP");
        return;
    }
    if (create_image(state, ident, (int)width, (int)height) == NULL) {
        lines_addf(out, "ERR RANGE");
        return;
    }
    record_entry(state, "IMG", ident, NULL, NULL, 0);
    lines_addf(out, "OK IMG %s %lld %lld", ident, width, height);
}

void cmd_set(Store *state, const Command *cmd, Lines *out) {
    Image *image = NULL;
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    const char *error = NULL;
    if (!resolve_target(state, cmd, &image, &x0, &y0, &x1, &y1, &error)) {
        lines_addf(out, "%s", error);
        return;
    }
    int color = 0;
    if (!parse_hex_color(cmd->args[5], &color)) {
        lines_addf(out, "ERR ARG");
        return;
    }
    int total = 0;
    int *indices = rect_cells(image, x0, y0, x1, y1, &total);
    int *old_values = (int *)malloc(sizeof(int) * (size_t)total);
    if (indices == NULL || old_values == NULL) {
        free(indices);
        free(old_values);
        lines_addf(out, "ERR RANGE");
        return;
    }
    for (int i = 0; i < total; i += 1) {
        old_values[i] = image->cells[indices[i]];
        image->cells[indices[i]] = color;
    }
    record_entry(state, "SET", image->ident, indices, old_values, total);
    lines_addf(out, "OK SET %s %d", image->ident, total);
    free(indices);
    free(old_values);
}

void cmd_shade(Store *state, const Command *cmd, Lines *out) {
    Image *image = NULL;
    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    const char *error = NULL;
    if (!resolve_target(state, cmd, &image, &x0, &y0, &x1, &y1, &error)) {
        lines_addf(out, "%s", error);
        return;
    }
    long long percent = 0;
    if (!parse_scalar(cmd->args[5], 0, 200, &percent)) {
        lines_addf(out, "ERR ARG");
        return;
    }
    int total = 0;
    int *indices = rect_cells(image, x0, y0, x1, y1, &total);
    int *old_values = (int *)malloc(sizeof(int) * (size_t)total);
    if (indices == NULL || old_values == NULL) {
        free(indices);
        free(old_values);
        lines_addf(out, "ERR RANGE");
        return;
    }
    int touched = 0;
    for (int i = 0; i < total; i += 1) {
        int pos = indices[i];
        int value = image->cells[pos];
        old_values[i] = value;
        if (value == UNSET) {
            continue;
        }
        int red = (int)(channel_of(value, 16) * percent / 100);
        int green = (int)(channel_of(value, 8) * percent / 100);
        int blue = (int)(channel_of(value, 0) * percent / 100);
        if (red > 255) {
            red = 255;
        }
        if (green > 255) {
            green = 255;
        }
        if (blue > 255) {
            blue = 255;
        }
        image->cells[pos] = pack_color(red, green, blue);
        touched += 1;
    }
    if (touched > 0) {
        record_entry(state, "SHADE", image->ident, indices, old_values, total);
    }
    lines_addf(out, "OK SHADE %s %d", image->ident, touched);
    free(indices);
    free(old_values);
}

void cmd_undo(Store *state, const Command *cmd, Lines *out) {
    if (cmd->argc != 0) {
        lines_addf(out, "ERR SYNTAX");
        return;
    }
    char kind[8];
    char ident[17];
    int restored = 0;
    if (!apply_undo(state, kind, ident, &restored)) {
        lines_addf(out, "ERR EMPTY");
        return;
    }
    if (strcmp(kind, "IMG") == 0) {
        lines_addf(out, "OK UNDO IMG %s", ident);
        return;
    }
    lines_addf(out, "OK UNDO %s %d", kind, restored);
}
