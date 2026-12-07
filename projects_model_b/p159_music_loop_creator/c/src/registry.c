#include "common.h"

Loop *reg_find(Context *context, const char *id)
{
    for (int index = 0; index < context->count; ++index) {
        if (strcmp(context->loops[index].id, id) == 0) {
            return &context->loops[index];
        }
    }
    return NULL;
}

bool reg_add(Context *context, const Loop *loop)
{
    if (context->count >= MAX_LOOPS || reg_find(context, loop->id) != NULL) {
        return false;
    }
    context->loops[context->count] = *loop;
    context->count += 1;
    return true;
}

static int loop_pointer_compare(const void *left, const void *right)
{
    Loop *const *first = (Loop *const *)left;
    Loop *const *second = (Loop *const *)right;
    return strcmp((*first)->id, (*second)->id);
}

int reg_all(Context *context, Loop *out[], int capacity)
{
    int count = 0;
    for (int index = 0; index < context->count && count < capacity; ++index) {
        out[count] = &context->loops[index];
        ++count;
    }
    qsort(out, (size_t)count, sizeof(out[0]), loop_pointer_compare);
    return count;
}

void reg_restore(Context *context, const Loop *snapshot, int count)
{
    for (int index = 0; index < count; ++index) {
        context->loops[index] = snapshot[index];
    }
    context->count = count;
}
