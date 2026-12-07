#include "common.h"

static void obs_set_field(Obs *obs, const Field *field, int *changed)
{
    int spot = 0;
    int index = 0;

    while (spot < obs->count && strcmp(obs->fields[spot].name, field->name) < 0) {
        spot += 1;
    }
    if (spot < obs->count && strcmp(obs->fields[spot].name, field->name) == 0) {
        if (obs->fields[spot].value != field->value) {
            obs->fields[spot].value = field->value;
            *changed += 1;
        }
        return;
    }
    for (index = obs->count; index > spot; index -= 1) {
        obs->fields[index] = obs->fields[index - 1];
    }
    obs->fields[spot] = *field;
    obs->count += 1;
    *changed += 1;
}

void reg_init(Registry *reg)
{
    reg->count = 0;
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

int reg_find(const Registry *reg, const char *oid)
{
    int index = 0;

    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->rows[index].id, oid) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *reg, const Obs *obs, CliErr *err)
{
    int spot = 0;
    int index = 0;

    if (reg_find(reg, obs->id) >= 0) {
        return err_set(err, "DUP_ID");
    }
    if (reg->count >= MAX_OBS) {
        return err_set(err, "CAP");
    }
    while (spot < reg->count && strcmp(reg->rows[spot].id, obs->id) < 0) {
        spot += 1;
    }
    for (index = reg->count; index > spot; index -= 1) {
        reg->rows[index] = reg->rows[index - 1];
    }
    reg->rows[spot] = *obs;
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *oid, CliErr *err)
{
    int spot = reg_find(reg, oid);
    int index = 0;

    if (spot < 0) {
        return err_set(err, "NO_ID");
    }
    for (index = spot; index + 1 < reg->count; index += 1) {
        reg->rows[index] = reg->rows[index + 1];
    }
    reg->count -= 1;
    return ST_OK;
}

StatusCode reg_patch(Registry *reg, const char *oid, const Field *fields,
                     int count, int *changed, CliErr *err)
{
    int spot = reg_find(reg, oid);
    int index = 0;

    *changed = 0;
    if (spot < 0) {
        return err_set(err, "NO_ID");
    }
    for (index = 0; index < count; index += 1) {
        obs_set_field(&reg->rows[spot], &fields[index], changed);
    }
    return ST_OK;
}

static int name_compare(const void *left, const void *right)
{
    return strcmp((const char *)left, (const char *)right);
}

int reg_variables(const Registry *reg, char names[][NAME_LEN], int capacity)
{
    int total = 0;
    int index = 0;
    int cell = 0;
    int unique = 0;

    for (index = 0; index < reg->count; index += 1) {
        for (cell = 0; cell < reg->rows[index].count; cell += 1) {
            if (total < capacity) {
                memcpy(names[total], reg->rows[index].fields[cell].name,
                       strlen(reg->rows[index].fields[cell].name) + 1);
                total += 1;
            }
        }
    }
    qsort(names, (size_t)total, sizeof(names[0]), name_compare);
    for (index = 0; index < total; index += 1) {
        if (unique == 0 || strcmp(names[index], names[unique - 1]) != 0) {
            memcpy(names[unique], names[index], strlen(names[index]) + 1);
            unique += 1;
        }
    }
    return unique;
}

Registry *reg_snapshot(const Registry *reg)
{
    Registry *copy = (Registry *)malloc(sizeof(Registry));

    if (copy == NULL) {
        return NULL;
    }
    *copy = *reg;
    return copy;
}

void reg_restore(Registry *reg, const Registry *snap)
{
    *reg = *snap;
}
