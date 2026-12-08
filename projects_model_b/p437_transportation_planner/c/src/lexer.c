#include "common.h"

static int is_key_char(char ch) {
    return ch >= 'a' && ch <= 'z';
}

static void trim_bounds(const char *line, int *start, int *end) {
    int first = 0;
    int last = (int)strlen(line);
    while (first < last && isspace((unsigned char)line[first]) != 0) {
        first += 1;
    }
    while (last > first && isspace((unsigned char)line[last - 1]) != 0) {
        last -= 1;
    }
    *start = first;
    *end = last;
}

int lex_blank(const char *line) {
    int start = 0;
    int end = 0;
    trim_bounds(line, &start, &end);
    return end == start;
}

static int valid_verb(const char *word, int length) {
    int index = 0;
    if (length == 0 || length > MAX_VERB_LEN) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        if (word[index] < 'A' || word[index] > 'Z') {
            return 0;
        }
    }
    return 1;
}

int lex_tokenize(const char *line, Request *out, const char **err) {
    int start = 0;
    int end = 0;
    int cursor = 0;
    int word_index = 0;
    char word[MAX_LINE_LEN + 1];
    trim_bounds(line, &start, &end);
    if (end - start > MAX_LINE_LEN) {
        *err = "BAD_SYNTAX";
        return 0;
    }
    out->field_count = 0;
    cursor = start;
    while (cursor < end) {
        int word_start = 0;
        int word_len = 0;
        while (cursor < end && isspace((unsigned char)line[cursor]) != 0) {
            cursor += 1;
        }
        word_start = cursor;
        while (cursor < end && isspace((unsigned char)line[cursor]) == 0) {
            cursor += 1;
        }
        word_len = cursor - word_start;
        if (word_len == 0) {
            break;
        }
        memcpy(word, line + word_start, (size_t)word_len);
        word[word_len] = '\0';
        if (word_index == 0) {
            if (!valid_verb(word, word_len)) {
                *err = "BAD_SYNTAX";
                return 0;
            }
            memcpy(out->verb, word, (size_t)word_len + 1);
        } else {
            const char *eq = strchr(word, '=');
            char field_key[MAX_KEY_LEN + 1];
            const char *field_value = NULL;
            int key_len = 0;
            int index = 0;
            if (eq == NULL || strchr(eq + 1, '=') != NULL) {
                *err = "BAD_SYNTAX";
                return 0;
            }
            field_value = eq + 1;
            key_len = (int)(eq - word);
            if (key_len <= 0 || key_len > MAX_KEY_LEN) {
                *err = "BAD_SYNTAX";
                return 0;
            }
            if ((int)strlen(field_value) <= 0 || (int)strlen(field_value) > MAX_VALUE_LEN - 1) {
                *err = "BAD_SYNTAX";
                return 0;
            }
            for (index = 0; index < key_len; index += 1) {
                if (!is_key_char(word[index])) {
                    *err = "BAD_SYNTAX";
                    return 0;
                }
            }
            memcpy(field_key, word, (size_t)key_len);
            field_key[key_len] = '\0';
            if (out->field_count >= MAX_FIELDS) {
                *err = "BAD_SYNTAX";
                return 0;
            }
            for (index = 0; index < out->field_count; index += 1) {
                if (strcmp(out->fields[index].key, field_key) == 0) {
                    *err = "BAD_SYNTAX";
                    return 0;
                }
            }
            {
                Field *slot = &out->fields[out->field_count];
                memcpy(slot->key, field_key, (size_t)key_len + 1);
                memcpy(slot->value, field_value, strlen(field_value) + 1);
                out->field_count += 1;
            }
        }
        word_index += 1;
    }
    if (word_index == 0) {
        *err = "BAD_SYNTAX";
        return 0;
    }
    return 1;
}

int lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t index = 0;
    size_t start = 0;
    int negative = 0;
    int64_t value = 0;
    if (raw == NULL || raw[0] == '\0') {
        return 0;
    }
    if (raw[0] == '-') {
        negative = 1;
        start = 1;
    }
    if (raw[start] == '\0') {
        return 0;
    }
    for (index = start; raw[index] != '\0'; index += 1) {
        if (raw[index] < '0' || raw[index] > '9') {
            return 0;
        }
        value = value * 10 + (int64_t)(raw[index] - '0');
        if (value > INT64_C(1000000000000)) {
            return 0;
        }
    }
    if (negative != 0) {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int lex_decode_id(const char *raw, char *out) {
    size_t index = 0;
    size_t length = strlen(raw);
    if (length == 0 || length > MAX_ID_LEN) {
        return 0;
    }
    if (raw[0] < 'a' || raw[0] > 'z') {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        char ch = raw[index];
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_') {
            continue;
        }
        return 0;
    }
    memcpy(out, raw, length + 1);
    return 1;
}

static int spec_matches(const FieldSpec *spec, const char *raw) {
    int index = 0;
    for (index = 0; index < spec->option_count; index += 1) {
        if (strcmp(spec->options[index], raw) == 0) {
            return 1;
        }
    }
    return 0;
}

static void value_put_text(ValueSet *out, const char *key, const char *text) {
    ValueItem *slot = &out->items[out->count];
    memcpy(slot->key, key, strlen(key) + 1);
    slot->is_num = 0;
    slot->num = 0;
    memcpy(slot->text, text, strlen(text) + 1);
    out->count += 1;
}

static void value_put_num(ValueSet *out, const char *key, int64_t num) {
    ValueItem *slot = &out->items[out->count];
    memcpy(slot->key, key, strlen(key) + 1);
    slot->is_num = 1;
    slot->num = num;
    slot->text[0] = '\0';
    out->count += 1;
}

int lex_decode_request(const Request *req, const Schema *schema, const char *const *required,
                       int required_count, ValueSet *out, const char **err) {
    int index = 0;
    int probe = 0;
    out->count = 0;
    for (index = 0; index < required_count; index += 1) {
        int present = 0;
        for (probe = 0; probe < req->field_count; probe += 1) {
            if (strcmp(req->fields[probe].key, required[index]) == 0) {
                present = 1;
                break;
            }
        }
        if (!present) {
            *err = "BAD_ARG";
            return 0;
        }
    }
    for (index = 0; index < req->field_count; index += 1) {
        const Field *field = &req->fields[index];
        const FieldSpec *spec = NULL;
        int spec_index = 0;
        for (spec_index = 0; spec_index < schema->count; spec_index += 1) {
            if (strcmp(schema->specs[spec_index].key, field->key) == 0) {
                spec = &schema->specs[spec_index];
                break;
            }
        }
        if (spec == NULL) {
            *err = "BAD_KEY";
            return 0;
        }
        if (spec->kind == FK_INT) {
            int64_t value = 0;
            if (!lex_decode_int(field->value, spec->low, spec->high, &value)) {
                *err = "BAD_VALUE";
                return 0;
            }
            value_put_num(out, field->key, value);
        } else if (spec->kind == FK_ID) {
            char value[MAX_ID_LEN + 1];
            if (!lex_decode_id(field->value, value)) {
                *err = "BAD_VALUE";
                return 0;
            }
            value_put_text(out, field->key, value);
        } else if (spec->kind == FK_MODE) {
            if (dom_mode_index(field->value) < 0) {
                *err = "UNKNOWN_MODE";
                return 0;
            }
            value_put_text(out, field->key, field->value);
        } else {
            if (!spec_matches(spec, field->value)) {
                *err = spec->code;
                return 0;
            }
            value_put_text(out, field->key, field->value);
        }
    }
    return 1;
}

static ValueItem *value_find(const ValueSet *values, const char *key) {
    int index = 0;
    for (index = 0; index < values->count; index += 1) {
        if (strcmp(values->items[index].key, key) == 0) {
            return (ValueItem *)&values->items[index];
        }
    }
    return NULL;
}

int val_has(const ValueSet *values, const char *key) {
    return value_find(values, key) != NULL;
}

int64_t val_num(const ValueSet *values, const char *key) {
    ValueItem *item = value_find(values, key);
    return item == NULL ? 0 : item->num;
}

const char *val_text(const ValueSet *values, const char *key) {
    ValueItem *item = value_find(values, key);
    return item == NULL ? NULL : item->text;
}
