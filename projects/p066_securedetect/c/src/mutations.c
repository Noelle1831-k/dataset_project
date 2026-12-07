#include "app.h"

static void copy_text(char *dest, size_t size, const char *src) {
    snprintf(dest, size, "%s", src);
}

void apply_add(Store *store, History *history, char **args, int argc) {
    if (argc != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *aid = args[0];
    const char *atype = args[1];
    if (!valid_id(aid)) {
        printf("ERR ID\n");
        return;
    }
    if (!valid_type(atype)) {
        printf("ERR TYPE\n");
        return;
    }
    int severity = 0;
    if (!parse_int(args[2], &severity)) {
        printf("ERR ARG\n");
        return;
    }
    int score = 0;
    if (!parse_int(args[4], &score)) {
        printf("ERR ARG\n");
        return;
    }
    if (!severity_in_range(severity) || !score_in_range(score)) {
        printf("ERR RANGE\n");
        return;
    }
    if (store_find(store, aid) >= 0) {
        printf("ERR EXISTS\n");
        return;
    }
    if (store_is_full(store)) {
        printf("ERR CAPACITY\n");
        return;
    }
    Alert alert;
    memset(&alert, 0, sizeof(alert));
    copy_text(alert.aid, ID_LEN, aid);
    copy_text(alert.atype, TYPE_LEN, atype);
    alert.severity = severity;
    copy_text(alert.src, SRC_LEN, args[3]);
    alert.score = score;
    copy_text(alert.status, STATUS_LEN, "ACTIVE");
    if (!store_put(store, &alert)) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_record(history, "ADD", aid, NULL, 0, 0);
    printf("OK ADD %s\n", aid);
}

void apply_update(Store *store, History *history, char **args, int argc) {
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *aid = args[0];
    if (!valid_id(aid)) {
        printf("ERR ID\n");
        return;
    }
    int index = store_find(store, aid);
    if (index < 0) {
        printf("ERR MISSING\n");
        return;
    }
    int severity = 0;
    int score = 0;
    if (!parse_int(args[1], &severity) || !parse_int(args[2], &score)) {
        printf("ERR ARG\n");
        return;
    }
    if (!severity_in_range(severity) || !score_in_range(score)) {
        printf("ERR RANGE\n");
        return;
    }
    Alert *alert = &store->items[index];
    history_record(history, "UPDATE", aid, alert, alert->severity, alert->score);
    alert->severity = severity;
    alert->score = score;
    printf("OK UPDATE %s\n", aid);
}

void apply_mitigate(Store *store, History *history, char **args, int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *aid = args[0];
    if (!valid_id(aid)) {
        printf("ERR ID\n");
        return;
    }
    int index = store_find(store, aid);
    if (index < 0) {
        printf("ERR MISSING\n");
        return;
    }
    if (strcmp(store->items[index].status, "ACTIVE") != 0) {
        printf("ERR ALREADY\n");
        return;
    }
    copy_text(store->items[index].status, STATUS_LEN, "MITIGATED");
    history_record(history, "MITIGATE", aid, NULL, 0, 0);
    printf("OK MITIGATE %s\n", aid);
}

void apply_delete(Store *store, History *history, char **args, int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *aid = args[0];
    if (!valid_id(aid)) {
        printf("ERR ID\n");
        return;
    }
    int index = store_find(store, aid);
    if (index < 0) {
        printf("ERR MISSING\n");
        return;
    }
    Alert saved = store->items[index];
    store_remove_at(store, index);
    history_record(history, "DEL", aid, &saved, saved.severity, saved.score);
    printf("OK DEL %s\n", aid);
}
