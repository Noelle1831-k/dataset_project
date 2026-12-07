#include "common.h"

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

int reg_add_car(Registry *reg, const Car *car)
{
    if (reg->car_count >= MAX_CARS) {
        return 0;
    }
    if (reg_find_car(reg, car->id) != NULL) {
        return 0;
    }
    reg->cars[reg->car_count] = *car;
    reg->car_count++;
    return 1;
}

Car *reg_find_car(Registry *reg, const char *id)
{
    int index;

    for (index = 0; index < reg->car_count; index++) {
        if (strcmp(reg->cars[index].id, id) == 0) {
            return &reg->cars[index];
        }
    }
    return NULL;
}

int reg_has_car(const Registry *reg, const char *id)
{
    int index;

    for (index = 0; index < reg->car_count; index++) {
        if (strcmp(reg->cars[index].id, id) == 0) {
            return 1;
        }
    }
    return 0;
}

int reg_add_race(Registry *reg, const Race *race)
{
    if (reg->race_count >= MAX_RACES) {
        return 0;
    }
    if (reg_find_race(reg, race->id) != NULL) {
        return 0;
    }
    reg->races[reg->race_count] = *race;
    reg->race_count++;
    return 1;
}

Race *reg_find_race(Registry *reg, const char *id)
{
    int index;

    for (index = 0; index < reg->race_count; index++) {
        if (strcmp(reg->races[index].id, id) == 0) {
            return &reg->races[index];
        }
    }
    return NULL;
}

Entrant *reg_entrant(Race *race, const char *id)
{
    int index;

    if (race == NULL) {
        return NULL;
    }
    for (index = 0; index < race->entrant_count; index++) {
        if (strcmp(race->entrants[index].id, id) == 0) {
            return &race->entrants[index];
        }
    }
    return NULL;
}

int reg_car_count(const Registry *reg)
{
    return reg->car_count;
}
