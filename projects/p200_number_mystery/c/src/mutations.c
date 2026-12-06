#include "app.h"

static const char *GEN_LIST[] = {"LIN", "ALT", "GEO", "FIB"};
static const char *OP_LIST[] = {"SUM", "PRODX", "MAXGAP", "CNTEVEN"};

static int digit_count(long long value) {
    long long probe = value;
    int digits = 1;
    while (probe >= 10) {
        probe /= 10;
        digits += 1;
    }
    return digits;
}

void cmd_create(Store *st, char **toks, int ntok) {
    char lid[MAX_ID_STORE];
    char gen[8];
    char op[10];
    long long a = 0;
    long long b = 0;
    long long n = 0;
    int ok_id;
    int ok_gen;
    int ok_op;
    Level *level;
    gen[0] = '\0';
    op[0] = '\0';
    if (ntok != 7) {
        print_err("SYNTAX");
        return;
    }
    ok_id = parse_id_token(toks[1], lid);
    ok_gen = parse_rule_token(toks[2], GEN_LIST, 4, gen);
    ok_op = parse_rule_token(toks[3], OP_LIST, 4, op);
    if (!ok_id || !parse_int(toks[4], &a) || !parse_int(toks[5], &b) ||
        !parse_int(toks[6], &n)) {
        print_err("SYNTAX");
        return;
    }
    if (!ok_gen || !ok_op) {
        print_err("BAD_RULE");
        return;
    }
    if (a < 0 || a > 1000 || b < 0 || b > 1000 || n < 1 || n > MAX_PUZZLE_LEN) {
        print_err("RANGE");
        return;
    }
    if (store_get(st, lid) != NULL) {
        print_err("DUP_ID");
        return;
    }
    if (store_count(st) >= MAX_LEVELS) {
        print_err("LIMIT");
        return;
    }
    level = store_add(st, lid);
    if (level == NULL) {
        print_err("LIMIT");
        return;
    }
    strcpy(level->gen, gen);
    strcpy(level->op, op);
    level->a = (int)a;
    level->b = (int)b;
    level->n = (int)n;
    build_sequence(level);
    compute_answer(level);
    history_push(st, "LEVEL", lid, NULL);
    printf("LEVEL %s ready\n", lid);
}

void cmd_answer(Store *st, char **toks, int ntok) {
    char lid[MAX_ID_STORE];
    long long value = 0;
    long long points;
    Level *level;
    Snapshot snap;
    if (ntok != 3) {
        print_err("SYNTAX");
        return;
    }
    if (!parse_id_token(toks[1], lid) || !parse_int(toks[2], &value)) {
        print_err("SYNTAX");
        return;
    }
    if (value < 0) {
        print_err("BAD_VALUE");
        return;
    }
    level = store_get(st, lid);
    if (level == NULL) {
        print_err("NO_LEVEL");
        return;
    }
    if (level->solved) {
        print_err("SOLVED");
        return;
    }
    snap = snapshot_of(level);
    if (value == level->answer) {
        points = 100 + 10LL * level->n - 25LL * level->hints - 8LL * level->attempts;
        if (points < 1) {
            points = 1;
        }
        level->solved = 1;
        level->score = points;
        history_push(st, "ANSWER", lid, &snap);
        printf("CORRECT %s %lld answer=%lld total=%lld\n", lid, points,
               level->answer, store_score_sum(st));
        return;
    }
    level->attempts += 1;
    history_push(st, "ANSWER", lid, &snap);
    printf("WRONG %s %d\n", lid, level->attempts);
}

void cmd_hint(Store *st, char **toks, int ntok) {
    char lid[MAX_ID_STORE];
    Level *level;
    Snapshot snap;
    if (ntok != 2) {
        print_err("SYNTAX");
        return;
    }
    if (!parse_id_token(toks[1], lid)) {
        print_err("SYNTAX");
        return;
    }
    level = store_get(st, lid);
    if (level == NULL) {
        print_err("NO_LEVEL");
        return;
    }
    if (level->solved) {
        print_err("SOLVED");
        return;
    }
    if (level->hints >= MAX_HINTS) {
        print_err("HINT_LIMIT");
        return;
    }
    snap = snapshot_of(level);
    level->hints += 1;
    history_push(st, "HINT", lid, &snap);
    if (level->hints == 1) {
        printf("HINT %s 1 GEN=%s OP=%s N=%d\n", lid, level->gen, level->op, level->n);
    } else if (level->hints == 2) {
        const char *parity = (level->answer % 2 == 0) ? "EVEN" : "ODD";
        printf("HINT %s 2 PARITY=%s DIGITS=%d\n", lid, parity, digit_count(level->answer));
    } else {
        printf("HINT %s 3 MOD100=%lld\n", lid, level->answer % 100);
    }
}
