#include "app.h"

void do_query(const Tokens *tokens, const State *state, const History *history, Lines *out) {
    lines_reset(out);
    if (tokens->count < 2) {
        lines_push(out, "ERR SYNTAX");
        return;
    }
    char sub[MAX_TOKEN_LEN];
    upper_copy(sub, tokens->tokens[1], MAX_TOKEN_LEN);
    if (strcmp(sub, "CASH") == 0) {
        if (tokens->count != 2) {
            lines_push(out, "ERR SYNTAX");
            return;
        }
        if (!state->initialized) {
            lines_push(out, "ERR NO_INIT");
            return;
        }
        snprintf(out->lines[0], LINE_LEN, "CASH %lld", state->cash);
        out->count = 1;
        return;
    }
    if (strcmp(sub, "STATE") == 0) {
        if (tokens->count != 2) {
            lines_push(out, "ERR SYNTAX");
            return;
        }
        if (!state->initialized) {
            lines_push(out, "ERR NO_INIT");
            return;
        }
        snprintf(out->lines[0], LINE_LEN, "STATE %lld %lld %lld ACTIVE", state->cash, state->ticks, state->price_bp);
        out->count = 1;
        return;
    }
    if (strcmp(sub, "DEPT") == 0) {
        if (tokens->count != 3) {
            lines_push(out, "ERR SYNTAX");
            return;
        }
        char dept[MAX_TOKEN_LEN];
        upper_copy(dept, tokens->tokens[2], MAX_TOKEN_LEN);
        int code = dept_code(dept);
        if (code < 0) {
            lines_push(out, "ERR ARG");
            return;
        }
        if (!state->initialized) {
            lines_push(out, "ERR NO_INIT");
            return;
        }
        snprintf(out->lines[0], LINE_LEN, "DEPT %s %lld %lld", dept, state->levels[code], state->dept_invest[code]);
        out->count = 1;
        return;
    }
    if (strcmp(sub, "HISTORY") == 0) {
        if (tokens->count != 2) {
            lines_push(out, "ERR SYNTAX");
            return;
        }
        if (!state->initialized) {
            lines_push(out, "ERR NO_INIT");
            return;
        }
        char label[16];
        history_last(history, label, sizeof(label));
        snprintf(out->lines[0], LINE_LEN, "HISTORY %d %s", history_depth(history), label);
        out->count = 1;
        return;
    }
    if (strcmp(sub, "NET") == 0) {
        if (tokens->count != 2) {
            lines_push(out, "ERR SYNTAX");
            return;
        }
        if (!state->initialized) {
            lines_push(out, "ERR NO_INIT");
            return;
        }
        ll net = state->total_rev - state->total_opex;
        snprintf(out->lines[0], LINE_LEN, "NET %lld %lld %lld", state->total_rev, state->total_opex, net);
        out->count = 1;
        return;
    }
    lines_push(out, "ERR ARG");
}
