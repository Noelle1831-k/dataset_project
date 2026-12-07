#include "app.h"

static const char *read_values(char *tokens[], int start, Plan *plan) {
    long long base = 0;
    long long per_km = 0;
    long long per_min = 0;
    long long discount = 0;
    if (!parse_ll(tokens[start], 0, 100000, &base) ||
        !parse_ll(tokens[start + 1], 0, 100000, &per_km) ||
        !parse_ll(tokens[start + 2], 0, 100000, &per_min) ||
        !parse_ll(tokens[start + 3], 0, 9000, &discount)) {
        return "RANGE";
    }
    plan->base = base;
    plan->per_km = per_km;
    plan->per_min = per_min;
    plan->discount = discount;
    return NULL;
}

const char *add_plan_command(Store *store, History *history, char *tokens[], int count) {
    if (count != 7) {
        return "ARGS";
    }
    if (!valid_id(tokens[1])) {
        return "ID";
    }
    char mode[12];
    if (!normalize_mode(tokens[2], mode) || strcmp(mode, "ALL") == 0) {
        return "MODE";
    }
    Plan plan;
    memset(&plan, 0, sizeof(plan));
    strncpy(plan.id, tokens[1], MAX_ID);
    plan.id[MAX_ID] = '\0';
    strncpy(plan.mode, mode, 11);
    plan.mode[11] = '\0';
    const char *error = read_values(tokens, 3, &plan);
    if (error != NULL) {
        return error;
    }
    if (find_plan(store, plan.id) != NULL) {
        return "DUPLICATE";
    }
    error = put_plan(store, &plan);
    if (error != NULL) {
        return error;
    }
    history_record(history, "ADD", plan.id, NULL);
    return NULL;
}

const char *update_plan_command(Store *store, History *history, char *tokens[], int count) {
    if (count != 6) {
        return "ARGS";
    }
    if (!valid_id(tokens[1])) {
        return "ID";
    }
    Plan *current = find_plan(store, tokens[1]);
    if (current == NULL) {
        return "NOT_FOUND";
    }
    Plan previous = *current;
    Plan replacement = *current;
    const char *error = read_values(tokens, 2, &replacement);
    if (error != NULL) {
        return error;
    }
    error = put_plan(store, &replacement);
    if (error != NULL) {
        return error;
    }
    history_record(history, "UPDATE", replacement.id, &previous);
    return NULL;
}

const char *delete_plan_command(Store *store, History *history, char *tokens[], int count) {
    if (count != 2) {
        return "ARGS";
    }
    if (!valid_id(tokens[1])) {
        return "ID";
    }
    Plan *current = find_plan(store, tokens[1]);
    if (current == NULL) {
        return "NOT_FOUND";
    }
    Plan previous = *current;
    history_record(history, "DEL", tokens[1], &previous);
    remove_plan(store, tokens[1]);
    return NULL;
}

const char *add_trip_command(Store *store, History *history, char *tokens[], int count) {
    if (count != 5) {
        return "ARGS";
    }
    if (!valid_id(tokens[1])) {
        return "ID";
    }
    Trip trip;
    memset(&trip, 0, sizeof(trip));
    strncpy(trip.id, tokens[1], MAX_ID);
    trip.id[MAX_ID] = '\0';
    if (!parse_ll(tokens[2], 0, 10000000, &trip.distance) ||
        !parse_ll(tokens[3], 0, 86400, &trip.duration) ||
        !parse_ll(tokens[4], 1, 8, &trip.passengers)) {
        return "RANGE";
    }
    if (find_trip(store, trip.id) != NULL) {
        return "DUPLICATE";
    }
    const char *error = add_trip(store, &trip);
    if (error != NULL) {
        return error;
    }
    history_record(history, "TRIP", trip.id, NULL);
    return NULL;
}
