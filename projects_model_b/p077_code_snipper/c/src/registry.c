#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int reg_find(const Registry *registry, int64_t id) {
    int low = 0;
    int high = registry->count - 1;
    while (low <= high) {
        const int middle = low + (high - low) / 2;
        if (registry->items[middle].id == id) {
            return middle;
        }
        if (registry->items[middle].id < id) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

const Snippet *reg_get(const Registry *registry, int64_t id) {
    const int index = reg_find(registry, id);
    return index >= 0 ? &registry->items[index] : NULL;
}

bool reg_contains(const Registry *registry, int64_t id) {
    return reg_find(registry, id) >= 0;
}

StatusCode reg_insert(Registry *registry, const Snippet *snippet) {
    if (registry->count >= SNIPPET_CAP) {
        return ST_CAPACITY;
    }
    const int index = reg_find(registry, snippet->id);
    if (index >= 0) {
        return ST_DUP_ID;
    }
    int position = 0;
    while (position < registry->count && registry->items[position].id < snippet->id) {
        ++position;
    }
    if (position < registry->count) {
        memmove(&registry->items[position + 1], &registry->items[position],
                (size_t)(registry->count - position) * sizeof(Snippet));
    }
    memcpy(&registry->items[position], snippet, sizeof(Snippet));
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, int index, const Snippet *snippet) {
    if (index < 0 || index >= registry->count) {
        return ST_NOT_FOUND;
    }
    if (registry->items[index].id != snippet->id) {
        return ST_BAD_ARG;
    }
    memcpy(&registry->items[index], snippet, sizeof(Snippet));
    return ST_OK;
}

bool reg_remove(Registry *registry, int64_t id) {
    const int index = reg_find(registry, id);
    if (index < 0) {
        return false;
    }
    if (index + 1 < registry->count) {
        memmove(&registry->items[index], &registry->items[index + 1],
                (size_t)(registry->count - index - 1) * sizeof(Snippet));
    }
    registry->count -= 1;
    return true;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_lang_count(const Registry *registry) {
    char langs[16][LANG_CAP];
    int count = 0;
    for (int index = 0; index < registry->count; ++index) {
        bool seen = false;
        for (int slot = 0; slot < count; ++slot) {
            if (strcmp(langs[slot], registry->items[index].lang) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen && count < 16) {
            memcpy(langs[count], registry->items[index].lang, LANG_CAP);
            ++count;
        }
    }
    return count;
}

static int compare_tag_rows(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

int reg_tag_count(const Registry *registry) {
    const size_t capacity = (size_t)registry->count * MAX_TAGS;
    if (capacity == 0) {
        return 0;
    }
    char *storage = malloc(capacity * TAG_NAME_CAP);
    if (storage == NULL) {
        return 0;
    }
    int used = 0;
    for (int index = 0; index < registry->count; ++index) {
        char tags[MAX_TAGS][TAG_NAME_CAP];
        const int count = dom_split_tags(registry->items[index].tags, tags, MAX_TAGS);
        for (int slot = 0; slot < count; ++slot) {
            memcpy(storage + (size_t)used * TAG_NAME_CAP, tags[slot], TAG_NAME_CAP);
            ++used;
        }
    }
    qsort(storage, (size_t)used, TAG_NAME_CAP, compare_tag_rows);
    int unique = 0;
    for (int index = 0; index < used; ++index) {
        if (index == 0 ||
            strcmp(storage + (size_t)index * TAG_NAME_CAP,
                   storage + (size_t)(index - 1) * TAG_NAME_CAP) != 0) {
            ++unique;
        }
    }
    free(storage);
    return unique;
}

void reg_restore(Registry *registry, int64_t id, bool existed, const Snippet *snippet) {
    if (!existed) {
        reg_remove(registry, id);
        return;
    }
    const int index = reg_find(registry, id);
    if (index >= 0) {
        reg_replace(registry, index, snippet);
    } else {
        reg_insert(registry, snippet);
    }
}
