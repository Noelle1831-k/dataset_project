#include "core.h"
#include "algo.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OP_INCOME 1
#define OP_EXPENSE 2
#define OP_DEL 3
#define OP_GOAL 4

#define OUT_BUF 8192

static const char *ERR_SYNTAX = "ERR SYNTAX";
static const char *ERR_ARGS = "ERR ARGS";
static const char *ERR_DUP = "ERR DUP";
static const char *ERR_DOMAIN = "ERR DOMAIN";
static const char *ERR_MISSING = "ERR MISSING";
static const char *ERR_UNDO = "ERR UNDO_EMPTY";

static const char *COMMANDS[10] = {"INCOME", "EXPENSE", "DEL", "SETGOAL", "LIST",
                                   "REPORT", "OPTIMIZE", "SUGGEST", "UNDO", "STATS"};

int is_integer_token(const char *tok) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    size_t start = tok[0] == '-' ? 1 : 0;
    if (tok[start] == '\0') {
        return 0;
    }
    for (size_t i = start; tok[i] != '\0'; i++) {
        if (!isdigit((unsigned char)tok[i])) {
            return 0;
        }
    }
    if (strlen(tok) - start > 1 && tok[start] == '0') {
        return 0;
    }
    return strlen(tok) - start < 19;
}

int parse_cents(const char *tok, long long *out) {
    if (!is_integer_token(tok)) {
        return 0;
    }
    long long v = 0;
    size_t start = tok[0] == '-' ? 1 : 0;
    for (size_t i = start; tok[i] != '\0'; i++) {
        v = v * 10 + (long long)(tok[i] - '0');
    }
    *out = tok[0] == '-' ? -v : v;
    return 1;
}

int valid_cat(const char *cat) {
    if (cat == NULL || cat[0] == '\0') {
        return 0;
    }
    size_t n = strlen(cat);
    if (n > MAX_CAT) {
        return 0;
    }
    for (size_t i = 0; i < n; i++) {
        char c = cat[i];
        if (!islower((unsigned char)c) && !isdigit((unsigned char)c) && c != '_') {
            return 0;
        }
    }
    return 1;
}

int valid_id(const char *ident) {
    if (ident == NULL || ident[0] == '\0') {
        return 0;
    }
    size_t n = strlen(ident);
    if (n > MAX_ID) {
        return 0;
    }
    for (size_t i = 0; i < n; i++) {
        char c = ident[i];
        int ok = isalnum((unsigned char)c) || c == '-' || c == '_';
        if (!ok) {
            return 0;
        }
    }
    return 1;
}

int tokenize_line(const char *line, char *scratch, char **toks, int max_toks) {
    strcpy(scratch, line);
    int n = 0;
    char *p = scratch;
    while (p[0] != '\0') {
        while (p[0] != '\0' && isspace((unsigned char)p[0])) {
            p++;
        }
        if (p[0] == '\0') {
            break;
        }
        if (n < max_toks) {
            toks[n] = p;
            n += 1;
        }
        while (p[0] != '\0' && !isspace((unsigned char)p[0])) {
            p++;
        }
        if (p[0] != '\0') {
            p[0] = '\0';
            p++;
        }
    }
    return n;
}

void engine_init(Engine *eng) {
    memset(eng, 0, sizeof(Engine));
}

void engine_free(Engine *eng) {
    for (size_t i = 0; i < eng->goal_count; i++) {
        free(eng->goal_cats[i]);
    }
    free(eng->goal_cats);
    free(eng->goal_vals);
    free(eng->entries);
    free(eng->ledger);
    eng->entries = NULL;
    eng->goal_cats = NULL;
    eng->goal_vals = NULL;
    eng->ledger = NULL;
    eng->count = 0;
    eng->goal_count = 0;
    eng->ledger_len = 0;
}

static int find_entry(const Engine *eng, const char *id) {
    for (size_t i = 0; i < eng->count; i++) {
        if (strcmp(eng->entries[i].id, id) == 0) {
            return (int)i;
        }
    }
    return -1;
}

static int find_goal(const Engine *eng, const char *cat) {
    for (size_t i = 0; i < eng->goal_count; i++) {
        if (strcmp(eng->goal_cats[i], cat) == 0) {
            return (int)i;
        }
    }
    return -1;
}

static int add_entry(Engine *eng, const Entry *e) {
    if (eng->count == eng->capacity) {
        size_t cap = eng->capacity == 0 ? 8 : eng->capacity * 2;
        Entry *grown = (Entry *)realloc(eng->entries, sizeof(Entry) * cap);
        if (grown == NULL) {
            return 0;
        }
        eng->entries = grown;
        eng->capacity = cap;
    }
    eng->entries[eng->count] = *e;
    eng->count += 1;
    return 1;
}

static int push_action(Engine *eng, int op, const Entry *snap) {
    if (eng->ledger_len == eng->ledger_cap) {
        size_t cap = eng->ledger_cap == 0 ? 8 : eng->ledger_cap * 2;
        LedgerAction *grown = (LedgerAction *)realloc(eng->ledger, sizeof(LedgerAction) * cap);
        if (grown == NULL) {
            return 0;
        }
        eng->ledger = grown;
        eng->ledger_cap = cap;
    }
    eng->ledger[eng->ledger_len].op = op;
    eng->ledger[eng->ledger_len].snap = *snap;
    eng->ledger_len += 1;
    return 1;
}

static void snapshot(Entry *dst, const char *id, const char *kind, const char *cat, long long cents) {
    snprintf(dst->id, MAX_ID + 1, "%s", id);
    snprintf(dst->kind, sizeof(dst->kind), "%s", kind);
    snprintf(dst->cat, MAX_CAT + 1, "%s", cat);
    dst->cents = cents;
}

static void collect(const Engine *eng, Entry *out, size_t *out_len, const char *kind_filter) {
    size_t k = 0;
    for (size_t i = 0; i < eng->count; i++) {
        if (kind_filter != NULL && strcmp(eng->entries[i].kind, kind_filter) != 0) {
            continue;
        }
        out[k] = eng->entries[i];
        k += 1;
    }
    *out_len = k;
}

static double sum_kind(const Engine *eng, const char *kind) {
    double total = 0.0;
    for (size_t i = 0; i < eng->count; i++) {
        if (strcmp(eng->entries[i].kind, kind) == 0) {
            total += (double)eng->entries[i].cents;
        }
    }
    return total;
}

static long long goal_of(const Engine *eng, const char *cat) {
    int idx = find_goal(eng, cat);
    return idx < 0 ? 0 : eng->goal_vals[idx];
}

static void cmd_income(Engine *eng, char **toks, char *buf, size_t len) {
    const char *id = toks[1];
    long long cents = 0;
    if (!valid_id(id)) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    if (!parse_cents(toks[2], &cents)) {
        snprintf(buf, len, "%s", ERR_SYNTAX);
        return;
    }
    if (cents < 0 || cents > MAX_CENTS) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    if (find_entry(eng, id) >= 0) {
        snprintf(buf, len, "%s", ERR_DUP);
        return;
    }
    Entry e;
    snapshot(&e, id, "IN", "-", cents);
    if (!add_entry(eng, &e) || !push_action(eng, OP_INCOME, &e)) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    snprintf(buf, len, "OK INCOME %s", id);
}

static void cmd_expense(Engine *eng, char **toks, char *buf, size_t len) {
    const char *id = toks[1];
    const char *cat = toks[2];
    long long cents = 0;
    if (!valid_id(id) || !valid_cat(cat)) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    if (!parse_cents(toks[3], &cents)) {
        snprintf(buf, len, "%s", ERR_SYNTAX);
        return;
    }
    if (cents <= 0 || cents > MAX_CENTS) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    if (find_entry(eng, id) >= 0) {
        snprintf(buf, len, "%s", ERR_DUP);
        return;
    }
    Entry e;
    snapshot(&e, id, "OUT", cat, cents);
    if (!add_entry(eng, &e) || !push_action(eng, OP_EXPENSE, &e)) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    snprintf(buf, len, "OK EXPENSE %s", id);
}

static void cmd_del(Engine *eng, char **toks, char *buf, size_t len) {
    const char *id = toks[1];
    int idx = find_entry(eng, id);
    if (idx < 0) {
        snprintf(buf, len, "%s", ERR_MISSING);
        return;
    }
    Entry snap = eng->entries[idx];
    push_action(eng, OP_DEL, &snap);
    for (size_t i = (size_t)idx; i + 1 < eng->count; i++) {
        eng->entries[i] = eng->entries[i + 1];
    }
    eng->count -= 1;
    snprintf(buf, len, "OK DEL %s", id);
}

static void cmd_setgoal(Engine *eng, char **toks, char *buf, size_t len) {
    const char *cat = toks[1];
    long long cents = 0;
    if (!valid_cat(cat)) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    if (!parse_cents(toks[2], &cents)) {
        snprintf(buf, len, "%s", ERR_SYNTAX);
        return;
    }
    if (cents <= 0 || cents > MAX_CENTS) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    int idx = find_goal(eng, cat);
    Entry snap;
    if (idx >= 0) {
        snapshot(&snap, cat, "GOAL", "1", eng->goal_vals[idx]);
    } else {
        snapshot(&snap, cat, "GOAL", "0", -1);
    }
    if (idx < 0) {
        char *name = (char *)malloc(MAX_CAT + 1);
        if (name == NULL) {
            snprintf(buf, len, "%s", ERR_DOMAIN);
            return;
        }
        if (eng->goal_count == eng->goal_cap) {
            size_t cap = eng->goal_cap == 0 ? 8 : eng->goal_cap * 2;
            char **grow_cat = (char **)realloc(eng->goal_cats, sizeof(char *) * cap);
            long long *grow_val = (long long *)realloc(eng->goal_vals, sizeof(long long) * cap);
            if (grow_cat == NULL || grow_val == NULL) {
                free(name);
                snprintf(buf, len, "%s", ERR_DOMAIN);
                return;
            }
            eng->goal_cats = grow_cat;
            eng->goal_vals = grow_val;
            eng->goal_cap = cap;
        }
        snprintf(name, MAX_CAT + 1, "%s", cat);
        eng->goal_cats[eng->goal_count] = name;
        eng->goal_vals[eng->goal_count] = cents;
        eng->goal_count += 1;
    } else {
        eng->goal_vals[idx] = cents;
    }
    push_action(eng, OP_GOAL, &snap);
    snprintf(buf, len, "OK GOAL %s %lld", cat, cents);
}

static void cmd_list(Engine *eng, char **toks, int ntoks, char *buf, size_t len) {
    size_t cap = eng->count > 0 ? eng->count : 1;
    Entry *pool = (Entry *)malloc(sizeof(Entry) * cap);
    if (pool == NULL) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    size_t used = 0;
    if (ntoks == 2) {
        if (!valid_cat(toks[1])) {
            free(pool);
            snprintf(buf, len, "%s", ERR_DOMAIN);
            return;
        }
        for (size_t i = 0; i < eng->count; i++) {
            if (strcmp(eng->entries[i].kind, "OUT") == 0 && strcmp(eng->entries[i].cat, toks[1]) == 0) {
                pool[used] = eng->entries[i];
                used += 1;
            }
        }
    } else {
        collect(eng, pool, &used, NULL);
    }
    qsort(pool, used, sizeof(Entry), cmp_value_desc);
    long long total = 0;
    for (size_t i = 0; i < used; i++) {
        total += pool[i].cents;
    }
    size_t pos = 0;
    if (len > 0) {
        pos += (size_t)snprintf(buf + pos, len - pos, "LIST %d %lld", (int)used, total);
    }
    for (size_t i = 0; i < used && pos < len; i++) {
        pos += (size_t)snprintf(buf + pos, len - pos, "\n%s %s %s %lld", pool[i].id, pool[i].kind, pool[i].cat,
                                pool[i].cents);
    }
    free(pool);
}

static void cmd_report(Engine *eng, char *buf, size_t len) {
    size_t cap = eng->count > 0 ? eng->count : 1;
    CategoryTotal *totals = (CategoryTotal *)malloc(sizeof(CategoryTotal) * cap);
    CategoryTotal *ordered = (CategoryTotal *)malloc(sizeof(CategoryTotal) * cap);
    if (totals == NULL || ordered == NULL) {
        free(totals);
        free(ordered);
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    size_t ncat = 0;
    aggregate_categories(eng->entries, eng->count, totals, &ncat);
    int shown = top_categories(totals, ncat, ncat, ordered);
    size_t pos = 0;
    for (int i = 0; i < shown; i++) {
        char ratio[32];
        const char *status;
        long long goal = goal_of(eng, ordered[i].cat);
        if (goal > 0) {
            pct_text(ratio, sizeof(ratio), ordered[i].spent, goal);
            if (ordered[i].spent > goal) {
                status = "OVER";
            } else if (ordered[i].spent == goal) {
                status = "MET";
            } else {
                status = "UNDER";
            }
        } else {
            snprintf(ratio, sizeof(ratio), "-");
            status = "NONE";
        }
        if (pos >= len) {
            break;
        }
        pos += (size_t)snprintf(buf + pos, len - pos, "%sR %s %lld %lld %s %s", i == 0 ? "" : "\n",
                                ordered[i].cat, ordered[i].spent, goal, ratio, status);
    }
    long long inc = (long long)sum_kind(eng, "IN");
    long long spent = (long long)sum_kind(eng, "OUT");
    long long bal = inc - spent;
    char rate[32];
    pct_text(rate, sizeof(rate), bal, inc);
    if (pos < len) {
        snprintf(buf + pos, len - pos, "%sBAL %lld %lld %lld %s", shown > 0 ? "\n" : "", inc, spent, bal, rate);
    }
    free(totals);
    free(ordered);
}

static void cmd_optimize(Engine *eng, char **toks, char *buf, size_t len) {
    long long target = 0;
    if (!parse_cents(toks[1], &target)) {
        snprintf(buf, len, "%s", ERR_SYNTAX);
        return;
    }
    if (target <= 0) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    CutPlan plan = greedy_cut(eng->entries, eng->count, target);
    long long total = (long long)sum_kind(eng, "OUT");
    if (!plan.possible) {
        snprintf(buf, len, "OPT IMPOSSIBLE %lld", plan.acc);
        free(plan.chosen);
        return;
    }
    size_t pos = 0;
    pos += (size_t)snprintf(buf + pos, len - pos, "OPT %d %lld %lld", (int)plan.chosen_len, plan.acc,
                            total - plan.acc);
    for (size_t i = 0; i < plan.chosen_len; i++) {
        if (pos >= len) {
            break;
        }
        pos += (size_t)snprintf(buf + pos, len - pos, "\n%s %s %lld", plan.chosen[i].id, plan.chosen[i].cat,
                                plan.chosen[i].cents);
    }
    free(plan.chosen);
}

static void cmd_suggest(Engine *eng, char **toks, char *buf, size_t len) {
    long long n = 0;
    if (!parse_cents(toks[1], &n)) {
        snprintf(buf, len, "%s", ERR_SYNTAX);
        return;
    }
    if (n <= 0) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    size_t cap = eng->count > 0 ? eng->count : 1;
    CategoryTotal *totals = (CategoryTotal *)malloc(sizeof(CategoryTotal) * cap);
    if (totals == NULL) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    size_t ncat = 0;
    aggregate_categories(eng->entries, eng->count, totals, &ncat);
    long long total = 0;
    for (size_t i = 0; i < ncat; i++) {
        total += totals[i].spent;
    }
    size_t limit = (size_t)n;
    int shown = top_categories(totals, ncat, limit, totals);
    size_t pos = (size_t)snprintf(buf, len, "SUG %d", shown);
    for (int i = 0; i < shown; i++) {
        char share[32];
        pct_text(share, sizeof(share), totals[i].spent, total);
        if (pos >= len) {
            break;
        }
        pos += (size_t)snprintf(buf + pos, len - pos, "\n%s %lld %s", totals[i].cat, totals[i].spent, share);
    }
    free(totals);
}

static void cmd_undo(Engine *eng, char *buf, size_t len) {
    if (eng->ledger_len == 0) {
        snprintf(buf, len, "%s", ERR_UNDO);
        return;
    }
    LedgerAction act = eng->ledger[eng->ledger_len - 1];
    eng->ledger_len -= 1;
    if (act.op == OP_INCOME || act.op == OP_EXPENSE) {
        int idx = find_entry(eng, act.snap.id);
        if (idx >= 0) {
            for (size_t i = (size_t)idx; i + 1 < eng->count; i++) {
                eng->entries[i] = eng->entries[i + 1];
            }
            eng->count -= 1;
        }
    } else if (act.op == OP_DEL) {
        add_entry(eng, &act.snap);
    } else if (act.op == OP_GOAL) {
        int idx = find_goal(eng, act.snap.id);
        if (act.snap.cents < 0) {
            if (idx >= 0) {
                free(eng->goal_cats[idx]);
                for (size_t i = (size_t)idx; i + 1 < eng->goal_count; i++) {
                    eng->goal_cats[i] = eng->goal_cats[i + 1];
                    eng->goal_vals[i] = eng->goal_vals[i + 1];
                }
                eng->goal_count -= 1;
            }
        } else if (idx >= 0) {
            eng->goal_vals[idx] = act.snap.cents;
        }
    }
    const char *name = act.op == OP_INCOME ? "INCOME" : act.op == OP_EXPENSE ? "EXPENSE" : act.op == OP_DEL ? "DEL" : "GOAL";
    snprintf(buf, len, "OK UNDO %s", name);
}

static void cmd_stats(Engine *eng, char *buf, size_t len) {
    long long mn = 0;
    long long mx = 0;
    double avg = 0.0;
    balance_stats(eng->entries, eng->count, &mn, &mx, &avg);
    int inc = 0;
    int exp = 0;
    for (size_t i = 0; i < eng->count; i++) {
        if (strcmp(eng->entries[i].kind, "IN") == 0) {
            inc += 1;
        } else {
            exp += 1;
        }
    }
    size_t cap = eng->count > 0 ? eng->count : 1;
    CategoryTotal *totals = (CategoryTotal *)malloc(sizeof(CategoryTotal) * cap);
    size_t ncat = 0;
    int cats = 0;
    if (totals != NULL) {
        cats = aggregate_categories(eng->entries, eng->count, totals, &ncat);
        free(totals);
    }
    char avg_text[32];
    fmt2(avg_text, sizeof(avg_text), avg);
    snprintf(buf, len, "STATS inc=%d exp=%d cats=%d goals=%d ledger=%d max=%lld min=%lld avg=%s", inc, exp, cats,
             (int)eng->goal_count, (int)eng->ledger_len, mx, mn, avg_text);
}

void engine_run(Engine *eng, const char *line, char *buf, size_t len) {
    char *scratch = (char *)malloc(strlen(line) + 2);
    if (scratch == NULL) {
        snprintf(buf, len, "%s", ERR_DOMAIN);
        return;
    }
    char *toks[8];
    int ntoks = tokenize_line(line, scratch, toks, 8);
    eng->calls += 1;
    int need = 0;
    int known = -1;
    if (ntoks == 0) {
        buf[0] = '\0';
        free(scratch);
        return;
    }
    for (int i = 0; i < 10; i++) {
        if (strcmp(toks[0], COMMANDS[i]) == 0) {
            known = i;
            break;
        }
    }
    if (known < 0) {
        snprintf(buf, len, "%s", ERR_SYNTAX);
        free(scratch);
        return;
    }
    if (known == 0 || known == 3) {
        need = 3;
    } else if (known == 1) {
        need = 4;
    } else if (known == 2 || known == 6 || known == 7) {
        need = 2;
    }
    if (need > 0 && ntoks != need) {
        snprintf(buf, len, "%s", ERR_ARGS);
        free(scratch);
        return;
    }
    if (need == 0 && ntoks > 2) {
        snprintf(buf, len, "%s", ERR_ARGS);
        free(scratch);
        return;
    }
    switch (known) {
    case 0:
        cmd_income(eng, toks, buf, len);
        break;
    case 1:
        cmd_expense(eng, toks, buf, len);
        break;
    case 2:
        cmd_del(eng, toks, buf, len);
        break;
    case 3:
        cmd_setgoal(eng, toks, buf, len);
        break;
    case 4:
        cmd_list(eng, toks, ntoks, buf, len);
        break;
    case 5:
        cmd_report(eng, buf, len);
        break;
    case 6:
        cmd_optimize(eng, toks, buf, len);
        break;
    case 7:
        cmd_suggest(eng, toks, buf, len);
        break;
    case 8:
        cmd_undo(eng, buf, len);
        break;
    default:
        cmd_stats(eng, buf, len);
        break;
    }
    free(scratch);
}
