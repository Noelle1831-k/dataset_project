#include "common.h"

void reg_reset(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

int reg_add(Registry *reg, const Car *car)
{
    if (reg_find(reg, car->car_id) != NULL || reg->count >= MAX_CARS) {
        return 0;
    }
    reg->cars[reg->count] = *car;
    reg->count++;
    return 1;
}

Car *reg_find(Registry *reg, const char *car_id)
{
    int index;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->cars[index].car_id, car_id) == 0) {
            return &reg->cars[index];
        }
    }
    return NULL;
}

int reg_count(const Registry *reg)
{
    return reg->count;
}

int reg_gridded_count(const Registry *reg)
{
    int index;
    int total = 0;
    for (index = 0; index < reg->count; index++) {
        if (reg->cars[index].gridded) {
            total++;
        }
    }
    return total;
}

int reg_status_count(const Registry *reg, CarState status)
{
    int index;
    int total = 0;
    for (index = 0; index < reg->count; index++) {
        if (reg->cars[index].status == status) {
            total++;
        }
    }
    return total;
}

int reg_finished_count(const Registry *reg)
{
    return reg_status_count(reg, CAR_FINISHED);
}

int reg_sorted_ids(const Registry *reg, int *indices, int capacity)
{
    int index;
    int position;
    if (capacity < reg->count) {
        return 0;
    }
    for (index = 0; index < reg->count; index++) {
        indices[index] = index;
    }
    for (position = 0; position < reg->count; position++) {
        int best = position;
        int probe;
        for (probe = position + 1; probe < reg->count; probe++) {
            if (strcmp(reg->cars[indices[probe]].car_id,
                       reg->cars[indices[best]].car_id) < 0) {
                best = probe;
            }
        }
        if (best != position) {
            int swap = indices[position];
            indices[position] = indices[best];
            indices[best] = swap;
        }
    }
    return reg->count;
}

int reg_all(Registry *reg, Car **out, int capacity)
{
    int index;
    int indices[MAX_CARS];
    int count;
    if (capacity < reg->count) {
        return 0;
    }
    count = reg_sorted_ids(reg, indices, MAX_CARS);
    for (index = 0; index < count; index++) {
        out[index] = &reg->cars[indices[index]];
    }
    return count;
}

void reg_snapshot(const Registry *reg, Car *out, int *count)
{
    int index;
    for (index = 0; index < reg->count; index++) {
        out[index] = reg->cars[index];
    }
    *count = reg->count;
}

void reg_restore(Registry *reg, const Car *records, int count)
{
    int index;
    reg->count = 0;
    for (index = 0; index < count; index++) {
        reg->cars[index] = records[index];
    }
    reg->count = count;
}
