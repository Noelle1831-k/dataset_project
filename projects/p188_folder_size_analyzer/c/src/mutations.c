#include "app.h"

void cmd_add(State *st, char args[][TOKEN_LEN], int argc) {
    if (argc != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    int fid = 0;
    int parent = 0;
    long long size = 0;
    long long files = 0;
    if (!parse_id(args[0], &fid) || !parse_parent(args[1], &parent) ||
        !parse_nonneg(args[3], &size) || !parse_nonneg(args[4], &files)) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_name(args[2])) {
        printf("ERR ARG\n");
        return;
    }
    if (st->count >= MAX_FOLDERS) {
        printf("ERR LIMIT\n");
        return;
    }
    if (find_folder(st, fid) != NULL) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (parent != 0 && find_folder(st, parent) == NULL) {
        printf("ERR PARENT\n");
        return;
    }
    Folder record;
    memset(&record, 0, sizeof(Folder));
    record.id = fid;
    record.parent = parent;
    size_t name_len = strlen(args[2]);
    memcpy(record.name, args[2], name_len + 1);
    record.size = size;
    record.files = files;
    char path[PATH_BUF];
    folder_path(st, &record, path);
    if (path_exists(st, path) != NULL) {
        printf("ERR DUP_PATH\n");
        return;
    }
    insert_folder(st, &record);
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.kind = 1;
    entry.id_count = 1;
    entry.ids[0] = fid;
    record_entry(st, &entry);
    printf("OK ADD %d %s\n", fid, path);
}

void cmd_update(State *st, char args[][TOKEN_LEN], int argc) {
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int fid = 0;
    long long size = 0;
    long long files = 0;
    if (!parse_id(args[0], &fid) || !parse_nonneg(args[1], &size) ||
        !parse_nonneg(args[2], &files)) {
        printf("ERR ARG\n");
        return;
    }
    Folder *folder = find_folder(st, fid);
    if (folder == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.kind = 2;
    entry.id = fid;
    entry.size = folder->size;
    entry.files = folder->files;
    record_entry(st, &entry);
    folder->size = size;
    folder->files = files;
    long long total_size = 0;
    long long total_files = 0;
    subtree_total(st, fid, &total_size, &total_files);
    printf("OK UPD %d %lld\n", fid, total_size);
}

void cmd_delete(State *st, char args[][TOKEN_LEN], int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int fid = 0;
    if (!parse_id(args[0], &fid)) {
        printf("ERR ARG\n");
        return;
    }
    Folder *folder = find_folder(st, fid);
    if (folder == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Folder snapshot[MAX_FOLDERS];
    snapshot[0] = *folder;
    int removed = 1 + descendant_rows(st, fid, snapshot + 1);
    for (int i = removed - 1; i >= 0; i -= 1) {
        remove_folder(st, snapshot[i].id);
    }
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    entry.kind = 3;
    entry.records = (Folder *)malloc((size_t)removed * sizeof(Folder));
    if (entry.records != NULL) {
        memcpy(entry.records, snapshot, (size_t)removed * sizeof(Folder));
        entry.record_count = removed;
    }
    record_entry(st, &entry);
    printf("OK DEL %d %d\n", fid, removed);
}
