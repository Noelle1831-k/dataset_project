#include "common.h"

static JournalStack *find_stack(JournalLog *log, const char *mid, bool create) {
    for (int i = 0; i < log->count; i += 1) {
        if (strcmp(log->stacks[i].mid, mid) == 0) {
            return &log->stacks[i];
        }
    }
    if (!create || log->count >= MAX_MOSAICS) {
        return NULL;
    }
    JournalStack *stack = &log->stacks[log->count];
    memset(stack, 0, sizeof(JournalStack));
    snprintf(stack->mid, sizeof(stack->mid), "%s", mid);
    log->count += 1;
    return stack;
}

void jrn_init(JournalLog *log) {
    memset(log, 0, sizeof(JournalLog));
}

void jrn_free(JournalLog *log) {
    for (int i = 0; i < log->count; i += 1) {
        free(log->stacks[i].entries);
        log->stacks[i].entries = NULL;
        log->stacks[i].len = 0;
        log->stacks[i].cap = 0;
    }
    log->count = 0;
}

void jrn_record(JournalLog *log, const char *mid, int cell, const char *prev,
                const char *next) {
    JournalStack *stack = find_stack(log, mid, true);
    if (stack == NULL) {
        return;
    }
    if (stack->len == stack->cap) {
        size_t cap = stack->cap == 0 ? 16 : stack->cap * 2;
        JournalEntry *grown =
            (JournalEntry *)realloc(stack->entries, cap * sizeof(JournalEntry));
        if (grown == NULL) {
            return;
        }
        stack->entries = grown;
        stack->cap = cap;
    }
    JournalEntry *entry = &stack->entries[stack->len];
    entry->cell = cell;
    snprintf(entry->prev, sizeof(entry->prev), "%s", prev);
    snprintf(entry->next, sizeof(entry->next), "%s", next);
    stack->len += 1;
}

size_t jrn_depth(const JournalLog *log, const char *mid) {
    for (int i = 0; i < log->count; i += 1) {
        if (strcmp(log->stacks[i].mid, mid) == 0) {
            return log->stacks[i].len;
        }
    }
    return 0;
}

bool jrn_erase(JournalLog *log, const char *mid) {
    for (int i = 0; i < log->count; i += 1) {
        if (strcmp(log->stacks[i].mid, mid) == 0) {
            free(log->stacks[i].entries);
            log->count -= 1;
            log->stacks[i] = log->stacks[log->count];
            return true;
        }
    }
    return false;
}

int jrn_rollback(JournalLog *log, Registry *reg, const char *mid, int64_t k) {
    JournalStack *stack = find_stack(log, mid, false);
    if (stack == NULL || stack->len == 0) {
        return 0;
    }
    Mosaic *mosaic = reg_mosaic(reg, mid);
    if (mosaic == NULL) {
        return 0;
    }
    int reverted = 0;
    while (stack->len > 0 && (int64_t)reverted < k) {
        JournalEntry *entry = &stack->entries[stack->len - 1];
        if (entry->next[0] != '\0') {
            Tile *placed = reg_tile(reg, entry->next);
            if (placed != NULL) {
                placed->stock += 1;
            }
        }
        if (entry->prev[0] != '\0') {
            Tile *previous = reg_tile(reg, entry->prev);
            if (previous != NULL) {
                previous->stock -= 1;
            }
        }
        snprintf(reg_slot(mosaic, entry->cell), SLOT, "%s", entry->prev);
        stack->len -= 1;
        reverted += 1;
    }
    return reverted;
}
