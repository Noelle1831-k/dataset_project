#include "app.hpp"

Doodle::Doodle(int w, int h) : width(w), height(h) {
}

void Doodle::reset() {
    layers.clear();
    strokes.clear();
    history.clear();
}

int Doodle::layerIndex(int layerId) const {
    int index = 0;
    while (index < static_cast<int>(layers.size())) {
        if (layers[index].id == layerId) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Layer *Doodle::findLayer(int layerId) {
    int index = layerIndex(layerId);
    if (index < 0) {
        return nullptr;
    }
    return &layers[index];
}

Stroke *Doodle::findStroke(int strokeId) {
    int index = 0;
    while (index < static_cast<int>(strokes.size())) {
        if (strokes[index].id == strokeId) {
            return &strokes[index];
        }
        index += 1;
    }
    return nullptr;
}

Snapshot Doodle::snapshot() const {
    Snapshot snap;
    snap.width = width;
    snap.height = height;
    snap.layers = layers;
    snap.strokes = strokes;
    return snap;
}

void Doodle::restore(const Snapshot &snap) {
    width = snap.width;
    height = snap.height;
    layers = snap.layers;
    strokes = snap.strokes;
}
