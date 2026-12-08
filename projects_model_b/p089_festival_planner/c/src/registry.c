#include "common.h"

void reg_reset(Registry *reg, int64_t budget, int64_t capacity,
               int64_t weather, int64_t competition)
{
    memset(reg, 0, sizeof(*reg));
    reg->initialized = true;
    reg->budget = budget;
    reg->capacity = capacity;
    reg->weather = weather;
    reg->competition = competition;
    reg->last_satisfaction = 50;
}

int reg_find_index(const Registry *reg, const char *id)
{
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->artists[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

const Artist *reg_find(const Registry *reg, const char *id)
{
    int index = reg_find_index(reg, id);
    return index < 0 ? NULL : &reg->artists[index];
}

Artist *reg_find_mut(Registry *reg, const char *id)
{
    int index = reg_find_index(reg, id);
    return index < 0 ? NULL : &reg->artists[index];
}

StatusCode reg_add(Registry *reg, const Artist *artist)
{
    if (reg->count >= MAX_ARTISTS) {
        return ST_LIMIT;
    }
    reg->artists[reg->count] = *artist;
    reg->count += 1;
    return ST_OK;
}

bool reg_remove(Registry *reg, const char *id)
{
    int index = reg_find_index(reg, id);
    if (index < 0) {
        return false;
    }
    for (int i = index; i + 1 < reg->count; ++i) {
        reg->artists[i] = reg->artists[i + 1];
    }
    reg->count -= 1;
    return true;
}

int reg_active_count(const Registry *reg)
{
    int i;
    int count = 0;
    for (i = 0; i < reg->count; ++i) {
        if (reg->artists[i].active) {
            count += 1;
        }
    }
    return count;
}

int64_t reg_sum_active(const Registry *reg, bool use_fee)
{
    int i;
    int64_t total = 0;
    for (i = 0; i < reg->count; ++i) {
        if (reg->artists[i].active) {
            total += use_fee ? reg->artists[i].fee : reg->artists[i].draw;
        }
    }
    return total;
}

int reg_genre_count(const Registry *reg)
{
    int count = 0;
    int i;
    for (i = 0; i < reg->count; ++i) {
        int j;
        bool unique = reg->artists[i].active;
        for (j = 0; unique && j < i; ++j) {
            if (reg->artists[j].active
                && strcmp(reg->artists[j].genre, reg->artists[i].genre) == 0) {
                unique = false;
            }
        }
        if (unique) {
            count += 1;
        }
    }
    return count;
}
