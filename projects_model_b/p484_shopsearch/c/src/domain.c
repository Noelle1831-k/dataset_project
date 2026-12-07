#include "common.h"

#define PRICE_MIN 1
#define PRICE_MAX 100000000
#define STOCK_MIN 0
#define STOCK_MAX 10000000
#define RATING_MIN 0
#define RATING_MAX 50000

StatusCode dom_build_product(const Tokens *tokens, size_t start, Product *out) {
    if (tokens->count - start != 6) {
        return ST_SYNTAX;
    }
    Product product;
    memset(&product, 0, sizeof(product));
    StatusCode status;
    status = lex_parse_word(tokens->items[start], 16, product.pid, sizeof(product.pid));
    if (status != ST_OK) return status;
    status = lex_parse_word(tokens->items[start + 1], 24, product.name, sizeof(product.name));
    if (status != ST_OK) return status;
    status = lex_parse_word(tokens->items[start + 2], 24,
                            product.category, sizeof(product.category));
    if (status != ST_OK) return status;
    status = lex_parse_int(tokens->items[start + 3], PRICE_MIN, PRICE_MAX, &product.price);
    if (status != ST_OK) return status;
    status = lex_parse_int(tokens->items[start + 4], STOCK_MIN, STOCK_MAX, &product.stock);
    if (status != ST_OK) return status;
    status = lex_parse_int(tokens->items[start + 5], RATING_MIN, RATING_MAX, &product.rating);
    if (status != ST_OK) return status;
    *out = product;
    return ST_OK;
}

StatusCode dom_numeric_fields(const Tokens *tokens, size_t start, NumericFields *out) {
    if (tokens->count - start != 3) {
        return ST_SYNTAX;
    }
    NumericFields fields;
    StatusCode status;
    status = lex_parse_int(tokens->items[start], PRICE_MIN, PRICE_MAX, &fields.price);
    if (status != ST_OK) return status;
    status = lex_parse_int(tokens->items[start + 1], STOCK_MIN, STOCK_MAX, &fields.stock);
    if (status != ST_OK) return status;
    status = lex_parse_int(tokens->items[start + 2], RATING_MIN, RATING_MAX, &fields.rating);
    if (status != ST_OK) return status;
    *out = fields;
    return ST_OK;
}
