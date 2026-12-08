#include "common.h"

static const char *const kBlendNames[] = {"NORMAL", "ADD", "MULTIPLY", "OVERLAY"};
static const char *const kTilingNames[] = {"CLAMP", "SEAMLESS"};
static const char *const kSortNames[] = {"ID", "CONTRAST", "SCALE", "SEED", "OCTAVES"};

const char *dom_blend_name(BlendMode mode) {
    if (mode < BLEND_NORMAL || mode >= BLEND_COUNT) {
        return kBlendNames[BLEND_NORMAL];
    }
    return kBlendNames[mode];
}

const char *dom_tiling_name(TilingMode mode) {
    if (mode < TILE_CLAMP || mode >= TILE_COUNT) {
        return kTilingNames[TILE_CLAMP];
    }
    return kTilingNames[mode];
}

const char *dom_sort_name(int kind) {
    if (kind < 0 || kind >= 5) {
        return kSortNames[0];
    }
    return kSortNames[kind];
}

int64_t dom_value_of(const Texture *tex, const char *key) {
    if (strcmp(key, "contrast") == 0) {
        return tex->contrast;
    }
    if (strcmp(key, "scale") == 0) {
        return tex->scale;
    }
    if (strcmp(key, "octaves") == 0) {
        return tex->octaves;
    }
    if (strcmp(key, "seed") == 0) {
        return tex->seed;
    }
    return 0;
}

void dom_render_key(const Texture *tex, char *buf, size_t cap) {
    snprintf(buf, cap,
             "id=%s blend=%s tiling=%s scale=%" PRId64 " octaves=%" PRId64
             " contrast=%" PRId64 " seed=%" PRId64,
             tex->id, dom_blend_name(tex->blend), dom_tiling_name(tex->tiling),
             tex->scale, tex->octaves, tex->contrast, tex->seed);
}

StatusCode dom_check(const Texture *tex) {
    size_t len = strlen(tex->id);
    if (len < 1 || len > TEX_ID_MAX) {
        return ST_BAD_ARG;
    }
    if (!lex_in_bounds("seed", tex->seed) || !lex_in_bounds("scale", tex->scale)
        || !lex_in_bounds("octaves", tex->octaves) || !lex_in_bounds("contrast", tex->contrast)) {
        return ST_BOUNDS;
    }
    if (tex->blend < BLEND_NORMAL || tex->blend >= BLEND_COUNT) {
        return ST_BAD_ARG;
    }
    if (tex->tiling < TILE_CLAMP || tex->tiling >= TILE_COUNT) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

static StatusCode dom_apply_field(Texture *tex, const FieldPair *pair) {
    const char *key = pair->key;
    if (strcmp(key, "id") == 0) {
        return ST_OK;
    }
    if (strcmp(key, "seed") == 0 || strcmp(key, "scale") == 0
        || strcmp(key, "octaves") == 0 || strcmp(key, "contrast") == 0) {
        int64_t value = 0;
        StatusCode st = lex_decode_int(key, pair->value, &value);
        if (st != ST_OK) {
            return st;
        }
        if (strcmp(key, "seed") == 0) {
            tex->seed = value;
        } else if (strcmp(key, "scale") == 0) {
            tex->scale = value;
        } else if (strcmp(key, "octaves") == 0) {
            tex->octaves = value;
        } else {
            tex->contrast = value;
        }
        return ST_OK;
    }
    if (strcmp(key, "blend") == 0) {
        return lex_decode_blend(pair->value, &tex->blend);
    }
    if (strcmp(key, "tiling") == 0) {
        return lex_decode_tiling(pair->value, &tex->tiling);
    }
    return ST_BAD_ARG;
}

StatusCode dom_build(const char *id, const FieldPair *fields, int npairs, Texture *out) {
    Texture tex;
    memset(&tex, 0, sizeof tex);
    snprintf(tex.id, sizeof tex.id, "%s", id);
    tex.seed = 0;
    tex.scale = 4;
    tex.octaves = 3;
    tex.contrast = 50;
    tex.blend = BLEND_NORMAL;
    tex.tiling = TILE_CLAMP;
    for (int i = 0; i < npairs; i += 1) {
        StatusCode st = dom_apply_field(&tex, &fields[i]);
        if (st != ST_OK) {
            return st;
        }
    }
    StatusCode st = dom_check(&tex);
    if (st == ST_OK) {
        *out = tex;
    }
    return st;
}

StatusCode dom_apply(const Texture *base, const FieldPair *fields, int npairs, Texture *out) {
    Texture tex = *base;
    for (int i = 0; i < npairs; i += 1) {
        StatusCode st = dom_apply_field(&tex, &fields[i]);
        if (st != ST_OK) {
            return st;
        }
    }
    StatusCode st = dom_check(&tex);
    if (st == ST_OK) {
        *out = tex;
    }
    return st;
}
