#include "app.h"

static char output[OUT_SIZE];

bool matches(const Sale *rec, const char *rep, int month, const char *region) {
    if (strcmp(rep, "ALL") != 0 && strcmp(rec->rep, rep) != 0) {
        return false;
    }
    if (month != 0 && rec->month != month) {
        return false;
    }
    if (strcmp(region, "ALL") != 0 && strcmp(rec->region, region) != 0) {
        return false;
    }
    return true;
}

static int sale_cmp(const void *left, const void *right) {
    const Sale *a = *(Sale * const *)left;
    const Sale *b = *(Sale * const *)right;
    if (a->amount != b->amount) {
        return a->amount > b->amount ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int select_rows(const Ledger *ledger, const char *rep, int month,
                const char *region, Sale **rows, int cap) {
    int count = 0;
    for (int i = 0; i < ledger->sale_count && count < cap; ++i) {
        Sale *rec = (Sale *)&ledger->sales[i];
        if (matches(rec, rep, month, region)) {
            rows[count] = rec;
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Sale *), sale_cmp);
    return count;
}

static void append_text(int *used, const char *text) {
    if (*used >= OUT_SIZE - 1) {
        return;
    }
    int wrote = snprintf(output + *used, (size_t)(OUT_SIZE - *used), "%s", text);
    if (wrote > 0) {
        *used += wrote;
        if (*used >= OUT_SIZE) {
            *used = OUT_SIZE - 1;
        }
    }
}

const char *run_query(const Ledger *ledger, char tokens[][TOKEN_MAX], int count) {
    if (arity(count) != 3) {
        return "ERR SYNTAX";
    }
    const char *rep = tokens[1];
    if (strcmp(rep, "ALL") != 0 && !is_ident(rep)) {
        return "ERR ARG";
    }
    int month = 0;
    const char *code = check_month(tokens[2], true, &month);
    if (code[0] != 'O') {
        return code;
    }
    const char *region = tokens[3];
    if (strcmp(region, "ALL") != 0 && !is_ident(region)) {
        return "ERR ARG";
    }
    Sale *rows[MAX_SALES];
    int total = select_rows(ledger, rep, month, region, rows, MAX_SALES);
    if (total == 0) {
        return "NONE";
    }
    int used = 0;
    for (int i = 0; i < total; ++i) {
        char line[128];
        snprintf(line, sizeof(line), "%sSALE %s %s %s %lld %d %d",
                 i > 0 ? "\n" : "", rows[i]->id, rows[i]->rep, rows[i]->region,
                 rows[i]->amount, rows[i]->units, rows[i]->month);
        append_text(&used, line);
    }
    return output;
}
