#include "common.h"

static StatusCode choose_word(const char *value, const char *const *allowed, char *out, size_t size) {
    char word[25];
    StatusCode status = lex_decode_word(value, 24, word);
    if (status != ST_OK) return status;
    for (size_t i = 0; allowed[i] != NULL; ++i) {
        if (strcmp(word, allowed[i]) == 0) {
            if (strlen(word) >= size) return ST_BAD_ARG;
            strcpy(out, word);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode dom_validate(int64_t x, int64_t y, int64_t w, int64_t h, int64_t layer) {
    if (x < 0 || y < 0 || w < 1 || h < 1 || layer < 0 || layer > 99) return ST_BAD_ARG;
    if (x + w > 10000 || y + h > 10000) return ST_BOUNDS;
    return ST_OK;
}

int64_t dom_area(const Element *entry) {
    return entry->w * entry->h;
}

StatusCode dom_build(const FieldMap *fields, Element *out) {
    const char *id = lex_fields_get(fields, "id");
    const char *kind = lex_fields_get(fields, "kind");
    const char *style = lex_fields_get(fields, "style");
    const char *label = lex_fields_get(fields, "label");
    Element candidate;
    StatusCode status = lex_decode_word(id, 16, candidate.id);
    if (status != ST_OK) return status;
    status = choose_word(kind, (const char *const[]){ "shape", "icon", "image", "label", NULL },
                         candidate.kind, sizeof(candidate.kind));
    if (status != ST_OK) return status;
    status = choose_word(style, (const char *const[]){ "flat", "outline", "shadow", "accent", NULL },
                         candidate.style, sizeof(candidate.style));
    if (status != ST_OK) return status;
    status = lex_decode_word(label ? label : "none", 24, candidate.label);
    if (status != ST_OK) return status;
    status = lex_decode_int(lex_fields_get(fields, "x"), 0, 10000, &candidate.x);
    if (status == ST_OK) status = lex_decode_int(lex_fields_get(fields, "y"), 0, 10000, &candidate.y);
    if (status == ST_OK) status = lex_decode_int(lex_fields_get(fields, "w"), 1, 10000, &candidate.w);
    if (status == ST_OK) status = lex_decode_int(lex_fields_get(fields, "h"), 1, 10000, &candidate.h);
    if (status == ST_OK) status = lex_decode_int(lex_fields_get(fields, "layer"), 0, 99, &candidate.layer);
    if (status != ST_OK) return status;
    status = dom_validate(candidate.x, candidate.y, candidate.w, candidate.h, candidate.layer);
    if (status != ST_OK) return status;
    *out = candidate;
    return ST_OK;
}

StatusCode dom_update(const Element *entry, const FieldMap *fields, Element *out) {
    Element candidate = *entry;
    int changed = 0;
    for (int i = 0; i < fields->count; ++i) {
        const Field *field = &fields->items[i];
        StatusCode status = ST_OK;
        if (strcmp(field->key, "id") == 0) continue;
        ++changed;
        if (strcmp(field->key, "kind") == 0)
            status = choose_word(field->value, (const char *const[]){ "shape", "icon", "image", "label", NULL },
                                 candidate.kind, sizeof(candidate.kind));
        else if (strcmp(field->key, "style") == 0)
            status = choose_word(field->value, (const char *const[]){ "flat", "outline", "shadow", "accent", NULL },
                                 candidate.style, sizeof(candidate.style));
        else if (strcmp(field->key, "label") == 0)
            status = lex_decode_word(field->value, 24, candidate.label);
        else if (strcmp(field->key, "layer") == 0)
            status = lex_decode_int(field->value, 0, 99, &candidate.layer);
        else if (strcmp(field->key, "x") == 0)
            status = lex_decode_int(field->value, 0, 10000, &candidate.x);
        else if (strcmp(field->key, "y") == 0)
            status = lex_decode_int(field->value, 0, 10000, &candidate.y);
        else if (strcmp(field->key, "w") == 0)
            status = lex_decode_int(field->value, 0, 10000, &candidate.w);
        else if (strcmp(field->key, "h") == 0)
            status = lex_decode_int(field->value, 0, 10000, &candidate.h);
        else return ST_BAD_ARG;
        if (status != ST_OK) return status;
    }
    if (changed == 0) return ST_BAD_ARG;
    StatusCode status = dom_validate(candidate.x, candidate.y, candidate.w, candidate.h, candidate.layer);
    if (status != ST_OK) return status;
    *out = candidate;
    return ST_OK;
}

StatusCode dom_grid(const FieldMap *fields, Grid *out) {
    Grid grid;
    StatusCode status = lex_decode_int(lex_fields_get(fields, "cols"), 1, 100, &grid.cols);
    if (status == ST_OK) status = lex_decode_int(lex_fields_get(fields, "rows"), 1, 100, &grid.rows);
    if (status == ST_OK) status = lex_decode_int(lex_fields_get(fields, "cell"), 1, 500, &grid.cell);
    if (status == ST_OK) status = lex_decode_int(lex_fields_get(fields, "gap"), 0, 100, &grid.gap);
    if (status != ST_OK) return status;
    *out = grid;
    return ST_OK;
}
