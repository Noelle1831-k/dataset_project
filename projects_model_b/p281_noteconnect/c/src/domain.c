#include "common.h"

static bool ensure_link_capacity(Note *note, size_t needed) {
    if (needed <= note->link_cap) {
        return true;
    }
    size_t next = note->link_cap == 0 ? 4 : note->link_cap * 2;
    while (next < needed) {
        next *= 2;
    }
    char **grown = (char **)realloc(note->links, next * sizeof(char *));
    if (grown == NULL) {
        return false;
    }
    note->links = grown;
    note->link_cap = next;
    return true;
}

static bool link_add(Note *note, const char *target) {
    if (!ensure_link_capacity(note, note->link_count + 1)) {
        return false;
    }
    size_t length = strlen(target) + 1;
    char *copy = (char *)malloc(length);
    if (copy == NULL) {
        return false;
    }
    memcpy(copy, target, length);
    note->links[note->link_count] = copy;
    ++note->link_count;
    return true;
}

static void link_remove(Note *note, const char *target) {
    for (size_t index = 0; index < note->link_count; ++index) {
        if (strcmp(note->links[index], target) == 0) {
            free(note->links[index]);
            for (size_t move = index + 1; move < note->link_count; ++move) {
                note->links[move - 1] = note->links[move];
            }
            --note->link_count;
            return;
        }
    }
}

void dom_note_init(Note *note, const char *id, const char *title,
                   const char *tag, int64_t score) {
    snprintf(note->id, sizeof(note->id), "%s", id);
    snprintf(note->title, sizeof(note->title), "%s", title);
    snprintf(note->tag, sizeof(note->tag), "%s", tag);
    note->score = score;
    note->links = NULL;
    note->link_count = 0;
    note->link_cap = 0;
}

void dom_note_free(Note *note) {
    for (size_t index = 0; index < note->link_count; ++index) {
        free(note->links[index]);
    }
    free(note->links);
    note->links = NULL;
    note->link_count = 0;
    note->link_cap = 0;
}

void dom_note_clone(const Note *source, Note *target) {
    dom_note_init(target, source->id, source->title, source->tag, source->score);
    for (size_t index = 0; index < source->link_count; ++index) {
        link_add(target, source->links[index]);
    }
}

bool dom_has_link(const Note *note, const char *target) {
    for (size_t index = 0; index < note->link_count; ++index) {
        if (strcmp(note->links[index], target) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode dom_link_notes(Registry *reg, const char *source,
                          const char *target) {
    if (strcmp(source, target) == 0) {
        return ST_BAD_ARG;
    }
    Note *left = reg_find(reg, source);
    Note *right = reg_find(reg, target);
    if (left == NULL || right == NULL) {
        return ST_NOT_FOUND;
    }
    if (dom_has_link(left, target)) {
        return ST_EXISTS;
    }
    link_add(left, target);
    link_add(right, source);
    return ST_OK;
}

void dom_unlink_all(Registry *reg, const char *id) {
    Note *center = reg_find(reg, id);
    if (center == NULL) {
        return;
    }
    for (size_t index = 0; index < center->link_count; ++index) {
        Note *other = reg_find(reg, center->links[index]);
        if (other != NULL) {
            link_remove(other, id);
        }
    }
    for (size_t index = 0; index < center->link_count; ++index) {
        free(center->links[index]);
    }
    center->link_count = 0;
}

bool dom_should_alert(int64_t score) {
    return score >= NC_ALERT_SCORE;
}
