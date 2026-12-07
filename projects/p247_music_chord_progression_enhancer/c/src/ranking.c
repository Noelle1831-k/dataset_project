/* Deterministic ordering: RANK table plus EXT/SUB/INV candidate lists. */

#include "app.h"

typedef struct {
    char id[MAX_ID_LEN + 1];
    int score;
} RankRow;

typedef struct {
    int cost;
    int order;
    Chord chord;
} Cand;

static int row_compare(const void *pa, const void *pb) {
    const RankRow *a = (const RankRow *)pa;
    const RankRow *b = (const RankRow *)pb;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return strcmp(a->id, b->id);
}

static int cand_compare(const void *pa, const void *pb) {
    const Cand *a = (const Cand *)pa;
    const Cand *b = (const Cand *)pb;
    if (a->cost != b->cost) {
        return a->cost - b->cost;
    }
    return a->order - b->order;
}

static int build_ext(const Chord *ch, Cand *out) {
    int e;
    int total = 0;
    for (e = 1; e <= 6; ++e) {
        if (e == ch->ext) {
            continue;
        }
        out[total].cost = ext_weight(e) - ext_weight(ch->ext);
        out[total].order = e;
        out[total].chord = *ch;
        out[total].chord.ext = e;
        if (e == 5) {
            out[total].chord.minor = 1;
        }
        total += 1;
    }
    return total;
}

static int build_sub(const Chord *ch, const char *mode, Cand *out) {
    const int *table = base_table(mode);
    int steps[3] = {2, 3, 4};
    int i;
    int total = 0;
    for (i = 0; i < 3; ++i) {
        int deg = (ch->deg + steps[i]) % 7;
        Cand *cand = &out[total];
        cand->order = deg;
        cand->cost = table[deg] - table[ch->deg];
        if (cand->cost < 0) {
            cand->cost = -cand->cost;
        }
        cand->chord = *ch;
        cand->chord.deg = deg;
        cand->chord.ext = 0;
        cand->chord.minor = diatonic_minor(mode, deg);
        if (cand->chord.minor != ch->minor) {
            cand->cost += 6;
        }
        total += 1;
    }
    return total;
}

static int build_inv(const Chord *ch, Cand *out) {
    int b;
    int total = 0;
    for (b = 1; b <= 3; ++b) {
        if (b == ch->bass) {
            continue;
        }
        out[total].order = b;
        out[total].cost = (b > ch->bass ? b - ch->bass : ch->bass - b) * 12;
        out[total].chord = *ch;
        out[total].chord.bass = b;
        total += 1;
    }
    return total;
}

void op_rank(App *app, char **args, int nargs) {
    RankRow rows[MAX_PROGS];
    char ids[MAX_PROGS][MAX_ID_LEN + 1];
    int k = 0;
    int count;
    int limit;
    int i;
    if (nargs != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(args[0], &k)) {
        printf("ERR ARG\n");
        return;
    }
    if (k < 1) {
        printf("ERR RANGE\n");
        return;
    }
    count = store_ids(app, ids, MAX_PROGS);
    for (i = 0; i < count; ++i) {
        Prog *prog = store_get(app, ids[i]);
        strcpy(rows[i].id, ids[i]);
        rows[i].score = progression_score(prog);
    }
    qsort(rows, (size_t)count, sizeof(RankRow), row_compare);
    limit = k < count ? k : count;
    printf("RANK %d\n", limit);
    for (i = 0; i < limit; ++i) {
        printf("ROW %d %s %d\n", i + 1, rows[i].id, rows[i].score);
    }
}

void op_suggest(App *app, char **args, int nargs) {
    Prog *prog;
    Chord ch;
    Cand cands[8];
    int pos = 0;
    int count = 0;
    int keep;
    int i;
    if (nargs != 3) {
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
    if (!parse_int(args[1], &pos)) {
        printf("ERR ARG\n");
        return;
    }
    if (strcmp(args[2], "EXT") != 0 && strcmp(args[2], "SUB") != 0 &&
        strcmp(args[2], "INV") != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (pos < 1 || pos > prog->n) {
        printf("ERR RANGE\n");
        return;
    }
    ch = prog->chords[pos - 1];
    keep = 3;
    if (strcmp(args[2], "EXT") == 0) {
        count = build_ext(&ch, cands);
        keep = 4;
    } else if (strcmp(args[2], "SUB") == 0) {
        count = build_sub(&ch, prog->mode, cands);
    } else {
        count = build_inv(&ch, cands);
    }
    qsort(cands, (size_t)count, sizeof(Cand), cand_compare);
    if (keep > count) {
        keep = count;
    }
    printf("SUGGEST %s %d %s %d\n", args[0], pos, args[2], keep);
    for (i = 0; i < keep; ++i) {
        char text[32];
        render_chord(&cands[i].chord, text, sizeof(text));
        printf("CAND %d %s %d\n", i + 1, text, cands[i].cost);
    }
}
