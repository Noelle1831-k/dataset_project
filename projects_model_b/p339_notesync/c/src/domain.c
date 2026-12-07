#include "common.h"

StatusCode dom_assert(const Note *note) {
    if (note->version < 1 || note->words < 0 || note->words > MAX_WORDS ||
        note->collab_count < 0 || note->collab_count > MAX_COLLABORATORS) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

int dom_is_active(const Note *note) {
    return note->active != 0;
}

const char *dom_size_policy(int64_t words) {
    if (words <= 100) {
        return "small";
    }
    if (words <= 1000) {
        return "medium";
    }
    return "large";
}

ErrorCode dom_make_note(Note *note, const char *id, const char *owner,
                        const char *tag, int64_t words) {
    if (words < 0 || words > MAX_WORDS) {
        return ERR_RANGE;
    }
    memset(note, 0, sizeof(*note));
    snprintf(note->id, sizeof(note->id), "%s", id);
    snprintf(note->owner, sizeof(note->owner), "%s", owner);
    snprintf(note->tag, sizeof(note->tag), "%s", tag);
    note->words = words;
    note->version = 1;
    note->active = 1;
    return ERR_NONE;
}

ErrorCode dom_add_collaborator(Note *note, const char *actor) {
    for (int index = 0; index < note->collab_count; ++index) {
        if (strcmp(note->collaborators[index], actor) == 0) {
            return ERR_STATE;
        }
    }
    if (note->collab_count >= MAX_COLLABORATORS) {
        return ERR_STATE;
    }
    snprintf(note->collaborators[note->collab_count],
             sizeof(note->collaborators[note->collab_count]), "%s", actor);
    note->collab_count += 1;
    return ERR_NONE;
}

static int compare_text(const void *left, const void *right) {
    const char *const *a = (const char *const *)left;
    const char *const *b = (const char *const *)right;
    return strcmp(*a, *b);
}

ErrorCode dom_collaborators_text(const Note *note, char *out, size_t cap) {
    const char *ordered[MAX_COLLABORATORS];
    size_t offset = 0;
    if (note->collab_count == 0) {
        snprintf(out, cap, "-");
        return ERR_NONE;
    }
    for (int index = 0; index < note->collab_count; ++index) {
        ordered[index] = note->collaborators[index];
    }
    qsort(ordered, (size_t)note->collab_count, sizeof(ordered[0]), compare_text);
    out[0] = '\0';
    for (int index = 0; index < note->collab_count; ++index) {
        int written = snprintf(out + offset, cap - offset, "%s%s",
                               index == 0 ? "" : ",", ordered[index]);
        if (written < 0 || (size_t)written >= cap - offset) {
            return ERR_STATE;
        }
        offset += (size_t)written;
    }
    return ERR_NONE;
}
