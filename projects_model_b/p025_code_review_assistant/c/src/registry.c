#include "common.h"

StatusCode reg_add_file(Registry *registry, const FileRec *record) {
    for (int i = 0; i < registry->nfiles; i++) {
        if (strcmp(registry->files[i].id, record->id) == 0) return ST_DUP;
    }
    if (registry->nfiles >= MAX_FILES) return ST_FULL;
    registry->files[registry->nfiles++] = *record;
    return ST_OK;
}

StatusCode reg_add_issue(Registry *registry, const IssueRec *record) {
    for (int i = 0; i < registry->nissues; i++) {
        if (strcmp(registry->issues[i].id, record->id) == 0) return ST_DUP;
    }
    if (registry->nissues >= MAX_ISSUES) return ST_FULL;
    registry->issues[registry->nissues++] = *record;
    return ST_OK;
}

FileRec *reg_file(Registry *registry, const char *id) {
    for (int i = 0; i < registry->nfiles; i++) {
        if (strcmp(registry->files[i].id, id) == 0) return &registry->files[i];
    }
    return NULL;
}

IssueRec *reg_issue(Registry *registry, const char *id) {
    for (int i = 0; i < registry->nissues; i++) {
        if (strcmp(registry->issues[i].id, id) == 0) return &registry->issues[i];
    }
    return NULL;
}

StatusCode reg_drop_issue(Registry *registry, const char *id) {
    for (int i = 0; i < registry->nissues; i++) {
        if (strcmp(registry->issues[i].id, id) == 0) {
            registry->issues[i] = registry->issues[registry->nissues - 1];
            registry->nissues--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_copy(Registry *dest, const Registry *source) { *dest = *source; }
