#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

ParsedInt lex_parse_int(const char *token, int low, int high) {
    ParsedInt result = { false, 0, ST_SYNTAX };
    if (token == NULL || token[0] == '\0') {
        return result;
    }
    const char *cursor = token;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') {
        return result;
    }
    if (*cursor == '0') {
        if (cursor[1] != '\0') {
            return result;
        }
        cursor++;
    } else if (*cursor >= '1' && *cursor <= '9') {
        while (*cursor >= '0' && *cursor <= '9') {
            cursor++;
        }
    } else {
        return result;
    }
    if (*cursor != '\0') {
        return result;
    }
    int64_t number = 0;
    for (cursor = token; *cursor != '\0'; cursor++) {
        if (*cursor >= '0' && *cursor <= '9') {
            number = number * 10 + (*cursor - '0');
            if (number > 1000000) {
                number = 1000000;
            }
        }
    }
    int value = (int)(negative ? -number : number);
    if (value < low || value > high) {
        result.error = ST_RANGE;
        return result;
    }
    result.ok = true;
    result.value = value;
    result.error = ST_OK;
    return result;
}

bool lex_parse_id(const char *token) {
    size_t length = strlen(token);
    if (length < 3 || length > 12) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = token[index];
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return false;
        }
    }
    return true;
}

bool lex_parse_kind(const char *token, PlanetKind *kind) {
    if (strcmp(token, "rocky") == 0) {
        *kind = KIND_ROCKY;
        return true;
    }
    if (strcmp(token, "gas") == 0) {
        *kind = KIND_GAS;
        return true;
    }
    if (strcmp(token, "ice") == 0) {
        *kind = KIND_ICE;
        return true;
    }
    return false;
}

bool lex_parse_field(const char *token, FieldId *field) {
    if (strcmp(token, "resource") == 0) {
        *field = FLD_RESOURCE;
        return true;
    }
    if (strcmp(token, "danger") == 0) {
        *field = FLD_DANGER;
        return true;
    }
    if (strcmp(token, "civ") == 0) {
        *field = FLD_CIV;
        return true;
    }
    if (strcmp(token, "fleet") == 0) {
        *field = FLD_FLEET;
        return true;
    }
    if (strcmp(token, "tech") == 0) {
        *field = FLD_TECH;
        return true;
    }
    if (strcmp(token, "score") == 0) {
        *field = FLD_SCORE;
        return true;
    }
    return false;
}

bool lex_parse_op(const char *token, CompareOp *op) {
    if (strcmp(token, "lt") == 0) {
        *op = OP_LT;
        return true;
    }
    if (strcmp(token, "le") == 0) {
        *op = OP_LE;
        return true;
    }
    if (strcmp(token, "gt") == 0) {
        *op = OP_GT;
        return true;
    }
    if (strcmp(token, "ge") == 0) {
        *op = OP_GE;
        return true;
    }
    if (strcmp(token, "eq") == 0) {
        *op = OP_EQ;
        return true;
    }
    return false;
}

const char *lex_error_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_RANGE: return "ERR RANGE";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_CAPACITY: return "ERR CAPACITY";
        case ST_HISTORY: return "ERR HISTORY";
        default: return "ERR SYNTAX";
    }
}
