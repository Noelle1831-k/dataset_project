#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count == journal->capacity) {
        int next_capacity = journal->capacity == 0 ? 32 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(
            journal->items, sizeof(Snapshot) * (size_t)next_capacity);
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->capacity = next_capacity;
    }
    Snapshot snapshot;
    snapshot.count = reg_count(registry);
    snapshot.books = NULL;
    if (snapshot.count > 0) {
        snapshot.books = (Book *)malloc(sizeof(Book) * (size_t)snapshot.count);
        if (snapshot.books == NULL) {
            return false;
        }
        memcpy(snapshot.books, reg_data(registry),
               sizeof(Book) * (size_t)snapshot.count);
    }
    journal->items[journal->count] = snapshot;
    journal->count += 1;
    return true;
}

bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    if (steps < 1 || steps > (int64_t)journal->count) {
        return false;
    }
    int final_index = journal->count - (int)steps;
    Snapshot final_snapshot = journal->items[final_index];
    for (int index = final_index + 1; index < journal->count; index += 1) {
        free(journal->items[index].books);
    }
    journal->count = final_index;
    reg_restore(registry, final_snapshot.books, final_snapshot.count);
    free(final_snapshot.books);
    return true;
}

void jrn_destroy(Journal *journal) {
    for (int index = 0; index < journal->count; index += 1) {
        free(journal->items[index].books);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
