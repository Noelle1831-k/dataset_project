#include "app.hpp"

const char *addLayer(Doodle &doodle, int layerId, const string &name) {
    if (doodle.findLayer(layerId) != nullptr) {
        return "LAYER";
    }
    if (static_cast<int>(doodle.layers.size()) >= MAX_LAYERS) {
        return "RANGE";
    }
    remember(doodle);
    Layer layer;
    layer.id = layerId;
    layer.name = name;
    doodle.layers.push_back(layer);
    return nullptr;
}

const char *moveLayer(Doodle &doodle, int layerId, int position) {
    int index = doodle.layerIndex(layerId);
    if (index < 0) {
        return "LAYER";
    }
    if (position < 1 || position > static_cast<int>(doodle.layers.size())) {
        return "RANGE";
    }
    remember(doodle);
    Layer moved = doodle.layers[index];
    doodle.layers.erase(doodle.layers.begin() + index);
    doodle.layers.insert(doodle.layers.begin() + (position - 1), moved);
    return nullptr;
}

const char *dropLayer(Doodle &doodle, int layerId) {
    int index = doodle.layerIndex(layerId);
    if (index < 0) {
        return "LAYER";
    }
    remember(doodle);
    doodle.layers.erase(doodle.layers.begin() + index);
    vector<Stroke> kept;
    for (const Stroke &stroke : doodle.strokes) {
        if (stroke.layer != layerId) {
            kept.push_back(stroke);
        }
    }
    doodle.strokes = kept;
    return nullptr;
}

const char *drawStroke(Doodle &doodle, int strokeId, int layerId, int x1,
                       int y1, int x2, int y2, int width, int opacity,
                       int color) {
    if (doodle.findLayer(layerId) == nullptr) {
        return "LAYER";
    }
    if (x1 < 0 || x1 >= doodle.width || x2 < 0 || x2 >= doodle.width) {
        return "RANGE";
    }
    if (y1 < 0 || y1 >= doodle.height || y2 < 0 || y2 >= doodle.height) {
        return "RANGE";
    }
    Stroke *existing = doodle.findStroke(strokeId);
    if (existing == nullptr &&
        static_cast<int>(doodle.strokes.size()) >= MAX_STROKES) {
        return "RANGE";
    }
    remember(doodle);
    long long area = (abs(x2 - x1) + 1LL) * (abs(y2 - y1) + 1LL);
    long long ink = area * width * opacity / 10000;
    if (existing == nullptr) {
        Stroke stroke;
        stroke.id = strokeId;
        stroke.layer = layerId;
        stroke.x1 = x1;
        stroke.y1 = y1;
        stroke.x2 = x2;
        stroke.y2 = y2;
        stroke.width = width;
        stroke.opacity = opacity;
        stroke.color = color;
        stroke.ink = ink;
        doodle.strokes.push_back(stroke);
    } else {
        existing->layer = layerId;
        existing->x1 = x1;
        existing->y1 = y1;
        existing->x2 = x2;
        existing->y2 = y2;
        existing->width = width;
        existing->opacity = opacity;
        existing->color = color;
        existing->ink = ink;
    }
    return nullptr;
}

const char *eraseStroke(Doodle &doodle, int strokeId) {
    int index = 0;
    while (index < static_cast<int>(doodle.strokes.size())) {
        if (doodle.strokes[index].id == strokeId) {
            break;
        }
        index += 1;
    }
    if (index == static_cast<int>(doodle.strokes.size())) {
        return "STROKE";
    }
    remember(doodle);
    doodle.strokes.erase(doodle.strokes.begin() + index);
    return nullptr;
}
