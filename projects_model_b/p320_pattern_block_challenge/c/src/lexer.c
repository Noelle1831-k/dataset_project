#include "common.h"

void err_set(Error *err, const char *code) {
    if (err == NULL) return;
    strncpy(err->code, code, NAME_CAP - 1);
    err->code[NAME_CAP - 1] = '\0';
}

static bool lex_allowed(const char *command, const char *key) {
    if (strcmp(command, "INIT") == 0) return strcmp(key, "level") == 0;
    if (strcmp(command, "PLACE") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "kind") == 0 ||
               strcmp(key, "rot") == 0 || strcmp(key, "row") == 0 || strcmp(key, "col") == 0;
    }
    if (strcmp(command, "MOVE") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "row") == 0 ||
               strcmp(key, "col") == 0 || strcmp(key, "rot") == 0;
    }
    if (strcmp(command, "REMOVE") == 0) return strcmp(key, "id") == 0;
    if (strcmp(command, "UNDO") == 0) return strcmp(key, "steps") == 0;
    if (strcmp(command, "REPORT") == 0) {
        return strcmp(key, "kind") == 0 || strcmp(key, "status") == 0 ||
               strcmp(key, "sort") == 0 || strcmp(key, "limit") == 0 ||
               strcmp(key, "hint") == 0;
    }
    return false;
}

bool lex_args_has(const Args *args, const char *key) {
    int i;
    for (i = 0; i < args->count; i++) {
        if (strcmp(args->items[i].key, key) == 0) return true;
    }
    return false;
}

const char *lex_args_get(const Args *args, const char *key) {
    int i;
    for (i = 0; i < args->count; i++) {
        if (strcmp(args->items[i].key, key) == 0) return args->items[i].value;
    }
    return NULL;
}

int lex_parse(const char *line, Parsed *out, Error *err) {
    const char *cursor = line;
    char token[128];
    int length;
    memset(out, 0, sizeof(Parsed));
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
    if (*cursor == '\0') return 0;
    length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length >= NAME_CAP - 1) { err_set(err, "CMD"); return -1; }
        out->command[length++] = (char)toupper((unsigned char)*cursor++);
    }
    out->command[length] = '\0';
    if (strcmp(out->command, "INIT") != 0 && strcmp(out->command, "PLACE") != 0 &&
        strcmp(out->command, "MOVE") != 0 && strcmp(out->command, "REMOVE") != 0 &&
        strcmp(out->command, "UNDO") != 0 && strcmp(out->command, "REPORT") != 0 &&
        strcmp(out->command, "EXIT") != 0 && strcmp(out->command, "QUIT") != 0) {
        err_set(err, "CMD");
        return -1;
    }
    for (;;) {
        char *equal;
        int i;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= (int)sizeof(token) - 1) { err_set(err, "ARG"); return -1; }
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') { err_set(err, "ARG"); return -1; }
        *equal = '\0';
        if (out->args.count >= ARG_CAP) { err_set(err, "ARG"); return -1; }
        for (i = 0; equal[i + 1] != '\0'; i++) equal[i + 1] = (char)tolower((unsigned char)equal[i + 1]);
        for (i = 0; i < out->args.count; i++) {
            if (strcmp(out->args.items[i].key, token) == 0) { err_set(err, "ARG"); return -1; }
        }
        if (!lex_allowed(out->command, token)) { err_set(err, "ARG"); return -1; }
        if (strlen(equal + 1) >= VALUE_CAP) { err_set(err, "ARG"); return -1; }
        strncpy(out->args.items[out->args.count].key, token, NAME_CAP - 1);
        strncpy(out->args.items[out->args.count].value, equal + 1, VALUE_CAP - 1);
        out->args.items[out->args.count].key[NAME_CAP - 1] = '\0';
        out->args.items[out->args.count].value[VALUE_CAP - 1] = '\0';
        out->args.count++;
    }
    return 1;
}

bool lex_int(const char *text, int *value, Error *err) {
    int index = 0;
    int sign = 1;
    int64_t total = 0;
    if (text[0] == '-') { sign = -1; index = 1; }
    if (text[index] == '\0') { err_set(err, "TYPE"); return false; }
    for (; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) { err_set(err, "TYPE"); return false; }
        total = total * 10 + (text[index] - '0');
        if (total > (int64_t)INT_MAX + 1) { err_set(err, "TYPE"); return false; }
    }
    if (sign == 1 && total > (int64_t)INT_MAX) { err_set(err, "TYPE"); return false; }
    *value = (int)(sign * total);
    return true;
}

bool lex_need_int(const Args *args, const char *key, int *value, Error *err) {
    const char *text = lex_args_get(args, key);
    if (text == NULL) { err_set(err, "ARG"); return false; }
    return lex_int(text, value, err);
}

bool lex_opt_int(const Args *args, const char *key, int fallback, int *value, Error *err) {
    const char *text = lex_args_get(args, key);
    if (text == NULL) { *value = fallback; return true; }
    return lex_int(text, value, err);
}

bool lex_text(const Args *args, const char *key, char *out, size_t cap, Error *err) {
    const char *text = lex_args_get(args, key);
    size_t i;
    if (text == NULL) { err_set(err, "ARG"); return false; }
    if (strlen(text) >= cap) { err_set(err, "TYPE"); return false; }
    for (i = 0; text[i] != '\0'; i++) out[i] = (char)tolower((unsigned char)text[i]);
    out[i] = '\0';
    return true;
}

bool lex_enum(const Args *args, const char *key, const char *const *allowed, int count, char *out, size_t cap, Error *err) {
    int i;
    if (!lex_text(args, key, out, cap, err)) return false;
    for (i = 0; i < count; i++) if (strcmp(out, allowed[i]) == 0) return true;
    err_set(err, "TYPE");
    return false;
}

bool lex_no_args(const Args *args, Error *err) {
    if (args->count != 0) { err_set(err, "ARG"); return false; }
    return true;
}
