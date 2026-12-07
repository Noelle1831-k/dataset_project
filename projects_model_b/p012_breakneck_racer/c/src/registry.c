#include "common.h"

static int compare_car_id(const void *left, const void *right) {
    const Car *a = (const Car *)left;
    const Car *b = (const Car *)right;
    return strcmp(a->car_id, b->car_id);
}

static int find_index(Registry *reg, const char *car_id) {
    for (int i = 0; i < REG_MAX_CARS; i++) {
        if (reg->used[i] && strcmp(reg->cars[i].car_id, car_id) == 0) {
            return i;
        }
    }
    return -1;
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

Car *reg_find(Registry *reg, const char *car_id) {
    int index = find_index(reg, car_id);
    return index < 0 ? NULL : &reg->cars[index];
}

bool reg_get(Registry *reg, const char *car_id, Car **out, Error *err) {
    Car *car = reg_find(reg, car_id);
    if (car == NULL) {
        lex_error(err, "NOT_FOUND");
        return false;
    }
    *out = car;
    return true;
}

bool reg_add(Registry *reg, const Car *car, Error *err) {
    if (reg->car_count >= REG_MAX_CARS) {
        lex_error(err, "LIMIT");
        return false;
    }
    if (find_index(reg, car->car_id) >= 0) {
        lex_error(err, "DUP");
        return false;
    }
    for (int i = 0; i < REG_MAX_CARS; i++) {
        if (!reg->used[i]) {
            reg->cars[i] = *car;
            reg->used[i] = true;
            reg->car_count++;
            return true;
        }
    }
    lex_error(err, "LIMIT");
    return false;
}

void reg_remove(Registry *reg, const char *car_id) {
    int index = find_index(reg, car_id);
    if (index >= 0) {
        reg->used[index] = false;
        reg->car_count--;
    }
}

void reg_restore(Registry *reg, const Car *car) {
    int index = find_index(reg, car->car_id);
    if (index >= 0) {
        reg->cars[index] = *car;
        return;
    }
    for (int i = 0; i < REG_MAX_CARS; i++) {
        if (!reg->used[i]) {
            reg->cars[i] = *car;
            reg->used[i] = true;
            reg->car_count++;
            return;
        }
    }
}

int reg_list(Registry *reg, Car *out) {
    int count = 0;
    for (int i = 0; i < REG_MAX_CARS; i++) {
        if (reg->used[i]) {
            out[count++] = reg->cars[i];
        }
    }
    qsort(out, (size_t)count, sizeof(Car), compare_car_id);
    return count;
}

bool reg_append_result(Registry *reg, const RaceResult *result, Error *err) {
    if (reg->result_count >= REG_MAX_RESULTS) {
        lex_error(err, "LIMIT");
        return false;
    }
    reg->results[reg->result_count++] = *result;
    return true;
}

void reg_truncate(Registry *reg, int count) {
    if (count < 0) {
        count = 0;
    }
    if (count < reg->result_count) {
        reg->result_count = count;
    }
}

int64_t reg_total_points(Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < REG_MAX_CARS; i++) {
        if (reg->used[i]) {
            total += reg->cars[i].points;
        }
    }
    return total;
}

int64_t reg_total_races(Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < REG_MAX_CARS; i++) {
        if (reg->used[i]) {
            total += reg->cars[i].races;
        }
    }
    return total;
}
