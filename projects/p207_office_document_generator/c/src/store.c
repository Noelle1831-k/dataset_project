#include "app.h"

void copy_text(char *dst, const char *src, size_t size) {
    if (size == 0) {
        return;
    }
    size_t length = strlen(src);
    if (length >= size) {
        length = size - 1;
    }
    size_t i = 0;
    while (i < length) {
        dst[i] = src[i];
        i += 1;
    }
    dst[length] = '\0';
}

void init_state(State *state) {
    state->doc_count = 0;
    int i = 0;
    while (i < MAX_DOCS) {
        state->docs[i].block_count = 0;
        i += 1;
    }
}

Doc *find_doc(State *state, const char *id) {
    int i = 0;
    while (i < state->doc_count) {
        if (strcmp(state->docs[i].id, id) == 0) {
            return &state->docs[i];
        }
        i += 1;
    }
    return NULL;
}

Block *find_block(Doc *doc, const char *id) {
    if (doc == NULL) {
        return NULL;
    }
    int i = 0;
    while (i < doc->block_count) {
        if (strcmp(doc->blocks[i].id, id) == 0) {
            return &doc->blocks[i];
        }
        i += 1;
    }
    return NULL;
}

int block_cost(const char *kind, int units) {
    if (strcmp(kind, "TEXT") == 0) {
        return units * 2;
    }
    if (strcmp(kind, "TABLE") == 0) {
        return units * 4 + 6;
    }
    return units * 5;
}

int doc_cost(const Doc *doc) {
    int total = 0;
    int i = 0;
    while (i < doc->block_count) {
        total += block_cost(doc->blocks[i].kind, doc->blocks[i].units);
        i += 1;
    }
    return total;
}

int doc_score(const Doc *doc) {
    int bonus = 0;
    if (strcmp(doc->type, "LETTER") == 0) {
        bonus = 5;
    } else if (strcmp(doc->type, "MEMO") == 0) {
        bonus = 10;
    } else if (strcmp(doc->type, "REPORT") == 0) {
        bonus = 15;
    } else if (strcmp(doc->type, "SLIDES") == 0) {
        bonus = 20;
    }
    int title_length = (int)strlen(doc->title);
    return doc_cost(doc) * 10 + doc->block_count * 7 + bonus + title_length * 2;
}

int page_capacity(const Doc *doc) {
    if (strcmp(doc->style, "COMPACT") == 0) {
        return 150;
    }
    if (strcmp(doc->style, "WIDE") == 0) {
        return 96;
    }
    return 120;
}

void append_doc(State *state, Doc *doc) {
    if (state->doc_count >= MAX_DOCS) {
        return;
    }
    state->docs[state->doc_count] = *doc;
    state->doc_count += 1;
}

void remove_doc(State *state, const char *id) {
    int found = -1;
    int i = 0;
    while (i < state->doc_count) {
        if (strcmp(state->docs[i].id, id) == 0) {
            found = i;
            break;
        }
        i += 1;
    }
    if (found < 0) {
        return;
    }
    int j = found;
    while (j < state->doc_count - 1) {
        state->docs[j] = state->docs[j + 1];
        j += 1;
    }
    state->doc_count -= 1;
}
