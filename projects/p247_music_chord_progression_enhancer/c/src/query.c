/* Harmonic lookups: base weights, function classes, tension and SHOW rows. */

#include "app.h"

static const int BASE_MAJOR[7] = {0, 20, 15, 10, 25, 5, 35};
static const int BASE_MINOR[7] = {0, 30, 15, 12, 25, 8, 35};
static const int DIATONIC_MAJOR[7] = {0, 1, 1, 0, 0, 1, 1};
static const int DIATONIC_MINOR[7] = {1, 1, 0, 1, 1, 0, 0};

const int *base_table(const char *mode) {
    if (strcmp(mode, "major") == 0) {
        return BASE_MAJOR;
    }
    return BASE_MINOR;
}

int diatonic_minor(const char *mode, int deg) {
    if (deg < 0 || deg > 6) {
        return 0;
    }
    if (strcmp(mode, "major") == 0) {
        return DIATONIC_MAJOR[deg];
    }
    return DIATONIC_MINOR[deg];
}

const char *func_class(int deg) {
    if (deg == 0 || deg == 2 || deg == 5) {
        return "TONIC";
    }
    if (deg == 1 || deg == 3) {
        return "SUBDOMINANT";
    }
    return "DOMINANT";
}

int chord_tension(const Chord *ch, const char *mode) {
    const int *base = base_table(mode);
    int total = base[ch->deg] + ext_weight(ch->ext) + ch->bass * 12;
    if (ch->minor != diatonic_minor(mode, ch->deg)) {
        total += 8;
    }
    return total;
}

int progression_tension(const Prog *prog) {
    int total = 0;
    const int *table = base_table(prog->mode);
    int i;
    for (i = 0; i < prog->n; ++i) {
        const Chord *ch = &prog->chords[i];
        total += table[ch->deg] + ext_weight(ch->ext) + ch->bass * 12;
        if (ch->minor != diatonic_minor(prog->mode, ch->deg)) {
            total += 8;
        }
    }
    return total;
}

void op_show(App *app, char **args, int nargs) {
    Prog *prog;
    const char *want = NULL;
    int pos = 0;
    int i;
    if (nargs < 1 || nargs > 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR ID\n");
        return;
    }
    prog = store_get(app, args[0]);
    if (prog == NULL) {
        printf("ERR NO_PROGRESSION\n");
        return;
    }
    if (nargs == 2) {
        want = args[1];
        if (strcmp(want, "TONIC") != 0 && strcmp(want, "SUBDOMINANT") != 0 &&
            strcmp(want, "DOMINANT") != 0) {
            printf("ERR ARG\n");
            return;
        }
    }
    printf("SHOW %s %d\n", args[0], prog->n);
    for (i = 0; i < prog->n; ++i) {
        const Chord *ch = &prog->chords[i];
        const char *tag;
        char text[32];
        pos += 1;
        tag = func_class(ch->deg);
        if (want != NULL && strcmp(tag, want) != 0) {
            continue;
        }
        render_chord(ch, text, sizeof(text));
        printf("CHORD %d %s %s %d\n", pos, text, tag, chord_tension(ch, prog->mode));
    }
}
