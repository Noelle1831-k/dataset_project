#include "app.h"

static int read_fields(const Tokens *tk, int pos,
                       int *days, int *start, int *kind, int *prio) {
    int parsed_kind = parse_kind(tk->tokens[pos + 2]);
    if (!parse_int(tk->tokens[pos], 1, 60, days)) {
        return 0;
    }
    if (!parse_int(tk->tokens[pos + 1], 1, 365, start)) {
        return 0;
    }
    if (parsed_kind < 0) {
        return 0;
    }
    if (!parse_int(tk->tokens[pos + 3], 1, 9, prio)) {
        return 0;
    }
    if (*start + *days - 1 > 365) {
        return 0;
    }
    *kind = parsed_kind;
    return 1;
}

static int overlaps(Store *st, const char *emp, int start, int days, int skip_id) {
    int last = start + days - 1;
    int i = 0;
    while (i < st->nreq) {
        Request *row = &st->requests[i];
        if (strcmp(row->emp, emp) != 0 || row->status != ST_APPROVED) {
            i += 1;
            continue;
        }
        if (row->id == skip_id) {
            i += 1;
            continue;
        }
        if (start <= row->start + row->days - 1 && row->start <= last) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

static void prepare_entry(Entry *entry, const char *action, const Request *row,
                          const char *emp, int old_limit, int has_row) {
    memset(entry, 0, sizeof(Entry));
    strncpy(entry->action, action, 7);
    entry->action[7] = '\0';
    entry->has_row = has_row;
    entry->old_limit = old_limit;
    if (row != NULL) {
        entry->row = *row;
    }
    if (emp != NULL) {
        strncpy(entry->emp, emp, 24);
        entry->emp[24] = '\0';
    }
}

void cmd_add(Store *st, History *hist, const Tokens *tk) {
    if (tk->count != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_emp(tk->tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    int days = 0;
    int start = 0;
    int kind = -1;
    int prio = 0;
    if (!read_fields(tk, 2, &days, &start, &kind, &prio)) {
        printf("ERR ARG\n");
        return;
    }
    Employee *ledger = store_ensure_emp(st, tk->tokens[1]);
    if (ledger == NULL || st->next_id > 999999) {
        printf("ERR LIMIT\n");
        return;
    }
    Request row;
    memset(&row, 0, sizeof(Request));
    row.id = st->next_id;
    strncpy(row.emp, tk->tokens[1], 24);
    row.emp[24] = '\0';
    row.days = days;
    row.start = start;
    row.kind = kind;
    row.status = ST_PENDING;
    row.priority = prio;
    if (!store_insert_req(st, &row)) {
        printf("ERR LIMIT\n");
        return;
    }
    st->next_id += 1;
    Entry entry;
    prepare_entry(&entry, "ADD", &row, NULL, 0, 1);
    history_push(hist, &entry);
    printf("OK ADD %d PENDING\n", row.id);
}

void cmd_update(Store *st, History *hist, const Tokens *tk) {
    if (tk->count != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    int rid = 0;
    if (!parse_int(tk->tokens[1], 1, 999999, &rid)) {
        printf("ERR ARG\n");
        return;
    }
    int days = 0;
    int start = 0;
    int kind = -1;
    int prio = 0;
    if (!read_fields(tk, 2, &days, &start, &kind, &prio)) {
        printf("ERR ARG\n");
        return;
    }
    Request *row = store_find_req(st, rid);
    if (row == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (row->status != ST_PENDING) {
        printf("ERR STATE\n");
        return;
    }
    Entry entry;
    prepare_entry(&entry, "UPDATE", row, NULL, 0, 1);
    history_push(hist, &entry);
    row->days = days;
    row->start = start;
    row->kind = kind;
    row->priority = prio;
    printf("OK UPDATE %d\n", rid);
}

void cmd_del(Store *st, History *hist, const Tokens *tk) {
    if (tk->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int rid = 0;
    if (!parse_int(tk->tokens[1], 1, 999999, &rid)) {
        printf("ERR ARG\n");
        return;
    }
    Request *row = store_find_req(st, rid);
    if (row == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    Entry entry;
    prepare_entry(&entry, "DEL", row, NULL, 0, 1);
    history_push(hist, &entry);
    if (row->status == ST_APPROVED) {
        Employee *ledger = store_find_emp(st, row->emp);
        if (ledger != NULL) {
            ledger->used -= row->days;
            if (ledger->used < 0) {
                ledger->used = 0;
            }
        }
    }
    store_remove_req(st, rid);
    printf("OK DEL %d\n", rid);
}

void cmd_approve(Store *st, History *hist, const Tokens *tk) {
    if (tk->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int rid = 0;
    if (!parse_int(tk->tokens[1], 1, 999999, &rid)) {
        printf("ERR ARG\n");
        return;
    }
    Request *row = store_find_req(st, rid);
    if (row == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (row->status != ST_PENDING) {
        printf("ERR STATE\n");
        return;
    }
    Employee *ledger = store_ensure_emp(st, row->emp);
    if (ledger == NULL) {
        printf("ERR LIMIT\n");
        return;
    }
    if (ledger->used + row->days > ledger->limit) {
        printf("ERR BALANCE\n");
        return;
    }
    if (overlaps(st, row->emp, row->start, row->days, row->id)) {
        printf("ERR OVERLAP\n");
        return;
    }
    Entry entry;
    prepare_entry(&entry, "APPROVE", row, NULL, 0, 1);
    history_push(hist, &entry);
    row->status = ST_APPROVED;
    ledger->used += row->days;
    printf("OK APPROVE %d %d\n", rid, ledger->used);
}

void cmd_reject(Store *st, History *hist, const Tokens *tk) {
    if (tk->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int rid = 0;
    if (!parse_int(tk->tokens[1], 1, 999999, &rid)) {
        printf("ERR ARG\n");
        return;
    }
    Request *row = store_find_req(st, rid);
    if (row == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (row->status != ST_PENDING) {
        printf("ERR STATE\n");
        return;
    }
    Entry entry;
    prepare_entry(&entry, "REJECT", row, NULL, 0, 1);
    history_push(hist, &entry);
    row->status = ST_REJECTED;
    printf("OK REJECT %d\n", rid);
}

void cmd_setlimit(Store *st, History *hist, const Tokens *tk) {
    if (tk->count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int limit = 0;
    if (!valid_emp(tk->tokens[1]) || !parse_int(tk->tokens[2], 1, 60, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    Employee *ledger = store_ensure_emp(st, tk->tokens[1]);
    if (ledger == NULL) {
        printf("ERR LIMIT\n");
        return;
    }
    Entry entry;
    prepare_entry(&entry, "LIMIT", NULL, tk->tokens[1], ledger->limit, 0);
    history_push(hist, &entry);
    ledger->limit = limit;
    printf("OK LIMIT %s %d\n", tk->tokens[1], limit);
}
