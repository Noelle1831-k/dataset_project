#include "app.h"

void safe_copy(char *dst, size_t cap, const char *src) {
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    while (index + 1 < cap && src[index] != '\0') {
        dst[index] = src[index];
        index += 1;
    }
    dst[index] = '\0';
}

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

static int is_alnum_char(char ch) {
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    return ch >= 'a' && ch <= 'z';
}

void trim_inplace(char *text) {
    int start = 0;
    int end = (int)strlen(text);
    int write_at = 0;
    while (text[start] != '\0' && is_space_char(text[start])) {
        start += 1;
    }
    while (end > start && is_space_char(text[end - 1])) {
        end -= 1;
    }
    while (start < end) {
        text[write_at] = text[start];
        write_at += 1;
        start += 1;
    }
    text[write_at] = '\0';
}

void lower_inplace(char *text) {
    int index = 0;
    while (text[index] != '\0') {
        if (text[index] >= 'A' && text[index] <= 'Z') {
            text[index] = (char)(text[index] - 'A' + 'a');
        }
        index += 1;
    }
}

int is_ascii_printable(const char *text) {
    int index = 0;
    while (text[index] != '\0') {
        int code = (int)text[index];
        if (code < 32 || code > 126 || text[index] == '|') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int valid_id(const char *value) {
    int length = (int)strlen(value);
    int index = 1;
    if (length == 0 || length > MAX_ID_LEN) {
        return 0;
    }
    if (!is_alnum_char(value[0])) {
        return 0;
    }
    while (index < length) {
        char ch = value[index];
        if (!is_alnum_char(ch) && ch != '_' && ch != '-') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int valid_text(const char *value) {
    char work[MAX_TEXT_LEN + 2];
    safe_copy(work, sizeof(work), value);
    trim_inplace(work);
    if (work[0] == '\0' || strlen(work) > MAX_TEXT_LEN) {
        return 0;
    }
    return is_ascii_printable(work);
}

int valid_tag(const char *value) {
    int length = (int)strlen(value);
    int index = 0;
    if (length == 0 || length > MAX_TAG_LEN) {
        return 0;
    }
    while (index < length) {
        char ch = value[index];
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '-') {
            index += 1;
            continue;
        }
        return 0;
    }
    return 1;
}

Token tokenize_line(const char *line) {
    Token token;
    char work[MAX_LINE_LEN];
    size_t pos = 0;
    token.ok = 0;
    token.command[0] = '\0';
    token.rest[0] = '\0';
    safe_copy(work, sizeof(work), line);
    trim_inplace(work);
    if (work[0] == '\0') {
        return token;
    }
    while (work[pos] != '\0' && work[pos] != ' ' && work[pos] != '\t') {
        pos += 1;
    }
    token.ok = 1;
    if (pos > sizeof(token.command) - 1) {
        pos = sizeof(token.command) - 1;
    }
    memcpy(token.command, work, pos);
    token.command[pos] = '\0';
    lower_inplace(token.command);
    {
        size_t index = 0;
        while (token.command[index] != '\0') {
            if (token.command[index] >= 'a' && token.command[index] <= 'z') {
                token.command[index] = (char)(token.command[index] - 'a' + 'A');
            }
            index += 1;
        }
    }
    safe_copy(token.rest, sizeof(token.rest), work + pos);
    trim_inplace(token.rest);
    return token;
}

int split_fields(const char *rest, int expected, FieldList *out) {
    const char *start = rest;
    out->count = 0;
    if (rest[0] == '\0') {
        return 0;
    }
    while (1) {
        const char *bar = strchr(start, '|');
        size_t length = bar != NULL ? (size_t)(bar - start) : strlen(start);
        char piece[MAX_FIELD_LEN];
        if (out->count >= MAX_FIELDS || length >= MAX_FIELD_LEN) {
            return 0;
        }
        memcpy(piece, start, length);
        piece[length] = '\0';
        trim_inplace(piece);
        safe_copy(out->items[out->count], MAX_FIELD_LEN, piece);
        out->count += 1;
        if (bar == NULL) {
            break;
        }
        start = bar + 1;
    }
    return out->count == expected;
}

ParsedInt parse_int(const char *value, int low, int high) {
    ParsedInt result;
    size_t index = 0;
    result.code = BAD_TYPE;
    result.value = 0;
    if (value[0] == '\0' || strlen(value) > 9) {
        return result;
    }
    while (value[index] != '\0') {
        if (value[index] < '0' || value[index] > '9') {
            return result;
        }
        index += 1;
    }
    {
        int number = atoi(value);
        if (number < low || number > high) {
            result.code = BAD_RANGE;
            return result;
        }
        result.code = OK;
        result.value = number;
    }
    return result;
}

int parse_tags(const char *value, char tags[][MAX_TAG_LEN + 1], int *tag_count) {
    const char *start = value;
    *tag_count = 0;
    if (value[0] == '\0' || strcmp(value, "-") == 0) {
        return 1;
    }
    while (1) {
        const char *comma = strchr(start, ',');
        size_t length = comma != NULL ? (size_t)(comma - start) : strlen(start);
        char piece[MAX_TAG_LEN + 8];
        char tag[MAX_TAG_LEN + 1];
        int duplicate = 0;
        int index = 0;
        if (length >= sizeof(piece)) {
            return 0;
        }
        memcpy(piece, start, length);
        piece[length] = '\0';
        trim_inplace(piece);
        lower_inplace(piece);
        if (strlen(piece) > MAX_TAG_LEN) {
            return 0;
        }
        safe_copy(tag, sizeof(tag), piece);
        if (!valid_tag(tag) || *tag_count >= MAX_TAGS) {
            return 0;
        }
        while (index < *tag_count) {
            if (strcmp(tags[index], tag) == 0) {
                duplicate = 1;
                break;
            }
            index += 1;
        }
        if (!duplicate) {
            safe_copy(tags[*tag_count], MAX_TAG_LEN + 1, tag);
            *tag_count += 1;
        }
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    {
        int left = 0;
        while (left < *tag_count) {
            int best = left;
            int scan = left + 1;
            while (scan < *tag_count) {
                if (strcmp(tags[scan], tags[best]) < 0) {
                    best = scan;
                }
                scan += 1;
            }
            if (best != left) {
                char swap[MAX_TAG_LEN + 1];
                safe_copy(swap, sizeof(swap), tags[left]);
                safe_copy(tags[left], MAX_TAG_LEN + 1, tags[best]);
                safe_copy(tags[best], MAX_TAG_LEN + 1, swap);
            }
            left += 1;
        }
    }
    return 1;
}

FieldValue parse_field(const char *field, const char *value) {
    FieldValue result;
    char work[MAX_FIELD_LEN];
    result.code = BAD_TYPE;
    result.text[0] = '\0';
    result.number = 0;
    result.tag_count = 0;
    safe_copy(work, sizeof(work), value);
    trim_inplace(work);
    if (strcmp(field, "title") == 0 || strcmp(field, "author") == 0) {
        if (!valid_text(work)) {
            return result;
        }
        result.code = OK;
        safe_copy(result.text, sizeof(result.text), work);
        return result;
    }
    if (strcmp(field, "year") == 0 || strcmp(field, "pages") == 0 || strcmp(field, "rating") == 0) {
        int low = 1000;
        int high = 2100;
        ParsedInt parsed;
        if (strcmp(field, "pages") == 0) {
            low = 1;
            high = 100000;
        } else if (strcmp(field, "rating") == 0) {
            low = 0;
            high = 10000;
        }
        parsed = parse_int(work, low, high);
        result.code = parsed.code;
        result.number = parsed.value;
        return result;
    }
    if (strcmp(field, "tags") == 0) {
        if (!parse_tags(work, result.tags, &result.tag_count)) {
            result.code = BAD_TAG;
            return result;
        }
        result.code = OK;
        return result;
    }
    return result;
}

QueryParse parse_query(const char *mode, const char *query) {
    QueryParse result;
    char text[MAX_TEXT_LEN + 2];
    result.ok = 0;
    result.error[0] = '\0';
    result.text[0] = '\0';
    if (strcmp(mode, "title") != 0 && strcmp(mode, "author") != 0 &&
        strcmp(mode, "tag") != 0 && strcmp(mode, "any") != 0) {
        safe_copy(result.error, sizeof(result.error), ERR_BAD_MODE);
        return result;
    }
    safe_copy(text, sizeof(text), query);
    trim_inplace(text);
    lower_inplace(text);
    if (text[0] == '\0' || strlen(text) > MAX_TEXT_LEN) {
        safe_copy(result.error, sizeof(result.error), ERR_BAD_VALUE);
        return result;
    }
    if (!is_ascii_printable(text)) {
        safe_copy(result.error, sizeof(result.error), ERR_BAD_VALUE);
        return result;
    }
    result.ok = 1;
    safe_copy(result.text, sizeof(result.text), text);
    return result;
}

const char *code_error(int code) {
    if (code == BAD_RANGE) {
        return ERR_BAD_RANGE;
    }
    return ERR_BAD_VALUE;
}
