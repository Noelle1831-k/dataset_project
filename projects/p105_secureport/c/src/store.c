#include "app.h"

void new_store(Registry *store) {
    store->count = 0;
    store->capacity = SP_MAX_PORTS;
}

int count_ports(const Registry *store) {
    return store->count;
}

bool is_full(const Registry *store) {
    return store->count >= store->capacity;
}

int find_by_id(const Registry *store, const char *pid) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->ports[index].id, pid) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int find_by_binding(const Registry *store, long long port, const char *proto) {
    int index = 0;
    while (index < store->count) {
        const Port *item = &store->ports[index];
        if (item->port == port && strcmp(item->proto, proto) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Port new_port(const char *pid, long long port, const char *proto,
              const char *action, long long score) {
    Port item;
    memset(&item, 0, sizeof(item));
    snprintf(item.id, sizeof(item.id), "%s", pid);
    snprintf(item.proto, sizeof(item.proto), "%s", proto);
    snprintf(item.action, sizeof(item.action), "%s", action);
    item.port = port;
    item.score = score;
    item.hits = 0;
    item.accepted = 0;
    item.denied = 0;
    item.bytes = 0;
    return item;
}

int insert_port(Registry *store, const Port *item) {
    if (store->count >= SP_MAX_PORTS) {
        return 0;
    }
    store->ports[store->count] = *item;
    store->count += 1;
    return 1;
}

int remove_port(Registry *store, const char *pid, Port *removed) {
    int index = find_by_id(store, pid);
    if (index < 0) {
        return 0;
    }
    if (removed != NULL) {
        *removed = store->ports[index];
    }
    int scan = index;
    while (scan + 1 < store->count) {
        store->ports[scan] = store->ports[scan + 1];
        scan += 1;
    }
    store->count -= 1;
    return 1;
}

int replace_port(Registry *store, const char *pid, const Port *snapshot) {
    int index = find_by_id(store, pid);
    if (index < 0) {
        return 0;
    }
    store->ports[index] = *snapshot;
    snprintf(store->ports[index].id, sizeof(store->ports[index].id), "%s", pid);
    return 1;
}
