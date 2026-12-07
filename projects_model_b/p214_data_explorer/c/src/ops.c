#include "common.h"

static const char *ops_validate_observation(const char *dataset_id, const char *key,
                                             const char *raw_value, const char *tag,
                                             int64_t *value) {
    if (!lex_valid_id(dataset_id, MAX_ID)) {
        return "ID";
    }
    if (!lex_valid_id(key, MAX_ID)) {
        return "KEY";
    }
    if (!lex_valid_id(tag, MAX_ID)) {
        return "TAG";
    }
    if (!lex_parse_int(raw_value, value)) {
        return "NUMBER";
    }
    return NULL;
}

static void ops_error(Output *out, const char *code) {
    out_push(out, "ERR %s", code);
}

StatusCode ops_register(Registry *registry, Journal *journal, char **args,
                        int argc, Output *out) {
    if (argc != 2) {
        ops_error(out, "ARGS");
        return ST_BAD_ARG;
    }
    const char *dataset_id = args[0];
    const char *name = args[1];
    if (!lex_valid_id(dataset_id, MAX_ID)) {
        ops_error(out, "ID");
        return ST_BAD_ARG;
    }
    if (!lex_valid_name(name)) {
        ops_error(out, "NAME");
        return ST_BAD_ARG;
    }
    if (reg_get(registry, dataset_id) != NULL) {
        ops_error(out, "DUP_ID");
        return ST_BAD_ARG;
    }
    if (!reg_create(registry, dataset_id, name)) {
        ops_error(out, "LIMIT");
        return ST_BAD_ARG;
    }
    if (!jrn_record_register(journal, dataset_id)) {
        reg_remove(registry, dataset_id);
        ops_error(out, "INTERNAL");
        return ST_INTERNAL;
    }
    out_push(out, "OK REGISTER %s %d", dataset_id, reg_dataset_count(registry));
    return ST_OK;
}

StatusCode ops_append(Registry *registry, Journal *journal, char **args,
                      int argc, Output *out) {
    if (argc != 4) {
        ops_error(out, "ARGS");
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    const char *error = ops_validate_observation(
        args[0], args[1], args[2], args[3], &value);
    if (error != NULL) {
        ops_error(out, error);
        return ST_BAD_ARG;
    }
    Dataset *dataset = reg_get(registry, args[0]);
    if (dataset == NULL) {
        ops_error(out, "NO_DATASET");
        return ST_NOT_FOUND;
    }
    if (dom_get(dataset, args[1]) != NULL) {
        ops_error(out, "DUP_KEY");
        return ST_BAD_ARG;
    }
    Observation observation;
    dom_build_observation(&observation, args[1], value, args[3]);
    if (!dom_put(dataset, &observation)) {
        ops_error(out, "LIMIT");
        return ST_EMPTY;
    }
    if (!jrn_record_append(journal, args[0], args[1])) {
        Observation removed;
        dom_discard(dataset, args[1], &removed);
        ops_error(out, "INTERNAL");
        return ST_INTERNAL;
    }
    out_push(out, "OK APPEND %s %s %d", args[0], args[1], dataset->count);
    if (dom_alert_for(value)) {
        out_push(out, "ALERT MAGNITUDE %s %s", args[0], args[1]);
    }
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, char **args,
                      int argc, Output *out) {
    if (argc != 4) {
        ops_error(out, "ARGS");
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    const char *error = ops_validate_observation(
        args[0], args[1], args[2], args[3], &value);
    if (error != NULL) {
        ops_error(out, error);
        return ST_BAD_ARG;
    }
    Dataset *dataset = reg_get(registry, args[0]);
    if (dataset == NULL) {
        ops_error(out, "NO_DATASET");
        return ST_NOT_FOUND;
    }
    Observation *observation = dom_get(dataset, args[1]);
    if (observation == NULL) {
        ops_error(out, "NO_KEY");
        return ST_NOT_FOUND;
    }
    if (!jrn_record_update(journal, args[0], args[1],
                           observation->value, observation->tag)) {
        ops_error(out, "INTERNAL");
        return ST_INTERNAL;
    }
    observation->value = value;
    snprintf(observation->tag, sizeof(observation->tag), "%s", args[3]);
    out_push(out, "OK UPDATE %s %s %d", args[0], args[1], dataset->count);
    if (dom_alert_for(value)) {
        out_push(out, "ALERT MAGNITUDE %s %s", args[0], args[1]);
    }
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, char **args,
                      int argc, Output *out) {
    if (argc != 2) {
        ops_error(out, "ARGS");
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(args[0], MAX_ID)) {
        ops_error(out, "ID");
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(args[1], MAX_ID)) {
        ops_error(out, "KEY");
        return ST_BAD_ARG;
    }
    Dataset *dataset = reg_get(registry, args[0]);
    if (dataset == NULL) {
        ops_error(out, "NO_DATASET");
        return ST_NOT_FOUND;
    }
    Observation removed;
    if (!dom_discard(dataset, args[1], &removed)) {
        ops_error(out, "NO_KEY");
        return ST_NOT_FOUND;
    }
    if (!jrn_record_remove(journal, args[0], args[1],
                           removed.value, removed.tag)) {
        dom_put(dataset, &removed);
        ops_error(out, "INTERNAL");
        return ST_INTERNAL;
    }
    out_push(out, "OK REMOVE %s %s %d", args[0], args[1], dataset->count);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, char **args,
                        int argc, Output *out) {
    if (argc != 1) {
        ops_error(out, "ARGS");
        return ST_BAD_ARG;
    }
    const char *raw_steps = args[0];
    if (!lex_digits_only(raw_steps)) {
        ops_error(out, "NUMBER");
        return ST_BAD_ARG;
    }
    if (strlen(raw_steps) > 5) {
        ops_error(out, "RANGE");
        return ST_BAD_ARG;
    }
    int64_t steps = 0;
    for (size_t i = 0; raw_steps[i] != '\0'; i += 1) {
        steps = steps * 10 + (int64_t)(raw_steps[i] - '0');
    }
    if (steps < 1 || steps > MAX_STEPS) {
        ops_error(out, "RANGE");
        return ST_BAD_ARG;
    }
    int applied = 0;
    while (applied < steps && jrn_size(journal) > 0) {
        JournalEntry entry = jrn_pop_last(journal);
        if (jrn_apply_undo(&entry, registry)) {
            applied += 1;
        } else {
            break;
        }
    }
    out_push(out, "OK ROLLBACK %d", applied);
    return ST_OK;
}
