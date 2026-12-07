#include "app.h"

static void make_label(char *label, int cap, const char *verb, const char *id)
{
    snprintf(label, (size_t)cap, "%s %s", verb, id);
}

int add_route(Store *store, History *history, char **args, int nargs,
              char *out, int cap)
{
    Route record;
    const char *error = NULL;
    char label[LABEL_MAX];
    if (!parse_route_args(args, nargs, &record, &error)) {
        set_error(out, cap, error);
        return 0;
    }
    if (store_has(store, record.id)) {
        set_error(out, cap, "DUP");
        return 0;
    }
    make_label(label, LABEL_MAX, "ADD", record.id);
    history_remember(history, label, store);
    store_put(store, &record);
    snprintf(out, (size_t)cap, "OK ADD %s %d", record.id,
             compute_score(&record));
    return 1;
}

static int update_value(int field, const char *token, Route *route,
                        const char **error)
{
    int value = 0;
    int low = 0;
    int high = 0;
    switch (field) {
    case 1:
        if (!valid_token(token)) {
            *error = "ARG";
            return 0;
        }
        strcpy(route->origin, token);
        return 1;
    case 2:
        if (!valid_token(token)) {
            *error = "ARG";
            return 0;
        }
        strcpy(route->dest, token);
        return 1;
    case 0:
        if (mode_code(token) < 0) {
            *error = "MODE";
            return 0;
        }
        upper_copy(route->mode, token, MODE_MAX);
        return 1;
    case 3:
        low = 1;
        high = 1000000;
        break;
    case 4:
        low = 1;
        high = 10000;
        break;
    case 5:
        low = 0;
        high = 1000000;
        break;
    default:
        low = 0;
        high = 100;
        break;
    }
    if (!parse_bounded(token, low, high, &value, error)) {
        return 0;
    }
    if (field == 3) {
        route->dist = value;
    } else if (field == 4) {
        route->minutes = value;
    } else if (field == 5) {
        route->cost = value;
    } else {
        route->traffic = value;
    }
    return 1;
}

int update_route(Store *store, History *history, char **args, int nargs,
                 char *out, int cap)
{
    Route *route = NULL;
    const char *error = NULL;
    char label[LABEL_MAX];
    char field_text[16];
    int field = 0;
    int old_score = 0;
    int new_score = 0;
    if (nargs != 3) {
        set_error(out, cap, "SYNTAX");
        return 0;
    }
    if (!valid_token(args[0])) {
        set_error(out, cap, "ARG");
        return 0;
    }
    route = store_find(store, args[0]);
    if (route == NULL) {
        set_error(out, cap, "NOTFOUND");
        return 0;
    }
    upper_copy(field_text, args[1], 16);
    field = field_index(field_text);
    if (field < 0) {
        set_error(out, cap, "ARG");
        return 0;
    }
    old_score = compute_score(route);
    Route scratch = *route;
    if (!update_value(field, args[2], &scratch, &error)) {
        set_error(out, cap, error);
        return 0;
    }
    make_label(label, LABEL_MAX, "UPD", args[0]);
    history_remember(history, label, store);
    *route = scratch;
    new_score = compute_score(route);
    snprintf(out, (size_t)cap, "OK UPD %s %d %d", args[0], old_score,
             new_score);
    return 1;
}

int delete_route(Store *store, History *history, char **args, int nargs,
                 char *out, int cap)
{
    char label[LABEL_MAX];
    if (nargs != 1) {
        set_error(out, cap, "SYNTAX");
        return 0;
    }
    if (!valid_token(args[0])) {
        set_error(out, cap, "ARG");
        return 0;
    }
    if (!store_has(store, args[0])) {
        set_error(out, cap, "NOTFOUND");
        return 0;
    }
    make_label(label, LABEL_MAX, "DEL", args[0]);
    history_remember(history, label, store);
    store_remove(store, args[0]);
    snprintf(out, (size_t)cap, "OK DEL %s", args[0]);
    return 1;
}
