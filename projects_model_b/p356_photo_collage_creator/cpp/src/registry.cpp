#include "common.hpp"

using namespace std;
using namespace engine;

Canvas &engine::reg_add_canvas(Registry &registry, Canvas canvas) {
    if (registry.canvases.find(canvas.canvas_id) != registry.canvases.end()) {
        throw EngineError("DUP");
    }
    auto inserted = registry.canvases.emplace(canvas.canvas_id, std::move(canvas));
    return inserted.first->second;
}

Canvas &engine::reg_canvas(Registry &registry, const string &canvas_id) {
    auto found = registry.canvases.find(canvas_id);
    if (found == registry.canvases.end()) {
        throw EngineError("NOT_FOUND");
    }
    return found->second;
}

Placement &engine::reg_image(Canvas &canvas, const string &image_id) {
    auto found = canvas.placements.find(image_id);
    if (found == canvas.placements.end()) {
        throw EngineError("NOT_FOUND");
    }
    return found->second;
}

Placement &engine::reg_add_image(Canvas &canvas, Placement placement) {
    if (canvas.placements.find(placement.image_id) != canvas.placements.end()) {
        throw EngineError("DUP");
    }
    auto inserted = canvas.placements.emplace(placement.image_id, std::move(placement));
    return inserted.first->second;
}

Placement engine::reg_drop_image(Canvas &canvas, const string &image_id) {
    auto found = canvas.placements.find(image_id);
    if (found == canvas.placements.end()) {
        throw EngineError("NOT_FOUND");
    }
    Placement removed = found->second;
    canvas.placements.erase(found);
    return removed;
}

long long engine::reg_total_images(const Registry &registry) {
    i64 total = 0;
    for (const auto &entry : registry.canvases) {
        total += static_cast<i64>(entry.second.placements.size());
    }
    return total;
}
