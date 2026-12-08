#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_RANGE: return "RANGE";
    case ST_NOT_INIT: return "NOT_INIT";
    case ST_ALREADY_INIT: return "ALREADY_INIT";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_DEAD: return "DEAD";
    case ST_AMMO: return "AMMO";
    case ST_SCORE: return "SCORE";
    case ST_EMPTY: return "EMPTY";
    case ST_COMMAND: return "COMMAND";
    default: return "";
    }
}

void res_init(Result *result) {
    result->status = ST_OK;
    result->count = 0;
}

void res_fail(Result *result, StatusCode status) {
    result->status = status;
    result->count = 0;
}

void res_add(Result *result, const char *text) {
    if (result->count >= MAX_LINES) {
        return;
    }
    snprintf(result->lines[result->count], MAX_LINE, "%s", text);
    result->count++;
}

void res_addf(Result *result, const char *format, ...) {
    va_list args;
    if (result->count >= MAX_LINES) {
        return;
    }
    va_start(args, format);
    vsnprintf(result->lines[result->count], MAX_LINE, format, args);
    va_end(args);
    result->count++;
}

char *lex_trim(char *text) {
    char *start = text;
    char *end = NULL;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        end--;
    }
    end[0] = '\0';
    return start;
}

void lex_lower(char *text) {
    while (*text != '\0') {
        *text = (char)tolower((unsigned char)*text);
        text++;
    }
}

bool lex_decode_int(const char *text, i64 low, i64 high, i64 *out) {
    i64 value = 0;
    const char *cursor = text;
    if (text == NULL || text[0] == '\0' || strlen(text) > 12) {
        return false;
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        value = value * 10 + (i64)(*cursor - '0');
        if (value > high) {
            return false;
        }
        cursor++;
    }
    if (value < low) {
        return false;
    }
    *out = value;
    return true;
}

const char *req_get(const Request *request, const char *key) {
    int index = 0;
    for (index = 0; index < request->pair_count; index++) {
        if (strcmp(request->pairs[index].key, key) == 0) {
            return request->pairs[index].value;
        }
    }
    return NULL;
}

bool req_validate(const Request *request, const char **required, int required_count,
                  const char **optional, int optional_count) {
    int index = 0;
    int scan = 0;
    if (!request->valid) {
        return false;
    }
    for (index = 0; index < request->pair_count; index++) {
        bool allowed = false;
        for (scan = 0; scan < required_count; scan++) {
            if (strcmp(request->pairs[index].key, required[scan]) == 0) {
                allowed = true;
            }
        }
        for (scan = 0; scan < optional_count; scan++) {
            if (strcmp(request->pairs[index].key, optional[scan]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    for (scan = 0; scan < required_count; scan++) {
        if (req_get(request, required[scan]) == NULL) {
            return false;
        }
    }
    return true;
}

void lex_parse_request(const char *line, Request *request) {
    char work[512];
    char *token = NULL;
    memset(request, 0, sizeof(*request));
    request->valid = true;
    if (strlen(line) >= sizeof(work)) {
        request->present = true;
        request->valid = false;
        return;
    }
    strcpy(work, line);
    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return;
    }
    request->present = true;
    if (strlen(token) >= sizeof(request->command)) {
        request->valid = false;
        return;
    }
    strcpy(request->command, token);
    for (size_t index = 0; index < strlen(request->command); index++) {
        request->command[index] = (char)toupper((unsigned char)request->command[index]);
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *split = strchr(token, '=');
        char key[20];
        char value[40];
        size_t key_len = 0;
        if (request->pair_count >= MAX_PAIRS || split == NULL || split == token || split[1] == '\0') {
            request->valid = false;
            return;
        }
        key_len = (size_t)(split - token);
        if (key_len >= sizeof(key) || strlen(split + 1) >= sizeof(value)) {
            request->valid = false;
            return;
        }
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        strcpy(value, split + 1);
        lex_lower(key);
        if (req_get(request, key) != NULL) {
            request->valid = false;
            return;
        }
        strcpy(request->pairs[request->pair_count].key, key);
        strcpy(request->pairs[request->pair_count].value, value);
        request->pair_count++;
        token = strtok(NULL, " \t\r\n");
    }
}
