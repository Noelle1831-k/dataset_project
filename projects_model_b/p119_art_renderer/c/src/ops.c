#include "common.h"

StatusCode ops_create(Registry *registry, Journal *journal, char **tokens, int ntok) {
    char key[ID_MAX + 1];
    int64_t cols = 0;
    int64_t rows = 0;
    int64_t palette = 0;
    if (ntok != 5) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(tokens[1], key)) {
        return ST_ID;
    }
    if (!lex_parse_i64(tokens[2], 1, 4096, &cols) ||
        !lex_parse_i64(tokens[3], 1, 4096, &rows) ||
        !lex_parse_i64(tokens[4], 0, 15, &palette)) {
        return ST_RANGE;
    }
    if (reg_find(registry, key) != NULL) {
        return ST_DUP;
    }
    registry->seq += 1;
    Layer layer;
    dom_layer_init(&layer, key, cols, rows, palette, registry->seq);
    reg_add(registry, &layer);
    jrn_record(journal, UNDO_CREATE, key, NULL);
    printf("OK CREATE id=%s seq=%lld\n", key, (long long)registry->seq);
    return ST_OK;
}

StatusCode ops_stroke(Registry *registry, Journal *journal, char **tokens, int ntok) {
    char key[ID_MAX + 1];
    int64_t count = 0;
    int64_t energy = 0;
    if (ntok != 4) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(tokens[1], key)) {
        return ST_ID;
    }
    if (!lex_parse_i64(tokens[2], 1, 100000, &count) ||
        !lex_parse_i64(tokens[3], 0, 1000, &energy)) {
        return ST_RANGE;
    }
    Layer *layer = reg_find(registry, key);
    if (layer == NULL) {
        return ST_NOT_FOUND;
    }
    if (!dom_is_live(layer)) {
        return ST_STATE;
    }
    jrn_record(journal, UNDO_STROKE, key, layer);
    layer->strokes += count;
    int64_t gain = (count * energy) / 1000;
    layer->intensity += gain;
    if (layer->intensity > 1000) {
        layer->intensity = 1000;
    }
    met_print_stroke(key, layer->strokes, layer->intensity);
    return ST_OK;
}

StatusCode ops_filter(Registry *registry, Journal *journal, char **tokens, int ntok) {
    char key[ID_MAX + 1];
    int64_t amount = 0;
    if (ntok != 4) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(tokens[1], key)) {
        return ST_ID;
    }
    int kind = lex_parse_kind(tokens[2]);
    if (kind == FILT_NONE) {
        return ST_SYNTAX;
    }
    if (!lex_parse_i64(tokens[3], 0, 1000, &amount)) {
        return ST_RANGE;
    }
    Layer *layer = reg_find(registry, key);
    if (layer == NULL) {
        return ST_NOT_FOUND;
    }
    if (!dom_is_live(layer)) {
        return ST_STATE;
    }
    jrn_record(journal, UNDO_FILTER, key, layer);
    int64_t intensity = 0;
    int64_t palette = 0;
    int64_t total = 0;
    dom_apply_filter(layer, kind, amount, &intensity, &palette, &total);
    layer->intensity = intensity;
    layer->palette = palette;
    layer->filter_total = total;
    layer->filter_count += 1;
    printf("OK FILTER id=%s kind=%s intensity=%lld filters=%lld score=%lld\n", key,
           dom_kind_name(kind), (long long)layer->intensity, (long long)layer->filter_count,
           (long long)met_score(layer));
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, char **tokens, int ntok) {
    char key[ID_MAX + 1];
    if (ntok != 2) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(tokens[1], key)) {
        return ST_ID;
    }
    Layer *layer = reg_find(registry, key);
    if (layer == NULL) {
        return ST_NOT_FOUND;
    }
    if (!dom_is_live(layer)) {
        return ST_STATE;
    }
    jrn_record(journal, UNDO_REMOVE, key, NULL);
    layer->live = false;
    printf("OK REMOVE id=%s archived=%d\n", key, reg_live_count(registry));
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, char **tokens, int ntok) {
    int64_t steps = 0;
    int64_t undone = 0;
    if (ntok != 2) {
        return ST_BAD_ARG;
    }
    if (!lex_parse_i64(tokens[1], 1, 100000, &steps)) {
        return ST_RANGE;
    }
    if (jrn_depth(journal) == 0) {
        return ST_EMPTY;
    }
    StatusCode status = jrn_rollback(registry, journal, steps, &undone);
    if (status != ST_OK) {
        return status;
    }
    printf("OK ROLLBACK undone=%lld live=%d\n", (long long)undone, reg_live_count(registry));
    return ST_OK;
}
