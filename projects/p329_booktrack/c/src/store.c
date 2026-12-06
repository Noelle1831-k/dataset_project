#include "app.h"

void book_init(Book *book, const char *id, const char *title, int total,
               const char *genre, int priority) {
    book->id = string_duplicate(id);
    book->title = string_duplicate(title);
    book->genre = string_duplicate(genre);
    book->total = total;
    book->priority = priority;
    book->pages_read = 0;
}

void book_copy(Book *destination, const Book *source) {
    book_init(destination, source->id, source->title, source->total,
              source->genre, source->priority);
    destination->pages_read = source->pages_read;
}

void book_free(Book *book) {
    free(book->id);
    free(book->title);
    free(book->genre);
    book->id = NULL;
    book->title = NULL;
    book->genre = NULL;
}

int book_status(const Book *book) {
    if (book->pages_read <= 0) {
        return 0;
    }
    if (book->pages_read >= book->total) {
        return 2;
    }
    return 1;
}

const char *book_status_name(const Book *book) {
    if (book_status(book) == 0) {
        return "unread";
    }
    if (book_status(book) == 2) {
        return "read";
    }
    return "reading";
}

long long book_progress_bps(const Book *book) {
    if (book->total <= 0) {
        return 0;
    }
    return ((long long)book->pages_read * 10000) / book->total;
}

void store_init(Store *store) {
    store->books = NULL;
    store->count = 0;
    store->capacity = 0;
    store->goal = 0;
}

static int store_reserve(Store *store, int needed) {
    if (needed <= store->capacity) {
        return 0;
    }
    int capacity = store->capacity == 0 ? 8 : store->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Book *books = (Book *)realloc(store->books,
                                  sizeof(Book) * (size_t)capacity);
    if (books == NULL) {
        return -1;
    }
    store->books = books;
    store->capacity = capacity;
    return 0;
}

int store_add(Store *store, const Book *book) {
    if (store_reserve(store, store->count + 1) != 0) {
        return -1;
    }
    book_copy(&store->books[store->count], book);
    store->count += 1;
    return 0;
}

Book *store_get(Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->books[index].id, id) == 0) {
            return &store->books[index];
        }
        index += 1;
    }
    return NULL;
}

int store_remove(Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->books[index].id, id) == 0) {
            book_free(&store->books[index]);
            if (index + 1 < store->count) {
                memmove(&store->books[index], &store->books[index + 1],
                        sizeof(Book) * (size_t)(store->count - index - 1));
            }
            store->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}

int store_count(const Store *store) {
    return store->count;
}

Snapshot store_snapshot(const Store *store) {
    Snapshot snapshot;
    snapshot.count = store->count;
    snapshot.goal = store->goal;
    snapshot.books = NULL;
    if (store->count > 0) {
        snapshot.books = (Book *)malloc(sizeof(Book) * (size_t)store->count);
        if (snapshot.books != NULL) {
            int index = 0;
            while (index < store->count) {
                book_copy(&snapshot.books[index], &store->books[index]);
                index += 1;
            }
        } else {
            snapshot.count = 0;
        }
    }
    return snapshot;
}

void snapshot_free(Snapshot *snapshot) {
    int index = 0;
    while (index < snapshot->count) {
        book_free(&snapshot->books[index]);
        index += 1;
    }
    free(snapshot->books);
    snapshot->books = NULL;
    snapshot->count = 0;
}

void store_restore(Store *store, const Snapshot *snapshot) {
    store_free(store);
    store->goal = snapshot->goal;
    if (snapshot->count > 0) {
        store->books = (Book *)malloc(
            sizeof(Book) * (size_t)snapshot->count
        );
        if (store->books != NULL) {
            store->capacity = snapshot->count;
            int index = 0;
            while (index < snapshot->count) {
                book_copy(&store->books[index], &snapshot->books[index]);
                index += 1;
            }
            store->count = snapshot->count;
        }
    }
}

void store_free(Store *store) {
    int index = 0;
    while (index < store->count) {
        book_free(&store->books[index]);
        index += 1;
    }
    free(store->books);
    store->books = NULL;
    store->count = 0;
    store->capacity = 0;
    store->goal = 0;
}
