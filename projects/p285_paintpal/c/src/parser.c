#include "app.h"

static int pp_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

static int pp_known_field(const char *field) {
    if (strcmp(field, "layer") == 0 || strcmp(field, "x") == 0 ||
        strcmp(field, "y") == 0 || strcmp(field, "w") == 0 ||
        strcmp(field, "h") == 0 || strcmp(field, "color") == 0 ||
        strcmp(field, "brush") == 0 || strcmp(field, "size") == 0 ||
        strcmp(field, "opacity") == 0 || strcmp(field, "blend") == 0) {
        return 1;
    }
    return 0;
}

static int pp_valid_brush(const char *text) {
    return strcmp(text, "PENCIL") == 0 || strcmp(text, "AIRBRUSH") == 0 ||
           strcmp(text, "MARKER") == 0 || strcmp(text, "SPRAY") == 0;
}

static int pp_valid_blend(const char *text) {
    return strcmp(text, "NORMAL") == 0 || strcmp(text, "MULTIPLY") == 0 ||
           strcmp(text, "SCREEN") == 0 || strcmp(text, "OVERLAY") == 0;
}

int pp_split(char *line, char **out, int cap) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && pp_is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < cap) {
            out[count] = cursor;
            count += 1;
        }
        while (*cursor != '\0' && !pp_is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int pp_parse_uint(const char *text, int *out) {
    long long number = 0;
    const char *cursor = text;
    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        number = number * 10 + (*cursor - '0');
        if (number > 1000000000LL) {
            return 0;
        }
        cursor += 1;
    }
    *out = (int)number;
    return 1;
}

int pp_valid_id(const char *text) {
    size_t length = strlen(text);
    size_t i = 0;
    if (length == 0 || length > 24) {
        return 0;
    }
    for (i = 0; i < length; i += 1) {
        char ch = text[i];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int pp_valid_color(const char *text) {
    size_t i = 0;
    if (strlen(text) != 7 || text[0] != '#') {
        return 0;
    }
    for (i = 1; i < 7; i += 1) {
        char ch = text[i];
        int digit = ch >= '0' && ch <= '9';
        int lower = ch >= 'a' && ch <= 'f';
        int upper = ch >= 'A' && ch <= 'F';
        if (!digit && !lower && !upper) {
            return 0;
        }
    }
    return 1;
}

int pp_int_in(const char *text, int low, int high, int *out, const char **err) {
    int value = 0;
    if (!pp_parse_uint(text, &value)) {
        *err = "ERR NUMBER";
        return 0;
    }
    if (value < low || value > high) {
        *err = "ERR RANGE";
        return 0;
    }
    *out = value;
    return 1;
}

int pp_parse_stroke(char **args, int count, Item *item, const char **err) {
    if (count != 11) {
        *err = "ERR SYNTAX";
        return 0;
    }
    if (!pp_valid_id(args[0])) {
        *err = "ERR ID";
        return 0;
    }
    if (!pp_int_in(args[1], 0, 31, &item->layer, err)) {
        return 0;
    }
    if (!pp_int_in(args[2], 0, 10000, &item->x, err)) {
        return 0;
    }
    if (!pp_int_in(args[3], 0, 10000, &item->y, err)) {
        return 0;
    }
    if (!pp_int_in(args[4], 1, 10000, &item->w, err)) {
        return 0;
    }
    if (!pp_int_in(args[5], 1, 10000, &item->h, err)) {
        return 0;
    }
    if (!pp_valid_color(args[6])) {
        *err = "ERR COLOR";
        return 0;
    }
    if (!pp_valid_brush(args[7])) {
        *err = "ERR VALUE";
        return 0;
    }
    if (!pp_int_in(args[8], 1, 200, &item->size, err)) {
        return 0;
    }
    if (!pp_int_in(args[9], 0, 100, &item->opacity, err)) {
        return 0;
    }
    if (!pp_valid_blend(args[10])) {
        *err = "ERR VALUE";
        return 0;
    }
    snprintf(item->id, PP_ID_SIZE, "%s", args[0]);
    snprintf(item->color, PP_COLOR_SIZE, "%s", args[6]);
    snprintf(item->brush, PP_NAME_SIZE, "%s", args[7]);
    snprintf(item->blend, PP_NAME_SIZE, "%s", args[10]);
    return 1;
}

int pp_parse_modify(char **args, int count, ModifySpec *spec, const char **err) {
    int low = 0;
    int high = 10000;
    if (count != 3) {
        *err = "ERR SYNTAX";
        return 0;
    }
    snprintf(spec->id, PP_ID_SIZE, "%s", args[0]);
    snprintf(spec->field, sizeof(spec->field), "%s", args[1]);
    snprintf(spec->text, PP_TEXT_SIZE, "%s", args[2]);
    spec->is_numeric = 0;
    spec->number = 0;
    if (!pp_known_field(spec->field)) {
        *err = "ERR FIELD";
        return 0;
    }
    if (strcmp(spec->field, "color") == 0) {
        if (!pp_valid_color(spec->text)) {
            *err = "ERR COLOR";
            return 0;
        }
        return 1;
    }
    if (strcmp(spec->field, "brush") == 0) {
        if (!pp_valid_brush(spec->text)) {
            *err = "ERR VALUE";
            return 0;
        }
        return 1;
    }
    if (strcmp(spec->field, "blend") == 0) {
        if (!pp_valid_blend(spec->text)) {
            *err = "ERR VALUE";
            return 0;
        }
        return 1;
    }
    if (strcmp(spec->field, "layer") == 0) {
        high = 31;
    } else if (strcmp(spec->field, "w") == 0 || strcmp(spec->field, "h") == 0) {
        low = 1;
    } else if (strcmp(spec->field, "size") == 0) {
        low = 1;
        high = 200;
    } else if (strcmp(spec->field, "opacity") == 0) {
        high = 100;
    }
    if (!pp_int_in(spec->text, low, high, &spec->number, err)) {
        return 0;
    }
    spec->is_numeric = 1;
    snprintf(spec->text, PP_TEXT_SIZE, "%d", spec->number);
    return 1;
}

int pp_parse_filter_layer(const char *text, int *layer, const char **err) {
    if (strcmp(text, "ALL") == 0) {
        *layer = -1;
        return 1;
    }
    return pp_int_in(text, 0, 31, layer, err);
}

int pp_parse_filter_blend(const char *text, char *blend, const char **err) {
    if (strcmp(text, "ALL") == 0) {
        snprintf(blend, PP_NAME_SIZE, "%s", "ALL");
        return 1;
    }
    if (!pp_valid_blend(text)) {
        *err = "ERR VALUE";
        return 0;
    }
    snprintf(blend, PP_NAME_SIZE, "%s", text);
    return 1;
}
