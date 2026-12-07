#include "common.hpp"

using namespace std;
using namespace engine;

string OperationEngine::create(const string &layer_id, i64 width, i64 height) {
    if (registry_.has(layer_id)) throw EngineError("DUPLICATE");
    if (registry_.count() >= MAX_LAYERS || registry_.next_z() > MAX_Z) throw EngineError("ARG");
    Layer layer = make_layer(layer_id, width, height, registry_.next_z());
    registry_.add(layer);
    journal_.record("CREATE", layer_id, nullptr);
    return "OK CREATE id=" + layer_id + " z=" + to_string(layer.z);
}

string OperationEngine::stroke(const string &layer_id, i64 x, i64 y, i64 size, i64 opacity) {
    Layer *layer = registry_.get(layer_id);
    if (layer == nullptr) throw EngineError("NOT_FOUND");
    if (x >= layer->width || y >= layer->height || size > MAX_BRUSH) throw EngineError("ARG");
    const Layer before = clone_layer(*layer);
    const i64 area = clip_area(x, y, layer->width, layer->height, size);
    layer->coverage += ink_from_area(area, opacity);
    layer->strokes += 1;
    journal_.record("STROKE", layer_id, &before);
    return "OK STROKE id=" + layer_id + " coverage=" + to_string(layer->coverage);
}

string OperationEngine::erase(const string &layer_id, i64 x, i64 y, i64 size) {
    Layer *layer = registry_.get(layer_id);
    if (layer == nullptr) throw EngineError("NOT_FOUND");
    if (x >= layer->width || y >= layer->height || size > MAX_BRUSH) throw EngineError("ARG");
    const Layer before = clone_layer(*layer);
    const i64 area = clip_area(x, y, layer->width, layer->height, size);
    layer->coverage = max<i64>(0, layer->coverage - area);
    layer->erases += 1;
    journal_.record("ERASE", layer_id, &before);
    return "OK ERASE id=" + layer_id + " coverage=" + to_string(layer->coverage);
}

string OperationEngine::reorder(const string &layer_id, i64 z) {
    Layer *layer = registry_.get(layer_id);
    if (layer == nullptr) throw EngineError("NOT_FOUND");
    const Layer before = clone_layer(*layer);
    layer->z = z;
    journal_.record("REORDER", layer_id, &before);
    return "OK REORDER id=" + layer_id + " z=" + to_string(z);
}
