#include "app.h"

void store_init(Store *st) {
    memset(st, 0, sizeof(Store));
    st->next_id = 1;
}

Request *store_find_req(Store *st, int rid) {
    int i = 0;
    while (i < st->nreq) {
        if (st->requests[i].id == rid) {
            return &st->requests[i];
        }
        i += 1;
    }
    return NULL;
}

Employee *store_find_emp(Store *st, const char *emp) {
    int i = 0;
    while (i < st->nemp) {
        if (strcmp(st->employees[i].emp, emp) == 0) {
            return &st->employees[i];
        }
        i += 1;
    }
    return NULL;
}

Employee *store_ensure_emp(Store *st, const char *emp) {
    Employee *found = store_find_emp(st, emp);
    if (found != NULL) {
        return found;
    }
    if (st->nemp >= MAX_EMP) {
        return NULL;
    }
    Employee *slot = &st->employees[st->nemp];
    strncpy(slot->emp, emp, 24);
    slot->emp[24] = '\0';
    slot->limit = DEFAULT_LIMIT;
    slot->used = 0;
    st->nemp += 1;
    return slot;
}

int store_insert_req(Store *st, const Request *row) {
    if (st->nreq >= MAX_REQ) {
        return 0;
    }
    int pos = st->nreq;
    while (pos > 0 && st->requests[pos - 1].id > row->id) {
        st->requests[pos] = st->requests[pos - 1];
        pos -= 1;
    }
    st->requests[pos] = *row;
    st->nreq += 1;
    return 1;
}

int store_remove_req(Store *st, int rid) {
    int pos = 0;
    while (pos < st->nreq) {
        if (st->requests[pos].id == rid) {
            int move = pos;
            while (move + 1 < st->nreq) {
                st->requests[move] = st->requests[move + 1];
                move += 1;
            }
            st->nreq -= 1;
            return 1;
        }
        pos += 1;
    }
    return 0;
}

int store_count_status(Store *st, int status) {
    int total = 0;
    int i = 0;
    while (i < st->nreq) {
        if (st->requests[i].status == status) {
            total += 1;
        }
        i += 1;
    }
    return total;
}
