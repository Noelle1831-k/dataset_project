#include "app.h"

const char *condition_from_args(char **args, int nargs, Condition *out) {
    const char *error = NULL;
    char *symptom_ptrs[MAX_SYMPTOMS];
    int severity = 0;
    int cost = 0;
    int count = 0;
    int index = 0;
    condition_clear(out);
    if (nargs != 5) {
        return "SYNTAX";
    }
    error = parse_word(args[0], out->cond_id);
    if (error != NULL) {
        return error;
    }
    error = parse_word(args[1], out->name);
    if (error != NULL) {
        return error;
    }
    error = parse_severity(args[2], &severity);
    if (error != NULL) {
        return error;
    }
    error = parse_cost(args[3], &cost);
    if (error != NULL) {
        return error;
    }
    for (index = 0; index < MAX_SYMPTOMS; index += 1) {
        symptom_ptrs[index] = out->symptoms[index];
    }
    error = parse_csv(args[4], symptom_ptrs, &count);
    if (error != NULL) {
        return error;
    }
    out->severity = severity;
    out->cost = cost;
    out->symptom_count = count;
    return NULL;
}

const char *cmd_add(Store *store, History *history, char **args, int nargs) {
    Condition condition;
    const char *error = condition_from_args(args, nargs, &condition);
    if (error != NULL) {
        return error;
    }
    if (store_get(store, condition.cond_id) != NULL) {
        return "DUP_ID";
    }
    store_put(store, &condition);
    history_record(history, "ADD", condition.cond_id, NULL);
    printf("OK ADD %s\n", condition.cond_id);
    return NULL;
}

const char *cmd_update(Store *store, History *history, char **args, int nargs) {
    Condition condition;
    Condition before;
    Condition *current = NULL;
    const char *error = condition_from_args(args, nargs, &condition);
    if (error != NULL) {
        return error;
    }
    current = store_get(store, condition.cond_id);
    if (current == NULL) {
        return "NOT_FOUND";
    }
    before = *current;
    store_put(store, &condition);
    history_record(history, "UPDATE", condition.cond_id, &before);
    printf("OK UPDATE %s\n", condition.cond_id);
    return NULL;
}

const char *cmd_delete(Store *store, History *history, char **args, int nargs) {
    char cond_id[MAX_WORD];
    Condition before;
    Condition *current = NULL;
    const char *error = NULL;
    condition_clear(&before);
    if (nargs != 1) {
        return "SYNTAX";
    }
    error = parse_word(args[0], cond_id);
    if (error != NULL) {
        return error;
    }
    current = store_get(store, cond_id);
    if (current == NULL) {
        return "NOT_FOUND";
    }
    before = *current;
    store_delete(store, cond_id);
    history_record(history, "DEL", cond_id, &before);
    printf("OK DEL %s\n", cond_id);
    return NULL;
}

const char *cmd_analyze(Store *store, History *history, char **args, int nargs) {
    CaseRecord item;
    char *symptom_ptrs[MAX_SYMPTOMS];
    Ranked ranked[MAX_CANDIDATES];
    const char *error = NULL;
    int count = 0;
    int found = 0;
    int index = 0;
    case_clear(&item);
    if (nargs != 2) {
        return "SYNTAX";
    }
    error = parse_word(args[0], item.patient);
    if (error != NULL) {
        return error;
    }
    for (index = 0; index < MAX_SYMPTOMS; index += 1) {
        symptom_ptrs[index] = item.symptoms[index];
    }
    error = parse_csv(args[1], symptom_ptrs, &count);
    if (error != NULL) {
        return error;
    }
    item.symptom_count = count;
    found = rank_conditions(store, symptom_ptrs, count, ranked);
    store_next_case_id(store, item.case_id);
    item.match_count = found;
    for (index = 0; index < found; index += 1) {
        snprintf(item.matches[index].cond_id, MAX_WORD, "%s",
                 ranked[index].condition->cond_id);
        item.matches[index].score = ranked[index].match;
    }
    store_add_case(store, &item);
    history_record(history, "ANALYZE", item.case_id, NULL);
    printf("CASE %s %s %d\n", item.case_id, item.patient, item.symptom_count);
    if (found == 0) {
        printf("NONE\n");
    }
    for (index = 0; index < found; index += 1) {
        const Condition *condition = ranked[index].condition;
        printf("MATCH %s %s %d %d %d\n", condition->cond_id, condition->name,
               ranked[index].match, condition->severity, condition->cost);
    }
    return NULL;
}
