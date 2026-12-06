#include "app.h"

const char *error_text(ErrorCode code) {
    if (code == ERR_SYNTAX_CODE) {
        return "ERR SYNTAX";
    }
    if (code == ERR_ARG_CODE) {
        return "ERR ARG";
    }
    if (code == ERR_RANGE_CODE) {
        return "ERR RANGE";
    }
    return "";
}

int tokenize(char *line, TokenList tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < MAX_TOKENS) {
        strncpy(tokens[count], token, MAX_TOKEN_LEN - 1);
        tokens[count][MAX_TOKEN_LEN - 1] = '\0';
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_ll(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
        if (text[1] == '\0') {
            return false;
        }
    }
    size_t index = start;
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        index += 1;
    }
    *value = strtoll(text, NULL, 10);
    return true;
}

bool parse_uint_text(const char *text, long long *value) {
    long long parsed = 0;
    if (!parse_ll(text, &parsed)) {
        return false;
    }
    if (parsed < 0) {
        return false;
    }
    *value = parsed;
    return true;
}

bool valid_name(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if ((int)strlen(text) > MAX_NAME) {
        return false;
    }
    size_t index = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool valid_tier(const char *text) {
    if (text == NULL || text[1] != '\0') {
        return false;
    }
    return text[0] == 'A' || text[0] == 'B' || text[0] == 'C';
}

bool valid_field(const char *text) {
    return strcmp(text, "name") == 0 || strcmp(text, "tier") == 0 ||
           strcmp(text, "score") == 0 || strcmp(text, "spend") == 0;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

ErrorCode parse_add(TokenList tokens, int count, Vendor *out) {
    if (count != 6) {
        return ERR_SYNTAX_CODE;
    }
    long long id = 0;
    long long score = 0;
    long long spend = 0;
    if (!parse_uint_text(tokens[1], &id) || !parse_uint_text(tokens[4], &score) ||
        !parse_uint_text(tokens[5], &spend)) {
        return ERR_ARG_CODE;
    }
    if (!valid_name(tokens[2]) || !valid_tier(tokens[3])) {
        return ERR_ARG_CODE;
    }
    if (!in_range(id, 1, MAX_ID) || !in_range(score, 0, MAX_SCORE) ||
        !in_range(spend, 0, MAX_SPEND)) {
        return ERR_RANGE_CODE;
    }
    out->id = (int)id;
    strncpy(out->name, tokens[2], MAX_NAME);
    out->name[MAX_NAME] = '\0';
    out->tier = tokens[3][0];
    out->score = (int)score;
    out->spend = spend;
    return ERR_NONE;
}

ErrorCode parse_update(TokenList tokens, int count, UpdateArgs *out) {
    if (count != 4) {
        return ERR_SYNTAX_CODE;
    }
    long long id = 0;
    if (!parse_uint_text(tokens[1], &id) || !valid_field(tokens[2])) {
        return ERR_ARG_CODE;
    }
    if (!in_range(id, 1, MAX_ID)) {
        return ERR_RANGE_CODE;
    }
    out->id = (int)id;
    strncpy(out->field, tokens[2], MAX_TOKEN_LEN - 1);
    out->field[MAX_TOKEN_LEN - 1] = '\0';
    strncpy(out->text, tokens[3], MAX_TOKEN_LEN - 1);
    out->text[MAX_TOKEN_LEN - 1] = '\0';
    out->number = 0;
    out->numeric = false;
    if (strcmp(out->field, "name") == 0) {
        if (!valid_name(out->text)) {
            return ERR_ARG_CODE;
        }
        return ERR_NONE;
    }
    if (strcmp(out->field, "tier") == 0) {
        if (!valid_tier(out->text)) {
            return ERR_ARG_CODE;
        }
        return ERR_NONE;
    }
    long long number = 0;
    if (!parse_uint_text(out->text, &number)) {
        return ERR_ARG_CODE;
    }
    long long limit = strcmp(out->field, "score") == 0 ? MAX_SCORE : MAX_SPEND;
    if (!in_range(number, 0, limit)) {
        return ERR_RANGE_CODE;
    }
    out->number = number;
    out->numeric = true;
    return ERR_NONE;
}

ErrorCode parse_review(TokenList tokens, int count, int *id, int *delta) {
    if (count != 3) {
        return ERR_SYNTAX_CODE;
    }
    long long vid = 0;
    long long step = 0;
    if (!parse_uint_text(tokens[1], &vid) || !parse_ll(tokens[2], &step)) {
        return ERR_ARG_CODE;
    }
    if (!in_range(vid, 1, MAX_ID) || !in_range(step, -MAX_DELTA, MAX_DELTA)) {
        return ERR_RANGE_CODE;
    }
    *id = (int)vid;
    *delta = (int)step;
    return ERR_NONE;
}

ErrorCode parse_id(const char *text, int *id) {
    long long vid = 0;
    if (!parse_uint_text(text, &vid)) {
        return ERR_ARG_CODE;
    }
    if (!in_range(vid, 1, MAX_ID)) {
        return ERR_RANGE_CODE;
    }
    *id = (int)vid;
    return ERR_NONE;
}

ErrorCode parse_top(TokenList tokens, int count, TopArgs *out) {
    if (count != 2 && count != 3) {
        return ERR_SYNTAX_CODE;
    }
    long long limit = 0;
    if (!parse_uint_text(tokens[1], &limit)) {
        return ERR_ARG_CODE;
    }
    if (!in_range(limit, 1, MAX_ID)) {
        return ERR_RANGE_CODE;
    }
    out->limit = (int)limit;
    out->tier = 'A';
    out->filtered = false;
    if (count == 3) {
        if (!valid_tier(tokens[2])) {
            return ERR_ARG_CODE;
        }
        out->tier = tokens[2][0];
        out->filtered = true;
    }
    return ERR_NONE;
}

ErrorCode parse_list(TokenList tokens, int count, char *tier) {
    if (count != 2) {
        return ERR_SYNTAX_CODE;
    }
    if (!valid_tier(tokens[1])) {
        return ERR_ARG_CODE;
    }
    *tier = tokens[1][0];
    return ERR_NONE;
}

ErrorCode parse_alerts(TokenList tokens, int count) {
    (void)tokens;
    if (count != 1) {
        return ERR_SYNTAX_CODE;
    }
    return ERR_NONE;
}
