#include "app.h"

static void set_output(char *output, size_t capacity, const char *text) {
    copy_field(output, capacity, text);
}

static int command_add(Store *store, History *history, int argc, char **argv,
                       char *output, size_t capacity) {
    if (!exact_args(argc, 4)) {
        set_output(output, capacity, "ERR ARGS");
        return 1;
    }
    if (!valid_id(argv[0])) {
        set_output(output, capacity, "ERR ID");
        return 1;
    }
    int severity = 0;
    if (!parse_int(argv[1], &severity, 1, 5)) {
        set_output(output, capacity, "ERR SEV_RANGE");
        return 1;
    }
    int confidence = 0;
    if (!parse_int(argv[2], &confidence, 0, 10000)) {
        set_output(output, capacity, "ERR CONF_RANGE");
        return 1;
    }
    if (store_find(store, argv[0]) != NULL) {
        set_output(output, capacity, "ERR DUP_ID");
        return 1;
    }
    if (store_full(store)) {
        set_output(output, capacity, "ERR CAPACITY");
        return 1;
    }
    Threat record;
    make_threat(&record, argv[0], severity, confidence, argv[3], 0);
    store_insert(store, &record);
    history_push(history, "ADD", &record);
    snprintf(output, capacity, "OK ADD %s", argv[0]);
    return 1;
}

static int command_update(Store *store, History *history, int argc, char **argv,
                          char *output, size_t capacity) {
    if (!exact_args(argc, 3)) {
        set_output(output, capacity, "ERR ARGS");
        return 1;
    }
    int severity = 0;
    if (!parse_int(argv[1], &severity, 1, 5)) {
        set_output(output, capacity, "ERR SEV_RANGE");
        return 1;
    }
    int confidence = 0;
    if (!parse_int(argv[2], &confidence, 0, 10000)) {
        set_output(output, capacity, "ERR CONF_RANGE");
        return 1;
    }
    Threat *record = store_find(store, argv[0]);
    if (record == NULL) {
        set_output(output, capacity, "ERR NOT_FOUND");
        return 1;
    }
    history_push(history, "UPDATE", record);
    record->severity = severity;
    record->confidence = confidence;
    snprintf(output, capacity, "OK UPDATE %s", argv[0]);
    return 1;
}

static int command_triage(Store *store, History *history, int argc, char **argv,
                          char *output, size_t capacity) {
    if (!exact_args(argc, 2)) {
        set_output(output, capacity, "ERR ARGS");
        return 1;
    }
    int status = parse_status(argv[1]);
    if (status < 0) {
        set_output(output, capacity, "ERR STATUS");
        return 1;
    }
    Threat *record = store_find(store, argv[0]);
    if (record == NULL) {
        set_output(output, capacity, "ERR NOT_FOUND");
        return 1;
    }
    if (record->status == status) {
        set_output(output, capacity, "ERR SAME_STATE");
        return 1;
    }
    history_push(history, "TRIAGE", record);
    record->status = status;
    snprintf(output, capacity, "OK TRIAGE %s %s", argv[0], argv[1]);
    return 1;
}

static int command_remove(Store *store, History *history, int argc, char **argv,
                          char *output, size_t capacity) {
    if (!exact_args(argc, 1)) {
        set_output(output, capacity, "ERR ARGS");
        return 1;
    }
    Threat *record = store_find(store, argv[0]);
    if (record == NULL) {
        set_output(output, capacity, "ERR NOT_FOUND");
        return 1;
    }
    history_push(history, "REMOVE", record);
    Threat discarded;
    store_remove(store, argv[0], &discarded);
    snprintf(output, capacity, "OK REMOVE %s", argv[0]);
    return 1;
}

static int command_undo(Store *store, History *history, int argc, char **argv,
                        char *output, size_t capacity) {
    (void)argv;
    if (!exact_args(argc, 0)) {
        set_output(output, capacity, "ERR ARGS");
        return 1;
    }
    if (history_empty(history)) {
        set_output(output, capacity, "ERR EMPTY_HISTORY");
        return 1;
    }
    char id[FIELD_MAX];
    if (!history_undo(store, history, id, FIELD_MAX)) {
        set_output(output, capacity, "ERR CAPACITY");
        return 1;
    }
    snprintf(output, capacity, "OK UNDO %s", id);
    return 1;
}

int mutations_dispatch(Store *store, History *history, const char *command,
                       int argc, char **argv, char *output, size_t capacity) {
    if (strcmp(command, "ADD") == 0) {
        return command_add(store, history, argc, argv, output, capacity);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return command_update(store, history, argc, argv, output, capacity);
    }
    if (strcmp(command, "TRIAGE") == 0) {
        return command_triage(store, history, argc, argv, output, capacity);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return command_remove(store, history, argc, argv, output, capacity);
    }
    if (strcmp(command, "UNDO") == 0) {
        return command_undo(store, history, argc, argv, output, capacity);
    }
    return 0;
}
