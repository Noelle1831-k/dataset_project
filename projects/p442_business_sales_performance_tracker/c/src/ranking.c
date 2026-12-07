#include "app.h"

static char output[OUT_SIZE];

int aggregate(const Ledger *ledger, int month, RepAgg *out, int cap) {
    int count = 0;
    for (int i = 0; i < ledger->sale_count; ++i) {
        const Sale *rec = &ledger->sales[i];
        if (month != 0 && rec->month != month) {
            continue;
        }
        int pos = 0;
        while (pos < count && strcmp(out[pos].rep, rec->rep) != 0) {
            pos += 1;
        }
        if (pos == count) {
            if (count >= cap) {
                continue;
            }
            snprintf(out[pos].rep, IDENT_MAX + 1, "%s", rec->rep);
            out[pos].amount = 0;
            out[pos].units = 0;
            count += 1;
        }
        out[pos].amount += rec->amount;
        out[pos].units += rec->units;
    }
    return count;
}

static int agg_cmp(const void *left, const void *right) {
    const RepAgg *a = (const RepAgg *)left;
    const RepAgg *b = (const RepAgg *)right;
    if (a->amount != b->amount) {
        return a->amount > b->amount ? -1 : 1;
    }
    if (a->units != b->units) {
        return a->units > b->units ? -1 : 1;
    }
    return strcmp(a->rep, b->rep);
}

long long ratio_bp(long long achieved, long long target, bool has_target) {
    if (!has_target || target <= 0) {
        return 0;
    }
    return (achieved * 10000LL) / target;
}

int rank_rows(const Ledger *ledger, const RepAgg *totals, int total_count,
              int limit, RankRow *rows, int cap) {
    RepAgg ordered[MAX_SALES];
    int n = total_count < MAX_SALES ? total_count : MAX_SALES;
    for (int i = 0; i < n; ++i) {
        ordered[i] = totals[i];
    }
    qsort(ordered, (size_t)n, sizeof(RepAgg), agg_cmp);
    int count = 0;
    int pos = 1;
    for (int i = 0; i < n; ++i) {
        if (count >= limit || count >= cap) {
            break;
        }
        long long target = 0;
        bool has_target = get_goal(ledger, ordered[i].rep, &target) != 0;
        rows[count].pos = pos;
        snprintf(rows[count].rep, IDENT_MAX + 1, "%s", ordered[i].rep);
        rows[count].amount = ordered[i].amount;
        rows[count].units = ordered[i].units;
        rows[count].bp = ratio_bp(ordered[i].amount, target, has_target);
        count += 1;
        pos += 1;
    }
    return count;
}

const char *run_rank(const Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    if (arity(count) != 2) {
        return "ERR SYNTAX";
    }
    int month = 0;
    const char *code = check_month(tokens[1], true, &month);
    if (code[0] != 'O') {
        return code;
    }
    long long limit_value = 0;
    code = check_amount(tokens[2], 100, &limit_value);
    if (code[0] != 'O') {
        return code;
    }
    int limit = (int)limit_value;
    if (limit < 1) {
        return "ERR RANGE";
    }
    RepAgg totals[MAX_SALES];
    int total_count = aggregate(ledger, month, totals, MAX_SALES);
    RankRow rows[100];
    int ranked = rank_rows(ledger, totals, total_count, limit, rows, 100);
    if (ranked == 0) {
        return "NONE";
    }
    int used = 0;
    for (int i = 0; i < ranked; ++i) {
        if (used > 0 && used < OUT_SIZE - 1) {
            output[used] = '\n';
            used += 1;
        }
        char line[128];
        snprintf(line, sizeof(line), "RANK %d %s %lld %lld %lld",
                 rows[i].pos, rows[i].rep, rows[i].amount, rows[i].units,
                 rows[i].bp);
        int wrote = snprintf(output + used, (size_t)(OUT_SIZE - used), "%s", line);
        if (wrote > 0) {
            used += wrote;
        }
    }
    return output;
}
