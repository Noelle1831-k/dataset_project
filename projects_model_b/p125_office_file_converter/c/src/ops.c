#include "common.h"

static void lower_copy(const char *source, char *target) {
    size_t index = 0;
    for (; source[index] != '\0' && index < TOKEN_LEN - 1; index++) {
        target[index] = (char)tolower((unsigned char)source[index]);
    }
    target[index] = '\0';
}

StatusCode ops_register(Registry *registry, char tokens[][TOKEN_LEN], int count, Record *output) {
    static const char *KINDS[] = {"doc", "sheet", "slide", "image"};
    if (count != 5 && count != 6) return ST_BAD_SYNTAX;
    char id[TOKEN_LEN], kind[TOKEN_LEN], src[TOKEN_LEN], dst[TOKEN_LEN];
    if (!lex_id(tokens[0], id)) return ST_BAD_ID;
    if (!lex_word(tokens[1], KINDS, 4, kind) || !dom_kind_ok(kind)) return ST_BAD_KIND;
    lower_copy(tokens[2], src);
    lower_copy(tokens[3], dst);
    if (!dom_fmt_ok(kind, src) || !dom_fmt_ok(kind, dst)) return ST_BAD_FORMAT;
    int64_t size = 0, priority = 0;
    if (!lex_int(tokens[4], 1, 1000000, &size)) return ST_BAD_VALUE;
    if (count == 6 && !lex_int(tokens[5], 0, 5, &priority)) return ST_BAD_VALUE;
    if (reg_find(registry, id) != NULL) return ST_DUPLICATE;
    dom_build(output, id, kind, src, dst, size, priority);
    reg_add(registry, output);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, char tokens[][TOKEN_LEN], int count,
                      char *id, int64_t *changes) {
    static const char *STATUSES[] = {"queued", "converted", "failed"};
    if (count < 2) return ST_BAD_SYNTAX;
    if (!lex_id(tokens[0], id)) return ST_BAD_ID;
    Record *record = reg_find(registry, id);
    if (record == NULL) return ST_NOT_FOUND;
    int fields = 0;
    int64_t new_priority = 0, new_size = 0;
    char new_dst[TOKEN_LEN], new_status[TOKEN_LEN];
    for (int index = 1; index < count; index++) {
        char key[TOKEN_LEN], value[TOKEN_LEN];
        if (!lex_split(tokens[index], key, value)) return ST_BAD_FIELD;
        if (strcmp(key, "priority") == 0) {
            if (!lex_int(value, 0, 5, &new_priority)) return ST_BAD_VALUE;
            fields |= 1;
        } else if (strcmp(key, "size") == 0) {
            if (!lex_int(value, 1, 1000000, &new_size)) return ST_BAD_VALUE;
            fields |= 2;
        } else if (strcmp(key, "dst") == 0) {
            lower_copy(value, new_dst);
            if (!dom_fmt_ok(record->kind, new_dst)) return ST_BAD_VALUE;
            fields |= 4;
        } else if (strcmp(key, "status") == 0) {
            if (!lex_word(value, STATUSES, 3, new_status)) return ST_BAD_VALUE;
            fields |= 8;
        } else return ST_BAD_FIELD;
    }
    if (fields & 1) record->priority = new_priority;
    if (fields & 2) record->size = new_size;
    if (fields & 4) strcpy(record->dst, new_dst);
    if (fields & 8) strcpy(record->status, new_status);
    *changes = (fields & 1) + ((fields & 2) != 0) + ((fields & 4) != 0) + ((fields & 8) != 0);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, char tokens[][TOKEN_LEN], int count, char *id) {
    if (count != 1) return ST_BAD_SYNTAX;
    if (!lex_id(tokens[0], id)) return ST_BAD_ID;
    return reg_remove(registry, id) ? ST_OK : ST_NOT_FOUND;
}

StatusCode ops_convert(Registry *registry, char tokens[][TOKEN_LEN], int count,
                       char *id, int64_t *score) {
    if (count != 1 && count != 2) return ST_BAD_SYNTAX;
    if (!lex_id(tokens[0], id)) return ST_BAD_ID;
    char profile[TOKEN_LEN] = "balanced";
    if (count == 2) {
        lower_copy(tokens[1], profile);
        if (!dom_profile_ok(profile)) return ST_BAD_VALUE;
    }
    Record *record = reg_find(registry, id);
    if (record == NULL) return ST_NOT_FOUND;
    *score = dom_score(record->kind, record->size, profile);
    record->score = *score;
    record->attempts++;
    strcpy(record->status, "converted");
    return ST_OK;
}
