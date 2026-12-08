#include "common.h"

static int reg_find(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

static bool reg_reserve(Registry *reg, int needed) {
    if (needed <= reg->capacity) {
        return true;
    }
    int capacity = reg->capacity == 0 ? 8 : reg->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Finding *items = realloc(reg->items, (size_t)capacity * sizeof(Finding));
    if (items == NULL) {
        return false;
    }
    reg->items = items;
    reg->capacity = capacity;
    return true;
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->next_seq = 1;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

Finding *reg_get(Registry *reg, const char *id) {
    int index = reg_find(reg, id);
    return index < 0 ? NULL : &reg->items[index];
}

bool reg_add(Registry *reg, Finding finding) {
    if (reg_find(reg, finding.id) >= 0) {
        return false;
    }
    if (!reg_reserve(reg, reg->count + 1)) {
        return false;
    }
    finding.seq = reg->next_seq++;
    if (finding.alert == 1) {
        reg->alert_count++;
    }
    reg->items[reg->count++] = finding;
    return true;
}

void reg_replace(Registry *reg, const Finding *finding, long long old_alert) {
    int index = reg_find(reg, finding->id);
    if (index < 0) {
        return;
    }
    reg->alert_count += finding->alert - old_alert;
    if (reg->alert_count < 0) {
        reg->alert_count = 0;
    }
    reg->items[index] = *finding;
}

bool reg_remove(Registry *reg, const char *id) {
    int index = reg_find(reg, id);
    if (index < 0) {
        return false;
    }
    if (reg->items[index].alert == 1) {
        reg->alert_count--;
    }
    reg->items[index] = reg->items[reg->count - 1];
    reg->count--;
    return true;
}

static int reg_compare_id(const void *left, const void *right) {
    const Finding *a = left;
    const Finding *b = right;
    return strcmp(a->id, b->id);
}

void reg_sorted(const Registry *reg, Finding *output) {
    if (reg->count > 0) {
        memcpy(output, reg->items, (size_t)reg->count * sizeof(Finding));
    }
    qsort(output, (size_t)reg->count, sizeof(Finding), reg_compare_id);
}

void reg_counts(const Registry *reg, int counts[4]) {
    counts[0] = counts[1] = counts[2] = counts[3] = 0;
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].status, "OPEN") == 0) {
            counts[0]++;
        } else if (strcmp(reg->items[i].status, "TRIAGED") == 0) {
            counts[1]++;
        } else if (strcmp(reg->items[i].status, "RESOLVED") == 0) {
            counts[2]++;
        } else {
            counts[3]++;
        }
    }
}

void reg_snapshot(const Registry *reg, RegistryState *state) {
    state->count = reg->count;
    state->next_seq = reg->next_seq;
    state->alert_count = reg->alert_count;
    state->items = NULL;
    if (reg->count > 0) {
        state->items = malloc((size_t)reg->count * sizeof(Finding));
        if (state->items != NULL) {
            memcpy(state->items, reg->items,
                   (size_t)reg->count * sizeof(Finding));
        }
    }
}

void reg_restore(Registry *reg, const RegistryState *state) {
    if (!reg_reserve(reg, state->count)) {
        return;
    }
    if (state->count > 0 && state->items != NULL) {
        memcpy(reg->items, state->items,
               (size_t)state->count * sizeof(Finding));
    }
    reg->count = state->items == NULL ? 0 : state->count;
    reg->next_seq = state->next_seq;
    reg->alert_count = state->alert_count;
}

void reg_all_scores(const Registry *reg, long long *scores) {
    for (int i = 0; i < reg->count; i++) {
        scores[i] = reg->items[i].score;
    }
}

int reg_size(const Registry *reg) {
    return reg->count;
}

long long reg_alerts(const Registry *reg) {
    return reg->alert_count;
}
