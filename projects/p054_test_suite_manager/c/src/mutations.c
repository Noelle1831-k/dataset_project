#include "app.h"

static void emit(const char *line) {
    printf("%s\n", line);
}

void cmd_suite(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    long long budget = 0;
    const char *failure = NULL;
    Record rec;
    if (count != 3) {
        emit("ERR ARG");
        return;
    }
    if (!valid_id(tokens[1])) {
        emit("ERR ARG");
        return;
    }
    if (!parse_uint(tokens[2], &budget)) {
        emit("ERR ARG");
        return;
    }
    if (budget > 1000000) {
        emit("ERR RANGE");
        return;
    }
    failure = add_suite(st, tokens[1], budget);
    if (failure != NULL) {
        printf("ERR %s\n", failure);
        return;
    }
    memset(&rec, 0, sizeof(rec));
    rec.op = OP_SUITE;
    strcpy(rec.sid, tokens[1]);
    push_record(hist, &rec);
    printf("OK SUITE %s\n", tokens[1]);
}

void cmd_case(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    long long priority = 0;
    long long duration = 0;
    const char *failure = NULL;
    CaseItem item;
    Record rec;
    if (count != 5) {
        emit("ERR ARG");
        return;
    }
    if (!valid_id(tokens[1]) || !valid_id(tokens[2])) {
        emit("ERR ARG");
        return;
    }
    if (!parse_uint(tokens[3], &priority) || !parse_uint(tokens[4], &duration)) {
        emit("ERR ARG");
        return;
    }
    if (priority < 1 || priority > 5) {
        emit("ERR RANGE");
        return;
    }
    if (duration < 1 || duration > DURATION_MAX) {
        emit("ERR RANGE");
        return;
    }
    if (find_suite(st, tokens[2]) < 0) {
        emit("ERR NO_SUITE");
        return;
    }
    memset(&item, 0, sizeof(item));
    strcpy(item.cid, tokens[1]);
    strcpy(item.suite, tokens[2]);
    item.priority = (int)priority;
    item.duration = (int)duration;
    failure = add_case(st, &item);
    if (failure != NULL) {
        printf("ERR %s\n", failure);
        return;
    }
    memset(&rec, 0, sizeof(rec));
    rec.op = OP_CASE;
    rec.item = item;
    rec.has_item = 1;
    push_record(hist, &rec);
    printf("OK CASE %s\n", tokens[1]);
}

void cmd_update(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    long long priority = 0;
    long long duration = 0;
    int at = 0;
    Record rec;
    if (count != 4) {
        emit("ERR ARG");
        return;
    }
    if (!valid_id(tokens[1])) {
        emit("ERR ARG");
        return;
    }
    if (!parse_uint(tokens[2], &priority) || !parse_uint(tokens[3], &duration)) {
        emit("ERR ARG");
        return;
    }
    if (priority < 1 || priority > 5) {
        emit("ERR RANGE");
        return;
    }
    if (duration < 1 || duration > DURATION_MAX) {
        emit("ERR RANGE");
        return;
    }
    at = find_case(st, tokens[1]);
    if (at < 0) {
        emit("ERR NO_CASE");
        return;
    }
    memset(&rec, 0, sizeof(rec));
    rec.op = OP_UPDATE;
    rec.item = st->cases[at];
    rec.has_item = 1;
    push_record(hist, &rec);
    st->cases[at].priority = (int)priority;
    st->cases[at].duration = (int)duration;
    printf("OK UPDATE %s\n", tokens[1]);
}

void cmd_del(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    int at = 0;
    int idx = 0;
    Record rec;
    if (count != 2) {
        emit("ERR ARG");
        return;
    }
    if (!valid_id(tokens[1])) {
        emit("ERR ARG");
        return;
    }
    at = find_case(st, tokens[1]);
    if (at < 0) {
        emit("ERR NO_CASE");
        return;
    }
    memset(&rec, 0, sizeof(rec));
    rec.op = OP_DEL;
    rec.item = st->cases[at];
    rec.has_item = 1;
    push_record(hist, &rec);
    for (idx = at; idx < st->case_count - 1; ++idx) {
        st->cases[idx] = st->cases[idx + 1];
    }
    st->case_count -= 1;
    printf("OK DEL %s\n", tokens[1]);
}
