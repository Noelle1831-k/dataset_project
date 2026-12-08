#include "common.hpp"

using namespace std;
using namespace engine;

Canvas engine::createCanvas(const string &id, int width, int height, int tone) {
    Canvas canvas;
    canvas.id = id;
    canvas.width = width;
    canvas.height = height;
    canvas.tone = tone;
    return canvas;
}

i64 engine::colorLuma(const string &color) {
    int red = stoi(color.substr(0, 2), nullptr, 16);
    int green = stoi(color.substr(2, 2), nullptr, 16);
    int blue = stoi(color.substr(4, 2), nullptr, 16);
    return (red * 3 + green * 6 + blue * 10) / 10;
}

bool engine::hasPattern(const Canvas &canvas) {
    return canvas.pattern.has_value();
}

i64 engine::canvasScore(const Canvas &canvas) {
    if (!canvas.pattern.has_value()) {
        return 0;
    }
    const Pattern &p = canvas.pattern.value();
    i64 total = canvas.tone * 2 + colorLuma(p.color) * 2;
    total += p.opacity * 5 + p.scale * 4;
    total += STYLE_BONUS.at(p.style) * 3 + static_cast<i64>(canvas.shapes.size()) * 7;
    return total / 2;
}

string engine::patternName(const Canvas &canvas) {
    if (!canvas.pattern.has_value()) {
        return "none";
    }
    return canvas.pattern.value().style;
}
