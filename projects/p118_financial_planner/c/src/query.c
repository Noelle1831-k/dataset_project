#include "app.h"

static int comes_after(const Txn *left, const Txn *right) {
    if (left->day != right->day) {
        return left->day > right->day;
    }
    if (left->amount != right->amount) {
        return left->amount < right->amount;
    }
    return left->id > right->id;
}

void cmd_query(const State *state, char args[][TOKEN_LEN], int argc,
               char *out, size_t cap) {
    if (argc != 6) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (strcmp(args[0], "IN") != 0 && strcmp(args[0], "EX") != 0 &&
        strcmp(args[0], "ALL") != 0) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (strcmp(args[1], "ALL") != 0 && !valid_category(args[1])) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    long long low = 0;
    long long high = 0;
    long long first_day = 0;
    long long last_day = 0;
    if (!parse_ll(args[2], 0, MAX_AMOUNT, &low) ||
        !parse_ll(args[3], 0, MAX_AMOUNT, &high) ||
        !parse_ll(args[4], 1, MAX_DAY, &first_day) ||
        !parse_ll(args[5], 1, MAX_DAY, &last_day)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (low > high || first_day > last_day) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    const Txn *rows[MAX_TXNS];
    int count = 0;
    int index = 0;
    while (index < state->txn_count) {
        const Txn *row = &state->txns[index];
        index++;
        if (strcmp(args[0], "ALL") != 0 && strcmp(row->kind, args[0]) != 0) {
            continue;
        }
        if (strcmp(args[1], "ALL") != 0 && strcmp(row->cat, args[1]) != 0) {
            continue;
        }
        if (row->amount < low || row->amount > high) {
            continue;
        }
        if (row->day < first_day || row->day > last_day) {
            continue;
        }
        rows[count] = row;
        count++;
    }
    int outer = 1;
    while (outer < count) {
        const Txn *key = rows[outer];
        int inner = outer - 1;
        while (inner >= 0 && comes_after(rows[inner], key)) {
            rows[inner + 1] = rows[inner];
            inner--;
        }
        rows[inner + 1] = key;
        outer++;
    }
    long long total = 0;
    size_t used = 0;
    used += (size_t)snprintf(out + used, cap - used, "RESULT %d", count);
    int row_index = 0;
    while (row_index < count) {
        const Txn *row = rows[row_index];
        if (strcmp(row->kind, "IN") == 0) {
            total += row->amount;
        } else {
            total -= row->amount;
        }
        used += (size_t)snprintf(out + used, cap - used,
                                 "\nTXN %lld %s %s %lld %d", row->id, row->kind,
                                 row->cat, row->amount, row->day);
        row_index++;
    }
    snprintf(out + used, cap - used, "\nTOTAL %lld", total);
}
