#include "app.h"

const char *parse_route_numbers(const char *minutes_token, const char *fare_token,
                                const char *dist_token, Route *target) {
    int minutes = 0;
    if (!parse_integer(minutes_token, &minutes)) {
        return "BAD_INT";
    }
    int fare = 0;
    if (!parse_integer(fare_token, &fare)) {
        return "BAD_INT";
    }
    int dist = 0;
    if (!parse_integer(dist_token, &dist)) {
        return "BAD_INT";
    }
    if (!in_range(minutes, 1, MAX_MINUTES)) {
        return "RANGE";
    }
    if (!in_range(fare, 0, MAX_FARE)) {
        return "RANGE";
    }
    if (!in_range(dist, 0, MAX_DIST)) {
        return "RANGE";
    }
    target->minutes = minutes;
    target->fare = fare;
    target->dist = dist;
    return NULL;
}

const char *mutation_stop_add(Store *store, History *history, const Tokens *tokens) {
    if (tokens->count != 3) {
        return "ARG_COUNT";
    }
    const char *stop_id = tokens->tokens[1];
    if (!valid_id(stop_id)) {
        return "BAD_ID";
    }
    int zone = 0;
    if (!parse_integer(tokens->tokens[2], &zone)) {
        return "BAD_INT";
    }
    if (!in_range(zone, 1, 99)) {
        return "RANGE";
    }
    if (store_has_stop(store, stop_id)) {
        return "DUP_STOP";
    }
    if (!store_add_stop(store, stop_id, zone)) {
        return "CAPACITY";
    }
    history_record(history, HIST_STOP_ADD, stop_id, NULL);
    return NULL;
}

const char *mutation_route_add(Store *store, History *history, const Tokens *tokens) {
    if (tokens->count != 7) {
        return "ARG_COUNT";
    }
    const char *route_id = tokens->tokens[1];
    const char *source = tokens->tokens[2];
    const char *destination = tokens->tokens[3];
    if (!valid_id(route_id) || !valid_id(source) || !valid_id(destination)) {
        return "BAD_ID";
    }
    Route route;
    const char *code = parse_route_numbers(tokens->tokens[4], tokens->tokens[5],
                                           tokens->tokens[6], &route);
    if (code != NULL) {
        return code;
    }
    if (!store_has_stop(store, source) || !store_has_stop(store, destination)) {
        return "NO_STOP";
    }
    if (strcmp(source, destination) == 0) {
        return "SELF_LOOP";
    }
    if (store_has_route(store, route_id)) {
        return "DUP_ROUTE";
    }
    copy_id(route.id, route_id);
    copy_id(route.from, source);
    copy_id(route.to, destination);
    if (!store_add_route(store, &route)) {
        return "CAPACITY";
    }
    history_record(history, HIST_ROUTE_ADD, route_id, NULL);
    return NULL;
}

const char *mutation_route_upd(Store *store, History *history, const Tokens *tokens) {
    if (tokens->count != 5) {
        return "ARG_COUNT";
    }
    const char *route_id = tokens->tokens[1];
    if (!valid_id(route_id)) {
        return "BAD_ID";
    }
    Route numbers;
    const char *code = parse_route_numbers(tokens->tokens[2], tokens->tokens[3],
                                           tokens->tokens[4], &numbers);
    if (code != NULL) {
        return code;
    }
    const Route *old_route = store_get_route(store, route_id);
    if (old_route == NULL) {
        return "NO_ROUTE";
    }
    Route old_copy = *old_route;
    Route updated = old_copy;
    updated.minutes = numbers.minutes;
    updated.fare = numbers.fare;
    updated.dist = numbers.dist;
    store_add_route(store, &updated);
    history_record(history, HIST_ROUTE_UPD, route_id, &old_copy);
    return NULL;
}

const char *mutation_route_del(Store *store, History *history, const Tokens *tokens) {
    if (tokens->count != 2) {
        return "ARG_COUNT";
    }
    const char *route_id = tokens->tokens[1];
    if (!valid_id(route_id)) {
        return "BAD_ID";
    }
    const Route *old_route = store_get_route(store, route_id);
    if (old_route == NULL) {
        return "NO_ROUTE";
    }
    Route old_copy = *old_route;
    store_remove_route(store, route_id);
    history_record(history, HIST_ROUTE_DEL, route_id, &old_copy);
    return NULL;
}
