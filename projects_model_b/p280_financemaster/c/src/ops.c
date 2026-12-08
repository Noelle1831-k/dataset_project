#include "common.h"

void ops_init_engine(Engine *engine)
{
    memset(engine, 0, sizeof(*engine));
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_init(Engine *engine, int64_t cash, int64_t revenue, int64_t opex)
{
    if (engine->ready) {
        return ST_ALREADY_INIT;
    }
    if (cash < 0 || cash > MONEY_MAX || revenue < 0 || revenue > REV_MAX) {
        return ST_BAD_ARG;
    }
    if (opex < 0 || opex > MONEY_MAX) {
        return ST_BAD_ARG;
    }
    dom_create(&engine->company, cash, revenue, opex);
    engine->ready = true;
    return ST_OK;
}

StatusCode ops_act(Engine *engine, const char *kind_text, int64_t amount)
{
    ActionKind kind;
    if (!engine->ready) {
        return ST_NOT_INIT;
    }
    if (engine->company.bankrupt) {
        return ST_BANKRUPT;
    }
    if (!dom_kind_of(kind_text, &kind)) {
        return ST_UNKNOWN_KIND;
    }
    if (dom_validate(&engine->company, kind, amount) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_count(&engine->registry) >= MAX_ACTIONS) {
        return ST_BAD_ARG;
    }
    if (!jrn_record(&engine->journal, &engine->company)) {
        return ST_BAD_ARG;
    }
    int64_t committed_turn = engine->company.turn;
    dom_apply(&engine->company, kind, amount);
    engine->company.turn++;
    Action *action = reg_add(&engine->registry, kind, amount, committed_turn);
    if (action == NULL) {
        return ST_BAD_ARG;
    }
    engine->last_action_id = action->id;
    return ST_OK;
}

StatusCode ops_step(Engine *engine, int64_t count)
{
    if (!engine->ready) {
        return ST_NOT_INIT;
    }
    if (engine->company.bankrupt) {
        return ST_BANKRUPT;
    }
    if (count < 1 || count > STEP_MAX) {
        return ST_BAD_ARG;
    }
    for (int64_t index = 0; index < count; index++) {
        engine->company.cash += dom_profit_rate(&engine->company);
        engine->company.turn++;
        if (engine->company.cash < 0) {
            engine->company.bankrupt = true;
            break;
        }
    }
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, int64_t count)
{
    Company restored;
    if (!engine->ready) {
        return ST_NOT_INIT;
    }
    if (count < 1 || count > UNDO_MAX) {
        return ST_BAD_ARG;
    }
    if (engine->journal.depth == 0) {
        return ST_EMPTY;
    }
    if (!jrn_can_undo(&engine->journal, (size_t)count)
        || reg_active_count(&engine->registry) < (size_t)count) {
        return ST_NOT_FOUND;
    }
    if (reg_void_last(&engine->registry, (size_t)count) < 0) {
        return ST_NOT_FOUND;
    }
    if (!jrn_rollback(&engine->journal, (size_t)count, &restored)) {
        return ST_NOT_FOUND;
    }
    engine->company = restored;
    engine->last_reverted = count;
    return ST_OK;
}

StatusCode ops_report(Engine *engine)
{
    const Company *company;
    if (!engine->ready) {
        return ST_NOT_INIT;
    }
    company = &engine->company;
    engine->alerts[0] = '\0';
    engine->alert_count = 0;
    if (company->price_bp > 12000) {
        snprintf(engine->alerts + strlen(engine->alerts),
                 sizeof(engine->alerts) - strlen(engine->alerts),
                 "%sPRICE_HIGH", engine->alert_count ? "," : "");
        engine->alert_count++;
    }
    if (company->market_bp < 8000) {
        snprintf(engine->alerts + strlen(engine->alerts),
                 sizeof(engine->alerts) - strlen(engine->alerts),
                 "%sMARKET_WEAK", engine->alert_count ? "," : "");
        engine->alert_count++;
    }
    if (company->opex > company->revenue) {
        snprintf(engine->alerts + strlen(engine->alerts),
                 sizeof(engine->alerts) - strlen(engine->alerts),
                 "%sCOST_HEAVY", engine->alert_count ? "," : "");
        engine->alert_count++;
    }
    return ST_OK;
}
