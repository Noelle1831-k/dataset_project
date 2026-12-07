#include "app.h"

void add_file(FileStore *store, History *history, char **args, size_t argc, char *out, size_t cap) {
    FileItem record;
    if (!parse_record(args, argc, &record)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!store_insert(store, &record)) {
        snprintf(out, cap, "ERR CONFLICT");
        return;
    }
    history_record(history, HIST_ADD, &record);
    snprintf(out, cap, "OK ADD %d", record.id);
}

void update_file(FileStore *store, History *history, char **args, size_t argc, char *out, size_t cap) {
    if (argc != 5) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    FileItem record;
    if (!parse_record(args, argc, &record)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    FileItem *old = store_find(store, record.id);
    if (old == NULL) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    history_record(history, HIST_UPDATE, old);
    store_replace(store, &record);
    snprintf(out, cap, "OK UPDATE %d", record.id);
}

void delete_file(FileStore *store, History *history, char **args, size_t argc, char *out, size_t cap) {
    if (argc != 1) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int id = 0;
    if (!parse_id(args[0], &id)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    FileItem removed;
    if (!store_remove(store, id, &removed)) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    history_record(history, HIST_DELETE, &removed);
    snprintf(out, cap, "OK DELETE %d", id);
}
