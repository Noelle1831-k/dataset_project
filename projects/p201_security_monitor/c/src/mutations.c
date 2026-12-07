#include "app.h"

static void reject(MutationResult *out, const char *code) {
    snprintf(out->error, sizeof(out->error), "%s", code);
    out->id = 0;
    out->score = 0;
}

static void field_reject(const Tokens *tokens, int index, long long low, long long high, MutationResult *out) {
    char code[24];
    classify_error(tokens, index, low, high, code, sizeof(code));
    if (code[0] == '\0') {
        snprintf(code, sizeof(code), "ERR RANGE");
    }
    reject(out, code);
}

void add_flow(Store *store, Journal *journal, const Tokens *tokens, MutationResult *out) {
    if (tokens->count != 7) {
        reject(out, "ERR ARGS");
        return;
    }
    long long id_value = 0;
    if (!parse_bounded(tokens, 1, 1, MAX_ID, &id_value)) {
        field_reject(tokens, 1, 1, MAX_ID, out);
        return;
    }
    if (!is_name(tokens->items[2])) {
        reject(out, "ERR NAME");
        return;
    }
    if (!is_name(tokens->items[3])) {
        reject(out, "ERR NAME");
        return;
    }
    long long port_value = 0;
    if (!parse_bounded(tokens, 4, 1, MAX_PORT, &port_value)) {
        field_reject(tokens, 4, 1, MAX_PORT, out);
        return;
    }
    long long byte_value = 0;
    if (!parse_bounded(tokens, 5, 0, MAX_BYTES, &byte_value)) {
        field_reject(tokens, 5, 0, MAX_BYTES, out);
        return;
    }
    long long flag_value = 0;
    if (!parse_bounded(tokens, 6, 0, MAX_FLAGS, &flag_value)) {
        field_reject(tokens, 6, 0, MAX_FLAGS, out);
        return;
    }
    int id = (int)id_value;
    if (store_find(store, id) >= 0) {
        reject(out, "ERR DUP");
        return;
    }
    Flow flow;
    make_flow(&flow, id, tokens->items[2], tokens->items[3], (int)port_value, byte_value, (int)flag_value);
    if (!store_insert(store, &flow)) {
        reject(out, "ERR ARGS");
        return;
    }
    journal_add(journal, &flow);
    out->error[0] = '\0';
    out->id = id;
    out->score = risk_score(&flow);
}

void update_flow(Store *store, Journal *journal, const Tokens *tokens, MutationResult *out) {
    if (tokens->count != 4) {
        reject(out, "ERR ARGS");
        return;
    }
    long long id_value = 0;
    if (!parse_bounded(tokens, 1, 1, MAX_ID, &id_value)) {
        field_reject(tokens, 1, 1, MAX_ID, out);
        return;
    }
    int id = (int)id_value;
    Flow *flow = store_get(store, id);
    if (flow == NULL) {
        reject(out, "ERR NOENT");
        return;
    }
    long long byte_value = 0;
    if (!parse_bounded(tokens, 2, 0, MAX_BYTES, &byte_value)) {
        field_reject(tokens, 2, 0, MAX_BYTES, out);
        return;
    }
    long long flag_value = 0;
    if (!parse_bounded(tokens, 3, 0, MAX_FLAGS, &flag_value)) {
        field_reject(tokens, 3, 0, MAX_FLAGS, out);
        return;
    }
    journal_update(journal, id, flow->bytes, flow->flags);
    flow->bytes = byte_value;
    flow->flags = (int)flag_value;
    out->error[0] = '\0';
    out->id = id;
    out->score = risk_score(flow);
}

void delete_flow(Store *store, Journal *journal, const Tokens *tokens, MutationResult *out) {
    if (tokens->count != 2) {
        reject(out, "ERR ARGS");
        return;
    }
    long long id_value = 0;
    if (!parse_bounded(tokens, 1, 1, MAX_ID, &id_value)) {
        field_reject(tokens, 1, 1, MAX_ID, out);
        return;
    }
    int id = (int)id_value;
    Flow *flow = store_get(store, id);
    if (flow == NULL) {
        reject(out, "ERR NOENT");
        return;
    }
    journal_delete(journal, flow);
    store_remove(store, id);
    out->error[0] = '\0';
    out->id = id;
    out->score = 0;
}
