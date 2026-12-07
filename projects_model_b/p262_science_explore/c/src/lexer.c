#include "common.h"

void ctx_init(Ctx *ctx) {
    ctx->status = ST_OK;
    ctx->code[0] = '\0';
}

int ctx_fail(Ctx *ctx, StatusCode status, const char *code) {
    size_t length = strlen(code);
    ctx->status = status;
    if (length >= sizeof(ctx->code)) {
        length = sizeof(ctx->code) - 1;
    }
    memcpy(ctx->code, code, length);
    ctx->code[length] = '\0';
    return -1;
}

bool ctx_ok(const Ctx *ctx) {
    return ctx->status == ST_OK;
}

void lex_split(const char *line, TokenList *out) {
    char current[MAX_TOKEN_LEN];
    const char *cursor = line;
    int length = 0;
    out->count = 0;
    while (true) {
        const char ch = *cursor;
        if (ch == '\0' || isspace((unsigned char)ch) != 0) {
            if (length > 0 && out->count < MAX_TOKENS) {
                current[length] = '\0';
                memcpy(out->tokens[out->count], current, (size_t)length + 1);
                out->count += 1;
                length = 0;
            }
        } else if (length < MAX_TOKEN_LEN - 1) {
            current[length] = ch;
            length += 1;
        }
        if (ch == '\0') {
            break;
        }
        cursor += 1;
    }
}

int lex_bounded_int(const char *token, int64_t low, int64_t high,
                    const char *code, Ctx *ctx, int64_t *out) {
    const size_t length = strlen(token);
    size_t start = 0;
    if (length == 0) {
        return ctx_fail(ctx, ST_BAD_ARG, "SYNTAX");
    }
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (start >= length) {
        return ctx_fail(ctx, ST_BAD_ARG, "SYNTAX");
    }
    for (size_t index = start; index < length; ++index) {
        if (isdigit((unsigned char)token[index]) == 0) {
            return ctx_fail(ctx, ST_BAD_ARG, "SYNTAX");
        }
    }
    if (length - start > 12) {
        return ctx_fail(ctx, ST_BAD_ARG, "RANGE");
    }
    int64_t value = 0;
    for (size_t index = start; index < length; ++index) {
        value = value * 10 + (int64_t)(token[index] - '0');
    }
    if (token[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return ctx_fail(ctx, ST_BAD_ARG, code);
    }
    *out = value;
    return 0;
}

int lex_ident(const char *token, Ctx *ctx, char *out) {
    const size_t length = strlen(token);
    if (length == 0 || length > MAX_ID_LEN) {
        return ctx_fail(ctx, ST_BAD_ARG, "BAD_ID");
    }
    for (size_t index = 0; index < length; ++index) {
        const unsigned char ch = (unsigned char)token[index];
        if (ch >= 128) {
            return ctx_fail(ctx, ST_BAD_ARG, "BAD_ID");
        }
        if (index == 0) {
            if (isalpha(ch) == 0) {
                return ctx_fail(ctx, ST_BAD_ARG, "BAD_ID");
            }
        } else if (isalnum(ch) == 0 && ch != '_') {
            return ctx_fail(ctx, ST_BAD_ARG, "BAD_ID");
        }
    }
    memcpy(out, token, length + 1);
    return 0;
}

int lex_keyword(const char *token, const char *const *allowed, int count,
                const char *code, Ctx *ctx, int *out_index) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(token, allowed[index]) == 0) {
            *out_index = index;
            return 0;
        }
    }
    return ctx_fail(ctx, ST_BAD_ARG, code);
}

int lex_expect(const TokenList *tokens, int arity, Ctx *ctx) {
    if (tokens->count != arity) {
        return ctx_fail(ctx, ST_BAD_ARG, "ARG_COUNT");
    }
    return 0;
}
