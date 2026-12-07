/* ADD, UPDATE, and DEL transitions with ordered validation guards. */

#include "app.h"

static void fill_vehicle(Vehicle *vehicle, const char *identifier, const char *mode,
                         const char *line, int capacity, int xpos, int ypos, int fare)
{
    memset(vehicle, 0, sizeof(Vehicle));
    strncpy(vehicle->id, identifier, sizeof(vehicle->id) - 1);
    strncpy(vehicle->mode, mode, sizeof(vehicle->mode) - 1);
    strncpy(vehicle->line, line, sizeof(vehicle->line) - 1);
    vehicle->capacity = capacity;
    vehicle->x = xpos;
    vehicle->y = ypos;
    vehicle->fare = fare;
}

static bool parse_create_fields(Tokens *tokens, int *capacity, int *xpos, int *ypos, int *fare)
{
    if (!parse_int_token(tokens->items[4], 400, capacity)) {
        return false;
    }
    if (*capacity < 1) {
        return false;
    }
    if (!parse_int_token(tokens->items[5], 10000, xpos)) {
        return false;
    }
    if (!parse_int_token(tokens->items[6], 10000, ypos)) {
        return false;
    }
    if (!parse_int_token(tokens->items[7], 50000, fare)) {
        return false;
    }
    return true;
}

void cmd_add(Store *store, History *history, Tokens *tokens)
{
    Vehicle vehicle;
    int capacity = 0;
    int xpos = 0;
    int ypos = 0;
    int fare = 0;
    if (tokens->count != 8) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(tokens->items[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!valid_mode(tokens->items[2], false)) {
        printf("ERR MODE\n");
        return;
    }
    if (!valid_line(tokens->items[3])) {
        printf("ERR LINE\n");
        return;
    }
    if (!parse_create_fields(tokens, &capacity, &xpos, &ypos, &fare)) {
        printf("ERR ARG\n");
        return;
    }
    if (store_get(store, tokens->items[1]) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (store_full(store)) {
        printf("ERR CAPACITY\n");
        return;
    }
    fill_vehicle(&vehicle, tokens->items[1], tokens->items[2], tokens->items[3],
                 capacity, xpos, ypos, fare);
    if (!store_add(store, &vehicle)) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_record(history, "ADD", &vehicle);
    printf("OK ADD %s\n", vehicle.id);
}

static bool parse_update_fields(Tokens *tokens, int *capacity, int *xpos, int *ypos, int *fare)
{
    if (!parse_int_token(tokens->items[2], 400, capacity)) {
        return false;
    }
    if (*capacity < 1) {
        return false;
    }
    if (!parse_int_token(tokens->items[3], 10000, xpos)) {
        return false;
    }
    if (!parse_int_token(tokens->items[4], 10000, ypos)) {
        return false;
    }
    if (!parse_int_token(tokens->items[5], 50000, fare)) {
        return false;
    }
    return true;
}

void cmd_update(Store *store, History *history, Tokens *tokens)
{
    Vehicle previous;
    Vehicle *current = NULL;
    int capacity = 0;
    int xpos = 0;
    int ypos = 0;
    int fare = 0;
    if (tokens->count != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(tokens->items[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!parse_update_fields(tokens, &capacity, &xpos, &ypos, &fare)) {
        printf("ERR ARG\n");
        return;
    }
    current = store_get(store, tokens->items[1]);
    if (current == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    previous = *current;
    current->capacity = capacity;
    current->x = xpos;
    current->y = ypos;
    current->fare = fare;
    history_record(history, "UPDATE", &previous);
    printf("OK UPDATE %s\n", current->id);
}

void cmd_delete(Store *store, History *history, Tokens *tokens)
{
    Vehicle removed;
    memset(&removed, 0, sizeof(removed));
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(tokens->items[1])) {
        printf("ERR ID\n");
        return;
    }
    if (!store_remove(store, tokens->items[1], &removed)) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    history_record(history, "DEL", &removed);
    printf("OK DEL %s\n", removed.id);
}
