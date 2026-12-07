#include "app.h"

void store_init(Store *store) {
    store->cards = (Card *)malloc(sizeof(Card) * (size_t)MAX_CARDS);
    store->count = 0;
}

void store_free(Store *store) {
    if (store->cards != NULL) {
        free(store->cards);
        store->cards = NULL;
    }
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_index_of(const Store *store, const char *cid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->cards[i].cid, cid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Card *store_find(Store *store, const char *cid) {
    int idx = store_index_of(store, cid);
    if (idx < 0) {
        return NULL;
    }
    return &store->cards[idx];
}

bool store_insert(Store *store, const Card *card) {
    if (store->cards == NULL) {
        return false;
    }
    if (store->count >= MAX_CARDS) {
        return false;
    }
    store->cards[store->count] = *card;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, const char *cid) {
    int idx = store_index_of(store, cid);
    if (idx < 0) {
        return false;
    }
    int i = idx;
    while (i + 1 < store->count) {
        store->cards[i] = store->cards[i + 1];
        i += 1;
    }
    store->count -= 1;
    return true;
}

int card_density(const Card *card) {
    if (card->minutes <= 0) {
        return 0;
    }
    return card->score * 1000 / card->minutes;
}
