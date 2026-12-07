#include "common.h"
void ops_init(OperationEngine *engine) {
    reg_init(&engine->reg);
    jrn_init(&engine->jrn);
}
OpResult ops_register(OperationEngine *engine, const char *name, char **raw, int raw_count) {
    Dataset dataset;
    State state;
    OpResult result = {ST_BAD_ARG, ""};
    if (!dom_build_dataset(name, raw, raw_count, &dataset)) {
        return result;
    }
    if (!reg_add(&engine->reg, &dataset)) {
        result.status = ST_EXISTS;
        return result;
    }
    reg_export(&engine->reg, &state);
    jrn_record(&engine->jrn, "REGISTER", &state);
    result.status = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK REGISTER %s n=%d", name, dataset.count);
    return result;
}
OpResult ops_update(OperationEngine *engine, const char *name, char **raw, int raw_count) {
    Dataset dataset;
    State state;
    OpResult result = {ST_BAD_ARG, ""};
    if (!dom_build_dataset(name, raw, raw_count, &dataset)) {
        return result;
    }
    if (!reg_update(&engine->reg, &dataset)) {
        result.status = ST_NOT_FOUND;
        return result;
    }
    reg_export(&engine->reg, &state);
    jrn_record(&engine->jrn, "UPDATE", &state);
    result.status = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK UPDATE %s n=%d", name, dataset.count);
    return result;
}
OpResult ops_remove(OperationEngine *engine, const char *name) {
    State state;
    OpResult result = {ST_NOT_FOUND, ""};
    if (!reg_remove(&engine->reg, name)) {
        return result;
    }
    reg_export(&engine->reg, &state);
    jrn_record(&engine->jrn, "REMOVE", &state);
    result.status = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK REMOVE %s", name);
    return result;
}
OpResult ops_rollback(OperationEngine *engine, int steps) {
    State *restored = NULL;
    int version = 0;
    OpResult result = {ST_RANGE, ""};
    StatusCode status = jrn_rollback(&engine->jrn, steps, &restored, &version);
    if (status != ST_OK) {
        return result;
    }
    reg_restore(&engine->reg, restored);
    result.status = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK ROLLBACK %d version=%d datasets=%d",
             steps, version, reg_count(&engine->reg));
    return result;
}
