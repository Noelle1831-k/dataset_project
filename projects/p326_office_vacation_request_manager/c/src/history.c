#include "app.h"

void history_init(History *hist) {
    memset(hist, 0, sizeof(History));
}

void history_push(History *hist, const Entry *entry) {
    if (hist->count >= HISTORY_CAP) {
        int move = 1;
        while (move < HISTORY_CAP) {
            hist->entries[move - 1] = hist->entries[move];
            move += 1;
        }
        hist->count -= 1;
    }
    hist->entries[hist->count] = *entry;
    hist->count += 1;
    hist->seq += 1;
}

int history_pop(History *hist, Entry *out) {
    if (hist->count <= 0) {
        return 0;
    }
    hist->count -= 1;
    *out = hist->entries[hist->count];
    return 1;
}

static void restore_fields(Request *row, const Request *snap) {
    row->days = snap->days;
    row->start = snap->start;
    row->kind = snap->kind;
    row->priority = snap->priority;
    row->status = snap->status;
}

static void refund(Store *st, const char *emp, int days) {
    Employee *ledger = store_find_emp(st, emp);
    if (ledger == NULL) {
        return;
    }
    ledger->used -= days;
    if (ledger->used < 0) {
        ledger->used = 0;
    }
}

void apply_undo(Store *st, History *hist, const Tokens *tk) {
    (void)tk;
    Entry entry;
    if (!history_pop(hist, &entry)) {
        printf("ERR EMPTY\n");
        return;
    }
    int rid = entry.has_row ? entry.row.id : 0;
    if (strcmp(entry.action, "ADD") == 0) {
        store_remove_req(st, rid);
    } else if (strcmp(entry.action, "UPDATE") == 0) {
        Request *row = store_find_req(st, rid);
        if (row != NULL) {
            restore_fields(row, &entry.row);
        }
    } else if (strcmp(entry.action, "DEL") == 0) {
        store_insert_req(st, &entry.row);
        if (entry.row.status == ST_APPROVED) {
            Employee *ledger = store_ensure_emp(st, entry.row.emp);
            if (ledger != NULL) {
                ledger->used += entry.row.days;
            }
        }
    } else if (strcmp(entry.action, "APPROVE") == 0) {
        Request *row = store_find_req(st, rid);
        if (row != NULL) {
            row->status = ST_PENDING;
            refund(st, row->emp, row->days);
        }
    } else if (strcmp(entry.action, "REJECT") == 0) {
        Request *row = store_find_req(st, rid);
        if (row != NULL) {
            row->status = ST_PENDING;
        }
    } else if (strcmp(entry.action, "LIMIT") == 0) {
        Employee *ledger = store_find_emp(st, entry.emp);
        if (ledger != NULL) {
            ledger->limit = entry.old_limit;
        }
        rid = 0;
    }
    printf("OK UNDO %s %d\n", entry.action, rid);
}

void cmd_history(Store *st, History *hist, const Tokens *tk) {
    (void)st;
    if (tk->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    printf("HISTORY %d\n", hist->count);
    int i = 0;
    while (i < hist->count) {
        Entry *entry = &hist->entries[i];
        int rid = entry->has_row ? entry->row.id : 0;
        printf("H %d %s %d\n", i + 1, entry->action, rid);
        i += 1;
    }
}
