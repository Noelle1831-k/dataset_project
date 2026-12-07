#include "common.h"

void reg_init(Registry *registry)
{
    registry->event_count = 0;
    registry->game_count = 0;
    registry->sequence = 0;
}

StatusCode reg_add_event(Registry *registry, const Event *event)
{
    for (int index = 0; index < registry->event_count; index += 1) {
        if (strcmp(registry->events[index].event_id, event->event_id) == 0) {
            return ST_DUPLICATE;
        }
    }
    if (registry->event_count >= MAX_EVENTS) {
        return ST_LIMIT;
    }
    registry->events[registry->event_count] = *event;
    registry->event_count += 1;
    return ST_OK;
}

StatusCode reg_add_game(Registry *registry, const Game *game)
{
    for (int index = 0; index < registry->game_count; index += 1) {
        if (strcmp(registry->games[index].game_id, game->game_id) == 0) {
            return ST_DUPLICATE;
        }
    }
    if (registry->game_count >= MAX_GAMES) {
        return ST_LIMIT;
    }
    registry->games[registry->game_count] = *game;
    registry->game_count += 1;
    return ST_OK;
}

Event *reg_event(Registry *registry, const char *event_id)
{
    for (int index = 0; index < registry->event_count; index += 1) {
        if (strcmp(registry->events[index].event_id, event_id) == 0) {
            return &registry->events[index];
        }
    }
    return NULL;
}

Game *reg_game(Registry *registry, const char *game_id)
{
    for (int index = 0; index < registry->game_count; index += 1) {
        if (strcmp(registry->games[index].game_id, game_id) == 0) {
            return &registry->games[index];
        }
    }
    return NULL;
}

int64_t reg_next_sequence(Registry *registry)
{
    registry->sequence += 1;
    return registry->sequence;
}
