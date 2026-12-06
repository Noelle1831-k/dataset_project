#include "core.h"
#include "algo.h"

#include <ctype.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void ledger_init(LedgerEngine *eng) {
    eng->expenses = NULL;
    eng->exp_len = 0;
    eng->exp_cap = 0;
    eng->cats = NULL;
    eng->cat_len = 0;
    eng->cat_cap = 0;
    eng->undo_stack = NULL;
    eng->undo_len = 0;
    eng->undo_cap = 0;
    eng->next_id = 1;
    eng->total_cents = 0;
    eng->active_count = 0;
}

void ledger_free(LedgerEngine *eng) {
    free(eng->expenses);
    free(eng->cats);
    free(eng->undo_stack);
    ledger_init(eng);
}

static CategoryStat *get_or_create_cat(LedgerEngine *eng, const char *name) {
    for (size_t i = 0; i < eng->cat_len; i++) {
        if (strcmp(eng->cats[i].category, name) == 0) {
            return &eng->cats[i];
        }
    }
    if (eng->cat_len == eng->cat_cap) {
        size_t ncap = eng->cat_cap ? eng->cat_cap * 2 : 16;
        CategoryStat *narr = realloc(eng->cats, ncap * sizeof(CategoryStat));
        if (!narr) {
            exit(1);
        }
        eng->cats = narr;
        eng->cat_cap = ncap;
    }
    CategoryStat *c = &eng->cats[eng->cat_len];
    eng->cat_len += 1;
    snprintf(c->category, MAX_TOKEN_LEN, "%s", name);
    c->spent = 0;
    c->has_budget = false;
    c->budget = 0;
    return c;
}

static void push_undo(LedgerEngine *eng, bool is_add, int64_t eid) {
    if (eng->undo_len == eng->undo_cap) {
        size_t ncap = eng->undo_cap ? eng->undo_cap * 2 : 32;
        UndoAction *narr = realloc(eng->undo_stack, ncap * sizeof(UndoAction));
        if (!narr) {
            exit(1);
        }
        eng->undo_stack = narr;
        eng->undo_cap = ncap;
    }
    eng->undo_stack[eng->undo_len].is_add = is_add;
    eng->undo_stack[eng->undo_len].expense_id = eid;
    eng->undo_len += 1;
}

static void apply_delta(LedgerEngine *eng, const char *cat, int64_t delta, int64_t count_delta) {
    CategoryStat *c = get_or_create_cat(eng, cat);
    c->spent += delta;
    eng->total_cents += delta;
    eng->active_count += count_delta;
}

static int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) {
            p++;
        }
        if (!*p) {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = p;
        }
        count += 1;
        while (*p && !isspace((unsigned char)*p)) {
            p++;
        }
        if (*p) {
            *p = '\0';
            p++;
        }
    }
    return count;
}

bool ledger_process_line(LedgerEngine *eng, char *line) {
    char *tokens[8];
    int ntok = tokenize(line, tokens, 8);
    if (ntok == 0) {
        return false;
    }
    const char *cmd = tokens[0];

    if (strcmp(cmd, "QUIT") == 0) {
        if (ntok != 1) {
            puts("ERR BAD_ARG");
            return false;
        }
        return true;
    }

    if (strcmp(cmd, "BUDGET") == 0) {
        int64_t cents = 0;
        if (ntok != 3 || !parse_pos_int64(tokens[2], &cents)) {
            puts("ERR BAD_ARG");
            return false;
        }
        CategoryStat *c = get_or_create_cat(eng, tokens[1]);
        c->has_budget = true;
        c->budget = cents;
        printf("OK BUDGET %s %" PRId64 "\n", c->category, cents);
        return false;
    }

    if (strcmp(cmd, "ADD") == 0) {
        int64_t cents = 0;
        if (ntok != 4 || !parse_pos_int64(tokens[2], &cents)) {
            puts("ERR BAD_ARG");
            return false;
        }
        if (eng->exp_len == eng->exp_cap) {
            size_t ncap = eng->exp_cap ? eng->exp_cap * 2 : 32;
            Expense *narr = realloc(eng->expenses, ncap * sizeof(Expense));
            if (!narr) {
                exit(1);
            }
            eng->expenses = narr;
            eng->exp_cap = ncap;
        }
        int64_t eid = eng->next_id;
        eng->next_id += 1;
        Expense *e = &eng->expenses[eng->exp_len];
        eng->exp_len += 1;
        e->id = eid;
        snprintf(e->category, MAX_TOKEN_LEN, "%s", tokens[1]);
        e->cents = cents;
        snprintf(e->label, MAX_TOKEN_LEN, "%s", tokens[3]);
        e->active = true;

        apply_delta(eng, tokens[1], cents, 1);
        push_undo(eng, true, eid);
        printf("OK ADD %" PRId64 "\n", eid);
        CategoryStat *c = get_or_create_cat(eng, tokens[1]);
        if (c->has_budget && c->spent > c->budget) {
            printf("ALERT OVER_BUDGET %s %" PRId64 "/%" PRId64 "\n", c->category, c->spent, c->budget);
        }
        return false;
    }

    if (strcmp(cmd, "DEL") == 0) {
        int64_t eid = 0;
        if (ntok != 2 || !parse_pos_int64(tokens[1], &eid)) {
            puts("ERR BAD_ARG");
            return false;
        }
        if ((size_t)eid > eng->exp_len || !eng->expenses[eid - 1].active) {
            puts("ERR NOT_FOUND");
            return false;
        }
        Expense *e = &eng->expenses[eid - 1];
        e->active = false;
        apply_delta(eng, e->category, -e->cents, -1);
        push_undo(eng, false, eid);
        printf("OK DEL %" PRId64 "\n", eid);
        return false;
    }

    if (strcmp(cmd, "UNDO") == 0) {
        if (ntok != 1) {
            puts("ERR BAD_ARG");
            return false;
        }
        if (eng->undo_len == 0) {
            puts("ERR EMPTY_UNDO");
            return false;
        }
        eng->undo_len -= 1;
        UndoAction act = eng->undo_stack[eng->undo_len];
        Expense *e = &eng->expenses[act.expense_id - 1];
        if (act.is_add) {
            e->active = false;
            apply_delta(eng, e->category, -e->cents, -1);
            printf("OK UNDO ADD %" PRId64 "\n", e->id);
        } else {
            e->active = true;
            apply_delta(eng, e->category, e->cents, 1);
            printf("OK UNDO DEL %" PRId64 "\n", e->id);
        }
        return false;
    }

    if (strcmp(cmd, "RANGE") == 0) {
        int64_t lo = 0;
        int64_t hi = 0;
        if (ntok != 3 || !parse_pos_int64(tokens[1], &lo) || !parse_pos_int64(tokens[2], &hi) || lo > hi) {
            puts("ERR BAD_ARG");
            return false;
        }
        RangeResult r = compute_range_stats(eng->expenses, eng->exp_len, lo, hi);
        printf("RANGE %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 "\n", r.count, r.total, r.lo_seen, r.hi_seen);
        return false;
    }

    if (strcmp(cmd, "STATS") == 0) {
        if (ntok != 1) {
            puts("ERR BAD_ARG");
            return false;
        }
        StatsResult s = compute_summary_stats(eng->expenses, eng->exp_len);
        if (!s.valid) {
            puts("EMPTY");
            return false;
        }
        printf("STATS %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64 "\n",
               s.count, s.total, s.mean, s.median, s.outliers);
        return false;
    }

    if (strcmp(cmd, "SUMMARY") == 0) {
        if (ntok != 1) {
            puts("ERR BAD_ARG");
            return false;
        }
        printf("TOTAL %" PRId64 " COUNT %" PRId64 "\n", eng->total_cents, eng->active_count);
        if (eng->cat_len > 0) {
            CategoryStat **ptrs = malloc(eng->cat_len * sizeof(CategoryStat *));
            size_t cnt = 0;
            for (size_t i = 0; i < eng->cat_len; i++) {
                if (eng->cats[i].spent > 0) {
                    ptrs[cnt] = &eng->cats[i];
                    cnt += 1;
                }
            }
            qsort(ptrs, cnt, sizeof(CategoryStat *), cmp_cat_name);
            for (size_t i = 0; i < cnt; i++) {
                if (ptrs[i]->has_budget) {
                    printf("CAT %s %" PRId64 " %" PRId64 "\n", ptrs[i]->category, ptrs[i]->spent, ptrs[i]->budget);
                } else {
                    printf("CAT %s %" PRId64 " NONE\n", ptrs[i]->category, ptrs[i]->spent);
                }
            }
            free(ptrs);
        }
        return false;
    }

    if (strcmp(cmd, "TOP") == 0) {
        int64_t k = 0;
        if (ntok != 2 || !parse_pos_int64(tokens[1], &k)) {
            puts("ERR BAD_ARG");
            return false;
        }
        CategoryStat **ptrs = eng->cat_len ? malloc(eng->cat_len * sizeof(CategoryStat *)) : NULL;
        size_t cnt = 0;
        for (size_t i = 0; i < eng->cat_len; i++) {
            if (eng->cats[i].spent > 0) {
                ptrs[cnt] = &eng->cats[i];
                cnt += 1;
            }
        }
        if (cnt == 0) {
            puts("EMPTY");
            free(ptrs);
            return false;
        }
        qsort(ptrs, cnt, sizeof(CategoryStat *), cmp_cat_top);
        size_t lim = ((size_t)k < cnt) ? (size_t)k : cnt;
        for (size_t i = 0; i < lim; i++) {
            printf("TOP %zu %s %" PRId64 "\n", i + 1, ptrs[i]->category, ptrs[i]->spent);
        }
        free(ptrs);
        return false;
    }

    if (strcmp(cmd, "LIST") == 0) {
        if (ntok != 2) {
            puts("ERR BAD_ARG");
            return false;
        }
        bool found = false;
        for (size_t i = 0; i < eng->exp_len; i++) {
            Expense *e = &eng->expenses[i];
            if (e->active && strcmp(e->category, tokens[1]) == 0) {
                printf("ITEM %" PRId64 " %" PRId64 " %s\n", e->id, e->cents, e->label);
                found = true;
            }
        }
        if (!found) {
            puts("EMPTY");
        }
        return false;
    }

    puts("ERR INVALID_CMD");
    return false;
}
