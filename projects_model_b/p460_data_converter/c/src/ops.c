#include "common.h"

StatusCode ops_define(Registry *reg, Journal *jrn, const char *id_text,
                      const char *format_text, const char *schema_text,
                      char *out, size_t cap) {
    char id[MAX_ID];
    char format[MAX_FORMAT];
    Column cols[MAX_COLS];
    int ncols = 0;
    if (!lex_ident(id_text, 16, id) || !lex_format(format_text, format)
        || !dom_parse_schema(schema_text, cols, &ncols)) return ST_SYNTAX;
    if (reg_find(reg, id) != NULL) return ST_EXISTS;
    Dataset dataset;
    memset(&dataset, 0, sizeof(dataset));
    strcpy(dataset.id, id);
    strcpy(dataset.format, format);
    dataset.ncols = ncols;
    memcpy(dataset.cols, cols, (size_t)ncols * sizeof(Column));
    dataset.nrows = 0;
    if (!reg_add(reg, &dataset)) return ST_LIMIT;
    jrn_record(jrn, 0, id);
    snprintf(out, cap, "OK DEFINE id=%s format=%s cols=%d", id, format, ncols);
    return ST_OK;
}

StatusCode ops_append(Registry *reg, Journal *jrn, const char *id_text,
                      const char *values_text, char *out, size_t cap) {
    char id[MAX_ID];
    Dataset *dataset = NULL;
    if (lex_ident(id_text, 16, id)) dataset = reg_find(reg, id);
    if (dataset == NULL) return ST_NOT_FOUND;
    if (dataset->nrows >= MAX_ROWS) return ST_LIMIT;
    Parts values;
    if (!lex_parts(values_text, '|', &values)) return ST_BAD_ARG;
    if (values.count != dataset->ncols) return ST_BAD_ARG;
    char row[MAX_COLS][MAX_CELL];
    for (int i = 0; i < values.count; ++i) {
        if (!dom_canonical_cell(values.items[i], dataset->cols[i].kind, row[i])) {
            return ST_TYPE;
        }
    }
    for (int i = 0; i < values.count; ++i) {
        strcpy(dataset->cells[dataset->nrows][i], row[i]);
    }
    ++dataset->nrows;
    jrn_record(jrn, 1, id);
    snprintf(out, cap, "OK APPEND id=%s rows=%d", id, dataset->nrows);
    return ST_OK;
}

StatusCode ops_convert(Registry *reg, Journal *jrn, const char *source_text,
                       const char *new_text, const char *format_text,
                       const char *specs_text, char *out, size_t cap) {
    char source_id[MAX_ID];
    char new_id[MAX_ID];
    char format[MAX_FORMAT];
    Dataset *source = NULL;
    if (lex_ident(source_text, 16, source_id)) source = reg_find(reg, source_id);
    if (source == NULL) return ST_NOT_FOUND;
    const bool valid_new = lex_ident(new_text, 16, new_id);
    const bool valid_format = lex_format(format_text, format);
    const bool duplicate = valid_new && reg_find(reg, new_id) != NULL;
    if (!valid_format || !valid_new || duplicate) return duplicate ? ST_EXISTS : ST_SYNTAX;
    Parts specs;
    if (!lex_parts(specs_text, ',', &specs)) return ST_BAD_ARG;
    char names[MAX_COLS][MAX_NAME];
    int kinds[MAX_COLS];
    int sources[MAX_COLS];
    int nproj = 0;
    for (int i = 0; i < specs.count; ++i) {
        const char *colon = strchr(specs.items[i], ':');
        if (colon == NULL || strchr(colon + 1, ':') != NULL) return ST_SYNTAX;
        const size_t name_len = (size_t)(colon - specs.items[i]);
        if (name_len >= MAX_NAME) return ST_NOT_FOUND;
        char name[MAX_NAME];
        memcpy(name, specs.items[i], name_len);
        name[name_len] = '\0';
        char kind_text[MAX_TOKEN];
        lex_lower(colon + 1, kind_text);
        const int kind = lex_type(kind_text);
        int source_index = reg_column_index(source, name);
        if (source_index < 0) return ST_NOT_FOUND;
        if (kind < 0) return ST_TYPE;
        for (int j = 0; j < nproj; ++j) {
            if (strcmp(names[j], name) == 0) return ST_BAD_ARG;
        }
        strcpy(names[nproj], name);
        kinds[nproj] = kind;
        sources[nproj] = source_index;
        ++nproj;
    }
    if (nproj == 0) return ST_BAD_ARG;
    Dataset target;
    memset(&target, 0, sizeof(target));
    strcpy(target.id, new_id);
    strcpy(target.format, format);
    target.ncols = nproj;
    for (int i = 0; i < nproj; ++i) {
        strcpy(target.cols[i].name, names[i]);
        target.cols[i].kind = kinds[i];
    }
    for (int r = 0; r < source->nrows; ++r) {
        for (int p = 0; p < nproj; ++p) {
            char cell[MAX_CELL];
            if (!dom_convert_cell(source->cells[r][sources[p]],
                                  source->cols[sources[p]].kind, kinds[p], cell)) {
                return ST_TYPE;
            }
            strcpy(target.cells[r][p], cell);
        }
    }
    target.nrows = source->nrows;
    if (!reg_add(reg, &target)) return ST_LIMIT;
    jrn_record(jrn, 0, new_id);
    snprintf(out, cap, "OK CONVERT id=%s source=%s format=%s rows=%d cols=%d",
             new_id, source_id, format, target.nrows, nproj);
    return ST_OK;
}
