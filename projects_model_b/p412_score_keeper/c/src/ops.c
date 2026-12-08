#include "common.h"

void ops_register(OpsContext *ctx, const Args *args, LineBuffer *out) {
    const char *required[] = {"team"};
    if (!args_shape(args, required, 1)) {
        lb_add(out, "ERR ARG");
        return;
    }
    Team team;
    if (!dom_make_team(args_get(args, "team"), &team)) {
        lb_add(out, "ERR ARG");
        return;
    }
    StatusCode status = reg_add(ctx->registry, &team);
    if (status == ST_LIMIT) {
        lb_add(out, "ERR LIMIT");
        return;
    }
    if (status != ST_OK) {
        lb_add(out, "ERR DOMAIN");
        return;
    }
    lb_add(out, "OK REGISTER team=%s", team.team);
}

void ops_update(OpsContext *ctx, const Args *args, LineBuffer *out) {
    const char *required[] = {"team", "delta", "ticks"};
    if (!args_shape(args, required, 3)) {
        lb_add(out, "ERR ARG");
        return;
    }
    const char *team_id = args_get(args, "team");
    Team probe;
    if (!dom_make_team(team_id, &probe)) {
        lb_add(out, "ERR ARG");
        return;
    }
    int64_t delta = 0;
    int64_t ticks = 0;
    if (!lex_parse_int(args_get(args, "delta"), -MAX_DELTA, MAX_DELTA, &delta) ||
        !lex_parse_int(args_get(args, "ticks"), 0, MAX_TICK_STEP, &ticks)) {
        lb_add(out, "ERR ARG");
        return;
    }
    Team *team = reg_get(ctx->registry, team_id);
    if (team == NULL) {
        lb_add(out, "ERR NOT_FOUND team=%s", team_id);
        return;
    }
    if (!jrn_has_capacity(ctx->journal)) {
        lb_add(out, "ERR LIMIT");
        return;
    }
    Snapshot snapshot = jrn_capture(team);
    StatusCode status = dom_apply_update(team, delta, ticks);
    if (status != ST_OK) {
        lb_add(out, "ERR DOMAIN");
        return;
    }
    jrn_append(ctx->journal, &snapshot);
    lb_add(out, "OK UPDATE team=%s score=%" PRId64 " ticks=%" PRId64,
           team_id, team->score, team->ticks);
}

void ops_rollback(OpsContext *ctx, const Args *args, LineBuffer *out) {
    const char *required[] = {"steps"};
    if (!args_shape(args, required, 1)) {
        lb_add(out, "ERR ARG");
        return;
    }
    int64_t steps = 0;
    if (!lex_parse_int(args_get(args, "steps"), 0, MAX_STEPS, &steps)) {
        lb_add(out, "ERR ARG");
        return;
    }
    int64_t count = 0;
    StatusCode status = jrn_rollback(ctx->journal, ctx->registry, steps, &count);
    if (status != ST_OK) {
        lb_add(out, "ERR EMPTY history=%" PRId64, count);
        return;
    }
    lb_add(out, "OK ROLLBACK restored=%" PRId64 " history=%d",
           count, jrn_history(ctx->journal));
}
