#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(JournalLog *journal) {
    for (size_t index = 0; index < journal->count; ++index) {
        free(journal->items[index].items);
    }
    free(journal->items);
    memset(journal, 0, sizeof(*journal));
}

static History *find_history(JournalLog *journal, const char *note_id) {
    for (size_t index = 0; index < journal->count; ++index) {
        if (strcmp(journal->items[index].note_id, note_id) == 0) {
            return &journal->items[index];
        }
    }
    return NULL;
}

ErrorCode jrn_record(JournalLog *journal, const Note *note, const char *actor,
                     const char *action) {
    History *history = find_history(journal, note->id);
    Revision revision;
    if (history == NULL) {
        if (journal->count == journal->capacity) {
            size_t capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
            History *items = (History *)realloc(journal->items,
                                                capacity * sizeof(History));
            if (items == NULL) {
                return ERR_STATE;
            }
            journal->items = items;
            journal->capacity = capacity;
        }
        history = &journal->items[journal->count];
        memset(history, 0, sizeof(*history));
        snprintf(history->note_id, sizeof(history->note_id), "%s", note->id);
        journal->count += 1;
    }
    if (history->count == history->capacity) {
        size_t capacity = history->capacity == 0 ? 4 : history->capacity * 2;
        Revision *items = (Revision *)realloc(history->items,
                                              capacity * sizeof(Revision));
        if (items == NULL) {
            return ERR_STATE;
        }
        history->items = items;
        history->capacity = capacity;
    }
    memset(&revision, 0, sizeof(revision));
    revision.version = note->version;
    revision.words = note->words;
    snprintf(revision.tag, sizeof(revision.tag), "%s", note->tag);
    snprintf(revision.owner, sizeof(revision.owner), "%s", note->owner);
    revision.collab_count = note->collab_count;
    for (int index = 0; index < note->collab_count; ++index) {
        snprintf(revision.collaborators[index],
                 sizeof(revision.collaborators[index]), "%s",
                 note->collaborators[index]);
    }
    snprintf(revision.actor, sizeof(revision.actor), "%s", actor);
    snprintf(revision.action, sizeof(revision.action), "%s", action);
    history->items[history->count++] = revision;
    journal->events += 1;
    return ERR_NONE;
}

void jrn_event(JournalLog *journal) {
    journal->events += 1;
}

const Revision *jrn_revisions(JournalLog *journal, const char *note_id,
                              size_t *count) {
    History *history = find_history(journal, note_id);
    if (history == NULL) {
        *count = 0;
        return NULL;
    }
    *count = history->count;
    return history->items;
}

size_t jrn_count(JournalLog *journal, const char *note_id) {
    History *history = find_history(journal, note_id);
    return history == NULL ? 0 : history->count;
}

ErrorCode jrn_select(JournalLog *journal, const Note *note, int64_t version,
                     Revision *out) {
    History *history;
    if (version < 1) {
        return ERR_RANGE;
    }
    if (version > note->version) {
        return ERR_NOT_FOUND;
    }
    if (version == note->version) {
        return ERR_STATE;
    }
    history = find_history(journal, note->id);
    if (history != NULL) {
        for (size_t index = 0; index < history->count; ++index) {
            if (history->items[index].version == version) {
                *out = history->items[index];
                return ERR_NONE;
            }
        }
    }
    return ERR_NOT_FOUND;
}

int64_t jrn_event_total(const JournalLog *journal) {
    return journal->events;
}
