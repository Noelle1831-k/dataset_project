#include "app.h"

void lines_init(Lines *ls) {
    ls->items = NULL;
    ls->count = 0;
    ls->cap = 0;
}

int lines_push(Lines *ls, const char *text) {
    char *copy = NULL;
    char **grown = NULL;
    int cap = 0;
    if (ls->count >= MAX_LINES) {
        return 0;
    }
    if (ls->count == ls->cap) {
        cap = ls->cap == 0 ? 8 : ls->cap * 2;
        grown = (char **)realloc(ls->items, sizeof(char *) * (size_t)cap);
        if (grown == NULL) {
            return 0;
        }
        ls->items = grown;
        ls->cap = cap;
    }
    copy = (char *)malloc(strlen(text) + 1);
    if (copy == NULL) {
        return 0;
    }
    strcpy(copy, text);
    ls->items[ls->count] = copy;
    ls->count += 1;
    return 1;
}

void lines_copy(Lines *dst, const Lines *src) {
    lines_init(dst);
    for (int i = 0; i < src->count; i += 1) {
        if (!lines_push(dst, src->items[i])) {
            break;
        }
    }
}

void lines_free(Lines *ls) {
    for (int i = 0; i < ls->count; i += 1) {
        free(ls->items[i]);
    }
    free(ls->items);
    lines_init(ls);
}

static Style *find_style(Engine *e, const char *sid) {
    for (int i = 0; i < e->style_count; i += 1) {
        if (strcmp(e->styles[i].sid, sid) == 0) {
            return &e->styles[i];
        }
    }
    return NULL;
}

static Buffer *find_buffer(Engine *e, const char *bid) {
    for (int i = 0; i < e->buffer_count; i += 1) {
        if (strcmp(e->buffers[i].bid, bid) == 0) {
            return &e->buffers[i];
        }
    }
    return NULL;
}

int define_style(Engine *e, const char *sid, int indent, int maxwidth,
                 const char *brace, char *code) {
    Style *st = NULL;
    if (!valid_id(sid)) {
        strcpy(code, "BAD_ID");
        return 0;
    }
    if (!valid_brace(brace)) {
        strcpy(code, "BAD_BRACE");
        return 0;
    }
    if (indent < 1 || indent > 8 || maxwidth < 20 || maxwidth > 200) {
        strcpy(code, "RANGE");
        return 0;
    }
    if (find_style(e, sid) != NULL) {
        strcpy(code, "DUP_STYLE");
        return 0;
    }
    if (e->style_count >= MAX_STYLES) {
        strcpy(code, "LIMIT");
        return 0;
    }
    st = &e->styles[e->style_count];
    strcpy(st->sid, sid);
    st->indent = indent;
    st->maxwidth = maxwidth;
    strcpy(st->brace, brace);
    e->style_count += 1;
    code[0] = '\0';
    return 1;
}

int load_buffer(Engine *e, const char *bid, const char *sid, const char *lang,
                char *code) {
    Buffer *b = NULL;
    if (!valid_id(bid)) {
        strcpy(code, "BAD_ID");
        return 0;
    }
    if (!valid_lang(lang)) {
        strcpy(code, "BAD_LANG");
        return 0;
    }
    if (e->buffer_count >= MAX_BUFFERS) {
        strcpy(code, "LIMIT");
        return 0;
    }
    if (find_buffer(e, bid) != NULL) {
        strcpy(code, "DUP_BUF");
        return 0;
    }
    if (find_style(e, sid) == NULL) {
        strcpy(code, "NO_STYLE");
        return 0;
    }
    b = &e->buffers[e->buffer_count];
    strcpy(b->bid, bid);
    strcpy(b->sid, sid);
    strcpy(b->lang, lang);
    lines_init(&b->lines);
    b->rev = 0;
    b->stack_count = 0;
    e->buffer_count += 1;
    code[0] = '\0';
    return 1;
}

Buffer *get_buffer(Engine *e, const char *bid) {
    return find_buffer(e, bid);
}

Style *style_of(Engine *e, Buffer *b) {
    if (b == NULL) {
        return NULL;
    }
    return find_style(e, b->sid);
}

long long total_chars(Buffer *b) {
    long long total = 0;
    for (int i = 0; i < b->lines.count; i += 1) {
        total += (long long)strlen(b->lines.items[i]);
    }
    return total;
}
