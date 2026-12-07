#include "common.hpp"

namespace engine {

using namespace std;

static string field_or(const Fields &fields, const string &key, const string &fallback) {
    Fields::const_iterator it = fields.find(key);
    if (it == fields.end()) {
        return fallback;
    }
    return it->second;
}

static bool field_present(const Fields &fields, const string &key) {
    return fields.find(key) != fields.end();
}

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

i64 OperationEngine::applied_total() const {
    return applied_total_;
}

Outcome OperationEngine::create(const Fields &fields) {
    Outcome result;
    if (!field_present(fields, "id")) {
        result.err = "MISSING_ARG";
        return result;
    }
    string preset_id = field_or(fields, "id", "");
    if (!valid_id(preset_id)) {
        result.err = "BAD_VALUE";
        return result;
    }
    if (registry_.has(preset_id)) {
        result.err = "EXISTS";
        return result;
    }
    string name = field_or(fields, "name", "unnamed");
    if (name.empty()) {
        result.err = "BAD_VALUE";
        return result;
    }
    for (Fields::const_iterator it = fields.begin(); it != fields.end(); ++it) {
        if (it->first != "id" && it->first != "name") {
            result.err = "BAD_KEY";
            return result;
        }
    }
    Preset preset = build_preset(preset_id, name);
    journal_.capture(registry_);
    registry_.add(preset);
    result.lines.push_back("OK CREATE id=" + preset_id);
    return result;
}

Outcome OperationEngine::set_param(const Fields &fields) {
    Outcome result;
    if (!field_present(fields, "id") || !field_present(fields, "key") || !field_present(fields, "value")) {
        result.err = "MISSING_ARG";
        return result;
    }
    string preset_id = field_or(fields, "id", "");
    string key = field_or(fields, "key", "");
    string raw = field_or(fields, "value", "");
    Preset *preset = registry_.find_mutable(preset_id);
    if (preset == nullptr) {
        result.err = "NOT_FOUND";
        return result;
    }
    if (valid_param(key)) {
        i64 value = 0;
        string err = decode_bounded(raw, kParamMin, kParamMax, value);
        if (!err.empty()) {
            result.err = err;
            return result;
        }
        journal_.capture(registry_);
        if (key == "brightness") {
            preset->brightness = value;
        } else if (key == "contrast") {
            preset->contrast = value;
        } else {
            preset->saturation = value;
        }
        ostringstream line;
        line << "OK SET id=" << preset_id << " key=" << key << " value=" << value;
        result.lines.push_back(line.str());
        return result;
    }
    if (key == "effect") {
        string effect;
        string err = decode_word(raw, {"NONE", "BLUR", "SHARPEN"}, effect);
        if (!err.empty()) {
            result.err = err;
            return result;
        }
        if (effect == preset->effect) {
            result.lines.push_back("OK SET id=" + preset_id + " key=effect value=" + effect);
            return result;
        }
        string old_effect = preset->effect;
        journal_.capture(registry_);
        preset->effect = effect;
        registry_.retag(*preset, old_effect);
        result.lines.push_back("OK SET id=" + preset_id + " key=effect value=" + effect);
        return result;
    }
    result.err = "BAD_KEY";
    return result;
}

Outcome OperationEngine::apply_pixel(const Fields &fields) {
    Outcome result;
    if (!field_present(fields, "id") || !field_present(fields, "px")) {
        result.err = "MISSING_ARG";
        return result;
    }
    string preset_id = field_or(fields, "id", "");
    string raw = field_or(fields, "px", "");
    Preset *preset = registry_.find_mutable(preset_id);
    if (preset == nullptr) {
        result.err = "NOT_FOUND";
        return result;
    }
    i64 px = 0;
    string err = decode_bounded(raw, kChannelMin, kChannelMax, px);
    if (!err.empty()) {
        result.err = err;
        return result;
    }
    journal_.capture(registry_);
    preset->applies += 1;
    applied_total_ += 1;
    ostringstream line;
    line << "APPLY id=" << preset_id << " out=" << transform_pixel(*preset, px)
         << " score=" << score_of(*preset);
    result.lines.push_back(line.str());
    return result;
}

Outcome OperationEngine::remove(const Fields &fields) {
    Outcome result;
    if (!field_present(fields, "id")) {
        result.err = "MISSING_ARG";
        return result;
    }
    string preset_id = field_or(fields, "id", "");
    if (!registry_.has(preset_id)) {
        result.err = "NOT_FOUND";
        return result;
    }
    journal_.capture(registry_);
    registry_.remove(preset_id);
    result.lines.push_back("OK REMOVE id=" + preset_id);
    return result;
}

Outcome OperationEngine::inspect(const Fields &fields) {
    Outcome result;
    if (!field_present(fields, "id")) {
        result.err = "MISSING_ARG";
        return result;
    }
    string preset_id = field_or(fields, "id", "");
    const Preset *preset = registry_.get(preset_id);
    if (preset == nullptr) {
        result.err = "NOT_FOUND";
        return result;
    }
    ostringstream line;
    line << "INSPECT id=" << preset->id << " name=" << preset->name
         << " brightness=" << preset->brightness << " contrast=" << preset->contrast
         << " saturation=" << preset->saturation << " effect=" << preset->effect
         << " score=" << score_of(*preset) << " applies=" << preset->applies;
    result.lines.push_back(line.str());
    return result;
}

Outcome OperationEngine::rollback(const Fields &fields) {
    Outcome result;
    if (!field_present(fields, "steps")) {
        result.err = "MISSING_ARG";
        return result;
    }
    i64 steps = 0;
    string err = decode_bounded(field_or(fields, "steps", ""), 0, 100000, steps);
    if (!err.empty()) {
        result.err = err;
        return result;
    }
    i64 undone = journal_.rollback(steps, registry_);
    ostringstream line;
    line << "OK ROLLBACK steps=" << undone;
    result.lines.push_back(line.str());
    return result;
}

}  // namespace engine
