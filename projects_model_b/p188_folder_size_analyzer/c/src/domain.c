#include "common.h"

void dom_make_folder(Folder *folder, const char *fid, const char *parent,
                     int64_t size, int64_t files) {
    memset(folder, 0, sizeof(*folder));
    strncpy(folder->fid, fid, MAX_ID);
    folder->fid[MAX_ID] = '\0';
    strncpy(folder->parent, parent, MAX_ID);
    folder->parent[MAX_ID] = '\0';
    folder->size = size;
    folder->files = files;
}

int dom_alerting(const Folder *folder) {
    return folder->size >= ALERT_BYTES;
}

StatusCode dom_check_linkage(const Registry *registry, const char *fid,
                             const char *parent) {
    char node[MAX_ID + 1];
    int hops = 0;
    if (strcmp(parent, "ROOT") == 0) {
        return ST_OK;
    }
    if (strcmp(parent, fid) == 0) {
        return ST_CYCLE;
    }
    if (reg_lookup_const(registry, parent) == NULL) {
        return ST_NOT_FOUND;
    }
    strncpy(node, parent, MAX_ID);
    node[MAX_ID] = '\0';
    while (strcmp(node, "ROOT") != 0 && hops <= MAX_DEPTH) {
        const Folder *entry = reg_lookup_const(registry, node);
        if (entry == NULL) {
            return ST_OK;
        }
        if (strcmp(entry->parent, fid) == 0) {
            return ST_CYCLE;
        }
        strncpy(node, entry->parent, MAX_ID);
        node[MAX_ID] = '\0';
        ++hops;
    }
    if (hops > MAX_DEPTH) {
        return ST_CYCLE;
    }
    return ST_OK;
}

int64_t dom_depth(const Registry *registry, const char *parent) {
    char node[MAX_ID + 1];
    int64_t depth = 0;
    strncpy(node, parent, MAX_ID);
    node[MAX_ID] = '\0';
    while (strcmp(node, "ROOT") != 0 && depth <= MAX_DEPTH) {
        const Folder *entry = reg_lookup_const(registry, node);
        if (entry == NULL) {
            break;
        }
        ++depth;
        strncpy(node, entry->parent, MAX_ID);
        node[MAX_ID] = '\0';
    }
    return depth;
}
