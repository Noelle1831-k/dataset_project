#include "common.hpp"

namespace engine {

using namespace std;

OperationEngine::OperationEngine() : journal_(registry_) {}

vector<string> OperationEngine::define(const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return {"ERR ARG"};
    }
    const string &filter_id = tokens[1];
    if (!valid_id(filter_id)) {
        return {"ERR ARG"};
    }
    const string &category = tokens[2];
    if (!valid_category(category)) {
        return {"ERR CATEGORY"};
    }
    Decoded strength = decode_range(tokens[3], 0, 10000);
    if (!strength.ok) {
        return {"ERR RANGE"};
    }
    array<Decoded, 3> shifts{decode_range(tokens[4], -255, 255),
                             decode_range(tokens[5], -255, 255),
                             decode_range(tokens[6], -255, 255)};
    for (const Decoded &shift : shifts) {
        if (!shift.ok) {
            return {"ERR RANGE"};
        }
    }
    bool updated = registry_.get_filter(filter_id) != nullptr;
    if (!journal_.record_filter(filter_id)) {
        return {"ERR HISTORY"};
    }
    Filter preset{filter_id, category, strength.value,
                  shifts[0].value, shifts[1].value, shifts[2].value};
    registry_.put_filter(preset);
    string delta = to_string(shifts[0].value) + "," + to_string(shifts[1].value)
        + "," + to_string(shifts[2].value);
    return {"OK DEFINE " + filter_id + " category=" + category + " strength="
            + to_string(strength.value) + " delta=" + delta + " updated="
            + (updated ? "1" : "0")};
}

vector<string> OperationEngine::load(const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return {"ERR ARG"};
    }
    const string &image_id = tokens[1];
    if (!valid_id(image_id)) {
        return {"ERR ARG"};
    }
    array<Decoded, 5> values{decode_range(tokens[2], 1, 4096),
                             decode_range(tokens[3], 1, 4096),
                             decode_range(tokens[4], 0, 255),
                             decode_range(tokens[5], 0, 255),
                             decode_range(tokens[6], 0, 255)};
    for (const Decoded &value : values) {
        if (!value.ok) {
            return {"ERR RANGE"};
        }
    }
    if (registry_.get_image(image_id) != nullptr) {
        return {"ERR EXISTS"};
    }
    if (!journal_.record_image(image_id)) {
        return {"ERR HISTORY"};
    }
    Image image{image_id, values[0].value, values[1].value, values[2].value,
                values[3].value, values[4].value, 0, {}};
    registry_.put_image(image);
    return {"OK LOAD " + image_id + " size=" + to_string(values[0].value) + "x"
            + to_string(values[1].value) + " base=" + to_string(values[2].value)
            + "," + to_string(values[3].value) + "," + to_string(values[4].value)};
}

vector<string> OperationEngine::apply(const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return {"ERR ARG"};
    }
    const string &image_id = tokens[1];
    const string &filter_id = tokens[2];
    if (!valid_id(image_id) || !valid_id(filter_id)) {
        return {"ERR ARG"};
    }
    Image *image = registry_.get_image(image_id);
    if (image == nullptr) {
        return {"ERR NOTFOUND"};
    }
    if (registry_.get_filter(filter_id) == nullptr) {
        return {"ERR NOTFOUND"};
    }
    Decoded mix = decode_range(tokens[3], 1, 10000);
    if (!mix.ok) {
        return {"ERR RANGE"};
    }
    if (static_cast<int>(image->layers.size()) >= MAX_LAYERS) {
        return {"ERR FULL"};
    }
    if (!journal_.record_image(image_id)) {
        return {"ERR HISTORY"};
    }
    image->layers.push_back(Layer{filter_id, mix.value});
    image->revision += 1;
    return {"OK APPLY " + image_id + " slot=" + to_string(image->layers.size())
            + " filter=" + filter_id + " mix=" + to_string(mix.value)};
}

vector<string> OperationEngine::adjust(const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return {"ERR ARG"};
    }
    const string &image_id = tokens[1];
    if (!valid_id(image_id)) {
        return {"ERR ARG"};
    }
    Image *image = registry_.get_image(image_id);
    if (image == nullptr) {
        return {"ERR NOTFOUND"};
    }
    Decoded slot = decode_range(tokens[2], 1, MAX_LAYERS);
    if (!slot.ok || slot.value > static_cast<i64>(image->layers.size())) {
        return {"ERR SLOT"};
    }
    Decoded mix = decode_range(tokens[3], 0, 10000);
    if (!mix.ok) {
        return {"ERR RANGE"};
    }
    if (!journal_.record_image(image_id)) {
        return {"ERR HISTORY"};
    }
    size_t index = static_cast<size_t>(slot.value - 1);
    if (mix.value == 0) {
        image->layers.erase(image->layers.begin() + static_cast<long>(index));
        image->revision += 1;
        return {"OK ADJUST " + image_id + " slot=" + to_string(slot.value) + " removed=1"};
    }
    image->layers[index].mix_bp = mix.value;
    image->revision += 1;
    return {"OK ADJUST " + image_id + " slot=" + to_string(slot.value)
            + " mix=" + to_string(mix.value)};
}

vector<string> OperationEngine::inspect(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    const string &image_id = tokens[1];
    if (!valid_id(image_id)) {
        return {"ERR ARG"};
    }
    Image *image = registry_.get_image(image_id);
    if (image == nullptr) {
        return {"ERR NOTFOUND"};
    }
    array<i64, 3> color = compose_color(*image, registry_.filters_map());
    vector<i64> mixes;
    for (const Layer &layer : image->layers) {
        mixes.push_back(layer.mix_bp);
    }
    vector<string> lines;
    lines.push_back("IMAGE " + image_id + " size=" + to_string(image->width) + "x"
        + to_string(image->height) + " base=" + to_string(image->r) + ","
        + to_string(image->g) + "," + to_string(image->b) + " layers="
        + to_string(image->layers.size()) + " revision=" + to_string(image->revision));
    lines.push_back("RESULT rgb=" + to_string(color[0]) + "," + to_string(color[1])
        + "," + to_string(color[2]) + " luma=" + to_string(luma_of(color[0], color[1], color[2])));
    lines.push_back(render_mix_line(mixes));
    for (size_t index = 0; index < image->layers.size(); ++index) {
        const Layer &layer = image->layers[index];
        const Filter *preset = registry_.get_filter(layer.filter_id);
        if (preset == nullptr) {
            continue;
        }
        array<i64, 3> effect = layer_effect(*preset, layer.mix_bp);
        lines.push_back("LAYER slot=" + to_string(index + 1) + " filter=" + layer.filter_id
            + " mix=" + to_string(layer.mix_bp) + " effect=" + to_string(effect[0]) + ","
            + to_string(effect[1]) + "," + to_string(effect[2]));
    }
    return lines;
}

vector<string> OperationEngine::search(const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return {"ERR ARG"};
    }
    const string &category = tokens[1];
    if (category != "ALL" && !valid_category(category)) {
        return {"ERR CATEGORY"};
    }
    Decoded minimum = decode_range(tokens[2], 0, 10000);
    if (!minimum.ok) {
        return {"ERR RANGE"};
    }
    return search_presets(registry_, category, minimum.value);
}

vector<string> OperationEngine::rollback(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG"};
    }
    Decoded steps = decode_range(tokens[1], 1, 1000000);
    if (!steps.ok) {
        return {"ERR RANGE"};
    }
    i64 undone = journal_.rollback(steps.value);
    return {"ROLLBACK undone=" + to_string(undone) + " remaining=" + to_string(journal_.size())};
}

}  // namespace engine
