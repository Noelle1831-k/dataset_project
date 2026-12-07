#include "common.h"

static StatusCode field_word(const LexCommand *command, const char *key,
                             char out[WORD_CAP])
{
    return lex_word(lex_value(command, key), out);
}

static StatusCode field_int(const LexCommand *command, const char *key,
                            int64_t low, int64_t high, int64_t *out)
{
    return lex_int(lex_value(command, key), low, high, out);
}

StatusCode dom_make_event(const LexCommand *command, Event *event)
{
    memset(event, 0, sizeof(*event));
    StatusCode status = field_word(command, "id", event->event_id);
    if (status != ST_OK) {
        return status;
    }
    status = field_word(command, "name", event->name);
    if (status != ST_OK) {
        return status;
    }
    status = field_int(command, "day", 1, 365, &event->day);
    if (status != ST_OK) {
        return status;
    }
    status = field_int(command, "duration", 1, 720, &event->duration);
    if (status != ST_OK) {
        return status;
    }
    return field_int(command, "capacity", 1, 64, &event->capacity);
}

StatusCode dom_make_game(const LexCommand *command, Game *game)
{
    memset(game, 0, sizeof(*game));
    StatusCode status = field_word(command, "id", game->game_id);
    if (status != ST_OK) {
        return status;
    }
    status = field_word(command, "name", game->name);
    if (status != ST_OK) {
        return status;
    }
    status = field_int(command, "min", 1, 32, &game->min_players);
    if (status != ST_OK) {
        return status;
    }
    status = field_int(command, "max", 1, 32, &game->max_players);
    if (status != ST_OK) {
        return status;
    }
    if (game->max_players < game->min_players) {
        return ST_BAD_ARG;
    }
    status = field_int(command, "minutes", 1, 600, &game->minutes);
    if (status != ST_OK) {
        return status;
    }
    return field_int(command, "complexity", 1, 5, &game->complexity);
}

StatusCode dom_add_attendee(Event *event, const char *player)
{
    if (event->attendee_count >= ((int)event->capacity) ||
        event->attendee_count >= MAX_ATTENDEES) {
        return ST_CAPACITY;
    }
    for (int index = 0; index < event->attendee_count; index += 1) {
        if (strcmp(event->attendees[index], player) == 0) {
            return ST_DUPLICATE_PLAYER;
        }
    }
    snprintf(event->attendees[event->attendee_count],
             sizeof(event->attendees[event->attendee_count]), "%s", player);
    event->attendee_count += 1;
    return ST_OK;
}

StatusCode dom_remove_attendee(Event *event, const char *player)
{
    for (int index = 0; index < event->attendee_count; index += 1) {
        if (strcmp(event->attendees[index], player) == 0) {
            for (int pos = index + 1; pos < event->attendee_count; pos += 1) {
                snprintf(event->attendees[pos - 1],
                         sizeof(event->attendees[pos - 1]), "%s",
                         event->attendees[pos]);
            }
            event->attendee_count -= 1;
            return ST_OK;
        }
    }
    return ST_MISSING_ATTENDEE;
}

StatusCode dom_validate_plan(const Event *event, const Game *game,
                             int64_t *players)
{
    if (event->attendee_count == 0) {
        return ST_PLAYER_RANGE;
    }
    int64_t count = (int64_t)event->attendee_count;
    if (count < game->min_players || count > game->max_players) {
        return ST_PLAYER_RANGE;
    }
    if (game->minutes > event->duration) {
        return ST_DURATION;
    }
    for (int index = 0; index < event->plan_count; index += 1) {
        if (strcmp(event->plans[index].game_id, game->game_id) == 0) {
            return ST_GAME_PLANNED;
        }
    }
    *players = count;
    return ST_OK;
}
