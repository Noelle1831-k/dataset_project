#include "app.h"

char *store_dup_text(const char *src) {
    size_t len = strlen(src);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, src, len + 1);
    return copy;
}

int store_ensure_cap(Engine *eng) {
    if (eng->count < eng->cap) {
        return 1;
    }
    int next = eng->cap * 2 + 4;
    Entry *grown = (Entry *)realloc(eng->entries, sizeof(Entry) * (size_t)next);
    if (grown == NULL) {
        return 0;
    }
    eng->entries = grown;
    eng->cap = next;
    return 1;
}

int store_find_index(const Engine *eng, long eid) {
    for (int i = 0; i < eng->count; i++) {
        if (eng->entries[i].id == eid) {
            return i;
        }
    }
    return -1;
}

void store_entry_release(Entry *entry) {
    free(entry->text);
    free(entry->history);
    report_free(&entry->report);
    entry->text = NULL;
    entry->history = NULL;
}

void store_entry_erase(Engine *eng, int at) {
    store_entry_release(&eng->entries[at]);
    for (int i = at; i < eng->count - 1; i++) {
        eng->entries[i] = eng->entries[i + 1];
    }
    eng->count--;
}

long store_next_id(const Engine *eng) {
    long cand = eng->next_hint;
    if (cand < 1) {
        cand = 1;
    }
    while (store_find_index(eng, cand) >= 0) {
        cand++;
    }
    return cand;
}
