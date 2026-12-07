#include "common.h"

int lex_split(const char *line, char parts[MAX_PARTS][MAX_TOKEN]) {
    int count = 0;
    int length = 0;
    bool active = false;
    for (size_t index = 0; line[index] != '\0'; ++index) {
        if (isspace((unsigned char)line[index])) {
            if (active) {
                parts[count][length] = '\0';
                count += 1;
                length = 0;
                active = false;
                if (count >= MAX_PARTS) break;
            }
        } else if (count < MAX_PARTS && length < MAX_TOKEN - 1) {
            parts[count][length++] = line[index];
            active = true;
        }
    }
    if (active && count < MAX_PARTS) {
        parts[count][length] = '\0';
        count += 1;
    }
    return count;
}

StatusCode lex_parse_int(const char *text, i64 *out) {
    if (text == NULL || *text == '\0') return ST_BAD_ARG;
    const char *start = (*text == '+' || *text == '-') ? text + 1 : text;
    if (*start == '\0') return ST_BAD_ARG;
    for (const char *cursor = start; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) return ST_BAD_ARG;
    }
    if (strlen(start) > 15) return ST_BAD_ARG;
    i64 value = strtoll(text, NULL, 10);
    if (value > MAX_VALUE || value < -MAX_VALUE) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

bool lex_is_identifier(const char *text) {
    if (text == NULL || *text == '\0' || strlen(text) > 24) return false;
    if (!isalpha((unsigned char)text[0])) return false;
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (!isalnum((unsigned char)*cursor) && *cursor != '_') return false;
    }
    return true;
}

StatusCode lex_tokenize(const char *expr, Token *tokens, int *count) {
    size_t index = 0;
    int used = 0;
    while (expr[index] != '\0') {
        unsigned char ch = (unsigned char)expr[index];
        if (isspace(ch)) {
            index += 1;
        } else if (used >= MAX_TOKENS - 1) {
            return ST_SYNTAX;
        } else if (isdigit(ch)) {
            size_t end = index + 1;
            while (expr[end] != '\0' && isdigit((unsigned char)expr[end])) end += 1;
            tokens[used].kind = TK_NUM;
            snprintf(tokens[used].text, MAX_TOKEN, "%.*s", (int)(end - index), expr + index);
            used += 1;
            index = end;
        } else if (isalpha(ch) || ch == '_') {
            size_t end = index + 1;
            while (expr[end] != '\0' &&
                   (isalnum((unsigned char)expr[end]) || expr[end] == '_')) end += 1;
            tokens[used].kind = TK_IDENT;
            snprintf(tokens[used].text, MAX_TOKEN, "%.*s", (int)(end - index), expr + index);
            used += 1;
            index = end;
        } else {
            TokenKind kind = TK_EOF;
            if (ch == '(') kind = TK_LP;
            else if (ch == ')') kind = TK_RP;
            else if (ch == ',') kind = TK_COMMA;
            else if (strchr("+-*/%^", ch) != NULL) kind = TK_OP;
            else return ST_SYNTAX;
            tokens[used].kind = kind;
            snprintf(tokens[used].text, MAX_TOKEN, "%c", (char)ch);
            used += 1;
            index += 1;
        }
    }
    tokens[used].kind = TK_EOF;
    tokens[used].text[0] = '\0';
    *count = used + 1;
    return ST_OK;
}

void lex_normalized(const Token *tokens, int count, char *out) {
    size_t length = 0;
    out[0] = '\0';
    for (int index = 0; index < count; ++index) {
        if (tokens[index].kind == TK_EOF) continue;
        size_t part = strlen(tokens[index].text);
        if (length + part >= MAX_EXPR) break;
        memcpy(out + length, tokens[index].text, part + 1);
        length += part;
    }
}
