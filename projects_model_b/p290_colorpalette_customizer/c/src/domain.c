#include "common.h"

StatusCode dom_validate_id(const char *text) {
    const size_t length = strlen(text);
    if (length < 1 || length > MAX_ID) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        const int code = (int)text[index];
        const bool digit = code >= '0' && code <= '9';
        const bool upper = code >= 'A' && code <= 'Z';
        const bool lower = code >= 'a' && code <= 'z';
        if (!digit && !upper && !lower && code != '_' && code != '-') {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

int dom_clamp(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

StatusCode dom_make_color(const char *ident, int hue, int sat, int light,
                          int contrast, Color *out) {
    StatusCode status = dom_validate_id(ident);
    if (status != ST_OK) {
        return status;
    }
    if (hue < 0 || hue > 359) {
        return ST_RANGE;
    }
    const int channels[3] = {sat, light, contrast};
    for (int index = 0; index < 3; ++index) {
        if (channels[index] < 0 || channels[index] > 100) {
            return ST_RANGE;
        }
    }
    snprintf(out->id, sizeof(out->id), "%s", ident);
    out->hue = hue;
    out->sat = sat;
    out->light = light;
    out->contrast = contrast;
    return ST_OK;
}

void dom_adjust_color(const Color *color, int hue_delta, int sat_delta,
                      int light_delta, int contrast_delta, Color *out) {
    snprintf(out->id, sizeof(out->id), "%s", color->id);
    out->hue = ((color->hue + hue_delta) % 360 + 360) % 360;
    out->sat = dom_clamp(color->sat + sat_delta, 0, 100);
    out->light = dom_clamp(color->light + light_delta, 0, 100);
    out->contrast = dom_clamp(color->contrast + contrast_delta, 0, 100);
}

int dom_vibrancy(const Color *color) {
    return 2 * color->sat + color->contrast + (100 - abs(color->light - 50));
}

bool dom_metric_ok(const char *metric) {
    return strcmp(metric, "vibrancy") == 0 || strcmp(metric, "sat") == 0 ||
           strcmp(metric, "light") == 0 || strcmp(metric, "hue") == 0 ||
           strcmp(metric, "contrast") == 0;
}

int dom_metric_value(const Color *color, const char *metric) {
    if (strcmp(metric, "vibrancy") == 0) {
        return dom_vibrancy(color);
    }
    if (strcmp(metric, "sat") == 0) {
        return color->sat;
    }
    if (strcmp(metric, "light") == 0) {
        return color->light;
    }
    if (strcmp(metric, "hue") == 0) {
        return color->hue;
    }
    return color->contrast;
}

const char *status_text(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_SYNTAX: return "SYNTAX";
        case ST_RANGE: return "RANGE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_JOURNAL_DEPTH: return "JOURNAL_DEPTH";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        case ST_EMPTY: return "EMPTY";
    }
    return "BAD_ARG";
}
