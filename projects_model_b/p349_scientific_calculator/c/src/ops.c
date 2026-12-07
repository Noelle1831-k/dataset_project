#include "common.h"

typedef struct {
    const Token *tokens;
    int count;
    int position;
    Registry *registry;
    StatusCode status;
} Parser;

static i64 magnitude(i64 value) { return value < 0 ? -value : value; }

static void p_fail(Parser *parser, StatusCode code) {
    if (parser->status == ST_OK) parser->status = code;
}

static i64 p_checked(Parser *parser, i64 value) {
    if (magnitude(value) > MAX_VALUE) {
        p_fail(parser, ST_RANGE);
        return 0;
    }
    return value;
}

static const Token *p_peek(Parser *parser) {
    return &parser->tokens[parser->position];
}

static Token p_take(Parser *parser) {
    return parser->tokens[parser->position++];
}

static bool p_accept(Parser *parser, const char *text) {
    const Token *token = p_peek(parser);
    if (strcmp(token->text, text) == 0 &&
        (token->kind == TK_OP || token->kind == TK_LP || token->kind == TK_RP)) {
        parser->position += 1;
        return true;
    }
    return false;
}

static i64 p_add(Parser *parser);
static i64 p_unary(Parser *parser);

static void lower_copy(char *out, const char *text) {
    size_t index = 0;
    for (; text[index] != '\0' && index < MAX_TOKEN - 1; ++index) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    out[index] = '\0';
}

static i64 p_apply(Parser *parser, const char *raw_name, const i64 *args, int count) {
    char name[MAX_TOKEN];
    lower_copy(name, raw_name);
    if (strcmp(name, "abs") == 0 || strcmp(name, "sqrt") == 0 ||
        strcmp(name, "sin") == 0 || strcmp(name, "cos") == 0 ||
        strcmp(name, "log") == 0 || strcmp(name, "exp") == 0) {
        if (count != 1) { p_fail(parser, ST_BAD_ARG); return 0; }
        i64 arg = args[0];
        i64 value = 0;
        if (strcmp(name, "abs") == 0) return p_checked(parser, magnitude(arg));
        if (strcmp(name, "sqrt") == 0) {
            if (dom_isqrt(arg, &value) != ST_OK) p_fail(parser, ST_MATH);
            return value;
        }
        if (strcmp(name, "sin") == 0) return dom_sin_deg(arg);
        if (strcmp(name, "cos") == 0) return dom_cos_deg(arg);
        if (strcmp(name, "log") == 0) {
            if (dom_log10(arg, &value) != ST_OK) p_fail(parser, ST_MATH);
            return value;
        }
        if (dom_exp2(arg, &value) != ST_OK) p_fail(parser, ST_RANGE);
        return value;
    }
    if (strcmp(name, "min") == 0 || strcmp(name, "max") == 0 ||
        strcmp(name, "pow") == 0) {
        if (count != 2) { p_fail(parser, ST_BAD_ARG); return 0; }
        if (strcmp(name, "min") == 0) return args[0] < args[1] ? args[0] : args[1];
        if (strcmp(name, "max") == 0) return args[0] > args[1] ? args[0] : args[1];
        i64 value = 0;
        if (dom_pow(args[0], args[1], &value) != ST_OK) p_fail(parser, ST_RANGE);
        return value;
    }
    p_fail(parser, ST_NOT_FOUND);
    return 0;
}

static i64 p_primary(Parser *parser) {
    if (parser->status != ST_OK) return 0;
    const Token *token = p_peek(parser);
    if (token->kind == TK_NUM) {
        p_take(parser);
        i64 value = 0;
        if (lex_parse_int(token->text, &value) != ST_OK) {
            p_fail(parser, ST_SYNTAX);
            return 0;
        }
        return p_checked(parser, value);
    }
    if (token->kind == TK_IDENT) {
        p_take(parser);
        if (p_peek(parser)->kind == TK_LP) {
            p_take(parser);
            i64 args[8];
            int count = 0;
            if (p_peek(parser)->kind != TK_RP) {
                for (;;) {
                    if (count >= 8) { p_fail(parser, ST_BAD_ARG); return 0; }
                    args[count++] = p_add(parser);
                    if (parser->status != ST_OK) return 0;
                    if (p_peek(parser)->kind != TK_COMMA) break;
                    p_take(parser);
                }
            }
            if (!p_accept(parser, ")")) {
                p_fail(parser, ST_SYNTAX);
                return 0;
            }
            return p_apply(parser, token->text, args, count);
        }
        Variable *variable = reg_var(parser->registry, token->text);
        if (variable == NULL) {
            p_fail(parser, ST_NOT_FOUND);
            return 0;
        }
        return variable->value;
    }
    if (token->kind == TK_LP) {
        p_take(parser);
        i64 value = p_add(parser);
        if (!p_accept(parser, ")")) p_fail(parser, ST_SYNTAX);
        return value;
    }
    p_fail(parser, ST_SYNTAX);
    return 0;
}

static i64 p_power(Parser *parser) {
    i64 base = p_primary(parser);
    if (parser->status != ST_OK) return 0;
    if (p_peek(parser)->kind == TK_OP && strcmp(p_peek(parser)->text, "^") == 0) {
        p_take(parser);
        i64 exponent = p_unary(parser);
        if (parser->status != ST_OK) return 0;
        i64 value = 0;
        if (dom_pow(base, exponent, &value) != ST_OK) {
            p_fail(parser, ST_RANGE);
            return 0;
        }
        return p_checked(parser, value);
    }
    return base;
}

static i64 p_unary(Parser *parser) {
    const Token *token = p_peek(parser);
    if (token->kind == TK_OP && (strcmp(token->text, "+") == 0 ||
                                strcmp(token->text, "-") == 0)) {
        char op = p_take(parser).text[0];
        i64 value = p_unary(parser);
        return op == '+' ? value : p_checked(parser, -value);
    }
    return p_power(parser);
}

static i64 p_mul(Parser *parser) {
    i64 value = p_unary(parser);
    while (parser->status == ST_OK && p_peek(parser)->kind == TK_OP &&
           (strcmp(p_peek(parser)->text, "*") == 0 ||
            strcmp(p_peek(parser)->text, "/") == 0 ||
            strcmp(p_peek(parser)->text, "%") == 0)) {
        char op = p_take(parser).text[0];
        i64 right = p_unary(parser);
        if (parser->status != ST_OK) return 0;
        i64 result = 0;
        StatusCode status = ST_OK;
        if (op == '*') status = dom_mul(value, right, &result);
        else if (op == '/') status = dom_div(value, right, &result);
        else status = dom_mod(value, right, &result);
        if (status != ST_OK) { p_fail(parser, status); return 0; }
        value = result;
    }
    return value;
}

static i64 p_add(Parser *parser) {
    i64 value = p_mul(parser);
    while (parser->status == ST_OK && p_peek(parser)->kind == TK_OP &&
           (strcmp(p_peek(parser)->text, "+") == 0 ||
            strcmp(p_peek(parser)->text, "-") == 0)) {
        char op = p_take(parser).text[0];
        i64 right = p_mul(parser);
        if (parser->status != ST_OK) return 0;
        if (op == '+') value = p_checked(parser, value + right);
        else value = p_checked(parser, value - right);
    }
    return value;
}

StatusCode ops_evaluate(Registry *reg, const char *expression, char *normalized, i64 *value) {
    Token tokens[MAX_TOKENS];
    int count = 0;
    StatusCode status = lex_tokenize(expression, tokens, &count);
    if (status != ST_OK) return status;
    if (count <= 1) return ST_SYNTAX;
    Parser parser = {tokens, count, 0, reg, ST_OK};
    i64 result = p_add(&parser);
    if (parser.status == ST_OK && p_peek(&parser)->kind != TK_EOF) {
        parser.status = ST_SYNTAX;
    }
    if (parser.status != ST_OK) return parser.status;
    lex_normalized(tokens, count, normalized);
    *value = result;
    return ST_OK;
}
