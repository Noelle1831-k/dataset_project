#include "app.h"

static void error_text(char *out, size_t cap, const char *code) {
    snprintf(out, cap, "ERR %s", code);
}

void cmd_add(State *state, History *history, char args[][TOKEN_LEN], int argc,
             char *out, size_t cap) {
    if (argc != 5) {
        error_text(out, cap, "SYNTAX");
        return;
    }
    long long id = 0;
    long long amount = 0;
    long long day = 0;
    if (!parse_ll(args[0], 1, MAX_ID, &id) ||
        !parse_ll(args[3], 0, MAX_AMOUNT, &amount) ||
        !parse_ll(args[4], 1, MAX_DAY, &day)) {
        error_text(out, cap, "ARG");
        return;
    }
    if (!valid_kind(args[1]) || !valid_category(args[2])) {
        error_text(out, cap, "ARG");
        return;
    }
    if (find_txn(state, id) != NULL) {
        error_text(out, cap, "ID_EXISTS");
        return;
    }
    if (state->txn_count >= MAX_TXNS) {
        error_text(out, cap, "CAPACITY");
        return;
    }
    history_record(history, state);
    Txn *row = &state->txns[state->txn_count];
    row->id = id;
    strcpy(row->kind, args[1]);
    strcpy(row->cat, args[2]);
    row->amount = amount;
    row->day = (int)day;
    state->txn_count++;
    snprintf(out, cap, "OK ADD %lld", id);
}

void cmd_update(State *state, History *history, char args[][TOKEN_LEN], int argc,
                char *out, size_t cap) {
    if (argc != 3) {
        error_text(out, cap, "SYNTAX");
        return;
    }
    long long id = 0;
    long long amount = 0;
    long long day = 0;
    if (!parse_ll(args[0], 1, MAX_ID, &id) ||
        !parse_ll(args[1], 0, MAX_AMOUNT, &amount) ||
        !parse_ll(args[2], 1, MAX_DAY, &day)) {
        error_text(out, cap, "ARG");
        return;
    }
    Txn *row = find_txn(state, id);
    if (row == NULL) {
        error_text(out, cap, "ID_NOT_FOUND");
        return;
    }
    history_record(history, state);
    row->amount = amount;
    row->day = (int)day;
    snprintf(out, cap, "OK UPDATE %lld", id);
}

void cmd_delete(State *state, History *history, char args[][TOKEN_LEN], int argc,
                char *out, size_t cap) {
    if (argc != 1) {
        error_text(out, cap, "SYNTAX");
        return;
    }
    long long id = 0;
    if (!parse_ll(args[0], 1, MAX_ID, &id)) {
        error_text(out, cap, "ARG");
        return;
    }
    int index = 0;
    int found = -1;
    while (index < state->txn_count) {
        if (state->txns[index].id == id) {
            found = index;
            break;
        }
        index++;
    }
    if (found < 0) {
        error_text(out, cap, "ID_NOT_FOUND");
        return;
    }
    history_record(history, state);
    while (found + 1 < state->txn_count) {
        state->txns[found] = state->txns[found + 1];
        found++;
    }
    state->txn_count--;
    snprintf(out, cap, "OK DEL %lld", id);
}

void cmd_budget(State *state, History *history, char args[][TOKEN_LEN], int argc,
                char *out, size_t cap) {
    if (argc != 2) {
        error_text(out, cap, "SYNTAX");
        return;
    }
    if (!valid_category(args[0])) {
        error_text(out, cap, "ARG");
        return;
    }
    long long limit = 0;
    if (!parse_ll(args[1], 0, MAX_AMOUNT, &limit)) {
        error_text(out, cap, "ARG");
        return;
    }
    Budget *current = find_budget(state, args[0]);
    if (current == NULL && state->budget_count >= MAX_BUDGETS) {
        error_text(out, cap, "CAPACITY");
        return;
    }
    history_record(history, state);
    if (current == NULL) {
        current = &state->budgets[state->budget_count];
        strcpy(current->cat, args[0]);
        current->limit = limit;
        state->budget_count++;
    } else {
        current->limit = limit;
    }
    snprintf(out, cap, "OK BUDGET %s %lld", args[0], limit);
}
