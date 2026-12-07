/* State transitions for LOAD / ADD / SET / DEL with invariant ordering. */

#include "app.h"

static void emit_error(const char *code) {
    printf("%s\n", code);
}

void op_load(App *app, char **args, int nargs) {
    Chord buf[SPLIT_CAP];
    int cn = 0;
    if (nargs != 4) {
        emit_error("ERR SYNTAX");
        return;
    }
    if (!valid_id(args[0])) {
        emit_error("ERR ID");
        return;
    }
    if (!parse_key(args[1])) {
        emit_error("ERR KEY");
        return;
    }
    if (!parse_mode(args[2])) {
        emit_error("ERR MODE");
        return;
    }
    if (!split_chords(args[3], buf, SPLIT_CAP, &cn)) {
        emit_error("ERR CHORD");
        return;
    }
    if (cn > MAX_CHORDS) {
        emit_error("ERR LIMIT");
        return;
    }
    if (store_exists(app, args[0])) {
        emit_error("ERR DUP_ID");
        return;
    }
    if (store_count(app) >= MAX_PROGS) {
        emit_error("ERR LIMIT");
        return;
    }
    hist_record_load(app, args[0]);
    store_create(app, args[0], args[1], args[2], buf, cn);
    printf("OK LOAD %s %d\n", args[0], cn);
}

void op_add(App *app, char **args, int nargs) {
    Prog *prog;
    Chord ch;
    int pos = 0;
    int n;
    int i;
    if (nargs != 3) {
        emit_error("ERR SYNTAX");
        return;
    }
    if (!valid_id(args[0])) {
        emit_error("ERR ID");
        return;
    }
    prog = store_get(app, args[0]);
    if (prog == NULL) {
        emit_error("ERR NO_PROGRESSION");
        return;
    }
    if (!parse_int(args[1], &pos)) {
        emit_error("ERR ARG");
        return;
    }
    if (!parse_chord(args[2], &ch)) {
        emit_error("ERR CHORD");
        return;
    }
    n = prog->n;
    if (pos < 1 || pos > n + 1) {
        emit_error("ERR RANGE");
        return;
    }
    if (n >= MAX_CHORDS) {
        emit_error("ERR LIMIT");
        return;
    }
    hist_record_edit(app, args[0], prog->chords, n);
    for (i = n; i > pos - 1; --i) {
        prog->chords[i] = prog->chords[i - 1];
    }
    prog->chords[pos - 1] = ch;
    prog->n = n + 1;
    printf("OK ADD %s %d %d\n", args[0], pos, n + 1);
}

void op_set(App *app, char **args, int nargs) {
    Prog *prog;
    Chord ch;
    char text[32];
    int pos = 0;
    int n;
    if (nargs != 3) {
        emit_error("ERR SYNTAX");
        return;
    }
    if (!valid_id(args[0])) {
        emit_error("ERR ID");
        return;
    }
    prog = store_get(app, args[0]);
    if (prog == NULL) {
        emit_error("ERR NO_PROGRESSION");
        return;
    }
    if (!parse_int(args[1], &pos)) {
        emit_error("ERR ARG");
        return;
    }
    if (!parse_chord(args[2], &ch)) {
        emit_error("ERR CHORD");
        return;
    }
    n = prog->n;
    if (pos < 1 || pos > n) {
        emit_error("ERR RANGE");
        return;
    }
    hist_record_edit(app, args[0], prog->chords, n);
    prog->chords[pos - 1] = ch;
    render_chord(&ch, text, sizeof(text));
    printf("OK SET %s %d %s\n", args[0], pos, text);
}

void op_del(App *app, char **args, int nargs) {
    Prog *prog;
    int pos = 0;
    int n;
    int i;
    if (nargs != 2) {
        emit_error("ERR SYNTAX");
        return;
    }
    if (!valid_id(args[0])) {
        emit_error("ERR ID");
        return;
    }
    prog = store_get(app, args[0]);
    if (prog == NULL) {
        emit_error("ERR NO_PROGRESSION");
        return;
    }
    if (!parse_int(args[1], &pos)) {
        emit_error("ERR ARG");
        return;
    }
    n = prog->n;
    if (pos < 1 || pos > n) {
        emit_error("ERR RANGE");
        return;
    }
    hist_record_edit(app, args[0], prog->chords, n);
    for (i = pos - 1; i + 1 < n; ++i) {
        prog->chords[i] = prog->chords[i + 1];
    }
    prog->n = n - 1;
    printf("OK DEL %s %d\n", args[0], n - 1);
}
