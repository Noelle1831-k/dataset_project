#include "common.h"

ErrorCode ops_create(Registry *registry, JournalLog *journal, const char *id,
                     const char *owner, int64_t words, const char *tag,
                     char *out, size_t cap) {
    Note note;
    ErrorCode status = dom_make_note(&note, id, owner, tag, words);
    if (status != ERR_NONE) {
        return status;
    }
    status = reg_add(registry, &note);
    if (status != ERR_NONE) {
        return status;
    }
    status = jrn_record(journal, &note, owner, "create");
    if (status != ERR_NONE) {
        return status;
    }
    snprintf(out, cap, "OK CREATE id=%s version=1 size=%s", id,
             dom_size_policy(words));
    return ERR_NONE;
}

ErrorCode ops_edit(Registry *registry, JournalLog *journal, const char *id,
                   int64_t delta, const char *actor, char *out, size_t cap) {
    Note *note = NULL;
    int64_t target;
    ErrorCode status = reg_lookup(registry, id, false, &note);
    if (status != ERR_NONE) {
        return status;
    }
    if (delta == 0) {
        return ERR_STATE;
    }
    target = note->words + delta;
    if (target < 0 || target > MAX_WORDS) {
        return ERR_RANGE;
    }
    reg_set_content(registry, note, target, note->tag, note->owner);
    note->version += 1;
    status = jrn_record(journal, note, actor, "edit");
    if (status != ERR_NONE) {
        return status;
    }
    snprintf(out, cap, "OK EDIT id=%s version=%" PRId64 " words=%" PRId64
             " delta=%" PRId64 " size=%s", id, note->version, target, delta,
             dom_size_policy(target));
    return ERR_NONE;
}

ErrorCode ops_share(Registry *registry, JournalLog *journal, const char *id,
                    const char *actor, char *out, size_t cap) {
    Note *note = NULL;
    ErrorCode status = reg_lookup(registry, id, false, &note);
    if (status != ERR_NONE) {
        return status;
    }
    status = dom_add_collaborator(note, actor);
    if (status != ERR_NONE) {
        return status;
    }
    jrn_event(journal);
    snprintf(out, cap, "OK SHARE id=%s collaborators=%d", id, note->collab_count);
    return ERR_NONE;
}

ErrorCode ops_remove(Registry *registry, JournalLog *journal, const char *id,
                     char *out, size_t cap) {
    Note *note = NULL;
    ErrorCode status = reg_lookup(registry, id, false, &note);
    if (status != ERR_NONE) {
        return status;
    }
    reg_tombstone(registry, note);
    jrn_event(journal);
    snprintf(out, cap, "OK REMOVE id=%s revisions=%zu", id,
             jrn_count(journal, id));
    return ERR_NONE;
}

ErrorCode ops_restore(Registry *registry, JournalLog *journal, const char *id,
                      int64_t version, char *out, size_t cap) {
    Note *note = NULL;
    Revision old;
    bool was_deleted;
    ErrorCode status = reg_lookup(registry, id, true, &note);
    if (status != ERR_NONE) {
        return status;
    }
    status = jrn_select(journal, note, version, &old);
    if (status != ERR_NONE) {
        return status;
    }
    was_deleted = !dom_is_active(note);
    if (was_deleted) {
        note->words = old.words;
        snprintf(note->tag, sizeof(note->tag), "%s", old.tag);
        snprintf(note->owner, sizeof(note->owner), "%s", old.owner);
        note->collab_count = old.collab_count;
        for (int index = 0; index < old.collab_count; ++index) {
            snprintf(note->collaborators[index],
                     sizeof(note->collaborators[index]), "%s",
                     old.collaborators[index]);
        }
        note->active = 1;
        reg_revive(registry, note);
    } else {
        reg_set_content(registry, note, old.words, old.tag, old.owner);
        note->collab_count = old.collab_count;
        for (int index = 0; index < old.collab_count; ++index) {
            snprintf(note->collaborators[index],
                     sizeof(note->collaborators[index]), "%s",
                     old.collaborators[index]);
        }
    }
    note->version += 1;
    status = jrn_record(journal, note, old.actor, "restore");
    if (status != ERR_NONE) {
        return status;
    }
    snprintf(out, cap, "OK RESTORE id=%s version=%" PRId64 " from=%" PRId64
             " words=%" PRId64, id, note->version, version, note->words);
    return ERR_NONE;
}
