#include "common.h"

StatusCode dom_parse_bounded(const char *raw, int64_t low, int64_t high,
                             int64_t *value)
{
    int64_t decoded = 0;
    if (!lex_parse_int(raw, &decoded) || decoded < low || decoded > high) {
        return ST_BAD_ARG;
    }
    *value = decoded;
    return ST_OK;
}

StatusCode dom_build_offer(char tokens[][LEX_TOKEN_MAX], size_t count, Offer *offer)
{
    if (count != 7) {
        return ST_SYNTAX;
    }
    if (!lex_valid_ident(tokens[0], OFFER_ID_MAX) ||
        !lex_valid_ident(tokens[1], PRODUCT_ID_MAX) ||
        !lex_valid_ident(tokens[2], RETAILER_MAX)) {
        return ST_BAD_ARG;
    }
    Offer candidate;
    memset(&candidate, 0, sizeof(candidate));
    memcpy(candidate.offer_id, tokens[0], strlen(tokens[0]) + 1);
    memcpy(candidate.product_id, tokens[1], strlen(tokens[1]) + 1);
    memcpy(candidate.retailer, tokens[2], strlen(tokens[2]) + 1);
    StatusCode status = dom_parse_bounded(tokens[3], PRICE_MIN, PRICE_MAX, &candidate.price);
    if (status != ST_OK) {
        return status;
    }
    status = dom_parse_bounded(tokens[4], SHIP_MIN, SHIP_MAX, &candidate.shipping);
    if (status != ST_OK) {
        return status;
    }
    status = dom_parse_bounded(tokens[5], STOCK_MIN, STOCK_MAX, &candidate.stock);
    if (status != ST_OK) {
        return status;
    }
    status = dom_parse_bounded(tokens[6], RATING_MIN, RATING_MAX, &candidate.rating);
    if (status != ST_OK) {
        return status;
    }
    candidate.rev = 1;
    *offer = candidate;
    return ST_OK;
}

int64_t dom_landed(const Offer *offer)
{
    return offer->price + offer->shipping;
}

int64_t dom_score(const Offer *offer)
{
    return (offer->rating * INT64_C(1000000)) / dom_landed(offer);
}

const char *dom_code(StatusCode status)
{
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_DUP: return "ERR DUP";
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_HISTORY: return "ERR HISTORY";
        case ST_UNKNOWN: return "ERR UNKNOWN";
        default: return "ERR ARG";
    }
}

void dom_format_offer(const Offer *offer, char *buffer, size_t cap)
{
    snprintf(buffer, cap,
             "OFFER id=%s product=%s retailer=%s landed=%" PRId64
             " score=%" PRId64 " rating=%" PRId64 " stock=%" PRId64
             " rev=%" PRId64,
             offer->offer_id, offer->product_id, offer->retailer,
             dom_landed(offer), dom_score(offer), offer->rating,
             offer->stock, offer->rev);
}
