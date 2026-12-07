#include "common.h"

bool reg_add(Registry *registry, const Document *doc)
{
    if (reg_get(registry, doc->id) != NULL || registry->count >= REG_CAP) {
        return false;
    }
    registry->docs[registry->count] = *doc;
    registry->count += 1;
    return true;
}

Document *reg_get(Registry *registry, const char *id)
{
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->docs[index].id, id) == 0) {
            return &registry->docs[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id)
{
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->docs[index].id, id) == 0) {
            for (int move = index; move + 1 < registry->count; move += 1) {
                registry->docs[move] = registry->docs[move + 1];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_size(const Registry *registry)
{
    return registry->count;
}

int reg_active_count(const Registry *registry)
{
    int total = 0;
    for (int index = 0; index < registry->count; index += 1) {
        if (registry->docs[index].status == LIFE_ACTIVE) {
            total += 1;
        }
    }
    return total;
}

int reg_archived_count(const Registry *registry)
{
    return reg_size(registry) - reg_active_count(registry);
}

int reg_ordered(const Registry *registry, Document *out, int cap)
{
    int count = registry->count < cap ? registry->count : cap;
    for (int index = 0; index < count; index += 1) {
        out[index] = registry->docs[index];
    }
    for (int index = 1; index < count; index += 1) {
        Document key = out[index];
        int pos = index - 1;
        while (pos >= 0 && strcmp(out[pos].id, key.id) > 0) {
            out[pos + 1] = out[pos];
            pos -= 1;
        }
        out[pos + 1] = key;
    }
    return count;
}
