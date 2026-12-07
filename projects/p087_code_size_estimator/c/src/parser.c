#include "app.h"

void copy_text(char *dst, size_t cap, const char *src) {
    size_t len = 0;
    if (cap == 0) {
        return;
    }
    while (src[len] != '\0' && len + 1 < cap) {
        dst[len] = src[len];
        len += 1;
    }
    dst[len] = '\0';
}

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int split_line(char *line, char *tokens[], int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool token_ok(const char *value) {
    size_t len = strlen(value);
    size_t i = 0;
    if (len == 0 || len > MAX_ID_LEN) {
        return false;
    }
    for (i = 0; i < len; i += 1) {
        char ch = value[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
    }
    return true;
}

const char *read_int(const char *token, int low, int high, int *out) {
    size_t index = 0;
    size_t start = 0;
    long value = 0;
    if (token[0] == '\0') {
        return "ARGS";
    }
    if (token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return "ARGS";
    }
    for (index = start; token[index] != '\0'; index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return "ARGS";
        }
        value = value * 10 + (token[index] - '0');
        if (value > 100000000) {
            return "ARGS";
        }
    }
    if (start == 1) {
        value = -value;
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    *out = (int)value;
    return NULL;
}

static bool in_list(const char *value, const char *const *items, int count) {
    int i = 0;
    for (i = 0; i < count; i += 1) {
        if (strcmp(value, items[i]) == 0) {
            return true;
        }
    }
    return false;
}

static const char *LANGS[] = {"py", "js", "cpp", "c"};
static const char *KINDS[] = {"core", "util", "test"};
static const char *FIELDS[] = {"lang", "kind", "loc", "blank", "comment", "cplx"};
static const char *METRICS[] = {"loc", "code", "blank", "comment", "cplx", "density", "risk"};

const char *parse_add(char *parts[], int count, AddArgs *out) {
    const char *err = NULL;
    if (count != 8) {
        return "ARGS";
    }
    if (!token_ok(parts[1])) {
        return "ID";
    }
    if (!in_list(parts[2], LANGS, 4) || !in_list(parts[3], KINDS, 3)) {
        return "ENUM";
    }
    copy_text(out->id, sizeof(out->id), parts[1]);
    copy_text(out->lang, sizeof(out->lang), parts[2]);
    copy_text(out->kind, sizeof(out->kind), parts[3]);
    err = read_int(parts[4], 1, 20000, &out->loc);
    if (err != NULL) {
        return err;
    }
    err = read_int(parts[5], 0, 20000, &out->blank);
    if (err != NULL) {
        return err;
    }
    err = read_int(parts[6], 0, 20000, &out->comment);
    if (err != NULL) {
        return err;
    }
    err = read_int(parts[7], 0, 5000, &out->cplx);
    if (err != NULL) {
        return err;
    }
    return NULL;
}

const char *parse_set(char *parts[], int count, SetArgs *out) {
    const char *err = NULL;
    if (count != 4) {
        return "ARGS";
    }
    if (!token_ok(parts[1])) {
        return "ID";
    }
    if (!in_list(parts[2], FIELDS, 6)) {
        return "FIELD";
    }
    copy_text(out->id, sizeof(out->id), parts[1]);
    copy_text(out->field, sizeof(out->field), parts[2]);
    copy_text(out->text, sizeof(out->text), parts[3]);
    out->number = 0;
    out->numeric = false;
    if (strcmp(parts[2], "lang") == 0) {
        if (!in_list(parts[3], LANGS, 4)) {
            return "ENUM";
        }
    } else if (strcmp(parts[2], "kind") == 0) {
        if (!in_list(parts[3], KINDS, 3)) {
            return "ENUM";
        }
    } else {
        int low = 0;
        int high = 20000;
        if (strcmp(parts[2], "loc") == 0) {
            low = 1;
        } else if (strcmp(parts[2], "cplx") == 0) {
            high = 5000;
        }
        err = read_int(parts[3], low, high, &out->number);
        if (err != NULL) {
            return err;
        }
        out->numeric = true;
    }
    return NULL;
}

const char *parse_filter(char *parts[], int count, FilterArgs *out) {
    if (count < 1 || count > 3) {
        return "ARGS";
    }
    copy_text(out->lang, sizeof(out->lang), count >= 2 ? parts[1] : "*");
    copy_text(out->kind, sizeof(out->kind), count >= 3 ? parts[2] : "*");
    if (strcmp(out->lang, "*") != 0 && !in_list(out->lang, LANGS, 4)) {
        return "ENUM";
    }
    if (strcmp(out->kind, "*") != 0 && !in_list(out->kind, KINDS, 3)) {
        return "ENUM";
    }
    return NULL;
}

const char *parse_rank(char *parts[], int count, RankArgs *out) {
    const char *err = NULL;
    if (count != 3) {
        return "ARGS";
    }
    err = read_int(parts[1], 1, 50, &out->k);
    if (err != NULL) {
        return err;
    }
    if (!in_list(parts[2], METRICS, 7)) {
        return "ENUM";
    }
    copy_text(out->metric, sizeof(out->metric), parts[2]);
    return NULL;
}

const char *parse_count(char *parts[], int count, int *out) {
    if (count < 1 || count > 2) {
        return "ARGS";
    }
    if (count == 1) {
        *out = 1;
        return NULL;
    }
    return read_int(parts[1], 1, 100, out);
}

const char *parse_batch(char *parts[], int count, char *action, size_t cap) {
    if (count != 2) {
        return "ARGS";
    }
    if (strcmp(parts[1], "BEGIN") != 0 && strcmp(parts[1], "COMMIT") != 0 &&
        strcmp(parts[1], "ROLLBACK") != 0) {
        return "ARGS";
    }
    copy_text(action, cap, parts[1]);
    return NULL;
}
