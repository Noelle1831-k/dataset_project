#include "common.h"

const char *const PRODUCT_CODES[4] = {"bond", "cash", "equity", "fund"};
const int PRODUCT_RISK[4] = {RISK_LOW, RISK_LOW, RISK_HIGH, RISK_MID};
const int64_t PRODUCT_BPS[4] = {300, 100, 700, 450};

StatusCode dom_build(const FieldMap *fields, Client *client) {
    const char *cid = lex_get(fields, "client");
    const char *name = lex_get(fields, "name");
    const char *budget = lex_get(fields, "budget");
    const char *risk = lex_get(fields, "risk");
    if (cid == NULL || name == NULL || budget == NULL || risk == NULL) {
        return ST_SYNTAX;
    }
    if (lex_ident(cid, MAX_ID_LEN, 0) != ST_OK ||
        lex_ident(name, MAX_NAME_LEN, 1) != ST_OK) {
        return ST_SYNTAX;
    }
    Client created;
    memset(&created, 0, sizeof(created));
    strcpy(created.cid, cid);
    strcpy(created.name, name);
    int64_t parsed_budget = 0;
    if (lex_int(budget, 0, MAX_BUDGET, &parsed_budget) != ST_OK) {
        return ST_BAD_ARG;
    }
    created.budget = parsed_budget;
    created.risk = dom_risk_index(risk);
    if (created.risk < 0) {
        return ST_BAD_ARG;
    }
    *client = created;
    return ST_OK;
}

int64_t dom_invested(const Client *client) {
    int64_t total = 0;
    for (int i = 0; i < 4; i += 1) {
        total += client->alloc[i];
    }
    return total;
}

int64_t dom_free(const Client *client) {
    return client->budget - dom_invested(client);
}

int64_t dom_gain(const Client *client) {
    int64_t total = 0;
    for (int i = 0; i < 4; i += 1) {
        total += client->alloc[i] * PRODUCT_BPS[i] / 10000;
    }
    return total;
}

int64_t dom_score(const Client *client) {
    return client->budget + dom_gain(client);
}

int dom_risk_index(const char *name) {
    if (strcmp(name, "low") == 0) {
        return RISK_LOW;
    }
    if (strcmp(name, "mid") == 0) {
        return RISK_MID;
    }
    if (strcmp(name, "high") == 0) {
        return RISK_HIGH;
    }
    return -1;
}

int dom_product_index(const char *name) {
    for (int i = 0; i < 4; i += 1) {
        if (strcmp(name, PRODUCT_CODES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int dom_compatible(int client_risk, int product) {
    return PRODUCT_RISK[product] <= client_risk;
}
