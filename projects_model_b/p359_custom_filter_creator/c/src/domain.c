#include "common.h"

static const char *const kEffects[3] = {"NONE", "BLUR", "SHARPEN"};
static const char *const kParams[3] = {"brightness", "contrast", "saturation"};

int64_t dom_idiv(int64_t value, int64_t divisor)
{
    if (value >= 0) {
        return value / divisor;
    }
    return -((-value) / divisor);
}

int64_t dom_clamp(int64_t value, int64_t low, int64_t high)
{
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int dom_effect_index(const char *effect)
{
    for (int index = 0; index < 3; index++) {
        if (strcmp(kEffects[index], effect) == 0) {
            return index;
        }
    }
    return -1;
}

bool dom_valid_param(const char *key)
{
    for (int index = 0; index < 3; index++) {
        if (strcmp(kParams[index], key) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_valid_effect(const char *effect)
{
    return dom_effect_index(effect) >= 0;
}

bool dom_valid_id(const char *token)
{
    size_t len = strlen(token);
    if (len == 0 || len > MAX_ID_LEN) {
        return false;
    }
    for (size_t index = 0; index < len; index++) {
        char ch = token[index];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            continue;
        }
        if ((ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

void dom_build(Preset *preset, const char *id, const char *name)
{
    memset(preset, 0, sizeof(Preset));
    snprintf(preset->id, sizeof(preset->id), "%s", id);
    snprintf(preset->name, sizeof(preset->name), "%s", name);
    snprintf(preset->effect, sizeof(preset->effect), "NONE");
}

int64_t dom_score_of(const Preset *preset)
{
    int64_t total = 5000;
    total += preset->brightness * 20;
    total += preset->contrast * 15;
    total += preset->saturation * 12;
    int effect = dom_effect_index(preset->effect);
    if (effect == 1) {
        total -= 400;
    } else if (effect == 2) {
        total += 600;
    }
    return dom_clamp(total, 0, 10000);
}

int64_t dom_transform_pixel(const Preset *preset, int64_t px)
{
    int64_t stage = dom_idiv(px * (100 + preset->brightness), 100);
    stage = dom_clamp(stage, 0, 255);
    stage = 128 + dom_idiv((stage - 128) * (100 + preset->contrast), 100);
    stage = dom_clamp(stage, 0, 255);
    stage = 128 + dom_idiv((stage - 128) * (100 + preset->saturation), 100);
    stage = dom_clamp(stage, 0, 255);
    int effect = dom_effect_index(preset->effect);
    int64_t gain = 100;
    if (effect == 1) {
        gain = 85;
    } else if (effect == 2) {
        gain = 120;
    }
    stage = 128 + dom_idiv((stage - 128) * gain, 100);
    return dom_clamp(stage, 0, 255);
}
