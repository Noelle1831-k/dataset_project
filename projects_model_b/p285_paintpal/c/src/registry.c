#include "common.h"

static int compare_sequence(const void *left, const void *right)
{
    const Stroke *a = (const Stroke *)left;
    const Stroke *b = (const Stroke *)right;

    if (a->sequence < b->sequence) {
        return -1;
    }
    if (a->sequence > b->sequence) {
        return 1;
    }
    return strcmp(a->id, b->id);
}

static bool registry_reserve(Registry *registry, int wanted)
{
    int capacity;
    Stroke *grown;

    if (wanted <= registry->capacity) {
        return true;
    }
    capacity = registry->capacity > 0 ? registry->capacity : 8;
    while (capacity < wanted) {
        capacity *= 2;
    }
    grown = (Stroke *)realloc(registry->rows, (size_t)capacity * sizeof(Stroke));
    if (grown == NULL) {
        return false;
    }
    registry->rows = grown;
    registry->capacity = capacity;
    return true;
}

void reg_init(Registry *registry)
{
    registry->rows = NULL;
    registry->count = 0;
    registry->capacity = 0;
    registry->next_sequence = 0;
}

void reg_free(Registry *registry)
{
    free(registry->rows);
    registry->rows = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

int reg_count(const Registry *registry)
{
    return registry->count;
}

Stroke *reg_get(Registry *registry, const char *id)
{
    int index;

    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            return &registry->rows[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id)
{
    int index;

    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_add(Registry *registry, const Stroke *stroke)
{
    if (!registry_reserve(registry, registry->count + 1)) {
        return false;
    }
    dom_clone_stroke(stroke, &registry->rows[registry->count]);
    registry->rows[registry->count].sequence = registry->next_sequence;
    registry->next_sequence++;
    registry->count++;
    return true;
}

bool reg_remove(Registry *registry, const char *id)
{
    int index;
    int position;

    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->rows[index].id, id) == 0) {
            for (position = index; position + 1 < registry->count; position++) {
                registry->rows[position] = registry->rows[position + 1];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot)
{
    if (registry->count > 0) {
        snapshot->rows = (Stroke *)malloc((size_t)registry->count * sizeof(Stroke));
        if (snapshot->rows == NULL) {
            snapshot->count = 0;
            return;
        }
        memcpy(snapshot->rows, registry->rows,
               (size_t)registry->count * sizeof(Stroke));
        qsort(snapshot->rows, (size_t)registry->count, sizeof(Stroke),
              compare_sequence);
        snapshot->count = registry->count;
    } else {
        snapshot->rows = NULL;
        snapshot->count = 0;
    }
}

bool reg_restore(Registry *registry, const Snapshot *snapshot)
{
    Stroke *fresh = NULL;
    long long highest = -1;
    int index;

    if (snapshot->count > 0) {
        fresh = (Stroke *)malloc((size_t)snapshot->count * sizeof(Stroke));
        if (fresh == NULL) {
            return false;
        }
        memcpy(fresh, snapshot->rows, (size_t)snapshot->count * sizeof(Stroke));
    }
    free(registry->rows);
    registry->rows = fresh;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    for (index = 0; index < snapshot->count; index++) {
        if (registry->rows[index].sequence > highest) {
            highest = registry->rows[index].sequence;
        }
    }
    registry->next_sequence = highest + 1;
    return true;
}

void reg_free_snapshot(Snapshot *snapshot)
{
    free(snapshot->rows);
    snapshot->rows = NULL;
    snapshot->count = 0;
}

void reg_count_by_brush(const Registry *registry, int totals[PP_BRUSH_COUNT])
{
    int index;
    int brush;

    for (brush = 0; brush < PP_BRUSH_COUNT; brush++) {
        totals[brush] = 0;
    }
    for (index = 0; index < registry->count; index++) {
        for (brush = 0; brush < PP_BRUSH_COUNT; brush++) {
            if (strcmp(registry->rows[index].brush, PP_BRUSHES[brush]) == 0) {
                totals[brush]++;
                break;
            }
        }
    }
}
