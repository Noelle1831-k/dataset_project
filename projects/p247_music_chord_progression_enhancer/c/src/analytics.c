/* Aggregate harmony metrics: cadence, unique degrees, score and STATS. */

#include "app.h"

int cadence_bonus(const Chord *chords, int n) {
    int prev;
    int last;
    if (n < 2) {
        return 0;
    }
    prev = chords[n - 2].deg;
    last = chords[n - 1].deg;
    if (prev == 4 && last == 0) {
        return CADENCE_AUTHENTIC;
    }
    if (prev == 3 && last == 0) {
        return CADENCE_PLAGAL;
    }
    if (prev == 4 && last == 5) {
        return CADENCE_DECEPTIVE;
    }
    return 0;
}

int unique_degrees(const Chord *chords, int n) {
    int seen[7] = {0, 0, 0, 0, 0, 0, 0};
    int i;
    int count = 0;
    for (i = 0; i < n; ++i) {
        seen[chords[i].deg] = 1;
    }
    for (i = 0; i < 7; ++i) {
        if (seen[i]) {
            count += 1;
        }
    }
    return count;
}

void func_counts(const Chord *chords, int n, int *out) {
    int i;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    for (i = 0; i < n; ++i) {
        const char *tag = func_class(chords[i].deg);
        if (strcmp(tag, "TONIC") == 0) {
            out[0] += 1;
        } else if (strcmp(tag, "SUBDOMINANT") == 0) {
            out[1] += 1;
        } else {
            out[2] += 1;
        }
    }
}

int progression_score(const Prog *prog) {
    int tension = progression_tension(prog);
    int bonus = cadence_bonus(prog->chords, prog->n);
    int uniq = unique_degrees(prog->chords, prog->n);
    int capped = prog->n < 8 ? prog->n : 8;
    return 500 + bonus + uniq * 12 + capped * 8 - tension / 2;
}

void op_analyze(App *app, char **args, int nargs) {
    Prog *prog;
    int counts[3];
    if (nargs != 1) {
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
    func_counts(prog->chords, prog->n, counts);
    printf("ANALYZE %s %s %s %d %d %d %d %d\n", args[0], prog->key, prog->mode, prog->n,
           progression_tension(prog), cadence_bonus(prog->chords, prog->n),
           unique_degrees(prog->chords, prog->n), progression_score(prog));
    printf("FUNC TONIC %d\n", counts[0]);
    printf("FUNC SUBDOMINANT %d\n", counts[1]);
    printf("FUNC DOMINANT %d\n", counts[2]);
}

void op_stats(App *app, char **args, int nargs) {
    char ids[MAX_PROGS][MAX_ID_LEN + 1];
    int count;
    int progs;
    int chords;
    int longest;
    int avg = 0;
    int authentic = 0;
    int i;
    (void)args;
    if (nargs != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    progs = store_count(app);
    chords = store_total_chords(app);
    longest = store_longest(app);
    if (progs != 0) {
        avg = chords / progs;
    }
    count = store_ids(app, ids, MAX_PROGS);
    for (i = 0; i < count; ++i) {
        Prog *prog = store_get(app, ids[i]);
        if (cadence_bonus(prog->chords, prog->n) == CADENCE_AUTHENTIC) {
            authentic += 1;
        }
    }
    printf("STATS %d %d %d %d %d\n", progs, chords, avg, longest, authentic);
}
