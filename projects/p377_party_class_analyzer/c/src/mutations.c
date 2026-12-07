#include "app.h"

void mutation_add(Store *store, char *args[], int count) {
    if (count != 7) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *cid = args[0];
    const char *name = args[1];
    if (!valid_token(cid, 16) || !valid_token(name, 24)) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *role = canonical_role(args[2]);
    if (role == NULL) {
        printf("ERR ROLE\n");
        return;
    }
    int values[4];
    for (int index = 0; index < 4; index += 1) {
        if (!parse_int_arg(args[index + 3], &values[index])) {
            printf("ERR ARG\n");
            return;
        }
    }
    int atk = values[0];
    int dfn = values[1];
    int util = values[2];
    int cost = values[3];
    if (atk < 0 || atk > 100 || dfn < 0 || dfn > 100) {
        printf("ERR RANGE\n");
        return;
    }
    if (util < 0 || util > 100 || cost < 0 || cost > 1000) {
        printf("ERR RANGE\n");
        return;
    }
    if (store->class_count >= MAX_CLASSES) {
        printf("ERR FULL\n");
        return;
    }
    if (store_find(store, cid) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    ClassItem item;
    memset(&item, 0, sizeof(item));
    store_copy_text(item.cid, CID_LEN, cid);
    store_copy_text(item.name, NAME_LEN, name);
    store_copy_text(item.role, 8, role);
    item.atk = atk;
    item.dfn = dfn;
    item.util = util;
    item.cost = cost;
    store_add_class(store, &item);
    printf("OK ADD id=%s\n", cid);
}

void mutation_update(Store *store, char *args[], int count) {
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *cid = args[0];
    if (!valid_token(cid, 16)) {
        printf("ERR SYNTAX\n");
        return;
    }
    ClassItem *item = store_find(store, cid);
    if (item == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    int values[4];
    for (int index = 0; index < 4; index += 1) {
        if (!parse_int_arg(args[index + 1], &values[index])) {
            printf("ERR ARG\n");
            return;
        }
    }
    int atk = values[0];
    int dfn = values[1];
    int util = values[2];
    int cost = values[3];
    if (atk < 0 || atk > 100 || dfn < 0 || dfn > 100) {
        printf("ERR RANGE\n");
        return;
    }
    if (util < 0 || util > 100 || cost < 0 || cost > 1000) {
        printf("ERR RANGE\n");
        return;
    }
    history_push_update(store, item);
    item->atk = atk;
    item->dfn = dfn;
    item->util = util;
    item->cost = cost;
    printf("OK UPDATE id=%s\n", cid);
}

void mutation_pick(Store *store, char *args[], int count) {
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *cid = args[0];
    if (!valid_token(cid, 16)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (store_find(store, cid) == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    if (store_party_index(store, cid) >= 0) {
        printf("ERR DUP\n");
        return;
    }
    if (store->party_size >= store->cap) {
        printf("ERR FULL\n");
        return;
    }
    store_copy_text(store->party[store->party_size], CID_LEN, cid);
    store->party_size += 1;
    history_push_pick(store, cid);
    printf("OK PICK id=%s size=%d\n", cid, store->party_size);
}

void mutation_drop(Store *store, char *args[], int count) {
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *cid = args[0];
    if (!valid_token(cid, 16)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int index = store_party_index(store, cid);
    if (index < 0) {
        printf("ERR MISSING\n");
        return;
    }
    for (int slot = index; slot + 1 < store->party_size; slot += 1) {
        store_copy_text(store->party[slot], CID_LEN, store->party[slot + 1]);
    }
    store->party_size -= 1;
    history_push_drop(store, cid, index);
    printf("OK DROP id=%s size=%d\n", cid, store->party_size);
}
