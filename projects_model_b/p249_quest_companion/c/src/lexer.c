#include "common.h"

static bool lex_ascii_alnum(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9');
}

StatusCode fail_with(ErrCode *err, const char *code) {
    if (err != NULL) {
        err->code = code;
    }
    return ST_BAD_ARG;
}

bool lex_valid_token(const char *text, size_t limit, bool allow_dot) {
    size_t length;
    size_t index;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char ch = text[index];
        if (lex_ascii_alnum(ch) || ch == '_' || ch == '-') {
            continue;
        }
        if (allow_dot && ch == '.') {
            continue;
        }
        return false;
    }
    return true;
}

StatusCode lex_decode_nonneg(const char *raw, int64_t *out, ErrCode *err) {
    size_t length;
    size_t index;
    if (raw == NULL) {
        return fail_with(err, "TYPE");
    }
    length = strlen(raw);
    if (length == 0 || length > 9) {
        return fail_with(err, "TYPE");
    }
    for (index = 0; index < length; ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return fail_with(err, "TYPE");
        }
    }
    *out = (int64_t)strtoll(raw, NULL, 10);
    return ST_OK;
}

StatusCode lex_split_tags(const char *raw, Quest *quest, ErrCode *err) {
    size_t start = 0;
    size_t length = strlen(raw);
    size_t tag_index;
    quest->tag_count = 0;
    while (1) {
        size_t comma = start;
        size_t part_length;
        while (comma < length && raw[comma] != ',') {
            ++comma;
        }
        part_length = comma - start;
        if (part_length == 0 || part_length > QC_MAX_TAG) {
            return fail_with(err, "TAG");
        }
        if (quest->tag_count >= QC_MAX_TAGS) {
            return fail_with(err, "TAG");
        }
        for (tag_index = 0; tag_index < part_length; ++tag_index) {
            char ch = raw[start + tag_index];
            if (!(lex_ascii_alnum(ch) || ch == '_' || ch == '-')) {
                return fail_with(err, "TAG");
            }
            quest->tags[quest->tag_count][tag_index] =
                (char)tolower((unsigned char)ch);
        }
        quest->tags[quest->tag_count][part_length] = '\0';
        for (tag_index = 0; tag_index < quest->tag_count; ++tag_index) {
            if (strcmp(quest->tags[tag_index], quest->tags[quest->tag_count]) == 0) {
                return fail_with(err, "TAG");
            }
        }
        quest->tag_count += 1;
        if (comma == length) {
            break;
        }
        start = comma + 1;
    }
    return ST_OK;
}

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

StatusCode lex_line(const char *raw, LexedLine *out, ErrCode *err) {
    size_t position = 0;
    size_t length = strlen(raw);
    memset(out, 0, sizeof(*out));
    out->blank = true;
    while (position < length && is_space(raw[position])) {
        ++position;
    }
    if (position >= length) {
        return ST_OK;
    }
    out->blank = false;
    {
        size_t start = position;
        size_t command_length;
        size_t index;
        while (position < length && !is_space(raw[position])) {
            ++position;
        }
        command_length = position - start;
        if (command_length == 0 || command_length > 16) {
            return fail_with(err, "CMD");
        }
        for (index = 0; index < command_length; ++index) {
            char ch = raw[start + index];
            if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))) {
                return fail_with(err, "CMD");
            }
            out->command[index] = (char)toupper((unsigned char)ch);
        }
        out->command[command_length] = '\0';
    }
    while (position < length) {
        size_t start;
        size_t token_length;
        size_t eq;
        size_t index;
        while (position < length && is_space(raw[position])) {
            ++position;
        }
        if (position >= length) {
            break;
        }
        start = position;
        while (position < length && !is_space(raw[position])) {
            ++position;
        }
        token_length = position - start;
        eq = start;
        while (eq < start + token_length && raw[eq] != '=') {
            ++eq;
        }
        if (eq == start + token_length) {
            return fail_with(err, "SYNTAX");
        }
        for (index = eq + 1; index < start + token_length; ++index) {
            if (raw[index] == '=') {
                return fail_with(err, "SYNTAX");
            }
        }
        if (out->field_count >= QC_MAX_FIELDS) {
            return fail_with(err, "ARG");
        }
        {
            size_t key_length = eq - start;
            size_t value_length = start + token_length - eq - 1;
            Field *field = &out->fields[out->field_count];
            if (key_length == 0 || key_length > 24 || value_length == 0 ||
                value_length >= QC_VALUE_CAP) {
                return fail_with(err, "SYNTAX");
            }
            for (index = 0; index < key_length; ++index) {
                char ch = raw[start + index];
                if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                      (ch >= '0' && ch <= '9') || ch == '_')) {
                    return fail_with(err, "SYNTAX");
                }
                field->key[index] = (char)tolower((unsigned char)ch);
            }
            field->key[key_length] = '\0';
            if (field->key[0] < 'a' || field->key[0] > 'z') {
                return fail_with(err, "SYNTAX");
            }
            for (index = 0; index < value_length; ++index) {
                field->value[index] = raw[eq + 1 + index];
            }
            field->value[value_length] = '\0';
            for (index = 0; index < out->field_count; ++index) {
                if (strcmp(out->fields[index].key, field->key) == 0) {
                    return fail_with(err, "ARG");
                }
            }
            out->field_count += 1;
        }
    }
    return ST_OK;
}

const Field *lex_find_field(const LexedLine *line, const char *key) {
    size_t index;
    for (index = 0; index < line->field_count; ++index) {
        if (strcmp(line->fields[index].key, key) == 0) {
            return &line->fields[index];
        }
    }
    return NULL;
}
