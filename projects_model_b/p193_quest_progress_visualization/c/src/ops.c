#include "common.h"

static void engine_payload(const Engine *engine, State *state)
{
    state->registry = engine->registry;
    state->xp = engine->xp;
    state->revision = engine->revision;
}

static bool engine_commit(Engine *engine)
{
    if (!jrn_can_capture(&engine->journal)) {
        return false;
    }
    engine->revision++;
    State state;
    engine_payload(engine, &state);
    return jrn_capture(&engine->journal, &state) == ST_OK;
}

void ops_init(Engine *engine)
{
    reg_init(&engine->registry);
    engine->xp = 0;
    engine->revision = 0;
    State initial;
    engine_payload(engine, &initial);
    jrn_init(&engine->journal, &initial);
}

void ops_register(Engine *engine, const char *id, int64_t reward,
                  const int64_t *targets, int target_count)
{
    if (reg_find(&engine->registry, id) != NULL) {
        met_error(ST_DUPLICATE);
        return;
    }
    if (reg_size(&engine->registry) >= QUEST_MAX) {
        met_error(ST_FULL);
        return;
    }
    if (!jrn_can_capture(&engine->journal)) {
        met_error(ST_FULL);
        return;
    }
    Quest quest;
    StatusCode status = dom_build_quest(&quest, id, reward, targets, target_count);
    if (status != ST_OK) {
        met_error(status);
        return;
    }
    status = reg_add(&engine->registry, &quest);
    if (status != ST_OK) {
        met_error(status);
        return;
    }
    engine_commit(engine);
    printf("OK REGISTER id=%s objectives=%d reward=%" PRId64 "\n",
           id, target_count, reward);
}

void ops_advance(Engine *engine, const char *id, int objective_no, int64_t amount)
{
    Quest *quest = reg_find(&engine->registry, id);
    if (quest == NULL) {
        met_error(ST_NOT_FOUND);
        return;
    }
    if (objective_no < 1 || objective_no > quest->objective_count ||
        amount < 1 || amount > AMOUNT_MAX) {
        met_error(ST_BAD_ARG);
        return;
    }
    if (!jrn_can_capture(&engine->journal)) {
        met_error(ST_FULL);
        return;
    }
    int old_status = quest->status;
    int index = objective_no - 1;
    int64_t applied = 0;
    StatusCode status = dom_validate_progress(quest, index, amount, &applied);
    if (status != ST_OK) {
        met_error(status);
        return;
    }
    quest->progress[index] += applied;
    dom_refresh_status(quest);
    engine_commit(engine);
    printf("OK ADVANCE id=%s obj=%d progress=%" PRId64 " target=%" PRId64
           " percent=%" PRId64 " status=%s\n",
           id, objective_no, quest->progress[index], quest->target[index],
           dom_percent_bps(quest), quest->status == QS_READY ? "READY" : "ACTIVE");
    if (old_status == QS_ACTIVE && quest->status == QS_READY) {
        printf("ALERT READY id=%s\n", id);
    }
}

void ops_complete(Engine *engine, const char *id)
{
    Quest *quest = reg_find(&engine->registry, id);
    if (quest == NULL) {
        met_error(ST_NOT_FOUND);
        return;
    }
    if (quest->status != QS_READY) {
        met_error(ST_STATE);
        return;
    }
    if (!jrn_can_capture(&engine->journal)) {
        met_error(ST_FULL);
        return;
    }
    quest->status = QS_COMPLETED;
    engine->xp += quest->reward;
    engine_commit(engine);
    printf("OK COMPLETE id=%s earned=%" PRId64 " total=%" PRId64 "\n",
           id, quest->reward, engine->xp);
}

void ops_rollback(Engine *engine, int64_t steps)
{
    if (steps < 1 || steps > ROLLBACK_MAX) {
        met_error(ST_BAD_ARG);
        return;
    }
    if (engine->revision == 0) {
        met_error(ST_EMPTY);
        return;
    }
    int64_t actual = steps < engine->revision ? steps : engine->revision;
    int64_t target = engine->revision - actual;
    State state;
    StatusCode status = jrn_restore(&engine->journal, target, &state);
    if (status != ST_OK) {
        met_error(status);
        return;
    }
    engine->registry = state.registry;
    engine->xp = state.xp;
    engine->revision = state.revision;
    jrn_truncate(&engine->journal, target);
    printf("OK ROLLBACK rev=%" PRId64 " undone=%" PRId64 "\n",
           engine->revision, actual);
}
