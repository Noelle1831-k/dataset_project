#include "common.h"

const char *status_text(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ERR_ARG";
        case ST_SYNTAX: return "ERR_SYNTAX";
        case ST_UNKNOWN: return "ERR_UNKNOWN";
        case ST_MISSING: return "ERR_MISSING";
        case ST_SCOPE: return "ERR_SCOPE";
        case ST_FIXED: return "ERR_FIXED";
        case ST_OCCUPIED: return "ERR_OCCUPIED";
        case ST_CONFLICT: return "ERR_CONFLICT";
        case ST_EMPTY_CELL: return "ERR_EMPTY_CELL";
        case ST_EMPTY: return "ERR_EMPTY";
        case ST_NO_HINT: return "ERR_NO_HINT";
        case ST_FULL: return "ERR_FULL";
        default: return "ERR_SYNTAX";
    }
}

static int key_allowed(const char *command, const char *key) {
    if (strcmp(command, "INIT") == 0) return strcmp(key, "DIFFICULTY") == 0;
    if (strcmp(command, "PLACE") == 0) return strcmp(key, "R") == 0 || strcmp(key, "C") == 0 || strcmp(key, "V") == 0;
    if (strcmp(command, "REMOVE") == 0) return strcmp(key, "R") == 0 || strcmp(key, "C") == 0;
    if (strcmp(command, "UNDO") == 0) return strcmp(key, "N") == 0;
    return 0;
}

static int decode_int(const char *text, int *value) {
    long long total = 0;
    const char *p = text;
    if (*p == '\0') return 0;
    while (*p != '\0') {
        if (!isdigit((unsigned char)*p)) return 0;
        total = total * 10 + (*p - '0');
        if (total > 100000000LL) return 0;
        ++p;
    }
    *value = (int)total;
    return 1;
}

StatusCode lex_parse(const char *line, Request *request) {
    char work[LINE_MAX_BYTES];
    char *token;
    char *eq;
    memset(request, 0, sizeof(*request));
    request->n = 1;
    if (strlen(line) >= sizeof(work)) return ST_SYNTAX;
    strcpy(work, line);
    for (char *p = work; *p != '\0'; ++p) *p = (char)toupper((unsigned char)*p);
    token = strtok(work, " \t\r\n");
    if (token == NULL) return ST_SYNTAX;
    if (strlen(token) >= REQUEST_NAME) return ST_UNKNOWN;
    strcpy(request->command, token);
    if (strcmp(token, "INIT") != 0 && strcmp(token, "PLACE") != 0 && strcmp(token, "REMOVE") != 0 &&
        strcmp(token, "HINT") != 0 && strcmp(token, "UNDO") != 0 && strcmp(token, "CHECK") != 0 &&
        strcmp(token, "STATS") != 0 && strcmp(token, "QUIT") != 0 && strcmp(token, "EXIT") != 0) {
        return ST_UNKNOWN;
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *key;
        const char *raw;
        eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) return ST_SYNTAX;
        *eq = '\0';
        key = token;
        raw = eq + 1;
        if (!key_allowed(request->command, key)) return ST_SYNTAX;
        if ((strcmp(key, "R") == 0 && request->has_r) || (strcmp(key, "C") == 0 && request->has_c) ||
            (strcmp(key, "V") == 0 && request->has_v) || (strcmp(key, "N") == 0 && request->has_n) ||
            (strcmp(key, "DIFFICULTY") == 0 && request->has_difficulty)) return ST_SYNTAX;
        if (strcmp(key, "DIFFICULTY") == 0) {
            if (strlen(raw) >= DIFFICULTY_NAME) return ST_BAD_ARG;
            strcpy(request->difficulty, raw);
            request->has_difficulty = true;
            if (strcmp(raw, "EASY") != 0 && strcmp(raw, "MEDIUM") != 0 && strcmp(raw, "HARD") != 0) return ST_BAD_ARG;
        } else {
            int value;
            if (!decode_int(raw, &value)) return ST_BAD_ARG;
            if (strcmp(key, "R") == 0) { request->r = value; request->has_r = true; }
            else if (strcmp(key, "C") == 0) { request->c = value; request->has_c = true; }
            else if (strcmp(key, "V") == 0) { request->v = value; request->has_v = true; }
            else { request->n = value; request->has_n = true; }
        }
    }
    if (strcmp(request->command, "INIT") == 0 && !request->has_difficulty) return ST_MISSING;
    if (strcmp(request->command, "PLACE") == 0 && (!request->has_r || !request->has_c || !request->has_v)) return ST_MISSING;
    if (strcmp(request->command, "REMOVE") == 0 && (!request->has_r || !request->has_c)) return ST_MISSING;
    return ST_OK;
}
