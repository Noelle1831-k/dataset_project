#include "app.h"

void query_list(Store *store, char **args, int argc, Buffer *out) {
    if (argc > 1) {
        buffer_line(out, "ERR SYNTAX");
        return;
    }
    bool filtered = false;
    const char *group = NULL;
    if (argc == 1) {
        if (!is_name(args[0])) {
            buffer_line(out, "ERR NAME");
            return;
        }
        filtered = true;
        group = args[0];
    }
    int total = 0;
    Variable *ordered = store_ordered(store, &total);
    int matches = 0;
    int pos = 0;
    while (pos < total) {
        Variable *var = &ordered[pos];
        if (!filtered || strcmp(var->group, group) == 0) {
            matches += 1;
        }
        pos += 1;
    }
    buffer_format(out, "LIST %d", matches);
    buffer_line(out, "");
    pos = 0;
    while (pos < total) {
        Variable *var = &ordered[pos];
        if (filtered && strcmp(var->group, group) != 0) {
            pos += 1;
            continue;
        }
        buffer_format(out, "VAR %s %s %d", var->name, var->group, var->count);
        buffer_line(out, "");
        pos += 1;
    }
    if (ordered != NULL) {
        free(ordered);
    }
}

void query_range(Store *store, char **args, int argc, Buffer *out) {
    if (argc != 3) {
        buffer_line(out, "ERR SYNTAX");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_index(args[1], &low) || !parse_index(args[2], &high)) {
        buffer_line(out, "ERR RANGE");
        return;
    }
    if (low > high) {
        buffer_line(out, "ERR RANGE");
        return;
    }
    Variable *var = store_lookup(store, args[0]);
    if (var == NULL) {
        buffer_line(out, "ERR NOENT");
        return;
    }
    int matches = 0;
    int pos = 0;
    while (pos < var->count) {
        int index = var->samples[pos].index;
        if (index >= low && index <= high) {
            matches += 1;
        }
        pos += 1;
    }
    buffer_format(out, "RANGE %s %d", args[0], matches);
    buffer_line(out, "");
    pos = 0;
    while (pos < var->count) {
        int index = var->samples[pos].index;
        if (index < low || index > high) {
            pos += 1;
            continue;
        }
        buffer_format(out, "PT %d %d", index, var->samples[pos].value);
        buffer_line(out, "");
        pos += 1;
    }
}
