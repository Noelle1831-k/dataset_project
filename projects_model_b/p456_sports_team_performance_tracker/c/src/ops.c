#include "common.h"

static StatusCode exact(Command *command, const char *const names[], int count,
                        char *detail, size_t cap) {
    return lex_exact(command, names, count, detail, cap);
}

StatusCode ops_register(OpsContext *context, const Command *command, char *output, size_t cap) {
    const char *names[] = {"team", "league"};
    char detail[24] = "";
    if (exact((Command *)command, names, 2, detail, sizeof(detail)) != ST_OK) {
        snprintf(output, cap, "%s", detail);
        return ST_BAD_ARG;
    }
    const char *name = lex_arg(command, "team");
    const char *league = lex_arg(command, "league");
    if (lex_validate_team(name) != ST_OK) {
        snprintf(output, cap, "team");
        return ST_BAD_ARG;
    }
    if (lex_validate_league(league) != ST_OK) {
        snprintf(output, cap, "league");
        return ST_BAD_ARG;
    }
    if (reg_find(context->registry, name) != NULL) {
        snprintf(output, cap, "team=%s", name);
        return ST_EXISTS;
    }
    if (reg_add(context->registry, name, league) == NULL) {
        snprintf(output, cap, "capacity");
        return ST_RANGE;
    }
    jrn_record_create(context->journal, name);
    snprintf(output, cap, "OK REGISTER team=%s league=%s", name, league);
    return ST_OK;
}

StatusCode ops_amend(OpsContext *context, const Command *command, char *output, size_t cap) {
    const char *names[] = {"team", "league"};
    char detail[24] = "";
    if (exact((Command *)command, names, 2, detail, sizeof(detail)) != ST_OK) {
        snprintf(output, cap, "%s", detail);
        return ST_BAD_ARG;
    }
    const char *name = lex_arg(command, "team");
    const char *league = lex_arg(command, "league");
    if (lex_validate_team(name) != ST_OK) {
        snprintf(output, cap, "team");
        return ST_BAD_ARG;
    }
    if (lex_validate_league(league) != ST_OK) {
        snprintf(output, cap, "league");
        return ST_BAD_ARG;
    }
    Team *team = reg_find(context->registry, name);
    if (team == NULL) {
        snprintf(output, cap, "team=%s", name);
        return ST_NOT_FOUND;
    }
    char old_league[20];
    snprintf(old_league, sizeof(old_league), "%s", team->league);
    snprintf(team->league, sizeof(team->league), "%s", league);
    jrn_record_update(context->journal, name, old_league);
    snprintf(output, cap, "OK AMEND team=%s league=%s", name, league);
    return ST_OK;
}

StatusCode ops_record(OpsContext *context, const Command *command, char *output, size_t cap) {
    const char *names[] = {"team", "goals", "assists", "shots", "possession", "result"};
    char detail[24] = "";
    if (exact((Command *)command, names, 6, detail, sizeof(detail)) != ST_OK) {
        snprintf(output, cap, "%s", detail);
        return ST_BAD_ARG;
    }
    const char *name = lex_arg(command, "team");
    if (lex_validate_team(name) != ST_OK) {
        snprintf(output, cap, "team");
        return ST_BAD_ARG;
    }
    Team *team = reg_find(context->registry, name);
    if (team == NULL) {
        snprintf(output, cap, "team=%s", name);
        return ST_NOT_FOUND;
    }
    int64_t goals = 0;
    int64_t assists = 0;
    int64_t shots = 0;
    int64_t possession = 0;
    if (lex_decode_int(lex_arg(command, "goals"), &goals) != ST_OK) {
        snprintf(output, cap, "goals");
        return ST_BAD_ARG;
    }
    if (lex_decode_int(lex_arg(command, "assists"), &assists) != ST_OK) {
        snprintf(output, cap, "assists");
        return ST_BAD_ARG;
    }
    if (lex_decode_int(lex_arg(command, "shots"), &shots) != ST_OK) {
        snprintf(output, cap, "shots");
        return ST_BAD_ARG;
    }
    if (lex_decode_int(lex_arg(command, "possession"), &possession) != ST_OK) {
        snprintf(output, cap, "possession");
        return ST_BAD_ARG;
    }
    if (goals < 0 || goals > 99 || assists < 0 || assists > 99 ||
        shots < 0 || shots > 99 || possession < 0 || possession > 100) {
        const char *field = (goals < 0 || goals > 99) ? "goals" :
                            (assists < 0 || assists > 99) ? "assists" :
                            (shots < 0 || shots > 99) ? "shots" : "possession";
        snprintf(output, cap, "%s", field);
        return ST_RANGE;
    }
    const char *result = lex_arg(command, "result");
    if (!dom_valid_result(result)) {
        snprintf(output, cap, "result");
        return ST_BAD_ARG;
    }
    if (goals > shots) {
        snprintf(output, cap, "goals>shots");
        return ST_BAD_ARG;
    }
    char old_last[6];
    dom_apply_match(team, goals, assists, shots, possession, result, old_last, sizeof(old_last));
    jrn_record_match(context->journal, name, goals, assists, shots, possession,
                     result, old_last);
    snprintf(output, cap, "OK RECORD team=%s goals=%" PRId64 " points=%" PRId64
             " matches=%" PRId64, name, goals, team->points, team->matches);
    return ST_OK;
}

StatusCode ops_rollback(OpsContext *context, const Command *command, char *output, size_t cap) {
    const char *names[] = {"steps"};
    char detail[24] = "";
    if (exact((Command *)command, names, 1, detail, sizeof(detail)) != ST_OK) {
        snprintf(output, cap, "%s", detail);
        return ST_BAD_ARG;
    }
    int64_t steps = 0;
    if (lex_decode_int(lex_arg(command, "steps"), &steps) != ST_OK) {
        snprintf(output, cap, "steps");
        return ST_BAD_ARG;
    }
    if (steps < 1 || steps > 4096) {
        snprintf(output, cap, "steps");
        return ST_RANGE;
    }
    if (jrn_size(context->journal) == 0) {
        return ST_EMPTY;
    }
    int undone = jrn_rollback(context->journal, context->registry, (int)steps);
    snprintf(output, cap, "OK ROLLBACK requested=%" PRId64 " undone=%d journal=%d",
             steps, undone, jrn_size(context->journal));
    return ST_OK;
}
