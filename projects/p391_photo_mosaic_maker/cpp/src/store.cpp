#include "app.hpp"

Canvas::Canvas(int w, int h, int s)
    : width(w), height(h), style(s), colors(), owners(), tiles(), tileIndex(), history() {
    colors.assign(static_cast<std::size_t>(height), std::vector<int>(static_cast<std::size_t>(width), 0));
    owners.assign(static_cast<std::size_t>(height), std::vector<int>(static_cast<std::size_t>(width), 0));
}

int Canvas::cellCount() const {
    return width * height;
}

bool Canvas::inBounds(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

Engine::Engine() : canvas(nullptr) {
}

bool Engine::hasCanvas() const {
    return canvas != nullptr;
}

Canvas &Engine::getCanvas() {
    return *canvas;
}

Canvas &Engine::reset(int width, int height, int style) {
    canvas = std::make_unique<Canvas>(width, height, style);
    return *canvas;
}
