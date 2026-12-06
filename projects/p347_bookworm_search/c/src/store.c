#include "app.h"

void store_init(Store *lib) {
    lib->count = 0;
    lib->capacity = MAX_BOOKS;
}

int store_count(const Store *lib) {
    return lib->count;
}

int store_full(const Store *lib) {
    return lib->count >= lib->capacity;
}

int store_find(const Store *lib, const char *id) {
    int low = 0;
    int high = lib->count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        int compare = strcmp(id, lib->books[middle].id);
        if (compare == 0) {
            return middle;
        }
        if (compare < 0) {
            high = middle - 1;
        } else {
            low = middle + 1;
        }
    }
    return -1;
}

int store_has(const Store *lib, const char *id) {
    return store_find(lib, id) >= 0;
}

Book *store_get(Store *lib, const char *id) {
    int index = store_find(lib, id);
    if (index < 0) {
        return NULL;
    }
    return &lib->books[index];
}

int store_insert(Store *lib, const Book *book) {
    int position = 0;
    if (store_full(lib) || store_has(lib, book->id)) {
        return 0;
    }
    while (position < lib->count && strcmp(lib->books[position].id, book->id) < 0) {
        position += 1;
    }
    if (position < lib->count) {
        memmove(&lib->books[position + 1], &lib->books[position],
                sizeof(Book) * (size_t)(lib->count - position));
    }
    lib->books[position] = *book;
    lib->count += 1;
    return 1;
}

int store_drop(Store *lib, const char *id) {
    int index = store_find(lib, id);
    if (index < 0) {
        return 0;
    }
    if (index + 1 < lib->count) {
        memmove(&lib->books[index], &lib->books[index + 1],
                sizeof(Book) * (size_t)(lib->count - index - 1));
    }
    lib->count -= 1;
    return 1;
}

int store_reinsert(Store *lib, const Book *book) {
    if (store_full(lib)) {
        return 0;
    }
    if (store_has(lib, book->id)) {
        return 1;
    }
    return store_insert(lib, book);
}

void store_copy_all(const Store *lib, Book *out) {
    if (lib->count > 0) {
        memcpy(out, lib->books, sizeof(Book) * (size_t)lib->count);
    }
}

const char *tag_str(const Book *book, char *buf) {
    int index = 0;
    if (book->tag_count == 0) {
        safe_copy(buf, MAX_FIELD_LEN, "-");
        return buf;
    }
    buf[0] = '\0';
    while (index < book->tag_count) {
        if (index > 0) {
            strcat(buf, ",");
        }
        strcat(buf, book->tags[index]);
        index += 1;
    }
    return buf;
}
