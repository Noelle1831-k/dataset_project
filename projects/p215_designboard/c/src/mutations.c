#include "app.h"

void cmd_canvas(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (nargs != 2) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    long long width = 0;
    long long height = 0;
    if (!parse_bounded(args[0], 1, 5000, &width) || !parse_bounded(args[1], 1, 5000, &height)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    canvas_reset(canvas, (int)width, (int)height);
    out_add(out, "OK CANVAS %lld %lld", width, height);
}

void cmd_add(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (!canvas_ready(canvas)) {
        out_add(out, "ERR NO_CANVAS");
        return;
    }
    if (nargs != 6) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    if (!is_ident(args[0])) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    int kind = 0;
    if (!parse_kind(args[1], &kind)) {
        out_add(out, "ERR BAD_KIND");
        return;
    }
    long long x = 0;
    long long y = 0;
    long long w = 0;
    long long h = 0;
    if (!parse_bounded(args[2], 0, 5000, &x) || !parse_bounded(args[3], 0, 5000, &y)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    if (!parse_bounded(args[4], 1, 5000, &w) || !parse_bounded(args[5], 1, 5000, &h)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    if (has_element(canvas, args[0])) {
        out_add(out, "ERR DUP_ID");
        return;
    }
    if (x + w > canvas->width || y + h > canvas->height) {
        out_add(out, "ERR OUT_OF_BOUNDS");
        return;
    }
    Element elem;
    memset(&elem, 0, sizeof(elem));
    strncpy(elem.id, args[0], ID_LEN - 1);
    elem.id[ID_LEN - 1] = '\0';
    elem.kind = kind;
    elem.x = (int)x;
    elem.y = (int)y;
    elem.w = (int)w;
    elem.h = (int)h;
    elem.style = 0;
    elem.layer = canvas->next_layer;
    int layer = canvas->next_layer;
    insert_element(canvas, &elem);
    out_add(out, "OK ADD %s %d", elem.id, layer);
}

void cmd_move(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (!canvas_ready(canvas)) {
        out_add(out, "ERR NO_CANVAS");
        return;
    }
    if (nargs != 3) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    long long dx = 0;
    long long dy = 0;
    if (!parse_int(args[1], &dx) || !parse_int(args[2], &dy)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    Element *elem = find_element(canvas, args[0]);
    if (elem == NULL) {
        out_add(out, "ERR NO_ID");
        return;
    }
    long long nx = (long long)elem->x + dx;
    long long ny = (long long)elem->y + dy;
    if (nx < 0 || ny < 0) {
        out_add(out, "ERR OUT_OF_BOUNDS");
        return;
    }
    if (nx + elem->w > canvas->width || ny + elem->h > canvas->height) {
        out_add(out, "ERR OUT_OF_BOUNDS");
        return;
    }
    elem->x = (int)nx;
    elem->y = (int)ny;
    out_add(out, "OK MOVE %s %d %d", elem->id, elem->x, elem->y);
}

void cmd_style(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (!canvas_ready(canvas)) {
        out_add(out, "ERR NO_CANVAS");
        return;
    }
    if (nargs != 2) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    long long value = 0;
    if (!parse_bounded(args[1], 0, 9, &value)) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    Element *elem = find_element(canvas, args[0]);
    if (elem == NULL) {
        out_add(out, "ERR NO_ID");
        return;
    }
    elem->style = (int)value;
    out_add(out, "OK STYLE %s %d", elem->id, elem->style);
}

void cmd_link(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (!canvas_ready(canvas)) {
        out_add(out, "ERR NO_CANVAS");
        return;
    }
    if (nargs != 2) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    if (!has_element(canvas, args[0]) || !has_element(canvas, args[1])) {
        out_add(out, "ERR NO_ID");
        return;
    }
    if (strcmp(args[0], args[1]) == 0) {
        out_add(out, "ERR SELF_LINK");
        return;
    }
    if (has_link(canvas, args[0], args[1])) {
        out_add(out, "ERR DUP_LINK");
        return;
    }
    add_link(canvas, args[0], args[1]);
    out_add(out, "OK LINK %s %s %d", args[0], args[1], canvas->link_count);
}

void cmd_del(Canvas *canvas, char args[][MAX_TOKEN], int nargs, Out *out) {
    if (!canvas_ready(canvas)) {
        out_add(out, "ERR NO_CANVAS");
        return;
    }
    if (nargs != 1) {
        out_add(out, "ERR BAD_ARG");
        return;
    }
    if (!has_element(canvas, args[0])) {
        out_add(out, "ERR NO_ID");
        return;
    }
    int dropped = remove_element(canvas, args[0]);
    out_add(out, "OK DEL %s %d", args[0], dropped);
}
