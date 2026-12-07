#include "common.h"

const char *const DOM_STYLES[3] = {"classic", "modern", "artistic"};
const char *const DOM_EFFECTS[3] = {"none", "shadow", "vignette"};

static i64 style_bonus(StyleId style) {
    if (style == STYLE_MODERN) {
        return 200;
    }
    if (style == STYLE_ARTISTIC) {
        return 300;
    }
    return 100;
}

static i64 effect_bonus(EffectId effect) {
    if (effect == EFFECT_SHADOW) {
        return 50;
    }
    if (effect == EFFECT_VIGNETTE) {
        return 75;
    }
    return 0;
}

i64 dom_score(const Frame *frame) {
    return (i64)frame->width * 2 + (i64)frame->border * 3 +
           style_bonus(frame->style) + effect_bonus(frame->effect);
}

bool dom_parse_frame(const char *id, int style_index, i64 width, i64 border,
                     int effect_index, Frame *out, CliError *err) {
    if (style_index < 0 || style_index > 2 || effect_index < 0 || effect_index > 2 ||
        width < 1 || width > 2000 || border < 0 || border > 500) {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    out->style = (StyleId)style_index;
    out->width = (int)width;
    out->border = (int)border;
    out->effect = (EffectId)effect_index;
    return true;
}

bool dom_with_field(const Frame *source, const char *key, const char *value,
                    Frame *out, CliError *err) {
    *out = *source;
    if (strcmp(key, "style") == 0) {
        int index = 0;
        if (!lex_lower_choice(value, DOM_STYLES, 3, &index, err)) {
            return false;
        }
        out->style = (StyleId)index;
    } else if (strcmp(key, "effect") == 0) {
        int index = 0;
        if (!lex_lower_choice(value, DOM_EFFECTS, 3, &index, err)) {
            return false;
        }
        out->effect = (EffectId)index;
    } else if (strcmp(key, "width") == 0) {
        i64 parsed = 0;
        if (!lex_parse_int(value, 1, 2000, &parsed, err)) {
            return false;
        }
        out->width = (int)parsed;
    } else if (strcmp(key, "border") == 0) {
        i64 parsed = 0;
        if (!lex_parse_int(value, 0, 500, &parsed, err)) {
            return false;
        }
        out->border = (int)parsed;
    } else {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    return true;
}

void dom_row(const Frame *frame, char *out, size_t cap) {
    snprintf(out, cap, "%s style=%s width=%d border=%d effect=%s score=%" PRId64,
             frame->id, DOM_STYLES[(int)frame->style], frame->width, frame->border,
             DOM_EFFECTS[(int)frame->effect], dom_score(frame));
}
