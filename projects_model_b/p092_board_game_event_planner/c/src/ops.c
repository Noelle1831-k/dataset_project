#include "common.h"

void ops_init(OpsContext *context, Registry *registry, Journal *journal)
{
    context->registry = registry;
    context->journal = journal;
}

StatusCode ops_create_event(OpsContext *context, const LexCommand *command,
                            OutputLines *out)
{
    static const char *const required[] = {
        "id", "name", "day", "duration", "capacity"
    };
    StatusCode status = lex_require_fields(command, required, 5, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    Event event;
    status = dom_make_event(command, &event);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add_event(context->registry, &event);
    if (status != ST_OK) {
        return status;
    }
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line),
             "EVENT %s day=%" PRId64 " duration=%" PRId64
             " capacity=%" PRId64,
             event.event_id, event.day, event.duration, event.capacity);
    return out_add(out, line) ? ST_OK : ST_LIMIT;
}

StatusCode ops_create_game(OpsContext *context, const LexCommand *command,
                           OutputLines *out)
{
    static const char *const required[] = {
        "id", "name", "min", "max", "minutes", "complexity"
    };
    StatusCode status = lex_require_fields(command, required, 6, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    Game game;
    status = dom_make_game(command, &game);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add_game(context->registry, &game);
    if (status != ST_OK) {
        return status;
    }
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line),
             "GAME %s players=%" PRId64 "-%" PRId64 " minutes=%" PRId64
             " complexity=%" PRId64,
             game.game_id, game.min_players, game.max_players,
             game.minutes, game.complexity);
    return out_add(out, line) ? ST_OK : ST_LIMIT;
}

StatusCode ops_join(OpsContext *context, const LexCommand *command,
                    OutputLines *out)
{
    static const char *const required[] = {"event", "player"};
    StatusCode status = lex_require_fields(command, required, 2, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char event_id[WORD_CAP];
    char player[WORD_CAP];
    status = lex_word(lex_value(command, "event"), event_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_word(lex_value(command, "player"), player);
    if (status != ST_OK) {
        return status;
    }
    Event *event = reg_event(context->registry, event_id);
    if (event == NULL) {
        return ST_NOT_FOUND;
    }
    status = dom_add_attendee(event, player);
    if (status != ST_OK) {
        return status;
    }
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "JOIN %s %s attendees=%d",
             event->event_id, player, event->attendee_count);
    return out_add(out, line) ? ST_OK : ST_LIMIT;
}

StatusCode ops_plan(OpsContext *context, const LexCommand *command,
                    OutputLines *out)
{
    static const char *const required[] = {"event", "game"};
    StatusCode status = lex_require_fields(command, required, 2, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char event_id[WORD_CAP];
    char game_id[WORD_CAP];
    status = lex_word(lex_value(command, "event"), event_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_word(lex_value(command, "game"), game_id);
    if (status != ST_OK) {
        return status;
    }
    Event *event = reg_event(context->registry, event_id);
    Game *game = reg_game(context->registry, game_id);
    if (event == NULL || game == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t players = 0;
    status = dom_validate_plan(event, game, &players);
    if (status != ST_OK) {
        return status;
    }
    if (event->plan_count >= MAX_PLANS) {
        return ST_LIMIT;
    }
    Plan plan;
    plan.seq = reg_next_sequence(context->registry);
    snprintf(plan.game_id, sizeof(plan.game_id), "%s", game->game_id);
    plan.players = players;
    plan.minutes = game->minutes;
    plan.complexity = game->complexity;
    event->plans[event->plan_count] = plan;
    event->plan_count += 1;
    status = jrn_record(context->journal, event->event_id, &plan);
    if (status != ST_OK) {
        return status;
    }
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line),
             "PLAN %s seq=%" PRId64 " game=%s players=%" PRId64
             " minutes=%" PRId64,
             event->event_id, plan.seq, game->game_id, players, game->minutes);
    return out_add(out, line) ? ST_OK : ST_LIMIT;
}

StatusCode ops_cancel(OpsContext *context, const LexCommand *command,
                      OutputLines *out)
{
    static const char *const required[] = {"event"};
    static const char *const optional[] = {"player", "seq"};
    StatusCode status = lex_require_fields(command, required, 1, optional, 2);
    if (status != ST_OK) {
        return status;
    }
    char event_id[WORD_CAP];
    status = lex_word(lex_value(command, "event"), event_id);
    if (status != ST_OK) {
        return status;
    }
    Event *event = reg_event(context->registry, event_id);
    if (event == NULL) {
        return ST_NOT_FOUND;
    }
    const char *player_value = lex_value(command, "player");
    const char *seq_value = lex_value(command, "seq");
    if ((player_value == NULL) == (seq_value == NULL)) {
        return ST_BAD_ARG;
    }
    char line[MAX_OUT_LINE];
    if (player_value != NULL) {
        char player[WORD_CAP];
        status = lex_word(player_value, player);
        if (status != ST_OK) {
            return status;
        }
        status = dom_remove_attendee(event, player);
        if (status != ST_OK) {
            return status;
        }
        snprintf(line, sizeof(line), "CANCEL %s player=%s attendees=%d",
                 event->event_id, player, event->attendee_count);
        return out_add(out, line) ? ST_OK : ST_LIMIT;
    }
    int64_t seq = 0;
    status = lex_int(seq_value, 1, 1000000000, &seq);
    if (status != ST_OK) {
        return status;
    }
    for (int index = 0; index < event->plan_count; index += 1) {
        if (event->plans[index].seq == seq) {
            for (int pos = index + 1; pos < event->plan_count; pos += 1) {
                event->plans[pos - 1] = event->plans[pos];
            }
            event->plan_count -= 1;
            jrn_drop(context->journal, event->event_id, seq);
            snprintf(line, sizeof(line),
                     "CANCEL %s plan=%" PRId64 " plans=%d",
                     event->event_id, seq, event->plan_count);
            return out_add(out, line) ? ST_OK : ST_LIMIT;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode ops_undo(OpsContext *context, const LexCommand *command,
                    OutputLines *out)
{
    static const char *const required[] = {"event"};
    StatusCode status = lex_require_fields(command, required, 1, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char event_id[WORD_CAP];
    status = lex_word(lex_value(command, "event"), event_id);
    if (status != ST_OK) {
        return status;
    }
    Event *event = reg_event(context->registry, event_id);
    if (event == NULL) {
        return ST_NOT_FOUND;
    }
    Plan plan;
    if (!jrn_undo(context->journal, event->event_id, &plan)) {
        return ST_NO_PLAN;
    }
    for (int index = 0; index < event->plan_count; index += 1) {
        if (event->plans[index].seq == plan.seq) {
            for (int pos = index + 1; pos < event->plan_count; pos += 1) {
                event->plans[pos - 1] = event->plans[pos];
            }
            event->plan_count -= 1;
            break;
        }
    }
    char line[MAX_OUT_LINE];
    snprintf(line, sizeof(line), "UNDO %s seq=%" PRId64,
             event->event_id, plan.seq);
    return out_add(out, line) ? ST_OK : ST_LIMIT;
}
