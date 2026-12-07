#include "app.hpp"

string strokeLine(const Stroke &stroke) {
    string line = "STROKE " + to_string(stroke.id);
    line += " layer=" + to_string(stroke.layer);
    line += " x1=" + to_string(stroke.x1);
    line += " y1=" + to_string(stroke.y1);
    line += " x2=" + to_string(stroke.x2);
    line += " y2=" + to_string(stroke.y2);
    line += " width=" + to_string(stroke.width);
    line += " opacity=" + to_string(stroke.opacity);
    line += " color=" + colorText(stroke.color);
    line += " ink=" + to_string(stroke.ink);
    return line;
}

vector<string> getStroke(Doodle &doodle, int strokeId) {
    Stroke *stroke = doodle.findStroke(strokeId);
    if (stroke == nullptr) {
        return {"ERR STROKE"};
    }
    return {strokeLine(*stroke)};
}

vector<string> layerView(Doodle &doodle, int layerId) {
    int index = doodle.layerIndex(layerId);
    if (index < 0) {
        return {"ERR LAYER"};
    }
    const Layer &layer = doodle.layers[index];
    vector<string> lines;
    lines.push_back("LAYER " + to_string(layer.id) + " " + layer.name +
                    " " + to_string(index + 1));
    vector<Stroke> selected;
    for (const Stroke &stroke : doodle.strokes) {
        if (stroke.layer == layerId) {
            selected.push_back(stroke);
        }
    }
    sort(selected.begin(), selected.end(),
         [](const Stroke &a, const Stroke &b) { return a.id < b.id; });
    for (const Stroke &stroke : selected) {
        lines.push_back(strokeLine(stroke));
    }
    return lines;
}

vector<string> listView(Doodle &doodle) {
    vector<string> lines;
    lines.push_back("LAYERS " + to_string(doodle.layers.size()));
    int index = 0;
    vector<int> positions;
    positions.resize(1000001, 9999);
    while (index < static_cast<int>(doodle.layers.size())) {
        const Layer &layer = doodle.layers[index];
        if (layer.id >= 0 && layer.id <= 1000000) {
            positions[layer.id] = index;
        }
        lines.push_back("L " + to_string(layer.id) + " " + to_string(index + 1) +
                        " " + layer.name);
        index += 1;
    }
    lines.push_back("STROKES " + to_string(doodle.strokes.size()));
    vector<Stroke> ordered = doodle.strokes;
    sort(ordered.begin(), ordered.end(), [&positions](const Stroke &a,
                                                     const Stroke &b) {
        int pa = positions[a.layer];
        int pb = positions[b.layer];
        if (pa != pb) {
            return pa < pb;
        }
        return a.id < b.id;
    });
    for (const Stroke &stroke : ordered) {
        lines.push_back(strokeLine(stroke));
    }
    return lines;
}
