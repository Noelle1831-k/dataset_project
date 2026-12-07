#include "common.h"

static StatusCode render_report(Registry *registry, const LexCommand *command,
                                OutputLines *out)
{
    static const char *const required[] = {"event"};
    static const char *const optional[] = {"maxcomplexity", "maxminutes"};
    StatusCode status = lex_require_fields(command, required, 1, optional, 2);
    if (status != ST_OK) {
        return status;
    }
    char event_id[WORD_CAP];
    status = lex_word(lex_value(command, "event"), event_id);
    if (status != ST_OK) {
        return status;
    }
    Event *event = reg_event(registry, event_id);
    if (event == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t max_complexity = 5;
    int64_t max_minutes = 600;
    const char *value = lex_value(command, "maxcomplexity");
    if (value != NULL) {
        status = lex_int(value, 1, 5, &max_complexity);
        if (status != ST_OK) {
            return status;
        }
    }
    value = lex_value(command, "maxminutes");
    if (value != NULL) {
        status = lex_int(value, 1, 600, &max_minutes);
        if (status != ST_OK) {
            return status;
        }
    }
    MetSummary summary;
    met_evaluate(event, &summary);
    status = met_render_summary(event, &summary, out);
    if (status != ST_OK) {
        return status;
    }
    Game games[MAX_GAMES];
    int game_count = 0;
    srch_eligible(registry, event, max_complexity, max_minutes,
                  games, &game_count);
    status = srch_render_recs(event->event_id, games, game_count, out);
    if (status != ST_OK) {
        return status;
    }
    Plan plans[MAX_PLANS];
    int plan_count = 0;
    srch_top(event, plans, 3, &plan_count);
    return srch_render_top(event->event_id, plans, plan_count, out);
}

static StatusCode dispatch(OpsContext *operations, const char *name,
                           const LexCommand *command, OutputLines *out)
{
    if (strcmp(name, "EVENT") == 0) {
        return ops_create_event(operations, command, out);
    }
    if (strcmp(name, "GAME") == 0) {
        return ops_create_game(operations, command, out);
    }
    if (strcmp(name, "JOIN") == 0) {
        return ops_join(operations, command, out);
    }
    if (strcmp(name, "PLAN") == 0) {
        return ops_plan(operations, command, out);
    }
    if (strcmp(name, "CANCEL") == 0) {
        return ops_cancel(operations, command, out);
    }
    if (strcmp(name, "REPORT") == 0) {
        return render_report(operations->registry, command, out);
    }
    if (strcmp(name, "UNDO") == 0) {
        return ops_undo(operations, command, out);
    }
    return ST_UNKNOWN_COMMAND;
}

int main(void)
{
    static Registry registry;
    static Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OpsContext operations;
    ops_init(&operations, &registry, &journal);
    char raw[MAX_OUT_LINE * 8];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexTokens tokens;
        StatusCode status = lex_split(raw, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        LexCommand command;
        status = lex_decode(&tokens, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
            continue;
        }
        if (strcmp(command.name, "EXIT") == 0 ||
            strcmp(command.name, "QUIT") == 0) {
            break;
        }
        OutputLines out;
        out.count = 0;
        status = dispatch(&operations, command.name, &command, &out);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
            continue;
        }
        for (int index = 0; index < out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    return 0;
}
