#include "common.h"

Note *reg_find_any(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->note_count; index += 1) {
        if (strcmp(registry->notes[index].id, ident) == 0) {
            return &registry->notes[index];
        }
    }
    return NULL;
}

Note *reg_find_active(Registry *registry, const char *ident) {
    Note *note = reg_find_any(registry, ident);
    if (note == NULL || !note->active) {
        return NULL;
    }
    return note;
}

StatusCode reg_add(Registry *registry, const Note *note) {
    if (reg_find_any(registry, note->id) != NULL) {
        err_set("EXISTS");
        return ST_BAD_ARG;
    }
    if (registry->note_count >= MAX_NOTES) {
        err_set("CAPACITY");
        return ST_BAD_ARG;
    }
    registry->notes[registry->note_count] = *note;
    registry->note_count += 1;
    return ST_OK;
}

int reg_active_notes(Registry *registry, Note output[MAX_NOTES]) {
    int count = 0;
    for (int index = 0; index < registry->note_count; index += 1) {
        if (registry->notes[index].active) {
            output[count] = registry->notes[index];
            count += 1;
        }
    }
    return count;
}

static int reg_index(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->note_count; index += 1) {
        if (strcmp(registry->notes[index].id, ident) == 0) {
            return index;
        }
    }
    return -1;
}

void reg_degrees(Registry *registry, const char *ident, int *outgoing, int *incoming) {
    int out_count = 0;
    int in_count = 0;
    for (int index = 0; index < registry->link_count; index += 1) {
        Link edge = registry->links[index];
        Note *source = &registry->notes[edge.from];
        Note *target = &registry->notes[edge.to];
        if (strcmp(source->id, ident) == 0 && target->active) {
            out_count += 1;
        }
        if (strcmp(target->id, ident) == 0 && source->active) {
            in_count += 1;
        }
    }
    *outgoing = out_count;
    *incoming = in_count;
}

bool reg_linked(Registry *registry, const char *ident) {
    int outgoing = 0;
    int incoming = 0;
    reg_degrees(registry, ident, &outgoing, &incoming);
    return outgoing + incoming > 0;
}

bool reg_has_link(Registry *registry, const char *source, const char *target) {
    for (int index = 0; index < registry->link_count; index += 1) {
        Link edge = registry->links[index];
        if (strcmp(registry->notes[edge.from].id, source) == 0 &&
            strcmp(registry->notes[edge.to].id, target) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode reg_add_link(Registry *registry, const char *source, const char *target) {
    if (reg_has_link(registry, source, target)) {
        err_set("LINK_EXISTS");
        return ST_BAD_ARG;
    }
    int from = reg_index(registry, source);
    int to = reg_index(registry, target);
    if (from < 0 || to < 0) {
        err_set("NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (registry->link_count >= MAX_LINKS) {
        err_set("CAPACITY");
        return ST_BAD_ARG;
    }
    registry->links[registry->link_count].from = from;
    registry->links[registry->link_count].to = to;
    registry->link_count += 1;
    return ST_OK;
}

void reg_snapshot(Registry *registry, Registry *output) {
    *output = *registry;
}
