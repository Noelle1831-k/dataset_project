#include "common.h"

void jrn_init(Journal *journal) {
    journal->events = NULL;
    journal->count = 0;
    journal->cap = 0;
    journal->archived = 0;
    journal->next_seq = 1;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; ++i) {
        if (journal->events[i].has_prev) {
            patient_free(&journal->events[i].prev);
        }
    }
    free(journal->events);
    journal->events = NULL;
    journal->count = 0;
    journal->cap = 0;
}

static StatusCode jrn_reserve(Journal *journal, int want) {
    if (want <= journal->cap) {
        return ST_OK;
    }
    int next_cap = journal->cap == 0 ? 8 : journal->cap;
    while (next_cap < want) {
        next_cap *= 2;
    }
    Event *grown = realloc(journal->events, sizeof(Event) * (size_t)next_cap);
    if (grown == NULL) {
        return ST_EMPTY;
    }
    journal->events = grown;
    journal->cap = next_cap;
    return ST_OK;
}

void jrn_record(Journal *journal, const char *pid, const char *kind, const Patient *prev) {
    if (jrn_reserve(journal, journal->count + 1) != ST_OK) {
        return;
    }
    Event *event = &journal->events[journal->count];
    memset(event, 0, sizeof(*event));
    event->seq = journal->next_seq;
    strcpy(event->pid, pid);
    strcpy(event->kind, kind);
    event->has_prev = prev != NULL;
    if (prev != NULL) {
        event->prev = patient_clone(prev);
    }
    journal->next_seq += 1;
    journal->count += 1;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

bool jrn_empty(const Journal *journal) {
    return journal->count == 0;
}

int jrn_archived(const Journal *journal) {
    return journal->archived;
}

Event **jrn_last_for(const Journal *journal, const char *pid, int steps, int *count) {
    *count = 0;
    if (steps <= 0) {
        return NULL;
    }
    Event **picked = malloc(sizeof(Event *) * (size_t)steps);
    if (picked == NULL) {
        return NULL;
    }
    for (int i = journal->count - 1; i >= 0 && *count < steps; --i) {
        if (strcmp(journal->events[i].pid, pid) == 0) {
            picked[*count] = &journal->events[i];
            *count += 1;
        }
    }
    for (int i = 0; i < *count / 2; ++i) {
        Event *swap = picked[i];
        picked[i] = picked[*count - 1 - i];
        picked[*count - 1 - i] = swap;
    }
    return picked;
}

Event **jrn_last_global(const Journal *journal, int steps, int *count) {
    *count = 0;
    if (steps <= 0 || journal->count == 0) {
        return NULL;
    }
    int take = steps < journal->count ? steps : journal->count;
    Event **picked = malloc(sizeof(Event *) * (size_t)take);
    if (picked == NULL) {
        return NULL;
    }
    int start = journal->count - take;
    for (int i = 0; i < take; ++i) {
        picked[i] = &journal->events[start + i];
    }
    *count = take;
    return picked;
}

int jrn_drop(Journal *journal, Event **batch, int count) {
    int64_t doomed[PAIR_CAP * 16];
    int limit = (int)(sizeof(doomed) / sizeof(doomed[0]));
    int doomed_count = count < limit ? count : limit;
    for (int i = 0; i < doomed_count; ++i) {
        doomed[i] = batch[i]->seq;
    }
    int write_at = 0;
    for (int i = 0; i < journal->count; ++i) {
        bool hit = false;
        for (int j = 0; j < doomed_count; ++j) {
            if (journal->events[i].seq == doomed[j]) {
                hit = true;
                break;
            }
        }
        if (hit) {
            if (journal->events[i].has_prev) {
                patient_free(&journal->events[i].prev);
            }
            journal->archived += 1;
        } else {
            if (write_at != i) {
                journal->events[write_at] = journal->events[i];
            }
            write_at += 1;
        }
    }
    journal->count = write_at;
    return doomed_count;
}
