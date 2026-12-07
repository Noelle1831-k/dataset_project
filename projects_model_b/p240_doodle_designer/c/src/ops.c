#include "common.h"

int ops_create(Registry *registry, Journal *journal, const char *id, int64_t width,
               int64_t height, char *out, size_t out_size) {
    Layer layer;
    if (reg_has(registry, id)) return ST_DUPLICATE;
    if (reg_count(registry) >= DOM_MAX_LAYERS || reg_next_z(registry) > DOM_MAX_Z) return ST_BAD_ARG;
    layer = dom_make_layer(id, width, height, reg_next_z(registry));
    if (!reg_add(registry, &layer)) return ST_BAD_ARG;
    jrn_record(journal, JRN_CREATE, id, NULL);
    snprintf(out, out_size, "OK CREATE id=%s z=%" PRId64, id, layer.z);
    return ST_OK;
}

int ops_stroke(Registry *registry, Journal *journal, const char *id, int64_t x, int64_t y,
               int64_t size, int64_t opacity, char *out, size_t out_size) {
    Layer *layer = reg_get(registry, id);
    Layer before;
    int64_t area = 0;
    if (layer == NULL) return ST_NOT_FOUND;
    if (x >= layer->width || y >= layer->height || size > DOM_MAX_BRUSH) return ST_BAD_ARG;
    before = dom_clone_layer(layer);
    area = dom_clip_area(x, y, layer->width, layer->height, size);
    layer->coverage += dom_ink_from_area(area, opacity);
    layer->strokes += 1;
    jrn_record(journal, JRN_STROKE, id, &before);
    snprintf(out, out_size, "OK STROKE id=%s coverage=%" PRId64, id, layer->coverage);
    return ST_OK;
}

int ops_erase(Registry *registry, Journal *journal, const char *id, int64_t x, int64_t y,
              int64_t size, char *out, size_t out_size) {
    Layer *layer = reg_get(registry, id);
    Layer before;
    int64_t area = 0;
    if (layer == NULL) return ST_NOT_FOUND;
    if (x >= layer->width || y >= layer->height || size > DOM_MAX_BRUSH) return ST_BAD_ARG;
    before = dom_clone_layer(layer);
    area = dom_clip_area(x, y, layer->width, layer->height, size);
    layer->coverage = layer->coverage > area ? layer->coverage - area : 0;
    layer->erases += 1;
    jrn_record(journal, JRN_ERASE, id, &before);
    snprintf(out, out_size, "OK ERASE id=%s coverage=%" PRId64, id, layer->coverage);
    return ST_OK;
}

int ops_reorder(Registry *registry, Journal *journal, const char *id, int64_t z,
                char *out, size_t out_size) {
    Layer *layer = reg_get(registry, id);
    Layer before;
    if (layer == NULL) return ST_NOT_FOUND;
    before = dom_clone_layer(layer);
    layer->z = z;
    jrn_record(journal, JRN_REORDER, id, &before);
    snprintf(out, out_size, "OK REORDER id=%s z=%" PRId64, id, z);
    return ST_OK;
}
