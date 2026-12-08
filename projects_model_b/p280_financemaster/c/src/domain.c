#include "common.h"

const char *dom_kind_name(ActionKind kind)
{
    switch (kind) {
    case KIND_INVEST:
        return "INVEST";
    case KIND_PRICE:
        return "PRICE";
    case KIND_HIRE:
        return "HIRE";
    case KIND_CUT:
        return "CUT";
    case KIND_MARKET:
        return "MARKET";
    default:
        return "INVEST";
    }
}

bool dom_kind_of(const char *text, ActionKind *out)
{
    char upper[32];
    if (text == NULL) {
        return false;
    }
    lex_upper(upper, sizeof(upper), text);
    if (strcmp(upper, "INVEST") == 0) {
        *out = KIND_INVEST;
    } else if (strcmp(upper, "PRICE") == 0) {
        *out = KIND_PRICE;
    } else if (strcmp(upper, "HIRE") == 0) {
        *out = KIND_HIRE;
    } else if (strcmp(upper, "CUT") == 0) {
        *out = KIND_CUT;
    } else if (strcmp(upper, "MARKET") == 0) {
        *out = KIND_MARKET;
    } else {
        return false;
    }
    return true;
}

void dom_create(Company *company, int64_t cash, int64_t revenue, int64_t opex)
{
    memset(company, 0, sizeof(*company));
    company->cash = cash;
    company->revenue = revenue;
    company->opex = opex;
    company->price_bp = 10000;
    company->staff = 0;
    company->market_bp = 10000;
    company->turn = TURN_START;
    company->bankrupt = false;
}

int64_t dom_revenue_rate(const Company *company)
{
    int64_t elastic = 10000 - lex_idiv(company->price_bp - 10000, 4);
    int64_t gross = lex_idiv(company->revenue * elastic, 10000);
    return lex_idiv(gross * company->market_bp, 10000);
}

int64_t dom_profit_rate(const Company *company)
{
    return dom_revenue_rate(company) - company->opex;
}

int64_t dom_score(const Company *company)
{
    return lex_idiv(company->cash, 1000)
           + lex_idiv(dom_profit_rate(company), 100)
           + lex_idiv(company->market_bp - 10000, 20);
}

int64_t dom_margin_bp(const Company *company)
{
    int64_t gross = dom_revenue_rate(company);
    if (gross <= 0) {
        return 0;
    }
    return lex_idiv(dom_profit_rate(company) * 10000, gross);
}

const char *dom_verdict(const Company *company)
{
    int64_t profit;
    if (company->bankrupt) {
        return "BANKRUPT";
    }
    profit = dom_profit_rate(company);
    if (profit > 0) {
        return "PROFITABLE";
    }
    if (profit == 0) {
        return "BREAKEVEN";
    }
    return "LOSS";
}

const char *dom_status_label(const Company *company)
{
    return company->bankrupt ? "BANKRUPT" : "ACTIVE";
}

StatusCode dom_validate(const Company *company, ActionKind kind, int64_t amount)
{
    if (kind == KIND_PRICE) {
        if (amount < PRICE_MIN || amount > PRICE_MAX) {
            return ST_BAD_ARG;
        }
        return ST_OK;
    }
    if (amount < 1 || amount > AMOUNT_MAX) {
        return ST_BAD_ARG;
    }
    if (kind == KIND_HIRE && amount > HIRE_MAX) {
        return ST_BAD_ARG;
    }
    if (kind == KIND_CUT && amount > company->opex) {
        return ST_BAD_ARG;
    }
    if (kind == KIND_MARKET && amount > company->cash) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

void dom_apply(Company *company, ActionKind kind, int64_t amount)
{
    if (kind == KIND_INVEST) {
        company->cash -= amount;
        company->revenue += amount * 4 / 100;
        company->market_bp = lex_clamp(company->market_bp + amount / 1000,
                                       MARKET_MIN, MARKET_MAX);
    } else if (kind == KIND_PRICE) {
        company->price_bp = amount;
        if (amount > 10000) {
            company->market_bp = lex_clamp(
                company->market_bp - (amount - 10000) / 200,
                MARKET_MIN, MARKET_MAX);
        }
    } else if (kind == KIND_HIRE) {
        company->staff += amount;
        company->opex += amount * 3000;
        company->revenue += amount * 1500;
    } else if (kind == KIND_CUT) {
        company->opex -= amount;
        company->cash -= amount * 15 / 100;
        company->market_bp = lex_clamp(company->market_bp - amount / 2000,
                                       MARKET_MIN, MARKET_MAX);
    } else if (kind == KIND_MARKET) {
        company->cash -= amount;
        company->market_bp = lex_clamp(company->market_bp + amount / 500,
                                       MARKET_MIN, MARKET_MAX);
    }
    if (company->cash < 0) {
        company->bankrupt = true;
    }
}
