#include "app.h"

static bool is_space_char(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r'
           || ch == '\v' || ch == '\f';
}

int split_tokens(const char *line, char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX])
{
    int count = 0;
    int index = 0;
    bool active = false;
    int i;
    for (i = 0; line[i] != '\0'; ++i) {
        char ch = line[i];
        if (is_space_char(ch)) {
            if (active) {
                tokens[count][index] = '\0';
                count += 1;
                if (count >= LR_MAX_TOKENS) {
                    return count;
                }
                index = 0;
                active = false;
            }
            continue;
        }
        if (!active) {
            active = true;
            index = 0;
        }
        if (index < LR_TOKEN_MAX - 1) {
            tokens[count][index] = ch;
            index += 1;
        }
    }
    if (active && count < LR_MAX_TOKENS) {
        tokens[count][index] = '\0';
        count += 1;
    }
    return count;
}

bool parse_uint(const char *token, long long limit, long long *value)
{
    long long parsed = 0;
    size_t length;
    size_t i;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    length = strlen(token);
    if (length > 12) {
        return false;
    }
    for (i = 0; i < length; ++i) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (long long)(ch - '0');
        if (parsed > limit) {
            return false;
        }
    }
    *value = parsed;
    return true;
}

bool valid_name(const char *token)
{
    size_t length;
    size_t i;
    if (token == NULL) {
        return false;
    }
    length = strlen(token);
    if (length == 0 || length > LR_NAME_MAX) {
        return false;
    }
    for (i = 0; i < length; ++i) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_role(const char *token)
{
    return strcmp(token, "GK") == 0 || strcmp(token, "DEF") == 0
           || strcmp(token, "MID") == 0 || strcmp(token, "FWD") == 0;
}
