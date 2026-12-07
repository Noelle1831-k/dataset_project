#include "common.h"

const char *dom_status_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "E_ARGS";
        case ST_ID: return "E_ID";
        case ST_NOT_FOUND: return "E_NOT_FOUND";
        case ST_EMPTY: return "E_EMPTY";
        case ST_RANGE: return "E_RANGE";
        case ST_DUP: return "E_DUP";
        case ST_STATE: return "E_STATE";
        case ST_SYNTAX: return "E_SYNTAX";
        case ST_CMD: return "E_CMD";
        default: return "E_OK";
    }
}

const char *dom_kind_name(int kind) {
    switch (kind) {
        case FILT_BLUR: return "BLUR";
        case FILT_SHARPEN: return "SHARPEN";
        case FILT_POSTERIZE: return "POSTERIZE";
        case FILT_GRAIN: return "GRAIN";
        case FILT_EDGE: return "EDGE";
        default: return "NONE";
    }
}

void dom_layer_init(Layer *layer, const char *id, int64_t cols, int64_t rows,
                    int64_t palette, int64_t seq) {
    memset(layer, 0, sizeof(*layer));
    strncpy(layer->id, id, ID_MAX);
    layer->id[ID_MAX] = '\0';
    layer->cols = cols;
    layer->rows = rows;
    layer->palette = palette;
    layer->strokes = 0;
    layer->intensity = 500;
    layer->filter_count = 0;
    layer->filter_total = 0;
    layer->seq = seq;
    layer->live = true;
}

bool dom_is_live(const Layer *layer) {
    return layer->live;
}

int64_t dom_density(const Layer *layer) {
    int64_t span = layer->cols + layer->rows;
    int64_t value = (layer->strokes * 10000) / span;
    return value > 10000 ? 10000 : value;
}

void dom_apply_filter(const Layer *layer, int kind, int64_t amount,
                      int64_t *intensity, int64_t *palette, int64_t *total) {
    int64_t tone = layer->intensity;
    int64_t shade = layer->palette;
    int64_t sum = layer->filter_total;
    if (kind == FILT_BLUR) {
        tone = tone - amount / 4;
        if (tone < 0) {
            tone = 0;
        }
        sum += amount / 3;
    } else if (kind == FILT_SHARPEN) {
        tone = tone + amount / 2;
        if (tone > 1000) {
            tone = 1000;
        }
        sum += amount;
    } else if (kind == FILT_POSTERIZE) {
        shade = (shade + amount / 50) % 16;
        sum += amount / 2;
    } else if (kind == FILT_GRAIN) {
        sum += (amount * 2) / 3;
    } else {
        sum += amount + amount / 4;
    }
    *intensity = tone;
    *palette = shade;
    *total = sum;
}
