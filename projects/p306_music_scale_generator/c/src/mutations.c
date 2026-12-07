#include "app.h"

void cmd_define(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    const char *scale_id = tokens[1];
    if (!valid_id(scale_id)) {
        printf("ERR ID\n");
        return;
    }
    long long root = 0;
    if (!parse_int(tokens[2], &root)) {
        printf("ERR ARG\n");
        return;
    }
    if (root < ROOT_MIN || root > ROOT_MAX) {
        printf("ERR ARG\n");
        return;
    }
    int pattern[PATTERN_MAX_DEGREES];
    int degrees = 0;
    if (!parse_pattern(tokens[3], pattern, &degrees)) {
        printf("ERR PATTERN\n");
        return;
    }
    if (store_find(store, scale_id) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    Scale scale;
    memset(&scale, 0, sizeof(scale));
    strncpy(scale.scale_id, scale_id, sizeof(scale.scale_id) - 1);
    scale.root = (int)root;
    scale.degrees = degrees;
    for (int index = 0; index < degrees; index += 1) {
        scale.pattern[index] = pattern[index];
    }
    store_put(store, &scale);
    history_record_create(history, scale_id);
    printf("OK DEFINE %s %d %d\n", scale_id, degrees, pattern[degrees - 1]);
}

void cmd_update(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    const char *scale_id = tokens[1];
    if (!valid_id(scale_id)) {
        printf("ERR ID\n");
        return;
    }
    long long root = 0;
    if (!parse_int(tokens[2], &root)) {
        printf("ERR ARG\n");
        return;
    }
    if (root < ROOT_MIN || root > ROOT_MAX) {
        printf("ERR ARG\n");
        return;
    }
    int pattern[PATTERN_MAX_DEGREES];
    int degrees = 0;
    if (!parse_pattern(tokens[3], pattern, &degrees)) {
        printf("ERR PATTERN\n");
        return;
    }
    int found = store_find(store, scale_id);
    if (found < 0) {
        printf("ERR NOENT\n");
        return;
    }
    history_record_update(history, scale_id, &store->items[found]);
    store->items[found].root = (int)root;
    store->items[found].degrees = degrees;
    for (int index = 0; index < degrees; index += 1) {
        store->items[found].pattern[index] = pattern[index];
    }
    printf("OK UPDATE %s %d %d\n", scale_id, degrees, pattern[degrees - 1]);
}

void cmd_delete(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    const char *scale_id = tokens[1];
    if (!valid_id(scale_id)) {
        printf("ERR ID\n");
        return;
    }
    int found = store_find(store, scale_id);
    if (found < 0) {
        printf("ERR NOENT\n");
        return;
    }
    history_record_delete(history, scale_id, &store->items[found]);
    if (store_remove(store, scale_id)) {
        printf("OK DELETE %s\n", scale_id);
    }
}
