#include "app.h"

static void append_text(char *out, size_t cap, size_t *used, const char *text) {
    size_t len = strlen(text);
    if (*used >= cap) {
        return;
    }
    if (*used + len >= cap) {
        len = cap - *used - 1;
    }
    memcpy(out + *used, text, len);
    *used += len;
    out[*used] = '\0';
}

CatTotal *aggregate_expenses(State *state, int *count) {
    CatTotal *items = NULL;
    int used = 0;
    int i = 0;
    int j = 0;
    items = (CatTotal *)malloc((size_t)(state->entry_count + 1) * sizeof(CatTotal));
    if (items == NULL) {
        *count = 0;
        return NULL;
    }
    for (i = 0; i < state->entry_count; i += 1) {
        Entry *entry = &state->entries[i];
        if (strcmp(entry->kind, "OUT") != 0) {
            continue;
        }
        for (j = 0; j < used; j += 1) {
            if (strcmp(items[j].cat, entry->cat) == 0) {
                items[j].total += entry->cents;
                break;
            }
        }
        if (j == used) {
            snprintf(items[used].cat, sizeof(items[used].cat), "%.16s", entry->cat);
            items[used].total = entry->cents;
            used += 1;
        }
    }
    *count = used;
    return items;
}

long long category_sum(CatTotal *items, int n) {
    long long total = 0;
    int i = 0;
    for (i = 0; i < n; i += 1) {
        total += items[i].total;
    }
    return total;
}

void format_pct(long long part, long long whole, char *out, size_t cap) {
    long long scale = 0;
    long long mag = 0;
    __int128 num = 0;
    __int128 twice = 0;
    __int128 q = 0;
    long long units = 0;
    long long frac = 0;
    if (whole == 0) {
        snprintf(out, cap, "0.00");
        return;
    }
    scale = whole < 0 ? -whole : whole;
    mag = part < 0 ? -part : part;
    num = (__int128)mag * 10000;
    twice = (__int128)scale * 2;
    q = (2 * num + scale) / twice;
    units = (long long)(q / 100);
    frac = (long long)(q % 100);
    snprintf(out, cap, "%lld.%02lld", units, frac);
}

void format_avg(double value, char *out, size_t cap) {
    if (value < 1e-9 && value > -1e-9) {
        value = 0.0;
    }
    snprintf(out, cap, "%.2f", value);
}

void report(State *state, char *out, size_t cap) {
    CatTotal *items = NULL;
    int count = 0;
    int i = 0;
    long long inc = 0;
    long long spent = 0;
    long long bal = 0;
    size_t used = 0;
    char ratio[32];
    char line[256];
    char bal_pct[32];
    items = aggregate_expenses(state, &count);
    sort_categories(items, count);
    for (i = 0; i < count; i += 1) {
        long long *goal = goal_find(state, items[i].cat);
        long long goal_value = goal == NULL ? 0 : *goal;
        const char *status = "NONE";
        if (goal_value > 0) {
            if (items[i].total > goal_value) {
                status = "OVER";
            } else if (items[i].total == goal_value) {
                status = "MET";
            } else {
                status = "UNDER";
            }
            format_pct(items[i].total, goal_value, ratio, sizeof(ratio));
        } else {
            snprintf(ratio, sizeof(ratio), "-");
        }
        snprintf(line, sizeof(line), "R %s %lld %lld %s %s", items[i].cat,
                 items[i].total, goal_value, ratio, status);
        append_text(out, cap, &used, line);
        if (i + 1 < count) {
            append_text(out, cap, &used, "\n");
        }
    }
    inc = income_total(state);
    spent = expense_total(state);
    bal = inc - spent;
    format_pct(bal, inc, bal_pct, sizeof(bal_pct));
    if (count > 0) {
        append_text(out, cap, &used, "\n");
    }
    snprintf(line, sizeof(line), "BAL %lld %lld %lld %s", inc, spent, bal, bal_pct);
    append_text(out, cap, &used, line);
    free(items);
}

void suggest(State *state, char **toks, char *out, size_t cap) {
    CatTotal *items = NULL;
    int count = 0;
    int i = 0;
    int k = 0;
    long long n = 0;
    long long total = 0;
    size_t used = 0;
    char pct_text[32];
    char line[256];
    if (!to_cents(toks[1], &n)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (n <= 0) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    items = aggregate_expenses(state, &count);
    sort_categories(items, count);
    total = category_sum(items, count);
    k = (int)(n < count ? n : count);
    snprintf(line, sizeof(line), "SUG %d", k);
    append_text(out, cap, &used, line);
    for (i = 0; i < k; i += 1) {
        format_pct(items[i].total, total, pct_text, sizeof(pct_text));
        snprintf(line, sizeof(line), "\n%s %lld %s", items[i].cat,
                 items[i].total, pct_text);
        append_text(out, cap, &used, line);
    }
    free(items);
}

void stats(State *state, char *out, size_t cap) {
    long long total = 0;
    long long minimum = 0;
    long long maximum = 0;
    int inc_count = 0;
    int exp_count = 0;
    int cats = 0;
    int i = 0;
    int j = 0;
    double avg = 0.0;
    char avg_text[64];
    if (state->entry_count > 0) {
        minimum = state->entries[0].cents;
        maximum = state->entries[0].cents;
    }
    for (i = 0; i < state->entry_count; i += 1) {
        long long val = state->entries[i].cents;
        if (val < minimum) {
            minimum = val;
        }
        if (val > maximum) {
            maximum = val;
        }
        total += val;
    }
    for (i = 0; i < state->entry_count; i += 1) {
        Entry *entry = &state->entries[i];
        if (strcmp(entry->kind, "IN") == 0) {
            inc_count += 1;
            continue;
        }
        exp_count += 1;
        for (j = 0; j < i; j += 1) {
            Entry *prev = &state->entries[j];
            if (strcmp(prev->kind, "OUT") == 0 &&
                strcmp(prev->cat, entry->cat) == 0) {
                break;
            }
        }
        if (j == i) {
            cats += 1;
        }
    }
    if (state->entry_count > 0) {
        avg = (double)total / (double)state->entry_count;
    }
    format_avg(avg, avg_text, sizeof(avg_text));
    snprintf(out, cap,
             "STATS inc=%d exp=%d cats=%d goals=%d ledger=%d max=%lld min=%lld avg=%s",
             inc_count, exp_count, cats, state->goal_count,
             state->ledger_count, maximum, minimum, avg_text);
}
