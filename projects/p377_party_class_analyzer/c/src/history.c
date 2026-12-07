#include "app.h"

#define KIND_PICK 1
#define KIND_DROP 2
#define KIND_UPDATE 3

static void history_push(Store *store, const HistoryRec *record) {
    if (store->history_count >= MAX_HISTORY) {
        for (int slot = 1; slot < store->history_count; slot += 1) {
            store->history[slot - 1] = store->history[slot];
        }
        store->history_count -= 1;
    }
    store->history[store->history_count] = *record;
    store->history_count += 1;
}

void history_push_pick(Store *store, const char *cid) {
    HistoryRec record;
    memset(&record, 0, sizeof(record));
    record.kind = KIND_PICK;
    store_copy_text(record.cid, CID_LEN, cid);
    history_push(store, &record);
}

void history_push_drop(Store *store, const char *cid, int index) {
    HistoryRec record;
    memset(&record, 0, sizeof(record));
    record.kind = KIND_DROP;
    record.index = index;
    store_copy_text(record.cid, CID_LEN, cid);
    history_push(store, &record);
}

void history_push_update(Store *store, const ClassItem *item) {
    HistoryRec record;
    memset(&record, 0, sizeof(record));
    record.kind = KIND_UPDATE;
    record.atk = item->atk;
    record.dfn = item->dfn;
    record.util = item->util;
    record.cost = item->cost;
    store_copy_text(record.cid, CID_LEN, item->cid);
    history_push(store, &record);
}

void history_undo(Store *store) {
    if (store->history_count == 0) {
        printf("ERR UNDO\n");
        return;
    }
    store->history_count -= 1;
    HistoryRec record = store->history[store->history_count];
    if (record.kind == KIND_PICK) {
        int index = store_party_index(store, record.cid);
        if (index >= 0) {
            for (int slot = index; slot + 1 < store->party_size; slot += 1) {
                store_copy_text(store->party[slot], CID_LEN, store->party[slot + 1]);
            }
            store->party_size -= 1;
        }
        printf("OK UNDO PICK id=%s\n", record.cid);
    } else if (record.kind == KIND_DROP) {
        store_insert_party(store, record.cid, record.index);
        printf("OK UNDO DROP id=%s\n", record.cid);
    } else if (record.kind == KIND_UPDATE) {
        ClassItem *item = store_find(store, record.cid);
        if (item == NULL) {
            printf("ERR UNDO\n");
            return;
        }
        item->atk = record.atk;
        item->dfn = record.dfn;
        item->util = record.util;
        item->cost = record.cost;
        printf("OK UNDO UPDATE id=%s\n", record.cid);
    }
}
