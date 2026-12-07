#include "app.h"

static void print_req(const Request *row) {
    printf("REQ %d %s %d %d %s %s %d\n", row->id, row->emp, row->days, row->start,
           kind_name(row->kind), status_name(row->status), row->priority);
}

static int matches_filter(const Request *row, int wanted_status, int wanted_kind) {
    if (wanted_status >= 0 && row->status != wanted_status) {
        return 0;
    }
    if (wanted_kind >= 0 && row->kind != wanted_kind) {
        return 0;
    }
    return 1;
}

static int ledger_parts(Store *st, const char *emp, int *limit, int *used, int *avail) {
    Employee *ledger = store_find_emp(st, emp);
    if (ledger == NULL) {
        return 0;
    }
    *limit = ledger->limit;
    *used = ledger->used;
    if (*used < 0) {
        *used = 0;
    }
    *avail = *limit - *used;
    if (*avail < 0) {
        *avail = 0;
    }
    return 1;
}

void cmd_get(Store *st, const Tokens *tk) {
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
    print_req(row);
}

void cmd_list(Store *st, const Tokens *tk) {
    if (tk->count > 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int wanted_status = -1;
    int wanted_kind = -1;
    if (tk->count >= 2) {
        int value = -1;
        if (!parse_filter(tk->tokens[1], 0, &value)) {
            printf("ERR ARG\n");
            return;
        }
        wanted_status = value;
    }
    if (tk->count == 3) {
        int value = -1;
        if (!parse_filter(tk->tokens[2], 1, &value)) {
            printf("ERR ARG\n");
            return;
        }
        wanted_kind = value;
    }
    int shown = 0;
    int i = 0;
    while (i < st->nreq) {
        if (matches_filter(&st->requests[i], wanted_status, wanted_kind)) {
            shown += 1;
        }
        i += 1;
    }
    printf("LIST %d\n", shown);
    i = 0;
    while (i < st->nreq) {
        if (matches_filter(&st->requests[i], wanted_status, wanted_kind)) {
            print_req(&st->requests[i]);
        }
        i += 1;
    }
}

void cmd_status(Store *st, const Tokens *tk) {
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
    int limit = 0;
    int used = 0;
    int avail = 0;
    if (!ledger_parts(st, row->emp, &limit, &used, &avail)) {
        used = 0;
        avail = 0;
    }
    (void)limit;
    printf("STATUS %d %s %s %d %d\n", rid, status_name(row->status), row->emp, used, avail);
}

void cmd_balance(Store *st, const Tokens *tk) {
    if (tk->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_emp(tk->tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    int limit = 0;
    int used = 0;
    int avail = 0;
    if (!ledger_parts(st, tk->tokens[1], &limit, &used, &avail)) {
        printf("ERR NOTFOUND\n");
        return;
    }
    printf("BALANCE %s %d %d %d\n", tk->tokens[1], limit, used, avail);
}
