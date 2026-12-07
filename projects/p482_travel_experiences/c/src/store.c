#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(Store));
    store->next_book = 1;
}

Experience *store_find(Store *store, const char *eid) {
    for (int i = 0; i < store->exp_count; i += 1) {
        Experience *exp = &store->exps[i];
        if (exp->active && strcmp(exp->eid, eid) == 0) {
            return exp;
        }
    }
    return NULL;
}

Booking *store_find_booking(Store *store, const char *bid) {
    for (int i = 0; i < store->book_count; i += 1) {
        Booking *book = &store->books[i];
        if (book->active && strcmp(book->bid, bid) == 0) {
            return book;
        }
    }
    return NULL;
}

Booking *store_find_booking_any(Store *store, const char *bid) {
    for (int i = 0; i < store->book_count; i += 1) {
        if (strcmp(store->books[i].bid, bid) == 0) {
            return &store->books[i];
        }
    }
    return NULL;
}

int store_free_exp_slot(const Store *store) {
    for (int i = 0; i < store->exp_count; i += 1) {
        if (!store->exps[i].active) {
            return i;
        }
    }
    if (store->exp_count < MAX_EXP) {
        return store->exp_count;
    }
    return -1;
}

int store_put(Store *store, const Experience *exp) {
    int slot = store_free_exp_slot(store);
    if (slot < 0) {
        return 0;
    }
    store->exps[slot] = *exp;
    if (slot == store->exp_count) {
        store->exp_count += 1;
    }
    return 1;
}

int store_add_booking(Store *store, const Booking *book) {
    if (store->book_count >= MAX_BOOK) {
        return 0;
    }
    store->books[store->book_count] = *book;
    store->book_count += 1;
    return 1;
}

void history_init(History *hist) {
    hist->count = 0;
}

void history_push(History *hist, const UndoRec *rec) {
    if (hist->count >= MAX_HIST) {
        memmove(&hist->items[0], &hist->items[1],
                (size_t)(MAX_HIST - 1) * sizeof(UndoRec));
        hist->count = MAX_HIST - 1;
    }
    hist->items[hist->count] = *rec;
    hist->count += 1;
}

int history_pop(History *hist, UndoRec *out) {
    if (hist->count <= 0) {
        return 0;
    }
    hist->count -= 1;
    *out = hist->items[hist->count];
    return 1;
}
