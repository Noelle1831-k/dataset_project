#include "app.h"

void cmd_add(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count < 5 || count > 6) {
        printf("ERR ARGS\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ARGS\n");
        return;
    }
    int root = 0;
    if (!parse_root(tokens[2], &root)) {
        printf("ERR ROOT\n");
        return;
    }
    char quality[QUAL_MAX];
    if (!parse_quality(tokens[3], quality)) {
        printf("ERR QUALITY\n");
        return;
    }
    int beats = 0;
    if (!parse_int(tokens[4], 1, 16, &beats)) {
        printf("ERR RANGE\n");
        return;
    }
    int velocity = 100;
    if (count == 6 && !parse_int(tokens[5], 1, 127, &velocity)) {
        printf("ERR RANGE\n");
        return;
    }
    if (store_index(store, tokens[1]) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    if (store_full(store)) {
        printf("ERR CAP\n");
        return;
    }
    hist_push(store);
    Step *slot = &store->steps[store->count];
    strcpy(slot->id, tokens[1]);
    slot->root = root;
    strcpy(slot->quality, quality);
    slot->beats = beats;
    slot->velocity = velocity;
    store->count += 1;
    printf("OK ADD %s %d\n", tokens[1], store->count - 1);
}

void cmd_set(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    Step *step = store_get(store, tokens[1]);
    if (step == NULL) {
        printf("ERR NOID\n");
        return;
    }
    int beats = 0;
    int velocity = 0;
    if (!parse_int(tokens[2], 1, 16, &beats) || !parse_int(tokens[3], 1, 127, &velocity)) {
        printf("ERR RANGE\n");
        return;
    }
    hist_push(store);
    step->beats = beats;
    step->velocity = velocity;
    printf("OK SET %s\n", tokens[1]);
}

void cmd_del(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    int index = store_index(store, tokens[1]);
    if (index < 0) {
        printf("ERR NOID\n");
        return;
    }
    hist_push(store);
    for (int pos = index; pos + 1 < store->count; pos += 1) {
        store->steps[pos] = store->steps[pos + 1];
    }
    store->count -= 1;
    printf("OK DEL %s %d\n", tokens[1], store->count);
}

void cmd_move(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    int index = store_index(store, tokens[1]);
    if (index < 0) {
        printf("ERR NOID\n");
        return;
    }
    int target = 0;
    if (!parse_int(tokens[2], 0, 63, &target)) {
        printf("ERR RANGE\n");
        return;
    }
    if (target >= store->count) {
        printf("ERR RANGE\n");
        return;
    }
    hist_push(store);
    Step moved = store->steps[index];
    if (index < target) {
        for (int pos = index; pos < target; pos += 1) {
            store->steps[pos] = store->steps[pos + 1];
        }
    } else {
        for (int pos = index; pos > target; pos -= 1) {
            store->steps[pos] = store->steps[pos - 1];
        }
    }
    store->steps[target] = moved;
    printf("OK MOVE %s %d\n", tokens[1], target);
}

void cmd_tempo(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    int bpm = 0;
    if (!parse_int(tokens[1], 40, 300, &bpm)) {
        printf("ERR RANGE\n");
        return;
    }
    hist_push(store);
    store->bpm = bpm;
    printf("OK TEMPO %d\n", bpm);
}

void cmd_transpose(Store *store, char tokens[][TOKEN_MAX], int count) {
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    int delta = 0;
    if (!parse_int(tokens[1], -24, 24, &delta)) {
        printf("ERR RANGE\n");
        return;
    }
    hist_push(store);
    int shift = (store->shift + delta) % 12;
    if (shift < 0) {
        shift += 12;
    }
    store->shift = shift;
    printf("OK TRANSPOSE %d\n", store->shift);
}
