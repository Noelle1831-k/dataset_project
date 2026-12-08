#include "common.h"

StatusCode ops_register(Advisor *advisor, const FieldMap *fields, Result *result) {
    Client client;
    StatusCode status = dom_build(fields, &client);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(&advisor->reg, client.cid) != NULL) {
        return ST_DUP;
    }
    if (!jrn_record(&advisor->journal, &advisor->reg)) {
        return ST_BUDGET;
    }
    status = reg_add(&advisor->reg, &client);
    if (status != ST_OK) {
        return status;
    }
    res_push(result, "OK REGISTER client=%s budget=%" PRId64 " risk=%s",
             client.cid, client.budget, lex_get(fields, "risk"));
    return ST_OK;
}

StatusCode ops_advise(Advisor *advisor, const FieldMap *fields, Result *result) {
    const char *cid = lex_get(fields, "client");
    const char *product_name = lex_get(fields, "product");
    const char *amount_text = lex_get(fields, "amount");
    if (cid == NULL || product_name == NULL || amount_text == NULL) {
        return ST_SYNTAX;
    }
    if (lex_ident(cid, MAX_ID_LEN, 0) != ST_OK) {
        return ST_SYNTAX;
    }
    int product = dom_product_index(product_name);
    if (product < 0) {
        return ST_PRODUCT;
    }
    int64_t amount = 0;
    if (lex_int(amount_text, 1, MAX_AMOUNT, &amount) != ST_OK) {
        return ST_BAD_ARG;
    }
    Client *client = reg_find(&advisor->reg, cid);
    if (client == NULL) {
        return ST_NOT_FOUND;
    }
    if (!dom_compatible(client->risk, product)) {
        return ST_POLICY;
    }
    if (amount > dom_free(client)) {
        return ST_BUDGET;
    }
    if (!jrn_record(&advisor->journal, &advisor->reg)) {
        return ST_BUDGET;
    }
    client->alloc[product] += amount;
    int64_t total = dom_invested(client);
    int64_t free_amount = client->budget - total;
    res_push(result, "OK ADVISE client=%s product=%s amount=%" PRId64
                     " free=%" PRId64 " score=%" PRId64,
             client->cid, product_name, amount, free_amount, dom_score(client));
    if (client->budget > 0 && total * 100 / client->budget >= 80) {
        res_push(result, "ALERT CONCENTRATION pct=%" PRId64,
                 total * 100 / client->budget);
    }
    return ST_OK;
}
