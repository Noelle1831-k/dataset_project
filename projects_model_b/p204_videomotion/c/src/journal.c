#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

static void jrn_push(Journal *journal, const JournalEntry *entry) {
    if (journal->count < JRN_MAX_DEPTH) {
        int slot = (journal->head + journal->count) % JRN_MAX_DEPTH;
        journal->entries[slot] = *entry;
        journal->count += 1;
        return;
    }
    journal->entries[journal->head] = *entry;
    journal->head = (journal->head + 1) % JRN_MAX_DEPTH;
}

void jrn_record_add(Journal *journal, const char *clip_id) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    lex_copy(entry.kind, sizeof(entry.kind), "ADD");
    lex_copy(entry.clip, sizeof(entry.clip), clip_id);
    entry.frame = -1;
    entry.had_prev = false;
    jrn_push(journal, &entry);
}

void jrn_record_mark(Journal *journal, const char *clip_id, int64_t frame,
                     bool had_prev, int64_t prev) {
    JournalEntry entry;
    memset(&entry, 0, sizeof(entry));
    lex_copy(entry.kind, sizeof(entry.kind), "MARK");
    lex_copy(entry.clip, sizeof(entry.clip), clip_id);
    entry.frame = frame;
    entry.had_prev = had_prev;
    entry.prev = prev;
    jrn_push(journal, &entry);
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

bool jrn_empty(const Journal *journal) {
    return journal->count == 0;
}

bool jrn_replay_last(Journal *journal, Registry *reg) {
    if (journal->count == 0) {
        return false;
    }
    int last = (journal->head + journal->count - 1) % JRN_MAX_DEPTH;
    JournalEntry entry = journal->entries[last];
    journal->count -= 1;
    Clip *clip = reg_find(reg, entry.clip);
    if (strcmp(entry.kind, "ADD") == 0) {
        reg_remove(reg, entry.clip);
    } else if (clip != NULL) {
        bool had_prev = false;
        int64_t prev = 0;
        if (entry.had_prev) {
            dom_apply_mark(clip, entry.frame, entry.prev, &had_prev, &prev);
        } else {
            dom_clear_mark(clip, entry.frame, &had_prev, &prev);
        }
    }
    reg_note(reg, "rollbacks");
    return true;
}
