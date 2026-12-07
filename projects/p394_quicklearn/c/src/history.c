#include "app.h"

void history_init(History *hist) {
    memset(hist, 0, sizeof(*hist));
    hist->count = 0;
}

void history_free(History *hist) {
    int i = 0;
    while (i < HISTORY_LIMIT) {
        if (hist->frames[i].cards != NULL) {
            free(hist->frames[i].cards);
            hist->frames[i].cards = NULL;
        }
        hist->frames[i].count = 0;
        i += 1;
    }
    hist->count = 0;
}

void history_push(History *hist, const Store *store) {
    if (hist->count >= HISTORY_LIMIT) {
        free(hist->frames[0].cards);
        int i = 1;
        while (i < HISTORY_LIMIT) {
            hist->frames[i - 1] = hist->frames[i];
            i += 1;
        }
        hist->frames[HISTORY_LIMIT - 1].cards = NULL;
        hist->frames[HISTORY_LIMIT - 1].count = 0;
        hist->count = HISTORY_LIMIT - 1;
    }
    Store *frame = &hist->frames[hist->count];
    if (frame->cards == NULL) {
        frame->cards = (Card *)malloc(sizeof(Card) * (size_t)MAX_CARDS);
        if (frame->cards == NULL) {
            return;
        }
    }
    if (store->count > 0) {
        memcpy(frame->cards, store->cards,
               sizeof(Card) * (size_t)store->count);
    }
    frame->count = store->count;
    hist->count += 1;
}

bool history_pop(History *hist, Store *store) {
    if (hist->count == 0) {
        return false;
    }
    hist->count -= 1;
    Store *frame = &hist->frames[hist->count];
    if (store->cards == NULL) {
        return false;
    }
    if (frame->count > 0) {
        memcpy(store->cards, frame->cards,
               sizeof(Card) * (size_t)frame->count);
    }
    store->count = frame->count;
    free(frame->cards);
    frame->cards = NULL;
    frame->count = 0;
    return true;
}

void cmd_undo(Store *store, History *hist, char *tokens[], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!history_pop(hist, store)) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("OK UNDO %d\n", store_count(store));
}
