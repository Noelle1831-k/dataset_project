#include "common.h"

const char *const PP_BRUSHES[PP_BRUSH_COUNT] = {
    "AIRBRUSH", "CHALK", "INK", "MARKER", "PENCIL"
};

const char *const PP_BLENDS[PP_BLEND_COUNT] = {
    "MULTIPLY", "NORMAL", "OVERLAY", "SCREEN"
};

const char *const PP_SORTS[PP_SORT_COUNT] = {
    "id_asc", "opacity_desc", "recent", "size_asc"
};

bool dom_valid_identifier(const char *text)
{
    return lex_is_identifier(text);
}

const char *dom_build_stroke(Stroke *out, const char *id, const char *brush,
                             int size, int opacity, const char *blend)
{
    int brush_index;
    int blend_index;

    if (out == NULL || !dom_valid_identifier(id)) {
        return PP_ERR_VALUE;
    }
    brush_index = lex_decode_choice(brush, PP_BRUSHES, PP_BRUSH_COUNT);
    blend_index = lex_decode_choice(blend, PP_BLENDS, PP_BLEND_COUNT);
    if (brush_index < 0 || blend_index < 0) {
        return PP_ERR_VALUE;
    }
    if (size < 1 || size > PP_MAX_SIZE) {
        return PP_ERR_VALUE;
    }
    if (opacity < 0 || opacity > PP_MAX_OPACITY) {
        return PP_ERR_VALUE;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    snprintf(out->brush, sizeof(out->brush), "%s", PP_BRUSHES[brush_index]);
    snprintf(out->blend, sizeof(out->blend), "%s", PP_BLENDS[blend_index]);
    out->size = size;
    out->opacity = opacity;
    out->sequence = 0;
    return NULL;
}

void dom_clone_stroke(const Stroke *source, Stroke *target)
{
    if (source == NULL || target == NULL) {
        return;
    }
    memcpy(target, source, sizeof(Stroke));
}

bool dom_is_low(int opacity)
{
    return opacity < PP_LOW_OPACITY;
}

bool dom_is_high(int opacity)
{
    return opacity >= PP_HIGH_OPACITY;
}

bool dom_is_oversize(int size)
{
    return size > PP_OVERSIZE_LIMIT;
}
