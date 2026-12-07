#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

void reg_free(Registry *reg) {
    free(reg->exercises);
    free(reg->plans);
    free(reg->sessions);
    memset(reg, 0, sizeof(*reg));
}

static bool reg_grow(void **memory, size_t *cap, size_t needed, size_t width) {
    if (needed <= *cap) return true;
    size_t next = *cap ? *cap * 2 : 8;
    while (next < needed) next *= 2;
    void *fresh = realloc(*memory, next * width);
    if (fresh == NULL) return false;
    *memory = fresh;
    *cap = next;
    return true;
}

bool reg_add_exercise(Registry *reg, const Exercise *item) {
    if (!reg_grow((void **)&reg->exercises, &reg->exercises_cap,
            reg->exercises_len + 1, sizeof(Exercise))) return false;
    reg->exercises[reg->exercises_len++] = *item;
    return true;
}

const Exercise *reg_get_exercise(const Registry *reg, const char *ex_id) {
    for (size_t index = 0; index < reg->exercises_len; ++index) {
        if (strcmp(reg->exercises[index].ex_id, ex_id) == 0) {
            return &reg->exercises[index];
        }
    }
    return NULL;
}

bool reg_add_plan(Registry *reg, const Enrollment *plan) {
    if (!reg_grow((void **)&reg->plans, &reg->plans_cap,
            reg->plans_len + 1, sizeof(Enrollment))) return false;
    reg->plans[reg->plans_len++] = *plan;
    return true;
}

const Enrollment *reg_get_plan(const Registry *reg, const char *patient) {
    for (size_t index = 0; index < reg->plans_len; ++index) {
        if (strcmp(reg->plans[index].patient, patient) == 0) {
            return &reg->plans[index];
        }
    }
    return NULL;
}

bool reg_add_session(Registry *reg, const Session *session) {
    if (!reg_grow((void **)&reg->sessions, &reg->sessions_cap,
            reg->sessions_len + 1, sizeof(Session))) return false;
    reg->sessions[reg->sessions_len++] = *session;
    reg->total_sessions += 1;
    return true;
}

int64_t reg_patient_sessions(const Registry *reg, const char *patient) {
    int64_t count = 0;
    for (size_t index = 0; index < reg->sessions_len; ++index) {
        if (strcmp(reg->sessions[index].patient, patient) == 0) count += 1;
    }
    return count;
}

static bool reg_copy_array(void **dest, const void *source, size_t count,
        size_t width, size_t *cap) {
    if (count == 0) return true;
    *dest = malloc(count * width);
    if (*dest == NULL) return false;
    memcpy(*dest, source, count * width);
    *cap = count;
    return true;
}

bool reg_clone(const Registry *source, Registry *dest) {
    reg_init(dest);
    if (!reg_copy_array((void **)&dest->exercises, source->exercises,
            source->exercises_len, sizeof(Exercise), &dest->exercises_cap) ||
        !reg_copy_array((void **)&dest->plans, source->plans,
            source->plans_len, sizeof(Enrollment), &dest->plans_cap) ||
        !reg_copy_array((void **)&dest->sessions, source->sessions,
            source->sessions_len, sizeof(Session), &dest->sessions_cap)) {
        reg_free(dest);
        return false;
    }
    dest->exercises_len = source->exercises_len;
    dest->plans_len = source->plans_len;
    dest->sessions_len = source->sessions_len;
    dest->total_sessions = source->total_sessions;
    return true;
}

void reg_restore(Registry *reg, Registry *frame) {
    reg_free(reg);
    *reg = *frame;
    memset(frame, 0, sizeof(*frame));
}
