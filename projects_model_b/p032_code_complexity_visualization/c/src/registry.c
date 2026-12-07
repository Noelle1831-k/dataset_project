#include "common.h"

static int lang_slot(const char *lang) {
    if (strcmp(lang, "c") == 0) return 0;
    if (strcmp(lang, "cpp") == 0) return 1;
    if (strcmp(lang, "js") == 0) return 2;
    if (strcmp(lang, "py") == 0) return 3;
    return -1;
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int64_t reg_next_seq(Registry *registry) {
    registry->sequence += 1;
    return registry->sequence;
}

Snippet *reg_find(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return true;
    }
    return false;
}

StatusCode reg_put(Registry *registry, const Snippet *snippet) {
    Snippet *existing = reg_find(registry, snippet->id);
    if (existing != NULL) {
        int old_slot = lang_slot(existing->lang);
        int new_slot = lang_slot(snippet->lang);
        if (old_slot >= 0) registry->lang_counts[old_slot] -= 1;
        if (new_slot >= 0) registry->lang_counts[new_slot] += 1;
        *existing = *snippet;
        return ST_OK;
    }
    if (registry->count >= MAX_SNIPPETS) return ST_BAD_ARG;
    registry->items[registry->count] = *snippet;
    registry->count += 1;
    int slot = lang_slot(snippet->lang);
    if (slot >= 0) registry->lang_counts[slot] += 1;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *id, Snippet *removed) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) != 0) continue;
        int slot = lang_slot(registry->items[i].lang);
        if (removed != NULL) *removed = registry->items[i];
        if (slot >= 0) registry->lang_counts[slot] -= 1;
        for (int j = i; j + 1 < registry->count; ++j) {
            registry->items[j] = registry->items[j + 1];
        }
        registry->count -= 1;
        return true;
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_lang_count(const Registry *registry, const char *lang) {
    int slot = lang_slot(lang);
    return slot < 0 ? 0 : registry->lang_counts[slot];
}

int reg_all(const Registry *registry, Snippet *out, int cap) {
    int count = registry->count < cap ? registry->count : cap;
    for (int i = 0; i < count; ++i) out[i] = registry->items[i];
    for (int i = 1; i < count; ++i) {
        Snippet pending = out[i];
        int j = i - 1;
        while (j >= 0 && strcmp(out[j].id, pending.id) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = pending;
    }
    return count;
}

int64_t reg_total_loc(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < registry->count; ++i) total += registry->items[i].loc;
    return total;
}

int64_t reg_total_cyclo(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < registry->count; ++i) total += registry->items[i].cyclo;
    return total;
}
