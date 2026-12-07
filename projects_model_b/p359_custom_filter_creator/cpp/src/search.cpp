#include "common.hpp"

namespace engine {

using namespace std;

static const vector<string> kRangeKeys = {"brightness", "contrast", "saturation", "score", "applies"};
static const vector<string> kEffectWords = {"NONE", "BLUR", "SHARPEN"};

static i64 metric_value(const Preset &preset, const string &key) {
    if (key == "score") {
        return score_of(preset);
    }
    if (key == "brightness") {
        return preset.brightness;
    }
    if (key == "contrast") {
        return preset.contrast;
    }
    if (key == "saturation") {
        return preset.saturation;
    }
    return preset.applies;
}

static bool key_allowed(const string &key) {
    for (size_t index = 0; index < kRangeKeys.size(); ++index) {
        if (kRangeKeys[index] == key) {
            return true;
        }
    }
    return false;
}

static bool unknown_field(const Fields &fields, const vector<string> &allowed) {
    for (Fields::const_iterator it = fields.begin(); it != fields.end(); ++it) {
        bool known = false;
        for (size_t index = 0; index < allowed.size(); ++index) {
            if (allowed[index] == it->first) {
                known = true;
                break;
            }
        }
        if (!known) {
            return true;
        }
    }
    return false;
}

Outcome select(Registry &registry, const Fields &fields) {
    Outcome result;
    if (fields.find("key") == fields.end() || fields.find("min") == fields.end() ||
        fields.find("max") == fields.end()) {
        result.err = "MISSING_ARG";
        return result;
    }
    const string &key = fields.at("key");
    if (!key_allowed(key)) {
        result.err = "BAD_KEY";
        return result;
    }
    i64 low = 0;
    i64 high = 0;
    if (!decode_int(fields.at("min"), low)) {
        result.err = "BAD_INT";
        return result;
    }
    if (!decode_int(fields.at("max"), high)) {
        result.err = "BAD_INT";
        return result;
    }
    if (low > high) {
        result.err = "RANGE";
        return result;
    }
    string effect = "NONE";
    bool has_effect = fields.find("effect") != fields.end();
    if (has_effect) {
        string decoded;
        string err = decode_word(fields.at("effect"), kEffectWords, decoded);
        if (!err.empty()) {
            result.err = err;
            return result;
        }
        effect = decoded;
    }
    vector<string> allowed = {"key", "min", "max"};
    if (has_effect) {
        allowed.push_back("effect");
    }
    if (unknown_field(fields, allowed)) {
        result.err = "BAD_KEY";
        return result;
    }
    vector<Preset> matches;
    vector<Preset> all = registry.sorted_presets();
    for (size_t index = 0; index < all.size(); ++index) {
        const Preset &preset = all[index];
        i64 value = metric_value(preset, key);
        if (value < low || value > high) {
            continue;
        }
        if (has_effect && preset.effect != effect) {
            continue;
        }
        matches.push_back(preset);
    }
    ostringstream head;
    head << "FILTER count=" << matches.size();
    result.lines.push_back(head.str());
    for (size_t index = 0; index < matches.size(); ++index) {
        result.lines.push_back(format_match(matches[index]));
    }
    return result;
}

Outcome rank_top(Registry &registry, const Fields &fields) {
    Outcome result;
    if (fields.find("n") == fields.end()) {
        result.err = "MISSING_ARG";
        return result;
    }
    i64 limit = 0;
    string err = decode_bounded(fields.at("n"), 1, 100000, limit);
    if (!err.empty()) {
        result.err = err;
        return result;
    }
    vector<string> allowed = {"n"};
    if (unknown_field(fields, allowed)) {
        result.err = "BAD_KEY";
        return result;
    }
    if (registry.empty()) {
        result.err = "EMPTY";
        return result;
    }
    vector<Preset> ordered = registry.sorted_presets();
    sort(ordered.begin(), ordered.end(), [](const Preset &left, const Preset &right) {
        i64 left_score = score_of(left);
        i64 right_score = score_of(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.id < right.id;
    });
    size_t take = static_cast<size_t>(limit) < ordered.size() ? static_cast<size_t>(limit) : ordered.size();
    vector<Preset> picked(ordered.begin(), ordered.begin() + static_cast<long>(take));
    ostringstream head;
    head << "RANK count=" << picked.size();
    result.lines.push_back(head.str());
    for (size_t index = 0; index < picked.size(); ++index) {
        ostringstream line;
        line << "RANK " << index + 1 << " id=" << picked[index].id << " score=" << score_of(picked[index]);
        result.lines.push_back(line.str());
    }
    return result;
}

}  // namespace engine
