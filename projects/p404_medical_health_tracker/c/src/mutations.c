#include "app.h"

void cmd_add(State *state, char **args, int argc) {
    long long id = 0;
    long long date = 0;
    long long steps = 0;
    long long sleep = 0;
    long long calories = 0;
    long long stress = 0;
    Record record;
    Action action;
    if (argc != 6) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_bounded(args[0], 1LL, 1000000000LL, &id)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_date(args[1], &date)) {
        printf("ERR DATE\n");
        return;
    }
    if (!parse_bounded(args[2], 0LL, 100000LL, &steps) ||
        !parse_bounded(args[3], 0LL, 1440LL, &sleep) ||
        !parse_bounded(args[4], 0LL, 10000LL, &calories) ||
        !parse_bounded(args[5], 1LL, 10LL, &stress)) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (state_find(state, id) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    record.id = id;
    record.date = date;
    record.steps = steps;
    record.sleep = sleep;
    record.calories = calories;
    record.stress = stress;
    if (!state_put(state, &record)) {
        printf("ERR DOMAIN\n");
        return;
    }
    memset(&action, 0, sizeof(action));
    action.kind = ACTION_ADD;
    action.id = id;
    push_history(state, &action);
    printf("OK ADD %lld\n", id);
}

void cmd_update(State *state, char **args, int argc) {
    long long id = 0;
    long long value = 0;
    long long low = 0;
    long long high = 100000LL;
    int field = -1;
    int index = -1;
    Record *record = NULL;
    Action action;
    if (argc != 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_integer(args[0], &id) || id < 1LL) {
        printf("ERR ARG\n");
        return;
    }
    field = field_index(args[1]);
    if (field < 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_integer(args[2], &value)) {
        printf("ERR ARG\n");
        return;
    }
    if (field == FIELD_SLEEP) {
        high = 1440LL;
    } else if (field == FIELD_CALORIES) {
        high = 10000LL;
    } else if (field == FIELD_STRESS) {
        low = 1LL;
        high = 10LL;
    }
    if (value < low || value > high) {
        printf("ERR DOMAIN\n");
        return;
    }
    index = state_find(state, id);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    record = &state->records[index];
    memset(&action, 0, sizeof(action));
    action.kind = ACTION_UPDATE;
    action.id = id;
    action.field = field;
    action.old_value = record_field(record, field);
    record_set(record, field, value);
    push_history(state, &action);
    printf("OK UPDATE %lld %s %lld\n", id, args[1], value);
}

void cmd_del(State *state, char **args, int argc) {
    long long id = 0;
    int index = -1;
    Record saved;
    Action action;
    if (argc != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_integer(args[0], &id) || id < 1LL) {
        printf("ERR ARG\n");
        return;
    }
    index = state_find(state, id);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    saved = state->records[index];
    state_remove(state, id);
    memset(&action, 0, sizeof(action));
    action.kind = ACTION_DELETE;
    action.saved = saved;
    push_history(state, &action);
    printf("OK DEL %lld\n", id);
}
