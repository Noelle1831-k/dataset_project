#include "app.h"

int append_line(Engine *e, const char *bid, const char *text, char *code,
                long long *count) {
    Buffer *b = get_buffer(e, bid);
    if (b == NULL) {
        strcpy(code, "NO_BUF");
        return 0;
    }
    if (text[0] == '\0') {
        strcpy(code, "EMPTY_TEXT");
        return 0;
    }
    if (b->lines.count >= MAX_LINES) {
        strcpy(code, "LIMIT");
        return 0;
    }
    history_push(b);
    if (!lines_push(&b->lines, text)) {
        strcpy(code, "LIMIT");
        return 0;
    }
    b->rev += 1;
    *count = (long long)b->lines.count;
    code[0] = '\0';
    return 1;
}

void space_of(const Style *st, int depth, char *out) {
    int count = st->indent * depth;
    int n = 0;
    if (count >= TEXT_CAP) {
        count = TEXT_CAP - 1;
    }
    while (n < count) {
        out[n] = ' ';
        n += 1;
    }
    out[n] = '\0';
}

void wrap_line(const Style *st, int depth, const char *text, Lines *out) {
    char prefix[TEXT_CAP];
    char cont[TEXT_CAP];
    char cur[TEXT_CAP];
    char pre[TEXT_CAP];
    char head[TEXT_CAP];
    int guard = 0;
    int room = 0;
    int cut = 0;
    space_of(st, depth, prefix);
    space_of(st, depth + 1, cont);
    strcpy(cur, text);
    strcpy(pre, prefix);
    while ((int)(strlen(pre) + strlen(cur)) > st->maxwidth && guard < 64) {
        room = st->maxwidth - (int)strlen(pre);
        if (room <= 0) {
            break;
        }
        cut = -1;
        for (int i = room; i >= 0; i -= 1) {
            if (i < (int)strlen(cur) && cur[i] == ' ') {
                cut = i;
                break;
            }
        }
        if (cut <= 0) {
            break;
        }
        snprintf(head, TEXT_CAP, "%s%.*s", pre, cut, cur);
        lines_push(out, head);
        memmove(cur, cur + cut + 1, strlen(cur + cut + 1) + 1);
        while (cur[0] == ' ') {
            memmove(cur, cur + 1, strlen(cur + 1) + 1);
        }
        strcpy(pre, cont);
        guard += 1;
    }
    snprintf(head, TEXT_CAP, "%s%s", pre, cur);
    lines_push(out, head);
}

void shape_line(const Style *st, int depth, const char *text, Unit *units,
                int *unit_count, int *next_depth) {
    int close = 0;
    int opens = 0;
    int closes = 0;
    int count = 0;
    char rest[TEXT_CAP];
    char body[TEXT_CAP];
    Unit shaped[8];
    int shaped_count = 0;
    while (text[close] == '}') {
        close += 1;
    }
    if (close > 0) {
        depth = depth - close > 0 ? depth - close : 0;
    }
    trim_copy(text + close, rest);
    if (close > 0 && rest[0] != '\0' && strcmp(st->brace, "allman") == 0) {
        memset(body, '}', (size_t)close);
        body[close] = '\0';
        units[0].depth = depth;
        strcpy(units[0].text, body);
        units[1].depth = depth;
        strcpy(units[1].text, rest);
        count = 2;
    } else {
        memset(body, '}', (size_t)close);
        body[close] = '\0';
        if (rest[0] != '\0') {
            if (body[0] == '\0') {
                strcpy(body, rest);
            } else {
                strcat(body, " ");
                strcat(body, rest);
            }
        }
        units[0].depth = depth;
        strcpy(units[0].text, body);
        count = 1;
    }
    for (int i = 0; i < count; i += 1) {
        int d = units[i].depth;
        char t[TEXT_CAP];
        strcpy(t, units[i].text);
        if (strcmp(st->brace, "allman") == 0 && strcmp(t, "{") != 0 &&
            t[0] != '\0' && t[strlen(t) - 1] == '{') {
            char head[TEXT_CAP];
            t[strlen(t) - 1] = '\0';
            trim_copy(t, head);
            if (head[0] != '\0') {
                shaped[shaped_count].depth = d;
                strcpy(shaped[shaped_count].text, head);
                shaped_count += 1;
            }
            shaped[shaped_count].depth = d;
            strcpy(shaped[shaped_count].text, "{");
            shaped_count += 1;
        } else {
            shaped[shaped_count].depth = d;
            strcpy(shaped[shaped_count].text, t);
            shaped_count += 1;
        }
    }
    for (int i = 0; i < shaped_count; i += 1) {
        units[i] = shaped[i];
    }
    *unit_count = shaped_count;
    count_braces(text, &opens, &closes);
    *next_depth = depth + opens - (closes - close);
    if (*next_depth < 0) {
        *next_depth = 0;
    }
}

int format_buffer(Engine *e, const char *bid, char *code, long long *count,
                  long long *chars) {
    Buffer *b = get_buffer(e, bid);
    Style *st = NULL;
    Lines out;
    char text[TEXT_CAP];
    char merged[TEXT_CAP];
    int depth = 0;
    int pending = 0;
    if (b == NULL) {
        strcpy(code, "NO_BUF");
        return 0;
    }
    st = style_of(e, b);
    if (st == NULL) {
        strcpy(code, "NO_STYLE");
        return 0;
    }
    history_push(b);
    lines_init(&out);
    for (int i = 0; i < b->lines.count; i += 1) {
        Unit units[8];
        int unit_count = 0;
        collapse_ws(b->lines.items[i], text);
        if (text[0] == '\0') {
            if (out.count > 0) {
                pending = 1;
            }
            continue;
        }
        if (pending) {
            lines_push(&out, "");
            pending = 0;
        }
        shape_line(st, depth, text, units, &unit_count, &depth);
        for (int u = 0; u < unit_count; u += 1) {
            if (strcmp(st->brace, "knr") == 0 &&
                strcmp(units[u].text, "{") == 0 && out.count > 0 &&
                out.items[out.count - 1][0] != '\0') {
                snprintf(merged, TEXT_CAP, "%s {", out.items[out.count - 1]);
                if ((int)strlen(merged) <= st->maxwidth) {
                    char *copy = (char *)malloc(strlen(merged) + 1);
                    if (copy == NULL) {
                        break;
                    }
                    strcpy(copy, merged);
                    free(out.items[out.count - 1]);
                    out.items[out.count - 1] = copy;
                    continue;
                }
            }
            wrap_line(st, units[u].depth, units[u].text, &out);
        }
    }
    while (out.count > 0 && out.items[out.count - 1][0] == '\0') {
        free(out.items[out.count - 1]);
        out.count -= 1;
    }
    lines_free(&b->lines);
    b->lines = out;
    b->rev += 1;
    *count = (long long)b->lines.count;
    *chars = total_chars(b);
    code[0] = '\0';
    return 1;
}
