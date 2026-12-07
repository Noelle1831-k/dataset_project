#include "app.h"

#define PID_MIN 1
#define PID_MAX 999999

static int mut_create(Store *st, const Tokens *t, char *line) {
    if (!arity(t, 3, 3)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    int pid = 0;
    if (!parse_uint(t->tok[1], PID_MIN, PID_MAX, &pid)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    if (!valid_name(t->tok[2])) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    char cat[CAT_LEN];
    if (!parse_category(t->tok[3], cat)) {
        snprintf(line, LINE_LEN, "ERR CAT");
        return 0;
    }
    if (store_exists(st, pid)) {
        snprintf(line, LINE_LEN, "ERR EXISTS");
        return 0;
    }
    store_create(st, pid, t->tok[2], cat);
    snprintf(line, LINE_LEN, "OK PALETTE %d", pid);
    return 1;
}

static int mut_add(Store *st, const Tokens *t, char *line) {
    if (!arity(t, 3, 3)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    int pid = 0;
    if (!parse_uint(t->tok[1], PID_MIN, PID_MAX, &pid)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    Palette *pal = store_get(st, pid);
    if (pal == NULL) {
        snprintf(line, LINE_LEN, "ERR NOENT");
        return 0;
    }
    int r = 0;
    int g = 0;
    int b = 0;
    if (!parse_hex(t->tok[2], &r, &g, &b)) {
        snprintf(line, LINE_LEN, "ERR HEX");
        return 0;
    }
    char note[NOTE_LEN];
    if (!parse_note(t->tok[3], note)) {
        snprintf(line, LINE_LEN, "ERR NOTE");
        return 0;
    }
    Color color;
    if (!color_make(t->tok[2], note, &color)) {
        snprintf(line, LINE_LEN, "ERR HEX");
        return 0;
    }
    color_push(pal, &color);
    snprintf(line, LINE_LEN, "OK ADD %d %d", pid, pal->count - 1);
    return 1;
}

static int mut_delete(Store *st, const Tokens *t, char *line) {
    if (!arity(t, 2, 2)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    int pid = 0;
    int index = 0;
    if (!parse_uint(t->tok[1], PID_MIN, PID_MAX, &pid)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    if (!parse_uint(t->tok[2], 0, PID_MAX, &index)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    Palette *pal = store_get(st, pid);
    if (pal == NULL) {
        snprintf(line, LINE_LEN, "ERR NOENT");
        return 0;
    }
    if (index >= pal->count) {
        snprintf(line, LINE_LEN, "ERR RANGE");
        return 0;
    }
    int i = index;
    while (i + 1 < pal->count) {
        pal->colors[i] = pal->colors[i + 1];
        i += 1;
    }
    pal->count -= 1;
    snprintf(line, LINE_LEN, "OK DEL %d %d", pid, index);
    return 1;
}

static int mut_move(Store *st, const Tokens *t, char *line) {
    if (!arity(t, 3, 3)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    int pid = 0;
    int src = 0;
    int dst = 0;
    if (!parse_uint(t->tok[1], PID_MIN, PID_MAX, &pid)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    if (!parse_uint(t->tok[2], 0, PID_MAX, &src)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    if (!parse_uint(t->tok[3], 0, PID_MAX, &dst)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    Palette *pal = store_get(st, pid);
    if (pal == NULL) {
        snprintf(line, LINE_LEN, "ERR NOENT");
        return 0;
    }
    if (src >= pal->count || dst >= pal->count) {
        snprintf(line, LINE_LEN, "ERR RANGE");
        return 0;
    }
    Color picked = pal->colors[src];
    if (src < dst) {
        int i = src;
        while (i < dst) {
            pal->colors[i] = pal->colors[i + 1];
            i += 1;
        }
    } else if (src > dst) {
        int i = src;
        while (i > dst) {
            pal->colors[i] = pal->colors[i - 1];
            i -= 1;
        }
    }
    pal->colors[dst] = picked;
    snprintf(line, LINE_LEN, "OK MOVE %d %d", pid, dst);
    return 1;
}

static int mut_dup(Store *st, const Tokens *t, char *line) {
    if (!arity(t, 2, 2)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    int pid = 0;
    int index = 0;
    if (!parse_uint(t->tok[1], PID_MIN, PID_MAX, &pid)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    if (!parse_uint(t->tok[2], 0, PID_MAX, &index)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    Palette *pal = store_get(st, pid);
    if (pal == NULL) {
        snprintf(line, LINE_LEN, "ERR NOENT");
        return 0;
    }
    if (index >= pal->count) {
        snprintf(line, LINE_LEN, "ERR RANGE");
        return 0;
    }
    Color copy = pal->colors[index];
    if (!color_push(pal, &copy)) {
        snprintf(line, LINE_LEN, "ERR ARGS");
        return 0;
    }
    int i = pal->count - 1;
    while (i > index + 1) {
        pal->colors[i] = pal->colors[i - 1];
        i -= 1;
    }
    pal->colors[index + 1] = copy;
    snprintf(line, LINE_LEN, "OK DUP %d %d", pid, index + 1);
    return 1;
}

int mut_dispatch(Store *st, const char *cmd, const Tokens *t, char *line) {
    if (strcmp(cmd, "PALETTE") == 0) {
        return mut_create(st, t, line);
    }
    if (strcmp(cmd, "ADD") == 0) {
        return mut_add(st, t, line);
    }
    if (strcmp(cmd, "DEL") == 0) {
        return mut_delete(st, t, line);
    }
    if (strcmp(cmd, "MOVE") == 0) {
        return mut_move(st, t, line);
    }
    if (strcmp(cmd, "DUP") == 0) {
        return mut_dup(st, t, line);
    }
    snprintf(line, LINE_LEN, "ERR CMD");
    return 0;
}
