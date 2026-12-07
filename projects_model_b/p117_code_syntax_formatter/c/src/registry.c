#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

static int find_index(const Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->docs[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *registry, const Document *document) {
    if (find_index(registry, document->ident) >= 0) {
        return ST_EXISTS;
    }
    if (registry->count >= MAX_DOCS) {
        return ST_EMPTY;
    }
    dom_clone(document, &registry->docs[registry->count]);
    registry->language_counts[dom_lang_index(document->lang)] += 1;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_put(Registry *registry, const Document *document) {
    int index = find_index(registry, document->ident);
    if (index >= 0) {
        int old_language = dom_lang_index(registry->docs[index].lang);
        int new_language = dom_lang_index(document->lang);
        if (old_language != new_language) {
            registry->language_counts[old_language] -= 1;
            registry->language_counts[new_language] += 1;
        }
        dom_clone(document, &registry->docs[index]);
        return ST_OK;
    }
    return reg_add(registry, document);
}

Document *reg_find(Registry *registry, const char *ident) {
    int index = find_index(registry, ident);
    return index < 0 ? NULL : &registry->docs[index];
}

StatusCode reg_remove(Registry *registry, const char *ident, Document *out) {
    int index = find_index(registry, ident);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    dom_clone(&registry->docs[index], out);
    registry->language_counts[dom_lang_index(out->lang)] -= 1;
    for (int next = index; next + 1 < registry->count; next += 1) {
        registry->docs[next] = registry->docs[next + 1];
    }
    registry->count -= 1;
    return ST_OK;
}

int reg_size(const Registry *registry) {
    return registry->count;
}

int reg_snapshot(const Registry *registry, Document *out, int capacity) {
    int count = registry->count < capacity ? registry->count : capacity;
    for (int index = 0; index < count; index += 1) {
        dom_clone(&registry->docs[index], &out[index]);
    }
    return count;
}
