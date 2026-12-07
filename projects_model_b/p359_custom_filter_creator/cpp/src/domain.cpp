#include "common.hpp"

namespace engine {

static const std::vector<std::string> kEffectNames = {"NONE", "BLUR", "SHARPEN"};

i64 idiv(i64 value, i64 divisor) {
    if (value >= 0) {
        return value / divisor;
    }
    return -((-value) / divisor);
}

i64 clamp64(i64 value, i64 low, i64 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

bool valid_param(const std::string &key) {
    return key == "brightness" || key == "contrast" || key == "saturation";
}

bool valid_effect(const std::string &effect) {
    for (size_t index = 0; index < kEffectNames.size(); ++index) {
        if (kEffectNames[index] == effect) {
            return true;
        }
    }
    return false;
}

i64 effect_adjustment(const std::string &effect) {
    if (effect == "BLUR") {
        return -400;
    }
    if (effect == "SHARPEN") {
        return 600;
    }
    return 0;
}

i64 effect_gain(const std::string &effect) {
    if (effect == "BLUR") {
        return 85;
    }
    if (effect == "SHARPEN") {
        return 120;
    }
    return 100;
}

i64 score_of(const Preset &preset) {
    i64 total = kScoreBase;
    total += preset.brightness * 20;
    total += preset.contrast * 15;
    total += preset.saturation * 12;
    total += effect_adjustment(preset.effect);
    return clamp64(total, kScoreMin, kScoreMax);
}

Preset build_preset(const std::string &id, const std::string &name) {
    Preset preset;
    preset.id = id;
    preset.name = name;
    preset.effect = "NONE";
    return preset;
}

i64 transform_pixel(const Preset &preset, i64 px) {
    i64 stage = idiv(px * (100 + preset.brightness), 100);
    stage = clamp64(stage, kChannelMin, kChannelMax);
    stage = 128 + idiv((stage - 128) * (100 + preset.contrast), 100);
    stage = clamp64(stage, kChannelMin, kChannelMax);
    stage = 128 + idiv((stage - 128) * (100 + preset.saturation), 100);
    stage = clamp64(stage, kChannelMin, kChannelMax);
    stage = 128 + idiv((stage - 128) * effect_gain(preset.effect), 100);
    return clamp64(stage, kChannelMin, kChannelMax);
}

bool valid_id(const std::string &token) {
    if (token.empty() || token.size() > 24) {
        return false;
    }
    for (size_t index = 0; index < token.size(); ++index) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

}  // namespace engine
