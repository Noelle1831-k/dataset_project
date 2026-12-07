#include "app.h"

const char *err_name(int code) {
    if (code == ERR_ARG) {
        return "ARG";
    }
    if (code == ERR_DUP_ID) {
        return "DUP_ID";
    }
    if (code == ERR_NO_ID) {
        return "NO_ID";
    }
    if (code == ERR_EMPTY_HISTORY) {
        return "EMPTY_HISTORY";
    }
    return "CMD";
}

int build_item(long long item_id, const char *name, const char *cat, long long qty,
               long long value, long long expires, Item *out) {
    if (!p_in_range(item_id, 1, 999999)) {
        return 0;
    }
    if (!p_is_token(name) || !p_is_token(cat)) {
        return 0;
    }
    if (!p_in_range(qty, 0, MAX_QTY) || !p_in_range(value, 0, MAX_VALUE)) {
        return 0;
    }
    if (!p_in_range(expires, 0, MAX_EXPIRES)) {
        return 0;
    }
    out->id = (int)item_id;
    snprintf(out->name, sizeof(out->name), "%s", name);
    snprintf(out->cat, sizeof(out->cat), "%s", cat);
    out->qty = (int)qty;
    out->value = (int)value;
    out->expires = (int)expires;
    return 1;
}

int add_item(Store *store, char (*tok)[TOK_LEN], int nt, HistoryEntry *entry, OutBuf *out) {
    long long item_id = 0;
    long long nums[3];
    Item item;
    if (nt != 6) {
        return ERR_ARG;
    }
    if (!p_parse_int(tok[0], &item_id) || !p_parse_fields(tok, 3, 3, nums)) {
        return ERR_ARG;
    }
    if (!build_item(item_id, tok[1], tok[2], nums[0], nums[1], nums[2], &item)) {
        return ERR_ARG;
    }
    if (store_has(store, item.id)) {
        return ERR_DUP_ID;
    }
    if (store_at_capacity(store)) {
        return ERR_ARG;
    }
    store_put(store, &item);
    snprintf(entry->kind, sizeof(entry->kind), "ADD");
    entry->id = item.id;
    entry->touched_count = 0;
    out_addf(out, "OK ADD %lld %lld", (long long)item.id, item_total(&item));
    return ERR_NONE;
}

int update_item(Store *store, char (*tok)[TOK_LEN], int nt, HistoryEntry *entry, OutBuf *out) {
    long long nums[4];
    Item *current = NULL;
    Item before;
    if (nt != 4) {
        return ERR_ARG;
    }
    if (!p_parse_fields(tok, 0, 4, nums)) {
        return ERR_ARG;
    }
    current = store_get(store, (int)nums[0]);
    if (current == NULL) {
        return ERR_NO_ID;
    }
    if (!p_in_range(nums[1], 0, MAX_QTY) || !p_in_range(nums[2], 0, MAX_VALUE)) {
        return ERR_ARG;
    }
    if (!p_in_range(nums[3], 0, MAX_EXPIRES)) {
        return ERR_ARG;
    }
    before = *current;
    current->qty = (int)nums[1];
    current->value = (int)nums[2];
    current->expires = (int)nums[3];
    store->revision += 1;
    snprintf(entry->kind, sizeof(entry->kind), "UPDATE");
    entry->id = before.id;
    entry->item = before;
    entry->touched_count = 0;
    out_addf(out, "OK UPDATE %lld %lld", (long long)before.id, item_total(current));
    return ERR_NONE;
}

int remove_item(Store *store, char (*tok)[TOK_LEN], int nt, HistoryEntry *entry, OutBuf *out) {
    long long item_id = 0;
    Item *current = NULL;
    if (nt != 1) {
        return ERR_ARG;
    }
    if (!p_parse_int(tok[0], &item_id)) {
        return ERR_ARG;
    }
    current = store_get(store, (int)item_id);
    if (current == NULL) {
        return ERR_NO_ID;
    }
    snprintf(entry->kind, sizeof(entry->kind), "REMOVE");
    entry->id = current->id;
    entry->item = *current;
    entry->touched_count = 0;
    store_drop(store, current->id);
    out_add1(out, "OK REMOVE %lld", (long long)entry->id);
    return ERR_NONE;
}

int tick_items(Store *store, char (*tok)[TOK_LEN], int nt, HistoryEntry *entry, OutBuf *out) {
    long long steps = 0;
    int expired[MAX_ITEMS];
    int expired_count = 0;
    int warn_exp[MAX_ITEMS];
    int warn_id[MAX_ITEMS];
    int warn_count = 0;
    int i = 0;
    int cursor = 0;
    if (nt != 1) {
        return ERR_ARG;
    }
    if (!p_parse_int(tok[0], &steps) || !p_in_range(steps, 1, 10000)) {
        return ERR_ARG;
    }
    entry->touched_count = 0;
    for (i = 0; i < store->count; i += 1) {
        Item *item = &store->items[i];
        entry->touched_ids[entry->touched_count] = item->id;
        entry->touched_expires[entry->touched_count] = item->expires;
        entry->touched_count += 1;
        if (item->expires == 0) {
            continue;
        }
        if (item->expires <= (int)steps) {
            item->expires = 0;
            expired[expired_count] = item->id;
            expired_count += 1;
        } else {
            item->expires = item->expires - (int)steps;
        }
    }
    store->revision += 1;
    snprintf(entry->kind, sizeof(entry->kind), "TICK");
    out_addf(out, "OK TICK %lld %lld", steps, (long long)expired_count);
    for (i = 0; i < expired_count; i += 1) {
        out_add1(out, "EXPIRE %lld", (long long)expired[i]);
    }
    for (i = 0; i < store->count; i += 1) {
        Item *item = &store->items[i];
        if (item->expires > 0 && item->expires <= 3) {
            warn_exp[warn_count] = item->expires;
            warn_id[warn_count] = item->id;
            warn_count += 1;
        }
    }
    for (i = 0; i < warn_count; i += 1) {
        int best = i;
        for (cursor = i + 1; cursor < warn_count; cursor += 1) {
            if (warn_exp[cursor] < warn_exp[best]) {
                best = cursor;
                continue;
            }
            if (warn_exp[cursor] == warn_exp[best] && warn_id[cursor] < warn_id[best]) {
                best = cursor;
            }
        }
        if (best != i) {
            int tmp_exp = warn_exp[i];
            int tmp_id = warn_id[i];
            warn_exp[i] = warn_exp[best];
            warn_id[i] = warn_id[best];
            warn_exp[best] = tmp_exp;
            warn_id[best] = tmp_id;
        }
    }
    for (i = 0; i < warn_count; i += 1) {
        out_addf(out, "WARN %lld %lld", (long long)warn_id[i], (long long)warn_exp[i]);
    }
    return ERR_NONE;
}
