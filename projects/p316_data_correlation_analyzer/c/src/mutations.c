#include "app.h"

static void failure(Buffer *out, const char *code) {
    buffer_format(out, "ERR %s", code);
    buffer_line(out, "");
}

void command_var(Store *store, History *history, char **args, int argc,
                 Buffer *out) {
    if (argc != 2) {
        failure(out, "SYNTAX");
        return;
    }
    if (!is_name(args[0]) || !is_name(args[1])) {
        failure(out, "NAME");
        return;
    }
    if (store_lookup(store, args[0]) != NULL) {
        failure(out, "EXISTS");
        return;
    }
    history_record(history, "VAR", store);
    store_create(store, args[0], args[1]);
    buffer_format(out, "OK VAR %s %s", args[0], args[1]);
    buffer_line(out, "");
}

void command_add(Store *store, History *history, char **args, int argc,
                 Buffer *out) {
    if (argc != 3) {
        failure(out, "SYNTAX");
        return;
    }
    int index = 0;
    int value = 0;
    if (!parse_index(args[1], &index) || !parse_value(args[2], &value)) {
        failure(out, "RANGE");
        return;
    }
    Variable *var = store_lookup(store, args[0]);
    if (var == NULL) {
        failure(out, "NOENT");
        return;
    }
    bool replaced = variable_find(var, index) >= 0;
    if (!replaced && var->count >= SAMPLE_CAP) {
        failure(out, "CAP");
        return;
    }
    history_record(history, "ADD", store);
    var = store_lookup(store, args[0]);
    if (var == NULL || !variable_put(var, index, value)) {
        failure(out, "CAP");
        return;
    }
    buffer_format(out, "OK ADD %s %d %d n=%d", args[0], index, value, var->count);
    buffer_line(out, "");
}

void command_del(Store *store, History *history, char **args, int argc,
                 Buffer *out) {
    if (argc != 2) {
        failure(out, "SYNTAX");
        return;
    }
    int index = 0;
    if (!parse_index(args[1], &index)) {
        failure(out, "RANGE");
        return;
    }
    Variable *var = store_lookup(store, args[0]);
    if (var == NULL) {
        failure(out, "NOENT");
        return;
    }
    if (variable_find(var, index) < 0) {
        failure(out, "NOENT");
        return;
    }
    history_record(history, "DEL", store);
    var = store_lookup(store, args[0]);
    if (var == NULL || !variable_drop(var, index)) {
        failure(out, "NOENT");
        return;
    }
    buffer_format(out, "OK DEL %s %d n=%d", args[0], index, var->count);
    buffer_line(out, "");
}

void command_undo(Store *store, History *history, char **args, int argc,
                  Buffer *out) {
    (void)args;
    if (argc != 0) {
        failure(out, "SYNTAX");
        return;
    }
    char command[8];
    if (!history_undo(history, store, command)) {
        failure(out, "EMPTY");
        return;
    }
    buffer_format(out, "UNDO %s", command);
    buffer_line(out, "");
}
